# GP-50 V1.1.0 firmware map (Phase 2, partial)

> **Note on paths:** the sibling folders named in this document (`../frost-work`, `../OpenGP5`, `../GP-150_V1.1.1`, and the `Gindra` install) belonged to the author's workspace when it was written. Nothing in the repository needs them now; see README *Required tools*, *Generated files* and *Credits*.

Date: 2026-12-03. Source: analysis of the `.bin` on the computer only (`work/gp50-v1.1.0/`, sections decompressed with `tools/lzo1x_decode.py`). **Nothing here was verified on the device or in an emulator.** Addresses apply only to this firmware (SHA-256 `0e14f2b0…`).

Evidence used: `analysis` = reading the binary.

## 1. App address mapping (section `0x62`)

- The app is linked at `0x10000`: **CPU address = `0x10000` + offset in `sec_62.bin`**. Evidence: `0xB0BEBDC9` at offset `0xC0` (the signature the GP-5 loader requires) and 542 of 858 strings have a 32-bit pointer that matches this base (with base 0, only 4). Evidence: analysis.
- This solves the problem left open on the GP-150 (absolute base). Here the absolute pointers exist and work.
- Disassembly: `nds32le-elf-objdump -D -b binary -m nds32 sec_62.bin` (Andes toolchain in `frost-work/toolchains`). Output in `work/gp50-v1.1.0/sec_62.dis` (455,950 lines). objdump disassembles from offset 0 without `--adjust-vma`, so subtract `0x10000` to get the CPU address.
- RAM: the OpenGP5 linker uses `0x20004000` onward; the original app has globals in RAM, addresses not yet mapped.

## 2. Structure of the original app

- MVsilicon SDK (BP1048), with the product layer in `../UserSources/…` (paths from `assert` in the binary):

| Module | String offset in file |
|---|---|
| `Components/Encoder`, `KeyCheck`, `key/gpio_key` | `0xC3F34`–`0xC45B2` |
| `Components/MIDI/MidiWinGlobalCallback.c` | `0xC40D8` |
| `Components/PowerMgr`, `WinManager` | `0xC432C`, `0xC4508` |
| `GUI/Dlg/DlgDrum.c`, `DlgEffectSet.c` | `0xC5924`, `0xC5A0C` |
| `GUI/GuiCommon.c`, `GuiMainTask.c` | `0x11D808`, `0x11D9C0` |
| `PC_BT_Comm/ProtocolAnalysis.c` | `0x130A78` (protocol with the Suite/PC: where VFX commands would go) |
| `UserData/Data.c`, `UserData.c` | `0x130C5B`, `0x130F10` |
| `UserDriver/CtrlPin.c`, `DevCtrl.c`, `LcdBackgroundLed.c` | `0x130FA0`–`0x131194` |
| `appServices/config2UserApp/UserAppLoadInit.c` | `0x131344` (boot-point candidate) |
| `bt_audio_app_src/main.c` | `0x1331C8` |

- **Beware the SDK effect list:** the string `audio effect list not equal` (`0x132714`), with `Noise Suppressor`, `DRC`, `EQ`, `Gain`, `AEC` (`0x132754`), is the SDK's Bluetooth/voice audio effect list, **not** the guitar effect library. Do not confuse it with the lists VFX needs to extend.
- Named MIDI CC callbacks (`MidiCCPatchChange`, `MidiCCModuleOnOff`, `MidiCCKnobDataChangeLSB`, etc.) at `0xC4143`–`0xC4318`.

## 3. Blocks and labels

| Item | File offset | Contents |
|---|---|---|
| Block name table | `0x15B848` (11 pointers) | `NR, PRE, DST, AMP, CAB, EQ, MOD, DLY` and the next 3 (`RVB`, `N->S`, `VOL`, per the label table at `0x15BB38`) |
| UI labels | `0x15BB38` (20 pointers) | `NR PRE DST AMP CAB EQ MOD DLY RVB N->S VOL Master BPM P-VOL …` |
| Option labels (enums) | `0xC5198` (447 pointers) | `Chorus/Vibrato`, `LP/BP/HP`, tubes `6L6/EL34/EL84`, octaves, notes, etc. |
| Value formats | `0xC46F8` | `%.0fHz`, `%.0fms`, `%.1fdB`, `1/4D`, `1/8T`… |

GP-50 blocks: **NR, PRE, DST, AMP, CAB, EQ, MOD, DLY, RVB**. Provisional correspondence with the VFX container blocks (`spec/06`): gate ↔ NR; pre ↔ PRE (which contains `Comp`, `C-Wah`, `OCTA`, `Detune`, `IToucher`, that is, the wah sits **inside** PRE, there is no separate wah block); drive ↔ DST; amp ↔ AMP; eq ↔ EQ; mod ↔ MOD; delay ↔ DLY; reverb ↔ RVB. **CAB has no equivalent in VFX v5** (to be decided: ignore it or request an extension to the spec).

## 4. Effect library and presets: section `0x65` (flash `0x190000`, 0x2D000 bytes)

The section labeled "presets" in the GP-5 tools contains **the factory presets and the effect library metadata**. Evidence: analysis.

| Region (offset in section) | Contents |
|---|---|
| `0x00000`–`0x0DBFF` | 64 preset slots of 0x400 bytes; 55 have the `A5 5A` signature and a name at `+0x0A` (`GreatPedal`, `Neo Soul`, … `Finger AC`) |
| ~`0x10000` | table of `u32` offsets (e.g. `0x308C`, `0x313C`, `0x31F0`…) to effect records |
| `0x10210` onward | effect records: name (`Gate`, `Comp`, `Jet`, `Green OD`, `Bellman 59N`…), category (`Flanger`, `Distortion`, `Clean`…), parameter names (`Depth`, `Rate`, `Gain`, `VOL`…), and range floats (minimum, maximum, step, default) in 4-byte blocks |

Implications:
1. **The guitar effect list is flash data, not code.** Extending it requires (a) a new record in that format, (b) the reader finding the record, and (c) the effect implementation existing. Point (b) has not yet been located in the app.
2. The record has name, category, parameters and ranges, that is, it is equivalent to the VFX "resolved manifest" (`spec/04`), which makes converting `0x1001` easier.
3. The exact layout of each record (fields between the names and the floats, sizes, algorithm index in the DSP) **has not been deciphered**.
4. **The section is written in full by any GP-5/GP-50 `flash` that includes it** and sits at `0x190000`, below the user preset storage (`0x171000` on the GP-5). Modifying it changes the factory library; a backup is needed first (we do not have one, see `vfx-gp50.md` 5.1b).

### 4.1 Effect record format (partly deciphered, analysis only)

Header of the effects region at `0x10000` of the section: `FF FF FF FF`, then `0x3DF4`, `0x3C0C`, `0x3C0C`, `0x0B0001FF` and a table of `u32` offsets (with small interleaved values that look like group counts; not confirmed). The table offsets do **not** match the start of the records one-to-one (differences of 8 and `0x34` bytes), so the table holds more than one pointer per effect.

Each effect record, read sequentially from `0x101F8` (`Gate`):

| Part | Format | Evidence |
|---|---|---|
| parameters, `n` times | 24 bytes: `FF FF`, `u16` (name offset in the text pool), 4 `float32` = **minimum, maximum, step, default**, final 4 bytes: `[parameter index 00,01,02…] [flag: FF or 00/01] [00] [type: 15, 22, 21…]` | `Gate`: 0/100/1/20 (`THRE`); `COMP`: two parameters, 0/100/1/20 and 0/100/1/50; increasing indices in all effects seen |
| texts | zero-terminated strings: effect name, **optional category**, then one name per parameter | `Jet`/`Flanger`/`Depth`…; `COMP`/`Comp`/`Sustain`/`VOL`; `Boost`/`Gain`/`+3dB`/`Bright` (no category) |
| 16-byte header **before** the parameters | see below | see below |

Header (16 bytes immediately before the first parameter; the "separator" I had seen before was the end of one record plus the header of the next):

| Offset | Field | Status |
|---|---|---|
| `+0` | `u32`: **effect identifier within the block** (`1B` Gate, `00` COMP, `02` Green OD…) | **verified in code**: `FUN_00019768` returns `*(u32*)rec` and `FUN_00019782` searches for the index whose `rec[0]` equals a given id |
| `+1..+3` | rest of the id | byte `+3` is a group code stable per block: `03` DST, `07` AMP, `01` EQ, `04` MOD, `0B` DLY, `0C` RVB, `0A` block 4, `0F` block 9; in PRE `00`, `01` and `05` appear. It is not the block number (which comes from the table index) |
| `+4` | `u32`, `FFFFFFFF` in most; in the amps `0100000A`, `1600000A`… | there is a getter (`FUN_000197ac`, returns `-1` if there is no record); **meaning unknown** (in the amps it may be an associated cab, hypothesis only) |
| `+8` | `u8` **parameter count**, followed by `FF FF FF` | **verified in code** (`FUN_000197bc`, the parameter loops and pool calculation use `rec[8]`) and in the data (73 of 90) |
| `+9` | `u8` **flag sent to the DSP** (`FUN_00019774` → `FUN_000466fe`) | **verified**: it is `FF` in 83 effects and `00` in the 10 reverbs (block 8). The OpenGP5 doc (GP-5) says a wrong value locks up the DSP |
| `+12` | `u16` **name** offset in the pool (always 0) | **verified in code** (`FUN_000197ca`) |
| `+14` | `u16` **category** offset in the text pool; 0 = no category | verified in the data (68 of 90) |

Each parameter: the `u16` at `+2` is the **parameter name offset in the text pool** (verified in 76 of the 90 with text), not a parameter identifier. The final 4 bytes of the parameter remain as described above.

**Definitive parser:** `tools/parse_lib65.py` reads the library using the structure the app itself uses (section 4.2) and finds **93 effects** in 10 blocks, with no count errors: NR 1, PRE 12, DST 10, AMP 32, block 4 (CAB) 1, EQ 5, MOD 11, DLY 10, RVB 10, block 9 ("Empty", category `Tone Clone`) 1. The old byte-pattern parser (`parse_sec65.py`, ~95 approximate records) is superseded. Parameters whose name offset falls in the padding are unnamed parameters (e.g. the 3rd of `Detune`, the 2nd of `Sora Fuzz`).

