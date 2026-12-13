# Batch 191 (real build): promote tu_00329680, tu_001B5390 and tu_001A9210, then large functions

## Summary

- **Step 1: tu_00329680 promoted** from batch 190's staging file (+16 functions, 0x2390 bytes).
  - File map first, alone (main session's decision): `.rodata` rows tu_00327170
    0x398E70-0x398EA0 and tu_00329680 0x398EA0-0x398FD0 (the string "%s" at 0x398EA0 goes
    with func_00329C00) - configure + ninja: sha1 OK, 50.661% unchanged.
  - `config/units.csv` row `tu_00329680,c,0x329680-0x332310,0x398EA0-0x398FD0,,` between
    SceneMugenSel and tu_00332E20; `tools/rodata_range.py --staging` gave the same range (every
    item `ok`: the C literal, the C jump table of func_00331D60 and the jump tables of the asm
    func_0032B650 / 0x32C910 / 0x32D360 / 0x32F1C0). `tools/promote.py`, `--data` 16/16 with
    both data items OK, ninja sha1 OK at the first build: **51.072% (3328 functions, 111 C
    units)**.
  - The five parked files moved to `nonmatching/tu_00329680/` (Re-run lines point at `src/`),
    `tools/check_parked.sh`: all five at their header scores.
  - Linkage: `tools/static_scan.py tu_00329680` listed all 16 C functions; all made static with
    `tools/make_static.py` - 16/16 still match, the parked scores unchanged.
  - No header moves (batch 190's prototypes of other units' functions conflict with nothing).
  - Guide §6: "tu_00329680 promoted" (batch 190's idioms).
- Also done in the file map before step 2 (alone, sha1 OK, 50.661% unchanged): the `.bss` rows
  cmnparts.c 0x4E2FE0-0x4E3090, tu_001B5390 0x4E3090-0x4E5BE0 and a new row
  `unknown_004E5BE0` 0x4E5BE0-0x4FC4B4 (owner open, probably tu_001BF8E0).
