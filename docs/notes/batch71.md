# Batch 71: SceneMugenSel complete (4 large functions); StateShop large functions (real build)

**Summary.**
- Part 1: SceneMugenSel's last four functions MATCH in the build: **func_00324F80** (0x420),
  **func_00326250** (0xBD0, the phase switch / store blast), **func_003246D0** (0x750),
  **func_00323DE0** (0x8F0). The unit is complete: 31 of 31 functions C (+4 functions, 8,240
  bytes). Every function written as a `tools/gen_variants.py` template from the first draft:
  2 / 2 / 4 / 3 harness runs.
- Part 2: StateShop - see below (in progress at the interim commit).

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
