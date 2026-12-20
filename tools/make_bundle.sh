#!/bin/sh
# Assemble work/remote-bundle/ [original.bin]: everything needed to flash and test a VFX from the machine the pedal is plugged into
# (flat directory: gp50tool.py finds gp5tool.py etc. next to it). Generated, not versioned. Copy it with scp/rsync.
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
B=$ROOT/work/remote-bundle
rm -rf "$B"; mkdir -p "$B"
cd "$ROOT/tools"
cp gp50tool.py gp50_vfx.py build_htfw_gp50.py lzo1x_decode.py vendor/gp5tool.py vendor/gp5_proto.py vendor/htfw.py "$B/"
cp "$ROOT/work/release/"*.bin "$B/"
# optional: Valeton's original image (not in the repository), given as the first argument or in GP50_ORIG_BIN
ORIG=${1:-${GP50_ORIG_BIN:-}}
if [ -n "$ORIG" ] && [ -f "$ORIG" ]; then cp "$ORIG" "$B/"; else echo "no original image given: bundle without it (pass the path as argument)"; fi
[ -f "$ROOT/work/effects/trem/vfx_trem_gp50.vfx" ] && cp "$ROOT/work/effects/trem/vfx_trem_gp50.vfx" "$B/" || true
cd "$B" && sha256sum * > SHA256SUMS.tmp && grep -v ' SHA256SUMS.tmp$' SHA256SUMS.tmp > SHA256SUMS; rm -f SHA256SUMS.tmp
echo "bundle: $B ($(ls | wc -l) files); on the host: sha256sum -c SHA256SUMS"
