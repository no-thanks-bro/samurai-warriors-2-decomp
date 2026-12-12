# Batch 189 (real build): promote tu_002C2160, then its large functions

## Summary

- **Step 1: tu_002C2160 promoted** from batch 188's staging file (+35 functions, 0x1B40 bytes):
  the file map's row 0x2C2160-0x2CDB80 as the main session decided, `config/units.csv` row
  `tu_002C2160,c,0x2C2160-0x2CDB80,0x38E8A0-0x38E900,,` between tu_002BBF00 and ScenePreBattle
  (`tools/rodata_range.py --staging` gave the same range: the two jump tables of func_002C4BC0 /
  func_002C4CB0). `tools/promote.py`, `--data` 35/35 with both tables `data OK`, ninja sha1 OK at
  the first build: **50.133% (3303 functions, 110 C units)**. The four parked files moved to
  `nonmatching/tu_002C2160/` (their "Re-run" lines point at `src/` now, scores unchanged).
- Linkage: `tools/static_scan.py tu_002C2160` (after the staging file was deleted - it counted as
  an outside user) listed 19 candidates, all 19 made static with `tools/make_static.py`; unit
  35/35, its four parked files unchanged, sha1 OK. func_002C7EC0 among them: its only caller is
  the asm func_002C8EA0 - batch 188 feared MWCC would drop a static function no C code calls; it
  does not (the build links and matches).
- Prototype conflicts (queue: shared declaration first, keep it only if nothing gets worse):
  - **func_002C2810**: one declaration with the definition's `int c` in the new
    `include/tu_002C2160.h` (StatePostBattle.c had `u8 c`: 16/16 still match with int).
    StatePostBattle.c and tu_0023C8C0.c include the header; it also carries func_002C9D70 and
    func_002CC990 (identical local copies dropped).
  - **func_0031B090** (tu_00315390, asm): `int a` / `int lv` in ScenePreBattle.c and
    tu_002ED2E0.c broke func_002D9010 (77.8%) and func_002EFE30 (98.6%); `u8 lv` here breaks
    func_002C7EC0 (89.3%). Each unit keeps its own local declaration.
  - `tools/harness_all.py`: 110 units, 0 bad; `tools/check_parked.sh`: 175 OK, every score equal
    to its header.
- Guide: §6 "tu_002C2160 promoted" (batch 188's idioms + the two findings above), the headers
  table row of `include/tu_002C2160.h`. Chore: the four empty untracked directories under
  `staging/nonmatching/` removed (tu_00212E40, tu_0025CDA0, tu_002E9440, tu_002F3C20).
- **Step 3 (tool fix)**: `tools/make_static.py` strips `/* */` and `//` comments from the headers
  before its `name\s*\(` header check. Test: a copy of Field.c with func_0018D520 made global
  again - the old script printed `HEADER: types.h` (the comment `func_0018D520 (batch 23)` in
  types.h), the new one prints no header; func_002C2810 / func_002C9D70 / func_002CC990 still
  print `HEADER: tu_002C2160.h` (real declarations).
- Step 2: see below.

## Step 2: the large functions

(in progress)

## For the next review

- (filled at the end)
