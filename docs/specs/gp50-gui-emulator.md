# GP-50 user interface emulator (display + buttons): investigation

Date: 2026-12-04. Initial source: analysis (`work/app_all.c`, decompiled from `sec_62.bin`); the "Step 1–3" sections below are that analysis and were later **exercised in the emulator** (`emu/`, see "How to run" and "App emulator state"). **Nothing was compared with a real pedal** (resolution, colors and R/B order remain unconfirmed). Addresses are CPU addresses (`0x10000` + offset), firmware V1.1.0.

## How to run the graphical emulator

All commands start from the project root (`GP50/`). Build the C core once (use `/usr/bin/make`; in the author's shell `make` and `rm` are aliases/functions):

```
/usr/bin/make -C emu                                  # builds emu/libnds32.so
```

**Web interface** (recommended; only needs Python 3). Open `http://127.0.0.1:8050/` in the browser:

```
python3 emu/webui.py                                  # port 8050, real time
python3 emu/webui.py --port 8051 --speed 2            # another port / virtual time 2x faster
python3 emu/webui.py --host 0.0.0.0                   # reachable from the local network (no authentication)
```

![The web emulator running the real app: LCD, knobs and buttons of the GP-50](../images/gp50-emulator-webui.png)

Screenshot of the web interface (`docs/images/gp50-emulator-webui.png`): the LCD shows the app's own screen (preset `GreatPedal`, Master 50, BPM 120, P-VOL 50); the status line shows the emulated time and the LED bits.

**Tk window** (needs `tkinter`):

```
python3 emu/viewer.py [--scale 4] [--speed 1.0]
```

**Windowless** (writes a PNG of the LCD after N instructions; ~60 M reach the main screen):

```
python3 emu/run_app.py --gui --budget 60000000 --png out.png
```

Keys (viewer and web UI): `Q/A`, `W/S`, `E/D` = knobs L/M/R (Master, BPM, P-VOL) +/−; `↑/↓` or mouse wheel = PARA (turn); `Enter` = PARA (press); `1`/`←` = FS1, `2`/`→` = FS2, `3` = DRUM, `4` = GLOBAL, `5` = SAVE, `Esc` = EXIT. In the web UI the LCD itself also turns/presses PARA (wheel = turn, click = press) and `P` toggles anti-aliasing. A quick touch is held for at least 80 ms, which is what the firmware's key scan needs to see the key.

Usage: on the main screen (preset "GreatPedal"), **one** touch on PARA opens block editing; then turn PARA to change block (the EFFECT line shows the effect name). A second touch on PARA opens "Manage Signal Chain" and turning now **reorders** the blocks. Boot takes a few seconds of virtual time; wait for the main screen before pressing keys.

Tests: `cd emu && /usr/bin/make test` (api 16/16; the 342 decode failures are the known ASCII lines).

## Plan (option B)
Run the app on an emulated NDS32 CPU, without the full SDK boot: branch FreeRTOS and drivers to stubs, intercept the LVGL flush and map the keyboard → buttons/encoders.

## Step 1: LCD driver (done)

| Finding | Value | Evidence |
|---|---|---|
| Controller | ST7735 (same init sequence as the GP-5: `11 B1 B2 B3 B4 C0..C5 E0 E1 36 3A 2C 29`) | `FUN_0004879c` |
| **Resolution** | **160 × 128** (the GP-5 is 160 × 80) | `FUN_000407aa` (`hor_res=0xA0`, `ver_res=0x80`); `FUN_00048756` clears 128 lines of 160 px |
| Format | RGB565 (`0x3A=0x55`), MADCTL `0x36=0x68` | `FUN_0004879c` |
| Window offsets | none (the GP-5 adds 1/26) | `FUN_000486c8` |
| GUI | **LVGL** (v8: `lv_disp_draw_buf_init` with a buffer of `0x640` px = 1600 px) | `FUN_000407aa`, asserts with `lv_draw_label_dsc_t` |

Functions:

| Address | Role |
|---|---|
| `0x48620` | `lcd_cmd(byte)`: DC low, CS low, 1-byte SPI, CS high, DC high |
| `0x4865a` | `lcd_data(byte)` |
| `0x48680`, `0x486a4` | pixel send (`buf`, `n_pixels`; SPI with `n*2` bytes) |
| `0x486c8` | `set_window(x0,x1,y0,y1)`: `2A`, `2B`, `2C` |
| `0x48722` | `fill/blit(x0,x1,y0,y1,buf)` |
| `0x4879c` | panel init |
| `0x4878c` | SPI init (`0x636d2`, `0x634d4`) |
| `0x63662` | **`spi_send(buf, nbytes)`**: the lowest point to intercept |
| `0x12230` / `0x12220` | GPIO `(group, mask)`: low / high (used for DC=`0x80`, CS=`0x10000` in group 1; reset in group `0xD`, mask `0x40`) |
| `0x40786` | **`flush_cb(drv, area, color_p)`** of LVGL: `area` = `{x1,y1,x2,y2}` int16; calls `0x48722` and `lv_disp_flush_ready` (`0x39eb6`) |
| `0x407aa` | registers the LVGL display (`0x39cb0` drv_init, `0x39cfc` buf_init, `0x39d18` drv_register); called from `0x279c8` |

## How to intercept
Two levels, choose according to what the emulator covers:
1. **High:** branch `0x40786` and copy `color_p` into a 160×128 framebuffer in `area`. No SPI or LCD GPIO needed.
2. **Low:** branch `0x63662` and follow D/C through `0x12220/0x12230`; reproduces the real ST7735 (including init).

## Step 2: keys, encoders and LEDs (done, analysis only)

**Input does not go through LVGL** (there is no `lv_indev` in the strings): LVGL only draws. Events go to their own queue and are dispatched to the "WinManager", which calls each window's callback (`Dlg*`).

Chain, bottom-up:

| Layer | Function | What it does |
|---|---|---|
| GPIO | `0x12220` / `0x12230` / `0x5fbec` | set / clear / bit read on **registers mapped at `0x40010000 + 4*grupo`** (group 1 = `0x40010004`, `0xC` = `0x40010030`, `0xD` = `0x40010034`, `0` = `0x40010000`) |
| Shift register | `0x48e72(_, out, in, 2)` | by bit-bang, **shifts 2 bytes out (`out` = `gp-0xCAD8`, LEDs) and 2 bytes in (`in` = `gp-0xCADC`, keys/encoders)**. Latch: group 1 bit `0x20000`; output data: group 1 bit `0x10000000`; clock: group `0xD` bit `0x20`; input data: read of group `0xC` bit `0x10` |
| Snapshot | `CtrlPinUpdate` `0x482be` (task) and `0x4830a` (ISR); `CtrlPinReadPin` `0x4838c(pino 0–15)`; `0x4835a(porta 0–1)` | the bit read is the pin level; **key pressed = 0** |
| Physical keys | `0x17e8a` assembles the 32-bit word (bits 0–15 = snapshot; bit 11 = group 0 bit `0x8000`; bits 16/17 = expression pedals); `0x17bf8` detects edges | |
| `KeyCheck` | `0x15cfc` (and `0x15bc2`): 9 keys, debounce, combinations; pins **6, 12, 13, 14** → bits 1, 3, 4, 5 of bitmap `gp-0xCBA0` | type 2 event via `0x17842(2, tecla, …)` |
| PARA encoder (quadrature) | `0x49b52`: pins **8 and 9**, with a 10-sample filter | type 5 event, direction 0–3 |
| `EncCore` | `0x157c4`, `0x157fc`, `0x15922`: 4 encoders (L/M/R KNOB and PARA) read through group 0 GPIO | type 3 event (every 10 ticks, delta) |
| Event | `0x17842(type, id, u16, u32)` → 8-byte queue at `gp-0xCB84` (`0x16e26` puts, `0x16e52` takes) | |
| Dispatch | `0x17632` (called from `0x27ae4`) takes from the queue and calls the current window's callback (table at `gp-0x407C`, 12 bytes per window, up to 32 windows) | |
| Scan task | `0x49c58`, every tick (encoders only every 10) | |

Key names from the factory test (strings): PARA, SAVE, EXIT, GLOBAL, DRUM, FS (footswitch); encoders PARA, L/M/R KNOB. The full map is in the next subsection.

### Pin map (step 3, analysis only; consistent across four functions)

The `0x40010000 + 4*grupo` registers match OpenGP5's GPIO (`hal/gpio.h`): group 0 = port A input, group 1 = port A output, group `0xC` = port B input, group `0xD` = port B output.

**Shift register (`0x48e72`):** latch = A17, output data = A28, clock = B5, input data = B4. The 16-bit snapshot is in `in[0]` (pins 0–7) and `in[1]` (pins 8–15). **Level 0 = actuated.**

| Input | Where | Evidence |
|---|---|---|
| **M KNOB** encoder (id 2) | snapshot pins 0, 1 (A, B) | `0x157fc` case 2 |
| **R KNOB** encoder (id 3) | pins 2, 3 | `0x157fc` case 3 |
| **L KNOB** encoder (id 1) | pins 4, 5 | `0x157fc` case 1 |
| **PARA** encoder (id 0) | **direct GPIO**, `B_IN` bits 2 and 3 (both 1 at the detent, as on the GP-5) | `0x157fc` case 0; OpenGP5 |
| **DRUM** key (id 6) | pin 6 | `0x15bc2`, table `0x12da10` |
| **EXIT** key (id 3) | pin 7 | table `0x12da10` |
| **PARA** key (push, id 2) | **direct GPIO**, `A_IN` bit 15 (`0x8000`), which `0x17e8a` copies to bit 11 of the word | `0x17e8a` |
| **GLOBAL** key (id 4) | pin 12 | `0x15bc2`, `0x12da10` |
| **SAVE** key (id 5) | pin 13 | idem |
| **FS1** footswitch (id 0) | pin 14 | idem |
| **FS2** footswitch (id 1) | pin 15 | idem |
| Type 5 quadrature | pins 8, 9 (`0x49b52`, 10-sample filter) | **role unknown** (it is not one of the 4 encoders) |
| Pin 10 | **unused** in the key mask | unknown |
| EXP1 / EXP2 (ids 7, 8) | bits 16/17 of the word; they come from the ADC (`0x480be(canal) == 1`), not from GPIO | `0x17e8a` |

How it was pinned down: the key mask of `0x17e8a` is `0xF8C0` (bits 6, 7, 11–15; plus 16 and 17 depending on EXP mode); table `0x12da10` converts the bit index into the key id (`FF FF FF FF FF FF 06 03 FF FF FF 02 04 05 00 01 07 08`); table `0xd6814` converts the id into the factory test item (id 0→FS, 1→FS, 2→PARA, 3→EXIT, 4→GLOBAL, 5→SAVE, 6→DRUM, matching the "Please Test Key …" strings); `0xd6860` gives encoder 0..3 → PARA, L, M, R. `KeyCheck` (`0x15c36`) confirms it another way: slots 1, 3, 4, 5 = ids 6, 4, 5, 0 on pins 6, 12, 13, 14.

**Combinations:** FS1 + FS2 (`0x17e68(14, 15)`) generates id `0x80`; in `KeyCheck`, GLOBAL + SAVE generates `0x85` and DRUM + FS1 generates `0x86` (code 4, with 500 and 1000 ms timings).

**Event codes (inferred from `0x17bf8`, untested):** 1 = pressed, 3 = short click (reported on release), 6 = long click, 4 = combination. The short/long threshold is at `gp-0xDB20` (adjusted by `0x17bce`).

**Recipe for the `0x48e72` stub:** copy to `in[0]` and `in[1]` the 16 bits with 1 = released and 0 = actuated; the 2-bit encoders (M, R, L) advance in Gray code (00→01→11→10) with both at 1 at the detent, the same applies to PARA in `B_IN`. For PARA and the PARA push, the stub is not enough: it must return `B_IN` bits 2/3 and `A_IN` bit 15 in the reads of `0x5fbec` / `0x40010000`.

**Main loop (for the next step):** `FUN_00027af0` runs initialization and the loop: `17bd4` (registers callback `0x27928`), `17e68(0xE, 0xF)`, `15c36`, `159e2`, then `3c06c`, `39efa(1)` (LVGL), `5cb88(1)` (delay), `27ae4` (dispatches events, `0x17632`), `45a48`, `46a0a`. The key scan is at `0x49c58`, in another task.

### How to inject input (order of preference)
1. **Branch `0x48e72`**: the stub fills `in[0..1]` with the PC keyboard state (high bit = released, 0 = pressed) and reads `out[0..1]` to draw the LEDs. Covers keys, PARA quadrature and LEDs at once.
2. For the 4 `EncCore` encoders and the `0x17e8a` word, model the group 0 GPIO bits (`0x40010000`) and `0x8000`.
3. Higher-fidelity alternative: model the GPIO MMIO at `0x40010000` and the shift register pin by pin.

## Next steps
- Discover the role of the type 5 quadrature (pins 8, 9) and of pin 10.
- Find the FreeRTOS tick and which peripherals the boot touches before `0x279c8`.
- ~~NDS32 interpreter and validation against `nds32le-elf-run`.~~ Done (section below); the real app already boots and draws the GUI (section "App emulator state").
- Dump the user IR/NAM slots on a real GP-50 (pending: see "CAB and user N→S names").
- Confirm on the real pedal (resolution, colors, R/B order).

## NDS32 interpreter state (2026-12-04)

Written by Codex (run in the TUI), in `emu/`; checked here (build, `make test`, sanitizer and a dedicated test). Details in `emu/README.md`.

- Core in C + Python wrapper (`emu/nds32.py`): memory, per-range MMIO, **code hooks**, trace, stop by address. Builds with `-Wall -Wextra -Werror`.
- Validated: 13 programs compared with `nds32le-elf-run` (identical registers and memory, including double FPU); `memset` and 6 `snprintf` from the real firmware; decoder with no divergence across 415,920 instructions of `sec_62.dis`; ASan/UBSan over 1,163,840 calls, 0 failures; 85 M instr/s in a synthetic loop.
- Checked by me: the real `lcd_cmd(0x2A)` (`0x48620`) runs in 39 instructions with MMIO at `0x40010004` and a hook at `0x63662` (SPI): DC and CS go low, SPI receives `0x2A`, CS and DC go high.
- `make test` **returns failure** (342 records). They are not code: they are ASCII bytes ("ADDR", "ange"…) that objdump decodes as Andes audio extensions and the core rejects; 8 are `jr???` from objdump itself.
- **Not covered:** EX9/IFC, `lmwzb/smwzb`, interrupts (`raise_irq` only marks pending), exceptions, `iret/syscall/trap`, MMU/cache, FPU details (NaN, denormals, rounding). This section describes the core's state that day; the app boot and HLE peripherals are in the next section.
- **License:** the decoder was extracted from `nds32le-elf-objdump` tables (binutils, GPL) and is marked `GPL-3.0-or-later` (`emu/DECODER-NOTES.md`). It is not "clean room": this matters to anyone redistributing it.

## App emulator state (2026-12-04)

`emu/run_app.py` (class `Machine`), `emu/viewer.py` (Tk) and `emu/webui.py` + `emu/webui/` (HTTP/SSE server, browser) run the real `sec_62.bin` from the reset vector to the main screen, with LCD, keys, encoders, LEDs and PARA. Summary and keys: `emu/README.md`.

- `Machine.boot_gui()` skips `MainApp` (Bluetooth/DSP) and runs, in a task in its place: **`0x196d8(0x1a0000)`** (effect library), the startup routine `0x4b376`, `0x15894` (input), `0x49b16` (key scan) and a task that calls the timer ISR `0x558b4` once per tick.
- HLE: SPI flash (`0x11734/0x10f9e/0x11160/0x114be/0x110e2`), waits, LCD blit (`0x48722`), ADC, shift register `0x48e72`, DSP link (`0x1574e`, `0x4692c`, `0x4699c`).
- CPU address = file offset + `0x10000`; the `jal` targets in `sec_62.dis` are file offsets.

### Effect names on the EFFECT line

The patch screen showed `?` in the EFFECT field. The cause was twofold, and both fixes are minimal:

1. **Blocks 0–3 and 5–8 (NR, PRE, DST, AMP, EQ, MOD, DLY, RVB):** the name comes from the effect library (flash `0x1A0000`, inside `sec_65`), which `MainApp` loads via `0x196d8(0x1a0000)` (`0x4c02a`) into RAM tables. Without that call the getter `0x1966a` returned NULL and `0x19826` fell back to `"?"`. Fix: the call was included in the boot script.
2. **Blocks 4 (CAB) and 9 (N→S, Tone Clone):** they do not use that library (`gp50-firmware-map.md` section 4.2); dispatchers `0x199b0` and `0x19d62` read RAM tables of 0x48 bytes per entry (`gp-13780`, 41 entries; `gp-10824`, 80 entries), filled by DSP responses to requests `0x2002` (`0x19990(id)`, ids 0–40) and `0x7002` (`0x19d42(id)`, ids 0–79) that task `0x46c60` makes at boot. Fix: two hooks (`_dsp_list_hooks`) answer those queries by writing the record where handlers `0x19c9a`/`0x1a052` would write it. The records come from `work/gp50-v1.1.0/sec_66.bin` (DSP flash `0x114000`): from `+0x10`, stride `0x48`; 0–40 cabs (0–20 factory, 21–40 "User IR n"), 41–120 Tone Clone (index restarted at 0); layout `u16 index, u16, u32 id, name[16] at +8, category[16] at +0x18`.

Result checked in the web UI and in the PNGs from `run_app.py --gui --png`: NR "Gate", PRE "COMP", DST "Green OD", AMP "Mess DualV", CAB "Mess 4x12", N→S "Empty". Long names are clipped by the widget width, as in the firmware.

### User CAB and N→S names (pending)

IRs and NAM captures loaded by the user live in the DSP flash (user area from `0x158000`), outside `sec_66`. Today the emulator shows only the factory contents ("User IR n", "Empty"). The read protocol is in the `ho-tone-assistant-pedals/plugins/valeton-gp5-50` plugin (`frame.ts`, `sync.ts`): request `[0x12, sel]`, response echoing `[0x12, sel]`; `0x20` = 20 flags (0 = loaded) + 20 names of 16 bytes; `0x24` = 80 flags + 80 names. `tools/gp50_read_slots.py` sends only those two requests and saves `work/gp50-v1.1.0/dump/slots_0x20.bin` / `slots_0x24.bin`; if they exist, `run_app.py` replaces the names of the filled slots (IR 21–40, NAM 0–79). **It has not been run on a device** (no equipment); the emulator side was tested with a synthetic dump. It also remains to confirm that "Empty" is what a unit without captures reports.

### Useful debugging methods

- `m.run()` returns 0 ok, 2 unknown instruction, 3 memory fault; `m.cpu.error` describes it.
- `cpu.trace(fn)` receives `(pc, op, name)`: filtering by `jal`/`jr` and inspecting `r0..r3` found the point where `"?"` was used (`0x19826`). Read memory from inside the trace only in mapped ranges (flash `< 0x1ffff0` and RAM), otherwise the core reports a memory fault.
- DSP/SIMD instructions not yet implemented may appear; validate new ones against `nds32le-elf-run`.
