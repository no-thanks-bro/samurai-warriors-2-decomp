# Batch 210 (harness-only): three small units from scratch

## Summary

Queue item 210. Three staging files, all functions matched, nothing parked:

- `staging/tu_001C3350.c` (0x1C3350-0x1C40D0): **4 / 4 MATCH** (0xD80 bytes) - the save, load,
  setup and end of the battle's unit / entry pool. Most likely the tail of tu_001BF8E0.c
  (see "Unit boundary: tu_001C3350").
- `staging/tu_0016B6D0.c` (0x16B6D0-0x16B970): **2 / 2 MATCH** (0x2A0 bytes) - the musou gauge's
  use and frame; likely the tail of tu_0016B1C0.c.
- `staging/tu_0016B970.c` (0x16B970-0x16BB80): **3 / 3 MATCH** (0x210 bytes) - the queue's
  "if budget left" row: a pose history of 2 x 30 records with its own `.bss`; a file of its
  own.
- **Bullet.c: the queue's part 1 was wrong.** Bullet is a C unit since early batches
  (`config/units.csv` row `Bullet,c,0x1B4A30-0x1B5390,0x377D40-0x377D4C,,`, 7 of 8
  functions C, func_001B4B70 parked at `nonmatching/Bullet/func_001B4B70.c`, 85.7%, register
  only). No `staging/Bullet.c` was written; the report part (prototype conflicts,
  tu_001B2E80) is below.

9 functions, 4656 bytes (0x1230). `tools/loop_guards.py --unit`: 0 guards for all three
units (and for Bullet). Final check against the live `include/` (no scratch copy):
`tools/dk.sh python3 tools/mwcc_try.py staging/<Unit>.c --data` - 4/4, 2/2, 3/3 match, no
data lines (the units emit no data).

## Per-function table

| function | size | runs | what made it match |
|---|---|---|---|
| func_0016B6D0 | 0x160 | 2 | the clamp's zero as an s16 local (`v = 0; s->f8 = MAX(MIN(s->f6, v), 0)`) in the `v <= 0` arm (plain `0`: 83.7%, no re-extension) |
| func_0016B830 | 0x140 | 1 | first compile |
| func_0016B970 | 0x70 | 2 | `r[k]` indexed (the `r++` form swaps s0 / s1) |
| func_0016B9E0 | 0x170 | 3 | declaration perm (`int k; T16B9Pose *p; T16B9Pose *r = ...`); the shift loop `for (k = 0, p = &r[29]; k < 29; k++, p--) *p = *(p - 1);`; the three vectors through `vu0CopyVector` (vu0.h, `lq $6 / sq $6` - explains `addiu a0, v1, 0x10` and the rotation moved to t2) |
| func_0016BB50 | 0x30 | 1 | first compile |
| func_001C3350 | 0x680 | 9 template runs (+5 diff views) | see "func_001C3350" below |
| func_001C39D0 | 0x3B0 | 2 | flag loop `e = T1C3_SIDE->flag[(int)i]; if ((T1C3Bool)(e != NULL))` (the enum cast gives `sltu; beqz`, the `(int)` stops the strength reduction); declarations `u32 i; T1C3E *e; int k; int f;` |
| func_001C3D80 | 0x30 | 1 | first compile |
| func_001C3DB0 | 0x320 | 8 + 1 pragma sweep | `#pragma opt_rebuildconditionals off` around the function (found by `tools/pragma_variants.py`; without it 95.0%, k / i in a1 / a2 instead of a3 / a1); `x = x * 0.5f;` as its own statement (no madd); min.s / max.s through inline-asm helpers |

### func_001C3350 (the load, 0x680, from a gen_variants template)

59.4% at the first compile, then:

- if / else with `src += 0x2C` in both arms instead of `continue` in the k == -1 test (the
  original's far `beq`); `(int) i` in every index of the counter `u32 i` - 64.7%;
- the record's flag as a plain u32 word (`r->f28 |= 0x80000000` / `& 0x80000000` /
  `&= ~0x80000000`: lui 0x8000, or, and; a `u32 : 1` bitfield gives byte access
  lbu / dsll32); the entry `T1C3E *q = T1C3_E(i)` as a local (one address for the compare
  and the store) - 78.6%;
