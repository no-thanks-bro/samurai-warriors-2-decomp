# Batch 65: SceneMugenSel promoted; StateShop 0x2E5200 / 0x2E57C0 / 0x2E5BD0, StateBattle 0x1D9880 (real build)

**Summary.**
- Part 1: `staging/SceneMugenSel.c` (batch 64) is the real C unit `src/SceneMugenSel.c` now: 27 of
  31 functions C, 6,160 bytes, +27 functions, 58 C units. The rodata range of the batch 64 list
  (0x398E28-0x398E70) was right: `rodata_range.py` gave the same range (3 items `ok`), and the build
  was OK at the first `ninja`. Headers moved (below), batch 64 idioms copied into guide §6
  ("SceneMugenSel (batch 64 ...)"), guide header table updated. `tools/verify.sh` after part 1:
  PASS, 16.510% (1,303 functions, 58 C units). `staging/SceneMugenSel.c` deleted (nothing was
  parked, so there was no `staging/nonmatching/SceneMugenSel/`).
- Part 2: StateShop **func_002E5200** (0x420), **func_002E57C0** (0x400), **func_002E5BD0** (0x500)
  MATCH; the unit's rodata range grew to **0x38ED10-0x38EFF0** (every item checked, build OK at
  once). StateShop 27 of 43.
- Part 3: StateBattle **func_001D9880** (0x560) MATCH. StateBattle 31 of 33.
- Part 2 + 3: +4 functions, 4,736 bytes. Nothing parked in this batch. Final: VERIFY PASS, 16.724%
  (1,307 functions, 58 C units).

Scratch: `scratch_b65/` (git-ignored): `entry.sh ADDR...` (prints the argument-register moves at
each function's entry - for parameter widths), `gen_d9880.py` / `v_d9880.c` (the store-order
variants of 0x1D9880).

## Part 1: the promotion

1. `config/units.csv`: `SceneMugenSel,c,0x323930-0x327170,,,` between `saveload` and `tu_00332E20`,
   configure (31 `INCLUDE_ASM`), `tools/promote.py SceneMugenSel` (31 functions, 27 C, order equal),
   `mwcc_try.py --data` 27/27 and both literals `data OK`.
2. `rodata_range.py SceneMugenSel` -> `0x398E28-0x398E70` ("%s" ok, jtbl_00398E30 ok (asm
   func_00326250, migrates), "SceneMugenSel.c" ok). Range set, `ninja` OK.
3. Header moves (each was a local copy in another C file; every touched unit re-checked with
   `--data`: SceneMugenSel 27/27, StateShop 24/24, SceneTitle 59/59, StateConfig 31/31,
   PartsSugo6 65/65, ScenePreBattle 33/33; their parked files re-run, all compile, scores as
   recorded):

| declaration | was | now |
|---|---|---|
| `func_00326250(int)`, `func_00326E30` / `6EE0` / `6FC0` / `70C0(void)` | StateShop.c locals | new `include/SceneMugenSel.h` (SceneMugenSel.c includes it too and dropped its forward `func_00326250`) |
| `void func_002A6F90(void)` | SceneTitle.c forward decl, StateConfig.c, SceneMugenSel.c | `SceneTitle.h` (StateConfig.c now includes SceneTitle.h) |
| `func_002A75A0(int, s16 *, s16 *, int, int, int)` | SceneMugenSel.c (SceneTitle.c defines it) | `SceneTitle.h` |
| `void func_001013D0(int)` | SceneTitle.c, SceneMugenSel.c | types.h (owner tu_00100DE0_gs_dma, asm) |
| `void func_001AD6D0(char *, int, int)` | PartsSugo6.c, StateConfig.c, SceneMugenSel.c | types.h (owner tu_001AD1A0, asm) |
| `func_0030DBC0` / `func_0030E9A0` (7 ints) | ScenePreBattle.c, SceneMugenSel.c | types.h (owner tu_0030D340, asm) |
| `int func_00323850(int, u8)` | ScenePreBattle.c, SceneMugenSel.c | types.h (owner tu_00323850, asm) |

Left as they were (as the batch 64 list said): StateShop's own label `extern u8 D_005EC7C8[]` for
`W.mode` (a second symbol for the byte; StateShop still matches); `func_001B4EF0` with
SceneMugenSel's `MsLerp` (the seventh local interpolator type - backlog header clean-up); the
shared stage-record type (`MsSt` = StateShop `ShopSt` = ScenePreBattle `PbSt`, not merged);
`func_0030EE30` / `func_0030F700` and the SceneCharaSel prototypes (only this unit uses them).

## Part 2 / 3: functions

