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

### Commit 2: SceneLoading func_00354B20 alone

(below, once done)

### Timing

### For the next review
