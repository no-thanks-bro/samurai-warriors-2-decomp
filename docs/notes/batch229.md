# Batch 229 (real build): promote the units of batch 230, then the giants of tu_00278E50 / tu_0034D1E0

## Summary

- **Part 1: batch 230's four staging files promoted** as the main session decided under item
  229: tu_00277F50 (16 functions, the row tu_00278980 joined), tu_003524F0 (6, the row
  tu_00352660 joined), tu_00352680 (6), tu_00352ED0 (11) - **39 functions C, nothing parked**,
  sha1 OK at the first build of the direct promotion (no separate join build was needed).
  Progress 62.975% -> 63.447% (3772 -> 3811 functions, 134 -> 138 C units).
- Prototypes: Stage.c took the definitions' `u8 *func_003525B0(int k)` and `u8 *func_00193CD0(u8
  *p)` (66/66 still MATCH, every parked score unchanged); new `include/tu_003524F0.h` (five
  prototypes, twelve units include it); func_00193CD0 into Stage.h, func_00197690 / func_00197790
  into tu_00196E60.h.
- **Part 3: tu_00278E50's two giants** - func_0027A620 (0xF30) **MATCH** in 3 runs from
  StateShop.c's twin (progress 63.622%, 3812 functions); func_00278FD0 (0x1470) stamped from it,
  **99.4%** after the 12-run cap (8 bad lines: one register swap in case 3) - **parked**.
  tu_0034D1E0's func_0034D1E0 / func_00351000 not started (budget; see "What remains").
- Guide: section 6 got the four units' idioms (part 1) and a tu_00278E50 block (range test kept
  as two compares, stg_cur after a record store, a switch default before the load, the
  stage-row search inline, induction register order, jump table order); section 4's
  SceneStageSel.h row.

## Part 1: the promotions

### Config

- `config/units.csv`:
  - after tu_002691D0: `tu_00277F50,c,0x277F50-0x278E50,0x38C0B0-0x38C150,,`
  - after tu_0034D1E0: `tu_003524F0,c,0x3524F0-0x352680,0x39A270-0x39A2D0,,`,
    `tu_00352680,c,0x352680-0x352ED0,,,`, `tu_00352ED0,c,0x352ED0-0x353EC0,0x39B5A0-0x39B5C0,,`
- `config/file_map.csv`:
  - `.text`: tu_00278980 joined into tu_00277F50 (0x277F50-0x278E50, 16 funcs) and tu_00352660
    into tu_003524F0 (0x3524F0-0x352680, 6 funcs), evidence text "joined by hand in batch 229"
    pointing at `docs/notes/batch230.md`.
  - `.bss`: tu_0034D1E0's row ends at 0x5F4200; tu_003524F0's row is 0x5F4200-0x614230 (the
    save block; it started at the `D_005F4204` label before).
  - `.data`: tu_00352680's row ends at 0x36FF30; the new row `unknown_0036FF30`
    0x36FF30-0x36FF90 (D_0036FF30, used only by Field.c / MiniMap.c).
- `config/functions.csv`: tu_name of func_00278980 / 0x278A30 / 0x278BB0 -> tu_00277F50,
  func_00352660 -> tu_003524F0.

### Build

- One configure run wrote the four skeletons; `tools/promote.py <Unit>` for each (16 / 6 / 6 /
  11 functions, all C, no placeholders); the four staging files deleted (no parked directories
  existed).
- `mwcc_try.py src/<Unit>.c --data`: 16/16, 6/6, 6/6, 11/11 MATCH, data OK (the jump tables of
  func_00278750 at 0x38C0B0 and func_00353130 at 0x39B5A0, the writer tables D_0039A270 /
  D_0039A2A0).
- ninja: **sha1 OK at the first build**; progress 63.447% (3811 functions).
- `tools/static_scan.py`: func_00278A30 (tu_00277F50) and func_003524F0 (tu_003524F0) made
  static with `tools/make_static.py` - both units still all MATCH; the other two units had no
  candidates (their one-caller functions were static in the staging files already).

### Prototypes (main-session decision under item 229)

- `src/Stage.c`: `int func_003525B0(int)` -> `u8 *func_003525B0(int k)`; `void
  func_00193CD0(void) { func_00197690(); }` -> `u8 *func_00193CD0(u8 *p) { return
  func_00197690(p); }` (the writer of the save table); its local `void func_00197690(void)` /
  `void func_00197790(int)` became the definitions' `u8 *(u8 *p)`. Stage.c 66/66 MATCH, data OK;
  every parked score unchanged (the six Stage parked files are standalone with their own copies).
  **Both kept.**
- `include/tu_003524F0.h` (new): `func_00352580`, `u8 *func_003525B0(int k)`, `func_003525E0`,
  `func_00352620`, `func_00352660` (moved out of `include/types.h`). Included by the owner and
  by Field.c, ItemModel.c, ObjAction.c, SceneTitle.c, Stage.c, sc_ctrl.c, tu_001BF8E0.c,
  tu_0024EDC0.c (func_003525B0), saveload.c (0x352580 / 25E0 / 2620), StateConfig.c and
  StatePostBattle.c (0x352660); each dropped its local copy.
- `include/Stage.h`: `u8 *func_00193CD0(u8 *p)` (tu_003524F0.c includes Stage.h and dropped its
  local copy). `include/tu_00196E60.h`: `u8 *func_00197690(u8 *p)` / `u8 *func_00197790(u8 *p)`
  (Stage.c dropped its copies; the header's "Not in it" note updated).
- Not moved (each local copy already has the definition's type): tu_00277F50's functions in
  tu_001D5740.c, tu_00258A10.c, tu_00151020.c, tu_0016B6D0.c (and `int func_00277F70(Chara *)`
  in types.h); func_00278750 stays local in tu_0020ABD0.c / tu_002413E0.c / tu_002F5C40.c (each
  passes its own view of the battle entry: T20AE / T241E / T2F5E); tu_00352680's func_00352B50 /
  2BB0 / 2E70 (effect.c, ItemModel.c, tu_00167600.c, tu_001D5740.c) and tu_00352ED0's
  func_00353130 / func_00353CC0 (tu_0024EDC0.c, Stage.c) agree with the definitions - headers for
  them are a later clean-up.
- `tools/harness_all.py`: units 138, bad 0. `tools/check_parked.sh`: 210 files, 210 OK, every
  score as in its header (the two Stage standalone MATCHes and im_manager's headerless 90.4% as
  before).

### Guide

- §6: batch 230's idioms 1, 2, 4, 5, 6 (one entry each, "tu_00277F50, tu_003524F0, ...").
- §4 headers table: the new `include/tu_003524F0.h` row; Stage.h and tu_00196E60.h rows updated.

## Part 2: file-map chores

- `unknown_0039A2D0` (.rodata 0x39A2D0-0x39B568): the notes of 226 / 228 / 230 give no new
  evidence on its owners - left as it is.
- `.bss` 0x5BE0E0-0x5BE120 (tu_00260250, low): batch 230 confirms only that tu_00352680's
  func_00352740 reads D_005BE0E0 / D_005BE100 as another unit's objects (its own `.bss` is
  0x614230) - the row's evidence text says that already; left as it is.

## Part 3: the giants

### tu_00278E50 func_0027A620 (0xF30, state 4's step) - MATCH in 3 runs

- Twin search first: StateShop.c's func_002DD770 (state 5's step) has the same head (the four
  pad reads, the ready / D_004E5723 tests) and the same character-choice phases (its cases 0-3
  are this function's 0-4 with other phase numbers). The draft = m2c's control flow written in
  StateShop's forms (`GS->chara[i + 1].pad0[2]`, `u8 s = ...` around the cursor moves, the
  mode-block inlines, the sound macro) -> **89.9% at the first run**.
- Run 2 (48 versions): the mode word read back through the member `D_004DEAB0.f4310` after
  `stg_cur()` (types.h's note: a second symbol, so MWCC loads it again - the original's reload)
  and case 11's ready test with the byte read twice (StateShop.c's sh_ready form; types.h's
  ready_4E5BCE() adds an `andi`) -> 96.5%.
- Run 3 (18 versions): **`if (D_005C1CDA[0] == 1 || *(u8 *)D_005C1CDA == 2)`** - one spelling for
  both sides is fused into the range test `addiu -1; sltiu 2`; two spellings of the same byte
  keep the original's `beq 1; bne 2` with one load (a switch gave `beq 2; beq 1; b`); and
  `D_004E2F70[0] = (D_004E2F70[0] | 2) & ~1;` written **before** the stores of D_005C1CDA /
  D_005C1CDB (its `lw` comes first; a local read first did not move it) -> **MATCH**, `--data`
  OK (its jump table 0x38C2A0 now from C; the unit's range 0x38C260-0x38C320 already covered it).
- Prototypes: SceneStageSel.h got the nine SceneStageSel functions it calls (func_002B4FB0 ..
  func_002B6C90, the definitions' types), SceneCharaSel.h `func_002AD950(int k)`.
  `tools/harness_all.py` clean; the parked files of SceneStageSel / SceneCharaSel / StateShop
  unchanged.

### tu_00278E50 func_00278FD0 (0x1470, state 3's step) - 99.4%, parked after 12 runs

- Stamped from func_0027A620 (cases 0-2, 6, 7, 12 are its cases 0-2, 4, 5, 11), plus: case 3's
  loop over the 0x18 stage rows (row k's last id found in the row by the t1bf_find search, the
  record f2548[k] state 3 -> 4, GameState+0x2158 + id * 12 = 2, a character map switch), case 8
  (difficulty cursor), case 11 (stage list: the chosen id's record 3 then 2, the stage info
  byte, func_002B5120() into f2548[D_004E2DC4][2]) and case 13 (func_0022AF20 with the row's
  byte [0xD] or [j + 7]). New prototypes, local to the attempt: `u8 func_002B5120(void)`
  (SceneStageSel.c's definition) and `void func_0022AF20(int k)` (asm, `sb a0` to D_0039C684).
- Run 1 86.3%; run 2 (288 versions) 88.7%; run 3 (96) 89.1%; run 4 (32) 90.4% (case 3's `int id
  = T278_TBL->st[k].last;` first in the loop body: the order of the three induction registers);
  run 5 (60) **98.7%** (case 11's stg_cur() through the member D_004DEAB0.f4310 - the record
  store before it may alias it - and its mode test through D_004E2DC0; case 13's search as an
  inline that calls stg_cur() itself, `t278_pos(D_004E2DC4[0])`); run 6 99.1% (case 13's row
  pointer before the id); runs 7-9 no change; run 10 (pragma_variants --set core, 26) 99.4%
  (case 6's `t = 0;` before the load of k); runs 11-12 no change.
- Residue: case 3's `G278->r2150[T278_TBL->st[k].last].f8 = 2` - the original has k * 14 / the
  id in a2 and the constant 2 in a1 (case 2 of the following switch copies it); ours swaps them.
  Tried without a change: the store through inlines (value first / last, int / u8), through a
  pointer to the byte or the record, a flat byte index, `(T278_TBL->st + k)->last`, the f1
  update through a pointer, four declaration orders of c / id / n; worse: the id local for the
  store (95.8%), `c = 0` earlier (94%), D_0039C6F4 = 4 after the f1 update (96.0%).
- Parked: `nonmatching/tu_00278E50/func_00278FD0.c` (a --variants file against
  src/tu_00278E50.c; `tools/check_parked.sh nonmatching/tu_00278E50`: OK 99.4%). To make it C
  once it matches: tu_00278E50's .rodata row in config/units.csv must start at 0x38C150 (its
  jump tables 0x38C150 = case 6's stage switch, 0x38C1C0 = case 3's character switch, 0x38C220
  = the main switch - reverse source order).

### tu_0034D1E0 - not started

- func_0034D1E0 (0xD10): one switch of constant stores into the interpolators W.lerp[] (absolute
  `lui` / `%lo` per store) - a scheduling puzzle like SceneTitle's phase set-ups (st_lerp_*
  inlines). Its jump table is **jtbl_00399F50**, below the unit's C .rodata range 0x39A190: making
  it C needs the range to start at 0x399F50, i.e. the asm data between (the "%d" string, the
  tables D_00399FC0, D_0039A000 .. D_0039A14C that StateTreasures.c and the asm func_0034FF80
  read) defined in C first.
- func_00351000 (0xC30): no jump table; three loops over the 0x36 treasure cards (8 a row,
  x + (i % 8) * 0x1E, y + (i / 8) * 0x24) with the texture-handle calls func_001072C0 /
  func_00104B00 / func_00104E20 / func_00107000, func_0034E670 / func_00313740 per card, the
  owned bits of 0x2DEE, then a GS packet part (func_00105730 / func_001056F0 and the T34D_Y
  scaling) - like func_0034FF80 (parked 98.0%) and the C func_00351E80. m2c draft only.

## What remains

- func_00278FD0 99.4% (above): one register swap; a fresh look at case 3's store / the switch
  that follows it.
- tu_0034D1E0: func_00351000 (start from func_0034FF80's parked forms: the const table, `i *
  step`), func_0034D1E0 (needs the .rodata decision above first).
- The leftovers of items 225 / 227 were not reached.

## For the next review

- func_00278FD0: 0x1470 bytes at 99.4% - worth one more short pass by anyone who finds the
  colouring rule for a constant stored right after a k * 14 index (8 bad lines).
- func_0034D1E0's jump table below tu_0034D1E0's C .rodata range: a decision on moving the asm
  tables 0x399F50-0x39A190 into C (they are read by StateTreasures.c and the asm func_0034FF80).
