# Batch 269 (real-build lane): promote the files of batches 278 and 280

## Part A

### Summary

The two staging files of batch 278 promoted, each alone (the decision: one carries a join and
two symbol lines), with the types.h tests and the `.bss` label fix:

- **tu_0034A6A0** (0x34A6A0-0x34B300, its own row; `staging/tu_0034A6A0.c`, complete since study
  290 Part A): 6 of 6 C, nothing parked, data columns empty. func_0034A960 static (as staged),
  func_0034A6A0 static (`tools/static_scan.py`'s one candidate; the unit stays 6/6). The stale
  comment `tu_0034B2C0 (asm)` at src/tu_0025CDA0.c's prototype of func_0034B2C0 now names
  tu_0034A6A0. Prototypes: effect.c's three agree with the definitions (no change).
  Commit 31c7c0f.
- **tu_0034B300** (0x34B300-0x34D1E0: the file-map rows tu_0034B300 and tu_0034CB00 joined, as
  staged): 8 of 10 C, func_0034C1E0 (59.9%) and func_0034CC10 (now 96.0%) `INCLUDE_ASM`, their
  parked files in `nonmatching/tu_0034B300/`. Data columns empty. func_0034B300 / func_0034B680
  stay `static` as staged (`tools/static_scan.py`: 6 global, 2 static, 0 candidates; their only
  caller is the asm func_0034C1E0 of the same unit - guide §9: a static C function may be called
  by an `INCLUDE_ASM` function of its unit; the commit's build is the check).
- `config/symbol_addrs.txt`: `fptodp = 0x124CC8; // type:func` (renames func_00124CC8 in the asm
  libc_00124B80; nothing in C named it) and `// ld: _dpfle = 0x143B50;` - **a linker-only second
  name**, not a splat name: 0x143B50 is tu_00143B50.c's C function func_00143B50, and a splat
  name there would rename the asm callers' `jal func_00143B50` to a symbol no object defines.
  configure writes `_dpfle = 0x143B50;` into build/undefined_syms_auto.txt.
- **types.h, both tests held** (`tools/harness_all.py` "units 234, bad 0" and
  `tools/check_parked.sh` "224 OK, BROKEN 0", every score as before each step):
  1. `int func_0034CB00(void);` / `int func_0034C1E0(void);` moved into types.h (next to
     func_0034BB30) from StatePreBattle.c and tu_0023C8C0.c; func_0011BAB0 stays local.
  2. `extern QVec D_00399710[];` / `extern QVec D_00399860[];` (were `u8 [][16]`); the users now
     pass `&D_00399710[k]` / `&D_00399860[k]`: StatePreBattle.c (5), tu_0023C8C0.c (3),
     tu_0034B300.c's func_0034BED0 (1), nonmatching/tu_0023C8C0/func_0023FD00.c (2).
     func_0034CC10's parked file now reads `D_00399710[t34b_dd()].y` directly: 94.9% -> 96.0%
     (19 bad, [flow] - only the stick-byte select is left).
- `config/file_map.csv`: the two `.text` rows joined into one (evidence names batch 278's
  boundary section); the `.rodata` row 0x399714-0x399F50 and the `.bss` row 0x5F3C58-0x5F3EB0
  renamed tu_0034CB00 -> tu_0034B300; **the `.bss` border 0x5F3BB4 -> 0x5F3BB0** (tu_0034A6A0's
  row ends, tu_0034B300's starts at SpbCam's first word) - a label fix, configure reads only the
  `.text` rows; the sha1 line of the commit is the check. `config/functions.csv`: tu_name of
  func_0034CB00 / func_0034CC10 = tu_0034B300.
- types.h comments: func_0034CC10's owner tu_0034B300 (was tu_0034CB00), the two block
  comments say tu_0034B300 is C since batch 269.
- The idioms of batch 278's notes (seven) and the QVec-table one of this part are at the end of
  `docs/guide/idioms.md` (lines 7123-7153), one line each in `docs/guide/index.md` under their
  class (`tools/guide_index.py --check`: INDEX OK 434 references); `docs/guide/headers.md`'s
  types.h description has the batch 269 entry.

No function was written or retried (promotion only). `staging/fixes/` is empty (nothing for
standing line 3 in this part; the header lines of study 290 are Part C).

### Parked (unchanged, not retried)

| function | unit | best | class | lead |
|---|---|---|---|---|
| func_0034CC10 | tu_0034B300 | 96.0% (was 94.9%) | [flow] | the stick bytes: `%lo(D_0043FA04) + k * 0x68`, `lbu 4 / 5`, `bnez ok -> load; b; daddiu 0x80` |
| func_0034C1E0 | tu_0034B300 | 59.9% | draft | the at point's copy of SpbCam f10 is a two-pass element copy in the original |

### Timing

| group | files | seconds (first edit -> `RESULT:`) | verify `timing:` |
|---|---|---|---|
| 1 | tu_0034A6A0 | ~205 (04:45:46 -> 04:49:11) | configure 32 s, ninja 15 s, progress + units 53 s, total 100 s |
| 2 | tu_0034B300 (+ symbol lines, types.h tests, map fix, guide) | see the commit | (in the commit log) |

### For the next review

- The `// ld:` linker-only form is the way to give a C function's address a runtime name
  (here `_dpfle`); worth a line in `docs/guide/procedure.md` step 4 next to `fptodp`.
- func_0034CC10 is one class away (the stick-byte select); a study candidate with the pad-stick
  helper lead.

## Part B

### Summary

The two staging files of batch 280, each alone (the decision: one joins four rows with a
fallback, the other takes `.rodata` and `.data` from C):

- **tu_0019E2E0** (0x19E2E0-0x1A1CA0: the file-map rows tu_0019E2E0, tu_0019F230, tu_001A0380
  and tu_001A0B20 joined, as staged): 3 of 8 C (func_0019E2E0, func_0019EFC0, func_001A1B40),
  data columns empty. `INCLUDE_ASM`: func_0019E7D0 (95.7%), batch 268's func_001A0380 (62.2%) and
  func_001A0580 (71.1%), the giants func_0019F230 / func_001A0B20. `staging/tu_001A0380.c`
  deleted (superseded); the three parked files are in `nonmatching/tu_0019E2E0/`.
  `tools/static_scan.py`: 3 global, 0 candidates (all have callers outside the unit).
  - Batch 268's two parked files were written against `staging/tu_001A0380.c` and came out
    BROKEN against the joined unit (`undefined identifier 'T1A0Pl'`): that file's context (its
    "other units" prototypes, the T1A0 views, t1a0_on / t1a0_raise, `#include "tu_00250FD0.h"`)
    now stands above each file's `//@` tag. `tools/check_parked.sh nonmatching/tu_0019E2E0`:
    3 OK at their header scores (95.7%, 62.2%, 71.1%). The headers' re-run lines name
    `src/tu_0019E2E0.c`.
  - `config/file_map.csv`: the four `.text` rows as one row (evidence: batch 280's "Unit
    boundary: tu_0019E2E0"); the `.data` rows 0x3632A0-0x363320 / 0x363320-0x3635B0 and the
    `.sdata` row 0x39BFA8-0x39BFE8 renamed tu_0019F230 / tu_001A0B20 -> tu_0019E2E0 (labels;
    the data stays asm data with the giants). `config/functions.csv`: tu_name of the five
    functions of the three joined rows = tu_0019E2E0.
  - Prototypes (step 2): StatePostBattle.c's `func_001A1B40(int p, int n, int f)` -> `u32 n`
    (the definition's type): `tools/harness_all.py` "units 235, bad 0", `tools/check_parked.sh`
    "227 OK, BROKEN 0" (the two MATCH lines are nonmatching/Stage's old 100% standalone files,
    not this step). Stale owner comments: func_001A0580 in ItemModel.c / tu_0017D360.c
    (tu_001A0380 -> tu_0019E2E0), func_0019E2E0 in types.h (now C). func_0019F230's two views
    (`void (int, int, int)` in tu_0027C110.c / tu_00329680.c, `int (int, int, int)` in batch 268's
    parked file) stay as they are until it is written.
  - The idioms of batch 280's notes (seven) plus func_0019E2E0's product-into-a-local form are at
    the end of `docs/guide/idioms.md` (lines 7154-7181), one line each in `docs/guide/index.md`
    (`tools/guide_index.py --check`: INDEX OK 442 references). Batch 284's byte-offset rule was
    already in (idioms.md 7031-7040).
  Commit 1e05168.
- **tu_00337D30** (0x337D30-0x339C10, its own row; `staging/tu_00337D30.c`, complete since study
  284): **4 of 4 C, nothing parked**. units.csv row
  `tu_00337D30,c,0x337D30-0x339C10,0x399400-0x399470,0x36E7C0-0x36E7E0,` (after tu_00332E20):
  the `.rodata` column is the full 0x399400-0x399470 (study 284: all three jump tables from C,
  not the decision's 0x399400-0x399420), the `.data` column func_00337ED0's local table.
  `--data`: 4/4 MATCH, `@143` .data 0x14 @ 0x36E7C0 OK, `@335` / `@590` / `@839` .rodata OK,
  `layout .rodata OK 3 items`. No fallback was needed (the commit's sha1 line is the check).
  All global as decided: `tools/static_scan.py` names func_00337D30 a candidate (only
  func_00337ED0 calls it); kept global per the decision ("All global"), not tried static.
  Prototypes: tu_00329680.c's three agree with the definitions (owner comments "asm" ->
  `tu_00337D30.c`). No file-map / functions.csv change (the rows already carry the name).
  D_005C1228 is not named in C (study 284's `T337_KEPT`), so no symbol line.

No function was written or retried (promotion only). `staging/fixes/` held nothing for this
part when it started (the untracked `staging/fixes/` that appeared meanwhile is study 292's and
not in these commits). The header line study 292 wants in func_0019E7D0's parked file ("no
declaration-order sweep (regwhatif: graph differs, batch 292)") was not written: the file moved
to `nonmatching/tu_0019E2E0/func_0019E7D0.c` in this part, so it belongs to Part C's list.

### Parked (unchanged, not retried)

| function | unit | best | class | lead |
|---|---|---|---|---|
| func_0019E7D0 | tu_0019E2E0 | 95.7% | [code] (regwhatif: graph differs, split web) | the item byte re-read with its address recomputed inside the branch (twin of tu_0019D020's func_0019DA50) |
| func_001A0380 | tu_0019E2E0 | 62.2% | draft | the flag word GsPlayer +0x1C's address kept in t0 |
| func_001A0580 | tu_0019E2E0 | 71.1% | draft | frame 0xA0 vs 0xB0 (the level copy on the stack), the item byte re-read |
| func_0019F230 / func_001A0B20 | tu_0019E2E0 | - | giants (0x1150 / 0x1020), never tried | each other's twins (character / officer level-up): a study, one as a template from the other |

### Timing

| group | files | seconds (first edit -> `RESULT:`) | verify `timing:` |
|---|---|---|---|
| 1 | tu_0019E2E0 (+ the join, the parked-file repair, the prototype test, the guide) | ~546 (05:02:11 -> 05:11:17) | configure 23 s, ninja 51 s, progress + units 44 s, total 118 s |
| 2 | tu_00337D30 | see the commit (first edit 05:11:22) | (in the commit log) |

### What remains in the units

- tu_0019E2E0: five functions asm (three parked, two giants). The giants are the larger pool
  (0x2170 bytes together) - a study item; func_0019E7D0 could join tu_0019D020.c's twin
  func_0019DA50 later (the backlog's join candidate).
- tu_00337D30: complete.

### For the next review

- A join that supersedes another staging file breaks that file's parked attempts: they were
  written against the old file's context. The repair (the old file's types / inlines /
  prototypes above each `//@` tag) is cheap; a promotion item that supersedes a staging file
  could say so, or `tools/promote_group.py` could warn when a moved parked file is BROKEN (it
  already runs check_parked on moved files; the by-hand path does not).
- func_001A0580 is declared in three C files (ItemModel.c, StatePostBattle.c, tu_0017D360.c,
  all `int (int p, int n, int f)`): a candidate for types.h in a header step (item 257).

## Part C

### Summary

No decomp (standing line 3 of the real-build lane). Done:

- **Fix file applied**: `staging/fixes/tu_0027C110__func_00283830.c` (study 292 Part B) into
  `src/tu_0027C110.c` with `tools/apply_variant.py ... fix` (the version's macros T27_MONEY /
  T27_MSG1 / T27_MSG2 / T27_MSGE / T27_EV land above the tag; no `--func-only`, the unit has
  none of them). `mwcc_try.py src/tu_0027C110.c --data`: 85/85 match, three `.rodata` items OK,
  `layout .rodata OK`, exit 0. The function is a compare chain (no jump table: the 26 cases
  are `beq` tests on D_005BE130), so the unit's `.rodata` column stays as it is.
  `nonmatching/tu_0027C110/func_00283830.c` and the fix file are deleted; the old
  "NON-MATCHING" comment in the unit gave way to a short one. tu_0027C110: 84 of 97 C.
- **Header lines** put into 44 parked files under `nonmatching/` (by `scratch_b269c/hdr.py`,
  described below; each line at the end of the file's first comment):
  - study 292 Part A: the 26 "graph differs" files (the table's `graph:` rows; func_0019E7D0 is
    under `nonmatching/tu_0019E2E0/` since Part B) get "no declaration-order sweep (regwhatif:
    graph differs, batch 292)" plus the kind and the virtuals in a few words;
  - study 292 Part B: its five lines (func_002CBBD0, func_0021F9B0, func_00288190, func_002AD970,
    func_0018D8E0);
  - study 290 Part B: its five lines, and the three improved versions, re-checked first
    (`scratch_b290/b/`): func_002191D0 gets `//== ein_s` (96.3%) as its first version, header
    "best 96.3%"; func_00202CA0 gets `//== xy_s` (67.0%), the old `//== best` renamed `b205` so
    that `tools/regwhatif.py` (which takes `best`, else the first) does not pick the old one,
    header "best 67.0%"; func_003542E0 (standalone) is study 290's `yx_s.c` (SL_VTX's last line
    and `s64 y0;`), header "best 91.8%";
  - study 290 Part D: its eight lines (func_0018B130's stub MATCH, func_001FCB90,
    func_001EB700, and the five "unchanged with the callee global").
  `tools/check_parked.sh` on the 44 files: OK 44, BROKEN 0, every score equal to its header.
- **Study 292 Part C is not committed yet** (batch 292 runs now): its header lines and any fix
  file are left for item 281 Part A, as the item says.
- **Guide**: study 292 Part B's form (bit-field stores to a label inside a big block as a byte
  offset of the block) and its negative result (a compiler-made instruction one slot off: no
  source form moves it), study 290 Part B's three GS-word forms and Part D's empty-static-stub
  test appended to `docs/guide/idioms.md` (section "Study 290 Parts B and D, study 292 Part B"),
  one line each in `docs/guide/index.md` (the alias line now says "bit-field stores too");
  `tools/guide_index.py --check`: INDEX OK 448. (Batch 267 had put in study 290 Part A only;
  Part C's forms belong to item 281's promotion of its two staging files.)
- **Triage**: `tools/check_parked.sh --triage` rebuilt `docs/parked_triage.md`: 235 files -
  calls 1, flow 52, regs 26, order 82, code 67, match 7. The 7 "match" rows are not stale: the
  five staging files of tu_0024BF70 / tu_0024C7F0 (study 290 Part C, promoted by item 281 Part
  B) and Stage's func_00195130 / func_001954B0 (they match only with func_00194F50 as static C
  above them, batch 113).

Functions added: 1 (func_00283830, 0xD90). Parked: none new. Tool calls: about 35.

### Tools (scratch, described here; not in `tools/`)

- `scratch_b269c/hdr.py [--dry]`: a list of (parked file, line); each line goes at the end of
  the file's first comment (before its first `*/`), in that comment's style (` * ` or three
  spaces), wrapped at 100 columns; the three study 290 versions are put in by exact-once text
  edits (asserting one hit each). A general `tools/add_header_line.py FILE "TEXT"` would save the
  next apply part a script; not written (one use so far).

### For the next review

- The three improved parked versions sat only in `scratch_b290/` (git-ignored) - a study that
  improves a parked file under `nonmatching/` should put the version text into its notes or a
  `staging/fixes/` file marked "not a match, version only", or the real-build part has to hunt
  for it in scratch.
- 7 "match" rows in the triage are expected (above); `tools/wall.py` could mark rows whose
  file is a staging file waiting for promotion, so they do not read as stale.

## Part D

### Summary

Step 3: the largest pool of `tools/untried.py` without tu_002691D0 is **tu_00151020** (8
untried, all large). Taken: its smallest, **func_00156450** (0x6A0, 422 insns; the only one
under 0x900; no twin at 0.40 or more). **MATCH** in 8 compile runs (run 9 = the unit's
`--data`: `63/63 match`, exit 0, no data item). Global (its callers func_00156EB0 and
func_0015DF70 are asm).

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x156450 | 0x6A0 | 8 | the fmod wrap macro; a real slot pointer local; counter declared before the pointers (function and inline); early return; `src` reused before the first store |

What the function is: the character's model object (`Chara.f11C`, a new local `Mdl` view in
tu_00151020.c with `MdlSub` at 0x210, `MdlSrc` 0x70-byte source parts at 0x208, `MdlDst`
0x20-byte draw parts at 0x218) gets `f210 = f214 = func_001563B0(o, mv)` and two action flags;
every part's vector is copied and its three angles become `wrap(fmodf(a, 2 pi))`; part 0's
`v10` is then set to (0, y, 0, 1). The same copy (`mdl_sync`, an inline) runs for the two weapon
slots at Chara + 0x290 / + 0x300 (local `WSlot`, 0x70: `f44` the slot's `Mdl *`, bit 2 of 0x4C
= in use) when `mv->f30->f0A` / `f08` is not 0xFFFF.

How it got there (runs): 1 - first template, 60.2% [code] (`lw 0x2D4(s5)` where the original
has `addiu a0, s5, 0x290; lw 0x44(a0)`); 2-3 - bit test inside the inline: flow +2 blocks,
still folded; 4 - `vp()` on the inline's parameter: still folded; 5 - the slot pointer as a
real local of the function assigned in the test's block: [order], 61.6%; regwhatif: "no single
move or swap (2148 orders)"; 6 - a `//%%perm` of the inline's declarations: `int i` before
`dst` / `src` 93.6%, of the function's: 67.1%; 7 - both: 99.1% (one `lwc1` one slot early, the
epilogue's float restores after the `lq`s); 8 - early return (`if (!src) return;`, the known
epilogue idiom) and `src = MDL(o)->f208;` before the stores: MATCH.

### Header changes (step 2 of the lane: `tools/harness_all.py` units 236 bad 0,
`tools/check_parked.sh` 226 OK / 0 BROKEN, every score equal to its header)

