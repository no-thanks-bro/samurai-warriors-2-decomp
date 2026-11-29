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
