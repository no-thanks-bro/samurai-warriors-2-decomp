# Batch 290 — study: the near misses that study 288 and batch 282 left

## Part A

### Summary

All four functions of Part A match (0xE70 bytes of code, `config/functions.csv` sizes):

- **func_00343800** (RelayCamera, 0x1A0, was 99.0%): fix file
  `staging/fixes/RelayCamera__func_00343800.c` - with it RelayCamera.c is complete (13/13).
- **func_0034AB30** (staging tu_0034A6A0, 0x550, was 99.4%): put into `staging/tu_0034A6A0.c` in
  place of its placeholder - the staging file is complete (6/6); the parked file is deleted.
- **func_001B3410** (staging tu_001B2E80, 0x620, was 98.7%): put into `staging/tu_001B2E80.c`
  in place of its placeholder, with **func_001B2E80 made `static`** (that alone was the miss) -
  5 of 6 C (func_001B3A90, the 0xFA0 giant, stays the asm placeholder); the parked file is
  deleted.
- **func_001A1CA0** (tu_001A1CA0, 0x160, was 93.1%): fix file
  `staging/fixes/tu_001A1CA0__func_001A1CA0.c` - with it tu_001A1CA0.c is 2/2.

Forms: func_00343800 one (24 versions), func_0034AB30 one (12), func_001B3410 one (the callee
static; 2 compiles), func_001A1CA0 three (9 + 8 + 8). `tools/regwhatif.py` on each first.
Tool calls: about 75.

### Per function

