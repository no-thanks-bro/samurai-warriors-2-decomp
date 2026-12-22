# Batch 311: real build - the fix files of studies 320 / 322, and two list parts

## Part E

### Summary

The seven fix files of study 322 (Parts C / E / F / G) are in: **+7 functions, 2,816 bytes, all MATCH**. Bullet, StateConfig,
tu_0017CEA0 and tu_0023C8C0 have no asm function left. cmnparts has one (func_001AF1F0, parked at 81.2%), StatePostBattle two
(func_0022BEA0, func_0022DAF0, both parked).

| address | unit | size | was | linkage | unit edit |
| --- | --- | --- | --- | --- | --- |
| 0x17CFA0 | tu_0017CEA0 | 0x120 | 66.7% | global (MotionManager.c) | `#include "vu0.h"` |
| 0x1B0150 | cmnparts | 0x100 | 96.8% | global (cmnparts.h) | the two scales of the static func_001AF990 between alpha and f |
| 0x1B4B70 | Bullet | 0x60 | 85.7% | global (tu_00151020.c) | BulletOwner.f1A |
| 0x1EA8C0 | StateConfig | 0x1F0 | 82.1% | static | none |
| 0x1EAAB0 | StateConfig | 0xC0 | 57.8% | static | none |
| 0x22BD20 | StatePostBattle | 0xE0 | 70.4% | static | none |
| 0x23FD00 | tu_0023C8C0 | 0x4F0 | 99.0% | global (StatePreBattle.c) | D_0059AA60 a struct, T23Pick |

What made each match: `docs/notes/batch322.md`. The three `sed` edits of the fix files' headers were run as they stand, then one
`tools/check_fixes.py --apply` with all seven: 7 of 7 MATCH, the six units clean.

### By hand, after the apply

- `func_0015E9D0(int *out, int id)`: the prototype is in `include/types.h` now, next to func_002EACD0; the local ones of Bullet.c and
  tu_0024D360.c are gone.
- StateConfig: the fix file's local prototype of func_001036C0 is gone (`include/tu_00103060.h` has it, through types.h). The argument
  is `off` there (0 = vibration on), so the local `on` of func_001EA8C0 is named `off` and its enum CfgBool / CFG_NO / CFG_YES.
- Three functions static (`tools/make_static.py`): the two of StateConfig and func_0022BD20. `tools/static_scan.py` also lists
  func_001B0150 (the shared header declares it, like its siblings; not tried static) and func_001B2820 (known: static, it is
  inlined, batch 241).
- Head comments of the units brought up to date; stale `asm` marks out of `include/tu_0023C8C0.h` and tu_00151020.c.
- The guide: nine idioms at the end of `docs/guide/idioms.md` with their index lines; the class "a duplicated division the original
  does not CSE" rewritten with its second solved case (`docs/decomp_guide.md` and `procedure.md` section 8, the two old entries on
  0x22BD20, the one on func_001AF990).
- `docs/parked_triage.md` rebuilt: 161 files (172 before; the last rebuild was older than batch 309's later parts).

### Checks

`tools/harness_all.py`: 238 units, 0 bad, after all edits. `tools/check_parked.sh`: no BROKEN file.

### For the next review

- The rebuilt triage marks four parked files `WAITS` for fix files of the running study: func_002C44C0 and func_002C4840 (tu_002C2160),
  func_00166C40 (tu_001652F0), func_001F6A10 (tu_001F5F00). They were not touched here and need an apply part.
- func_0029A6F0 (PartsSugo6, 39.7%), the twin of func_001EA8C0, can now copy its form from `src/StateConfig.c`.

## Part G

### Summary

The four fix files of study 322 Part H are in: **+4 functions, 3,984 bytes, all MATCH**. tu_001F5F00 has no asm function left, tu_001652F0
one (func_00166FC0, parked at 72.4%), tu_002C2160 two (func_002C4DA0 85.1%, func_002C7B50 97.3%, both parked).

| address | unit | size | was | linkage |
| --- | --- | --- | --- | --- |
| 0x166C40 | tu_001652F0 | 0x380 | 77.8% | global (MotionManager.c, tu_00167600.c) |
| 0x1F6A10 | tu_001F5F00 | 0x510 | 77.2% | global (sc_ctrl.c, tu_001DB650.c) |
| 0x2C44C0 | tu_002C2160 | 0x380 | 97.3% | static |
| 0x2C4840 | tu_002C2160 | 0x380 | 97.3% | static |

What made each match: `docs/notes/batch322.md`, Part H. One `tools/check_fixes.py --apply` with all four: 4 of 4 MATCH, the three units clean,
no edit outside the functions needed.

### By hand, after the apply

- func_002C44C0 and func_002C4840 static (`tools/make_static.py`). `tools/static_scan.py` still lists func_002C3AD0: it must stay global (batch 215).
- `void func_00166C40(Chara *o)` is in `include/tu_001652F0.h`; the local prototypes of MotionManager.c and tu_00167600.c are gone, both include the header.
- tu_001F5F00: the two types of func_001F6A10 moved to the unit's type section; the head comment no longer calls it parked.
- Old "parked" mentions of the four corrected: D_0038E800's comment in tu_002C2160, the idiom on `const` tables, the header of the parked func_00166FC0
  (it now points to func_00166C40's matched form).
- The guide: the five idioms of Part H with their index lines (822 references OK). `docs/parked_triage.md` rebuilt: 157 files (161 before).

### Checks

`tools/harness_all.py`: 238 units, 0 bad, after the code edits. `tools/check_parked.sh`: 153 files, 0 BROKEN.

### For the next review

- func_00166C40's forms are in `src/tu_001652F0.c` now (study 322 Part K names the deleted fix file's forms for func_00166FC0).
- func_002C7B50 and func_001A4250 name the padding pragma: their clamps have not been tried in the select form (study 322 Part H's lead).
