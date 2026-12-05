/* VFX for the control processor (NDS32) of Valeton GP-50 V1.1.0 (section 0x62): lists at boot and the
 * spec/08 transport on USB.
 *
 * Analysis only: assembled and simulated, never run on a pedal. Addresses come from
 * docs/specs/gp50-firmware-map.md (4.2, 4.5, 4.7, 4.8, 4.9, 5.5) and belong to this firmware version only.
 *
 * Hooks, installed by tools/patch_app62.py:
 *   0x46C6E  jal 0x44e92            -> jal vfx_boot       (DSP task, before the initial preset)
 *   0x197A6  movi55 $r6,#0 (84 C0)  -> subi333 $r6,$r7,#1  (an unknown id selects the last entry, "missing")
 *   0x4C0A6  jal 0x16520            -> jal vfx_usb_in     (main task, every USB-MIDI transfer)
 *   0x46B76  jal 0x1573e            -> jal vfx_rx_hook    (DSP task, link frames no handler claimed)
 *
 * The code runs with the firmware's gp (0x20011658) and has no RAM variables: its state follows an enlarged copy
 * of the library header, reached through the firmware's own global.
 */
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

/* ---- firmware addresses (GP-50 V1.1.0 app, gp = 0x20011658) ---- */
#define GP           0x20011658u
#define LIB_BASE     0x1A0000u                       /* the getter adds this to every u32 offset */
#define LIB_HDR      (*(u8 **)(GP - 0xC8C4u))         /* header copy, 0x3C bytes; +0x13 block count (<= 10) */
#define COUNTS       ((u32 **)(GP - 0x35FCu))         /* per block -> {count, first offset} */
#define RX_CMD       (*(volatile u16 *)(GP - 0xD2Cu)) /* last frame from the DSP: cmd, size, data */
#define RX_LEN       (*(volatile u16 *)(GP - 0xD2Au))
#define RX_DATA      ((const volatile u8 *)(GP - 0xD28u))
#define Q_WR         (*(volatile u16 *)(GP - 0x8998u)) /* link send queue: 12 entries, no overflow check */
#define Q_RD         (*(volatile u16 *)(GP - 0x8996u))

#define FW(addr, type) ((type)(addr))
#define fw_send      FW(0x15480u, u32 (*)(u32 type, const void *frame, u32 len, u32 wait))
#define fw_wait      FW(0x467A2u, void (*)(void))
#define fw_malloc    FW(0x5CFC8u, void *(*)(u32))
#define fw_free      FW(0x5CFD8u, void (*)(void *))
#define fw_delay     FW(0x5CB88u, void (*)(u32))
#define fw_preset    FW(0x44E92u, u32 (*)(void))
#define fw_rx_done   FW(0x1573Eu, void (*)(void))
#define fw_usb_asm   FW(0x16520u, u32 (*)(u8 *, const u8 *, u32))
#define fw_usb_send  FW(0x432A2u, u32 (*)(const u8 *, u32, u32))
#define fw_get       FW(0x1966Au, const u8 *(*)(u32, u32))
#define fw_count     FW(0x19746u, u32 (*)(u32))

#define CMD          0x3000u
#define MAX_VFX      8u
#define TRIES        4u
#define ACCEPTED     0x1EFu                         /* blocks 0,1,2,3,5,6,7,8 (map 5.6) */
#define HDR_SIZE     0x3Cu
#define ST_MAGIC     0x56465841u
#define NSLOTS       8u
#define SLOT_SIZE    0x10000u
#define SECTOR       0x1000u
#define CHUNK        0x1C0u                         /* link write part: 12 + 0x1C0 <= 0x1FC */
#define MAX_MSG      (16u + SLOT_SIZE)
#define OUT_CHUNK    16u                            /* data bytes per frame to the PC: 43 MIDI bytes <= 0x40 USB */
#define TIMEOUT      3000u                          /* delay ticks for one DSP reply */

