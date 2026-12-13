# Batch 197 (real build): promote tu_00315390 and tu_001BF8E0, then their large functions

## Summary

- **Step 1a: tu_00315390 promoted** from batch 194's staging file as the file map's row
  (the main session's decision under queue item 197): `config/units.csv`
  `tu_00315390,c,0x315390-0x31D9C0,,,` between tu_00300360 and BriefingCmnParts; no data range
  (the C object owns no data). The row alone first: sha1 OK, progress unchanged (52.764%). Then
  `tools/promote.py tu_00315390`: 24 of 33 C, `--data` 24/24, ninja sha1 OK, **53.345% (3422
  functions)**. No parked files (none existed).
  - `func_0031DC50` with `int alpha` in types.h (the queue's first try): `tools/harness_all.py`
    shows SceneCharaSel.c's func_002AB6A0 97.5% and tu_002BBF00.c's func_002C1E50 72.0% - worse,
    so types.h keeps `u8 alpha` and tu_00315390.c keeps its rename around the include.
  - `tools/static_scan.py tu_00315390` (after the staging file was deleted - it counted as an
    outside user before): func_00315390, func_00316880, func_003171F0, func_0031D430,
    func_0031D750 made static; `--data` 24/24 still.
  - Guide §6: "tu_00315390 ... promoted (batch 197)" with batch 194's idioms.
  - `staging/tu_00315390.c` deleted.

- **Step 1b: tu_001BF8E0 promoted** from batch 198's staging file as the file map's row (both
  ends, the main session's decision): `config/units.csv` `tu_001BF8E0,c,0x1BF8E0-0x1C3350,,,`
  between tu_001B5390 and ModelManager; no data range (the `.rodata` 0x377DD0-0x377DF0 is the
  jump table of the asm func_001C0930). Row alone: sha1 OK, 53.345% unchanged. `promote.py`: 15
  of 20 C, `--data` 15/15, sha1 OK, **53.571% (3437 functions)**.
  - The two parked files moved to `nonmatching/tu_001BF8E0/` (Re-run lines point at `src/`);
    `check_parked.sh`: func_001BFC90 95.4%, func_001C0380 93.1% (as their headers; not retried).
  - `static_scan.py tu_001BF8E0`: func_001BF8E0, func_001BF920, func_001BF960, func_001C0880
    made static; 15/15 and both parked scores unchanged.
  - `config/file_map.csv`: the `.bss` row 0x4E5BE0-0x4FC4B4 renamed `unknown_004E5BE0` ->
    `tu_001BF8E0` (the split to tu_001C3350's row stays at 0x4FC4B4; D_004FC4AC / D_004FC4B0
    undecided). configure reads only the `.text` rows - no build change; the `.bss` stays extern.
  - Prototypes (the queue's rule):
    - **func_001659B0**: the definition in tu_001652F0.c takes `int v` now (it only stores v with
      `sb`; 7/7 still) and the new **`include/tu_001652F0.h`** declares it (tu_001652F0.c and
      tu_001BF8E0.c include it, their local copies are gone); the parked func_001BFC90 dropped its
      renamed `func_001659B0_i` prototype and still scores 95.4%. `harness_all.py` 118 units 0
      bad, `check_parked.sh` 196 OK, every score as its header.
    - **func_001BFC90** (tu_001D5740.c `T57E *(T57Tmpl *, int k)`, here `T1BFE *(T1BFU *, T1BFE
      *src)`) and **func_001C1E70** (tu_001DB650.c `void *` first, here `T1BFW *`, tu_001F2180.c
      `T1F2W *`): kept local. Each unit declares them on its own view of the unit slot / entry /
      unit object (T1BFU vs Unit88 views, T1BFE vs Obj4F5940 views); one shared declaration needs
      one type for those records first (the same reason D_004FC4AC is not shared, guide headers
      table, tu_001D5740.h row). The widths agree (pointer / 0 at every call), so no code depends
      on it.
  - Guide: §6 "tu_001BF8E0 ... promoted (batch 197)" (batch 198's three candidates and two more
    of its idioms) and the headers table row for `include/tu_001652F0.h`.
  - `staging/tu_001BF8E0.c` deleted (and the empty `staging/nonmatching/tu_001BF8E0/`).

- **Step 2 (tu_00315390's large functions), part 1: func_00319220 (0x4F0) and func_00319710
  (0x630) MATCH** - the second and third level-gauge pages, the twins of tu_002C2160.c's
  func_002CAA70 / func_002CAFD0 with one level (no "half" arm) and x / y offsets.
  - The gauge table is one array `T315Gauge D_0036E060[16]` (was `[8]`; rows 0-7 func_00318DB0,
    8-11 func_00319220, 12-15 func_00319710, like D_0036CF10's rows in tu_002C2160); its fourth
    word is `dy` (was `pad`). Thresholds `int D_00398360[]`, `u8 D_00398380[]`, `int
    D_00398390[][2]` (func_00319220), `u8 D_00398338[]` / `D_00398340[]` / `D_00398348[]` /
    `D_00398350[]` (func_00319710) declared extern (tu_00300360's `.rodata` row - see batch 194's
    "Unit boundary"); `func_002D2890` declared as tu_002C2160.c does.
