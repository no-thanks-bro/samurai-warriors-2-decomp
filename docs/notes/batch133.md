# Batch 133 (real build): tu_00197AB0 promoted; tu_001E2F60's tail and group B

Queue item 133. Written as the batch goes; the summary is updated at each commit.

## Summary

- **Item 1 (promotion)**: tu_00197AB0 is a new C unit, `tu_00197AB0,c,0x197AB0-0x19A520,
  0x3777D0-0x3779E0,,` between tu_00196E60 and sc_ubase (batch 134's "Unit boundary": its own
  file, so no merge with tu_00196E60). `tools/promote.py` on configure's skeleton: 39 C + 4
  parked `INCLUDE_ASM`; harness `--data` 39 / 39 MATCH and the 7 C jump tables `data OK`;
  **sha1 OK at the first build**; progress 33.228% -> **33.651%** (2196 -> 2235 functions).
  New header `include/tu_00197AB0.h`; `staging/tu_00197AB0.c` deleted, its four parked files
  moved to `nonmatching/tu_00197AB0/`.
- **Item 2 (tu_001E2F60)**: the tail 3 of 3 MATCH (0x1EA2D0, 0x1EA320, 0x1EA080); group B
  smallest first, 8 of the 10 taken: 5 MATCH (0x1E9210, 0x1E5230, 0x1E5850, 0x1E3EE0,
  0x1E7A80), 3 parked (0x1E44D0 88.0%, 0x1E8020 99.4%, 0x1E5D60 88.9%); not reached: 0x1E67B0,
  0x1E8290. The unit is 50 of 73 C now (`--data` 50 / 50 MATCH), harness_all 74 units 0 bad,
  check_parked 120 OK / 0 broken, sha1 OK.

## 1. The promotion (item 1)

- `config/units.csv`: the row above (file_map.csv already had the `.text` and `.rodata` rows).
  configure, then `tools/dk.sh python3 tools/promote.py tu_00197AB0` (43 functions, 39 tagged,
  4 placeholders `PARKED` -> NON-MATCHING comment + `INCLUDE_ASM`). The parked func_00199120's
  jump table 0x377880 went into its `INCLUDE_ASM` file as batch 134 expected.
- `staging/nonmatching/tu_00197AB0/*.c` -> `nonmatching/tu_00197AB0/` (they were `--variants`
  files against the staging file; `tools/check_parked.sh` reads them against `src/` now and
  gives the headers' scores: 197C10 97.5%, 198C20 71.4% (MATCH only with 197C10 as static C
  above), 199120 98.5%, 199510 55.6%).
- **Header** `include/tu_00197AB0.h` (new): `typedef struct T197Node T197Node;` (incomplete; the
  unit's `typedef struct T197Node {...} T197Node;` became `struct T197Node {...};`) and
  `int func_0019A470(T197Node *n, int mode);`. The unit dropped its own forward declaration
  and includes the header. **sc_ctrl.c** dropped its local `void func_0019A470(u8 *p, int a);`,
  includes the header and casts at its three calls (`func_0019A470((T197Node *)t, k)`): same
  code (harness_all 74 units, 0 bad; sc_ctrl's parked files score as before - its
  func_0018AAF0 8.2% / func_0018ADD0 15.4% differ from their headers' 14% / 36.4% already at
  HEAD, not from this change).
- Not done (batch 134's optional list): types.h's Unit88 still lacks f4A / f4C / f60 (the unit
  reads them through its own `T197Unit` view), `D_004E2F84` stays `u32` here (int in sc_ctrl.c,
  u32 in ScenePreBattle.c), func_001F4960 / func_001F4A20 stay local with T197Unit.
- Guide §6: block "tu_00197AB0, the script conditions (batch 134 staging, promoted in batch
  133)" with batch 134's idioms (range-test form, range guard before a switch, u8 dispatcher r,
  `v -= x;` as a statement, loop tail order, single return, Obj4F5940 bytes, static callee).
  Headers table: the new `tu_00197AB0.h` row.

## 2. tu_001E2F60's tail and group B (item 2)

