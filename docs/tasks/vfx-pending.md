# Task list: what is missing for VFX support on the GP-50

Written on 2026-12-07. The GP-50 stays **out of** fx-studio's `devices/targets.json` until the items marked **(blocker)** are done.

Proven on the pedal so far (`../specs/vfx-gp50.md` 5.7 and 5.8): flashing the patched `0x63` + `0x62` and the full image; one modulation
effect (`VFX Trem`, 624-byte test module) installed in a blank slot 1, listed in MOD and audible; the full image kept the installed slot.
On a second GP-50 (5.9): image accepted by Valeton Suite, 8 free slots of 16 KB, a tremolo installed in slot 1 from the ToneFX web page.

## 1. Firmware

- [ ] **(blocker)** Partly done (5.9): zeroed sectors are now erased by a routine that waits for the flash, and one install that needed it
  worked on the pedal. Sectors with data, an installed effect included, are refused: replacing and removing are still missing.
  Original report: freeze when overwriting or erasing a slot that holds data: the erase completes, the DSP stops answering and the effect is
  lost (5.8). Until fixed, an installed effect cannot be replaced.
- [ ] **(blocker)** Partly done (5.9): the 8 slots are now 16 KB pieces with no data, found at boot, and all 8 read as free on one pedal.
  Missing: install in slots 2-8 on a pedal. Original report: more than one slot: only slot 1 was used. Slots 2-8 hold data that is neither erased nor a VFX; find out what it is and
  whether DSP flash `0x80000`-`0xFFFFF` is really free, or move the slots (5.7).
- [ ] **(blocker)** SysEx frames over 44 bytes are lost by the app (root cause not found; a USB capture on the pedal side is open). The PC tool
  works around it with `CHUNK = 16`. Fix it, or keep the limit and declare it in the target profile.
- [ ] The app still reports 64 KB per slot; the DSP takes 16 KB and answers "too large" above that.
- [ ] Effects larger than one 4 KB sector: never installed on a pedal (emulated only). Includes the write time and the app's free heap for a large message.
- [ ] App freeze seen once after failed writes (5.7): not reproduced; check it goes away with the erase fix.
- [ ] Restart command `0x1002` (optional in the spec): missing, the pedal has to be power-cycled.

## 2. Verification on the device

- [ ] **(blocker)** Recovery path proven: the original `.bin` back through the Suite and the factory loader, or J7/SWD (risk R2).
- [ ] Blocks other than MOD: one effect each (NR, PRE, DST, AMP, EQ, DLY, RVB).
- [ ] A preset that references a missing effect passes the signal.
- [ ] Audio rate: 44.1 kHz comes from firmware constants, not measured.
- [ ] Compare the audio of an installed effect with the same source on the computer (`spec/07`).
- [ ] LCD resolution, colors and R/B order of the emulator against the device.

## 3. Target and build tools

- [ ] **(blocker)** Target `gp50` for `vfx-guitar-plugin-spec` (profile, adapter, runtime, packer), so that portable effects build for the
  pedal. Today the only effect is hand-written for the module ABI (`../../effects/gp50_trem`, `tools/make_effect_gp50.py`).
- [ ] Build the spec examples with it and compare in the emulator, then on the device.
- [ ] Record the GP-50 findings of 5.7 and 5.8 in the spec's `LESSONS.md`.

## 4. fx-studio (only after the items above)

- [ ] Upload from the browser (`frontend/src/flash/vfx.ts` speaks the GP-150 link): 3-byte TOTAL/OFF, no GP-150 warm-up query, 16 data bytes
  per frame while the 44-byte limit exists, write only into a blank slot while the freeze exists.
- [ ] `parseVfx`: the GP-50 record keeps the identifier in the app record (offset at record `+0x04`), not at the GP-150 position.
- [ ] Add the target to `devices/targets.json` and to `backend/tests/test_compat.py`.
- [ ] Update the VFX page (`frontend/src/vfx`), which says other pedals are not supported.

Draft of the `targets.json` entry (values from `../specs/gp50-firmware-map.md` 5.2 and 5.6; `last` and `bytes` to be revised by section 1):

```json
{
  "id": "gp50", "family": "vfx-44k",
  "container": 5, "abi": 1, "rate": 44100, "max_knobs": 8, "max_slots": 1,
  "midi": {"length_bytes": 3},
  "slots": {
    "vfx": {"label": "VFX", "first": 1, "last": 1, "bytes": 65536, "from": 0, "command": "0x1000", "list": "0x1003", "truncate": false}
  },
  "blocks": {
    "NR":  {"canonical": "gate", "menu": 0, "code": ["0x10000000", 3072]},
    "PRE": {"canonical": "pre", "menu": 1, "code": ["0x10000c00", 11264]},
    "DST": {"canonical": "drive", "menu": 2, "code": ["0x10003800", 4096]},
    "AMP": {"canonical": "amp", "menu": 3, "code": ["0x10004800", 11264]},
    "EQ":  {"canonical": "eq", "menu": 5, "code": ["0x10008c00", 5120]},
    "MOD": {"canonical": "mod", "menu": 6, "code": ["0x1000a000", 8192]},
    "DLY": {"canonical": "delay", "menu": 7, "code": ["0x1000c000", 50176]},
    "RVB": {"canonical": "reverb", "menu": 8, "code": ["0x10018400", 28672]}
  },
  "pedals": [
    {"model": "GP-50", "firmware": "V1.1.0", "paths": ["vfx"], "proof": {"MOD": "device", "*": "emulator"}}
  ]
}
```