/* spec/08 status */
enum { ST_OK = 0, ST_NO_SLOT = 1, ST_TOO_LARGE = 2, ST_FORMAT = 3, ST_WRITE = 7 };

/* spec block (gate 0 .. reverb 8) <-> GP-50 block */
static const u8 spec_to_fw[9] = {0, 1, 0xFF, 2, 3, 5, 6, 7, 8};

/* "Missing" record, format of map 4.1: 16-byte header, one knob, text pool ("Missing", "-"). One knob because
 * every factory effect has at least one and the screen has never been seen with none. rec[9] = FF: no block-10
 * blob on the DSP. */
const u8 vfx_missing_record[52] __attribute__((aligned(4))) = {
    0xFE, 0xFF, 0xFF, 0xFF,  0xFF, 0xFF, 0xFF, 0xFF,  0x01, 0xFF, 0xFF, 0xFF,  0x00, 0x00, 0x00, 0x00,
    0xFF, 0xFF, 0x08, 0x00,                          /* knob: name at pool offset 8 */
    0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0xC8, 0x42, /* min 0, max 100 */
    0x00, 0x00, 0x80, 0x3F,  0x00, 0x00, 0x00, 0x00, /* step 1, default 0 */
    0x00, 0xFF, 0x00, 0x15,
    'M', 'i', 's', 's', 'i', 'n', 'g', 0, '-', 0, 0, 0,
};

typedef struct {
    u32 magic;
    u32 extended;                                   /* lists were extended (a "missing" entry ends each one) */
    u32 nvfx;
    struct { u8 slot, block; u16 index; } vfx[MAX_VFX];
    volatile u32 rx_count;                          /* 0x3000 replies seen by the receiver hook */
    volatile u32 rx_len;
    u8 rx[0x200];
    u8 tx[0x200];                                   /* link request being sent */
    u32 flen, in_frame, seq, out_seq;
    u8 frame[264];                                  /* one SysEx frame from USB */
    u8 *msg;
    u32 msg_total, msg_got;
    u8 head[16];                                    /* first bytes of the message, kept even when msg is 0 */
    u8 out[0x2C0];                                  /* reply message: 12-byte header, then the arguments */
} vstate_t;

typedef struct { const u8 *rec; u16 index; u8 block, slot; } entry_t;

static u32 rd16(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8; }
static u32 rd16v(const volatile u8 *p) { return (u32)p[0] | (u32)p[1] << 8; }
static u32 rd32(const u8 *p) { return rd16(p) | rd16(p + 2) << 16; }
static void wr16(u8 *p, u32 v) { p[0] = (u8)v; p[1] = (u8)(v >> 8); }
static void wr32(u8 *p, u32 v) { wr16(p, v); wr16(p + 2, v >> 16); }
static void copy(u8 *d, const u8 *s, u32 n) { while (n--) *d++ = *s++; }

static u8 crc8(const u8 *p, u32 n)                  /* polynomial 0x31, start 0 (spec/08) */
{
    u32 c = 0;
    while (n--) {
        c ^= *p++;
        for (int k = 0; k < 8; k++) c = (c & 0x80) ? ((c << 1) ^ 0x31) & 0xFF : (c << 1) & 0xFF;
    }
    return (u8)c;
}

static vstate_t *vs(void)
{
    u8 *h = LIB_HDR;
    if (!h) return 0;
    vstate_t *s = (vstate_t *)(h + HDR_SIZE);
    return s->magic == ST_MAGIC ? s : 0;            /* without the patch's copy, this reads heap: magic by chance */
}

/* ===================== boot: lists ===================== */

