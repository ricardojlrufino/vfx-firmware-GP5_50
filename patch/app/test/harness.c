/* Simulator test of the app VFX patch (nds32le-elf-run).
 *
 * Runs from the patched image: the firmware's own library loader (FUN_000196d8), getter (FUN_0001966a), count
 * (FUN_00019746), id -> index search with the 0x197A6 patch (FUN_00019782), preset-load translator
 * (FUN_000439dc), the original USB-MIDI assembler (FUN_00016520) for Valeton frames, and all of the patch:
 * vfx_boot/vfx_build, vfx_rx_hook, vfx_usb_in and the spec/08 commands.
 * Modelled here: malloc/free, task delay, the link send/wait and a fake DSP (command 0x3000 with an emulated slot
 * flash, like patch/dsp), the USB send, and the initial preset load. Not modelled: concurrency between the main
 * and DSP tasks (the fake DSP answers inside the delay), the GUI, timing, the real link and USB.
 * Symbol addresses of the patch come from -D (tools/sim_app_vfx.sh). */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "test_vfx.h"            /* generated: test_container[], test_container_len, test_desc_* */

typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32;

#define GP 0x20011658u
extern u32 call_fw(u32 fn, u32 a0, u32 a1, u32 a2);

enum { F_LIBLOAD = 0x196D8, F_GET = 0x1966A, F_COUNT = 0x19746, F_FIND = 0x19782, F_XLATE = 0x439DC };

static int fails;
#define CHECK(c, ...) do { int ok_ = (c); printf(ok_ ? "ok   " : "FAIL "); printf(__VA_ARGS__); printf("\n"); fails += !ok_; } while (0)

/* ---- malloc model ---- */
static u8 heap[0x40000] __attribute__((aligned(8)));
static u32 heap_used, heap_fail_after = 0xFFFFFFFF;
void *c_malloc(u32 n)
{
    n = (n + 7) & ~7u;
    if (heap_fail_after == 0 || heap_used + n > sizeof heap) return 0;
    if (heap_fail_after != 0xFFFFFFFF) heap_fail_after--;
    void *p = heap + heap_used;
    heap_used += n;
    return p;
}
static u32 frees;
void c_free(void *p) { (void)p; frees++; }

static u32 crc32(const u8 *p, u32 n, u32 skip_at)
{
    u32 c = 0xFFFFFFFF;
    for (u32 i = 0; i < n; i++) {
        c ^= (i - skip_at < 4) ? 0 : p[i];
        for (int k = 0; k < 8; k++) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1)));
    }
    return ~c;
}

/* ---- fake DSP: list + slot flash, answering command 0x3000 like patch/dsp ---- */
typedef struct { u8 block, slot; u16 index; u32 id; const char *name; u8 flag9; } vfx_t;
static vfx_t list[8];
static u32 list_n, dsp_status, noise_once, sends, preset_calls, pending, dsp_ops[5];
static u8 last[0x200];
static u8 flash[8][0x10000];
static u32 rx_hook;              /* address of vfx_rx_hook, called as the firmware receiver would */

void c_send(u32 type, const u8 *frame, u32 len, u32 wait)
{
    (void)type; (void)wait;
    memcpy(last, frame, len);
    sends++; pending = 1;
}

static u32 app_record(u8 *r, u32 id, const char *name, u8 flag9)
{
    u32 nl = strlen(name) + 1, n;
    memcpy(r, &id, 4); memset(r + 4, 0xFF, 4);
    r[8] = 1; r[9] = flag9; r[10] = r[11] = 0xFF; r[12] = r[13] = r[14] = r[15] = 0;
    u8 *p = r + 16;
    float f[4] = {0, 100, 1, 50};
    p[0] = p[1] = 0xFF; p[2] = (u8)nl; p[3] = 0; memcpy(p + 4, f, 16);
    p[20] = 0; p[21] = 0xFF; p[22] = 0; p[23] = 0x15;
    memcpy(r + 40, name, nl); memcpy(r + 40 + nl, "Mix", 4);
    n = 40 + nl + 4;
    return (n + 3) & ~3u;
}

