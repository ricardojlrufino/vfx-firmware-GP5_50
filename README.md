# Valeton GP-50: reverse engineering, VFX support and emulator

Work on the **V1.1.0** firmware of the Valeton GP-50 multi-effects pedal (NDS32 controller with FreeRTOS + LVGL, 160x128 display;
Cortex-M4F DSP). The project has two central goals, which feed each other:

1. **Reverse engineering and VFX support.** Map the firmware (app, DSP, effect library, protocol of the link between
   processors) and, from that, add support for **VFX** (programmable effects installed without reflashing the
   firmware): patches for the app and the DSP, a sample effect and the tools to assemble the images.
2. **App emulator.** Run the real `sec_62.bin` on our own NDS32 core and see the interface working (LCD, keys,
   encoders, LEDs) in the browser or in a window, without the pedal. It serves to understand the firmware and test the patch without hardware.

![Web emulator running the real app](docs/images/gp50-emulator-webui.png)

> **VFX support is incomplete.** The patched image ran on a real pedal and one modulation effect was installed in slot 1 and heard
> (`docs/specs/vfx-gp50.md` 5.7 and 5.8). A second pedal got 8 free slots of 16 KB and one effect installed over USB from the ToneFX web page (5.9).
> Only slot 1 was used on a pedal, and an installed effect cannot be replaced or removed. What is missing:
> **[task list](docs/tasks/vfx-pending.md)**. Flashing requires the owner's authorization and a recovery path (risk R2).
> The LCD resolution, colors and R/B order were not compared with the device.

## Structure

| Path | Contents |
|---|---|
| `Valeton GP-50 V1.1.0.bin` | official input firmware (HTFW, sections compressed with LZO1X) |
| `docs/specs/` | `gp50-firmware-map.md` (firmware map), `vfx-gp50.md` (need, risks, VFX plan), `gp50-gui-emulator.md` (emulator and how to run it), `emu-nds32-task.md` |
| `emu/` | NDS32 core in C + Python wrapper, `run_app.py` (boot the real app), `viewer.py` (Tk), `webui.py` + `webui/` (browser). See `emu/README.md` |
| `patch/app`, `patch/dsp` | VFX patch code for the app (NDS32) and the DSP (Cortex-M4F) |
| `effects/gp50_trem` | sample VFX effect (tremolo, MOD block) |
| `tools/` | assembling and checking the images (`build_htfw_gp50.py`, `patch_app62.py`, `patch_dsp63.py`, `make_vfx_gp50.py`, `make_effect_gp50.py`), reading/flashing (`gp50tool.py`, `gp50_read_slots.py`), analysis (`parse_lib65.py`, Ghidra scripts in `tools/ghidra`), test emulators (`emu_dsp_vfx.py`) |
| `work/gp50-v1.1.0/` | extracted sections (`sec_62.bin` app, `sec_63.bin` DSP, `sec_65.bin` library/presets, `sec_66.bin` cabs/Tone Clone, `sec_67.bin` DSP modules) and `sec_62.dis` |
| `work/release/` | generated VFX images and `LEIAME.md` (hashes, what each write overwrites) |

Address convention in the app: **CPU address = file offset + `0x10000`**; the `jal` targets in `sec_62.dis` are file offsets.

## Required tools

### Common
- Linux x86-64, Python 3.9 or newer, `git`, `gcc` and `make`.
- Nothing outside this repository is needed to build, flash or test the firmware. The tools in `tools/vendor/` are a copy
  of OpenGP5's (see `tools/vendor/README.md`). The VFX spec is a reference: only `gp50_vfx.py` and the VFX test need its
  `tools/` folder (`VFX_SPEC_TOOLS`).

### Cross toolchains
Put the tools on `PATH`, or give the folder that contains them:

