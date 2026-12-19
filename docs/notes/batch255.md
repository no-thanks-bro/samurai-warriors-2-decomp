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

## Promotion 1: tu_00221B50 (the swing trails, 12 / 12)

- `config/units.csv`: `tu_00221B50,c,0x221B50-0x223270,,0x369BA0-0x369F60,0x39C0EC-0x39C0F0`
  between StgAmbient and im_main. The file-map rows and the 12 tu_names were already
  `tu_00221B50`.
- configure + `tools/promote.py tu_00221B50`: 12 / 12, `--data` clean, no `LABELS:`; `ninja`
  sha1 OK at the first build (data columns empty).
- Linkage: func_00222750 static (was already). `tools/static_scan.py tu_00221B50` (staging file
  deleted first): func_00221B50, func_00221BD0, func_00221C40, func_002222B0, func_00222810 -
  all five static with `tools/make_static.py`, still 12 / 12. Global: func_00222F60 /
  func_00223080 / func_002230E0 (effect.c), func_00222FF0 (types.h), func_00223040 /
  func_00223250 (tu_002488C0.c).
- Header (step 2; baseline `tools/check_parked.sh` 239 OK / MATCH 2): **types.h's
  func_00222FF0 is `int` now** (it returns func_00221C40's result; tu_00257480.c's /
  tu_00258A10.c's callers ignore it) and the unit's `#define` rename around the include is gone.
  `tools/harness_all.py` 187 units bad 0, `tools/check_parked.sh` identical (239 OK / MATCH 2).
  func_00249EB0 / func_00249F50 / func_00223250: the T24Obj / T221Fx views stay local (decision).
- Second build: **`.data` 0x369BA0-0x369F60 and `.sdata` 0x39C0EC from C** (`tools/users.py`:
  D_00369BA0, D_00369F20, D_00369F50 (+ its word labels D_00369F54 / 58 / 5C) and D_0039C0EC
  are used by this unit's functions only; `tools/rodata_range.py` covers only `.rodata` - it
  says "no .rodata"). The seven definitions `T221Def D_00369BA0[7]`, the VU1 packet head
  `u32 D_00369F20[12]`, the start offset `T221VU D_00369F50` and `u32 D_0039C0EC = 4` are
  defined in address order where their externs were (initialisers written by a script from the
  asm data file: floats in the shortest decimal form that gives the same word). `--data`:
  all four `data OK`, `layout .data OK 3 items from 0x369ba0: +0 +0x380 +0x3b0`.
