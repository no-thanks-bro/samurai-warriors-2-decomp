# Batch 211 (real build): tu_001C3350 joins tu_001BF8E0; tu_0016B6D0 and tu_0016B970 promoted

## Summary

Queue item 211, all three parts done; 5 commits; progress 57.239% -> 57.666% (3511 -> 3521
functions, 120 -> 122 C units), sha1 OK at every step.

- **tu_001BF8E0 + tu_001C3350**: the row tu_001C3350 joined tu_001BF8E0 (one C unit
  0x1BF8E0-0x1C40D0; the merge alone first, sha1 OK, same progress), then batch 210's four
  functions on the unit's own types: **+4 C (0xD80 bytes)**, the unit 21 of 24 C (three parked,
  scores unchanged by the merge). No new static function.
- **tu_0016B6D0** (2 of 2 C, 0x2A0 bytes, func_0016B6D0 static) and **tu_0016B970** (3 of 3 C,
  0x210 bytes, `.bss` extern) promoted as units of their own; types.h Mov `f68` named.
- **tu_00329680 func_0032B650 MATCH** (0x12C0, parked 99.9% since batch 209; 3 runs): the
  player's payment as `-price * 2 - -money`. Static now; the unit is 32 of 33.
- **func_001AFF60's shared prototype NOT changed** (blocked by batch 214's parked staging file;
  details in (b)); tu_00250FD0.c's local copy took the definition's order (still 25 / 25).
- **func_003283A0 did not fall**: it is 93.3% against the unit before and after batch 207; only
  its header's first line said 94.4% (an earlier draft with another D_005BE140 type). Header
  corrected, `tools/check_parked.sh` now shows header = score.

Functions added: 10 (0x2590 bytes: 0xD80 + 0x2A0 + 0x210 + 0x12C0). Parked: none new.

| function | unit | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_001C3350 | tu_001BF8E0 | 0x680 | 1 | batch 210's C on the unit's types (casts at the seams) |
| func_001C39D0 | tu_001BF8E0 | 0x3B0 | 1 | same; `(UBaseRec *)e->f68`, `(Unit88 *)e->f10` |
| func_001C3D80 | tu_001BF8E0 | 0x30 | 1 | as written |
| func_001C3DB0 | tu_001BF8E0 | 0x320 | 1 | as written, with its `opt_rebuildconditionals off` |
| func_0016B6D0 | tu_0016B6D0 | 0x160 | 1 | promote.py; static |
| func_0016B830 | tu_0016B6D0 | 0x140 | 1 | promote.py; `o->m.f68` for the macro |
| func_0016B970 / 0x16B9E0 / 0x16BB50 | tu_0016B970 | 0x70 / 0x170 / 0x30 | 1 | promote.py |
| func_0032B650 | tu_00329680 | 0x12C0 | 3 | `-price * 2 - -money` (see (a)) |

## Part 1: tu_001C3350 joins tu_001BF8E0

### Step 1: the merge alone

- `config/units.csv`: `tu_001BF8E0,c,0x1BF8E0-0x1C40D0,0x377DD0-0x377DF0,,` (was ...-0x1C3350).
- `config/file_map.csv`: the `.text` rows tu_001BF8E0 (0x1BF8E0-0x1C3350) and tu_001C3350
  (0x1C3350-0x1C40D0) joined into one row tu_001BF8E0 0x1BF8E0-0x1C40D0 (24 funcs); the `.bss`
  rows 0x4E5BE0-0x4FC4B4 (tu_001BF8E0) and 0x4FC4B4-0x4FC500 (tu_001C3350) joined as one row
  tu_001BF8E0 0x4E5BE0-0x4FC500 (the block D_004E5BE0 and its tail D_004FC4AC .. D_004FC4F0).
- `config/functions.csv`: tu_name of 0x1C3350 / 0x1C39D0 / 0x1C3D80 / 0x1C3DB0 set to
  tu_001BF8E0.
- `src/tu_001BF8E0.c`: four `INCLUDE_ASM("asm/nonmatchings/tu_001BF8E0", ...)` lines after
  func_001C32E0.
