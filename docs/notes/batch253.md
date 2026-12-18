# Batch 253 (real build): promote the units of batches 258 and 260

## Summary

Queue item 253, in the order of the main session's decisions (a commit after each part).

- **Part 0: the `tools/mwcc_try.py` cache race** (batch 264's report). `cc_exe` copied the
  compiler into `/tmp/mwcc_cc/<cc>.<pid>`; in `compile_check_only` (a file whose functions are
  all parked) `proto_check` runs in a thread next to `compile_one`, both found a cold cache in a
  fresh container and copied into the same directory (`FileExistsError`). Fixed twice over:
  the temporary name carries the thread id too (`<cc>.<pid>.<tid>`), and `compile_check_only`
  calls `cc_exe(c)` once before its thread pool. Checked in fresh containers:
  `tools/dk.sh python3 tools/mwcc_try.py staging/tu_0033A640.c --short --data` and the same for
  `staging/tu_001A0380.c` - both `0/0 match (no //@ functions: compile check only)`, exit 0;
  `tools/verify.sh staging/tu_0033A640.c staging/tu_001A0380.c` - VERIFY PASS. The four paths
  batches 264 and 268 held back (`staging/tu_0033A640.c`, `staging/nonmatching/tu_0033A640`,
  `staging/tu_001A0380.c`, `staging/nonmatching/tu_001A0380`) are committed with the fix.

## Promotion 1: tu_0023A040 (the memory-card layer, 28 / 28)

- `config/units.csv`: `tu_0023A040,c,0x23A040-0x23AA00,0x37C4C0-0x37C518,,` between tu_00236970 and
  DistantView (the `.rodata` range from C, as decided: the handler table D_0037C4C0, the jump
  table jtbl_0037C4F0, the `""` D_0037C510). `.bss` 0x5990E0-0x599380 stays extern.
  `config/file_map.csv` (the `.text` and `.bss` rows) and `config/functions.csv` (28 tu_names):
  `tu_0023A040_memcard` -> `tu_0023A040` (tools/static_scan.py finds a unit's functions by the
  tu_name).
- configure + `tools/promote.py tu_0023A040`: 28 / 28, `--data` clean, no `LABELS:`. **The first
  `ninja` failed** (26 bytes, first at func_0023A710 + 0x28: `addiu %lo` 0x37C50C where the
  original has 0x37C510): MWCC put the 1-byte `""` 4-aligned right after the jump table (ends
  0x37C50C); the original's `""` is 8-aligned (D_0037C510, 8 bytes up to the row end 0x37C518).
  `static const char s[8] = "";` in func_0023A710 (`return (char *)s;`, guide §6 batch 164's short
  literal) gives the original layout: `--data` `s$234 .rodata size 0x8 @ 0x37c510`, sha1 OK.
  The staging file's `--data` OK could not show this (the harness compares each item at its own
  address, not the spacing).
- Linkage: func_0023A0C0 static (was already). `tools/static_scan.py tu_0023A040` (staging file
  deleted first) listed only func_0023A400 / func_0023A4B0; the eight handlers showed as `TBL`
  (the table) - the table is this unit's own C `.rodata` now, so all ten candidates of the
  promotion list were made static with `tools/make_static.py`: 28 / 28, sha1 OK.
- Header (step 2; baseline `tools/harness_all.py` 179 units bad 0, `tools/check_parked.sh` 236 OK /
  MATCH 2 - identical after): new `include/tu_0023A040.h` with the 17 global prototypes (the
  definitions' types, which agreed with the callers already). The unit includes it (its own copies
  dropped), saveload.c dropped 16 local copies, tu_00106300.c one (func_0023A9C0).
