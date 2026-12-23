#!/usr/bin/env python3
"""Emulate the patched DSP firmware of GP-50 V1.1.0 around the VFX hooks (Unicorn). No pedal.

Usage: python3 emu_dsp_vfx.py sec_63_vfx.bin sec_67.bin dsp_ram_dir

Runs the firmware's own code for: the library load (FUN_00005274, through the patched call), module selection
and copy (FUN_00005328), and the link dispatcher (FUN_00006448, CRC-8 and group table). Stubbed in Python:
malloc (bump allocator over the firmware heap 0x20003AE8-0x20004AE8), flash erase/program (on the emulated
flash), and the reply sender FUN_00008D10 (captured). Not modelled: interrupts, the audio loop, timing, caches.
"""
import struct, sys, zlib
from pathlib import Path
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_CODE, UcError
from unicorn.arm_const import *

sys.path.insert(0, str(Path(__file__).resolve().parent))
import make_vfx_gp50 as mk

LIB_GLOBAL, WIN_TABLE = 0x20001750, 0x200016F8
HEAP0, HEAP1 = 0x20003AE8, 0x20004AE8
F_MALLOC, F_ERASE, F_PROG, F_REPLY = 0x4634, 0x7B30, 0x7B6C, 0x8D10
F_SELECT, F_DISPATCH, F_CALLER = 0x5328, 0x6448, 0x65D0
SLOT_BASE, SLOT_SIZE = 0x6C000, 0x4000    # the emulated flash is blank, so the 8 slots are the first 8 pieces
FLASH_RET = 7             # what the real erase returns on the pedal; the patch must not trust it
RET = 0x0001FFF0          # unmapped-code stop address (thumb)
SCRATCH = 0x20006000      # test buffers (above the stack top 0x20005AE8; free in this emulation only)

fails = 0


def check(cond, what):
    global fails
    print(('ok   ' if cond else 'FAIL ') + what)
    fails += not cond


class Emu:
    def __init__(self, sec63, sec67, ramdir):
        mu = self.mu = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        mu.mem_map(0, 0x200000)
        mu.mem_write(0, b'\xff' * 0x200000)
        mu.mem_write(0x4000, sec63)
        mu.mem_write(0x14000, sec67)
        mu.mem_map(0x10000000, 0x20000)
        mu.mem_map(0x20000000, 0x8000)
        mu.mem_map(0x28000000, 0x10000)
        for f in Path(ramdir).glob('ram_*.bin'):
            mu.mem_write(int(f.stem[4:], 16), f.read_bytes())
        self.heap = HEAP0
        self.replies = []
        mu.hook_add(UC_HOOK_CODE, self.stub, begin=0, end=0x20000)

    def ret(self, val):
        mu = self.mu
        mu.reg_write(UC_ARM_REG_R0, val & 0xFFFFFFFF)
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    def stub(self, mu, addr, size, _):
        r = lambda n: mu.reg_read(getattr(unicorn_regs, f'UC_ARM_REG_R{n}'))
        if addr == F_MALLOC:
            n = (r(0) + 7) & ~7
            if self.heap + n > HEAP1:
                self.ret(0); return
            p, self.heap = self.heap, self.heap + n
            self.ret(p)
        elif addr == F_ERASE:
            a = r(1)
            assert r(0) == 0x20001EF4 and a % 0x1000 == 0, hex(a)
            mu.mem_write(a, b'\xff' * 0x1000); self.ret(FLASH_RET)   # the pedal returns non-zero although it erased (2026-12-05)
        elif addr == F_PROG:
            dev, a, src, n = r(0), r(1), r(2), r(3)
            assert dev == 0x20001EF4
            old = mu.mem_read(a, n); new = mu.mem_read(src, n)
            mu.mem_write(a, bytes(x & y for x, y in zip(old, new))); self.ret(FLASH_RET)   # NOR: only clears bits
        elif addr == F_REPLY:
            self.replies.append(bytes(mu.mem_read(r(0), r(1)))); self.ret(0)
        elif addr == RET & ~1:
            mu.emu_stop()

    def call(self, fn, *args, sp=0x20005AE8):
        mu = self.mu
        for i, a in enumerate(args):
            mu.reg_write(getattr(unicorn_regs, f'UC_ARM_REG_R{i}'), a)
        mu.reg_write(UC_ARM_REG_SP, sp)
        mu.reg_write(UC_ARM_REG_LR, RET | 1)
        mu.emu_start(fn | 1, RET, count=50_000_000)
        return mu.reg_read(UC_ARM_REG_R0)

    def u32(self, a): return struct.unpack('<I', self.mu.mem_read(a, 4))[0]


