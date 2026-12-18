# Batch 247 (real build): promote the four staging files of batch 248

## Summary

Queue item 247, in the item's order (a commit after each promotion).

- **tu_002105B0** (0x2105B0-0x210B60; the file map's row tu_00210220 split at 0x2105B0 and
  joined with tu_002106E0): 15/15 C, sha1 OK at the first build. `include/tu_002105B0.h` new
  (the definitions' types; tu_00204B00.c keeps its local view).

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