- declaration order of the first three locals by perm (`u8 *src; u32 i; T1C3E *e;`
  first, then k, h, g, xz, tmp, pos, rot) - 83.2%;
- `f32 y; ... func_001659F0(c, &pos); y = rot.y;` (the store of f50.y moves below the call
  of func_0020FB70 otherwise) - 83.7%;
- **the source pointer set in four statements** (`src = func_003525B0(2); src =
  func_001DD9B0(src); ...` instead of one statement of nested calls): the nested form gave
  the parameter s1 and src s0 (original s0 / s3), every s register after them shifted -
  98.1%;
- the kind byte through a u8 local set before the flag test (`v = k - 0x23C;` above `if
  (r->f28 & 0x80000000) r->f08 = v;`): the subtraction and the `andi 0xFF` go before the
  branch / into its delay slot - **MATCH**.

A copy of the parameter (`int a = r;`) made no difference (both MATCH); the file keeps the
plain parameter.

## Parked functions

None.

## New idioms

- **A pointer set in several statements colours differently from one nested-call
  expression** (func_001C3350): `p = f(2); p = g(p); p = h(p);` - the variable gets several
  definitions and its register is picked later; 83.7% -> 98.1% with nothing else changed.
  Worth trying whenever a chain of calls feeds one local and the s registers are shifted
  by one.
- **A narrow local set before a test** (`u8 v = k - 0x23C;` before the `if`) moves the
  computation and its `andi 0xFF` above the branch; the same expression inside the `if`
  arm is computed after it.
- **Word flag vs bitfield for bit 31**: `|= 0x80000000` / `& 0x80000000` / `&= ~0x80000000`
  on a u32 member gives `lui 0x8000; or; and` on the word; a 1-bit bitfield gives byte
  access (`lbu 0x2B` and `dsll32 / dsrl32`).
- **The s16 zero** (func_0016B6D0): in `MAX(MIN(s->f6, v), 0)` with an s16 `v`, the arm
  `v = 0; ... MAX(MIN(s->f6, v), 0)` keeps the re-extension of v that a literal 0 drops.
- **`#pragma opt_rebuildconditionals off` around one function** (func_001C3DB0, a switch
  compiled as a compare chain plus an inline search loop): register-only mismatch 95.0%
  -> 100%. Found by the pragma sweep, not by hand.
