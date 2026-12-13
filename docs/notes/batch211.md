# Batch 211 (real build): tu_001C3350 joins tu_001BF8E0; tu_0016B6D0 and tu_0016B970 promoted

## Summary

(in progress)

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
