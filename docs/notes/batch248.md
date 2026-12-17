# Batch 248 (harness-only): the small rows 0x190780-0x191540 and 0x210220-0x211C00

Queue item 248. Four staging files written from scratch, checked with `tools/mwcc_try.py --data`
against the live include/ (no build, no config/ change).

## Summary

| Staging file | Rows | Functions | MATCH | Parked | Not attempted |
|---|---|---|---|---|---|
| staging/tu_00190780.c | tu_00190780, tu_00190C90, tu_00190F10, tu_00191160 (0x190780-0x191540) | 23 | 21 | 2 | 0 |
| staging/tu_00210220.c | tu_00210220, its first function only (0x210220-0x2105B0) | 1 | 1 | 0 | 0 |
| staging/tu_002105B0.c | rest of tu_00210220 + tu_002106E0 (0x2105B0-0x210B60) | 15 | 15 | 0 | 0 |
| staging/tu_00210B60.c | tu_00210B60 (0x210B60-0x211A80) | 11 | 7 | 2 | 2 (0x211270, 0x2118E0) |
| (none) | tu_00211A80 (0x211A80-0x211C00) | 1 | 0 | 0 | 1 |
| **total** | | **51** | **44** | **4** | **3** |

`tools/loop_guards.py --unit` on all seven rows: no function with a constant-init guard
except func_00190C90 (the enum loop counter, below). `tools/rodata_range.py --staging` on all
four files: no .rodata used by the C. No `LABELS:` line.

## Per function

