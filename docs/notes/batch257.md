# Batch 257 - real build: header steps and the smallest untried functions

## Part A: what study 296 Parts A and B left in `staging/fixes/` and `staging/improved/`

**Summary:** 4 functions match (0xFE8 bytes), 2 parked files improved, the study's 7 forms in the
guide, the triage rebuilt. Two commits: the three plain fix files with the improved files and the
guide, then SceneLoading alone (its `.rodata` range grows by the jump table). The untracked
`staging/fixes/tu_002C2160__func_002CBBD0.c` belongs to the running study (296 Part C) and was
left alone.

| unit | function | size | what made it match (study 296) |
| --- | --- | --- | --- |
| MiniMap | func_002191D0 | 0x8D0 | each scissor word as two u64 locals, `g = (u64)y1 << 48;` right after y1 (Part B) |
| PartsSugo6 | func_00298390 | 0x1F8 | the loop-end stores in the source order A4, A8, AC, B0, B8, B4 (Part A) |
| tu_0019D020 | func_0019D730 | 0x320 | the base rate as an enum-typed local `T19DRate rate = 100;` (Part B) |
| SceneLoading | func_00354B20 | 0x260 | `#pragma opt_serializeassignments on` (push / pop) and cases 2 / 4 in the original's store order (Part A) |

Check before applying (`tools/check_fixes.py` on the four tracked fix files): all four MATCH;
units MiniMap 21/21, PartsSugo6 76/76, SceneLoading 12/12 (new `.rodata` item), tu_0019D020 15/15,
data OK.

### Commit 1: MiniMap, PartsSugo6, tu_0019D020, the improved files, the guide

- `tools/dk.sh python3 tools/check_fixes.py --apply` on the three plain fix files: applied, the
  fix files and `nonmatching/{MiniMap/func_002191D0,PartsSugo6/func_00298390,tu_0019D020/func_0019D730}.c`
  deleted.
- tu_0019D020: the head line `typedef enum { T19D_RATE_BASE = 100 } T19DRate;` moved next to
  T19DBool in the unit's types block (with a comment why it is an enum); "parked" dropped from two
  comments that named func_0019D730. Linkage unchanged (global; sc_ctrl.c / ItemModel.c call it).
- The unit header comments of MiniMap (21 of 25 in C) and PartsSugo6 (parked list) brought up
  to date.
- Improved files: `tools/check_parked.sh` on both (OK 88.3% / OK 97.6%), copied over
  `nonmatching/tu_001A1EB0/func_001A50E0.c` and `nonmatching/tu_0034B300/func_0034CC10.c`
  (again OK 88.3% / 97.6% there), deleted from `staging/improved/`. The units' comments above
  the INCLUDE_ASM lines now say 88.3% (the tail's luis take v0 / v1) and 97.6% (the daddiu 0x80,
  the a0 / a1 swap).
- Guide: the seven forms of study 296 Parts A and B at the end of `docs/guide/idioms.md`
  (opt_serializeassignments for lui-next-to-store blocks, the perm sweep of a store run's
  source order, the unsolved v0-busy tail, the enum-typed local against the constant fold, the
  GS word's last term as its own local, the record view from a member's address, the `== 0`
  select) with one line each in `docs/guide/index.md` (the GS word in [regs] and [order]);
  `tools/guide_index.py --check`: INDEX OK 488 references.

Result: `COMMITTED 36019e0`, progress 76.276% (4685 functions), sha1 OK, push OK.

### Commit 2: SceneLoading func_00354B20 alone

- `config/units.csv`: `SceneLoading,c,0x354200-0x355230,0x39B5F8-0x39B610,,` became
  `SceneLoading,c,0x354200-0x355230,0x39B5E0-0x39B610,,` (the jump table at 0x39B5E0, 24 bytes,
  then the string at 0x39B5F8); configure.
- `tools/check_fixes.py --apply staging/fixes/SceneLoading__func_00354B20.c`: MATCH 152/152
  ("marker -2 lines, head +3" = the inline `img_u` and the pragma push / `opt_serializeassignments
  on` lines above the tag, as the study said); the fix file and
  `nonmatching/SceneLoading/func_00354B20.c` deleted.
