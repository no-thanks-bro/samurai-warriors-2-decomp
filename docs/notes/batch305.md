# Batch 305 (real build): study 318's fix files, then tu_002691D0

## Part A

### Summary

The seven fix files of study 318 (Parts A-E) are in, one commit per group, all MATCH at the first try: +7 functions,
19,920 bytes. tu_002EC250, MotionManager and tu_0019E2E0 have no asm function left.

| group | address | unit | size | linkage | outside the function |
| --- | --- | --- | --- | --- | --- |
| 1 | 0x2A1970 | SceneTitle | 0x1E30 | static | new `.sdata` range 0x39C190-0x39C198 |
| 2 | 0x1FF360 | tu_001FEBA0 | 0x2110 | static | `#include "vu0.h"`, moved to the head of the file |
| 3 | 0x2EC600 | tu_002EC250 | 0x3A0 | global (ModelSugo6.c) | new `.rodata` range 0x38F4F0-0x38F510 |
| 3 | 0x147B90 | tu_00147B30 | 0x1A0 | global (three units) | `.rodata` range now 0x376D50-0x376DB0 |
| 3 | 0x14DBB0 | tu_00147B30 | 0x1C0 | global (tu_001652F0.c) | the same range |
| 4 | 0x177CB0 | MotionManager | 0x590 | global (StateBattle.c) | - |
| 4 | 0x1A0380 | tu_0019E2E0 | 0x200 | static | `D_0037A34F` now declared once, in `include/types.h` |

- No compile runs were needed: `tools/check_fixes.py --apply` gave MATCH for each. The data ranges that study 318 had not
  built are right: sha1 OK with all three.
- Made static, now that their asm caller is C (still MATCH): func_00172DD0 and func_00173380 (MotionManager), and
  func_001A0380 itself (only callers in its unit; the study had kept it global).
- Comments repaired: the heads of SceneTitle, tu_002EC250 and tu_0019E2E0, the "(asm)" mark in `include/MotionManager.h`, a
  remark in the parked func_0017CFA0. The parked func_0014DDB0's header has the new `.rodata` range and study 318's lead.
- Sixteen idioms of study 318 Parts A-E at the end of `docs/guide/idioms.md`, one index line each (`tools/guide_index.py
  --check`: OK).
- Checks after the edits: `tools/harness_all.py`: 238 units, 0 bad; `tools/check_parked.sh`: 179 parked files, 0 broken
  (its two MATCH lines are the known Stage files, header 100%).

### Timing

First edit to the commit script's `RESULT:` line: group 1 121 s, group 2 99 s, group 3 182 s; `tools/verify.sh` itself 92-99 s
(groups 1 and 3).

### For the next review

- **Lead: func_0014DDB0** (tu_00147B30, 0x5E0, parked at 78.3%): the twin func_0014DBB0 is in, so its form can be copied (the
  enum second name, `!(hi < idx)`, the key order). Its two tables follow the unit's range directly: widen it to 0x376DF0.
- `tools/static_scan.py` lists four more candidates in tu_00147B30 (0x147FB0, 0x148000, 0x148080, 0x148830), not tried.
- Study 318 Part D's lead stands: parked loops with "constants not hoisted" and a 16-byte struct assignment in the body, try
  `vu0CopyVector` first.

## Part B

### Summary

func_00276CA0 and func_00277330 (tu_002691D0; the KO count's digits while they are shown, one player / two players), parked at 87.1% and
85.0% since batches 226 / 227, both **MATCH**: +2 functions, 3,424 bytes. Both stay global (tu_001FEBA0 calls them).
tu_002691D0: 22 of 25 functions C now; left are the giants func_00270C00 / func_00273AA0 and the parked func_00277A00 (48.8%).

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x276CA0 | 0x690 | 2 (24 versions) | no `#pragma opt_rotateloops off`, and the main loop's test as `n > j` |
| 0x277330 | 0x6D0 | 1 (8 versions) | the same |

Scores of func_00276CA0 by loop test and pragma, with the clear at 105 written out by hand:

| | `j < n` | `n > j` |
| --- | --- | --- |
| no pragma | 58.6% | **MATCH** |
| `opt_rotateloops off` | 87.1% | 86.9% |

- The item's lead (the value set in the for-init after the counter) makes no difference here: with `n > j` both places of `pos.x += ...`
  match. The plain statement before the loop was kept. `tools/order_sweep.py` was not needed.
- The clear at 105 is a plain `for (j = 0; j < 5; j++)` with the strip's pointer set in the body: MWCC unrolls it. It matches written out
  by hand too; the loop was kept. A third loop over the four corners does not match (88.1%).

### New idiom (in the guide)

One: a loop that only `opt_rotateloops off` brings near, with `slt at, i, n; bnez at` at its end: drop the pragma, write `n > j`. The older
index line on `slt at` (func_0026B840) described a small register miss; here the same test decides the colouring of the whole function.

### Checks

`tools/mwcc_try.py src/tu_002691D0.c --data`: 22/22; `tools/guide_index.py --check`: OK. No header changed.

### For the next review

- **Lead: func_002AC6E0** (SceneCharaSel, 0xE40, parked at 68.5%): a scan of the parked files (the original ends a loop with
  `slt at` + a backward `bnez at`, the parked C tests `i < n`) names only this one; its two `for (i = 0; i < w->n; i++)` loops should be
  `w->n > i`. Not tried here. (func_00329370 and func_0022BEA0 have such loops too, but no such `i < n` test in their C.)
- No other parked file uses `opt_rotateloops off` now. Parked files held near by another pragma may hide a right form in the same way: a new
  form is worth one run with and one without the pragma.
- For Parts C / D: look at each loop end of the giants for `slt at` first and write those tests as `n > i` in the first draft.
