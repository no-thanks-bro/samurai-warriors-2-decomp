# Batch 267 (real-build lane): promote the two files of batch 276

## Summary

One group (two files, one configure, one commit), with study 290 Part A's two fix files and the
`int func_00115160` change in the same commit:

- **tu_0017DAE0** (0x17DAE0-0x180FF0, its own row): 11 of 12 C (all MATCH, `--data` clean),
  the giant func_0017DAE0 (0x1BE0) `INCLUDE_ASM`. Six static as the staging file had them
  (func_0017F6C0, 0x17F890, 0x17F9D0, 0x17FFF0, 0x180110, 0x180290); `tools/static_scan.py`:
  0 candidates. Data columns empty; the new labels D_004E5C60 / D_004E5CE8 / D_004843E0 /
  D_00484A10 / D_004FC4F0 already exist as `.bss` symbols (no `config/symbol_addrs.txt` line).
- **tu_0017B170** (0x17B170-0x17BFE0; the file-map row tu_0017B170_gs_dma renamed in `.text`
  and `.sbss`, 6 tu_names set): 5 of 6 C (all MATCH), func_0017B170 (74.4%) `INCLUDE_ASM`, its
  parked file moved to `nonmatching/tu_0017B170/` (header now against `src/`). All global as
  decided (`static_scan.py` listed func_0017BA50 / func_0017BB20 - kept global, the decision
  says all global; static changes nothing in the code).
- **func_00115160 is `int`** at its definition (`src/tu_00114ED0.c`, 77/77 still MATCH) and in
  `include/tu_00114ED0.h`; `src/tu_0017B170.c` now includes `tu_00114ED0.h` instead of its four
  local prototypes (func_00115160, 0x1151E0, 0x1171B0, 0x117340). Step 2's test:
  `tools/harness_all.py` "units 232, bad 0" before (230) and after; `tools/check_parked.sh`
  the same lines except the three parked files that came / went (below).
- **Study 290 Part A's fix files** put in with `tools/apply_variant.py ... fix`:
  func_00343800 (RelayCamera, 13/13 now - the unit is complete, head comment updated) and
  func_001A1CA0 (tu_001A1CA0, 2/2). `--data` clean on both; parked files
  `nonmatching/RelayCamera/func_00343800.c`, `nonmatching/tu_001A1CA0/func_001A1CA0.c` and both
  fix files deleted.
- Guide: batch 276's nine idioms and study 290 Part A's four forms at the end of
  `docs/guide/idioms.md` (7075-7117), index lines in `[flow]`, `[regs]`, `[order]`, `[code]`
  (`tools/guide_index.py --check`: INDEX OK 425 references); `docs/guide/headers.md` row of
  `include/tu_00114ED0.h` updated.

Functions added to the build: 11 + 5 (the two units) + 2 (the fix files) = 18 C functions.
Parked: none new in the promotion (func_0017B170 74.4% and func_0017DAE0 not attempted were
already so). Step 3 (a second commit): func_002691D0 (tu_002691D0, the largest pool) parked at
94.8% - the k * 0x2C prologue residue of two parked siblings; one new idiom in the guide
(7118-7122, hoisted loop invariants in first-use order).

## Per function

| address | size | runs | what |
| --- | --- | --- | --- |
| tu_0017DAE0, 11 functions | - | 0 | promoted from staging, MATCH as batch 276 left them |
| tu_0017B170, 5 functions | - | 0 | promoted from staging, MATCH |
| 0x343800 | 0x1A0 | 1 | study 290's fix (scissor word in two s64 locals) |
| 0x1A1CA0 | 0x160 | 1 | study 290's fix (index load into the reused parameter k) |
| 0x115160 | 0x10 | 1 | `u8` -> `int` at the definition, still MATCH |

## Parked

- func_0017B170 (tu_0017B170): best 74.4%, scheduling / registers (batch 276's lead in the
  header). Unchanged.
- func_0017DAE0 (tu_0017DAE0, 0x1BE0): not attempted (the giant).

## Step 3 (as budget allows): the largest pool, tu_002691D0

`tools/untried.py`: the largest pool is tu_002691D0 (7 untried, 44,432 bytes, all large); its
smallest untried function func_002691D0 (0x4D0, no VU0 / FPU, no twin over 0.40) was taken.
Second commit of the batch.

| address | size | runs | result |
| --- | --- | --- | --- |
| 0x2691D0 | 0x4D0 | 10 + pragma sweep | PARKED 94.8%, `nonmatching/tu_002691D0/func_002691D0.c` |

- What made 63.9% -> 94.8% (in the parked file's header): the two-player GS y words as s64
  locals set right before use with `T26A_SY(ofs + 0x10)` written in place (a `sy` variable set
  before the loops reorders the hoisted invariants and drops two padding nops), the x word in
  an int local (the `or` then takes x as rs - study 288's GS-word form), the head sprites as
  `T26AQuad f000[8]` / `f280[4]` (one folded constant 0xA590), q declared between i and j.
- The residue is the prologue only: the k * 0x2C chain of the record pointer and its schedule
  (regwhatif: "the interference graph differs"). **The same residue as the parked
  func_0026A520 (99.0%) and func_00270910** - all three set `off = 0 / 0xC0` by a nested
  test of `D_004E2F70 & 2` and k right after the record pointer; the matched one-player twins
  have no such test. Three siblings failing the same way: the rest of the pool (func_002696A0,
  0x26B840, 0x26D1D0, 0x26F750, the giants 0x270C00 / 0x273AA0) was not started.
- `src/tu_002691D0.c`: T26APart's `u8 pad000[0x3C0]` is now `T26AQuad f000[8]; T26AQuad
  f280[4];` (no other user; 12/12 still MATCH, `tools/check_parked.sh` unchanged).

## Header lines

No header lines from study 290 for `nonmatching/` files (its Part A matched all four).

## What remains

- tu_0017DAE0: the giant func_0017DAE0. tu_0017B170: func_0017B170 (74.4%).
- Item 269's staging files are untouched (batches 278 / 280).
- tu_002691D0: 6 untried large functions; three parked siblings share the k * 0x2C residue.

## For the next review

- Nothing blocking. The two staging files were plain (no `config/symbol_addrs.txt` line was
  needed: splat already names the new `.bss` labels), so they went as one group.
- `tools/promote_group.py` refuses a bare unit name when the file-map row has a suffix
  (tu_0017B170_gs_dma): give the full row (`tu_0017B170,c,0x17B170-0x17BFE0,,,`) - it then
  renames the row itself. A note in its usage text would save a call.
- **A study for the tu_002691D0 family**: func_0026A520 (99.0%), func_00270910 and now
  func_002691D0 (94.8%) all miss only on the k * 0x2C temps of the record pointer next to the
  nested `off = 0 / 0xC0` test (see "Step 3"). One cause, three functions - worth a study item
  (regwhatif `--keep` capture of the prologue, the test as a switch / an inline / a table).
- `tools/card.py` crashed (FileNotFoundError on `src/tmpXXXX.c`) while the commit script ran:
  it scans `src/` and trips over the check's temporary files. It should skip files that vanish
  (or ignore `src/tmp*.c`).

## Timing

- Group 1 (tu_0017DAE0, tu_0017B170, two fix files, func_00115160): first edit 01:44:19 UTC,
  commit 03a0d6c at about 01:51:30 UTC (about 430 s, the push a few seconds after);
  `tools/verify.sh`: `timing: configure 22 s, ninja 49 s, progress + units 40 s, total 111 s`.
- Step 3 (func_002691D0): about 45 tool calls, 10 compile runs; parked.
