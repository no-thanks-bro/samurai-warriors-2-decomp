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