| addr | size | runs | what made it match |
|---|---|---|---|
| StateShop 0x2E5200 | 0x420 | 1 | set-up: five LINKDATA loads with `"StateShop.c", 0xB3A..0xB3E` as C literals, stores in source order, `D_004E18C8[0].b0` (ShopBits, bit 0 = first visit) test and set, the three `shop_rand() % 100 < 25 / 50` branches as an if / else-if chain; `GS->pl[0].chara` / `[1]` for D_004E2DF0 / D_004E2E38 |
| StateShop 0x2E57C0 | 0x400 | 2 | state update: `int t0 = pad_trig(); int t1 = pad1_trig();` (run 1 had `padn_trig(0)` / `(4)`: 13 bad, the pad record kept in a register), a 4-way `switch (D.f778)` with `return 1;` per case and `case 3: default:` holding the 17-entry `switch (D.f76C)` (case bodies in block order: 0, 2, 5-8, 9, 1, 4, 3, 11, 14, 12, 15; `case 10: case 13: case 16: break;` keeps the 17 words) |
| StateShop 0x2E5BD0 | 0x500 | 2 | draw: two `switch (D.f768)` (bodies in block order 0, 2, 1, 4, 3, 6, 5, 7, 8, 9 in both; the three identical cases 7 / 8 / 9 written out); run 1 47 bad (argument loads scrambled), run 2 MATCH by making the byte arguments' parameters `u8` (idiom 1) |
| StateBattle 0x1D9880 | 0x560 | 2 | the battle-end dispatcher: `u32 f = D_004E2F70[0];` once, `switch (D_004E2F80[0]) { case 0: case 3: case 4: ... case 5: case 6: ... default: ... }`, the unit's `mode_req` / `mode_step` inlines; run 2 (one `--variants` run): `D_004E2F70[0] |= 0x100000;` written BEFORE `D_0039C890[0] = 1;` (idiom 4) |

New declarations: StateShop.c the eleven draw callees `func_002EED40` .. `func_002F3540` (asm,
tu_002EED40 region; widths from the entry code plus idiom 1), `D_00389304` .. `D_0038932C`
(`char *const` .rodata string pointers, only user), `extern ShopBits D_004E18C8[]`, the asm
functions of the unit it calls (`int func_002E4DE0(int)`, `func_002DF5C0` / `func_002E04D0` /
`func_002E1BE0` / `func_002E2310` / `func_002E3A40` / `func_002E3ED0` / `func_002E49C0(int)`);
`ShopWork.f7A0` is now `u8 f7A0[2][4]` (0x2E5BD0 passes `&f7A0[p]`; no C user before; the asm
users name D_005C5BD0..BD3). StateBattle.c: `func_0031DFC0(int)`, `func_001014A0(int)` (asm,
only user). Header moves (second C users): `func_002440B0(int)` -> SeManager.h,
`func_0031DD00(void)` -> BriefingCmnParts.h, `func_001DDC50(int)` -> tu_001DDC50.h, and a new
`include/ScenePreBattle.h` with `func_002DA280(int ch, u8 side)` (ScenePreBattle.c includes it).
StateShop.c now also includes cmnparts.h (`func_001B2840`).

**StateShop rodata 0x38ED10-0x38EFF0** (`rodata_range.py StateShop`, every item `ok`): C jump tables
ED10 / ED40 / ED90, asm jump tables EDE0 + EE50 (both func_002DFF40) and EEC0 (func_002E2980) -
migrated into their INCLUDE_ASM files - then "StateShop.c" (C, 12 bytes; splat's three `""` after it
are the alignment zeros), jtbl_0038EF40 (0x2E57C0), jtbl_0038EF90 / jtbl_0038EFC0 (0x2E5BD0's second
/ first switch). Built OK at the first `ninja`. D_0038EFF0.. (after the range) is other data.

Parked files re-run after the StateShop / StateBattle changes: `nonmatching/StateShop/*` 69.9 /
84.0 / 88.4%, `nonmatching/StateBattle/func_001D9530.c` 96.2%, SeManager's two parked files
compile (77.2 / 88.7%) - all as recorded.

## New idioms (in guide §6, "StateShop / StateBattle (batch 65)")

1. **Byte fields passed to `int` parameters are loaded first**, out of source order; with `u8`
   parameters the loads follow the argument order (0x2E5BD0: 47 bad -> MATCH by prototypes alone).
   The callees' entry code showed `daddu sN, aN` for most of those parameters (no `andi`), so "no
   `andi` at entry" does not prove `int`.
2. **`pad_trig()` / `pad1_trig()` vs `padn_trig(k)`**: folded labels (`%lo(D_0043FA64)`, a `lui`
   per access) are the fixed-pad inlines; `padn_trig` keeps the record base in a register.
3. **Two switches in one function: the later switch's jump table comes first in `.rodata`**
   (verified by the build).
4. **RMW of a flag word with a constant store in between**: the constant store written AFTER the
   `|=` is scheduled between its load and store.

## What remains

- StateShop (16 asm): parked 0x2DF380, 0x2E18F0, 0x2E3720 (do not retry without a new idea); never
  attempted 0x2E49C0 / 0x2E4DE0 (0x420 each; queue item 69), 0x2DD770 (0xD40), 0x2DEA60 (0x920),
  0x2DF5C0 (0x760), 0x2DFF40 (0x490, FPU), 0x2E04D0 (0x700), 0x2E0BD0 (0xC60), 0x2E1BE0 (0x530),
  0x2E2310 (0x670), 0x2E2980 (0xC70), 0x2E3A40 (0x490), 0x2E3ED0 (0x640). The rodata range is now
  complete for the unit's own items up to 0x38EFF0.
- StateBattle (2 asm): parked 0x1D9530; 0x1D8B50 (0x3D0, VU0; queue item 69).
- SceneMugenSel (4 asm): 0x324F80 (0x420), 0x326250 (0xBD0), 0x3246D0 / 0x323DE0 (backlog list).

## For the next review

- Idiom 1 may explain other parked "load order" residuals where byte fields are call arguments
  (worth a look when a parked function's diff is argument-load scheduling).
- `staging/SceneStageSel.c` (batch 66) was not touched.
