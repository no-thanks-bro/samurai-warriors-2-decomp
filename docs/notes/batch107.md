# Batch 107 (real build): one C unit tu_00300360 (0x300360-0x30B0B0), tu_00305AE0 promoted

Queue item 107. Written as the batch goes; the summary is updated at each commit.

## Summary

- Part 1 (merge alone): the file map's 24 `.text` units tu_00300360 ... tu_0030AAD0
  (0x300360-0x30B0B0, 201 functions) are one C unit `tu_00300360`. **sha1 OK at the first
  build as one unit** - the wide merge works, no fall-back needed. Progress unchanged
  (26.438%, 1671 functions); C files 71 -> 69 (three old C units became one).

## 1. The merge (part 1)

- `config/units.csv`: the rows tu_00300360 (0x300360-0x300B80), tu_00300B80 (0x300B80-0x301FC0)
  and tu_00302200 (0x302200-0x305AE0) became one row `tu_00300360,c,0x300360-0x30B0B0,,,`.
- `config/file_map.csv`:
  - the 24 `.text` rows joined into `0x00300360,0x0030B0B0,.text,mwcc,tu_00300360,medium,...`;
  - `.rodata` 0x398070-0x398410 (were tu_00300360, tu_00302200, tu_00305AE0, tu_00308A80) one row;
  - `.data` 0x36DDE0-0x36DFE0 (were tu_00307DD0, tu_00309BF0) one row;
  - `.sbss`: tu_002F3C20's row 0x39C75C-0x39C7AC ends at 0x39C770 now; 0x39C770-0x39C7CC is
    tu_00300360's (D_0039C770 ... D_0039C780 are tu_0030AAD0's, D_0039C784 tu_0030A950's, ...
    D_0039C7AC-B8 tu_00305AE0's, D_0039C7BC-C8 the old tu_00302200's - the reverse text order);
  - `.bss`: tu_002F9D10's row 0x5E7100-0x5EBF10 ends at 0x5E7BD0 now; 0x5E7BD0-0x5EC590 is
    tu_00300360's (batch 106 "Unit boundary" point 3). configure.py reads only the `.text` rows,
    so the data rows change nothing in the build.
- `config/functions.csv`: tu_name of the 193 functions of 0x300B80-0x30B0B0 set to tu_00300360
  (`funcasm.py --unit tu_00300360`, `refs.py`, `loop_guards.py` see 201 functions).
- `src/tu_00300360.c` built by a script from configure's fresh skeleton (the three old files
  moved away first, guide §9): the old tu_00302200.c types / data / prototypes / helpers at the
  top, then the functions in address order - the old tu_00300360.c and tu_00300B80.c bodies, the
  `INCLUDE_ASM` of func_00301FC0, the old tu_00302200.c body, the skeleton's lines from
  0x305AE0 on; every `INCLUDE_ASM` path is `asm/nonmatchings/tu_00300360`; the function order
  was compared with the skeleton's list (identical, 201 names).
- Clashes settled: both small files had their own `Vec` (same layout as QVec) and `Mat`: one
  `typedef QVec Vec;` and one `Mat`; func_00300590 had two prototypes (`(Mat *, Vec *)` in
  tu_00300B80.c, `(void *m, QVec *v)` in tu_00302200.c): the second stays (same code). The
  small files now see types.h / macros.h / MotionManager.h / ObjAction.h too (no change).
- `nonmatching/tu_00302200/` -> `nonmatching/tu_00300360/` (func_003037D0.c, standalone, still
  98.2% in `tools/check_parked.sh`). `src/tu_00300B80.c` and `src/tu_00302200.c` deleted.
- Harness: 69 / 69 MATCH, `--data` clean; `ninja`: sha1 OK.
