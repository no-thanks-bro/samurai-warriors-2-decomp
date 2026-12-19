# Batch 259 (real build): promote the six files of batch 266 and six of batch 268

## Summary

Queue item 259, in the order of the main session's decisions (a commit after each promotion).

- **All twelve staging files promoted, each its own unit** (61 functions, every one that was C
  in staging): batch 266's tu_0015FB70 (4), tu_0015FE20 (5), tu_00164810 (8, two rows), tu_0016BB80
  (5), tu_0016E910 (1), tu_0018BC80 (13, five rows); batch 268's tu_001961E0 (5 of 6), tu_00196C20
  (1), tu_00196D40 (2), tu_001C5DE0 (9), tu_001DD9B0 (4), tu_001DE8B0 (4). Every promotion built
  with sha1 OK at the first try; no fallback was needed.
- Data from C: tu_00164810's and tu_001DE8B0's jump tables (`.rodata`), tu_0018BC80's `.sdata`
  template of `u8 c[3]`. All other data stays extern.
- Prototypes (step 2): a new `include/tu_0015FB70.h`; func_0016E910's float parameter in
  tu_00167600.c; func_001DE8F0's `u8` kind / size in four units - **which matched the parked
  func_0027BC30 (tu_0027B5C0, 92.0%) with no change of its own**; return types of
  func_0015FD50 / func_00164F30 / func_0018BC80 and func_0018BDE0's `u32` in the callers' local
  views.
- Step 3: **func_00221AA0 matched** (StgAmbient, 81.0%: the lead in its header - inlines that
  return the advanced packet pointer); func_002DD150's last two ideas tried (stays 94.5%, closed).
- **63 functions, 9,888 bytes; progress 70.978% -> 71.424%, C units 193 -> 205.** 13 commits, all
  `VERIFY PASS` and `PUSH: OK` at the first try. Timing of every commit: the table at the end
  (`tools/verify.sh` prints a `timing:` line per phase now).

## Promotion 1: tu_0015FB70 (character helpers on tu_00151020.c's types, 4 / 4)

