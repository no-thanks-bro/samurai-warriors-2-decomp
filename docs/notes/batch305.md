# Batch 305 (real build): study 318's fix files, then tu_002691D0

## Part A

### Summary

The seven fix files of study 318 (Parts A-E) are in, one commit per group, all MATCH at the first try: +7 functions,
19,920 bytes. tu_002EC250, MotionManager and tu_0019E2E0 have no asm function left.

| group | address | unit | size | linkage | outside the function |
| --- | --- | --- | --- | --- | --- |
| 1 | 0x2A1970 | SceneTitle | 0x1E30 | static | new `.sdata` range 0x39C190-0x39C198 |
| 2 | 0x1FF360 | tu_001FEBA0 | 0x2110 | static | `#include "vu0.h"`, moved to the head of the file |
| 3 | 0x2EC600 | tu_002EC250 | 0x3A0 | global (ModelSugo6.c) | new `.rodata` range 0x38F4F0-0x38F510 |
| 3 | 0x147B90 | tu_00147B30 | 0x1A0 | global (three units) | `.rodata` range now 0x376D50-0x376DB0 |
| 3 | 0x14DBB0 | tu_00147B30 | 0x1C0 | global (tu_001652F0.c) | the same range |
| 4 | 0x177CB0 | MotionManager | 0x590 | global (StateBattle.c) | - |
| 4 | 0x1A0380 | tu_0019E2E0 | 0x200 | static | `D_0037A34F` now declared once, in `include/types.h` |

- No compile runs were needed: `tools/check_fixes.py --apply` gave MATCH for each. The data ranges that study 318 had not
  built are right: sha1 OK with all three.
- Made static, now that their asm caller is C (still MATCH): func_00172DD0 and func_00173380 (MotionManager), and
  func_001A0380 itself (only callers in its unit; the study had kept it global).
- Comments repaired: the heads of SceneTitle, tu_002EC250 and tu_0019E2E0, the "(asm)" mark in `include/MotionManager.h`, a
  remark in the parked func_0017CFA0. The parked func_0014DDB0's header has the new `.rodata` range and study 318's lead.
- Sixteen idioms of study 318 Parts A-E at the end of `docs/guide/idioms.md`, one index line each (`tools/guide_index.py
  --check`: OK).
- Checks after the edits: `tools/harness_all.py`: 238 units, 0 bad; `tools/check_parked.sh`: 179 parked files, 0 broken
  (its two MATCH lines are the known Stage files, header 100%).

### Timing

First edit to the commit script's `RESULT:` line: group 1 121 s, group 2 99 s, group 3 182 s; `tools/verify.sh` itself 92-99 s
(groups 1 and 3).

### For the next review

- **Lead: func_0014DDB0** (tu_00147B30, 0x5E0, parked at 78.3%): the twin func_0014DBB0 is in, so its form can be copied (the
  enum second name, `!(hi < idx)`, the key order). Its two tables follow the unit's range directly: widen it to 0x376DF0.
- `tools/static_scan.py` lists four more candidates in tu_00147B30 (0x147FB0, 0x148000, 0x148080, 0x148830), not tried.
- Study 318 Part D's lead stands: parked loops with "constants not hoisted" and a 16-byte struct assignment in the body, try
  `vu0CopyVector` first.