- **`(Enum)(e != NULL)` as the test** (func_001C39D0) materialises `sltu; beqz` instead
  of `beqz e` (known from tu_001BF8E0.c's T1BFBool; here again).

## Promotion list

### tu_001C3350 (if the main session keeps it a unit of its own)

- `config/units.csv`: `tu_001C3350,c,0x1C3350-0x1C40D0,,,` between the rows
  `tu_001BF8E0,c,0x1BF8E0-0x1C3350,0x377DD0-0x377DF0,,` and `ModelManager,c,0x1C40D0-0x1C5DE0,,,`.
- Data: none in C (no .rodata / .data / .sdata; func_001C3DB0's switch is a compare chain).
  The `.bss` row 0x4FC4B4-0x4FC500 stays extern (see the boundary section: it is
  D_004E5BE0's tail).
- Linkage: all four global (func_001C3350 / func_001C3D80 / func_001C3DB0 called from
  sc_ctrl.c; func_001C39D0 has no caller but is in the save-function table D_0039A270 at
  0x39A278).
- Headers / types: the views T1C3E / T1C3U / T1C3Rec / T1C3XZ / T1C3Side are copies of
  tu_001BF8E0.c's T1BFE / T1BFU / T1BFRec / T1BFXZ / T1BFSide; a promotion into tu_001BF8E0.c
  (recommended) uses those and drops the copies. The prototype types in the staging file
  differ from the definitions: func_001BFC90 / func_001C1470 (T1BFU * / T1BFE * in
  tu_001BF8E0.c), func_0020FB30 / func_0020FB70 (T20AE *, T20AXZ * in tu_0020ABD0.c),
  func_001DBC10 / func_001F5C10 / func_001F9FC0 (Unit88 *, agree). sc_ctrl.c declares the
  four functions with the same types as here.
- The tail of D_004E5BE0 is reached two ways: `T1C3_SIDE->flag[i]` (a cast view of
  D_004E5BE0 with 0x168CC in the displacement - this is D_004FC4AC) and the externs
  D_004FC4B4 ... D_004FC4F0. When the struct Big4E5BE0 grows to its real end in types.h
  these become members.

### tu_0016B6D0

- Recommended: into tu_0016B1C0.c (change its row to `tu_0016B1C0,c,0x16B1C0-0x16B970,,,`;
  file_map rows 0x16B1C0 / 0x16B6D0 joined). Or as its own unit:
  `tu_0016B6D0,c,0x16B6D0-0x16B970,,,` right after `tu_0016B1C0,c,0x16B1C0-0x16B6D0,,,`.
- Data: none. Linkage: both global as written. func_0016B6D0 is called only by
  func_0016B830 - do not make it static without a check (MWCC may then inline it).
  func_0016B830 is called by tu_001652F0.c (`void func_0016B830(Chara *o);`, agrees).
- Types: T16BE80 / T16BSub / T16BObj / T16BE are copies of tu_0016B1C0.c's (drop them on a
  merge). The f32 at Mov + 0x68 (Chara + 0x248, unnamed `pad68` in types.h's Mov) is read
  through the macro `T16B_M68`; give it a name in types.h at promotion.

### tu_0016B970

- `config/units.csv`: `tu_0016B970,c,0x16B970-0x16BB80,,,` after the tu_0016B6D0 /
  tu_0016B1C0 row (before the next C unit in address order).
- Data: none in C. Its `.bss` D_0047C0E0 (0x47C0E0-0x47CFE0 = exactly 2 x 30 x 0x40, map row
  "tu_0016B970") stays extern; only these three functions use it.
- Linkage: all three global (func_0016B970 / func_0016B9E0: tu_00151020 func_0015EE50,
  func_0016B970 also tu_0024DFE0 func_0024E240; func_0016BB50: tu_00151020 func_00159340).
- Types: `T16B9Pose` has the layout of tu_00151020.c's `Pose40`; tu_00151020.c declares
  `Pose40 *func_0016BB50(int i, int k);` - a shared header for the record would remove
  the second type.

## Unit boundary: tu_001C3350

- End: certain (ModelManager.c starts at 0x1C40D0, `__FILE__` ModelManager.c).
- Start / .bss: batch 198 kept the unit separate because its `.bss` row seemed its own.
  It is not: func_001C3350 and func_001C39D0 reach D_004FC4AC[i] as `D_004E5BE0 + 0x168CC +
  4 i` from the block's base register, and tu_001BF8E0's func_001C1F90 reaches
  0x4FC4B4 / 0x4FC4C0 / 0x4FC4CC from the same base. So the map row "tu_001C3350" .bss
  0x4FC4B4-0x4FC500 is the tail of the object D_004E5BE0 (to at least 0x4FC4D8, likely
  0x4FC4F4) - this unit owns no data at all.
- Subject: all four functions save / load / set up / free tu_001BF8E0's pool (its entries,
  units, list and per-side counters) and call its functions (func_001BFC90, func_001C1470,
  func_001C3260).
- **Recommendation: tu_001C3350 is tu_001BF8E0's tail** (one file 0x1BF8E0-0x1C40D0; the
  .bss rows 0x4E5BE0-0x4FC4B4 and 0x4FC4B4-0x4FC500 joined). Main session to decide.

## Unit boundary: tu_0016B6D0

- Start: weak-medium hint that it is tu_0016B1C0's tail (batch 196 said "weak"): the same
  musou-gauge record through the same unfolded view (`&D_004E5BE0.e[o->f178].f80`), the
  same clamp `MAX(MIN(s->f6, n), 0)` as tu_0016B1C0's func_0016B370 (that one adds, this one
  takes). No data on either side to prove it.
- End: firm - tu_0016B970 is a different subject with its own `.bss`.

## Unit boundary: tu_0016B970

- Start and end: a file of its own. Its three functions are the only users of D_0047C0E0
  (map row 0x47C0E0-0x47CFE0 "tu_0016B970"); the subject (a 30-deep pose history per
  player: clear, push, get) is unrelated to the musou gauge before it; the next row
  tu_0016BB80 does not touch the array.

## Bullet.c (queue part 1: report only)

Bullet.c is already C (see Summary); nothing written.

