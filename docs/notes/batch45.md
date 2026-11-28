# Batch 45: PartsSugo6.c, first group (harness only)

Scope: the first 30 functions of a never-touched unit, `PartsSugo6.c` (the board-game /
sugoroku mode's 2D parts), harness only: no `configure.py`, no `ninja`, no writes outside
`staging/PartsSugo6.c`, this file and `scratch_batch45/` (git-ignored). Session cap: 30
functions attempted, at most 8 compare runs per function.

**Result: 30 of 30 attempted functions MATCH, none parked.** 2,912 of 66,352 bytes (4.4%) of
the unit. Final harness run on the whole file: `mwcps2-3.0.1b210-060308 -O4,p ... 30/30
match`, exit 0, `--data` clean (`data OK .rodata size 0xd @ 0x38d290`).

## The unit

`PartsSugo6.c`, .text 0x28CD50-0x29D080, 87 functions, 66,352 bytes, all `mwcc`; 9 use VU0,
30 use the FPU (2 VU0 and 16 FPU functions are below 0x400 bytes).

| size | functions | bytes |
|---|---|---|
| < 0x40 | 8 | 272 |
| 0x40-0xFF | 27 | 3,360 |
| 0x100-0x1FF | 12 | 4,128 |
| 0x200-0x3FF | 13 | 8,656 |
| 0x400-0x7FF | 14 | 20,464 |
| >= 0x800 | 13 | 29,472 |

- **Sibling family (later session, >= 0x400):** 0x28D210, 0x28E5F0, 0x28EE00, 0x28F610,
  0x28FE20, 0x290630 are six functions of exactly 0x810 bytes with 19 calls each; their
  instruction sequences are the same apart from 57-69 of 538 lines, which are label addresses
  and immediates (e.g. `addiu a0, zero, 0x70` vs `0x75`). 0x28DA20 (0xBD0, 19 calls) looks like
  a bigger member. One match should give the other five almost for free.
- **Live registers across same-unit calls** (a heuristic scan of every `jal` to a unit function
  for caller-saved registers read before they are written): only func_0029C020 keeps `t7` live
  across `jal func_0029BA10`, so 0x29BA10 must be a `static` C function above 0x29C020. No
  function of this batch is affected.
- What the unit does (from the code read so far): it loads a cmnparts image pack (LINKDATA
  1/0xD7) and 26 images (1/0xDA..0xF3), and draws sprites through cmnparts.c's
  0x1B0E20 / 0x1B1460 / 0x1B15B0 / 0x1B1890 / 0x1B18F0 / 0x1B1970 with 11 small wrappers
  (0x28CD50-0x28D1C0, 20-43 calls each from the unit's big functions).

## Per-function table

"runs" = compile-compare runs that served the function, up to the one where it matched (a
whole-file run counts once for every function in it). The final confirmation run is not
counted. No VU0 helpers were needed; FPU use is only int/float conversion.

| addr | size | VU0/FPU | result | runs | notes / data |
|---|---|---|---|---|---|
| 0x28CD50 | 0x40 | - | MATCH | 1 | func_001B1460(pack, i, pos, a, c, b, sx, sy): t0 / f12 / f13 passed through |
| 0x28CD90 | 0x50 | - | MATCH | 1 (+1) | func_001B1890; `u8 a` parameter also matches (run for the header prototype, see promotion) |
| 0x28CDE0 | 0x70 | - | MATCH | 1 | func_001B18F0, 14 arguments, 6 on the stack |
| 0x28CE50 | 0xB0 | FPU | MATCH | 1 | `(s16)(r[2] * sx)` |
| 0x28CF00 | 0xC0 | FPU | MATCH | 1 | image address `CP_IMG(p, i)` written out; func_001B0E20(t, t, ...) |
| 0x28CFC0 | 0x60 | FPU | MATCH | 1 | local `f32 v[4] = {r[0], r[1], 0, 0}` |
| 0x28D020 | 0x70 | FPU | MATCH | 1 | func_001B1970 (two image indices) |
| 0x28D090 | 0x60 | FPU | MATCH | 1 | func_001B15B0 |
| 0x28D0F0 | 0x40 | - | MATCH | 1 | func_00104FF0(img, 0x1320, 0x3FFC) |
| 0x28D130 | 0x90 | - | MATCH | 2 | `CpEnt *e = p->e;` + the first call's result in an `int a` local |
| 0x28D1C0 | 0x50 | - | MATCH | 1 | func_00104F90(img, 0x1320, 0x3FFC, a) |
| 0x292BD0 | 0x50 | - | MATCH | 1 | loads the pack, line 1231; **owns "PartsSugo6.c" 0x38D290 (0xD)** |
| 0x292C20 | 0x70 | - | MATCH | 1 | calls 0x292BD0, sets f75..f7A, func_0030C0C0 |
| 0x292C90 | 0x20 | - | MATCH | 1 | frees the pack |
| 0x292CB0 | 0xA0 | - | MATCH | 1 | loads img[0..25] (line 1269); `PsWork *const w` |
| 0x292D50 | 0x30 | - | MATCH | 1 | |
| 0x292D80 | 0x120 | - | MATCH | 3 | copies the 4 players' images; `u32 k` index (see idioms) |
| 0x292EA0 | 0xB0 | - | MATCH | 2 | plain `PsWork *w` (see idioms) |
| 0x292F50 | 0x80 | - | MATCH | 1 | LINKDATA 1/0xD6 (line 1342), alloc 0x24, func_00144060 |
| 0x292FD0 | 0x60 | - | MATCH | 1 | |
| 0x293AB0 | 0x70 | - | MATCH | 1 | LINKDATA 1/0xD8 (line 1492) |
| 0x293B20 | 0x50 | - | MATCH | 2 | plain `PsWork *w` |
| 0x296290 | 0x30 | - | MATCH | 1 | plain `PsWork *w` |
| 0x2962C0 | 0x30 | - | MATCH | 1 | `ps_rand_raw() % 2` (unmasked LCG) |
| 0x297810 | 0x20 | - | MATCH | 1 | |
| 0x297830 | 0x60 | - | MATCH | 1 | `ps_rand() % 10`, returns 1 / 0 |
| 0x297890 | 0x60 | - | MATCH | 1 | the same for f79 |
| 0x2978F0 | 0x10 | - | MATCH | 1 | |
| 0x297A00 | 0x10 | - | MATCH | 1 | same code as 0x2978F0 |
| 0x29C000 | 0x20 | - | MATCH | 1 | calls 0x292C90 |

Not attempted (cap reached): the other 57 functions; 30 of them are below 0x400 bytes (list
under "What remains").

## Runs and bytes per run

8 compile-compare runs: 3 whole-file runs and 5 `--variants` runs. One more one-function run
(`-f`) tested a prototype for promotion, and one final confirmation run; neither is counted.

| run | kind | new MATCH bytes |
|---|---|---|
| 1 | whole file, group 1 (11 wrappers) | 1,072 (10 of 11) |
| 2 | variants 0x28D130 | 144 |
| 3 | whole file, group 2 (11 load / free functions) | 768 (8 of 11) |
| 4, 5, 6 | variants 0x292D80, 0x292EA0, 0x293B20 | 256 (0x292EA0, 0x293B20) |
| 7 | variants 0x292D80 | 288 |
| 8 | whole file, group 3 (8 small setters / rand) | 384 (8 of 8) |

2,912 bytes in 8 runs: **364 bytes per run** (batch 43: 364, batch 41: 179). "Draft all,
compile once" matched 26 of 30 on their group's first compile.

## New idioms (verified in this batch)

- **A plain `T *w = &global;` folds only in the entry block.** Its accesses in the function's
  first basic block are `lui; lw %lo(D+off)` (each with its own lui), and every access in a later
  block goes through the base register, set at entry (0x293B20: test `lw v1, %lo(D_005C12FC)`,
  then `lw a0, 0x6C(s0)` in the body; 0x292EA0 and 0x296290 the same):
  ```c
  PsWork *w = &D_005C1290;
  if (w->f6C) { func_00144020(w->f6C); func_00102E90(w->f6C); w->f6C = 0; ... }
  ```
  `PsWork *const w` gives the base register for the entry block too (here: 7 bad); plain
  `D_005C1290.f6C` members give one lui per access everywhere (19 bad). Where there is no access
  in the entry block, `const` and plain are the same (0x292CB0, 0x292D80 match with `const`).
  This refines the §6 note "a plain `T *r = &global` is constant-propagated per access".
- **A byte field used as an index without `andi 0xFF`: a `u32` local.** `u32 k =
  SG_GAME->pl[i].fD; ... w->img[k]` gives `sll v1, s0, 2`; `u8 k` re-masks at the use (`andi v1,
  s0, 0xFF`, 4 bad), and `int k` (or a separate `int id = k + 0xDA;`) moved the loop's IVs to
  other s-registers (12-36 bad). The repeated `k + 0xDA` (two calls of func_00102650) is CSE'd
  into one s-register, so no `id` local is needed (0x292D80).
- **A struct-member array base kept in its own s-register next to the struct pointer**
  (`addiu s0, s1, 0x10`, then `addu v0, s0, a0` per use): a local for the member array, and the
  first call's result in its own statement:
  ```c
  CpBuf *p = PS_PACK; CpEnt *e = p->e;
  int a = func_00104B70((u8 *)p + p->size * e[i].idx, 0x1320);
  return func_00107000(a, func_00104D50((u8 *)p + p->size * e[j].idx, 0x3FFC));
  ```
  (0x28D130; the nested-call form without `e` was 33 bad, with `e` 14 bad.)
- **Argument registers a wrapper never sets are its own parameters in the same register.** In
  0x28CD50 `t0` and `f12` / `f13` reach func_001B1460 untouched: `void func_0028CD50(int i, f32
  *pos, int a, int b, int c, f32 sx, f32 sy) { func_001B1460(pack, i, pos, a, c, b, sx, sy); }`
  (the callee's 5th int argument is the wrapper's 5th; batch 43 showed the float case). All 11
  wrappers pass their last two int parameters swapped, `(..., a, c, b)`.
- **A `u8` parameter passed straight to a `u8` parameter is masked nowhere**: 0x28CD90 matches
  both as `(int a)` -> `int` and as `(u8 a)` -> `u8` (no `andi` at entry or at the call).

## Types and prototypes

| type | size | certain |
|---|---|---|
| `PsWork` (D_005C1290, .bss 0x5C1290) | 0x5A4 [I: end from file_map 0x5C1834; last label 0x5C1821] | `pack` 0x00 (CpBuf *, LINKDATA 1/0xD7), `img[26]` 0x04-0x6B (LINKDATA 1/0xDA + i; freed, or replaced by copies of the 4 players' images), `f6C` 0x6C (0x24-byte object for func_00144060 / func_00144020), `f70` 0x70 (LINKDATA 1/0xD6 or 1/0xD8), `f74` 0x74 (u8, 1 = img[] loaded), `f75`..`f7A` 0x75-0x7A (u8; f76 6 = default, f77 0xFF or a random bit, f78 / f79 10 = "roll", then rand % 10, f7A 0x3C). The rest (0x7B-0x5A3, labels D_005C1310..1821) is padding. |
| `CpBuf` (cmnparts pack) | | `size` 0x08 (image stride), `e[]` 0x10 of 8-byte `CpEnt` with `idx` at 0; image i = `(u8 *)p + p->size * p->e[i].idx` (`CP_IMG`) - the same computation as in cmnparts 0x1B1890 / 0x1B15B0 |
| `SgPl` / `SgGame` (D_005BE140) | | copied unchanged from staging/ModelSugo6.c; only `fD` (0x2E5D + 0x30 * j, the player's image index) is used here |

Prototypes found (cmnparts.c, asm): `void func_001B0E20(void *tim, void *clut, int x, int y,
int z, int w, int h, int u, int v, int uw, int vh, int a, int b, int c)` (the wrapper passes the
same image twice), `func_001B1460` / `func_001B15B0(CpBuf *, int i, f32 *pos, int, int, int,
f32 sx, f32 sy)`, `func_001B1890(CpBuf *, int i, int x, int y, int z, int w, int h, u8 a, int,
int)`, `func_001B18F0(CpBuf *, int i, x, y, z, w, h, u, v, uw, vh, int, int, int)` (14),
`func_001B1970(CpBuf *, int i, int j, f32 *pos, int, int, int, f32, f32)`. Parameter widths are
from the callees' entry code (moves without masking = int); the float parameters from their
`mov.s f21, f12` / `mov.s f20, f13`. Others: `int func_00104B70(void *, int)`, `int
func_00104D50(void *, int)` (tu_00104560), `u64 func_00104FF0(void *, int, int)` (tu_00104F90:
it is `func_00107000(func_00104B70(t, a), func_00104D50(t, b))`), `void func_00144020(void *)`,
`void func_00144060(void *, void *, int)` (tu_00143B80), `void func_0030C0C0(void)`. This unit's
`u64` returns of 0x28D0F0 / 0x28D130 / 0x28D1C0 and `int` returns of 0x297830 / 0x297890 are
certain from the code (v0 set on every path / left from the callee); the names of the others
are guesses.

## What remains, suggested next group

- Below 0x400, never attempted (30): 0x29C750 (0x50), 0x29BC70 / 0x29BCF0 (0x80 each, no calls),
  0x291B50 (0xD0), 0x290E40 (0xE0), 0x296E60 (0xF0), 0x297900 (0x100, FPU), 0x291C20 (0x100),
  0x297A10 (0x130, FPU), 0x29A5C0 (0x130, no calls), 0x29A6F0 (0x140, no calls), 0x291330
  (0x160, FPU), 0x296F50 (0x170), 0x297B40 (0x180, FPU), 0x29B0B0 (0x1A0, FPU), 0x295100 (0x1B0),
  0x2981D0 (0x1C0), 0x298390 (0x200), 0x291490 (0x210), 0x292780 (0x210, FPU), 0x29A060 (0x220,
  FPU), 0x296C30 (0x230), 0x292990 (0x240, VU0), 0x298C20 (0x240), 0x29BA10 (0x260, FPU; must
  be `static`, see above), 0x29BD70 (0x290, VU0), 0x294590 (0x330, FPU), 0x29A280 (0x340),
  0x293030 (0x3C0), 0x298E60 (0x3C0).
- Suggested next group: 0x29C750, 0x29BC70, 0x29BCF0, 0x291B50, 0x290E40, 0x296E60, 0x291C20,
  0x297900; then 0x297A10 / 0x297B40 (FPU pair), 0x29A5C0 / 0x29A6F0. These will start to use
  the work block beyond 0x7B (D_005C1310 ...): add members to `PsWork` as they show up.
- Later session (>= 0x400): the 0x810 family above (one match, then five copies).

## For promotion

- **Linkage / order:** no `static` needed; every matched function is a plain global in address
  order. No pragmas. Later: 0x29BA10 must be `static` above 0x29C020 (t7 live across the call).
- **Callers in other units (need `include/PartsSugo6.h` once one of them is C):**
  tu_00327170 (asm): 0x292CB0, 0x292D50, 0x292D80, 0x292EA0, 0x292F50, 0x292FD0, 0x293AB0,
  0x29C000; StateBattle (asm): 0x292EA0, 0x293B20, 0x29C000; tu_00337D30 (asm): 0x297810, `int`
  0x297830, `int` 0x297890, 0x2978F0, 0x297A00; tu_0027C110 (a C unit, callers still asm):
  0x296290 / 0x2962C0 (func_00281FD0), 0x29C000 (func_00287680). The 11 wrappers and
  0x292BD0 / 0x292C20 / 0x292C90 are called only inside the unit. All are `void f(void)` except
  those named here and the wrappers.
- **Declarations for shared headers:**
  - a new `include/cmnparts.h` (cmnparts.c 0x1AE940-0x1B2E80, asm): `CpEnt` / `CpBuf` and the six
    prototypes above. BriefingCmnParts.c declares `func_001B1890(void *, int, int, int, int,
    int, int, u8, int, int)` locally; this unit matches with that `u8` too (verified), so one
    header prototype serves both (`CpBuf *` or `void *` first parameter: same code).
  - `include/types.h` (texture group, next to `func_00104F90`): `int func_00104B70(void *, int)`,
    `int func_00104D50(void *, int)`, `u64 func_00104FF0(void *, int, int)`, and `u64
    func_00107000(int, int)` (now a local in SceneChapterTitle.c).
  - new: `void func_00144020(void *)`, `void func_00144060(void *, void *, int)` (tu_00143B80),
    `void func_0030C0C0(void)`.
  - a "sugoroku" header (owner tu_0028AFD0 is asm, so `types.h` or `include/sugoroku.h`): `SgPl`,
    `SgGame`, `extern u8 D_005BE140[]`, `SG_GAME`, exactly as in staging/ModelSugo6.c (which the
    other agent is promoting now; effect.c also declares `extern u8 D_005BE140[]`). The same
    header should get `PsWork` + `extern PsWork D_005C1290;` once tu_0027C110 (reads 0x5C1305
    and 0x5C1310) or tu_0028CC60 (reads img[] at 0x5C1294) becomes C.
  - the LCG inlines `ps_rand` / `ps_rand_raw` are the same as tu_00151020.c's `rand_sp` /
    `rand_raw` (and five other local copies): a shared header inline would do.
- **Cast macros to turn into header fields:** none.
- **Rodata the C emits:** "PartsSugo6.c" at 0x38D290 (0xD bytes; its only users are 0x292BD0,
  0x292CB0, 0x292F50, 0x293AB0, all C now). Range for `config/units.csv`: **0x38D290-0x38D2A0**
  (end at the 16-byte boundary, as HorseModel / ModelSugo6). Not checked with
  `tools/rodata_range.py` (the unit is not in `src/`). No other rodata is used by the C, so no
  rodata has to stay an extern for these 30 functions; the unit's other rodata (0x38C9FE-0x38D390
  in the file map, e.g. D_0038D2A0 / 2A8 / 2C8 / 2D0 / 300 and the shared D_0038C9F0) is used by
  asm functions and stays where it is.
- **.bss:** the work block starts at **0x5C1290** (not 0x5C12FC as the file map says) and runs
  to 0x5C1834 (0x5A4): 0x292CB0 stores img[] at `4(base)` and `0x74(base)` from the base
  `&D_005C1290`. The file map gives 0x5C1290 to tu_0028AFD0 and 0x5C1294-0x5C12FC to tu_0028CC60;
  both are wrong for this block. Keep `D_005C1290` an extern (C .bss is not supported).
- **Unit boundary [I]:** tu_0028CC60 (0x28CC60-0x28CD50, 2 functions) reads img[] of this
  block and calls func_001B1460 exactly like this unit's wrappers; it is probably the first two
  functions of PartsSugo6.c (text start 0x28CC60). Not checked further.
