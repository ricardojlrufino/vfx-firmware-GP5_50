#!/bin/sh
# Build the GP-50 tremolo module (ELF only; the container is made by tools/make_effect_gp50.py).
set -e
cd "$(dirname "$0")"
T="${ARM_BIN:+$ARM_BIN/}arm-none-eabi"   # ARM_BIN = folder of the Arm GNU toolchain; empty = PATH
$T-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -Wall -Wextra -ffreestanding -fno-builtin \
  -nostdlib -ffunction-sections -fdata-sections -fno-unwind-tables -T trem.ld -Wl,--gc-sections \
  -Wl,--undefined=init -Wl,--undefined=process -Wl,--no-warn-rwx-segments -o trem.elf trem.c
$T-size -A trem.elf
$T-nm trem.elf