**Prototype conflicts** (definitions' real types first):

- `int func_001B4EF0(BulletLerp *l, s16 *out, u8 *outb, int linear, f32 scale)` (Bullet.c):
  every caller declares its own view of the lerp record as the first parameter, the rest
  agrees - PartsSugo6.c (PsLerp), SceneCharaSel.c (CsLerp), SceneMugenSel.c (MsLerp),
  ScenePreBattle.c (PbLerp), SceneStageSel.c (SsLerp), SceneTitle.c (StLerp), cmnparts.c
  (CpLerp), tu_002BBF00.c (TbLerp), tu_002C2160.c (T2C2Lerp), tu_002ED2E0.c (T2EDLerp),
  tu_002F9D10.c (T2F9Lerp). 11 units; one shared lerp type in a header would remove them.
- `void func_001B4B40(Bullet *p)` (Bullet.c; `Bullet` is local to Bullet.c): tu_00151020.c and
  tu_00300360.c declare `Eff *` (MotionManager.h), as do the parked files
  nonmatching/tu_00151020/func_00152B30.c, func_00156AF0.c, func_00159190.c, func_0015EB70.c
  and nonmatching/tu_00300360/func_00306150.c.
- `func_001B3A30` is defined in tu_001B2E80 (asm), not Bullet.c: Bullet.c declares
  `extern void func_001B3A30(Bullet *);`, tu_00151020.c / tu_00300360.c (and the same five
  parked files) `void func_001B3A30(Eff *e);`. Both units' records are the effect record;
  Bullet.c's `Bullet` should become `Eff` (or a view of it) when the header is settled.

**Is tu_001B2E80 (0x1B2E80-0x1B4A30, 6 functions, 5 VU0) part of Bullet.c?** Undecided, no
evidence for it:

- For: Bullet.c's func_001B4A30 calls func_001B3A30; func_001B3A90 reads D_0039C4F0, the
  LINKDATA file Bullet.c loads and frees (func_001B4E90 / func_001B4ED0).
- Against: D_0039C4F0 is global (read by functions of 11 units); tu_001B2E80's functions
  are a common effect API (func_001B3410 is called from MotionManager.c, tu_00151020,
  tu_001D5740, tu_00212E40, tu_0024D480, tu_002DC670, tu_00300360, tu_00332E20; func_001B3A30
  from MotionManager.c, tu_00151020, tu_00300360 too); it has no `.rodata` of its own
  (cmnparts.c's row is followed directly by Bullet.c's); its one `.data` item D_0036C630
  sits in ItemModel.c's row.
- Keep it a unit of its own until its two large VU0 functions are written.
- Side finding: D_0039C4F0 lies in the `.sbss` row 0x39C4EC-0x39C4F8 labelled Stage.c
  (whose one item is D_0039C4EC). By the `.sbss` order (Stage.c 0x191570 < Bullet.c
  0x1B4A30 < ModelManager.c 0x1C40D0) it is more likely Bullet.c's own: the row could be
  split at 0x39C4F0. No effect while it is extern.

## What remains

Nothing in the three staging units. Bullet.c: only func_001B4B70 (parked, register only;
batches 76 / 84 / 96 tried it).

## For the next review

- **Queue item 210 part 1 was wrong**: Bullet.c is a C unit already (7/8).
- **Boundary decisions**: tu_001C3350 -> tu_001BF8E0's tail (recommended, the .bss
  argument of batch 198 falls); tu_0016B6D0 -> tu_0016B1C0's tail (weak-medium);
  tu_0016B970 -> own unit (firm).
- The promotion of tu_001C3350 into tu_001BF8E0.c needs `#pragma push /
  opt_rebuildconditionals off / pop` around func_001C3DB0 only - check that it stays local.
- Names wanted in types.h: Mov + 0x68 (f32, `pad68`); the tail of Big4E5BE0 past 0x168CC.
- Header candidate: the 0x40 pose record (T16B9Pose = tu_00151020.c's Pose40); the effect
  record for func_001B3A30 / func_001B4B40 (Bullet vs Eff); the shared lerp record of
  func_001B4EF0.
- `.sbss` row 0x39C4EC-0x39C4F8: D_0039C4F0 is probably Bullet.c's, not Stage.c's.