/* One list query from the DSP task; returns the reply data length (0 = no matching reply). */
static u32 query(u32 n)
{
    u8 frame[8] __attribute__((aligned(4))) = {CMD & 0xFF, CMD >> 8, 6, 0, 0, (u8)n, 0, 0};
    for (u32 t = 0; t < TRIES; t++) {
        RX_CMD = 0;                                  /* never accept a stale frame */
        fw_send(1, frame, 6, 1);
        fw_wait();
        /* another frame from the DSP (e.g. 0x4001) may have ended the wait first: check what arrived */
        if (RX_CMD == CMD && RX_LEN >= 8u && RX_LEN <= 0x200u && RX_DATA[0] == 0 && RX_DATA[3] == n)
            return RX_LEN - 4u;
    }
    return 0;
}

static u32 off(const void *p) { return (u32)p - LIB_BASE; }

/* Copies and checks one effect record from a list reply. Returns 0 if refused. */
static int take(u32 dl, entry_t *e)
{
    if (dl < 10u) return 0;
    u32 block = RX_DATA[5], index = rd16v(RX_DATA + 6), alen = rd16v(RX_DATA + 8);
    if (alen < 16u || alen > dl - 10u || block > 9u || !(ACCEPTED >> block & 1u)) return 0;
    const volatile u8 *src = RX_DATA + 10;
    u32 np = src[8];
    if (np < 1u || np > 8u || 16u + 24u * np > alen || src[9] != 0xFFu) return 0;
    u8 *rec = fw_malloc((alen + 3u) & ~3u);
    if (!rec) return 0;
    for (u32 i = 0; i < alen; i++) rec[i] = src[i];
    e->rec = rec; e->index = (u16)index; e->block = (u8)block; e->slot = RX_DATA[4];
    return 1;
}

void vfx_build(void)
{
    u8 *old = LIB_HDR;
    if (!old) return;                                /* library not loaded: nothing to extend */

    /* state first: an enlarged copy of the header (same 0x3C bytes), switched in one store */
    u8 *hdr = fw_malloc(HDR_SIZE + sizeof(vstate_t));
    if (!hdr) return;
    copy(hdr, old, HDR_SIZE);
    vstate_t *s = (vstate_t *)(hdr + HDR_SIZE);
    for (u32 i = 0; i < sizeof(vstate_t); i++) ((u8 *)s)[i] = 0;
    s->magic = ST_MAGIC;
    s->out_seq = 1;
    LIB_HDR = hdr;
    u32 nb = hdr[0x13];

    u32 dl = query(0);
    if (!dl || RX_DATA[1] != 0) return;              /* DSP without the patch, or its lists not extended */
    u32 total = RX_DATA[2];
    if (total > MAX_VFX) return;

    entry_t e[MAX_VFX];
    for (u32 n = 0; n < total; n++) {
        dl = n ? query(n) : dl;
        if (!dl || RX_DATA[2] != total || !take(dl, &e[n])) return;   /* any doubt: keep the factory lists */
    }

    /* Build every new table first, checking that each index is the one the DSP gave. */
    u32 *tab[10];
    for (u32 b = 0; b < 10; b++) {
        tab[b] = 0;
        if (b >= nb || !(ACCEPTED >> b & 1u)) continue;
        const u32 *ot = (const u32 *)(LIB_BASE + *(u32 *)(hdr + 0x14u + 4u * b));
        u32 cnt = ot[0], k = 0;
        for (u32 n = 0; n < total; n++) k += e[n].block == b;
        if (cnt + k + 1u > 255u) return;             /* the index the presets use is a u8 */
        u32 *t = fw_malloc(4u * (cnt + k + 2u));
        if (!t) return;
        for (u32 i = 0; i < cnt; i++) t[1 + i] = ot[1 + i];
        u32 j = cnt;
        for (u32 n = 0; n < total; n++) {
            if (e[n].block != b) continue;
            if (e[n].index != j) return;             /* app and DSP would disagree on positions */
            t[1 + j++] = off(e[n].rec);
        }
        t[1 + j++] = off(vfx_missing_record);
        t[0] = j;
        tab[b] = t;
    }
    for (u32 n = 0; n < total; n++)                  /* every VFX entry must have landed in a table */
        if (e[n].block >= nb) return;

    /* Switch: the table first (a superset of the old one), then the count the getter checks. */
    for (u32 b = 0; b < 10; b++) {
        if (!tab[b]) continue;
        *(u32 *)(hdr + 0x14u + 4u * b) = off(tab[b]);
        COUNTS[b][0] = tab[b][0];
    }
    for (u32 n = 0; n < total; n++) {
        s->vfx[n].slot = e[n].slot; s->vfx[n].block = e[n].block; s->vfx[n].index = e[n].index;
    }
    s->nvfx = total;
    s->extended = 1;
}

