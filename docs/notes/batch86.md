# Batch 86: staging/MiniMap.c from scratch (harness only)

**Summary.** New staging file `staging/MiniMap.c` for the unit MiniMap.c. The file map's row
(0x218C10-0x21DAA0, 21 functions) is too narrow: the unit is **0x218550-0x21DBE0, 25 functions**
(section "Unit boundary"). **18 of 25 functions MATCH** in the harness (`mwcc_try.py --data`:
18/18, data OK; `tools/verify.sh staging/MiniMap.c`: PASS), checked against the header snapshot
`scratch_minimap/inc/` and again against the live `include/` (after batch 85's types.h change):
all 16 small functions but one (func_0021A820, parked 97.5%) and the two large ones func_0021C720
(0x400) and func_0021BF60 (0x450) - **0x2150 = 8,528 bytes** of the unit's 0x5690. Not attempted
(cap reached, ~26 small-function equivalents): func_00218550 (0x6C0), func_002191D0 (0x8D0),
func_00219F60 (0x500), func_0021ABF0 (0x410, the sibling of the parked one), func_0021B470
(0xAF0), func_0021CC70 (0xDE0). No pragmas, no static functions, no new data from C (only the
"MiniMap.c" literal). Files changed: `staging/MiniMap.c`,
`staging/nonmatching/MiniMap/func_0021A820.c`, this note. Scratch: `scratch_minimap/`.

The unit: the battle mini-map. Two map objects `MnMap` (0x290, D_0058DBA0[2], one per player;
map 1 is drawn when D_004E2F70 & 2) each own two GS packet buffers `MnBuf` (0xB550, allocated by
func_0021C720, double-buffered by the scratchpad word SPR 0x150; func_0021DB60 sends the current
one with func_00105040). A packet holds the map picture (`map`, a textured sprite over the
stage's map texture `tex`), up to 48 icons of the stage's object list (`list` / `n27E`, 12-byte
`MnObj` = types.h `StageHdrEnt`), five circle fans (`fan`), marker quads for `pt[12]` / `ent[8]`
(three growing squares per marker), a list of dynamic quads (`dyn`, f268 / f26C[b]) and scissor
set-ups. The view scrolls (fl.b3, func_0021A460) around the player position f260 / f264 with the
zoom f240 (1.0, 0.8 with two players, 2.4 / 10.0 in game modes 2 / 3).

## Per-function table

Runs = harness compiles that included the function (the first compile included all 13 drafts).

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x218C10 | 0x300 | 7 | the projection `mn_xyz` (two inline levels, vu0CopyVector copies; idioms 1-3); `int j = *(volatile u8 *)&m->n27E - i - 1;` (idiom 5); loop test `m->n27E > i` (`slt at`, idiom 4); `v.z / v.w` set once before the loop |
| 0x218F10 | 0x2C0 | 8 | `if (!(0.0f < r)) {zero arm, 10 explicit stores} else {fans}` (the compare is hoisted; the zero arm comes first); `vu0CopyVector(&v, c)` per point; vu0Micro20 for sin / cos; the `(f32)` cast of idiom 3 |
| 0x219AA0 | 0x230 | 3 | flags through `MnFlags *f = &m->fl;` (idiom 13); `f->b0 = on ? 1 : 0;` (`(on != 0)` swapped a1 / a2) |
| 0x219CD0 | 0x290 | 5 | loop: the mode read as `D_004DEAB0.f4310` and the index as a SIZED `D_004E2FA8` (both reloaded per iteration; idiom 10); quad pointer `MnQuad *q = &p->spr[*(volatile u8 *)&m->n27E - i - 1].q`; bits of map 0 as `D_0058DBA0[0x278 + (i >> 3)] & (u8)(1 << (i % 8))` (Field.c's form) |
| 0x21A460 | 0x3C0 | 8 | scroll window in the expression form `v.x = m->f258 - 500.0f * (40.0f * m->f240)` (no local; v escapes through the projection's vu0CopyVector, so both products are fused: idiom 1); `p.x` first, then `p.y` (FPR order); `QVec v, p;` (v also holds the four window bounds: one stack slot, as in the original) |
| 0x21B000 | 0x120 | 3 | one reassigned quad pointer `q = &p->q[0]; ...; q = &p->q[1];` (idiom 8); UV `(x << 4) \| 8` |
| 0x21B120 | 0x60 | 1 | first draft |
| 0x21B180 | 0xA0 | 2 | inner `for (j = 0; j < 3; j++) t[j] = 0;` keeps the outer 12 / 8 loops rolled (idiom 6) |
| 0x21B220 | 0x250 | 4 | `f32 s = 0.0f, t = 0.0f;` + `MN_ST(s, t)` (im_manager's GS_ST; idiom 7) |
| 0x21C3B0 | 0x370 | 5 | `MnSizes t = *(MnSizes *)D_00369870;` with `extern u32 D_00369870[21][2]` (4-byte block copy, idiom 9); `switch (D_004E2DC0[0]) {case 2; case 3; default}`; sizes as four separate stores with repeated expressions (idiom 15) |
| 0x21C720 | 0x400 | 12 | (large) `in = mn_info(st); f = &m->fl; f->b3 = 0;` with the SIZED D_004C7844 (idiom 10); a second flags pointer `g = &m->fl;` for the b4 .. b7 block, `f` for b0 / b3 and after the calls; mode block on `D_004DEAB0.f4310` (idiom 11) |
| 0x21BF60 | 0x450 | 7 | (large) switch as in 0x21C3B0 on `D_004DEAB0.f4310`; Field.c's table lookups; `if (!*(volatile u8 *)&m->n27E) return;` (early return: the epilogue order, idiom 14); `u64 *d = &p->spr[i].f10` after the floats, `q = &p->spr[i].q` before the vu0ScaleVector; CLAMP via the Sony macro form `MN_CLAMP` |
| 0x21CB20 | 0xA0 | 1 | first draft (`mn_info`) |
| 0x21CBC0 | 0xB0 | 3 | `m = &MN[0]; if (MN[0].tex) {... m ...}` then `m = &MN[1]; if (m->tex)` (idiom 16) |
| 0x21DA50 | 0x50 | 1 | first draft (`f32 dt` parameter, see promotion) |
| 0x21DAA0 | 0xC0 | 3 | block-local `int *n = m->f26C; n[SPR(int, 0x150)] = m->f268;` (idiom 17) |
| 0x21DB60 | 0x50 | 1 | first draft |
| 0x21DBB0 | 0x30 | 1 | first draft (MN[0] direct, MN[1] through `m`) |

## Parked

- **func_0021A820** (0x3D0): best **97.5%** (7 bad, 244 = 244 insns), 8 runs, ~35 spellings;
  `staging/nonmatching/MiniMap/func_0021A820.c` (header has the details). Everything is exact but
  the FPR colouring of the "far from the player" test (`r = 50 / f244; dx = e->x - f260; dy =
  e->y - f264; r * r <= dx * dx + dy * dy`): the original loads all five operands and computes
  both differences before `mula.s dy, dy`. Its sibling **func_0021ABF0** (0x410, same block, three
  kinds of marker colour) was not attempted: solve the block once for both.

## Unit boundary (the file map is wrong at both ends)

- **Start: 0x218550**, not 0x218C10. func_00218550 (0x6C0, VU0; file map: its own unit
  tu_00218550; called by tu_00196E60.c's func_00197620 as `func_00218550(void *)`) reads the map
  objects' f244 / f260 / f264 / f282 / the flag byte of both maps (D_0058DDE4, D_0058DE00,
  D_0058DE04, D_0058DE22 / 23, D_0058E0B3). The unit before, tu_00217F50 (0x217F50-0x218550), uses
  its own `.bss` 0x58D690-0x58D890 and `.data` 0x369490 / 0x369750 - a different unit.
- **End: 0x21DBE0**, not 0x21DAA0. func_0021DAA0 (dyn quads of the current buffer, then
  func_00105040 = send), func_0021DB60 (calls it for map 0 / map 1; StateBattle.c's
  func_001DA830 calls it) and func_0021DBB0 (clears tex and both buffer pointers of both maps;
  called by tu_00100240) are MiniMap functions; func_0021DBE0 (direction tables D_003772E0 /
  D_00377300, called by Field.c) uses no MiniMap data and starts the next unit.
- `.bss`: the map objects D_0058DBA0[2] = **0x58DBA0-0x58E0C0** (the file map's MiniMap row
  0x58DDE8-0x58E0C0 starts inside map 0; its tu_00217F50 row should end at 0x58DBA0).
- The staging file has placeholders for all 25 functions in address order (promote.py needs the
  skeleton of the 0x218550-0x21DBE0 row).

## Types and data decided up front

- `MnMap` (0x290): `tex` 0x000 (u64), `buf[2]` 0x008, `pt[12]` 0x010 / `ent[8]` 0x160 (`MnEnt`,
  0x1C: life n, timers t[3], x, y, kind; = sc_ctrl.c ScMapEnt), f240 zoom, f244 = f240 / 500,
  f248 / f24C map size, f250 / f254 screen position, f258 / f25C view centre, f260 / f264 player
  position, f268 / f26C[2] dyn-quad counts, `list` 0x274, `bits[6]` 0x278 (one per list entry;
  Field.c / ObjAction.c set them), `n27E`, f27F, f280 - f282, flag byte `fl` 0x283 (`MnFlags`:
  b0 on, b1 locked, b2 no camera focus (StatePreBattle.c), b3 scrolling, b4 zoomed, b5 set up,
  b6 / b7 game mode 2 / 3). Compile-time size checks for MnMap and MnBuf.
- `MnBuf` (0xB550): GIF tags + A+D pairs, `fan[5]` (`MnFan` 0x80), `spr[48]` + `map` (`MnSpr`
  0x70 = tag + A+D + `MnQuad`), `f18F0[32]`, `dyn[0x184]`, `f9C30[6]`, `f9E10`, `f9E60`,
  `ent[8][3]` 0x9EB0 (sc_ctrl.c's ScMapBuf.r at 0x9EE0 is its `.xyz0`), `fA630[8]`, `pt[12][3]`
  0xA8B0, a 0x70-byte primitive at 0xB3F0, `q[2]` 0xB4B0. `MnQuad` (0x50) = texture header
  (func_00105910) + RGBAQ / UV / XYZ2 / UV / XYZ2.
- The work block is reached through the cast view `#define MN ((MnMap *)D_0058DBA0)` (types.h
  keeps `u8 D_0058DBA0[]`; 15 units use it). A direct `extern MnMap D_0058DBA0[2]` view (tested
  with a rename) breaks func_00218F10 and func_00219CD0: keep the cast view.
- Data stays extern: `.data` D_003697E0 (u8 {w, h} per game-mode-2 stage), D_00369870 (u32
  {w, h} x 21: the original's initialised local array template, copied whole by func_0021C3B0);
  other units' tables D_0039B550 / D_0039BE40 / D_0039BE60 (.rodata), D_0036FF30 / D_00370030
  (.data) - declared exactly as in Field.c.

## New idioms (verified here; copy into the guide's §6)

1. **`lq / sq $a2` vector copies are vu0CopyVector, and they matter beyond the copy**: the
   projection (`mn_xyz`) copies the caller's vector with vu0CopyVector; the asm operand makes the
   caller's local escape, and only then does MWCC fuse `c - 500.0f * w` / `c + 500.0f * w` into
   two `adda.s; msub.s / madd.s` - with a plain struct copy (or by-value parameter) the local is
   scalarised and the shared product is CSE'd into one `mul.s` + `sub.s` / `add.s`
   (func_0021A460; od.sh: `g(&v)` vs no escape shows the same switch).
2. **Two nested static inlines with a vu0.h helper at depth 2 work in small functions** when the
   inner one takes a pointer: `mn_xyz(QVec *p) { QVec v; vu0CopyVector(&v, p); v.y = ...;
   return mn_scr(&v); }`, `mn_scr(QVec *s) { MnIVec i; QVec b; vu0CopyVector(&b, s); ...;
   vu0FTOI4Vector(&i, &b); i.z >>= 4; return SCE_GS_SET_XYZ(i.x, i.y, i.z); }`. (By-value
   parameters at depth 2 gave `jal vu0FTOI4Vector`.) The stack layout tells the nesting: all
   level-1 inline locals of every expansion lie above all level-2 locals; a block `{}` inside one
   inline instead interleaves them per expansion.
3. **`0.5f * (f32)(1.1666666f * v.y)`**: the cast changes which of the two hoisted constants is
   defined first (FPR order) and nothing else; all uncast spellings of the product gave the
   swapped pair in func_00218F10 (the other users match either way).
4. **Loop test `n > i` gives `slt at, i, n`**, `i < n` gives `slt <reg>` (func_00218C10;
   `!(i >= n)`, casts, `!=` do not).
5. **A count the original reads again at the top of the loop body** (MWCC reuses the loop test's
   load): read it there as `*(volatile u8 *)&m->n27E` (func_00218C10, func_00219CD0; in
   func_0021BF60 the early-return test before the loops).
6. **A nested constant loop keeps an outer constant-count loop rolled**: `for (i < 12) { ...;
   for (j = 0; j < 3; j++) e[i].t[j] = 0; ... }` gives the original's rolled 12- and 8-iteration
   loops (the inner one is unrolled); the flat seven stores were unrolled 8x. Same code as
   `#pragma opt_unroll_loops off`, without a pragma (func_0021B180).
7. **Two zero constants kept in two s-registers** (`daddu s1, zero, zero` and `daddu s2, zero,
   zero` in the prologue, then `dsll32; dsrl32` of each before every use): function-scope
   `f32 s = 0.0f, t = 0.0f;` read through im_manager's `GS_ST(s, t)` = `(u64)*(u32 *)&(s) |
   ((u64)*(u32 *)&(t) << 32)` inside a loop with calls. An inline taking 0.0f twice CSEs both into
   one register; integer locals fold to `sd zero` (func_0021B220).
8. **One pointer local reassigned gives explicit element bases**: `q = &p->q[0]; q->rgbaq = c;
   q = &p->q[1]; q->rgbaq = c; q->uv0 = ...` gives the original's `ori at, 0xB4B0; addu` /
   `ori at, 0xB500; addu`; direct `p->q[i].x` folds to `lui 1; sd -0x4B30(..)`, two separate
   pointers fold the one used once (func_0021B000).
9. **A local copied whole from a `.data` template with `lw / sw` pairs** (21 iterations of 8
   bytes): `T t = *(T *)D_x;` with `extern u32 D_x[21][2];` - a struct-typed extern (any member
   type) is copied with `lq / sq` (MWCC assumes 16-byte alignment). The original was an
   initialised local array (its template is D_x); this keeps `.data` in asm (func_0021C3B0).
10. **Sized vs incomplete arrays, and MWCC keeps the FIRST declaration**: a load from a sized
    array (or a struct member) is redone after each pointer store in a loop and stays ordered
    against pointer stores in the schedule; an incomplete array `extern T X[];` load is hoisted
    out of the loop and scheduled after a following store. A later `extern int X[4];` after
    types.h's `extern int X[];` compiles but changes nothing - rename the header's declaration
    while including it (`#define X X_types_h` / `#include` / `#undef X`, then the sized extern).
    Needed for D_004E2FA8 (func_00219CD0's loop) and D_004C7844 (func_0021C720: the table load
    before the flag-byte store).
11. **The game mode read as `D_004DEAB0.f4310` after stores** (switch in func_0021BF60, the mode
    block of func_0021C720; the plain `D_004E2DC0[0]` was not read again).
12. **`f->b0 = on ? 1 : 0;`** (func_00219AA0): `f->b0 = (on != 0);` gives the same instructions
    with the bool and the flag in swapped registers.
13. **A flag byte the original keeps as `m + 0x283` in its own register** = a pointer to a
    bitfield struct member, `MnFlags *f = &m->fl;` (the first access still folds to `0x283(m)`);
    two such pointers (f, g) when two registers hold it (func_0021C720).
14. **Early return vs if-block around the loops changes the epilogue**: `if (!n) return; for
    ...` gave the original's restore order `ld ra; lwc1 f23; lq s6; lwc1 f22; ...`; `if (n) {for
    ...}` gave `ld ra; lq s6; lwc1 f23; ...` with everything else equal (func_0021BF60).
15. **Four size stores** `MN[0].f248 = X; MN[0].f24C = Y; MN[1].f248 = X; MN[1].f24C = Y;` with
    X / Y written out each time (CSE'd) gave the original's schedule; chained `MN[1].f248 =
    MN[0].f248 = X` and locals stored both maps' first word too early (func_0021C3B0).
16. **`m = &MN[0]; if (MN[0].tex) { ... m->buf[i] ... }`**: the test folds into `ld %lo(D)` while
    `m` is formed in the delay slot (func_0021CBC0); `if (m->tex)` loads through m.
17. **A block-local pointer to an array member** `int *n = m->f26C; n[b] = x;` recomputes `b*4 +
    m` for the store (the original) where `m->f26C[b] = x` reused the loop test's address
    (func_0021DAA0).
18. A switch on cases 2 and 3 compiles `beq 3; beq 2; b default`, the bodies in source order
    (func_0021C3B0, func_0021BF60).

## Promotion list (for the real-build agent, batch 87)

1. `config/units.csv`, between `tu_002179F0,c,0x2179F0-0x217CC0,,,` and
   `im_main,c,0x223270-0x223410,0x37BE18-0x37BE30,,` - rodata range in before configure:
   `MiniMap,c,0x218550-0x21DBE0,0x37BD78-0x37BD90,,`
   (`tools/rodata_range.py --staging staging/MiniMap.c` prints this range: one item, "MiniMap.c"
   D_0037BD78, ok, used by func_0021C3B0 only; 0x37BD84-0x37BD90 are zero padding. The colour
   bytes D_0037BD6C .. D_0037BD73 belong to the asm func_0021B470 and stay outside the range.)
   This row also replaces the file map's tu_00218550 and tu_0021DAA0 units and the first 0x30
   bytes of tu_0021DBB0 (func_0021DBE0 stays a unit of its own). If the main session prefers the
   file map's 0x218C10-0x21DAA0, delete the placeholders of func_00218550 / 0x21DAA0 / 0x21DB60 /
   0x21DBB0 and the three C functions at the end first.
2. configure, `tools/dk.sh python3 tools/promote.py MiniMap` (7 placeholders, one PARKED; order =
   address order, 25 entries), then `mv staging/nonmatching/MiniMap/*.c nonmatching/MiniMap/`.
3. `--data`, `ninja`. Expected **+18 functions / 0x2150 = 8,528 bytes**, one more C unit. Not
   checked in a build. If the 10-byte literal leaves the section short, fall back to
   `extern char D_0037BD78[];` passed in func_0021C3B0 and no rodata range.
4. **Linkage**: callers outside the unit - func_00219AA0 (sc_ctrl.c, tu_00181470,
   tu_00343F40), func_0021CB20 / func_0021CBC0 / func_0021DA50 / func_0021DB60 (StateBattle.c;
   func_0021CBC0 also tu_001D5740), func_0021DBB0 (tu_00100240), func_00218550 (tu_00196E60.c).
   All others only in the unit, no address tables (.data holds only numbers). Everything is
   global in the staging file; no caller showed static-callee evidence (every caller sets its
   argument registers again). When the large callers (func_002191D0, func_00219F60,
   func_0021CC70, func_0021B470) become C, try `static` for their callees.
5. **Declarations / headers** (nothing in include/ changed in this batch):
   - The rename of types.h's `D_004C7844` and `D_004E2FA8` around `#include "types.h"` (top of
     the file) is required (idiom 10). Alternative for the main session: make both SIZED in
     types.h (`Info64 *D_004C7844[4]`, `int D_004E2FA8[4]`; > 8 bytes keeps lui addressing) and
     re-check every unit that uses them (DistantView, ObjAction, ScenePreBattle, SceneStageSel,
     Stage, StateBattle, StateDemo, StgTexture, sc_ctrl, Field, StatePreBattle, StatePostBattle,
     ScenePreBattle `pb_stage` ...) - not tried here.
   - **StateBattle.c** declares `void func_0021DA50(void)`; the definition takes `f32 dt`
     (passed on in f12 to func_0021CC70). StateBattle's func_001D9300(f32 dt) calls it with dt
     still in f12 (`jal func_0021DA50; mov.s f20, f12`), so `func_0021DA50(dt)` should give the
     same code there - check before moving the prototypes to a new `include/MiniMap.h`
     (`void func_0021CB20(int st)`, `void func_0021CBC0(void)`, `void func_0021DA50(f32 dt)`,
     `void func_0021DB60(void)`; tu_00196E60.c: `func_00218550(void *)`; the parked sc_ctrl file:
     `void func_00219AA0(int k, int on)` - same widths).
   - `u64 func_001077D0(void *, int, int, int, int, int, int)` is now declared in ModelManager.c
     and MiniMap.c (same type; owner tu_00106E30 asm) -> types.h.
   - The table externs D_0039B550 / D_0039BE40 / D_0039BE60 / D_0036FF30 / D_00370030 are now in
     Field.c and MiniMap.c with identical declarations -> types.h (owner unknown).
   - `MnObj` = types.h `StageHdrEnt` with its `pad0[8]` named (x0, y1, x1, y0, u0, v1, u1, v0):
     optional - name those bytes in StageHdrEnt and use it for `MnMap.list` (the casts in
     func_0021BF60 then go).
   - Unit-local and new: func_00105190 / func_001054E0 / func_00105E50 (u64 *), func_00105910
     (u64 *, u64 tex, int), func_00105040 (void *, u32, int) - tu_00105100 / tu_00104F90, asm,
     no other C user.
   - Names introduced (checked against include/ and src/: unused): `Mn*` types, `MN`, `MN_ST`,
     `MN_CLAMP`, `mn_dd`, `mn_ddm`, `mn_scr`, `mn_xyz`, `mn_info`, `MnBufSize` / `MnMapSize`.
   - Other units' views of the work block (sc_ctrl.c ScMap / ScMapBuf, ScenePreBattle.c
     PbRec290, StatePreBattle.c SpbPlF) could later share `MnMap` through a MiniMap.h - not
     needed for the promotion.
6. `file_map.csv` corrections: MiniMap .text 0x218550-0x21DBE0, .bss 0x58DBA0-0x58E0C0
   (tu_00217F50's .bss ends at 0x58DBA0), .rodata (C part) 0x37BD78-0x37BD90.

## What remains (7 functions, 0x3540 bytes)

- func_0021A820 (parked 97.5%) and func_0021ABF0 (0x410): the distance-test colouring, once.
- func_00219F60 (0x500): the zoomed (fl.b4) map view - ST words of float locals (in the b4 arm
  both `s` values are read before the `t` values: try two `u32` copies of the bits), scissor,
  `mn_xyz` twice (large function: check the depth-1 rule; write the projection as a macro if
  it is called), func_00218F10 / func_00218C10 calls.
- func_002191D0 (0x8D0): packet set-up for one buffer (projection 6x, scissor from
  func_00100F80 / func_00100F90, ST of `(256 - f24C) / 256` etc.).
- func_0021B470 (0xAF0): the big packet init (sibling of func_0021B220 - start from its loops;
  uses D_004E3070 / func_00107040 / func_00105B60 / func_001051B0).
- func_00218550 (0x6C0, VU0) and func_0021CC70 (0xDE0, the update with 14 calls).
- Suggested next group: func_00219F60 then func_002191D0 (both reuse mn_xyz and MN_ST).

## For the next review

- The file map's MiniMap row is wrong at both ends (section "Unit boundary"): the promotion row
  above uses 0x218550-0x21DBE0. The main session should confirm before batch 87.
- Decide the D_004C7844 / D_004E2FA8 question (local rename vs sized declarations in types.h).
- The "re-read the loop count" pattern needed `volatile` in three functions of this unit; there
  may be a better spelling (an inline that reads the count, a different loop form) - worth a
  small od.sh study, it may explain other parked loops.
- Tools: refs.py / funcasm.py returned "not found" / tracebacks while batch 85 regenerated asm/
  (the brief's warning holds; a re-run was fine). Nothing else went wrong.
