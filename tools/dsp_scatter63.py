#!/usr/bin/env python3
"""Reproduce the DSP firmware's (section 0x63) start-up scatter-load, read-only.

Reads the region table that __main uses (src, dst, size, handler), runs the copy,
zero and RW-decompress handlers in Python, and writes the resulting RAM images.
Usage: python3 -I dsp_scatter63.py sec_63.bin outdir
Addresses are for GP-50 V1.1.0 only; the table location is found from the
__main stub (adr + two relative words), not hard-coded.
"""
import struct, sys, os

BASE = 0x4000

def decompress(src, pos, out_len):
    """ARM RW-data decompressor (__decompress1) as disassembled at 0x451c."""
    out = bytearray()
    while len(out) < out_len:
        t = src[pos]; pos += 1
        lit = t & 7
        if lit == 0:
            lit = src[pos]; pos += 1
        run = t >> 4
        if run == 0:
            run = src[pos]; pos += 1
        lit -= 1
        out += src[pos:pos + lit]; pos += lit
        if t & 8:                      # back reference: run + 2 bytes
            back = src[pos]; pos += 1
            start = len(out) - back
            for i in range(run + 2):
                out.append(out[start + i])
        else:                          # run zero bytes
            out += bytes(run)
    return bytes(out[:out_len]), pos

def main():
    d = open(sys.argv[1], 'rb').read()
    outdir = sys.argv[2]
    rd = lambda a: struct.unpack_from('<I', d, a - BASE)[0]
    tab0 = 0x4514 + rd(0x4514); tab1 = 0x4514 + rd(0x4518)
    handlers = {0x4578: 'copy', 0x451c: 'decompress', 0x4594: 'zero'}
    os.makedirs(outdir, exist_ok=True)
    for a in range(tab0, tab1, 16):
        s, t, n, f = struct.unpack_from('<4I', d, a - BASE)
        kind = handlers.get(f, '?')
        print(f'{a:#x}: {kind:10s} src={s:#x} dst={t:#x} size={n:#x}')
        if kind == 'copy':
            img = d[s - BASE:s - BASE + n]
        elif kind == 'decompress':
            img, end = decompress(d, s - BASE, n)
            print(f'    consumed {end - (s - BASE):#x} source bytes')
        else:
            continue
        open(os.path.join(outdir, f'ram_{t:08x}.bin'), 'wb').write(img)

if __name__ == '__main__':
    main()
