# Batch 283 - the small tools the rounds of batches 261-294 asked for

## Part A - the fix-file tools (steps 1-3)

**Summary.** Three tool steps, no decomp, nothing in `src/` changed:
`tools/check_fixes.py` (new) does the fix-file step of the real-build lane in one call;
`tools/apply_variant.py` leaves out the file's header comment and refuses unknown options;
`tools/check_parked.sh --unit U FILE` checks a parked file outside `nonmatching/<Unit>/`.
Standing line 3 of the real-build lane (`docs/queue.md`), the study line of
`docs/agent_brief.md` §6, `docs/decomp_guide.md` §2.4 and `docs/guide/procedure.md` (the
apply_variant paragraph) name them.

Nothing waited at the start: `staging/fixes/` and `staging/improved/` were empty (batch 285 put
in study 294). Study 296 (running next to this part) wrote `staging/fixes/PartsSugo6__func_00298390.c`
and a file in `staging/improved/` while this part ran - not committed by it yet, so left alone
(the next real-build item puts them in; `tools/check_fixes.py` already says the fix is
`MATCH 126/126, marker -1 line; unit PartsSugo6: 76/76 MATCH, data OK` against the live tree).

### Step 1: `tools/check_fixes.py [--apply] [FIX.c ... | DIR] [--unit-file F] [--keep DIR] [-j N]`

What it does (usage in the docstring):
- the fix files (default: all of `staging/fixes/`) are grouped by the unit in their name
  (`<Unit>__func_X.c`), checked for a `//@` line that names the same function and a version
  `fix` (or one version only), and put into a copy of the unit (`scratch_chkfix_*/<Unit>/src/`,
  deleted afterwards) in address order with apply_variant's code;
- clean-ups in the copy: the old marker comment blocks directly above the function that name its
  parked file `nonmatching/<Unit>/func_X` and no other parked file are dropped (one-line
  "NON-MATCHING ... best attempt in ..." markers and multi-line "PARKED: ..." blocks); an item of
  the fix's head (or of its version outside the function) that the unit already has above the
  function word for word (comments and white space ignored; `extern` optional) is left out
  ("dup"); an `#ifndef X / #define X / #endif` guard is left out when the unit defines X above; a
  global prototype of func_X in the unit becomes `static` when the fix defines it static (MWCC
  makes such a function LOCAL anyway - checked with readelf on a miniature - so this is only
  tidiness; a WARNING when an `include/*.h` declares it);
- CLASH: a macro / typedef / struct tag / function the head defines that the unit defines
  otherwise (or again below the function), or the compile error the fix brings in (when the copy
  does not compile, the fixes are added one at a time to find which one);
