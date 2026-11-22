# Batch 30 - effect.c, 14 functions attempted, 12 matched, 2 parked (harness only, staging/effect.c)

Working file: `staging/effect.c` (`src/effect.c` untouched). Verify:
`tools/dk.sh python3 tools/mwcc_try.py staging/effect.c --short --data` -> `67/67 match`, exit 0,
no data items (the C still emits no literals or jump tables).

Now: 67 of 163 functions in C, 8,320 of 52,528 bytes (15.8%). Before: 55 functions, 5,584 bytes.
Gain: +12 functions, +2,736 bytes. 96 functions remain in asm (2 of them parked with C below them).
Stopped at 14 attempted (cap 30) because the run budget went into 0x1C7E30 (22 runs) and the
context was getting long.

## Per function

"runs" = harness runs that served the function. No function owns data.

| addr | size | VU0 | result | runs | helpers / notes |
| --- | --- | --- | --- | --- | --- |
| 0x1C7B10 | 0x230 | no (FPU) | MATCH | 6 | `static`; `fx_rnd` inline (idiom 1), quotient in a local (idiom 4) |
| 0x1C7D40 | 0xF0 | lq/sq | MATCH | 1 | `static`; 6x `vu0CopyVector`, `s->f268->f8[s->f26C]` table vectors |
| 0x1C7E30 | 0x830 | yes | parked 87.7% | 22 | every instruction exact except 7 extra nops (one per rolled loop); see "Parked" |
| 0x1C9D30 | 0x90 | no | parked (was MATCH) | 3 | matches while 0x1C7B10/1C7D40/1C7E30 are static C before it; blocked by 0x1C7E30 |
| 0x1C9ED0 | 0xC0 | no | MATCH | 1 | list-a unlink (sibling of 0x1CB4A0) + `func_002ECD50(f2A4)` unless 0x30, free 1D1D90 |
| 0x1CAF30 | 0xC0 | no | MATCH | 1 | list-b version of 0x1C9ED0, free 1D1E70 |
| 0x1CD830 | 0xB0 | no (FPU) | MATCH | 3 | h1 walk; `FxGrp *g` local (0xF4 not folded), `int r = 1;` declared first (idiom 6) |
| 0x1CF320 | 0xB0 | no | MATCH | 1 | if/else-if chain on D_0039C564 (0..4), then func_002F53D0, SPR 0xD60 = 0 |
| 0x1C6C10 | 0xC0 | no | MATCH | 1 | func_00352E70 + nine `SPR 0xD60 = k; func_001C7760();` |
| 0x1CD4E0 | 0xC0 | no | MATCH | 1 | five `if (D_0057EAxx[0]) { SPR 0xD60 = k; func_001CCD70(); }` |
| 0x1CFAC0 | 0xC0 | no | MATCH | 1 | `int v = D_0039C564; D_0039C568 = a; func_001CF860();` then chain on v |
| 0x1C6B40 | 0xD0 | no | MATCH | 1 | as 0x1C6C10 (ten groups, `= 0` included) + func_00258760, func_001C6B10 |
| 0x1C70B0 | 0xD0 | no (FPU) | MATCH | 1 | list-a walk, sibling of 0x1C7210; `func_001C9DC0(n, &l->f60[SPR 0x150])` |
| 0x1D0540 | 0xD0 | no | MATCH | 2 | group 14 h2 walk building packets; `FxGrp *const g = &D_0057EA50[14]` (idiom 5) |

Looked at, not attempted: 0x1CC370 (0x130) keeps t3-t8 live across `jal` to func_001CB930,
func_001CBB90, func_001CBF50, func_001CC1C0, func_001CC290 (0x260/0x3C0/0x270/0xD0/0xE0, all
asm) -> all five must be static C before it, then 0x1CC370 static before 0x1CC4A0 (keeps t9).
0x1D3110 / 0x1D3230 / 0x1D3350 (0xD0 packet family): a .data Vec copied with `lq` into a stack
local and then stored field by field twice - needs its own study.

## Runs

30 harness runs: 10 whole-file, 14 `--variants`, 6 scratch test files (FP-contraction and loop
probes, `scratch_batch30/t*.c`). Bytes matched per run (runs numbered in order): run 1 (whole)
240 (0x1C7D40); run 3 (whole) 144 (0x1C9D30, later parked, not counted); run 24 (variants
0x1C7B10) 560; run 26 (whole, group 2 first compile) 1,136 (6 of 7); run 27 (whole, group 3)
416; run 28 (variants 0x1D0540) 208; run 29 (variants 0x1CD830) 176; run 30 final check; all
other runs 0. 2,736 / 30 = 91 bytes per run. Groups 2-3 alone: 10 functions, 1,936 bytes in
runs 26-29 = 484 per run; 0x1C7E30 used 22 runs (2-25).

## New idioms (only ones not in the guide)