- Linkage: `tools/static_scan.py SceneLoading` named func_00354B20 (its only caller is
  func_00355010 of the unit); `tools/make_static.py` made it static (definition and the prototype
  at line 51); the unit stays 12/12 under `--data`.
- `--data`: 12/12 match, `.rodata size 0x18 @ 0x39b5e0` OK, `0x39b5f8` OK, `layout .rodata OK
  2 items from 0x39b5e0`.
- The unit's header comment: 12/13 MATCH, the jump table comes from C, the range 0x39B5E0.

### The triage

`tools/check_parked.sh --triage` rebuilt `docs/parked_triage.md`: 213 parked files (217 before),
WAITS 3 (9 before): the study's untracked fix tu_002C2160 func_002CBBD0 (study 296 Part C, not
mine) and Stage func_00195130 / func_001954B0 (match standalone only; their headers say they wait
for func_00194F50, parked 87.3%).

### Timing

- Commit 1 (three fix files, two improved files, the guide): about 11 minutes from the first
  edit to the `RESULT:` line, of which the commit script took 106 s (`timing: configure 24 s,
  ninja 8 s, progress + units 41 s, total 73 s`).
- Commit 2 (SceneLoading alone): see the commit script's line; the edits took about 5 minutes.

### For the next review

- Nothing went wrong: the four fix files matched in their units as the study said, and both
  improved files kept their scores in `nonmatching/`.
- `tools/make_static.py --help` treats `--help` as a file name (a traceback); its usage is only
  in the docstring.
- `staging/fixes/tu_002C2160__func_002CBBD0.c` (untracked, study 296 Part C) waits for Part E.

## Part B: step 2, the first two functions (MiniMap 0x21ABF0, PartsSugo6 0x299220)

**Summary:** 3 functions match (0xBB0 bytes): both of the item and, through the same inline,
MiniMap's parked func_0021A820 (97.5%, whose header said "the sibling func_0021ABF0 has the same
block: solve it once for both"). MiniMap 23 of 25 in C, PartsSugo6 77 of 87. func_00299220
brings data: its .sdata template (0x39C138) and its jump table (0x38D2E0), so PartsSugo6's
ranges grow (below). One commit.

| unit | function | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| MiniMap | func_0021ABF0 | 0x410 | 2 | the parked sibling's form (+ `kind` if-chain, the alpha as a `u8` local); the distance test as the inline `mn_far(m, e->x, e->y)`: differences first, the radius last |
| MiniMap | func_0021A820 | 0x3D0 | 1 | its parked best with the same `mn_far` call (was 97.5%, FPR colouring of the distance block) |
| PartsSugo6 | func_00299220 | 0x430 | 1 | `s16 r[4]; s16 q[4];` declared in this order, q's four stores before r's, nested `switch`es for the page strings, the page count from the inline `ps_pages` |

Run 1 of func_0021ABF0 (144 versions: head forms, distance forms, the cx / cy / `e->n++` order,
`u8` / `int` alpha, if / switch on `kind`): best 97.7%, exactly the sibling's distance block.
`regwhatif --keep`: the pre-RA scheduler put `mul.s r, r` right after the division and the
f260 load after it, so the 50.0 constant's FPR was free for f260 - in the original the loads
stay live across the division. Run 2 (12 inline forms): `mn_farB` (an inline with the point as
float parameters, differences before the radius) MATCH; the inline on the record pointer or
with r first: 95.4-97.3%.

### Data (PartsSugo6)

