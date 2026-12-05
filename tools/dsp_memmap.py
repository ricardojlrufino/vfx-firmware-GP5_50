#!/usr/bin/env python3
"""Memory map of the GP-50 DSP per effect block/module (Unicorn, no pedal).

Usage: python3 dsp_memmap.py sec_63.bin sec_67.bin dsp_ram_dir [slot_dir_for_vfx]

Boots the library (FUN_000065d0 -> FUN_00005274, malloc traced), then for every block and module index runs
FUN_00005328 (select: copies code/data into the block window), the module init (+0x10) and process (+0x14, 64
samples of zeros) while recording RAM reads/writes. Reports: heap use at boot, per-block window geometry, and
per-module bytes touched outside the block window and the stack. Not modelled: interrupts, audio loop, timing.
"""
import os, random, struct, sys
from pathlib import Path
from unicorn import UC_HOOK_MEM_UNMAPPED, UC_HOOK_MEM_WRITE, UC_HOOK_MEM_READ, UcError
sys.path.insert(0, str(Path(__file__).resolve().parent))
import emu_dsp_vfx as E

RAMS = ((0x10000000, 0x10020000), (0x20000000, 0x20008000), (0x28000000, 0x28010000))


def inram(a): return any(lo <= a < hi for lo, hi in RAMS)
STACK_LO, STACK_HI = 0x20005000, 0x20005AE8


class Tracer(E.Emu):
    def __init__(self, *a):
        super().__init__(*a)
        self.mallocs = []
        self.w = set(); self.r = set()
        self.on = False
        self.mu.hook_add(UC_HOOK_MEM_WRITE, self.mw)
        self.mu.hook_add(UC_HOOK_MEM_READ, self.mr)
        self.bad = []
        self.mu.hook_add(UC_HOOK_MEM_UNMAPPED, self.mu_bad)

    def mu_bad(self, mu, acc, addr, size, val, _):
        self.bad.append((addr, size)); return False

    def mw(self, mu, acc, addr, size, val, _):
        if self.on and inram(addr):
            self.w.update(range(addr, addr + size))

    def mr(self, mu, acc, addr, size, val, _):
        if self.on and inram(addr):
            self.r.update(range(addr, addr + size))

    def stub(self, mu, addr, size, _):
        if addr == E.F_MALLOC:               # firmware's own size rule (FUN_00004634): (n + 11) & ~7, header included
            n = mu.reg_read(E.unicorn_regs.UC_ARM_REG_R0)
            lr = mu.reg_read(E.UC_ARM_REG_LR)
            real = (n + 11) & ~7
            if self.heap + real > E.HEAP1:
                self.ret(0); return
            p, self.heap = self.heap, self.heap + real
            self.mallocs.append((n, lr & ~1, p, real))
            self.ret(p + 4)
            return
        super().stub(mu, addr, size, _)

    def call7(self, fn, args):
        """AAPCS call with up to 7 integer args (4 in registers, rest on the stack)."""
        mu = self.mu
        R = E.unicorn_regs
        sp = 0x20005AE8 - 16
        st = list(args[4:])
        sp -= 4 * len(st)
        for i, v in enumerate(st): mu.mem_write(sp + 4 * i, struct.pack('<I', v))
        for i, v in enumerate(args[:4]): mu.reg_write(getattr(R, f'UC_ARM_REG_R{i}'), v)
        mu.reg_write(E.UC_ARM_REG_SP, sp)
        mu.reg_write(E.UC_ARM_REG_LR, E.RET | 1)
        mu.emu_start(fn | 1, E.RET, count=20_000_000)


def ranges(s):
    out, it = [], sorted(s)
    for a in it:
        if out and a == out[-1][1]: out[-1][1] = a + 1
        else: out.append([a, a + 1])
    return out


def inside(a, regs): return any(lo <= a < hi for lo, hi in regs)


COMP = int(os.environ.get('COMP', '0'))   # block-10 module loaded into the companion window
NBLK = int(os.environ.get('NBLK', '1'))   # audio blocks of 64 frames per module (44.1 kHz: 689 blocks = 1 s)


