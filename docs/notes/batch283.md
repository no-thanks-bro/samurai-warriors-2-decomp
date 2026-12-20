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

## Part B - the try / sweep / check tools (steps 4-6)

**Summary.** Three tool steps, no decomp, nothing in `src/` changed: `tools/mwcc_try.py --opdiff`
(new), `tools/gen_variants.py` names the parts used inside `//%%perm` items and refuses two
versions of one name, `tools/regwhatif.py` takes the best-scoring version when no `--version` is
given. `docs/decomp_guide.md` (section 3 compare block, section 2.4 regwhatif line) and
`docs/guide/procedure.md` (the `--brief` paragraph, the regwhatif paragraph and a new `[order]`
line for the PCode stages of `--keep DIR`) name them. Standing line 3: not this part's job (Part A
did it); study 296 has since committed two fix files and one improved file, and a third fix file
(`staging/fixes/tu_0019D020__func_0019D730.c`, untracked) appeared while this part ran - left
alone for item 257 Part A.

### Step 4: `tools/mwcc_try.py --opdiff`

- Per function that does not match (with `--variants`: the best version, after the `best:` line)
  the two instruction lists aligned on their mnemonics only (`difflib.SequenceMatcher`,
  `autojunk=False`; a `.word ... # cvt.w` row counts as `cvt.w`): one `@@ orig ADDR (#i) / ours
  OFF (#j)` hunk per stretch where they differ, two equal rows of context, marks `-` (only in the
  original), `+` (only in ours), `!` (another mnemonic in the same place), then `ours has more:
  ...; ours lacks: ...`. Works with `--brief`; the default output is unchanged.
- Tests: ScenePreBattle func_002D0970 (parked, 668 / ours 669, `--variants ... --brief --opdiff`
  and `-f` on a scratch copy with the version applied): one hunk, the extra `lbu $v1, 0x461($s2)`
  between `mfc1` and `bgez` at orig 0x2D0A78 (`--brief`'s first rows are at 0x2D09E4: a branch
  offset and register rows that follow from it); SceneCharaSel func_002AABA0 (701 / 703): two hunks, each an extra `lhu` plus
  the `sll` / `addu` of the index moved below the `lui` (`ours has more: lhu x2`). A whole file
  that matches (PartsSugo6 `--brief --opdiff`): nothing extra.

### Step 5: `tools/gen_variants.py`

