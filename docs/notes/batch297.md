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

## Part C

### Summary

func_0027CBB0 (tu_0027C110, 0x1380, 1247 insns) MATCH, +1 function, 4992 bytes. It is the throw of the two dice: they
circle over the square until the player's button (a computer player: a timer of 40 to 69 frames), fly off, and the
numbers are read when both lie still. No data range changed (the function has none); it stays global (tu_00329680 and
tu_0033BE60 call it).

| step | score |
| --- | --- |
| first draft: func_0027DF30's forms (t27_cellpos, t27_look, the die's position / velocity stores) and vu0.h's Micro00 / Micro10 | 94.8% |
| the pad bits as one-line `? 1 : 0` inlines, all index types | 95.9% |
| the distance test as an int local set in if / else | 96.0% |
| PartsSugo6's two-level pad test (psp_ok's form), the camera block through a pointer and three address locals | 96.9% |
| the human-player test in the function instead of a fourth inline level | MATCH |

Runs: 5 (the draft and four variants files of 130 versions at most).

### New idioms (in the guide)

Two entries at the end of docs/guide/idioms.md, one index line each: a `jal` to our own inline = four levels deep; a
float compare built as 0 / 1.

### What changed outside the function

`T27ObjA` has f190 and f1C0 as members, `T27Ps` has eye and at (0x1D0 / 0x240); the declarations of D_005C181A / 181B stand
above the function; the stale `asm` marks at its prototypes in tu_00329680.c and tu_0033BE60.c are gone. The unit's other
88 functions match, its five parked files keep their scores.

### What remains in the unit

func_00281420 (item 299 Part C), func_00281FD0 and func_00287030 (item 299 Part B), no parked file; parked: func_00280520,
func_00280960, func_00284FB0, func_00285670, func_00288190.

### For the next review

- The new inlines t27_on / t27_ok / t27_oktrig / t27_human fit the rest of the unit: the asm of func_00281420,
  func_00281FD0, func_00284FB0 and func_00285670 reads the same pad byte (0x65) from a pointer. Not tried there; for
  the two parked ones one run each is cheap.

## Part D

### Summary

func_00262770 (tu_00260250, 0x1E70, 1945 insns) MATCH, +1 function, 7792 bytes. It sets up every sprite of player k's part
of the HUD at a fixed place low on the screen (func_00265BD0 does the same at another place): a frame, a gauge of three
textured strips that make a quarter disc, 23 more sprites, two blend-mode packets, the item row (func_00260250). No data range
or header changed; it stays global (func_00204350 of tu_001FEBA0 calls it).

| step | score |
| --- | --- |
| first draft: func_00265BD0's start, order and T260_SPR, the strips through `t260_xyz` and vu0Micro20 | 96.3% |
| the last rows' y constant in an `s16` local instead of an int (18 forms tried) | 99.7% |
| pi / 2 as 1.5707964f, the first row's y 326 instead of 325 | MATCH |

Runs: 3 (the draft, one variants file of 18 versions, the final check).

### New idioms (in the guide)

Two entries at the end of docs/guide/idioms.md, one index line each: a constant half folded in `x * 640 / 480`; points on
an arc with one macro per vertex.

### What changed outside the function

`T260_ALPHA` and `T260_SPR` moved above func_00262770 (its first user); the stale `asm` mark at its prototype in
tu_001FEBA0.c is gone. The unit's other 13 C functions match, func_00267350 (parked) keeps its 87.6%.

### What remains in the unit

func_00264A70 (item 299 Part D), no parked file; func_00267350 parked at 87.6%.

### For the next review

- The `s16` is what matches, not proof of the original's type: that local may have been something else that stops the
  compiler's early folding.
- Lead for func_00264A70 (its asm was not read): it draws this part each frame, so T260_ARC / T260_ST may fit the strips.

## Part E

### Summary

