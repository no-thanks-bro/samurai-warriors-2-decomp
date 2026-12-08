# Batch 131 (real build): tu_00258A10 complete, tu_00196E60 complete, tu_002BBF00 +2

Queue item 131.

## Summary

- **Item 1 (tu_00258A10 group 2)**: `staging/tu_00258A10.c` (batch 132) copied over
  `src/tu_00258A10.c` and the `.rodata` range of its five jump tables set
  (`tu_00258A10,c,0x258A10-0x25CDA0,0x38AD40-0x38AEF0,,`). sha1 OK at the first build;
  **43 functions added, the unit is 88 / 88 C**. `staging/tu_00258A10.c` deleted (no parked
  files). The header candidates of batch 132's promotion list were moved (below).
- **Item 2 (tu_00196E60)**: **29 functions added, all MATCH; the unit is 33 / 33 C.** 24 matched
  at the first "draft all, compile once" run, the other five in 1-2 variant runs each. The unit's
  `.bss` is now one struct (`T196Mats D_004DDFC0`, 0xAF0 bytes). New `include/tu_00196E60.h`.
- Repaired on the way: `nonmatching/tu_002BBF00/func_002C04C0.c` was BROKEN since batch 129
  (its `unused` parameter was `int`, the unit's prototype says `u8`); now OK at 98.9% as before.
- Progress after items 1 and 2: 33.078% (2194 / 4974 functions; the batch started at 2122).
  `tools/harness_all.py` 73 units clean, `tools/check_parked.sh` 113 OK, 0 broken.
- **Item 3 (tu_002BBF00)**: 0x2BD0F0 and 0x2BFA60 **MATCH** (the unit is 20 / 24 C), each with
  one loop pragma on the function (`opt_dead_assignments off` / `opt_loop_invariants off`).
  Nothing parked. Second commit of the batch.

## Item 1: the merge and the header moves

- `src/tu_00258A10.c` = the staging file; only the first comment lines changed. No promote.py
  (the staging file had no placeholder). `tools/rodata_range.py tu_00258A10`: the five tables
  jtbl_0038AD40 / ADA0 / AE00 / AE60 / AEC0, each `ok`.
- **New `include/tu_00258A10.h`** (includes `types.h`): the 18 global functions with the
  definition's types. Removed the local copies in effect.c (`func_0025C1A0`), ItemModel.c
  (`C710`, `C780`), SecretsScene.c (`CD50`), tu_00151020.c (`C020`, `C3B0`, `C9D0`),
  tu_00161620.c (`CD50`), tu_001D5740.c (`C020`, `C3B0`), tu_002488C0.c (`BF70`, `C4B0`,
  `CBC0`); each of those units includes the header now.
  - Type conflict resolved: `func_0025C9D0(Chara *, u8 k)` (tu_00151020.c had `int k`; its one
    call passes `c->f15A`, a u8 member - the unit still matches).
  - The four standalone parked files of tu_00151020 (`func_00152B30.c`, `func_00156AF0.c`,
    `func_00159190.c`, `func_0015EB70.c`) still declare `func_0025C9D0(Chara *, int)` for
    themselves; they do not include the header and still compile at their scores.
- `include/effect.h`: `int func_001CF000(int id, int x, int b, int c)` and `int func_001CF3D0(int
  k, QVec *x)` (effect.c had `Vec *` = `typedef QVec Vec`; copies removed from effect.c,
  tu_002488C0.c, tu_00257480.c, tu_00258A10.c).
- `include/types.h`: `int func_00277F70(Chara *)` (copies removed from ItemModel.c,
  tu_00151020.c, tu_00258A10.c).
- Not moved: `func_0024A690` (only tu_00258A10.c), batch 132's unit-private macros / inline.
- Idioms of batch 132 copied into guide §6 (block "tu_00258A10 group 2").

## Item 2: tu_00196E60 (the stage object tables)

The unit: the stage pack's tables (count, ids, positions, two per-entry arrays), counters, the two
matrix tables of batch 97, four object slot lists and the draw distances. Its `.bss` is one block:

| offset | label | member |
|---|---|---|
| 0x000-0x02C | D_004DDFC0-DFEC | `n`, `f04` (u16 *), `f08` (QVec *), `f0C` (f32 *), `f10` (u8 *), `f14` (= n), `f18` / `f1C` / `f20` / `f24` / `f28` (counters), `f2C` (flag) |
| 0x030 / 0x530 | - | `a[2][10]` / `b[2][10]` (`T196Mat`, batch 97) |
| 0xA30 | D_004DE9F0 | `Obj70 *fA30[4]` |
| 0xA40 | D_004DEA00 | `Obj70 *fA40[4]` |
| 0xA50 | D_004DEA10 | `Obj70 *fA50[32]` (batch 97's `Obj_197620 *D_004DEA10[32]` folded in) |
| 0xAD0 | D_004DEA90 | `f32 fAD0[2][3]` |
| 0xAE8 / 0xAEC | D_004DEAA8 / AC | `ModelInst2 *fAE8`, `Obj70 *fAEC` |

0xAF0 = the size func_00197860 clears; GameState D_004DEAB0 follows directly.

| address | size | static | runs | what made it match |
|---|---|---|---|---|
| 196E60 | 0x20 | yes | 1 | draft (`u16` return) |
| 196E80 | 0x20 | no (tu_00352ED0) | 1 | draft (`QVec *`) |
| 196EA0 / 196EC0 | 0x20 | yes | 1 | draft (`f32` / `u8` return) |
| 196EE0 | 0x90 | no | 1 | draft; the static getters above it keep a0 / a1 (guide §6) |
| 196F70 / 196FA0 / 197000 / 197060 | 0x10 | no | 1 | draft |
| 196F80 | 0x20 | no | 1 | `return T196.f20++;` |
| 196FB0 / 197010 | 0x50 | no | 1 | `if (f2C) return f18++; return f24++;` |
| 197210 | 0x90 | no | 2 | `(0x18 >> mode) & 1`; `f32 *r = T196V->fAD0[k];` (cast view) |
| 1972A0 | 0x30 | no | 1 | draft (direct member) |
| 1972D0 | 0x50 | no | 1 | draft |
| 197320 | 0x50 | no | 2 | `o == T196.fA30[i]` (operand order of the `bne`) |
| 197370 | 0x70 | no | 1 | draft |
| 1973E0 | 0x20 | no | 1 | draft |
| 197400 | 0x170 | no | 2 | if / else instead of an early return; `< 0x8FU`; `Obj70 *o;` before `u32 i;`; `(o - base) / sizeof(Obj70)`; `b198_3` |
| 197570 / 1975E0 | 0x40 | no | 1 | draft (pointer loop as batch 97's 0x197620) |
| 1975B0 | 0x30 | no | 1 | draft |
| 197690 | 0x100 | no | 2 | `u32 i;` declared before `Obj70 *o;` |
| 197790 | 0xC0 | no | 2 | the same |
| 197850 | 0x10 | yes | 1 | empty |
| 197860 | 0x120 | yes | 1 | draft (`T196.f14 = T196.n;` reuses the loaded value) |
| 197980 / 1979D0 / 197A10 | 0x50 / 0x40 / 0xA0 | no | 1 | draft |

"Runs" = mwcc_try compiles including the function. Linkage from `tools/users.py --unit-funcs`:
static = only callers in this unit. 0x197620 (batch 97) now reads `T196.fA50` with `Obj70 *` and
an inline `t196_idle` (same code).

**Header changes**
- New `include/tu_00196E60.h` (types.h, model.h): the functions C units call, with the
  definition's types. Stage.c, StgTexture.c and tu_001E2F60.c dropped their local copies and
  include it. Two return types widened: `int func_00196FB0` and `int func_00197320`
  (StgTexture.c had `void`; it ignores the results - same code). func_00197370 takes
  `ModelInst2 *` (tu_00196E60.c includes model.h; `fAE8` is `ModelInst2 *`).
- **Type conflicts left** (Stage.c keeps local copies; not in the header): func_00197690 /
  func_00197790 are `u8 *(u8 *p)` (save / load the objects' f69 bytes, returns the end), but
  Stage.c declares `void (void)` / `void (int)`; Stage.c's func_00193CD0 calls func_00197690()
  with a0 passed through from its own caller - its real form is probably `func_00193CD0(u8 *p)`.
  func_001979D0 / func_00197A10 take `T196Pack *` (a pack: count + offsets), Stage.c passes ints
  from the scratchpad. Fixing these means changing Stage.c's functions and their prototypes
  (Stage.h, callers) - left for a header clean-up.
- `include/types.h`: Chara bits `b198_2`, `b198_3` (byte 0x198 = `b198_0` .. `b198_3` + `s8 : 4`).
- `include/StgTexture.h`: `func_001FC9F0(u32, u32)`, `func_001FE9B0`, `func_001FEA60(u32, u32,
  u32)`. `include/ObjAction.h`: `func_002BB610`, `func_002BB640` (ObjAction.c dropped its forward
  declaration), `func_002BB7B0`.
- `D_0036DFA0` (the .data draw table of tu_00300360) is declared in both tu_00300360.c and
  tu_00196E60.c with the same type: a header candidate (`tu_00300360.h` does not exist yet).

**Unit boundary** (item 2 asked for observations on tu_00197AB0): nothing ties the two. No
function of tu_00196E60 is called from tu_00197AB0 and vice versa (`tools/users.py
--unit-funcs`), D_004DDFC0's labels are used only by tu_00196E60, and its last function
0x197A10 has no static callee across the boundary. This agrees with batch 134 (tu_00197AB0 is its
own file). The file map's `.bss` row 0x4DDFC0-0x4E02AA is too wide for this unit: its block ends
at 0x4DEAB0, where GameState D_004DEAB0 starts (no tool reads `.bss` rows; not changed).

## New idioms

In guide §6, block "tu_00196E60, the stage object tables": static getters keeping argument
registers; `return D.f++`; a member through a cast view plus pointer local; `(0x18 >> mode) & 1`;
a pointer difference divided by `sizeof`; `< 0x8FU` for `sltiu`; if / else instead of an early
return for a `b; nop`; loop pointer / counter declaration order.

## Item 3: tu_002BBF00 0x2BD0F0 and 0x2BFA60

**0x2BD0F0 (0x5D0) - MATCH.** Not a copy of ScenePreBattle's func_002D4CE0 (0x480): that one
draws a pack's images (`CpBuf`, the `PB_SLIDE` macro) and tests flag 2 of D_004E2F70 inside the
loop. 0x2BD0F0 is the two-selection sibling of this unit's 0x2BCC40: the ALPHA packet, two cursor
bars through func_0030C330 (sel[0] / sel[1], dark while `off[j]` is set - ScenePreBattle.c's
func_002D9870 draws the same pair), then 0x2BCC40's sliding entries with fixed textures; an
entry of kind 6 is bright when it is sel[0], the others when they are sel[0] or sel[1].
- Seven C runs ended at 7 bad (98.7%): the original keeps `andi s6, v1, 0xFF` (the u8 `a =
  128.0f * s;`) at the end of each arm of `if (q->k == 6) {...} else {...}`, plain C sinks the
  two identical moves into the join. Tried: `a` after the join (65 bad), inline / ternary /
  casts / function-level or block-level locals / switch / two ifs / goto arms / `u32 a`.
- Run 8, one variant per optimisation pragma on the best C: **`#pragma opt_dead_assignments
  off` = MATCH**; opt_lifetimes / loop_invariants / dead_code / scheduling 7 bad (no effect),
  peephole 46 bad, opt_propagation 217, opt_common_subs 278.
- Prototype changes: the fifth parameter is `int *off`; func_002BDFE0's `p` is `int *` now (its
  calls pass it on; still MATCH); `func_0030C330(int x, int y, int w, int h, int z, int a, int b,
  int c, u8 d)` declared locally (the seventh argument is the bar's y; ScenePreBattle.c has the
  same prototype - a header candidate).

**0x2BFA60 (0x730) - MATCH in 8 runs.** Player p's page of new items: func_002DA280, the
window func_002BEE40 (still asm) through the interpolator D_005C4CD8, then - unless the window
is still moving - the kind-0x28 cell when func_002BBF90 says it grew, and a 4 x 10 grid (one
texture per column: 0x3F65 / 69 / 68 / 66) for each kind func_002BBF00 says grew; a cell is grey
0x80 when its count byte is new (`tb_new`: not 0, bit 7 clear), else 0x4A, plus a glow sprite
func_002BF6C0.

| run | best | what |
|---|---|---|
| 1 | 67.5% | template draft from 0x2BCC40 / 0x2BF6C0 |
| 2 | 69.2% | `u32 x, y` used as `(int)x` / `(int)y` (rule B: y * 640 no longer strength-reduced); a cell inline with `int alpha` 47% |
| 3 | 96.1% | `(int)a` in the first RGBAQ (80.5%), + `#pragma opt_loop_invariants off` (91.3%), + base pointer `t = &TB_GS->chara[ch]` and `t->fC5[j * 10 + i]` without the byte pointer (96.1%) |
| 4 | 98.9% | `int j;` before `int i;` (registers of i / j); `y += 0x14, i++` (latch order) |
| 5-7 | 99.8% | the for-init order (`j, t, x` 2 bad); an explicit `k += 10` for j * 10 in the order `j, t, k, x` (1 bad) |
| 8 | MATCH | `func_002BBF00(p, i + k)` (operand order of the `addu`) |

Without the pragma MWCC hoisted `x * 16 + 0x7000`, `(x + 0x70) * 16 + 0x7000` and `x - 0xD`
out of the inner loop, which pushed p, j * 10 and the base to the stack (frame 0xF0 vs 0xB0).
New in the unit: the inlines `tb_new` / `tb_rgba`, `extern TbLerp D_005C4CD8`, the prototype
of func_002BEE40 (`u8 a` as its fifth argument - the caller passes the u8 `a`).

## For the next review

- `#pragma opt_dead_assignments off` matched a residual of the kind "identical assignment at the
  end of both arms, merged into the join by ours". Worth trying on parked files with that
  description (a quick pragma sweep over their best variants: one variant per pragma, as in run
  8 above, costs one compile).
- tu_002BBF00 has 4 asm functions left: 0x2BC070, 0x2BE460, 0x2BEE40 and 0x2C04C0 (parked,
  98.9%). A pragma sweep on the parked one (dead_assignments / loop_invariants / lifetimes /
  dead_code / strength_reduction / unroll_loops off) changed nothing: 12 bad each.
- Header candidates: `func_0030C330` (tu_002BBF00.c and ScenePreBattle.c), `D_0036DFA0`
  (tu_00300360.c and tu_00196E60.c); Stage.c's type conflicts with tu_00196E60 (item 2 above).
