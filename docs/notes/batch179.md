# Batch 179 (real build): tu_00346AD0 and tu_00348540 promoted

## Summary

Step 1 done: `staging/tu_00346AD0.c` and `staging/tu_00348540.c` (batch 178) promoted as two
new C units - tu_00346AD0 10 of 13 C, tu_00348540 9 of 11 C (+19 functions, 0x1688 bytes);
sha1 OK at the first build. The file map's `.sbss` row of tu_00348540 corrected first (alone,
sha1 OK, progress unchanged). func_003433F0 returns `f32`; the callers' local prototypes of the
two units moved into two new headers; 7 same-unit callees made `static` (static_scan.py).

## Step 1: the promotion

- `config/file_map.csv` first, alone (the main session's decision): `0x39C820-0x39C844 .sbss
  tu_00348540` became `0x39C820-0x39C840`, plus a new row `0x39C840-0x39C844 .sbss tu_0034B300`
  (D_0039C840: tu_0034B300 and StatePreBattle.c use it). configure + `ninja`: sha1 OK, progress
  unchanged at 46.932%.
- `config/units.csv` after tu_00343F40: `tu_00346AD0,c,0x346AD0-0x348540,,,` and
  `tu_00348540,c,0x348540-0x3498E0,,,` (no data columns; batch 178: no `.rodata`, all data
  extern). configure, `tools/promote.py` for each (13 functions: 10 C, 3 INCLUDE_ASM, parked
  func_00346AF0; 11 functions: 9 C, 2 INCLUDE_ASM, parked func_00348540).
- Parked files moved with `git mv` to `nonmatching/tu_00346AD0/func_00346AF0.c` and
  `nonmatching/tu_00348540/func_00348540.c`, their check line pointing at `src/`;
  `tools/check_parked.sh`: 99.6% / 93.4%, as their headers say.
- `mwcc_try.py --data` 10/10 and 9/9 MATCH; `ninja` sha1 OK at the first build: 47.194%,
  3132 functions (+19).
- `staging/tu_00346AD0.c` / `staging/tu_00348540.c` deleted (verified in the build).

### Prototypes and headers

- **func_003433F0 returns f32** (the main session's decision): tu_00342260.c's definition is
  now `f32 func_003433F0(void *p) { return func_001FA700(p); }`; `tools/harness_all.py` 99 units
  clean, its parked func_00343290 unchanged (65.1%), every parked score unchanged (164 files,
  `tools/check_parked.sh`: the only `OK MATCH` are Stage's two standalone files, as before).
- **New headers** `include/tu_00346AD0.h` (func_00346AD0 / 6AE0 / 6ED0 / 7440 / 7570 / 7600 /
  8050) and `include/tu_00348540.h` (func_003488E0 / 89A0 / 8A30 / 9590): batch 174's
  suggestion ("keep them in one header when the units come to C"). The definitions agree with
  the old local prototypes (batch 178 checked them). tu_00342260.c and StgAmbient.c dropped
  their local copies and include the headers; each unit includes its own.
- `include/tu_00342260.h` gained func_00343150 / func_003431D0 / func_00343290 /
  func_003433F0 (tu_00346AD0.c's draw uses them); tu_00346AD0.c and tu_00342260.c dropped their
  local copies.
- Every unit (`harness_all.py`) and every parked file (`check_parked.sh`, 164) unchanged after
  the moves.
- The "asm callees whose prototypes tu_00343F40.c took from register use only" of the queue
  item: those prototypes are in tu_00342260.c (batch 174's idiom 7 was found there, 343410 /
  3435A0), not tu_00343F40.c; they all agree with the definitions (batch 178) and are now the
  two headers above.

### Static callees

`tools/static_scan.py tu_00346AD0 tu_00348540`: func_00347C30 / 7C80 / 7E30 and func_00348F70
/ 9010 / 9060 / 9190 have no caller outside their unit; made `static` with
`tools/make_static.py` - both units still 10/10 and 9/9, parked scores unchanged. (Batch 178's
func_00347D90 / func_00349260 / func_003492C0 were static already.) func_00347B30 came out
`TBL` (an address use in its own file) only because a multi-line comment of the unit names it
on a continuation line; made static by hand, still 10/10.

**Tool fix: `tools/static_scan.py` now blanks every C comment before scanning** (it skipped
only lines starting with `//`, `/*` or `*`, so a function named on a comment's continuation
line - in its own file or in any other src / staging file - counted as a use). Candidates over
the default units (every C unit with parked files): 20 before, **336 after** - most of them
were held back by a mention in another unit's comment, not by a real reference.
