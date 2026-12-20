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
