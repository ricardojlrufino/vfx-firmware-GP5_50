#!/bin/sh
# Simulate the patched app (nds32le-elf-run): lists at boot and the spec/08 commands on USB.
# Needs work/patched/sec_62_vfx.bin and patch/app/vfx_app.elf (patch/app/build.sh). Writes only under work/sim_app.
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
B="${NDS32_BIN:+$NDS32_BIN/}nds32le-elf"   # NDS32_BIN = folder of the Andes toolchain; empty = PATH
W=$ROOT/work/sim_app; mkdir -p "$W"
# divert firmware functions to the stubs at 0x600000 + 0x20*n (order = patch/app/test/stubs.S):
# malloc, link send, link wait, initial preset, free, task delay, USB send
python3 -I - "$ROOT/work/patched/sec_62_vfx.bin" "$W/fw62.bin" <<'PY'
import struct, sys
d = bytearray(open(sys.argv[1], 'rb').read())
for i, a in enumerate((0x5CFC8, 0x15480, 0x467A2, 0x44E92, 0x5CFD8, 0x5CB88, 0x432A2)):
    off = 0x600000 + 0x20 * i - a
    d[a - 0x10000:a - 0x10000 + 4] = struct.pack('>I', 0x48000000 | ((off >> 1) & 0xFFFFFF))
open(sys.argv[2], 'wb').write(d)
PY
# the test container (ModA, id 0x7F000002, mod) and its query description, as a C header
python3 -I - "$ROOT/tools" "$W/test_vfx.h" <<'PY'
import struct, sys
sys.path.insert(0, sys.argv[1])
import make_vfx_gp50 as mk
c = mk.container(0x7F000002, 6, 'TestFX', 0x44)
hs = 0x40
do, ds = struct.unpack_from('<II', c, hs + 0x14)
desc = c[hs + do:hs + do + ds]
arr = lambda b: ','.join(str(x) for x in b)
open(sys.argv[2], 'w').write(
    f'static const unsigned char test_container[] = {{{arr(c)}}};\nstatic const unsigned test_container_len = {len(c)};\n'
    f'static const unsigned char test_desc[] = {{{arr(desc)}}};\nstatic const unsigned test_desc_len = {len(desc)};\n')
PY
cp "$ROOT/work/gp50-v1.1.0/sec_65.bin" "$W/fw65.bin"
sym() { $B-nm "$ROOT/patch/app/vfx_app.elf" | awk -v s="$1" '$3 == s {print "0x" $1}'; }
cd "$W"
printf '\t.section .fw62, "ax"\n\t.incbin "fw62.bin"\n\t.section .fw65, "a"\n\t.incbin "fw65.bin"\n' > fw.S
$B-gcc -std=gnu99 -O1 -Wall -mcmodel=large -I"$W" \
  -DF_BUILD="$(sym vfx_build)" -DF_BOOT="$(sym vfx_boot)" -DF_RXHOOK="$(sym vfx_rx_hook)" -DF_USBIN="$(sym vfx_usb_in)" \
  "$ROOT/patch/app/test/harness.c" "$ROOT/patch/app/test/stubs.S" fw.S \
  -Wl,--section-start=.fw62=0x10000 -Wl,--section-start=.fw65=0x190000 -Wl,--section-start=.stubs=0x600000 -o harness.elf
$B-run --memory-region 0,0x3000000 --memory-region 0x20000000,0x20000 harness.elf
