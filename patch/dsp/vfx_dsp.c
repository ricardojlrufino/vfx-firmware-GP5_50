/* VFX loader and link command for the DSP of Valeton GP-50 V1.1.0 (section 0x63, Cortex-M4F).
 *
 * This build ran on a GP-50 on 2026-12-22 (vfx-gp50.md 5.9). Addresses come from
 * docs/specs/gp50-firmware-map.md, sections 5.2 to 5.6, and belong to this firmware version only.
 *
 * Two hooks, installed by tools/patch_dsp63.py:
 *   0x65D6  bl 0x5274          ->  bl vfx_dsp_boot      (library load at boot)
 *   0x949C  group-3 handler 0  ->  vfx_cmd | 1          (link command 0x3000)
 *
 * The code runs from flash (XIP) and has no RAM of its own: its state lives in an enlarged copy of the
 * library header, allocated from the firmware heap and reached through the library global.
 */
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

/* ---- firmware addresses (GP-50 V1.1.0 DSP) ---- */
#define LIB_GLOBAL   ((u8 **)0x20001750u)   /* -> header copy: +0x13 block count, +0x14+4b -> [count][module*] */
#define WIN_TABLE    ((u32 **)0x200016F8u)  /* 10 x {main*, flag*}; main -> {code dst, cap, data dst, cap} */
#define FLASH_DEV    ((void *)0x20001EF4u)  /* flash descriptor: sector 0x1000, page 0x100 */

#define FW(addr, type) ((type)((addr) | 1u))
#define fw_lib_load  FW(0x5274u, int (*)(u32))
#define fw_malloc    FW(0x4634u, void *(*)(u32))
#define fw_program   FW(0x7B6Cu, int (*)(void *, u32, const void *, u32))
#define fw_reply     FW(0x8D10u, void (*)(const void *, u32))

/* ---- VFX layout (map 5.6) ---- */
#define AREA_START     0x6C000u               /* range with no reference: 0x6B3E8-0x113FFF */
#define AREA_END     0x114000u
#define SLOT_SIZE    0x4000u
#define NSLOTS       8u
#define SECTOR       0x1000u
#define CMD          0x3000u
#define HDR_MAGIC    0x00584656u            /* "VFX\0" */
#define ABI          1u
#define APP_MAX      0x1E0u
#define DESC_MAX     0x1F0u
#define CHUNK_MAX    0x1F0u
#define NFACT_MAX    11u                    /* the firmware refuses 12 or more blocks */

/* spec block (gate 0 .. reverb 8) -> GP-50 block; 0xFF = not accepted (wah) */
static const u8 spec_to_fw[9] = {0, 1, 0xFF, 2, 3, 5, 6, 7, 8};
#define FW_ACCEPTED  0x1EFu                 /* GP-50 blocks 0,1,2,3,5,6,7,8 */

/* status codes, spec/08 */
enum { ST_OK = 0, ST_NO_SLOT = 1, ST_TOO_LARGE = 2, ST_FORMAT = 3, ST_CRC = 4, ST_TARGET = 5,
       ST_BLOCK = 6, ST_WRITE = 7, ST_RECORD = 8 };

typedef struct {
    u32 id;
    u8 slot, fw_block;
    u16 index;                              /* position in the DSP list of the block */
    const u8 *module;
    const u8 *app;
    u16 app_size, pad;
} entry_t;

typedef struct {                            /* follows the header copy, inside the same allocation */
    u32 magic;                              /* 'VFXL' when the lists were extended */
    u32 count;
    entry_t e[NSLOTS];
    u32 map[NSLOTS];                        /* flash address of each slot, fixed until power-off; 0 = none */
} state_t;
#define STATE_MAGIC  0x4C584656u

/* The "missing effect" module: no code, both entries return at once, so the block passes the signal. */
void vfx_nop(void) {}
const struct { u32 code_off, code_size, data_off, data_size; void (*init)(void), (*process)(void); }
    vfx_missing_module = {0, 0, 0, 0, vfx_nop, vfx_nop};

