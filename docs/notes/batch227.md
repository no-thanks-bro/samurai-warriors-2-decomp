# Batch 227 (real build): promote tu_002691D0 (batch 226) and the six board-game rows (batch 228)

## Summary

48 functions C (12 in tu_002691D0, 36 in the six board-game units; 0x39E0 bytes in all), 9
parked files came with them (4 + 5), 3 parked by this batch's own work (func_00276CA0 rewritten
64.8% -> 87.1%, func_00277330 85.0%, sc_ctrl func_00188A20 87.0%). Progress 62.306% -> 62.975%
(3724 -> 3772 functions, 127 -> 134 C units), sha1 OK at each commit.

- **Part 1: tu_002691D0** = the file map's rows tu_002691D0 (0x2691D0-0x26A1B0, 2 functions)
  and tu_0026A1B0 (0x26A1B0-0x277F50, 23 functions) joined (main-session decision under
  item 227), then batch 226's staging file promoted: 12 of 25 functions C, 4 parked, 9 asm.
  Progress 62.306% -> 62.608% (3724 -> 3736 functions).
- **Part 2: the six board-game rule units** of batch 228 promoted (36 C, 5 parked); 23
  prototypes into sugoroku.h. Progress 62.975% (3772 functions, 134 C units).
- **Part 3: tu_002691D0's pairs** (item step 2, cap 6 runs each): func_00276CA0 64.8% ->
  87.1% (parked file rewritten), its twin func_00277330 written from it, 85.0% (parked). The
  other pairs not reached. **Step 3** (item 225's leftovers): sc_ctrl func_00188A20 87.0%
  (parked, 6 runs).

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

## Part 2: the six board-game rule units (batch 228)

As the main session decided under item 227: six units, the file map's rows as they stand, no
join build, all six in one build.

- `config/units.csv`, after tu_0027C110 (before PartsSugo6):
  ```
  tu_002889A0,c,0x2889A0-0x288B80,,,
  tu_00288B80,c,0x288B80-0x288D20,,,
  tu_00288D20,c,0x288D20-0x2890D0,,,
  tu_002890D0,c,0x2890D0-0x289490,,,
  tu_00289490,c,0x289490-0x289F90,,,
  tu_00289F90,c,0x289F90-0x28AFD0,0x38C9A0-0x38C9F0,,
  ```
  `tools/rodata_range.py --staging staging/tu_00289F90.c` = 0x38C9A0-0x38C9F0 (the two jump
  tables, `ok`; D_0038C9F0 "used by other units too - keep it an extern").
- `config/file_map.csv`: the `.rodata` row of tu_00289F90 ends at 0x38C9F0 (was 0x38C9FE); the
  next row (PartsSugo6.c) starts at 0x38C9F0, so D_0038C9F0 is in it (the main session's
  decision; its likely owner is still tu_0028AFD0, batch 228's notes).
- configure, `tools/promote.py` for each of the six (3 + 2 + 1 + 4 + 13 + 13 = 36 C, 5 parked),
  the parked files moved `staging/nonmatching/<Unit>/` -> `nonmatching/<Unit>/` (headers: "against
  src/<Unit>.c"), the six staging files and their parked directories deleted.
- `mwcc_try.py --data` on each: 3/3, 2/2, 1/1, 4/4, 13/13, 13/13 MATCH; tu_00289F90's two jump
  tables `data OK`. ninja: **sha1 OK at the first build**, 62.975% (3772 functions).
- `tools/check_parked.sh`: the five parked files as in their headers (99.0 / 99.0 / 93.6 / 94.0 /
  93.8%).

### Linkage

`tools/static_scan.py` on the six: candidates func_002889A0, func_00288A70 (tu_002889A0) and
func_00288D20 (tu_00288D20). The first two are static now (unit still 3/3). **func_00288D20
stays global**: static, its parked caller func_00288F40 (asm) fell 99.0% -> 60.6% (the static
callee changes the caller's code around the call); back to global, 99.0% again. That is a hint
the original has it global (or defined below its caller). func_00289E20 (tu_00289490) was
static in the staging file already.

### Prototypes

- func_002890D0 returns `int` (the definition): tu_00329680.c and tu_0033BE60.c had `void`;
  changed, both units clean and their five parked files unchanged.
- **sugoroku.h** got the 23 prototypes of these units' functions that another C unit declared
  (all users agreed with the definitions; listed in the header and in the guide's headers
  table). Local copies dropped in tu_0027C110.c (7), tu_00329680.c (11), tu_0033BE60.c (13),
  StateBattle.c (func_0028A490; it includes sugoroku.h now) and in the six units themselves.
  tu_00327170.c keeps its `void func_00289490(int j, int k);`: it declares `D_005BE140` as its
  own struct `T327Game` and cannot include the header. Not moved (no second C user):
  func_002892D0, func_00289630, func_002898A0, func_0028A5F0, func_0028A7F0, func_0028AAB0,
  func_0028AC00, func_0028AF20, func_00288DB0 / func_00288F40 / func_0028A820 / func_0028A960
  (parked). `tools/harness_all.py`: 134 units, bad 0; `tools/check_parked.sh`: all 208 files
  as before (diffed the whole output).

### Guide

- §6: batch 228's idioms 1-6 (one block), the headers table's sugoroku.h row.

## Part 3: tu_002691D0's pairs and one leftover of item 225

### func_00276CA0 (0x690, the KO-count zoom-in, one player): 64.8% -> 87.1%, 6 runs

The parked file is rewritten; its header lists what was tried. What moved the score:

1. `#pragma opt_rotateloops off` (push / pop around the function) is needed for the register
   colouring (k in s2, the HUD block h in s1, as in the original); without it the loop is
   rotated as in the original but every register differs (64.8%).
2. The clear of the two buffers' strips is written out by hand: `i = 0; do { s =
   &h->buf[i]->part[k].f14F0[0]; s->v[0].xyz = 0; ... } while (++i < 2);` (a two-level `for`
   is unrolled differently).
3. In each branch of the time lerp, the scales (sx, sy) are written before the alpha a (the
   constants are loaded in source order).

Left: the main loop under the pragma is a `b` to the test (the original: a guard and the
rotated body) - the pragma that fixes the colouring breaks the loop shape. A form that has
both is the open question (the header lists untried ideas: a hand-rotated `if (n > 0) { j = 0;
do { ... } while (++j < n); }`, the pragma only around the clear, a block-local pointer).

### func_00277330 (0x6D0, its two-player twin): 85.0%, 1 run

Written from func_00276CA0's 87.1% form: half the scales (6.4 -> 1.6, 1.6 -> 2.0, 2.0 ->
5.0 / 0.0; the folded differences in the literal pool are `(b - a)` as written), and the digits
moved down by `fo` (0 / 0xC0 for player 1 when D_004E2F70 bit 2 is set, the unit's own idiom)
after func_00276980: `pos.y += fo;` before the x line. The offset forms (ternary, if / else into
an int, fo set before or at the test) all give the same code. Its remaining diff is
func_00276CA0's open loop shape plus two registers in the head. **Solve func_00276CA0 first and
copy the loop.** The other pairs (0x26EBA0 / 0x26F750, ...) were not reached.

### sc_ctrl func_00188A20 (0x440, item 225's list): 87.0%, 6 runs

The cell-match twin of the parked func_00188660 (93.7%), written from it. Its residual: the
loop counter n and the halfword t.w (the cell compared everywhere, CSE'd from a stack
UnitCell) swap s0 / s2; plus func_00188660's two second-loop residuals (the materialised
`sltu` of the grab-partner test, the index w in a0). What helped and what did not is in the
parked header. If someone solves func_00188660's second loop, try it here too.

## What is left

- tu_002691D0: 9 asm (func_002691D0, func_002696A0, the giants func_00270C00 / func_00273AA0,
  the pairs 0x26EBA0 / 0x26F750 and others in batch 226's notes) + 6 parked.
- Item 225's leftovers (docs/notes/batch225.md "Skipped / not reached"): sc_ctrl 0x188EC0,
  0x182BE0, 0x183F40, 0x1851C0, 0x18B1B0; PartsSugo6's 15; effect 0x1D0F10; MotionManager;
  ModelSugo6 0x2E6990; MiniMap 0x21ABF0.

## For the next review

- Boundary work of item 227 done: tu_002691D0 joined; tu_00289F90's `.rodata` row ends at
  0x38C9F0 and D_0038C9F0 sits in PartsSugo6's row (likely owner tu_0028AFD0, still open).
- func_00288D20 (tu_00288D20) stays global: static drops its parked caller 99.0% -> 60.6%.
- func_001A36D0 (tu_001A1EB0, parked) rose 60.0% -> 80.0% with func_00270420's `(int k)`: a
  cheap lead.
- func_00276CA0 / func_00277330: the rotateloops pragma fixes the colouring but opens the
  loop - a general question worth a guide line once someone finds the form that gives both.