u32 vfx_boot(void)
{
    vfx_build();
    return fw_preset();
}

/* ===================== DSP task: replies to 0x3000 ===================== */

void vfx_rx_hook(void)
{
    if (RX_CMD == CMD) {
        vstate_t *s = vs();
        u32 n = RX_LEN;
        if (s && n >= 4u && n <= 0x200u) {
            n -= 4u;
            for (u32 i = 0; i < n; i++) s->rx[i] = RX_DATA[i];
            s->rx_len = n;
            s->rx_count++;
        }
    }
    fw_rx_done();
}

/* ===================== main task: DSP requests ===================== */

/* Sends one 0x3000 request through the link queue (the DSP task sends it and receives the reply) and waits for
 * the reply the hook captures. Returns the reply status, or -1 on timeout. The reply data is in s->rx. */
static int dsp_txn(vstate_t *s, u32 len)
{
    u8 *f = s->tx;
    wr16(f, CMD);
    wr16(f + 2, 4u + len);
    for (u32 t = 0; ((Q_RD + 11u - Q_WR) % 12u) == 0u; t++) {     /* room in the queue (it never checks) */
        if (t > TIMEOUT) return -1;
        fw_delay(1);
    }
    u32 c0 = s->rx_count;
    fw_send(1, f, 4u + len, 1);
    for (u32 t = 0; t < TIMEOUT; t++) {
        if (s->rx_count != c0 && s->rx_len >= 2u && s->rx[0] == f[4]) return s->rx[1];
        fw_delay(1);
    }
    return -1;
}

static int dsp_read(vstate_t *s, u32 slot, u32 at, u32 n)        /* data lands at s->rx + 4 */
{
    u8 *a = s->tx + 4;
    a[0] = 4; a[1] = (u8)slot; a[2] = a[3] = 0; wr32(a + 4, at); wr16(a + 8, n);
    int st = dsp_txn(s, 10);
    return (st == 0 && s->rx_len == 4u + n) ? 0 : -1;
}

/* ===================== main task: spec/08 transport ===================== */

static void send_frames(vstate_t *s, const u8 *msg, u32 total)
{
    u8 f[48];
    u32 seq = s->out_seq;
    s->out_seq = s->out_seq % 0x7Fu + 1u;
    for (u32 o = 0, idx = 0; o < total || (total == 0 && o == 0); o += OUT_CHUNK, idx++) {
        u32 n = total - o < OUT_CHUNK ? total - o : OUT_CHUNK, k = 3;
        f[0] = 0xF0; f[1] = 0x7F;
        u32 v = total;
        for (int i = 0; i < 3; i++, v >>= 7) f[k++] = v & 0x7F;
        v = o;
        for (int i = 0; i < 3; i++, v >>= 7) f[k++] = v & 0x7F;
        f[k++] = (u8)seq; f[k++] = (u8)(idx & 0x7F);
        for (u32 i = 0; i < n; i++) { f[k++] = msg[o + i] >> 4; f[k++] = msg[o + i] & 0x0F; }
        f[2] = crc8(f + 3, k - 3) & 0x7F;
        f[k++] = 0xF7;
        fw_usb_send(f, k, 0);
        if (total == 0) break;
    }
}

