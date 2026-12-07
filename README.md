# Valeton GP-50: reverse engineering, VFX support and emulator

Work on the **V1.1.0** firmware of the Valeton GP-50 multi-effects pedal (NDS32 controller with FreeRTOS + LVGL, 160x128 display;
Cortex-M4F DSP). The project has two central goals, which feed each other:

1. **Reverse engineering and VFX support.** Map the firmware (app, DSP, effect library, protocol of the link between
   processors) and, from that, add support for **VFX** (programmable effects installed without reflashing the
   firmware): patches for the app and the DSP, a sample effect and the tools to assemble the images.
2. **App emulator.** Run the real `sec_62.bin` on our own NDS32 core and see the interface working (LCD, keys,
   encoders, LEDs) in the browser or in a window, without the pedal. It serves to understand the firmware and test the patch without hardware.

> **VFX support is incomplete.** The patched image ran on a real pedal and one modulation effect was installed in slot 1 and heard
> (`docs/specs/vfx-gp50.md` 5.7 and 5.8). Only one slot works, and overwriting an installed effect freezes the pedal. What is missing:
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
- Folder structure **next to** this directory (the scripts use relative paths):

  ```
  GP-5-50/
    GP50/            <- this project
    frost-work/      <- toolchains (below)
    OpenGP5/         <- GP-5/GP-50 tools (htfw.py, gp5tool.py, gp5_link.py) and platform docs
  ```

### Cross toolchains (in `../frost-work/toolchains/`)
| For what | Toolchain | Expected path |
|---|---|---|
| App patch, reference simulator, disassembly | **Andes NDS32** `nds32le-elf-mculib-v3s` (`-gcc`, `-ld`, `-objdump`, `-run`) | `../frost-work/toolchains/andes/v3s/nds32le-elf-mculib-v3s/bin/` |
| DSP patch and VFX effects | **GNU Arm Embedded** (`arm-none-eabi-gcc`, 14.2.rel1) | `../frost-work/toolchains/arm/bin/` |

The emulator accepts another Andes toolchain through the `ANDES_PREFIX` variable (used only in the tests).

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
```
The scripts only write files; **nothing is sent to the pedal**. `tools/gp50tool.py check <image>` shows what would be flashed without sending anything;
`gp50tool.py flash` should only be used with explicit authorization and a recovery plan (SWD/J7).

### Reading the user IR/NAM slots (only with the device)
```
python3 -I tools/gp50_read_slots.py --dry-run    # prints the two read frames (12 20, 12 24), sends nothing
python3 -I tools/gp50_read_slots.py              # reads the lists and saves work/gp50-v1.1.0/dump/ (the emulator then uses them)
```
Pending: it has never been run on a device.

## Summary state

- **Emulator:** the real app boots and draws the GUI; the EFFECT line shows the name of every block (library at `0x1A0000`; CAB and N→S through the
  DSP lists, simulated from `sec_66`). Missing: BT, audio DSP, UART, USB, expression pedal.
- **VFX:** partly proven on the pedal (one effect, one slot, MOD block). Pending work in [`docs/tasks/vfx-pending.md`](docs/tasks/vfx-pending.md);
  images in `work/release/LEIAME.md`.
- **License:** the emulator decoder derives from the `nds32le-elf-objdump` tables (binutils, GPL) and is marked `GPL-3.0-or-later`
  (`emu/DECODER-NOTES.md`); it is not "clean room". The Valeton firmware must not be redistributed without permission.