| function | unit | size | regwhatif verdict | forms (versions) | what made it match |
|---|---|---:|---|---|---|
| func_00343800 | RelayCamera | 0x1A0 | operand order of the scissor word's last `or` | 1 (24) | the scissor word in two s64 locals: `f` = the first three terms, `e` = yh << 48, `s[2] = f \| e` |
| func_0034AB30 | staging tu_0034A6A0 | 0x550 | order only (`lw D_0039C4C0` / `addiu &v` in the clip loop's preheader) | 1 (12) | vu0ApplyMatrix as an asm statement macro, operand list (d, m, v) as the inline's, `&v` passed directly (no `q`) |
| func_001B3410 | staging tu_001B2E80 | 0x620 | no renumbering: the interference graph differs (-pi / pi in v1 / v0, orig a0 / v1) | 1 (2 compiles) | its callee func_001B2E80 `static` (nothing else changed; func_001B2F90 static as well also matches) |
| func_001A1CA0 | tu_001A1CA0 | 0x160 | renumber: base + kind (r95) after the chara load (r96) | 3 (9 + 8 + 8) | the chara index loaded into the **reused parameter k** right before the test, base + kind written in place |

### What made each match (one line each, for `docs/guide/index.md`)

- *[regs] a GS scissor word whose last `or` takes the yh << 48 term as rs (orig the accumulated
  x | xw << 16 | y << 32)* -> the first three terms in one s64 local and the last term shifted
  into a second: `f = (u64)x | ((u64)xw << 16) | ((u64)y << 32); e = (u64)yh << 48; s[2] = f |
  e;` (func_00343800; the macro, the four terms in one expression with e last or first keep the
  swap; y << 32 in its own local gives [order] (s64) or the swap (u64); every s64 / u64 choice
  of e / f matches).
- *[regs] / [order] two loop-invariant arguments of a vu0 inline in a loop (the camera matrix and
  `&v`) hoisted in swapped registers, or - with `&v` through a reused pointer - in the right
  registers but one preheader slot off* -> the inline as an **asm statement macro with the same
  operand list** `"r"(d), "r"(m), "r"(v)` and `&v` written in the call (func_0034AB30, the
  third case of study 288's "inline -> asm statement" rule; operand lists (d, v, m) and (v, d, m)
  match as well, the three with m before d do not; every list with `q` stays 99.4%).
- *[regs] the float constants of a call to a same-file function (`lui` / `ori` / `mtc1`) take
  v0 / v1 in ours, the original skips v0 (a0 / v1); regwhatif: "no renumbering, the
  interference graph differs"* -> make the **callee `static`** (defined above the caller): with
  a static callee MWCC keeps physical v0 live across the call (in the capture v0 becomes a
  neighbour of both constant temps; the `jal` pcode is the same), so the temps start at v1
  (func_001B3410 calling func_001B2E80). A check for other parked `[regs]` misses next to a
  call of a same-file function.
- *[regs] two temps of an indexed byte address swapped (the original numbers the index load
  before base + kind; regwhatif: renumber)* -> load the index into a **dead parameter reused**
  (its later web) right before the test and write base + kind in place: `k =
  T1A1_GS->pl[pl].chara; if ((u8)(((u8 (*)[0xEC])((u8 *)&D_004DEAB0 + kind))[k][0xC5] & ~0x80)
  < need)` (func_001A1CA0; `b = base + kind;` after the k load matches too; with b's two
  definitions kept 98.9%; a fresh local, the `k[p]` spelling without k, the read in an inline:
  92.0-93.1%).

The common thread with study 288: a value moves in the numbering once it lives in a variable the
compiler does not substitute - here a dead parameter's later web (func_001A1CA0) - and an
inline whose parameters are substituted can be replaced by its asm as a statement
(func_0034AB30). New: **linkage of a callee changes the caller's registers** through v0's
liveness across the call (func_001B3410).

### Forms tried that did not match (for the record)

- func_00343800: e alone (`... | e` with the other three terms in the expression, or `e | (...)`),
  `SCE_GS_SET_SCISSOR(x, xw, y, 0) | e`: 99.0%; y << 32 in a local f (s64: [order] 92.1%; u64:
  99.0%).
- func_0034AB30: the asm statement with `q` (all six operand lists): 99.4%; with `&v` and m
  before d: 97.9% (b278's swap).
- func_001A1CA0, form 1 (index-first spellings, 9 versions): `chara[(u8 (*)[0xEC])(base +
  kind)][0xC5]` (MWCC scales the index before the pointer: load, product, base + kind - 92.0%),
  `*(chara * 0xEC + (base + kind) + 0xC5)` and `(chara * 0xEC)[base + kind + 0xC5]` ([order]
  86.2%), batch 268's form 92.0%. Form 2 (8 inlines: the read, the whole test, argument orders,
  b inside the inline): 92.0-93.1% - inline parameters are substituted.

### Fix files and their checks (study mode: checked here, not by the commit script)

Each is a variants file against the live unit (`//== fix`, header comment first), checked
against the live `include/` and `src/` right before the commit, and with
`tools/apply_variant.py` on a scratch copy of the unit followed by `--data`:

| fix file | command (`tools/dk.sh python3 tools/mwcc_try.py ...`) | result | `--data` on the unit copy |
|---|---|---|---|
| `staging/fixes/RelayCamera__func_00343800.c` | `src/RelayCamera.c --variants staging/fixes/RelayCamera__func_00343800.c` | `fix MATCH 0 bad comp 101 100.0%` | 13/13 MATCH, `data OK .rodata size 0xe @ 0x3995f0` |
| `staging/fixes/tu_001A1CA0__func_001A1CA0.c` | `src/tu_001A1CA0.c --variants staging/fixes/tu_001A1CA0__func_001A1CA0.c` | `fix MATCH 0 bad comp 87 100.0%` | 2/2 MATCH, nothing else printed |

To apply (real-build lane): `tools/apply_variant.py src/<Unit>.c staging/fixes/<file>.c fix`,
then `--data`, then delete the parked file (`nonmatching/RelayCamera/func_00343800.c`,
`nonmatching/tu_001A1CA0/func_001A1CA0.c`) and the fix file. Neither owns new data; no
`config/units.csv` change. RelayCamera.c's head comment ("4 still INCLUDE_ASM") is stale then:
the unit is complete. The func_001A1CA0 fix's head brings `T1A1Hp` (as the parked file did).

### The two staging files (for items 269 and 281)

`tools/verify.sh staging/tu_0034A6A0.c` -> `6/6 match, VERIFY PASS`; `tools/verify.sh
staging/tu_001B2E80.c` -> `5/5 match, VERIFY PASS` (the commit script runs both again).

- **staging/tu_0034A6A0.c** (item 269's decision line said "func_0034AB30 (97.9%)
  `INCLUDE_ASM`"): func_0034AB30 is C now - **no `INCLUDE_ASM` line, no parked file to move**
  (`staging/nonmatching/tu_0034A6A0/` is gone). Above it the file now defines the macro
  `T34A_APPLY(d, m, v)` (vu0ApplyMatrix's asm as a statement) and the typedef `T34AMat`, both
  file-local. Data unchanged: `tools/rodata_range.py --staging` still proposes
  0x37816D-0x3781B0 (D_0037816D, a folded offset into effect.c's rows table - keep it extern and
  the column empty, as decided). The row stays `tu_0034A6A0,c,0x34A6A0-0x34B300,,,`. Linkage as
  item 269 says (func_0034A960 static, func_0034A6A0 through `tools/static_scan.py`);
  func_0034AB30 stays global (effect.c calls it).
- **staging/tu_001B2E80.c** (item 281, the join into src/Bullet.c): func_001B3410 is C now -
  nothing goes to `nonmatching/Bullet/` (the parked file is deleted), the only asm placeholder
  left is func_001B3A90. **func_001B2E80 is `static`** and must stay static in Bullet.c (it is
  what makes func_001B3410 match; its only callers are func_001B3410 and the asm func_001B3A90
  of the same file - a static C function may be called by an `INCLUDE_ASM` function of its
  unit, guide §9; no header or other file declares it). func_001B2F90 may become static as
  well (`tools/static_scan.py` will list it; checked: func_001B3410 still matches with both
  static). No data change (no .rodata; D_0036C630 stays an extern).

### Tools (scratch, described here; not in `tools/`)

- `scratch_b290/mk34.py PARKED.c OUT.c`: a gen_variants template from a parked variants file's
  `best` version with one call replaced by an asm statement macro in all six operand orders
  (`T34A_AM_<order>`); worth a general tool (`--asm-orders INLINE`) since three matches now
  came from it.
- `scratch_b290/ig2.py CAPTURE.json N ...`: prints a virtual's colour and its neighbours (with
  colours) from a `tools/regwhatif.py --keep` capture (`000008-after_colorgraph_assignment.json`)
  - it showed physical v0 as the neighbour that differs (func_001B3410). Worth a
  `--neighbours rN` option of regwhatif.py.

### For the next review

- Two fix files ready for a real-build item (table above); RelayCamera becomes complete.
- Items 269 / 281: the two staging files changed as above (tu_0034A6A0 complete; tu_001B2E80
  5/6 with func_001B2E80 static).
- The static-callee rule is new: parked `[regs]` misses where the original keeps a value out of
  v0 next to a call of a same-file function (regwhatif "the interference graph differs") may be
  linkage; study 292 could check that signature first.
- `tools/gen_variants.py`: a part used only inside another part's value (here `@{X}` inside
  `@{W}`) does name its key in the version (`s_u_w4`) - fine; batch 288's nested-perm naming
  problem did not come up.

## Part B

### Summary

The GS-word form (one term of a GS packet word shifted into an s64 local, the x term in an int
local or in place) on the parked functions with an operand / register swap in a GS packet word:
**5 functions tried, one run each, 0 matched, 3 improved** (func_002191D0 93.6 -> 96.3%,
func_003542E0 89.2 -> 91.8%, func_00202CA0 58.1 -> 67.0%), 2 worse (func_0031D9C0,
func_0017B170: their parked versions stay the best). All five are under `nonmatching/`, so
nothing is committed but these notes: the header lines for the real-build lane are below
(with the exact form, so the improved version can be added to the parked file). No fix file.
Tool calls: about 50.

How the list was made: a scan of every parked file (237: `nonmatching/`, `staging/nonmatching/`;
its best version compiled alone with `--short`) for rows where the original and ours have the
same commutative R-type op (`or` / `and` / `addu` / `daddu` / `xor`) with rs / rt the other way
round (strict) or the result register on the other operand (loose), and a `dsll` / `dsll32`
within six rows above (a packet word built from shifted terms): 40 files have such a row, 6 of
them next to shifts. Of those, a GS packet word is the place in func_002191D0, func_003542E0,
func_0017B170, func_00202CA0 and (not flagged by the scan: an [order] miss of a UV / RGBAQ pair,
from `docs/parked_triage.md` and its header) func_0031D9C0. func_00343800 (99.0%) is Part A's
(its fix file waits in the real-build lane).

### Per function (best score first)

| function | unit | size | before | after (version) | the form (one run) |
|---|---|---:|---:|---:|---|
| func_002191D0 | MiniMap | 0x8D0 | 93.6% | **96.3%** (`ein_s`, [order]) | the fl.b3 arm's scissor words: y1 << 48 as an s64 local assigned first, `\| e` last in the word (16 versions) |
| func_003542E0 | SceneLoading | 0x840 | 89.2% | **91.8%** (`yx_s`, [order]) | SL_VTX's XYZ word: `y0 = (u64)yy << 16` (s64), x in place (8 standalone copies) |
| func_0031D9C0 | tu_0030BFF0 | 0x290 | 84.7% | 74.8% (no gain) | the UV word's v term as an s64 shifted local before the RGBAQ store, six statement orders x s64 / u64 (12) |
| func_0017B170 | tu_0017B170 | 0x8E0 | 74.4% | 61.2% (no gain) | the eight XYZ words with y0 / y1 s64 shifted locals, x in int locals or in place, in place or above the RGBAQ words (9) |
| func_00202CA0 | tu_001FEBA0 | 0x9F0 | 58.1% | **67.0%** (`xy_s`, [order]) | every XYZ word as `xv = T1FE_X(..); ya = (u64)T1FE_Y(..) << 16; q->xyzN = (u64)xv \| ya \| ((u64)0xFFFE << 32);` (6) |

`tools/dk.sh --study python3 tools/regwhatif.py` on func_003542E0 (the one with a register
verdict to look for): "no renumbering: the interference graph differs - r165 is one value in
ours but v0 at +0x4c0 and a1 at +0x4c8 in the original" (yy's `+ 0x7FFF` / `+ 1` steps of the
first vertex are two values in the original). The others are [order] / [code] misses (regwhatif
is for [regs]).

