# Batch 215 (real build): promote the units of batch 214, fix files of study 216

## Summary

- Queue item 215 (the sitting's last batch). Work in progress; this file is updated per part.
- **Part 1 - tu_001AD1A0** (one C unit 0x1AD1A0-0x1AE940, the main session's decision on batch
  214's boundary): the row change alone first (the file map's rows tu_001AD1A0 / tu_001AD7E0 /
  tu_001ADFD0 joined into one row, `config/functions.csv`'s tu_name set for the seven functions of
  the two old rows, `config/units.csv` row `tu_001AD1A0,c,0x1AD1A0-0x1AE940,,,` between tu_001AABA0
  and cmnparts): configure + ninja, sha1 OK with every function still `INCLUDE_ASM`. Then
  `tools/promote.py tu_001AD1A0`: 9 of 10 functions C (0x1040 bytes), all MATCH with `--data`;
  func_001ADFD0 (90.4%) moved to `nonmatching/tu_001AD1A0/` (`tools/check_parked.sh`: 90.4%, as
  its header). `tools/static_scan.py`: 4 global (func_001AD6D0 / 0x1ADF40 / 0x1ADFA0 / 0x1AE8F0,
  callers in other units), 5 static (as the staging file had them), 0 more candidates.
  Header move: ScenePreBattle.c's local prototype of func_001ADF40 now in `include/types.h`
  next to func_001ADFA0 (ScenePreBattle 46 / 46). `tools/harness_all.py`: 123 units, bad 0.
