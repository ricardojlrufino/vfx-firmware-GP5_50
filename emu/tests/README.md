Run `make -C emu test`. `run_tests.py` is the entry point. No network or git is
used. Every test artifact is written under `emu/tests/build/`; the parent's API
check also writes its existing `emu/api-report.json`.

`ANDES_PREFIX` overrides the complete tool prefix ending in `nds32le-elf-`; without it the tools are taken from `NDS32_BIN` (a folder) or from PATH.
Reference-only validation: `python3 emu/tests/run_tests.py --reference-only`.
`--skip-decode` skips the large firmware listing comparison. `--timeout N`
limits each compiler/simulator/API subprocess in wall-clock seconds. Children
run in separate process groups; timeout kills the entire group and reaps it.
Andes execution may need the host sandbox escalation. LD_PRELOAD is removed.

The reference oracle is the simulator's full 32-register dump at the intentional
break instruction. A successful exit is not the oracle: the break usually exits
with signal status 5. The PC must equal the ELF's `test_done` symbol. Twelve result
words are loaded from memory into r8..r19 before breaking. These words are compared
to the emulator's memory, and all 32 registers plus PC are compared independently.
Per-fixture `.reference.json`, `.comparison.json`, and `.simulator.txt` preserve
numeric evidence and diagnostics. ELF PT_LOAD data/BSS is loaded into flat RAM.

Fixtures cover integer arithmetic/division, branches/loops, signed/unsigned
loads and stores, unaligned loads as permitted by the reference simulator,
compiled double arithmetic, explicit fmtdr/fmfdr/fcpysd, lmw/smw, gp addressing,
all sixteen compact register encodings, fexti33 immediates 0..7, and push25/pop25
with 24 local bytes plus r6..r8/fp/gp/lp saved in ascending addresses. The C
startup initializes gp to `_SDA_BASE_`. Compiled double arithmetic may use software
helpers; the explicit assembly fixture separately exercises FPU instructions.

Firmware smoke tests load sec_62.bin at 0x10000, execute memset at 0xd0c6c and
snprintf at 0xd0d3c, and check bounded execution, return values, output bytes,
and adjacent canaries. snprintf currently checks a literal format at sizes
16/4/0; variadic formatting, hardware peripherals, IRQ delivery, ex9 tables,
and complete firmware boot remain outside these fixtures.

The decoder test streams all sec_62.dis rows, checks raw bytes against the binary,
and compares mnemonic, normalized operands and size at the listing's unadjusted
PC. Only formatting, register aliases and numeric notation are normalized.
Every mismatch is retained in decode-mismatches.jsonl. inventory.json counts all
mnemonics, including unknown entries. Objdump-decodable bytes are not assumed to
be executable code. Unknowns are retained as ambiguous or printable/padding data
candidates; decoder acceptance of unknown rows is reported separately, rather
than treating potentially embedded data as a required execution instruction.

report.json and stdout contain numeric JSON summaries. errors.json holds text
diagnostics. Nonzero exit means failures or uncovered work (except intentional
reference-only mode). Coverage counts are instruction rows for decoder tests
and test cases for execution/API tests; do not interpret their sum as a common
percentage. The run makes no claim of complete ISA coverage.
