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
- **Step 2: tu_001B5390 and tu_001A9210 promoted** from batch 192's staging files (+35
  functions: 31 + 4).
  - The main session's decisions: both are units of their own with the file map's text rows;
    the `.bss` rows changed alone first (above).
  - `config/units.csv`: `tu_001A9210,c,0x1A9210-0x1AABA0,,,` between tu_001A1EB0 and
    tu_001AABA0, `tu_001B5390,c,0x1B5390-0x1BF8E0,,,` between Bullet and ModelManager - no
    `.rodata` column for either (`tools/rodata_range.py --staging`: "its C functions use no
    .rodata"; tu_001B5390's four jump tables belong to the asm func_001BBBA0, tu_001A9210's
    colour table D_00377D10 stays an extern).
  - `tools/promote.py` for both, `--data` 31/31 and 4/4, ninja sha1 OK at the first build:
    **51.623% (3363 functions, 113 C units)**. The two parked files moved to
    `nonmatching/tu_001B5390/` (93.3% / 91.0%, unchanged).
  - `tools/static_scan.py tu_001B5390 tu_001A9210`: no candidates (the 14 static ones of the
    staging file are static already; every other function has a caller in another unit).
  - Shared declarations (the queue: shared first, kept only if nothing gets worse):
    - types.h `func_001BF590` `void` -> **`int`** (the definition returns 1 = not busy).
    - types.h `extern u8 D_004E3090[]` -> **`struct T1B5Work; extern struct T1B5Work
      D_004E3090;`** (incomplete struct; tu_001B5390.c completes it as `typedef struct T1B5Work
      {...} T1B5Work;`), `E3090(i)` casts `&D_004E3090`. The other units use the block only
      through E3090 (StateConfig.c, StatePreBattle.c, StateShop.c, saveload.c, tu_001E2F60.c,
      tu_0023C8C0.c).
    - tu_001B5390.c's two renames around `#include "types.h"` are gone.
    - `tools/harness_all.py`: 113 units, 0 bad; `tools/check_parked.sh`: 183 OK, every score
      equal to its header (im_manager func_00223EB0 prints no header score - its comment writes
      "90.4 %" with a space; 90.4% as before); ninja sha1 OK, the same progress number.
  - Not done (optional in batch 192's notes): an `include/tu_001A9210.h`. Only one C caller in
    another unit uses a tu_001A9210 function (tu_001B5390's func_001A9A20 with `T1B5Pk2 *`,
    the definition takes `u64 *`) - separate files, no conflict; the parked saveload
    func_003205E0 declares func_001A9920 itself. func_001AEAF0 (`void *o` here, `CpObj *` in
    cmnparts.h) and D_00361E70 (u64 [] here, CpFont in cmnparts.c) are local declarations in
    files that do not include each other - no conflict.
  - Guide §6: "tu_001B5390 ... and tu_001A9210 ... promoted" (batch 192's idioms); the headers
    table's types.h row.
