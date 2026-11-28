# Batch 71: SceneMugenSel complete (4 large functions); StateShop large functions (real build)

**Summary.**
- Part 1: SceneMugenSel's last four functions MATCH in the build: **func_00324F80** (0x420),
  **func_00326250** (0xBD0, the phase switch / store blast), **func_003246D0** (0x750),
  **func_00323DE0** (0x8F0). The unit is complete: 31 of 31 functions C (+4 functions, 8,240
  bytes). Every function written as a `tools/gen_variants.py` template from the first draft:
  2 / 2 / 4 / 3 harness runs.
- Part 2: StateShop **func_002DFF40** (0x490, FPU), **func_002E3A40** (0x490), **func_002E1BE0**
  (0x530), **func_002E3ED0** (0x640) MATCH: +4 functions, 5,264 bytes; StateShop 33 of 43.
  func_002DE520 is `static` now. 6 / 6 / 4 / 6 harness runs.
- In all: 8 large functions (13,504 bytes), nothing parked, 2 commits (part 1 = 87c893d).
  `tools/check_parked.sh`: 76 OK, 0 broken; harness_all clean after every header move.

Scratch: `scratch_b71/` (git-ignored): `t4F80*.c`, `t6250*.c`, `t46D0.c`, `t3DE0*.c` = the
templates; `cases.py` / `summ.py` / `order.py` = per-case store listings of a jump-table store
blast (described under func_00326250 below).

## Part 1: SceneMugenSel

| addr | size | runs | what made it match |
|---|---|---|---|
| 0x324F80 | 0x420 | 7 (one is a compile error) | the floor-group button: window, "%2d" floor / "%4d" price text, two sprites. 92.8% (y / alpha s-registers swapped, the scaling read from the copy) in every declaration order (120), with a `col` local, inlines, macros; MATCH with the **parameter reused for its scaled value** (idiom 1) |
| 0x326250 | 0xBD0 | 2 | the phase switch: SceneTitle's interpolator commands (`ms_put` / `ms_at` / `ms_to`, the same bodies as st_lerp_put / _at / _to) per record in the original's order of LAST stores, per case: 522 of 522 stores in place at the first compile (`store_decode.py --variants`), 45 bad = case 2's 0x80 / 0x1E registers swapped; run 2 (24 orders of case 2's first four statements): `w->timer = 0x1E;` before the title object's command |
| 0x3246D0 | 0x750 | 4 (one compile error, one placeholder in the head) | phase-4 panel: run 1 19 bad - the money argument of func_002EF4D0 loaded after `W.buf` (idiom 3) and the order of the last three rect stores; MATCH with an `int` parameter for the u32 money and `r[2] = 0x188; r[0] += 0x24; r[3] = 0x1C;` |
| 0x323DE0 | 0x8F0 | 3 | phase-3 panel: run 1 184 bad, both digit divisions computed after the packet call (ours) instead of before it into s0 (idiom 2); an inline `ms_dig` alone changed nothing; MATCH with ONE variable `n` for both digits, `r2[0..3]` in index order and the message index in its own local (`int j = w->sel + 0x21A; D_00388EC0[j]`) |

Linkage / layout changes in the unit:
- **func_00325E50 is `static` now** (its only caller func_00326250 keeps the work-block base in
  t9 across the call - the "static callee keeps registers" rule; it still matches).
- func_00326250's jump table jtbl_00398E30 comes from C now (it was inside the unit's rodata range
  0x398E28-0x398E70 already, migrated with the asm before): `--data` OK, `ninja` OK at once. The
  queue item's question is answered: the range needs no change. "%4d" (0x398E18) and "%2d"
  (0x398E20) stay externs (`D_00398E18` / `D_00398E20`): the file map puts them in saveload's
  range, the price table D_00398E00 before them is shared with StateShop / StatePostBattle asm,
  and the original spaces the two 4-byte literals 8 apart where MWCC 4-aligns literals of <= 4
  bytes (not tried in a build).