static void dsp_answer(void)     /* writes the reply frame where the firmware receiver leaves it */
{
    u8 *f = (u8 *)(GP - 0xD30), *d = f + 8;
    const u8 *a = last + 4;
    u32 len = last[2] | last[3] << 8, dl = 3, sub = a[0], s = a[1];
    pending = 0;
    if ((last[0] | last[1] << 8) != 0x3000) return;
    if (sub < 5) dsp_ops[sub]++;
    d[0] = (u8)sub; d[1] = 0; d[2] = (u8)s;
    if (sub == 0) {
        if (noise_once && s == 1) {                  /* a status frame from the DSP ends the wait first */
            noise_once = 0;
            f[4] = 0x01; f[5] = 0x40; f[6] = 0x15; f[7] = 0;
            return;
        }
        d[1] = (u8)dsp_status; d[2] = (u8)list_n; d[3] = (u8)s; dl = 4;
        if (s < list_n) {
            vfx_t *v = &list[s];
            d[4] = v->slot; d[5] = v->block; d[6] = (u8)v->index; d[7] = (u8)(v->index >> 8);
            u32 al = app_record(d + 10, v->id, v->name, v->flag9);
            d[8] = (u8)al; d[9] = (u8)(al >> 8);
            dl = 10 + al;
        }
    } else if (s >= 8) {
        d[1] = 1;
    } else if (sub == 1) {
        if (a[2] < 16) memset(flash[s] + a[2] * 0x1000, 0xFF, 0x1000); else d[1] = 1;
    } else if (sub == 2) {
        u32 o, n = len - 4 - 8;
        memcpy(&o, a + 4, 4);
        if (o + n > 0x10000) d[1] = 2;
        else for (u32 i = 0; i < n; i++) flash[s][o + i] &= a[8 + i];
    } else if (sub == 3) {
        u32 total, crc;
        memcpy(&total, flash[s] + 8, 4); memcpy(&crc, flash[s] + 12, 4);
        d[1] = memcmp(flash[s], "VFX", 4) ? 3 : total > 0x10000 ? 2 : crc32(flash[s], total, 12) != crc ? 4 : 0;
    } else if (sub == 4) {
        u32 o; u16 n;
        memcpy(&o, a + 4, 4); memcpy(&n, a + 8, 2);
        if (n > 0x1F0 || o > 0x10000 || n > 0x10000 - o) d[1] = 2;
        else { d[3] = 0; memcpy(d + 4, flash[s] + o, n); dl = 4 + n; }
    }
    f[4] = 0x00; f[5] = 0x30; f[6] = (u8)(4 + dl); f[7] = (u8)((4 + dl) >> 8);
}

void c_wait(void)                /* boot path: the DSP task waits itself */
{
    if (!pending) return;
    dsp_answer();
    call_fw(rx_hook, 0, 0, 0);   /* the receiver's fall-through (0x46B76) */
}

static u32 delays;
void c_delay(u32 n)              /* main task waiting: the DSP task runs meanwhile */
{
    (void)n;
    delays++;
    if (pending) { dsp_answer(); call_fw(rx_hook, 0, 0, 0); }
}

u32 c_preset(void) { preset_calls++; return 0; }

