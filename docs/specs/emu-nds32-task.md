# Task: NDS32 interpreter for the GP-50 emulator

> **Note on paths:** the sibling folders named in this document (`../frost-work`, `../OpenGP5`, `../GP-150_V1.1.1`, and the `Gindra` install) belonged to the author's workspace when it was written. Nothing in the repository needs them now; see README *Required tools*, *Generated files* and *Credits*.

Context: we want to run the Valeton GP-50 app (Andes NDS32 CPU, V3S, little-endian) in an emulator on the PC, to see the display (160x128, LVGL) and drive the buttons. Read `docs/specs/gp50-gui-emulator.md` (findings) and `docs/specs/gp50-firmware-map.md` section 1 (address map). This task is only the **CPU core**; full boot and peripherals come later.

## Inputs
- App code: `work/gp50-v1.1.0/sec_62.bin`. CPU address = `0x10000` + file offset (linked at `0x10000`). Signature `0xB0BEBDC9` at offset `0xC0`.
- Reference disassembly (Andes objdump, **without** adding `0x10000`): `work/gp50-v1.1.0/sec_62.dis` (455,950 lines).
- Toolchain: `../frost-work/toolchains/andes/v3s/nds32le-elf-mculib-v3s/bin/nds32le-elf-{gcc,as,ld,objdump,run}`. `nds32le-elf-run` is the reference simulator (use it for validation).
- The firmware uses mixed 16- and 32-bit instructions (bit 31 of the first halfword = 0 → 32 bits? confirm in the ISA), `push25`/`pop25`, `jr5`/`ret5`, `lmw`/`smw`, `maddr32`, `abs`, `add_slli`/`or_slli`, `bnec`/`beqc`, gp-relative (`lwi.gp`, `addi.gp`), **double-precision floating point** (`fmfdr`, `fmtdr`, `fcpysd`; registers `fd0…`), possibly `ex9.it` and system instructions (`mfsr`/`mtsr`, `iret`, `syscall`). Build the real list from the `.dis`.

## Deliverable (everything in `emu/`, nothing outside)
1. **C core** (`emu/nds32.c`, `emu/nds32.h`), no dependencies beyond libc, buildable with the host `gcc` as a shared library (`emu/libnds32.so`). Required API points:
   - create/destroy CPU; registers `r0…r31` (`gp`=r29, `fp`=r28, `lp`=r30, `sp`=r31), `pc`, used system registers, FPU.
   - memory: flat RAM/ROM region map and **MMIO callbacks** (`read(addr,size)` / `write(addr,size,val)`) per address range (GPIO is at `0x40010000`, see docs).
   - **code hooks**: register a callback at a function address; when `pc` reaches it, the callback runs (it may read/write registers and memory) and execution continues at `lp` (or wherever the callback says). This is how we will branch `malloc`, FreeRTOS, `0x40786` (LVGL flush), etc.
   - `run(max_instr)`, `step()`, stop by address, instruction count, **optional trace** (pc, opcode, mnemonic) for debugging, a clear stop on an unknown instruction (print pc and bytes, never continue silently).
   - interrupts and exceptions: only what a future tick needs (`raise_irq(n)`, vectors); may remain a documented skeleton.
2. **Python wrapper** `emu/nds32.py` (ctypes) with the same API.
3. **Tests** in `emu/tests/`:
   - **Decoding:** for each instruction in `sec_62.dis`, our decoder must agree with objdump (mnemonic, operands, size). Report coverage and divergences.
   - **Differential execution:** build small programs with the Andes gcc (arithmetic, branches, loops, `lmw/smw`, `push25/pop25`, gp-relative accesses, double FP, division/multiplication, signed and unsigned load/store, unaligned if the hardware allows) and run them in `nds32le-elf-run` and in your core; compare final registers and memory. Automate with a `Makefile` or script (`make test`).
   - **Smoke on the real firmware:** load `sec_62.bin` at `0x10000` and run pure functions without peripherals (e.g. `FUN_000d0c6c`, the memset at `0xd0c6c`, and `FUN_000d0d3c`, the snprintf at `0xd0d3c`) by calling them through the wrapper; check the result.
4. Short `emu/README.md`: how to build, the API, what was validated, what remains unsupported.

## Rules
- Write **only inside `emu/`**. Do not change `docs/`, `tools/`, `patch/`, `work/` or the toolchain. Do not commit or use git (the repo owner commits).
- Treat `sec_62.bin`/`sec_62.dis` as read-only. No network.
- Performance matters (the firmware will run millions of instructions per second at boot): decode with a table/switch, not a linear search; avoid per-instruction allocation.
- Do not invent semantics: where the ISA is ambiguous, check against `nds32le-elf-run` and note the decision in the README.
- At the end, state exactly what passed, what failed and what was not covered, with numbers.
