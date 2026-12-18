# Batch 251 (real build): promote the seven staging files of batches 254 and 256

## Summary

Queue item 251, in the order of the main session's decisions (a commit after each promotion).

- **tu_002DB8E0** (0x2DB8E0-0x2DBD20): 6/6 C, no data, sha1 OK at the first build.

## Promotion 1: tu_002DB8E0

- `config/units.csv`: `tu_002DB8E0,c,0x2DB8E0-0x2DBD20,,,` after ScenePreBattle (data columns
  empty). `config/file_map.csv` / `config/functions.csv` already had the row and the tu_name.
- configure + `tools/promote.py tu_002DB8E0`: 6/6, `--data` clean, no `LABELS:`; `ninja` sha1 OK
  at the first build.
- Linkage as decided: the three springs func_002DB8E0 / func_002DBA40 / func_002DBAB0 static
  (they already were in the staging file), the three wrappers global. `tools/static_scan.py
  tu_002DB8E0` (staging file deleted first): no candidate.
