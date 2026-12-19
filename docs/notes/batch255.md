# Batch 255 (real build): promote the units of batches 262 and 264

## Summary

Queue item 255, in the order of the main session's decisions (a commit after each part).

- **Part 0: two things batch 253 found** (`docs/notes/batch253.md`, "For the next review").
  (a) `tools/mwcc_try.py --data` prints a **layout line** per data section name: the object's
  sections laid out the way the linker does it (object order, each at its own alignment) from
  the first one whose original address is known, against the original's addresses -
  `layout .rodata OK  3 items from 0x37c4c0: +0 +0x30 +0x50`, or one `GAP` line per item that
  would land elsewhere. In a `src/` unit a GAP whose start is a label in
  `asm/nonmatchings/<unit>/` names that asm item (`the asm item jtbl_X starts there (the build
  fills them)`). Report only (the word DIFF is never in it: `tools/harness_all.py` /
  `tools/verify.sh` unchanged). Checked: a scratch copy of `src/tu_0023A040.c` with the old
  1-byte `""` (`static const char s[1]`) gives `layout .rodata GAP s$234 here 0x37c50c (+0x4c),
  original 0x37c510 (+0x50): 4 bytes ...` - batch 253's build failure, now visible in the
  harness; the real file says `OK 3 items`. Over all 186 `src/` units: 57 layout lines, 52 OK,
  5 GAP (StatePostBattle, StateTreasures, tu_00197AB0, tu_001A1EB0, tu_001F6F20) - each GAP
  starts at an asm item of the unit (four jump tables of `INCLUDE_ASM` functions, one
  `INCLUDE_RODATA` item), so the model agrees with the build everywhere. Staging files: one
  line (tu_00118310 `.data` OK, 8 items); the others have at most one item per section.
  Guide §2 step 3 says how to read it (§5's "`--data` checks contents, not spacing" points
  there).
  (b) Guide §2 step 3: at every promotion the unit's row name in `config/file_map.csv` and
  its functions' `tu_name` in `config/functions.csv` are made equal to the unit's name
  (`tools/static_scan.py` finds a unit's functions by the tu_name).
