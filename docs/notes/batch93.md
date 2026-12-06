# Batch 93: promote ItemModel, two tool chores, large functions with a kept loop guard (real build)

## Summary

(Interim - part 3 in progress; this note is completed at the batch's final commit.)

- **Part 1: ItemModel promoted** (`staging/ItemModel.c` -> `src/ItemModel.c`, 19 functions,
  0x2870 = 10,352 bytes, all MATCH, data OK, sha1 OK). Progress 23.361% (1529 / 4974
  functions, 67 C units).
- **Part 2: tools.** `tools/apply_variant.py --func-only`; `tools/loop_guards.py` finds guards
  whose `beqz` is up to 40 instructions after the `slti` (34 functions, StateShop 0x2E0BD0 /
  0x2E2980 added).
- **Part 3:** in progress.
