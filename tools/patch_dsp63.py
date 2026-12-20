#!/usr/bin/env python3
"""Apply the VFX patch to the DSP firmware of GP-50 V1.1.0 (section 0x63). Writes a new file only.

Usage: python3 -I patch_dsp63.py sec_63.bin vfx_dsp.elf out.bin

Checks the original bytes at both hooks and the original size before patching (map 5.5):
  0x65D6  bl 0x5274 (FE F7 4D FE)   -> bl vfx_dsp_boot
  0x949C  00 00 00 00 (group 3)     -> vfx_cmd | 1
  0xFD38  end of the section        -> patch code (must end before 0x14000)
"""
import os, struct, subprocess, sys
from pathlib import Path

BASE, END, LIB = 0x4000, 0xFD38, 0x14000
HOOK_BL, HOOK_CMD = 0x65D6, 0x949C
ORIG_BL, ORIG_CMD = bytes.fromhex('fef74dfe'), bytes(4)
TOOLS = Path(os.environ.get('ARM_BIN', ''))   # folder of the Arm GNU toolchain; empty = PATH


def thumb_bl(src, dst):
    off = dst - (src + 4)
    if not -(1 << 24) <= off < (1 << 24) or off & 1:
        raise ValueError('bl out of range')
    s = (off >> 24) & 1
    i1, i2 = (off >> 23) & 1, (off >> 22) & 1
    j1, j2 = (~i1 ^ s) & 1, (~i2 ^ s) & 1
    hi = 0xF000 | (s << 10) | ((off >> 12) & 0x3FF)
    lo = 0xD000 | (j1 << 13) | (j2 << 11) | ((off >> 1) & 0x7FF)
    return struct.pack('<HH', hi, lo)


def symbols(elf):
    out = subprocess.run([str(TOOLS / 'arm-none-eabi-nm'), elf], capture_output=True, text=True, check=True).stdout
    return {f[2]: int(f[0], 16) for f in (l.split() for l in out.splitlines()) if len(f) == 3}


def main():
    sec, elf, out = sys.argv[1:4]
    d = bytearray(Path(sec).read_bytes())
    if len(d) != END - BASE:
        sys.exit(f'unexpected size {len(d):#x}: not the original section 0x63 of V1.1.0')
    if thumb_bl(HOOK_BL, 0x5274) != ORIG_BL or d[HOOK_BL - BASE:HOOK_BL - BASE + 4] != ORIG_BL:
        sys.exit('original bl 0x5274 not found at 0x65D6')
    if d[HOOK_CMD - BASE:HOOK_CMD - BASE + 4] != ORIG_CMD:
        sys.exit('group-3 handler slot at 0x949C is not empty')
    sym = symbols(elf)
    raw = Path(out).with_suffix('.code.bin')
    subprocess.run([str(TOOLS / 'arm-none-eabi-objcopy'), '-O', 'binary', '-j', '.text', elf, str(raw)], check=True)
    code = raw.read_bytes()
    raw.unlink()
    if END + len(code) > LIB:
        sys.exit('patch code does not fit before 0x14000')
    d += code
    d[HOOK_BL - BASE:HOOK_BL - BASE + 4] = thumb_bl(HOOK_BL, sym['vfx_dsp_boot'])
    d[HOOK_CMD - BASE:HOOK_CMD - BASE + 4] = struct.pack('<I', sym['vfx_cmd'] | 1)
    while len(d) % 4:
        d.append(0xFF)
    Path(out).write_bytes(d)
    print(f'{out}: {len(d):#x} bytes, code {END:#x}..{END + len(code):#x}, '
          f'boot {sym["vfx_dsp_boot"]:#x}, cmd {sym["vfx_cmd"]:#x}')


if __name__ == '__main__':
    main()
