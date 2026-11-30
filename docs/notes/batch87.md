# Batch 87: MiniMap promoted; ScenePreBattle / StatePreBattle / SceneCharaSel templates (real build)

**Summary (part 1).** `staging/MiniMap.c` -> `src/MiniMap.c` (promote.py, row
`MiniMap,c,0x218550-0x21DBE0,0x37BD78-0x37BD90,,` between tu_002179F0 and im_main): **+18
functions, 0x2150 = 8,528 bytes, OK at the first build** (the boundary 0x218550-0x21DBE0 holds;
the 10-byte "MiniMap.c" literal from C with the rodata range). func_0021A820 parked (97.5%,
`nonmatching/MiniMap/func_0021A820.c`, not retried). Progress after part 1: 22.044% (1487
functions, 65 C units).

## Part 1: the promotion

- `config/units.csv`: the row above; `configure.py` + `tools/promote.py MiniMap` (25 entries, 18 C,
  7 INCLUDE_ASM, order checked), `staging/nonmatching/MiniMap/func_0021A820.c` ->
  `nonmatching/MiniMap/` (re-run line updated to `src/MiniMap.c`), `staging/MiniMap.c` deleted.
  `mwcc_try.py --data`: 18/18 MATCH, data OK; `ninja`: OK.
- **D_004C7844 / D_004E2FA8 (main-session decision applied)**: the next symbols in the data layout
  are 4 bytes away for both (D_004C7848, D_004E2FAC), and a 4-byte sized extern would be
  gp-relative (<= 8 bytes), so the distance gives no usable size: the notes' `[4]` it is.
  types.h now has `Info64 *D_004C7844[4]` and `int D_004E2FA8[4]`. `tools/harness_all.py`: 65
  units, bad 0 before and after; `tools/check_parked.sh`: the 82 lines identical before and after
  (diff empty). So the types.h declarations are the sized ones and MiniMap.c's rename around
  `#include "types.h"` (and its two local sized externs) is gone.
- **func_0021DA50**: new `include/MiniMap.h` with `void func_0021DA50(f32 dt)`; StateBattle.c's
  func_001D9300 now calls `func_0021DA50(dt)` and still MATCHES (32/32), so the header has the
  `f32 dt` prototype. MiniMap.h also has func_00218550 (tu_00196E60.c dropped its extern),
  func_00219AA0, func_0021CB20, func_0021CBC0, func_0021DB60 (StateBattle.c dropped its four local
  copies). MiniMap.c includes it.
- Header moves from the promotion list, point 5 (each: harness_all bad 0, check_parked identical):
  `u64 func_001077D0(void *, int x6)` -> types.h (cmnparts.c, ModelManager.c, MiniMap.c had
  copies); the stage object list tables D_0039B550 / D_0039BE40 / D_0039BE60 / D_0036FF30 /
  D_00370030 -> types.h after `StageHdrEnt` (Field.c, MiniMap.c had copies). Not done (optional
  in the list): naming StageHdrEnt's `pad0[8]` and sharing `MnMap` with the other units' views.
- `config/file_map.csv`: MiniMap .text 0x218550-0x21DBE0 (tu_00218550 and tu_0021DAA0 rows gone),
  tu_0021DBB0 -> `tu_0021DBE0` 0x21DBE0-0x21DFD0; .bss tu_00217F50 ends / MiniMap starts at
  0x58DBA0. The .rodata row 0x37BD6C-0x37BD90 stays (the colour bytes 0x37BD6C.. are the asm
  func_0021B470's, still MiniMap's). `config/functions.csv`: tu_name of 0x218550 / 0x21DAA0 /
  0x21DB60 / 0x21DBB0 -> MiniMap.c, 0x21DBE0 -> tu_0021DBE0 (funcasm `--unit`, refs.py read it).
  configure no longer prints the "not a unit boundary" note; the build is OK with the new map.
- Guide: §6 block "MiniMap (batch 86 ...; promoted in batch 87)" with the 18 idioms; headers table
  (types.h row, new MiniMap.h row).
