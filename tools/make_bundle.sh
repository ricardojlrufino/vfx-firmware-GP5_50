#!/bin/sh
# Assemble work/remote-bundle/: everything needed to flash and test a VFX from the machine the pedal is plugged into
# (flat directory: gp50tool.py finds gp5tool.py etc. next to it). Generated, not versioned. Copy it with scp/rsync.
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
B=$ROOT/work/remote-bundle
rm -rf "$B"; mkdir -p "$B"
cd "$ROOT/tools"
cp gp50tool.py gp50_vfx.py build_htfw_gp50.py lzo1x_decode.py vendor/*.py "$B/"
cp "$ROOT/work/release/"*.bin "$B/"
cp "$ROOT/Valeton GP-50 V1.1.0.bin" "$ROOT/effects/gp50_trem/../../work/effects/trem/vfx_trem_gp50.vfx" "$B/" 2>/dev/null || \
  cp "$ROOT/Valeton GP-50 V1.1.0.bin" "$ROOT/work/effects/trem/vfx_trem_gp50.vfx" "$B/"
cd "$B" && sha256sum * > SHA256SUMS.tmp && grep -v ' SHA256SUMS.tmp$' SHA256SUMS.tmp > SHA256SUMS; rm -f SHA256SUMS.tmp
echo "bundle: $B ($(ls | wc -l) files); on the host: sha256sum -c SHA256SUMS"