1. *LCG random range with the operands read before the seed store*: an inline function (its
   value arguments are evaluated before the body); a macro or the direct expression stores the
   seed first and then reloads the fields (0x1C7B10, `adda.s 0,b; madda.s 0.5,r; msub.s q,k`):
   ```c
   #define RAND_SP() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345, (SPR(u32, 0x15C) >> 16) & 0xFFFF)
   static inline f32 fx_rnd(f32 b, f32 r) { return b + 0.5f * r - (r / 65535.0f) * (int)(RAND_SP() % 0xFFFF); }
   ```
   `(int)` is needed: `(f32)` of the u32 modulo gives the unsigned conversion (`add.s f,f,f` fixup).
2. *`mul.s h = 0.5*r; adda.s b, h; msub.s q, k`* (product NOT fused into `madda.s`, no zero
   register): cast both terms; the order of the locals sets the order of the hoisted constants
   (0x1C7E30 loops, the same block is in func_001C9FE0); 40+ other spellings all fused:
   ```c
   f32 h = 0.5f * r; int k = RAND_SP() % 0xFFFF;
   return b + (f32)h - (f32)((r / 65535.0f) * k);
   ```
3. *Seven rolled loops each with its own register colouring*: give each loop its own counter (an
   inline helper `fx_rndn(p, r, n)` with a local `u32 i`, or a block-local `u32 j`); one
   function-scope `u32 i` shared by the loops colours the first loop differently (i v1 / t5 swap).
4. *`madd.s fd, t, c` for `c + t*c`*: the quotient in a local, `t = (s->f290 - a->f38) / a->f38;
   s->f294 = a->f3C + t * a->f3C;` (inline `c + c * (...)` or `(...) * c` gave `madd c, t` and
   other FPRs; 0x1C7B10).
5. *A no-op cast on a call argument reorders the argument loads*: `func_001D3470(p, (u32)s->f27C,
   s->f270)` loads a2 first and a1 in the `jal` delay slot (plain/both-local forms load a1 first;
   0x1D0540).
6. *Return flag declared before the group pointer*: `int r = 1; FxGrp *g = &D_0057EA50[SPR];`
   puts the SPR base in v1 (declared after g: v0; 0x1CD830).

Also seen (not new): `&D_0057EA50[14]` is the asm's D_005818B0 (address arithmetic; the harness
accepts the D_0057EA50 relocation); rolled 3-iteration loops in this VU0 function are not unrolled
and `#pragma opt_unroll_loops off` changes nothing there (the same loop in a small test unrolls).

## Parked

- **0x1C7E30** (0x830, 87.7%, best attempt in `#if 0` under its INCLUDE_ASM). All 523 original
  instructions are reproduced in order and registers; the compile has 530: one extra `nop` per
  rolled loop (7) - before the loop-1 test label, after the `bnez; nop` of loops 2-7. Pattern:
  *loop-exit label padding* (my padded labels all land 8-aligned; the original's sit at 4 mod 8
  unpadded). Tried: for / while / goto loops, inline and block-local counters, `opt_unroll_loops
  off`, non-static, 9 other pragmas, 30+ body spellings. VU0 parts exact: vu0Distance,
  vu0ScaleVector, vu0AddVector, vu0SubVector, vu0ApplyMatrix, vu0Micro70/80, **vu0Micro40 (byte
  exact here - first real-function evidence, verdict BLOCK)**, vu0CopyVector.
- **0x1C9D30** (0x90): MATCH verified in R3; parked only because it needs 0x1C7E30 static C
  before it. Unpark together with 0x1C7E30 (keep both `static` callees as they are now).

## Types and layouts (staging/effect.c)

- `FxSub` (body at +0x20 of FxNodeA, +0x30 of FxNodeB): `FxView view[2]` 0x0 (0x130 each,
  indexed by SPR 0x150 - certain: 0x1D0540 / 0x1CC4A0 pass `&s->view[k]`), prev/next 0x260/0x264,
  `FxTbl *f268` (+8 / +0xC: optional `Vec *` tables) and `int f26C` index (certain, 0x1C7D40),
  `int f270` flags for 0x1C7B10 (certain), `int f278` flags for 0x1C7E30, `int f27C`, f32
  0x280-0x2A0 (0x280/284 = start x/y, 0x288/28C copies, 0x290/294 random start, 0x298 frame
  counter, 0x29C, 0x2A0 = 1.0f), `int f2A4` resource index (0x30 = none; func_002ECD50 releases
  it), `s8 f2AC_0 : 1`, Vec 0x2B0, 0x2C0, 0x2D0, 0x2E0, 0x2F0, 0x300, 0x310 (filled by 0x1C7D40 /
  0x1C7E30). Inference: FxBig of func_001C8C70 (f298 += step, wraps at f8*f4) is this FxSub.
- `FxNodeA` = the Fx55F3A0 record (certain: 0x1C9ED0 frees it through func_001D1D90): f0/f4/f8
  f32, prev 0x10, next 0x14, sub 0x20. `FxNodeB` = the Fx526730 record (certain, func_001D1E70):
  f0, prev 0x14, next 0x18, sub 0x30.