- configure + ninja: sha1 OK at the first build, progress unchanged (57.239%, 3511 functions).
  Commit c4a313e.

### Step 2: the four functions of staging/tu_001C3350.c behind the unit's code

- The four functions (func_001C3350 0x680, func_001C39D0 0x3B0, func_001C3D80 0x30,
  func_001C3DB0 0x320) pasted over their `INCLUDE_ASM` lines after func_001C32E0, on the unit's
  own types: T1C3E / T1C3U / T1C3Rec / T1C3XZ / T1C3Bool -> T1BFE / T1BFU / T1BFRec / T1BFXZ /
  T1BFBool, the macros T1C3_E / T1C3_U / T1C3_POS -> T1BF_E / T1BF_U / T1BF_POS, the helpers
  t1c3_fmin / t1c3_fmax -> t1bf_fmin / t1bf_fmax, the inline t1c3_find renamed t1bf_find.
- **T1BFSide** gained the member `T1BFE *flag[2]` at 0x168CC (= D_004FC4AC; its pad now ends
  there), replacing the staging file's T1C3Side.
- Three type seams needed a cast, all compile to the same code: `(UBaseRec *)e->f68 -
  D_004C7850[0]` (T1BFE.f68 is T1BFRec *), `(Unit88 *)e->f10 - D_004E5BE0.unit` (T1BFE.f10 is
  T1BFU *) in func_001C39D0, and `func_001F9FC0((T1BFU *)v)` in func_001C3350's last loop
  (the unit declares func_001F9FC0 with T1BFU *; v stays the Unit88 * walking
  D_004E5BE0.unit).
- New in the unit: `#include "vu0.h"` (wrap_h), the externs D_004FC484 / 488 / 48C,
  D_004FC4B4, D_004FC4EC, D_004FC4F0 and 17 prototypes of other units' functions
  (func_0020FB70 as `(T1BFE *, T1BFXZ *)`, func_0031F930 `(T1BFE *, QVec *, f32)`).
- func_001C3DB0 keeps its `#pragma push / opt_rebuildconditionals off / pop` (the last
  function of the file, so nothing after it is affected).
- `mwcc_try.py src/tu_001BF8E0.c --data`: **21 / 21 MATCH** (24 functions, three parked),
  data OK (the .rodata jump table of func_001C0930 only); ninja sha1 OK.
- Linkage: `tools/static_scan.py tu_001BF8E0` - 0 candidates (func_001C3350 / 0x1C3D80 /
  0x1C3DB0 are called from sc_ctrl.c, func_001C39D0 is a word of the save-function table
  D_0039A270).
- `tools/check_parked.sh nonmatching/tu_001BF8E0/`: no change (func_001BFC90 95.4%,
  func_001C0380 93.1%, func_001C2770 99.1%) - the merge matched no parked function.
- `staging/tu_001C3350.c` deleted; src/tu_00245B90.c's comment on D_004FC4E8 names the new
  owner.
- Commit f0d9f3c: progress 57.395% (3515 functions, 120 C units).

## Part 2: tu_0016B6D0 and tu_0016B970 promoted

- `config/units.csv`: `tu_0016B6D0,c,0x16B6D0-0x16B970,,,` and `tu_0016B970,c,0x16B970-0x16BB80,,,`
  right after tu_0016B1C0's row (the file map's rows as they were; no data columns - neither
  unit emits data, tu_0016B970's `.bss` D_0047C0E0 stays extern).
- configure's skeletons, then `tools/promote.py tu_0016B6D0` / `tu_0016B970` (2 C + 3 C, nothing
  parked, the function order equal to the skeleton's). `mwcc_try.py --data`: 2 / 2 and 3 / 3
  MATCH, no data lines. ninja sha1 OK at the first build.
- **types.h Mov: `u8 pad68[4]` -> `f32 f68`** (0x248; nobody used pad68): tu_0016B6D0's macro
  T16B_M68 dropped, func_0016B830 passes `o->m.f68`. Full rebuild sha1 OK,
  `tools/harness_all.py` 122 units, 0 bad; `tools/check_parked.sh` 196 files, 196 OK, every
  score equal to its header except the known func_003283A0 (93.3%, header 94.4% - part 3).
