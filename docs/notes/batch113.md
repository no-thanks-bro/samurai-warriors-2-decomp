# Batch 113 (real build): promote tu_001DB650, Stage's two "MATCH" parked files, large functions

Queue item 113.

## Summary

- **Part 1: tu_001DB650 promoted** (new unit, 0x1DB650-0x1DD9B0, the battle unit groups of
  batch 112): `config/units.csv` row `tu_001DB650,c,0x1DB650-0x1DD9B0,,,` between StateBattle
  and tu_001DDC50 (no data ranges), configure, `tools/promote.py tu_001DB650`, the two parked
  files moved to `nonmatching/tu_001DB650/` (re-run paths fixed), `staging/tu_001DB650.c` and
  `staging/nonmatching/tu_001DB650/` deleted. **sha1 OK at the first build**; 29 functions
  (0x1BE4 bytes) added. The unit keeps batch 112's private views for now (part 2 settles the
  shared declarations).

- **Part 2: the shared declarations settled** (each kept only because `tools/harness_all.py`
  stayed at 70 units / 0 bad and `tools/check_parked.sh` gave the same scores as before):
  - `include/types.h`: `Unit88` got the tag `struct Unit88` and the members of batch 112's
    TdbUnit (`f00` leader, `f04` as `struct Unit88F04 *` - the layout stays in tu_001DB650.c as
    `TdbF04` -, `f14`, `f18`, `u64 f38`, `f40` as the new `UnitCell` union, `f44`, `f79`, `f7A`,
    `f7B`). The `u64` makes Unit88 8-aligned; nothing moved. `Rec6C` is the group record now
    (was `u8 data[0x6C]`). The unit keeps `typedef Unit88 TdbUnit; typedef Rec6C TdbGrp;
    typedef UnitCell TdbCell;` - one code change: `(UBaseRec *)u->info - D_004C7850[0]` in
    0x1DD460 (Unit88.info is `UnitInfo *`; the same cast ScenePreBattle.c uses).
  - New `include/tu_001DB650.h`: the 18 group functions sc_ctrl.c calls (`Rec6C *` / `Unit88 *`);
    sc_ctrl.c dropped its 18 local copies and includes it, and so does the unit.
  - Moved to types.h from both units' local lists (owners asm): the unit setters
    `func_001F42B0` / `5C10` / `5DC0` / `5F00` / `5FA0` / `6240` / `6470` / `64D0` / `6560` /
    `6660` / `6760` / `6A10`, `func_002484A0`, `D_004CA8C0[]`, `D_004E2F94[]`, and sc_ctrl.c's
    `Sc4C794C` + `D_004C794C` (the unit's `Tdb4C794C` copy dropped). **`func_001F5F00` / `5FA0`
    / `6240` take `int`** (sc_ctrl.c had `u8`, the callees mask at their entry, but
    tu_001DB650's callers pass an int unmasked): sc_ctrl.c's three calls now write `(u8)p[k]`
    (its script words are u16), StateDemo.c dropped its `void (void *, int)` copy and casts its two
    blocks `(Unit88 *)` at the calls - all same code.
  - Not moved: `func_00191510` (tu_00300360.c has `T302XZ *`, ours `TdbXZ *`, the same x / z
    pair - left for batch 115, which merges into src/tu_00300360.c; batch 114 reads a copy),
    `func_0021E010` / `func_001C1E70` / `func_001F4880` / `func_0018C8C0` / `func_00190F10` /
    `func_00190F40` (only this unit declares them). `Obj4F5940` (e[]) stays opaque: the unit's
    `TdbE` cast view and the `TDB_ECHARA(k)` direct-member macro both matter (batch 112).
  - The two parked files became `--variants` files against `src/tu_001DB650.c` (the unit's
    helpers tdb_count / tdb_leave / tdb_power sit above their INCLUDE_ASM lines; 0x1DBC10 needs
    prototypes of 0x1DCBA0 / 0x1DD930 and the same `(UBaseRec *)` cast). Scores unchanged:
    97.4% / 82.9%.
- **Part 2: Stage 0x195130 / 0x1954B0** (`tools/check_parked.sh`: MATCH standalone, "header
  87.3%"): tried in the unit as variants files against `src/Stage.c` with `func_00194F50` still
  INCLUDE_ASM: **75.9% (59 bad) / 54.5% (93 bad)**. Not a linkage question: they match only
  when func_00194F50 is a static C function in front of them (MWCC then knows the callee's
  register use) and func_00194F50 itself is parked at 87.3% - which is the "87.3%" check_parked
  read from their headers. Both headers now start with this (and `best 100%` standalone, so
  check_parked's hint reads `header 100%`). Nothing changed in the build.
- `tools/users.py` (batch 112's `scratch_s112/users.py`, unchanged but the usage line): the
  users of many symbols in one scan, or `--unit-funcs <Unit>` = the callers of each function of
  a unit. Guide §1 names it.
- Guide: batch 112's idioms copied into §6 ("tu_001DB650, the battle unit groups"), the
  headers table has the new `tu_001DB650.h` row and the batch 113 part of the types.h row.
