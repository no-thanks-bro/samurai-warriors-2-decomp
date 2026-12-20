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
Parked: none new (func_0017B170 74.4% and func_0017DAE0 not attempted were already so).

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

## Header lines

No header lines from study 290 for `nonmatching/` files (its Part A matched all four).

## What remains

- tu_0017DAE0: the giant func_0017DAE0. tu_0017B170: func_0017B170 (74.4%).
- Item 269's staging files are untouched (batches 278 / 280).

## For the next review

- Nothing blocking. The two staging files were plain (no `config/symbol_addrs.txt` line was
  needed: splat already names the new `.bss` labels), so they went as one group.
- `tools/promote_group.py` refuses a bare unit name when the file-map row has a suffix
  (tu_0017B170_gs_dma): give the full row (`tu_0017B170,c,0x17B170-0x17BFE0,,,`) - it then
  renames the row itself. A note in its usage text would save a call.

## Timing

- Group 1 (tu_0017DAE0, tu_0017B170, two fix files, func_00115160): first edit 01:44:19 UTC;
  the seconds to `RESULT:` and the `timing:` line of `tools/verify.sh` are below.