def main():
    sec63, sec67, ramdir = Path(sys.argv[1]).read_bytes(), Path(sys.argv[2]).read_bytes(), sys.argv[3]
    e = Tracer(sec63, sec67, ramdir)
    mu = e.mu
    if len(sys.argv) > 4:                       # optional VFX slots (container files)
        for i, f in enumerate(sorted(Path(sys.argv[4]).glob('*'))):
            mu.mem_write(E.SLOT_BASE + i * E.SLOT_SIZE, f.read_bytes())
    print('== boot (library load) ==')
    e.call(E.F_CALLER)
    for n, lr, p, used in e.mallocs:
        print(f'  malloc({n:#x}) from {lr:#x}: {used:#x} bytes at {p:#010x}')
    used = e.heap - E.HEAP0
    print(f'  heap used {used:#x} of {E.HEAP1 - E.HEAP0:#x}; free {E.HEAP1 - e.heap:#x} ({E.HEAP1 - e.heap} bytes)')
    hdr = e.u32(E.LIB_GLOBAL)
    nb = mu.mem_read(hdr + 0x13, 1)[0]
    print(f'  library header {hdr:#010x}, {nb} blocks')

    print('\n== per block: window and modules ==')
    for b in range(nb):
        win = e.u32(E.WIN_TABLE + 8 * b)
        wins = struct.unpack('<4I', mu.mem_read(win, 16)) if win else (0,) * 4
        vec = e.u32(hdr + 0x14 + 4 * b)
        cnt = e.u32(vec)
        print(f'\nblock {b}: {cnt} modules, window dst={wins[0]:#x} size={wins[1]:#x} dst2={wins[2]:#x} size2={wins[3]:#x}')
        if b == nb - 1:
            print('  (last block: copied raw, no init/process)'); continue
        wregs = [(wins[0], wins[0] + wins[1])] + ([(wins[2], wins[2] + wins[3])] if wins[3] else [])
        ctx = 0x20001BF4 + 0x1A0 + 32 * b
        for idx in range(cnt):
            mod = e.u32(vec + 4 + 4 * idx)
            h = struct.unpack('<6I', mu.mem_read(mod, 24))
            e.call(E.F_SELECT, b, idx, win)
            m = e.u32(0x200028A8 + 4 * b)
            comp = e.u32(E.WIN_TABLE + 8 * b + 4)          # companion window (FUN_0000662c loads block 10 into it)
            cw = struct.unpack('<4I', mu.mem_read(comp, 16)) if comp else (0,) * 4
            wr = list(wregs)
            # the companion window is the tail of the main one: load it only when the module code ends before it
            # (block 8: code 0xd0 < 0x400; block 5: code 0xff4 overlaps its tail, so no companion can be in use)
            if cw[1] and h[1] <= cw[0] - wins[0]:
                e.call(E.F_SELECT, 10, COMP, comp)
                wr.append((cw[0], cw[0] + cw[1]))
            e.w.clear(); e.r.clear(); e.bad.clear(); e.on = True
            err = ''
            PAR, BEAT, ON, BUF = E.SCRATCH + 0x800, E.SCRATCH + 0x880, E.SCRATCH + 0x890, E.SCRATCH
            mu.mem_write(BUF, bytes(0x400))
            mu.mem_write(PAR, struct.pack('<16f', *[50.0] * 16))
            mu.mem_write(BEAT, struct.pack('<I', 500)); mu.mem_write(ON, b'\x01')
            try:
                e.call7(e.u32(m + 0x10) & ~1, (PAR, BEAT))
                rng = random.Random(1000 * b + idx)
                for k in range(NBLK):
                    if k % 50 == 0:                      # parameter sets: mid, min, max, then random 0..100
                        pv = [50.0] * 16 if k == 0 else [0.0] * 16 if k == 50 else [100.0] * 16 if k == 100 \
                            else [rng.uniform(0, 100) for _ in range(16)]
                        mu.mem_write(PAR, struct.pack('<16f', *pv))
                    mu.mem_write(BUF, struct.pack('<128f', *[rng.uniform(-0.5, 0.5) for _ in range(128)]))
                    e.call7(e.u32(m + 0x14) & ~1, (BUF, 64, PAR, 0, ON, BEAT, 0))
            except UcError as x:
                err = f' ERROR {x} pc={mu.reg_read(E.UC_ARM_REG_PC):#x}'
            e.on = False
            w = e.w
            scr = lambda a: E.SCRATCH <= a < E.SCRATCH + 0x1000 or STACK_LO <= a < STACK_HI
            in1 = sorted(a for a in w if wregs[0][0] <= a < wregs[0][1])
            in2 = sorted(a for a in w if len(wregs) > 1 and wregs[1][0] <= a < wregs[1][1])
            inc = sorted(a for a in w if cw[1] and cw[0] <= a < cw[0] + cw[1])
            cinfo = f' comp_hw={inc[-1] + 1 - cw[0]:#x}/{cw[1]:#x}' if inc else (f' comp={cw[1]:#x}' if cw[1] else '')
            ow = [r for r in ranges({a for a in w if not inside(a, wr) and not scr(a)})]
            st1 = (in1[-1] + 1 - wins[0]) if in1 else 0
            print(f'  mod {idx:2d} code={h[1]:#6x} data={h[3]:#6x} win1_used={h[1]:#6x}+state_hw={st1:#6x}/{wins[1]:#x} '
                  f'win2_written={len(in2):#6x}/{wins[3]:#x} sram_other={sum(hi - lo for lo, hi in ow):#5x}{cinfo}{err} {[hex(a) for a,_ in e.bad[-1:]]}')
            for lo, hi in ow[:6]:
                print(f'       write {lo:#010x}..{hi:#010x} ({hi - lo} B)')


if __name__ == '__main__':
    main()
