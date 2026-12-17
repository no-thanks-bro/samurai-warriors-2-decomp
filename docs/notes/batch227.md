# Batch 227 (real build): promote tu_002691D0 (batch 226) and the six board-game rows (batch 228)

## Summary

(in progress - updated as the batch goes)

- **Part 1: tu_002691D0** = the file map's rows tu_002691D0 (0x2691D0-0x26A1B0, 2 functions)
  and tu_0026A1B0 (0x26A1B0-0x277F50, 23 functions) joined (main-session decision under
  item 227), then batch 226's staging file promoted: 12 of 25 functions C, 4 parked, 9 asm.
  Progress 62.306% -> 62.608% (3724 -> 3736 functions).

## Part 1: tu_002691D0

### The join alone

- `config/units.csv`: `tu_002691D0,c,0x2691D0-0x277F50,,,` after tu_00268030.
- `config/file_map.csv`: the two `.text` rows joined into one row tu_002691D0
  0x2691D0-0x277F50 (25 funcs; evidence text in the house style "joined by hand in batch
  227 ..."); the `.rodata` row 0x38BC80-0x38BCF8 renamed tu_002691D0.
- `config/functions.csv`: tu_name of the 23 functions 0x26A1B0-0x277F50 set to tu_002691D0.
- configure + ninja with configure's skeleton (25 INCLUDE_ASM lines): **sha1 OK, progress
  unchanged** (62.306%, 3724 functions).

### The promotion

- A one-off script (`scratch_b227/mk_stg.py`, not kept) wrote a temporary
  `staging/tu_002691D0.c`: batch 226's file with a new head comment (the join), the two
  placeholders `/* func_002691D0: asm */` / `/* func_002696A0: asm */` in front of
  func_0026A1B0, and the parked paths renamed. `tools/promote.py tu_002691D0`: 25 functions,
  12 C, 13 INCLUDE_ASM, 4 parked; the temporary file deleted again.
- `staging/nonmatching/tu_0026A1B0/*.c` -> `nonmatching/tu_002691D0/` (headers: unit name and
  "against src/tu_002691D0.c"). `staging/tu_0026A1B0.c` and its parked directory deleted.
- `mwcc_try.py src/tu_002691D0.c --data`: **12 / 12 MATCH**, no data items (no `.rodata`
  from C: the row's four jump tables belong to the asm giants func_00270C00 / func_00273AA0).
- ninja: **sha1 OK**, 62.608% (3736 functions).
- `tools/check_parked.sh nonmatching/tu_002691D0`: 99.0% / 98.4% / 64.8% / 48.5%, as in the
  headers.
- `tools/static_scan.py tu_002691D0`: 0 candidates (the four static ones are static already;
  the eight global ones have callers in other units).

### Prototypes in other units (main-session decision)

- `src/tu_001A1EB0.c`: `void func_00270420(void);` -> `void func_00270420(int k);`. Its only
  caller there is the parked func_001A36D0 (asm): the original never writes a0 before the
  `jal`, so it passes its own parameter p, which a0 still holds. The parked file now calls
  `func_00270420(p)` - **its score rose 60.0% -> 80.0%** (header updated). Lead for a later
  batch: re-read its diff (the header's residue was the `&GS->pl[p].f04` pointer).
- `src/tu_001FEBA0.c`: `func_0026B6D0(int a)` -> `(int k)` (the name only).
- `tools/harness_all.py` on both units: clean; `tools/check_parked.sh` on their parked files:
  every score as in its header (17 files), except func_001A36D0's rise.

### Guide

- §6: batch 226's idioms 4-7 (one line each) and this batch's "a caller that passes an
  argument already in a0".