static void send_ack(vstate_t *s, u32 seq)
{
    u8 f[12] = {0xF0, 0x7F, 0, 0, 0, 0, 0, 0, 0, (u8)seq, 0, 0xF7};
    f[2] = crc8(f + 3, 8) & 0x7F;
    (void)s;
    fw_usb_send(f, 12, 0);
}

/* s->out + 12 holds alen argument bytes: finish the message (P = 3, reply) and send it */
static void reply(vstate_t *s, u32 cmd, u32 alen)
{
    u8 *m = s->out, *r = m + 4;
    r[0] = 3; r[1] = (u8)(cmd >> 12);
    wr16(r + 2, cmd); wr16(r + 4, cmd); wr16(r + 6, alen);
    m[0] = 1; wr16(m + 2, 8u + alen); m[1] = crc8(r, 8u + alen);
    send_frames(s, m, 12u + alen);
}

static void write_reply(vstate_t *s, u32 st, u32 slot)
{
    wr16(s->out + 12, st); wr16(s->out + 14, slot);
    wr16(s->out + 16, 0); wr16(s->out + 18, 0);
    reply(s, 0x1000, 8);                             /* 4 bytes (status, slot) + diagnostic, see write_fail */
}

/* A failed write also says where: phase 1 = erase, 2 = program, 3 = check; dsp = the DSP's status, 0xFF = no answer.
 * Extra bytes after (status, slot) are ignored by tools that read only the first 4. */
static void write_fail(vstate_t *s, u32 slot, u32 phase, int dsp)
{
    wr16(s->out + 12, ST_WRITE); wr16(s->out + 14, slot);
    wr16(s->out + 16, phase); wr16(s->out + 18, dsp < 0 ? 0xFFu : (u32)dsp);
    reply(s, 0x1000, 8);
}

static void do_write(vstate_t *s, const u8 *a, u32 alen)
{
    if (alen < 4u + 0x40u) { write_reply(s, ST_FORMAT, alen >= 2u ? rd16(a) : 0); return; }
    u32 slot = rd16(a), clen = alen - 4u;
    const u8 *c = a + 4;
    if (slot < 1u || slot > NSLOTS) { write_reply(s, ST_NO_SLOT, slot); return; }
    if (clen > SLOT_SIZE) { write_reply(s, ST_TOO_LARGE, slot); return; }
    u8 *t = s->tx + 4;
    for (u32 sec = 0; sec * SECTOR < clen; sec++) {
        t[0] = 1; t[1] = (u8)(slot - 1u); t[2] = (u8)sec;
        int r = dsp_txn(s, 3);
        if (r != 0) { write_fail(s, slot, 1, r); return; }
    }
    for (u32 o = 0; o < clen; o += CHUNK) {
        u32 n = clen - o < CHUNK ? clen - o : CHUNK;
        t[0] = 2; t[1] = (u8)(slot - 1u); t[2] = t[3] = 0; wr32(t + 4, o);
        copy(t + 8, c + o, n);
        int r = dsp_txn(s, 8u + n);
        if (r != 0) { write_fail(s, slot, 2, r); return; }
    }
    t[0] = 3; t[1] = (u8)(slot - 1u);
    int st = dsp_txn(s, 2);
    if (st < 0) write_fail(s, slot, 3, st);
    else write_reply(s, (u32)st, slot);
}

static u32 put_text(u8 *o, const u8 *t, u32 max)    /* text and its zero, at most max characters */
{
    u32 n = 0;
    while (n < max && t[n]) { o[n] = t[n]; n++; }
    o[n] = 0;
    return n + 1u;
}

