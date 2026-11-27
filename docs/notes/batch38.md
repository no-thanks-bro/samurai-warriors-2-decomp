# Batch 38 - effect.c, harness only (staging/effect.c)

Verify: `tools/dk.sh python3 tools/mwcc_try.py staging/effect.c --short --data` ->
`... 136/136 match`, exit 0, no data items. [V] = verified by a compile, [I] = inference.

Result: 119 -> 136 functions in C (+17), 26,608 -> 33,792 of 52,528 bytes (+7,184; 64.3%).
17 never-attempted functions tried (cap 20): 16 MATCH, 1 parked. Plus the proven 1CCD70 fix.
35 compile-compare runs in all (13 whole-file, 22 `--variants`): 7,184 / 35 = 205 bytes per run.

## Per function

| addr | size | VU0 | result | runs | helpers / notes | data owned |
| --- | --- | --- | --- | --- | --- | --- |
| 0x1CCD70 | 0x130 | no | MATCH | 1 | fix file applied (`static` func_001CC4A0) | - |
| 0x1CE7B0 | 0x170 | yes | MATCH | 1 | TransMatrix / CopyVector, Normalize, OuterProduct (1CE720 sibling) | - |
| 0x1CCC00 | 0x170 | lq/sq | MATCH | 2 | CopyMatrix, CopyVector; idiom 2 | - |
| 0x1CE5A0 | 0x180 | lq/sq | MATCH | 1 | CopyMatrix x2, `FX_LINK1`, 1CEB30 family | - |
| 0x1C75D0 | 0x190 | no | MATCH | 1 | `if (!(t < 1) \|\| ...) return f(h); return 1;` | - |
| 0x1CF4E0 | 0x190 | no | MATCH | 1 | inline `fx_zero3` (materialised 0/1, six `return 0`) | - |
| 0x1CF6C0 | 0x190 | no | MATCH | 6 | idiom 1; 10-case switch = compare chain | - |
| 0x1D2970 | 0x190 | no | MATCH | 3 | `opt_rebuildconditionals off` (8 / 7 arms); `pk_adv` / `pk_ad`; parameter itself, not a copy | - |
| 0x1CA580 | 0x1B0 | yes | MATCH | 2 | `wrap_h`, `fx_abs` (abs.s), CopyVector, ApplyMatrix, ScaleVector; idiom 4 | - |
| 0x1CA730 | 0x1A0 | yes | MATCH | 2 | same, `wrap_h(2.25f * ang)`; mask is `~0x100B` | - |
| 0x1C6EF0 | 0x1C0 | no | MATCH | 3 | `fx_max`; idiom 3 | - |
| 0x1CB770 | 0x1C0 | lq/sq | parked 58.2% | 7 | register colouring after the loop forms; see below | - |
| 0x1D2130 | 0x1C0 | no | MATCH | 4 | `fx_page`, new `fx_cbp`; loop-init order (idiom 6) | - |
| 0x1C7400 | 0x1D0 | no | MATCH | 1 | `FX_RATE` / `FX_RATE_SLOW` macros (SPR 0xD68 / 0xD6C) | - |
| 0x1CD8E0 | 0x1C0 | yes | MATCH | 3 | CopyVector, Distance2 (written out twice); source-pointer local | - |
| 0x1CCA20 | 0x1E0 | yes | MATCH | 2 | CopyVector, Normalize, OuterProduct, ApplyMatrix, AddVector; `int k` / `u8 j` | - |
| 0x1CF860 | 0x1F0 | yes | MATCH | 2 | SubVector, OuterProduct x4, Normalize x5; idiom 5 | - |
| 0x1CB040 | 0x210 | no | MATCH | 2 | `fx_rndn0` inline; `k > 4` gives `sltiu at` | - |

Bytes matched per compile run: R1 1,056 (1CCD70, 1CE7B0, 1CE5A0), R2 368 (1CCC00), R4 800
(1C75D0, 1CF4E0), R10 400 (1CF6C0), R11 400 (1D2970), R13 432 (1CA580), R14 416 (1CA730),
R15 448 (1C6EF0), R22 448 (1D2130), R27 464 (1C7400), R28 480 (1CCA20), R30 448 (1CD8E0),
R33 496 (1CF860), R34 528 (1CB040). Every other run matched nothing.

No function owns a literal or a jump table: all float constants are `lui/ori` immediates, the
1CF6C0 switch is a compare chain; `--data` prints no items [V].

## The register rule (reg_study) in practice

- Applied as given: the 1CCD70 fix (`static` func_001CC4A0) matched in run 1 [V].
- `int` functions ending in `return CONST` keep their temps in v0, as the rule predicts: 1C75D0
  (`return 1`), 1CA580 (`return 0`), 1CA730 (`return 1`) [V]. 1C7400 returns a variable and its
  temps avoid v0 [V].
- 1CCC00 (on the reg_study list) did not need any `static` callee. It matched with 1CCA20 as asm
  and still matches with 1CCA20 as non-static C [V]. Its one v0 question went the other way:
  - an uninitialised `Mat *m` (assigned only from the two call results) was put in v0;
  - the original has m in v1, defaulted to the SPR matrix `(Mat *)0x70000000` and sharing the
    `lui 0x7000` of the SPR read (idiom 2) [V].
  - [I] A variable with a definition on a call-free path to the exit avoids v0. One that is
    defined only by call results coalesces with v0.