/* ---- fake PC: frames the pedal sends ---- */
static u8 pc_msg[0x1000];
static u32 pc_total, pc_got, pc_acks, pc_ack_seq, pc_msgs, pc_bad;
static u8 crc8(const u8 *p, u32 n)
{
    u32 c = 0;
    while (n--) { c ^= *p++; for (int k = 0; k < 8; k++) c = (c & 0x80) ? ((c << 1) ^ 0x31) & 0xFF : (c << 1) & 0xFF; }
    return (u8)c;
}
u32 c_usb_send(const u8 *f, u32 len, u32 link)
{
    if (link != 0 || len > 48 || len < 12 || f[0] != 0xF0 || f[1] != 0x7F || f[len - 1] != 0xF7) { pc_bad++; return 1; }
    if ((crc8(f + 3, len - 4) & 0x7F) != f[2]) { pc_bad++; return 1; }
    u32 total = f[3] | f[4] << 7 | f[5] << 14, off = f[6] | f[7] << 7 | f[8] << 14;
    if (total == 0) { pc_acks++; pc_ack_seq = f[9]; return 0; }
    if (off == 0) pc_got = 0;
    for (u32 i = 11; i + 1 < len - 1; i += 2) pc_msg[off + (i - 11) / 2] = (u8)(f[i] << 4 | f[i + 1]);
    pc_total = total; pc_got = off + (len - 12) / 2;
    if (pc_got >= pc_total) pc_msgs++;
    return 0;
}

/* host -> pedal: spec/08 message, packetized (119 bytes), sent as USB-MIDI transfers of 16 events */
static u8 tx_msg[0x11000];
static u32 make_message(u32 p, u32 cmd, const u8 *args, u32 alen)
{
    u8 *r = tx_msg + 4;
    r[0] = (u8)p; r[1] = (u8)(cmd >> 12); r[2] = (u8)cmd; r[3] = (u8)(cmd >> 8); r[4] = (u8)cmd; r[5] = (u8)(cmd >> 8);
    r[6] = (u8)alen; r[7] = (u8)(alen >> 8);
    memcpy(r + 8, args, alen);
    tx_msg[0] = 1; tx_msg[2] = (u8)(8 + alen); tx_msg[3] = (u8)((8 + alen) >> 8); tx_msg[1] = crc8(r, 8 + alen);
    return 12 + alen;
}
static u32 usb_in_fn;
static u8 dst[0x80];
static void usb_frame(const u8 *f, u32 n)        /* one SysEx frame as USB-MIDI events, 16 per transfer */
{
    static u8 usb[64];
    u32 k = 0, i = 0;
    while (i < n) {
        u32 left = n - i, cnt = left > 3 ? 3 : left, cin = (left <= 3) ? (cnt == 1 ? 5 : cnt == 2 ? 6 : 7) : 4;
        usb[k] = (u8)cin; usb[k + 1] = f[i]; usb[k + 2] = cnt > 1 ? f[i + 1] : 0; usb[k + 3] = cnt > 2 ? f[i + 2] : 0;
        k += 4; i += cnt;
        if (k == 64 || i == n) { call_fw(usb_in_fn, (u32)dst, (u32)usb, k); k = 0; }
    }
}
static u32 seqno = 5;
static void send_message(u32 p, u32 cmd, const u8 *args, u32 alen, int corrupt)
{
    u32 total = make_message(p, cmd, args, alen), seq = seqno++;
    u8 f[256];
    for (u32 o = 0, idx = 0; o < total; o += 119, idx++) {
        u32 n = total - o < 119 ? total - o : 119, k = 3;
        f[0] = 0xF0; f[1] = 0x7F;
        for (u32 i = 0, v = total; i < 3; i++, v >>= 7) f[k++] = v & 0x7F;
        for (u32 i = 0, v = o; i < 3; i++, v >>= 7) f[k++] = v & 0x7F;
        f[k++] = (u8)seq; f[k++] = (u8)idx;
        for (u32 i = 0; i < n; i++) { f[k++] = tx_msg[o + i] >> 4; f[k++] = tx_msg[o + i] & 15; }
        f[2] = crc8(f + 3, k - 3) & 0x7F;
        if (corrupt) f[2] ^= 1;
        f[k++] = 0xF7;
        usb_frame(f, k);
    }
}

