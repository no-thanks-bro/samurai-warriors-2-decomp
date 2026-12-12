# Batch 177 (real build): static callees, register-only parks, untried large functions

## Summary

- Step 1 (static callees): 630 global C functions in 51 C units that no other unit references
  (no asm caller, no table word, no C use outside the unit) are `static` now. Every unit still
  matches completely (`tools/harness_all.py`: 97 units, 0 bad; `tools/verify.sh` PASS, sha1 OK).
  One parked function matched through it: **tu_0024EDC0 func_00250690** (46.8% -> MATCH, now in
  the build); tu_00147B30 func_0014F880 moved 64.2% -> 81.2% (its known F720 lead). Sixteen
  functions stay global because a caller or a parked function got worse with them static, four
  more because a shared header declares them.
- Step 2 (register-only parks): **tu_0025CDA0 func_0025E070** (0x510) matches (81.2% -> MATCH, 2
  runs); the unit gets its `.rodata` range 0x38BBE0-0x38BC00 (E070's jump table; F040's two tables
  after it stay asm data). tu_00204B00 func_00205150 stays parked at 96.2% (3 runs, 168 forms);
  tu_002ED2E0 func_002EE2A0 stays parked at 91.7% (pragma sweep).
- Step 3 (untried large functions as templates): **tu_001E2F60 func_001E4C10** (0x550) matches
  (7 runs); 0x1E8BE0 parked 48.9%, tu_00147B30 0x14DDB0 parked 78.3%, 0x1E9A80 parked 85.2%.
  0x161920, 0x148F30, 0x1E9420 and step 4 (0x25F040, 0x2F9D10, 0x2ED2E0) were not reached.
- Progress: 46.812% (before) -> 46.871% (steps 1-2, df0b6d3, 3112 functions) -> 46.932% after
  step 3 (3113 functions; see the commit line).
- A power loss interrupted step 3 (during 0x14DDB0); `tools/verify.sh` afterwards: PASS, nothing
  half-written.
- New tools: `tools/static_scan.py` (the candidate scan) and `tools/make_static.py` (applies it).

## Step 1: static callees

### Method

`tools/static_scan.py` lists, for every C unit with parked files (57 units), the global C
functions no other unit references: asm `jal` / `j` / `%hi` / `%lo` / `.word` in any other unit's
asm (asm/matchings holds the original asm of C functions, so C callers in other units count),
a `.word` in any data file (an address in a table - never a candidate, even in the unit's own
data), or a call / use in another `src/*.c` or `staging/*.c` (the harness lane's staging files
count). Prototypes and comments do not count. 650 candidates. `tools/make_static.py` puts
`static` on each definition and on the same-file prototypes (one or two lines); a real use above
the definition without a same-file prototype gets a static prototype above its first user (two
cases: ScenePreBattle func_002D7E80 and tu_002ED2E0 func_002F07D0 had two-line prototypes - the
tool handles those now). Then per unit `mwcc_try.py --data` and `tools/check_parked.py
nonmatching/<unit>`, compared with a baseline of all 161 parked files.

Definitions were not moved: a function's position is its address order, so "defined above" is
fixed by the original; a static callee defined below its callers changes nothing for them.

### Result per unit (functions made static)

DistantView 1, Field 12, MiniMap 4, MovieTelop 5, ObjAction 7, PartsSugo6 26, RelayCamera 3,
SceneCharaSel 6, SceneLoading 3, ScenePreBattle 7, SceneStageSel 10, SceneTitle 8, SeManager 13,
SecretsScene 1, Stage 19, StateBattle 16, StateConfig 18, StatePostBattle 8, StatePreBattle 9,
StateShop 15, StateTreasures 6, StgAmbient 2, StgTexture 15, cmnparts 1, effect 68, im_manager 23,
saveload 19, sc_ctrl 63, tu_00147B30 10, tu_00151020 36, tu_001A1EB0 5, tu_001DB650 5,
tu_001DEA00 17, tu_001E2F60 23, tu_001F2180 17, tu_001F6F20 4, tu_00204B00 12, tu_0020ABD0 23,
tu_00236970 3, tu_0023C8C0 12, tu_00245B90 15, tu_0024EDC0 7, tu_00250FD0 8, tu_0025CDA0 4,
tu_0027C110 21, tu_002BBF00 5, tu_002ED2E0 9, tu_002F9D10 1, tu_00300360 2, tu_00332E20 2,
tu_00342260 1 - 630 in all (the exact list: `git show` of this commit, every `+static` line).
Bullet, tu_00197AB0, tu_001D5740, tu_0021DBE0, tu_00257480, tu_002EC250 had no candidates.

### Kept global (static made something worse)

| unit | function(s) kept global | why |
|---|---|---|
| StateBattle | func_001D8950, func_001DAA90 | func_001DAD20 (C, MATCH) went to 74.1% |
| cmnparts | func_001B2600, func_001B2820 | func_001B2840 (C) went to 81.8% |
| cmnparts, Field | func_001B1300 / 1360 / 1410, func_0018D520 | declared in cmnparts.h / types.h (a static definition after an extern declaration) - left global, not tested alone |
| tu_00147B30 | func_00147FB0, func_00148000, func_00148080 | func_0014E390 (C) went to 69.5% |
| tu_00147B30 | func_00148830, func_001488B0 | func_0014F4B0 / 0x14FD40 / 0x14FE20 (C) went to 21-35%; the parked 0x14F880 to 19.2% |
| tu_001A1EB0 | func_001A1EB0, func_001A2790, func_001A27E0, func_001A4990, func_001A4A30 | parked 0x1A4F70 97.8 -> 19.8%, 0x1A50E0 86.2 -> 28.4%, 0x1A4AD0 62.6 -> 57.9% |
| tu_001DB650 | func_001DBBF0 | func_001DD930 (C) went to 9.4% |
| tu_00236970 | func_00238340 | parked 0x2384D0 97.1 -> 66.3% |

