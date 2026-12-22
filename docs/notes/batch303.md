# Batch 303 (real build): three tool fixes, fresh functions of tu_002691D0, the fix files of studies 312 / 314

## Part E

### Summary

Study 314's seven fix files (Parts A-E) go in as one group, all MATCH: +7 functions, 8992 bytes. The units im_manager,
tu_002ED2E0 and tu_0031EF00 have no asm function left.

| address | unit | size | linkage | outside the function |
| --- | --- | --- | --- | --- |
| 0x188660 | sc_ctrl | 0x3C0 | static | - |
| 0x188A20 | sc_ctrl | 0x440 | static | - |
| 0x1E73A0 | tu_001E2F60 | 0x6E0 | global (asm caller func_001E5D60) | a second prototype of func_00147FA0 dropped |
| 0x223EB0 | im_manager | 0x2F0 | static | - |
| 0x2EE2A0 | tu_002ED2E0 | 0x790 | static | - |
| 0x31F300 | tu_0031EF00 | 0x2B0 | global (see below) | - |
| 0x33DA40 | tu_0033BE60 | 0x710 | global (func_0032D360, tu_00329680) | two prototypes that `sugoroku.h` has dropped |

No compile runs were needed: `tools/check_fixes.py --apply` on the seven files gave 7 MATCH and six clean units.

- Stale comments repaired: the heads of `src/im_manager.c`, `src/tu_002ED2E0.c`, `src/tu_0031EF00.c`, the "still asm" list in
  `src/sc_ctrl.c`, the "(parked)" mark in `src/tu_00329680.c`, a remark in the parked func_00183F40.
- The new leads of study 314 Part E stand in the headers of `nonmatching/Stage/func_001941E0.c` and
  `nonmatching/tu_00197AB0/func_00199120.c` (scores unchanged, 91.0% / 98.5%).
- Nine idioms of study 314 at the end of `docs/guide/idioms.md`, one index line each (`tools/guide_index.py --check`: OK).
- Checks after the edits: `tools/harness_all.py`: 238 units, 0 bad; `tools/check_parked.sh`: 187 parked files, 0 broken.
- MotionManager's fix file is untouched (Part F).

### For the next review

- func_0031F300 also matches as `static`, but the head of `src/tu_0031EF00.c` records a decision to keep all its
  functions global "for now". `tools/static_scan.py` names six candidates there (0x31EF00, 0x31F0A0, 0x31F290, 0x31F300,
  0x31F5B0, 0x31F640); with the unit complete the decision can be taken again.
- `tools/static_scan.py` also still lists func_00182BE0, func_00188EC0, func_0018B130 (sc_ctrl) and func_0033BEB0,
  func_0033BFB0 (tu_0033BE60), left global by earlier batches; not tried here.
- `tools/refs.py` in a loop is slow: one scan and a loop over six symbols ran past two minutes. `tools/static_scan.py` gives the
  same answer for a whole unit.

## Part F

### Summary

The two MotionManager fix files of studies 312 / 314 go in as one group, both MATCH: +2 functions, 8320 bytes. The unit's
only asm function left is the parked func_00177CB0 (69.6%).

| address | unit | size | linkage | outside the function |
| --- | --- | --- | --- | --- |
| 0x172DD0 | MotionManager | 0x5B0 | global (asm caller func_00177CB0) | - |
| 0x174ED0 | MotionManager | 0x1AD0 | static | the draw-list type and eight externs moved up (below) |

No compile runs were needed. The edit made first: the draw-list entry `Mm10` has the sort key as a float in its first word
and stands above func_00174150 (`MmDraw` is a second name of it), with the externs D_004BCA00, D_004BC110, D_004BB820,
D_0039C4AC, D_0039C4B0, D_0039C4B4, D_0039C4C4 and D_0039BF84. Then
`tools/check_fixes.py --apply` on both files: 2 MATCH, unit 49/49.

- func_00174150 is static too: func_00174ED0, now C, is its only caller.
- Ten idioms at the end of `docs/guide/idioms.md` (three of study 314 Part F, seven of study 312 Part F), one index line
  each; the old line on the parked func_00172DD0 now points to the form that matched it.
- func_00177CB0's parked file: score unchanged after the edits; the lead of study 314 added to its header, not tried.

### For the next review

- `struct Chara` (`include/types.h`) has 0x150, 0x1BB, 0x1BD, 0x1BE, 0x1C0 and 0x1C8 as padding; MotionManager.c reads them
  through the views `MmDist` and `MmOrd`. func_00174ED0's match depends on some of these views (0x118, 0x150), so
  naming the members needs a check there. Not tried.
- `D_0051F8A0` has three local types (MdlRes, T164Res, MmRes), as study 312 noted.
