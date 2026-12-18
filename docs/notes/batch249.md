# Batch 249 (real build): promote the units of batches 250 and 252

## Summary

Queue item 249, in the item's order (a commit after each promotion).

- **tu_00104290** (0x104290-0x106300, the file map's rows tu_00104290 / tu_00104560 /
  tu_00104F90 / tu_00105100 as one row): 57/57 C, sha1 OK at the first build.

## Promotion 1: tu_00104290

- `config/units.csv`: `tu_00104290,c,0x104290-0x106300,,,` after tu_00103060 (data columns
  empty). `config/file_map.csv`: the four `.text` rows joined into one row tu_00104290 (57
  funcs, the evidence column says why); the `.bss` row `unknown_0043FC10` (0x43FC10-0x46FC20)
  renamed `tu_00104290` as its likely owner, nothing else (the data stays extern: `.bss` from C
  is not solved). `config/functions.csv`: tu_name of the 57 functions is tu_00104290.
- configure + `tools/promote.py tu_00104290`: 57/57 C, `--data` 57/57, no `LABELS:`; `ninja`
  sha1 OK at the first build. The eight statics of the promotion list were already static in
  the staging file. `tools/static_scan.py tu_00104290` (staging file deleted first) lists
  func_00105BE0 / func_00105EE0 - they stay global (batch 250's idiom 10: static, their
  callers fall to 12.8% / 73.7%).
- The file includes only `common.h` / `macros.h` as written (the header questions come after
  the four promotions, see "Prototypes").