A matched caller that gets worse when its callee turns static is evidence that the callee was
global in the original (or that the caller needs it global) - a useful linkage hint for those
units' parked functions too.

### Parked scores that moved

- tu_0024EDC0 **func_00250690 46.8% -> MATCH** (callee func_0024FAC0 static; the original keeps
  `$v0` free outside the update call - batch 146/147's "one register shift"). Into the build, the
  parked file deleted.
- tu_00147B30 func_0014F880 64.2% -> 81.2% (func_0014F720 static, as its header said; header
  score line updated).
- No other parked file moved (160 files, all compile).

## Step 2: register-only parks

| function | size | result | runs | what it took |
|---|---|---|---|---|
| tu_0025CDA0 func_0025E070 | 0x510 | **MATCH** (was 81.2%) | 2 | Run 1 (24 orders of {a, b, d, side, sp} / c / fl / k as `//%%perm`): all 81.2% - declaration order does not reach it. Run 2: where c is defined. `side = s->p28->f14E; if (side == 0) fl = 0x40; else fl = 0x80; c = s->p28;` (c assigned after the fl test) and `c = s->p28; side = c->f14E; ...fl...; c = s->p28;` (assigned twice) both MATCH; `side = (c = s->p28)->f14E` and an fl-default form stay 81%. Kept the first. |
| tu_00204B00 func_00205150 | 0x7E0 | PARKED 96.2% (unchanged) | 3 | the two-definition local for d (`d = cam.z - cam.w; lim = cam.x * d;`, also through col), `zero` / `half` locals assigned once, twice or three times (several declaration places), 12 declaration orders of lim / d / col / zero: nothing better. The original numbers 0.0 at its first (loop-test) use, ours after d. Header updated. |
| tu_002ED2E0 func_002EE2A0 | 0x790 | PARKED 91.7% (unchanged) | 1 | the pragma sweep (57 settings): all 91.7%. The function has no locals, so a declaration permutation does not apply; the five store orders and the x / y locals were tried in batch 173. |

func_0025E070 needs the unit's `.rodata` range for its jump table: `config/units.csv`
`tu_0025CDA0,c,0x25CDA0-0x260250,0x38BBE0-0x38BC00,,` (`tools/rodata_range.py tu_0025CDA0`:
jtbl_0038BBE0 `ok`, used only by E070; MWCC's table is 0x18 bytes, 16-aligned, the next table
0x38BC00 belongs to the asm func_0025F040). sha1 OK at the first build.

## New idioms (also in guide §6, "Batch 177")

- *Static same-unit callees, in bulk*: 630 functions with no user outside their unit turned
  static without one matched function in 51 units changing - except the 16 listed above, which
  made a matched caller or a parked function worse. Making a callee static is safe to try per
  unit with the two tools; a caller that gets worse is a hint that the callee is global in the
  original.
- *A pointer local assigned after a test that reads through the same field* (func_0025E070):
  `side = s->p28->f14E; ...; c = s->p28;` - c's web starts after the fl test, and the four
  s-registers come out as in the original (c = s3, the parameter s0). Declaration order, a
  volatile load, `register` and inlines had not moved it (batch 175).
- *Two values stored through pointer parameters* (func_001E4C10): `e2_evset(e, k, &a, &b)` with
  `e->fF4[k] = *pa; e->f134[k] = *pb;` gives the original's index-first address and the late
  second load; an address accessor gives base-first, a direct store loses the u16 re-mask.
- *`mula` order*: MWCC computes the second product of `x * y + z * w` first (`mula z, w`).
- *A clamp in one saved register*: an int local for the id and `fr = fr < lim ? fr : lim`
  (func_001E9A80, +11 points over `if (fr >= lim) fr = lim` with a u16 id).
- *A stack argument inside another local*: sp+0xB0 within the 0x40 probe at sp+0x80 is the
  probe's field (E2Gnd.f30), not a third local.

## What remains

- Step 3 not reached: 0x161920, 0x148F30, 0x1E9420; step 4: 0x25F040, 0x2F9D10, 0x2ED2E0.
- tu_00147B30 func_0014DDB0 and func_0014DBB0 share residuals (the `sltu t7` upper bound, the
  w / cnt / type registers) and must enter the build together (jump tables in a row).
- tu_0025CDA0: parked 0x25D030 (95.5%), 0x25D480 (88.3%), 0x25FFA0 (71.8%), 0x25ED70 (58.0%);
  0x25F040 (0xE70) untried - its two jump tables 0x38BC00-0x38BC40 can join the range when it is C.

## For the next review

- func_001E9A80's range test (`addiu -61; sltiu at, 3` with -61 held in s1 in the first loop)
  was not reached by any spelling - maybe a macro or an inline returning the test; worth one
  pass of forms on its own.
- The sixteen "kept global" functions are linkage evidence: in tu_001A1EB0 the four helpers
  func_001A2790 / 27E0 / 4990 / 4A30 turn the parked 0x1A4F70 / 0x1A50E0 to ~20% when static, so
  those parked attempts depend on global callees - consistent with the original.
- The `func_0025E070` form (a pointer local defined after a test that already read through the
  same field) is a candidate for other parked functions whose only miss is a permutation of
  s-registers with a `p = s->field` at the top.
