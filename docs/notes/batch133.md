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
- Item 2: see section 2 (filled in as the work goes).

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

(in progress)
