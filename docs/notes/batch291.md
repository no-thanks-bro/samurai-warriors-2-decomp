# Batch 291 - real build: what study 302 left, then its one-run leads

## Part A

### Summary

Only standing line 3 of the lane (no new decomp):

- **tu_00181470**: `staging/fixes/tu_00181470__func_00181470.c` applied with
  `tools/check_fixes.py --apply` (MATCH 268/268, unit 2/2 MATCH, data OK); the fix file and
  `nonmatching/tu_00181470/func_00181470.c` deleted. func_00181470 made **static**
  (`tools/static_scan.py tu_00181470`: one candidate, its only caller is func_001818A0 in the same
  unit; `tools/make_static.py`; the unit still 2/2 MATCH). tu_00181470 is all C now. Functions
  added: 1 (0x430 bytes).
- **func_0025F040** (tu_0025CDA0): `staging/improved/tu_0025CDA0__func_0025F040.c` checked
  (`tools/check_parked.sh --unit tu_0025CDA0 ...`: OK 99.8%), copied over
  `nonmatching/tu_0025CDA0/func_0025F040.c` (OK 99.8% there too) and deleted from
  `staging/improved/`.
- **Header lines** of study 302 Part D for the six parked files that gained nothing, put before
  the end of each header comment: `nonmatching/tu_00197AB0/func_00199120.c` (the four pin forms,
  98.5% / 96.3%), `nonmatching/StateConfig/func_001EB700.c` (the locals, 98.2%),
  `nonmatching/DistantView/func_0023ADC0.c`, `nonmatching/saveload/func_003205E0.c`,
  `nonmatching/PartsSugo6/func_00298590.c`, `nonmatching/PartsSugo6/func_0029A6F0.c`
  (`opt_serializeassignments on`: no change). The best scores stay as they were.
- **The forms into the guide**: study 302 Part E's three lines (the pragma plus a written `?:`
  inline for the `addiu` selects; the method for "was this select rebuilt"; the comma condition's
  stack home) and Part D's confirmation of the `K * ((f32)v - c)` cast (a second match) appended to
  `docs/guide/idioms.md` (7693-7715), one line each in `docs/guide/index.md`
  (`tools/guide_index.py --check`: INDEX OK 558 references).
- **The triage rebuilt**: `tools/check_parked.sh --triage` - 211 files (212 before: func_00181470
  left); func_0025F040 moves from `code` to `regs` (99.8%, the frame only).

| address | unit | size | what |
| --- | --- | --- | --- |
| 0x181470 | tu_00181470 | 0x430 | fix file applied, MATCH, static |
| 0x25F040 | tu_0025CDA0 | 0xE70 | improved file over the parked file, 99.8% (still parked) |

No header changed, no data range added (func_00181470 has no data of its own; func_0025F040's
range 0x38BBE0-0x38BC40 waits for its match).

### Timing

One group (the apply, the static, the improved file, six header lines, the guide, the triage):
from the first command to the commit script's `RESULT:` line - see the commit; the steps before
the commit took about 280 s. The `timing:` line of `tools/verify.sh` is in the commit script's
output.

### For the next review

- `docs/parked_triage.md` still shows two `match` rows marked WAITS: Stage func_00195130 and
  func_001954B0 (`nonmatching/Stage/`). Not new: their headers say they match only standalone
  (with func_00194F50 compiled as a static C function in front of them), not in `src/Stage.c` as
  it is - they wait for func_00194F50.
- Nothing else; Part B (the five one-run cast leads) is next.

### Scripts and scratch

`scratch_b291/hdr.py` (puts one line before the end of a parked file's first comment - the six
header lines of this part). Nothing there is needed later.
