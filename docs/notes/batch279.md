# Batch 279 (real build): the eleven fix files of study 288 Part C

## Summary

All eleven fix files of `docs/notes/batch288.md` Part C hold against the live tree and are in
`src/` (11 functions, 0x18C0 bytes, 10 units); their parked files under `nonmatching/` are
deleted, the fix files leave `staging/fixes/` (empty now). The two improved versions
(func_00343800 99.0%, func_001A1CA0 93.1%) went into their parked files, and all six parked
files got the study's header line. No `config/units.csv` change, no header change, no new idiom
(the study's idioms are in its notes; nothing here added one).

| function | unit | size | check against the live unit (`--variants`) | unit after the apply (`--data`) |
|---|---|---:|---|---|
| func_003372D0 | tu_00332E20 | 0x420 | fix MATCH 0 bad, 100.0% | 63/63 MATCH (with func_00335830) |
| func_00335830 | tu_00332E20 | 0x80 | fix MATCH 0 bad, 100.0% | (same) |
| func_0028A960 | tu_00289F90 | 0x150 | fix MATCH 0 bad, 100.0% | 15/15 MATCH, .rodata layout OK |
| func_003283A0 | tu_00327170 | 0x2D0 | fix MATCH 0 bad, 100.0% | 16/16 MATCH, data OK |
| func_0024F6B0 | tu_0024EDC0 | 0x110 | fix MATCH 0 bad, 100.0% | 56/56 MATCH |
| func_00236C40 | tu_00236970 | 0xD0 | fix MATCH 0 bad, 100.0% | 31/31 MATCH |
| func_00159190 | tu_00151020 | 0x1B0 | fix MATCH 0 bad, 100.0% | 62/62 MATCH, data OK |
| func_002970C0 | PartsSugo6 | 0x750 | fix MATCH 0 bad, 100.0% | 75/75 MATCH, data OK |
| func_00343710 | RelayCamera | 0xF0 | fix MATCH 0 bad, 100.0% | 12/12 MATCH, data OK |
| func_00346AF0 | tu_00346AD0 | 0x3E0 | fix MATCH 0 bad, 100.0% | 12/12 MATCH |
| func_0020D840 | tu_0020A1F0 | 0x50 | fix MATCH 0 bad, 100.0% | 63/63 MATCH, .rodata layout OK |

func_003372D0 and func_0028A960 (units batch 263 Part C changed after the fixes were written)
hold unchanged. The one compiler warning in the tu_00151020 run ("variable 'r' is not
initialized", func_00156190) was there before: not from the fix.

How: `scratch_b279/chk.sh UNIT FIX...` (study 288's `chk.sh` with its own scratch path: each fix
`--variants` against `src/UNIT.c`, all of a unit's fixes applied with `tools/apply_variant.py
... fix` (whole fix file, head included - the heads carry guarded macros / a repeated extern the
functions need) to a copy, `--data` on the copy), all ten units in one container call; then the
copies went over `src/`. `tools/harness_all.py`: 224 units, bad 0.

Clean-up in the same units: the one-line stale markers above the eleven functions ("func_X:
NON-MATCHING ... best attempt in nonmatching/..." / "PARKED: nonmatching/...") are removed, and
the one batch 263 left for func_003355B0 in `src/tu_00332E20.c`; PartsSugo6.c's head no longer
lists func_002970C0 as parked. The old parked-header description blocks above the functions
stay (they describe the functions; their "PARKED / Check" lines are history).

## Parked files

| file | score (check_parked.sh) | change |
|---|---|---|
| `nonmatching/RelayCamera/func_00343800.c` | **99.0%** (was 92.1%) | study's version in, header rewritten: best score first, the batch 165 score after it |
| `nonmatching/tu_001A1CA0/func_001A1CA0.c` | **93.1%** (was 92.0%) | study's version in (`u8 *b;`, the split test), header line; the stale staging paths of its header and Re-run line now name `src/` / `nonmatching/` |
| `nonmatching/Stage/func_00194F50.c` | 87.3% | header line (begun "best 87.3% still" - otherwise check_parked.sh read the line's "74-83%" as the header score) |
| `nonmatching/tu_00300360/func_0030A990.c` | 98.6% | header line |
| `nonmatching/tu_0019BA20/func_0019C3F0.c` | 99.0% | header line (placed after the first sentence, which ran on into line 2) |
| `nonmatching/tu_00151020/func_00156AF0.c` | 99.6% | header line (the same) |

`tools/check_parked.sh` on the six: OK 6, BROKEN 0, each header score equal to its result.

## Timing

From the first command to the end of the checks: about 220 s (the ten units' check in one call,
the parked files, `tools/harness_all.py`); the commit script's `tools/verify.sh` comes on top.

## For the next review

- Nothing held back: `staging/fixes/` is empty.
- func_00343800 is one `or` from a match (99.0%): study 288's lead (the scissor's yh << 48 term
  as an s64 shifted local) is still untried.
- The scratch `chk.sh` of study 288 (also copied here as `scratch_b279/chk.sh`) did the apply
  step's check in one call: worth a real tool (`tools/check_fixes.py UNIT FIX...`, optionally
  `--apply` to write the checked copy over `src/` and delete the parked files) - not written here
  (the item said nothing else).
- The apply step leaves the old parked-header block of each function in `src/` (its "PARKED ...
  Check: ... nonmatching/X.c" lines then name a deleted file); a later tidy pass or the tool
  above could drop those lines.
