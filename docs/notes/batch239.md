# Batch 239 (real build): batch 240's units promoted, then large functions

## Summary

- **Part 1: batch 240's six units promoted** (36 functions, all 36 C, nothing parked) by the
  main session's decision, one unit per character kind: tu_002B6E30 (kind 13, 7 / 7 C),
  tu_002B75C0 (kind 14, 4 / 4), tu_002B79A0 (kind 15, 4 / 4), tu_002B8110 (kind 17, 10 / 10),
  tu_002B8AF0 (kind 16, 7 / 7), tu_002B9230 (kind 12, 4 / 4). No data ranges.
  **sha1 OK at the first build.**

## Part 1: the promotion

- `config/file_map.csv`: the `.text` rows joined per kind (tu_002B6E30 + tu_002B7310,
  tu_002B79A0 + tu_002B7E10, tu_002B8110 + tu_002B85C0 + tu_002B8870, tu_002B8AF0 +
  tu_002B8F50, tu_002B9230 + tu_002B9520; tu_002B75C0 stays as it was);
  `config/functions.csv`: tu_name of the joined rows' functions set to the new unit (7 + 4 +
  10 + 7 + 4; done by a small script, `scratch_b239/join.py`, not kept: a one-off edit).
- `tools/rodata_range.py --staging`: no file uses `.rodata` (as batch 240 said).
- `config/units.csv`, between SceneStageSel and ObjAction:
  ```
  tu_002B6E30,c,0x2B6E30-0x2B75C0,,,
  tu_002B75C0,c,0x2B75C0-0x2B79A0,,,
  tu_002B79A0,c,0x2B79A0-0x2B8110,,,
  tu_002B8110,c,0x2B8110-0x2B8AF0,,,
  tu_002B8AF0,c,0x2B8AF0-0x2B9230,,,
  tu_002B9230,c,0x2B9230-0x2B9890,,,
  ```
- configure, `tools/promote.py` for each (7 / 4 / 4 / 10 / 7 / 4 C, 0 INCLUDE_ASM),
  `mwcc_try.py --data` on the six units: every function MATCH. `harness_all` on the six:
  bad 0. `ninja`: **sha1 OK at the first build**. The six staging files are deleted (no
  `staging/nonmatching/` directories existed for them).
- `tools/static_scan.py`: 0 candidates in all six (the staging files already had the
  linkage of batch 240's promotion lists).
- No header moves: each caller unit keeps its own prototype and entry view (batch 240's
  promotion lists: the signatures agree).
- Idioms of batch 240 copied into guide §6 ("The officers' fight routines of kinds 12-17").
