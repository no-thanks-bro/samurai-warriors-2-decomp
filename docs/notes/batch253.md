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
