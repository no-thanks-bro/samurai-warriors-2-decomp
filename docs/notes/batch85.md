# Batch 85 (real build): the colouring study's fixes, SceneCharaSel's phase switch, VU0

Queue item 85, committed in three parts (86a26cf, e09bd78, and the last one).

**Summary.** +7 functions, 11,296 bytes, 0 parked; all three parts of the item done.
- Part 1: batch 84's four colour fixes applied (StatePostBattle 0x22BE00, ObjAction 0x2BB4A0,
  MotionManager 0x178240, ScenePreBattle 0x2D6CB0; 1,664 bytes), guide §6 colour block,
  `tools/win.py`, parked 0x152B30 96.7%.
- Part 2: SceneCharaSel func_002ADEE0 (0x1440, the 21-case phase switch) MATCH in 4 compile runs; its jump
  table from C (rodata range 0x38DB20-0x38DB90).
- Part 3: the two VU0 functions MATCH: SceneCharaSel func_002A9CB0 (0x7C0, 5 runs) and SceneStageSel
  func_002B1360 (0x9A0, 2 runs). Header moves to types.h: `func_00107040`, `D_004E3078`,
  `func_001055B0`. SceneStageSel's func_002B0550 parameters reordered (floats before the ints).
- Per unit: StatePostBattle 16 / 19, ObjAction 45 / 46, MotionManager +1, ScenePreBattle 40 / 51,
  SceneCharaSel 20 / 25, SceneStageSel 35 / 38.

