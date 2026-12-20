# Batch 281 - tu_001B2E80 into `src/Bullet.c`, and the rows tu_0024BF70 / tu_0024C7F0 as units

## Part A: the waiting fix files (standing line 3), no join yet

### Summary

All seven fix files that waited in `staging/fixes/` are in the build, every unit still matches
(`tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c --data` before the commit: tu_001E2F60
63/63, tu_0024DFE0 8/8, sc_ctrl 119/119 (rodata layout OK), tu_00329680 33/33 (rodata layout
OK), tu_002691D0 15/15, tu_00164810 8/8). **7 functions, 0x1C0 + 0x380 + 0x1B0 + 0x200 + 0x2F0 +
0x480 + 0x4D0 = 0x1A90 bytes**, all from studies (no decomp of my own):

| function | unit | size | from | what went in |
| --- | --- | ---: | --- | --- |
| func_001E39D0 | tu_001E2F60 | 0x1C0 | study 292 Part C | the fix + `include/model.h` func_001499F0's third parameter `Model *m2` (was `int a`) + src/tu_00164810.c func_00164F30's call `&res->fE0` without the `(int)` cast |
| func_0024E240 | tu_0024DFE0 | 0x380 | study 292 Part C | the fix + the unit's own declaration `func_00165450(Chara *c, int kind, u32 chara, ...)` (was `u32 kind`; its comment says why) |
| func_00182810 | sc_ctrl | 0x1B0 | study 292 Part C | the fix + two prototypes in the unit's list above it: `func_001F8580(ScPt8 *, f32 *, f32 *)` (new) and `func_00219AA0(int k, int on)` (moved up from line ~2516, the same spelling) |
| func_00331B60 | tu_00329680 | 0x200 | study 292 Part C | the fix alone |
| func_00270910 | tu_002691D0 | 0x2F0 | study 294 Part A | the fix alone |
| func_0026A520 | tu_002691D0 | 0x480 | study 294 Part A | the fix alone |
| func_002691D0 | tu_002691D0 | 0x4D0 | study 294 Part A | the fix + `void func_001A7AA0(int n, u64 *p);` in the unit's "other units' functions" list |

Applied with `tools/dk.sh python3 tools/apply_variant.py src/<unit>.c staging/fixes/<file> fix
--func-only` (the left-out head lines were the prototypes above, added by hand); the
`NON-MATCHING` comments above the six old `INCLUDE_ASM` lines removed. Deleted: the seven fix
files and their seven parked files (`nonmatching/tu_001E2F60/func_001E39D0.c`,
`nonmatching/tu_0024DFE0/func_0024E240.c`, `nonmatching/sc_ctrl/func_00182810.c`,
`nonmatching/tu_00329680/func_00331B60.c`, `nonmatching/tu_002691D0/func_00270910.c`,
`.../func_0026A520.c`, `.../func_002691D0.c`).

Checks after the edits: `tools/harness_all.py` "units 236, bad 0"; `tools/check_parked.sh`
"parked files: 219 OK 219 (MATCH 2) BROKEN 0" (the two MATCH are the old standalone
nonmatching/Stage/func_00195130.c / func_001954B0.c, header 100%) - the model.h change broke no
parked file (the only parked caller passing an int was func_001E39D0's own file, deleted).
`tools/guide_index.py --check`: INDEX OK 457 references.

Also put in (standing line 3):

- The header lines of study 292 Part C for `nonmatching/tu_001A1EB0/func_001A72A0.c` (a comment
  block after the header) and `nonmatching/tu_00204B00/func_00204C50.c` (at the end of the
  header); both still OK 98.3% / 98.0%.
- The forms that worked in study 292 Part C (four) and study 294 Part A (one) at the end of
  `docs/guide/idioms.md` ("Study 292 Part C, study 294 Part A (put in by batch 281 Part A)"),
  with lines in `docs/guide/index.md` ([regs]: the stack-array element read into a local, the
  record pointer from the symbol before the base pointer; [order]: the pointer parameter for a
  `(int)` argument, `int` for a plain argument behind u8 ones, the `//%%perm` sweep of a block
  head's plain assignments).
- `docs/guide/headers.md`, model.h's description: the new func_001499F0 prototype.
- Study 294 Part B had committed nothing when this part ran (its `staging/improved/` is
  untracked work in progress, not touched here) - nothing of it to apply.

Not done here: `tools/check_parked.sh --triage` (`docs/parked_triage.md` still lists the seven
deleted parked files; it is rebuilt by the next part that runs the triage).

### Timing

One group (seven fix files, six units, one header): about 300 s from the first edit to the
start of `tools/commit_batch.sh`; the commit script's own time is in the final report.

### For the next review

- Item 257 step 2 lists tu_002691D0 0x2691D0: it is in the build now (study 294's fix).
- Study 294's note: three more parked files of tu_002691D0 start `h = &D_00583100; r = &h->r[k];`
  (func_00276CA0 87.1%, func_00277330 85.0%, func_00277A00 48.5%) - one run each with r taken
  from the symbol before h is a cheap line for a later item.
- Parts B and C of item 281 are next (the Bullet join alone; the two helper rows).