static inline u32 rd16(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8; }
static inline u32 rd32(const u8 *p) { return rd16(p) | rd16(p + 2) << 16; }
static inline void wr16(u8 *p, u32 v) { p[0] = (u8)v; p[1] = (u8)(v >> 8); }

static int within(u32 off, u32 size, u32 limit) { return off <= limit && size <= limit - off; }

static u32 crc32_container(const u8 *c, u32 n)  /* zlib CRC32 with bytes 0x0C..0x0F taken as zero */
{
    u32 crc = 0xFFFFFFFFu;
    for (u32 i = 0; i < n; i++) {
        crc ^= (i - 0x0Cu < 4u) ? 0u : c[i];
        for (int k = 0; k < 8; k++)
            crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
    }
    return ~crc;
}

static int is_blank(u32 a, u32 n)
{
    const u32 *w = (const u32 *)a;
    for (n /= 4u; n; n--) if (*w++ != 0xFFFFFFFFu) return 0;
    return 1;
}

static int all_words(u32 a, u32 n, u32 v)
{
    const u32 *w = (const u32 *)a;
    for (n /= 4u; n; n--) if (*w++ != v) return 0;
    return 1;
}
static int no_data(u32 a, u32 n)          /* every sector all FF or all 00 */
{
    for (; n; n -= SECTOR, a += SECTOR) if (!all_words(a, SECTOR, 0xFFFFFFFFu) && !all_words(a, SECTOR, 0u)) return 0;
    return 1;
}

/* Copied to RAM (the stack) and run there. The factory routine gives up after about 1 ms and returns to code in a flash
 * that is still busy. This one enters manual mode, erases 4 KB, waits for the controller to finish, checks the status
 * and only then goes back to flash. */
__asm__(".syntax unified\n.section .text.ram_erase,\"ax\"\n.thumb\n.balign 4\n.global ram_erase\n.global ram_erase_end\nram_erase:\n"
    "push {r4-r7,lr}\n mov r4,r0\n mrs r6,PRIMASK\n cpsid i\n"
    "movw r3,#0x0415\n movt r3,#0x2000\n blx r3\n"
    "movs r0,#1\n mov r1,r4\n mov.w r2,#0x1000\n movw r3,#0x04D1\n movt r3,#0x2000\n blx r3\n"
    "mov r5,r0\n movw r4,#1500\n movw r7,#0x02C5\n movt r7,#0x2000\n cbz r5,3f\n"
    "1: movs r0,#30\n blx r7\n cbz r0,2f\n subs r4,#1\n bne 1b\n b 3f\n"
    "2: movs r0,#30\n movw r3,#0x0685\n movt r3,#0x2000\n blx r3\n mov r5,r0\n cmp r5,#0\n beq 3f\n subs r4,#1\n bgt 1b\n"
    "3: movw r3,#0x03ED\n movt r3,#0x2000\n blx r3\n dsb\n isb\n msr PRIMASK,r6\n mov r0,r5\n pop {r4-r7,pc}\n"
    ".balign 4\nram_erase_end:\n.text\n");
extern const u32 ram_erase[], ram_erase_end[];
static int __attribute__((noinline)) erase_sector(u32 a)
{
    u32 code[40], n = (u32)(ram_erase_end - ram_erase);
    if (n > 40u) return -1;
    for (u32 i = 0; i < n; i++) ((volatile u32 *)code)[i] = ram_erase[i];
    __asm__ volatile("dsb\n isb" ::: "memory");
    int r = ((int (*)(u32))((u32)code | 1u))(a);
    __asm__ volatile("" :: "r"(code) : "memory");             /* keeps code[] alive: without this gcc frees the stack before the call */
    return r;
}

/* A 16 KB piece is a slot if it holds a VFX already or has no data at all. Unknown data never becomes a slot. */
static void find_slots(u32 *map)
{
    u32 n = 0;
    for (u32 i = 0; i < NSLOTS; i++) map[i] = 0;
    for (u32 a = AREA_START; a + SLOT_SIZE <= AREA_END && n < NSLOTS; a += SLOT_SIZE) {
        const u8 *c = (const u8 *)a;
        if ((rd32(c) == HDR_MAGIC && rd16(c + 4) == 5u) || no_data(a, SLOT_SIZE)) map[n++] = a;
    }
}

