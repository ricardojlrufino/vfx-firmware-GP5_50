# DSP memory map per block (emulated)

Tool: `NBLK=300 work/.venv/bin/python tools/dsp_memmap.py work/patched/sec_63_vfx.bin work/gp50-v1.1.0/sec_67.bin work/gp50-v1.1.0/dsp_ram`
(`NBLK` = audio blocks of 64 frames per module, default 1; `COMP` = block 10 module loaded into the companion window, default 0).
Full output of the last run (300 blocks): appendix at the end of this file. Reuses the `Emu` from `tools/emu_dsp_vfx.py` (Unicorn). **Nothing measured on the device.**

## Heap (boot only)
The malloc (`FUN_00004634`) is only called by `FUN_00005274` (library load) and by list routines; **effect state does not come from the heap**.
With the real size rule `(n+11)&~7` (the old test used `(n+7)&~7`, which underestimated): **0x500 used of 0x1000, 0xB00 = 2816 bytes remain**
(without VFX slots). The spec's "≈ 3.5 KB" was an estimate; this is the emulated value. The heap bounds (`0x20003AE8–0x20004AE8`) come from the existing test and were not reconfirmed in the firmware.

## Windows per block (module state = leftover of the code window)
| Block | Window 1 | Largest code | Largest state touched (high-water) | Window 2 (`0x28…`) |
|---|---|---|---|---|
| 0 | 0xC00 | 0xA60 | 0xA88 | — |
| 1 | 0x2C00 | 0x1910 | 0x2A94 | — |
| 2 | 0x1000 | 0xCA4 | 0xCB8 | 0x1400 |
| 3 | 0x2C00 | 0x291C | 0x293C | 0x1800 |
| 4 | 0x1800 | 0x808 | 0x81C | 0xC00 |
| 5 | 0x1400 | 0x1394 | 0x13C4 | 0x800 |
| 6 (MOD, VFX) | 0x2000 | 0x1020 | 0x17A8 | — |
| 7 | 0xC400 | 0x1110 | 0xBECD | — |
| 8 (reverb) | 0x7000 | 0x118 (adapter) | **0x6CBC** with the engine loaded (see below) | — |
| 9 | 0x4400 (same `dst` as block 3) | 0x1910 | 0x194C | 0x2400 |

