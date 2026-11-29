# Batch 82: staging/Weapon.c from scratch (harness only)

**Summary.** New staging file `staging/Weapon.c` for the unit Weapon.c (0x16BDA0-0x16E910, 23
functions). **22 of 23 functions MATCH** in the harness (`mwcc_try.py --data`: 22/22, data OK),
checked against the header snapshot `scratch_weapon/inc/` and again against the live `include/`
(after batch 81's commit ed09f85): all 20 small functions (< 0x400) and the two large ones
func_0016D330 (0x560) and func_0016DCC0 (0xC50) - 0x2010 bytes of the unit's 0x2B70. Not attempted:
func_0016C7B0 (0xB60; session cap reached: 20 small + 2 large = 28 of ~30). Nothing parked, no
pragmas, two `static` functions. No file outside `staging/Weapon.c` and this note changed.

The unit: character weapons. A weapon object `Wp` (0x70) owns a model instance (ModelManager's
ModelInst or ModelInst2) and up to four blade records `WpRec` (0xB0) from the pool
D_0047D000[0xA0]; each blade has a start point and tip offset (from LINKDATA 1/0x150), the matrix
it is transformed with (a bone matrix of the model, func_0014FBE0), this and the previous frame's
transformed base / tip, and a trail object (tu_00210B60). LINKDATA 1/0x14F holds per kind 2 x 4
model ids; D_00483E00[0x85] marks which kinds' models are loaded.

## Per-function table

Runs = harness compiles that included the function (the first one compiled all 21 drafts).

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x16BDA0 | 0x150 | 2 | `for (r = D_0047D000, i = 0; ...)` (with `i = 0, r = D` the `daddu s1, zero` lands before the lui/addiu - guide §6 "Loop forms"); the 0x85-byte clear as a static inline shared with 0x16BF20 |
| 0x16BEF0 | 0x30 | 1 | first draft |
| 0x16BF20 | 0x80 | 1 | `for (i = 0; i < 0x85; i++) D_00483E00[i] = 0;` (MWCC's own 8x unroll + 5 remainder) |
| 0x16BFA0 | 0x10 | 1 | first draft |
| 0x16BFB0 | 0x40 | 1 | one return at the end (`s = ...; else s = NULL; return s;`), `u32` index vs the `u32` count |
| 0x16BFF0 | 0xB0 | 1 | first draft (2 x 4 loop over `t->e[i][j].id`, MWCC's IVs) |
| 0x16C0A0 | 0xD0 | 1 | first draft; `D_00483E00[k] = 1; return 1;` share the `li v0, 1` |
| 0x16C170 | 0x20 | 1 | first draft |
| 0x16C190 | 0x20 | 1 | first draft |
| 0x16C1B0 | 0xA0 | 1 | first draft, **static** (VU0: vu0AddVector, four vu0CopyVector) |
| 0x16C250 | 0x1D0 | 3 | **static**; the stack vector stored as w, x, y, z (24 store orders tried, one matched); `x *= b; x += c; x *= d;` (no contraction); the second `/w` test reads cur[0].w again (the original's) |
| 0x16C420 | 0x190 | 3 | `if (!(r2 < dist(p, a)) \|\| !(r2 < dist(p, b))) return 1;` (one shared `li v0, 1` block after both tests); **dx assigned before dy** gives the original's dy-first loads (see idiom 2); new VU0 block `wp_Distance2XY` |
| 0x16C5B0 | 0x200 | 6 | `int ret = 0;` + one `return ret;`, the tests as one `&&` chain and an `else if (0.0f == (dy = ...))` chain; **x2 / y2 written as the expressions `r->x + r->z`**, not locals (locals: same instructions, other FPRs, 54.7%) |
| 0x16D310 | 0x20 | 1 | first draft |
| 0x16D330 | 0x560 | 7 | template; **the count chain spelled `k - (u32)lo` while the test chain is `(u32)(k - lo)`** (idiom 1); `w->mdl.a = a = func_001C5A30();` (store from v0 in the delay slot) |
| 0x16D890 | 0xB0 | 1 | first draft (`u32 i` loops) |
| 0x16D940 | 0x1A0 | 1 | first draft (bitfield clears; `int i` loops) |
| 0x16DAE0 | 0x70 | 1 | first draft; `x *= r->f64;` before the add (no madd); SPR vector `(void *)0x70000030` |
| 0x16DB50 | 0x70 | 1 | first draft |
| 0x16DBC0 | 0x20 | 1 | first draft |
| 0x16DBE0 | 0x0E0 | 2 | `(u32)(k - 0x30) <= 7` (`sltiu at`; `< 8` gives `sltiu v1`) - the WP_IN macro |
| 0x16DCC0 | 0xC50 | 10 | template; cur->old copy as a **macro** (idiom 4); count via the inline `wp_n58` (fixed the no-update arm's s-registers); **block-local `WpRec *q = w->r58[i];`** in the 0x64/0x68 update loop (fixed a swapped s3/s4 pair; idiom 5); declaration order of the function's locals did not matter (6 orders, same code) |

## Types and data decided up front

- `Wp` (0x70): matrix `m[4]` 0x00, `mdl` 0x44 (union ModelInst * / ModelInst2 *), `kind` 0x48 (u8;
  index of both LINKDATA tables and of D_00515060), `f49` 0x49 (copied to ModelInst + 0x165), a
  bitfield byte 0x4C (b0 set up, b1, **big** = mdl is a ModelInst2, **two** = second r50 blade,
  **skip** = no blades, **b5** = copy cur to old on the next update, b6, b7), 0x4D bit 0 **trail**,
  `r50[2]` 0x50, `r58[2]` 0x58, `f68` / `f6C` 0x68 / 0x6C (func_0016DCC0's float parameters). Owner
  of the objects: tu_00151020 / tu_00164C10 / tu_002EC250 / tu_001652F0 (asm callers), inside their
  character objects.
- `WpRec` (0xB0): `p` 0x00 (w = 1), `d` 0x10 (w = 0), `cur[2]` 0x20, `old[2]` 0x40, bits 0x60 (used,
  b1, b2), `f64` 0x64 (length scale), `f68` trail 0x68, `m[4]` 0x70.
- `WpSeg` (0x18, six floats), `WpSegs` (0x30, two segments; D_0039C498[], count D_0039C49C =
  size / 0x30), `WpMdl` (0x20; ids at 3 + 8i + 2j, 0xFF = none; D_0039C494[]), `WpTrail` (only
  the points at 0x20 / 0x30 known).
- All data stays extern: `.sbss` D_0039C494 / D_0039C498 / `u32` D_0039C49C; `.bss` D_0047D000[0xA0],
  D_00483E00[0x85], D_0047CFE0 (a WpSeg); ModelManager's `Model D_00515060[0xCE]`.

## Promotion list (for the real-build agent)

1. `config/units.csv`, between `tu_00161620,c,0x161620-0x164810,,,` and
   `tu_0016E9E0,c,0x16E9E0-0x16F7D0,,,`, rodata range in before configure:
   `Weapon,c,0x16BDA0-0x16E910,0x376F08-0x376F18,,`
   The range holds one item, "Weapon.c" D_00376F08 (9 bytes + pad; refs.py: only func_0016BDA0;
   `tools/rodata_range.py --staging staging/Weapon.c` prints exactly this range, item `ok`). The
   file map's end 0x376F40 is wrong: 0x376F18 is libpad's "libpad: Module version mismatch ".
   If the 9-byte literal leaves the build short, the fallback is `extern char D_00376F08[];`
   passed instead of the literal (same code) and no rodata range. Not checked in a build.
2. configure, `tools/dk.sh python3 tools/promote.py Weapon` (1 placeholder: `/* func_0016C7B0: asm */`;
   function order = address order, 23 entries). No parked files (no `staging/nonmatching/Weapon/`).
3. `--data`, `ninja`. Expected +22 functions / 0x2010 = 8,208 bytes, one more C unit.
4. **Linkage** (refs.py, re-run after the asm regeneration): called from other units -
   0x16BDA0 / 0x16BEF0 / 0x16BF20 (MotionManager), 0x16BFA0 (tu_00164C10, tu_002EC250, tu_001E2F60),
   0x16BFF0 / 0x16C0A0 (SceneTitle.c), 0x16C170 (tu_001F6F20), 0x16C7B0 (tu_00167600, Bullet.c),
   0x16D310 (tu_00164810, tu_002EC250), 0x16D330 (tu_00164C10, tu_002EC250), 0x16D940 (tu_00151020,
   tu_00164C10, tu_001652F0, tu_002EC250), 0x16DAE0 / 0x16DCC0 (tu_00167600). Only in-unit callers:
   0x16BFB0, 0x16C190, 0x16C1B0, 0x16C250, 0x16C420, 0x16C5B0, 0x16D890, 0x16DB50, 0x16DBC0,
   0x16DBE0. **`static`: func_0016C1B0 and func_0016C250** (required: func_0016D330 keeps t0 / t1 /
   a1 / v0 across func_0016C1B0, func_0016DCC0 keeps v0 / a0 / f13 / t2-t4 / f14 / f15 across
   func_0016C250). Every other function is global.
5. Headers / shared declarations (nothing in include/ changed in this batch):
   - **SceneTitle.c** declares `void func_0016BFF0(int a, int w)` / `void func_0016C0A0(int a, int b,
     int w)`; the definitions return `int` (0 / 1). SceneTitle ignores the results, so a new
     `include/Weapon.h` with the `int` versions changes no code there (re-check SceneTitle.c).
     **MotionManager.c** has `void func_0016BEF0(void)` / `void func_0016BF20(void)` (same types),
     **Bullet.c** `extern int func_0016C7B0(Five *, BulletVec *, int, f32, f32)` (still asm) -
     candidates for the same header.
   - **ModelManager.c** functions / data this unit uses with ModelManager.c's own types (second C
     user -> `include/ModelManager.h`): `int func_001C50C0(int i, int wait)`, `int
     func_001C5200(int i, int fmt, int area)`, `ModelInst *func_001C5A30(void)`, `ModelInst2
     *func_001C5A80(void)`, `extern Model D_00515060[MDL_NUM_SLOTS]` (0xCE; ModelManager.h would need
     model.h for Model).
   - **model.h** (tu_00147B30, asm functions): `void func_001499F0(ModelInst2 *, Model *, int)` (new),
     `func_0014FBE0` - this unit needs `QVec *func_0014FBE0(void *mdl, u8 k)` (the callee has `andi
     a1, 0xFF`; the callers here mask `i + 2`), **effect.c has a local `void *func_0014FBE0(int a,
     int k)`** - with `u8 k` effect.c's caller must be re-checked (it passes a byte field).
     ModelInst: the byte at 0x165 (written here as `pad164[1]`; model.h says func_0014FD40 reads it) ->
     `u8 f165`; ModelInst2: the int at 0x1E8 (here `WP_I2_1E8(m)` over `pad`) -> `int f1E8`.
   - **vu0.h**: the new block `wp_Distance2XY` (= vu0Distance2XZ with y for z: `vmuly.x vf6, vf31,
     vf3y` ... `vmaddy.x vf4, vf6, vf3y`) -> `vu0Distance2XY` (exact in func_0016C420, three times).
   - tu_00210B60 (asm): `void func_002111B0(WpTrail *)`, `void func_00211270(WpTrail *, QVec *m, int)`
     stay local.
   - Names introduced (checked against include/, src/: unused): `Wp`, `WpRec`, `WpSeg`, `WpSegs`,
     `WpMdl`, `WpTrail`, `WP_IN`, `WP_INU`, `WP_I2_1E8`, `WP_MAX`, `WP_MIN`, `WP_KEEP`,
     `wp_clr_flags`, `wp_alloc`, `wp_n58`, `wp_Distance2XY`.

## New idioms (verified here; copy into the guide's §6)

1. **Two spellings of one range test stop a CSE** (func_0016D330): the original recomputes `k -
   0x3C` in a second if-chain right after a first chain computed it. With one spelling in both
   chains MWCC reuses the first result (one instruction short, the loop label then needs a pad nop:
   93%). `(u32)(k - lo) <= hi - lo` (signed subtraction, cast) in the test chain and `k - (u32)lo <=
   hi - lo` (unsigned subtraction) in the count chain are not merged: MATCH. Also not merging:
   `(u32)k - lo` (but it adds an `andi 0xFF` re-mask of the u8 member). Inlines taking `k` as a
   parameter do not stop the CSE (the parameter is propagated first).
2. **Two independent multi-use float locals: the later statement's chain is issued first**
   (func_0016C420): `dx = b->x - a->x; dy = b->y - a->y;` gives the original's dy-first loads and
   registers; `dy = ...; dx = ...;` gives dx first (81.8%). A volatile pin or a two-definition local
   did not help here - try the swapped statement order first for such pairs.
3. **Float tests with one `return` at the end** (func_0016C5B0): `int ret = 0;` and nested / `&&`
   tests with `ret = 1;` give the original's `bc1t end` straight to the shared `jr ra` (each early
   `return 0;` became `bc1f; b end; daddu v0, 0`, 16 instructions more); an assignment inside the
   `else if (0.0f == (dy = b->y - a->y))` keeps the order. Repeated `r->x + r->z` expressions instead
   of `x2` / `y2` locals changed only the FPR colouring - and matched.
4. **A copy loop as a static inline forms its addresses in the other order** (func_0016DCC0): `static
   inline void keep(WpRec *r) { int i; for (...) vu0CopyVector(&r->old[i], &r->cur[i]); }` computes
   src (0x20) before dst (0x40); the same loop in the function body or as a block macro `{ int k;
   for (k ...) vu0CopyVector(&(r)->old[k], &(r)->cur[k]); }` computes dst first like the original
   (seven loops fixed at once). func_0016C250's loop of the same shape (u32 counter, in the body)
   matched directly.
5. **A block-local pointer declared with an initializer fixed a swapped s-register pair**
   (func_0016DCC0): in one loop the original's count was in s3 and the blade pointer in s4, ours the
   other way round with the function-scope `r`; `WpRec *q = w->r58[i];` declared in that loop body
   gave the original. Declaration order of the function's locals (6 orders) changed nothing.
6. **`p->m = a = f();`** (chained) stores the call result from v0 in the branch delay slot (`bnez s5;
   sw v0, ..`), `a = f(); p->m = a;` stores from the s-register copy.
7. **Static callee evidence from the callers** (guide §6 "Static callee keeps registers"):
   func_0016D330 keeps loop IVs in t0 / t1 / a1 and v0 across `jal func_0016C1B0`; func_0016DCC0 keeps
   the bone matrix in v0, a0 and the length in f13 across `jal func_0016C250` (then `jal
   func_0016DB50; mov.s f12, f13` with no a0 set-up). Both callees static and defined above: MATCH.
8. A 1-bit bitfield set to 0 compiles as `andi rX, zero, 1; sll rX, n` (not folded) and set to 1
   as `daddiu rX, zero, 1` - natural `x.b = 0;` / `x.b = 1;`; an `int` parameter stored into an
   `s8 : 1` field is sign-extended (`dsll32 24; dsra32 24`) before the `andi 1`.

## What remains (1 function, 0xB60 bytes)

- **func_0016C7B0** (0xB60, FPU; callers tu_00167600 0x16A740 and Bullet.c 0x1B4BD0, which declares
  `int func_0016C7B0(Five *, BulletVec *, int, f32, f32)`): a segment / box hit test in three
  projections. Per projection it builds a 2-D rect on the stack (point -/+ the float parameters) and
  five 2-D points from the five QVecs, calls func_0016C5B0(rect, &pt[i], &pt[i + 1]) for i = 0..3
  (`u32` loop, the result tested after the loop with `sltiu v1, 4`), and if none hits tests the
  bounding box of the points with deeply nested MAX / MIN macro expansions (96 float compares in
  total), finally func_0016C420. Suggested as a template next: the func_0016C5B0 macros WP_MAX /
  WP_MIN (`(a) > (b) ? ...`) nested three deep reproduce the double evaluation; func_0016C420 /
  func_0016C5B0 are already C, so the unit would be complete.

## For the next review

- The file map is wrong at two places for this unit: `.rodata` ends at 0x376F18 (not 0x376F40), and
  D_0047CFE0 (0x47CFE0, inside tu_0016B970's `.bss` row 0x47C0E0-0x47D000) is used only by
  Weapon's func_0016D330 - Weapon's `.bss` probably starts at 0x47CFE0.
- refs.py returned "0 functions" for eight Weapon functions at the start (batch 81's configure was
  regenerating asm/ - one call crashed with a traceback); a re-run gave the real users. The brief's
  warning holds; nothing else went wrong with the tools.
- The real-build agent will need `include/Weapon.h` + ModelManager.h / model.h moves (list above)
  and the vu0.h helper; the func_0014FBE0 width conflict with effect.c is the only real type
  question.
