# Batch 85 (real build): the colouring study's fixes, SceneCharaSel's phase switch, VU0

Queue item 85. Committed in parts; this file is completed by the last part.

**Summary (part 1).** The four fix files of batch 84 applied (re-checked against the current
units first, each `fix MATCH`): StatePostBattle func_0022BE00 (0xA0), ObjAction func_002BB4A0
(0x170), MotionManager func_00178240 (0x200), ScenePreBattle func_002D6CB0 (0x270) - +4
functions, 1,664 bytes. Fix files and the parked attempts they replace deleted, the units' status
comments updated. Guide §6: new block "Register colour of two live values (batch 84)" (after
"Scheduling order of independent chains", which got a cross-reference), a qualifier on
"Declaration order of locals" in "Register assignment and order". `tools/win.py` (copied from
`scratch_colour/win.py`, usage line). `nonmatching/tu_00151020/func_00152B30.c`: batch 84's
two-line change (94.8% -> 96.7%, measured with `tools/check_parked.sh`).

## Part 1: fix files

| function | size | check before applying | applied with |
| --- | --- | --- | --- |
| StatePostBattle 0x22BE00 | 0xA0 | `fix MATCH 0 bad comp 40` | `apply_variant.py` (header comment stripped first) |
| ObjAction 0x2BB4A0 | 0x170 | `fix MATCH 0 bad comp 91` | same; the pragma push / pop came with the version |
| MotionManager 0x178240 | 0x200 | `fix MATCH 0 bad comp 125` | same; `mm_land` above the tag |
| ScenePreBattle 0x2D6CB0 | 0x270 | `fix MATCH 0 bad comp 156` | same |

`tools/harness_all.py` on the four units: `units 4, bad 0`.

## Part 2: SceneCharaSel func_002ADEE0 (0x1440, the phase switch) - MATCH

| function | size | runs | what made it match |
| --- | --- | --- | --- |
| SceneCharaSel 0x2ADEE0 | 0x1440 (1296 insns) | 3 (1 + 32 versions + a repeat of the same file to sort the output) | batch 83's `case_stores.py` draft, `cs_put`, the arms of the `old == 0xF` test inverted, the mode word read twice in case 19 (incomplete array, then the `D_004DEAB0.f4310` member), timer before the O command (case 6) / before dir (case 19), command 19 before the title object's command in case 20's tail |

- First compile (the draft as written, `u8 old`): 88.3% (195 bad, 3 instructions short). `int old`:
  72.6% (and an "inconsistent" symbol) - `u8 old` it is (its uses get `andi 0xFF`, as in the
  original). `*(volatile u8 *)&W.phase` and plain `W.phase` for the switch read gave the same code.
- Template parts (scratch_b85/t_adee0.c, git-ignored; the matched version is in src): C6 (timer /
  O order), C19H (dir / timer order), D19A / D19B (`D_004E2DC0[0]` or `D_004DEAB0.f4310` per test),
  C20T (O / 19 order) - 32 versions, 3 MATCH (all with timer first in 6 and 19, 19 before O in 20,
  and the member form at least for case 19's SECOND test). Chosen: first test array, second test
  member.
- Data: the jump table jtbl_0038DB20 from C; `config/units.csv` SceneCharaSel rodata
  0x38DB80-0x38DB90 -> 0x38DB20-0x38DB90 (`tools/rodata_range.py SceneCharaSel`: both items `ok`);
  `--data` OK for both, `ninja` OK at the first build.
- New in the unit: `#include "SeManager.h"` (func_00244890), prototypes `func_001A49F0(void)`
  (tu_001A1EB0, asm; no other declaration in include/, src/, staging/) and `func_002AD970(int k)`
  (this unit, asm / parked), the inline `cs_put`, the macros `CS_L(k)` / `CS_OL` above the function.
- case_stores.py: the title object's interpolator (a2 = &D_005C1830, stores at 0x18..0x22(a2) in
  cases 6 and 20) was not in the draft (a2 is reused as a constant in other blocks), and case 19's
  join block showed `len` 0x9A (really 0xF). Both written into guide §6 "SceneCharaSel phase
  switch (batch 85)".