- `.sdata` 0x39C140-0x39C188 -> **0x39C138**-0x39C188: the page counts `{1, 2, 1, 5, 2, 2, 4, 2}`
  are a local array initializer; MWCC emits an inline's template where the inline is defined,
  so `ps_pages` stands just above ps_badge (its template 0x39C138 before ps_badge's 0x39C140).
- `.rodata` 0x38D290-0x38D2C8 -> 0x38D290-**0x38D300**: the jump table of func_00299220 sits at
  0x38D2E0, after "%4d" (0x38D2C8; func_00297CC0 / func_002981D0, C) and "%d" (0x38D2D0; the
  parked asm func_00298590). Both strings are now defined in C as `const char D_X[8] = "...";`
  (data.md "Short strings spaced 8 apart"): "%4d" above func_00297CC0 (its three
  `func_00120820` calls cast `(char *)`), "%d" above func_00298590's INCLUDE_ASM line (the asm
  links to the global by name). `--data`: layout `.rodata OK 7 items from 0x38d290`, `.sdata OK
  10 items from 0x39c138`, 77/77 match.
- The first commit run failed in ninja (not the sha1): splat had moved "%d" (used only by the
  asm func_00298590) into that function's INCLUDE_ASM file, and mwccgap refuses a string item
  there ("Unexpected entry in .rodata section at line 6: /* 25640000 */"). Fix:
  `D_0038D2D0 = 0x38D2D0; // force_not_migration:True` in `config/symbol_addrs.txt` (splat's
  symbol attribute); configure, `ninja`: sha1 OK. The harness `--data` does not see this (it
  compiles the unit without the INCLUDE_ASM files' data) - one line for it in data.md.
- `nonmatching/PartsSugo6/func_00298590.c` declared `extern char D_0038D2D0[];` (BROKEN after
  the definition): the extern became a comment, its three calls cast - OK 96.6% as before.

### Linkage

- MiniMap func_0021A820 / func_0021ABF0: **static** (static_scan: "stays global (asm caller
  func_0021CC70)" - same unit; the five static callees of func_0021CC70 from batch 97 are the
  same case). func_0021CC70's parked header named this as the prerequisite of its last two
  loops: its parked file goes 95.7% -> **96.8%** (52 -> 42 bad; only the arrow heads are left).
  Header updated ("best 96.8%" first).
- PartsSugo6 func_00299220: global (its only caller func_0029C7A0 is asm; no reason found to
  make it static).

### Other files

- `nonmatching/MiniMap/func_0021A820.c` deleted (matches).
- Comments: MiniMap's unit header (23 of 25, the static list), the func_0021CC70 marker;
  PartsSugo6's unit header (77 of 87, the new data); `tools/tidy_comments.py`: nothing stale.
- Guide: idioms.md 7393-7402 (the distance-test inline) with its index line ([regs] FPR);
  data.md: two sentences after "Short strings spaced 8 apart" (a string an asm function reads by
  name, and its `force_not_migration` line). `tools/guide_index.py --check`: INDEX OK 489.
- `docs/parked_triage.md` rebuilt (212 files).
- Checks: `tools/harness_all.py` units 238, bad 0; `tools/check_parked.sh` on MiniMap /
  PartsSugo6: all OK (func_00218550 73.9%, func_0021CC70 96.8%, func_00298590 96.6%,
  func_0029A6F0 39.7%, func_0029C020 72.2%).

### Timing

- Part B from the first card to the commit script: about 35 minutes of work (2 + 1 compile runs
  for the functions, one configure per data range change, the triage 30 s); the commit
  script's line is in the commit message.

### For the next review

- I also matched a PARKED function (func_0021A820): its own header asked to solve the shared
  distance block once for both, and it took one run. The same inline form is worth one run on
  other parked `[regs]` / `[order]` FPR distance tests (`r * r <= dx * dx + dy * dy`).
- func_0021CC70 (96.8%) has only the MN_ARROW head left (index k * 0x29 first, the base `lui`
  late); the remaining MiniMap asm function is func_00218550 (73.9%).
- A data change that a C jump table needs can pull in strings of asm functions: defining them
  as `const char [8]` globals worked without INCLUDE_RODATA (mwccgap fails on string items).

## Part C: step 2, PartsSugo6 0x2916A0 and ModelSugo6 0x2E6990