### Header lines for the real-build lane (study mode does not commit `nonmatching/`)

- `nonmatching/MiniMap/func_002191D0.c`: " * Batch 290 Part B (the GS-word form, 1 run of 16):
  best 96.3% [order] - both fl.b3 scissor words with the y1 term as an s64 local assigned
  first, `e = (u64)(int)(1.1666666f * (0.5f * (32.0f + dy + 120.0f * m->f240) - 1.0f)) << 48;
  p->f2E0 = (u64)(int)(496.0f - 120.0f * m->f240) | ((u64)495 << 16) | ((u64)(int)(1.1666666f
  * (0.5f * (32.0f + dy))) << 32) | e;` (the same two statements for f18E0; `s64 e;` in the
  block; u64 the same): y1's chain moves up, but y0 is still computed before it and the last
  or keeps e as rs (orig: accumulated | y1). e plus f = the other three terms (`f | e`): 96.3%
  [code], one nop short; f assigned before e: 92.3%; the form on the first word only: 93.4%.
  Lead: y1, x0, y0 into three locals in the original's order." (Add the version as
  `//== ein_s` and make the header's first score "best 96.3%".)
- `nonmatching/SceneLoading/func_003542E0.c`: " * Batch 290 Part B (the GS-word form, 1 run
  of 8): best 91.8% [order] - SL_VTX's last line as `y0 = (u64)yy << 16; p[k] = (u64)(iv.x +
  0x7000) | y0 | ((u64)0xFFFE << 32)` with `s64 y0;` (u64 91.6%; the y expression straight
  into y0 91.8%; x in an int local 91.6%, assigned before y0 89.0%; `y0 | x` 91.3%): the
  middle two vertices are exact now. Left: the first vertex (the 0x8000 constant hoisted to
  it; regwhatif: the graph differs - yy's + 0x7FFF / + 1 steps are two values in the
  original, one in ours) and the last vertex's XYZ / ST interleave (the lwu of 0x88 / 0x8C)."
  (The file is standalone: the improved version replaces the macro's last line.)
- `nonmatching/tu_0030BFF0/func_0031D9C0.c`: " * Batch 290 Part B (the GS-word form, 1 run of
  12): no gain - the UV word's v term as an s64 / u64 shifted local (`vv = (u64)((D_00398940[i].v
  << 4) | 8) << 16`) before the RGBAQ store, then `p[5] = (u64)u-term | vv` (or u in an int
  local), six statement orders: 66.3-74.8%."
- `nonmatching/tu_0017B170/func_0017B170.c`: " * Batch 290 Part B (the GS-word form, 1 run of 9):
  no gain - the XYZ words with the y terms as s64 / u64 shifted locals y0 / y1 and x in int
  locals or in place: 60.3-61.2% in place ([flow] 42 blocks / 41), 32.8-33.0% above the RGBAQ
  words, the macros moved above them 25.4%. The or swaps there are in the RGBAQ byte packing
  (dsll 8 / 16 / 24); the miss stays the byte-load interleave (the lead above stands)."
- `nonmatching/tu_001FEBA0/func_00202CA0.c`: " * Batch 290 Part B (the GS-word form, 1 run of 6):
  best 67.0% [order] (was 58.1%) - every XYZ word as `xv = T1FE_X(<x>); ya = (u64)T1FE_Y(<y>)
  << 16; q->xyzN = (u64)xv | ya | ((u64)0xFFFE << 32);` with `int xv; s64 ya;` (one ya for all
  sixteen words); the y local before xv: 54.5%; the y local alone (x in place), one or two y
  locals, s64 / u64: 54.8%. Left: the w[] loads (the original's lead above stands)." (Add the
  version as `//== xy_s` and make "best 67.0%" the first score.)

