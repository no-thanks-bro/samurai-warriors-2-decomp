# Batch 247 (real build): promote the four staging files of batch 248

## Summary

Queue item 247, in the item's order (a commit after each promotion).

- **tu_002105B0** (0x2105B0-0x210B60; the file map's row tu_00210220 split at 0x2105B0 and
  joined with tu_002106E0): 15/15 C, sha1 OK at the first build. `include/tu_002105B0.h` new
  (the definitions' types; tu_00204B00.c keeps its local view).
- **func_00210220 joins tu_0020A1F0.c** as its last function (T20AE gets f8C / f90 and the
  walker view at 0x38; 62/62).
- **tu_00210B60** (0x210B60-0x211A80): 7/11 at promotion, then **func_002118E0 MATCH** and
  **func_00211270 MATCH** (0x670, VU0, 4 template runs: 63.9 -> 85.9 -> 97.1 -> 100%) - 9/11;
  rodata range 0x37BD10-0x37BD30 (its jump table from C; the file map's rodata row of
  tu_00211A80 split). Parked: func_00210B60 (21.5%), func_00210E40 (10.2%).
- **tu_00190780** (0x190780-0x191540, the four rows as one): 21/23, parked func_001909B0 /
  func_00190B60.
- Leftovers: **tu_0031EF00 func_0031F7A0 MATCH** (8/9); PartsSugo6 func_002970C0 retried, still
  99.1% (parked).
- Batch 248's "New idioms" + this batch's two into guide §6 (the block "The weapon trails, the
  walker's last step and the Field cell grid").

Functions added to the build as C: 15 + 1 + 9 + 21 + 1 = 47 (the staging promotions, the two
new matches of tu_00210B60 and func_0031F7A0 of tu_0031EF00); every parked file of the units
OK in `tools/check_parked.sh`.

## Promotion 1: tu_002105B0

- `config/units.csv`: `tu_002105B0,c,0x2105B0-0x210B60,,,` after tu_0020A1F0.
  `config/file_map.csv`: the `.text` row tu_00210220 is 0x210220-0x2105B0 (1 function), the
  row tu_002106E0 became tu_002105B0 0x2105B0-0x210B60 (15 functions); `config/functions.csv`:
  tu_name of the 15 functions is tu_002105B0.
- configure + `tools/promote.py tu_002105B0`: 15/15 C, `--data` 15/15, no `LABELS:`; `ninja`
  sha1 OK at the first build. Statics as the staging file had them (func_002106E0 / 0x210780 /
  0x210890 / 0x210960); `tools/static_scan.py tu_002105B0` (staging file deleted first): no
  further candidate.
- **Prototypes (decision 1)**: first the definitions' widths in the users' local copies:
  `u16 id` for func_00210650 / 0670 / 0690 (StgTexture.c, tu_00300360.c, tu_00212E40.h had
  `int id`) and func_002106B0 (tu_0024EDC0.c, tu_00300360.c, tu_00332E20.c), `u8` return of
  func_002105B0 (tu_00204B00.c, tu_002081B0.c had `int`). One unit changed:
  **tu_00204B00 func_00207F70 98.4%** - it writes `(u8)func_002105B0(id, k)` and the original
  keeps that `andi`, which a `u8` return drops. So tu_00204B00.c keeps its `int` copy (and its
  `T204Mdl *` copies of func_002105D0 / 05F0 / 0610 / 0630) and does not include the header.
- `include/tu_002105B0.h` (new): all 11 global functions with the definitions' types, the
  model record as the incomplete `typedef struct T210Mdl T210Mdl` (the unit defines
  `struct T210Mdl {..}`). StgTexture.c, tu_00300360.c, tu_002081B0.c, tu_0024EDC0.c and
  tu_00196E60.c include it and dropped their copies; `tu_00212E40.h` includes it instead of its
  two lines (tu_00211C00.c / tu_00212E40.c); tu_00196E60.c casts at its call
  `func_00210A30((u8 *)h->p[1], (u32 *)h->p[3])` (it had `(u32, u32)`); tu_00332E20.c keeps its
  own `T33Vec *` view of func_002106B0 (now `u16 id`). `tools/harness_all.py` 165 units bad 0,
  `tools/check_parked.sh` identical to the run before (228 files, two parked files' copies -
  nonmatching/StgTexture/func_001FCB90.c, nonmatching/tu_00204B00/func_00205150.c - took the
  `u16 id` too, scores unchanged); `ninja` sha1 OK.

## Promotion 2: func_00210220 joins tu_0020A1F0.c

- `config/units.csv`: `tu_0020A1F0,c,0x20A1F0-0x2105B0,0x37BC30-0x37BCF0,,` (was -0x210220).
  `config/file_map.csv`: the `.text` row tu_00210220 (0x210220-0x2105B0 after promotion 1)
  joined tu_0020A1F0's row (67 funcs, the evidence column says why); `config/functions.csv`:
  func_00210220's tu_name is tu_0020A1F0.
- **T20AE got the staging file's fields directly** (decision 2's first form): `u16 f8C` /
  `f32 f90` in the old `pad8A` (now `pad8A[2]`, `pad8E[2]`, `pad94[4]`), and the walker as
  an anonymous union at 0x38, `union { T20AXZ f38; T20ANav nav; }` (`T20ANav` = 0x30 bytes,
  tu_00236970.c's TuNav; the old `pad40` is inside it). `--data` with the new struct alone:
  61/61, the same as before; with func_00210220 appended (as the file's last function, its
  `n = &e->f38` written `n = &e->nav`): **62/62**, no `LABELS:`.
- The staging file's helpers: t20a_rand / t20a_stop are the file's own (same text); its
  `inline` t21_min / t21_max became `static inline` t20a_min / t20a_max (effect.c's fx_min
  form) - same code. Prototypes of func_00239890 / 9920 / 9DD0 (tu_00236970.c, on
  `T20ANav *` / `T20AXZ *`; the definitions take TuNav / XY8) in the "other units" list;
  func_00210220 moved to the unit's own list.
- configure: no warning; `ninja` sha1 OK at the first build. `tools/static_scan.py
  tu_0020A1F0` (staging file deleted first): no candidate (func_00210220 has callers in
  tu_00240CE0 / tu_002413E0 / tu_002F5C40, each with its own entry view - their comments now
  name tu_0020A1F0.c). harness_all 165 bad 0, check_parked identical.

## Promotion 3: tu_00210B60 (+ func_002118E0, item 6)

- `config/units.csv`: `tu_00210B60,c,0x210B60-0x211A80,,,` after tu_002105B0 (data columns
  empty as decided: its .data / .sdata / .sbss / .bss stay extern). The file map's row and
  `config/functions.csv` already said tu_00210B60.
- configure + `tools/promote.py tu_00210B60`: 7 of 11 C, func_00210B60 / func_00210E40 parked
  (the diff class added to their NON-MATCHING comments by hand), func_00211270 / func_002118E0
  `INCLUDE_ASM`. `--data` 7/7, no `LABELS:`; sha1 OK at the first build.
- The parked files moved to `nonmatching/tu_00210B60/` (`git mv`; header and re-run line now
  against `src/tu_00210B60.c`). func_00210E40's header now puts "best 10.2%" first (the score
  against the unit as it is, func_00210CD0 global) and the 34.7% with a static callee after it.
- **func_002118E0 (0x170) MATCH, 2 runs** (the draw, effect.c calls it): while a slot is in use
  (`(u32)D_0039C0D8 < 6`: sltiu), the VU1 header words (D_00369190) and func_00210D60's matrix
  packet, then for each used slot whose character is not hidden in the current pass
  func_00210B60. Run 1 (4 forms): the 0 / 1 "skip" flag the original builds with branches is
  the **enum local set in an if / else-if / else chain** (87.6%; an int local the same, the `||`
  expression 47.2%, the condition inline 70.8%) - the batch 240 idiom; left: i / t swapped
  (s0 / s1). Run 2 (5 forms): **`u32 i; T211Trail *t;` declared in that order and the for-init
  `t = D_005844E0, i = 0`** - MATCH (either change alone 87.6% / 98.9%).
- `include/types.h`: Chara `b198_6` / `b198_7` (named out of the unnamed `s8 : 4`); the pass
  flag `D_0039C568` (.sbss, effect.c's) is a local extern as in effect.c / tu_00234E40.c.
- `tools/static_scan.py tu_00210B60`: func_00210CD0 (stays global: decision 3), func_00210D60,
  func_00210E20 - **the last two made static** (their callers are this file's func_002118E0 / the
  asm func_00210B60): the unit 8/8, its two parked scores unchanged.
- harness_all 166 units bad 0; check_parked identical (230 files with the two moved ones); `ninja`
  sha1 OK.

## Promotion 4: tu_00190780 (one unit of four rows)

- `config/units.csv`: `tu_00190780,c,0x190780-0x191540,,,` after Field. `config/file_map.csv`:
  the four `.text` rows tu_00190780 / tu_00190C90 / tu_00190F10 / tu_00191160 are one row
  (23 funcs, the evidence column says why); `config/functions.csv`: tu_name of the 16 functions
  of the three later rows is tu_00190780. The merge into Field.c is not done (decision 4).
- configure + `tools/promote.py tu_00190780`: 21 of 23 C, func_001909B0 / func_00190B60 parked
  (diff class added to their comments); `--data` 21/21, no `LABELS:`; sha1 OK at the first build.
  Statics as the promotion list said (func_00190C90 / 0x190E10 / 0x191160 / 0x191420);
  `tools/static_scan.py tu_00190780` (staging file deleted first) proposes func_001912E0 - it
  stays global (batch 248: its wrapper func_001914E0 matched only so).
- The parked files moved to `nonmatching/tu_00190780/` (header and re-run line against
  `src/tu_00190780.c`): 90.5% / 82.9% as before.
- No header: the other units' copies of these prototypes (tu_0018C480, tu_00300360, sc_ctrl,
  tu_001F2180, tu_001DEA00, ...) stay as they are - a `Field.h` / own-header pass belongs to the
  backlog's Field.c merge. harness_all 167 units bad 0.

## Item 6: func_00211270 (tu_00210B60) MATCH

The trail update (0x670, VU0; `(T211Trail *t, void *m, u32 k)`), written from the asm as a
template (`tools/gen_variants.py`) against a scratch copy of the unit. Twin search first: no
function in `src/` does the same (tu_002ECBE0's trail pool is another structure).

| run | form | score |
| --- | --- | --- |
| 1 | C struct copies of the points, int counters, `||` early return | 63.9% (comp 466 / orig 412) |
| 2 | u32 counters with `(int)` tests / indices (loop rule (C)), two early returns, h / o before `f0 <<= 10` | 85.9% |
| 3 | every point copy `vu0CopyVector` (the `lq / sq $a2` pairs), int counters for the unrolled bit loop and the first fill | 97.1% (412 / 412) |
| 4 | `j = (int)i % 2;` as a statement before the copy; the body one if-block (`t != NULL && m != NULL`) | MATCH |

- Shape (in the source comment): the kind's texture block / first colour (switch, jump table
  0x37BD10; case code order 0, 1, 2, 4, 3, 5, 6), the halves swapped (`fB`), age bits `f0 <<=
  10`; a new trail fills 62 points with the two blade ends, a running one shifts the old half by
  10, fills 2..9 and blends 12..19 with the Catmull-Rom weights (inline `t211_blend`: four
  `lqc2` points, `vmulax / vmadday / vmaddaz / vmaddw .xyz`); then the age-bit count, the colour
  (func_00118E30) and the s coordinates (`f9 >> 1` as an unsigned shift).
- T211Trail's `pad18[4]` is now `void *f18` (the first colour); the 14 `.data` blocks
  D_003691B0..D_003693D0 are externs of the unit.
- Build: `rodata_range.py tu_00210B60` = 0x37BD10-0x37BD30 (the jump table, `ok`); units.csv
  has it; the file map's `.rodata` row 0x37BCF0-0x37BD30 (tu_00211A80) is split at 0x37BD10
  (0x37BCF0-0x37BD10 stays tu_00211A80's: D_0037BCF0 / D_0037BCF1 of func_00211A80). sha1 OK at
  the first build; `--data` 9/9 plus the table; parked files unchanged; harness_all 167 bad 0.
  `static_scan` proposes func_00210CD0 - it stays global (decision 3: while func_00210E40 is asm).

## Item 6 (leftovers of item 245): func_0031F7A0 (tu_0031EF00) MATCH

The objects' step while their battle entry walks (0x190; was "VU0 atan, untried"). Run 1:
98.0% (4 bad: the walk-point argument `(u8 *)e + 0x30` went into the jal's delay slot, the
original computes a1 before the jal and a0 in the slot); run 2: the point as a pointer local
before the call (`TefXZ *w = &e->f30; func_001914E0(&p, w);`) MATCH (`&e->f30` in the call
stayed at 98.0%). Other details: `int r = 1;` before the switch (the original's `addiu s0, 1`
in the first compare's delay slot; a `default: r = 1` form 57%), the 0x23A / 0x23B constants
are `D_003772D0[3]` / `[1]` (sc_ctrl.c's direction floats, extern), the else arm `if (d.x !=
0.0f || d.z != 0.0f) turn(vu0Micro30(d.x, d.z)); else clear;` (the inverted test 87%). TefE
gets `TefXZ f30` (the walk point). tu_0031EF00 8/9; sha1 OK; parked func_0031F300 unchanged.

## Item 6 (leftovers of item 241): PartsSugo6 func_002970C0 retried, still 99.1%

The parked die screen (4 bad: the two `or` of each wobble sprite's XYZ words take x and y in
the other order). 4 runs: every form that computes the x word before the y locals (an int
local, an inline `ps_xyz`, a `v = x; v |= y << 16` chain) gives 88.8%; the forms that keep x
in the expression (an `(s64)` cast, z before y, u64 / s64 unshifted y locals, either
declaration order) keep the same 4 bad lines. MWCC's operand order of this `or` does not follow
the source order. The parked file's header lists them; it stays parked.
Not reached: PartsSugo6 0x29B250 (its data past the unit's ranges, batch241.md), the larger
asm functions of tu_0027C110 / cmnparts; cmnparts func_001AF1F0 is a batch-50 park (81.2%).

## What remains

- tu_00210B60: func_00210B60 (21.5%) / func_00210E40 (10.2%; 34.7% with func_00210CD0 static)
  parked - batch 248's, not retried here.
- tu_00190780: func_001909B0 (90.5%) / func_00190B60 (82.9%), one missing `andi` each.
- Items 241 / 243 / 245 leftovers: tu_0031EF00 func_0031F7A0 done, PartsSugo6 func_002970C0
  retried without gain (both above); PartsSugo6 0x29B250 (its data past the unit's ranges) and
  the large asm functions of tu_0027C110 / cmnparts not reached.

## For the next review

- **tu_00211A80 is most likely the same source file as tu_00210B60**: its `.rodata` (D_0037BCF0
  / D_0037BCF1, 0x37BCF0) lies BEFORE func_00211270's jump table (0x37BD10), while its `.text`
  (0x211A80) comes after; two files linked in text order would put the table first. In one file
  this is the order MWCC gives when D_0037BCF0 is a file-scope `static const` (data objects
  before the functions' literals / tables). A join (unit 0x210B60-0x211C00, rodata
  0x37BCF0-0x37BD30, func_00211A80 C or asm) would settle it; decision 3 kept the row apart, so
  only the rodata row was split here.
- D_0039C568 now has three local `extern int` copies (tu_00210B60.c and two others) - a
  candidate for a header (effect.h / types.h).
- tu_00204B00.c keeps its `int func_002105B0` / T204Mdl view (the header's `u8` return gave
  func_00207F70 98.4%); tu_00332E20.c keeps `T33Vec *func_002106B0`.
- tu_00190780's prototypes stay local in their users (tu_0018C480, tu_00300360, sc_ctrl, ...):
  a header belongs to the backlog's Field.c merge.