| Function | Size | Result | Note |
|---|---|---|---|
| func_00190780 | 0x60 | MATCH | cell exists (fld_cell != NULL) |
| func_001907E0 | 0xB0 | MATCH | for every record: fn(cell, arg), stop at 0 |
| func_00190890 | 0x80 | MATCH | |
| func_00190910 | 0xA0 | MATCH | position -> cell (`(int)x / 5000`) -> func_00190890 |
| func_001909B0 | 0x130 | parked 90.5% | rectangle: set / clear flag bits in f10 |
| func_00190AE0 | 0x80 | MATCH | `((u8 *)e + k)[0x14]` |
| func_00190B60 | 0x130 | parked 82.9% | rectangle: set / clear bits of f14[k] |
| func_00190C90 | 0x180 | MATCH (static) | enum loop counter `T190K j` |
| func_00190E10 | 0x80 | MATCH (static) | |
| func_00190E90 | 0x80 | MATCH | |
| func_00190F10 | 0x30 | MATCH | |
| func_00190F40 | 0x10 | MATCH | |
| func_00190F50 / 0x190FE0 | 0x90 / 0x80 | MATCH | |
| func_00191060 / 0x191070 | 0x10 / 0x80 | MATCH | |
| func_001910F0 | 0x70 | MATCH | `u8 *a = (u8 *)h + k * 16; (s8)a[0x74]` |
| func_00191160 | 0x180 | MATCH (static) | inline t190_area (func_00191070's body) |
| func_001912E0 | 0x140 | MATCH (global) | global, not static: its wrapper 0x1914E0 matched only so |
| func_00191420 | 0x90 | MATCH (static) | |
| func_001914B0 / 0x1914E0 / 0x191510 | 0x30 each | MATCH | wrappers on D_0039C4E8 |
| func_00210220 | 0x390 | MATCH (4 runs) | the walk step of a battle entry |
| func_002105B0 .. func_002106B0 | 9 x 0x20-0x30 | MATCH | readers of SPR 0x180-0x198 |
| func_002106E0 | 0xA0 | MATCH (static) | |
| func_00210780 | 0x110 | MATCH (static) | |
| func_00210890 | 0xD0 | MATCH (static) | `for (...; i++, a++, b++)` |
| func_00210960 | 0x70 | MATCH (static) | `(u32)(p + 1) + n * 4 + 15` |
| func_002109D0 | 0x60 | MATCH | |
| func_00210A30 | 0x130 | MATCH | list ends taken right after each call |
| func_00210B60 | 0x170 | parked 21.5% | one trail's packet |
| func_00210CD0 | 0x90 | MATCH | Catmull-Rom weights; static in the original, global here |
| func_00210D60 | 0xC0 | MATCH | pair-writer inline t211_w2b |
| func_00210E20 | 0x20 | MATCH | |
| func_00210E40 | 0x250 | parked 34.7% | the trail set-up |
| func_00211090 / 0x211110 / 0x2111B0 | 0x80 / 0xA0 / 0xC0 | MATCH | slot take / start / free |
| func_00211270 | 0x670 | not attempted | the trail update |
| func_002118E0 | 0x170 | not attempted | the trail draw |
| func_00211A50 | 0x30 | MATCH | |
| func_00211A80 | 0x180 | not attempted | VU0 weapon trail points |

## Parked

- staging/nonmatching/tu_00190780/func_001909B0.c (90.5%) and func_00190B60.c (82.9%): one
  missing `andi t4, t5, 0xFF` - the original zero-extends the inner loop's x again before
  fld_cell's `bltz`. Every loop / cell / cast spelling and the full pragma sweep left it out.
- staging/nonmatching/tu_00210B60/func_00210B60.c (21.5%): scheduling of a packet builder
  (shape right); try the pair-writer inline of func_00210D60 next.
- staging/nonmatching/tu_00210B60/func_00210E40.c (34.7% with func_00210CD0 static; 10.2%
  against the staging file as it is, where func_00210CD0 is global): one run only.

## New idioms

- *Entry pointers as locals set late, at the original's first use* (func_00210220): `t, d,
  n` declared in that order (for s3 / s0 / s1) and assigned where the original computes
  them (`n = &e->f38;` before the call, `d = &e->f18;` after it, `t = &e->f30;` before the
  test); the walk point stored as `e->f30 = p`, not `*t = p` (99.6% -> MATCH).
- *A QVec copy with the source address first*: `{ QVec *s = &e->f20; vu0CopyVector(&g, s); }`
  (the guide's "a pointer local gave src first", used on purpose).
- *Packet word pairs through an inline* `t211_w2b(p, a, b) { p[0] = a; p[1] = b; return p +
  2; }`: keeps the original's `addiu 8` chain and constants first (func_00210D60: 41.7% ->
  MATCH); the `p += 2; p[-2] = a` form (batch 100's t100_ad) was worse here (65.3%).
- *A bitfield set through an inline called with 0* leaves `andi v1, zero, 1; sll` (the
  original's unfolded constant; func_002111B0 80.0% -> MATCH); called with 1 it folds to
  `daddiu a0, zero, 0x20` (func_00211110).
- *Catmull-Rom weights*: each component as a cubic-first polynomial `c3 * t3 + c2 * t2 + c1 *
  t + c0` gives the original's `mula / madda / madd` order and constant registers.
- *A same-file callee made global* fixed its wrapper's temp register (func_001912E0 /
  func_001914E0); the caller-keeps-registers rule for statics still held for the others.

## Promotion lists

None of the seven rows is in config/units.csv. Text ranges below; rodata columns empty
(rodata_range: no .rodata used).

### staging/tu_00190780.c

- config/units.csv: `tu_00190780,c,0x190780-0x191540,,,` (rows tu_00190780 + tu_00190C90 +
  tu_00190F10 + tu_00191160), after src/Field.c's row; or merge into src/Field.c (see "Unit
  boundary").
- Data: D_0039C4E8 (types.h), D_003772E0 / D_00377300 (Field.h, tu_0018C230's .rodata).
- Linkage: static func_00190C90 / 0x190E10 / 0x191160 / 0x191420 (only same-file callers);
  func_001912E0 global (matched only so). Everything else global (users in tu_0018C480,
  tu_00300360, sc_ctrl, tu_001F2180, tu_001DEA00 and many for the wrappers).
- Parked func_001909B0 / func_00190B60 stay asm (no static callee involved).

### staging/tu_00210220.c

- config/units.csv: `tu_00210220,c,0x210220-0x2105B0,,,`, or (preferred) merge into
  src/tu_0020A1F0.c: its T20AE copy here adds the fields f8C (u16) / f90 (f32) that
  tu_0020A1F0.c's T20AE keeps in pad8A, and a walker type at 0x38 (tu_0020A1F0.c has
  `T20AXZ f38` there); the helpers t20a_rand / t20a_stop are that file's own.
- Linkage: global (tu_0020A1F0, tu_00240CE0, tu_002413E0, tu_002F5C40).

### staging/tu_002105B0.c

- config/units.csv: `tu_002105B0,c,0x2105B0-0x210B60,,,` (the file map's tu_00210220 row
  starts at 0x210220: the row must be split at 0x2105B0).
- Linkage: static func_002106E0 / 0x210780 / 0x210890 / 0x210960 (evidence: 0x210780 keeps
  a0 across its call of 0x2106E0, 0x210A30 keeps t2 / t3 / a1 across 0x210960); global the
  readers (tu_00204B00, tu_002081B0, StgTexture, tu_00212E40.h, tu_00300360, tu_0024EDC0,
  tu_00332E20) and func_002109D0 / 0x210A30 (tu_00196E60).
- Prototypes elsewhere differ in the argument type only: func_00210650 / 0670 / 0690 take
  `int id` in StgTexture.c / tu_00212E40.h / tu_00300360.c, `u16` here (the original masks
  with `andi 0xFFFF`); func_002105B0 returns `int` in tu_00204B00.c / tu_002081B0.c, `u8`
  here (lbu). func_00207F70 is declared with T210Mdl * (tu_00204B00.c: T204Mdl *).

### staging/tu_00210B60.c

- config/units.csv: `tu_00210B60,c,0x210B60-0x211A80,,,` once func_00211270 / 0x2118E0 are C
  or kept as asm; .data 0x369190-0x3693E0, .sdata D_0039C0D8, .sbss D_0039C5F4 and .bss
  0x584410-0x58D384 belong to this row (the C declares them extern; the data columns need
  the review's decision: D_00368BE8..D_00368C00 lie before the row's .data range).
- Linkage: func_00210CD0 static in the original (global here only while func_00210E40 is
  asm); func_00210E20 / 0x210D60 / 0x210B60 have callers only in this file (0x2118E0, asm)
  - matched global; the rest global (effect.c, tu_00167600, tu_0016E910, Weapon.c,
  tu_002488C0).

## Unit boundary

Evidence: tools/users.py on every function, the registers kept across same-file calls, the
data each function reads.

- **0x190780-0x191540 is one file** (written as one): every function reads D_0039C4E8 and
  the field cells (fld_cell); the position -> cell code `(int)x / 5000` is in rows
  tu_00190780 (0x190910), tu_00190C90 (0x190E10) and tu_00191160 (0x191160 / 0x1912E0);
  func_00191160 / 0x1912E0 inline func_00191070's body (row tu_00190F10); statics cross no
  row border but the helpers do. **It is most likely the tail of src/Field.c**: func_00190C90
  reads Field's direction tables D_003772E0 / D_00377300, the code is Field.h's cell code,
  and the next function, func_00191540 (tu_00191540.c), is the timer callback that only
  Field.c's func_001905D0 uses (as effect.c keeps its own callback). Proposal: merge the
  staging file into src/Field.c (0x18C230..0x191570 incl. tu_00191540.c), or promote it as
  its own unit if the merge is too large for one batch.
- **func_00210220 belongs to src/tu_0020A1F0.c**: it works only on that file's battle entry,
  calls five of its functions (func_0020D890 / D9B0 / F9B0 / FB30 / FB70) and is called by
  it (and by the entry handlers in tu_00240CE0 / tu_002413E0 / tu_002F5C40, like the rest of
  tu_0020A1F0.c). Nothing ties it to the next functions.
- **0x2105B0-0x210B60 is one file**: the scratchpad block SPR 0x180-0x198 is read and written
  only by these 15 functions (0x210A30 sets it, the readers 0x2105B0..0x2106B0 read it), and
  the statics 0x2106E0 / 0x210960 are called across the row border (0x210780, 0x210A30).
- **tu_00210B60 is one file** (weapon trails); whether **tu_00211A80** (0x211A80, VU0 trail
  points from the character's weapon, .rodata 0x37BCF0-0x37BD30) joins it is open: the same
  callers (tu_00167600 calls 0x211090 / 0x211110 / 0x2111B0 / 0x211270 / 0x211A80 together)
  but no shared data and no static call. Not written this batch.

## What remains

- func_001909B0 / func_00190B60 (the andi), func_00210B60, func_00210E40.
- func_00211270 (0x670) and func_002118E0 (0x170) of tu_00210B60, func_00211A80 (0x180).

## For the next review

- Decide the merges: staging/tu_00190780.c into src/Field.c, staging/tu_00210220.c into
  src/tu_0020A1F0.c (T20AE fields f8C / f90 and the walker at 0x38 to add there).
- Split the file map's tu_00210220 row at 0x2105B0 for staging/tu_002105B0.c.
- tu_00210B60's data columns (.data / .sdata / .sbss / .bss above).
