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

## Part 3: large functions

| function | size | runs | result | what decided it |
|---|---|---|---|---|
| tu_00236970 0x239920 global | 0x4B0 | 4 | MATCH | template from the first draft (`scratch_b113/t239920.c`, kept below); the cell check is one inline used twice (`tu_reach`, own stack slots per use: 0xD8 / 0xDC and 0xD0 / 0xD4); `|x| < 0.0001` as an inline `!(0.0001f <= fabs_bits(x))` (the materialised `bc1t; daddu v1, s1` 0 / 1 and its `xori 1`; a `!far(x)` form was 3-11 insns worse); the stack order by declaring `w` before `p` and `TuRoute tmp` before the three Vecs; the failure arm of `func_00239830` as the else (the original puts it after the two success arms); the reload of `start.x` in the first `tu_reach` (the caller tested it just before, nothing in between) only with a volatile read (guide §6 "Re-reads") |

| StatePostBattle 0x22DAF0 | 0x1AD0 | 7 | parked 74.4% (516 bad, 1663 of 1714 insns) | `nonmatching/StatePostBattle/func_0022DAF0.c` (variants vs the unit). The head, the whole W.f0C switch and the page cases 0 4 5 6 1 have the original's sizes; the 51 missing instructions are in page 3 (40) and page 2 (13): the original recomputes the seen bit's address and mask for the store (13 per use; no form tried stopped MWCC from reusing them) and, after the struct copy `it = <slot>` onto the stack, reloads `SPOGS->pl[W.p].chara` and rebuilds the slot address for the next copy (ours keeps it, 15). Found on the way: the 1-or-8 test of f0C case 6 is an inline returning a materialised 0 / 1 (`spo_busy`); the order of the four pointer assignments at the top decides pl / a / trig's s-registers (sel last = the original), the declaration order of the locals does nothing there; the item slots need the D_004DEAB0 cast view (`SPOGS->chara[...].r[k]`: `lw 0x4340(base + p * 0x48)`), the direct GameState member folds 0x4340 into the `%lo` |

- `src/StatePostBattle.c` SpoChara: `pad2C` became `SpoItem r[8]` (0x2C, the items carried) + `padC4`
  for the parked 0x22DAF0 (same code, harness 70 / 0 bad, parked scores unchanged).
- Header moves for 0x239920: new `include/tu_0018C480.h` (`func_0018C7C0`, `func_0018C8C0`, asm; tu_0018C480.c
  and tu_001DB650.c include it, tu_001DB650.c dropped its copy), `Field.h` `int func_0018FB60(u8 *c,
  int a1, int a2)` (defined in Field.c). `func_00191510` stays a local prototype: tu_00236970.c
  (`XY8 *`), tu_001DB650.c (`TdbXZ *`) and tu_00300360.c (`T302XZ *`) each have one with their own
  x / z pair type - for the review: one shared declaration (`void *` or a shared XZ type in
  types.h) once batch 115 has merged tu_00300360.

## Idioms (copied to guide §6)

- `|x| < eps` as an inline `return !(0.0001f <= fabs_bits(x));` gives the materialised compare and
  its `xori 1`; `!far(x)` with `far` returning the plain compare was 3-11 insns worse (0x239920).
- An inline used twice gets its own stack slots per use (0x239920's `tu_reach`: 0xD8 / 0xDC and
  0xD0 / 0xD4); a reload of a member the caller tested just before (nothing in between) needs a
  volatile read in the inline (guide §6 "Re-reads").
- Stack slots by declaration order of block locals: `XY8 w` before `XY8 p`, `TuRoute tmp` before
  three Vecs (the first declared gets the highest address).
- The order of the pointer assignments at the top of a function can decide the s-registers when
  the declaration order does not (0x22DAF0: `b, pl, a, sel` = the original's pl s0 / a s1 / trig s2).
- A `(x == 1 || x == 8)` test that the original materialises as 0 / 1 before the branch is an
  inline `if (x == 1 || x == 8) return 1; return 0;` (0x22DAF0 f0C case 6).

## What remains

- StatePostBattle 0x22DAF0 (74.4%): page 3 / 2's seen-bit inline and the reload after the struct
  copy (see its header). Worth a fresh look only with a new idea for the seen-bit recompute (it
  costs 13 insns per use, three uses).
- StatePostBattle 0x22BEA0 (46.7%) and 0x22BD20 (64.8%) unchanged.

## For the next review

- `func_00191510` has three local prototypes (tu_00236970.c `XY8 *`, tu_001DB650.c `TdbXZ *`,
  tu_00300360.c `T302XZ *`, the same x / z pair): one shared declaration once batch 115 has
  merged tu_00300360.
- Stage 0x195130 / 0x1954B0 wait for func_00194F50 (parked 87.3%) to match as C.
- When 0x22DAF0 is promoted: `D_004E584B`, `D_005EC594` / `596` / `598` / `59C` are declared in
  StateShop.c too (move to types.h), and `func_0031FE60(int)` (saveload.c) belongs in saveload.h.