### Listed but not tried (why)

- func_00218550 (MiniMap, 73.9% [flow]): its header says the two XYZ words are right; the
  scan's two `or` rows are result-register shifts from the m copy in a0 / a1 (ours s0).
- func_001A52A0 (tu_001A1EB0, 77.5%): the shifted `or` packs the saved option bits, no GS word.
- func_0014F880 (tu_00147B30, 81.2%): the `or` is a VIF UNPACK word's result register, after
  the first miss (alpha's colour in the head).
- func_001D34B0 (95.1%) / func_002DD150 (94.5%): `docs/parked_triage.md` shows a `dsll32` row,
  but both are s16 MIN clamps, no packet word.
- func_0023B120 (DistantView, 47.9% [flow]), func_0034DEF0 (tu_0034D1E0, 16.3%): the structure
  differs first; func_001A4AD0 (62.6%): no GS word; func_0030A990 (98.6%): an `and`, study 288
  Part C tried three forms.

### What the runs say (one line each, for `docs/guide/index.md`)

- *[order] a GS scissor word whose y1 << 48 term the original computes first* -> the y1 term
  as an s64 local assigned before the word, the other three terms in the expression with `| e`
  last: y1's chain moves up (func_002191D0, 93.6 -> 96.3%, not a match: y0 still first).
- *[order] / graph-differs XYZ words of a vertex macro, x / y temps in swapped registers* ->
  the y word shifted into an s64 local, x in place: the middle vertices become exact
  (func_003542E0, 89.2 -> 91.8%).
- *[order] XYZ words whose x term the original computes before the y division* -> x in an int
  local assigned first, then the y term shifted into an s64 local (func_00202CA0, 58.1 ->
  67.0%).
- The form fixes an `or`'s operands only where the word's schedule is otherwise right; where
  the miss is a load order around the stores (func_0031D9C0's UV / RGBAQ pair, func_0017B170's
  RGBAQ bytes) it makes things worse.

### Tools (scratch, described here; not in `tools/`)

- `scratch_b290/swapscan.py [paths] [-j N] [-I DIR]`: for every parked file, its best version
  (as `tools/wall.py` picks it) compiled alone with `--short`; prints the files with a
  commutative R-type row whose operands are swapped (strict) or whose result register sits on
  the other operand (loose), and `gs` when a `dsll` / `dsll32` is within six rows above. About 4
  minutes for 237 files at `-j 4`. Worth a `--swaps` option of `tools/wall.py`.
- `scratch_b290/gsv.py`: `emit(parked, out, version, {name: [(old, new), ...]})` - a variants
  file from a parked file's best version by exact-once text edits (the five runs above were
  each a 30-line script on it).