/* Checks one slot, in the order of spec/10. Fills *e on success. Trusts no field before its limit. */
static int check_slot(const u32 *map, u32 s, entry_t *e)
{
    static const char target[16] = "gp50";
    const u8 *c = (const u8 *)map[s];
    if (!c) return ST_NO_SLOT;
    if (rd32(c) != HDR_MAGIC || rd16(c + 4) != 5u) return ST_FORMAT;
    u32 hs = rd16(c + 6), total = rd32(c + 8);
    if (hs < 0x40u || (hs & 3u) || total < hs + 0x1Cu || (total & 3u)) return ST_FORMAT;
    if (total > SLOT_SIZE) return ST_TOO_LARGE;
    for (u32 i = 0; i < 16; i++)
        if (c[0x10 + i] != (u8)target[i]) return ST_TARGET;
    if (rd16(c + 0x20) != ABI) return ST_TARGET;
    u32 sb = c[0x22];
    if (sb > 8u || spec_to_fw[sb] == 0xFFu || c[0x23] != 0u) return ST_BLOCK;
    u32 fb = spec_to_fw[sb];
    if (crc32_container(c, total) != rd32(c + 0x0C)) return ST_CRC;

    const u8 *rec = c + hs;
    u32 rlen = total - hs;
    if (rec[0] != fb || rec[1] | rec[2] | rec[3]) return ST_RECORD;
    u32 ao = rd32(rec + 4), as = rd32(rec + 8), mo = rd32(rec + 0x0C), ms = rd32(rec + 0x10);
    u32 dof = rd32(rec + 0x14), ds = rd32(rec + 0x18);
    if (!within(ao, as, rlen) || !within(mo, ms, rlen) || !within(dof, ds, rlen)) return ST_RECORD;
    if (as < 16u || as > APP_MAX || ds > DESC_MAX || ms < 0x18u) return ST_RECORD;
    if ((ao | mo) & 3u) return ST_RECORD;
    u32 id = rd32(c + 0x24);
    /* Factory ids are all below 0x10000000 (largest 0x0F000000), and the app keeps 0xFFFFFF00 and up for its
     * own records ("missing"): refusing both ranges means an installed effect can never repeat a factory id,
     * which the DSP could not check otherwise (the factory ids live in the app's flash). */
    if (id < 0x10000000u || id >= 0xFFFFFF00u) return ST_RECORD;
    if (rd32(rec + ao) != id) return ST_RECORD;

    const u8 *m = rec + mo;
    u32 co = rd32(m), cs = rd32(m + 4), dsz = rd32(m + 0x0C), ini = rd32(m + 0x10), prc = rd32(m + 0x14);
    if (!within(co, cs, ms) || dsz != 0u) return ST_RECORD;
    const u32 *win = WIN_TABLE[2u * fb];
    if (cs > win[1]) return ST_TOO_LARGE;
    if (!(ini & 1u) || !(prc & 1u) || (ini & ~1u) - win[0] >= cs || (prc & ~1u) - win[0] >= cs) return ST_RECORD;

    e->id = id; e->slot = (u8)s; e->fw_block = (u8)fb; e->index = 0;
    e->module = m; e->app = rec + ao; e->app_size = (u16)as; e->pad = 0;
    return ST_OK;
}

