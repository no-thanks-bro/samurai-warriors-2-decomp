# Batch 186 - the hit-system rows after tu_0033F050, tu_003498E0 and tu_0033BAB0 from scratch (staging, harness only)

## Summary

- **tu_00341060** (`staging/tu_00341060.c`): **9 of 9 match** (0x341060-0x342260, 0x1200
  bytes) - the file map's four rows tu_00341060 (1 function), tu_003412E0 (3), tu_00341980
  (2) and tu_00341D40 (3) in one file, one section comment per row. The ground and the
  stage-cell side of the hit system: the ground height / normal under a point
  (func_00341060, func_00341520 with its attribute copies func_003412E0 / func_00341460),
  the cell list D_005F2C50 of a moving point (func_00342130 -> func_00341D40 /
  func_00341F40) and the side tests of tu_0033F050 run on it (func_00341980,
  func_00341AD0). Three VU0 forms vu0.h lacks are local helpers (`t341MinMaxVector`,
  `t341GrowRectXZ`, `t341FTOI0Vector`). 17 compile runs.
- **tu_003498E0** (`staging/tu_003498E0.c`): **1 of 3 match** (func_003498E0, 0x330), two
  parked high: func_00349C10 (0x430) at 97.4% and func_0034A040 (0x660) at 98.3%, both
  register numbering only (`staging/nonmatching/tu_003498E0/`). A rope of tu_001E2F60.c's
  link objects: a Verlet step with distance constraints, its GS strip, its Hermite layout.
- **tu_0033BAB0** (`staging/tu_0033BAB0.c`): **5 of 5 match** (0x33BAB0-0x33BE60, 0x3B0
  bytes) - one character kind's fight routine (dispatcher func_0033BDC0, the twin of
  tu_00241190.c's func_00241300). 2 compile runs.
