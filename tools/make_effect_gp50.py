#!/usr/bin/env python3
"""Pack the GP-50 tremolo module (effects/gp50_trem/trem.elf) into a VFX container v5 (target gp50, ABI 1, map 5.6)
and into a .vfx JSON file (spec/05). Writes files only; nothing is sent to a pedal.

Usage: python3 -I make_effect_gp50.py trem.elf out_dir [--id 0x7F010001]
"""
import argparse, base64, json, os, struct, subprocess, sys, zlib
from pathlib import Path

NAME, CATEGORY, SPEC_BLOCK, FW_BLOCK, WINDOW, CAP = 'VFX Trem', 'Tremolo', 6, 6, 0x1000A000, 0x2000
#        name,    min,  max,  step, default, position, type byte 3, type, unit (spec/08)
PARAMS = [('Depth', 0.0, 100.0, 1.0, 50.0, 0, 0x00, 0x15, 1),
          ('Rate', 0.1, 10.0, 0.1, 4.0, 1, 0x12, 0x22, 4)]
_ARM = os.environ.get('ARM_BIN', '')   # folder of the Arm GNU toolchain; empty = PATH
OBJ = (_ARM + '/' if _ARM else '') + 'arm-none-eabi-'


def module(elf):
    syms = {l.split()[2]: int(l.split()[0], 16) for l in
            subprocess.run([str(OBJ) + 'nm', elf], capture_output=True, text=True, check=True).stdout.splitlines()
            if len(l.split()) == 3}
    tmp = Path(elf).with_suffix('.bin')
    subprocess.run([str(OBJ) + 'objcopy', '-O', 'binary', '-j', '.text', elf, str(tmp)], check=True)
    code = tmp.read_bytes()
    tmp.unlink()
    assert syms['init'] == WINDOW and WINDOW < syms['process'] < WINDOW + len(code)
    # state (.bss) sits after the code in the same window: the whole thing must fit
    bss_end = max(a for n, a in syms.items() if n == 'st') + 8
    assert bss_end - WINDOW <= CAP, 'code + state do not fit the MOD window'
    code += b'\0' * (-len(code) % 4)
    hdr = struct.pack('<6I', 0x20, len(code), 0x20 + len(code), 0, syms['init'] | 1, syms['process'] | 1)
    return hdr + b'\0' * (0x20 - len(hdr)) + code


def app_record(eid):
    pool = NAME.encode() + b'\0'
    cat = len(pool)
    pool += CATEGORY.encode() + b'\0'
    params = b''
    for n, lo, hi, st, df, pos, b3, ty, _ in PARAMS:
        off = len(pool)
        pool += n.encode() + b'\0'
        params += struct.pack('<HH4f4B', 0xFFFF, off, lo, hi, st, df, pos, 0xFF if pos == 0 else 0, b3, ty)
    hdr = struct.pack('<IIB3BHH', eid, 0xFFFFFFFF, len(PARAMS), 0xFF, 0xFF, 0xFF, 0, cat)
    rec = hdr + params + pool
    return rec + b'\0' * (-len(rec) % 4)


def description(eid):
    d = struct.pack('<IBBBB', eid, SPEC_BLOCK, 0, len(PARAMS), 0) + NAME.encode() + b'\0' + CATEGORY.encode() + b'\0'
    for n, lo, hi, st, df, pos, _, _, unit in PARAMS:
        d += n.encode() + b'\0' + struct.pack('<4f4B', lo, hi, st, df, pos, unit, 0, 0xFF) + b'\0\0'
    return d + b'\0' * (-len(d) % 4)


def container(eid, mod):
    app, desc = app_record(eid), description(eid)
    ao = 0x20
    do = ao + len(app)
    mo = do + len(desc)
    rec = struct.pack('<B3x6I', FW_BLOCK, ao, len(app), mo, len(mod), do, len(desc))
    rec += b'\0' * (0x20 - len(rec)) + app + desc + mod
    c = bytearray(struct.pack('<4sHHII16sHBBI24s', b'VFX\0', 5, 0x40, 0x40 + len(rec), 0, b'gp50', 1,
                              SPEC_BLOCK, 0, eid, NAME.encode()) + rec)
    struct.pack_into('<I', c, 0x0C, zlib.crc32(bytes(c)))
    return bytes(c)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('elf')
    ap.add_argument('out')
    ap.add_argument('--id', type=lambda s: int(s, 0), default=0x7F010001)
    a = ap.parse_args()
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    c = container(a.id, module(a.elf))
    (out / 'vfx_trem_gp50.container').write_bytes(c)
    vfx = {'format': 'vfx', 'version': 1, 'name': NAME, 'category': CATEGORY, 'block': 'mod', 'id': '0x%08X' % a.id,
           'description': 'Amplitude tremolo with a parabolic sine LFO (test effect for the GP-50 VFX patch).',
           'params': [{'name': n, 'min': lo, 'max': hi, 'step': st, 'default': df,
                       'unit': (None, 'percent', 'db', 'ms', 'hz')[u]} for n, lo, hi, st, df, _, _, _, u in PARAMS],
           'builds': [{'target': 'gp50', 'abi': 1, 'binary': {'encoding': 'base64', 'data': base64.b64encode(c).decode()}}]}
    (out / 'vfx_trem_gp50.vfx').write_text(json.dumps(vfx, indent=2) + '\n')
    print('%s: %d bytes, crc32 %08x, module %d bytes' % (out / 'vfx_trem_gp50.container', len(c), zlib.crc32(c), len(module(a.elf))))


if __name__ == '__main__':
    main()
