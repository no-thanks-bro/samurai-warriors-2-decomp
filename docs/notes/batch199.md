# Batch 199 — real build: study 200's fix files, then the large functions items 193 / 195 / 197 left

Queue item 199. Scratch: `scratch_b199/` (git-ignored).

## Summary

- **Step 1 — study 200's six fix files applied to `src/tu_00329680.c`**: func_0032B210,
  func_0032ED80, func_0032FC60, func_0032FFA0, func_003302E0, func_00330620 all MATCH in the
  harness (`--data`: 23/23, both data rows OK) and in the build. The shared helpers of the fix
  files (T329GameX / T329_GX, t329_homeu, the enum T329E, t329_homes / t329_homese,
  t329_cells / t329_cellsu) went once into the unit's helper list (above `/* ---- code ---- */`,
  i.e. above func_0032B210, the first user); each function then with
  `tools/apply_variant.py … fix --func-only`. The six parked files of
  `nonmatching/tu_00329680/` and the six fix files of `staging/fixes/` are deleted; the
  unit's comments that pointed to them are updated. tu_00329680: 23 of 33 C.
- The study's two rules are in guide §6 ("Two loads that feed one inline; a load kept below a
  store", after "Which locals keep declaration order").
- The study's scan list (func_00199120, func_001BF3A0, func_002391A0): the study itself already
  tried each with the rules' forms (no change; other diff classes) — not repeated here.

## Per function

| function | unit | size | runs | what made it match |
|---|---|---|---|---|
| func_0032B210 | tu_00329680 | 0x440 | 1 (check) | study 200 fix (Rule 1) |
| func_0032ED80 | tu_00329680 | 0x440 | 1 (check) | study 200 fix (Rule 1) |
| func_0032FC60 | tu_00329680 | 0x340 | 1 (check) | study 200 fix (Rule 1) |
| func_0032FFA0 | tu_00329680 | 0x340 | 1 (check) | study 200 fix (Rule 1) |
| func_003302E0 | tu_00329680 | 0x340 | 1 (check) | study 200 fix (Rule 1) |
| func_00330620 | tu_00329680 | 0x4B0 | 1 (check) | study 200 fix (Rule 2) |