- `include/types.h`: `Act.f08` / `Act.f0A` (u16, 0xFFFF = none; were part of `pad08`, which
  no file used); `f32 func_00137098(f32 x, f32 y)` (gcclib fmodf) moved from tu_00204B00.c
  (now two C users); `docs/guide/headers.md` updated.

### New idioms (in `docs/guide/idioms.md` 7214-7231 and `docs/guide/index.md`)

- An fmod angle wrap with a `jal func_00137098` in every test and arm: a macro around the
  call, `(PI < FM(x)) ? FM(x) - 2PI : ((-PI >= FM(x)) ? 2PI + FM(x) : FM(x))`.
- `addiu a0, s5, 0x290` in the delay slot of a bit test that folds to `lb 0x2DC(s5)`, then
  `lw 0x44(a0)`: a real pointer local assigned in the test's block (an inline parameter and
  `vp()` fold).
- A loop counter in a higher s-register than the pointers it walks with: declare it first,
  also inside an inline.
- A pointer load chain before a float store with the field's `lwc1` after it: the pointer in a
  variable before the store, the field read after it.
- Confirmed: `if (!p) return;` instead of `if (p) { ... }` gives the epilogue's `lwc1 f22`
  before `lq s7` (idioms 2040-2042, func_0021BF60).

### What remains in the unit

tu_00151020: 7 untried (func_0015AEF0 0x1350, func_0015C640 0x1930, func_00159A80 0x1470,
func_00154380 0x1290, func_00156EB0 0xD40, func_0015EE50 0xD20, func_0015DF70 0xA60), 2
parked. func_00156EB0 and func_0015DF70 (the two callers of func_00156450) have the same slot
shape (`addiu v1, s2, 0x290; lw 0x44(v1)`, `addiu v0, v1, 0x210` for `&m->s210`) and the wrap
study's 2 pi wraps: with the `Mdl` / `WSlot` views and the real-local idiom they are the next
candidates of this unit (func_0015DF70 first, the smaller).

### Timing

One function, no promotion: about 45 tool calls; `tools/harness_all.py` 43 s,
`tools/check_parked.sh` 32 s; the commit's verify time is on its `timing:` line.

### For the next review

- Nothing blocked. The `Mdl` / `WSlot` views are local to tu_00151020.c; tu_00161620.c casts
  `c->f11C` to `ModelInst2 *` (model.h; `used` bit at 0x20C) - `Mdl` is likely the same object
  (0x20C bit 1 here). Merging the two views is a header question for a later item, not done here.
