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

## Part B

### Summary

func_0027DF30 (tu_0027C110, 0xC70, 793 insns) MATCH, +1 function, 3184 bytes. It is one step of the player's walk in the
board game: the pad picks the next square of the path or takes the last one back, then the camera target and the two
step counters are put at the square. `config/units.csv`: the unit's `.data` range is now 0x36C9B0-0x36CA30 (the second
direction table), all `data OK`. The function is static (only func_0027EBA0 calls it).

| step | score |
| --- | --- |
| first draft from func_0027C110 / func_0027EBA0 (t27_cellpos, t27_look, t27_pg, t27_ps) | 73.4% |
| flag and pad reads through `t27_gb`, the flag byte's address as an inline argument | 84% |
| `D_005BE12A` / `D_005C181B` as sized arrays (the reloads after the `f1D4` stores) | - |
| the three goal bits as `? 1 : 0` tests, the timer's vector a declared local | 92.4% |
| the square before the loop in a local, `D_005BE12A[0] <= D_005C181B[0]`, func_002E7080's 1 | 94.8% |
| the local compared through an int inline | 95.0% (95.6% with another base for the pad index) |
| the human test in its own `u8` inline inside the pad inlines, the square through an inline | 97.9% |
| that inline reads it from the camera block (`&D_005C1310`) into a local of its own | MATCH |

About 30 variants files, most of them grids of 1 to 200 versions: more than the ten runs the item allows.

### New idioms (in the guide)

Four entries at the end of docs/guide/idioms.md, one index line each: the `? 1 : 0` bit chain, the named value between
the inlines' and the temporaries' numbers, the index shifts before a branch, the sized array for a byte's reload.

### What changed outside the function

- `extern u8 D_005BE12A[0x16]` (was `[]`) and the new `extern u8 D_005C181B[0x10]`; the unit's other 87 functions still
  match, the five parked files keep their scores.
- The walk record types and inlines of func_0027EBA0 (T27Walk .. t27_ps) moved above func_0027DF30.

### What remains in the unit

func_0027CBB0 (Part C), func_00281420, func_00281FD0 and func_00287030 (no parked file); parked: func_00280520,
func_00280960, func_00284FB0, func_00285670, func_00288190.

### For the next review

- MATCH* on the last miss was a real error: the first pad value is `.trig` (D_0043FA4C), not `.rep`; `MATCH*` names the
  symbol.
- The item's model rule held: "no local holds a shared address" was right here for the player's block (at 94.8% a local for it
  gives the same code), while the square is a local.
