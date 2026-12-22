# Batch 312 (harness-only study): fresh functions from the asm

## Part A

### Summary

func_002933F0 (PartsSugo6, 0x6C0, 430 insns; never tried) written from the asm: **MATCH at the
third round of variants**. Fix file: `staging/fixes/PartsSugo6__func_002933F0.c`.

Check (against the live `src/PartsSugo6.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/PartsSugo6__func_002933F0.c
MATCH        staging/fixes/PartsSugo6__func_002933F0.c  430/430  desc +1 line
unit PartsSugo6: 80/80 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2933F0 | 0x6C0 | 3 rounds (8, 74, 17 versions) + 1 set of single-change checks | the sprite's x / width in int locals, the first x word through a u32 product, the pulse alpha in a local, r before q |

What the function is: a five-row menu panel of the board game with row `sel` highlighted. The
alpha comes from lerp[2] (0: nothing drawn); while that lerp is not running the cursor sprite
pulses between two GS ALPHA packets (as func_002916A0); with `lock` set rows 1 to 3 are dark; at
alpha 0x80 the selected row gets two flashes (func_001B1B30).

How it got there: 88.1% (first draft: constants in the row sprite), 93.3% (x and width as locals),
99.8% (the pulse alpha in a local, `(int)(x * 16) + 0x7000`), MATCH with the u32 product.

Edits outside the function: linkage only. It is `static` in the fix file: its one caller is
func_0029C7A0 of the same unit (`tools/refs.py`), still asm. No data range, prototype or
`#include` (func_001B1B30 comes from cmnparts.h, `ps_busy` stands above it in the unit).

### Forms that worked (one line each, for `docs/guide/index.md`)

The score is that of the matching version with only this form changed, unless it says "draft".

- `[code]` `addiu v1, zero, 0x70; addiu v1, v1, 0xC8; sll 4` where ours has one folded constant:
  a sprite's x and width in int locals (`int x = 0xC8; int w = 0x70;`), not literals in the macro
  (draft: 88.1% -> 93.3%). s16 locals give 92.1%, u32 ones 99.8%.
- `[referent]` `daddiu v1, zero, 0xC80; addiu v1, v1, 0x7000` (a constant x * 16 built with
  `daddiu`): `(int)((u32)x * 16) + 0x7000` with an int x; `<< 4` matches too. `x * 16 + 0x7000`
  gives 99.5%, `(int)(x * 16)` or `x * 16u` 99.8%, an s64 product 96.3%.
- `[order]` a float product and its `trunc.w.s` started before the position stores of a call that
  takes the result as its alpha: the int in a local before the stores (draft: 93.3% with it
  written in the call); a float local for the product
  97.7% (draft, before the u32 product).
- `[flow]` the 8-aligning `nop` before an else arm that sits between two calls: plain `if` / `else`
  on `sel == i` was right all along, the `nop` came back when the code before it had the right
  length. A ternary gives 95.1%, the arms swapped 99.3%.
- `[order]` two s16[4] rectangles filled before a call: r (screen) before q (texels); the other
  order 94.0%.

### Remaining in the unit

`INCLUDE_ASM` once this is applied: func_00293B70, func_002952B0, func_0029B250, func_0029C7A0
(parts B to E of this item), and the parked func_00298590, func_0029A6F0, func_0029C020.

### For the next review

- Nothing to decide. The fix file needs an apply part (standing line 3 of the real-build lane).
- PS_SPR_I is this row sprite with constants; parts B to E may need the same x / width locals and
  the u32 product where the asm adds x + w at run time.

## Part B

### Summary

func_0029B250 (PartsSugo6, 0x7C0, 493 insns; never tried) written from the asm: **MATCH**. Fix
file: `staging/fixes/PartsSugo6__func_0029B250.c`. It needs **four edits outside the function
before `--apply`** (below); against the live unit as it is it does not compile to a match.

Check (`scratch_b312b/u/PartsSugo6.c` = the live `src/PartsSugo6.c` with only edits 1 and 2,
`diff` checked; the live `include/`; together with Part A's fix file):

```
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b312b/u/PartsSugo6.c staging/fixes/PartsSugo6__func_0029B250.c staging/fixes/PartsSugo6__func_002933F0.c
MATCH        staging/fixes/PartsSugo6__func_0029B250.c  493/493  head +12, desc +1 line
MATCH        staging/fixes/PartsSugo6__func_002933F0.c  430/430  desc +1 line
unit PartsSugo6: 81/81 MATCH, WARNING: undefined symbol(s) no game symbol has ...: dpmul; new data items: .data +1, .sdata +1
fix files: 2   MATCH 2
```

The WARNING is edit 3 and the new data items are edit 4. `--data` on the patched copy: every item
and all three layouts OK, the new ones `.data` 0x30 @ 0x36CB20 and `.sdata` 8 @ 0x39C188. The
link itself was not tried (harness only).

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x29B250 | 0x7C0 | 5 rounds (4, 15, 44, 4 + 4 versions, the final file) | the float parameters of func_0028D090 before its ints, func_0029A5C0's result in the flag, PsBox for the rectangle, an `int i` of its own in state 2 |

What it is: the drawing side of the pad set-up panel whose input func_0029A830 handles (state
D_005C1290.f591); its twin in the settings screen is func_002FF2A0 / func_002FF790
(tu_002F9D10), which gave the arguments of the draws and the key-row loops.

How it got there: 95.9% (first draft), 99.2% (PsBox, `int i`), MATCH (the prototype).

### Edits outside the function (before `tools/check_fixes.py --apply`)

1. `src/PartsSugo6.c`, definition of func_0028D090: `(int i, s16 *r, u8 *a, f32 sx, f32 sy, int b,
   int c)` (was `int b, int c, f32 sx, f32 sy`). Still MATCH; func_0029B250 is its only caller.
2. `src/PartsSugo6.c`, definition of func_0029A5C0: `static int` (was `static void`), no return
   statement. Still MATCH, and so is func_0029A830, its other caller.
3. `config/symbol_addrs.txt`: `dpmul = 0x1251C0; // type:func`, next to dpdiv (MWCC emits
   `jal dpmul` for a double product; the callers of func_001251C0 are otherwise asm only).
4. `config/units.csv`, PartsSugo6: `.data` 0x36CB10-0x36CB20 -> 0x36CB10-**0x36CB50**, `.sdata`
   0x39C138-0x39C188 -> 0x39C138-**0x39C190** (this is the end of the file map's `.sdata` row).

Then configure, `--apply`. Linkage: static (its one caller is func_0029C7A0, same unit, asm).

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[order]` `lw a0; daddu a3, 0; sb; daddu t0, 0` before a `jal` where ours has the zero first: the
  callee's float parameters stand before its trailing ints (the func_0028CF00 rule). 99.2% ->
  MATCH; with one int before the floats 99.6%. Eleven spellings of the call and its stores did not
  move it.
- `[flow]` `beqz v0` on a value from the call before a switch, while a case that falls through makes
  another call in between: one local takes both results (`done = f(); switch (st) { case 0: done =
  g(j); case 1: if (done)`), g being an `int` function that falls off its end.
- `[order]` a four-s16 template copied as `lh 4; lh 0; lh 2; sh 4; lh 6`: a struct of four s16
  (`PsBox r = {...}`); an `s16 r[4] = {...}` loads 0, 2, 4, 6.
- `[regs]` one of several look-alike loops has its counter and its walking pointers in other
  s-registers: that case block has an `int i` of its own (95.9% -> 98.4% with nothing else).
- `[calls]` `jal func_001251C0; jal dptoul` on constants 0x40600000 / 0x3FF00000 / 0x3FE00000
  shifted up by 32: `u8 = 128.0 * (i == k ? 1.0 : 0.5)`.

### Remaining in the unit

`INCLUDE_ASM` once Parts A and B are applied: func_00293B70, func_002952B0, func_0029C7A0 (Parts C
to E), and the parked func_00298590, func_0029A6F0, func_0029C020.

### For the next review

- The apply part for this file is more than `--apply`: edits 1 to 4 first. Promote it alone, or
  after Part A's file, so that a sha1 miss names it.

## Part C

### Summary

func_0029C7A0 (PartsSugo6, 0x8E0, 565 insns; never tried) written from the asm: **MATCH**. Fix
file: `staging/fixes/PartsSugo6__func_0029C7A0.c`. It goes in **after Parts A and B** and needs
three edits outside the function (below) for its two jump tables.

Checks, against the live `src/` and `include/`, then together with Parts A and B
(`scratch_b312b/u/PartsSugo6.c` = the live unit with Part B's edits 1 and 2):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/PartsSugo6__func_0029C7A0.c
MATCH        staging/fixes/PartsSugo6__func_0029C7A0.c  565/565  head +45, desc +1 line
unit PartsSugo6: 80/80 MATCH, data OK; new data items: .rodata +2
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b312b/u/PartsSugo6.c staging/fixes/PartsSugo6__func_002933F0.c staging/fixes/PartsSugo6__func_0029B250.c staging/fixes/PartsSugo6__func_0029C7A0.c
fix files: 3   MATCH 3        (unit 82/82 MATCH; the dpmul warning is Part B's edit 3)
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x29C7A0 | 0x8E0 | 7 rounds (3, 1, 32, 22, 20, 60, 8 versions) | a typed view of the board-UI block, all 16 cases in the closing switch, the map position in int locals, the player record from the block's base |

What it is: the drawing side of the board game: one switch on the mode D_005C1290.s.f507 (0 to 4
the set-up menus, 5 the board, 6 to 12 the versus screen, 13 to 15 the result and help pages), the
message boxes behind the flag bits at PsSub + 0x505 / 0x506, and func_0029A060 in seven modes.

How it got there: 80.5% (first draft), 83.7% (all cases listed), 91.4% (the typed view and the piece
pointer in a local), 98.4% (int locals and term order), MATCH (the record pointer).

### Edits outside the function (before `tools/check_fixes.py --apply`)

1. `config/units.csv`, PartsSugo6: `.rodata` 0x38D290-0x38D300 -> 0x38D290-**0x38D390**.
2. `src/PartsSugo6.c`: `INCLUDE_RODATA("asm/nonmatchings/PartsSugo6", D_0038D300);` above
   func_0029C020's line. The vector D_0038D300 lies between func_00299220's table and the two new ones
   and is shared with tu_0027C110, whose own extern stays as it is.
3. `src/PartsSugo6.c`: `extern f32 D_0038D300[];` -> `extern const u8 D_0038D300[];` and
   `(f32 *)D_0038D300` in the two vu0AddVector calls (psp_look, func_0029BD70).

Edits 2 and 3 were tried on a scratch copy of the unit with a zeroed
`const unsigned char D_0038D300[16]` in place of the INCLUDE_RODATA line (what mwccgap puts there):
80/80 MATCH, both tables OK at 0x38D310 (the closing switch) and 0x38D350 (the mode switch), `layout
.rodata OK`; the only DIFF is the zeroed vector itself. The link was not tried (harness only).

Linkage: global (callers in tu_0027C110 and tu_00327170, which declare it themselves).

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[code]` `addiu s0, s1, 0x50D; lbu 0(s0)` where the original has `lbu 0x50D(s1)`: the cast macro on
  each access (`PS_SUBT(s)->f50D`); one local of a struct type that has the member. (Known from
  func_0029A830; it took two extra s-registers here.)
- `[code]` `lerp` of two constants whose int results are arguments: `int x = b * t + a * (1.0f - t);`
  gives `mula.s a, (1 - t); madd.s b, t` with both divisions started early. The other term order
  gives the products swapped and two more instructions (90.8%), the same order inside the call's
  arguments 94.0%, a float-returning inline 94.7 to 94.9%.
- `[regs]` / `[order]` a loop's record address `base + i * 0x30` with members at 0x2E72 / 0x2E64 in the
  loads, the base in a3 and the record in a1: a record pointer from the block's base,
  `SgGame *q = (SgGame *)(D_005BE140 + i * sizeof(SgPl)); q->pl[0].f22`, and the loaded pointer in a
  local of its own. No pointer 98.4% (three registers rotated), `&SG_GAME->pl[i]` 98.8% (0x2E50
  added first), without the second local 97.9%.

### Remaining in the unit

`INCLUDE_ASM` once Parts A to C are applied: func_00293B70, func_002952B0 (Parts E and D), and the
parked func_00298590, func_0029A6F0, func_0029C020.

### For the next review

- The apply order is A, B, C; C is best promoted alone (a new `.rodata` range with an
  INCLUDE_RODATA line), so that a sha1 miss names it.
- func_0028A7F0 gets a third local prototype (tu_00337D30, PartsSugo6; defined in tu_00289F90): it
  could move to `include/sugoroku.h`. func_0029C7A0's own could go to `include/PartsSugo6.h`.

## Part D

### Summary

func_002952B0 (PartsSugo6, 0x9F0, 636 insns; never tried) written from the asm: **MATCH**. Fix
file: `staging/fixes/PartsSugo6__func_002952B0.c`. It needs no edit outside the function.

Checks, against the live `src/` and `include/`, then together with Parts A to C
(`scratch_b312b/u/PartsSugo6.c` = the live unit with Part B's edits 1 and 2):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/PartsSugo6__func_002952B0.c
MATCH        staging/fixes/PartsSugo6__func_002952B0.c  636/636  head +59, desc +2 lines
unit PartsSugo6: 80/80 MATCH, data OK
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b312b/u/PartsSugo6.c staging/fixes/PartsSugo6__func_002933F0.c staging/fixes/PartsSugo6__func_002952B0.c staging/fixes/PartsSugo6__func_0029B250.c staging/fixes/PartsSugo6__func_0029C7A0.c
fix files: 4   MATCH 4        (unit 83/83 MATCH; the dpmul warning is Part B's edit 3)
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2952B0 | 0x9F0 | 4 rounds (1, 18, 3, 18 versions; 12 of the 18 in round 2 did not compile) | the owner byte as a plain array index, enum locals in two inlines, the home mark's offsets in locals, a second loop counter |

What it is: the board game's small map: the frame for the board size, a mark in the owner's colour
on every owned square (home squares 14 x 14, others 8 x 8), the four players' pieces (player k's
larger) and the side pieces of player k that are not hidden.

How it got there: 87.4% (first draft), 93.9% (enum locals, offsets in locals), 97.8% (the owner
byte), MATCH (the counter).

Edits outside the function: linkage only - static (its one caller is func_0029C7A0, same unit). Its
head and Part C's both hold `PsCell` / `ps_cell` in the same words; `tools/check_fixes.py` leaves the
second copy out (`dup -2`). Part C's prototype of this function without `static` compiles after the
static definition.

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[regs]` a loop's counter and the compiler's pointer IV swapped (counter s3 / pointer s2, ours the
  other way) in one of several loops, regwhatif "the graph differs, r is one value in ours but two in
  the original": that loop has a counter of its own (`j`), 97.8% -> MATCH. Where `j` is declared does
  not matter; whether the third loop uses `i` or `j` does not either, but the first two sharing one
  counter (96.1%) or three counters (98.3%) do not match.
- `[code]` `addiu s0, s2, 0x2F0A; lbu 0(s0)` in ours, `lbu 0x2F0A(s2)` in the original, for a byte read
  several times in a loop: `D_005BE140[0x2F0A + i * 6]`, not a member of a struct laid over
  `D_005BE140 + i * 6` (draft: 93.9% -> 97.8%).
- `[order]` a sprite at x + (cx - 3), y + (cy - 3) whose x sum is formed once (`addu a3; sll 4; addiu a3,
  0xE`): cx - 3 and cy - 3 in block locals; as macro arguments, or with the whole sum in a local, 88.7%
  (draft; 93.9% with the locals).
- `[flow]` `bne; nop; b; addiu 0x50; nop; addiu 0x39; nop; slt at; bnez at` as a loop test: an inline with
  an enum local set in both arms, on the left of the test (`count() > i`, as ModelSugo6's
  sg_sq_count).

### Remaining in the unit

`INCLUDE_ASM` once Parts A to D are applied: func_00293B70 (Part E), and the parked func_00298590,
func_0029A6F0, func_0029C020.

### For the next review

- Nothing to decide. This file can be applied on its own or in a group with Part A's.

## Part E

### Summary

func_00293B70 (PartsSugo6, 0xA20, 647 insns; never tried) written from the asm: **MATCH in the first
run**. Fix file: `staging/fixes/PartsSugo6__func_00293B70.c`. It needs no edit outside the function.

Checks, against the live `src/` and `include/`, then together with Parts A to D
(`scratch_b312b/u/PartsSugo6.c` = the live unit with Part B's edits 1 and 2, `diff` checked):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/PartsSugo6__func_00293B70.c
MATCH        staging/fixes/PartsSugo6__func_00293B70.c  647/647  head +12, desc +2 lines
unit PartsSugo6: 80/80 MATCH, data OK
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b312b/u/PartsSugo6.c staging/fixes/PartsSugo6__func_002933F0.c staging/fixes/PartsSugo6__func_00293B70.c staging/fixes/PartsSugo6__func_002952B0.c staging/fixes/PartsSugo6__func_0029B250.c staging/fixes/PartsSugo6__func_0029C7A0.c
fix files: 5   MATCH 5        (unit 84/84 MATCH; the dpmul warning is Part B's edit 3)
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x293B70 | 0xA20 | 1 round (4 versions, 2 of them MATCH) | MiniMap.c's `mn_scr` as an inline for the six drifting corners, the unit's packet macros written out |

What it is: the board game's animated background: the current frame of the animated picture
(PsWork.f6C, as func_00293030), image 1 of the pack at x, y (800 x 480), images 2 to 4 drifting with
the vsync counter, and image 0 as a strip along the top.

Edits outside the function: linkage only - static (its one caller is func_0029C7A0, same unit;
`tools/refs.py`). Part C's prototype of it without `static` compiles after the static definition.

### Forms (one line each, for `docs/guide/index.md`)

- `[order]` `v.x -= a; v.y -= b;` between two uses of the vector: the original stores y first (the
  scheduler's doing), the source has x first; written y first 99.4%, 5 instructions.
- No difference between a local for the scaled y (`int sy = PS_SY(y)`) and PS_SY(y) in both vertices
  here: both match.
- Recognising it: `lq; sq` of a stack vector, + 1792.0 / + 1936.0, 65534.0 - z, `vftoi4.xyzw`, z >> 4
  is `mn_scr` (MiniMap.c), also t260_scr (tu_00260250) and t1b5_scr (tu_001B5390).

### Remaining in the unit

`INCLUDE_ASM` once Parts A to E are applied: only the parked func_00298590, func_0029A6F0 and
func_0029C020.

### For the next review

- Nothing to decide for this file; it can be applied in a group with Parts A and D.
- The same inline now stands in four units under four names: it could move to a shared header once.

## Part F

### Summary

func_00174ED0 (MotionManager, 0x1AD0, 1713 insns; never tried) written from the asm: **MATCH**. Fix
file: `staging/fixes/MotionManager__func_00174ED0.c`. It needs **one edit outside the function before
`--apply`** (below); against the live unit as it is it does not compile (CLASH: the type `Mm10` is
defined further down).

Check (`scratch_b312f/u/MotionManager.c` = the live unit with only that edit, `diff` checked; the live
`include/`):

```
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b312f/u/MotionManager.c staging/fixes/MotionManager__func_00174ED0.c
MATCH        staging/fixes/MotionManager__func_00174ED0.c  1713/1713  head +90, desc +2 lines
unit MotionManager: 48/48 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x174ED0 | 0x1AD0 | about 15 rounds (1 to 60 versions each, over the cap of ten runs) | the flag word read as a member of its block, a `kind` local set in each arm, Chara.f118 through a second view, the zeroed count in the for-init |

What it is: puts the characters to draw in order and decides which of them get a model (func_00164F30),
a simple one (bit 1 of the model's byte 0x20C) or lose theirs (func_001652F0). With two players each
has a list of its own (D_004BC110 / D_004BB820) and the two are merged; the sort key grows with the
distance, the kind and the level byte 0x1BA; the budget is the scratchpad word 0x70000168.

How it got there: 68.2% (first draft), 77.4% (the `kind` local), 82.4% (the second view, length 1713),
85.1% (small forms), 97.6% (the flag word), 99.9% (locals of the copy loop, 0x150), MATCH.

Of the item's models func_00174150 gave the inlines (`mmv_second`, the `> 2` negation, MMV_1C0 / MMV_1BB)
and the limits; func_001718D0 and func_00173380 gave nothing here.

### The edit outside the function (before `tools/check_fixes.py --apply`)

`src/MotionManager.c`, the draw-list entry: its first word is a float (the sort key), and the type is
needed above func_00174150.

1. The typedef `MmDraw` above func_00174150 becomes `typedef struct { f32 f0; int f4; u8 pad8[8]; }
   Mm10; typedef Mm10 MmDraw;`, followed by the externs D_004BCA00, D_004BC110, D_0039C4AC, D_0039C4B0,
   D_0039C4B4, D_0039C4C4, D_0039BF84 and D_004BB820.
2. The typedef `Mm10` with the first seven externs (above func_00177750) and the extern D_004BB820
   (above func_00178CC0) go away there.

With only this edit the unit's 47 other functions still MATCH. Nothing else: no data range, prototype
or `#include`. Linkage: global, as the unit declares it (its caller is func_00178440, same unit; whether
it matches as static was not tested).

### Forms that worked (one line each, for `docs/guide/index.md`)

The score is that of the matching version with only this form taken back, unless it says "draft".

- `[regs]` / `[order]` a loop's preheader loads a flag word late (`lui; lw; andi` after the constants),
  ours first, and most registers of the loop are shifted: the flag as a member of its block
  (`D_004DEAB0.f44C0 & 2`), not `D_004E2F70[0] & 2` (87.0%). The known form of the index's "flag word"
  lines; here the word was hoisted in both, only its place told them apart.
- `[code]` `lwc1 f3, 0x118(c)` where ours has `mtc1` of the value a test loaded before: read the member
  through another struct type (`((MmOrd *)c)->f118`), so that the two loads are not one (96.6%). The
  same for a second `lw` of a field before a compare (99.9%).
- `[order]` `bltz; lw (delay slot)` ... `mtc1; cvt.s.w` after the join - an int loaded before the
  u8-to-float conversion's branch and converted after it: the int in a local that has more than one
  assignment (`kind = o->f118; r = d + far * o->f1BA; return r + kind;`), 92.3% with the members read in
  the expressions; a local set once is put back into the expression (draft).
- `[code]` `c->x = d > c->x ? c->x : d` with ours keeping `&c->x` in a register: the member as an element
  of an array member (`*(f32 *)c->pad150`), 99.4% through a cast of the whole object.
- `[regs]` the pointers of one of several loops swapped with its counter: p and q declared in that loop's
  block, the counter left at function level (99.0%; with the counter local too 97% to 98%, draft).
- `[order]` a global counter's `= 0` that lives in a register for the loop, one place too early: the
  assignment inside the for-init, after the pointers and before `i = 0` (99.9%).
- `[regs]` `for (j = 0; ...) if (list[j].f4 == ...)` by index where the original sets the pointer after the
  loop's guard; a pointer in the for-init sets it before (draft).

### Remaining in the unit

`INCLUDE_ASM` once this is applied: the parked func_00172DD0 and func_00177CB0. No untried function.

### For the next review

- The fix needs an apply part (real-build lane): the edit above first, then `--apply`.
- `struct Chara` (`include/types.h`) could name 0x150 (f32), 0x1BB, 0x1BD, 0x1BE (u8), 0x1C0 (f32[2])
  and 0x1C8 (f32), all padding there now; not tested, and 0x150 matters for this function's match.
- `D_0051F8A0` has a third local type (MdlRes in ModelManager.c and tu_00151020.c, T164Res in
  tu_00164810.c, MmRes here): one header type would do.