- The parts in use are now those BASE or the head reach, directly or through the values of used
  parts - dict values and perm items alike (`reachable()`); before, perm items were not searched,
  so a part used only inside a `//%%perm` item (study 288 Part C's `@{T}`) did not add its key to
  the name. A part reached only through an unused part no longer adds its key either.
- Two versions with one name are refused: `two versions would be named 'X' (combo / combo):
  part(s) U are not used in BASE - select one key of it` (exit 1).
- Tests: a miniature (`ORD` perm whose item holds `@{T}`, `T=s1,s2`, unused `U`): old tool
  `012 012 021 021`, new `012_s1 012_s2 021_s1 021_s2`; `U='*'` refused; `--list` marks U
  "(not used in BASE)". Regression over 80 templates of the scratch folders (old and new tool,
  default selection and the first three parts `'*'`): 150 of 160 runs equal; the 10 others are
  the fix - ta9410 (`CA`/`CB`/`CU` in perm items: `a_sw_e_012_sce_cu` -> `a_sw_e_012_v_v_v_sce_cu`),
  t74f0c (`TYC`/`TYK`), t5150 (CLC reached only through the unused COL: one key fewer), and four
  selections that gave duplicate names before (unused parts with several keys) now refused.

### Step 6: `tools/regwhatif.py`

- Without `--version` (a parked file or `--variants FILE`) and with two versions or more, one
  `mwcc_try.py --variants FILE -f func --brief` run picks the version of the `best:` line (as
  `tools/wall.py` scores a parked file) and says so: `regwhatif: version floatmid - the
  best-scoring of 2 (diff, 97.5%; --version picks another)`. Before: `best` if it existed, else
  the first version. If mwcc_try gives no `best:` line, the old choice with a note.
- A variants file given as the source outside `nonmatching/` (e.g. `staging/improved/<Unit>__func_X.c`)
  stops with the exact command (`... regwhatif.py src/<Unit>.c func_X --variants FILE [--version
  NAME]`, unit and function from the file name); the usage text says the same and describes the
  PCode stages `--keep DIR` saves (for `[order]` misses, study 294 Part B).
- Tests: cmnparts func_001AFF60 (versions `draft`, `floatmid`; old default `draft` 95.1%): now
  `floatmid` 97.5%, and `--version draft` still gives the 95.1% analysis; `src/cmnparts.c
  func_001AFF60 --variants <the parked file>` the same; MiniMap func_002191D0 (3 versions): b294_l
  98.8% (= the first, ~4 s with the extra run); `staging/improved/tu_001A1EB0__func_001A50E0.c`
  as the source: the command line above. A scan of 8 multi-version parked files without a `best`
  version: only cmnparts func_001AFF60's first version was not the best one.

### For the next review

- `--opdiff` is a first-look tool for `[code]` misses of one or two instructions (the triage has
  20 such rows: `docs/parked_triage.md` lines 170-189); it says where, not why.
- gen_variants names can change for templates with parts reached only through unused parts (one
  key fewer); a note quoting an old version name of such a template may not find it again.

## Part C - promotion tools, the tidy pass, the brief (steps 7-10)

**Summary.** Four steps, no decomp, four commits (every one `sha1 OK`, 76.115% unchanged):
step 7 `tools/promote_group.py --join` (+ the suffix hint, the WARNING for BROKEN moved parked
files) and `tools/static_scan.py`'s ASM status ("stays global (asm caller)"); step 8
`tools/staging_order.py` (run by `tools/verify.sh staging/X.c`), `tools/card.py` robust against
vanishing files, `tools/wall.py`'s WAITS / STALE marks; step 9 the comment tidy of `src/` with the
new `tools/tidy_comments.py` (20 parked blocks, 141 + 6 `(asm)` marks, code unchanged); step 10
three harness lines in `docs/agent_brief.md` §5. `docs/decomp_guide.md` §2 and
`docs/guide/procedure.md` name the new options and tools; `docs/parked_triage.md` rebuilt (217
files, 9 rows WAITS, 0 STALE). Standing line 3 (fix files) is not this part's: study 296's fix
files wait for item 257 Part A (the triage now marks them).

### Step 7: `tools/promote_group.py` (and `tools/static_scan.py`)

- `tools/static_scan.py`: a new status **ASM** - nothing outside the unit uses the function, but
  an `INCLUDE_ASM` function of the unit calls it (the unit's `INCLUDE_ASM(...)` lines are read):
  always printed as `ASM  func_X stays global (asm caller func_Y)`, not counted as a candidate
  (the header line adds `; stays global (asm caller): N`). Over all 238 C units: 28 functions
  that were "OK" candidates before are ASM now (e.g. tu_00114ED0's seven, tu_001A1EB0's four).
- `tools/promote_group.py`:
  - prints `stays global (asm caller): func_X (func_Y)` under the table (from static_scan's ASM
    lines) instead of listing such a function as a static candidate;
  - usage text: a file-map row whose name has a suffix (`tu_00103060_pad_multitap`) needs the
    full unit row; a name-only row that finds no row but a suffixed one says
    `the row tu_00103060_pad_multitap - give the full row tu_00103060,c,0x103060-0x104290,,,`;
  - **`--join`** (`--note TEXT` for the evidence): a row whose range covers several whole,
    adjacent mwcc `.text` rows joins them - one file-map row named like the unit (evidence
    `joined by tools/promote_group.py --join: the rows A (range, k funcs), ...; N funcs; NOTE`,
    confidence the lowest), every other section's row of a joined name renamed with
    `; was OLD (joined into NAME)` in its evidence, the functions' tu_name. Without `--join` such
    a row is refused with the hint; a range off the rows' borders (a boundary change) and a
    non-mwcc row are always refused;
  - a superseded staging file (`staging/<old>.c` of a joined row) is named; its
    `staging/nonmatching/<old>/` files move to `nonmatching/<name>/` with the unit's own and are
    checked; **a moved parked file that is BROKEN gets a WARNING line** (for a superseded file's:
    "written against staging/OLD.c (superseded by the join): copy its context ... above the
    file's //@ tag (batch 269 Part B)"). The BROKEN lines of check_parked were mis-parsed before
    (the mode `[variants vs src/U.c]` has spaces: the parked column showed a wrong name);
  - unknown options are refused; "left to do" names the superseded staging files and prints the
    commit paths.

Tests (in copies of old commits made with `git archive` under `scratch_b283/`, `disc/` and
`tools/compilers/` linked in; nothing in the real tree):

| test | result |
|---|---|
| batch 269 Part B's join at `1e05168^`: `tu_0019E2E0,c,0x19E2E0-0x1A1CA0,,,` without `--join` / with a range ending at 0x1A1000 | refused: "covers 4 file-map .text rows ... give --join" / "not whole file-map .text rows ... a boundary change" |
| the same with `--join --note "batch 269 test"` (real run, 39 s) | `units.csv`, `functions.csv` and `src/tu_0019E2E0.c` equal batch 269's commit `1e05168`; `file_map.csv` equal but for the evidence texts; the three parked files moved, func_001A0380 / func_001A0580 each with the WARNING line (`undefined identifier 'T1A0Pl'`, from staging/tu_001A0380.c) - what batch 269 found by hand; exit 1 |
| batch 261's group of six at `931dafa^` (regression, name-only rows) | the same table as batch 261 (6 units match, func_001A1CA0 92.0%), static candidates func_001A7B50 / func_001A8A00, and `tu_001D5280: stays global (asm caller): func_001D5280 (func_001D5310)` - batch 261's note; exit 0 |
| `tu_00103060` name only; `--bogus` | the full-row hint; `unknown option --bogus` (exit 2) |

### Step 8: `tools/card.py`, `tools/staging_order.py` (in `tools/verify.sh`), `tools/wall.py`

- `tools/card.py`: a file that vanishes while it scans reads as empty (`read()` catches
  `FileNotFoundError`), and the declaration scan leaves out `src/tmp*.c` (the commit check's
  temporary files; batch 267's crash). Test: `read()` of a missing `src/tmp_gone_123.c` -> `''`;
  `card.py 0x1A4E30 --only callees` with a `src/tmpcardtest.c` present: the card as before.
- **`tools/staging_order.py FILE...`** (new): the `//@` tags and the asm placeholders
  (`/* NAME: asm ... */` at a line start) of a staging file in address order - `order OK - N
  functions (T tagged, P placeholders)` or `ORDER` / `TWICE` / `UNKNOWN` / `ADDRESS` lines and
  exit 1 (placeholder addresses from `config/functions.csv`). **`tools/verify.sh staging/X.c`
  runs it first** and fails on it ("functions out of address order"). Tests: 153 staging files
  from the history (`git show` of every 8th commit that touched `staging/*.c`): 152 OK, and the
  one FAIL is real - batch 272's `staging/tu_00114ED0.c` with func_001150E0 above
  func_00115020 / func_00115040, the order `promote.py` refused after the configure in batch 265
  (`docs/notes/batch265.md`); a copy of `staging/tu_0019E2E0.c` with two placeholders swapped and
  one added twice: three `ORDER` lines and one `TWICE`, `VERIFY FAIL`; the unchanged copy
  `VERIFY PASS`.
- `tools/wall.py`: a row whose function is not really open gets a mark at the start of its
  detail (terminal and `--md`), and the table's head counts them:
  `WAITS: a matching fix staging/fixes/U__func_X.c (tools/check_fixes.py --apply)`,
  `WAITS: a better version staging/improved/U__func_X.c (copy it over this file)`,
  `WAITS: matches as it is - ...` (class match: a staging unit's file waits for its promotion; under
  `nonmatching/`: apply it, or its header names what it waits for - Stage's two standalone
  files), `STALE: func_X is C in src/U.c - delete the parked file`. Tests: the four parked files
  with a fix in `staging/fixes/` today (PartsSugo6, SceneLoading, tu_0019D020, MiniMap) say WAITS,
  func_001A50E0 names its improved file, Stage's func_00195130 / func_001954B0 WAITS (match),
  func_00191570 nothing; `waits()` on `nonmatching/tu_001A1EB0/func_001A4E30.c` (C since batch
  285) -> STALE.

### Step 9: the tidy pass over `src/` (comments only) - `tools/tidy_comments.py` (new)

- **`tools/tidy_comments.py [--apply] [src/X.c ...]`** (report by default): (1) a comment block
  that names `nonmatching/<U>/func_X` files which all no longer exist, of functions that are all
  C now, and is a parked marker (PARKED / NON-MATCHING / best attempt / Re-run / Check:) is
  dropped with the blank lines under it (the same policy as `tools/check_fixes.py --apply`; the
  MATCH one-liners above the functions stay); a named parked file that moved (exactly one file of
  that name in another `nonmatching/` or `staging/nonmatching/` folder) gets its new path
  (MOVED); anything else is reported (NOTE / MISSING). (2) an `(asm)` mark on a declaration of a
  function that is C now (comment on the declaration's last line, alone under it, or a group
  header `/* tu_Y (asm) */` over declarations of one unit) becomes `/* <unit>.c */` with the unit
  the function is in now (`config/units.csv`); other `(asm)` text near a C function or naming a C
  unit is reported (ASMTEXT). "C" = in a C unit's range and no `INCLUDE_ASM` line for it.
- The pass: **20 parked blocks** (18 stale markers, 266 lines net, in PartsSugo6, tu_001BF8E0,
  tu_00204B00, tu_00278E50, tu_00289F90, tu_002C2160, tu_00327170 (3), tu_00332E20 (2),
  tu_00346AD0, tu_00348540, tu_0034D1E0 - the functions batch 288's fixes and earlier applies
  made C; 2 MOVED paths: tu_00300360's func_003037D0 and tu_0030BFF0's func_00315430 named their
  pre-join folders tu_00302200 / tu_00313FD0) and **141 `(asm)` marks** in 60 files (some with a
  corrected owner after a join: e.g. `tu_003126C0 (asm)` -> `tu_0030BFF0.c`, `Stage (asm)` on
  func_001907E0 -> `tu_00190780.c`); the six ASMTEXT lines fixed by hand (PartsSugo6 x2,
  StatePostBattle, StateShop, Weapon x2). 44 `(asm)` marks remain - all on functions that are
  still asm, data or library code.
- Check: every changed file's code with the comments removed (token list) equals HEAD's
  (`scratch_b283/codecmp.py`: 63 files, 0 code changes); a second run of the tool: nothing left;
  no `__LINE__` in `src/` (a dropped line cannot move a line number into the code); the commit's
  full check is the build.
- Left as it is: `src/tu_0024C7F0.c:40` names `staging/nonmatching/tu_0024A750/func_0024A750.c`
  (exists).

### Step 10: `docs/agent_brief.md` §5, the harness lines

One new bullet after the placeholder rule: a second name at one address in a promotion list is a
**linker-only name** (`// ld: NAME = 0xADDR;`, batch 265; also the way to name a C function's
address, batch 269); a "static candidate" is checked with `tools/refs.py` (asm callers in other
units, batch 265's func_00118670), not only against the C callers; a better but not matching
version of a parked file under `nonmatching/` is committed as
`staging/improved/<Unit>__func_XXXXXXXX.c`.

### Timing

| commit | step | commit script (start -> `RESULT:`) | `timing:` of tools/verify.sh |
|---|---|---|---|
| 97b9226 | 7 | 17:00:53 -> ~17:02 (~65 s) | configure 6 s, ninja 3 s, progress + units 39 s, total 48 s |
| cb1c0a9 | 8 | 17:04:50 -> ~17:06 (~70 s) | configure 5 s, ninja 2 s, progress + units 39 s, total 46 s |
| 84fc3d9 | 9 (63 src files, comments) | 17:09:35 -> ~17:11 (~90 s) | configure 6 s, ninja 19 s, progress + units 42 s, total 67 s |
| the last | 10 + guide + triage + these notes | see the commit report | in the commit report |

The join test in a copy took 39 s (configure 12 s of it); the triage rebuild 33 s.

### For the next review

- `promote_group.py --join` was tested only in copies of old commits (batch 269's join reproduced
  exactly but for the evidence text); the first real join should still go alone, with the
  WARNING lines read before the commit.
- `tools/static_scan.py` now lists 28 functions as "stays global (asm caller)" that it listed as
  candidates before; the rule "an asm caller keeps a function global" is the lane's standing
  line 1, but batch 16 / 160 / 269 kept such functions static and they matched (a static C
  function may be called by its unit's INCLUDE_ASM functions, guide section 9). If the main
  session wants those static after all, the ASM status is still the list of them.
- The tidy dropped the old PARKED blocks of 18 matched functions with their descriptions (what
  the function does) - the policy of `tools/check_fixes.py --apply`; the text is in git
  (`84fc3d9^`). A one-line description above each applied function would need a rule (Part A's
  open question).
- Stage's two standalone parked files (func_00195130 / func_001954B0) match only with
  func_00194F50 compiled in front of them; the triage marks them WAITS. They wait on
  func_00194F50 (parked 87.3%), not on a promotion.