- Linkage: `tools/static_scan.py -v` - tu_0016B970: all three EXT (tu_00151020 / tu_0024DFE0);
  tu_0016B6D0: func_0016B830 EXT (tu_001652F0), **func_0016B6D0 static** (its only caller is
  func_0016B830, no table word) - the unit still 2 / 2 MATCH with it (batch 210's worry that
  MWCC would inline it did not come true: the body is 86 instructions).
- The units' types stay unit-private: tu_0016B6D0.c's T16BE80 / T16BSub / T16BObj / T16BE are
  copies of tu_0016B1C0.c's (same names, same layout), tu_0016B970.c's T16B9Pose is
  tu_00151020.c's Pose40 (a header for the 0x40 pose record would remove the second type;
  not done here, both units still use their own name).
- Staging files `staging/tu_0016B6D0.c` / `staging/tu_0016B970.c` deleted.
- Guide §6: one block for batch 210's idioms and this batch's join (the seam casts), the
  headers table's types.h row names Mov.f68.
- Commit 513dd31: progress 57.450% (3520 functions, 122 C units).

## Part 3: what batch 209 left

### (a) tu_00329680 func_0032B650 - MATCH (3 runs of the cap 5)

The one bad instruction was step 5's first payment: the original `lh v1, price; negu v1;
sll v1, 1; addu v1, v1(-2 price), v0(money)`, ours `addu v1, v0, v1`.

| run | versions | result |
| --- | --- | --- |
| 1 | `money + price * -2`, `price * -2 + money`, `money + (-price << 1)`, `-(price << 1) + money`, `money + -(price * 2)`, `money + -price * 2`, two two-definition locals | all `+ money` forms 1 bad (the same `addu`); `-(price << 1)` 39 bad, `-(price * 2)` 26 bad, the locals 21 bad |
| 2 | `(-price << 1) + money`, u32 / s32 casts, a neg local, `money - price * 2`, `money - (price << 1)`, **`-price * 2 - -money`** | **`-price * 2 - -money`: MATCH**; the subtractions give `subu` (26 bad), the rest 12-21 bad |
| 3 | the whole unit with the version applied (`--data`) | 32 / 32 MATCH, data OK (its jump table 0x398EB0 is inside the unit's `.rodata` column already) |

So: every `x + money` spelling puts the money load in `rs`; subtracting the negated money keeps
the negated product in `rs` (MWCC folds `a - -b` into `addu a, b` without reordering). Applied
with `tools/apply_variant.py`; the parked file's head declarations moved into the unit's lists
(`func_0028A2D0`, `func_00289350`, `u8 func_0033E530` - tu_0033BE60.c defines it as `int`; the
u8 is what this caller matched with, a conflict to settle when a header owns it), the externs
`D_005BE12C[]` / `D_005C1288[]`. ninja sha1 OK. `tools/static_scan.py`: func_0032B650 had no
user outside the unit - **static** now (the unit 32 / 32 and the parked func_00331B60 96.8% with
it). `nonmatching/tu_00329680/func_0032B650.c` deleted.
- Commit 60a5f96: progress 57.666% (3521 functions, 122 C units).

### (b) func_001AFF60's shared prototype - left as it is

`include/cmnparts.h` still declares `int func_001AFF60(u64 *p, int a, int b, f32 *pos, int col,
int alpha, int f, u32 *out, f32 sx, f32 sy)`; tu_001B5390.c (batch 207) needs the scales after
alpha (`..., int alpha, f32 sx, f32 sy, int f, u32 *out)`). Checked on a scratch copy of
`include/` with the new order (`-I scratch_b211/inc`):

- src/: no C unit includes cmnparts.h **and** calls it (cmnparts.c has it as `INCLUDE_ASM`;
  tu_001B5390.c and tu_00250FD0.c carry local copies) - nothing in the build changes.
- `nonmatching/cmnparts/func_001AFF60.c` (the parked definition, 97.5% "floatmid"): with the
  definition's parameters reordered, the same 97.5% - but as it is it would no longer compile
  against the new header (conflicting types), so it must be edited together with the header.
- **`staging/nonmatching/tu_00268030/func_00268A00.c` (batch 214's parked file, written
  during this batch) calls it in the old order through cmnparts.h**: with the new header it is
  a COMPILE ERROR (`&out` into an f32); with its call reordered it gives the same 63.5%. The
  staging unit `staging/tu_00268030.c` itself (4 / 4) compiles either way.

So the change makes one parked file of the other lane break - "worse" by the item's rule, and
outside this batch's paths. **Not done.** It can go in with item 215 (the promotion of
tu_00268030): the header line, the parked definition's two versions and func_00268A00's call
reordered in one step (all three scores unchanged: 97.5% / 63.5%), then tu_001B5390.c's and
tu_00250FD0.c's local copies can be dropped. Done here, inside this batch's paths:
**tu_00250FD0.c's local copy now has the new order** (its call
`func_001AFF60(..., col, al, 20.0f, 20.0f, 0, NULL)`), still 25 / 25 MATCH and its five parked
files unchanged - so both C callers agree with the order the definition will get. The guide
line on float parameters (batch 209) stands.

### (c) tu_00327170 func_003283A0 - no fall, the header was wrong

`tools/check_parked.sh` reads a parked file's "header" score from the first "best N%" of its
comment; func_003283A0's first line said "best 94.4% ... while the staging file declared
D_005BE140 as `u8 []`", the second line "93.3% against the file as committed". Checked:

- the parked file of batch 207's parent commit against the unit of that commit
  (`git show 1ebb53d^:...`, i.e. before the T327Sb change): **93.3%**;
- batch 196's own parked copy against batch 196's staging file (`git show b6e2f09:...`): **93.3%**.

So batch 207 changed nothing; 94.4% was an earlier draft's score that no committed unit gave.
The header's first line now says 93.3% (with the history); `tools/check_parked.sh
nonmatching/tu_00327170/` prints `93.3% ... header 93.3%`. No new attempt (as the item says).

## What remains

- tu_001BF8E0: func_001BFC90 (95.4%), func_001C0380 (93.1%), func_001C2770 (99.1%) parked -
  the merge did not move them.
- tu_0016B6D0 / tu_0016B970: complete.
- tu_00329680: func_00331B60 (96.8%) parked.
- tu_00327170: func_00327EA0 (98.4%), func_003283A0 (93.3%), func_00329370 (96.9%) parked.

## New idioms

- *An `addu` whose negated operand must stay in `rs`* (func_0032B650): `-price * 2 - -money`
  gives `negu; sll; addu v1(-2 price), v0(money)`; every `... + money` / `money + ...` spelling
  (also `* -2`, `(-p << 1)`, casts, two-definition locals) puts the money load in `rs`, and
  `money - price * 2` becomes a `subu`. MWCC folds `a - -b` into `addu a, b` keeping a first.
  (In the guide §6 block of batch 211.)
- *Type seams at a join*: the cast at a pointer subtraction or an argument between two views of
  one object costs nothing (see Part 1).

## For the next review

- **func_001AFF60's prototype**: do it in item 215 together with tu_00268030's promotion (see
  (b)); it was blocked here only by the running harness lane.
- The header score of a parked file is its first "best N%": two scores in one header
  (func_003283A0) made a false "fall" that cost a queue line. Write the score against the unit
  first; earlier or other-context scores after it without "best".
- `u8 func_0033E530(int j)` in tu_00329680.c vs `int func_0033E530(int j)` (its definition in
  tu_0033BE60.c): func_0032B650 matched with the u8; whether the int matches too was not tried.
- tu_0016B6D0 vs tu_0016B1C0: kept apart as decided; the type copies (T16BE80 / T16BSub /
  T16BObj / T16BE) stay in both files. T16B9Pose = tu_00151020.c's Pose40 (a header would
  remove one).