- `config/units.csv`: `tu_0015FB70,c,0x15FB70-0x15FE20,,,` after tu_00151020 (its own row, as
  decided - not tu_00151020.c's tail). File-map row and the 4 tu_names were already
  `tu_0015FB70`. No data (`tools/rodata_range.py --staging`: no .rodata).
- configure + `tools/promote.py tu_0015FB70`: 4 / 4, `--data` clean, no `LABELS:`.
- Linkage: `tools/static_scan.py tu_0015FB70` (staging file deleted first): no candidate - all
  four are used outside (tu_00167600, MotionManager, tu_001F2180).
- Prototypes (step 2; baseline `tools/harness_all.py` 194 units bad 0, `tools/check_parked.sh`
  241 OK / MATCH 2): **new `include/tu_0015FB70.h`** with the definitions' types
  `void func_0015FB70(Chara *o, u16 id)` and `void func_0015FB90(Chara *o, Chara *p)`;
  tu_00167600.c, tu_0024DFE0.c and tu_0031EF00.c dropped their local `(Chara *o, int k)` copies
  and include it (every call passes a constant: same code), the unit includes it too, and the
  parked `nonmatching/tu_0024DFE0/func_0024E240.c` dropped its `int` copy (it would conflict).
  tu_001F2180.c keeps its `(T1F2Chr *c, int k)` view (a differing struct view stays local).
  func_0015FD50: MotionManager.c's local view is `int func_0015FD50(void *p, void *q, u8 k)` now
  (the definition returns 0 / 1; the void * views of the motion set stay local, like
  func_0015FD30's). `tools/harness_all.py` 194 units bad 0, `tools/check_parked.sh` identical.

## Promotion 2: tu_0015FE20 (a small game state: init / exit / update, 5 / 5)

- `config/units.csv`: `tu_0015FE20,c,0x15FE20-0x15FFD0,,,` between tu_0015FB70 and tu_0015FFD0.
  File-map row and the 5 tu_names were already `tu_0015FE20`. No data.
- configure + `tools/promote.py tu_0015FE20`: 5 / 5, `--data` clean, no `LABELS:`.
- Linkage: **all five static** - `tools/static_scan.py` listed all five, and the entries reach
  their state table the way StateInitialize.c's / tu_0015FFD0's do: the table in `.rodata`
  0x374300 holds them as raw words with no symbol (0x3746D0-0x3746E0: 0x15FF30, 0x15FFB0,
  0x15FE40, 0x15FE30, 0x15FE20), so a static entry needs no relocation. `tools/make_static.py`,
  still 5 / 5. The mode inlines t15e_mode_req / t15e_mode_step stay local copies of
  tu_0015FFD0.c's tt_mode_req / tt_mode_step (no decision asked for a shared header).
- `tools/verify.sh` prints a `timing:` line now (configure / ninja / progress + units / total
  seconds, report only) - for the timing table at the end.

## Promotion 3: tu_00164810 (the character model set-up, the rows tu_00164810 + tu_00164C10, 8 / 8)

- Two rows as one unit, as decided (not joined to tu_001652F0.c now). `config/file_map.csv`:
  the two `.text` rows are one row `tu_00164810` 0x164810-0x1652F0 ("joined by hand in batch
  259", evidence in the row), the `.rodata` row 0x376EB0-0x376ED0 is named `tu_00164810` (was
  tu_00164C10); `config/functions.csv`: the four tu_names of the second row are `tu_00164810`.
- `tools/rodata_range.py --staging` after the renaming: `rodata 0x376EB0-0x376ED0`
  (jtbl_00376EB0, func_00164CD0's switch, emitted by the C); D_00376E80 (0x376E80-0x376EB0, the
  records' ten defaults) stays an extern - an asm `.rodata` chunk before the unit's range.
  `config/units.csv`: `tu_00164810,c,0x164810-0x1652F0,0x376EB0-0x376ED0,,` after tu_00161620.
- configure + `tools/promote.py tu_00164810`: 8 / 8, `data OK .rodata size 0x1c @ 0x376eb0`, no
  `LABELS:`.
- Linkage: `tools/static_scan.py`: func_00164C10 / func_00164C70 (the model pools, only
  func_00164F30 calls them) - **static** with `tools/make_static.py`, still 8 / 8. The other six
  are used outside (MotionManager, tu_00151020, tu_001652F0, tu_00161620, tu_001BF8E0).
- Prototypes (step 2): func_00164F30 is `int (T165Ch *o, int k)` (returns 0 / 1); the callers'
  local views tu_00161620.c, tu_001BF8E0.c, tu_0024DFE0.c and the parked
  `nonmatching/tu_0024DFE0/func_0024E240.c` return `int` now and keep their `Chara *` (the
  definition's T165Ch is a private view union over Chara: a differing struct view stays local).
  func_00164810 / 0x164850 / 0x164B20 / 0x164B50: the callers' `Chara *` views stay local (the
  same pointer); their "(asm)" comments are gone. `tools/harness_all.py` 196 units bad 0,
  `tools/check_parked.sh` identical (241 OK / MATCH 2).

## Promotion 4: tu_0016BB80 (five small character helpers, 5 / 5)

- `config/units.csv`: `tu_0016BB80,c,0x16BB80-0x16BDA0,,,` between tu_0016B970 and Weapon. File-map
  row and tu_names were already `tu_0016BB80`. No data.
- configure + `tools/promote.py tu_0016BB80`: 5 / 5, `--data` clean, no `LABELS:`;
  func_0016BBE0 keeps its sweep pragma (`opt_dead_assignments off`, push / pop), as decided.
- Linkage: all global (`tools/static_scan.py`: no candidate - SeManager, StateBattle, tu_001D34B0,
  tu_0020A1F0, tu_00151020, tu_00167600, tu_001D5740 call them). The callers' prototypes agree
  with the definitions (batch 266's list): nothing to change.

## Promotion 5: tu_0016E910 (start a blade trail, 1 / 1)

- `config/units.csv`: `tu_0016E910,c,0x16E910-0x16E9E0,,,` between Weapon and tu_0016E9E0 (not
  tu_0016E9E0.c's head now, as decided). File-map row and tu_name were already `tu_0016E910`.
  No data.
- configure + `tools/promote.py tu_0016E910`: 1 / 1, `--data` clean. Global (tu_00167600 calls
  it; `tools/static_scan.py`: no candidate).
- Prototype (step 2, the test held): **tu_00167600.c's view takes the float now** -
  `int func_0016E910(T167Rec *r, int side, f32 f)` and its one call `func_0016E910(r, side, f)`
  passes func_00167600's own `f` (the same $f12 the old two-argument call left there): MATCH,
  the unit 28 / 28, its two parked files unchanged (71.3% / 84.8%). The definition's `u8 side`
  does not carry over: with `u8 side` at the caller func_00167600 falls to 73.9% (an `andi` for
  the int it passes), so the caller keeps `int side` (and its T167Rec view).

## Promotion 6: tu_0018BC80 (sc_ctrl.c's unit groups and flag pairs, five rows as one unit, 13 / 13)

- Five rows as one unit, as decided (not sc_ctrl.c's tail now). `config/file_map.csv`: the five
  `.text` rows (tu_0018BC80, tu_0018BDA0, tu_0018C1A0, tu_0018C230, tu_0018C2C0) are one row
  `tu_0018BC80` 0x18BC80-0x18C480 ("joined by hand in batch 259", evidence in the row); the
  `.rodata` rows 0x377280-0x3772A0 / 0x3772A0-0x377320 and the `.sdata` row 0x39BF88-0x39BF90
  are named `tu_0018BC80`; `config/functions.csv`: the twelve tu_names of the other four rows
  are `tu_0018BC80`. configure: 412 objects (four asm text units fewer).
- Data: `.sdata` **0x39BF88-0x39BF90 from C** - MWCC's own template of func_0018BDE0's local
  `u8 c[3] = {3, 1, 4}` (`data OK .sdata size 0x3 @ 0x39bf88`); the five pad bytes up to
  tu_0019AD10's `.sdata` come out right (sha1 OK - checked with a `ninja` before the commit,
  since a 3-byte section before another unit's could have moved it). `.rodata` empty: the
  formats D_00377280 / 88 / 90 and D_003772A0 stay externs (`tools/rodata_range.py`: declared
  extern - asm chunks before / after); the direction table D_003772B0 has users in four units.
  `config/units.csv`: `tu_0018BC80,c,0x18BC80-0x18C480,,,0x39BF88-0x39BF90` between sc_ctrl and
  tu_0018C480.
- configure + `tools/promote.py tu_0018BC80`: 13 / 13, no `LABELS:`; func_0018C280 keeps its
  sweep pragma (`opt_propagation off`), as decided.
- Linkage: `tools/static_scan.py` listed func_0018BDA0 and func_0018C230. **func_0018C230
  static** (func_0018C280 still matches). **func_0018BDA0 stays global**: static, its caller
  func_0018BDE0 falls to 66.7% (84 bad) - said at its prototype in the file.
- Prototypes (step 2, the test held for both): sc_ctrl.c's view is `void func_0018BDE0(u32 a,
  int *b)` (the definition's type; same code, sc_ctrl.c 118 / 118); ScenePreBattle.c's view
  `void func_0018BC80(PbGrp *g, u32 i, int *idx, void *pos)` (the definition returns nothing;
  its PbGrp view stays local; 46 / 46). `tools/check_parked.sh` on nonmatching/sc_ctrl and
  nonmatching/ScenePreBattle (15 files, among them func_002CF4C0, the only user): unchanged. No
  shared header: the group type differs (T18Grp here, PbGrp in ScenePreBattle.c) and
  sc_ctrl.c's other eight declarations agree already.

## Promotion 7: tu_001961E0 (Stage.c's scratchpad stage blocks, 5 / 6)

- `config/units.csv`: `tu_001961E0,c,0x1961E0-0x196C20,,,` between Stage and tu_00196E60 (its own
  row - not Stage.c's tail now, as decided). File-map row and tu_names were already
  `tu_001961E0`. No data.
- configure + `tools/promote.py tu_001961E0`: 5 C, func_00196450 (0x640, not attempted)
  `INCLUDE_ASM`; `--data` clean, no `LABELS:`.
- Linkage: `tools/static_scan.py` listed func_001961E0 and func_00196390. **func_001961E0
  static** (only func_00196AA0 calls it; still 5 / 5). **func_00196390 stays global**: the asm
  func_00196450 of this unit calls it three times (`jal func_00196390`) - an asm caller needs the
  global name (the rule item 269 states for tu_0034B300). Stage.c's prototypes agree.

## Promotion 8: tu_00196C20 (the stage's three scratchpad words, 1 / 1)

- `config/units.csv`: `tu_00196C20,c,0x196C20-0x196D40,,,` after tu_001961E0 (its own row, as
  decided). File-map row and tu_name were already `tu_00196C20`. No data.
- configure + `tools/promote.py tu_00196C20`: 1 / 1, `--data` clean. Global (Stage.c calls it;
  its `void func_00196C20(u32 a, u32 b, u32 c)` is the definition's type).

## Promotion 9: tu_00196D40 (a box's corners through VU0, 2 / 2)

- `config/units.csv`: `tu_00196D40,c,0x196D40-0x196E60,,,` after tu_00196C20 (its own row, not
  tu_00196E60.c's head now). File-map row and tu_names were already `tu_00196D40`. No data.
- configure + `tools/promote.py tu_00196D40`: 2 / 2, `--data` clean.
- Linkage: `tools/static_scan.py` listed func_00196D40 (only func_00196DB0 calls it), but
  **static, func_00196DB0 falls to 57.1%** (20 bad, 37 instructions for 42 - MWCC inlines it):
  global, said in its comment. func_00196DB0 global (StgTexture.c). StgTexture.c's view
  `void func_00196DB0(StBox *d, Obj70 *o, void *s)` stays local (the definition has `void *`
  for all three: a differing struct view stays local).

## Promotion 10: tu_001C5DE0 (the motion record accessors, 9 / 9)

- `config/units.csv`: `tu_001C5DE0,c,0x1C5DE0-0x1C5F00,,,` between ModelManager and StateDemo (its
  own row, not ModelManager.c's tail now). File-map row and tu_names were already
  `tu_001C5DE0`. Its `.data` row 0x364790-0x364A80 (D_00364790) stays extern, as decided.
- configure + `tools/promote.py tu_001C5DE0`: 9 / 9, `--data` clean. All global
  (`tools/static_scan.py`: no candidate - MotionManager, StateBattle and five more units call
  them); the callers' prototypes agree (batch 268's list).

## Promotion 11: tu_001DD9B0 (save / load / clear of the group pool, 4 / 4)

- `config/units.csv`: `tu_001DD9B0,c,0x1DD9B0-0x1DDC50,,,` between tu_001DB650 and tu_001DDC50 (its
  own row, not tu_001DB650.c's tail now). File-map row and tu_names were already
  `tu_001DD9B0`. No data.
- configure + `tools/promote.py tu_001DD9B0`: 4 / 4, `--data` clean. All global (tu_001BF8E0
  calls all four; `tools/static_scan.py`: no candidate); tu_001BF8E0.c's four declarations
  agree.

## Promotion 12: tu_001DE8B0 (the event end and the event script's argument readers, 4 / 4)

- `config/units.csv`: `tu_001DE8B0,c,0x1DE8B0-0x1DEA00,0x37AF20-0x37AF50,,` between tu_001DDC50 and
  tu_001DEA00 (one row of four, not split, as decided). File-map rows and tu_names were already
  `tu_001DE8B0`. `.rodata` from C: jtbl_0037AF20 (func_001DE8F0's switch; `tools/rodata_range.py`:
  every user is this unit) - `data OK .rodata size 0x24 @ 0x37af20`.
- configure + `tools/promote.py tu_001DE8B0`: 4 / 4, no `LABELS:`. All global
  (`tools/static_scan.py`: no candidate - StateBattle, tu_001DEA00, im_manager, tu_001E2F60 call
  them).
- Prototypes (step 2, the test held in all four units): **func_001DE8F0's kind / size are `u8`
  now** in im_manager.c, tu_001DEA00.c, tu_001E2F60.c and tu_0027B5C0.c (was `int a, int b`):
  im_manager 80 / 80, tu_001DEA00 80 / 80, tu_001E2F60 62 / 62, tu_0027B5C0 20 / 20 (then
  21 / 21, below). types.h's `f32 func_001DE990(u8 *cmd)`, tu_001DEA00.c's `int
  func_001DE9D0(int n)` and StateBattle.c's `void func_001DE8B0(void)` agree already.
- **A parked function matched by this alone: func_0027BC30** (tu_0027B5C0, the event command
  "the listener mode", parked by batch 220 at 92.0% - "the listener record in a3, not a2").
  `tools/check_parked.sh` on the four units' parked files printed `OK MATCH` for it right after
  the u8 change: with `u8 a, u8 b` the caller no longer keeps the kind byte's register busy, and
  the record pointer gets a2 as in the original. Its best version went into
  `src/tu_0027B5C0.c` with `tools/apply_variant.py` (unchanged C, a short comment in place of
  the parked header); `nonmatching/tu_0027B5C0/func_0027BC30.c` removed; the unit is complete
  (21 / 21). The other twelve parked files of the four units: unchanged.

## Part 13 (step 3, as budget allowed): func_00221AA0 matched, func_002DD150 closed

- **func_00221AA0** (StgAmbient, the fog colour packet; parked by batch 255 at 81.0%):
  **MATCH** in one variants run (5 forms) with the lead its header named - the word groups
  through inlines that return the advanced pointer, tu_00221B50.c's t221_w4 / t221_w2 form:
  `p = sa_w4(p, 0x10000002, 0, 0x11000000, 0x50000002); p = sa_d2(p, tag, 0xE); p = sa_d2(p,
  col, 0x3D); SPR(u32 *, 0x158) = p;` (`sa_d2` stores a u64 pair and returns `p + 4`). Four of
  the five forms match (u32 or u64 inline chain, a separate pointer, the colour in a local); the
  three calls nested in one expression give 61.9%. The body and the two inlines went into
  `src/StgAmbient.c` with `tools/apply_variant.py`; `nonmatching/StgAmbient/func_00221AA0.c`
  removed; StgAmbient 21 / 21 with `layout .rodata OK 2 items`, its other two parked files
  unchanged (99.6% / 96.2%). Idiom in guide section 6 (the batch 266 / 268 block).
- **func_002DD150** (tu_002DC670, 94.5%): one run of the two ideas batch 255 left - the
  decrement in place (`h[1]--` 86.2%, `e->f82 = e->f82 - 1` 86.8%) and the first MIN through a
  local (s16 / int / two definitions: 78.9%, the second MIN folds away); x with two definitions
  stays 94.5%. No lead left - written into its header.

## Totals

- **63 functions** to matching C (4374 -> 4437; 1,572,248 -> 1,582,136 bytes), progress
  **70.978% -> 71.424%**, C units 193 -> 205 (twelve promotions). 13 commits (+ this notes
  commit), every one `VERIFY PASS` and `PUSH: OK` at the first try; sha1 OK throughout.
- Parked: none new. func_00196450 (0x640, tu_001961E0) stays asm, not attempted (item 261 step
  3). Parked files removed because they match: nonmatching/tu_0027B5C0/func_0027BC30.c,
  nonmatching/StgAmbient/func_00221AA0.c. tu_0027B5C0 is complete (21 / 21).
- Linkage: static func_0015FE20 / 0x15FE30 / 0x15FE40 / 0x15FF30 / 0x15FFB0 (state entries),
  func_00164C10 / 0x164C70, func_0018C230, func_001961E0; kept global with the reason at the
  definition: func_0018BDA0 (static: func_0018BDE0 66.7%), func_00196D40 (static: func_00196DB0
  57.1%), func_00196390 (called by the asm func_00196450 of its unit).

## Timing (what the user asked about)

Every promotion timed from my first edit of `config/units.csv` to the commit script's `RESULT:`
line ("promotion"), and the commit script alone ("commit"; its full `tools/verify.sh` - configure,
ninja, sha1, progress, every unit - then commit and push). The `timing:` line of `tools/verify.sh`
(new in part 2) splits the verify. No other agent ran during this batch.

| part | unit | promotion s | commit s | verify: configure / ninja / units s |
|---|---|---|---|---|
| 1 | tu_0015FB70 (+ new header) | - | 335 | (no timing line yet) |
| 2 | tu_0015FE20 | 378 | 239 | 76 / 113 / 42 |
| 3 | tu_00164810 (rows joined, prototypes) | 523 | 249 | 83 / 113 / 43 |
| 4 | tu_0016BB80 | 348 | 235 | 74 / 113 / 40 |
| 5 | tu_0016E910 (caller prototype) | 337 | 232 | 73 / 114 / 36 |
| 6 | tu_0018BC80 (own `ninja` first, 108 s) | 427 | 152 | 67 / 41 / 36 |
| 7 | tu_001961E0 | 362 | 249 | 77 / 122 / 39 |
| 8 | tu_00196C20 | 430 | 334 | 151 / 134 / 37 |
| 9 | tu_00196D40 | 448 | 261 | 86 / 123 / 39 |
| 10 | tu_001C5DE0 | 404 | 258 | 86 / 124 / 36 |
| 11 | tu_001DD9B0 | 391 | 252 | 83 / 124 / 37 |
| 12 | tu_001DE8B0 (four callers, a parked match) | 431 | 212 | 67 / 105 / 33 |
| 13 | func_00221AA0 (no new unit) | 141 | 141 | 62 / 38 / 33 |

What the numbers say:
- **A promotion costs about 6-7 minutes of wall time** (337-523 s, mean about 410 s), of which
  the commit is about 4 minutes (212-261 s; 334 s once when configure took 151 s). The batch ran
  from the first commit (17:39 UTC) to part 12 (18:57) - about 78 minutes for twelve units.
- **The commit's 2.6 minutes in batch 255 did not include the build.** Batch 255's agent ran
  its own `ninja` (2-3 minutes) before each commit, so the commit's ninja had almost nothing to
  do. This batch left the build to the commit (one build instead of two), so its commits read
  about 4 minutes but its promotions are not slower - part 6, done batch 255's way, took 108 s of
  own ninja + 152 s of commit.
- **Where the time goes**: every `config/units.csv` change makes configure re-split the binary
  and ninja rebuild nearly every object (313 of 315 steps): about 105-125 s of ninja, paid once
  per promotion. configure itself takes 62-151 s and runs twice per promotion (once for
  `tools/promote.py`'s skeleton, once in the verify). The unit check (`tools/harness_all.py`)
  is 33-43 s; commit + push about 8 s. A commit that adds no unit (part 13) takes 133-141 s.
- configure got slower in the second half (my own runs: about 80 s for parts 1-7, 112-125 s for
  parts 9-12; the verify's 151 s in part 8) - nothing else ran, so probably the machine / Docker
  disk; worth watching.
- No failure, no retry, no push trouble, no result that differed from my own checks.

## What remains

- From this item: func_00196450 (tu_001961E0, 0x640, untried - item 261 step 3).
- Items 251-255 leftovers: func_001D37B0 (the giant, asm), func_0033B6D0 57.3%, func_001D34B0
  95.1%, func_0033A640 69.0% (standalone), func_0017CFA0 66.7%, func_00211A80 84.4% (VU0),
  func_00150080 91.5% (scheduling only; its "one local u32 *" idea does not fit - the original
  reloads the scratchpad pointer for every word); untried relatives SceneTitle 0x29E680 /
  0x29F470, PartsSugo6 0x299650, tu_0027C110 0x287030, cmnparts 0x1B04F0. func_002DD150 94.5%
  has no lead left.
- Join candidates (not done, as decided): the batch 266 / 268 rows' notes list them (tu_0015FB70
  -> tu_00151020.c, tu_00164810 -> tu_001652F0.c, tu_0016E910 -> tu_0016E9E0.c, tu_0018BC80 ->
  sc_ctrl.c, tu_001961E0 / tu_00196C20 -> Stage.c, tu_001C5DE0 -> ModelManager.c, tu_001DD9B0 ->
  tu_001DB650.c, tu_001DE8B0 split).

## For the next review

- **Grouped promotion (the user's question): the measured cost per promotion is about 410 s,
  and about 330 s of it is fixed cost that does not depend on the unit** (two configures about
  80 s each, the full rebuild about 115 s, the unit check about 38 s, the push). Promoting the
  files of one item in one go (one units.csv edit, one configure, promote.py per file, one
  verify, one commit) would pay that once: roughly 90 s configure + 30-60 s per file + about
  250 s verify. For twelve files that is about 15 minutes instead of the 78 measured here.
  What it costs: one commit per group instead of per unit (a failed verify then has to be
  traced to a unit - the sha1 FAIL line names the first differing symbol, and the per-unit
  `mwcc_try --data` checks run before the commit as now). The result is the same build either
  way (the sha1 gate is the same).
- **A cheap sweep worth a study**: func_001DE8F0's `u8` parameters matched a parked caller
  (func_0027BC30, 92.0%) with no change of its own. Parked functions whose miss is "a value in
  the wrong argument / temp register around a call" may have the same cause - a callee
  prototype wider than its definition. A tool pass: for every C definition with `u8` / `u16` /
  `s16` parameters, list the units whose local prototype says `int`, change them, and run
  `tools/check_parked.sh` (the score changes show which parked functions it touches).
- Two promotions found callees that `tools/static_scan.py` lists but that must stay global
  (MWCC inlines them when static and the caller stops matching): the scan is right about the
  linkage but cannot see this - the brief's "keep only if the unit still matches" rule caught
  both.
