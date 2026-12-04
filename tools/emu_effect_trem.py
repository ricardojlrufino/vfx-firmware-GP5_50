#!/usr/bin/env python3
"""Emulate the GP-50 VFX Trem container on the patched DSP (Unicorn). No pedal.

Usage: python3 -I emu_effect_trem.py sec_63_vfx.bin sec_67.bin dsp_ram_dir vfx_trem_gp50.container

Installs the container in a slot through the DSP's own 0x3000 commands, boots, selects the module through the firmware's
FUN_00005328, runs init and process on the MOD window and compares the audio with a float32 model of the same algorithm.
"""
import struct, sys
from pathlib import Path
import numpy as np
sys.path.insert(0, str(Path(__file__).resolve().parent))
import emu_dsp_vfx as E

f32 = np.float32


def model(x, depth_knob, rate_hz, state, on=True):
    """float32 model of trem.c; x: mono input (L), state: [depth, phase]; returns (L, state)"""
    if not on:
        return x.copy(), state
    r = min(max(f32(rate_hz), f32(0.1)), f32(20.0))
    inc = r * f32(1.0 / 44100.0)
    tgt = min(max(f32(depth_knob) * f32(0.01), f32(0)), f32(1))
    d, ph = f32(state[0]), f32(state[1])
    dstep = (tgt - d) * f32(1.0 / 64.0)
    out = np.empty_like(x)
    for i, v in enumerate(x):
        d = f32(d + dstep)
        xx = f32(ph * f32(2.0))
        if xx > 1: xx = f32(xx - f32(2.0))
        s = f32(f32(4.0) * xx * f32(f32(1.0) - abs(xx)))
        g = f32(f32(1.0) - d * f32(0.5) * f32(f32(1.0) + s))
        out[i] = f32(v * g)
        ph = f32(ph + inc)
        if ph >= 1: ph = f32(ph - 1)
    return out, [d, ph]


