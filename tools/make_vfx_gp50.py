#!/usr/bin/env python3
"""Build a test VFX container (spec/06 v5) for the proposed target gp50, ABI 1 (map 5.6). Writes a file only.

Usage: python3 -I make_vfx_gp50.py out.vfx [--id 0x7F000001] [--block 6] [--name TestFX] [--marker 0x7F]

The module is a test stub linked for the block's window: init returns; process stores the marker byte in the
first byte of the buffer, so an emulator can see that it ran. Not an audio effect.
"""
import argparse, struct, zlib

SPEC_TO_FW = {0: 0, 1: 1, 3: 2, 4: 3, 5: 5, 6: 6, 7: 7, 8: 8}
WINDOW = {0: 0x10000000, 1: 0x10000C00, 2: 0x10003800, 3: 0x10004800, 5: 0x10008C00,
          6: 0x1000A000, 7: 0x1000C000, 8: 0x10018400}   # map 5.2, code windows


def module(fw_block, marker, pad=0):
    win = WINDOW[fw_block]
    code = struct.pack('<HH', 0x4770, 0xBF00)                       # init: bx lr; nop
    code += struct.pack('<HHH', 0x2300 | marker, 0x7003, 0x4770)    # process: movs r3,#m; strb r3,[r0]; bx lr
    code += b'\x00' * (-len(code) % 4) + b'\x00' * pad
    hdr = struct.pack('<6I', 0x20, len(code), 0x20 + len(code), 0, win | 1, (win + 4) | 1)
    return hdr + b'\x00' * (0x20 - len(hdr)) + code


def app_record(eid, name, knob='Mix'):
    pool = name.encode() + b'\0'
    knob_off = len(pool)
    pool += knob.encode() + b'\0'
    hdr = struct.pack('<IIB3BHH', eid, 0xFFFFFFFF, 1, 0xFF, 0xFF, 0xFF, 0, 0)
    param = struct.pack('<HH4f4B', 0xFFFF, knob_off, 0.0, 100.0, 1.0, 50.0, 0, 0xFF, 0, 0x15)
    rec = hdr + param + pool
    return rec + b'\0' * (-len(rec) % 4)


def container(eid, spec_block, name, marker, target='gp50', pad=0):
    fb = SPEC_TO_FW[spec_block]
    app = app_record(eid, name)
    desc = struct.pack('<IBBBB', eid, spec_block, 0, 1, 0) + name.encode() + b'\0\0'
    desc += b'\0' * (-len(desc) % 4)
    mod = module(fb, marker, pad)
    ao = 0x20
    do = ao + len(app)
    mo = do + len(desc)
    rec = struct.pack('<B3x6I', fb, ao, len(app), mo, len(mod), do, len(desc))
    rec += b'\0' * (0x20 - len(rec)) + app + desc + mod
    total = 0x40 + len(rec)
    hdr = bytearray(struct.pack('<4sHHII16sHBBI24s', b'VFX\0', 5, 0x40, total, 0, target.encode(), 1,
                                spec_block, 0, eid, name.encode()))
    c = bytearray(hdr + rec)
    struct.pack_into('<I', c, 0x0C, zlib.crc32(bytes(c)))
    return bytes(c)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out')
    ap.add_argument('--id', type=lambda s: int(s, 0), default=0x7F000001)
    ap.add_argument('--block', type=int, default=6, help='spec block: gate 0, pre 1, drive 3, amp 4, eq 5, mod 6, delay 7, reverb 8')
    ap.add_argument('--name', default='TestFX')
    ap.add_argument('--marker', type=lambda s: int(s, 0), default=0x7F)
    a = ap.parse_args()
    data = container(a.id, a.block, a.name, a.marker)
    open(a.out, 'wb').write(data)
    print(f'{a.out}: {len(data)} bytes')


if __name__ == '__main__':
    main()