- Unit-local helpers: `MS_SY` / `MS_X` / `MS_Y` (ScenePreBattle's PB_ forms), `MS_SPR` (one
  sprite), `MS_COL` / `MS_CELL` (font state), `MS_UV`, `ms_put` / `ms_at` / `ms_to`, `ms_dig`.

### func_00326250 - how the store blast was read

`store_decode.py` ignores branches, and after the call of func_00325E50 it loses the base register
(t9 is kept across the static callee), so the 520 stores of 9 cases came out as one list. Three
small scratch scripts (`scratch_b71/cases.py` = per-label store list with constant tracking from
the funcasm output; `summ.py` = per block, each record's stores; `order.py` = per block, the
records by last / first store) gave the per-case picture in one run each. The cases: 0 = put all
16 records + the title object's (falls into 2), 2 = "to" for 12 records with len 0x1E, 1 = put 9,
then `if (D_0039C894.prev != 0x18) func_00325E50();`, then 5 "to"s, 5 / 4 / 6 / 7 smaller sets;
case bodies in block order 0, 2, 1, 5, 4, 6, 7 (`case 8: break;` keeps the 9-entry table).

## Header moves (each a second C user; harness_all clean, check_parked 76 OK after them)

| declaration | was | now |
|---|---|---|
| `StLerp`, `StObj`, `extern StObj D_005C1830` | SceneTitle.c | `SceneTitle.h` (StObj's `buf` as `struct CpBuf *`); SceneMugenSel.c's `MsLerp` is `typedef StLerp MsLerp;` now |
| `void func_0030B500(void *, int, int, int, int *)` | PartsSugo6.c | `types.h` (tu_0030B0B0, asm) |
| `int func_003238C0(int, u8)`, `func_0031DC50(6 ints)`, `func_0030B610(..., f32)`, `extern char *D_00397810[]` | ScenePreBattle.c | `types.h` |
| `extern char *const D_00388EC0[]` | saveload.c | `types.h` (the message table, StatePreBattle's .rodata) |

New declarations only SceneMugenSel.c uses: `func_0031AA60(int, int, int, int, u8 alpha, int)`
(tu_00315390; its t0 is stored with `sb`), `func_002EF4D0(CpBuf *, int i, 4 ints, int v, int)`
(tu_002EED40 region; `v` int on purpose, idiom 3), `func_00147060(char *, 6 ints)` (font.c),
`extern u32 D_00398E00[]`, `extern char D_00398E18[]` / `D_00398E20[]`.

## New idioms (also in guide §6, "SceneMugenSel (batch 71)")

1. **A parameter read from its argument register for the first computation, copied into an
   s-register later** (`sll v0, a3, 2` before `daddu s3, a3`; ours copied first and computed from
   the copy, with the y / alpha s-registers swapped): the parameter is overwritten with the
   computed value after a copy of it was taken - `int ty = y; ... y = MS_SY(y);`, `ty` for the
   later uses. A separate `int sy = MS_SY(y);` (any declaration order, 120 tried), a copy taken
   after the computation or an inline did not (func_00324F80).
2. **A value computed before a call into an s-register, used only after it**: MWCC moves the
   computation of a single-assignment local below the call (forward substitution); a variable
   assigned twice keeps each computation at its assignment - `n = fl / 10; ms_dig(..n..); n = fl
   % 10; ms_dig(..n..);` (func_00323DE0; a block-local per digit and an inline value argument
   both gave the late division).
3. **A u32 global passed to an `int` parameter is loaded before the other arguments** (the
   conversion node first, as batch 65's byte fields; `lw t2, money` before `lw a0, buf`): declare
   the parameter `int` (with `u32` it loads in argument order; func_003246D0 / 0x323DE0).
4. **Jump-table store blasts**: with all values constant, the interpolator commands in the order
   of each case's LAST stores put all 522 stores in place at once; the remaining register choice
   for repeated constants (0x80 / 0x1E in a2 / a3) follows which constant the case's source uses
   first (`w->timer = 0x1E;` before the first command with alpha 0x80).

## Part 2: StateShop

| addr | size | runs | what made it match |
|---|---|---|---|
| 0x2DFF40 | 0x490 | 6 (one compile error) | record r slot k: random digit (at most 3 of each) and a level `0.78f * (best + 6)` clamped to 19, `(lv + 4 + shop_roll(lv + 0x13)) / 2`, `MIN(v, 0x14)`; `best = MAX(best, func_00183090(t, c))` (macros.h MAX: the callee called twice, as the original). Run 1 57%: func_002DE520 must be **static** (t0 kept across it) -> 75%; the category switch as a **macro on the caller's t** with `case 0: t = 0;` (idiom 5) -> 88% / 97%; then the declaration order `best, c, t, j` first (24 orders, one MATCH). Both jump tables come from C (rodata range unchanged; the later switch's table first, as before) |
| 0x2E3A40 | 0x490 | 6 (one compile error) | state 3 (sale list): `int` return, `int s` (a `u8 s` adds `andi`s), `id` declared before `k`; the busy test as an inline with branches (idiom 6); the u == 1 block with ONE shared `return 0;` (idiom 7); `u8 m = MIN(n, 8);` declared LAST and func_0030B810's 4th parameter `u8` (idiom 8) |
| 0x2E1BE0 | 0x530 | 4 | state 4, the sibling on e280: run 1 65% because `shop_busy` was defined after it (idiom 4); with it above: the id test through `ShopEnt *const e = D.e280;` (declared after `int u = 5;`), `D.n7AA > 1` for `slti at` (the guide's bound-first rule) |
| 0x2E3ED0 | 0x640 | 6 | state 14 (sell list with marks): the same shape; the u == 1 chain as one if / else-if with a shared `return 0;`, and the 0x10 arm inside the else-if chain without its own return (idiom 7: it takes the final block's delay-slot fill, the 0x40 arm's `b` stays unfilled); the remove loop's word array at 0x7F0 written `D.f7D0[i + 8] = D.f7D0[i + 9]` (see below) |

Declarations: `int func_002E3A40` / `int func_002E3ED0` (were `void` in the asm list; the C caller
func_002DE620 ignores the value - unchanged code), `void func_002E18F0(void)` / `func_002E3720(void)`
(parked) added to the asm list, `shop_busy` / `SHOP_CAT` / `shop_roll` helpers, StateShop-only externs
`D_004E584B[]`, `D_004E2E80[]` / `D_004E2E88[]` (int words), `char *const D_00389130 / 4C / 54 / 60 /
68 / 70`, prototypes `func_001B6660(int, int k)`, `func_001B69A0(int u)` (tu_001B5390),
`int func_0030B810(int k, u8 *pos, u8 *cur, u8 m, u8 n)` (tu_0030B0B0; t0 `andi` at entry).

Header moves of part 2 (second C users; harness_all clean, check_parked 76 OK):

| declaration | was | now |
|---|---|---|
| `int func_00183090(int c, int id)` | sc_ctrl.c `int func_00183090(int a)` | `sc_ctrl.h` (StateShop.c includes it). **Type corrected**: two parameters - sc_ctrl's func_00183200 passes its own `k` on in a1; its call is `func_00183090(D_004E2DC4[0], k)` now (sc_ctrl 98/98 unchanged) |
| `char *func_0019D260(u8 *, int)` | ScenePreBattle.c | `types.h` |
| `extern char *D_0037FAE0[]` | ScenePreBattle.c | `types.h` |
| `extern u8 D_004E5723[]` | SceneStageSel.c | `types.h` |
| `void func_001A4910(int)` | StateDemo.c (`extern void`) | `types.h` |

**ShopWork question (for the next StateShop batch):** func_002E3ED0's list-remove loop shifts a word
array at work-block offset 0x7F0 (`lw 0x7F4(D + 4i)` -> `sw 0x7F0(D + 4i)`, i from f7B4 up to n628 - 2,
so up to 0x808 - past the 0x800 block). ShopWork declares `int f7D0[11]` at 0x7D0 (the marks are
f7D0[0..7]); the loop is written `D.f7D0[i + 8] = D.f7D0[i + 9]` (same code). Either the original has a
second array at 0x7F0 (and the work block is bigger than the file map's .bss row says) or the game
shifts the wrong array; the asm functions that use D_005C5C20..28 (func_002E2310) may tell.

## New idioms of part 2 (also in guide §6, "StateShop (batch 71)")

5. **A switch on a value pre-set before it, with a separate `b join; nop` block for case 0**: `t = 0;
   switch (j) { case 0: t = 0; break; ... }` keeps the case-0 block; `case 0: break;` points the table
   entry at the join (4 instructions short). As an inline returning its own `t` the result took the
   lower s-register; a macro assigning the caller's `t` gave the original colouring (0x2DFF40).
6. **A materialised bool with branches** (`beq f, 2, L1; ... bne f, 7, L0; L1: b J; li 1; L0: li 0; J:
   beqz`) = an inline `if (f == 2 || f == 7) return 1; return 0;`; `return f == 2 || f == 7;` gives
   `xori; sltiu` (0x2E3A40).
7. **Delay-slot fill of the final return block**: the FIRST arm in layout that falls into the final
   `return 0;` takes the fill (`b epilogue; daddu v0, zero`), later arms keep `b L; nop`. An early arm
   that looks like `b epilogue; daddu v0` followed by later unfilled `b L; nop` arms = that early arm
   has NO own `return 0;` - it is part of the if / else-if chain (0x2E3ED0's 0x10 arm). Arms with their
   own `return 0;` all show the filled form. The same in a nested block: an `if (u == 1) {...}` whose
   arms all end in one `return 0;` after the chain (0x2E3A40 / 0x2E3ED0: the `n628 >= 8` arm `b J;
   daddu v0` into the shared block, the `return 1;` arm straight to the epilogue).
8. **A `u8` local passed to an `int` parameter gets a second `andi` at the call** (the original: `andi
   s0` at the assignment, plain `daddu a3, s0` at the call) = `u8` local AND `u8` parameter; the local
   declared last of the scalars for its s-register (0x2E3A40; `int m = (u8)...` with either parameter
   type kept the `andi`).
9. **An inline used before its definition is an implicit extern call** (no error, a real `jal`): every
   short-lived value moved into s-registers and the frame grew (0x2E1BE0 run 1, 65%). Define a shared
   inline above its first user.

## What remains

- SceneMugenSel: complete (31 / 31). Possible follow-up: "%4d" / "%2d" (0x398E18 / 0x398E20) from C
  with the range 0x398E18-0x398E70 (needs a build test of the 8-byte spacing; the price table
  D_00398E00 before them is shared and stays outside).
- StateShop (10 asm): parked 0x2DF380 / 0x2E18F0 / 0x2E3720 (do not retry without a new idea);
  0x2DD770 (0xD40), 0x2DEA60 (0x920), 0x2DF5C0 (0x760), 0x2E04D0 (0x700, the only caller of
  0x2DFF40), 0x2E0BD0 (0xC60), 0x2E2310 (0x670, the sibling of 0x2E1BE0 / 0x2E3A40 / 0x2E3ED0 - the
  same shape, cheap next), 0x2E2980 (0xC70). Suggested next group: 0x2E2310, 0x2E04D0, 0x2DF5C0.

## For the next review

- The queue item fit the cap exactly (4 + 4 large functions, 38 variant runs in all, about 5 of them
  wasted on template mistakes: a placeholder in the template head is not expanded - put prototypes
  with `@{...}` and inlines with parts into the BASE section).
- sc_ctrl.c's `func_00183090` prototype was wrong (one parameter for a two-parameter function, the
  second passed through a1 unchanged): now corrected in sc_ctrl.h. Other "argument left in a register"
  prototypes in older units may hide the same kind of error.
- ShopWork's array at 0x7F0 (above) - a layout question for whoever takes StateShop next.
- The template / variant workflow kept large functions at 2-6 runs each; the recurring misses were
  structural (shared return blocks, static callees, declaration order), not register noise.
- `staging/StatePreBattle.c` (batch 72) declares `void func_001A4910(int p);` itself; types.h has it
  now (same type; both staging files still compile, 16/16 and 18/18) - its promotion drops the copy.