- Total: 15 functions matched (0x18E0 bytes), 2 parked. The boundary answers (queue item
  186's question): **the four rows 0x341060-0x342260 are one source file**; whether
  tu_0033F050 belongs to the same file the data cannot tell (both readings build the same) -
  keep tu_0033F050.c separate; `.bss` D_005F2C50 (`unknown_005F2C50`) is this new unit's.
  tu_003498E0 is its own unit (not the tail of tu_00348540.c); tu_0033BAB0 is its own unit.
- `tools/loop_guards.py --unit` for every row: 0 guarded loops.

## Per-function table - tu_0033BAB0

| address | size | runs | result / what made it match |
|---|---|---|---|
| 0x33BAB0 | 0x90 | 1 | MATCH (state 2, then attack or `func_0024A700` stop / fallback) |
| 0x33BB40 | 0x100 | 1 | MATCH (three chances from `func_001F96F0`'s table) |
| 0x33BC40 | 0x60 | 1 | MATCH (`T33BBool has = e->f08 != NULL;` - the enum keeps the `sltu`) |
| 0x33BCA0 | 0x120 | 2 | MATCH - `if (c < 0.0f \|\| c * c < 0.5f) return;` (two separate `if`s: 92.8%) |
| 0x33BDC0 | 0xA0 | 1 | MATCH (switch e->f7C, compare chain as tu_00241190.c's twin) |

## Per-function table - tu_00341060

| address | size | runs | result / what made it match |
|---|---|---|---|
| 0x341060 | 0x280 | 4 | MATCH - the triangle sum with the fz term first (`T341_TRI`: `fz * q + (1 - fz) * p + fx * r + (1 - fx) * s - e`; `(1 - fz) * p` first: 73.6%) and in the diagonal branch `b = c[3]->f04;` before `a = c[0]->f04;` (93.7% the other way) |
| 0x3412E0 | 0x180 | 2 | MATCH - the texture index as `int t = c->f06` (a u16 local adds an `andi`); the strong slope push is 2000.0f (0x44FA), the weak 200.0f, two separate `vu0ScaleVectorXYZ` calls |
| 0x341460 | 0xC0 | 1 | MATCH |
| 0x341520 | 0x460 | 2 | MATCH - `int i = -1;` declared after x / z (it needs s0; declared first it got s2) |
| 0x341980 | 0x150 | 3 | MATCH - `T341Cell *e` declared after `n` / `i` and `for (e = D_005F2C50, n = 0; ...)` |
| 0x341AD0 | 0x270 | 4 | MATCH - `u8 b[2]` declared before `u8 a[2]` (stack 0x6C / 0x68), the start cell through the same x / z variables (`x = q->x; z = q->z;` then `(int)x / 5000`), and `5000.0f * (int)a[0]` (a bare u8 converts unsigned: `bltz` path) |
| 0x341D40 | 0x200 | 2 | MATCH - `u8 n = 0` declared after x / z |
| 0x341F40 | 0x1F0 | 2 | MATCH - the same |
| 0x342130 | 0x130 | 1 | MATCH (the three local VU0 helpers) |

## Per-function table - tu_003498E0

| address | size | runs | result / what made it match |
|---|---|---|---|
| 0x3498E0 | 0x330 | 2 | MATCH - stack order: `QVec v` declared before `QVec d` (the first declared local gets the higher slot) |
| 0x349C10 | 0x430 | 10 + pragma | PARKED 97.4%, register numbering (below) |
| 0x34A040 | 0x660 | 12 + pragma | PARKED 98.3%, FPU register numbering (below) |

## Parked

- **func_00349C10** (`staging/nonmatching/tu_003498E0/func_00349C10.c`): 7 bad of 266, 97.4%.
  Only the GIF tag store: the original has o->f1C in t0 and the packet pointer in a2, here
  swapped. The loop (clip test, fill of the rest of the packet, two vertices per point) and
  the DMA / VIF words match. The tag written in an inline `t349Gif(n)` took it from 92.5% to
  97.4%; the tried forms are in the file's header. One `pragma_variants.py` run (all 57): no
  change.
- **func_0034A040** (`staging/nonmatching/tu_003498E0/func_0034A040.c`): 7 bad of 408, 98.3%.
  Only the second loop's s (orig f7) and ds (orig f6) are swapped; the first loop matches.
  One `pragma_variants.py --set core` run: no change. Leads in the file's header.

## New idioms

1. *`if (a < 0.0f || a * a < k) return;`* (0x33BCA0): one `||` condition gives the
   original's `bc1t epilogue; ... bc1f body; nop; b epilogue` shape; two separate `if`s
   give two branches to the epilogue (92.8%).
2. *`.rodata` order of a file (scratch experiment, `scratch_b186/ro1.c` via `tools/od.sh`)*:
   MWCC emits **file-scope** const data in **declaration order** at the start of the
   object's `.rodata`, and a **function-local static const** right before its function (in
   function order). So `.rodata` items whose order is the reverse of their users' text order
   (D_00399550 / 560 / 570 used by 0x341D40 / 0x341980 / 0x3412E0) cannot come from separate
   files in link order nor from function-local statics: they are file-scope consts of one
   file, declared in address order.
3. *FPU sum of products*: the original's `mula (1-fz),p; madda fz,q; madda fx,r; madd
   (1-fx)*s` came from the source order `fz * q + (1 - fz) * p + fx * r + (1 - fx) * s`
   (written as the asm reads it, 73.6%; MWCC moves the first product pair).
4. *u8 to float*: `(f32)u8` (or `k * u8`) compiles to the unsigned conversion (`bltz`,
   `srl/andi/or`, `add.s` doubling); the original's `mtc1; cvt.s.w` is `(int)u8` first.
5. *A float constant loaded early* (0x34A040): the original loads 1.8f / 200.0f / -120.0f
   right after the vu0ApplyMatrix, before the copies that use other registers. A literal is
   loaded at its use; assigned to a local f32 (`k = -120.0f; mul = 1.8f; lim = 200.0f;`)
   right after that statement, the load stays there (89.5% -> 98.3% with the order k, mul,
   lim). The second half assigns only `k = 150.0f` (reassigning all three: 78.7%).
6. *A GIF tag in an inline* (0x349C10): `q[0] = n * 2 | 0x2026400000008000` in the function
   body numbers the 64-bit constant early and moves all header registers (23 bad); in a
   `static inline void t349Gif(int n)` the constant is numbered late (7 bad).
7. *`&m0->r[3]` vs `(u8 *)m0 + 0x30`* (0x34A040): the same address, but the matrix-pointer
   form numbers it later (90.7% -> 97.1%).
8. *A rope / max with a double evaluation*: `max(0, f(x))` where the original evaluates the
   VU0 distance twice is the macro `(0.0f > (x) ? 0.0f : (x))` around the vu0.h inline
   (the false path comes first in the code).
9. *A static inline holding vu0.h calls in a large function* is called, not inlined (known,
   guide §6); with statement-macro copies of the helpers it inlines but the code differs
   (0x34A040: 60-65%) - the original wrote that half out twice.
10. *Local VU0 helpers* (recipes for vu0.h, each matched in its function):
    `t341MinMaxVector(d, a, b)`: `lqc2 vf4,(a); lqc2 vf5,(b); vmini.xyzw vf6,vf4,vf5;
    vmax.xyzw vf7,vf4,vf5; sqc2 vf6,0(d); sqc2 vf7,0x10(d)` (0x342130);
    `t341GrowRectXZ(d, s, f)`: `mfc1 t1,f; lqc2 vf4,(s); qmtc2.ni t1,vf5; vsubx.xz vf4,vf4,vf5x;
    vaddx.yw vf4,vf4,vf5x; sqc2 vf4,(d)` (0x342130); `t341FTOI0Vector(d, a)`: `lqc2 vf1,(a);
    vftoi0.xyzw vf2,vf1; sqc2 vf2,(d)` (0x342130); `t349TransposeMatrix(d, s)`
    (sceVu0TransposeMatrix: lq t0..t3, pextlw / pextuw / pcpyld / pcpyud, sq; 0x349C10,
    parked file).

## Promotion list - tu_0033BAB0

- `config/units.csv` row, between `tu_00332E20` and `tu_0033BE60`:
  `tu_0033BAB0,c,0x33BAB0-0x33BE60,,,` (= the file map's row 346, no change to the map).
- Data: none (`--data` lists none; `rodata_range.py --staging`: no .rodata).
- Linkage: func_0033BAB0 / BB40 / BC40 / BCA0 are called only inside the row - static
  candidates (`tools/static_scan.py` after the promotion); func_0033BDC0 stays global
  (tu_0020ABD0.c's func_0020C430 calls it, declared there as `void func_0033BDC0(T20AE *e)`).
- Types: `T33BE` is the view of tu_0020ABD0.c's `T20AE` / tu_00241190.c's `T2411E` (the
  0xC0 battle entry, types.h `Obj4F5940`); the externs name their owners' types in comments.
  No header move needed.

## Unit boundary - tu_0033BAB0

- No data of its own; the five functions call each other and the kind library
  (tu_0020ABD0, tu_002413E0, tu_001F6F20). The only outside caller is func_0020C430
  (tu_0020ABD0) -> func_0033BDC0, as for the other kind files.
- The row before, tu_0033B5C0 (func_0033B5C0 / B6D0, called from func_0020CBF0), is another
  kind's code, and the row after, tu_0033BE60, is the board-game computer player (C since
  batch 181, unrelated). So the row 0x33BAB0-0x33BE60 is one file of its own, as the map has it.

## Promotion list - tu_00341060

- `config/units.csv` row, between `tu_0033F050` and `tu_00342260`:
  `tu_00341060,c,0x341060-0x342260,,,`
  (the text range joins the file map's rows 349-352 tu_00341060, tu_003412E0, tu_00341980 and
  tu_00341D40; join them in `config/file_map.csv` and set `config/functions.csv`'s tu_name of
  func_003412E0 / 341460 / 341520 / 341980 / 341AD0 / 341D40 / 341F40 / 342130 to
  tu_00341060, as batch 156 / 183 did; guide §9).
- Data: no .rodata / .bss from C (`rodata_range.py --staging`: none). The file's data stay
  externs in the shared asm sections: `.rodata` D_00399550 (cell size), D_00399560 (the four
  diagonal masks), D_00399570 (the eight slope normals) - rename the map's .rodata rows 617
  (tu_00341D40, 0x399550-0x399560) and 618 (tu_00341980, 0x399560-0x3995F0) to tu_00341060
  (or join them: 0x399550-0x3995F0); `.bss` D_005F2C50 (16 cells of 0x50) - rename the map's
  row 827 `unknown_005F2C50` (0x5F2C50-0x5F3150) to tu_00341060. (Defining them in C later
  needs the range 0x399550-0x3995F0 with the three items declared in that order at file scope,
  see idiom 2.)
- Linkage: func_003412E0 / func_00341460 are called only by func_00341520, func_00341D40 /
  func_00341F40 only by func_00342130 - static candidates (matched global). Global:
  func_00341060, func_00341520, func_00341AD0 (SecretsScene.c), func_00341980,
  func_00342130 (SecretsScene.c, StgTexture.c; declared in include/types.h with `SecHit *` -
  the staging file uses those declarations).
- Prototype / type differences to know (no conflict - separate units, same code):
  SecretsScene.c declares `float func_00341060(void *)` (here `f32 func_00341060(QVec *)`) and
  `void func_00341520(HitObj *)` (here `T341Pt *`, the same record: f4 / f5 bytes, f10
  height, f30 normal). This file declares Stage.c's func_001947A0 / func_00194800 /
  func_00194830 with its own views `T341Vtx` (Stage.c's `Cell`, 0x14) / `T341Blk` (`Blk`,
  0xC) and **`T341Tex *func_00194910(void)`** (Stage.c defines it `int`); StgTexture.c's
  `func_001FCB00(ObjNode *)` as `(void *)`. If a header ever declares these for both, Stage.c's
  return type of func_00194910 has to become a pointer. `T341Cell` is tu_00212E40.c's
  `T212Cell` (0x50) with the boxes typed `T212Box` (include/tu_00212E40.h).
- The local VU0 helpers (idiom 10) could move to vu0.h at the promotion (the real-build
  agent's choice; they are prefixed `t341` to avoid clashes).

## Unit boundary - tu_00341060

- **The four rows are one file.** Their `.rodata` items lie in the reverse order of their
  users' text order: D_00399550 (used by func_00341D40 / 41F40, the last row), D_00399560
  (func_00341980, the third row), D_00399570 (func_003412E0, the second row). MWCC emits a
  file's file-scope const data in declaration order and a function-local static right before
  its function (idiom 2), so in separate files linked in text order the items would lie in
  text order; one file with the three consts declared 550, 560, 570 gives exactly the map.
  tu_00341060 (func_00341060) has no data, but its code is func_00341520's height part
  line for line (the same cell triangle sums, the same raised-level calls) - same file.
  Static callees confirm the pairs (func_003412E0 / 341460 only for func_00341520,
  func_00341D40 / 341F40 only for func_00342130), and the `.bss` D_005F2C50 is written by
  func_00341D40 / 341F40 and read by func_00341980 (and tu_00212E40.c) - shared by three of
  the rows.
- **The owner of `.bss` 0x5F2C50-0x5F3150 is this file** (tu_00341060): D_005F2C50 is the
  list func_00342130 fills (func_00341D40 / 341F40 write it), func_00341980 runs the side
  tests on it, tu_00212E40.c reads its object lists. tu_0033BE60 never uses it (batch 181).
- **tu_0033F050 + this file as one file?** Not decidable from the data: tu_0033F050's
  `.rodata` 0x3994A0-0x399550 lies right before this file's 0x399550 and its text right
  before 0x341060, so "one file with tu_0033F050's consts declared first" and "two files in
  link order" give the same build. The code is related (func_00341980 / func_00341AD0 run
  tu_0033F050's tables D_00399520 / D_00399540 and set its SPR 0x710-0x71C block), but its
  tables are data, not calls, and neither side has a static callee of the other.
  Recommendation: keep tu_0033F050.c as it is (14/14 C) and promote tu_00341060 as its own
  unit; merging the two later is cheap if new evidence appears.

## Promotion list - tu_003498E0

- `config/units.csv` row, between `tu_00348540` and the next row:
  `tu_003498E0,c,0x3498E0-0x34A6A0,,,` (= the file map's row 358) with func_003498E0 in C and
  `INCLUDE_ASM` for func_00349C10 / func_0034A040 (parked) - or wait for the two (the main
  session's choice; one of three functions).
- Data: none from C. `.rodata` 0x3996B0-0x399714 (D_003996B0 / D_003996D0 the strip's
  corner offsets, D_003996F0 / D_00399700 the ropes' ends) is used only by the two parked
  functions; it stays in asm until they are C (then the range 0x3996B0-0x399714 would need
  all four items in C).
- Linkage: func_003498E0 global (tu_001E2F60.c's func_001E3900 / func_001E3970 call it, with
  `void func_003498E0(E2Obj *o)`); func_00349C10 global (tu_001E2F60.c), func_0034A040 global
  (tu_001E2F60's parked func_001E5D60 declares `void func_0034A040(E2Obj *a, E2Obj *b, void
  *m0, void *m1)`; the parked file here uses `T349Mat *m0, *m1` - same code, the matrix type
  is needed for `&m0->r[3]`, idiom 7).
- Types: `T349Obj` is tu_001E2F60.c's `E2Obj` (0x30) read with a `QVec f00` (gravity) in
  place of E2Obj's `f00` / `f04` / `f08` / `f0C`, and `u8 f2C` in E2Obj's `pad2C`. If the
  rope functions ever share a header with tu_001E2F60.c, E2Obj needs the QVec and f2C.

## Unit boundary - tu_003498E0

- **Its own file, not the tail of tu_00348540.c.** No shared data and no calls between them:
  tu_00348540 (with tu_00346AD0) is the weather layer drawn through VU1 microprogram packets
  (FLUSHA + UNPACK words), while these three functions are a rope / streamer of
  tu_001E2F60.c's link objects (E2Obj): a Verlet step with f24 distance-constraint passes
  and a hook (func_003498E0), a GS strip sent DIRECT (VIF 0x51 + a GIF tag, PRIM 0x4C) with
  its own clip test (func_00349C10), and a Hermite layout of two ropes between two matrices
  (func_0034A040). Their only callers are tu_001E2F60's func_001E3900 / func_001E3970 /
  func_001E5D60. Both families use the packet pointer SPR 0x158 and the camera D_0039C4C0 -
  common to every drawing unit, no evidence.
- `.rodata` 0x3996B0-0x399714 follows tu_00343F40's 0x399600-0x3996B0; tu_00346AD0 and
  tu_00348540 have no `.rodata`, so the data order does not separate them - the code does.
  The row after, tu_0034A6A0, is called from effect.c (unrelated). So the map's row
  0x3498E0-0x34A6A0 stays one unit.

## What remains

- tu_003498E0: func_00349C10 (97.4%) and func_0034A040 (98.3%), both register numbering -
  the leads are in their parked files. Batch 187 promotes the three staging files (with these
  two as asm).
- tu_00341060 and tu_0033BAB0: complete.

## For the next review

- **Boundary decision** (`NEEDS FABLE: yes - boundary`): merge the file map's four rows
  0x341060-0x342260 into one unit tu_00341060 (evidence above), name `.bss`
  `unknown_005F2C50` -> tu_00341060, keep tu_0033F050 separate (or merge - both build the
  same).
- The rodata-order experiment (idiom 2) is a general tool for boundary questions: reverse
  text order of `.rodata` across rows = one file with file-scope consts.
- Three VU0 forms (min/max box, grow-rect, FTOI0) and the transpose are local helpers now;
  vu0.h could take them at the promotion.
- Near the end of the batch `asm/` was missing for a while (the real-build agent's
  configure was rewriting it); the caller check of func_0033BDC0 was re-run once it was back.