### For the next review

- The scan's commutative-swap list for a later study (40 files; the ones at 80% and above,
  besides the five above and Part A's func_00343800): func_00254AB0 (addu, 97.7% [order]),
  func_0019D730 (and, 96.0% [code]), func_002E18F0 (addu, 91.4%), func_00202100 (addu, 89.4%),
  func_001E5D60 (three addu, 88.9%), func_001A36D0 (addu, 88.7%), func_001E4150 (addu, 85.4%),
  func_003205E0 (addu, 84.7% [flow]), func_001E3580 (addu, 84.4%), func_001AF990 (addu, 83.2%),
  func_002FF940 (two addu, 83.1%), func_001EA8C0 (addu, 82.1%). Mostly address sums (base +
  index), so the "index-first `addu`" form of study 286 is the one to try there, not this one.
- The GS-word form is used up: no parked GS packet word with an operand swap is left that it
  can turn into a match. func_002191D0 (96.3%) has a concrete next step (three locals in the
  original's order) for a study.

## Part C

### Summary

The twin pair func_0024BF70 (90.4%) / func_0024C7F0 (61.6%): **both MATCH**, and with them
their callers that waited for them - func_0024C240 (needs func_0024BF70 as the static C
function above it) and func_0024D1D0 (needs func_0024C7F0 so). **Both rows are now complete in
C**: tu_0024BF70 = 2 of 2 functions (0x2D0 + 0x5B0 bytes), tu_0024C7F0 = 3 of 3 (0x280 + 0x760 +
0x190). Two source forms did it, the same two for both twins. Everything is in the parked files
under `staging/nonmatching/tu_0024BF70/` and `staging/nonmatching/tu_0024C7F0/` (these rows
have no staging file, so the matched functions stay beside the parked files; the five files
were updated in place). About 12 compile runs for the pair (four variants sweeps of 8-120
versions), 2 `tools/regwhatif.py` runs, about 35 tool calls.

### Per function

| function | size | before | after | what made it match |
|---|---:|---:|---:|---|
| func_0024BF70 | 0x2D0 | 90.4% | MATCH | `Act *a` before `T24BMs *ms`; t24b_lv shifts by its own parameter after `lv += 11;` |
| func_0024C7F0 | 0x280 | 61.6% | MATCH | the same two forms; the return u16 (was int) |
| func_0024C240 | 0x5B0 | MATCH (waited) | MATCH | its copy of func_0024BF70 is now the matching form |
| func_0024D1D0 | 0x190 | MATCH (waited) | MATCH | its copy of func_0024C7F0 is now the matching form (u16 return) |
| func_0024CA70 | 0x760 | MATCH | MATCH | prototype of func_0024C7F0 now `u16` (matches with int or u16, extern or static C above it) |

Run log: (1) regwhatif on func_0024BF70: "graph differs" - r57 (ms->f04) and r61 (the 0.0001f
constant 0x38D1B717) both v1 in the original, live together in ours. The capture
(`--keep`) shows MWCC schedules **before** register allocation (`before_scheduling` ->
`after_scheduling` -> `before_register_allocation`): ours put `lw ms->f04` between the
constant's `ori` and `mtc1`. (2) the 120 orders of the five initialisers (`ORD='*'`, the locals
declared without initialiser, assigned in the permuted order): 48 at 93.2% - every one loads
a (or k, which loads a) before ms, or side, ms, a; none with ms first - the first block now
exact, the loop preheader left. (3) regwhatif on that version: "number r127 (the 0x7F000 mask)
after r54 (lv) and before r120 (the 1)". The capture shows why: at codegen entry the front end
has already hoisted `1 << (lv + 11)` into a block before the loop (r119-r121, a front-end
temporary), while the mask is still inside the loop and only the back end's loop-invariant pass
hoists it, with a later number. (4) eight spellings of t24b_lv (join_variants): the one with
`lv += 11; if (r->f2C & (1 << lv))` inside `if (lv > 0)` MATCH; `int s = lv + 11;` as an inline
local 97.2%; `u32 bit = 1 << (lv + 11);`, `1U <<`, a mask local, a pointer parameter, a flags
word parameter: 93.2% (unchanged). (5) both twins with the new inline and `ORD='*'`: the same
48 orders MATCH for each (func_0024C7F0 with the u16 return; with the int return 64.8% at the
old inline). (6) the final files with initialised declarations in the order a, ms, k, n, side:
all five MATCH.

### What made each match (one line each, for `docs/guide/index.md`)

