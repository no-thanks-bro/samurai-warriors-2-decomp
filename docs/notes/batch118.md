# Batch 118 (harness only): tu_00300360's front, 0x3003E0-0x301FC0

Queue item 118. Staging file `staging/tu_00300360.c`, parked file in
`staging/nonmatching/tu_00300360/`.

## Summary

- **22 / 23 functions MATCH** in the harness (0x19B0 of the front's 0x1BE0 bytes of asm), checked
  against the live `include/` (no `-I`), `--data` clean (every float constant is a `lui`, no
  .rodata is emitted). **1 parked**: func_00301530 (0x230, 92.0%, FP register numbering only).
- The front is a small rigid-body library (header comment of the staging file): quaternion /
  matrix functions (0x300590, 0x3006E0, 0x3008A0, 0x300980, 0x301FC0), the physics body
  `T305Phys` with cached mass / inertia / inverse inertia (0x300C80-0x300E50), the impulse factor
  (0x300B80), the contact response (0x300F80), one step (0x3013E0), gravity (0x301510), the ground
  contact (0x301530) and its impact effect (0x3003E0), stop / apply an impulse (0x301760 /
  0x301810), and the shape callbacks of the two .rodata tables D_003981B0 (a box: 0x301AA0,
  0x301B30, 0x301B80, 0x301C40) and D_003981A0 (round shapes: 0x301E50, 0x301EA0, 0x301F00,
  0x305AE0); 0x301D80 is the distance of a point to a box.
- `T305Phys` gets its members 0x000-0x10F (m00 rotation, m40 transpose, f80 shape inertia, m90
  world inertia, mD0 its inverse) and `f128` becomes the f32 mass; `T305Gnd` gets the byte f04
  (the ground kind). Checked on a scratch copy of `src/tu_00300360.c` with these changes:
  173 / 173 functions still MATCH, `--data` clean (the 16-byte alignment of the Mat members does
  not move the stack locals of func_003069D0 / func_00308B80).

## Unit boundary (agent_brief §5)

The start 0x300360 from the file map is right: the last functions of tu_002F9D10 use only that
unit's data (.rodata up to 0x38FA28, .data 0x36DCC0-0x36DD90, .bss 0x5E79A0 / 0x5E7B9C, .sdata
0x39C26x-0x39C286), there are no calls either way across 0x300360, tu_002F9D10's .rodata row
ends at 0x398070, and the front's first data item is D_00398070 (used by 0x3003E0).

## Per-function table

Run counts before the context compaction of this session are approximate (~).

| address | size | runs | what made it match |
|---|---|---|---|
| 3003E0 | 0x100 | ~3 | `i--` after the level loop; `if (D_0039C4A4 != 0 \|\| !func_0024FA50()) return;` (the `\|\|` chain keeps `bnez v0 -> store; b epilogue`; two separate ifs give `beqz`) |
| 300590 | 0x150 | ~8 | the straight-line block is a 3-iteration loop MWCC unrolls (below); `f32 t2[4], t1[4], t0[4]` instead of `f32 t[3][4]` (below); u32 i, j, k |
| 3006E0 | 0x1C0 | ~4 | the same two levers; the second loop writes a and b |
| 3008A0 | 0xE0 | ~3 | `T301_MICRO20(x, s, c)` statement macro instead of the vu0Micro20 inline (below) |
| 300980 | 0x1C0 | ~3 | `s = vu0Sqrt(t); s = 0.5f / s;` (reused s: register order of &q and the 0.5f constant) |
| 300B80 | 0x100 | ~2 | `f32 im;` declared before `f32 one = 1.0f;` |
| 300C80 | 0x60 | 1 | draft (t302_max, `c->f12C & 1` cache) |
| 300CE0 | 0x50 | 1 | draft |
| 300D30 | 0x120 | 1 | draft (vu0UnitMatrix, vu0MulMatrix with m40 / m00) |
| 300E50 | 0x130 | 1 | draft |
| 300F80 | 0x460 | ~3 | `f32 fn;` declared before `f32 idt;` |
| 3013E0 | 0x130 | ~3 | `len = sq.x + sq.y + sq.z + sq.w; len = vu0Sqrt(len);` (the sum in the same variable) |
| 301510 | 0x20 | 1 | draft |
| 301530 | 0x230 | 6 | PARKED 92.0% |
| 301760 | 0xB0 | 1 | draft |
| 301810 | 0x220 | ~2 | `&c->pos[2]` / `&c->pos[3]` written out each time; 7500000.0f, 376.99112f |
| 301B80 | 0xC0 | 1 | draft (`/ 0.3f`) |
| 301C40 | 0x140 | 1 | draft (`(&ln.x)[i]` loop, u32 i) |
| 301D80 | 0xD0 | 1 | draft (fabsf_ee) |
| 301E50 | 0x50 | 1 | draft |
| 301EA0 | 0x60 | 2 | the constant `33.510323f` (0x42060A92 = 32/3 * pi; `33.51032f` is one ulp lower) |
| 301F00 | 0xC0 | 1 | draft (`0.2f *`) |
| 301FC0 | 0x240 | ~12 | `f32 r[4][4]`, `f32 q[4]`, u32 i / j / k; T301_MICRO20; no named w2 (`2.0f * q[3] * q[i]`, below); `f32 t2[4], t1[4], t0[4]` |

