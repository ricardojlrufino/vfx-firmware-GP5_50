#!/usr/bin/env python3
"""Check every DSP module of section 0x67 against the per-block windows of GP-50 V1.1.0. Read-only.

Usage: python3 -I dsp_windows67.py sec_67.bin ram_20001578.bin
ram_20001578.bin is the decompressed .data image written by dsp_scatter63.py.
Window table: 10 x {main*, flag*} at 0x200016f8; each points to {code dst, code cap, data dst, data cap}
(as FUN_00005328 / FUN_0000662c use them). Module header in sec_67:
  +0 code offset, +4 code size, +8 data offset, +0xC data size, +0x10 init entry, +0x14 process entry.
"""
import struct, sys

DATA_BASE, WIN_TABLE = 0x20001578, 0x200016f8
NAMES = 'NR PRE DST AMP CAB EQ MOD DLY RVB B9 FLAG'.split()

def main():
    lib = open(sys.argv[1], 'rb').read()
    ram = open(sys.argv[2], 'rb').read()
    u = lambda b, o: struct.unpack_from('<I', b, o)[0]
    wins = []
    for m in range(10):
        pair = []
        for k in range(2):
            p = u(ram, WIN_TABLE - DATA_BASE + m * 8 + k * 4)
            pair.append(struct.unpack_from('<4I', ram, p - DATA_BASE))
        wins.append(pair)
        (c, cc, dd, dc), (fc, fcc, _, _) = pair
        print(f'{NAMES[m]:4s} code {c:#010x}+{cc:#07x} data {dd:#010x}+{dc:#07x} flag-slot {fc:#010x}+{fcc:#07x}')
    nb = lib[0x13]
    bad = 0
    for b in range(nb):
        t = u(lib, 0x14 + 4 * b); n = u(lib, t)
        for i in range(n):
            m = u(lib, t + 4 + 4 * i)
            if b >= 10:
                print(f'block {b} ({NAMES[min(b,10)]}) #{i}: raw blob at {m:#x}, copied as is into the flag slot')
                continue
            co, cs, do, ds, e0, e1 = struct.unpack_from('<6I', lib, m)
            (base, cap, _, dcap), _ = wins[b]
            probs = []
            if cs > cap: probs.append('code > window')
            if ds > dcap and ds: probs.append('data > window')
            for e in (e0, e1):
                if not (base <= (e & ~1) < base + cs): probs.append(f'entry {e:#x} outside code')
            if probs: bad += 1
            print(f'{NAMES[b]:4s} #{i:2d} @{m:#07x} code {cs:#06x}/{cap:#06x} data {ds:#06x}/{dcap:#06x} '
                  f'init {e0:#x} proc {e1:#x} {"; ".join(probs) or "ok"}')
    print('modules outside their window:', bad)

if __name__ == '__main__':
    main()
