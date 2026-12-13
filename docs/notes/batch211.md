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
