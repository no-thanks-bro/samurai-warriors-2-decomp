# Batch 269 (real-build lane): promote the files of batches 278 and 280

## Part A

### Summary

The two staging files of batch 278 promoted, each alone (the decision: one carries a join and
two symbol lines):

- **tu_0034A6A0** (0x34A6A0-0x34B300, its own row; `staging/tu_0034A6A0.c`, complete since study
  290 Part A): 6 of 6 C, nothing parked, data columns empty. func_0034A960 static (as staged),
  func_0034A6A0 static (`tools/static_scan.py`'s one candidate; the unit stays 6/6). The stale
  comment `tu_0034B2C0 (asm)` at src/tu_0025CDA0.c's prototype of func_0034B2C0 now names
  tu_0034A6A0. Prototypes: effect.c's three agree with the definitions (no change).