## Parked

- **func_00301530** (92.0%, 11 bad, FP register numbering only): the original keeps vn in f23,
  d in f22, dt (the parameter's copy) in f21 and dep (fn[3]'s result) in f20; ours keeps dt in
  f20 and vn in f21 whatever the declaration order (dep / d swap with it). 43 -> 11 bad came from
  computing the energy `e = vn * (vn * func_00300C80(c));` right after `d -= dep;` (the original
  calls func_00300C80 before the vector adds). Tried: every order of dep / d / vn / e, e or vn in
  the if blocks, vn reused for the energy, dep first used for pl.w, `d = ...; d -= pl.w;`.

## New idioms (for the guide)

1. **A short loop MWCC unrolls**: the quaternion -> matrix block of 0x300590 / 0x3006E0 looks
   straight-line (x2, w2, xx, xy, wx, z2, ...), but it is
   `for (i = 0; i < 3; i++) { t2[i] = 2.0f * (&q->x)[i] * (&q->x)[i]; t1[i] = 2.0f * q->w * (&q->x)[i]; t0[i] = 2.0f * (&q->x)[i] * (&q->x)[(i + 1) % 3]; }`
   fully unrolled. Written straight-line, the block itself matched (with no named x2 / w2) but
   the integer registers of the next loop were rotated by one (its counter i got the first
   register instead of the last); with the unrolled loop i is a later web and everything fits.
   In 0x301FC0 the same loop over a local array (its address goes into VU0 asm) stays a loop.
2. **Separate arrays instead of a 2-D array**: `f32 t2[4]; f32 t1[4]; f32 t0[4];` (declared in
   this order, so t0 is lowest) instead of `f32 t[3][4]`. The original reads `t2[j]` / `t1[j]` as
   0x40 / 0x30(sp + j*4) and builds `&t0[k]` separately; with `t[3][4]` MWCC first builds
   `&t[0][j]` (`addiu tX, tY, 0x20`) and reads at 0x20 / 0x10 from it. Also fixed 0x301FC0's last
   FPR swap.
3. **A loop invariant left to the compiler is numbered last**: `t1[i] = 2.0f * q[3] * q[i];`
   instead of a named `w2 = 2.0f * q[3];` before the loop; the hoisted 2*q[3] takes the lowest
   free FPR (0x301FC0, 9 -> 2 bad).
4. **Reusing a variable for an intermediate** makes the later web the batch-96 rule wants:
   `len = sum; len = vu0Sqrt(len);` (0x3013E0), `s = vu0Sqrt(t); s = 0.5f / s;` (0x300980).
5. **Check float literals by their bits**: `33.51032f` is 0x42060A91, the original 0x42060A92
   is `33.510323f` (= 32/3 * pi in f32).