- `FxLists`: a/atail 0x0/0x4, b/btail 0x8/0xC (certain now), `Fx50 f60[]` at 0x60 (0x50 per
  element, indexed by SPR 0x150; count unknown, declared [1]).
- `FxN1` (+ f24 int id, f28 f32 tested < 0.2f, f104 int owner; 0x1CD830), `FxN2` (+ f18 `FxSub *`,
  f2C f32; 0x1D0540).
- `FxAnim` (FxDef + 0x10): ints f4/f8, f32 f14 f24 f28 f2C f38 f3C f40 f44; Vec v50 v60 v80 v90 vA0
  vB0 vD0 vE0 vF0 v100 v120 v130 (base / random-range pairs). `FxPrm` (0x1C7E30 a2): f1C int, f20
  f28 f2C f32, Vec v30 v40.
- Prototypes pinned: `static void func_001C7B10(FxSub *, FxAnim *, int f)`, `static void
  func_001C7D40(FxSub *, FxAnim *)`, `void func_001C7E30(FxSub *, FxAnim *, FxPrm *, int f1, int
  f2, int k)` (parked; k used when f1 & 0x100000), `void func_001C9D30(FxNodeA *, FxDef *)`,
  `int func_001CD830(int id, int f, int id2, int o)`, `void func_001CFAC0(int)`,
  `u32 *func_001D3470(u32 *, int, u32)` (was `void`; returning the inner call's value still
  matches), `u32 *func_001D3230(u32 *)`, `u32 *func_002ED0E0(u32 *, FxView *, int, f32)`,
  `void func_002ECD50(int)`, `void func_001C9DC0(FxNodeA *, Fx50 *)`, `void
  func_001D0610..0C00(int)` (five), `void func_001CCEA0/1CD000/1CD1C0/1CD380/1CCD70(void)`.

## What remains

96 functions in asm, 44,208 bytes (incl. the two parked: 0x1C7E30 0x830, 0x1C9D30 0x90).
Smallest next: 0x1CDAA0 (0xC0, VU0); 0xD0: 0x1D3110 / 0x1D3230 / 0x1D3350 (packet family,
see above), 0x1CC1C0 (static chain); 0xE0: 0x1C7890, 0x1CF060, 0x1D00C0, 0x1CC290 (static chain).
Static chain 2: func_001CB930, 1CBB90, 1CBF50, 1CC1C0, 1CC290 -> 0x1CC370 -> 0x1CC4A0 (all
callers in-unit: also func_001CB770 calls 1CB930/1CC1C0/1CC290).
func_001C9FE0 (asm) also keeps v0 live across `jal func_001C7E30` (inference from its asm) ->
needs 0x1C7E30 static too; it contains the idiom-2 random block.

## For promotion (whole unit so far)

- `static` + order (all callers in effect.c, grep of asm/ and src/ verified):
  func_001D2B00, func_001D2BA0 before func_001D3470 (batch 27); func_001C7B10, func_001C7D40
  now static (callers func_001C9D30, func_001C9FE0 - asm, which works); func_001C7E30 must become
  static when it matches (0x1C9D30 needs all three static and defined before it). When the
  staging file replaces src/effect.c these lose their global symbols.
- `include/effect.h` (new): `void func_001CEF70(int id, Chara *o, int b, int c);`,
  `void func_001CF140(int k);`, `void func_001D1F60(Fx5765A0 *p, u32 idx);`, the pool record
  types, FxLists, FxGrp if other units need them. Nothing new from this batch is called by other
  units.
- `include/macros.h`: `SCE_VIF1_SET_UNPACK` (Sony form) and `SPR(T, ofs)`.
- `include/vu0.h`: vu0Micro40 verdict UNTESTED -> BLOCK (byte exact inside 0x1C7E30). No new
  VU0 helper defined locally.
- Local, keep in effect.c for now: packet inlines `pk_unp18`, `pk_mscnt`, `pk_ad`, `pk_adv`;
  `RAND_SP()` (expression form of the LCG - differs from the `rand_sp()` inlines of
  tu_00151020.c / MotionManager.c on purpose, idiom 1), `fx_rnd`, `fx_rndc`, `fx_rndn`, `VF()`.
- Rodata: the C emits none. Extern rodata (all effect-only): D_00378450 (0x30, func_001D3420),
  D_00378480 (0x140, func_001D2B00), D_003785C0 / D_003785E0 (0x20 each, func_001D2BA0), in
  rodata_00377EF0. New .bss externs: D_0057EA18, D_0057EA38, D_0057EA3C, D_0057EA40 (words,
  func_001CD4E0; with D_0057EA20 probably one int array per group at 0x57EA10 - inference).
- effect.c includes common.h, types.h, vu0.h, linkdata.h; the staging file replaces
  `src/effect.c` unchanged (file name kept).