/* An effect description (spec/08, "Query") converted from a library record (map 4.1). */
static u32 describe(u8 *o, const u8 *r, u32 spec_block)
{
    u32 np = r[8] > 15u ? 15u : r[8], k = 0;
    const u8 *pool = r + 16u + 24u * r[8];
    wr32(o, rd32(r)); o[4] = (u8)spec_block; o[5] = 0; o[6] = (u8)np; o[7] = 0;
    k = 8;
    k += put_text(o + k, pool + rd16(r + 12), 23);
    k += rd16(r + 14) ? put_text(o + k, pool + rd16(r + 14), 11) : put_text(o + k, (const u8 *)"", 0);
    for (u32 i = 0; i < np; i++) {
        const u8 *p = r + 16u + 24u * i;
        k += put_text(o + k, pool + rd16(p + 2), 11);
        copy(o + k, p + 4, 16); k += 16;
        o[k++] = p[20]; o[k++] = 0; o[k++] = 0; o[k++] = 0xFF;   /* position, unit none, flags, no sync */
        o[k++] = 0;                                              /* suffix "" */
        o[k++] = 0;                                              /* no options */
    }
    return k;
}

static void do_query(vstate_t *s, const u8 *a, u32 alen)
{
    u8 *o = s->out + 12;
    u32 sb = alen >= 1u ? a[0] : 0xFF, index = alen >= 4u ? rd16(a + 2) : 0xFFFF;
    u32 fb = sb < 9u ? spec_to_fw[sb] : 0xFFu, count = 0, flags = 0, k = 8;
    if (fb != 0xFFu) {
        count = fw_count(fb);
        if (s->extended && (ACCEPTED >> fb & 1u) && count) count--;      /* "missing" is not an effect */
    }
    if (index < count) {
        int found = -1;
        for (u32 n = 0; n < s->nvfx; n++)
            if (s->vfx[n].block == fb && s->vfx[n].index == index) found = (int)n;
        u32 got = 0;
        if (found >= 0) {
            flags = 1;
            u32 slot = s->vfx[found].slot;
            if (dsp_read(s, slot, 0, 0x60) == 0) {                       /* container header + record header */
                u32 hs = rd16(s->rx + 4 + 6);
                u32 rh = hs;
                const u8 *rec = s->rx + 4 + hs;
                if (hs + 0x1Cu > 0x60u) { rec = 0; if (dsp_read(s, slot, hs, 0x1C) == 0) { rec = s->rx + 4; rh = hs; } }
                if (rec) {
                    u32 doff = rd32(rec + 0x14), dsz = rd32(rec + 0x18);
                    if (dsz && dsz <= 0x1F0u && dsp_read(s, slot, rh + doff, dsz) == 0) { copy(o + 8, s->rx + 4, dsz); got = dsz; }
                }
            }
        }
        if (!got) got = describe(o + 8, fw_get(fb, index), sb);         /* factory, or the VFX's own record */
        k += got;
    }
    o[0] = (u8)sb; o[1] = (u8)flags; wr16(o + 2, index); wr16(o + 4, count); wr16(o + 6, 0);
    reply(s, 0x1001, k);
}

static void do_info(vstate_t *s)
{
    u8 *o = s->out + 12;
    for (u32 i = 0; i < 24u + 40u * NSLOTS; i++) o[i] = 0;
    wr16(o, 1); wr16(o + 2, 1); copy(o + 4, (const u8 *)"gp50", 4); wr16(o + 20, NSLOTS);
    for (u32 n = 0; n < NSLOTS; n++) {
        u8 *e = o + 24u + 40u * n;
        wr16(e, n + 1u); wr32(e + 4, SLOT_SIZE);
        if (dsp_read(s, n, 0, 0x40) != 0) continue;                    /* unreadable: not empty, unknown */
        const u8 *h = s->rx + 4;
        if (rd32(h) == 0xFFFFFFFFu) { wr16(e + 2, 1); continue; }       /* erased */
        if (rd32(h) == 0x00584656u && h[0x22] < 9u) {                   /* "VFX\0" */
            wr32(e + 8, rd32(h + 0x24)); e[12] = h[0x22];
            copy(e + 16, h + 0x28, 23);
        }
    }
    reply(s, 0x1003, 24u + 40u * NSLOTS);
}