func_0019E7D0 (tu_0019E2E0, 0x7F0, 507 insns) MATCH, +1 function, 2032 bytes: the officer's record and battle stats, the
twin of func_0019DA50. The lead of Part A was right: the enum index makes the item byte's address again. No data range or
header changed; it stays global (StatePreBattle.c calls it). The parked func_001A0580's diff shows the same miss: one run
of the same form, 70.8% -> 91.1% (still parked, the new version is in nonmatching/).

| form (one run) | score |
| --- | --- |
| the byte read once into a `u8` local through `chr[(T19ESide)c]` | MATCH |
| read twice through an inline with an enum parameter | 99.8%, one `mult` with swapped operands |
| the same, the index `pl[p].chara` read again | 99.8% |

### Parked

func_001A0580 (0x5A0): best 91.1%, 34 rows, 360 / 357 insns. The run was one grid of 128 versions: the enum index (the two
item tests only: 88.9%) with four small differences that the diff shows (the exp pointer, one exit, a local for the new
level, the sums' order). 32 of the versions (an inline for the byte) did not compile: `t19e_cnt` stands below the
function. Left: the spilled copy of the level, the product's byte with 0xD8 folded into the symbol, the registers of both
MAX, one sum's order; the leads are in the header.

### New idioms (in the guide)

One entry at the end of docs/guide/idioms.md, one index line: a byte read again through a new address, and which reads
take the enum cast.

### What remains in the unit

func_001A0380 (62.2%) and func_001A0580 (91.1%), both parked.

### For the next review

- func_001A0580 is worth one part: four separate small misses, three with a lead not tried.
- docs/parked_triage.md was not rebuilt; its rows for these two functions are old.

## Part F

### Summary

The four fix files of study 308 are in the build: +4 functions, 10864 bytes; no parked file, no data range or header changed.

| function | unit | address | size | linkage |
| --- | --- | --- | --- | --- |
| func_001718D0 | MotionManager | 0x1718D0 | 0xEC0 | static (only func_00178440 calls it) |
| func_00173380 | MotionManager | 0x173380 | 0x890 | global (asm caller func_00177CB0) |
| func_00174150 | MotionManager | 0x174150 | 0xD80 | global (asm caller func_00174ED0) |
| func_00299650 | PartsSugo6 | 0x299650 | 0x5A0 | global (tu_0027C110) |

`tools/check_fixes.py --apply` on the four files by name: MATCH 4, MotionManager 47/47, PartsSugo6 79/79, data OK.
By hand after it: the two `#include` lines (effect.h, tu_002E9440.h) moved to the top of MotionManager.c; the comment
directly above `PSP_PAD` put back in PartsSugo6.c (the only text `--apply` dropped, checked line by line against the
fix files); the stale `asm` mark at func_00299650's prototype in tu_0027C110.c removed; func_001718D0 made static.
After these: `tools/harness_all.py` 238 units, bad 0; `tools/check_parked.sh` on nonmatching/MotionManager,
nonmatching/PartsSugo6 and nonmatching/tu_0027C110: 10 files, all OK at their headers' scores.

### Idioms (in the guide)

The 20 forms of `docs/notes/batch308.md` (Parts A to D) are at the end of docs/guide/idioms.md, one index line each.

### Not done

- `staging/fixes/tu_001D34B0__func_001D34B0.c` (study 310 Part A) was left there, as the item says; it needs an apply part.
- The optional clean-ups of study 308 (MmDraw = Mm10, MmcList / mmc_held / mmc_abs = the unit's later copies, the padding
  members of `struct Chara`) were not tried.

### What remains in the units

MotionManager: func_00174ED0 (asm), func_00172DD0 (74.4%) and func_00177CB0 (69.6%) parked. PartsSugo6: func_002933F0,
func_00293B70, func_002952B0, func_0029B250, func_0029C7A0 (asm); func_00298590 (96.6%), func_0029A6F0 (39.7%) and
func_0029C020 (72.2%) parked.

### For the next review

- `check_fixes.py --apply` still drops a comment that stands directly below the `//@` tag; a fix file whose first line
  below the tag is code or an `#include` is not affected.
- func_00172DD0's rider select has the form that func_00173380 needed (batch 308 Part A's lead): still not tested.
