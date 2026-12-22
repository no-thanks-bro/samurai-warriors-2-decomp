# Batch 307 (real build): fresh functions of four units, study 318's last files

## Part A

### Summary

func_001B3A90 (Bullet, 0x1B3A90, 0xFA0, the per-frame step of an effect object) MATCH from the asm: **+1 function, 4,000 bytes**.
Global (MotionManager calls it). func_001B4B70 (parked, 85.7%, not tried here) is the unit's only asm function left.

- Runs with a score: 74.1% (the first draft), 85.8%, 86.4% (38 versions), MATCH (42 versions).
- 74.1 -> 85.8%: u8 values through `(int)`, the constant on the left of the float compares, `r = e->f70` after the early return.
- 85.8% -> MATCH: `w = r->f3D * dt;` in a local, the record pointer through the inline `blt_rec`, `1.0f > t ? t : 1.0f`, the wrapped
  angle in its own local, and in the restart block the two loads before the record pointer.
- The twins gave nothing (0.22 at best); the unit's own functions gave the types, `BLT_WRAP` and the inlines.
- `BulletOwner` got f3B, f3D, f3E, f3F and f43; `Bullet.fA8` is u32 and `fAC` f32 now. `BulletHit` (0x40) is private to the unit: the
  same record as tu_00332E20.c's `T33Hit` (types.h's SecHit without the normal).
- Two cases of the switch share the drift step; it is the macro `BLT_DRIFT`, since an inline would keep the float helpers as calls.
- Four idioms at the end of `docs/guide/idioms.md`.

### For the next review

- `func_001B4B70`'s parked file is a standalone file with its own types; the unit now has a prototype with `BulletOwner *`.

## Part B

### Summary

func_002D5580 (ScenePreBattle, 0x2D5580, 0xBF0, the underline of a panel and the slanted line from its end to a map point)
MATCH from the asm: **+1 function, 3,056 bytes**. Static (its four callers are all in the unit). What is left in the unit are
its four parked files (func_002CF4C0 78.0%, func_002D0970 98.2%, func_002D1A40 33.9%, func_002D9EA0 92.3%), not tried here;
their scores did not change.

- Runs with a score: 87.6% (the first draft), 91.4% (30 versions), 94.2% (36), 99.1% (45), MATCH (the last two fixes joined).
- 87.6 -> 91.4%: a statement per RGBAQ store instead of a chained assignment.
- 91.4 -> 94.2%: the UV words before the colours in the first packet (after them in the second), and the texture number written
  as the argument inside the loop.
- 94.2% -> MATCH: the table row read again in each UV word, no locals for u and v.
- No twin; the XYZ inline is `cp_xyz` of cmnparts.c (`pb_xyz` here, private to the unit).
- The original reaches the table through D_0038EBD0 and D_0038EBD4 (the same rows from their second word on): two externs.
- Three idioms at the end of `docs/guide/idioms.md`.

### For the next review

- Nothing to decide. The first draft in the unit's own macros was at 87.6%; the rest took three variants files, no order sweep.

## Part C

### Summary

func_0021EB30 (StgAmbient, 0x21EB30, 0xA20, the per-frame step of one player: slot effects, camera distance) MATCH from the
asm: **+1 function, 2,592 bytes**. Static (its one caller is func_0021FE00). What is left in the unit are its two parked files
(func_0021F9B0 99.6%, func_002210F0 96.2%), not tried here; their scores did not change.

- Runs with a score: 91.0% (the first draft, 12 versions), 99.1% (132), 99.2% (17), MATCH (12).
- In the first draft: the set's mode as an if / else chain (a switch: 85.8%), `bit = 0x100;` as a local (the literal: 83.9%).
- 91.0 -> 99.1%: the prototype of func_002E9E20, `i < 10u` on the AmbSlot counter, the block's locals declared in the
  reverse order (h, d, m, v), the function's locals in the order id, i, fl, p.
- 99.1% -> MATCH: `v += 1.0f / 240.0f;` as its own statement; chara 1's bit through an inline with a pointer local.
- The 0x10-byte vector D_00369B90 is the three-member union of the guide ("Template double copy"), not a 4 x 4 matrix as the
  unit's head comment had said.
- `AmbFx` got f34. The camera view, `AMB_CAM`, `AMB_W7` and the float / random inlines moved above the function.
- Three idioms at the end of `docs/guide/idioms.md`.

### For the next review

- `extern int D_0058D678[];` is now declared in five C files, the same everywhere (tu_001DDC50, tu_001DEA00, tu_001E2F60,
  tu_0027B5C0, StgAmbient); it could move to a shared header with the next header change.

## Part D

### Summary

