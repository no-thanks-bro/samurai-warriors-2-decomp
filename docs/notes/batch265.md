# Batch 265 (real build): promote tu_00114ED0 (batch 272) and the files of batch 274 (queue item 265)

## Part A

### Summary

- **tu_00114ED0 promoted alone** (0x114ED0-0x118010, the whole file-map row
  `tu_00114ED0_gs_cdvd` as one unit, data columns empty): 77 of 82 functions C (0x2B10 bytes,
  all MATCH with `--data`), the five parked ones `INCLUDE_ASM` with their attempts moved to
  `nonmatching/tu_00114ED0/` (5 OK in `tools/check_parked.sh`, scores unchanged: 93.0 / 73.8 /
  90.4 / 25.2 / 46.4%). `config/units.csv` row `tu_00114ED0,c,0x114ED0-0x118010,,,` after
  `tu_00106C80`; the file map's five rows and the 82 functions' tu_name renamed
  `tu_00114ED0_gs_cdvd` -> `tu_00114ED0` (by `tools/promote_group.py` with the full row).
- **.rodata stays extern**: `tools/rodata_range.py --staging` says the C functions use no
  .rodata of their own ("cdrom0:" D_00374848 is an extern until func_00115C60, the user of
  "\\%s;1", is C) - the column stays empty, as the decision's fallback says.
- **Linkage**: func_00117000 static (as staged) and **30 more static** - `tools/static_scan.py`
  gave 37 candidates; the 7 that an asm function of the unit calls stay global (func_00115020,
  func_001168E0 by func_00115580; func_00115D60, func_001163F0, func_00116450, func_00116540,
  func_001165C0 by func_001166C0). With the 30 static: 77/77 MATCH, the five parked files
  unchanged.
- **The file-map label fix** (D_0035D6F8, the movie library's 0x5C-byte configuration record):
  the `.data` border moved from 0x35D6FC to 0x35D754 (gcclib_00107928 0x35D6F8-0x35D754,
  tu_00114ED0 0x35D754-0x35E050). Both rows are asm data in one chunk (`data_0035D6F8` in
  splat.yaml), so the build's bytes cannot move; the commit's sha1 is the check.
- **Header and callers' prototypes** (step 2): a new `include/tu_00114ED0.h` with the
  definitions' types; `SeBank` moved into `include/SeManager.h` (from SeManager.c,
  tu_00114ED0.c and the parked `nonmatching/SeManager/func_00245190.c`). Seven units include the
  new header now and dropped their local copies: SeManager.c (16 prototypes), tu_0017BFE0.c (2),
  tu_00100840.c (2), file.c (2), tu_00343F40.c, tu_00106300.c, tu_002E9440.c (1 each). Every unit
  still matches (`tools/harness_all.py`: 225 units, bad 0) and every parked file is unchanged
  (`tools/check_parked.sh`: 223 OK, the 2 "MATCH" are the old standalone Stage files).
- **Kept out of the header** (the caller's code changes with the definition's type; each side
  keeps its own prototype, a comment says why):
  - `u16 func_00118000(u16)` - SeManager.c keeps `void (int)`: the u16 parameter makes
    func_002446F0 mask the argument (89.5%).
  - `func_001157B0(u16)`, `u16 func_001157F0(void)`, `func_00115810(int, u16)` - tu_0017BFE0.c
    keeps `int`: func_0017BFE0 88.9%, func_0017C0E0 96.4%, func_0017C270 94.7% (one `andi` each).
  - `int func_00115F80(T114Req *)`, `void func_00116100(void)` - tu_00100840.c keeps
    `void (T1008Req *)` and `int` (its func_00100A70 is `return func_00116100();`, the original
    returns v0 of a void callee; an `int` view is the only one that compiles there).
  The types that differed and did not change any code are the header's now: `u8 func_001150E0`
  and `int func_00115360` (SeManager.c had `void`), `u16 func_00117880(int, int, u16)` (SeManager
  passes a constant 0), `func_001156E0(int, int, int)` (tu_0017BFE0.c had `u32, u32, int`),
  `int func_00115E10(void *, ...)` (tu_00100840.c had `sceCdlFILE *`), `int func_00115E80`
  (file.c had `u32`).
