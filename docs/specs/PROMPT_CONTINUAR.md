# Continue: flash the VFX to the Valeton GP-50 (Track A, Phase 5)

Working folder: `/media/ricardo/Work/Testes/Matribox1_WebController/Fw_RevEng/GP-5-50/GP50`. First read `docs/specs/vfx-gp50.md` (plan; R1 resolved, R2 open) and, in `docs/specs/gp50-firmware-map.md`, sections 4.8, 4.9, 5.5–5.7 and item 7. Then read `work/release/LEIAME.md` (images, hashes, what each write overwrites). VFX spec: `/media/ricardo/Work/Testes/Matribox1_WebController/Fw_RevEng/GP-150_V1.1.1/vfx-guitar-plugin-spec/` (`AGENT.md`, `LESSONS.md`).

## Rules (from the owner, always apply)
- **No writing to the pedal without the owner's explicit authorization, given in this session, and without first saying what will be overwritten.** The 2026-12-04 authorization was suspended by the owner himself ("wait before flashing"): **ask again before flashing.**
- **Do not send `11 6F`** (jumps to the loader) without specific authorization. `gp50tool.py` only sends it with `--allow-loader-jump`.
- Separate verified and unverified; do not reuse addresses from another firmware; Python over the firmware data with `-I`; new lessons in `LESSONS.md`, shown to the owner before publishing; findings in the map.
- Do not update this prompt on your own: only when the owner asks.

## State (2026-12-04)
- **Images ready** in `work/release/`, made by `tools/build_htfw_gp50.py` (LZO1X-1; recompressing the original gives the file byte-for-byte identical, `--selftest`):
  - `GP-50 V1.1.0 VFX.bin` (sha256 `888cbd7a…ca7677`): all 5 sections, `0x63` and `0x62` replaced;
  - `GP-50 V1.1.0 VFX (so 0x63+0x62).bin` (`283ecb79…18b3bd`);
  - way back: `Valeton GP-50 V1.1.0.bin` (`0e14f2b0…`).
- **Tests, over the same bytes as the images:**
  - DSP 40/40: `work/.venv/bin/python -I tools/emu_dsp_vfx.py work/patched/sec_63_vfx.bin work/gp50-v1.1.0/sec_67.bin work/gp50-v1.1.0/dsp_ram`;
  - app 54/54: `tools/sim_app_vfx.sh`;
  - flasher 9/9: `python3 -I tools/test_gp50tool.py`.
  - Rebuild: `patch/dsp/build.sh`, `patch/app/build.sh` and then `build_htfw_gp50.py`.
- **Flasher `tools/gp50tool.py`:** it is OpenGP5's `gp5tool.py` adapted; the protocol, waits and retries are `gp5tool.flash()` itself, unchanged. It adds:
  - accepts only the 3 known images (by hash) and checks the sections;
  - default sections `dsp,app`;
  - without `--allow-loader-jump`, it refuses if the pedal is not in update mode;
  - asks you to type `GRAVAR`;
  - logs every frame in `work/flash-logs/`;
  - `vfx-info` (command `0x1003`, read-only) checks the patch afterwards.
  - **Uses mido** (`pip install mido python-rtmidi` on the remote machine; the owner will install it).
- **Package for the remote machine:** `work/remote-bundle/`, with the flasher, `gp5tool.py`, `gp5_proto.py`, `htfw.py`, the LZO reader, the 3 images and `SHA256SUMS`.

## Environment
- Pedal at `ssh <pedal-host>` (through a tunnel; connection details are kept out of the repository). Port `hw:2,0,0`, `GP-50 MIDI 1`. Before flashing, read-only.

## Next steps
1. Check the SSH tunnel (`ssh <pedal-host> hostname`) and whether mido is installed there (`python3 -c "import mido, rtmidi"`).
2. Copy `work/remote-bundle/` to the remote machine (for example `~/gp50-flash/`) and check `sha256sum -c SHA256SUMS`.
3. Read-only, there:
   - `python3 -I gp50tool.py status`: expected "stock firmware", response `11 30 01 00`;
   - `python3 -I gp50tool.py check "GP-50 V1.1.0 VFX.bin"`;
   - `python3 -I gp50tool.py vfx-info`: with the original firmware, expected "No answer".
4. **Before asking for authorization, establish the recovery path** (none has been tested on the GP-50 yet):
   - how to enter update mode with the buttons: not found in the manual; the GP-5 uses footswitch + PARA, the GP-100 uses both footswitches + PARA, the GP-200 enters by powering on with USB connected; none of this was confirmed on the GP-50;
   - the name of the MIDI port in update mode;
   - whether the Suite reflashes the original `.bin`;
   - J7/SWD.
   - Risks: R2 (DSP updater locks up; `../OpenGP5/docs/platform/dsp-updater-fault.md`) and not knowing what the loader erases around each section.
5. With explicit authorization, stating what is overwritten:
   - `0x63` = DSP flash from `0x4000`, 50,016 bytes;
   - `0x62` = controller flash from `0x10000`, 1,431,288 bytes;
   - command: `python3 -I gp50tool.py flash "GP-50 V1.1.0 VFX.bin"`, with `--allow-loader-jump` only if the owner authorizes `11 6F`.
   - Expected duration: ≈ 78 thousand packets with ACK, probably tens of minutes (not measured on the GP-50).
   - Do not disconnect.
6. Afterwards:
   - `gp50tool.py status` and `gp50tool.py vfx-info`;
   - does the pedal play? (the owner checks);
   - install a test VFX with the spec tool (`tools/upload.py` from the spec repository; the write time may exceed the tool's 5 s wait, a risk noted in map 4.9);
   - record everything in the map and in `vfx-gp50.md`, separating what was verified on the pedal.
7. If it goes wrong: keep the log, do not repeat blindly, and go back to the original:
   - `gp50tool.py flash "Valeton GP-50 V1.1.0.bin" --sections all`, or only `dsp,app`;
   - and then the recovery path established in step 4.