Sample effects from the drive and pre blocks: `Green OD`, `Yellow OD`, `Super OD`, `SM Dist`, `Plustortion`, `La Charger`, `Darktale`, `Sora Fuzz`, `Red Haze`; amps `Tweedy`, `Bellman 59N`, `Dark Twin`, `UK 45`, `Dizz VH`, `Eagle 120`, `Mess DualV`, `Classic Bass`; `AC Pre1/2`; EQs `Guitar EQ 1/2`, `Bass EQ 1/2`.


### 4.2 How the app reads the library (Ghidra decompilation, analysis)

CPU addresses (= `0x10000` + file offset). Scripts in `tools/ghidra/` (`Xrefs.java`, `Decomp.java`), outputs in `work/decomp*.c`.

- **The effect library is in flash `0x1A0000`** (= section `0x65` + `0x10000`), accessed by XIP. The `0x190000` area holds the factory presets; `0x1D0000`–`0x1D2000` is the global configuration (`FUN_00049a72`).
- **Load at boot:** the main task `FUN_0004beae` calls **`FUN_000196d8(0x1a0000)`** (`sethi $r0,#0x1a0` at `0x4C01E`, call at `0x4C02A`) and right after that `FUN_00049ac8` (global config). **This is the "after the factory library and before the first preset" point that `spec/10` asks for.**
- `FUN_000196d8` allocates in RAM (`FUN_000196a8`, `malloc`) a copy of **0x3C bytes of the header** (stored in the global `gp-0xC8C4`) and, for each of **at most 10 blocks** (byte `+0x13` of the header is `0x0B`, and the code caps it at 10), 8 bytes with the block's effect **count** plus one more word (globals `gp-0x35FC + 4*block`). If `malloc` fails, the library is disabled (returns 1).
- **Structure in flash**, relative to `0x1A0000`:
  - `+0x04`, `+0x08`, `+0x0C`: `0x3DF4`, `0x3C0C`, `0x3C0C` (sizes; meaning not confirmed)
  - `+0x13`: number of blocks (11)
  - `+0x14 + 4*block`: offset of the block table
  - block table: `u32` count, then `count` `u32` record offsets (relative to `0x1A0000`)
  - record: the 16-byte header and the parameters described in section 4.1, plus the text pool
  - Verified counts: block 0 has 1 effect (`Gate`), block 1 has 12, block 2 has 10.
- **Single getter: `FUN_0001966a(block, index)`** returns `0x1A0000 + offset` of the record, or 0 if the library did not load, if the block is invalid (`>= header[0x13]`); if the index exceeds the count, it uses index 0 instead of refusing. **All** readers of the effect blocks go through it. Its 11 callers are the getters for: id (`19768`), byte `+9` (`19774`), index lookup by id (`19782`), field `+4` (`197ac`), parameter count (`197bc`), category/effect name (`197ca`), parameter name (`1982e`), parameter position (`198a2`), lookup by position (`198c4`), and copy of min/max/step/default and bytes (`1991e`). The users are at `0x439B6`–`0x45xxx` and `0x4557E` (UI, preset load), with a dispatcher `FUN_00043a02`/`00043a44`.
- **Blocks 4 (CAB) and 9 do not use that library:** the dispatchers branch to tables in RAM with 0x48 bytes per entry (`FUN_000199b0`, up to 41 entries; `FUN_00019d62`, up to 80 entries).
- Records are read **straight from flash** (pointer returned by the getter), not copied to RAM.

Implications for VFX (`spec/10`):
1. **Single list and single read point:** extending the library only requires the getter and the counts to see the new effects. Since the record offsets are `u32` relative to `0x1A0000`, a new record can sit at **any flash address reachable from that base**, and a block's table can be repointed.
2. The **10-block** limit and the **counts copied to RAM at boot** mean the new counts must be correct before `FUN_000196d8` or be fixed afterwards (the RAM copy is what the index check uses).
3. The natural hook point is the call at `0x4C02A`: the `0x1A0000` argument can be swapped for an assembled header (a copy of the factory library with the VFX effects appended), and a step before that validates and loads the VFX slots.
4. **The identifier the preset stores is `rec[0]` (u32), not the position**, which matches the requirement for presets by identifier. What remains to be proven is how the **preset** stores the reference (by id or by index) and how the id reaches the DSP.

### 4.3 Presets: they reference the effect by **id** (verified in 3 presets)

Each preset slot (0x400 bytes starting at `0x190000`, 55 valid):

| Offset | Field |
|---|---|
| `+0x00` | `A5 5A` signature, `01 00`, `FF FF`, `A6 01` (size 0x1A6) |
| `+0x0A` | name (ASCII, up to 0x0B bytes) |
| `+0x18` | `u16` that changes per preset (`01BD`, `01BF`…): likely a checksum, not confirmed |
| `+0x1C` | chain order: 10 bytes (`00 01 02 09 03 04 05 06 07 08`) |
| `+0x26 + 4*block` | **`u32` id of the block's effect** (`+0x26` NR = `0x1B`, `+0x2A` PRE, `+0x2E` DST, `+0x32` AMP, `+0x36` CAB, `+0x3A` EQ, `+0x3E` MOD, `+0x42` DLY, `+0x46` RVB, `+0x4A` block 9) |
| after that | parameter values as floats (8 per block) |

Checked against the library in the presets `GreatPedal`, `Neo Soul` and `Star Night`: every id resolves to an existing effect (`Green OD`, `Mess DualV`, `Guitar EQ 2`, `B-Chorus`, `Ping Pong`, `Plate`…). **This meets the VFX requirement to store the identifier and not the position.**

**Missing effect:** when loading, the app translates id → index with `FUN_00019782`, which walks the block's effects and, **if it does not find the id, returns 0, that is, selects the first effect in the block** (`Green OD`, `COMP`, `Tweedy`…). This does **not** reproduce the behavior required by `spec/10` ("the block must pass the signal"), so it would require a patch. Worse: when saving the preset again, the original id is lost.

### 4.4 Who reads and who writes flash `0x176000`–`0x1BCFFF` (Ghidra, analysis only)

Method: all `sethi` with a value in `0x190`–`0x1DF` in the app disassembly (17), plus full-app decompilation (`tools/ghidra/DecompRange.java` → `work/app_all.c`, 6,130 functions), following all callers of flash read `FUN_00010f9e(address, dst, size, …)`, write `FUN_00011160(address, src, size, …)` and sector erase `FUN_000114be(1, sector, …)` (4 KB sector).

**Readers:**

| Region | Who | How |
|---|---|---|
| `0x1A0000`–`0x1A3DF3` library | `FUN_000196d8` (boot) and getter `FUN_0001966a` (4.2) | XIP, address built with `sethi #0x1a0` (3 places) |
| **presets** | `FUN_0004972e(buf, slot, 0x1AA)` → `FUN_00010f9e((slot + 0x5DC) * 0x400, …)` | **slots 0–99 = user** at `0x177000 + slot*0x400` (up to `0x18FFFF`); `FUN_00043fa6` tries the user slot, then **`slot + 100` = factory at `0x190000 + n*0x400`**, and finally assembles a default preset. It accepts the data only if it starts with `A5 5A` (`u16` `0x5AA5`). Since `n` goes up to 99, **the factory read reaches `0x190000`–`0x1A8FFF`**, running over the library and `0x1A3E00`–`0x1A8FFF`. The signature prevents the library (which starts with `FF FF`) from becoming a preset. The callers are `FUN_00041edc`, `FUN_00042a26` (PC protocol handlers) and `FUN_00043fa6`. |
| `0x1B0000`–`0x1B0111` | `FUN_000491fe` → `FUN_0001786c(0x1B0000)` | table `[count=10][offsets]`; tied to the 64-sample audio task `FUN_0004933e` (likely drums/metronome, not confirmed) |
| `0x1B8000`–`0x1BCFFF` | `FUN_000491fe` → `FUN_00017a16(0x1B8000)` | `[count=4][offsets][sizes]`, 4 data blocks (probably sounds) |
| `0x176000` | `FUN_00049716` (writes), sector 0x176 (erases) | 1-sector record, contents not deciphered |

The `sethi #0x1b7` at `0x17394` is the constant 1,800,000 (time limit), not an address; the `sethi #0x196` at `0x6F540` is in calculation code, not a flash access.

**Writers (all callers of `FUN_00011160` and `FUN_000114be`):** user presets `0x177000`–`0x18FFFF` (`FUN_000496b4`/`FUN_000496de`, **range checked**); sector `0x176000`; global configuration `0x1D0000`/`0x1D1000` (alternating) and `0x1D2000`–`0x1DEFFF`; Bluetooth `0x1F3000`–`0x1FAFFF` (BP info), `0x1FB000`–`0x1FDFFF`, `0x1FF000`. Exception: `FUN_00051924` rewrites a 4 KB sector **at an arbitrary address** (reads the sector, swaps up to 32 bytes at the start, erases and rewrites), triggered by command `0x11` of a frame interpreter `A5 5A … 16` (`FUN_00054416` → `FUN_000540d6` → `FUN_00051a3a`). That interpreter only receives **blobs embedded in the firmware** (SDK "audio effect parameters" table at `0x142D38`, chosen by `FUN_0004e846`), not messages from outside; I did not check whether any blob contains command `0x11`.

**Conclusions:**
1. **Nothing in the app writes `0x190000`–`0x1BCFFF`.** Only the updater writes there. A VFX area in that range would only be changed by a firmware update that includes section `0x65` (such an update would erase it).
2. **Usable erased area, with care:** `0x1A9000`–`0x1AFFFF` (28 KB) and `0x1B0200`–`0x1B7FFF` (31.5 KB) are not read by anyone. `0x1A3E00`–`0x1A8FFF` is read as a factory preset at 0x400 boundaries: any VFX data there **cannot have `A5 5A` at the start of a 0x400 block**. The `LESSONS.md` rule still applies: "no reference" does not prove "free"; the *canary* on the pedal is missing.
3. To write VFX slots at runtime, the app already has sector write and erase, but the writable regions today are user/config/Bluetooth. Using `0x1A9000`+ requires a new writer (or the same `FUN_00011160`) with its own checked range.

### 4.5 Id → index, saving and missing effect (Ghidra + objdump, analysis only)

**State of the active preset in RAM** (relative to `gp`): preset buffer (0x1AA bytes, same format as flash) at `gp-0xFAB`; therefore the per-block ids are at **`gp-0xF85 + 4*block`** (= `gp-0x1010+0x8B`). The index chosen per block is a **separate `u8` vector at `gp-0xD5A + block`** (`gp-0x1010+0x2B6`). Active slot number at `gp-0x1008`.