- **Guide**: batch 272's nine idioms (the first one is the queue's line: a caller stuck near 98%
  with a same-file callee - try the callee `static` before a pragma sweep) and study 288's forms
  of all three parts (19 lines and the common rule) appended to `docs/guide/idioms.md`; index
  lines: a new line under "Before any spelling", two new `[regs]` lines (study 288's register and
  FPR forms), one new `[order]` line, references added to nine existing lines
  (`tools/guide_index.py --check`: INDEX OK 400 references). `docs/guide/headers.md`: the new
  header's row and description, SeBank in SeManager.h's description.
- Standing line 3: `staging/fixes/` was empty at the start (study 288's fix files were put in by
  batch 279). A file `staging/fixes/RelayCamera__func_00343800.c` appeared during this session -
  written by the harness batch running beside this one; not touched, not committed here.

### Tools fixed

- `tools/promote_group.py`: a unit whose `promote.py` failed crashed the table (`KeyError:
  'parked'`) after the configure had run - fixed (`r.get("parked", [])`).
- `tools/promote.py` (`short_why`): a staging placeholder `PARKED best 93.0% (prologue schedule)`
  gave `NON-MATCHING (93.0% (prologue schedule))`; now `(93.0%, prologue schedule)`.
- `tools/promote_group.py` refuses a bare unit name whose file-map row has another name
  (`tu_00114ED0` while the row was `tu_00114ED0_gs_cdvd`): give the full row
  `tu_00114ED0,c,0x114ED0-0x118010,,,` - it then renames the row itself (not a bug, a usage note).

### What went wrong on the way

- **The staging file had func_001150E0 above func_00115020 / func_00115040** (address order is
  0x115020, 0x115040, 0x1150E0): `promote.py` refused (`ORDER MISMATCH`) after the configure.
  The block was moved to its place (the functions do not depend on each other; 77/77 again). The
  harness compares each function alone, so `tools/verify.sh staging/...` cannot see this - a
  check of the tag order against `config/functions.csv` in the staging check would catch it.

### Timing

- tu_00114ED0 alone: from `tools/promote_group.py` (the first edit) to the notes about 670 s;
  the commit script's time and the `timing:` line of `tools/verify.sh` are in the commit report
  (the configure 15 s, `harness_all.py` 43 s, `check_parked.sh` all ~10 s).

### For the next review