def main():
    sec63, sec67 = Path(sys.argv[1]).read_bytes(), Path(sys.argv[2]).read_bytes()
    c = Path(sys.argv[4]).read_bytes()
    e = E.Emu(sec63, sec67, sys.argv[3])
    mu, ck = e.mu, E.check

    def cmd(data):
        e.replies.clear()
        f = E.frame(0x3000, data)
        mu.mem_write(E.SCRATCH + 0x400, f)
        e.call(E.F_DISPATCH, E.SCRATCH + 0x400, len(f))
        return e.replies[0][4:]

    print('-- install the container in slot 0 through 0x3000 --')
    for sec in range((len(c) + 0xFFF) // 0x1000):
        ck(cmd(bytes([1, 0, sec]))[1] == 0, f'erase sector {sec}')
    for off in range(0, len(c), 0x1C0):
        ck(cmd(bytes([2, 0, 0, 0]) + struct.pack('<I', off) + c[off:off + 0x1C0])[1] == 0, f'write at {off:#x}')
    ck(cmd(bytes([3, 0]))[1] == 0, 'validate: stored/valid (0)')

    print('-- boot and select --')
    e2 = E.Emu(sec63, sec67, sys.argv[3])
    e2.mu.mem_write(0, bytes(mu.mem_read(0, 0x200000)))
    e2.mu.mem_write(0x4000, sec63)
    mu = e2.mu
    ck(e2.call(E.F_CALLER) == 0, 'boot returns 0')
    hdr = e2.u32(E.LIB_GLOBAL)
    vec6 = e2.u32(hdr + 0x14 + 24)
    ck(e2.u32(vec6) == 11 + 1 + 1, f'MOD list: {e2.u32(vec6)} modules (11 factory + Trem + missing)')
    win6 = e2.u32(E.WIN_TABLE + 8 * 6)
    e2.call(E.F_SELECT, 6, 11, win6)
    m = e2.u32(0x200028A8 + 24)
    ck(m == e2.u32(vec6 + 4 + 4 * 11), 'index 11 selected')
    code = e2.u32(m + 4)
    win = bytes(mu.mem_read(0x1000A000, 0x2000))
    ck(any(win[:code]) and not any(win[code:]), f'window: {code} code bytes, rest zeroed (state starts at 0)')

    # buffers and parameters in the emulator's scratch RAM
    BUF, PAR, ON, BEAT, SP = E.SCRATCH, E.SCRATCH + 0x1000, E.SCRATCH + 0x1100, E.SCRATCH + 0x1104, 0x20005AE8
    mu.mem_write(BEAT, struct.pack('<I', 500))

    def setp(depth, rate):
        mu.mem_write(PAR, struct.pack('<8f', depth, rate, 0, 0, 0, 0, 0, 0))

    def init():
        e2.call(e2.u32(m + 0x10) & ~1, PAR, BEAT)

    def block(x, on=1):
        buf = np.zeros(128, dtype='<f4'); buf[0::2] = x; buf[1::2] = 0.123    # R holds junk: must be overwritten
        mu.mem_write(BUF, buf.tobytes()); mu.mem_write(ON, bytes([on]))
        mu.mem_write(SP, struct.pack('<III', ON, BEAT, 0))
        e2.call(e2.u32(m + 0x14) & ~1, BUF, 64, PAR, 0, sp=SP)
        return np.frombuffer(bytes(mu.mem_read(BUF, 512)), dtype='<f4').copy()

    rng = np.random.default_rng(1)
    print('-- audio against the float32 model --')
    for depth, rate in ((50.0, 4.0), (100.0, 10.0), (0.0, 4.0), (73.0, 0.1)):
        e2.call(E.F_SELECT, 6, 11, win6)                 # reload: window and state re-zeroed
        setp(depth, rate); init()
        st, worst, lr_equal = [depth * 0.01, 0.0], 0.0, True
        for k in range(300):                              # ~0.43 s
            x = (rng.standard_normal(64) * 0.3).astype('<f4')
            y = block(x)
            ref, st = model(x, depth, rate, st)
            worst = max(worst, float(np.max(np.abs(y[0::2] - ref))))
            lr_equal &= bool(np.array_equal(y[0::2], y[1::2]))
        ck(worst < 1e-6, f'depth {depth} rate {rate}: max error vs model {worst:.2e}')
        ck(lr_equal, f'depth {depth} rate {rate}: L == R')

    print('-- behaviour --')
    e2.call(E.F_SELECT, 6, 11, win6); setp(100.0, 5.0); init()
    ones = np.ones(64, dtype='<f4')
    g = np.concatenate([block(ones)[0::2] for _ in range(690)])          # 1.0 s at 44.1 kHz ~ 5 cycles
    ck(g.max() <= 1.0 + 1e-6 and g.min() >= -1e-6, f'gain stays in [0,1] (min {g.min():.3f}, max {g.max():.3f})')
    ck(g.min() < 0.02 and g.max() > 0.98, 'depth 100 reaches full cut and unity')
    up = np.count_nonzero((g[1:] > 0.5) & (g[:-1] <= 0.5))
    ck(abs(up - 5) <= 1, f'rate 5 Hz: {up} cycles in 1 s')
    e2.call(E.F_SELECT, 6, 11, win6); setp(100.0, 5.0); init()
    x = (rng.standard_normal(64) * 0.3).astype('<f4')
    y = block(x, on=0)
    ck(np.array_equal(y[0::2], x) and np.all(y[1::2] == np.float32(0.123)), 'block off: buffer untouched')
    e2.call(E.F_SELECT, 6, 11, win6); setp(1e9, -5.0); init()          # garbage knobs must not blow up
    y = block(ones)
    ck(np.all(np.isfinite(y)) and y[0::2].max() <= 1.0 + 1e-6, 'out-of-range knobs: finite, no gain above 1')
    print('FAILED' if E.fails else 'all passed', f'({E.fails} failures)')
    sys.exit(1 if E.fails else 0)


if __name__ == '__main__':
    main()
