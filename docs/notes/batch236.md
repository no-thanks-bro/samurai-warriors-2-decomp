# Batch 236 — harness-only: the six rows between tu_002081B0.c and tu_0020ABD0.c (staging)

## Summary

- Queue item 236: the six file-map rows 0x208760-0x20ABD0 (31 functions, all < 0x400, none
  in config/units.csv), written from scratch as **six staging files, one per row**
  (no bonding evidence joins two of them; the candidate joins are under "Unit boundary").
- Result: **30 of 31 MATCH** in the harness, **1 PARKED** (func_0020A1F0, best 93.2%,
  register only), in staging/nonmatching/tu_0020A1F0/func_0020A1F0.c.
- `tools/verify.sh staging/<the six files>` passes (6/6, 2/2, 2/2, 7/7, 5/5, 8/8); every file
  also checked against the live include/ (`--data`).
- loop_guards.py: 0 constant-init guards in all six units. rodata_range.py --staging: no
  unit needs a rodata range (the two tables are kept extern, see the promotion lists).
- Boundary: **NEEDS FABLE: yes — boundary** (tu_0020A1F0 calls tu_0020ABD0 and is called
  by it; the queue's "calls both ways" criterion; see its "Unit boundary").

## Per function

| address | size | file | runs | result / what made it match |
|---|---|---|---|---|
| 0x208760 | 0x80 | tu_00208760 | 2 | MATCH: insertion sort, `if (p[j]->id <= e->id) break;` (register order of the compare); `static` (see 0x2087E0) |
| 0x2087E0 | 0x190 | tu_00208760 | 3 | MATCH: the matrix declared before the 16-pointer list (stack slots); func_00208760 `static` (callee writes no v0, so the caller's temps move to v1); early `if (!c->f11C) return;` (no exit-label nop) |
| 0x208970 | 0x170 | tu_00208760 | 2 | MATCH: the part pointer declared before the counter (s0 / s1) |
| 0x208AE0 / 0x208B00 / 0x208B20 | 0x20 each | tu_00208760 | 1 | MATCH: wrappers of func_002087E0 |
| 0x208B40 | 0x10 | tu_00208B40 | 1 | MATCH: empty |
| 0x208B50 | 0x1F0 | tu_00208B40 | 3 | MATCH: `!(0.0001f <= abs(a - x))` (c.le.s / bc1t, not c.lt.s / bc1f), abs.s by a volatile inline; `for (j = 0; j < r->f4;)` with `j++` before the next-part call (the increment in the jal's delay slot) |
| 0x208D40 | 0x20 | tu_00208D40 | 2 | MATCH: `f32 t = D_0037BBE0[mode]; return t * c->f238;` (operand order) |
| 0x208D60 | 0x160 | tu_00208D40 | 2 | MATCH: `QVec a` declared before `QVec b` (stack slots) |
| 0x208EC0 | 0xD0 | tu_00208EC0 | 2 | MATCH: the alpha into a float local before the three constant stores |
| 0x208F90 | 0x70 | tu_00208EC0 | 3 | MATCH: the draw mode read as `*(volatile int *)0x70000888` (keeps the SPR read before the gp load of the camera), `t = D_0037BC18[mode]` in a local first |
| 0x209000 | 0xC0 | tu_00208EC0 | 2 | MATCH: the loop's DMA ref through an inline that reads both words before the stores (tu_00204B00.c's t204_dmb) |
| 0x2090C0 | 0x310 | tu_00208EC0 | 4 | MATCH: the 0x70 record packed to 4 (`#pragma pack(4)`: the u64 at +4 stored with sdr / sdl); x declared before z; the vu0MulVector arguments in locals d, m, a (that order); `t = r; r += 0x70;` before the DMA ref |
| 0x2093D0 | 0x310 | tu_00208EC0 | 5 | MATCH: as 0x2090C0, the corner select in the order `d; dx = ~(c[0]->b0D_0 ^ i) & 1; dz = ~i & 2; dzh = (u32)dz >> 1; n = dz \| dx; a; m` (u8 dz / dzh; the cast gives the srl) |
| 0x2096E0 | 0x230 | tu_00208EC0 | 1 | MATCH: .data template as the batch-68 three-member union; the twin of tu_00204B00.c's func_002066F0 |
| 0x209910 | 0x210 | tu_00208EC0 | 1 | MATCH |
| 0x209B20 | 0x140 | tu_00209B20 | 2 | MATCH: the ZBUF word into a u64 local after the fog colour store (the jal after the packet stores) |
| 0x209C60 | 0x180 | tu_00209B20 | 2 | MATCH: same |
| 0x209DE0 | 0x230 | tu_00209B20 | 2 | MATCH: same |
| 0x20A010 | 0x90 | tu_00209B20 | 1 | MATCH |
| 0x20A0A0 | 0x150 | tu_00209B20 | 1 | MATCH |
| 0x20A1F0 | 0x1E0 | tu_0020A1F0 | 8 + pragma run | **PARKED best 93.2%** (register only) |
| 0x20A3D0 | 0x130 | tu_0020A1F0 | 4 | MATCH: `l = &e->f80;` before the test, `e->f78 > 0 && (T20A1Bool)(l->f6 > l->f8)` (f6 loaded first, slt materialised); `(rand16() & 1) == 0 ? 8 : 9` (`!x ? 8 : 9` is folded back) |
| 0x20A500 | 0x60 | tu_0020A1F0 | 1 | MATCH |
| 0x20A560 | 0x80 | tu_0020A1F0 | 1 | MATCH |
| 0x20A5E0 | 0x2A0 | tu_0020A1F0 | 5 | MATCH: if / else chain on f7C with `else { p = 10; q = 1; }` (the 1 shares the register of the compare constant), q declared before p, the LCG as one expression (T20A1_RAND macro: the stored seed is kept in a register for the next draw, the store moves into the delay slot) |
| 0x20A880 | 0x70 | tu_0020A1F0 | 1 | MATCH |
| 0x20A8F0 | 0x90 | tu_0020A1F0 | 1 | MATCH |
| 0x20A980 | 0x100 | tu_0020A1F0 | 4 | MATCH: as 0x20A3D0 |
| 0x20AA80 | 0x150 | tu_0020A1F0 | 1 | MATCH: if / else chain on the reaction bits |

## Parked

- **func_0020A1F0** (0x1E0), staging/nonmatching/tu_0020A1F0/func_0020A1F0.c (a --variants
  file against staging/tu_0020A1F0.c), best 93.2%: only a0 / a1 swapped between the life
  pointer `l = &t->f80` and the clamped quarter `MIN(l->f0 / 4, 50)`. The branchy player
  index needs `#pragma opt_rebuildconditionals off` (every C form becomes sltu / xori
  otherwise). The pragma_variants run (--set core) found nothing better. Not tried: the
  T20A1_RAND16 expression form (the one that fixed 0x20A5E0's registers).

## New idioms (for the guide, if the review agrees)

- **Unaligned u64 store (sdr / sdl at +4)**: a struct with a u64 at offset 4 under
  `#pragma pack(4)` (0x2090C0 / 0x2093D0; the load from an aligned u64 table stays `ld`).
- **An LCG draw whose seed stays in a register for the next draw** (no reload of SPR
  0x15C, the store in a branch delay slot): the draw as one comma expression
  `(SPR = SPR * K + C, (SPR >> 16) & 0xFFFF)`, not an inline that stores then returns.
- **A ternary 0 / 1 that must stay branches** (beqz; b; li 0 / li 1): no C form survives
  MWCC's conversion to sltu / xori except under `#pragma opt_rebuildconditionals off`.
- **`(u32)u8 >> 1` gives srl** where the u8 alone (promoted to int) gives sra.
- An SPR read that must stay before a gp load of a global pointer: read it through a
  volatile pointer (0x208F90).

## Promotion lists

### staging/tu_00208760.c

- config/units.csv: `tu_00208760,c,0x208760-0x208B40,,,` after the `tu_002081B0` row (line
  72) and before the next row of this batch (or `tu_0020ABD0`).
- Data: none. Linkage: func_00208760 `static` (its only callers are 0x2087E0 / 0x208970 here;
  the match needs it); the others global (0x208970 is called by tu_00196E60.c; 0x2087E0
  only by the three wrappers, which have no callers found - keep global).
- Header moves: none. Type conflicts: none (tu_00196E60.c's `func_00208970(Obj70 *,
  ModelInst2 *)` is the staging prototype; func_00169370 as in tu_00167600.c).

### staging/tu_00208B40.c

- config/units.csv: `tu_00208B40,c,0x208B40-0x208D40,,,` after tu_00208760.
- Data: none. Linkage: both global (tu_00196E60.c calls both).
- Type conflict: tu_00196E60.c declares `void func_00208B50(u32 a, u32 b);`, the staging
  definition is `(u8 *ids, T208BFile *f)` - no shared header, so no error; align
  tu_00196E60.c's prototype when promoting (same code).

### staging/tu_00208D40.c

- config/units.csv: `tu_00208D40,c,0x208D40-0x208EC0,,,` - rodata column **empty**:
  D_0037BBE0 (file map .rodata row 0x37BBE0-0x37BC00, six floats + 8 bytes padding) is kept
  an extern (rodata_range.py: "keep it an extern").
- Linkage: both global (Stage.c calls 0x208D40; tu_00204B00.c and tu_00208EC0 call
  0x208D60). Prototypes as in Stage.c (`f32 func_00208D40(int mode, u8 *a)`) and
  tu_00204B00.c (`void func_00208D60(QVec *v)`). D_0039C0E4 is StgAmbient.c's .sdata
  (`extern f32` as in ModelManager.c / tu_001DEA00.c).

### staging/tu_00208EC0.c

- config/units.csv: `tu_00208EC0,c,0x208EC0-0x209B20,,,` - rodata / data columns
  **empty**: D_0037BC00 / D_0037BC18 (.rodata row 0x37BC00-0x37BC30, probably one [2][6]
  object) and the .data template D_00369150 (row 0x369150-0x369160) are kept externs. The
  asm reads the template through splat's labels D_00369154 / 58 / 5C; the C reads
  D_00369150 + 4 / 8 / C (same addresses).
- Linkage: all global (Stage.c calls 0x209000 / 0x2090C0 / 0x2093D0 / 0x2096E0 / 0x209910;
  effect.c and tu_00204B00.c call 0x208F90; 0x208EC0 only from 0x209910 - could be
  static, matches as global).
- Type conflicts (no shared header, no error): Stage.c's `int` returns of func_00194640 /
  4910 / 4920 / 4930, `Rec1E90 *func_001915C0`, `u8 *` of func_001915F0, `Blk *` /
  `Cell **` of func_00194830 / 47A0 against this file's `void *` / own views; effect.c and
  tu_00204B00.c declare `func_00208F90(void *p)`, here `(QVec *v)`. Stage.c declares
  `int func_002090C0(int k, int r)` - kept as is.

### staging/tu_00209B20.c

- config/units.csv: `tu_00209B20,c,0x209B20-0x20A1F0,,,`. Data: none. Linkage: all global
  (Stage.c calls all five). Type conflicts: none.

### staging/tu_0020A1F0.c

- Either its own row `tu_0020A1F0,c,0x20A1F0-0x20ABD0,,,` with func_0020A1F0 as
  INCLUDE_ASM (parked), or - if the review joins it to tu_0020ABD0.c - the tu_0020ABD0 row
  becomes `tu_0020ABD0,c,0x20A1F0-0x210220,0x37BC30-0x37BCF0,,` and the functions go in
  front of src/tu_0020ABD0.c with its types: T20A1E = T20AE (this file adds f6C, f74 and the
  life block's f6 / f8 at 0x86 / 0x88, pads there today), T20A1Life = T20ALife + f6 / f8,
  T20A1Bool = T20ABool, t20a1_stop / t20a1_state / t20a1_rand16 = t20a_stop / t20a_state /
  t20a_rand16, T20A1_RAND / T20A1_RAND16 are new (macro form).
- Data: none. Linkage: func_0020AA80 global (six callers in other units); the other eight are
  only called by func_0020AA80 (could be static; they match as global).
- Type conflicts: tu_002413E0.c defines `func_00241AA0(T241E *e)`, here `(T20A1E *)`;
  tu_0020ABD0.c's functions take `T20AE *`.

## Unit boundary

The six rows are all "low" in config/file_map.csv. No two of them share private data, no
.rodata / .data order is reversed against the text order, and no two of them call each other
both ways, so the batch keeps **one staging file per row**. The candidate joins:

### tu_00208760 (0x208760-0x208B40)

- Shares topic and record structures with tu_002081B0.c (its func_002081F0 / func_002082B0
  walk the same object records); batch 182 left tu_002081B0's end at 0x208760 (low).
  No call from tu_002081B0 into this row and none back. Kept separate.
- func_00208760 is static by evidence (the caller's v1 temps need the callee's register use).

### tu_00208B40 (0x208B40-0x208D40)

- func_00208B50 sets the SPR 0x1C0 / 0x1C4 / 0x1C8 tables that tu_002081B0's functions read;
  both rows are called from tu_00196E60.c. A join with tu_00208760 / tu_002081B0 is
  possible, but there is no bonding evidence. Kept separate.

### tu_00208D40 (0x208D40-0x208EC0)

- func_00208D60 is called by tu_00208EC0's func_002096E0 (one way only) and by
  tu_00204B00.c; Stage.c calls func_00208D40. With tu_00208EC0 and tu_00209B20 it forms
  the stage draw passes (same SPR packet style, Stage.c's func_00196040 / 6080 / 6100 call
  tu_00208EC0 and tu_00209B20 functions interleaved). A join of these three rows (0x208D40-
  0x20A1F0) is plausible but has no hard evidence. Kept separate.

### tu_00208EC0 (0x208EC0-0x209B20)

- Owns the .data row 0x369150 and .rodata row 0x37BC00 (medium / low); calls tu_00208D40
  one way. See tu_00208D40.

### tu_00209B20 (0x209B20-0x20A1F0)

- GS register packets only; no calls into its neighbours, no data. See tu_00208D40.

### tu_0020A1F0 (0x20A1F0-0x20ABD0)

- **Calls both ways with tu_0020ABD0.c**: its functions call func_0020D840 / D890 / D930 /
  D990 / EC00 of tu_0020ABD0.c, and tu_0020ABD0.c's func_0020C650 calls its func_0020AA80
  (which also has callers in tu_00339C10 / tu_0033A180 / tu_0033A640 / tu_0033AAC0 /
  tu_0033B5C0). Same entry type (T20AE), same helpers (t20a_stop, t20a_state, the LCG,
  T20ABool). By the queue's criterion this row is probably the head of tu_0020ABD0.c
  (0x20A1F0-0x210220). The batch still wrote it as its own staging file (a harness agent
  may not touch src/); the join is for Fable to decide.

## What remains

- func_0020A1F0 (parked, 93.2%, register only).
- The boundary decision for tu_0020A1F0 (and the optional joins above).

## For the next review

- 30 / 31 MATCH; every row is ready for promotion as its own unit (five rows need no data
  ranges; tu_00208EC0's data stays extern).
- Decide tu_0020A1F0 + tu_0020ABD0 (calls both ways). If joined, the promotion merges types
  into tu_0020ABD0.c (T20AE gains f6C / f74, T20ALife gains f6 / f8).
- Candidate guide entries: the pack(4) unaligned u64 store, the comma-expression LCG, the
  `(u32)u8 >> 1` srl, and "0 / 1 ternary as branches needs opt_rebuildconditionals off".