static void build_lists(void)
{
    u8 *old = *LIB_GLOBAL;
    if (!old) return;
    u32 nb = old[0x13];
    if (nb > NFACT_MAX) return;

    entry_t tmp[NSLOTS];
    u32 map[NSLOTS];
    find_slots(map);
    u32 n = 0;
    for (u32 s = 0; s < NSLOTS; s++) {
        entry_t e;
        if (check_slot(map, s, &e) != ST_OK || e.fw_block >= nb) continue;
        int dup = 0;
        for (u32 i = 0; i < n; i++)
            if (tmp[i].fw_block == e.fw_block && tmp[i].id == e.id) dup = 1;   /* the earlier slot wins */
        if (!dup) tmp[n++] = e;
    }
    for (u32 i = 1; i < n; i++) {           /* insertion sort by (block, id); stable */
        entry_t k = tmp[i];
        u32 j = i;
        while (j && (tmp[j - 1].fw_block > k.fw_block ||
                     (tmp[j - 1].fw_block == k.fw_block && tmp[j - 1].id > k.id))) {
            tmp[j] = tmp[j - 1];
            j--;
        }
        tmp[j] = k;
    }

    u32 hsize = 0x14u + 4u * nb;
    u8 *hdr = fw_malloc(hsize + sizeof(state_t));
    if (!hdr) return;
    for (u32 i = 0; i < hsize; i++) hdr[i] = old[i];
    state_t *st = (state_t *)(hdr + hsize);  /* hsize is a multiple of 4 */

    for (u32 b = 0; b < nb; b++) {
        if (!(FW_ACCEPTED >> b & 1u)) continue;
        const u32 *v = *(u32 **)(old + 0x14u + 4u * b);
        u32 cnt = v[0], add = 0;
        for (u32 i = 0; i < n; i++) add += tmp[i].fw_block == b;
        u32 *nv = fw_malloc(4u * (cnt + add + 2u));
        if (!nv) return;                    /* nothing switched yet: factory lists stay */
        for (u32 i = 0; i < cnt; i++) nv[1 + i] = v[1 + i];
        u32 k = cnt;
        for (u32 i = 0; i < n; i++)
            if (tmp[i].fw_block == b) { tmp[i].index = (u16)k; nv[1 + k++] = (u32)tmp[i].module; }
        nv[1 + k++] = (u32)&vfx_missing_module;
        nv[0] = k;
        *(u32 **)(hdr + 0x14u + 4u * b) = nv;
    }
    st->count = n;
    for (u32 i = 0; i < NSLOTS; i++) st->map[i] = map[i];
    for (u32 i = 0; i < n; i++) st->e[i] = tmp[i];
    st->magic = STATE_MAGIC;
    *LIB_GLOBAL = hdr;                      /* one store, last */
}

int vfx_dsp_boot(u32 base)
{
    int r = fw_lib_load(base);
    if (r == 0) build_lists();
    return r;
}

static const state_t *state(void)
{
    const u8 *h = *LIB_GLOBAL;
    if (!h) return 0;
    const state_t *st = (const state_t *)(h + 0x14u + 4u * h[0x13]);
    return st->magic == STATE_MAGIC ? st : 0;  /* the factory copy is shorter: magic read past it is chance */
}

static void put_hex(u8 *o, u32 v, u32 n) { while (n--) { *o++ = (u8)"0123456789ABCDEF"[v >> (4u * n) & 15u]; } }

/* Made-up header for a slot that does not exist, so its "name" shows the flash. Slots 8..4: map from 0x6C000 up,
 * 1 bit per 4 KB sector (1 = no data), 88 sectors per slot; slots 3..1: samples of the data. */
static void describe_flash(u32 s, u8 *h)
{
    static const u32 where[3] = {0x6C000u, 0x80000u, 0xC0000u};
    for (u32 i = 0; i < 0x40u; i++) h[i] = 0;
    h[0] = 'V'; h[1] = 'F'; h[2] = 'X'; h[0x22] = 6;
    if (s < 3u) {
        const u8 *p = (const u8 *)where[s];
        for (u32 i = 0; i < 4u; i++) h[0x24 + i] = p[0x800u + i];
        put_hex(h + 0x28, where[s], 5); h[0x2D] = ':';
        for (u32 i = 0; i < 8u; i++) put_hex(h + 0x2E + 2u * i, p[i], 2);
        return;
    }
    u32 a = AREA_START + (7u - s) * 88u * SECTOR;
    wr16(h + 0x24, a >> 12);
    for (u32 i = 0; i < 22u; i++) {
        u32 v = 0;
        for (u32 k = 0; k < 4u; k++, a += SECTOR) v = v << 1 | (u32)(a < 0x1D0000u && no_data(a, SECTOR));
        put_hex(h + 0x28 + i, v, 1);
    }
}