static void message(vstate_t *s)
{
    const u8 *m = s->msg;
    u32 total = s->msg_total;
    if (!m) {                                        /* too long, or no memory: only a write gets an answer */
        if (s->head[0] == 1 && rd16(s->head + 6) == 0x1000) write_reply(s, ST_TOO_LARGE, rd16(s->head + 12));
        return;
    }
    if (total < 12u || m[0] != 1) return;
    u32 n = rd16(m + 2);
    const u8 *r = m + 4;
    if (n < 8u || n > total - 4u || crc8(r, n) != m[1]) return;
    u32 cmd = rd16(r + 2), alen = rd16(r + 6);
    if (cmd != rd16(r + 4) || alen > n - 8u) return;
    if (cmd == 0x1000 && r[0] == 0) do_write(s, r + 8, alen);
    else if (cmd == 0x1001) do_query(s, r + 8, alen);
    else if (cmd == 0x1003) do_info(s);
}

static void frame_in(vstate_t *s)
{
    u8 *f = s->frame;
    u32 L = s->flen;
    if (L < 12u || f[1] != 0x7F || ((L - 12u) & 1u)) return;
    if ((crc8(f + 3, L - 4u) & 0x7F) != f[2]) return;
    u32 total = f[3] | f[4] << 7 | f[5] << 14, o = f[6] | f[7] << 7 | f[8] << 14, seq = f[9];
    if (total == 0) return;                          /* an acknowledgement from the PC */
    u32 dlen = (L - 12u) / 2u;
    if (o == 0) {
        if (s->msg) fw_free(s->msg);
        s->msg = total <= MAX_MSG ? fw_malloc(total) : 0;
        s->msg_total = total; s->msg_got = 0; s->seq = seq;
        for (u32 i = 0; i < 16; i++) s->head[i] = 0;
    } else if (seq != s->seq || o != s->msg_got || !s->msg_total) {
        return;                                      /* out of order: drop (the PC repeats the message) */
    }
    for (u32 i = 0; i < dlen; i++) {
        u32 p = o + i;
        u8 v = (u8)(f[11 + 2 * i] << 4 | (f[12 + 2 * i] & 0x0F));
        if (p < 16u) s->head[p] = v;
        if (s->msg && p < total) s->msg[p] = v;
    }
    s->msg_got = o + dlen;
    if (s->msg_got >= total) {
        send_ack(s, seq);
        message(s);
        if (s->msg) fw_free(s->msg);
        s->msg = 0; s->msg_total = 0;
    }
}

/* Replaces FUN_00016520 (same arguments) for USB-MIDI transfers that carry a VFX frame (F0 7F); every other
 * transfer goes to the original, so the Valeton protocol and ordinary MIDI are unchanged. Returns 0 for a VFX
 * transfer: FUN_000438f0 then sees no frame and does nothing. */
u32 vfx_usb_in(u8 *dst, const u8 *usb, u32 n)
{
    vstate_t *s = vs();
    if (!s || n < 4u || !(s->in_frame || ((usb[0] & 0x0F) == 4u && usb[1] == 0xF0 && usb[2] == 0x7F)))
        return fw_usb_asm(dst, usb, n);
    for (u32 i = 0; i + 4u <= n; i += 4) {
        u32 cin = usb[i] & 0x0F, cnt = cin == 4u || cin == 7u ? 3u : cin == 6u ? 2u : cin == 5u ? 1u : 0u;
        for (u32 j = 0; j < cnt; j++) {
            u8 b = usb[i + 1 + j];
            if (b == 0xF0) { s->in_frame = 1; s->flen = 0; }
            if (!s->in_frame) continue;
            if (s->flen < sizeof s->frame) s->frame[s->flen++] = b;
            else s->in_frame = 0;                    /* longer than any VFX frame: drop it */
            if (b == 0xF7 && s->in_frame) { s->in_frame = 0; frame_in(s); }
        }
    }
    return 0;
}