- No callee was made `static` in this batch, so no other linkage changed.

## New idioms (2-4 lines each)

1. *Group k > 0 kept as base + offset, group 0 folded* (`addiu %lo(D+0x350); lw 0xF4(v1)`, but
   `lw %lo(D+0x33C)` for group 0): use one plain pointer and reassign it.
   `FxGrp *g; g = &D_0057EA50[1]; ... g->h1 ...; g = &D_0057EA50[0]; ... g->h3 ...;
   g = &D_0057EA50[3]; ... g->h3 ...` (0x1CF6C0).
   These forms all fold every group when each pointer has one use: block-scope `const`
   pointers, an inline `fx_grp(k)`, the cast base `(FxGrp *)((u8 *)D + k * 0x350)`, and a guard
   that reads the head twice [V]. A fake-node walk over group 1 also worked:
   `a = (FxN1 *)&D[1]; while ((a = a->next))`.
2. *A pointer defaulted to the scratchpad matrix* shares the SPR `lui`, and the uninitialised path
   stops taking v0 (0x1CCC00):
   `Mat *d; u32 f = l->f34; Chara *o = l->fF0; Mat *m = (Mat *)0x70000000;
   d = (Mat *)((FxHdr *)l)->f50[SPR(int, 0x150)].m;`. Declaring `d` first gives s2 / f s1.
3. *A record sub-pointer kept unfolded* (`addiu v1, a1, 0x10` in a delay slot, then
   `lwc1 0xC(v1)`) comes from an identity inline into a local:
   `FxAnim *an = fx_vp(&d->anim); if (FX_DUE(done, m, an, t0, h))`. Using `&d->anim` directly
   folds it into `lwc1 0x1C(a1)`. An inline predicate `return a && b && c;` materialises 0/1
   here (0x1C6EF0).
4. *Parameter order moves a copy into a delay slot*: `(..., u32 f, f32 ang, f32 r, int k)` fills
   `bc1f`'s slot with `daddu s0, t0`. The same registers with `int k` before the floats put a
   `lui` of the next block there (4 bad). The sibling 1CA730 matches both ways (0x1CA580).
5. *Global vector addresses loaded at entry in declaration order* (`a3 / a2 / a1` = B60 / B70 /
   B80 before any block): use plain locals
   `u8 *p60 = D_00364B60; u8 *p70 = D_00364B70; u8 *p80 = D_00364B80; u8 *c = D_0039C4C0;`.
   The other three vectors stay direct, and their addresses are formed at first use (0x1CF860).
6. *Per-loop init order in an unrolled loop*: with `FxRel *e; u32 i;`, the first loop
   (unrolled 3x) needs `for (e = ..., i = 0; i < 9; e++, i++)`. The two call loops need
   `i++, e++`, which gives i in a1 / s0 and e in a2 / s1 everywhere (0x1D2130).
7. *Inline arm order*: `if (n != 0) return RAND_SP() % n; return 0;` lays the zero arm out
   after the roll. `if (n == 0) return 0;` first gives `bnez; b; daddu` (0x1CB040).

## Parked

- **0x1CB770** (0x1C0, 7 runs, best 58.2%: explicit pointer IVs). The `#if 0` block sits under
  the INCLUDE_ASM line, with no tag.
  - Residual: register colouring (v / w in t1 / t0 instead of t0 / a3, c / o2 in s0 / s1, the
    loop-4 IVs) and the prologue schedule.
  - Finding [V]: the original strength-reduces both copy loops (one IV per address, offset 0,
    copy register a2).
  - With the vu0CopyVector asm and indexed C, MWCC does no loop optimisation at all here. The
    index is recomputed each iteration and even `&o[1]` is not hoisted, as in the matched
    1CC370. `int i` and `u32 i` make no difference.
  - Plain struct copies (`o[i + 1].v = o[1].v`) are fully unrolled. With `opt_unroll_loops off`
    they stay rolled, but the offsets fold into one IV and v1 is the copy register (50.9%).
  - [I] The original uses a helper whose asm still lets the loop optimiser run. Untested.

## Struct layouts and prototypes (certain from matched code)

- FxLists: `fF4` int (first argument of func_0014FBE0), `fF8` u8 (part index), `f105` u8.
- FxN1: `f3C` int (set to -1 with flag 0x4000, as FxN2 / FxHdr).
- FxAnim: `fC` f32, the start time compared with FxHdr.f28 (1C6EF0).
- New in effect.c (moved above func_001C6EF0) - the EFB resource file at FxHdr.f20 /
  D_0057E1C0[k]:
  - `FxBfe {magic 0x424645; u32 n; int done; pad; f32 f10 (time step); FxBfeEnt *tbl (0x14)}`
  - `FxBfeEnt {int type; void *p}`: type 0 points at an FxDef (anim at 0x10), type 1 at an
    FxBfeObj.
  - `FxBfeObj {u32 f4 flags; u32 f8 flags (0x2000 = non-zero vector); int fC base life; u32 f10
    random range; int f1C; f32 f20; f32 f40/44/48; FxAnim anim at 0x50}`.
