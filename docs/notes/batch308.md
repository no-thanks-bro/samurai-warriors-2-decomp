# Batch 308 - harness-only study: fresh functions from the asm

## Part A

### Summary

func_00173380 (MotionManager, 0x890, 547 insns; never tried) written from the asm: **MATCH at the
third round of variants**. Fix file: `staging/fixes/MotionManager__func_00173380.c`.

Check (against the live `src/MotionManager.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/MotionManager__func_00173380.c
MATCH        staging/fixes/MotionManager__func_00173380.c  547/547  head +71, desc +1 line
unit MotionManager: 45/45 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x173380 | 0x890 | 3 rounds (16, 30, 96 versions) + 1 clean-up run | int second argument of func_0016A1A0 / func_0016A420, the rider select reading the link twice, the 0x40-byte MmHit |

What the function is: the hits of the 64 effect objects (shots, pool D_004BD2F0) on the characters
near them, and of a player's shot on the stage; a player's lit weapon strikes a shot back.

How it got there: the item's models (func_001769A0, func_00178CC0) gave nothing for this one - it
has no pad, camera or packet code. The useful ones were the unit's func_00173C10 (the grid search),
its parked sibling `nonmatching/MotionManager/func_00172DD0.c` (the stack order, the callee chain),
tu_00300360.c's func_003065E0 / func_00306D20 and tu_00151020.c's func_00158600 (the restart of an
effect object). Round 1 91.6%, round 2 96.3%, round 3 MATCH.

Edits outside the function: the fix file's two `#include` lines (effect.h, tu_002E9440.h) go to
the top of the unit. No data, linkage or header prototype change. Its only caller is the asm
func_00177CB0 of the same unit (`tools/refs.py`).

Prototypes that disagree with the definition (all local to the fix file):
- func_0016A1A0 / func_0016A420: `u8 v` in tu_00167600.c (the definition), int here. With u8 the
  caller masks i (`andi`), the original does not (90.9% -> 91.6%);
- func_001B4BD0: void in Bullet.c, int here and in tu_00300360.c (the result is tested);
- func_001B3A30 / func_001B4B40 / func_001B3410 take the fix file's MmShot (Bullet.c's Bullet,
  MotionManager.h's Eff: three views of one 0xC0 object; a merge was not tested).

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[flow]` `beqz s1, else; nop; b join; nop` after loading the rider link into s1, ours one
  `bnez s1, join`: read the link twice, `if (o && o->f118 == 0x3C && o->m.fAC) p = o->m.fAC;
  else p = o;` (CSE leaves one load). `(p = o->m.fAC) != NULL` with an empty arm or `p = p;` in it
  gives the `bnez`. An inline with two returns also gives the branch.
- `[regs]` the two selected pointers p / q swapped (s0 / s1) with that form: declare p before q
  (q before p: 38 differences), or make the second select a ternary / an inline (then any order).
- `[regs]` two values kept over the first calls of an inline swapped (the owner `lw s0`, the record
  `addiu s1`): the order of the inline's parameters - the owner before the record; or two block
  locals in that order before the call.
- `[code]` an `andi rX, 0xFF` before a call that the original lacks while the callee's definition
  takes a u8: the caller saw an int prototype.

### For the next review

- `nonmatching/MotionManager/func_00172DD0.c` (74.4%): its difference (3), the rider select
  (`b join` after `beqz s0`, ours one `bnez`), is the first form above. A lead, not tested; its
  main differences (the hoisted loop start, the registers) are others.
- Parts B and C name the same two models; whether they fit those functions was not checked.

## Part B

### Summary

func_00174150 (MotionManager, 0xD80, 861 insns; never tried) written from the asm: **MATCH at the
tenth round of variants** (one more run before them only gave a compile error). Fix file: `staging/fixes/MotionManager__func_00174150.c`.

Check (against the live `src/MotionManager.c` and `include/`, together with Part A's fix file):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/MotionManager__func_00173380.c staging/fixes/MotionManager__func_00174150.c
MATCH        staging/fixes/MotionManager__func_00173380.c  547/547  head +71, desc +1 line
MATCH        staging/fixes/MotionManager__func_00174150.c  861/861  head +54, desc +1 line
unit MotionManager: 46/46 MATCH, data OK
fix files: 2   MATCH 2
```

| address | size | rounds | what made it match |
| --- | --- | --- | --- |
| 0x174150 | 0xD80 | 10 (8 to 96 versions each) | the projection as a macro over an inline clip test, six stack objects at function level, an own `int r` for the first block, the second camera's flag through D_004C4130[1] |

What the function is: the list of the characters to draw for camera k (an entry's word 4 = the
character index; returns the count), with the distance per camera (0x1C0), the "not drawn" bits
b198_6 / b198_7 and the counter 0x1BB.

How it got there: 69.9% (first draft, the projection as a macro; as an inline 51.8%), 84.8% (stack
order, clip order, the flag's hoisted address), 86.2% (only c / r swapped), then 99.9% with the
first block's own `r`, MATCH with `c` before `i` in the for-init. The item's models (func_001769A0,
func_00178CC0) gave only the `+ -0x3Du` form; the clip test came from ModelSugo6.c's sg_clip_out /
tu_00250FD0.c (the two tests of each axis the other way round here).

Edits outside the function: none (no data, no linkage, no prototype change). It is global: its
only caller is the asm func_00174ED0 of the same unit (`tools/card.py`). At the apply:
- MmDraw is a copy of the unit's Mm10, which is defined further down: Mm10 could move up and
  replace it (not tested);
- `struct Chara` could name 0x1BB (u8) and 0x1C0 (f32[2]), both padding in `include/types.h`; the
  fix file reaches them through a cast to MmDist (not tested as members; 0x1C0 has to stay an
  array member, a cast pointer index swaps the `addu` operands).

Prototypes: func_001692B0 and func_001936F0 are declared as their definitions
(tu_00167600.c, Stage.c); no caller disagrees.

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[regs]` a loop pointer and a later int swapped (c / r in s1 / s0), regwhatif "number c after r",
  no declaration order helps: r is assigned in two separate blocks (two webs), and only the first
  web keeps the declared number. Give the first block its own `int r;` and leave the
  function-level one to the other block (86.2% -> 99.9%).
- `[calls]` vu0ApplyMatrix and the clip test stay calls (`jal`) inside an inline that does a
  projection: write the outer level as a `do { Vec t; ... } while (0)` macro (51.8% -> 69.9%).
- `[flow]` the clip ladder `c.lt.s; bc1t; c.le.s; bc1t` per axis: `v->x < -v->w || !(v->x <= v->w)`
  in an if-return inline; the other order of the two tests (sg_clip_out) gives `c.le.s; bc1f` first.
- `[code]` a flag byte read through a hoisted address (`lui / addiu s6` before the loop, `lb
  0(s6)`), ours `lui; lb %lo` in the loop: the symbol is a member of an array element the function
  uses, `(T *)((u8 *)&D_004C4130[1] + 0x230)`; the symbol of its own gives 75.6% / 90.2%.
- `[code]` `sltiu at, v0, 3; bnez at` for one term of an `||` chain, ours `sltiu v0; bnez v0`:
  `!((u32)(x + -0x3Du) > 2)`; as the first term of an `if (a && b)` the plain `< 3` gives `at`.
- `[order]` a constant counter set between the `lui` and `addiu` of the loop pointer, one place too
  early: the pointer before the counter in the for-init.

### Remaining in the unit

Still `INCLUDE_ASM` once Parts A and B are applied: func_001718D0 (Part C), func_00172DD0 and
func_00177CB0 (parked), func_00174ED0 (0x1AD0, the caller of this function: it starts with the
same 64 / 32 and 4500 / 10000 limits and calls this function with camera 0 and D_004BC110, the
count to D_0039C4B0; only its start was read here).

### For the next review

- Nothing to decide. `tools/card.py`'s m2c draft still fails in this unit (item 299 Part A).
- func_001718D0 (Part C) names the same two models; whether they fit was not checked.

## Part C

### Summary

func_001718D0 (MotionManager, 0xEC0, 942 insns; never tried) written from the asm: **MATCH at the
third round of variants** (two more rounds before them gave only compile errors). Fix file:
`staging/fixes/MotionManager__func_001718D0.c`.

Check (against the live `src/MotionManager.c` and `include/`, with the fix files of Parts A and B):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/MotionManager__func_001718D0.c staging/fixes/MotionManager__func_00173380.c staging/fixes/MotionManager__func_00174150.c
MATCH        staging/fixes/MotionManager__func_001718D0.c  942/942  head +163, desc +1 line
MATCH        staging/fixes/MotionManager__func_00173380.c  547/547  head +71, desc +1 line
MATCH        staging/fixes/MotionManager__func_00174150.c  861/861  head +54, desc +1 line
unit MotionManager: 47/47 MATCH, data OK
fix files: 3   MATCH 3
```

| address | size | rounds | what made it match |
| --- | --- | --- | --- |
| 0x1718D0 | 0xEC0 | 3 (4, 48, 30 versions) + 1 set of single-change checks | the declaration order c, o, i, n, the products `K * v` through an inline |

What the function is: it keeps the characters from standing inside each other. Pass 1 marks who
takes part (byte 0x197), pass 2 strikes or pushes apart every pair closer than the sum of the
radii, pass 3 counts the frames in which a character gave way (0x17A) and lets a ridden 0x3C
character strike the ones in front of it.

How it got there: 75.5% (first draft, already 942 insns), 91.5% (o at function level, declaration
order), MATCH. The item's two models gave nothing here; the useful ones were the unit's
func_00173C10 (the grid search), func_00172790 (mm_held, the volatile abs), tu_00151020.c's `fx`
inline and angle wrap.

Edits outside the function: none (no data, linkage or #include). The unit already declares it
`void func_001718D0(void)` for its only caller, the C func_00178440. At the apply (none tested):
- it could be `static` like func_00172790 / func_00172CD0;
- `struct Chara` could name 0x150 (f32), 0x17A (u16) and the bits of 0x197, all padding in
  `include/types.h`; the fix file reaches them through a cast to MmCol;
- MmcList, mmc_held and mmc_abs are copies of ChList, mm_held and mm_abs, which the unit defines
  below this function: those could move up and replace them.

### Forms that worked (one line each, for `docs/guide/index.md`)

The score is that of the matching version with only this form taken back.

- `[regs]` a float constant times a loaded value (`0.5f * p->y`): the original has the constant in
  $f0 and the value in $f1, ours the other way round, and the order of the operands in the C
  changes nothing: the product through an inline `f32 mul(f32 k, f32 v) { return k * v; }`
  (98.1%; an inline that takes the object and holds the constant does not help).
- `[regs]` the values of three loops over the same table: an inner loop's object pointer declared
  at function level, after the outer pointer and before the counters (93.7% as a loop local).
- `[code]` a `nop` more after `bne kind` where the original has the next load in the delay slot:
  the load belongs before the test, `a = c->m.fAC; if (o->f118 == 0x3C) { b = o->m.fAC; ...`
  (96.2%).
- `[order]` `addiu + 0x10` before the index is multiplied, ours after it: the known `fx(table, i)`
  inline of tu_00151020.c, also for a constant index (99.5% / 99.9%).
- `[regs]` `bne v1, a0` on two equal fields: the second operand first into a local of its own type
  (`u8 a = o->f154; return t->f154 == a;`), 99.3%; `o->f154 == t->f154` leaves the operands swapped.

### Remaining in the unit

`INCLUDE_ASM` once Parts A, B and C are applied: func_00172DD0 and func_00177CB0 (parked),
func_00174ED0 (0x1AD0).

### For the next review

- Nothing to decide. The three fix files of the unit match together (47/47).

## Part D

### Summary

func_00299650 (PartsSugo6, 0x5A0, 360 insns; never tried) written from the asm: **MATCH at the
third round of variants**. Fix file: `staging/fixes/PartsSugo6__func_00299650.c`.

Check (against the live `src/PartsSugo6.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/PartsSugo6__func_00299650.c
MATCH        staging/fixes/PartsSugo6__func_00299650.c  360/360  head +40, desc +1 line
unit PartsSugo6: 79/79 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x299650 | 0x5A0 | 3 rounds (24, 36, 8 versions) + 1 set of single-change checks | the two-level pad test of func_001769A0, max.s / min.s in one noreorder asm block, a second pointer to the camera block |

What the function is: the right stick of the current player's pad moves the board camera. The
stick is turned by the camera's heading and added (times 10) to the camera's target, which is kept
inside the board (other limits for the big board); the eye follows at a fixed offset. Returns 1
when it moved.

How it got there: 90.7% (first draft: the item's model func_001769A0 fitted the pad test and the
whole VU0 part), 91.8% (declaration order, the end through its own pointer; the clamp as two
inlines), MATCH with the clamp as a noreorder block.

Edits outside the function: none (no data, linkage, prototype or `#include`). It stays global: its
callers are func_0027C110 and func_0027DF30 of tu_0027C110 (`tools/refs.py`), and that unit
declares it `int func_00299650(void)`. At the apply its `/* PartsSugo6, asm */` there is stale.

### Forms that worked (one line each, for `docs/guide/index.md`)

The score is that of the matching version with only this form changed.

- `[code]` `mtc1; mtc1; max.s; min.s` with no `nop` between, and the next block's load not mixed
  in: one asm statement with both instructions between `VU0_NR` and `VU0_RE` of vu0.h (94.5%
  as the same statement without noreorder, 91.8% as two one-instruction inlines). `__volatile__` makes
  no difference; a `"+f"` in-out operand moves the store (98.1%).
- `[flow]` `daddiu v0, zero, 0x80` stick default and the 0 / 1 built twice per pad test: the
  two-level test of func_001769A0 again; types.h's padn_ok gives 69.2%.
- `[code]` the pad index computed again before each pad read: the expression written at each use
  (a macro), not a local (81.7%).
- `[code]` a block's address built again at the end (`lui a1; addiu a1`, then `addiu` offsets from
  it) while an earlier pointer to it is still in a saved register: a new pointer local, in an
  inline or a block (`PsSub *c = &D_005C1290.s;`); the global's address as an inline argument
  gives one `lui` per member (97.8%).
- `[regs]` a 0 / 1 flag in s1 below two ints in s2 / s3: declare the ints before `int moved = 0;`
  (98.1% the other way round). Either order of the two ints gave the same score in round 2.

### Remaining in the unit

`INCLUDE_ASM` once this is applied: func_002933F0, func_00293B70, func_002952B0, func_0029B250,
func_0029C7A0, and the parked func_00298590, func_0029A6F0, func_0029C020.

### For the next review

- Nothing to decide. The fix file needs an apply part: item 297 Part F names only the three
  MotionManager files.
- func_0034CC10 (tu_0034B300, parked at 97.6%): batch 304 Part B's lead (these pad inlines instead
  of padn_ok) now held in a second function; still not tested there (item 310 Part B).
