# VFX on the Valeton GP-50 V1.1.0: need, mapping and way of working


Status: **initial draft** (2026-12-03). Nothing was written to the pedal. Everything marked "verified" was done only by analyzing the `.bin` on the computer.

## 1. Need

Add **VFX** support (programmable effects installed without reflashing the firmware) to the GP-50 firmware:

- Input: `GP50/Valeton GP-50 V1.1.0.bin` (1,425,393 bytes, SHA-256 `0e14f2b0293be233db3da8dc3573bf9135dddc575992055570842433dadae836`).
- Output: a modified firmware, equivalent to the VFX firmware of other pedals (see the VFX spec), plus a `gp50` *target* for `vfx-guitar-plugin-spec`.
- Definition of done (per `spec/10-firmware.md` and `spec/07-conformance.md`):
  1. the firmware loads `.vfx` v5 containers from storage slots at boot;
  2. SysEx commands `0x1000`–`0x1003` work with `tools/upload.py`;
  3. a sample effect compiled for the target sounds the same as the same code running on the computer (`tools/vfxhost.py`);
  4. a preset that references a missing effect does not lock up the pedal (it passes the signal).

Out of initial scope: file signing, graphical editor, effects in blocks the GP-50 does not have.

## 2. Available material

| Item | Where | Use |
|---|---|---|
| VFX spec | [VFX Guitar Plugin Spec](https://github.com/ricardojlrufino/vfx-guitar-plugin-spec) (`AGENT.md`, `LESSONS.md`, `spec/01..10`) | contract; **read `LESSONS.md` before anything else** |
| ToneFX VFX Effects SDK | [tonefx-vfx-effects-sdk](https://github.com/ricardojlrufino/tonefx-vfx-effects-sdk) | writes, builds, tests and previews effects in C; its GP-50 target is still *planned* |
| GP-5 tools (`htfw.py`, `gp5tool.py`, `gp5_link.py`) | OpenGP5 `tools/` (https://github.com/OpenGP5/OpenGP5, commit `936bf9f`) | HTFW container, flash protocol, SWD/J7 |
| Alternative GP-5 firmware, built from source, with toolchains, emulation and probes (section 2.1) | [frost-gp5](https://github.com/freelender/frost-gp5) | main tooling of the project |
| OpenGP5 platform | OpenGP5 (https://github.com/OpenGP5/OpenGP5) | hardware headers (NDS32, DSP M4F), flash map, `htfw.py`, `gp5tool.py` |
| Original GP-5 firmwares (V1.0.3, V1.0.6) | private, not in the repository | direct comparison with the GP-50 |
| GP-5 recovery logs and J7 hardware report | private, not in the repository | known risks of the DSP updater |
| GP-50 pedal | the pedal's host machine (an SSH alias, not recorded here) | device testing (see section 6) |

Remote machine state (queried read-only on 2026-12-03): Ubuntu Server, `lsusb` shows `84ef:018a Valeton GP-50`, `aseqdump -l` shows port `24:0 GP-50 MIDI 1`. There is only `python3`; there is **no** `zig`, `openocd` or ARM toolchain.

## 2.1 Tooling that `frost-gp5` already offers

[frost-gp5](https://github.com/freelender/frost-gp5) is an **alternative GP-5 firmware built from source**, on top of the OpenGP5 platform pinned in `dependencies.lock.json`. It does not patch the original binary: it assembles a tree (`tools/prepare_gp5.py --stage`), builds the DSP and the controller and packages an HTFW (`tools/build_gp5.sh`). This changes the plan, because almost everything Phase 3 and Phase 4 asked for already exists.

| VFX need | What frost-gp5 already has |
|---|---|
| DSP effect compiler | Arm GNU 14.2.Rel1 (Cortex-M4F), downloaded and verified by SHA-256 (`fetch_pinned_toolchains.py`, `setup_toolchains.sh`) |
| Controller compiler | Andes NDS32 v3s (32-bit Linux executable, needs `libc6-i386`) |
| Effect library and chain | `engine/` (`chain.c`, `effect.c`, `bundle_library.c`, `preset.c`), `effects/` (66 effects and amps) |
| DSP ↔ controller link | `firmware/protocol/*_wire.h`, `firmware/dsp/link_tx/rx`, `ir_link.h` |
| Presets, banks, storage | `preset_store.h`, `preset_bank.h`, `frost_store.py`, `factory_store.h` |
| Installation | `web/flasher/` (WebMIDI, `gp5flash.js`), plus OpenGP5's `gp5tool.py` |
| Computer tests | `tests/*_host.c` (about 160 files), `cmake`, `unittest`, `check_repository.py` |
| ARM emulation | `emulate_gp5_startup.py` and `emulate_gp5_service.py` (Unicorn), with the authors' own caveat: it is not a model of the pedal, MMIO is zeroed RAM |
| Read-only probes on the pedal | `probe_gp5_startup.py`, `flash_hash.py` (DSP flash hash, never writes), `*_meter.py` (load, stack, timing, DSP usage) |
| Budget and cost | `library_cost.py`, `load_budget.h`, `check_budget.py` (OpenGP5), `dsp_usage.c` |
| Layout checking | `audit_gp5_layout.py` (compares the DSP ELF with the expected one, "layout gate, not a boot test") |
| Documentation | `docs/Build effect.MD`, `Build Firmware.md`, `Midi Command.md` |

**What frost-gp5 does not have (verified by searching):** no mention of GP-50, and no LZO handling. It was all written for the GP-5 (`GP-5_MB_V01_241115` board, pin map, screen). The fact that the GP-50 has the same sections and flash destinations as the GP-5 (section 3.2) suggests similar hardware, but **this has not been proven**: the GP-50 board, screen, pins and DSP may differ, and Frost touches the hardware directly.

## 3. What has already been mapped in the GP-50 `.bin` (verified)

### 3.1 HTFW container, with compressed payload

The format is the GP-5 HTFW (`OpenGP5/tools/htfw.py`), with one important difference:

| Field | GP-5 V1.0.6 | GP-50 V1.1.0 |
|---|---|---|
| product (`0x0C`) | `GP-5` | `GP-50` |
| version (`0x1C`) | `56 01 00 06` | `56 01 01 00` |
| compression flag (`0x21`) | 0 | **1 (LZO)** |
| number of sections (`0x22`) | 5 | 5 |
| payload base | `0x88` | `0x88` |

With compression, the payload (from `0x88`) is: `u32` uncompressed size (`0x002307C4`) + **a single LZO1X stream**. The current `htfw.py` rejects this case (`compressed images are unsupported`) and `info` shows CRCs as "BAD" because it computes them over compressed data.

**Verified:** with an LZO1X decoder written for this, the stream expands to exactly 2,295,748 bytes (= `0x2307C4`), consumes the file to the last byte, and the **5 per-section CRCs match** (CRC-16/MODBUS, byte-swapped, computed over the uncompressed data; same conclusion as GP-150 V1.1.1).

The CRC and size of each section apply to the uncompressed data, so repacking will need **recompression** (see risk R1).

### 3.2 Sections

| Idx | Type | Destination | Size (uncomp.) | Contents (by analogy with GP-5) |
|---|---|---|---|---|
| 0 | `0x63` | `0x00200000` | 0xBD38 (48,440) | DSP firmware (Cortex-M4F; starts with `FF…` + `V110`) |
| 1 | `0x67` | `0x00240000` | 0x573E8 (357,352) | DSP data (models/tables) |
| 2 | `0x66` | `0x00280000` | 0x43FE4 (278,500) | DSP models |
| 3 | `0x62` | `0x00000000` | 0x15C6C0 (1,427,136) | **control processor app** |
| 4 | `0x65` | `0x00190000` | 0x2D000 (184,320) | factory presets |

Comparison with GP-5 V1.0.6: same 5 sections, same types and **same destinations**, only the sizes change (app: 1.24 MB on the GP-5 versus 1.43 MB on the GP-50). This indicates an almost identical hardware platform.

### 3.3 App (section `0x62`)

- It starts with `48 00 0E 92 48 00 0D 1C …`: jump vector table `0x48……`, the same pattern the GP-5 loader requires (NDS32, BP1048). **NDS32 architecture, not ARM Thumb as in the GP-150.** This is the most important difference from the work already done.
- There are MIDI strings (`MidiCCTap`, `MidiCCBpmSet`, `MidiWinGlobalCallback.c`…), USB/BLE strings (`GP-50 Audio`, `GP-50 MIDI`, `GP-50 BLE`), and block names (`Delay`, `Chorus`, `ReverbStep`).

### 3.4 Not yet verified

Everything that needs disassembly or a device: effect list addresses, boot point to load at, free memory, GP-50 SysEx protocol, whether the GP-50 loader accepts a compressed image back, user storage geometry.

## 4. Differences from what already works (GP-150) and risks

| Topic | other pedal with VFX | GP-5 | GP-50 (hypothesis to prove) |
|---|---|---|---|
| Control CPU | ARM Thumb-2 + VFP | NDS32 (BP1048) + separate Cortex-M4F DSP | same as GP-5 |
| Where the effect runs | single CPU | DSP and control CPU with *audio link* | decide (see 5.2) |
| Audio rate | 48 kHz | **44.1 kHz** | measure |
| `.bin` image | HTFW (V1.1.1 also compressed, scheme not identified) | uncompressed HTFW | **LZO** HTFW, solved |
| Memory | large | DSP: 19,712 B of variables + 122,880 B of buffers (OpenGP5 budget) | measure on the original firmware |

Main risks (all treated as blocking until mitigated):

- **R1 — Recompression:** **solved (2026-12-04):** liblzo2's `lzo1x_1_compress` recompresses the original payload **byte-for-byte identical** to the Valeton file (`tools/build_htfw_gp50.py --selftest`). Original risk text: the bootloader may expect an LZO stream with specific properties (window size, block end). Mitigation: first a *round-trip* (decompress, recompress without changing anything, compare size and loader behavior in the Suite/`gp5tool`); alternative: header with flag 0 (no compression) if the loader accepts it, which the GP-5 does.
- **R2 — DSP updater locks up:** known failure in at least one GP-5 unit (erase of section `0x63` with no response; see the private J7 hardware report (not in the repository) and OpenGP5's `docs/platform/dsp-updater-fault.md`). **Only flash with a proven recovery plan (J7/SWD).** Prefer flashing only section `0x62` when the patch does not touch the DSP.
- **R3 — Factory loader `0x0–0xFFFF` is not reflashable over USB**, which helps: update mode survives a bad app.
- **R4 — GP-150/GP-5 addresses do not apply here.** Re-verify original bytes before any patch (`AGENT.md`, rule 3).
- **R5 — User storage:** on the GP-5 the `0x13F000–0x189FFF` area belongs to the installed firmware and `0x171000+` holds user presets. Choose VFX slots without erasing presets (lesson "Changing a storage geometry may erase the user's data").
- **R6 — Exclusive MIDI port** on Linux can lock up whoever opens it (GP-150 lesson): open only with the Suite app closed.

## 5. Work plan

Follows the order of `AGENT.md` section 3. Each phase has an artifact and an exit criterion.

### Phase 0 — Preparation and safety
1. Read `LESSONS.md` and record which lessons apply to the GP-50 (first item of the report).
2. Backup: keep the original `.bin` (SHA-256 hash in the report) and **read the pedal's flash** through whatever `gp5_link.py flash-read` offers, if the GP-50 responds the same way. Confirm update mode (which button combination) and whether the official Suite can reflash the original `.bin`.
3. Decide the recovery plan: does SWD/J7 exist on the GP-50? Same board as the GP-5?

**Output:** tested recovery document (read/write of the original only).

### Phase 0b — Proof of shared hardware with the GP-5 (read-only)
1. Copy the necessary tools to the remote machine and run them against the GP-50: `gp5tool.py status`, `flash_hash.py`/`probe_gp5_startup.py` (read), to see whether the GP-50 responds to the same update and probe protocols.
2. Compare the GP-50 board with the GP-5 (photos, JEDEC flash ID `85 60 15`, DSP, screen). Look for J7/SWD.
3. Confirm whether the GP-50 loader accepts HTFW **without compression** (flag 0), like the GP-5's. Only reading the Suite/loader; a real test only with authorization.

**Output:** "GP-5 x GP-50" table: same, different, unknown. Defines the track.

### Phase 1 — Image tool
1. Extend/derive OpenGP5's `htfw.py` (the same one frost-gp5 uses) for the GP-50: `unpack` with LZO (decoder already working in `tools/lzo1x_decode.py`). On Track A, `pack` can write with flag 0 (no compression) if Phase 0b proves the loader accepts it; otherwise the compressor and the R1 test are missing.
2. Tests: byte-for-byte *round-trip* of the uncompressed payload; CRCs; `info` without "BAD".

**Output:** `tools/htfw_gp50.py` + tests; repacked image identical in content to the original.

### Phase 2 — Firmware analysis (NDS32 disassembly)
1. Load section `0x62` into Ghidra/radare2 as NDS32 (base `0x00000000`, checking against the loader destinations). Reuse `OpenGP5/platform/nds32` as a reference for registers and *linker*.
2. Locate and document, for each requirement of `spec/10-firmware.md`:
   - effect lists per block and **all** readers (screen, preset load, MIDI/USB protocol);
   - the boot point after loading the library and before the first preset;
   - user-writable storage readable at that point;
   - memory per block, proven free (emulator, then *canary* on the device);
   - how presets reference effects (by identifier or position);
   - where the real processing runs: control CPU, DSP (sections `0x63/0x66/0x67`) or both.
3. Measure the audio rate.

**Output:** `docs/specs/gp50-firmware-map.md` with addresses, evidence (analysis/emulator/device) and what was not proven.

### Phase 3 — `gp50` target
1. `target.json` profile (`spec/09`): `cpu` (frost-gp5's Arm GNU or Zig for the DSP; NDS32 only if the effect goes to the controller), `audio.rate`, `blocks` and memory, `reserved`, `container.max_bytes`, `midi.port = "GP-50"`.
2. Adapter, *runtime* and *packer* (`record(job)`).
3. Build the spec samples and compare the emulated audio with `tools/vfxhost.py`.

**Output:** target folder in the spec repository; samples built.

### Phase 4 — Boot loader and commands (emulator only)
1. Loader patch (`spec/10`, section *Loading*): validate the container (magic, version, sizes, target, ABI, CRC over the copy), ignore an already existing identifier, append to the lists, swap the list in a single write.
2. Commands `0x1000`–`0x1003` with the `spec/08` SysEx framing, tested against `tools/transport.py`; implemented alongside the GP-50's own protocol (map that protocol first in Phase 2).
3. Test invalid containers, a preset with a missing effect, cache coherence when executing copied code.

**Output:** patched firmware passing in the emulator, including bad cases.

### Phase 5 — Device (only with the owner's explicit authorization)
1. Read-only: `0x1003`, `0x1001`.
2. One write to an empty slot chosen by the owner; then reboot and check.
3. Run the `spec/07` firmware list and record the per-block proof in the profile (`device`, `emulator` or `build`).

**Output:** report separating what was verified on the computer, in the emulator, on the device, and what was not verified.

### Phase 6 — Lessons
Record in `LESSONS.md` (template in `AGENT.md` section 6) every wrong hypothesis, emulator/device difference and new finding (e.g. HTFW with LZO on the GP-50). No addresses as a general rule, no machine paths. Show the owner before any publication.

## 5.1 Environment state (2026-12-03)

- Toolchains downloaded with verified SHA-256 (README *Required tools*); OpenGP5 platform pinned at commit `ce8417c`.
- Verified: `nds32le-elf-objdump -D -b binary -m nds32` disassembles the decompressed GP-50 section `0x62` with coherent NDS32 instructions (`ret5 $lp`, `movi`, `addi10.sp`). This confirms the app is NDS32.
- The extracted sections are for now in the session scratchpad; they need to go to `work/gp50-v1.1.0/` (to be generated with `tools/lzo1x_decode.py`).
- Not yet run: the frost-gp5 test baseline (`unittest`, `cmake`).

## 5.1b Result of Phase 0b, probe 1 (2026-12-03, read-only)

Executed on the remote GP-50 with original firmware, without installing anything there. The `gp5tool.py status` frame (state query, payload `12 30`) was generated with `gp5_proto.build_sysex` and sent with `amidi` (`hw:2,0,0`, port `GP-50 MIDI 1`), with a timeout.

| | Bytes |
|---|---|
| sent | `F0 05 09 00 01 00 00 00 02 01 02 03 00 F7` |
| received | `F0 0D 05 00 01 00 00 00 04 01 01 03 00 00 01 00 00 F7` |
| decoded | class 1, index 0, length 4, payload `11 30 01 00`, valid CRC-8 |

Conclusions:
- **The GP-50 responds to the same SysEx framing (nibbles, CRC-8 poly 0x07) and the same `12 30` → `11 30` query as the GP-5.** Per the `gp5tool` rules, `payload[3] = 0` means original firmware running (not update mode).
- This proves only the framing and one state query. It does **not prove** that the update commands (`11 60`, `11 61`, `11 6E`, `11 6F`) or the flash read commands work the same way. The meaning of the `01 00` bytes in the payload is unknown.
- Careful: `gp5tool` selects the port by name containing `GP-5`, and `GP-50 MIDI 1` also contains it. **It would accept the GP-50 without warning**; any `flash` needs an additional model check before use.

**Probe 2 (same day): open firmware commands.** `7E 00` (DSP version) and `7E 05` (read 16 bytes of flash at `0x10000`) were sent, commands from `platform/nds32/proto.c` that `gp5_link.py` documents as read-only. **Neither answered within 3 s.** The pedal kept answering the `12 30` query right after (same `11 30 01 00` response). Conclusion: the original GP-50 firmware ignores those commands, as the GP-5's should; they only exist in modified firmware. **It is not possible to back up the flash this way with the original firmware.**

Consequence for the plan: the Phase 0 backup must come from another path (SWD/J7, or first installing firmware with the read bridge, which is already writing). Until there is one, the guaranteed "way back" is the official `.bin` in the Suite and the factory loader `0x0–0xFFFF`, both still untested on the GP-50.

Not yet done in Phase 0b: board/JEDEC/J7, and whether the loader accepts uncompressed HTFW.

## 5.1c Phase 2: state (2026-12-03)

First pass complete; details in [`gp50-firmware-map.md`](gp50-firmware-map.md). Summary:
- App base solved: CPU address = `0x10000` + file offset (unlike the GP-150).
- GP-50 blocks: NR, PRE, DST, AMP, CAB, EQ, MOD, DLY, RVB. The wah is inside PRE; CAB has no equivalent in VFX v5.
- The guitar effect library (names, categories, parameters and ranges) is **data** in section `0x65` (flash `0x190000`), along with 55 factory presets.
- **Resolved later (details in the map, sections 4.2, 4.3 and 5):** the library is in flash `0x1A0000`, read by a single getter (`FUN_0001966a`) and loaded at boot by `FUN_000196d8(0x1a0000)` (`0x4C02A`); there are 93 effects; the presets store the **`u32` id**; the app sends the DSP the **index** (position) and a flag, not the id.
- **DSP (partial, map 5.1):** the DSP keeps, in `0x67`, a library of 93 modules with the **same block structure** as the app's, linked to `0x10000000`; this suggests a new VFX module could be loaded without patching the DSP code, but the loader has not been found yet. ~~There are 80 KB of erased flash for app records (`0x1A4000`).~~ (corrected in 5.1f)
- **Open and blocking:** the DSP loader and its limits. The original DSP has no algorithm for a VFX index and a wrong value can lock it up; `0x63`/`0x67` still need analysis and a decision between a DSP patch and processing on the control CPU (section 5.2). It also remains to prove that no other code reads `0x190000`/`0x1A0000`. A missing id today selects the first effect in the block, which the spec does not accept (it needs a patch).

## 5.1d Ghidra (2026-12-03)

- Install Ghidra 12.2 from https://github.com/NationalSecurityAgency/ghidra/releases. Ghidra 12.2 **already ships** the NDS32 module (`NDS32:LE:32:default`, with 16-bit instructions); the community plugin `kagaimiq/ghidra-nds32` is incomplete and was discarded.
- Ghidra 12.2 requires **JDK 25**. It was installed separately and set in Ghidra's `support/launch.properties` (`JAVA_HOME_OVERRIDE`); the system Java was not changed.
- Project: `work/ghidra-proj`, program `sec_62.bin`, loaded with `BinaryLoader`, base `0x10000`, NDS32 LE language. Automatic analysis: 6,130 functions, 251,250 instructions, 8,755 symbols; reset vector at `0x10000` = `j 0x11d24`. There are decompilation warnings ("improperly aligned", "unable to resolve constructor") at some addresses, indicating data disassembled as code or instructions not yet supported by the module; treat each decompilation with caution.
- Analysis scripts in `tools/ghidra/` (run with `analyzeHeadless … -process sec_62.bin -noanalysis -scriptPath tools/ghidra -postScript X.java`).

## 5.1e DSP loader (2026-12-03, analysis only)

Details in the map, section 5.2. Summary:
- The DSP reads its module library (DSP flash `0x14000`, section `0x67`) **once at boot** and builds lists in the heap. **There is no fixed limit on modules per block.**
- Each block has a **fixed window** of code at `0x10000000`–`0x1001F3FF` (and, in some, of data at `0x2800xxxx`). The module is linked to the window address; the copy **does not check the size**. Measured capacities (e.g. DST 4 KB, MOD 8 KB, DLY 49 KB, AMP 11 KB).
- Module format deciphered (code and data offset/size, `init` and `process` entries); `process` runs in blocks of 64 samples.
- Index outside the list → module 0, on both processors (the "pass the signal" needs a patch).
- Section `0x66` is in DSP flash at `0x114000`; the DSP has its own routine to write the user area at `0x158000`.

- **ABI deciphered (map 5.3):** `init(params, &beat_ms)` and `process(64-frame stereo float buf, 64, params, …, &on, &beat_ms)`, called even when off (tail handled by the module). State in the leftover of the window. 44.1 kHz from the constants (not measured). The coprocessor at `0x28000000` is left out: a VFX module is M4F code only. The DSP already has flash erase/program running in RAM and slot commands with checked ids.

**Consequence for the "where the effect runs" decision:** a VFX module in the DSP format uses the copy and call path that already exists, but installing it without reflashing firmware requires a DSP patch that builds the lists from VFX slots (the list comes from flash and is read once). The alternatives are that or processing on the control CPU. Before deciding: `process` ABI, DSP flash write routines and memory regions (`0x28004000`, `0x29000000`).

## 5.1f Flash readers and PC protocol (2026-12-03, analysis only)

Details in the map, sections 4.4 and 5b.
- **Correction:** the "80 KB erased" area is not contiguous. `0x1B0000` (table) and `0x1B8000`–`0x1BCFFF` (data) are in use, and the factory preset read reaches `0x1A8FFF` (protected by the `A5 5A` signature). Stretches with no reader: `0x1A9000`–`0x1AFFFF` (28 KB) and `0x1B0200`–`0x1B7FFF` (31.5 KB). The *canary* on the pedal is still missing.
- **Nothing in the app writes `0x190000`–`0x1BCFFF`**; user presets are at `0x177000`–`0x18FFFF` (100 slots of 0x400).
- **PC protocol:** frames `F0` + nibbles + `F7`, packets with CRC-8 joined up to 0x2000 bytes; `12 xx` = queries, `11 xx` = writes, through handler tables. There are two links (USB and, probably, BLE). Five `11 xx` codes fall into the "invalid command" handler. `11 6F` jumps to the loader: **do not send**.
- **VFX alongside:** VFX frames (`F0 7F …`) are distinguished by the second byte; the hook is the USB entry (`FUN_000438f0`), with its own buffer for the container. The 0x40-byte limit when assembling the USB frame must be worked around.

## 5.1g Missing effect, code space and where to store the slots (2026-12-03, analysis only)

Details in the map, sections 4.5 and 4.6.
- **The id of an unknown effect survives loading and saving the preset** (saving writes the buffer as it is; the id is only rewritten when the user changes the effect). Design of "pass the signal": a "missing" record at the end of each VFX list and a 2-byte patch in `FUN_00019782` (`0x197A6`: `84 C0` → `9F B9`, returns `count − 1` instead of 0), plus a "missing" module (empty `process`) in the same position in the DSP.
- **New code in the app:** no free area inside section `0x62`; ≈ 38 KB can be appended after `0x16C6C0` (the `.data` copy uses a fixed size), or use `0x1A9000`–`0x1AFFFF` inside `0x65`. The library getter needs no patch: tables and records in RAM are reached by a `u32` offset relative to `0x1A0000`.
- **Pending decision: where the slots go.** App and DSP have separate flashes and each builds its lists at its own boot; the position (index) must be the same on both. Options:
  - **S1. Slots in the app flash**; at boot the app validates, builds the lists and **sends each module's code to the DSP** through a new link command, in list order. Same order by construction; slot writing through the app routines (already used for presets). Cost: the DSP must keep the modules in RAM (32 KB + windows; `0x29000000` has unknown use) or write them to its own flash.
  - **S2. Slots in the DSP flash** (≈ 675 KB with no reference after `0x6B3E8`, not proven free); the DSP validates and appends at boot; the app **asks the DSP** for the accepted list (id, block, name, parameters) and builds its own equal list (lesson "Data only one processor can read needs a question to that processor"). `0x1000` goes from the app to the DSP, which writes with the RAM routines it already has. Cost: two new link commands and the app waiting for the DSP at boot.
  - S3. Copy on both sides: fragile (one side may accept what the other rejects).
- **Owner's decision (2026-12-03): S2**, slots in the DSP flash; the app asks the DSP for the accepted list.

**S2 architecture (map 4.7 and 5.4; analysis only):**
1. **DSP, at boot:** after `FUN_00005274(0x14000)`, read the VFX slots from its own flash, validate (v5 container, target, ABI, block, CRC over the copy, size ≤ block window, entries inside the code), sort by id, skip repeated ids, and swap each block's vector for factory + VFX + "missing" (heap: ≈ 3.5 KB free).
2. **DSP, new link commands:** "VFX list" (index → block, id, name, parameters with min./max./step/default; response ≤ 0x1FC bytes) and "write/erase slot" in parts, with the flash routines in RAM that the DSP already has.
3. **App, at boot:** hook at `0x46C6E` (before the initial preset, in the task that already asks the DSP for the IR and Tone Clone lists): ask for the VFX list, build records in the library format in RAM, repoint the header and counts; 2-byte patch in `FUN_00019782` (missing effect).
4. **App, PC protocol:** branch `F0 7F` frames at the USB entry to commands `0x1000`–`0x1003`; `0x1000` forwards to the DSP in parts (like the IR send, `FUN_00019a4e`); `0x1001`/`0x1003` reply from the RAM list or by asking the DSP.
5. **Code space:** app ≈ 38 KB after `0x16C6C0`; DSP ≈ 17 KB after `0xFD38` (the section's 64 KB limit not yet confirmed on the GP-50). Both require redoing the HTFW and flashing sections `0x62` and `0x63` (risk R2 of the DSP updater).

**S2 patch points (map 5.5, 2026-12-04; analysis only, original bytes checked):** the DSP gains command `0x3000` by filling the empty slot of dispatcher group 3 (DSP flash `0x949C`, 4 bytes), and the boot hook is the `bl 0x5274` at `0x65D6`. The app does not need a branch in the receiver: the response stays at `gp-0xD30` after the synchronous wait, and the new code checks the command and repeats the query if another frame arrived first. The DSP "missing" module is a single header with size-0 code and entries at a `bx lr`. Slot proposal: 8 × 64 KB in DSP flash `0x80000`–`0xFFFFF`. ~~With the "valid" byte written last.~~ Each slot stores the v5 container as it arrived, and the CRC plays the role of "valid" (map 5.6).

**DSP patch written and emulated (map 5.7, 2026-12-04):** `patch/dsp/vfx_dsp.c` (1,557 bytes), applied by `tools/patch_dsp63.py`. In Unicorn, running the original loader, selection and dispatcher code, all 38 checks pass: expanded lists, sorting and duplicates, "missing" passes the signal, command `0x3000` (list, erase, write, validate, read) and new boot. **Never ran on the pedal.** The CRC is checked on flash, from where the module is copied on every selection, because the DSP lacks RAM for a copy; `spec/10` was adjusted to leave that place to the firmware (2026-12-04, at the owner's request).

**App patch written and simulated (map 4.8 and 4.9, 2026-12-04):** `patch/app/vfx_app.c` (4,152 bytes, NDS32), applied by `tools/patch_app62.py` with four hooks: boot `0x46C6E`, missing effect `0x197A6`, USB entry `0x4C0A6` and DSP responses `0x46B76`. In the Andes toolchain simulator, running the original library, getter, id lookup and USB assembler code, all 54 checks pass: lists at boot (with rejections and an intruding frame), and commands `0x1003`, `0x1001` and `0x1000` end to end, with a fake PC and a fake DSP. **Never ran on the pedal.** Open risks: write duration against the tool's timeout, free memory for the whole message, and the real concurrency between tasks.

**Images ready for flashing (2026-12-04, never flashed):** `work/release/` has the full image (all 5 sections, with `0x63` and `0x62` replaced) and one with only `0x63`+`0x62`, both made by `tools/build_htfw_gp50.py`, with hashes, what each one overwrites and what still needs checking in `work/release/LEIAME.md`. The sections in them are exactly the ones tested (DSP 40/40, app 54/54). Flasher: `tools/gp50tool.py` (OpenGP5's `gp5tool.flash()` with GP-50 images, no `11 6F` without `--allow-loader-jump`, with logging; 11/11 against OpenGP5's fake pedal `936bf9f`, `GP-50` ports only: OpenGP5 1.0, commit `7026746`, started ignoring the GP-50 in `gp5tool`; its flash process did not change); package for the pedal machine in `work/remote-bundle/`. Flashing suspended by the owner until the next session.

## 5.2 Open decision: two tracks

The initial question (where the effect runs) now depends on an earlier one: **does VFX go in through a patch to the original GP-50 firmware or inside a Frost version for the GP-50?**

| | Track A: patch the original `.bin` | Track B: Frost on the GP-50 + VFX |
|---|---|---|
| Starting point | decompressed `Valeton GP-50 V1.1.0.bin` | `frost-gp5` source code |
| Tooling | almost everything missing (NDS32 disassembly, emulation of the original app) | already exists (section 2.1) |
| Main risk | large reverse engineering (effect lists, all readers, boot) and LZO recompression | find out whether the GP-50 hardware accepts the GP-5 code (pins, screen, DSP) |
| What the user gains | keeps the Valeton firmware and effects | replaces the whole firmware, loses the Valeton effects and presets |
| Fit with the VFX spec | it is the "closed firmware" case described by `AGENT.md` | VFX becomes a layer in Frost's `engine/`; the loader is source code, not a patch |

The goal you asked for (add VFX to the GP-50 `.bin`) is Track A. Even on it, frost-gp5 serves as an **executable reference for the hardware**: the same SoC/DSP, flash map, update protocol, HTFW format and way of calling code on the DSP and the controller are already solved and tested there.

**Decision (2026-12-03): Track A.** Frost remains a hardware reference and source of tools, not the firmware base.

Recommended approach before deciding: **start with the proof of shared hardware** (Phase 0b below), which serves both tracks, and decide afterwards. If the GP-50 accepts Frost without hardware changes, Track B delivers VFX much faster; Track A remains the one that preserves the original firmware.

**Where the effect runs** (applies to both): the DSP is Cortex-M4F (as on the GP-150, compatible with Arm GNU or Zig `thumb-freestanding-eabihf`) and the control CPU is NDS32 with a 3-block delay (≈ 4.4 ms) on the *audio link*. Decide after measuring the GP-50 DSP's memory and cycle headroom (`library_cost.py`, `dsp_usage.c`, `*_meter.py` measure this on Frost).

## 6. Way of working

- **Two machines.** Analysis, build and emulation run on this computer (this repository and a clone of frost-gp5). The pedal is on the remote machine (x86_64, Linux); use the SSH alias of the remote machine only for device operations. Frost's compilers (Arm GNU, Andes) are not installed there yet: **build here, copy the artifact, run there**, or install with `setup_toolchains.sh` if preferred.
- **`AGENT.md` section 1 rules apply in full:** no flashing without explicit authorization and without first stating what will be overwritten; original and recovery mode before the first write; check original bytes before patching; reports separating verified/unverified.
- **Read first.** On the remote machine, only read commands (`lsusb`, `aseqdump -l`, queries `0x1003`/`0x1001`) until Phase 5.
- **Untrusted files:** each extracted image goes into its own empty folder (`work/gp50-v1.1.0/`), scripts stay outside it, and Python that reads that data runs with `-I`.
- **Proposed folder layout:**

```
GP50/
  Valeton GP-50 V1.1.0.bin      original, untouched (record SHA-256)
  docs/specs/                   this document, firmware map, proof report
  tools/                        htfw_gp50.py, LZO decoder/compressor, analysis scripts
  work/gp50-v1.1.0/             extracted sections (sec_62.bin etc.), never edit the original
  target/gp50/                  target.json, adapter, runtime, packer
  dist/                         patched images, with version and hash
```

- **One step at a time, one datum at a time** (lesson "A short test, or one that changes two things, lies"): each test flash changes one thing and confirms the image has the new version.
- **Continuous record** of new conclusions in `LESSONS.md` during the work, not at the end.

## 7. Immediate next actions

1. ~~Confirm the track~~ Track A decided.
2. Phase 0b: with authorization, run `gp5tool.py status` and a read probe on the remote GP-50, to find out whether the GP-5 protocol applies.
3. frost-gp5 environment (pinned OpenGP5 platform and the Arm/Andes toolchains, downloaded as in README *Required tools*); then run the baseline. Prepare the frost-gp5 environment here (`fetch_platform.py`, `fetch_pinned_toolchains.py`, `setup_toolchains.sh`) and run `unittest` to get the baseline.
4. Phase 1: GP-50 image tool on top of `htfw.py`, with a *round-trip* test.

## Suite flash protocol (capture of the Suite's flash, made on the author's machine, not in the repository, 2026-12-04)

- Sequence: `12 30` (state) → `11 69 "V110"\0` repeated until the loader replies `14 08 00` → `11 60` → for each section in the order `0x63, 0x67, 0x66, 0x62, 0x65`: `11 61` (start), 19-byte packets (`[11 type]` + uncompressed section), `11 6E type 00` → `11 6E 6E 00`. The streams match `sec_6x.bin` byte for byte.
- Rhythm (stop-and-wait, one ack per packet): 120,872 packets in ~370 s. App (`0x62`, `0x65`) ~2 ms/packet; DSP (`0x63`, `0x67`, `0x66`) ~5.5 ms/packet. The Suite starts the next section ~0.1 s after the previous one and sends the first data right after the `11 61` ack.
- `11 61`: `11 61 type 00 XX XX pktcnt(u32) len(u32)`, with `len` including `11 type`. **XX XX is not data**: in the Suite's `5868USB.dll` (`0x1800e46c0`, `timerCallback` state machine) the frame is built from a local structure whose bytes 2 and 3 are bits 16–31 of an already freed heap pointer. That is why the value varies between sections (`0299, 02CD, 1F08, 1FA4, 224E`) and no function of the contents (CRC-16, sums, Fletcher, Adler) reproduces it. The loader accepts different values per section, so the field is ignored; sending `00 00` (as OpenGP5 does on the GP-5) is equivalent. Not verified on the GP-50 with zeros.

## 5.7 First VFX on the pedal (2026-12-05, verified on the GP-50)

Executed on the remote GP-50 (the SSH alias of the remote machine, a VirtualBox VM with the pedal passed through USB). **Result: a VFX tremolo (`VFX Trem`, id `0x7F010001`, MOD block) was installed in slot 1 without reflashing, appears in the pedal's MOD list (11 factory entries → 12) and the owner confirmed it is audible.** What was verified, in order:

1. **Flash of `0x63` + `0x62`** (full VFX image, `gp50tool flash`, 26 s DSP + 161 s app, "update finished"). The pedal came back as `84ef:018a`, and `vfx-info` answered (before: no answer): protocol 1, ABI 1, target gp50, 8 slots. This proved the patched app runs.
2. **Update mode and USB IDs.** `11 6F` is acknowledged (`f00b02…`), the pedal restarts and the loader enumerates as **`84ef:018b`** (the normal firmware is `84ef:018a`), with the same MIDI port name `GP-50 MIDI 1`. `gp50tool` only waits 45 s for it and gave up twice: the VM did not receive the new USB device by itself, and the owner had to pass it through (a VirtualBox filter on vendor `84ef` alone would catch both IDs). When the app is hung (see below) `11 6F` gets no acknowledgement but the pedal restarts into update mode anyway. Loader flashing of `0x63` alone took 34 s, `0x62` alone 156 s, both without errors (4–121 repeated packets).
3. **App bug found: frames over 44 bytes.** `upload.py` sends 119 data bytes per packet (250-byte frames) and the pedal never acknowledged `0x1000`. A read-only probe (`0x1003` with padding arguments) showed that the app receives **reliably only SysEx frames of up to 44 bytes** (`CHUNK` ≤ 16: 8/8 with 650-byte messages); `CHUNK` 20 and 24 (52 and 60 bytes) failed 0/8, 40 failed 6/8, 119 failed 7/8. 48 bytes = 16 USB-MIDI packets = one transfer, so frames that cross a transfer are lost. Pacing the frames (2 ms to 100 ms) did not help. **Root cause not found**: `frame_in` and `vfx_usb_in` look right on paper and the simulator does not reproduce the split of a frame between transfers. The caller (`0x3C0A6`, message `0xF01`) passes `usb = [fp+0x18]` and a length from `gp-332`; how the firmware's USB layer queues a long transfer is not known. Workaround in the PC tool (`CHUNK = 16`). Open: a USB capture on the pedal side.
4. **DSP bug found: `fw_erase` (`0x7B30`) returns non-zero although it erases.** With the first image, every `0x1000` failed with status 7. A diagnostic build of the app (the `0x1000` reply now carries two extra `u16`: phase 1 erase / 2 program / 3 check, and the DSP status, `0xFF` = no answer) showed `phase 1, DSP status 7`: the erase of the sector worked (slot 1 read as erased afterwards) but the routine returned an error. The firmware's own callers (`0x7370`, `0x73CA`) ignore the return values of `FUN_00007b30` and `FUN_00007b6c`. Fix in `patch/dsp/vfx_dsp.c`: both return values are ignored and success is judged by **reading the flash back** (it is memory-mapped): erase = the 4 KB sector is all `0xFF`; program = the bytes equal the ones sent. `tools/emu_dsp_vfx.py` now makes the erase and program stubs return 7 like the pedal; the old DSP fails 2 checks, the new one passes everything. Whether `fw_program` also returns non-zero on success was not isolated (the readback covers both).
5. **Install.** With the fixed DSP (`0x63` only, via `11 6F`) the write of slot 1 returned status 0 (`phase 0, dsp status 0`), `--list` showed `mod 0x7F010001 VFX Trem` at once, and after a **full power cycle** the MOD block listed 12 effects, the last one `VFX Trem` with `installed True`. The slots are read by the DSP only at boot; the lists are built then.

**Observations to keep**
- **The app hung once.** After the first (failed, old DSP) write sequence, the pedal stopped answering even `12 30` (`status`: "firmware that does not answer") while the USB device stayed enumerated. The owner could have power-cycled it; `11 6F` plus the DSP flash restored it. Cause unknown (suspect: the app waiting for the DSP after failed erases); not reproduced.
- **Restart command `0x1002` does not exist in the app** (only `0x1000`, `0x1001`, `0x1003`): `upload.py --restart` gets no reply. The pedal has to be power-cycled to list a new effect. Re-enumeration on USB alone does not mean the DSP rebooted.
- **Slots 2–8 hold data that is neither erased nor a VFX** (first 4 bytes ≠ `FFFFFFFF`, no `VFX\0` magic; the DSP read has no failure mode that would explain it). Slot 1 had it too before the first erase, so **the first install erased the 4 KB at DSP flash `0x80000` with unknown content** (the pedal kept working: owner confirmed it plays and the presets are normal). Open risk R5: the area `0x80000–0xFFFFF` is not proven free. Use `--yes` knowingly; `tools/gp50_vfx.py list` shows these slots as "other data".
- `upload.py` marks a slot as occupied when the app does not set the "empty" flag, so the first write needed `--yes`; `tools/gp50_vfx.py` shows the real state.
- The write takes well under a second (erase 1 sector + program 624 bytes); the tool's 5 s wait is enough. The earlier worry about the timeout (map 4.9) does not apply to a 624-byte effect; larger effects were not measured.

**Changes made after this**
- `patch/dsp/vfx_dsp.c`: readback instead of return values (item 4). `patch/app/vfx_app.c`: the `0x1000` reply carries the phase and the DSP status (compatible with tools that read only the first 4 bytes); 54/54 simulator checks pass.
- `tools/gp50_vfx.py` (also in `work/remote-bundle/`, with the spec's `upload.py`, `transport.py`, `vfxfile.py` and the test effect): `list`, `modlist` and `install` with frames of 44 bytes, `--yes` required for any slot that is not erased, resend on no acknowledgement, and the failing phase in the error.
- `work/release/` images rebuilt with the fixed DSP and the new app (the earlier images had the DSP bug and must not be used): full `2aa87777…`, `0x63+0x62` `0b565eaf…`; `KNOWN` in `tools/gp50tool.py` and `work/remote-bundle/SHA256SUMS` updated; the 11 flasher tests pass.

**Still open**: root cause of the frame loss over 44 bytes (and a fix in `vfx_usb_in`); the app hang; a restart command; what `0x80000–0xFFFFF` held; effects larger than one 4 KB sector; whether the hang or the erase of slot 1 changed anything else on the pedal.

## 5.8 Full image flashed and retested (2026-12-05, on the pedal)

The full image (`GP-50 V1.1.0 VFX.bin`, sha256 `2aa87777…`, all 5 sections) was flashed with `gp50tool flash --sections all` after `11 6F`: 15 s `0x63`, 108 s `0x67`, 178 s `0x66`, 238 s `0x62`, 247 s `0x65` (261 s in all, 4 / 35 / 25 / 115 / 14 packets repeated), "update finished". This time the pedal entered update mode by itself (no USB passthrough needed).

After it:
- **Kept:** slot 1 still held `VFX Trem` and slots 2–8 the same "other data": the full image (`0x67`, `0x66`, `0x65`) did **not** erase `0x80000`–`0x8FFFF` or the other slots. The MOD list had its 12 entries (11 + `VFX Trem`) and `vfx-info` answered.
- **Reboots:** right after the flash the pedal re-enumerated twice while being queried (USB device 015 → 017) and a first `modlist` lost the answer at entry 6; once stable, the same query listed all 12. Probably first-boot work after the factory presets (`0x65`) were rewritten; not confirmed.
- **Refusals:** `gp50_vfx.py install` without `--yes` refused slot 1 (holds a VFX) and slot 5 (other data), as designed.
- **Hang on overwrite (reproduced):** installing the *same* effect over slot 1 with `--yes` failed in the **erase** phase with "DSP status none" (the DSP did not answer), and afterwards the pedal stopped answering even the stock `12 30` query (USB still enumerated) — the same hang seen before the DSP fix. The first successful install had gone into a slot that was already blank (erased by earlier failed attempts). So the working case is a **blank slot**; **erasing a slot that holds data hangs the DSP** (and the app then waits for it). Hypotheses, not tested: the DSP reads or executes the installed module from that flash (the list entries point into the slot) while the erase runs with interrupts disabled; or the readback loop reads stale cache lines. Recovery: power cycle. **After the power cycle the pedal answered again (`status`, `vfx-info`) but slot 1 was erased (empty) and the MOD list was back to the 11 factory entries**: the erase had completed and the hang came after it (in the DSP's readback or its reply), so the overwrite lost the effect. A blank slot is the safe starting point; this also fits the first hang (after failed writes that had erased slot 1).
- Consequence for the tool: until this is understood, overwriting an installed VFX is unsafe; `gp50_vfx.py` asks for `--yes` but cannot tell the user that. Open: why the DSP hangs after erasing a slot that held data; reinstalling into the blank slot 1 (known to work).

## 5.9 Free slots found at boot, erase that waits, header CRC (2026-12-22, on a second GP-50)

**Result:** the image was flashed with Valeton Suite and `gp50-tremolo.vfx` (1,920 bytes, MOD) was installed in slot 1 over USB from the
ToneFX web page. Read back over USB: slot 1 holds the effect, it is entry 12 of MOD after a power cycle, slots 2–8 are free. The pedal did
not hang. **The sound of this install was not confirmed by ear.**

1. **Header CRC.** Suite refused the earlier image ("not compatible"). The `u16` at `0x04` is a CRC-16/MODBUS of the file from `0x06` to the
   end, stored byte-swapped like the section CRCs; `checkCrc` in Suite's `5868USB.dll` compares it. `build_htfw_gp50.py` kept the original's
   value (`a653`; the full image needed `ba4d`). It is now computed.
2. **What the slots held.** On this pedal too, the fixed slots at `0x80000` read as "other data". A read-only build that shows a map of
   the flash in the slot names suggested runs of zeros (`00`), neither blank (`FF`) nor data; the next build, which counts zeroed sectors as
   free, then showed 8 free slots. What wrote the zeros is not known.
3. **Slot search.** At boot the DSP looks at `0x6C000`–`0x113FFF` in 16 KB steps and takes the first 8 pieces that already hold a VFX or in
   which every sector is all `00` or all `FF`. Boot and reads write nothing. A zeroed slot reads as `FF`, so the tools see it as empty. A slot
   that does not exist shows the flash map in place of its name (`describe_flash`, diagnostic: it can be removed).
4. **Erase.** Only a sector that is all `00` is erased; one with data is refused with status 7. In emulation the factory routine (RAM
   `0x200001F0`) gives up after about 1 ms and returns with the flash still busy, so the DSP goes back to running code from a busy flash.
   **This is the likely cause of the hang of 5.7 and 5.8, not proven on a pedal.** `ram_erase` runs from the stack and waits for the end.
5. **Limits.** 16 KB per effect, although the app still reports 64 KB. No replace and no remove: a failed write also keeps its slot. Not
   tried on a pedal: slots 2–8, more than one sector, blocks other than MOD.

Emulation: `tools/emu_dsp_vfx.py` (slot addresses updated) and `tools/emu_dsp_flash.py` (new, with a model of the flash controller). The
DSP section built from this source is byte-identical to the one that ran on the pedal.
