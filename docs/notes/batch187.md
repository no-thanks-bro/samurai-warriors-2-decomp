# Batch 187 (real build): promote the hit-system rows, tu_003498E0 and tu_0033BAB0

## Summary

- **Step 1: three units promoted from batch 186's staging files** (+15 functions, 0x18E0 bytes):
  - **tu_00341060** (9 of 9 C, 0x341060-0x342260): the file map's four rows tu_00341060,
    tu_003412E0, tu_00341980 and tu_00341D40 joined into one unit as the main session decided.
    The row change was made alone first (`config/file_map.csv` text rows joined, the two
    `.rodata` rows joined to 0x399550-0x3995F0, the `.bss` row `unknown_005F2C50` renamed
    tu_00341060, `config/functions.csv` tu_name of the eight functions set): configure + ninja
    gave sha1 OK and the same 49.468% / 3252 functions. Then the C: OK at the first build.
  - **tu_0033BAB0** (5 of 5 C, 0x33BAB0-0x33BE60): the file map's row as it is.
  - **tu_003498E0** (1 of 3 C, 0x3498E0-0x34A6A0): func_00349C10 (97.4%) and func_0034A040
    (98.3%) stay `INCLUDE_ASM`; their parked files moved to `nonmatching/tu_003498E0/`.
  - Linkage: 8 functions static (`tools/static_scan.py` / `tools/make_static.py`): tu_0033BAB0's
    func_0033BAB0 / BB40 / BC40 / BCA0, tu_00341060's func_003412E0 / 341460 / 341D40 / 341F40.
    Every unit still matches, all 170 parked files unchanged.
  - Headers: `include/types.h` declares `int func_00341AD0(SecHit *)` beside func_00342130 /
    func_00341980 (SecretsScene.c and the unit dropped their local copies); `include/vu0.h` took
    the unit's three local VU0 helpers as `vu0MinMaxVector`, `vu0GrowRectXZ`, `vu0FTOI0Vector`.
  - **49.755% (3267 functions, 109 C units)**, sha1 OK.

## Step 1: the promotion

| unit | rows (text) | C | static | data |
| --- | --- | --- | --- | --- |
| tu_0033BAB0 | `tu_0033BAB0,c,0x33BAB0-0x33BE60,,,` (between tu_00332E20 and tu_0033BE60) | 5 / 5 | 4 | none |
| tu_00341060 | `tu_00341060,c,0x341060-0x342260,,,` (between tu_0033F050 and tu_00342260) | 9 / 9 | 4 | none from C (`.rodata` 0x399550-0x3995F0 and `.bss` 0x5F2C50-0x5F3150 stay externs) |
| tu_003498E0 | `tu_003498E0,c,0x3498E0-0x34A6A0,,,` (after tu_00348540) | 1 / 3 | 0 | none from C (`.rodata` 0x3996B0-0x399714 belongs to the two parked functions) |

- Order of the work: row change alone (sha1 OK, same progress number) -> `units.csv` rows ->
  configure -> `tools/promote.py` for each unit -> parked files moved (`git mv`) and their
  "Re-run" lines pointed at `nonmatching/` -> `mwcc_try.py --data` (5/5, 9/9, 1/1) -> ninja OK
  (49.755%) -> static scan -> header moves (`harness_all.py`: 109 units clean; `check_parked.sh`:
  170 OK, scores unchanged) -> staging files deleted.
- Prototype differences of the notes, decided:
  - `func_00341AD0(SecHit *)`: SecretsScene.c and the unit used the same type -> one declaration
    in types.h (the block that already had func_00342130 / func_00341980; its comment no longer
    says "owner still asm").
  - `func_00341060` (SecretsScene.c `float (void *)`, here `f32 (QVec *)`) and `func_00341520`
    (SecretsScene.c `HitObj *`, here `T341Pt *`, the same 0x40 record): **kept local**. A shared
    declaration needs a shared record type (SecretsScene.c's `HitObj` is a local type with
    `Vec4s` members; tu_00211C00.c, ItemModel.c, tu_00161620.c, tu_001E2F60.c have their own
    views of the same probe). Not worth a header now; same code either way.
  - Stage.c's `func_00194910` (int there, `T341Tex *` here) and StgTexture.c's
    `func_001FCB00(ObjNode *)` (`void *` here): kept local, as the notes advised.
  - tu_001E2F60.c's `func_003498E0(E2Obj *)` / `func_00349C10(E2Obj *)`: kept (E2Obj vs
    T349Obj; E2Obj would need the QVec f00 and u8 f2C members); only the comments now name the
    owner.
  - tu_0020ABD0.c's `func_0033BDC0(T20AE *)`: kept (T20AE vs T33BE, the same 0xC0 entry).

## New idioms (batch 186's, copied into guide §6 "tu_00341060 / tu_0033BAB0 / tu_003498E0 promoted")

See `docs/notes/batch186.md` "New idioms"; all of them except the per-function declaration-order
notes are in the guide now, plus the three new vu0.h helpers.