**Part 1 in detail.** The four fix files of batch 84 applied (re-checked against the current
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
| SceneCharaSel 0x2ADEE0 | 0x1440 (1296 insns) | 4 (4 versions; a `--short` look at the best; 32 versions, run twice because the first output was lost to a wrong `sort` key) | batch 83's `case_stores.py` draft, `cs_put`, the arms of the `old == 0xF` test inverted, the mode word read twice in case 19 (incomplete array, then the `D_004DEAB0.f4310` member), timer before the O command (case 6) / before dir (case 19), command 19 before the title object's command in case 20's tail |

- First compile (the draft as written, `u8 old`): 88.3% (195 bad, 3 instructions short). `int old`:
  72.6% (and an "inconsistent" symbol) - `u8 old` it is (its uses get `andi 0xFF`, as in the
  original). `*(volatile u8 *)&W.phase` and plain `W.phase` for the switch read gave the same code.
- Template parts (scratch_b85/t_adee0.c, git-ignored; the matched version is in src): C6 (timer /
  O order), C19H (dir / timer order), D19A / D19B (`D_004E2DC0[0]` or `D_004DEAB0.f4310` per test),
  C20T (O / 19 order) - 32 versions, 3 MATCH (all with timer first in 6 and 19, 19 before O in 20,
  and the member form for at least one of case 19's two tests: da_dm, dm_da, dm_dm; da_da 48 bad).
  Chosen: first test array, second test member (the reload is at the second test).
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

## Part 3: the VU0 functions

| function | size | runs | what made it match |
| --- | --- | --- | --- |
| SceneCharaSel 0x2A9CB0 | 0x7C0 (496 insns) | 5 (12 versions, a `--short` look, 10, a `--short` look at 2, 12) | m2c draft as a template; `int id` (u8: `andi` at the first call); the current character's index through a block-local `CsWork *const v = &W;` (the original rebuilds &W: lui / addiu, `addu cur, base`); the stack order `u8 a; s16 r[4]; s16 uv[4]; int id;` (the other order: 38 bad); the mode-row uv test as an if chain (a switch: +19 bad) |
| SceneStageSel 0x2B1360 | 0x9A0 (616 insns) | 2 (2 versions with `--short`, then 2) | m2c draft; one `f32 t` for the phase scale and the random phase (f20 both); `w->n > i` (`slt at`); func_002B0550 with the floats before its two trailing ints (the definition matches either way; its other callers 0x2B1D00 / 0x2B2F90 are asm); the pack pointer / entry table as a local struct `SsPk` (two dead stack stores) |

- 0x2A9CB0: first run 99.0% (7 bad); the 0x2AB6A0-style cast view, `w->`, `W.` and an inline all gave
  6-8 bad on the second index; every block-local pointer form (const, plain, with a separate cur
  local, two byte-pointer forms) matched. The VU0 block (`vu0Micro00` of `3.1415927f * ((f32)((u32)
  func_00102090() % 60) / 60.0f)`, then `a = 96.0f * s + 32.0f`) was exact at the first compile.
  The two arrow sprites are one macro `CS_SPRITE(tex, u0, u1)` (q[4], q[5], q[7], q[6], q[8], the
  ScenePreBattle order) with the coordinates through `CS_SPX` / `CS_SPY` (= PB_X / PB_Y).
- 0x2B1360: first run 97.9% (15 bad: f20 vs f1 for the scale, the loop's `slt` register, the
  func_002B0550 delay slot). The variant was checked against a scratch copy of the unit with the
  reordered func_002B0550 (`scratch_b85/SceneStageSel.c`), then the same change made in src.
- Data: none new (both use externs only: D_003892F0 / F4 / F8 .rodata string pointers of another
  unit for 0x2A9CB0, declared like the unit's other `char *const` labels).
- Header moves (each from the one other unit's local copy, which is dropped): types.h `u64
  func_00107040(u64 h, int id)` and `extern u64 D_004E3078[]` (ScenePreBattle.c), `void
  func_001055B0(u64 *p, int a)` (SceneLoading.c). `tools/harness_all.py`: 64 units clean;
  `tools/check_parked.sh`: 81 OK, 0 broken. `#include "vu0.h"` added to SceneStageSel.c,
  `#include "SeManager.h"` to SceneCharaSel.c (part 2).

## New idioms (all in guide §6)

- "SceneCharaSel phase switch (batch 85)": arms of a test whose then-block falls through; one global
  in two forms in one case (array hoisted, struct member reloaded after pointer stores); scalar
  stores before commands; the command order is not the issue order (generate the 2-3 commands around
  a miss); case_stores.py's two blind spots.
- "SceneCharaSel / SceneStageSel VU0 draws (batch 85)": block-local const pointer for a fresh base;
  one float local for two uses (f20); dead stack stores = a local struct; `n > i` for `slt at`;
  floats before ints again; stack order = reverse declaration order across classes.
- Guide §6 "Register colour of two live values (batch 84)" (part 1, from batch 84's notes) and the
  qualifier on "Declaration order of locals".

## What remains

- SceneCharaSel: 20 of 25. Parked: 0x2AF680 (95.0%), 0x2AD970 (99.4%), 0x2AABA0 (97.7%). Not
  attempted: 0x2A9410 (0x8A0, FPU), 0x2AC6E0 (0xE40, VU0; queue item 87).
- SceneStageSel: 35 of 38. Parked 0x2B5960 (63.8%). Not attempted: the VU0 0x2B1D00 (0x1290) and
  0x2B2F90 (0x14D0) - both call func_002B0550 (now floats-first: write their calls in that order)
  and func_002A76E0; 0x2B1360's macros SS_SY / SS_X / SS_Y and SsPk are there for them.
- Suggested next: SceneStageSel 0x2B1D00 / 0x2B2F90 (same family as 0x2B1360), SceneCharaSel
  0x2A9410 (0x8A0, the last plain one of the unit).

## For the next review

- Budget used: 3 large functions (one at its full value) + 4 fix applications, ~9 compile runs on
  the large functions in total. The queue item's three parts all done; I did not take more work
  (the next VU0 functions belong to item 87 / the backlog).
- The case_stores.py blind spot (a base register reused as a constant elsewhere is not followed)
  cost nothing here because the stores were found by a grep, but a tool fix would be cheap: track
  `--reg` bases per block from the function entry until the register is redefined in that block.
- The "member form for a reload after pointer stores" rule (§6 "Re-reads") decided 0x2ADEE0's last
  miss: worth keeping in mind for every phase switch that tests the game mode twice.