6. **vu0Micro20 as a statement macro**: through the inline the two outputs (sin in vf1.x, cos in
   vf2.x) come back in each other's FPR; the macro `T301_MICRO20(x, s, c)` (the same asm with
   `"=f"(s), "=f"(c) : "f"(x)`) matched 0x3008A0 and 0x301FC0. Candidate for vu0.h.
7. Declaration order still moves FPR pairs here: 0x300B80 (`im` before `one`), 0x300F80 (`fn`
   before `idt`). The `||` chain of early returns (batch 116) again in 0x3003E0.

## Promotion list

No config change: the unit is already in the build as `src/tu_00300360.c`.

1. **Types** (src, near line 293): in `T305Phys` replace `u8 pad000[0x110];` with
   `Mat m00; Mat m40; QVec f80; Mat m90; Mat mD0;` (comments as in the staging file) and
   `int f128;` with `f32 f128;`; in `T305Gnd` replace `u8 pad04[0xC];` with
   `u8 f04; u8 pad05[0xB];`. Mat is defined at src line 56, above. Then in func_00308B80
   (line ~3163) `c.pad000 + 0x40` becomes `&c.m40` (pad000 is gone). Add the callback typedefs
   `T301Mass`, `T301Inertia`, `T301Contact` after T305Phys.
2. **Data / other units** (above line 628): `extern f32 D_00398070[];`,
   `extern int D_00398080[][3];`, `extern int D_0039C4A4;`, `int func_0024FA50(void);`
   (func_001FA780 is declared at line 524; func_001CE720 comes from effect.h, D_004E2F70 from
   types.h, SPR from macros.h).
3. **Forward prototypes** (the front calls them before their definitions):
   `f32 func_00300C80(T305Phys *c); Mat *func_00300E50(T305Phys *c); void func_00301810(T305Phys *c, QVec *r, QVec *imp);`.
   The src prototypes of 0x3008A0, 0x300590, 0x3006E0, 0x3013E0, 0x301510, 0x301530, 0x301FC0
   (lines 517-535) already agree with the definitions.
4. **Helpers**: move `t302_min` / `t302_max` (src line ~1309-1320) up beside `fabsf_ee`
   (line ~598): 0x300C80 and 0x301E50 use t302_max. Put the `T301_MICRO20` macro there too
   (or into vu0.h at the review).
5. **Functions**: replace 22 INCLUDE_ASM lines (src lines 628, 645, 647, 649, 651, 660, 662, 664,
   666, 668, 670, 672, 674, 678, 680, 705, 707, 709, 711, 713, 715, 717) with the staging
   definitions, in address order; the C functions between them (func_003004E0, func_00300B40,
   func_00301A30, func_00301AA0, func_00301B30) stay where they are. **func_00301530 stays
   INCLUDE_ASM** (line 676); its parked file goes to `nonmatching/tu_00300360/func_00301530.c`.
6. Drop the staging file's copies (Vec, Mat, T305Box, the T305Phys / T305Gnd definitions,
   SPR_C0, fabsf_ee, t302_max, the func_001FA780 / func_003004E0 / func_00300B40 prototypes).
7. **Linkage**: all 22 global. Most are called from other units (tu_00332E20, tu_0024EDC0,
   tu_00332500) or sit in the .rodata tables (0x301B80, 0x301C40, 0x301E50, 0x301EA0,
   0x301F00); the internal ones (0x300C80, 0x300CE0, 0x300D30, 0x300E50, 0x300F80, 0x300B80,
   0x301FC0) show no sign of static.

## What remains

- func_00301530 (parked, 92.0%). The rest of the unit's asm is outside this item (func_003037D0,
  func_00306150, func_00309C20, func_0030A990, func_0030AFA0 are parked in
  `nonmatching/tu_00300360/`).

## For the next review

- `T301_MICRO20` as a vu0.h macro (the inline vu0Micro20 swaps its outputs' FPRs).
- Idioms 1-3 (unrolled short loop, separate arrays, loop invariant left to the compiler) may
  help other parked matrix / quaternion code.
- func_00301530: the parameter copy (dt) and the inline vu0InnerProduct result (vn) keep their
  FPRs whatever the declaration order; a puzzle about how MWCC numbers parameter copies and
  inline results.
