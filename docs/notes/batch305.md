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

## Part C

### Summary

func_00270C00 (tu_002691D0, 0x2EA0, 2984 insns; the one-player screen's third counter panel, each frame) written from the asm: **MATCH** in
seven steps of variants. +1 function, 11,936 bytes. It stays global (tu_001FEBA0 calls it). tu_002691D0: 23 of 25 functions C now; left are
its two-player version func_00273AA0 (Part D) and the parked func_00277A00 (48.8%).

| step | what | score |
| --- | --- | --- |
| 1 | first draft from the asm, in the unit's forms (`t26a_xyz`, `n > i` in all five loops, no pragma) | 86.6% |
| 2 | the sizes as locals everywhere (`w = 41.0f; h = 34.0f;` before the copy of the position), `1.0f <= p`, `i` declared before `a` | 96.4% |
| 3 | the scale declared before the parameter; the strip's pointer after the sizes; the angle in a local; `v.x -= w; v.y -= h;` before the clear | 98.4% |
| 4 | the pointer before the four member stores; the order of the two scales (modes 2 and 4) | 99.5% |
| 5 | orders of the two loop tails (about 100 versions): nothing | 99.5% |
| 6 | `a /= 10` in the loop head behind `i++` | MATCH |
| 7 | the same head in all five loops, helpers removed, in the unit with `--data` | MATCH, 23/23 |

Steps 2-6 were small sweeps, so the harness ran about 25 times.

### What it does

`r->f2A` is the panel's mode, `r->f04` its frames left, `r->f08` the count shown, `r->f0C` the count it runs to (the game state word
`D_004E2DF8`). 0 start (5 frames, panel and digits grow and fade in), 1 counting by one (4 frames; the old digit fades out, the new one
turns a quarter round into its place), 2 at each 50 (30 frames; a copy grows to four times the size and fades out), 3 reached (90 frames,
fades out), 4 the end (45 frames, one flash), 5 off. In mode 0 the loop does not take the digit's size back out of the position, so a count of
more than one digit would be drawn askew; that is the original's code.

### Outside the function

- `config/units.csv`: the unit's `.rodata` range 0x38BC80-0x38BCC0 (its two jump tables from C). **Part D widens it to 0x38BCF8.**
- `t26a_fmin` stands next to `t26a_fmax`; the comments of `f04`, `f08`, `f0C`, `f2A` in `T26ARec` say what they are.
- `D_004E2DF8` and `func_001A79D0` are declared in this unit only (their other users have no C declaration of them).

### New idioms (in the guide)

Four: the division in the loop head; the pointer before the member stores; the angle of `vu0Micro70` in a local; the order of two scales.

### For the next review

- **Part D, func_00273AA0** (0.99 by opcodes): start from a copy of this function with every order as it stands; to change are the
  positions, the sizes and the player's offset (as func_0026D1D0 from func_0026B840). An opcode diff of the two asm files gives them.
- func_00277A00 (parked 48.8%) has digit loops too: `n > j` and the division in the loop head have not been tried there.

## Part D

### Summary

func_00273AA0 (tu_002691D0, 0x2ED4, 2997 insns; the third counter panel of the two-player screen, each frame): **MATCH** from a copy of
func_00270C00. +1 function. It stays global (tu_001FEBA0 calls it). tu_002691D0: 24 of 25 functions C now; left is the parked
func_00277A00 (48.8%).

Two compile runs of drafts (three versions in the first), then the check in the unit. A diff of the two asm files with the stack offsets
shifted by 0x10 named every difference:

| | func_00270C00 | func_00273AA0 |
| --- | --- | --- |
| panel / digit / digit step | 41 x 34 / 28 x 34 / 20 | 20 x 17 / 14 x 17 / 10 |
| half a digit (modes 1, 2) | 14, 17 | 7, 8.5 |
| position | 465, 197 | 432, 143 + `ofs` |
| `ofs` (`f32`, set to 0 in its declaration) | - | 0xC0 for k = 1 when `D_004E2F70[0] & 2` |
| the count run to | `D_004E2DF8[0]` | `*(int *)&D_004DEAB0.pl[k].f08` (the same word for k = 0) |
| end of mode 4 | `r->f0C = total` | not stored |

- The count: `(int)D_004DEAB0.pl[k].f08` gives 99.7% (`lw 0(a0)`, the member's offset in the address); the `int *` view gives the original's
  `lw 0x4348(a0)`. It is the macro `T26A_COUNT`, next to `T26A_KO`.
- `next` keeps func_00270C00's conditional expression; as an `if` over a preset value it loses two instructions (99.4%).

### Outside the function

- `config/units.csv`: the unit's `.rodata` range is now 0x38BC80-0x38BCF8, the whole row of the file map (four jump tables from C; `--data`: four
  OK, layout OK).
- The unit's head comment, and one indentation in func_00270C00.

No new idiom, no header changed.

### For the next review

- func_00277A00 is the unit's last asm function; Part C's lead for it (`n > j`, the division in the loop head) is still untried.
- func_0026A520 is still a static candidate (`tools/static_scan.py`), not tried here.