- one `mwcc_try.py --data` of the copy and, at the same time, one of the unit as it is: per fix
  file MATCH (n/n) / `diff N%` / `MATCH*` or `MATCH+LABELS` (not a match); per unit only what got
  worse than before (another function, a data DIFF, a GAP that no asm item fills, a WARNING) and
  "new data items: .rodata +N" (the unit's `config/units.csv` row may need a data range);
  a GAP line that names the asm item filling it counts as clean (guide §2);
- `--apply`: each unit whose fix files all MATCH and whose copy is clean goes over its unit file;
  the fix files and the parked files (`nonmatching/<Unit>/func_X.c`,
  `staging/nonmatching/<Unit>/func_X.c`, `staging/improved/<Unit>__func_X.c`) are deleted (an
  empty folder too); `commit paths: ...` lists what to name to `tools/commit_batch.sh`. A unit
  with any other result stays as it is.
- exit 0 = every fix MATCH and every unit clean. Nothing is written into `src/` but the
  `--apply` result.

Tests (all against copies; `scratch_b283/` holds the inputs, git-ignored):

| test | result |
|---|---|
| the four sc_ctrl fix files of study 294 Part D (`git show 18811ef:staging/fixes/...`) against `src/sc_ctrl.c` before batch 285 (`--unit-file`) | 4 x MATCH, `unit sc_ctrl: 123/123 MATCH, data OK`, AC90 / ADD0 `proto static`; the copy equals batch 285's hand-made `src/sc_ctrl.c` but for batch 285's one new description comment |
| the two tu_001A1EB0 fix files of study 294 Part B against the unit before batch 285 | 2 x MATCH, `marker -1 line` each; equal to batch 285's unit but for its two description comments and the three externs (above the function here, in the unit's list there) |
| `--apply` of those two on a scratch copy (`--unit-file`), with a dummy `nonmatching/tu_001A1EB0/func_001A4E30.c` | copy written (= the checked one), the two fix copies and the dummy deleted, commit paths printed |
| func_001A4F70's fix against today's `src/tu_001A1EB0.c` (tagged definition) | MATCH, `dup -3 (D_004E2FD4, D_004E2FD6, D_004E2FD9)` |
| a fix made from the standalone parked `nonmatching/SceneLoading/func_00354B20.c` | `CLASH typedef Layer: the unit defines it otherwise (line 24)` (the parked file's Layer has `u8 pad04[4]` where the unit has `float f4`), `marker -2 lines` |
| B130's fix with `extern float D_004E2FAC[];` added, next to ADD0's | CLASH `compile error: identifier 'D_004E2FAC' redeclared (line 3454: ...)` on B130, ADD0 `NOT CHECKED` |
| ADD0 alone and B130 alone against the old sc_ctrl (the chain broken) | `diff 15.4%` / `diff 93.5%` (study 294's 93.5%), the unit line names the WARNING (call of func_0018AAF0 without a prototype) |
| study 288's func_00278FD0 fix against tu_00278E50 before batch 288's apply | MATCH 1306/1306, `new data items: .rodata +3` (that apply needed the range 0x38C150-) |
| a bad name, two versions without `fix`, a unit that does not exist, an empty folder, `--bogus` | one `NOT APPLIED` line each with the reason; `no fix files`; argparse error |

Run time: about 3.5 s for one unit of 4 fixes (two compiles in parallel).

### Step 2: `tools/apply_variant.py`

- The comment blocks at the top of the shared text (the parked / fix file's header) are left out
  (`strip_lead_comments`); comments further down stay; `--keep-comment` keeps the old behaviour.
- argparse with `allow_abbrev=False`: `-I x` -> `error: unrecognized arguments: -I x` (exit 2),
  `--func` -> refused too.
- `version_text()` / `apply_text()` are functions now (check_fixes.py uses them).
- Test: ADD0's fix into the old sc_ctrl: only the tag and the function in the unit, no header.

### Step 3: `tools/check_parked.sh --unit U FILE ...`

- `--unit U`: the unit file of every file given is `src/U.c` (else `staging/U.c`); without it a
  file named `<Unit>__func_X.c` outside `nonmatching/` takes the unit from its name; the
  function is the name without `<Unit>__`. Files under `nonmatching/` behave as before (wall.py /
  scan_parked.py / proto_sweep.py use `unit_file` / `check` unchanged for those).
- Test: batch 285's four `staging/improved/` files from git: `--unit MiniMap
  .../MiniMap__func_002191D0.c` OK 98.8% (= today's `nonmatching/MiniMap/func_002191D0.c`);
  StateShop 92.0% and tu_0019D020 98.0% by their names; `--unit MiniMap` on the StateShop file:
  BROKEN (no spot in src/MiniMap.c), as it should.

### For the next review

- The next real-build item's first part (257) can run `tools/check_fixes.py --apply` on what
  study 296 commits; the PartsSugo6 fix already matches against today's tree.
- check_fixes.py keeps the fix's head lines above the function ("head +N"): moving new externs
  into the unit's lists stays a hand step (batch 285 did it for func_001A4F70).
- The fix's header comment is no longer copied; the description of a matched function now lives
  only in the notes and in git (batch 285 wrote a one-line comment by hand). If the main session
  wants a one-line pointer above each applied function, that is a small addition.