- Fx524F30 (c-list record): `f4` / `f8` life (int), `fC`, `f10` f32, `f14` object, `f28` entry
  index, `f2C` alias list.
- FxVtx typedef moved above 0x1CB770. fx_min / fx_max moved above 0x1C6EF0 (from 0x1C8A70).
  New inlines: `fx_abs`, `fx_zero3`, `fx_vp`, `fx_cbp`, `fx_rndn0`. New macros: `FX_LINK1`,
  `FX_DUE`, `FX_RATE`, `FX_RATE_SLOW`, `CHR_B118`.
- Prototypes changed inside effect.c:
  - `int func_001CE5A0(int id, Mat *m, int c)` (was `extern int (void *, Mat *, int)`)
  - `int func_001CE720(int p, ...)` (first parameter was `void *`; still matches [V])
  - `void func_001CCC00(FxLists *l)`
  - `void *func_001D2970(u32 *p, int a)`
  - `int func_001CD8E0(Vec *p, int pct, f32 nr, f32 fr)` (was `int x, ...`)
  - `func_001CA580` / `func_001CA730`: `(FxSub *s, FxAnim *a, Vec *c, u32 f, f32 ang, f32 r,
    int k)`, called from 1CAC20 with `c = &s->v2C0`.

## What remains (27 asm, 18,736 bytes)

- Parked: 0x1C7E30, 0x1C9D30 (blocked by 1C7E30), 0x1CB770, 0x1CF3D0, 0x1D3110, plus
  0x1D3230 / 0x1D3350 (same family, untried).
- Leave for later: 0x1C9FE0 (0x5A0, needs 1C7E30), 0x1CDD10 (0x4F0), 0x1D0F10 (0x570).
- Next by size: 0x210 0x1C8E10 (VU0), 0x1CE920; 0x220 0x1CC550 (VU0); 0x240 0x1C6870,
  0x1C9020, 0x1C9780, 0x1CA8D0; 0x250 0x1CB250.
- Then: 0x270 0x1D2700; 0x290 0x1CD5A0; 0x2B0 0x1CC770, 0x1CFDB0; 0x2C0 0x1D1480; 0x2D0
  0x1D2430; 0x310 0x1CAC20 (its callees 1CA580 / 1CA730 are now C); 0x330 0x1D1740; 0x370
  0x1C99C0.
- 0x1CF3D0 (parked) calls 1CD8E0, now C with a `Vec *` first parameter. Check its draft's call
  when it is retried.

## For promotion

- Linkage: `static func_001CC4A0` (fix; only caller 1CCD70, defined above it). There are no
  other linkage changes.
- Order constraints:
  - func_001C7400 (non-static C) sits right above 1C75D0, its only caller.
  - fx_min / fx_max must stay above 0x1C6EF0.
  - the FxBfe types must stay above 0x1C6EF0.
  - fx_page must stay above 0x1D2130.
- `include/effect.h` candidates:
  - `void func_001CF6C0(u8 s);` (asm caller in tu_00167600)
  - `int func_001CE7B0(int p, Vec *pos, Vec *dir, int x);`. tu_00151020.c has a local `void`
    copy with a `void *pos`. The header needs struct tags or `void *`, and the local copy must go.
  - `int func_001CE5A0(int, struct ... *, int);` (called by MotionManager 0x173380 and
    tu_00167600, both asm)
- Local prototypes of other units' functions:
  - `void *func_00169350(Chara *, int)`, also local in tu_00151020.c
  - `void *func_0014FBE0(int, int)`
  - `f32 func_00136D30(f32)` (sin / cos)
  - `u64 func_001072F0(void *)`: the callee returns a u16 through `lhu`; the caller's
    `dsll32 / dsra32` comes from the u64 declaration plus an `(int)` cast
  - `void func_00208F90(void *)`
- Cast macro: `CHR_B118(o)` (byte at Chara + 0x118, the low byte of the int `f118`) - a u8 field
  or a union in Chara.
- Extern data referenced (none emitted by the C):
  - .data: D_00364B20 (Vec), D_00364B30 / B50 / B70 (vectors), D_00364BA0 (u8[0x1A]),
    D_00364BC0 (Vec[][3]), D_003689F0 (u64[0x6F], also 1D2970)
  - .rodata: D_003780D0 (u8 slot per id), D_00378220 (u8[0x6F]), D_003782E0 (int CBP table)
  - .bss: D_00484390 / D_004849C0 (player positions, + 0x90 into the D_00484300 / D_00484930
    blocks), D_00484B18 (bit byte, declared as an array for `lui`)
  - Shared with still-asm effect functions (grep of `asm/nonmatchings/effect`): D_00364B20
    (1C6870, 1CC550), D_00364B70 (1C6870), D_003780D0 (1C99C0, 1C9FE0, 1D1480), D_003782E0
    (1D2430), D_00484390 / D_004849C0 (1CA8D0). All stay externs, so nothing to split.