/* ---- helpers on the real firmware functions ---- */
static u32 count(u32 b) { return call_fw(F_COUNT, b, 0, 0); }
static u32 id_at(u32 b, u32 i) { return *(u32 *)call_fw(F_GET, b, i, 0); }
static u32 find(u32 b, u32 id) { return call_fw(F_FIND, b, id, 0) & 0xFF; }
static u32 xlate(u32 b, u32 id) { return call_fw(F_XLATE, b, id, 0) & 0xFF; }
static u32 rd16(const u8 *p) { return p[0] | p[1] << 8; }
static u32 rd32(const u8 *p) { return rd16(p) | rd16(p + 2) << 16; }

static const u32 factory[10] = {1, 12, 10, 32, 1, 5, 11, 10, 10, 1};

static void reload(void)
{
    heap_used = 0; heap_fail_after = 0xFFFFFFFF;
    CHECK(call_fw(F_LIBLOAD, 0x1A0000, 0, 0) == 0, "factory library loaded (FUN_000196d8)");
}
static int unchanged(void)
{
    for (u32 b = 0; b < 10; b++) if (count(b) != factory[b]) return 0;
    return 1;
}

int main(void)
{
    rx_hook = F_RXHOOK; usb_in_fn = F_USBIN;
    memset(flash, 0xFF, sizeof flash);
    memcpy((void *)(GP - 0xDD58), (void *)0x16B540, 0x1180);   /* the app's .data image, as at start-up */

    printf("-- factory lists, original behaviour of the search --\n");
    reload();
    CHECK(unchanged(), "factory counts 1,12,10,32,1,5,11,10,10,1");
    u32 mod3 = id_at(6, 3), dly0 = id_at(7, 0);
    CHECK(find(6, 0x7F0000AA) == 10, "unknown id in MOD before the lists grow: last factory entry (10), the patched search");

    printf("-- refusals keep the factory lists --\n");
    reload(); dsp_status = 1; list_n = 0; call_fw(F_BUILD, 0, 0, 0);
    CHECK(unchanged(), "DSP lists not extended (status 1): factory lists");
    dsp_status = 0;
    reload(); list_n = 1; list[0] = (vfx_t){6, 0, 12, 0x7F000002, "Bad", 0xFF}; call_fw(F_BUILD, 0, 0, 0);
    CHECK(unchanged(), "index disagrees with the app's count (12 instead of 11): factory lists");
    reload(); list[0] = (vfx_t){8, 0, 10, 0x7F000003, "Rev0", 0x00}; call_fw(F_BUILD, 0, 0, 0);
    CHECK(unchanged(), "record with rec[9] != FF (block-10 engine): refused");
    reload(); list[0] = (vfx_t){4, 0, 1, 0x7F000004, "Cab", 0xFF}; call_fw(F_BUILD, 0, 0, 0);
    CHECK(unchanged(), "CAB block: refused");
    reload(); list[0] = (vfx_t){6, 0, 11, 0x7F000002, "ModA", 0xFF}; heap_fail_after = 3; call_fw(F_BUILD, 0, 0, 0);
    CHECK(unchanged(), "malloc fails half way: nothing switched");
    reload(); list_n = 0; call_fw(F_BUILD, 0, 0, 0);
    CHECK(count(6) == 12 && find(6, 0x7F0000AA) == 11, "no VFX: missing entry only (MOD 12 entries, unknown id -> 11)");

    printf("-- boot with three VFX, one stray frame from the DSP --\n");
    reload();
    list[0] = (vfx_t){6, 0, 11, 0x7F000002, "ModA", 0xFF};
    list[1] = (vfx_t){6, 1, 12, 0x7F000005, "ModB", 0xFF};
    list[2] = (vfx_t){7, 2, 10, 0x7F000001, "Dly", 0xFF};
    list_n = 3; noise_once = 1; sends = 0;
    memcpy(flash[0], test_container, test_container_len);           /* slot 1 holds ModA's container */
    call_fw(F_BOOT, 0, 0, 0);
    CHECK(preset_calls == 1, "vfx_boot continued with the initial preset load");
    CHECK(sends == 4, "4 queries sent (3 entries + 1 repeat after the stray frame): %u", (unsigned)sends);
    u32 want[10] = {2, 13, 11, 33, 1, 6, 14, 12, 11, 1};
    for (u32 b = 0; b < 10; b++) CHECK(count(b) == want[b], "block %u: %u entries (want %u)", (unsigned)b, (unsigned)count(b), (unsigned)want[b]);
    CHECK(id_at(6, 11) == 0x7F000002 && id_at(6, 12) == 0x7F000005 && id_at(7, 10) == 0x7F000001, "getter returns the VFX records at the DSP's indices");
    CHECK(id_at(6, 13) == 0xFFFFFFFE && id_at(0, 1) == 0xFFFFFFFE, "last entry of each block is the missing record");
    CHECK(id_at(6, 3) == mod3 && id_at(7, 0) == dly0, "factory entries unchanged");
    CHECK(find(6, 0x7F000005) == 12 && xlate(6, 0x7F000005) == 12, "preset id 0x7F000005 -> index 12 (search and preset-load translator)");
    CHECK(find(6, mod3) == 3, "factory id -> same index as before");
    CHECK(find(6, 0x7F0000AA) == 13 && xlate(7, 0x7F0000AA) == 11, "unknown id -> missing entry (MOD 13, DLY 11)");
    const u8 *r = (const u8 *)call_fw(F_GET, 6, 11, 0);
    CHECK(r[8] == 1 && !strcmp((const char *)r + 40, "ModA"), "record copied to RAM: 1 knob, name ModA");

    printf("-- USB: spec/08 commands --\n");
    pc_msgs = 0; pc_acks = 0;
    send_message(3, 0x1003, 0, 0, 0);
    CHECK(pc_acks == 1 && pc_ack_seq == 5, "0x1003: message acknowledged with its SEQ");
    CHECK(pc_msgs == 1 && rd16(pc_msg + 6) == 0x1003 && pc_msg[4] == 3, "0x1003: reply message, P = 3");
    const u8 *ia = pc_msg + 12;
    CHECK(rd16(ia) == 1 && rd16(ia + 2) == 1 && !memcmp(ia + 4, "gp50", 5) && rd16(ia + 20) == 8, "info: protocol 1, ABI 1, target gp50, 8 slots");
    CHECK(rd16(ia + 24 + 2) == 0 && rd32(ia + 24 + 8) == 0x7F000002 && ia[24 + 12] == 6 && !strcmp((const char *)ia + 24 + 16, "TestFX"),
          "slot 1: not empty, id 0x7F000002, block mod, name TestFX");
    CHECK(rd16(ia + 24 + 40 * 3) == 4 && rd16(ia + 24 + 40 * 3 + 2) == 1 && rd32(ia + 24 + 40 * 3 + 4) == 0x10000, "slot 4: empty, room 0x10000");

    pc_msgs = 0;
    u8 q[4] = {6, 0, 3, 0};
    send_message(3, 0x1001, q, 4, 0);
    const u8 *qa = pc_msg + 12;
    CHECK(pc_msgs == 1 && qa[0] == 6 && qa[1] == 0 && rd16(qa + 2) == 3 && rd16(qa + 4) == 13, "query mod 3: factory, count 13 (11 + 2 VFX; missing not listed)");
    CHECK(rd32(qa + 8) == mod3 && qa[12] == 6 && qa[14] >= 1, "query mod 3: id and block of the factory record, %u knobs", qa[14]);
    printf("     name '%s'\n", (const char *)qa + 16);
    pc_msgs = 0; q[2] = 11;
    send_message(3, 0x1001, q, 4, 0);
    CHECK(pc_msgs == 1 && qa[1] == 1 && rd16(pc_msg + 10) == 8 + test_desc_len && !memcmp(qa + 8, test_desc, test_desc_len),
          "query mod 11: installed (flags 1), description read from the slot through the DSP");
    pc_msgs = 0; q[2] = 12;
    send_message(3, 0x1001, q, 4, 0);
    CHECK(pc_msgs == 1 && qa[1] == 1 && rd32(qa + 8) == 0x7F000005 && !strcmp((const char *)qa + 16, "ModB"),
          "query mod 12: installed, slot unreadable -> description from its record (ModB)");
    pc_msgs = 0; q[2] = 13;
    send_message(3, 0x1001, q, 4, 0);
    CHECK(pc_msgs == 1 && rd16(pc_msg + 10) == 8, "query mod 13 (the missing entry, past the list): header only");
    pc_msgs = 0; q[0] = 2; q[2] = 0;
    send_message(3, 0x1001, q, 4, 0);
    CHECK(pc_msgs == 1 && rd16(qa + 4) == 0 && rd16(pc_msg + 10) == 8, "query wah: count 0 (no such block)");

    pc_msgs = 0; pc_acks = 0;
    u8 *wa = (u8 *)c_malloc(4 + test_container_len);
    wa[0] = 3; wa[1] = 0; wa[2] = wa[3] = 0; memcpy(wa + 4, test_container, test_container_len);
    memset(dsp_ops, 0, sizeof dsp_ops);
    send_message(0, 0x1000, wa, 4 + test_container_len, 0);
    CHECK(pc_acks == 1 && pc_msgs == 1 && rd16(pc_msg + 12) == 0 && rd16(pc_msg + 14) == 3, "0x1000 slot 3: acknowledged, status 0, slot 3");
    CHECK(!memcmp(flash[2], test_container, test_container_len), "slot 3 holds the container (%u bytes)", (unsigned)test_container_len);
    CHECK(dsp_ops[1] == (test_container_len + 0xFFF) / 0x1000 && dsp_ops[2] == (test_container_len + 0x1BF) / 0x1C0 && dsp_ops[3] == 1,
          "DSP requests: %u erase, %u write, %u check", (unsigned)dsp_ops[1], (unsigned)dsp_ops[2], (unsigned)dsp_ops[3]);
    pc_msgs = 0; wa[0] = 9;
    send_message(0, 0x1000, wa, 4 + test_container_len, 0);
    CHECK(pc_msgs == 1 && rd16(pc_msg + 12) == 1 && rd16(pc_msg + 14) == 9, "0x1000 slot 9: no such slot (1)");
    pc_msgs = 0; wa[0] = 4; wa[4 + 20] ^= 0x55;                      /* damage the container: DSP check fails */
    send_message(0, 0x1000, wa, 4 + test_container_len, 0);
    CHECK(pc_msgs == 1 && rd16(pc_msg + 12) == 4, "0x1000 with a damaged container: wrong CRC (4) from the DSP check");
    pc_msgs = 0; pc_acks = 0;
    send_message(3, 0x1003, 0, 0, 1);
    CHECK(pc_acks == 0 && pc_msgs == 0, "frame with a wrong chk: ignored, no acknowledgement");
    CHECK(pc_bad == 0, "every frame to the PC fits one USB transfer and has a valid chk");

    printf("-- USB: other traffic goes to the original code --\n");
    u8 vf[] = {0xF0, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0xF7};
    u8 usb[12] = {4, 0xF0, 0x01, 0x02, 4, 0x03, 0x04, 0x05, 6, 0x06, 0xF7, 0};
    memset(dst, 0, sizeof dst);
    u32 got = call_fw(usb_in_fn, (u32)dst, (u32)usb, 12);
    CHECK(got == 8 && !memcmp(dst, vf, 8), "Valeton SysEx frame assembled by FUN_00016520 as before (%u bytes)", (unsigned)got);

    printf("%s (%d failures)\n", fails ? "FAILED" : "all passed", fails);
    return fails ? 1 : 0;
}