## Block 8 (reverb): adapter + engine in block 10
- Each factory reverb module is only 0xC8–0x118 bytes: it converts the parameters, stores the state at `0x100184D0` and jumps through a pointer at `0x10018800` (init) / `0x10018804` (process).
- Those pointers belong to the **engine**, which the firmware loads with `FUN_00005328(10, idx, companion window)` in `FUN_0000662c`, when the block's state byte `+0x17B` is not `0xFF`. Block 10 has 2 modules: 0 = engine (`init=0x10018EBD`), 1 = empty (`bx lr`).
- The window table (`0x200016F8`) has **one pair per block**: main window and companion window. The companion is the **tail** of the main one (block 8: `0x10018800`, 0x6C00 of a window `0x10018400`, 0x7000). Only blocks 5 (`0x10009000`, 0x1000) and 8 have a companion with a size. In block 5 the module code (≥ 0xEB0) already invades that tail, so no separate companion can be in use; the block 5 `comp_hw` column in the output is only the module's own state and should be ignored.
- With the engine not loaded, `process` jumps to PC=0 (which is what the first measurement showed). With `COMP=0`: **0 errors in the 10 modules**, total state 0x6CBC of 0x7000 (companion 0x68BC of 0x6C00; headroom ≈ 0x344 bytes). All 10 modules give the same value: it is the engine layout, not the adapter's.
- **Not deciphered:** the block 10 index the firmware uses per module (byte `+0x17B`). I assumed 0 (the engine). 300 blocks in block 8; the 700-block test below was done before loading the engine.
- Consequence for VFX in the reverb: a VFX reverb module would have to bring its own engine (or use block 10's) and fit in the 0x7000 window, with about 0x344 bytes of headroom over the current engine.

## Multi-block test (NBLK=700, ≈ 1 s at 44.1 kHz)
Each module: `init` and 700 calls to `process` (64 frames) with stereo noise ±0.5 and parameters in sequence: all 50, all 0, all 100, then random values 0–100 every 50 blocks.
**Result: no module touched more memory than in the 1-block run** (high-water and out-of-window writes identical in the modules with code, except block 8, measured later). Checked by sampling (300 blocks): `process` changes the buffer, and the delay (block 7) writes ~20 KB and wraps around inside the same window, so the circular buffers are allocated entirely in `init`/the window, and do not grow over time. Exception: block 5, module 0, did not change the signal with those parameters (only 52 bytes written).

## Flash layout written by the image (V1.1.0 + VFX, 2026-12-05)

What `gp50tool check "GP-50 V1.1.0 VFX.bin" --sections all` reports, with the end address added. The section sizes are the VFX image's (`0x63` and `0x62` are the patched ones; the original `0x63` is 0xBD38 bytes and `0x62` 0x15C6C0). Flashed on the pedal in full on 2026-12-05.

| Section | Name | Size (bytes) | CRC | Where | Range | Packets |
|---|---|---|---|---|---|---|
| `0x63` | dsp | 50,060 (0xC38C) | `a936` | DSP flash from `0x4000` (DSP firmware) | `0x4000`–`0x1038B` | 2,635 |
| `0x67` | dsp-data | 357,352 (0x573E8) | `ac5e` | DSP flash from `0x14000` (DSP module library) | `0x14000`–`0x6B3E7` | 18,809 |
| `0x66` | models | 278,500 (0x43FE4) | `515a` | DSP flash from `0x114000` (cab / Tone Clone data) | `0x114000`–`0x157FE3` | 14,658 |
| `0x62` | app | 1,431,416 (0x15D778) | `135f` | control processor flash from `0x10000` (app) | `0x10000`–`0x16D777` | 75,338 |
| `0x65` | presets | 184,320 (0x2D000) | `c29d` | control processor flash from `0x190000` (factory presets, app library) | `0x190000`–`0x1BCFFF` | 9,702 |

The first three are in the **DSP's** flash and the last two in the **controller's**: the two flashes are separate (map 5.6).

DSP flash, in address order (up to the end of the user area; the chip's total size is not known here):

| Range | Content |
|---|---|
| `0x0000`–`0x3FFF` | not written by the image; content not analysed |
| `0x4000`–`0x1038B` | `0x63` DSP firmware (limit of the section: 0x10000; the patch adds code after `0xFD38`) |
| `0x14000`–`0x6B3E7` | `0x67` module library (93 modules; the DSP reads it at boot with `FUN_00005274(0x14000)`) |
| `0x6B3E8`–`0x113FFF` | no reference found in the firmware (~675 KB); the VFX slots are up to 8 pieces of 16 KB with no data, searched from `0x6C000` at boot (`vfx-gp50.md` 5.9; before: `0x80000`–`0xFFFFF`, 64 KB each, map 5.6, this file's neighbour `vfx-gp50.md` 5.7) |
| `0x114000`–`0x157FE3` | `0x66` cabs / Tone Clone |
| `0x158000`–`0x1CFFFF` | user area: IR index (up to 100 entries of 0x48 bytes) and data (map 5.1) |

Consequences seen on the pedal:
- The VFX slots lie in the gap between `0x67` and `0x66`. Slots 2–8 did **not** read as erased (see `vfx-gp50.md` 5.7), so the gap is not empty: what it holds is unknown. An update that erases the whole range of a section (the loader's erase around each section is not known) could reach it; whether the full image's `0x67` or `0x66` erased slot 1 is checked in the tests after this flash.
- With the first patch the VFX tremolo lived at `0x80000`. That address is also a 16 KB boundary of the new search, which keeps a piece that already holds a VFX (its slot number may change).
- The image does not write the factory loader (`0x0`–`0xFFFF` of the controller flash), the user presets (`0x177000`–`0x18FFFF`, controller) or the global settings.

## Chip RAM (hardware) and the `0x29000000` region — **to be confirmed**
**RAM of the chips** (from the OpenGP5 linker scripts `platform/dsp/link.ld`, `platform/nds32/start/app.ld` and `docs/platform/hardware.md`; they describe the **GP-5** platform, **not read from the GP-50 or from its original firmware**; same SoC is an assumption):
| Chip | Region | Size | Use (in OpenGP5, not in the original firmware) |
|---|---|---|---|
| DSP (Cortex-M4F) | `0x10000000–0x1001FFFF` | 128 KB | `LARGE` buffers 122 KB (`0x10000000–0x1001E7FF`) + audio DMA 6 KB at the top |
| DSP (Cortex-M4F) | `0x20000000–0x20007FFF` | 32 KB | variables 19.5 KB, stack 4 KB, platform 5 KB |
| Control (NDS32) | `0x20000000–0x20047FFF` | 288 KB | app `0x20004000–0x20044000` (256 KB), stack `0x20003000–0x20004000` |
So the DSP has about **160 KB** of RAM, not 32 KB. The 32 KB is only the `0x2000…` bank. To confirm on the GP-50: the original firmware's own map (the `0x1001F400` zeroing and the window table `0x200016F8` suggest the same 128 KB, but the size of the `0x2000…` bank was not checked).

**Who accesses `0x29000000` (found by search in the DSP, section `0x63` disassembled as Thumb-2 at base `0x4000`; sections `0x62`, `0x65`–`0x67` have no aligned literal `0x29000000` that is an obvious reference, other matches were instruction bytes):**
- `0xE6C8`: the *scatter-load* entry that zeroes **`0x29000000`, 0xD7580 bytes** at boot (already known).
- `0x85B4` (literal) loaded at `0x8582` by an init routine that stores it in a state structure at `0x20003A4C+0x6C` (field `+0x28`), with `+0x2C` = **`0x0006BAC0`** loaded from `0x85B8` and also stored in `+0x30`.
- `0x868C` (literal) stored in the same field `+0x28` by the routine at `0x8668`.
- No other code reference to `0x29000000` found.

**What it looks like (hypothesis, not confirmed): the LOOPER buffer.**
- The state structure has a state byte (`+0` flags, `+1` state 0–5 dispatched by `tbb` at `0x862C` to `0x8668`, `0x8690`, `0x86C8`, `0x8774`, `0x87DC`), a start pointer (`+0x28`), a maximum length (`+0x2C`), a loop length (`+0x30`), a position (`+0x34`) and float volumes (`+0x18…+0x24`). It reads like a record / play / overdub state machine.
- The app has the strings `LOOPER`, `Record`, `Recording`, `Overdub`, `MidiCCLooperRec`, `MidiCCLooperPlayVol`, etc.
- `0x6BAC0` = 441,024 and `0xD7580` = 2 × 441,024 = 882,048. At 44.1 kHz, 441,024 is **10.0005 s**. So the region fits **10 s of mono int16** (or 5 s stereo int16, or 5 s of mono float32). Which of these is **not determined** (the unit of `+0x2C` and the sample format were not traced).
- Consequence if confirmed: `0x29000000` is **not** free RAM for VFX modules and is **not** where delay/reverb keep their state. It would be a dedicated looper memory (probably external, since 860 KB does not fit in the 160 KB of internal RAM).
- To confirm: trace in the emulator the writes to `0x29000000` while the looper is recording (needs the audio loop and the looper commands, not emulated), or check the looper maximum time on the pedal (the spec says about 10 s?), and confirm that the part is external RAM (PSRAM/SDRAM) on the board.

**Delay (answer to "how does it fit"):** per `gp50-firmware-map.md` the first delay keeps **22,050 samples in fp16 (44,100 bytes), one sample written and one skipped (half rate), about 1 s**, in the leftover of its 0xC400 window. So it fits in the internal RAM by using half-precision floats and half the sample rate, not by having a lot of memory.

## Limits of this measurement
- State that depends on events (live module change, different BPM, `on=0`, parameters outside 0–100) was not exercised; the high-water applies to the tested path. 1 s proves nothing about long times (slow LFOs, reverb tails).
- Block 10 has a null main window in the table; only module 0 (engine) was used, as a companion to block 8.
- Blocks 3 and 9 use the same window 1 (`0x10004800`): they are mutually exclusive in RAM (AMP vs Tone Clone).
- Window 2 / writes at `0x2800xxxx`: coprocessor region, measured as writes only; the meaning of each range was not deciphered.
- No interrupts, audio loop, DMA or cache.

## Appendix: full output (`NBLK=300`, block 10 engine in block 8's companion window, 0 errors)

```text
== boot (library load) ==
  malloc(0x40) from 0x52a6: 0x48 bytes at 0x20003ae8
  malloc(0x8) from 0x52ca: 0x10 bytes at 0x20003b30
  malloc(0x34) from 0x52ca: 0x38 bytes at 0x20003b40
  malloc(0x2c) from 0x52ca: 0x30 bytes at 0x20003b78
  malloc(0x84) from 0x52ca: 0x88 bytes at 0x20003ba8
  malloc(0x8) from 0x52ca: 0x10 bytes at 0x20003c30
  malloc(0x18) from 0x52ca: 0x20 bytes at 0x20003c40
  malloc(0x30) from 0x52ca: 0x38 bytes at 0x20003c60
  malloc(0x2c) from 0x52ca: 0x30 bytes at 0x20003c98
  malloc(0x2c) from 0x52ca: 0x30 bytes at 0x20003cc8
  malloc(0x8) from 0x52ca: 0x10 bytes at 0x20003cf8
  malloc(0xc) from 0x52ca: 0x10 bytes at 0x20003d08
  malloc(0xe8) from 0xfdba: 0xf0 bytes at 0x20003d18
  malloc(0xc) from 0xfebc: 0x10 bytes at 0x20003e08
  malloc(0x38) from 0xfebc: 0x40 bytes at 0x20003e18
  malloc(0x30) from 0xfebc: 0x38 bytes at 0x20003e58
  malloc(0x88) from 0xfebc: 0x90 bytes at 0x20003e90
  malloc(0x1c) from 0xfebc: 0x20 bytes at 0x20003f20
  malloc(0x34) from 0xfebc: 0x38 bytes at 0x20003f40
  malloc(0x30) from 0xfebc: 0x38 bytes at 0x20003f78
  malloc(0x30) from 0xfebc: 0x38 bytes at 0x20003fb0
  heap used 0x500 of 0x1000; free 0xb00 (2816 bytes)
  library header 0x20003d1c, 11 blocks

== per block: window and modules ==

block 0: 2 modules, window dst=0x10000000 size=0xc00 dst2=0x28004000 size2=0x0
  mod  0 code= 0xa60 data=   0x0 win1_used= 0xa60+state_hw= 0xa88/0xc00 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  1 code=   0x0 data=   0x0 win1_used=   0x0+state_hw=   0x0/0xc00 win2_written=   0x0/0x0 sram_other=  0x0 []

block 1: 13 modules, window dst=0x10000c00 size=0x2c00 dst2=0x28004000 size2=0x0
  mod  0 code= 0x92c data=   0x0 win1_used= 0x92c+state_hw= 0xa48/0x2c00 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  1 code=0x148c data=   0x0 win1_used=0x148c+state_hw=0x15e8/0x2c00 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  2 code= 0xcb4 data=   0x0 win1_used= 0xcb4+state_hw=0x1170/0x2c00 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  3 code= 0xa58 data=   0x0 win1_used= 0xa58+state_hw= 0xbac/0x2c00 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  4 code=0x1910 data=   0x0 win1_used=0x1910+state_hw=0x1b38/0x2c00 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  5 code= 0x4b8 data=   0x0 win1_used= 0x4b8+state_hw= 0x4d8/0x2c00 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  6 code= 0x9e8 data=   0x0 win1_used= 0x9e8+state_hw= 0xa1c/0x2c00 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  7 code= 0x99c data=   0x0 win1_used= 0x99c+state_hw= 0xa10/0x2c00 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  8 code=0x1224 data=   0x0 win1_used=0x1224+state_hw=0x26f0/0x2c00 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  9 code=0x120c data=   0x0 win1_used=0x120c+state_hw=0x26d8/0x2c00 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod 10 code=0x156c data=   0x0 win1_used=0x156c+state_hw=0x2a94/0x2c00 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod 11 code=0x1380 data=   0x0 win1_used=0x1380+state_hw=0x16e0/0x2c00 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod 12 code=   0x0 data=   0x0 win1_used=   0x0+state_hw=   0x0/0x2c00 win2_written=   0x0/0x0 sram_other=  0x0 []

block 2: 11 modules, window dst=0x10003800 size=0x1000 dst2=0x28004000 size2=0x1400
  mod  0 code= 0x578 data= 0x554 win1_used= 0x578+state_hw= 0x58c/0x1000 win2_written=   0x0/0x1400 sram_other=0x294 []
       write 0x2800064c..0x280008e0 (660 B)
  mod  1 code= 0x38c data= 0x478 win1_used= 0x38c+state_hw= 0x398/0x1000 win2_written=   0x0/0x1400 sram_other=0x21c []
       write 0x2800064c..0x28000868 (540 B)
  mod  2 code= 0x574 data= 0x608 win1_used= 0x574+state_hw= 0x588/0x1000 win2_written=   0x0/0x1400 sram_other=0x2cf []
       write 0x2800064c..0x2800091b (719 B)
  mod  3 code= 0x4b4 data= 0x594 win1_used= 0x4b4+state_hw= 0x4c8/0x1000 win2_written=   0x0/0x1400 sram_other=0x258 []
       write 0x2800064c..0x280008a4 (600 B)
  mod  4 code= 0x348 data= 0x7bc win1_used= 0x348+state_hw= 0x34c/0x1000 win2_written=   0x0/0x1400 sram_other=0x2bc []
       write 0x2800064c..0x28000908 (700 B)
  mod  5 code= 0xca4 data= 0x4b8 win1_used= 0xca4+state_hw= 0xcb8/0x1000 win2_written=   0x0/0x1400 sram_other=0x29c []
       write 0x2800064c..0x280008e8 (668 B)
  mod  6 code= 0x4b0 data= 0x88c win1_used= 0x4b0+state_hw= 0x4c0/0x1000 win2_written=   0x0/0x1400 sram_other=0x313 []
       write 0x2800064c..0x2800095f (787 B)
  mod  7 code= 0x138 data= 0x35c win1_used= 0x138+state_hw= 0x140/0x1000 win2_written=   0x0/0x1400 sram_other= 0x7c []
       write 0x2800064c..0x280006c8 (124 B)
  mod  8 code= 0x148 data= 0x338 win1_used= 0x148+state_hw= 0x150/0x1000 win2_written=   0x0/0x1400 sram_other= 0x94 []
       write 0x2800064c..0x280006e0 (148 B)
  mod  9 code= 0xadc data= 0x71c win1_used= 0xadc+state_hw= 0xb00/0x1000 win2_written=   0x0/0x1400 sram_other=0x393 []
       write 0x2800064c..0x280009df (915 B)
  mod 10 code=   0x0 data=   0x0 win1_used=   0x0+state_hw=   0x0/0x1000 win2_written=   0x0/0x1400 sram_other=  0x0 []

block 3: 33 modules, window dst=0x10004800 size=0x2c00 dst2=0x28005400 size2=0x1800
  mod  0 code= 0x460 data= 0x5dc win1_used= 0x460+state_hw= 0x474/0x2c00 win2_written=   0x0/0x1800 sram_other=0x2b8 []
       write 0x28000e60..0x28001118 (696 B)
  mod  1 code=0x101c data= 0x6d8 win1_used=0x101c+state_hw=0x104c/0x2c00 win2_written=   0x0/0x1800 sram_other=0x2d3 []
       write 0x28000e60..0x28001133 (723 B)
  mod  2 code= 0x6f4 data= 0x6ac win1_used= 0x6f4+state_hw= 0x720/0x2c00 win2_written=   0x0/0x1800 sram_other=0x2fc []
       write 0x28000e60..0x2800115c (764 B)
  mod  3 code= 0xec4 data= 0x658 win1_used= 0xec4+state_hw= 0xee4/0x2c00 win2_written=   0x0/0x1800 sram_other=0x338 []
       write 0x28000e60..0x28001198 (824 B)
  mod  4 code= 0xe78 data= 0x26c win1_used= 0xe78+state_hw= 0xe9c/0x2c00 win2_written=   0x0/0x1800 sram_other= 0x73 []
       write 0x28000e60..0x28000ed3 (115 B)
  mod  5 code= 0x948 data= 0x540 win1_used= 0x948+state_hw= 0x974/0x2c00 win2_written=   0x0/0x1800 sram_other=0x28f []
       write 0x28000e60..0x280010ef (655 B)
  mod  6 code= 0x7b8 data= 0x6bc win1_used= 0x7b8+state_hw= 0x7d8/0x2c00 win2_written=   0x0/0x1800 sram_other=0x2f3 []
       write 0x28000e60..0x28001153 (755 B)
  mod  7 code=0x1120 data= 0x8e4 win1_used=0x1120+state_hw=0x1150/0x2c00 win2_written=   0x0/0x1800 sram_other=0x413 []
       write 0x28000e60..0x28001273 (1043 B)
  mod  8 code=0x132c data= 0x968 win1_used=0x132c+state_hw=0x1364/0x2c00 win2_written=   0x0/0x1800 sram_other=0x500 []
       write 0x28000e60..0x28001360 (1280 B)
  mod  9 code=0x1470 data= 0x5f0 win1_used=0x1470+state_hw=0x14a0/0x2c00 win2_written=   0x0/0x1800 sram_other=0x2c0 []
       write 0x28000e60..0x28001120 (704 B)
  mod 10 code=0x10a0 data= 0x668 win1_used=0x10a0+state_hw=0x10d0/0x2c00 win2_written=   0x0/0x1800 sram_other=0x2d3 []
       write 0x28000e60..0x28001133 (723 B)
  mod 11 code=0x11cc data= 0x6d8 win1_used=0x11cc+state_hw=0x11fc/0x2c00 win2_written=   0x0/0x1800 sram_other=0x3b3 []
       write 0x28000e60..0x28001213 (947 B)
  mod 12 code= 0x4f4 data= 0x730 win1_used= 0x4f4+state_hw= 0x518/0x2c00 win2_written=   0x0/0x1800 sram_other=0x410 []
       write 0x28000e60..0x28001270 (1040 B)
  mod 13 code=0x1390 data= 0x5e4 win1_used=0x1390+state_hw=0x13b4/0x2c00 win2_written=   0x0/0x1800 sram_other=0x2b3 []
       write 0x28000e60..0x28001113 (691 B)
  mod 14 code= 0x604 data= 0x564 win1_used= 0x604+state_hw= 0x624/0x2c00 win2_written=   0x0/0x1800 sram_other=0x28f []
       write 0x28000e60..0x280010ef (655 B)
  mod 15 code=0x10b4 data= 0x5a0 win1_used=0x10b4+state_hw=0x10e4/0x2c00 win2_written=   0x0/0x1800 sram_other=0x3af []
       write 0x28000e60..0x2800120f (943 B)
  mod 16 code= 0x688 data= 0x4a0 win1_used= 0x688+state_hw= 0x6ac/0x2c00 win2_written=   0x0/0x1800 sram_other=0x24f []
       write 0x28000e60..0x280010af (591 B)
  mod 17 code=0x14f8 data= 0x978 win1_used=0x14f8+state_hw=0x1528/0x2c00 win2_written=   0x0/0x1800 sram_other=0x413 []
       write 0x28000e60..0x28001273 (1043 B)
  mod 18 code=0x1518 data= 0x954 win1_used=0x1518+state_hw=0x1548/0x2c00 win2_written=   0x0/0x1800 sram_other=0x410 []
       write 0x28000e60..0x28001270 (1040 B)
  mod 19 code=0x18a0 data= 0x63c win1_used=0x18a0+state_hw=0x18c4/0x2c00 win2_written=   0x0/0x1800 sram_other=0x373 []
       write 0x28000e60..0x280011d3 (883 B)
  mod 20 code=0x16f0 data= 0x614 win1_used=0x16f0+state_hw=0x1710/0x2c00 win2_written=   0x0/0x1800 sram_other=0x353 []
       write 0x28000e60..0x280011b3 (851 B)
  mod 21 code=0x1208 data= 0x5ac win1_used=0x1208+state_hw=0x1228/0x2c00 win2_written=   0x0/0x1800 sram_other=0x394 []
       write 0x28000e60..0x280011f4 (916 B)
  mod 22 code=0x1224 data= 0x8f4 win1_used=0x1224+state_hw=0x1248/0x2c00 win2_written=   0x0/0x1800 sram_other=0x413 []
       write 0x28000e60..0x28001273 (1043 B)
  mod 23 code=0x1244 data= 0x88c win1_used=0x1244+state_hw=0x1268/0x2c00 win2_written=   0x0/0x1800 sram_other=0x413 []
       write 0x28000e60..0x28001273 (1043 B)
  mod 24 code= 0xb6c data= 0x5ac win1_used= 0xb6c+state_hw= 0xb8c/0x2c00 win2_written=   0x0/0x1800 sram_other=0x313 []
       write 0x28000e60..0x28001173 (787 B)
  mod 25 code=0x291c data= 0x60c win1_used=0x291c+state_hw=0x293c/0x2c00 win2_written=   0x0/0x1800 sram_other=0x3d3 []
       write 0x28000e60..0x28001233 (979 B)
  mod 26 code=0x2064 data= 0x690 win1_used=0x2064+state_hw=0x2094/0x2c00 win2_written=   0x0/0x1800 sram_other=0x3f8 []
       write 0x28000e60..0x28001258 (1016 B)
  mod 27 code= 0xd44 data= 0x3b4 win1_used= 0xd44+state_hw= 0xd78/0x2c00 win2_written=   0x0/0x1800 sram_other=0x11c []
       write 0x28000e60..0x28000f7c (284 B)
  mod 28 code= 0x408 data= 0x218 win1_used= 0x408+state_hw= 0x41c/0x2c00 win2_written=   0x0/0x1800 sram_other= 0x94 []
       write 0x28000e60..0x28000ef4 (148 B)
  mod 29 code= 0x730 data= 0x608 win1_used= 0x730+state_hw= 0x754/0x2c00 win2_written=   0x0/0x1800 sram_other=0x318 []
       write 0x28000e60..0x28001178 (792 B)
  mod 30 code=0x18c8 data= 0x264 win1_used=0x18c8+state_hw=0x18f8/0x2c00 win2_written=   0x0/0x1800 sram_other=0x1b4 []
       write 0x28000e60..0x28001014 (436 B)
  mod 31 code=0x18c0 data= 0x264 win1_used=0x18c0+state_hw=0x18f0/0x2c00 win2_written=   0x0/0x1800 sram_other=0x1b4 []
       write 0x28000e60..0x28001014 (436 B)
  mod 32 code=   0x0 data=   0x0 win1_used=   0x0+state_hw=   0x0/0x2c00 win2_written=   0x0/0x1800 sram_other=  0x0 []

block 4: 1 modules, window dst=0x10007400 size=0x1800 dst2=0x28006c00 size2=0xc00
  mod  0 code= 0x808 data= 0x74c win1_used= 0x808+state_hw= 0x81c/0x1800 win2_written=   0x0/0xc00 sram_other=0x27fb []
       write 0x28001600..0x28003df3 (10227 B)
       write 0x28003df4..0x28003dfc (8 B)

block 5: 6 modules, window dst=0x10008c00 size=0x1400 dst2=0x28007800 size2=0x800
  mod  0 code= 0xff4 data= 0x174 win1_used= 0xff4+state_hw=0x1024/0x1400 win2_written=   0x0/0x800 sram_other= 0xd4 comp_hw=0xc24/0x1000 []
       write 0x28003e70..0x28003f44 (212 B)
  mod  1 code= 0xff4 data= 0x174 win1_used= 0xff4+state_hw=0x1024/0x1400 win2_written=   0x0/0x800 sram_other= 0xd4 comp_hw=0xc24/0x1000 []
       write 0x28003e70..0x28003f44 (212 B)
  mod  2 code= 0xeb0 data= 0x174 win1_used= 0xeb0+state_hw= 0xee0/0x1400 win2_written=   0x0/0x800 sram_other= 0xd4 comp_hw=0xae0/0x1000 []
       write 0x28003e70..0x28003f44 (212 B)
  mod  3 code= 0xff4 data= 0x174 win1_used= 0xff4+state_hw=0x1024/0x1400 win2_written=   0x0/0x800 sram_other= 0xd4 comp_hw=0xc24/0x1000 []
       write 0x28003e70..0x28003f44 (212 B)
  mod  4 code=0x1394 data= 0x174 win1_used=0x1394+state_hw=0x13c4/0x1400 win2_written=   0x0/0x800 sram_other= 0xd4 comp_hw=0xfc4/0x1000 []
       write 0x28003e70..0x28003f44 (212 B)
  mod  5 code=   0x0 data=   0x0 win1_used=   0x0+state_hw=   0x0/0x1400 win2_written=   0x0/0x800 sram_other=  0x0 comp=0x1000 []

block 6: 12 modules, window dst=0x1000a000 size=0x2000 dst2=0x28008000 size2=0x0
  mod  0 code=0x1020 data=   0x0 win1_used=0x1020+state_hw=0x17a8/0x2000 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  1 code= 0x7b8 data=   0x0 win1_used= 0x7b8+state_hw= 0xf00/0x2000 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  2 code= 0x5d4 data=   0x0 win1_used= 0x5d4+state_hw= 0xdd4/0x2000 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  3 code= 0x5d4 data=   0x0 win1_used= 0x5d4+state_hw= 0xdd4/0x2000 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  4 code= 0x5d0 data=   0x0 win1_used= 0x5d0+state_hw= 0x670/0x2000 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  5 code= 0x9b8 data=   0x0 win1_used= 0x9b8+state_hw= 0xac0/0x2000 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  6 code= 0xa08 data=   0x0 win1_used= 0xa08+state_hw= 0xf2c/0x2000 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  7 code= 0x620 data=   0x0 win1_used= 0x620+state_hw= 0xe0c/0x2000 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  8 code= 0x164 data=   0x0 win1_used= 0x164+state_hw= 0x16d/0x2000 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  9 code= 0x528 data=   0x0 win1_used= 0x528+state_hw= 0x658/0x2000 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod 10 code= 0x4f8 data=   0x0 win1_used= 0x4f8+state_hw= 0x6f8/0x2000 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod 11 code=   0x0 data=   0x0 win1_used=   0x0+state_hw=   0x0/0x2000 win2_written=   0x0/0x0 sram_other=  0x0 []

block 7: 11 modules, window dst=0x1000c000 size=0xc400 dst2=0x28008000 size2=0x0
  mod  0 code= 0x6bc data=   0x0 win1_used= 0x6bc+state_hw=0xb325/0xc400 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  1 code= 0xd28 data=   0x0 win1_used= 0xd28+state_hw=0xba21/0xc400 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  2 code= 0x558 data=   0x0 win1_used= 0x558+state_hw=0x5bd8/0xc400 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  3 code= 0xb38 data=   0x0 win1_used= 0xb38+state_hw=0xb8f0/0xc400 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  4 code= 0xa34 data=   0x0 win1_used= 0xa34+state_hw=0xb919/0xc400 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  5 code= 0xad0 data=   0x0 win1_used= 0xad0+state_hw=0xb868/0xc400 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  6 code= 0x820 data=   0x0 win1_used= 0x820+state_hw=0xb4c1/0xc400 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  7 code=0x1110 data=   0x0 win1_used=0x1110+state_hw=0xbecd/0xc400 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  8 code= 0xbc4 data=   0x0 win1_used= 0xbc4+state_hw=0xb85d/0xc400 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod  9 code= 0x6d8 data=   0x0 win1_used= 0x6d8+state_hw=0xb34d/0xc400 win2_written=   0x0/0x0 sram_other=  0x0 []
  mod 10 code=   0x0 data=   0x0 win1_used=   0x0+state_hw=   0x0/0xc400 win2_written=   0x0/0x0 sram_other=  0x0 []

block 8: 11 modules, window dst=0x10018400 size=0x7000 dst2=0x28008000 size2=0x0
  mod  0 code=  0xd0 data=   0x0 win1_used=  0xd0+state_hw=0x6cbc/0x7000 win2_written=   0x0/0x0 sram_other=  0x0 comp_hw=0x68bc/0x6c00 []
  mod  1 code=  0xc8 data=   0x0 win1_used=  0xc8+state_hw=0x6cbc/0x7000 win2_written=   0x0/0x0 sram_other=  0x0 comp_hw=0x68bc/0x6c00 []
  mod  2 code=  0xd8 data=   0x0 win1_used=  0xd8+state_hw=0x6cbc/0x7000 win2_written=   0x0/0x0 sram_other=  0x0 comp_hw=0x68bc/0x6c00 []
  mod  3 code=  0xcc data=   0x0 win1_used=  0xcc+state_hw=0x6cbc/0x7000 win2_written=   0x0/0x0 sram_other=  0x0 comp_hw=0x68bc/0x6c00 []
  mod  4 code=  0xdc data=   0x0 win1_used=  0xdc+state_hw=0x6cbc/0x7000 win2_written=   0x0/0x0 sram_other=  0x0 comp_hw=0x68bc/0x6c00 []
  mod  5 code= 0x100 data=   0x0 win1_used= 0x100+state_hw=0x6cbc/0x7000 win2_written=   0x0/0x0 sram_other=  0x0 comp_hw=0x68bc/0x6c00 []
  mod  6 code=  0xd8 data=   0x0 win1_used=  0xd8+state_hw=0x6cbc/0x7000 win2_written=   0x0/0x0 sram_other=  0x0 comp_hw=0x68bc/0x6c00 []
  mod  7 code=  0xcc data=   0x0 win1_used=  0xcc+state_hw=0x6cbc/0x7000 win2_written=   0x0/0x0 sram_other=  0x0 comp_hw=0x68bc/0x6c00 []
  mod  8 code=  0xcc data=   0x0 win1_used=  0xcc+state_hw=0x6cbc/0x7000 win2_written=   0x0/0x0 sram_other=  0x0 comp_hw=0x68bc/0x6c00 []
  mod  9 code= 0x118 data=   0x0 win1_used= 0x118+state_hw=0x6cbc/0x7000 win2_written=   0x0/0x0 sram_other=  0x0 comp_hw=0x68bc/0x6c00 []
  mod 10 code=   0x0 data=   0x0 win1_used=   0x0+state_hw=   0x0/0x7000 win2_written=   0x0/0x0 sram_other=  0x0 comp=0x6c00 []

block 9: 1 modules, window dst=0x10004800 size=0x4400 dst2=0x28005400 size2=0x2400
  mod  0 code=0x1910 data= 0xd2c win1_used=0x1910+state_hw=0x194c/0x4400 win2_written= 0x410/0x2400 sram_other=0x2f50 []
       write 0x28000e60..0x28003db0 (12112 B)

block 10: 2 modules, window dst=0x0 size=0x0 dst2=0x0 size2=0x0
  (last block: copied raw, no init/process)
```
