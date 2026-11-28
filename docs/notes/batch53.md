# Batch 53: PartsSugo6.c, large-function pass (harness only)

Scope: `staging/PartsSugo6.c` only (harness, no build), cap 8 never-attempted functions, 12 runs per
function >= 0x400 bytes, 8 below.

**Result: 5 attempted, 3 MATCH, 2 parked.** The unit is now 64 of 87 functions, 31,872 of 66,352
bytes (48.0%; batch 51: 61 / 26,080 = 39.3%). Gain: 5,792 bytes. Final harness run on the whole
file: `mwcps2-3.0.1b210-060308 -O4,p ... 64/64 match`, exit 0, `--data` clean (10 items `data OK`:
.rodata 0x38D290 / 0x38D2A8 / 0x38D2B0, .sdata 0x39C148 / 150 / 158 / 160 / 168 / 170, .data
0x36CB10). All 61 earlier functions still match (re-run after every shared change).

Stopped after 5 of 8 on context length (0x29C020's listing + diffs); nothing else started.

## Per-function table

"runs" = compile-compare runs that served the function (whole-file and variants runs count once
for every function they served).

| addr | size | VU0/FPU | result | runs | helpers / macros / data owned |
|---|---|---|---|---|---|
| 0x294590 | 0x330 | FPU | **parked 99.0%** (2 bad) | 8 | two selects needing opposite `opt_rebuildconditionals` settings (below); owns "%5d" 0x38D2A0 (4 bytes, stays asm data) |
| 0x2948C0 | 0x840 | FPU + VU0 | MATCH | 8 | vu0Micro00 (sin); new macro `PS_TF`; owns "%02d" 0x38D2A8 (5), .sdata 0x39C148 / 150 / 158 / 160 / 168 (8 bytes each: `u8 t[8]` templates), .data 0x36CB10 (0x10: `s16 t[8]` template) |
| 0x29BD70 | 0x290 | VU0 | MATCH | 4 | vu0AddVector, vu0CopyVector; new macro `PS_LINIT`; cast macro `PS_SUBT`; owns nothing |
| 0x28DA20 | 0xBD0 | - | MATCH | 1 | `PF_SPRITE` + new `PF_STRIP` (+ `PF_C0` / `PF_C1`) in PS_FRAME's layout; owns nothing |
| 0x29C020 | 0x730 | VU0 | **parked 72.2%** (154 bad) | 4 | vu0SubVector / Distance2 / CopyVector / AddVector / Normalize / ScaleVector (all in vu0.h); `SG_SQ` macro + `ps_sqpos` inline (inside the `#if 0`); owns nothing (no jump table) |

Not attempted: everything else (see "What remains").

## Runs and bytes per run

24 compile-compare runs: 5 whole-file (1, 15, 18; 23 and 24 confirmation only), 3 `-f --diff`
(3, 11, 20) and 16 variants runs.

| run | kind | new MATCH bytes |
|---|---|---|
| 1 | whole file, drafts 0x294590 / 0x2948C0 / 0x29BD70 | 0 (61 old ones confirmed with the new struct fields) |
| 2-8 | variants / diff 0x294590 | 0 (parked) |
| 9-14 | variants / diff 0x2948C0 | 2,112 (run 14) |
| 15 | whole file (0x2948C0 + func_0028CD50 prototype order) | 0 (confirms) |
| 16, 17 | variants 0x29BD70 | 656 (run 17) |
| 18 | whole file, 0x28DA20 first draft | 3,024 |
| 19-22 | variants / diff 0x29C020 | 0 (parked) |
| 23, 24 | whole file confirmation | 0 |

5,792 bytes in 24 runs: **241 bytes per run** (batch 51: 365). 0x28DA20 alone was 3,024 bytes in
one run; the two parked functions took 12 runs.

## What the large-function method needed here

- **0x28DA20 (0xBD0) matched on the first compile**: PS_FRAME's body (sy / h scaling, clamps, `cw`,
  `ch`, `x2 = cw + (x + xl)`, `x3 = x + wsub + cw`, the nine pieces in PS_FRAME's order) with
  id 0x98, wmin = hmin = 0xC, wsub 0x80, xl 0x40, yt 6, hsub 0xC, every column u 8..0x178 and rows
  v 8 / 0x68 / 0xE8 / 0x148. The middle column is PF_SPRITE; the six side pieces one macro:
  ```c
  #define PF_STRIP(c0, c1, u0, v0, u1, v1, xa, ya, xb, yb)  p = func_00105C70(tex, 0); \
      p[4] = c0; p[7] = c1; p[10] = c0; p[13] = c1;  /* RGBAQ of the 4 vertices (0x18 apart) */ \
      p[5] = UV(u0, v0); p[8] = UV(u1, v0); p[11] = UV(u0, v1); p[14] = UV(u1, v1); \
      p[6] = XYZ(xa, ya); p[9] = XYZ(xb, ya); p[12] = XYZ(xa, yb); p[15] = XYZ(xb, yb); \
      func_00105D10(p, a);
  ```
  with `c0 = RGBAQ(0x80, 0x80, 0x80, 0, 1.0f)`, `c1 = ... alpha ...` (left column `c0, c1`, right
  column `c1, c0`: the alpha fades out at the outer edges). The spills (x at 0xEC, sy / cw / ch /
  x3 in 16-byte slots 0xD0 / 0xC0 / 0xB0 / 0xA0) came out by themselves.
- **0x2948C0 (0x840)**: written top-down from the listing with 0x292780 (bit test + q / r) and
  0x2981D0 (font state + sprintf) as templates; each `u8 t[8] = {...}` template in its own block
  where its copy loop sits. Four separate residuals, each fixed by one variants run: bit tests
  (new idiom 2), the bare-call argument order (func_0028CD50's int `c` after the floats), the
  scale `f32 sc = 1.0f + s;` local (register of the two float constants), the loop test (new
  idiom 1).
- **0x29BD70** (init block of ~100 stores): the natural field order (cur[0..3], tgt[0..3], len,
  time, f10, f11 per lerp, then the lerp[2] override through a pointer) was right on the first try;
  the store schedule only looked scrambled because of a missing argument (func_00299BF0(0) takes
  a0, which shifted every constant register) and one copied pointer (new idiom 3).

## New idioms (verified here)

1. **Reversed loop test `n > j` = the branch-macro form** `sltu $at, j, n; bnez $at` with no `nop`
   before it; `j < n` (any types, `while`, opt_propagation / strength_reduction / loop_invariants
   off) gives `nop; sltu v0, j, n; bnez v0` (0x2948C0; ModelSugo6 func_002E8D30 writes `... > i` too):
   ```c
   n = SG_GAME->pl[k].f15;
   for (j = 0; n > j; j++) { ... }     /* u32 j, n */
   ```
2. **Bit test materialised with branches before the test** (`bnez v0, L; nop; b J; daddu v0, 0;
   L: addiu v0, 1; J: beqz v0`): `if ((x) == 0 ? 0 : 1)` (an inline `if (!b) return 0; return 1;`
   and `if (b == 0) return 0; ...` with a `u32 b` give the same). `(x) ? 1 : 0`, `(x) != 0 ? 1 : 0`
   and an inline `if (b) return 1; return 0;` swap the arms (`beqz` to the 0 arm), `!(x) ? 0 : 1`
   computes `!x` with `sltu; xori`, plain `if (x)` / `if (x != 0)` do not materialise; the
   pragma changes nothing here. Each test re-reads the byte (0x2948C0, also for the 3-way D_005C1287 chain).
3. **Store the global's address again to get the original's pointer copy**: `D_0039C4C0 =
   &D_005C1290.s;` (with `PsSub *s = &D_005C1290.s` in s0) gives `daddu a1, s0` + `sw a1, gp` and
   the next `vu0CopyVector((u8 *)D_0039C4C0 + 0x240, (u8 *)D_0039C4C0 + 0x1D0)` uses that copy
   (`addiu v1, a1, 0x1D0`); `D_0039C4C0 = s` uses s0 directly (0x29BD70).
4. **Init blocks: the `$zero` stores show the source order.** MWCC's scheduler puts the stores
   that need a constant register first and the `sw/sh/sb $zero` stores last, each group in source
   order; read the order off the zero stores (0x29BD70: `len, time, f10, f11` per lerp, matched as
   written). Stores that overlap later stores through another pointer (`l = &D.s.lerp[2]`) move
   up as a group.

Confirmed (in the guide already): an int argument set up after the floats = the parameter after
the float parameters, visible only in bare calls (`mov.s f13; jal; daddu t0` in the slot):
`func_0028CD50(int i, f32 *pos, int a, int b, f32 sx, f32 sy, int c)` (0x291330 and the callee still
match) and `func_0028CC60(int i, int j, f32 *pos, int a, f32 sx, f32 sy, int b, int c)`; a block-local
pointer for one VU0 operand (`f32 *a = D.s.at;` fixed swapped a0 / v1 in 0x29BD70, `f32 *b` then `f32
*a` in 0x29C020's first vu0SubVector); `(int)(64.0f - 64.0f * s)` = `adda.s` + `msub.s`; the
missing-argument check (func_00299BF0's `u8 a`).

## Parked

- **func_00294590** (0x330): best 99.0% (202/202, 2 bad), form in `#if 0` (no pragma). Pattern:
  *two selects in one function needing opposite `opt_rebuildconditionals` settings*. The owner
  select `if (o >= 4) c = 4; else c = SG_GAME->pl[o].f23;` (4 = the beq's constant register; `o < 4`
  first = 6 more bad) is exact only by default; the board-table ternary in the loop (`k == (f == 1 ?
  D_0038C9F0[fD * 3 + 0x77E] : ...[+ 0x77F])`, as ModelSugo6 func_002E72F0) is exact only with the
  pragma (then: 94.6%, a0 / v1 swap of base and constant 4 in the select; 25 forms tried: struct
  view of the squares, u8 / s16 / u32 c and o, branch / statement order, `4 != o`). Default with u8
  arms: `andi 0xFF` at the ternary join where the original has a hazard `nop` at the end of the
  else arm; int arms: no `nop` there and one after the loop. Certain: prototype (k, x, y), stack
  (r 0xE8, q 0xE0, buf[0x80] 0x60, v 0x50), the 6-byte square records at 0x2F08, func_0019D0B0 /
  func_00146F10 calls.
- **func_0029C020** (0x730): best 72.2% (440/460, 154 bad), form in `#if 0` (precise note there).
  Certain: switch source order (0..4, 0xE, 0xF empty; 5; 9; 0xB), locals q / u / p / t (0x40..0x10),
  `!(3600.0f < vu0Distance2(...))`, the first f260 read through the global and the second through
  a block-local `PsSub *w`, `func_002E8D30(1.0f)`, the b4 / b5 / b6 chain. Residuals: in the f260
  block the original recomputes the square address for the z select (no CSE; ~20 insns), the
  player loop's registers (original recomputes `d[j]`'s row inside the inner loop), and one
  operand-evaluation order. Untried: `opt_loop_invariants off`, a 2-D table type for D_0038C9F0.

## Types and prototypes (certain unless marked [I])

| type | new / certain this batch |
|---|---|
| `PsSub` | `eye[4]` 0x1C0 / `at[4]` 0x1D0 (MmCam's), `f240[4]`, `f250[4]`, `int f260` (a board square), `u8 f300`, `s16 f500`, `s16 f502`, `u8 f504`, `u8 f505[2]` (cleared by func_00118BC0), all six `lerp[]` (init 0x29BD70) |
| `PsSubT` (cast view `PS_SUBT(s)`) | PsSub + 0x509 (= PsWork.f589), 0x50C, 0x50D, 0x50E, 0x50F, 0x510, 0x514, 0x515 written through the PsSub pointer: **PsSub extends past 0x508** [I: to ~0x516] |
| `SgTurn` | `SgBits f0D` (D_005C1287: b1 / b2 / b3 pick icon 0xAC / 0xAB / 0xAD), `f0E`, `f0F` (D_005C1289: a player index) |
| `SgPl` | `f11[3]` (0x2E61: squares of the three side pieces), `f14`, `f15` (icon count) |
| `SgKey` | `int f0` at 0x2E48 + 0x30j (signed amount: printed, < 0 in colour 1) |
| squares at SgGame + 0x2F08 | 6-byte records {s16 value; u8 owner (4 = none); ...} [I: count] |
| D_0038C9F0 | two boards of 14-byte square records (`s16 x, z` at 0 / 2, image at +0xB; small board at +0x460 = 80 records), 3-byte records at +0x77E |
| `PsObjB` / `PsObjD` / `PsSgBlk` | b[]'s `pos` at 0x270; `PsObjD` = SgObjD (pos 0x170); SgBlk `d[4][3]` at 0x158; `PsSgE.f` = `PsObjD *` |

Prototypes: `void func_00299BF0(u8 a)` (this unit, asm), `void func_0028CC60(int i, int j, f32 *pos,
int a, f32 sx, f32 sy, int b, int c)` (tu_0028CC60: `func_001B1460(img[i], j, pos, a, c, b, sx, sy)`),
`void func_002E8D30(f32 t)` (ModelSugo6.c), `void func_00179EC0(void *cam)` (MotionManager.c),
`void func_0019D0B0(void *buf, int n)` [I: types], `void func_00146F10(void *s, int x, int y, int w,
int h, int a, int b)` [I: types], `void func_0028CD50(int i, f32 *pos, int a, int b, f32 sx, f32 sy,
int c)` (changed), new functions as written.

## What remains

- Parked (5): 0x294590 (99.0%), 0x29C020 (72.2%), 0x298390 (95.2%), 0x29B0B0 (66.7%), 0x29A6F0 (34.6%).
- Never attempted, all >= 0x400 (18): 0x290F20, 0x2916A0, 0x291D20, 0x2922D0, 0x2933F0, 0x293B70,
  0x2952B0, 0x295CA0, 0x2962F0, 0x2970C0, 0x297CC0, 0x298590, 0x299220, 0x299650, 0x299BF0,
  0x29A830, 0x29B250, 0x29C7A0. No sibling-family analysis was made this batch. Known from the
  listings: 0x299BF0 (0x470) is a `switch (u8 a)` beq chain (0..0xE) setting PsSub state (many
  callers in tu_00327170); 0x297CC0 shares "%4d" with 0x2981D0.

## For promotion (whole unit)

- **Linkage / order:** `static void func_0029BA10(int j, f32 *pos)` above func_0029C020 (t7 live;
  its only caller; still emitted while 0x29C020 is asm). All other functions plain globals in
  address order. No pragmas in matched code. Prototype orders that matter: func_0028CD50 `(int i, f32
  *pos, int a, int b, f32 sx, f32 sy, int c)`, func_0028CE50 `(int i, s16 *r, s16 *q, int a, int b,
  f32 sx, f32 sy, int c)`, func_0028CF00 `(int i, s16 *r, s16 *q, u8 *a, int b, int c, f32 sx, f32
  sy)`, func_0028CC60 (asm) `(int i, int j, f32 *pos, int a, f32 sx, f32 sy, int b, int c)`,
  func_00299BF0 (asm) `(u8 a)`.
- **Macros and where they sit:** `PF_X`, `PF_Y`, `PF_SPRITE`, `PS_FRAME` above func_0028D210;
  `PF_C0`, `PF_C1`, `PF_STRIP` above func_0028DA20 (they use the function's `p`, `tex`, `alpha`, `z`,
  `a`); `PS_UV`, `PS_SY`, `PS_SPR`, `PS_SPR_X` (0x293030 / 0x298E60); `PS_TF` above func_002948C0;
  `PS_LINIT` above func_0029BD70; `SG_SQ` + `static inline ps_sqpos` (currently inside the parked
  0x29C020 block); cast macro `PS_SUBT` (drop it when PsSub gets its tail, below). LCG inlines
  `ps_rand` / `ps_rand_raw` (= tu_00151020 `rand_sp` / `rand_raw`). Includes `vu0.h`, `effect.h`
  (func_001CF1F0, used only by the parked 0x29C020).
- **cmnparts prototypes this unit relies on** (reconcile with `include/cmnparts.h`, not included by
  the staging file): func_001B0E20 (14 args, `int a` 12th), func_001B1460 / func_001B15B0 `(CpBuf *,
  int, f32 *, int, int, int, f32, f32)`, func_001B1890 `(CpBuf *, int, 5 ints, u8 a, int, int)`,
  func_001B18F0 (14 args), func_001B1970 `(CpBuf *, int, int, f32 *, int, int, int, f32, f32)`.
- **Sugoroku header:** `SgBits`, `SgPl` (fD, fE, fF, f11[3], f14, f15, f22, f23, f24), `SgGame` (pl[4],
  ord[4] at 0x313A, squares at 0x2F08 [I]), `SG_GAME`, the 0x2E48 `SgKey` view (`int f0`, key bytes at
  +5) [I: record start], `PsObjB` = SgObjB, `PsObjD` = SgObjD, `PsObjE` = SgObjE, `PsSgBlk` = SgBlk,
  `PsSgE` / D_005C5DB8 view. **Conflict:** ModelSugo6.c declares D_005C127A / 7E / 7F as `u8[]`; this
  unit needs `SgTurn D_005C127A` (now with f0D / f0F; D_005C1287 is also read by tu_00289F90,
  D_005C1289 by tu_0028AFD0, the block's owner) - keep both unit-local or re-verify ModelSugo6 with
  the struct.
- **PsWork / PsSub:** move to a header once tu_0027C110 / tu_0028CC60 / tu_00327170 become C;
  extend PsSub over PsWork 0x588.. (f588 / f589 = PsSub 0x508 / 0x509, then 0x50C..0x515), replace
  `D_005C1290.f588 / f589` by the PsSub members and drop `PsSubT`. `PsLerp` = Bullet.c's BulletLerp.
- **`include/types.h`:** batch 45 / 47 / 51 items, plus `func_0019D0B0`, `func_00146F10` (font.c),
  `func_002E8D30(f32)`, `func_00179EC0` (RelayCamera declares `(Camera *)`), `extern u8
  D_0038C9F0[]` (ModelSugo6.c declares it locally), `extern f32 D_0038D300[]` (.rodata vector, also
  tu_0027C110). D_004DEAB0 / GameChara and D_0039C4C0 are already there.
- **Data the C emits, address order** (owner):
  - .rodata: 0x38D290 "PartsSugo6.c" 0xD (0x292BD0 / 292CB0 / 292F50 / 293AB0) | **0x38D2A0 "%5d"
    4 (0x294590, parked - asm)** | 0x38D2A8 "%02d" 5 (0x2948C0) | 0x38D2B0 jump table 0x18
    (0x296C30) | 0x38D2C8 "%4d" stays extern (0x2981D0 C + 0x297CC0 asm). C range would be
    0x38D290-0x38D2C8 **only once "%5d" is emitted by C**: the ordering problem is NOT resolved
    (0x294590 is the blocker; [I] alternative: define it in C at its position, e.g. `const char
    D_0038D2A0[] = "%5d";`, and pass it from the asm, untested).
  - .sdata: [0x39C120 / 128 / 130 / 138 / 140 asm users 0x299220, 0x2916A0 / 0x2962F0] | 0x39C148,
    150, 158, 160, 168 (8 each, 0x2948C0) | 0x39C170 (5, 0x296F50) | [0x39C178, 0x39C180 (0x29B0B0,
    parked), 0x39C188 (0x29B250)] - C run 0x39C148-0x39C175 is sandwiched by asm-owned items on
    both sides (mwccgap has no INCLUDE_DATA: keep as is until those users are C).
  - .data: 0x36CB10 (0x10, `s16[8]` template, 0x2948C0), between D_0036CAF0 (user not checked) and
    D_0036CB20 / 24 / 28.. (0x29B250, asm) - sandwiched as well.
- **Must stay externs:** "%4d" D_0038D2C8; D_0038C9F0 (another unit's, also ModelSugo6); D_0038D300;
  D_003982A0 (0x294590) / D_003982A4 (0x2948C0) / D_003982AC / B0 / D_00398300..14 / D_00396490 / 94
  / D_003893C4 (pointer words in other units' map ranges, single users here); D_0039C4C0 (.sbss
  camera pointer, MotionManager etc.); all .bss.
- **.bss:** the work block starts at 0x5C1290, 0x5A4 bytes (to 0x5C1834); not defined in C.
- **Unit boundary [I]:** tu_0028CC60 (0x28CC60-0x28CD50) is very probably this unit's first two
  functions: func_0028CC60 is `func_001B1460(D_005C1290.img[i], j, pos, a, c, b, sx, sy)`, the
  same shape as this unit's func_0028CD50 family, and reads PsWork.img (not re-checked at file-map
  level).
