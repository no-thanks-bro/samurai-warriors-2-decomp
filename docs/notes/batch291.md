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

## Part B

### Summary

The one-run cast lead of study 302 Part D (`(f32)` on the screen y inside the 1.1666666f product,
the form that matched func_0018B1B0 and func_00181470) on the five parked files it listed:
**0 of 5 gained**, nothing in the build changed. Four runs (one each, the parked best and the cast
form in one `--variants` compile; no second form), one file without a run (the cast is already
there). One header line in each of the five parked files; one scope line in the guide. Functions
added 0, parked 0 new.

| address | unit | size | form run | before | after |
| --- | --- | --- | --- | --- | --- |
| 0x218550 | MiniMap | 0x6C0 | `1.1666666f * ((f32)sy - 2.0f)` / `(2.0f + (f32)sy)`, both halves | 74.2% | 74.2% (same 138 bad) |
| 0x1ADFD0 | tu_001AD1A0 | 0x760 | `1.1666666f * (f32)fh` / `(f32)fb`, six Y corners | 90.4% | 90.4% (same 64 bad) |
| 0x202CA0 | tu_001FEBA0 | 0x9F0 | none - see below | 67.0% | 67.0% |
| 0x276CA0 | tu_002691D0 | 0x690 | `0.5f * (f32)(1.1666666f * (f32)v.y)` in t26a_xyz (as a second inline t26a_xyz_c) | 87.1% | 87.1% (same 81 bad) |
| 0x277330 | tu_002691D0 | 0x6D0 | the same | 85.0% | 85.0% (same 96 bad) |

- func_00202CA0: its product is `1.1666666f * (f32)(y + 4)` with y an int, and the original does
  the same (`addiu a3, a2, 4; mtc1; cvt.s.w` at 0x202FA0, then `lui 0x3F95`): the cast is already
  on the screen y, and `(f32)y + 4.0f` would be other code. So the lead had nothing to change -
  the item's list was taken from the study's "not read for their miss" list; the study's own
  condition ("where the header names a constant order or a missing nop near the product") fits
  none of the five.
- MiniMap func_00218550: a look at `--diff` of the cast version shows ours already builds 2.0f
  (`lui 0x4000`) before 1.1666666f (`lui 0x3F95`) in both halves, as the original does - the
  miss the cast fixes is not there. Its misses stay the ones its header names (the half-0 folded
  MN[0] addressing, the comma condition, the m copy, the chara-address CSE).
- `tools/check_parked.sh` on the five files after the header lines: OK, the same scores as their
  headers (74.2 / 90.4 / 67.0 / 87.1 / 85.0).

### Header lines (put in, before the end of each first comment)

- `nonmatching/MiniMap/func_00218550.c`: the cast in both halves - 74.2%, no change; ours already
  builds 2.0f before 1.1666666f.
- `nonmatching/tu_001AD1A0/func_001ADFD0.c`: `(f32)fh` / `(f32)fb` - 90.4%, no change.
- `nonmatching/tu_001FEBA0/func_00202CA0.c`: no run - the product already casts the int y.
- `nonmatching/tu_002691D0/func_00276CA0.c`, `func_00277330.c`: `(f32)v.y` in t26a_xyz - 87.1% /
  85.0%, no change.

### New idioms (one line each)

- Scope of the cast idiom (`docs/guide/idioms.md` 7716-7721, one line in `docs/guide/index.md`;
  `tools/guide_index.py --check`: INDEX OK 559 references): `K * ((f32)v - c)` fixes only the order
  of the product's two `lui`s - look at them in `--diff` first; when ours already has the
  original's order the cast changes nothing (0 of 4 here).

### Timing

One group (four runs, five header lines, the guide line, the notes): about 10 minutes from the
first command to the commit script; the `timing:` line of `tools/verify.sh` is in the commit
script's output.

### For the next review

- The item listed five files the study had not read for their miss; none had the constant-order
  miss the cast fixes (one already had the cast). A one-run lead taken from a "same code" list is
  worth one look at the `lui` order in `--diff` before it becomes a run.
- Nothing is left of item 291.

### Scripts and scratch

`scratch_b291/hdr_b.py` (the five header lines), `scratch_b291/b/v*.c` (the four variants files:
the parked best and the cast version). Nothing there is needed later.