| For what | Toolchain | Tools | Variable (empty = PATH) | Download (SHA-256) |
|---|---|---|---|---|
| App patch, reference simulator, disassembly | **Andes NDS32** `nds32le-elf-mculib-v3s` (gcc 4.9.4) | `nds32le-elf-{gcc,nm,objcopy,objdump,run}` | `NDS32_BIN` | [GitHub release `ast-v3_2_5`](https://github.com/andestech/Andes-Development-Kit/releases/download/ast-v3_2_5-release-linux/nds32le-elf-mculib-v3s.txz) (`ff10eb1f…abc3`) |
| DSP patch and VFX effects | **GNU Arm Embedded** (`arm-none-eabi-gcc`, 14.2.rel1) | `arm-none-eabi-{gcc,nm,objcopy,objdump,size}` | `ARM_BIN` | [developer.arm.com, 14.2.rel1 x86_64](https://developer.arm.com/-/media/Files/downloads/gnu/14.2.rel1/binrel/arm-gnu-toolchain-14.2.rel1-x86_64-arm-none-eabi.tar.xz) (`62a63b98…8823`) |

The Andes compiler is a 32-bit Linux program: on a 64-bit system it needs the 32-bit C library (`libc6-i386` on Debian and
Ubuntu). Extract each archive to a folder of your choice and point the variable at its `bin/` folder. The archives were
checked against the SHA-256 above with `sha256sum`.

```
export NDS32_BIN=/opt/andes/nds32le-elf-mculib-v3s/bin   # optional
export ARM_BIN=/opt/arm-gnu-14.2/bin                      # optional
sh patch/app/build.sh && sh patch/dsp/build.sh && sh effects/gp50_trem/build.sh
```

The emulator's tests read `NDS32_BIN` too; `ANDES_PREFIX` overrides the whole prefix (used only in the tests).

### Python
- **Emulator:** only the standard library. The Tk viewer needs `tkinter` (`apt install python3-tk`); the web UI does not.
- **DSP/effect tests:** `unicorn` (2.x) and `numpy`; the repository uses the venv `work/.venv`
  (`python3 -m venv work/.venv && work/.venv/bin/pip install unicorn numpy`).
- **HTFW images:** `liblzo2` installed on the system (`apt install liblzo2-2`); `tools/lzo1x_decode.py` is the checking decompressor.
- **Talking to the pedal (optional, only with the device):** `pip install mido python-rtmidi`.
- **Analysis (optional):** Ghidra for the scripts in `tools/ghidra`.

## How to build and run

Use `/usr/bin/make` if `make`/`rm` are aliases in your shell.

### Emulator

```
/usr/bin/make -C emu                       # builds emu/libnds32.so (-Wall -Wextra -Werror)
python3 emu/webui.py                       # opens http://127.0.0.1:8050/ in the browser
python3 emu/viewer.py                      # Tk window (needs tkinter)
python3 emu/run_app.py --gui --budget 60000000 --png out.png    # windowless: saves the LCD as PNG
cd emu && /usr/bin/make test               # api 16/16; the 342 decode failures are known ASCII lines
```
Keys: `Q/A`, `W/S`, `E/D` = Master/BPM/P-VOL knobs; `↑/↓` or mouse wheel = PARA (turn); `Enter` = PARA (press);
`1`/`←` FS1, `2`/`→` FS2, `3` DRUM, `4` GLOBAL, `5` SAVE, `Esc` EXIT. Details in `docs/specs/gp50-gui-emulator.md`.

### VFX patch and images
```
sh patch/app/build.sh        # builds (nds32le-elf-gcc) and applies to work/patched/sec_62_vfx.bin
sh patch/dsp/build.sh        # builds (arm-none-eabi-gcc) and applies to work/patched/sec_63_vfx.bin
sh effects/gp50_trem/build.sh                                  # sample module (trem.elf)
python3 -I tools/make_effect_gp50.py effects/gp50_trem/trem.elf <output_folder>   # .vfx container
python3 -I tools/build_htfw_gp50.py ...    # assembles the HTFW image (see --help; --selftest recompresses the original byte for byte)
sh tools/sim_app_vfx.sh      # simulates the patched app in nds32le-elf-run
work/.venv/bin/python -I tools/emu_dsp_vfx.py work/patched/sec_63_vfx.bin work/gp50-v1.1.0/sec_67.bin work/gp50-v1.1.0/dsp_ram   # DSP 40/40
work/.venv/bin/python -I tools/emu_dsp_flash.py work/patched/sec_63_vfx.bin work/gp50-v1.1.0/sec_67.bin work/gp50-v1.1.0/dsp_ram   # slot search and erase
```
The scripts only write files; **nothing is sent to the pedal**. `tools/gp50tool.py check <image>` shows what would be flashed without sending anything;
`gp50tool.py flash` should only be used with explicit authorization and a recovery plan (SWD/J7).

### Reading the user IR/NAM slots (only with the device)
```
python3 -I tools/gp50_read_slots.py --dry-run    # prints the two read frames (12 20, 12 24), sends nothing
python3 -I tools/gp50_read_slots.py              # reads the lists and saves work/gp50-v1.1.0/dump/ (the emulator then uses them)
```
Pending: it has never been run on a device.

## Creating effects with the ToneFX SDK

VFX effects can be written, built, tested and previewed with the
[ToneFX VFX Effects SDK](https://github.com/ricardojlrufino/tonefx-vfx-effects-sdk). Its
[VFX specification](https://github.com/ricardojlrufino/vfx-guitar-plugin-spec) is the contract the GP-50 side follows.
The SDK does not have a GP-50 target yet (listed as *planned*); the effect in `effects/gp50_trem/` was made by hand with
`tools/make_effect_gp50.py` and is installed with `tools/gp50_vfx.py`, which needs the spec's `tools/` (`VFX_SPEC_TOOLS`).

## Generated files (`work/`, not in git)

`work/` is generated from Valeton's original image, which is not in this repository. It is ignored by git. To regenerate it,
put the original as `Valeton GP-50 V1.1.0.bin` in the repository root (its SHA-256 starts with `0e14f2b0`) and run:

```
mkdir -p work/gp50-v1.1.0
python3 -I -c "import sys,pathlib; sys.path.insert(0,'tools'); import build_htfw_gp50 as b; \
  [pathlib.Path('work/gp50-v1.1.0','sec_%02x.bin'%t).write_bytes(d) for t,_,d in \
   b.parse(pathlib.Path('Valeton GP-50 V1.1.0.bin').read_bytes())[1]]"   # the original sections (0x62, 0x63, 0x65, 0x66, 0x67)
sh patch/app/build.sh && sh patch/dsp/build.sh                              # work/patched/sec_62_vfx.bin, sec_63_vfx.bin
python3 -I tools/build_htfw_gp50.py "Valeton GP-50 V1.1.0.bin" "work/release/GP-50 V1.1.0 VFX.bin" \
  --sec 0x62=work/patched/sec_62_vfx.bin --sec 0x63=work/patched/sec_63_vfx.bin
python3 -I tools/build_htfw_gp50.py "Valeton GP-50 V1.1.0.bin" "work/release/GP-50 V1.1.0 VFX (so 0x63+0x62).bin" \
  --only 0x63,0x62 --sec 0x62=work/patched/sec_62_vfx.bin --sec 0x63=work/patched/sec_63_vfx.bin
```

The two images reproduce byte for byte (their hashes changed with the header CRC and the new DSP: add the new ones to `KNOWN` in
`tools/gp50tool.py`; SHA-256 in the local note `work/release/LEIAME.md`, not in git). The emulator and the
disassembly also read `work/gp50-v1.1.0/` (`sec_62.dis` is produced by `nds32le-elf-objdump`, see `docs/specs/gp50-firmware-map.md`).
Logs, Ghidra exports and captures from the device are not regenerated: they are kept only on the machine where they were made.

## Summary state

- **Emulator:** the real app boots and draws the GUI; the EFFECT line shows the name of every block (library at `0x1A0000`; CAB and N→S through the
  DSP lists, simulated from `sec_66`). Missing: BT, audio DSP, UART, USB, expression pedal.
- **VFX:** partly proven on two pedals (one effect, slot 1, MOD block). Pending work in [`docs/tasks/vfx-pending.md`](docs/tasks/vfx-pending.md);
  images in `work/release/LEIAME.md`.
- **License:** the emulator decoder derives from the `nds32le-elf-objdump` tables (binutils, GPL) and is marked `GPL-3.0-or-later`
  (`emu/DECODER-NOTES.md`); it is not "clean room". The Valeton firmware must not be redistributed without permission.

## Credits and licenses

This project builds on work by others. Modules copied from other projects keep their license and are listed in
[`tools/vendor/README.md`](tools/vendor/README.md), with the license texts beside them.

- **[OpenGP5](https://github.com/OpenGP5/OpenGP5)** (MIT, © the OpenGP5 contributors): open firmware platform for the GP-5.
  `tools/vendor/gp5tool.py`, `gp5_proto.py`, `htfw.py` and `test_gp5tool.py` (commit `936bf9f`) are its tools; `gp50tool.py`
  adapts its update protocol. License: [`tools/vendor/LICENSE-OpenGP5`](tools/vendor/LICENSE-OpenGP5).
- **[VFX Guitar Plugin Spec](https://github.com/ricardojlrufino/vfx-guitar-plugin-spec)** (MIT, © the VFX Guitar Plugin Spec
  contributors): the VFX file format and the USB command contract. It is a reference: not copied and not a submodule. To
  run `gp50_vfx.py` or the VFX tests, clone it and set `VFX_SPEC_TOOLS` to its `tools/` folder.
- **frost-gp5** (MIT, © Frost contributors, https://github.com/freelender/frost-gp5): an alternative GP-5 firmware built on OpenGP5. It was used as a hardware
  reference (flash map, update protocol, DSP/app split) for this work; the GP-50 tools here are not copies of its code.
- **[ToneFX VFX Effects SDK](https://github.com/ricardojlrufino/tonefx-vfx-effects-sdk)** (by the same author as the VFX spec): the tool to write and test VFX effects; see *Creating effects with the ToneFX SDK*.
- **Ghidra** (Apache 2.0, National Security Agency): the scripts in `tools/ghidra/` run in it, with its NDS32 processor
  module for the analysis.
- **LZO** (LZO1X format, `liblzo2`, GPL): the HTFW images use LZO1X compression; `tools/lzo1x_decode.py` is a checking decoder.
- **binutils** (GPL): the NDS32 decoder tables in `emu/` derive from the `nds32le-elf-objdump` tables (see `emu/DECODER-NOTES.md`).
- **Toolchains, not included:** Arm GNU Toolchain (`arm-none-eabi`) and the Andes NDS32 toolchain (`nds32le-elf`); the
  build scripts only call them (see *Cross toolchains*).
- **Python packages, not included:** `mido`, `python-rtmidi` (MIDI), `unicorn`, `numpy` (DSP tests).

Valeton, GP-5 and GP-50 are trademarks of their owner. This project is unofficial and has no relation with Valeton
or the chip vendor. The original firmware is not in this repository.
