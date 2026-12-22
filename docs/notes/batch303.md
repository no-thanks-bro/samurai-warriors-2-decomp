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
