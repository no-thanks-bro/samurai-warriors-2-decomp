# Batch 259 (real build): promote the six files of batch 266 and six of batch 268

## Summary

Queue item 259, in the order of the main session's decisions (a commit after each promotion).
Work in progress - the totals follow at the end.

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