**id → index translation:** only `FUN_000439dc(block, id)` (blocks 4 and 9 have their own functions; the rest go to `FUN_00019782`). It is called right after each preset load, in a loop over the 10 blocks that writes the index vector: `FUN_000442f2` (factory/restore), `FUN_00044e92` (startup), `FUN_0004509a`, `FUN_00045102` (preset change, limit 99) and `FUN_00046bf4` (protocol, `0x430B8`).

**The id is not rewritten from the index**, except when the user selects another effect: the only writer of the id area found is `FUN_00045396` (called by `FUN_000453d0`, effect selection), which writes `index` and `id = rec[0]`. **Saving writes the buffer as it is:** `FUN_00045966(slot, name)` → `FUN_0004468a` → `FUN_00049772` → `FUN_0004965a` (reads the 4 KB sector, swaps the slot's 0x400 bytes with `memcpy` from the `gp-0xFAB` buffer) and task `FUN_000498a6` erases and rewrites (`FUN_000496de`/`FUN_000496b4`, range `0x177000`–`0x18FFFF`). The other two callers of `FUN_0004468a` (PC protocol, factory restore) write received or factory buffers. **Conclusion: an unknown id survives loading and saving the preset**; it is only lost if the user changes the block's effect. The block's 8 parameter values also remain intact (they are only replaced by defaults on effect selection, `FUN_000198f2` in `FUN_000453d0`; clamping to the range in `FUN_0004557e` only happens when turning the knob).

**Readers of the index vector** (24 accesses): parameter/name getters (`FUN_00043a62`, `43a80`, `43ae2`, `43afc`, `43b0e`, `43b2c`, `43ba6`, `43c20`, `43c92`), `FUN_0004557e` (knob), `FUN_00045382`/`FUN_00045744` (index to the DSP), `FUN_000456e6`/`FUN_000456ec` (copy of the 10 indices, assert `DataFxNowListSet`), `FUN_00045c80`. All of them pass the index to getter `FUN_0001966a`, which treats index ≥ count as 0. **For the DSP:** full load `0x0000` (`FUN_00046366`, 0x170 bytes: `u8` indices per `FUN_000475d0` → `FUN_00045382`, flags per `FUN_00045950` → `rec[9]` of the chosen effect), selection `0x0005` (`FUN_000466fe`, `u16` index) and parameter change `0x0001` (`FUN_00046750`, 0x10 bytes). **The index is `u8`**: at most 255 effects per block.

**Proposed design for "missing effect passes the signal"** (not implemented or tested):
1. The boot hook (section 4.2, plan step 2) appends, **at the end of each VFX block's list** (0, 1, 2, 3, 5, 6, 7, 8), a "missing" record: reserved id, `rec[9] = FF` (no block-10 blob), **1 parameter** (all 93 factory effects have ≥ 1; zero parameters is a case the UI has never seen, see lesson "The UI assumes…").
2. **Patch in `FUN_00019782`**: on the "not found" path, return `count − 1` (the "missing" record) instead of 0. Bytes: CPU `0x197A6` (file `sec_62.bin` `0x97A6`), original **`84 C0`** (`movi55 $r6,#0`), new **`9F B9`** (`subi333 $r6,$r7,#1`; `$r7` = count returned by `FUN_00019746`). Assembled with `nds32le-elf-as`. With count 0 (library not loaded) the result is `0xFF`, and the getter already returns 0 in that state.
3. **In the DSP**, the same index must exist: a "missing" module per block, last in the list, whose `process` returns without touching the buffer (processing is in place, so the signal passes), with data size 0. Without this patch the DSP would replace the index with 0 (section 5.2).
4. The original id stays in the preset buffer; when the effect is installed again, `FUN_00019782` finds it again. Limitations: the "missing" record appears in the block's selection list (choosing it writes the reserved id); the app/DSP order must be identical (see section 4.6).

**Boot order (to be confirmed):** the main task calls `FUN_000196d8` at `0x4C02A`; the initial preset load `FUN_00044e92` comes from `FUN_00046c60`, called by `FUN_00027af0` (another task, probably the GUI). It remains to be proven that the GUI loads the preset only after the hook (in the original, after `FUN_000196d8`).

### 4.6 Room for new code in the app (analysis only)

- **There is no free area inside `sec_62`**: no run of `FF` ≥ 1 KB; the runs of `00` (≤ 0x640) are in the middle of data.
- The end of the section (`0x16B540`–`0x16C6BF`, 0x1180 bytes) is the **`.data` image**, copied to RAM at startup by `memcpy(gp-0xDD58, 0x16B540, 0x1180)` (`0x47C90`), with a fixed size. Therefore, **code appended after `0x16C6C0` does not change that copy**.
- Up to the record at `0x176000` there are **0x9940 bytes (≈ 38 KB)** left. No app `sethi` points to `0x16C`–`0x175` (the `#0x168`/`#0x16B` are strings and the `.data` copy, inside the section). Growing section `0x62` requires redoing the HTFW (size, CRC, recompression or flag 0: risk R1).
- Alternative: the erased stretch `0x1A9000`–`0x1AFFFF`, inside section `0x65` (does not change the size of any section, but the *canary* is still pending).
- Hook RAM: the lists can come from the app's own `malloc` (`FUN_0005cfc8`, already used by `FUN_000196a8`). Since the getter adds `0x1A0000` to `u32` offsets, a record or table in RAM is reached with `offset = address − 0x1A0000` (arithmetic modulo 2³²): **the getter does not need a patch**, it is enough to repoint `header[0x14 + 4*block]` in the RAM copy (`gp-0xC8C4`) and update the count in `*(gp-0x35FC)[block]`.

### 4.7 App startup with the DSP and hook point for S2 (analysis only)

**Boot order (resolves the 4.5 open item):** the main task `FUN_0004beae` calls `FUN_000196d8(0x1a0000)` (library), `FUN_00049ac8` and then `FUN_0004b376`, which starts the DSP/GUI task (`FUN_00027fe0`/`FUN_0002800a` → `FUN_00027b74` → `FUN_00027af0`). Therefore the library is already in RAM when that task starts.

**`FUN_00046c60`** (task start, CPU `0x46C60`): `FUN_0001996a`, `FUN_00019cd4` (clears the block 4 and 9 tables), **`FUN_00046892`** (version query `0x6000`; lists requested from the DSP: `0x2002` for cab/IR ids 0–40 via `FUN_00046842`, and Tone Clone 0–79 via `FUN_0004685a`), **`FUN_00044e92`** (initial preset load) and `FUN_00046872`. Each query is synchronous: it sends (`FUN_00015480`) and waits in `FUN_000467a2` → `FUN_00046bcc`, which runs the receiver until there is no pending response.

**Precedent for S2 in the firmware itself:** the RAM tables of blocks 4 and 9 (0x48 bytes per entry, `gp-0x35D2 + 0x48*id`) are filled by DSP responses (`FUN_00019c9a` for `0x2002`, `FUN_0001a052` for `0x7002`). And sending an IR from the PC to the DSP (`FUN_00019a4e`) already sends large data over the link: `0x2000` frames of 0x1E8 bytes (0x1CC of data), which the DSP reassembles and writes to its own flash. A VFX send (`0x1000`) can follow the same path.

**Link receiver in the app:** `FUN_00046a0a` reads the frame at `gp-0xD30` (size up to 0x200: payload ≤ 0x1FC), checks CRC-8 and dispatches by command: `0x6000`, `0x4001`, `0x5002`, `0x2002`, `0x7004`, `0x7005`, `0x7002`; the others only clear the "pending" flag (`FUN_0001573e`). ~~A new VFX response needs a branch here.~~ **It does not (section 5.5):** the frame stays at `gp-0xD30` after `FUN_000467a2` returns, and the new code reads it there.

**Proposed hook (not implemented):** at `0x46C6E`, replace `jal 0x44e92` (file `0x36C6E`, bytes **`49 FF F1 12`**) with `jal vfx_boot`, new code that: asks the DSP for the accepted VFX list (one record per query, until "end"), builds the lists in RAM (factory + VFX sorted by id + "missing" record, section 4.5), repoints the header copy and the counts, and ends by jumping to `0x44E92`. That way the lists are ready before the initial preset, in the same task.

## 5. DSP: how the effect is chosen (link between processors)

Source: `OpenGP5/docs/platform/valeton-dsp-link.md` (GP-5 V1.0.6, "other versions differ") and GP-50 decompilation.

- The app sends frames `[cmd u16][len u16][fields]` to the DSP over the serial link. **Verified on the GP-50:** `FUN_000466fe` assembles command **`0x0005`** (size `0x28`): `u8 module`, `u8 flag = rec[9]` (`FUN_00045950` → `FUN_00019774`), `u16 model = effect index in the block` and **8 floats** (`FUN_00045944`), and sends it via `FUN_00015480`. It is called when selecting an effect (`FUN_000453d0`) and from `FUN_000475d8`.
- According to the GP-5 doc, the full preset load (`0x0000`, `0x170` bytes) carries `model index[10]` ("position in the module list") and `flag[10]`; the DSP **ignores module ≥ 10** and **a wrong `flag` locks it up** (it calls a missing callback).
- **Central consequence:** the DSP chooses the algorithm by the effect's **position (index)** in the block list, **not** by the 32-bit id. The id exists only on the app side (library and presets). The DSP therefore has an internal table of algorithms per module in the same order as the library.
- For a VFX effect the app can hold an index after the last factory one, but **the original DSP has no algorithm for that index** and the behavior is unknown (it may lock up, be ignored or play something wrong). Two ways out: **(a)** patch the DSP (sections `0x63`/`0x67`, Cortex-M4F, not yet analyzed) to dispatch a VFX index to loaded code; **(b)** process the effect on the control CPU (NDS32) through the *audio link* and leave the DSP module in bypass. The decision in section 5.2 of `vfx-gp50.md` depends on this.
- Frames `12 44/47/48/49/4A` from the handlers at `0x140B18` (`FUN_000420xx`, `FUN_00040xxx`) are **notifications to the PC/Suite** (same `12 xx` format as the state query that answered on the pedal), not the DSP link.

### 5.1 DSP sections (Ghidra, analysis only)

**`0x63` (DSP firmware, `sec_63.bin`)**: Cortex-M4F; loaded at DSP flash `0x4000` (address = `0x4000` + offset). 1 KB header (`V110` at `+0x08`), vector table at `0x4400` (SP `0x20005AE8`, reset `0x4C2C` Thumb), in agreement with `OpenGP5/platform/dsp/link.ld`. Imported into Ghidra (`ARM:LE:32:Cortex`, base `0x4000`): **296 functions**, 9,210 instructions. **It does not contain the effect algorithms** (it is small); it has the audio loop, the link and utilities (e.g. FFT initialization at `0xB18C`). The command table addresses cited by the GP-5 doc (`0x8DD0`…) **do not match** the GP-50 (different version), as the doc itself warns.

**`0x67` (DSP data, `sec_67.bin`, DSP flash `0x14000`, 357,352 bytes) is the DSP's effect module library**, with the **same header and the same block table as the app library**: `0x1523`, `0x573E8` (= section size), `0x1E8`, `FFFFFFFF`, `0x0B0001FF` (11 blocks), block table at `+0x14` with entries `0x40, 0x48, 0x7C, 0xA8, 0x12C, 0x134, 0x14C, 0x17C, 0x1A8, 0x1D4`, and for each block `[count][offsets]`. **The counts are identical to the app's: 1, 12, 10, 32, 1, 5, 11, 10, 10, 1 = 93 modules**, in the same order, which explains why the app sends the DSP only the **index**.

Each module is a blob with a `0x20`–`0x28` byte header and Thumb-2/VFP code **linked to run at `0x10000000` (LARGE)**. Observed fields (`tools/parse_dsplib67.py`): `u32` header size, `u32` code size, `u32` total size (equal to the distance to the next module), `u32` (0 in PRE/NR; `0x554`, `0x478`… in drives and amps, likely state size), then **two entry pointers** `0x10000xxx|1` (e.g. Gate: `0x10000021`, `0x10000091`; Green OD: `0x100038B5`, `0x10003AC9`), which appear to be `init` and `process`. Module sizes from 0x4B8 to 0x1CB8 bytes. Frost reproduces this scheme ("overlays": modules in flash copied to `LARGE` when the chain uses them), which confirms the general idea, but **Frost uses its own format, not the original's**.

This is favorable for VFX: **the original DSP is already data-driven**: a new module in the above format, in the block list, can be loaded by the same path **without changing the DSP code**, if the loader reads the count and offsets from flash on every chain load (and does not copy them once into a fixed table) and if there is no built-in limit. **None of this has been proven.**

**Free space (measured):**
- **App:** ~~80 KB erased at `0x1A4000`–`0x1B7FFF`~~ **Wrong (corrected in section 4.4):** the erased area has two stretches, `0x1A3E00`–`0x1AFFFF` (0xC200 bytes) and `0x1B0200`–`0x1B7FFF` (0x7E00), separated by a live table at `0x1B0000`; and `0x1B8000`–`0x1BCFFF` also has data. In addition, the factory preset read reaches up to `0x1A8FFF`.
- **DSP:** `0x67` ends at DSP flash `0x6B3E8`; according to the GP-5 doc section `0x67` can go up to `0x114000` (start of `0x66`), which would give **about 690 KB free**. **Not verified on the GP-50** (the real DSP flash size and the position of `0x66` need to be checked; Frost's `flash_hash.py` does this, but only on modified firmware).

~~What I still have not found: the module loader.~~ **Found (section 5.2).** The earlier search failed because the base `0x14000` is an immediate passed as an argument (`FUN_00005274(0x14000)`), and the destination windows are in a `.data` section table, which is compressed in the `.bin` and only exists in RAM after the *scatter-load*.

### 5.2 DSP module loader (Ghidra + objdump, analysis only)

DSP addresses (= `0x4000` + offset in `sec_63.bin`). New tools: `tools/dsp_scatter63.py` (redoes the *scatter-load* of the DSP startup and writes the RAM images to `work/gp50-v1.1.0/dsp_ram/`), `tools/dsp_windows67.py` (checks each module against its block window; output in `work/dsp_windows.txt`), `tools/ghidra/DecompRange.java` (decompiles all functions in a range; output in `work/dsp_all.c`).

**Link command dispatch.** `FUN_00006448` checks length and CRC (NAK `0x13`), splits group (high nibble) and index, and calls the group table (`tbb` at `0x6484`). Tables: group 0 at `0x98B0` (8 entries), group 1 at `0x94A8` (2), group 2 at `0x98EC` (4), group 3 empty, group 4 at `0x9914` (3), group 5 at `0x992C` (4), group 6 at `0x993C` (5), group 7 at `0x98FC` (6). Same organization as GP-5 V1.0.6, different addresses. Group 0: `0x0000` → `0x572C`, `0x0001` → `0x5756`, `0x0002` → `0x578C`, `0x0003` → `0x57A8`, `0x0004` → `0x5774`, `0x0005` → `0x5744`, `0x0006` → `0x5710`, `0x0007` → `0x57D8`.

**The handlers load nothing:** `0x0000` (`FUN_00006a3c`) and `0x0005` (`FUN_00006774`) only copy indices, flags and parameters to the control block in RAM `0x20001BF4` and mark the "action" at `+0x2E1` = 2. Fields: model index per module at `+0x171+m`, flag at `+0x17B+m`, last loaded index at `+0x196+m`, parameters at `+0x30+m*0x20` and `+0x1A0+m*0x20`, number of library blocks at `+0x185`. If the module is off (`FUN_00006600`, mask at `+0x0A`), the `0x0005` is saved at `0x20001F00 + m*0x24` and applied when it is turned back on.

**Who loads:** the state machine `FUN_0000f590` (code that runs in RAM; Ghidra shows it at the flash load address), when the action is 2, calls for each module 0..8 (or with block 9 in place of AMP+CAB, when block 9 is on) `FUN_0000662c(m, 1)` (selection and copy) and `FUN_00006584(m)` (init). Before that, it disables interrupts and does `DSB`/`ISB`. **Every change reloads and restarts the whole chain.**

**Library in RAM, once at boot:** `FUN_0000932c` (init) → `FUN_000065d0` → **`FUN_00005274(0x14000)`**. The DSP library is in **DSP flash `0x14000`** (start of section `0x67`), read directly (XIP). It refuses if the number of blocks (`+0x13`) is ≥ 12; it copies the header to the heap (`malloc` = `FUN_00004634`) and, for each block, a `[count][absolute pointers]` vector also to the heap. **There is no fixed limit on modules per block** (only the heap). As in the app, **the counts are read only once at boot**: a module added later only appears if this step runs again.

**Selection and copy: `FUN_00005328(block, index, window*)`:**
- **index ≥ count → uses index 0** (no error, no signal pass-through), same as the app;
- it clears the code window (`FUN_00004960(dst, cap)`) and copies `code` with the **module size**, **without comparing it to the window capacity** (overflow possible with too large a module: the VFX loader must validate this);
- if the data window has capacity ≠ 0, it clears and copies the data the same way;
- it stores the module header pointer at `0x200028A8[block]`; then `FUN_000053b4` calls `init` = `*(hdr+0x10)` with `(block parameters, &beat_ms)`, and the audio loop `FUN_0000ee30` calls `process` = `*(hdr+0x14)` through `FUN_000053d0`, in blocks of **64 samples** (`local_138 = 0x40`).
- The last block of the library (block 10, 2 entries) is special: it is copied **raw** (the whole record) into the module's "flag" window. This is what byte `+9` of the app record selects (`FUN_0000662c`: if `flag ≠ 0xFF`, load `block10[flag]`; out-of-range index → 0). The reverbs use flag 0: their own code is ≤ 0x118 bytes and the common reverb engine is the block 10 blob (`0x10018800`). This explains the GP-5 doc's "wrong flag locks up"; **in this firmware the index is bounded**, but loading the blob into the wrong window can still lock up (not tested).

**Module format (verified in all 93):** `+0x00` code offset, `+0x04` code size, `+0x08` data offset, `+0x0C` data size, `+0x10` `init` entry, `+0x14` `process` entry (Thumb, absolute). Total size = data offset + data size (matches the distance to the next module). Both entries fall inside the copied code.

**Windows per block** (`.data` table at `0x200016F8`: 10 pairs `{main window*, flag window*}`, each `{code destination, capacity, data destination, capacity}`):

| Block | Code (destination + capacity) | Largest factory module | Data | Largest | "Flag" window |
|---|---|---|---|---|---|
| NR | `0x10000000` + 0xC00 | 0xA60 | — | — | — |
| PRE | `0x10000C00` + 0x2C00 | 0x1910 | — | — | — |
| DST | `0x10003800` + 0x1000 | 0xCA4 | `0x28004000` + 0x1400 | 0x88C | — |
| AMP | `0x10004800` + 0x2C00 | 0x291C | `0x28005400` + 0x1800 | 0x978 | — |
| CAB | `0x10007400` + 0x1800 | 0x808 | `0x28006C00` + 0xC00 | 0x74C | — |
| EQ | `0x10008C00` + 0x1400 | 0x1394 | `0x28007800` + 0x800 | 0x174 | `0x10009000` + 0x1000 (inside the code window; unused today) |
| MOD | `0x1000A000` + 0x2000 | 0x1020 | — | — | — |
| DLY | `0x1000C000` + 0xC400 | 0x1110 | — | — | — |
| RVB | `0x10018400` + 0x7000 | 0x118 | — | — | `0x10018800` + 0x6C00 (block 10 reverb engine) |
| block 9 | `0x10004800` + 0x4400 (= AMP+CAB) | 0x1910 | `0x28005400` + 0x2400 | 0xD2C | — |

The code windows are contiguous from `0x10000000` to `0x1001F400`; just above, `0x1001F400`–`0x1001FFFF` is zeroed at boot and used by the firmware. **A module is linked to the fixed address of its block's window** (it is not relocatable); a VFX module would have to be linked the same way and fit in the window. Where do modules without a data window keep state? Hypotheses: after the code, inside the window (DLY has a 0xC400 window and 0x1110 of code), or in the external region `0x29000000` (0xD7580 bytes zeroed at boot). **Not verified.**

**DSP RAM image** (*scatter-load* table at `0xE684`, 5 regions): `0xE6D4` → `0x20000000` (0x1578 bytes copied: code that runs in RAM and *thunks*), `0xFC4C` → `0x20001578` (0x244 bytes, compressed `.data`, Arm compiler RW algorithm at `0x451C`), zeroes `0x1001F400` (0xC00), `0x200017BC` (0x432C, `.bss`) and **`0x29000000` (0xD7580)**.

**DSP flash map** (from code constants, analysis only): `0x4000` firmware (`0x63`); `0x14000` module library (`0x67`, ends at `0x6B3E8`); `0x114000` (0xE000) and `0x122000` (0x36000) factory cab/Tone Clone data, read by `FUN_00007188` and `FUN_00007a68` with signature `0x5AA5`: this is section **`0x66`** (0x43FE4 bytes, from `0x114000` to `0x157FE4`; the contents match: `A5 5A` at `+0` and at `+0xE000`); `0x158000` (0x78000) user area, which the DSP formats if invalid (`FUN_00007480` → `FUN_00007308`), that is, **the DSP has its own routine to write its flash**. Between `0x6B3E8` and `0x113FFF` there are **≈ 675 KB with no reference** in the code (this does **not** prove they are free; see `LESSONS.md`). Total DSP flash size: unknown (the highest reference goes up to `0x1D0000`).

**Consequences for VFX in the DSP:**
1. A VFX module can go in **without changing the DSP's copy/call path**, if it is in the block list before the DSP boot and is linked to the block window. But the lists come from flash `0x14000` and are read once: installing without reflashing the firmware requires **a DSP patch** (build the lists in RAM from VFX slots, as in the app) or writing library `0x67` (what the spec calls reflashing the firmware).
2. The VFX loader must reject modules larger than the window (the original does not check). This defines the *target*'s `blocks[].memory`.
3. An unknown index selects module 0, on both processors: the `spec/10` "missing effect passes the signal" requires a patch in the app (preferably) and, for safety, in the DSP.
4. Processing is in blocks of 64 samples; the audio rate remains unmeasured.

### 5.3 Module ABI, memory and DSP flash writing (analysis only)

Source: disassembly of modules in their window (Gate `0x10000000`, Green OD `0x10003800`, first delay `0x1000C000`) and of the caller `FUN_0000ee30`/`FUN_000053d0`; scan of `movw/movt` pairs in all modules.

**ABI (AAPCS with VFP, floats in `s0…`):**
- `init(float params[8], uint32_t *beat_ms)`: `r0` = block parameters (`0x20001BF4 + 0x1A0 + 32*block`), `r1` = pointer to `60000 / BPM`. Called on every chain reload (5.2).
- `process(float *buf, uint16_t frames, float params[8], r3 = ?, [sp+0] uint8_t *on, [sp+4] uint32_t *beat_ms, [sp+8] = ?)`. `buf` = **64 interleaved stereo frames in float (L, R)**, processed **in place**; the modules seen write the same value to L and R (mono input, as the OpenGP5 hardware doc says). `*on` = block bit in mask `+0x188` of the control block. **`process` is also called with the block off** (`*on = 0`): the module itself does the bypass and lets the tail ring out (the delay keeps draining the buffer and only clears everything when the tail ends). This matches the VFX tail model (`spec/03`). `r3` and `[sp+8]` have not been deciphered.
- **Rate:** the constants point to **44.1 kHz** (`44100.0f` in the DSP firmware, passed to `FUN_00008fe8`; nine `44100.0f`, four `1/44100` and `movw #44100` in the modules; no 48000). **Not measured** (the lesson asks to measure via the echo of a factory delay).

**Where the state lives:** **in the leftover of the code window**, right after the code (Gate: state at `0x10000A64`, code up to `0x10000A60`). The window is cleared entirely before the copy, so the state starts zeroed on every change. The first delay keeps the delay line right there: **22,050 samples in fp16 (44,100 bytes), written one sample yes, one no** (half rate), about 1 s. No module uses `0x29000000` via `movw/movt` (the literal candidates were instruction bytes). Therefore **the memory of a VFX block = window capacity − code size** (DLY ≈ 49 KB, MOD ≈ 8 KB, DST ≈ 4 KB…).

**`0x28000000` is the programmable floating-point coprocessor** (OpenGP5 `docs/platform/hardware.md`; OpenGP5 does not use it because it was not faster than the M4). The module's "data part" (the one going to `0x28004000`+) **is not a table: it looks like the coprocessor's program** (words such as `0x70060000`, `0x50080010`). The DST, AMP, CAB, EQ and block 9 modules also use **fixed per-block addresses in `0x28000000`–`0x28003FFF`** (DST near `0x2800064C`, AMP `0x28000E60`, CAB `0x28001600`–`0x28003DF8`, EQ `0x28003E70`), probably the coprocessor data memory. **A VFX module must not use the coprocessor**: data size 0 and M4F code only. `0x29000000` (0xD7580 bytes zeroed at boot): use unknown; it is not in the OpenGP5 memory table (32 KB at `0x20000000`, 128 KB at `0x10000000`).

**DSP slot commands** (group 2: `0x2000` `0x555C`, `0x2001` `0x5672`, `0x2002` `0x5604`, `0x2003` `0x55D8`; group 7: `0x7000` `0x57EC`, `0x7001` `0x5936`, `0x7002` `0x58C2`, `0x7003` `0x589A`, `0x7004` `0x5868`, `0x7005` `0x586A`):
- `0x2000` (`0x555C`): user IR send block: id `0x15..0x28` (20 slots), sub-index < 5; it joins 0x800 bytes in a buffer and then writes (`FUN_00007a18` → `FUN_000078bc`, name `User IR`). `0x2001` (`0x5672`): writes the slot name/record (`FUN_000070e0` → `FUN_0000751a`). `0x2003` (`0x55D8`): erases (`FUN_00006f80`, marks the entry as 0) and asks to reload the chain.
- `0x7001` (`0x5936`) / `0x7003` (`0x589A`): the same for **80 Tone Clone slots** (internal id = n + 0x29).
- **The ids are checked against fixed ranges** (NAK `0x13` outside them) and the address comes from the region table, not from the message: **there is no write to an arbitrary address through these commands** (analysis only).

**DSP flash writing:** the primitives run **in RAM**: erase a **4 KB** sector (`FUN_00007b30` → `0x200001F0`, argument `{address, 0x1000, 1}`) and program respecting the page (`FUN_00007b6c` → `0x200002A0`, `{address, size, source}`); interrupts disabled during each operation. SPI flash controller at `0x40050000` (e.g. command `0x99`, memory *reset*, at `0x20000214`). The user area at `0x158000` (0x78000) has an index of up to 100 entries of 0x48 bytes in 4 KB sectors, with 3 copies of the header (`FUN_00007308`, signatures `0x5AFA`/`0x5AFF`). **This is a write path already tested by the manufacturer, which a VFX patch in the DSP could reuse** (free sectors to be chosen and proven).

**Not yet verified in the DSP:** `r3` and the 7th argument of `process`; use of `0x29000000`; measured rate; exact map of the 20 IR slots (`0x122000`?) and of the 80 Tone Clone slots inside `0x158000`; total DSP flash size; whether the resident *updater* (outside the `.bin`) erases the whole `0x67` region when updating.

### 5.4 Space in the DSP for the S2 patch (analysis only)

- **Heap:** `__user_initial_stackheap` (`0x45F8`) returns heap `0x20003AE8`–`0x20004AE8` (**4 KB**) and stack `0x20004AE8`–`0x20005AE8` (8 KB, top = initial SP from the vector). `malloc` (`FUN_00004634`) is only called by `FUN_00005274` (library header and vectors, ≈ 0.5 KB): ≈ 3.5 KB remain for new vectors.
- **Library structure in RAM:** global `0x20001750` → header copy (`0x14 + 4*nblocks` bytes); `[+0x14 + 4*block]` → vector `[count][absolute module pointers]`; number of blocks ≤ 11 (`cmp #11; bls`). A patch can, right after `FUN_00005274(0x14000)` (called by `FUN_000065d0`), allocate larger vectors (factory + VFX + "missing") and swap each block's pointer with one write.
- **"Missing" module:** since `init`/`process` only need to return, the code is a `bx lr` (position-independent); one module header per block is enough (`+0x10`/`+0x14` = block window address | 1), 4 bytes of code and 0 data.
- **New code:** `sec_63` ends at DSP flash `0xFD38`; OpenGP5 gives section `0x63` up to **64 KB** (up to `0x13FFF`), that is, ≈ 17 KB to append (the *scatter-load* table uses explicit addresses; the 1 KB header only has `V110` and the vector address, no size). The 64 KB limit comes from the GP-5 and **has not been confirmed on the GP-50**.
- **RAM above `0x20005AE8`** (up to `0x20007FFF`): the literals found in that range are instruction bytes (odd addresses, or inside `FUN_00005274`); use not confirmed.
- **VFX slots:** the range `0x6B3E8`–`0x113FFF` of the DSP flash has no reference. Risk: the OpenGP5 section table gives section `0x67` up to 1 MB; **it is not known whether the updater erases only the written size or the whole range**. If it erases everything, an update with `0x67` erases the installed effects (the firmware works again without them; the presets keep the ids).
- **New commands in the DSP:** the dispatcher (`FUN_00006448`, `tbb` at `0x6484`) has per-group tables with a limit; group 3 is empty. ~~A table will need to be extended~~ **Resolved (5.5):** group 3 has a single pointer slot in flash, empty, which just needs to be filled.
- **Correction of the "missing" module:** since `init`/`process` are absolute pointers and the code can be size 0, **a single header serves all blocks** (5.5); one per block is not needed.

### 5.5 S2 design: VFX command on the link and hooks (analysis only; nothing built or tested)

**Link format, confirmed on both sides.** Frame `[crc8 u8][size u16][type u8][payload]`, with CRC-8 computed over the payload (DSP `FUN_00006394`, app `FUN_0001540a`) and the size counting the 4 header bytes. The payload is `[cmd u16][size u16][data]`, and that second size counts its 4 bytes (e.g. response `0x2002` = `0x4C` = 4 + 0x48). Limits:
- app → DSP: payload ≤ 0x1FC (`FUN_00015480` rejects `≥ 0x1FD`); the DSP reads up to 0x200 bytes (`FUN_000063b4` → `FUN_00009208(…, 0x200)`);
- DSP → app: frame ≤ 0x200 (receiver `FUN_00046a0a`), and buffer `gp-0xD30`–`gp-0xB31` has 0x200 bytes with no other user (search for the offsets `gp-0xD30`…`gp-0xB30` in `app_all.c`).

**DSP: a new command with 4 bytes.** In `FUN_00006448`, group 3 only accepts index 0 and reads the handler at `*(0x94A8 − 0xC)` = **DSP flash `0x949C`**, which is **0** (missing handler → ignore). Only the dispatcher references that address (literal search `0x9480`–`0x94B8`: `0x94A8` at `0x64F4`, `0x94A0` at `0x57A4`, `0x94B0` at `0x63B0`, which is the CRC table). **Patch: write the new handler address | 1 at `0x949C` (offset `0x549C` in `sec_63.bin`)** and you gain command **`0x3000`**. The handler receives `(payload + 4, size − 4)`, runs in the main loop (`FUN_0000942a` → `FUN_000063b4`, outside interrupts) and replies with **`FUN_00008D10(buf, size)`** (data frame) or `FUN_00008D50(code)` (4-byte status; `0x14` = OK). Model: the `0x2002` handler at `0x5604` assembles `[0x2002][0x4C][data]` and calls `FUN_00008D10`.

**DSP: boot hook with 4 bytes.** In `FUN_000065d0`, **`0x65D6`: `bl 0x5274` (`f7fe fe4d`) → `bl vfx_dsp_boot`**. The new code calls `FUN_00005274(0x14000)`, returns the error if any, and then, for each valid VFX slot, sorted by id and skipping repeated ids (`vfx-gp50.md` 5.1g):
1. checks the slot header and CRC; accepts only blocks 0–3 and 5–8 (blocks 4 and 9 are IR/Tone Clone tables in the app, and the last block is copied raw by `FUN_00005328`);
2. checks `code size ≤ window capacity` (table `0x200016F8`), data = 0 and `init`/`process` inside `[window, window + code)`;
3. allocates with `FUN_00004634` a vector `[count + nVFX + 1][factory…][VFX…][missing]` and swaps `[header copy + 0x14 + 4*block]` (the old vector is lost in the heap, ≈ 0.5 KB total, within the ≈ 3.5 KB free).

After that, `FUN_000053a4`/`+0x185` remain the same (they count blocks, not modules).

**DSP "missing" module:** a 0x18-byte header in the new code: code with offset 0 and size 0, data 0, `init` = `process` = address of a `bx lr` from the patch itself | 1. `FUN_00005328` clears the window, copies 0 bytes and stores the pointer; `init`/`process` return without touching the buffer, which is processed in place (5.3), so the signal passes. This works for any block that uses `FUN_00005328` through the normal path.

**App: reads the response without a branch in the receiver.** The synchronous send is `FUN_00015480(type, frame, size, wait=1)` followed by `FUN_000467a2` (sends the next one in the queue and runs `FUN_00046bcc`, which calls the receiver until `gp-0x7154` = 0). For an unknown command (`0x3000`), the receiver only calls `FUN_0001573e` (clears the pending flag), and the frame stays at `gp-0xD30`: `cmd` at `gp-0xD2C`, size at `gp-0xD2A` and data at `gp-0xD28`. No one else writes that buffer in the same task. **Careful:** a spontaneous frame from the DSP (e.g. `0x4001`) can also clear the pending flag (`FUN_000468be`), so `vfx_boot` must check `cmd == 0x3000`, the subfunction and the requested number, and **repeat the query** if they do not match (with a limit; when exhausted, it continues without VFX).

**Command `0x3000` (proposal).** Subfunction in the 1st data byte:

| Sub | Request (data) | `0x3000` response (data) |
|---|---|---|
| `00` list | `[00][n]` | `[00][status][total][n][slot][block][DSP index u16][record size u16][app record, format 4.1]` (up to 0x1F0 bytes; a record with 8 parameters and texts uses ≈ 0x140) |
| `01` erase slot | `[01][slot]` | `[01][status][slot]` |
| `02` write part | `[02][slot][00 00][offset u32][data ≤ 0x1F0]` | `[02][status][slot]` |
| `03` validate | `[03][slot]` | `[03][status][slot]`: checks CRC and window and only then writes the "valid" byte (`FF` → `00`, without erasing), so installation is atomic |

`status` ≠ 0 = rejected (slot out of range, outside the slot, CRC, window). The slot is only used from the next DSP boot on, because the lists are built once (5.2). Writing: `FUN_00007b30(disp, address)` erases 4 KB and `FUN_00007b6c(disp, address, source, size)` programs respecting the page; both run in RAM with interrupts disabled, as in the IR send. **Still to discover:** where to get the `disp` pointer (it is the 1st field of the region descriptors, e.g. the one in `FUN_00007a68`, `ldrd r0, r1, [r5]`).

**Slots (proposal, to be proven):** 8 slots of 64 KB in **DSP flash `0x80000`–`0xFFFFF`**, inside the range with no reference (`0x6B3E8`–`0x113FFF`) and with margin on both sides. Header: `'VFXS'`, size, CRC-32, block, "valid" byte, offsets of the app record and of the DSP module (format 5.2, linked to the block window). 64 KB covers the largest window (DLY, 0xC400) plus the record.

**Patch list (proposal):**

| Where | Original bytes | New |
|---|---|---|
| DSP `0x65D6` (`sec_63` + `0x25D6`) | `FE F7 4D FE` (`bl 0x5274`) | `bl vfx_dsp_boot` |
| DSP `0x949C` (`sec_63` + `0x549C`) | `00 00 00 00` | `vfx_cmd | 1` |
| DSP `0xFD38`… (end of `sec_63`) | — | new code (`vfx_dsp_boot`, `vfx_cmd`, "missing" header) |
| app `0x197A6` (file `0x97A6`) | `84 C0` | `9F B9` (missing id → last index, 4.5) |
| app `0x46C6E` (file `0x36C6E`) | `49 FF F1 12` | `jal vfx_boot` |
| app `0x16C6C0`… (4.6) | `FF…` | `vfx_boot` and tables |

Original bytes checked in `sec_62.bin`/`sec_63.bin` (xxd). The DSP must be reflashed (section `0x63`), with risk R2.

### 5.6 Writing to the DSP, slot format and limits (analysis only)

**DSP flash device:** it is a fixed descriptor in **RAM `0x20001EF4`**. In `FUN_0000932c`, `0x933C` loads `0x20001EF4` (literal at `0x93E0`) and calls `FUN_00007b56`, which writes `{0, 0x200, sector 0x1000, page 0x100}` and jumps to the controller init (`0x4C58`). Every region receives that pointer as its 1st field (`FUN_00006f94`; e.g. `FUN_00007a68` stores `{disp, base}` at `0x20003778`). The VFX handler calls `FUN_00007b30(0x20001EF4, address)` and `FUN_00007b6c(0x20001EF4, address, source, size)`; the 0x100 page comes from `disp+0xA`.

**Limit of section `0x63`:** the DSP itself pins the library at `0x14000` (`mov.w r0, #0x14000` at `0x65D2`), so the firmware cannot go past `0x13FFF`: **64 KB from `0x4000`, ≈ 17 KB free after `0xFD38`** (per the flash layout; whether the updater accepts a section larger than the original has not been tested).

**What the updater erases:** the `.bin` does not answer. The HTFW table "destinations" (`0x200000`, `0x240000`, `0x280000` for `0x63`/`0x67`/`0x66`) **are not DSP flash addresses** (there they sit at `0x4000`, `0x14000` and `0x114000`), and `0x67` (0x573E8 bytes) does not even fit in the 256 KB between two of them. The GP-5 protocol's BEGIN only says "the loader erases the section" and carries the size. To answer this: read the DSP resident via J7 or test on the pedal (both require authorization). Until then, **the slots must be treated as lost in an update that includes `0x67`** (the presets keep the ids, 4.5).

**Slot format = the spec's v5 container, written as it arrives** (`spec/06`): 64-byte header (`VFX\0`, version 5, size, CRC32, target `gp50`, ABI, block, id, name) and then the target record. No header of its own and no "valid" byte: an interrupted write fails the CRC and the slot is discarded, as `spec/10` asks ("any failure discards only that slot"). This replaces the `'VFXS'` header proposed in 5.5.

**`gp50` target record, ABI 1 (proposal),** offsets relative to the start of the record and all checked against the container size:

| Offset | Field |
|---|---|
| `+0x00` | `u8` firmware block (0 NR, 1 PRE, 2 DST, 3 AMP, 5 EQ, 6 MOD, 7 DLY, 8 RVB) and 3 zero bytes |
| `+0x04`/`+0x08` | offset/size of the **app record** (format 4.1; ≤ 0x1E0, to fit in a link response) |
| `+0x0C`/`+0x10` | offset/size of the **DSP module** (format 5.2, linked to the block window, data 0) |
| `+0x14`/`+0x18` | offset/size of the **`0x1001` description** already prepared (`spec/08` format), which the tool builds from the manifest |

**Blocks:** the spec numbers gate 0, pre 1, wah 2, drive 3, amp 4, eq 5, mod 6, delay 7, reverb 8; the GP-50 numbers NR 0, PRE 1, DST 2, AMP 3, CAB 4, EQ 5, MOD 6, DLY 7, RVB 8, Tone Clone 9. The *target* maps gate→0, pre→1, drive→2, amp→3, eq→5, mod→6, delay→7, reverb→8. **Wah is not accepted** (there is no block), nor CAB and Tone Clone. A VFX reverb uses `rec[9] = FF` (its own code, without the block 10 engine).

**Validation (at DSP boot and in the "validate" subcommand), in the order of `spec/10`:**
1. magic and version;
2. sizes (header ≥ 64, total ≤ slot and multiple of 4);
3. target and ABI;
4. accepted block and equal to the record's;
5. CRC32;
6. app record id (`rec+0`) equal to the header's;
7. module: code inside the container, `size ≤ window`, data 0, `init`/`process` odd and inside `[window, window + code)`;
8. repeated id in the block: the factory one or the earlier slot wins.

**Where the CRC goes (the `spec/10` leaves the choice to the firmware since 2026-12-04, at the owner's request):** checking over a copy is not possible at boot, because the DSP has no RAM to copy the module (up to 0xC400 bytes against ≈ 3.5 KB of heap). The CRC is computed on flash, read by XIP, and the code is copied later, on every selection, by `FUN_00005328` from the same flash. A check after the copy would require a patch in that path; it remains an option.

**Revised `0x3000` subcommands:** `00` list, as in 5.5; `01` erases **one** 4 KB sector (`[01][slot][sector]`), so each request is short and the app does not exceed the wait timeout; `02` writes a part; `03` validates (returns the `spec/08` status: 0, 2, 3, 4, 5, 6, 8); `04` reads a part (`[04][slot][00 00][offset u32][size u16]`), used for `0x1001` (description) and `0x1003` (64-byte header of each slot). The statuses use the `spec/08` codes. **Cache:** the DSP reads flash by XIP; after writing, validation may see stale data if there is a read cache. Not verified; the lists are only built on the next boot anyway.

### 5.7 DSP patch: code and emulation (2026-12-04; emulated, never run on the pedal)

**Files:**
- `patch/dsp/vfx_dsp.c` and `vfx_dsp.ld`: C for Cortex-M4F, linked at `0xFD38`, **1,557 bytes**, no variables in RAM (the *linker* rejects `.data`/`.bss`);
- `tools/patch_dsp63.py`: checks size and original bytes, appends the code and writes the two hooks;
- `tools/make_vfx_gp50.py`: test v5 container, target `gp50`, ABI 1, with a stub module that marks the buffer;
- `tools/emu_dsp_vfx.py`: Unicorn test, with `work/.venv`.

Build: `arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -ffreestanding -nostdlib -ffunction-sections -T vfx_dsp.ld -Wl,--gc-sections -Wl,-e,vfx_dsp_boot -Wl,--undefined=vfx_cmd`. Output: `work/patched/sec_63_vfx.bin` (0xC350 bytes), with `bl 0xFD38` at `0x65D6` and `0x0000FF4D` at `0x949C`.

**State without its own RAM:** `build_lists` allocates a **larger** copy of the library header (header + `state_t`: up to 8 entries `{id, slot, block, index, module*, app record*}`), builds all the new vectors and, last, swaps global `0x20001750` in a single write. The handler finds the state right after the header (`+0x14 + 4*nblocks`), via the `'VFXL'` marker. If `malloc` fails before the swap, the factory lists remain.

**What the emulation actually runs:**
- original firmware code: `FUN_000065d0` with the call already branched, `FUN_00005274`, `FUN_00005328` (selection and copy to the window) and dispatcher `FUN_00006448` (CRC-8 and group 3 table, from a complete frame);
- patch code: everything.

Simulated in Python: `malloc` (linear allocator over heap `0x20003AE8`–`0x20004AE8`), flash erase and write (write only clears bits, like NOR) and sending the reply (`FUN_00008D10`). The initial RAM comes from `work/gp50-v1.1.0/dsp_ram/`.

**Result: 38 of 38 checks pass:**
- counts of all blocks (factory + VFX + "missing" in 0, 1, 2, 3, 5, 6, 7, 8; CAB, block 9 and block 10 intact);
- slot with repeated id discarded (the earlier one wins), bad CRC and another target rejected, and ordering by id;
- VFX `process` runs from the MOD window (`0x1000A000`), the "missing" one leaves the buffer intact, and the factory index still chooses the same module;
- list over the link, with indices 11/12 in MOD and 10 in DLY;
- installation in parts in slot 6 (erase sector, write 0x1C0 at a time, validate = 0, read the header back), write outside the slot rejected (2), module larger than the window rejected (2);
- new boot with the slot installed (reverb 10 + 1 + 1), and boot with no slot ("missing" only);
- heap usage: 0x4B0 bytes counting the factory library.

**Not covered by the emulation:** interrupts and the audio loop, CRC32 time at boot (≈ 50 KB per slot, no table), XIP cache after writing, the real behavior of the flash routines in RAM, and the app's wait timeout for a response during a 4 KB erase.

~~**Open item for the app (from 5.6, point 8):** the DSP does not know the factory ids…~~ **Resolved in the DSP:** all 93 factory ids are below `0x10000000` (the largest is `0x0F000000`, checked in `sec_65.bin`). The DSP rejects (status 8) ids below that and from `0xFFFFFF00` upward, which is the range reserved for the app (the "missing" record uses `0xFFFFFFFE`). Thus no VFX can repeat a factory id. This is a limit of the target, which the `gp50` *target* declares. After the change, the DSP test has **40 of 40** checks.

**Writing from code in flash (GP-150 lesson, "An emulator that stubs the flash driver…"):** `vfx_cmd` runs from DSP flash (XIP) and calls the erase and write routines. The routines themselves run in RAM with interrupts disabled, and that is exactly how the factory IR-send handler (`0x2000`) writes, also running from flash. This reduces the risk, but **does not eliminate it**: the first write on the pedal must be treated as untested, with the owner present and a way to read it back.

### 4.8 App patch: VFX lists at boot (2026-12-04; simulated, never run on the pedal)

**App `gp` = `0x20011658`** (`sethi $gp,#0x20011; ori $gp,$gp,#0x658` at `0x1D24`). This gives the globals fixed addresses: library header copy `0x20004D94` (`gp-0xC8C4`), counts `0x2000E05C` (`gp-0x35FC`), frame received from the DSP `0x20010928` (`gp-0xD30`).

**Files:**
- `patch/app/vfx_app.c` and `vfx_app.ld`: C for NDS32, linked at CPU `0x16C6C0` (end of section), **832 bytes**, no variables in RAM;
- `patch/app/build.sh` and `tools/patch_app62.py`: build and apply, checking size and original bytes;
- `patch/app/test/` and `tools/sim_app_vfx.sh`: test in the Andes toolchain GNU simulator (`nds32le-elf-run`).

Output: `work/patched/sec_62_vfx.bin` (0x15CA00 bytes), with `jal 0x16c6c0` at `0x46C6E` and `9F B9` at `0x197A6`.

**Build:** `-std=gnu99 -Os -mcmodel=large -mno-fp-as-gp`, linked with **`--no-relax`**. Without that, the *linker* replaces calls with `ifcall9` (IFC) and data accesses with `addi.gp` relative to its own `_SDA_BASE_`, but the code runs with the firmware's `gp`. `build.sh` rejects any `ex9`, `ifcall` or `.gp` in the output. The 62 distinct instructions the code uses all appear in the firmware disassembly.

**What `vfx_boot` does:**
1. asks the DSP for the list (`0x3000`, sub 0, one entry per query). Before each send it zeroes the received `cmd`, so it never accepts a stale frame. After the wait it checks `cmd`, size, subfunction and number, and repeats up to 4 times;
2. copies each record to RAM (app `malloc`), checking 1–8 parameters, size and `rec[9] = FF`, and accepts only blocks 0, 1, 2, 3, 5, 6, 7 and 8;
3. builds all the new tables (factory + VFX + "missing") and checks that each VFX index is the one the DSP gave (`factory count + position`);
4. only then swaps, block by block, first the table (which contains the old one) and then the count that the getter checks;
5. continues to `FUN_00044e92`.

Any rejection (DSP without the patch, status ≠ 0, diverging index, `malloc` failing) leaves the factory lists.

**Simulation:** the simulator runs the **firmware's own code** from the patched image:
- `FUN_000196d8` (library load), getter `FUN_0001966a`, `FUN_00019746`;
- `FUN_00019782` with the `0x197A6` patch, and the preset-load translator `FUN_000439dc`;
- `vfx_boot`/`vfx_build`.

Four points in the image become `j` to stubs at `0x600000`: `malloc`, link send, link wait and initial preset load. A fake DSP replies like the DSP patch and sends an intruding `0x4001`.

**Result: 32 of 32 checks pass:**
- counts of all blocks;
- records at the DSP indices, "missing" at the end of each block and factory intact;
- VFX id → correct index and factory id → same index as before;
- unknown id → "missing" (MOD 13, DLY 11; without VFX, MOD 11);
- retry after the intruding frame (4 sends for 3 entries);
- rejections: status 1, diverging index, `rec[9] ≠ FF`, CAB block and `malloc` failing midway.

**Not covered:** other tasks and the screen (how the list and the "missing" name appear), the real link and timing, `FUN_00046c52` (factory restore; uses the lists already built). **Dependency:** with the patched app and the original DSP, the DSP does not answer `0x3000`. The app then repeats the send through its timeout mechanism (`FUN_000469be`, `FUN_0004699c`; above 10 attempts it calls `FUN_00047a86`, effect not deciphered). **Both sections must be flashed together.**

### 4.9 App patch: `spec/08` transport over USB (2026-12-04; simulated, never run on the pedal)

**Two more hooks** (original bytes checked by `tools/patch_app62.py`):
- **`0x4C0A6`: `jal 0x16520` (`49 FE 52 3D`) → `jal vfx_usb_in`.** Same arguments (destination `gp-0xB8`, USB buffer `*(gp-0x150)`, size `*(gp-0x14C)`). A transfer that starts with the event `CIN 4, F0 7F`, or that continues an already open VFX frame, is handled by the patch and returns 0; with 0, `FUN_000438f0` does nothing. **Everything else goes to the original `FUN_00016520`**, so the Valeton protocol and ordinary MIDI do not change. This gets around the original assembler's 0x40-byte limit: a VFX frame is up to ≈ 250 bytes and arrives in several USB transfers.
- **`0x46B76`: `jal 0x1573e` (`49 FE 75 E4`) → `jal vfx_rx_hook`.** This is the common end of the link receiver for frames no handler took (and for `0x6000`, `0x5002`, `0x7004`, `0x7005`). If the command is `0x3000`, it copies the response to the patch state and counts it; in any case it calls `FUN_0001573e`.

**State in RAM:** `vfx_build` now starts by swapping the library header copy for a larger copy (the same 0x3C bytes, followed by the patch state, with the `'AXFV'` marker), in one write. This applies even when the list is rejected, so the protocol works and can install effects even without any valid VFX.

**Requests to the DSP outside the DSP task:** the factory IR send (`FUN_00019a4e`, called by the main task) **only enqueues** frames (`FUN_0004650e` → `FUN_00015480`) and does not wait. The DSP task (`FUN_00027af0` → `FUN_00046a0a`) is what sends and receives. The queue has 12 entries (`gp-0x8998` write, `gp-0x8996` read) and `FUN_00015480` **does not check whether it is full**. The patch follows the same rule: `dsp_txn` waits for a queue slot, enqueues a request with wait = 1 and waits (with `FUN_0005cb88(1)`) for the response that the hook captures, with a timeout. It never calls the DSP task's synchronous wait.

**Commands (`spec/08`):**
- `0x1003`: protocol 1, ABI 1, target `gp50`, 8 slots of 0x10000. Each slot is read by the DSP (sub 4, 64 bytes): all `FF` = empty; `VFX\0` = id, block and name from the header; other content = occupied with id 0.
- `0x1000`: the whole message stays in RAM, because the PC sends the packets back-to-back, every 2 ms, with no per-packet control (`tools/upload.py`). When complete, the patch sends the ACK, then erases the slot sectors and writes in 0x1C0 parts via the DSP, validates (sub 3) and replies `status, slot`. Status: 1 slot outside 1–8; 2 larger than the slot or out of memory; 7 DSP failure or timeout; the others come from DSP validation.
- `0x1001`: counts the block's entries **without the "missing" one**. For a VFX (flag 1), it reads the container header and the record header from the DSP and then the record's prepared description (`+0x14`/`+0x18`). If it cannot, it converts from the 4.1 record. For factory effects, it converts from the 4.1 record: name, category, min./max./step/default, position, unit 0, no flags, no sync, no suffix, no options. The wah (spec block 2) has count 0.
- Replies to the PC: message with `P = 3`, in frames of **16 data bytes** (43 MIDI bytes, which fit in the 0x40 bytes of a USB transfer from `FUN_000431ba`), sent by `FUN_000432a2(frame, size, 0)`. The spec allows packets smaller than 119 bytes.
- Frames with a wrong `chk` or out of order are ignored, with no ACK. The PC's ACK to the replies (TOTAL = 0) is ignored. `0x1002` (restart, optional) was not implemented.

**Simulation** (`tools/sim_app_vfx.sh`): now with three more functions branched to stubs (`free`, `FUN_0005cb88` and the USB send `FUN_000432a2`), a fake PC that assembles 16-event USB-MIDI transfers and a fake DSP with slot flash. The real receiver hook runs as the receiver would. **54 of 54 checks pass:**
- the previous 32;
- ACK with the PC's SEQ;
- `0x1003` (occupied and empty slot);
- `0x1001`: factory (count 13 in MOD, with 2 VFX and without the "missing"), VFX with the description read from the slot, VFX with an unreadable slot (record description), past the end, wah;
- `0x1000`: writes to slot 3, which ends up identical to the container (1 erase, 1 write, 1 validation); slot 9 rejected (1); damaged container (4, by DSP validation);
- wrong `chk` with no ACK, every frame to the PC fits in one transfer and has a valid `chk`;
- a Valeton SysEx frame goes through the original `FUN_00016520` and comes out the same.

App code: **4,152 bytes**. The 90 distinct instructions all appear in the firmware.

**Not covered, and risks:**
- the real concurrency between the main task and the DSP task, which in the simulator responds within the `delay`;
- timing: a write of ≈ 50 KB needs ≈ 13 erases and ≈ 115 parts over the link, and **may exceed the 5 s** that `tools/upload.py` waits for the response (not measured);
- the app heap's free memory for the whole message (the heap has ≈ 180 KB, from `0x2001F3B0` to `0x2004C000`; the free amount at runtime is unknown);
- the main task's stack (the patch uses little, because the buffers are in the state);
- the USB driver's behavior with 16 events per transfer.

## 5b. Protocol with the PC/Suite (`ProtocolAnalysis.c`, Ghidra, analysis only)

**Two links, same dispatcher.** The main task (`FUN_0004beae`) receives:
- message **`0xF01`** (USB MIDI): `FUN_00016520` joins the USB-MIDI packets into a SysEx frame of up to 0x40 bytes and calls **`FUN_000438f0`** (link 0, active only with the `gp-0xB900` flag);
- message **`0x1001`** (frame with 2 bytes before `F0`, as in BLE MIDI; **BLE not confirmed**): **`FUN_00043724`** (link 1); if the frame is not a protocol SysEx, it goes to ordinary MIDI (`FUN_000165e2`).
GP-150 lesson confirmed: there is more than one link; the VFX patch must enter through the USB link (`FUN_000438f0`).

**Frame (packet):** `F0`, then each byte in two nibbles (high first) (`FUN_0004089c`), `F7`. Decoded: `[crc][total packets][index][size][data…]`, CRC-8 (`FUN_0001540a`) over `[total..data]`. The packets of a message are joined in a heap buffer of **at most 0x2000 bytes** (`FUN_00043876`/`FUN_000438a6`); when the last one arrives, the message goes to **`FUN_00043374(msg, size, link)`**. Status reply `FUN_000408e8(link, code)`: payload `01 00 03 14 08 code` (`0x14` = ACK, as on the GP-5). Send: `FUN_0004085c` (nibbles) → `FUN_000432a2` → `FUN_000431ba` (link 0, packets ≤ 0x40) or `FUN_000431e8` (link 1).

**Dispatch by `msg[0], msg[1]`** (`FUN_00043374`):
- **`12 xx` = query** → `FUN_000429b4(i)` → table **`0x140BB0`**: `30`→0 (state; this is the query that answered `11 30 01 00` on the pedal), `40`→1, `10`→2, `41`→3, `45`→4, `20`→5, `50`→6, `24`→7, `1A`→8, `1C`→10, `32`→11; handled separately: `25`, `43`, `4F`.
- **`11 xx` = write** → `FUN_000429a0(i, data)` → table **`0x140BE0`** (22 entries): `11`→0, `44`→1, `47`→2, `48`→3, `49`→4, `4A`→5, `42`→6, `3F`→7, `4B`→8, `31`→9, `1F`→10, `43`→11, `4F`→12, `4C`→13, `4D`→14, `15`/`51`/`52`/`53`/`40`→15–19, `5A`→20, `33`→21. **Entries 15–19 point to `FUN_0004215c` ("Invalid Upper Command")**: those five commands do not exist on the GP-50. Handled separately: `13`, `21`, `22`, `23`, `25`, `26`, `27`, `46` (`FUN_00042fd8`) and **`6F`**.
- **`11 6F`**: replies ACK, drives a control pin low, waits 100 ms and calls `FUN_00049ff6`, which turns off peripherals and **jumps to address 0** (the factory loader). It may be the GP-5's "enter update" or just a reboot; **do not test** (see `LESSONS.md`, "Record where every claim about the flasher came from").
- Notifications from the pedal to the PC: 57 routines in table `0x140AF0`, called by `FUN_00043182(i, …)` (frames `12 42`, `12 43`, `12 4D`…).
- Preset readers through the protocol: `FUN_00041edc` and `FUN_00042a26` (via `FUN_0004972e`, section 4.4).

**Where the VFX commands go (`spec/08`):** VFX frames are `F0 7F chk …`; in Valeton's, the byte after `F0` is always a nibble (`00`–`0F`). **The two are distinguished by the second byte**, so the natural hook is the entry of `FUN_000438f0` (USB link): if `buf[1] == 0x7F`, branch to the VFX handler and do not pass it to the Valeton decoder. Open items: (a) `FUN_00016520` limits the assembled frame to **0x40 bytes**, and a VFX packet has up to 119 data bytes in nibbles (about 250 bytes): the hook must come **before** that limit or the *target* must declare smaller packets; (b) the VFX response needs the USB send path (`FUN_000431ba`, packets up to 0x40 bytes); (c) **the VFX message size** (whole container) does not fit in Valeton's 0x2000 buffer: the VFX handler needs its own buffer or part-by-part writing. No Valeton command needs to be removed.

## 6. What was not found

- No `sethi` instruction loads `0x190` (`0x190000`). There are `sethi #0x1a0/0x1b0/0x1d0` near `0x9692`, `0x39224` and `0x3981E`, not examined. Access to section `0x65` probably goes through a calculated base address or a flash API.
- ~~Effect table readers~~ **Resolved in section 4.2** (single getter `FUN_0001966a`). It remains to prove that no other code reads section `0x65` through another path (e.g. preset load reading `0x190000` directly, protocol with the Suite).
- ~~Boot point~~ **Found:** `FUN_000196d8(0x1a0000)` at `0x4C02A` (section 4.2). The order relative to the first preset load remains to be confirmed.
- Audio rate: not measured.
- SysEx protocol of the original app with the Suite: not mapped (see `ProtocolAnalysis.c`).
- Free memory in the DSP and the app: not measured.

## 7. Next steps of Phase 2

1. ~~Locate the references to the library~~ Done (4.2). ~~How the preset references the effect~~ Done (4.3). ~~How the effect reaches the DSP~~ Partly done (5): the DSP uses the **index**.
2. ~~Find the module loader in the DSP~~ Done (5.2, 5.3). Remaining: `r3`/7th argument of `process`, use of `0x29000000`, map of the IR/Tone Clone slots, whether the resident *updater* erases the whole `0x67` region.
3. ~~Confirm that no other code reads `0x190000`/`0x1A0000`~~ Done (4.4), with corrections: the factory read goes up to `0x1A8FFF`; `0x1B0000` and `0x1B8000` are in use.
4. ~~Map the USB protocol with the Suite~~ Partly done (5b). Remaining: the meaning of each `11 xx`/`12 xx` (only indices and handlers), what `11 6F` does in the loader, confirm that link 1 is BLE, and where `FUN_00016520` limits to 0x40 bytes (impact on VFX packet size).
5. Discover the meaning of byte `+4` of the record and of the header sizes `0x3DF4`/`0x3C0C`.
6. Measure the audio rate (constants indicate 44.1 kHz) and the app's free RAM.
7. ~~App patch point for a missing effect~~ Designed (4.5); app code space measured (4.6). ~~GUI × hook order~~ (4.7), ~~DSP heap~~ (5.4), ~~where the slots go~~ (S2, `vfx-gp50.md` 5.1g). ~~Branch in the receiver~~ (unnecessary), ~~DSP command table~~ (group 3, `0x949C`), ~~`FUN_00005274` call~~ (`0x65D6`): section 5.5. ~~Flash device pointer~~ (`0x20001EF4`), ~~slot format~~ (v5 container, `gp50` record ABI 1), ~~`0x63` limit~~ (64 KB by layout): section 5.6. ~~DSP patch code~~ written and emulated (5.7). ~~`vfx_boot` and the `0x197A6`/`0x46C6E` patches~~ written and simulated (4.8). ~~`F0 7F` entry with `0x1000`/`0x1001`/`0x1003`~~ written and simulated (4.9). Remaining: the spec's `gp50` *target* (profile: `GP-50 MIDI` port, `container.max_bytes` 0x10000, ids ≥ `0x10000000`, accepted blocks); the duration of a write against the tool's timeout; what the updater erases in `0x67` (only with J7 or the pedal); ~~redo the HTFW~~ done: `tools/build_htfw_gp50.py` (LZO1X-1, recompression of the original byte-for-byte identical) and images in `work/release/` (2026-12-04); flasher `tools/gp50tool.py` (not used on the pedal).
