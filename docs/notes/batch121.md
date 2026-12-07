# Batch 121 (real build): the pair-study fix, tu_002488C0 promoted, tu_002BBF00's small functions

Queue item 121.

## Summary

- **Step 1 - fix file of batch 120 applied**: tu_001DB650 func_001DD0D0 (0x2B0) MATCH in the
  unit (check command of `docs/notes/batch120.md` re-run first: `fix MATCH 0 bad`). The
  INCLUDE_ASM line, its PARKED comment and the trailing prototype are gone; the fix file
  (`staging/fixes/` is now empty and removed) and `nonmatching/tu_001DB650/func_001DD0D0.c` are
  deleted. tu_001DB650: 30 / 31 functions in C (only 0x1DBC10 parked). The study's block "For
  guide §6" is in guide §6 ("Deferred values: why a parameter takes the lowest register").
- **Step 2 - tu_002488C0 promoted** as a new unit with `tools/promote.py` (batch 122 found no
  evidence that it belongs to sc_sysmsg.c): row `tu_002488C0,c,0x2488C0-0x24A2C0,,,` after
  sc_sysmsg in `config/units.csv`, `src/tu_002488C0.c` = the staging file (20 / 20 functions,
  0x1A00 bytes), `--data` clean, sha1 OK at the first build. No header moves (none needed; the
  type conflicts of batch 122's list item 4 stay open). `staging/tu_002488C0.c` deleted. Batch
  122's idioms are in guide §6 ("tu_002488C0, a character's attack-element effects").
- **Step 3 - tu_002BBF00: all 13 listed small functions MATCH** (0x1490 bytes) directly in
  `src/tu_002BBF00.c`; 7 at the first compile, the rest in 1-5 variant runs each. The unit has
  14 of 24 functions in C now.
- **Step 4 - the pair-study lever, one run each, no move**: tu_00300360 0x301530 (48 forms, 11
  or 14 bad, as before) and tu_00236970 0x236C40 (24 forms, best 4 bad, as before). Both parked
  headers have the result.
- Header moves (step 3): ScenePreBattle.h gets `struct PbBar` + the three bars, func_002D17C0,
  func_002D1A40, func_002CFE10; types.h gets func_00310390, func_00318B50, func_0031A050,
  func_0031A8D0 (all moved from ScenePreBattle.c's local lists). `tools/harness_all.py`: 72
  units clean; `tools/check_parked.sh`: 101 OK, 0 broken.
- Progress: 29.175% -> **29.745%** (1869 -> 1903 functions, 72 C units), sha1 OK.

## Per-function table (tu_002BBF00)

"Runs" = mwcc_try runs on the function (variants in brackets).

| address | size | runs | what made it match |
|---|---|---|---|
| 2BBF00 | 0x90 | 3 (+13 v) | `TbChara *s = &D_004E235C.c[p];` declared first (the snapshot's address first); the game state as the cast view `TB_GS`; the count now as `((u8 *)&TB_GS->chara[ch].f04)[0xC1 + k] & ~0x80` |
| 2BBF90 | 0x80 | 2 (+6 v) | the same with kind 0x28 (`fC5[0x28]`; the cast view is what mattered) |
| 2BC010 | 0x60 | 1 | draft: `GsGet g = D_004DEAB0.f4480[k]; if (g.f5 == p && D_004DEAB0.f4480[k].f5 != 2) n++;` (StatePostBattle 0x22BEA0's test) |
| 2BCAC0 | 0x180 | 1 | draft (the 0x3F63 sprite of ScenePreBattle 0x2D1EF0 with an ALPHA packet first) |
| 2BD6C0 | 0x390 | 2 (+6 v) | `v` loaded before `u` (`v = uv.e[j].v; u = uv.e[j].u;`); the two `.data` templates as struct copies, sel first |
| 2BEDC0 | 0x80 | 1 | draft |
| 2BF6C0 | 0x3A0 | 1 | draft: the colour word stored twice per sprite, the first one `alpha & 0xFF`, the last `(u8)alpha` |
| 2C0190 | 0x2D0 | 6 (+64 v) | the cast view; `int t; u8 a; u8 b; int ch; u8 kind;` with ch assigned by a statement; `int c = row->f1;` between the clamps and `kind = c;` after; the pointer loop `for (i = 0; i < 4; i++, pos++)` |
| 2C0460 | 0x30 | 1 | draft (twin of 0x2C0490) |
| 2C1A70 | 0x70 | 2 (+6 v) | `u8 m = MIN((n >> 1) + 1, 2);` |
| 2C1AE0 | 0x370 | 1 | draft (`u8 alpha` parameter; the stage record through `&((TbTblSt *)D_00378680)->st[i]`) |
| 2C1E50 | 0x150 | 2 (+2 v) | `u8 alpha` parameter (an `int` one masked the func_0031DC50 argument) |
| 2C1FA0 | 0x1C0 | 3 (+6 v) | `u8 m = MIN(.., 4)`; the materialised `||` per interpolator; `D_005C4D30[0]++;` before `D_005C4D40[0] = 1;` |

Linkage: all global (as the unit's file had them). 0x2BBF00 / 0x2BBF90 / 0x2BC010 / 0x2BD6C0 /
0x2BF6C0 / 0x2C1AE0 / 0x2C1E50 are only called inside the unit (0x2C1AE0 / 0x2C1E50 by the C
0x2C1FA0 below them); they matched as global, and 0x2C1FA0 matched with global callees.

Unit-local declarations added (each with its users in a comment): `TbLerp` (func_001B4EF0's
record, the per-unit copy every caller has), `TbStat` / `TbChara` / `TbSnap` (the D_004E235C
view; StatePostBattle.c has `SpoSnap` - a types.h candidate when a third unit reads the snapshot),
`TbSt` / `TbTblSt` and `TbChRow` / `TbChTbl` (D_00378680 views, as ScenePreBattle.c / StateShop.c
have theirs), `TbMsg`, `TbI10`, `TbUV` / `TbUV7`, the macros `TB_GS`, `TB_SY` / `TB_X` / `TB_Y`,
`TB_COL` / `TB_CELL`; externs D_005C4D30 (`u32 []`), D_005C4AE4 / 4B0C / 4B20 / 4B84 (TbLerp),
D_004C92A5, the `.data` tables D_0036CCF0 / CD20 / CD40 / CD70 / CBC0 and the `.rodata` items
D_0038E380 / 387 / 38E, D_0038E460, D_00381E00 (all kept extern: the unit's `.rodata` row has no
range and none is needed); local prototypes of func_002CA5A0 / AA70 / AFD0 (tu_002C2160, asm) and
of the unit's asm func_002BCC40 (`u8 n`) / func_002BE460.

## Parked

Nothing new. Probe runs (step 4), one each:

| function | score | forms | result |
|---|---|---|---|
| tu_00300360 0x301530 | 92.0% | 48: the 24 orders of dep / d / vn / e, with the second inner product and func_00300C80's result as named FP locals declared before or after them | 24 at 11 bad, 24 at 14 bad - no move |
| tu_00236970 0x236C40 | 92.3% | 24: the orders of i / n / tail / p (p at block scope) | best 4 bad (the old ones), the rest 9-12 - no move; both IVs are compiler values |

## New idioms

In guide §6 ("tu_002BBF00's small functions, the pre-battle windows (batch 121)"): the u8 clamp
for a u8 argument, the u8 parameter masked where it meets an int, the materialised `||` flag, a
counter's load before an unrelated store, two loads in the original's order, a byte loaded
early and masked late through an int local, the s-register declaration order of 0x2C0190, the
cast view / record pointer / base forms of the game state and the snapshot, the two template
copies, the colour word stored twice. Also copied there: batch 120's "For guide §6" block and
batch 122's idioms. Headers table: the ScenePreBattle.h and types.h rows.

## What remains

- tu_002BBF00: 10 functions, all large - 0x2BC070 (0xA50), 0x2BCC40 (0x4B0), 0x2BD0F0 (0x5D0),
  0x2BDA50 (0x590), 0x2BDFE0 (0x480), 0x2BE460 (0x960), 0x2BEE40 (0x880), 0x2BFA60 (0x730),
  0x2C1570 (0x500) untried, 0x2C04C0 (0x10B0) parked 98.9%. Suggested next group, as templates:
  0x2BCC40 (its three callers 0x2BDFE0 / 0x2C1A70 / 0x2C1FA0 - two are C now), 0x2BDFE0, 0x2C1570,
  0x2BDA50 (calls the C 0x2BD6C0), then 0x2BFA60 (calls 0x2BBF00 / 0x2BBF90 / 0x2BC010 / 0x2BF6C0,
  all C now, and 0x2BEE40).
- tu_002488C0: complete. tu_001DB650: only 0x1DBC10 (parked 97.4%).

## For the next review

- Queue item 123 step 3 ("what item 121 left of tu_002BBF00's small functions") has nothing left:
  all 13 matched. The unit's rest is the large list above.
- `config/file_map.csv` line 813 (SeManager.c's `.bss` row 0x59AA90-0x5A1C04) still covers
  tu_002488C0's D_0059AB28 (batch 122's note); not changed here.
- tu_002488C0's header question (batch 122 promotion list item 4: effect.c's `int side` vs the
  unit's `u8 k` for func_00249D30 / D60 / E00, `Fx59AB28` vs `T24Rec`, func_001CEFA0 missing from
  effect.h, func_0016B230 in three units) is open; nothing forced it in this batch.
- The deferral lever did not move 0x301530 or 0x236C40. 0x236C40's pair is two compiler IVs
  (the brief's "open" class); 0x301530's colours are of FP values whose order the declarations
  do not reach - both stay parked until a study of the FP side.
