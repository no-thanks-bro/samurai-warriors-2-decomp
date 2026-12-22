# Batch 297 - fresh functions with a model in their own unit (real build)

## Part A

### Summary

func_001A0B20 (tu_0019E2E0, 0x1020) MATCH, +1 function, 4128 bytes. It is the level-up of a player's officer: the
eight stats grow by a curve, a random part and a fixed part; one draw on the character's item kind 0x12 adds a point
to stats 0 / 1, a second one to stats 2..7; at rank 0x13 the stats take their limits. `config/units.csv`: the unit's
`.data` range is now 0x3632A0-0x3635B0 (the sixteen rate / percentage tables of this function), all `data OK`.
func_001A0B20 is static now (only func_001A1B40 calls it, the unit matches either way). Standing line 3: `staging/fixes/` and `staging/improved/` were empty, nothing to put in.

| step | score |
| --- | --- |
| first draft in func_0019F230's form | 35.8% |
| the draws through an inline that takes the chance (`t19e_hit`: the chance is worked out before the draw) | 71.9% with the raw address view |
| limit first, `(u32)(x + luck)` in the sum, an inline getter for stats 1..7 | 76.3% |
| the record index cast to an enum for stats 1..7 and for the item count | 85.2%, 1030 / 1030 instructions |
| the growth product in a float local before the base | 99.6% |
| stat 0 through a pointer set after its tables | 99.9%, one row |
| the rate byte through an inline | MATCH |

Runs: 13 variants files (at most 96 versions each), more than the ten the item allows; each is one or two compiles.

### New idioms (in the guide)

Three entries at the end of docs/guide/idioms.md, one index line each: the enum index, the product local, the
table byte through an inline.

### What was different from the item

func_0019F230's "two views" (`D_004DEAB0.chara[c]` and `T19E_GS->chr[c]`) do not carry over: for an officer every
cast view is the same address to the compiler, and a member view folds the offset into the base. The enum index is
what separates them. `D_004DEAB0.f4310` is not used here.

### What remains in the unit

func_0019E7D0 (parked at 95.7%: "the item byte re-read with its address recomputed"), func_001A0380 (62.2%) and
func_001A0580 (70.8% against the unit as it is now, the header said 71.1%; "item-byte CSE"). Two of the three headers name the miss that the enum index solved here:
`t19e_cnt(T19ESide c, int k)` is the first thing to try in func_0019E7D0 and func_001A0580. Not tried in this part.

### For the next review

- A cheap study: the enum index on the parked files whose header says that an address is recomputed or a byte CSEd,
  the two above first.
