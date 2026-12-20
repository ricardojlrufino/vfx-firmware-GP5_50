#!/bin/sh
# Build the app patch and apply it to section 0x62 (writes work/patched/sec_62_vfx.bin only).
set -e
cd "$(dirname "$0")"
B="${NDS32_BIN:+$NDS32_BIN/}nds32le-elf"   # NDS32_BIN = folder of the Andes toolchain; empty = PATH
# --no-relax: the linker would otherwise turn calls into IFC and data into gp-relative loads against its own gp,
# while the code runs with the firmware's gp.
$B-gcc -std=gnu99 -Os -Wall -Wextra -ffreestanding -fno-builtin -nostdlib -mcmodel=large -mno-fp-as-gp \
  -ffunction-sections -fdata-sections -T vfx_app.ld -Wl,--gc-sections -Wl,--no-relax -Wl,-e,vfx_boot \
  -Wl,--undefined=vfx_build -Wl,--undefined=vfx_usb_in -Wl,--undefined=vfx_rx_hook -o vfx_app.elf vfx_app.c
if $B-objdump -d vfx_app.elf | grep -qE 'ex9|ifcall|\.gp'; then echo 'gp-relative or IFC instruction in the patch' >&2; exit 1; fi
mkdir -p ../../work/patched
python3 -I ../../tools/patch_app62.py ../../work/gp50-v1.1.0/sec_62.bin vfx_app.elf ../../work/patched/sec_62_vfx.bin
