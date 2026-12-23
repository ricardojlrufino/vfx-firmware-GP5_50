#!/usr/bin/env python3
"""Emulate slot search, sector erase and install with a model of the DSP flash controller (Unicorn). No pedal.

Usage: python3 emu_dsp_flash.py sec_63_vfx.bin sec_67.bin dsp_ram_dir

emu_dsp_vfx.py stubs the erase. Here the RAM routines run for real against a small model of the controller (0x40050000):
after an erase command the flash stays busy for a number of status reads, and code fetched from flash meanwhile is counted
as a violation (on the pedal it would be a hang). The model was inferred from the firmware's own routines, not from a
data sheet: it reproduces the logic of the wait, not real times.
"""
import random, struct, sys
from pathlib import Path
from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE
from unicorn.arm_const import UC_ARM_REG_PRIMASK

sys.path.insert(0, str(Path(__file__).resolve().parent))
import emu_dsp_vfx as E, make_vfx_gp50 as mk

START, END, SIZE, REG = 0x6C000, 0x114000, 0x4000, 0x40050000
FACTORY_ERASE = 0x200001F0      # the RAM routine behind fw_erase
S63, S67 = Path(sys.argv[1]).read_bytes(), Path(sys.argv[2]).read_bytes()


def pedal(area, busy=300, boot=True):
    e = E.Emu(S63, S67, sys.argv[3])
    mu = e.mu
    mu.mem_map(REG, 0x1000)
    mu.mem_write(START, bytes(area))
    e.busy = e.violations = e.factory = e.flag = e.pending = 0
    e.erased = []

    def write(m, _t, a, _n, v, _):
        o = a - REG
        if o == 0x24:
            e.flag = 0
        elif o == 0xC:
            c = v >> 24
            if c == 0x20:                       # sector erase
                x = struct.unpack('<I', m.mem_read(REG, 4))[0] & 0xFFF000
                e.erased.append(x)
                m.mem_write(x, b'\xff' * 4096)
                e.busy, e.flag = busy, 1
            elif c == 5:                        # read status: answers when the erase ends
                e.pending, e.flag = 1, 0
            else:
                e.flag = 1

    def read(m, _t, a, _n, _v, _):
        if a - REG == 0x24:
            if e.busy:
                e.busy -= 1
            if e.pending and not e.busy:
                e.pending, e.flag = 0, 1
            m.mem_write(a, struct.pack('<I', e.flag))

    def fetch(_m, _a, _n, _):
        e.violations += bool(e.busy)

    def factory(_m, _a, _n, _):
        e.factory += 1

    mu.hook_add(UC_HOOK_MEM_WRITE, write, begin=REG, end=REG + 0x2F)
    mu.hook_add(UC_HOOK_MEM_READ, read, begin=REG, end=REG + 0x2F)
    mu.hook_add(UC_HOOK_CODE, fetch, begin=0x4000, end=0x1FFFF)
    mu.hook_add(UC_HOOK_CODE, factory, begin=E.F_ERASE, end=E.F_ERASE + 1)
    if boot:
        E.check(e.call(E.F_CALLER) == 0, 'boots')
    return e


def cmd(e, data):
    e.replies.clear()
    f = E.frame(0x3000, data)
    e.mu.mem_write(E.SCRATCH + 0x400, f)
    e.call(E.F_DISPATCH, E.SCRATCH + 0x400, len(f))
    return e.replies[0][4:]


def head(e, s):
    return cmd(e, bytes([4, s, 0, 0]) + struct.pack('<IH', 0, 0x40))[4:8]


def install(e, s, c):
    for k in range((len(c) + 0xFFF) // 0x1000):
        st = cmd(e, bytes([1, s, k]))[1]
        if st:
            return st
    for o in range(0, len(c), 0x1C0):
        st = cmd(e, bytes([2, s, 0, 0]) + struct.pack('<I', o) + c[o:o + 0x1C0])[1]
        if st:
            return st
    return cmd(e, bytes([3, s]))[1]


def flash(e):
    return bytes(e.mu.mem_read(START, END - START))


def modules(e, b):
    return e.u32(e.u32(e.u32(E.LIB_GLOBAL) + 0x14 + 4 * b))


def main():
    check = E.check
    print('-- the factory erase routine on the same model --')
    e = pedal(bytes(END - START), boot=False)
    e.mu.mem_write(E.SCRATCH, struct.pack('<III', 0x80000, 0x1000, 1))
    r = e.call(FACTORY_ERASE, E.SCRATCH)
    check(r != 0 and e.busy > 0, f'returns an error ({r:#x}) while the flash is still busy')

    print('-- zeroed, blank and used pieces --')
    a = bytearray(random.Random(2).randbytes(END - START))
    free = [2, 5, 6, 21, 40]
    for k in free + [8]:
        a[k * SIZE:(k + 1) * SIZE] = bytes(SIZE)
    a[6 * SIZE:6 * SIZE + 4096] = b'\xff' * 4096        # a mix of 00 and FF sectors is free too
    a[9 * SIZE - 1] = 1                                 # one byte of data: piece 8 is not free
    a = bytes(a)
    e = pedal(a)
    check([head(e, s) for s in range(8)] == [b'\xff' * 4] * 5 + [b'VFX\0'] * 3, '5 free slots, 3 show the flash map')
    check(flash(e) == a, 'boot and reads change nothing')
    effects = [bytes(mk.container(0x7F000010 + i, 6, f'Mod{i}', 0x40 + i, pad=0x1000 if i == 3 else 0)) for i in range(5)]
    check([install(e, i, c) for i, c in enumerate(effects)] == [0] * 5, '5 effects installed, one over 4 KB')
    want, sectors = bytearray(a), []
    for k, c in zip(free, effects):
        n = -(-len(c) // 4096) * 4096
        sectors += [START + k * SIZE + o for o in range(0, n, 4096) if a[k * SIZE + o] == 0]
        want[k * SIZE:k * SIZE + n] = c.ljust(n, b'\xff')
    check(flash(e) == want, 'only the chosen sectors changed')
    check(e.erased == sectors, f'only zeroed sectors were erased ({len(sectors)})')
    check(e.violations == 0 and e.factory == 0, 'no code fetched from a busy flash; factory routine not used')
    check(e.mu.reg_read(UC_ARM_REG_PRIMASK) == 0, 'interrupts enabled again')
    check(install(e, 0, effects[1]) == 7 and install(e, 5, effects[0]) == 1 and flash(e) == want,
          'overwriting, or a slot that does not exist: refused, flash unchanged')

    print('-- next boot --')
    e = pedal(want)
    check(modules(e, 6) == 11 + 5 + 1 and [head(e, s) for s in range(5)] == [b'VFX\0'] * 5, 'the 5 effects are in MOD')
    check(e.heap - E.HEAP0 < 0xE00, f'heap used {e.heap - E.HEAP0:#x} bytes of 0x1000')

    print('-- slow flash --')
    e = pedal(bytes(END - START), busy=2000)
    check(install(e, 0, effects[0]) == 0 and e.violations == 0, 'waits and installs')
    print('FAILED' if E.fails else 'all passed', f'({E.fails} failures)')
    sys.exit(1 if E.fails else 0)


if __name__ == '__main__':
    main()