**Summary:** 2 functions match (0x9C0 bytes): PartsSugo6 func_002916A0 (78 of 87 in C) and
ModelSugo6 func_002E6990 (the unit's last asm function: ModelSugo6 is all C, 57 of 57). The
`D_0039C140` line is out of `config/symbol_addrs.txt` (configure + ninja: sha1 OK before the
commit). One commit.

| unit | function | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| PartsSugo6 | func_002916A0 | 0x4B0 | 3 | ps_badge with the alpha / last argument as parameters; a new inline `ps_human(i)` = `SG_GAME->pl[i].f24.b1 == 0 ? 0 : 1` (the original's `bnez; b; daddu 0 / li 1`); `s16 r[4]; s16 q[4];` in this order (q at 0xA0, r at 0xA8); the pad byte through PS_G48 (moved up) |
| ModelSugo6 | func_002E6990 | 0x510 | 1 | vu0CopyVector / AddVector, three `wrap_h(f1C0.c + f190.c)`, vu0UnitMatrix + vu0Micro50 + `vu0MulMatrix(m120, m120, m)` (the "handwritten" addi lines are that inline), `QVec m[4]; QVec d;` in this order, compares as `!(c <= v)` / `c < v` (`v >= c` / `v < c` gave `bc1f`: 83%) |

Run 1 of func_002916A0 (32 versions, ps_human `? 1 : 0` forms, u8 / int locals, the pad byte by
view or by raw offset, the call compare's operand order): 85.9%, the four bool selects `beqz`
where the original has `bnez`. Run 2 (six bool spellings): `== 0 ? 0 : 1` and the if-return
`if (b1 == 0) return 0; return 1;` 89.2%, only the stack slots of r / q swapped. Run 3 (the
declaration order): MATCH (int / u8 locals, the view and the call compare's order all match).

### Changes around them

- PartsSugo6: `ps_badge(r, q, i, x, y)` became `ps_badge(r, q, i, x, y, a, b)` (alpha and the last
  argument of func_0028CDE0; func_002962F0's two calls pass `0x80, 0` - the unit stays 78/78,
  its data layout OK). PsPl48 / PsGame48 / PS_G48 moved from above func_0029BA10's block to
  just below ps_badge (a pointer comment where they were). Local prototypes for func_00291B50
  (static, defined below), func_003271D0 (tu_00327170) and the .rodata string pointers
  D_003893C8 / D_003893D0 (`extern char *const`, only this function). Linkage: global (its
  caller SceneCharaSel func_002AF680 is in another unit); SceneCharaSel.c's prototype comment
  says "C since batch 257".
- `config/symbol_addrs.txt`: `D_0039C140 = 0x39C140;` and its comment removed (no asm reads the
  ps_badge template any more); configure + `ninja`: sha1 OK.
- ModelSugo6 func_002E6990: static_scan named it a candidate, but static it changes its caller
  func_002E8D30 (94.8%): kept global, the reason in its comment. (static_scan also names
  func_002E76F0 / func_002E8170 - not tried, not in this item.) func_002E67E0's comment no longer
  says an asm function calls it.
- Unit header comments of both units brought up to date; `tools/tidy_comments.py`: nothing stale;
  `tools/check_parked.sh nonmatching/PartsSugo6 nonmatching/SceneCharaSel`: 6 OK, scores
  unchanged (96.6 / 39.7 / 72.2 / 97.7 / 68.5 / 99.4).
- Guide: one idiom (idioms.md 7403-7407, the bool inline whose 0 arm falls through) with its
  index line next to the `? 1 : 0` one; `tools/guide_index.py --check`: INDEX OK 490.

### Timing

- Part C from the first card to the commit script: about 25 minutes (3 + 1 compile runs, one
  configure + ninja for the symbol_addrs line); the commit script's line is in the commit message.

### For the next review

- Both functions went fast because their unit already had every inline they needed (ps_badge,
  wrap_h, the VU0 helpers): "handwritten" in the card of a VU0 function is the vu0MulMatrix
  inline's `addi` lines, not hand-written code.
- PartsSugo6 has 9 asm functions left (3 parked: func_00298590, func_0029A6F0, func_0029C020).
