# Batch 51: PartsSugo6.c, third group (harness only)

Scope: `staging/PartsSugo6.c` only (harness, no build), session cap 20 never-attempted functions,
8 runs per function (12 for 0x28DA20 / 0x29C020).

**Result: 15 attempted, 13 MATCH, 2 parked.** The unit is now 61 of 87 functions, 26,080 of
66,352 bytes (39.3%; batch 47: 48 / 18,416). Final harness run on the whole file:
`mwcps2-3.0.1b210-060308 -O4,p ... 61/61 match`, exit 0, `--data` clean (`.rodata size 0xd @
0x38d290`, `.rodata size 0x18 @ 0x38d2b0`, `.sdata size 0x5 @ 0x39c170`). Gain: 7,664 bytes.

Not attempted (stopped early on context): 0x29BD70 (0x290, VU0: an init block of ~100 stores,
see "What remains"), 0x294590 (0x330, FPU), 0x28DA20 (0xBD0, characterised below), 0x29C020.

## Per-function table

"runs" = compile-compare runs that served the function (whole-file and variants runs count once
for every function they served, confirmation runs included).

| addr | size | VU0/FPU | result | runs | helpers / data / notes |
|---|---|---|---|---|---|
| 0x291330 | 0x160 | FPU | MATCH | 1 | text box: func_001475B0 layout, frame 0x28D210, `h += 0x10; w += 0x10;` written in both arms, icon via func_0028CD50 |
| 0x291490 | 0x210 | - | MATCH | 2 | switch 0..3 picks one of four frames; `w += 0x10` BEFORE the four font stores, `h += 0x18` after (load order) |
| 0x292780 | 0x210 | - | MATCH | 4 | `if (vis == 0) return;` (new idiom 1), `x += 0x1C` / `x += 0x78` on the parameter, `SG_GAME->ord[(u32)i]` |
| 0x292990 | 0x240 | VU0 | MATCH | 3 | vu0Micro00 + 2x vu0FTOI4Vector (include/vu0.h); `f32 r = (u32)rand() % 60;` (new idiom 4); func_00105AE0 has ONE argument |
| 0x293030 | 0x3C0 | - | MATCH | 2 | PS_SPR_X sprite + two full-screen gradient quads (im_manager 0x228310 form) |
| 0x295100 | 0x1B0 | - | MATCH | 1 | sprintf + three font draws; `char *const` rodata pointer words (D_00398314 loaded once, CSE'd across calls) |
| 0x296C30 | 0x230 | - | MATCH | 1 | **owns jump table 0x38D2B0 (0x18, 6 cases)**; `n` unset on the default path; func_001A7D60 (9 ints) |
| 0x296F50 | 0x170 | - | MATCH | 1 | **owns .sdata template 0x39C170 (5 bytes)**: `u8 t[5] = {0, 2, 3, 4, 1};` (lb/sb copy loop) |
| 0x2981D0 | 0x1C0 | - | MATCH | 1 | font state stores in source order; "%4d" through `extern char D_0038D2C8[]` |
| 0x298C20 | 0x240 | - | MATCH | 1 | 0x292780's sibling (see families); rank search `for (j...) if (k == rank[j]) break;` |
| 0x298E60 | 0x3C0 | - | MATCH | 3 | 8-icon grid via PS_SPR; `i / 4`, `i % 4` signed |
| 0x29A060 | 0x220 | - | MATCH | 1 | two switches (beq chains); 5th argument 3 = the compare constant kept in t0 (guide §6) |
| 0x29A280 | 0x340 | - | MATCH | 6 | vu0CopyVector; D_005C5DB8 as a >8-byte struct view; fresh loop variable for the unrolled fill (new idioms 2, 3) |
| 0x298390 | 0x200 | - | **parked 95.2%** | 6 | 10 bad, store/lui scheduling of six font stores at the loop end; form in `#if 0` |
| 0x29B0B0 | 0x1A0 | - | **parked 66.7%** | 6 | 51 bad, preamble scheduling around a rolled 8-byte clear loop; form in `#if 0` |

No function uses a VU0 helper outside `include/vu0.h` (now included by the file; nothing defined
locally). No pragmas.

## Runs and bytes per run

21 compile-compare runs (8 whole-file, 2 `-f --diff`, 11 variants) plus one final confirmation
run and one variants check (0x298E60 with PS_SPR_X: 44.6%, so two macros).

| run | kind | new MATCH bytes |
|---|---|---|
| 1 | whole file, 8 drafts | 1,600 (0x291330, 0x295100, 0x296F50, 0x2981D0) |
| 2a-6a | variants 0x29B0B0 (5 runs) | 0 (parked) |
| 2b, 3b | variants 0x292780 | 528 |
| 7 | whole file (+0x29A060, 0x296C30, 0x298C20 drafts) | 2,208 (0x291490 + the three) |
| 8-11 | variants / diff 0x298390 | 0 (parked) |
| 12, 13 | whole file (0x293030, 0x298E60, 0x29A280 drafts; macro fix) | 1,920 |
| 14-16 | diff, whole file, variants 0x29A280 | 832 |
| 17-19 | whole file, variants, whole file 0x292990 | 576 |

7,664 bytes in 21 runs: **365 bytes per run** (batch 47: 738, batch 45: 364).

## Sibling families

Pairwise similarity of the normalised listings (`scratch_batch51/sim.py`, difflib ratio with
registers kept, constants / labels stripped) found no near-copies among the 17 small functions
(best 0.49, 0x292780 / 0x298C20). Families found by reading:
- **PS_SPR / PS_SPR_X** (new macros): one 0x80-colour sprite through func_00105980 /
  func_00105A20 with texels `t << 4 | 8` and a FIXED y scale (`sy * 8 + 0x7900` = PF_Y with
  SPR 0x154 = 2; `sy = y * 640 / 480 * 448 / 512`, the height scaled the same way at compile
  time: 0x20 -> 0x24). Users: 0x298E60 (store order RGBAQ, UV0, UV1, XYZ0, XYZ1 = PS_SPR) and
  0x293030 (XYZ0, XYZ1 first = PS_SPR_X; 0x298E60 with PS_SPR_X: 44.6%; 0x293030 with the
  colour-first order (and the old `* 16 + 8` texels): 89.0%). Macros, not inline functions: the arguments must be read after func_00105980.
- **0x292780 / 0x298C20**: the same per-player row (func_002922D0, the two 0x95 / piece sprites
  and the third sprite); 0x298C20 adds the rank lookup and func_00298590. Written out twice (the
  constant parts differ in y, alpha and the third sprite); a macro would need 8 parameters.
- **0x29A060's two switches**: the same five cases on two state bytes (written out).

## 0x28DA20 and the frame family (characterised, not attempted)

0x28DA20 (0xBD0, 7 int parameters like the family, image 0x98, `w` / `h` minimum 0xC, `h`
scaled as in PS_FRAME) draws the same 3 x 3 layout as PS_FRAME, in the same order, but only the
middle column (top edge, centre, bottom edge) is a PF_SPRITE (func_00105980 / func_00105A20).
The six side pieces are 4-vertex strips: `func_00105C70(tex, 0)` then 12 qword stores at
0x20..0x78 (RGBAQ, UV, XYZ per vertex; the first vertex's RGBAQ has alpha 0, the second the
`alpha << 24` value - a gradient) and `func_00105D10` to submit. Call sequence: D1C0, (C70, D10),
(980, A20), (C70, D10) x2, (980, A20), (C70, D10) x2, (980, A20), (C70, D10). Plan for it: keep
PF_SPRITE for the middle column, write one strip macro `PF_STRIP(...)` for the six side
pieces (stride 0x18 per vertex), take PS_FRAME's prologue (sy / h scaling, clamps, cw / ch)
with the constants of 0x28DA20; func_00105C70 / func_00105D10 prototypes from tu_001B5390 or
the other four users here (0x2922D0, 0x2962F0, 0x297CC0, 0x298590).

## New idioms (verified here)

1. **Early `return` for a u8 out-parameter test**: `lbu t1, 0x9F(sp); beqz t1` with t1 passed
   on as an `int` argument (no `andi`) came only from `if (vis == 0) return;` before the call;
   `if (vis) {...}`, `if (vis != 0)`, an `int v = vis` local and `u8 vis[1]` all gave `lbu v1;
   beqz v1; andi t1, v1, 0xFF` (0x292780):
   ```c
   func_001B4EF0(&D_005C1290.s.lerp[5], r, &vis, 0, 1.0f);
   if (vis == 0) { return; }
   func_0028DA20(x, y, 0, 0x200, 0x84, vis, 0);
   ```
2. **Unrolled fill after a counting chain needs a fresh loop variable**: `n` advanced by eight
   `f5D0[n++] = k;` stores, then `for (; n < 4; n++)` (also `while`) stays rolled (128 insns);
   `for (i = n; i < 4; i++) e->f5D0[i] = 8;` gives the original's 8x unroll with the overflow
   guards (208 insns, MATCH; declaration order of `i` / `n` irrelevant; 0x29A280).
3. **A pointer member of another unit's block: its own label as a struct view > 8 bytes**.
   `D_005C5C30.e` (member at 0x188) kept 0x188 in the load (`lw 0x188(a0)`, not folded into
   `%lo`); `extern PsObjE *D_005C5DB8;` became gp-relative; an incomplete array would not be
   reloaded after the pointer stores. `typedef struct { PsObjE *e; void *f; void *mdl0; } PsSgE;
   extern PsSgE D_005C5DB8;` gives `lui; lw %lo(D_005C5DB8)` reloaded after every store.
4. **Unsigned remainder to float through a float local**: `f32 r = (u32)func_00102090() % 60;`
   puts the conversion in f1 before the 2*pi constant (`mul.s f1, f0(2pi), f1`); a `u32 t`
   local converted inside the expression loads the constant first (12 bad). The `0.0f + v.y +
   2.0f * s` (adda.s 0, v.y; madd.s) had to come BEFORE `v.z -= c` (0x292990).
5. **Texel `t << 4 | 8` as an OR**: `t * 16 + 8` gives `addiu 8` and folds `(i * 32) * 16` into
   the loop IV (`addiu s3, 0x200`); `((t) << 4) | 8` keeps the original `sll 4; ori 8` on the
   `i * 32` IV, and `(sel * 32) << 4` still folds to `sll 9` outside the loop (0x298E60,
   0x293030).
6. **Address of a local colour block hoisted into an s-register when passed as `int`**:
   `func_0028CF00(..., (int)col, ...)` in a loop kept `&col` in s1; with the parameter typed
   `u8 *a` the address is rematerialised per iteration like the original (func_0028CF00 still
   matches, casting `(int)a` for func_001B0E20; 0x29B0B0, parked for another reason).
7. **Constant-count byte clear that stays rolled**: `if (b) do { *b++ = 0; } while (--n);`
   (any `do / --n` form, or `#pragma opt_unroll_loops off`) gives the original's 5-insn loop;
   `while (n)`, `for (; n; n--)`, `while (n--)` and a volatile pointer are unrolled 8x. The
   same NULL-tested clear loop is at 0x29967C (16 bytes) and tu_00332E20 0x33603C.
8. **Aggregate initialiser of an s16 array vs a struct**: `s16 r[4] = {x + 0xE, y + 6, 0x88,
   0x18};` copies all four template halfwords and then overwrites r[0..1]; the same as
   `struct { s16 x, y, w, h; }` loads only the two constant members (the original; 0x29B0B0).

Confirmed (already in the guide): a constant compared just before calls is their argument (t0 =
3 in 0x29A060); `char *const` rodata pointer externs are loaded once and kept across calls
(0x295100) and hoisted out of loops (0x298390); empty `case` / `break` lists for a beq-chain
switch (0x29A060); a 7-case jump-table switch with an unset default (0x296C30).

## Parked

- **func_00298390** (0x200): best 95.2% (126/126, 10 bad). Certain: `u8 sel`, the packet, the
  hoisted const string pointers, the switch on i, the store ORDER A4, A8, B8, AC, B0, B4 at the
  loop end. Residual: the lui / constant scheduling of those six stores (ours materialises 1 one
  slot early and pairs the B0 / B4 luis; the original puts `i++` right after the first store).
  Tried: volatile externs, a struct view of the six words, an inline, chained stores, five
  store orders, an explicit `i++` before the stores (all 10-21 bad).
- **func_0029B0B0** (0x1A0): best 66.7% (102/102, 51 bad) with the rolled clear (idiom 7) and
  the struct templates (idiom 8); 77.5% (33 bad) with an unrolled clear. Certain: the 8-int
  prototype (`u8 sel` = t3, w / h passed through to func_001A9110), the .sdata templates r
  (0x39C178, 8 bytes, only +4 / +6 referenced) and q (0x39C180, 8 bytes), func_0028CF00's colour
  pointer. Residual: preamble scheduling - ours sets the clear's pointer / count at the top and
  stores r.x first; the original sets them right before the `beqz` and stores r.y first.

## Types and prototypes (certain unless marked [I])

| type | certain |
|---|---|
| `PsSub` (D_005C1310) | adds `lerp[6]` (`PsLerp`, = Bullet.c `BulletLerp`, 0x14 each) at 0x288 [I: count; 0x288, 0x29C, 0x2EC used] |
| `PsLerp` (0x14) | Bullet.c's BulletLerp: `s16 cur[4], tgt[4]; u8 f10, f11, len, time;` (func_001B4EF0) |
| `PsObjE` / `PsSgE` | ModelSugo6 SgObjE (0x5E0: `f5C0` QVec, `f5D0[4]`), D_005C5DB8 view {e, f, mdl0} |
| `PsAnim` / `PsAnimHdr` | the 0x24-byte object at PsWork.f6C: f8 -> header with `u16 f8` (width) and `u32 fC` (count) [I: names] |
| `PsIVec` | `int x, y, z, w` aligned(16) (vu0FTOI4Vector output) |

Prototypes found: `int func_001B4EF0(PsLerp *l, s16 *out, u8 *outb, int linear, f32 scale)`
(Bullet.c, C), `void func_001A9110(7 ints)` (tu_001A8A00 frame), `void func_0030F810(7 ints)`
(as saveload's nonmatching), `void func_001A7D60(9 ints)` (tu_001A7B50 number draw), `void
func_00289970(int n, int *out)` (tu_00289490: players in rank order), `void func_0030B500 /
func_0030B2C0(void *buf, int x, int y, int a, int *b)` (font variants), `void
func_001AD6D0(char *, int, int)` (as StateConfig), `u64 func_00107080(void *tex, int a, int b,
int c, int w, int h)` (as im_manager), `void *func_00105730(void)` / `void func_001057D0(void *,
int)` (as im_manager), `int func_00251250(QVec *out, void *pos)` [I: world -> screen],
`void func_00105AE0(u64 *p)` (ONE argument), `void func_00143ED0(void *o, int k, int c)`.
This unit: `void func_002922D0(int k, int x, int y, int a, int b)` and `void
func_00298590(int k, int x, int y, int a, int b)` (asm, from their callers), and the new
functions' own prototypes as written in the file.

## What remains

- Parked (3): 0x298390, 0x29B0B0 (above), 0x29A6F0 (batch 47).
- Below 0x400, never attempted (2): **0x294590** (0x330, FPU) and **0x29BD70** (0x290, VU0): the
  board-UI init - func_00101440(1), f588 = f507 = 0, func_00179EC0(s) (camera), the QVec at
  PsSub+0x1D0 = (0, 0, 0, 1) through its own labels, `D_0039C4C0 = s` (gp-relative), vu0AddVector(
  +0x1C0, +0x1D0, D_0038D300), vu0CopyVector(+0x240, +0x1D0), then ~100 stores into PsSub
  (0x240..0x25C floats, 0x260, 0x300, 0x500..0x515 bytes, func_00118BC0(+0x505, 2), func_00292C20,
  f588 = f507; f507 = 0, the six lerps 0x288..0x2FF) and func_00299BF0. Budget it as an init-
  block order puzzle (guide §6 "Init blocks": generate store orders in one variants file).
- >= 0x400 (21): 0x28DA20 (plan above), 0x29C020 (batch 47 preparation), 0x290F20, 0x2916A0,
  0x291D20, 0x2922D0, 0x2933F0, 0x293B70, 0x2948C0, 0x2952B0, 0x295CA0, 0x2962F0, 0x2970C0,
  0x297CC0, 0x298590, 0x299220, 0x299650, 0x299BF0, 0x29A830, 0x29B250, 0x29C7A0.

## For promotion (whole unit)

- **Linkage / order:** `static void func_0029BA10(int j, f32 *pos)` above func_0029C020 (t7
  live; its only caller). All other functions plain globals in address order. No pragmas.
  func_0028CE50 `(int i, s16 *r, s16 *q, int a, int b, f32 sx, f32 sy, int c)`; func_0028CF00
  `(int i, s16 *r, s16 *q, u8 *a, int b, int c, f32 sx, f32 sy)` (colour pointer).
- **Macros and where they sit:** `PF_X`, `PF_Y`, `PF_SPRITE`, `PS_FRAME` above func_0028D210;
  `PS_UV`, `PS_SY`, `PS_SPR`, `PS_SPR_X` there too (users 0x293030 / 0x298E60). The LCG inlines
  `ps_rand` / `ps_rand_raw` (= tu_00151020 `rand_sp` / `rand_raw`). The file now includes
  `vu0.h` (vu0CopyVector, vu0Micro00, vu0FTOI4Vector).
- **Declarations for shared headers:**
  - `include/cmnparts.h` (the other agent's): this unit relies on func_001B0E20 (14 args, `int a`
    12th), func_001B1460 / 15B0 `(CpBuf *, int, f32 *, int, int, int, f32, f32)`, func_001B1890
    `(CpBuf *, int, 5 ints, u8 a, int, int)`, func_001B18F0 (14 args), func_001B1970 `(CpBuf *,
    int, int, f32 *, int, int, int, f32, f32)` - reconcile widths / order at promotion.
  - a sugoroku header: `SgBits`, `SgPl`, `SgGame` (+ `ord[4]` 0x313A), `SG_GAME`, the 0x2E48 key
    view [I], `PsObjB` = SgObjB, `PsObjE` = SgObjE, `PsSgBlk` = SgBlk (with `e` at 0x188),
    `PsSgE` / D_005C5DB8. **Conflict:** ModelSugo6.c declares D_005C127A / 7E / 7F as `u8[]`; this
    unit needs `SgTurn D_005C127A` (keep both unit-local or re-verify ModelSugo6 with the struct).
  - `PsWork` / `PsSub` / `PsPadW` / `PsLerp` (+ `extern PsWork D_005C1290`) once tu_0027C110,
    tu_0028CC60 or tu_00327170 (reads lerp[5] = D_005C15FC) becomes C; `PsLerp` = Bullet.c's
    BulletLerp (move that typedef into a header and use it here).
  - `include/types.h`: the batch 45 / 47 items, plus `extern int D_0047C0A4[] .. D_0047C0B8[]`
    (font.c draw state; MovieTelop declares B4 locally), `func_001AD6D0`, `func_00107080`,
    `func_00105730`, `func_001057D0`, `func_00105AE0(u64 *)`, `func_001A9110`, `func_0030F810`,
    `func_001A7D60`, `func_00289970`, `func_00251250`, `func_00143ED0`, `func_0030B500`,
    `func_0030B2C0`, `func_001B4EF0` (Bullet.c).
- **Callers in other units:** as batch 47 (tu_00327170, StateBattle, tu_00337D30, tu_0027C110
  call 0x29C750 / 0x29BC70 / 0x29BCF0 and the batch 45 functions). All batch 51 functions are
  called only inside the unit (refs not re-checked for every one [I]).
- **Rodata / sdata the C emits** (address, size, owner): "PartsSugo6.c" 0x38D290 (0xD;
  0x292BD0 / 292CB0 / 292F50 / 293AB0), jump table 0x38D2B0 (0x18; 0x296C30), `.sdata` template
  0x39C170 (5; 0x296F50). **Ordering problem for the real build:** between 0x38D290 and 0x38D2B0
  lie "%5d" 0x38D2A0 (func_00294590, asm) and "%02d" 0x38D2A8 (func_002948C0, asm); the real
  object would place the jump table right after "PartsSugo6.c". So 0x296C30 can be promoted only
  together with 0x294590 and 0x2948C0 as C (or with those strings defined in C in address order).
  The same holds for .sdata: 0x39C170 is preceded by 0x39C138..0x39C16F (asm users 0x299220,
  0x2916A0 / 0x2962F0, 0x2948C0) and followed by 0x29B0B0's templates (0x39C178, 0x39C180) and
  0x29B250's (0x39C188). Must stay externs while their users are asm: "%4d" 0x38D2C8 (also
  0x297CC0), D_0038C9F0, D_0038D300, the other unit rodata (0x38C9FE-0x38D390) and .sdata
  (0x39C138-0x39C190) items.
- **Other units' rodata used through externs:** `char *const` words D_00396490 / 94 (rodata
  file block 0x38F590, tu_002F9D10's map range), D_003982AC / B0 and D_00398300..14 (tu_00308A80's
  map range), D_003893C4 (0x37C528 block). Each has a single user here: check at promotion
  whether they (and the strings they point to) are really this unit's data placed by the
  linker elsewhere.
- **.bss:** the work block starts at 0x5C1290 and is 0x5A4 bytes (map: 0x5C12FC-0x5C1834 unit-
  private); D_0039C4C0 (gp-relative word set by 0x29BD70; owner not checked) not yet placed. Keep all as externs.
- **Unit boundary [I]:** tu_0028CC60 (0x28CC60-0x28CD50) is probably the first two functions of
  this unit (not re-checked).