/* Link command 0x3000. p -> [cmd u16][len u16][data]; len counts from p. */
void vfx_cmd(const u8 *p, u32 len)
{
    u32 buf[0x200 / 4];
    u8 *r = (u8 *)buf;
    u8 *d = r + 4;
    u32 n = 3;                              /* reply data bytes */
    if (len < 6u) return;
    u32 dl = len - 4u;
    const u8 *a = p + 4;
    u32 sub = a[0], s = a[1];
    d[0] = (u8)sub; d[1] = ST_OK; d[2] = (u8)s;

    if (sub == 0u) {                        /* list: [00][n] -> [00][st][total][n] entry */
        const state_t *st = state();
        u32 total = st ? st->count : 0u;
        d[1] = st ? ST_OK : 1u;
        d[2] = (u8)total; d[3] = (u8)s; n = 4;
        if (st && s < total) {
            const entry_t *e = &st->e[s];
            d[4] = e->slot; d[5] = e->fw_block; wr16(d + 6, e->index); wr16(d + 8, e->app_size);
            for (u32 i = 0; i < e->app_size; i++) d[10 + i] = e->app[i];
            n = 10u + e->app_size;
        }
    } else if (sub == 4u && s < NSLOTS && state() && !state()->map[s] && dl >= 10u && rd32(a + 4) == 0u && rd16(a + 8) == 0x40u) {
        d[3] = 0; describe_flash(s, d + 4); n = 4u + 0x40u;
    } else if (s >= NSLOTS || !state() || !state()->map[s]) {
        d[1] = ST_NO_SLOT;
    } else if (sub == 1u) {                 /* erase one sector: [01][slot][sector] */
        u32 sec = dl > 2u ? a[2] : 0xFFu;
        if (sec >= SLOT_SIZE / SECTOR) d[1] = ST_NO_SLOT;
        else {
            /* The firmware's own callers ignore the return value of the erase and program routines (on the pedal
             * the erase returns non-zero although the sector is erased: measured 2026-12-05), so success is judged
             * by reading the flash back, which is memory-mapped. */
            /* a blank sector is ready, a zeroed one is erased, one with data is refused */
            u32 e = state()->map[s] + sec * SECTOR;
            if (all_words(e, SECTOR, 0u)) (void)erase_sector(e);
            if (!is_blank(e, SECTOR)) d[1] = ST_WRITE;
        }
    } else if (sub == 2u) {                 /* write: [02][slot][0 0][off u32][data] */
        if (dl < 9u) { d[1] = ST_FORMAT; goto out; }
        u32 off = rd32(a + 4), cnt = dl - 8u;
        if (cnt > CHUNK_MAX || !within(off, cnt, SLOT_SIZE)) d[1] = ST_TOO_LARGE;
        else {
            u32 at = state()->map[s] + off;
            if (!is_blank(at & ~3u, (cnt + 3u) & ~3u)) { d[1] = ST_WRITE; goto out; }
            (void)fw_program(FLASH_DEV, at, a + 8, cnt);       /* return value unreliable, see erase: read back */
            const u8 *f = (const u8 *)at;
            for (u32 i = 0; i < cnt; i++)
                if (f[i] != a[8 + i]) { d[1] = ST_WRITE; break; }
        }
    } else if (sub == 3u) {                 /* check: [03][slot] -> spec/08 status */
        entry_t e;
        d[1] = (u8)check_slot(state()->map, s, &e);
    } else if (sub == 4u) {                 /* read: [04][slot][0 0][off u32][n u16] */
        if (dl < 10u) { d[1] = ST_FORMAT; goto out; }
        u32 off = rd32(a + 4), cnt = rd16(a + 8);
        if (cnt > CHUNK_MAX || !within(off, cnt, SLOT_SIZE)) { d[1] = ST_TOO_LARGE; goto out; }
        const u8 *src = (const u8 *)state()->map[s] + off;
        d[3] = 0;
        u32 z = all_words(state()->map[s], SECTOR, 0u);              /* zeroed = free: shown as blank */
        for (u32 i = 0; i < cnt; i++) d[4 + i] = z ? 0xFFu : src[i];
        n = 4u + cnt;
    } else {
        d[1] = ST_FORMAT;
    }
out:
    wr16(r, CMD);
    wr16(r + 2, 4u + n);
    fw_reply(r, 4u + n);
}
