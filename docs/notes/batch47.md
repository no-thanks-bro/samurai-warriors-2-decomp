# Batch 47: PartsSugo6.c, second group (harness only)

Scope: `staging/PartsSugo6.c` only (harness, no build), session cap 20 never-attempted functions,
8 runs per function (12 for the first 0x810 family member).

**Result: 19 attempted, 18 MATCH, 1 parked.** The unit is now 48 of 87 functions, 18,416 of
66,352 bytes (27.8%; batch 45: 30 / 2,912). Final harness run on the whole file:
`mwcps2-3.0.1b210-060308 -O4,p ... 48/48 match`, exit 0, `--data` clean
(`data OK .rodata size 0xd @ 0x38d290`). Gain this batch: 15,504 bytes.

0x29C020 (step 2 of the plan) was **not attempted**: it is 0x730 bytes (>= 0x400) of VU0 code
with a beq-chain switch; the 0x810 family was taken first because it was worth six functions,
and the session cap was then reached (19 + 0x29C020 would be 20, but the context was long).
Preparation for it is under "What remains".

## Per-function table

"runs" = compile-compare runs that served the function up to its match (a whole-file or variants
run counts once for every function it served). Helpers: none from `include/vu0.h`.

| addr | size | VU0/FPU | result | runs | notes / data |
|---|---|---|---|---|---|
| 0x29C750 | 0x50 | - | MATCH | 2 | test `D_005C1290.s.f507 == 5` (global), then `func_0017A1F0(s)` with `PsSub *s` set at entry |
| 0x29BC70 | 0x80 | - | MATCH | 2 | first read of f507 through the global, second through `s->f507` (new idiom 1); `(f589 + 4) % 5`, `(f589 + 1) % 2` |
| 0x29BCF0 | 0x80 | - | MATCH | 2 | the same with `+ 1` |
| 0x291B50 | 0xD0 | - | MATCH | 1 | `func_002A7550(0x3B, r, a, 0, b)` (SceneTitle's own 0x28CD90 twin; t0 passed through), then 0x28CD90 with 0x99 / 0x9A; `u8 a` parameter |
| 0x290E40 | 0xE0 | - | MATCH | 1 | font.c layout `func_001475B0(msg, buf, 0xF0, &w, &h)` (`u8 buf[0x208]`), frame 0x28E5F0, text `func_00146630`; `D_0047C0C0/C4[0] = 16.0f` twice |
| 0x296E60 | 0xF0 | - | MATCH | 1 | frame 0x28DA20 (asm) + two 0x28CDE0 sprites; `s16 r[4]; s16 q[4];` |
| 0x291C20 | 0x100 | - | MATCH | 1 | three `func_00105980(tex, 0)` packets in a rolled `for` (not unrolled), func_002FB870 (8 args) |
| 0x297900 | 0x100 | FPU | MATCH | 1 | `t = (f32)(u32)w->f7A / 60.0f`; alpha `(int)(128.0f * (1.0f - t))`, scale `1.0f + 3.0f * t` inline in the call |
| 0x297A10 | 0x130 | FPU | MATCH | 2 | `f32 a = 128.0f * (1.0f - t);` at the declaration, before the if/else of two calls (new idiom 4) |
| 0x297B40 | 0x180 | FPU | MATCH | 5 | needed func_0028CE50's int `c` after the float parameters (new idiom 2); values inline and CSE'd |
| 0x29A5C0 | 0x130 | - | MATCH | 2 | StateConfig 0x1EA430's twin: `PsPadW *w` declared first, `*(u8 *)(D_003690F0[k] + 5 + (u32)k)` (new idiom 5) |
| 0x29A6F0 | 0x140 | - | **parked 34.6%** | 3 | store/load scheduling + colouring (StateConfig 0x1EA8C0's twin, parked there at 82.1%); best form in `#if 0` |
| 0x29BA10 | 0x260 | FPU | MATCH | 4 | **`static`** (only caller 0x29C020 keeps t7 live); turn bytes as one struct (new idiom 3); `t = D.turn` local before the loop; `int i; int cnt;` order |
| 0x28E5F0 | 0x810 | - | MATCH | 3 | first family member: 9-sprite window frame (GS packets); `h` reused for its scaled value; `x2 = cw + (x + 8)`, `x3` int locals (new idiom 6) |
| 0x28D210 | 0x810 | - | MATCH | 1 | family, derived (PS_FRAME macro) |
| 0x28EE00 | 0x810 | - | MATCH | 1 | family, derived |
| 0x28F610 | 0x810 | - | MATCH | 1 | family, derived |
| 0x28FE20 | 0x810 | - | MATCH | 1 | family, derived |
| 0x290630 | 0x810 | - | MATCH | 1 | family, derived |

No function owns data: every float constant is a `lui`/`ori` immediate, the switch-like code
is branches, no strings. The C still emits only "PartsSugo6.c" (0x38D290, 0xD).

Parked: **func_0029A6F0** (0x140): best 34.6% (78/78 insns, 81 bad) with `u8 a = w->f20 == 0; u8
b = w->f21 == 0;`; `int` locals in any declaration / assignment order, `f` first, `k` early and
`opt_rebuildconditionals off` give 7.7% (77 insns), `!w->f20` / ternary 23.1%, if/else 12.0%.
Residual: load / store scheduling of the flag computation interleaved with the key stores (the
original loads f20 before f21, stores b2 before loading the key words, and loads key[0] / key[1]
before the b3 store). Same pattern as StateConfig 0x1EA8C0 (25 forms there). Not blocking anything.

## Runs and bytes per run

21 compile-compare runs (8 whole-file, 13 variants; run 14 was a confirmation run after the
`static` / declaration changes, run 8 a `--diff` listing), plus one final confirmation run.

| run | kind | new MATCH bytes |
|---|---|---|
| 1 | whole file, group 1 (8 small) | 1,184 (5 of 8) |
| 2, 3 | variants 0x29BC70, 0x29C750 | 336 (+ 0x29BCF0 by the same form) |
| 4 | whole file, group 2 (4 FPU) | 0 (confirms 0x29BC70 / 0x29BCF0 / 0x29C750) |
| 5 (x3) | variants 0x29A5C0, 0x297A10, 0x297B40 | 608 |
| 6 (x2), 7, 8 | variants 0x297B40, 0x29A6F0 (x2), 0x297B40 listing | 0 |
| 9 | whole file (func_0028CE50 prototype order) | 384 |
| 10-13 | whole file + 3 variants 0x29BA10 | 608 |
| 14 | whole file confirmation | 0 |
| 15, 16, 17 | whole file x2 + variants 0x28E5F0 | 2,064 |
| 18 | whole file, the PS_FRAME macro for all six | 10,320 (5 siblings) |

15,504 bytes in 21 runs: **738 bytes per run** (batch 45: 364).

## The 0x810 sibling family

- First member 0x28E5F0: 3 runs (97.9% -> 99.2% -> MATCH). Control flow from `tools/m2c.py`
  (straight-line, 9 GS packets), template from SceneChapterTitle 0x355230 (`SCE_GS_SET_XYZ` with
  `y * 640 / 480 * 448 / 512` and `/ *(int *)0x70000154 + 0x8000`).
- Siblings: normalised listings (addresses and label names stripped) compared line by line with
  the base; all six have the same 538 lines. They differ only in: the pack image (0x70..0x75),
  `w` minimum and border total (0x10/0x10 or 0x20/0x22), left border (8 or 0x1A), `h` minimum =
  border total (0x10, 0x18, 0x20), top border (8 or 0x10), and the UV columns / rows. One macro
  `PS_FRAME(name, id, wmin, wsub, xl, hmin, hsub, yt, u1, u2, u3, v1, v2, v3)` writes all six; it
  matched all six in **one run** (run 18), 0x28E5F0 included.

| func | id | wmin / wsub | xl | hmin = hsub | yt | u1, u2, u3 | v1, v2, v3 |
|---|---|---|---|---|---|---|---|
| 0x28D210 | 0x70 | 0x10 / 0x10 | 8 | 0x10 | 8 | 0x88, 0x108, 0x188 | 0x88, 0x108, 0x188 |
| 0x28E5F0 | 0x75 | 0x10 / 0x10 | 8 | 0x20 | 0x10 | 0x88, 0x108, 0x188 | 0x108, 0x188, 0x288 |
| 0x28EE00 | 0x71 | 0x20 / 0x22 | 0x1A | 0x18 | 0x10 | 0x1A8, 0x208, 0x288 | 0x108, 0x1C8, 0x248 |
| 0x28F610 | 0x72 | 0x20 / 0x22 | 8 | 0x18 | 0x10 | 0x88, 0xE8, 0x288 | 0x108, 0x1C8, 0x248 |
| 0x28FE20 | 0x73 | 0x20 / 0x22 | 0x1A | 0x18 | 8 | 0x1A8, 0x208, 0x288 | 0x88, 0x148, 0x248 |
| 0x290630 | 0x74 | 0x20 / 0x22 | 8 | 0x18 | 8 | 0x88, 0xE8, 0x288 | 0x88, 0x148, 0x248 |

(u0 = v0 = 8 everywhere.) Prototype of all six: `void f(int x, int y, int z, int w, int h, int
alpha, int a)` (z = depth, `0xFFFE - z`; alpha into RGBAQ; `a` = the cmnparts / GS argument
passed to func_0028D1C0 and func_00105A20). 0x28DA20 (0xBD0, the bigger relative) was not tried.

## New idioms (verified here)

1. **One field, two loads: global first, then a pointer to its sub-struct.** The original reads
   0x5C1817 once as `lbu %lo(D_005C1817)` (entry block) and again as `lbu 0x507(a0)` with `a0 =
   &D_005C1310` set at entry (0x29BC70, 0x29BCF0, 0x29C750):
   ```c
   PsSub *s = &D_005C1290.s;           /* plain or const: both match */
   if (D_005C1290.s.f507 == 0) { ... } else if (s->f507 == 5) { ... }
   ```
   `s->f507` for both reads is CSE'd into one load (6 bad). A global load and a pointer load never
   merge (§6 "Re-reads").
2. **An int argument set up after the float ones is declared after the float parameters.** EABI
   gives ints and floats separate registers, so the callee's code is identical; the caller's
   argument set-up follows the prototype order (`mov.s f12; mov.s f13; daddu t1, zero` and the q[0]
   store in the jal slot, 0x297B40; with `c` before the floats `daddu t1` came first and `mov.s f13`
   took the slot, 6 bad in every store order):
   ```c
   void func_0028CE50(int i, s16 *r, s16 *q, int a, int b, f32 sx, f32 sy, int c);
   ```
   (func_0028CE50 itself still matches.) Before parking an "arg set-up order / delay slot" residual
   around a call, try moving int parameters after the float ones.
3. **Small byte globals re-read after pointer stores: one struct larger than 8 bytes.** The
   incomplete arrays `D_005C127A[]` / `D_005C127E[]` were kept in a register across the pointer
   stores (wrong); sized arrays (`u8 X[4]`, `u8 Y[1]`) became gp-relative (`lbu 0($gp)`). One struct
   over the block gives `lui` + `%lo` and the reloads (0x29BA10):
   `typedef struct { u8 ord[4]; u8 turn; u8 size; u8 pad06[0x10]; } SgTurn; extern SgTurn D_005C127A;`
4. **A product hoisted into the branch delay slot, its conversion in each arm** (`mul.s` in the
   `beqz` slot, `trunc.w.s` in both arms): a float local at its declaration before the if/else,
   converted at each call: `f32 a = 128.0f * (1.0f - t); if (sel) f(0xDC, r, a, ...); else
   f(0xDB, r, a, ...);` (0x297A10; inline in each call 55%, `1.0f - t` local 67.5%).
5. **`+5` added to the table offset, not to the base** (`lw t0, tbl; addiu t0, 5; addu t0, v1`
   with `v1 = rec + 0x2E48`): `*(u8 *)(D_003690F0[k] + 5 + (u32)rec)` with `u8 *rec` = the
   0x2E48-based record; a member array at +5 folds it into the base (`addiu v1, a2, 0x2E4D`,
   32.9%). Declaring the work pointer before the flags pointer fixed the rest (0x29A5C0).
6. **GS vertex `x | y << 16` operand order through int locals**: in the 9-sprite frame, vertices
   whose x is `cw + (x + 8)` or `x + 16 + cw` written inline gave `or v0, y, x` (4 bad); the same as
   int locals assigned once (`x2 = cw + (x + 8); x3 = x + 16 + cw;`) give the original `or v0, x,
   y`. Also: `cw + (x + 8)` (not `x + 8 + cw`) for `addu v0, cw, x8`; the parameter `h` reused for
   its scaled value (`h = h * 640 / 480 * 448 / 512;`) keeps h's s-register (0x28E5F0).

Confirmed (already in the guide): `(f32)(u32)u8field` for the `lbu; bltz` unsigned conversion
(0x297900 / 297A10 / 297B40); `i + base` with a separate `t = D.turn;` local before the loop
(otherwise strength-reduced into an IV `t + i`, 5 bad); loop-variable declaration order picks the
t-registers (`int i; int cnt;`, 0x29BA10); an unused `static` function (its only caller still asm)
is still emitted by MWCC and matches in the harness.

## Types and prototypes (certain unless marked [I])

| type | certain |
|---|---|
| `PsWork` (D_005C1290, 0x5A4) | as batch 45, plus `s` (PsSub) at 0x80, `f588` (0x588, D_005C1818), `f589` (0x589, D_005C1819: menu cursor, `% 5` / `% 2`) |
| `PsSub` (PsWork + 0x80, D_005C1310) | `cam[0x240]` at 0 (passed to func_0017A1F0 = MotionManager's `MmCam *`, 0x240 bytes), `padw` (PsPadW) at 0x264 (D_005C1574), `f507` (u8, 0x587 = D_005C1817: board-UI state; 5 = camera follow, 0 / 5 cursor modes, 9 / 11 set by 0x29C020). Size 0x508 [I: where the sub-struct ends; 0x588 / 0x589 are reached through the global only]. |
| `PsPadW` (0x24) | `int key[8]` at 0, `u8 f20` = !b2, `u8 f21` = !b3 (StateConfig's PadW) |
| `SgPl` (0x30 at 0x2E50 + 0x30j) | adds `fF` (0x2E5F: board square, players on one square are spread out by 0x29BA10), `f24` now the named type `SgBits` (b2 / b3 = pad flags) |
| `SgGame` | adds `ord[4]` at 0x313A (player of turn slot k) |
| `SgKey` / `SgGameK` view | [I] the same records seen from 0x2E48, key bytes at +5 (0x2E4D + 0x30j), indexed by D_003690F0[] = {0, 2, 1, 3, 4, 5, 6, 7} |
| `SgTurn` (D_005C127A view) | `ord[4]` (0x5C127A), `turn` (0x5C127E), `size` (0x5C127F); size 0x16 [I: up to PsWork] |
| `PsObjB` / `PsSgBlk` | views of ModelSugo6's `SgObjB` (scale at 0x40..0x4C: 1.1 for the current player, else 1.0, w = 0) and `SgBlk` (`b[4]` at 8 = D_005C5C38), sizes as there |

Prototypes found: `void func_001475B0(void *msg, void *buf, int w, int *pw, int *ph)` (font.c,
asm; MovieTelop passes 0, 0), `void func_00146630(void *buf, int x, int y, int a, int *b)` (font.c),
`void func_002FB870(u64 *p, int i, int x, int y, int z, int w, int h, int c)` (tu_002F9D10, asm:
8 int arguments, a3 / t2 scaled like y / h), `void func_002A7550(int i, s16 *r, u8 a, int b, int c)`
(SceneTitle, asm), `void func_0017A1F0(void *cam)`, `void func_001CF320(void)`, `void
func_002E8E70(void)`. This unit: `void func_0028DA20(7 ints)` (from its caller 0x296E60, asm),
the family's 7-int prototype, `static void func_0029BA10(int j, f32 *pos)`, `void
func_00297A10(int sel)`, `void func_00297B40(int i)`, `void func_00296E60(int i)`, `void
func_00291B50(int sel, int x, int y, u8 a, int b)`, `void func_00291C20(int x, int y, int w, int h,
int c, int a)`, `void func_00290E40(void *msg, int a)`, `void func_0029A5C0(int j)`.

## What remains

- Parked: 0x29A6F0 (above).
- Below 0x400, never attempted (17): 0x291330 (0x160, FPU), 0x296F50 (0x170), 0x29B0B0 (0x1A0,
  FPU), 0x295100 (0x1B0), 0x2981D0 (0x1C0), 0x298390 (0x200), 0x291490 (0x210), 0x292780 (0x210,
  FPU), 0x29A060 (0x220, FPU), 0x296C30 (0x230), 0x292990 (0x240, VU0), 0x298C20 (0x240),
  0x29BD70 (0x290, VU0), 0x294590 (0x330, FPU), 0x29A280 (0x340), 0x293030 (0x3C0), 0x298E60
  (0x3C0). Suggested next group: 0x291330, 0x296F50, 0x29B0B0, 0x295100, 0x2981D0, 0x298390,
  0x291490, 0x292780 (the 0x28C??? wrappers and PS_FRAME are now available as callees).
- >= 0x400 (21): 0x28DA20 (0xBD0, the family's bigger relative: try PS_FRAME's structure first),
  0x29C020 (0x730), and the other 19.
- **0x29C020 preparation** (read, not compiled): `switch (D_005C1290.s.f507)` compiled as a beq
  chain (0xB, 9, 5, 0xF, 0xE, 4..0 return; no jump table); case 9 / 11: `if (f7A == 0) f507 = 10 /
  12`; case 5: camera follow on `PsSub` (QVec copies at +0x1C0 / 0x1D0 / 0x240 / 0x250, VU0: sub,
  `vu0Distance2`-shaped block compared with 3600.0f, normalise / scale / add - check each against
  `include/vu0.h`), board positions from `D_0038C9F0` (.rodata, 0xE-byte records, `+0x460` when
  `D_005C127A.size != 1`; shared, stays extern), `D_0038D300` (.rodata vector, also used by
  tu_0027C110 func_00287030: stays extern), then for each player j (t7 live) `func_0029BA10(j,
  &pos)` and copies into the ModelSugo6 objects, then func_002E8D30 and func_001CF1F0; `t6 =
  &D_005C1310` at entry. 492 lines; budget a full session.

## For promotion (whole unit)

- **Linkage / order:** `static void func_0029BA10(int j, f32 *pos)` defined above func_0029C020
  (t7 live across the call; its only caller). Everything else plain globals in address order. No
  pragmas. **func_0028CE50's prototype is `(int i, s16 *r, s16 *q, int a, int b, f32 sx, f32 sy,
  int c)`** (needed by 0x297B40). The family is one macro (`PF_X`, `PF_Y`, `PF_SPRITE`, `PS_FRAME`)
  placed above func_0028D210.
- **Callers in other units:** tu_0027C110 (C unit, callers asm) and tu_00327170 (asm) call
  0x29C750, 0x29BC70, 0x29BCF0 (all `void f(void)`), in addition to the batch 45 list (tu_00327170,
  StateBattle, tu_00337D30, tu_0027C110). All other new functions are called only inside the unit.
- **This unit calls (other units):** func_0017A1F0 (MotionManager.c), func_001CF320 (effect.c),
  func_002E8E70 (ModelSugo6.c), func_002A7550 (SceneTitle, asm), func_001475B0 / func_00146630
  (font.c, asm), func_002FB870 (tu_002F9D10, asm), func_00105980 / func_00105A20 (types.h), plus the
  batch 45 list (cmnparts.c, tu_00104560 / tu_00104F90, tu_00143B80, func_0030C0C0).
- **Declarations for shared headers:**
  - `include/cmnparts.h` (new): `CpEnt` / `CpBuf` and the six cmnparts prototypes (batch 45).
  - a sugoroku header: `SgBits`, `SgPl` (fD, fE, fF, f22, f23, f24), `SgGame` (pl[4], ord[4] at
    0x313A), `D_005BE140` / `SG_GAME`, the 0x2E48 key view [I], `PsObjB` = ModelSugo6's `SgObjB`,
    `D_005C5C30` (SgBlk). **Conflict to resolve:** ModelSugo6.c declares D_005C127A / 7E / 7F as
    `extern u8 X[]` (and its matches may rely on the incomplete-array reuse); this unit needs the
    one-struct `SgTurn D_005C127A` view. Keep the two declarations unit-local, or re-verify
    ModelSugo6 with the struct.
  - `PsWork` / `PsSub` / `PsPadW` + `extern PsWork D_005C1290;` once tu_0027C110 (reads 0x5C1305,
    0x5C1310, 0x5C1817, 0x5C1819) or tu_0028CC60 (img[] at 0x5C1294) becomes C.
  - `include/types.h`: `func_001475B0(void *, void *, int, int *, int *)` (MovieTelop's local
    `(void *, void *, int, int, int)` should switch to the pointer form), `func_00146630(void *,
    int, int, int, int *)`, `extern f32 D_0047C0C0[], D_0047C0C4[]` (now local in MovieTelop and
    here), `extern int D_003690F0[8]` (StateConfig and here), `func_002FB870`, `func_002A7550`,
    `func_0017A1F0(void *)` (effect.c and RelayCamera declare it locally), `func_001CF320(void)`,
    `func_002E8E70(void)`; plus the batch 45 items (func_00104B70, func_00104D50, func_00104FF0,
    func_00107000, func_00144020, func_00144060, func_0030C0C0).
  - the LCG inlines `ps_rand` / `ps_rand_raw` = tu_00151020's `rand_sp` / `rand_raw` (batch 45).
- **Cast macros to turn into header fields:** none (`SG_KEY(j)` and `SG_CUR` are views/shorthands
  of the sugoroku block, see above).
- **Rodata the C emits:** only "PartsSugo6.c" at 0x38D290 (0xD), users 0x292BD0 / 292CB0 / 292F50
  / 293AB0 (all C). Range for `config/units.csv`: 0x38D290-0x38D2A0 (unchanged; not checked with
  `tools/rodata_range.py`). Must stay externs: D_0038C9F0 (board table, shared), D_0038D300
  (vector, also tu_0027C110), and the unit's other rodata used by asm functions (0x38C9FE-0x38D390
  in the file map).
- **.bss:** the work block starts at 0x5C1290 and is 0x5A4 bytes (to 0x5C1834); its sub-struct at
  0x5C1310 is reached through its own base register. The turn bytes at 0x5C127A belong to another
  unit's block (tu_0028AFD0 per the file map). Keep all as externs.
- **Unit boundary [I]:** tu_0028CC60 (0x28CC60-0x28CD50) is probably the first two functions of
  this unit (batch 45; not re-checked).