func_0020E140 (tu_0020A1F0, 0x20E140, 0xAC0, the damage of a hit) MATCH from the asm: **+1 function, 2,752 bytes**.
Global (tu_001D34B0 calls it). What is left in the unit are its three parked files (func_0020B750, func_0020F690,
func_00210120), not tried here.

- Runs with a score: 97.4% (the first draft, 4 versions), MATCH (12 versions).
- The draft used the unit's own forms: `T20ABool has` for the partner tests, `t20a_min` / `t20a_max`, a
  materialised-bool inline for the life tests, one f32 result set before a `goto out` with `return (s16)r;`.
- 97.4% -> MATCH: the player's record through an inline that returns its address; `x > K ? n >= 1 : 0` in place of `&&`;
  `f2 * 3 < f0`, not `f0 > f2 * 3`.
- An `int` and an `s16` return give the same code here; it stays `int`, as tu_001D34B0 declares it.
- `include/types.h`: `Chara.pad176` is `u16 f176` now (tu_001D5740's one use follows). `T20AE` got f8A, f8C (s16 now),
  f8E, fB0 and f98.fE / f12, `T20AU` got f7C.
- Two idioms at the end of `docs/guide/idioms.md`.
- `docs/parked_triage.md` rebuilt.

### For the next review

- `T258_F176` (tu_00258A10.c) could read `Chara.f176` now; not changed (a cast and a member can differ in the code).

## Part E

### Summary

Study 318 Parts F / G are in, all MATCH: +3 functions. The order sweep on the parked regs / order files above 95% then gave
two more: func_0033C5A0 and func_0033C8C0 (tu_0033BE60), both parked since batch 180. **+5 functions, 5,200 bytes**;
tu_0027C110 and tu_0033BE60 have no asm function left.

| commit | address | unit | size | linkage | outside the function |
| --- | --- | --- | --- | --- | --- |
| 1 | 0x309C20 | tu_00300360 | 0x190 | global (action table) | - |
| 1 | 0x1EB700 | StateConfig | 0x470 | static | - |
| 2 | 0x288190 | tu_0027C110 | 0x810 | static (callers all in the unit) | `D_0038C9F0` const in `include/types.h`, five local pointers const |
| 3 | 0x33C5A0 | tu_0033BE60 | 0x320 | static | the inline `t33_pick` |
| 3 | 0x33C8C0 | tu_0033BE60 | 0x320 | static | - |

- `D_0038C9F0`: with the const edit alone every unit and parked score stayed the same (`tools/harness_all.py`,
  `tools/check_parked.sh`); the parked users of the table gain nothing from it.
- tu_0033BE60: func_0033BEB0, func_0033BFB0 and func_0033C2D0 are listed by `tools/static_scan.py`, but the unit stops matching
  with each of them static (22, 21 and 21 of 23): they stay global.
- Five idioms at the end of `docs/guide/idioms.md`, one index line each.

### The order sweep on the parked files

`tools/sweep_parked.py` (new) does it in one run: the best version of each file, seeds 1 and 2, at most 300 versions a
seed, all 28 rows of `docs/parked_triage.md` of class regs / order above 95% (func_00309C20, func_001EB700, func_00288190
and func_001AFF60 are C already). "runs" = runs of statements the tool may reorder; "ties" = versions with the start's
score.

| unit | function | class | start | runs | seeds: best (versions, ties) | result |
|---|---|---|---:|---:|---|---|
| tu_00151020 | func_00156AF0 | regs | 99.6% | 1 | 1: 99.2% (1, 0); 2: 99.2% (1, 0) | same |
| tu_00257480 | func_00257A50 | regs | 99.4% | 4 | 1: 99.4% (300, 3); 2: 99.4% (300, 3) | same |
| tu_0019BA20 | func_0019C3F0 | regs | 99.0% | 1 | 1: 96.1% (1, 0); 2: 96.1% (1, 0) | same |
| tu_00300360 | func_0030A990 | regs | 98.6% |  | order_sweep: no run of two assignments | same |
| tu_001A1EB0 | func_001A7580 | regs | 98.4% | 3 | 1: 97.6% (215, 0); 2: 97.6% (218, 0) | same |
| tu_001A1EB0 | func_001A6FD0 | regs | 97.8% | 3 | 1: 96.7% (203, 0); 2: 96.7% (202, 0) | same |
| tu_00236970 | func_002391A0 | regs | 97.1% | 5 | 1: 96.0% (106, 0); 2: 96.0% (106, 0) | same |
| tu_001FEBA0 | func_00203690 | regs | 96.7% | 5 | 1: 96.7% (300, 1); 2: 96.7% (300, 1) | same |
| StatePreBattle | func_00231C50 | regs | 96.5% | 2 | 1: 96.5% (1, 1); 2: 96.5% (1, 1) | same |
| tu_0025CDA0 | func_0025D030 | regs | 95.5% | 3 | 1: 96.2% (300, 8); 2: 96.2% (300, 8) | **96.2% R1_171** |
| tu_001A1EB0 | func_001A3FA0 | regs | 95.3% | 2 | 1: 94.2% (15, 0); 2: 94.2% (15, 0) | same |
| StgAmbient | func_0021F9B0 | order | 99.6% | 3 | 1: 99.6% (300, 81); 2: 99.6% (300, 78) | same |
| SceneCharaSel | func_002AD970 | order | 99.4% | 1 | 1: 99.4% (1, 1); 2: 99.4% (1, 1) | same |
| Field | func_0018D8E0 | order | 99.3% | 5 | 1: 99.3% (300, 1); 2: 99.3% (300, 1) | same |
| tu_0023C8C0 | func_0023FD00 | order | 99.0% | 5 | 1: 99.0% (300, 186); 2: 99.0% (300, 178) | same |
| tu_00197AB0 | func_00199120 | order | 98.5% |  | order_sweep: no run of two assignments | same |
| tu_0033BE60 | func_0033C5A0 | order | 98.5% | 3 | 1: 100.0% MATCH (217, 0); 2: 100.0% MATCH (220, 0) | **100.0% MATCH** |
| tu_0033BE60 | func_0033C8C0 | order | 98.5% | 2 | 1: 100.0% MATCH (47, 0); 2: 100.0% MATCH (47, 0) | **100.0% MATCH** |
| tu_001A1EB0 | func_001A72A0 | order | 98.3% | 3 | 1: no legal move | same |
| tu_00250FD0 | func_00254940 | order | 98.0% | 3 | 1: 98.0% (3, 1); 2: 98.0% (3, 1) | same |
| tu_0034D1E0 | func_0034FF80 | order | 98.0% | 5 | 1: 98.0% (86, 1); 2: 98.0% (83, 1) | same |
| tu_00250FD0 | func_00254AB0 | order | 97.7% | 2 | 1: 95.4% (300, 0); 2: 95.4% (300, 0) | same |
| tu_002C2160 | func_002C44C0 | order | 97.3% | 1 | 1: no legal move | same |
| tu_002C2160 | func_002C4840 | order | 97.3% | 1 | 1: no legal move | same |
| tu_0020A1F0 | func_0020F690 | order | 97.1% | 2 | 1: 96.4% (1, 0); 2: 96.4% (1, 0) | same |
| tu_00236970 | func_00236970 | order | 96.9% | 3 | 1: 93.8% (18, 0); 2: 93.8% (18, 0) | same |
| tu_00236970 | func_002374F0 | order | 96.9% | 5 | 1: 96.9% (300, 115); 2: 96.9% (300, 114) | same |
| tu_001D5740 | func_001D5740 | order | 95.7% | 4 | 1: 95.7% (18, 1); 2: 95.7% (18, 1) | same |

Does it pay off outside the function it was made for? **Yes, for the class order; not for regs.**

- 2 of the 17 order files MATCH, with the same single move: `ok = 0;` before `o = T33_GAME->sq[v].owner;`. Batch 180 had tried
  the address forms and the pragmas there, never this order. Both seeds found it.
- regs: 1 of 11 better (func_0025D030, 95.5% -> 96.2%, the same 7 bad); the new version is in its parked file.
- 14 files had fewer than 20 legal moves (or none), so for them the order of plain assignments is settled, not merely sampled.
  A second seed never gave another best score than the first: one seed is enough for a first pass.
- What it does not reach: orders over a call, a declaration with an initialiser, or a block's brace.

func_0025D030, tried after the sweep: three more seeds from the better version (95.5% at best); 48 versions with `x -= px` /
`z -= pz` in place of dx / dz (95.5%). In the original dx shares x's register (`sub.s f2, f2, f6`). Its header says so.

### Timing

First edit to the commit script's `RESULT:` line: commit 1 205 s; commit 2 416 s (the whole sweep and the guide edits
lie inside it).

### For the next review

- **Cheap next step**: `tools/sweep_parked.py --class order --min 85` and `--class code,flow --min 95`, one seed: not run here
  (the item names only order / regs above 95%).
- Study 318 Part F's lead stands: parked order functions that read a `.rodata` table declared without `const`
  (`include/types.h` has several: D_0039B550, D_0039BE40, D_0039BE60, D_00378680).
- `docs/parked_triage.md` was not rebuilt; five of its rows are C now.
