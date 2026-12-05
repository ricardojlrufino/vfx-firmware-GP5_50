# Task: connect the APP (NDS32) to the DSP (Cortex-M4F) in the emulator

**Status: planned, not implemented.** Written on 2026-12-04, after the DSP memory map (`docs/specs/dsp-memmap.md`).
Nothing here was measured on the device.

## Goal
Today the web/Tk emulator runs only the APP (`sec_62.bin`). The DSP link is answered by Python hooks (`0x1574e`, `0x4692c`,
`0x4699c`), and the CAB (ids 0–40) and Tone Clone (ids 0–79) lists come from `sec_66.bin` through hooks in handlers `0x19c9a` / `0x1a052`.
The DSP is tested separately, in `tools/emu_dsp_vfx.py` (Unicorn), by calling individual functions.

Goal: the APP makes the requests over the link and **the DSP firmware answers** (dispatcher `FUN_00006448`, with the VFX patch), without audio.
Expected result: the interface shows what the DSP actually reports (including installed VFX modules) and the VFX flow can be tested
end to end: list, select, install in a slot, check.

## Out of scope
- Audio, I2S, DMA, DSP interrupts, timing, cache.
- Bluetooth, USB and the APP's full `MainApp` (currently skipped by `Machine.boot_gui()`).
- Running the real DSP reset (its tasks). The DSP keeps being called by function, as in `emu_dsp_vfx.py`.

## Starting point (what already exists)
- `emu/run_app.py`: `Machine.boot_gui()`, HLE hooks for the link and lists; `emu/viewer.py` (Tk) and `emu/webui.py` + `emu/webui/`.
- `tools/emu_dsp_vfx.py`: `Emu` class (Unicorn), malloc/flash/reply in a stub, `F_DISPATCH = 0x6448` receives a frame and replies through `F_REPLY = 0x8D10`; `frame(cmd, data)` assembles the frame (CRC-8 poly 7, `u16` size, `u8` 1, `u16 cmd`, `u16 len`, data).
- `tools/dsp_memmap.py`: module selection (`FUN_00005328`), calls with more than 4 arguments (`call7`), windows and block 10 companion.
- Link commands already exercised in the DSP: `0x3000` (VFX list, check, erase, write, read slot).

## Steps

### 1. Map the APP side (read-only, no new code)
- Functions the APP calls to talk to the DSP: `0x4692c`, `0x4699c`, `0x1574e` and the framing layer that uses them.
- Table of commands and responses the APP expects: at minimum `0x2002` (cab list, `0x19990`), `0x7002` (Tone Clone list, `0x19d42`), effect/parameter selection and `0x3000`.
- APP frame format vs. DSP frame format (`frame()` above): check whether they are the same.
- Result: "command → who calls it → what the APP does with the response" table in `docs/specs/gp50-firmware-map.md`.

### 2. Python bridge between the two machines
- A `DspLink` object with the DSP instance (`Emu`) and a response queue.
- APP send hook: read the frame from the APP memory, deliver it to the DSP (`mu.mem_write` + `call(F_DISPATCH, buf, len)`), collect `Emu.replies`.
- Deliver the response to the APP: write where the real response handler would write (as the cab/Tone Clone hooks already do), or call the APP handler with the frame.
- Keep the current HLE hooks as a **fallback mode**, selected by an option, to compare both responses.

### 3. DSP initial state
- Load `sec_63_vfx.bin` (patched), `sec_67.bin` and `work/gp50-v1.1.0/dsp_ram/` as in `emu_dsp_vfx.py`.
- Run `FUN_000065d0` (library load) once at boot; optionally VFX slots from a folder (`SLOT_BASE = 0x80000`).
- Replace the stub malloc with the real size `(n+11)&~7` (already done in `dsp_memmap.py`).

### 4. Lists and selection from the DSP
- Behind the option, replace the cab/Tone Clone hooks with DSP responses and compare them with the current content (they must match for factory effects).
- Effect selection: the APP requests, the DSP runs `FUN_00005328` (for reverb, with the block 10 engine in the companion window).
- VFX modules: they appear in the right block list, with id and name.

### 5. Validation
- Without VFX: the interface looks the same as today (PNG capture before/after with `run_app.py --gui --png`).
- With the test slots from `emu_dsp_vfx.py` (ids `0x7F000002`, `0x7F000005` in MOD; `0x7F000001` in block 7): the lists show the modules and the order by id.
- Slot with bad CRC, wrong target and oversized module: the DSP rejects it, and the APP shows the error without locking up.
- Run `emu/` `make test` and `tools/emu_dsp_vfx.py` (currently 40/40) with no regression.

## Risks and open questions
- The APP may depend on link **timing** (response wait with timeout, ACK, retransmission). If so, the bridge must respond within the same "tick" or simulate the delay.
- The real `MainApp`, currently skipped, owns the link; there may be state (for example, `+0x17B` per block, which chooses the block 10 module) that `boot_gui()` does not initialize.
- The DSP called by function may need more stubs (flash, other commands) than `emu_dsp_vfx.py` already has.
- Byte order and frame size: `emu_dsp_vfx.py` uses the DSP format; it remains to prove that the APP uses the same one.
- The DSP memory measurement is only of the emulated firmware, with no comparison to the device.

## Definition of done
With the option on, the web UI shows CAB, Tone Clone and VFX modules answered by the DSP firmware, the option off reproduces the
current behavior, and the emulator and DSP tests pass.

## Related
- `docs/specs/dsp-memmap.md` (windows, heap, block 8 + block 10).
- `docs/specs/gp50-gui-emulator.md` (current HLE hooks, DSP link section).
- `docs/specs/vfx-gp50.md` (`0x3000` commands and VFX slot plan).
