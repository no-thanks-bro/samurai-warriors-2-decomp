# Batch 79: game-state members in types.h, the StateShop retries, rule candidates (real build)

**Summary.**
- Part 1: the direct-member idea tested in the harness first (a scratch copy of types.h with the
  item records, `-I`-free: the scratch dir is the source's dir) - it removes 0x2E04D0's reloads and
  gives the exact length, so the header step was done: types.h `GcItem` (the 0x13-byte item
  record), GameChara status block / `r[8]` / `fC4` / `fC5[]`, GameState `flags[4]` + `money`,
  `f2548`, `l2E0A` / `l2E12` / `f2E15`, `f43D0` / `f43E0` / `f4480`. `tools/harness_all.py` 62
  units clean, `tools/check_parked.sh` 83 OK / 0 broken, every parked score unchanged (seven
  files whose header score differs from the measured one were checked against the old types.h:
  the same numbers, pre-existing).
- Part 2: **+2 functions, 3,440 bytes, both StateShop**: func_002E04D0 (0x700) MATCH,
  func_002E2310 (0x670) MATCH. Improved and re-parked: func_002E18F0 84.0% -> 91.4%,
  func_002DF5C0 75.7% -> 76.4% (static callee), func_002DEA60 first attempt 60.3% (static callee,
  with a pragma; 55.8% without). StateShop: 35 of 43 functions in C.
- Part 3: rule candidates - none matched. cmnparts 0x1AFF60 95.1% -> 97.5% with batch 73's
  float-position rule (not applied: the callee is asm); RelayCamera 0x343710, ModelSugo6
  0x2E64B0, Field 0x18D840 unchanged. The batch 73 scan (new `tools/scan_parked.py`) finds no
  other parked function of the float-move-at-a-jal class.
- sha1 OK after each step; progress at commit in the commit message.

## Part 1: the test and the header step

Test (2 harness runs before touching include/): `scratch_b79/types.h` (copy + `GcItem r[8]` in
GameChara) and `scratch_b79/StateShop.c` (`typedef GcItem ShopRec19;`) - the source's directory is
searched before `include/`, so `mwcc_try.py scratch_b79/StateShop.c` used the stand-in header.
0x2E04D0 with `shop_cp(&D_004DEAB0.chara[c].r[k], &D.rec[p][k].rec)`: length exact (446), no
reload of f780 / f7B4 for `f18 = 0` (the batch 75 diagnosis confirmed), 105 bad - the rest was
a chain order and the money store (Part 2). Through `SGS->` the same pin gives 91.0%: the direct
member is needed, so the header step went ahead.

types.h changes (all with anonymous unions or into pads; no existing user changed):

| member | where | from |
|---|---|---|
| `GcItem` {id, f1, v[16], n} (0x13) | new type | StateShop.c ShopRec19 (now `typedef GcItem ShopRec19;`, its `.f0` -> `.id`, one use) |
| GameChara `u32 f04; u32 f08[7]; int f24;` | the pad before f28 | StatePostBattle SpoStat, SceneCharaSel CsChara, ScenePreBattle PbChara.f24 |
| GameChara `union { u8 f2C; GcItem r[8]; }`, `u8 fC4`, `u8 fC5[0x27]` | 0x2C .. 0xEC | ShopChara / SpbChara / PbChara (GameChara is now 4-aligned; size still 0xEC) |
| GameState `flags[4]` (was `[0x40]`), `u32 money` (0x2148) | 0x2144 | the old flags overlapped D_004E0BF8 (= 0x4DEAB0 + 0x2148); flags is only indexed |
| GameState `u8 f2548[0x40][4]` | 0x2548 | ShopGs / SpoGs |
| GameState `l2E0A[8]`, `l2E12[3]`, `f2E15` | 0x2E0A | ShopGs / PbGs |
| GameState `GsMine f43D0[2]`, `GsDrop f43E0[8]`, `GsGet f4480[8]` (new types) | after pl[2] (0x43D0 .. 0x44C0) | StatePostBattle SpoMine / SpoDrop / SpoGet |

Not done (on purpose): the units' own cast views (SGS, SPGS, SPOGS, PGS, CGS, TRGS ...) stay -
a cast view and a direct member are different code (below), so a view may only be replaced where
the function still matches; the guide's types.h row says this. Not added: the stage records at
0x2150 (SpoStg) and the words from 0x44C0 on - nobody needed them in this batch.

## Part 2: StateShop

| function | size | result | runs | what decided it |
|---|---|---|---|---|
| 0x2E04D0 | 0x700 | **MATCH** | 4 (+2 test runs of Part 1) | the record copy-back into `D_004DEAB0.chara[c].r[D.f7B4]` (direct member, the inline `shop_cp(&dst, &src)` for the offsets-added-last addresses); `int c = *(volatile int *)&GS->pl[D.f780].chara;` before it (batch 76 pin: the player / chara chain first, 23 bad -> the money only); the price paid through `GS->money = MAX((u64)D_004E0BF8[0], ..) - ..` (a store through the cast view: f780 is reloaded for the call after it as in the original; `D_004E0BF8[0] =`, `D_004DEAB0.money =` keep it in a register) |
| 0x2E2310 | 0x670 | **MATCH** | 1 | the shift loop's `or` as a two-definition local: `int v = D.a62C[i + 1]; v = v \| (u8)(SGS->l2E12[i] & 0xC0); SGS->l2E12[i] = v;` (`SGS->` or `D_004DEAB0.l2E12`: the same code). 12 single-definition spellings stay at 98.3% |
| 0x2E18F0 | 0x2F0 | PARKED 91.4% (was 84.0%) | 4 | the same two-definition or for both l2E12 stores (90.9%), `T2->r[e2].f1 == T2->r[id].f1` (91.4%). Left: preheader colouring (lv a3 / hoisted address t0 swapped), t6 / t7 of the f1 compare, `addu v1, v1, a2` for `&list[D.f7B1]` |
| 0x2DF5C0 | 0x760 | PARKED 76.4% static (was 75.7%) / 64.6% global | 5 | the count byte `((ShopCnt *)((u8 *)&D_004DEAB0.chara[c] + 4))->cnt[id]` (exactly the original's `addiu id, 0xC1; lbu 4(base)`), the money read through the game-state object. Left: p / temp colouring from the first instruction (t1 / t0), the buy block's load order (f7B4 first; a volatile / two-definition pin made it worse), the shift loop registers |
| 0x2DEA60 | 0x920 | PARKED 60.3% static + pragma / 55.8% static (first attempt) | 3 | template; see "Open" below |

func_002DEA30 stays global (the queue: static only together with a matching 0x2DF5C0); both parked
headers say how to re-run them with it static (a scratch copy of the unit).

`shop_roll` moved above func_002DEA60 in src/StateShop.c (the template trap: an inline used before
its definition). No pragmas in the unit.

**Open - 0x2DEA60**: the main 0x28-item loop and the D.f7A0 count loop are the only loops of the
original with an unfolded constant-init guard (`daddu t6, zero, zero; slti at, t6, 0x28; beqz`)
AND without strength reduction (T8->r[i], `&GS + i` and the rows recomputed from i / j every
pass); the init loop and the last three loops are folded and strength-reduced as usual.
`#pragma opt_strength_reduction off` reproduces the main loop exactly (p in t7, i in t6, every
register; 60.3%, comp 583 of 584) but then nothing else is reduced. Minimal tests (`tools/od.sh`,
`scratch_b79/m2.c` - `m5.c`): for / while / comma init / chained zero init (`i = m = 0`) / u8 /
s16 / u16 / s8 counters, an inner loop with `break`, a call in the body, stores before the loop -
all fold the guard. The two loops' common trait is not found yet.

## Part 3: rule candidates of batch 76 (at most 4 runs each)

| function | before | after | runs | tried |
|---|---|---|---|---|
| RelayCamera 0x343710 | 96.6% | 96.6% | 4 | two-definition y / x sums, two-definition or operands, 7 or-tree shapes, y terms as locals first (or operands right, result register wrong: 87.9%) - the or order and the x / y chain schedule stay tied |
| RelayCamera 0x343800 | 92.1% | - | 0 | not retried: same class as its sibling, which did not move |
| ModelSugo6 0x2E64B0 | 94.4% | 94.4% | 2 | r = 1 after the constant (two-definition d / r), two-definition pi / t, boolean returns: the `lui v0; ori v1, v0` split is not r's position |
| cmnparts 0x1AFF60 | 95.1% | 97.5% | 4 | batch 73 rule: floats between col and alpha in func_001AF990's prototype (all 28 positions run; alias prototype in the parked file). Not applied (callee asm). Left: the first call's `mov.s f21, f13` in its delay slot |
| Field 0x18D840 | 86.8% | 86.8% | 1 | do-while with id++ in the condition, comma, two-definition increment, pre-increment, for (;;) - not the chain-order class |

Batch 73 scan: `tools/dk.sh python3 tools/scan_parked.py 'mov\.s|mtc1|mfc1' --also jal --max-bad 12`
over all 83 parked files: only cmnparts 0x1AFF60 (above). No wrapper's parameter order was changed.

## New idioms (also in guide §6: "StateShop (batch 79)" and the last bullet of "Scheduling order
## of independent chains")

1. A direct member and a cast view of a global are different code (even `(GameState
   *)&D_004DEAB0`, the same type): the direct form folds constant offsets into `%lo` and a store
   through it kills nothing else; the cast form keeps the offsets in the displacement and a store
   kills other objects' values (reloads). The original mixes them (0x2E04D0).
2. Read the money through the game-state object (`D_004DEAB0.money` / `GS->money`) where the
   original loads it after a store into the game state; `D_004E0BF8[0]` is hoisted above (0x2DF5C0).
3. `addiu id, 0xC1` + `lbu 4(base)` = `((T *)((u8 *)&X.chara[c] + 4))->cnt[id]` as an lvalue
   (od.sh: `u8 *q = &...; *q` folds 0xC5; a named sub-struct, direct or cast `.fC5[id]` give
   other forms).
4. An `or` whose result takes the other operand's register: a two-definition local holding the
   operand whose register the result keeps (0x2E2310 MATCH, 0x2E18F0 +7%).
5. The volatile head pin works on a load used as an index (`*(volatile int *)&GS->pl[k].chara`).
6. Float parameters of a callee placed between the ints move the jal delay slot (batch 73's rule
   for any position, not only "floats first"); the EABI registers stay the same.

## Tools

- New `tools/scan_parked.py REGEX [paths] [--also REGEX2] [--max-bad N]`: compiles every parked
  file the way check_parked.py does, with `--short`, and lists those with at most N bad whose
  differing lines match REGEX (usage in its docstring). Report only.
- `tools/od.sh` used for the anonymous-struct / sub-struct / loop-guard tests (scratch files
  `scratch_b79/m1.c` .. `m5.c`, git-ignored; the results are in this note).

## What remains in StateShop (8 asm)

Parked: 0x2DF380 (69.9%, loop IV colouring), 0x2DF5C0 (76.4% static), 0x2DEA60 (60.3% static +
pragma), 0x2E18F0 (91.4%), 0x2E3720 (88.4%). Not attempted: 0x2DD770 (0xD40), 0x2E0BD0 (0xC60),
0x2E2980 (0xC70). Suggested next: 0x2E3720 with the two-definition or / direct-member forms of
this batch (its sibling 0x2E18F0 moved 7 points; it has the same insertion loop), then the three
untried large ones as templates.

## For the next review

- **The types.h step is done** (Part 1). Other State units still use their cast views; replacing a
  view by direct members is NOT a mechanical clean-up (the code differs) - only per function.
  staging/StateTreasures.c (batch 81 promotes it) can keep TRGS or use `D_004DEAB0.chara[c].r[k]`
  where its notes say the direct member matched too.
- **Two-definition `or` rule**: `tools/scan_parked.py '\s(or|and|addu|xor)\s' --max-bad 8` lists
  parked files with small diffs on such instructions: ObjAction 0x2BB4A0 (3 bad), SceneCharaSel
  0x2AF680 (7), Stage 0x191570 (7), StatePostBattle 0x22BE00 (6), RelayCamera 0x343710 / 0x343800
  (tried, no). Candidates for one study-sized pass (not tried here: not in this queue item).
- **0x2DEA60's guard question** (two loops with an unfolded constant-init guard and no strength
  reduction in one function) is worth a small study: it decides that function (the pragma shows
  the main loop is otherwise exact) and may be what the guide's ObjAction pragma recipe (batch 39)
  really stands for.
- cmnparts func_001AF990's prototype: when func_001AF990 (parked 67.6%) is ever matched, try the
  float-mid parameter order there and in both callers (0x1AFF60 97.5% with it).
- The queue item's estimate was about right this time: 2 of 5 StateShop functions matched, the
  three others are colouring / loop-shape residuals.