import unicorn.arm_const as unicorn_regs
RET_STOP = RET


def crc8(p):
    c = 0
    for b in p:
        c ^= b
        for _ in range(8): c = ((c << 1) ^ 7) & 0xFF if c & 0x80 else (c << 1) & 0xFF
    return c


def frame(cmd, data):
    payload = struct.pack('<HH', cmd, 4 + len(data)) + data
    return bytes([crc8(payload)]) + struct.pack('<HB', 4 + len(payload), 1) + payload


def main():
    sec63, sec67 = Path(sys.argv[1]).read_bytes(), Path(sys.argv[2]).read_bytes()
    e = Emu(sec63, sec67, sys.argv[3])
    mu = e.mu
    # slots: 0 mod 0x7F000005, 1 same id (dup, skipped), 2 bad CRC, 3 mod 0x7F000002 (sorts first), 4 delay
    c0 = mk.container(0x7F000005, 6, 'ModB', 0x55)
    c1 = mk.container(0x7F000005, 6, 'ModDup', 0x66)
    c2 = bytearray(mk.container(0x7F000009, 6, 'BadCrc', 0x11)); c2[-1] ^= 1
    c3 = mk.container(0x7F000002, 6, 'ModA', 0x44)
    c4 = mk.container(0x7F000001, 7, 'Dly', 0x33)
    c5 = mk.container(0x7F000003, 6, 'Other', 0x22, target='gp5')
    for i, c in enumerate((c0, c1, bytes(c2), c3, c4, c5)):
        mu.mem_write(SLOT_BASE + i * SLOT_SIZE, bytes(c))

    print('-- boot: FUN_000065d0 (patched call) --')
    r = e.call(F_CALLER)
    check(r == 0, f'FUN_000065d0 returns 0 ({r:#x})')
    hdr = e.u32(LIB_GLOBAL)
    nb = mu.mem_read(hdr + 0x13, 1)[0]
    check(nb == 11, f'block count {nb}')
    factory = [1, 12, 10, 32, 1, 5, 11, 10, 10, 1, 2]
    expect_add = {6: 2, 7: 1}
    for b in range(nb):
        v = e.u32(hdr + 0x14 + 4 * b)
        n = e.u32(v)
        want = factory[b] + (expect_add.get(b, 0) + 1 if b in (0, 1, 2, 3, 5, 6, 7, 8) else 0)
        check(n == want, f'block {b}: {n} modules (want {want})')
    st = hdr + 0x14 + 4 * nb
    check(e.u32(st) == 0x4C584656 and e.u32(st + 4) == 3, f'state: magic ok, {e.u32(st + 4)} entries')
    check(e.heap - HEAP0 < 0xE00, f'heap used {e.heap - HEAP0:#x} bytes of 0x1000')

    print('-- selection through FUN_00005328 --')
    win6 = e.u32(WIN_TABLE + 8 * 6)
    base6 = e.u32(win6)
    vec6 = e.u32(hdr + 0x14 + 24)
    for idx, marker, name in ((11, 0x44, 'ModA (lower id first)'), (12, 0x55, 'ModB')):
        e.call(F_SELECT, 6, idx, win6)
        m = e.u32(0x200028A8 + 24)
        check(m == e.u32(vec6 + 4 + 4 * idx), f'index {idx}: current module pointer set')
        buf = SCRATCH
        mu.mem_write(buf, bytes(8))
        e.call(e.u32(m + 0x10) & ~1, 0x20001BF4 + 0x1A0 + 32 * 6, SCRATCH + 0x100)   # init
        e.call(e.u32(m + 0x14) & ~1, buf, 64)                                          # process
        check(mu.mem_read(buf, 1)[0] == marker, f'index {idx} {name}: process ran from window {base6:#x}')
    e.call(F_SELECT, 6, 13, win6)
    m = e.u32(0x200028A8 + 24)
    mu.mem_write(SCRATCH, b'\x12\x34\x56\x78')
    e.call(e.u32(m + 0x10) & ~1, 0, 0)
    e.call(e.u32(m + 0x14) & ~1, SCRATCH, 64)
    check(bytes(mu.mem_read(SCRATCH, 4)) == b'\x12\x34\x56\x78', 'index 13 (missing): buffer unchanged, signal passes')
    e.call(F_SELECT, 6, 3, win6)
    check(e.u32(0x200028A8 + 24) == e.u32(vec6 + 4 + 12), 'factory index 3 still selects its module')

    def cmd(data):
        e.replies.clear()
        f = frame(0x3000, data)
        mu.mem_write(SCRATCH + 0x400, f)
        e.call(F_DISPATCH, SCRATCH + 0x400, len(f))
        assert len(e.replies) == 1, e.replies
        rep = e.replies[0]
        c, ln = struct.unpack_from('<HH', rep)
        assert c == 0x3000 and ln == len(rep), rep.hex()
        return rep[4:]

    print('-- link command 0x3000 through the dispatcher --')
    for n, (eid, blk, idx) in enumerate(((0x7F000002, 6, 11), (0x7F000005, 6, 12), (0x7F000001, 7, 10))):
        d = cmd(bytes([0, n]))
        alen = struct.unpack_from('<H', d, 8)[0]
        rec_id = struct.unpack_from('<I', d, 10)[0]
        check(d[:4] == bytes([0, 0, 3, n]) and d[5] == blk and struct.unpack_from('<H', d, 6)[0] == idx
              and rec_id == eid and len(d) == 10 + alen, f'list {n}: block {d[5]} index {idx} id {rec_id:#x}')
    d = cmd(bytes([0, 3]))
    check(d == bytes([0, 0, 3, 3]), 'list past the end: header only')
    check(cmd(bytes([3, 2]))[1] == 4, 'check slot 2: wrong CRC (4)')
    check(cmd(bytes([3, 5]))[1] == 5, 'check slot 5: other target (5)')
    check(cmd(bytes([3, 6]))[1] == 3, 'check slot 6: empty -> format (3)')
    check(cmd(bytes([1, 9, 0]))[1] == 1, 'erase slot 9: no such slot (1)')

    print('-- install into slot 6 by parts, then check and read --')
    new = mk.container(0x7F000010, 8, 'Verb', 0x21)
    for sec in range((len(new) + 0xFFF) // 0x1000):
        check(cmd(bytes([1, 6, sec]))[1] == 0, f'erase slot 6 sector {sec}')
    for off in range(0, len(new), 0x1C0):
        part = new[off:off + 0x1C0]
        check(cmd(bytes([2, 6, 0, 0]) + struct.pack('<I', off) + part)[1] == 0, f'write {len(part)} bytes at {off:#x}')
    check(cmd(bytes([3, 6]))[1] == 0, 'check slot 6: valid (0)')
    d = cmd(bytes([4, 6, 0, 0]) + struct.pack('<IH', 0, 0x40))
    check(d[:4] == bytes([4, 0, 6, 0]) and d[4:] == new[:0x40], 'read the 64-byte header back')
    check(cmd(bytes([2, 6, 0, 0]) + struct.pack('<I', 0xFFF0) + bytes(0x20))[1] == 2, 'write past the slot: refused (2)')

    print('-- second boot sees slot 6 --')
    e2 = Emu(sec63, sec67, sys.argv[3])
    e2.mu.mem_write(0, bytes(mu.mem_read(0, 0x200000)))
    e2.mu.mem_write(0x4000, sec63)
    e2.call(F_CALLER)
    h2 = e2.u32(LIB_GLOBAL)
    check(e2.u32(e2.u32(h2 + 0x14 + 32)) == 10 + 2, 'reverb block: 10 factory + Verb + missing')

    print('-- edge cases --')
    big = mk.container(0x7F000020, 6, 'Big', 0x10, pad=0x2000)   # code 0x2008 > MOD window 0x2000
    e2.mu.mem_write(SLOT_BASE + 7 * SLOT_SIZE, bytes(big))
    e2.replies.clear()
    f = frame(0x3000, bytes([3, 7])); e2.mu.mem_write(SCRATCH + 0x400, f); e2.call(F_DISPATCH, SCRATCH + 0x400, len(f))
    check(e2.replies[0][5] == 2, 'module larger than its window: too large (2)')
    for bad_id in (0x0B000001, 0xFFFFFFFE):
        e2.mu.mem_write(SLOT_BASE + 7 * SLOT_SIZE, mk.container(bad_id, 6, 'Id', 0x10))
        e2.replies.clear()
        e2.mu.mem_write(SCRATCH + 0x400, f); e2.call(F_DISPATCH, SCRATCH + 0x400, len(f))
        check(e2.replies[0][5] == 8, f'id {bad_id:#x} in a reserved range: refused (8)')
    e3 = Emu(sec63, sec67, sys.argv[3])
    check(e3.call(F_CALLER) == 0, 'boot with no slot: returns 0')
    h3 = e3.u32(LIB_GLOBAL)
    check(e3.u32(e3.u32(h3 + 0x14 + 24)) == 11 + 1 and e3.u32(e3.u32(h3 + 0x14 + 16)) == 1,
          'no slot: MOD 11 + missing, CAB unchanged')
    print('FAILED' if fails else 'all passed', f'({fails} failures)')
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