- *[regs] "graph differs": a value loaded in the first block shares no register with a float
  constant's lui / ori / mtc1 in the original, ours loads it between the ori and the mtc1* ->
  reorder the initialised locals (here: `Act *a = c->m.f30;` before `ms = c->f110;`) - MWCC's
  scheduler runs before register allocation and its result depends on the order of the loads
  in the source; sweep the initialiser orders (`//%%perm`, one variants run of 120).
- *[regs] / [order] in a loop preheader: a hoisted shift (`1 << (x + k)`) numbered before a
  hoisted large constant (lui / ori) that the original sets up first* -> the front end hoists
  the shift itself (a temporary before the loop, numbered first) and the back end hoists the
  constant later; write the shift amount into the inline's own parameter (`x += k; ... 1 << x`)
  so the front end leaves it in the loop and the back end hoists both in loop order.
- *[code] `andi v0, a1, 0xFFFF` before `return def` where the original has `daddu v0, a1,
  zero`* -> the return type is u16 (a u16 parameter returned through an int return is masked).

### Forms tried that did not match (for the record)

- t24b_lv with the shift amount in an inline local (`int s = lv + 11;`): 97.2%; with the bit in
  an inline local, `1U << (lv + 11)`, the mask in a local, `int *lv`, `u32 f` (flags word)
  parameter: 93.2% each (no change to the preheader).

### Fix files and their checks (study mode: checked here, not by the commit script)

- `tools/check_parked.sh staging/nonmatching/tu_0024BF70 staging/nonmatching/tu_0024C7F0` ->
  `parked files: 5   OK 5 (MATCH 5)   BROKEN 0`.
- `tools/dk.sh python3 tools/mwcc_try.py staging/nonmatching/<row>/<func>.c --data` on each of
  the five, against the live `include/` -> `func_0024BF70 MATCH 0 bad orig 177 comp 177`,
  `func_0024C240 MATCH 0 bad orig 361 comp 361`, `func_0024C7F0 MATCH 0 bad orig 159 comp 159`,
  `func_0024CA70 MATCH 0 bad orig 472 comp 472`, `func_0024D1D0 MATCH 0 bad orig 99 comp 99`;
  no `LABELS:` line, no warning, exit 0.
- The two rows assembled as one file each (scratch, not committed) and checked whole:
  tu_0024BF70 = func_0024C240.c with a `//@ func_0024BF70 0x24BF70` tag on its copy -> `2/2
  match`; tu_0024C7F0 = func_0024D1D0.c with a `//@ func_0024C7F0 0x24C7F0` tag on its copy,
  func_0024CA70.c's head (its four includes tu_0024A2C0.h / tu_00258A10.h / macros.h / vu0.h,
  D_005BD9C0, D_00389CA0, rand_sp, T24C_F40, T24C_NODIR, t24c_lr - not its prototype of
  func_0024C7F0) after types.h and its function in place of `/* func_0024CA70: asm */` -> `3/3
  match`, `--data` exit 0. `tools/rodata_range.py --staging` on both: "its C functions use no
  .rodata - leave the rodata column empty" (D_00389CA0 stays an extern).
- `tools/loop_guards.py --unit tu_0024BF70` / `--unit tu_0024C7F0`: 0 guards each.

### For items 281 (and the real-build lane)

- **Item 281 Part B can promote both rows in full**, not tu_0024C7F0 with one C function:
  - `tu_0024BF70,c,0x24BF70-0x24C7F0,,,` and `tu_0024C7F0,c,0x24C7F0-0x24D360,,,`, in this
    order between `tu_0024A2C0,c,0x24A2C0-0x24A750,,,` and `tu_0024D360,c,0x24D360-0x24DAA0,,,`
    (tu_0024A750 has no row); rodata columns empty (D_00389CA0, 0x389CA0-0x389CB0, stays asm
    data reached through the extern - as batch 282 said).
  - Bodies: as the two assembled files above (the copies in func_0024C240.c /
    func_0024D1D0.c get the `//@` tag; the standalone func_0024BF70.c / func_0024C7F0.c are the
    same code with a header). func_0024BF70 and func_0024C7F0 are **static** (callers:
    func_0024C240 only / func_0024CA70 and func_0024D1D0 only - `tools/refs.py`; no asm caller)
    and must stay static and above their callers (func_0024C240 and func_0024D1D0 match only so).
  - Return types: func_0024BF70, func_0024C7F0, func_0024C240, func_0024CA70, func_0024D1D0 all
    return u16. `src/tu_00151020.c` declares func_0024C240 / func_0024CA70 / func_0024D1D0 as
    `int` (twice each, lines ~2217-2225): item 281's step on those declarations stands.
  - The five parked files then move out (they are the sources; nothing stays parked in these
    rows). One `t24b_lv` per row file (the new form: `lv += 11;` on the parameter).
- func_0024A750 (row tu_0024A750, 44.3%) has its own copy of t24b_lv in the old form: when it is
  worked on again, take the new form (its main miss is elsewhere - hoisted addresses, see its
  header).

### For the next review