| function | size | runs | result | what decided it |
|---|---|---|---|---|
| 0x1EA2D0 | 0x50 | within cap | MATCH | command table `D_00369090[13]` (`.data`): `op < 0xD`, then the non-NULL entry |
| 0x1EA320 | 0x50 | within cap | MATCH | the same with `D_003690D0[8]` |
| 0x1EA080 | 0x250 | ~12 (over the 8 cap) | MATCH | E2_VALID / E2_TBL as macros (global CSE across the loop); `&&`-return inline e2_hase; new `func_001973E0` |
| 0x1E9210 | 0x210 | within cap | MATCH | `static` func_001E2F60 (keeps a1 / a2; batch 80 rule); `(u32)(f18[k] - 0x3D) < 3` |
| 0x1E5230 | 0x230 | within cap | MATCH | one `if (!e2_valid(k) \|\| !e2_has4(k, j)) return;`; `(u8)on` with a u16 local |
| 0x1E44D0 | 0x260 | 6 | parked 88.0% | registers only: loop counter against its IV (the open case) |
| 0x1E5850 | 0x260 | within cap | MATCH | E2Obj30 fields; vu0UnitMatrix / vu0Micro70 / vu0ApplyMatrix / vu0AddVector |
| 0x1E3EE0 | 0x270 | 2 | MATCH | `E2Set *r = E2_SET;` re-taken before each allocation |
| 0x1E8020 | 0x270 | 6 | parked 99.4% | one operand order in the loop test's guard / end copy |
| 0x1E7A80 | 0x280 | 3 | MATCH | StgTexture.c's PKTDMA / PKT32 / PKT64 (one run lost to a 64-bit constant typo) |
| 0x1E5D60 | 0x2B0 | 8 (cap) | parked 88.9% | see below |

- **0x1EA080 went over the run cap** (about 12 compile runs against the brief's 8): the first
  ~9 tried inline forms (70-90%); the macros were found late and matched at once. Stated here
  so the review can weigh it.
- **func_001E44D0** (parked 88.0%): builds part table t of model k. The prototype has a 5th
  argument in t0 (the selector `E2_SET->f1C[k]` its caller func_001E4730 leaves there):
  `void func_001E44D0(u16 k, E2Tbl *t, u16 id, E2Mi *m, u8 j)`. The parked func_001E4730.c
  was repaired for it (its call passes the 5th argument; 95.1% -> 95.9%).
- **func_001E8020** (parked 99.4%): with the macro loop test the end copy is right and the
  guard has `record + f1C[k] * 4`; with an inline with an `E2Set *r` the guard is right and the
  end copy has `table + k * 8`. Untried: func_001E44D0's full-r form `k + r->f28[r->f1C[k]]` in
  the loop test. func_001E73A0, func_001E7D00 and func_001E8290 have the same guard / end pair.
- **func_001E5D60** (parked 88.9%): one early return over three tests; macro E2_VALID for the
  first test and inline e2_valid2 for the second (the original keeps the record but reloads n);
  vu0CopyVector through an inline wrapper (dst first); the first bone matrix in a block local
  and an e2_arg with `s->f0C` read into a local (these two gave the original's s0 / s1). The rest
  is registers inside the id tests and the two bone-matrix arguments; next ideas are in the file.
- **Types** (src/tu_001E2F60.c): E2Scr `f2C` (f32) / `f30` (QVec) / `f50`; E2Mi `f1FC` /
  `f200` / `f201`; E2Set `u8 *f04` (0x20 per model) / `u32 *f0C`; E2Obj30 got its fields (pos,
  f10-f24). New externs `D_00369090` / `D_003690D0` (`E2Cmd` tables), prototypes func_0014D930
  (tu_00147B30, asm), func_001E3C20, func_001E4370, func_001E7040; `#include "macros.h"` (SPR)
  and the PKT macros. Headers: `tu_00196E60.h` `func_001973E0`; `ModelManager.h`
  `func_001C5AD0` / `func_001C5B20`.
- Guide §6: block "tu_001E2F60's tail and group B (batch 133)"; headers table rows updated.

### What remains in tu_001E2F60 (for item 141)

23 asm functions: group B's 0x1E67B0 (needs a type for the 0xD0-byte records at 0x4C45F0:
counts at +4 / +0x14, 0x20-byte element arrays at +8 / +0x18) and 0x1E8290 (the 0x1E8020 guard
pair); the parked 3580 / 39D0 / 4150 / 4370 / 44D0 / 4730 / 5D60 / 6640 / 6A60 / 8020; and
3290, 3C20, 4920, 4C10, 6080, 7040, 73A0, 7D00, 8BE0, 9420, 9A80.

### For the next review

- func_001E6640 (parked 89.9%) very likely matches with the one-return form `if
  (!e2_flag2(k) || !e2_has4(k, j)) return;` (this batch's 0x1E5230 / 0x1E5D60 shape) and brings
  func_001E6A60 (100% once 6640 is C) with it. Not tried: the parked rule.
- func_0014D930's prototype differs per unit: staging/tu_00147B30.c `(T147Inst2 *, T147Anm *,
  int)`, tu_00161620 ints, here `(E2Mi *, int, int)`. Item 135 should settle one shared type.
- 0x1E8020's guard / end operand pair is the key to four functions (8020, 73A0, 7D00, 8290).
- 0x1EA080's run-cap overrun (above).
