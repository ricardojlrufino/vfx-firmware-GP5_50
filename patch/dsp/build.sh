#!/bin/sh
# Build the DSP patch and apply it to section 0x63 (writes work/patched/sec_63_vfx.bin only).
set -e
cd "$(dirname "$0")"
T="${ARM_BIN:+$ARM_BIN/}arm-none-eabi"   # ARM_BIN = folder of the Arm GNU toolchain; empty = PATH
$T-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -Wall -Wextra -ffreestanding -fno-builtin \
  -nostdlib -ffunction-sections -fdata-sections -T vfx_dsp.ld -Wl,--gc-sections -Wl,-e,vfx_dsp_boot \
  -Wl,--undefined=vfx_cmd -o vfx_dsp.elf vfx_dsp.c
mkdir -p ../../work/patched
python3 -I ../../tools/patch_dsp63.py ../../work/gp50-v1.1.0/sec_63.bin vfx_dsp.elf ../../work/patched/sec_63_vfx.bin