- The front-end hoisting finding is new and general: where a loop's preheader holds a shift or
  another front-end-hoisted expression *before* a large constant the back end hoisted (the
  original has the constant first), the fix is to keep the front end from hoisting the
  expression (an assignment to the inline's parameter / a variable in the loop). Worth a line
  in `idioms.md` (above) and a check in `tools/regwhatif.py`'s verdict text: when the virtuals
  to move are preheader values and one of them is a front-end temporary, say so. The capture
  (`--keep DIR`) shows it directly: compare `000001-codegen_entry.pcode.txt` (front-end hoists
  are already before the loop) with `000004-after_loop_invariants.pcode.txt`.
- MWCC schedules before register allocation: an initialiser order sweep (`//%%perm` over the
  first block's loads, the locals assigned in the permuted order) is a cheap first try for a
  "graph differs" verdict whose two virtuals are both set in the first block.
- Item 281 Part B grows to two full rows (5 functions, 0x13F0 bytes) instead of one function.

## Part D

### Summary

**The item's list is empty**: no parked `[regs]` function calls a global function of its own
unit that `tools/static_scan.py` would allow to be static. Of the 26 parked `[regs]` files left
(`docs/parked_triage.md`; 002C04C0 of the 13 "graph differs" ones matched since batch 277), 15
call no function of their own unit; the same-unit callees of the other 11 are already `static`
(most of them since batch 177), still asm, or global because another unit calls them
(func_0019BD90 ← sc_ctrl func_00183A20; func_003003E0 / func_00300B40 ← tu_00332E20). So the
form "callee made static" could not be run as written (`NEEDS FABLE: yes - item wrong`).

What I did instead with the eight runs, the same lever (a same-unit callee's linkage), "graph
differs" ones first:

- **func_0018B130 (sc_ctrl, 0x80, 93.5%): MATCH with its callee func_0018ADD0 as a `static`
  function defined above** - tested with an empty static stub (one run, `stub MATCH 0 bad 31/31`).
  The callee is asm today, so no fix file: the real fix needs func_0018ADD0 **and its two
  callees func_0018AAF0 / func_0018AC90** as matching static C above it (none of the three
  writes v0; all three have parked files: 15.4%, 8.2%, 61.2%). regwhatif's verdict had named it
  exactly: "r49 needs v1, but v0 comes first ... in the original another value is live in v0
  there".
- Two standalone parked files compiled inside their real unit, where the callees are static C
  above (= the "callee static" run): func_001FCB90 (StgTexture, func_001FC070) and func_001EB700
  (StateConfig, four static callees) - both unchanged (92.2%, 98.6%).
- Five variants files with their static same-unit callees above made **global** (the idiom's
  reverse, `idioms.md` 162-163): func_002391A0, func_00231C50, func_00233120, func_00301530,
  func_001F1960 - every score unchanged.

Functions tried: 8; matched: 0 in the build (1 harness match that waits for three parked
callees). Tool calls: about 40.

### The list: parked `[regs]` files and their same-unit callees

`scratch_b290/d/scan.py` (described below) over `docs/parked_triage.md` and the output of
`tools/static_scan.py` (all units with parked files); "above" = lower address = defined earlier.

| function | unit | score | regwhatif (today) | same-unit callees |
|---|---|---:|---|---|
| func_002391A0 | tu_00236970 | 97.1% | graph differs: r114 one value, orig v0 / v1 (split web) | 00237A90, 00237EE0 static above; 002394F0 static below |
| func_0018B130 | sc_ctrl | 93.5% | graph differs: r49 needs v1, orig has another value live in v0 | 0018ADD0 **asm** above; 0018AEA0 static above |
| func_001FCB90 | StgTexture | 92.2% | graph differs: fixed a1 at +0x58, orig a0 | 001FC070 static above (the parked file is standalone: extern there) |
| func_001F1960 | MovieTelop | 66.7% | graph differs: r167 would need `at` | 001F16D0 static above |
| func_00231C50 | StatePreBattle | 96.5% | no single move or swap | 00231BD0 static above |
| func_00233120 | StatePreBattle | 94.6% | no single move or swap | 0022FAA0 static above |
| func_00301530 | tu_00300360 | 92.0% | no single move or swap | 00300C80, 00300F80 static above; 003003E0, 00300B40 global (other unit) |
| func_001EB700 | StateConfig | 98.6% | renumber r194 after r195 | 001EA670, 001EA7C0, 001EACF0, 001EADA0 static above (standalone file) |
| func_0019C3F0 | tu_0019BA20 | 99.0% | not colouring (order) | 0019BF30 static above; 0019BD90 global (sc_ctrl calls it) |
| func_00156AF0 | tu_00151020 | 99.6% | - | 00158D40 static below |
| func_00257A50 | tu_00257480 | 99.4% | (stack slots) | 00257480, 00257520, 00257590 static below |

No same-unit callee: func_0026A520, func_00309C20, func_00270910, func_00203690, func_0025D030,
func_001D34B0, func_002DD150, func_001B4B70 (the other eight "graph differs" ones), and
func_0030A990, func_001A7580, func_001A6FD0, func_001A3FA0, func_001E3290, func_00194F50,
func_0014DBB0.

### Per function (the eight runs)

| function | regwhatif | the run (one each) | result |
|---|---|---|---|
| func_0018B130 | graph differs (v0 live in the original) | a copy of `src/sc_ctrl.c` with func_0018ADD0's prototype (line 189) `static` and its `INCLUDE_ASM` line replaced by `static void func_0018ADD0(ScEnts *d, u32 n) { }`; the fragment as a `//== stub` version | **MATCH** (31/31); against the unchanged unit 93.5% |
| func_001FCB90 | graph differs | its body (and `full_if`) as a variants file against `src/StgTexture.c` (func_001FC070 static above) | 92.2%, the same miss (`lw a1, 0x88C` / ours a0) |
| func_001EB700 | renumber | its body as a variants file against `src/StateConfig.c` (cast `(CfgOpt *)&D_00582950` as the unit declares a CfgBlk) | 98.6%, the same miss (the two luis) |
| func_002391A0 | graph differs | func_00237A90 / func_00237EE0 global in a unit copy | 97.1%, unchanged |
| func_001F1960 | graph differs (`at`) | func_001F16D0 global | 66.7%, unchanged |
| func_00231C50 | no single move | func_00231BD0 global | 96.5%, unchanged |
| func_00233120 | no single move | func_0022FAA0 global | 94.6%, unchanged |
| func_00301530 | no single move | func_00300C80 / func_00300F80 global | 92.0%, unchanged |

Commands: `tools/dk.sh python3 tools/mwcc_try.py scratch_b290/d/src/<copy>.c --variants
<file> -I scratch_b290/d/inc --brief` (unit copies and `include/` copied at the start).
func_0019C3F0 (order, not colouring) was not run: linkage cannot move instructions.

### What the runs say (one line each, for `docs/guide/index.md`)

- *[regs] regwhatif "graph differs: rN needs v1, but v0 comes first ... in the original another
  value is live in v0" in a void function whose next call on that path goes to a same-unit asm
  function* -> that callee was a `static` C function defined above that never writes v0
  (`idioms.md` 142-169): test it with an **empty static stub** in a unit copy (one run); a
  MATCH means the callee (and its callees) must become matching static C first
  (func_0018B130 / func_0018ADD0).
- A static same-unit callee made global changed none of five "graph differs" / "no single
  move" callers, and two standalone parked files gave the same score inside their unit with
  the static callees above: for these misses linkage is not the lever.

### Header lines for the real-build lane (study mode does not commit `nonmatching/`)

- `nonmatching/sc_ctrl/func_0018B130.c`: "Batch 290 Part D: MATCH in the harness once
  func_0018ADD0 is a static function defined above (an empty static stub gives 31/31) - it
  waits for func_0018ADD0, func_0018AAF0 and func_0018AC90 as matching static C (none writes
  v0); regwhatif: graph differs, v0 live in the original."
- `nonmatching/StgTexture/func_001FCB90.c`: "Batch 290 Part D: the same 92.2% as a variants
  version against src/StgTexture.c (func_001FC070 static above) - not linkage."
- `nonmatching/StateConfig/func_001EB700.c`: "Batch 290 Part D: the same 98.6% inside
  src/StateConfig.c with its four static callees above - not linkage."
- `nonmatching/tu_00236970/func_002391A0.c`, `nonmatching/MovieTelop/func_001F1960.c`,
  `nonmatching/StatePreBattle/func_00231C50.c`, `nonmatching/StatePreBattle/func_00233120.c`,
  `nonmatching/tu_00300360/func_00301530.c`: "Batch 290 Part D: unchanged with the static
  same-unit callee(s) made global - not linkage."

### Tools (scratch, described here; not in `tools/`)

- `scratch_b290/d/scan.py`: for every `regs` row of `docs/parked_triage.md` with a parked file,
  the `jal` targets of its asm that belong to its own unit, each marked C-global / static / asm,
  `cand` when `tools/static_scan.py`'s output (saved to `scratch_b290/d/static_scan.txt`) lists
  it, a header that declares it, and how many other functions of the unit call it. Worth a
  `--callees` option of `tools/static_scan.py` (or of `tools/wall.py`) if the question comes back.

### For the next review

- Item wrong: the list of Part D is empty (above). Batch 177 made nearly every same-unit callee
  static already, so the static-callee lever is used up for C callees; what is left is the
  same-unit **asm** callee above a caller - the stub test finds those cheaply.
- A chain worth an item: func_0018AAF0 (0x1A0, parked 8.2%, structure), func_0018AC90 (0x140,
  61.2%) and func_0018ADD0 (0x60, 15.4% only because its callee is asm) as static C above
  func_0018B130 release four functions (0x3C0 bytes) of sc_ctrl at once; func_0018B130 is
  proven by the stub. The root is func_0018AAF0's structure (`nonmatching/sc_ctrl/func_0018AAF0.c`
  says what is missing).
- Study 292 (order / code classes) could run the same stub screen on parked files whose miss
  is a v0 / v1 temp next to a call of a same-unit asm function defined above.
