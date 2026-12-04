#!/usr/bin/env python3
"""Apply the VFX patch to the control-processor app of GP-50 V1.1.0 (section 0x62). Writes a new file only.

Usage: python3 -I patch_app62.py sec_62.bin vfx_app.elf out.bin

CPU address = 0x10000 + file offset. Checks the original bytes and size before patching (map 4.5, 4.7, 5.5):
  0x46C6E  jal 0x44e92 (49 FF F1 12)     -> jal vfx_boot
  0x197A6  movi55 $r6,#0 (84 C0)         -> subi333 $r6,$r7,#1 (9F B9)
  0x4C0A6  jal 0x16520 (49 FE 52 3D)     -> jal vfx_usb_in
  0x46B76  jal 0x1573e (49 FE 75 E4)     -> jal vfx_rx_hook
  0x16C6C0 end of the section            -> patch code (must end before 0x176000)
"""
import struct, subprocess, sys
from pathlib import Path

BASE, END, LIMIT = 0x10000, 0x16C6C0, 0x176000
HOOK_JAL, ORIG_JAL = 0x46C6E, bytes.fromhex('49fff112')
JALS = ((0x4C0A6, 0x16520, 'vfx_usb_in'), (0x46B76, 0x1573E, 'vfx_rx_hook'))
MISSING, ORIG_MISSING, NEW_MISSING = 0x197A6, bytes.fromhex('84c0'), bytes.fromhex('9fb9')
TOOLS = Path(__file__).resolve().parents[2] / 'frost-work/toolchains/andes/v3s/nds32le-elf-mculib-v3s/bin'


def jal(pc, target):
    off = target - pc
    if off & 1 or not -(1 << 24) <= off < (1 << 24):
        raise ValueError('jal out of range')
    return struct.pack('>I', 0x49000000 | ((off >> 1) & 0xFFFFFF))


def main():
    sec, elf, out = sys.argv[1:4]
    d = bytearray(Path(sec).read_bytes())
    if len(d) != END - BASE:
        sys.exit(f'unexpected size {len(d):#x}: not the original section 0x62 of V1.1.0')
    at = lambda a, n: bytes(d[a - BASE:a - BASE + n])
    if at(HOOK_JAL, 4) != ORIG_JAL or jal(HOOK_JAL, 0x44E92) != ORIG_JAL:
        sys.exit('original jal 0x44e92 not found at 0x46C6E')
    for pc, orig, _ in JALS:
        if at(pc, 4) != jal(pc, orig):
            sys.exit(f'original jal {orig:#x} not found at {pc:#x}')
    if at(MISSING, 2) != ORIG_MISSING:
        sys.exit('original movi55 $r6,#0 not found at 0x197A6')
    nm = subprocess.run([str(TOOLS / 'nds32le-elf-nm'), elf], capture_output=True, text=True, check=True).stdout
    sym = {f[2]: int(f[0], 16) for f in (l.split() for l in nm.splitlines()) if len(f) == 3}
    raw = Path(out).with_suffix('.code.bin')
    subprocess.run([str(TOOLS / 'nds32le-elf-objcopy'), '-O', 'binary', '-j', '.text', elf, str(raw)], check=True)
    code = raw.read_bytes()
    raw.unlink()
    if END + len(code) > LIMIT:
        sys.exit('patch code does not fit before 0x176000')
    d += code
    d[HOOK_JAL - BASE:HOOK_JAL - BASE + 4] = jal(HOOK_JAL, sym['vfx_boot'])
    d[MISSING - BASE:MISSING - BASE + 2] = NEW_MISSING
    for pc, _, name in JALS:
        d[pc - BASE:pc - BASE + 4] = jal(pc, sym[name])
    while len(d) % 4:
        d.append(0xFF)
    Path(out).write_bytes(d)
    print(f'{out}: {len(d):#x} bytes, code {END:#x}..{END + len(code):#x}, vfx_boot {sym["vfx_boot"]:#x}')


if __name__ == '__main__':
    main()