- A staging check could compare the order of a staging file's `//@` tags and placeholders with
  the address order (batch 272's staging file had one function out of order).
- Part B (the five files of batch 274) is next. tu_00118010's notes say func_00118160 /
  func_001181A0 are called by tu_00114ED0's func_00115360: tu_00114ED0.c declares them locally
  (`/* tu_00118150 / tu_001181A0_sound */`), so Part B can move those two prototypes into a
  header of the new unit if it wants one.

## Part B

### Summary

- **All five files of batch 274 promoted and study 284's two fix files put in** (four commits):
  +2 functions in tu_00288D20 (0x320 bytes, the unit complete), and the units tu_001145F0 (6 of 7
  C), tu_00118670 (6), tu_00118010 (7, three file-map rows joined), tu_001181C0 (5) and
  tu_00118310 (2, `.data` from C) - 26 functions, 0x1BD8 bytes; 5 more static. One function
  parked (func_00114840, as staged). Every commit sha1 OK.

- **Study 284's two fix files put in** (standing line 3): `src/tu_00288D20.c` reads the board
  size through the board block (`#define T28D_TURN ((T28DTurn *)(D_005BE140 + 0x313A))` in place
  of `extern T28DTurn D_005C127A;`, t28d_home's `T28D_TURN->size == 1`), then
  `tools/apply_variant.py ... fix` for func_00288DB0 and func_00288F40 (0x190 each). `--data`:
  3/3 MATCH - the unit is complete. `nonmatching/tu_00288D20/` and the two fix files are
  deleted; the long parked headers became one short comment each.
- **Guide**: study 284's rule (a label inside a big block as a byte offset of the block's
  symbol) and batch 274's ten idioms appended to `docs/guide/idioms.md` (7029-7073); index: one
  reference added to the `[order]` alias line, seven new `[code]` lines, one new `[flow]` line,
  references added to three lines (`tools/guide_index.py --check`: INDEX OK 412 references).
- **Group 1 (plain): tu_001145F0 + tu_00118670** by `tools/promote_group.py` (rows
  `tu_001145F0,c,0x1145F0-0x114ED0,,,` and `tu_00118670,c,0x118670-0x119208,,,`, one configure):
  tu_001145F0 6/6 C MATCH + func_00114840 `INCLUDE_ASM` (93.7%, moved to
  `nonmatching/tu_001145F0/`), tu_00118670 6/6 MATCH, data OK, no LABELS line.
  - Linkage: `tools/static_scan.py` - 0 candidates in both. func_00118670 is **not** a static
    candidate (batch 274 thought so): SceneStageSel.c and SceneCharaSel.c's asm call it too.
  - Prototypes (step 2): nothing moved. tu_002E9440.c's seven prototypes agree with the
    definitions except the struct names (Se3Lis / Se3Obj / Se3Voice against S114Lis / S114Obj /
    S114Voice, the same layouts with other fields named); a shared header would need one struct
    set for both files - left as a backlog step. tu_00118670's memory functions keep the types.h
    prototypes; im_manager.c keeps its `ImKey *` view of func_00118740.
- **tu_00118010 alone** (the join of three file-map rows, by hand - `promote_group.py` refuses
  joins): units.csv row `tu_00118010,c,0x118010-0x1181C0,,,` after tu_00114ED0; the file map's
  three `.text` rows tu_00118010_sound / tu_00118150 / tu_001181A0_sound became one row
  `0x00118010,0x001181C0,.text,mwcc,tu_00118010` (evidence: the join), the `.sbss` row
  0x39C474-0x39C47C renamed tu_00118150 -> tu_00118010, the seven functions' tu_name set (script
  `scratch_b265/join118010.py`, not committed; the three edits are listed here). Configure,
  `tools/promote.py tu_00118010`: 7/7 C MATCH with `--data`, no parked files, no data columns
  (.sbss D_0039C474 / D_0039C478 and tu_00114ED0's D_0039C428 stay extern).
  - Linkage: func_00118010 static (its only caller func_00118070 is in the file; 7/7 MATCH).
  - Header: new `include/tu_00118010.h` (func_00118020 / 8050 / 8150 / 8160 / 81A0, the
    definitions' types = the callers' types); SeManager.c dropped three `extern` lines,
    tu_00114ED0.c its two prototypes. func_00118070 stays out (SeManager.c's `SeFile *` against
    the unit's `T118File *`, one 0x14-byte entry). `tools/harness_all.py`: 228 units, bad 0;
    `tools/check_parked.sh`: 222 OK. `docs/guide/headers.md`: the row and the description.
- **tu_001181C0 alone** (row `tu_001181C0,c,0x1181C0-0x118310,,,` after tu_00118010; the C runtime
  with `#pragma no_branch_likely off` at its top): 5/5 C MATCH with `--data`.
  - **The three names at 0x39BE80 could not be `config/symbol_addrs.txt` lines as the promotion
    list wrote them**: splat allows one name per address (two user names at one address are a
    "Duplicate symbol detected" error, splat/util/symbols.py; with `allow_duplicated` only one of
    them would label the address and D_0039BE80 would disappear from the asm). They are
    **linker-only names** now: comment lines `// ld: _rt_ctors_end = 0x39BE80;` (and
    `_rt_tbl_start`, `_rt_tbl_end`) in `config/symbol_addrs.txt`, which splat skips and
    `configure.py` (add_unlinked_data_refs) writes into `build/undefined_syms_auto.txt` as
    absolute entries; `tools/mwcc_try.py` reads them as known names (no "undefined symbol"
    warning). D_0039BE80 stays the asm's label.
  - Linkage: func_00118220 / 8280 / 8300 static (only same-file callers; 5/5 MATCH);
    func_001181C0 / 8200 global (main, tu_001029F0.c - its two prototypes already `void (void)`,
    the comments now say C runtime).
- **tu_00118310 alone** (row `tu_00118310,c,0x118310-0x118670,,0x35E050-0x35E0F0,` after
  tu_001181C0 - `.data` from C, as decided): 2/2 C MATCH with `--data`, the eight templates
  `data OK`, `layout .data OK 8 items from 0x35e050`. The file map's `.text` / `.data` rows and
  the two functions' tu_name renamed tu_00118310_dma_gs -> tu_00118310. splat puts the rest of
  the old row (0x35E0F0 on) into the asm chunk `data_0035E0F0` with libcdvd's data.
  - Linkage: func_00118310 static (only func_00118550 calls it); func_00118550 global
    (tu_00106300.c, `void (void)` as defined).
  - **The file map's `.data` label fix**: tu_00118310's row ends at 0x35E100 (was 0x35E110),
    libcdvd_00119208's row starts at 0x35E100 with its version string. Both lie in the one asm
    chunk data_0035E0F0, so the build's bytes cannot move (configure: split skipped, nothing
    changed); the commit's sha1 is the check.

### Per function

| function | size | runs | result |
|---|---|---|---|
| func_00288DB0 | 0x190 | 1 (`--data` after the edit) | MATCH - study 284's fix file after the board-size edit |
| func_00288F40 | 0x190 | 1 | MATCH - the same |
| tu_001145F0 (6 functions) | 0x480 | - | MATCH as staged (func_00114840 parked 93.7%, `INCLUDE_ASM`) |
| tu_00118670 (6) | 0xB98 | - | MATCH as staged |
| tu_00118010 (7) | 0x1B0 | - | MATCH as staged; func_00118010 static |
| tu_001181C0 (5) | 0x150 | - | MATCH as staged; three static, linker-only names |
| tu_00118310 (2) | 0x360 | - | MATCH as staged, .data from C; func_00118310 static |

Nothing new was decompiled; the item was promotion only. Parked: func_00114840 (93.7%, FP
registers, `nonmatching/tu_001145F0/func_00114840.c`, not retried).

### Tools changed

- `configure.py` (add_unlinked_data_refs): `// ld: NAME = 0xADDR;` comment lines of
  `config/symbol_addrs.txt` become absolute entries of `build/undefined_syms_auto.txt` - a second
  name for an address the asm already labels (splat refuses two user names at one address).
- `tools/mwcc_try.py`: reads those `// ld:` lines as known names (no "undefined symbol" warning,
  the LABELS check knows their address).

### Timing

| commit | files | seconds from the first edit to `RESULT:` | `timing:` of tools/verify.sh |
|---|---|---|---|
| 77be873 | tu_00288D20 fix files + guide, group tu_001145F0 / tu_00118670 | ~200 for the group (promote_group to RESULT); ~500 with the fix files and the guide | configure 23 s, ninja 6 s, units 40 s, total 69 s |
| 0d58f73 | tu_00118010 (join) + header | ~315 | configure 23, ninja 47, units 38, total 108 s |
| 1dade97 | tu_001181C0 + linker-only names (configure.py, mwcc_try.py) | ~205 | configure 23, ninja 7, units 39, total 69 s |
| the last | tu_00118310 + .data label fix + these notes | ~330 (see the commit report) | in the commit report |

### What remains

- The rows 0x1145F0-0x119208 are all C now except func_00114840 (parked). The item's five files
  are in; `staging/` keeps eight files (items 267 / 269 / 281 and the harness lane's).
- Backlog candidates: tu_00118010 joined into tu_00114ED0 (one source file, batch 274's
  evidence); one struct set for tu_001145F0.c and tu_002E9440.c (S114* / Se3*) so that a
  `include/tu_001145F0.h` can carry the seven prototypes.

### For the next review

- **The promotion list's `config/symbol_addrs.txt` lines were wrong as written** (three names at
  one address: a splat error) - solved with the new `// ld:` lines; a harness agent writing
  such a list should say "linker-only names".
- `promote_group.py` refuses joins (as documented); a join is a by-hand row edit (three
  `.text` rows -> one, the data rows renamed, tu_name). A `--join` option could do it the way
  `scratch_b265/join118010.py` did (about 40 lines).
- batch 274's "static candidate" func_00118670 is called by two asm functions of other units
  (SceneStageSel, SceneCharaSel): a harness agent's linkage guess needs `tools/refs.py`, not
  only the C callers.
