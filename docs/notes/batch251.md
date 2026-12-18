# Batch 251 (real build): promote the seven staging files of batches 254 and 256

## Summary

Queue item 251, in the order of the main session's decisions (a commit after each promotion).

- **tu_002DB8E0** (0x2DB8E0-0x2DBD20): 6/6 C, no data, sha1 OK at the first build.
- **tu_002DBD20** (0x2DBD20-0x2DC210): 4/4 C, no data, sha1 OK at the first build; new headers
  `include/tu_002DB8E0.h` / `include/tu_002DBD20.h` (tu_00161620.c's six local copies and
  StateBattle.c's `int a` copy of func_002DBF60 dropped).
- **tu_002DC210** (0x2DC210-0x2DC670): 2/2 C; `.data` 0x36D620-0x36D730 (D_0036D620, `u16
  [27][5]`) defined in C - sha1 OK with it (first built with the data column empty: OK too).
- **tu_002DC670** (0x2DC670-0x2DD390): 6/8 C (func_002DCC40 99.1% / func_002DD150 94.5% stay
  parked, not retried); `.rodata` 0x38EC20-0x38EC50 from C (the jump table, then the whole row
  with `const QVec D_0038EC20` - sha1 OK at both steps); new `include/tu_002DC670.h`
  (func_002DCFC0 on types.h's `Atk *`, which got `u8 f19`).
- **tu_00143B80** (0x143B80-0x144340): 14/14 C, no data, sha1 OK; seven functions static; new
  `include/tu_00143B80.h` (the player types, seven prototypes) replaces the local copies in
  PartsSugo6.c, SceneTitle.c, im_manager.c and tu_00106300.c.
- **tu_0029D080** (0x29D080-0x29DAD0): 13/13 C, no data, all global, sha1 OK at the first build.
- **tu_0014FF00** (0x14FF00-0x151020, one row): 16/17 C (func_00150080 91.5% stays parked, not
  retried), no data; thirteen prototypes into `include/model.h` (which now includes types.h).
- Guide: the idioms of batches 254 / 256 in §6 (a new block before §7), the header table has
  rows for the four new headers and the batch 251 notes on types.h (`Atk.f19`) and model.h.
- tu_00151020.c's prototype of func_0024D1D0 got the comment the decision asked for (the
  definition returns `u16`).
- **Join test (step 3): tu_00211A80 is the tail of tu_00210B60.c** - unit 0x210B60-0x211C00,
  `.rodata` 0x37BCF0-0x37BD30 with the blade-part table D_0037BCF0 from C: sha1 OK, the join
  stays. func_00211A80 stays `INCLUDE_ASM` (84.4% after the two allowed runs, parked).
- **Step 4: MotionManager func_00172790 (0x540, VU0 / FPU) MATCH** in 6 runs - the next
  smallest untried function outside item 257's list (`tools/untried.py --list`).
- **Step 4: SceneTitle func_0029DE40 (0x580, VU0 / FPU) MATCH** in 6 runs (the title logo,
  its flash and the "press start" line).
- **Totals: 63 functions added (16,848 bytes): 61 by the seven promotions, 2 from scratch;
  parked: 3 carried over (not retried) + 1 new (func_00211A80, 84.4%).** Progress 68.85% ->
  about 69.61% (4,214 -> 4,277 functions; the commit line has the exact figure).

## Promotion 1: tu_002DB8E0

- `config/units.csv`: `tu_002DB8E0,c,0x2DB8E0-0x2DBD20,,,` after ScenePreBattle (data columns
  empty). `config/file_map.csv` / `config/functions.csv` already had the row and the tu_name.
- configure + `tools/promote.py tu_002DB8E0`: 6/6, `--data` clean, no `LABELS:`; `ninja` sha1 OK
  at the first build.
- Linkage as decided: the three springs func_002DB8E0 / func_002DBA40 / func_002DBAB0 static
  (they already were in the staging file), the three wrappers global. `tools/static_scan.py
  tu_002DB8E0` (staging file deleted first): no candidate.

## Promotion 2: tu_002DBD20

- `config/units.csv`: `tu_002DBD20,c,0x2DBD20-0x2DC210,,,` after tu_002DB8E0 (no data; D_00377170
  stays types.h's extern). configure + `tools/promote.py tu_002DBD20`: 4/4, `--data` clean, no
  `LABELS:`; `tools/static_scan.py tu_002DBD20`: no candidate (all four have callers outside).
- Prototypes (step 2; baseline `tools/harness_all.py` 173 units bad 0, `tools/check_parked.sh`
  232 files OK 232 / MATCH 2 - identical after the step):
  - new `include/tu_002DBD20.h`: func_002DBD20 / 0x2DBDE0 / 0x2DBE10 with the definitions' types
    and **`void func_002DBF60(T2DBCam *cam, QVec *v)`** with the camera as an incomplete
    `typedef struct T2DBCam T2DBCam;` (the unit's layout is `struct T2DBCam {...}` now).
    StateBattle.c had `void func_002DBF60(int a, QVec *v)`: it includes the header and casts
    `(T2DBCam *)D_004C3F50[i].f0` at its one call - same code.
  - new `include/tu_002DB8E0.h`: the three wrappers func_002DBC30 / 0x2DBC80 / 0x2DBCD0 (the
    unit includes it).
  - tu_00161620.c includes both and dropped its six local copies (they agreed already).

## Promotion 3: tu_002DC210

- `config/units.csv`: first `tu_002DC210,c,0x2DC210-0x2DC670,,,` after tu_002DBD20; configure +
  `tools/promote.py tu_002DC210`: 2/2, `--data` clean, no `LABELS:`; `ninja` sha1 OK.
- Then the data step of the decision: `tools/refs.py D_0036D620` = only func_002DC210 /
  func_002DC500 (this unit). The table is defined in C, `u16 D_0036D620[27][5] = {...}` (the 135
  values written from the asm data file by a scratch script; the row's last 2 bytes are padding),
  the row is `tu_002DC210,c,0x2DC210-0x2DC670,,0x36D620-0x36D730,`. `--data`: `data OK
  D_0036D620 .data size 0x10e @ 0x36d620`; `ninja` sha1 OK (the linker pads to 0x36D730, a
  16-aligned start, so no `.data.chunk` fixup is involved).
- Linkage: `tools/static_scan.py tu_002DC210`: no candidate.
- Prototypes: not part of the decision. tu_00151020.c declares `func_002DC210(Rec0F0 *, int)`
  and tu_00161620.c `func_002DC500(T161Rec *, f32)` against the definitions' `T2DCRec *` (the
  same record, three views) - left local; a header would need an incomplete `struct T2DCRec` and
  casts in two units and three tu_00151020 parked files.

## Promotion 4: tu_002DC670

- `config/units.csv`: first `tu_002DC670,c,0x2DC670-0x2DD390,0x38EC30-0x38EC50,,` after
  tu_002DC210 (`tools/rodata_range.py --staging`: the jump table 0x38EC30 `ok`, D_0038EC20 an
  extern); configure + `tools/promote.py tu_002DC670`: 6/6 C + 2 `INCLUDE_ASM`, `--data` clean,
  no `LABELS:`; `staging/nonmatching/tu_002DC670/` moved to `nonmatching/tu_002DC670/`
  (check_parked: 99.1% / 94.5%, as their headers say); `ninja` sha1 OK.
- Second step of the decision: `const QVec D_0038EC20 = { 0.0f, 0.0f, 1.0f, 0.0f };` in C (was
  `extern const QVec`), the row `tu_002DC670,c,0x2DC670-0x2DD390,0x38EC20-0x38EC50,,`. `--data`:
  D_0038EC20 OK @0x38EC20, the table OK @0x38EC30; `ninja` sha1 OK - MWCC puts the const object
  before the function's jump table, as in the original. Kept.
- Linkage: `tools/static_scan.py tu_002DC670`: no candidate.
- Prototypes (step 2; `tools/harness_all.py` 175 units bad 0, `tools/check_parked.sh` identical
  to the baseline apart from the two new parked files):
  - **func_002DCFC0**: new `include/tu_002DC670.h` with `void func_002DCFC0(Chara *c, Chara *o,
    Atk *k, int m)`. The staging view T2DEAtk is `typedef Atk T2DEAtk;` now: types.h's `Atk` got
    **`u8 f19`** (0x19, the reaction kind the attack causes; was in `pad14`). MotionManager.c
    (`int k`) includes the header and casts `(Atk *)k` at its call; its parked
    `nonmatching/MotionManager/func_00172DD0.c` casts `(Atk *)a` at its two calls (74.4% as
    before) - same code.
  - **func_001B3410** (tu_001B2E80, asm): the unit's local copy takes `void *a` now (the staging
    file had `T2DE48 *`), like tu_00151020.c (`Vec *` = QVec), tu_001D5740.c, tu_00212E40.c and
    tu_0024D360.c - five agreeing local copies; no header (the owner is asm and the prototype
    needs MotionManager.h's `Eff`).
  - tu_002DC670.c and tu_002DC210.c include `tu_002DBD20.h` for func_002DBDE0 (their local
    copies dropped).
  - Not moved (not in the decision): func_002DC670 / 0x2DC680 / 0x2DCC20 / 0x2DD150 - their
    callers (tu_00151020.c `Rec0F0 *`, tu_00161620.c `T161Rec *`, tu_00300360.c `Rec0F0 *` /
    `u32 t`, tu_001652F0.c `Chara *`) each pass their own view of the camera record.

## Promotion 5: tu_00143B80

- `config/units.csv`: `tu_00143B80,c,0x143B80-0x144340,,,` after tu_00106C80, before font (no
  data; the `.bss` 0x47C080-0x47C0A0, D_0047C080 `T143Dec`, stays extern). The row tu_00143B50
  stays its own row. configure + `tools/promote.py tu_00143B80`: 14/14, `--data` clean, no
  `LABELS:`; `ninja` sha1 OK.
- Linkage: `tools/static_scan.py tu_00143B80` (staging file deleted first) listed six -
  func_00143B80, func_00143BF0, func_00143C50, func_00143CC0, func_00143DF0, func_001442B0 - not
  func_00143D60, whose address func_00144210 takes (`%hi / %lo`, the DMA end handler). The
  promotion list counted it too; made static with the six by `tools/make_static.py` (a static
  function's address is a local relocation): 14/14 and sha1 OK, so all seven are static.
- Header (decision: a new `include/tu_00143B80.h`): T143Ent / T143Hdr / T143Anim (moved from the
  unit) and the seven global prototypes `func_00143EA0`, `func_00143ED0(T143Anim *, int k, int
  c)`, **`func_00143F80(T143Anim *o, u32 frame)`** (the definition's `int k` became `u32 k`,
  batch 256 checked it: same code), `func_00144020(T143Anim *)`, `func_00144060(T143Anim *,
  T143Hdr *, int vram)`, `func_00144210`, `func_00144270`. The unit includes it. Callers:
  tu_00106300.c (three `void (void)` copies), PartsSugo6.c (three `void *` copies),
  SceneTitle.c (three) and im_manager.c (three; its `ImAnim *` copy of func_00143F80 - it casts
  `(T143Anim *)a` at the call) include it and dropped their copies; the `void *` arguments need
  no cast. `tools/harness_all.py` 176 units bad 0, `tools/check_parked.sh` identical.

## Promotion 6: tu_0029D080

- `config/units.csv`: `tu_0029D080,c,0x29D080-0x29DAD0,,,` between PartsSugo6 and SceneTitle (no
  data). configure + `tools/promote.py tu_0029D080`: 13/13, `--data` clean, no `LABELS:`;
  `ninja` sha1 OK. `tools/static_scan.py tu_0029D080`: no candidate (all 13 are called from other
  units, all asm callers - no prototype to move). Battle code (the characters' special-move
  tests), as batch 256 found - not the board game.

## Promotion 7: tu_0014FF00

- `config/units.csv`: `tu_0014FF00,c,0x14FF00-0x151020,,,` between tu_00147B30 and tu_00151020,
  one row (the split at 0x150660 was not tried, as decided); data columns empty (`.data`
  0x362D80-0x362DC0 and `.bss` 0x47C0D0 belong to the parked func_00150080). configure +
  `tools/promote.py tu_0014FF00`: 16/16 C + 1 `INCLUDE_ASM`, `--data` clean, no `LABELS:`;
  `staging/nonmatching/tu_0014FF00/func_00150080.c` moved to `nonmatching/tu_0014FF00/` (91.5%,
  as its header says); `ninja` sha1 OK. `tools/static_scan.py tu_0014FF00`: no candidate.
- Prototypes into `include/model.h` (step 2): model.h **includes types.h** now (Chara / QVec;
  every unit that includes model.h already included types.h, except through ModelManager.h,
  whose users do too) and declares, with the definitions' types: func_00150010 (`void *c`),
  func_001501D0 / 0x150280 / 0x150590 (`void`), **func_001504B0(int aref)** (the definition is
  `int aref` with `(u64)(u8)aref << 4` now - batch 256 checked it, 16/16), func_00150660 /
  0x150980 / 0x150CC0 / 0x150CE0 / 0x150D00 / 0x150DE0 / 0x150EF0 / 0x150F80 (`Chara *`). The
  unit's own list keeps only func_00150080 / func_00150330 (`T14FCam *`). Callers that dropped
  their copies: ItemModel.c (1), MotionManager.c (2), tu_0025CDA0.c (3), tu_001652F0.c (3),
  tu_0020A1F0.c (4; it includes model.h now). `tools/harness_all.py` 178 units bad 0.
- **tu_00167600.c keeps its local `void func_00150F80(Chara *o)`**: with model.h included its
  parked `nonmatching/tu_00167600/func_00168AD0.c` breaks (it declares `func_0014FD40(void *m)`,
  model.h `ModelInst *`). Without the include, `tools/check_parked.sh` is identical to the
  baseline (235 files, the new func_00150080 included, OK 235 / MATCH 2).
- Not in the header: func_00150080 (asm, parked; its parked definition takes `T14FCam *`) and
  func_00150330 (`T14FCam *`): MotionManager.c, tu_0025CDA0.c and the parked
  `nonmatching/tu_001E2F60/func_001E9A80.c` keep their `void *cam` copies (that parked file also
  keeps identical copies of func_00150280 / 0x150590 / 0x1504B0 - compatible, it compiles).

## Step 3: the join test tu_00211A80 -> tu_00210B60 (sha1 OK, kept)

- `config/units.csv`: `tu_00210B60,c,0x210B60-0x211C00,0x37BCF0-0x37BD30,,` (was
  0x210B60-0x211A80 with `.rodata` 0x37BD10-0x37BD30). `src/tu_00210B60.c`: the table at file
  scope before the functions, `const u8 D_0037BCF0[10][2]` (the 10 base / tip part pairs of the
  weapon kinds, 20 bytes; the row's other 12 bytes are the padding to the 16-aligned jump table),
  and func_00211A80's `INCLUDE_ASM` line at the end.
- **Global, not `static const`** as the decision said: with func_00211A80 in asm the asm reads
  the table by its name (`D_0037BCF0`) and by the folded label `D_0037BCF1` (= `[0][1]`). A
  `static const` object is emitted too (checked with `--data` on a scratch copy: `data OK
  D_0037BCF0`), but its local name does not resolve the asm's reference. `D_0037BCF1` got a line
  in `config/symbol_addrs.txt` (configure's add_unlinked_data_refs makes it an absolute entry,
  as D_0039C140); `D_0037BCF0` links to the C object. When func_00211A80 is C the table can be
  `static` and the symbol line goes.
- `--data`: `D_0037BCF0 .rodata size 0x14 @ 0x37bcf0` OK, the jump table `size 0x1c @ 0x37bd10`
  OK; `ninja` **sha1 OK** - MWCC put the file-scope object before func_00211270's jump table,
  the original's order. So the row tu_00211A80 is tu_00210B60.c's tail (batch 247's reasoning
  confirmed). `config/file_map.csv`: the `.text` rows joined into tu_00210B60 0x210B60-0x211C00
  (12 funcs), the `.rodata` rows 0x37BCF0-0x37BD10 / 0x37BD10-0x37BD30 into one row tu_00210B60;
  `config/functions.csv`: func_00211A80's tu_name is tu_00210B60.
- func_00211A80 in C (the decision: only if it matches within two tries): run 1, four forms
  (a Chara local with an if / a switch / int parameters with `(u8)` casts / the vector at the
  top): 84.4% / 73.7% / 84.4% / 84.4%; run 2, four forms (the pointer written into each call -
  not CSE'd, 43.3%; a two-definition local 84.4%; a matrix local 43.3%). The residue: the
  original builds the Chara pointer in a0 and copies it to s0 in a delay slot, so each branch's
  first call takes a0 as it is; ours `daddu a0, s0` (+1). Parked:
  `nonmatching/tu_00210B60/func_00211A80.c` (84.4%, the untried leads in its header).
- `tools/harness_all.py` 178 units bad 0; `tools/check_parked.sh` identical apart from the new
  parked file (236 files, OK 236 / MATCH 2).

## Step 4: MotionManager func_00172790 (MATCH, 6 runs)

Item 257 takes the smallest untried functions (MiniMap 0x21ABF0 ... effect 0x1D0F10), so this
batch took the next one in `tools/untried.py --list --max 0x700` that is not on that list:
MotionManager 0x172790 (0x540; called by func_00172CD0 for the characters with B198 bit 4).
What it does: two hit tests (func_001FAA80, SecretsScene.c) of the move fB0 -> f90 with both
points 50 lower; a floor hit (0x100) moves the heights; 0x8000 = blocked (back to fB0 unless
the action has 0x8000000 or the character holds someone); a wall hit (low byte) whose normal
is flat and func_001523B0 (tu_00151020.c) agrees puts it on the hit point; otherwise the end
point is slid along the normal by 1.05 x its distance and tested again. b19D_2 / b19F_6 (the
wall flags StateBattle.c reads) are set for a player, or for the partner (m.fAC) of a 0x3C kind.

What mattered (each a run):
- Locals in reverse address order: the block declared first gets the highest slot
  (`MmHit w; MmHit w2; Vec f, e, d, from, to;` = 0xD0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40).
- `to.y = from.y = c->f40.y - 50.0f;` before the three pointer stores (`from.y` stored first).
- The 8-byte `ld / sd` of the block's f8 / fC into the second block: `*(u64 *)&w2.f8 =
  *(u64 *)&w.f8;` (same value pair, the character and its height).
- The flag reads: the original reloads the word (`lw 0xE8`) for every bit and sets the
  bitfield with `sltu; sltu; andi 1`. A plain `w.f18 & 2` is CSE'd into one register, a u32:1
  bitfield gives `dsll32 / dsrl32`; what matched: `static inline u32 mm_hw(MmHit *h) { return
  (h->f18 & 2) != 0; }` used as `mm_hw(&w) ? 1 : 0` (an `int` return folds the ternary away, a
  `u8` / `s8` / `u16` one keeps one sltu too few). b19F_6 `= (w.f18 & 4) ? 1 : 0` (sltu + andi).
  The else branch's `andi a0, zero, 1` shared by both fields = an inline with value parameters
  called as `mm_mark(t, 0, 0)`.
- `fabsf`: a `__volatile__` `abs.s` inline (abs.s right after its lwc1; the guide's 0x18FCA0
  rule). Its own name (`mm_abs`), not the unit's non-volatile fabsf_ee (defined further down).
- The other inlines: `mm_held` (= tu_001652F0's t165_held), vu0SubVector / vu0CopyVector /
  vu0InnerProduct / vu0ScaleVector / vu0AddVector; 1.05 as `1.05f * (inv * (-pd - dot))`.

`--data` 42/42 MATCH (the whole unit), sha1 OK, harness_all 178 / bad 0, check_parked
unchanged (236, OK 236). func_001523B0 has no header: a local prototype (as the parked
tu_00151020 files have it).

## Step 4: SceneTitle func_0029DE40 (MATCH, 6 runs)

The next untried function off item 257's list (0x580; SceneTitle has five untried). What it
does: lerp 0 drawn as image 1; while the menu phase is 0: if f18C is 1, image 1 again centred
on the logo through func_001B1B30 (cmnparts, asm: a flash of 20 - f18D steps); image 0 (the
"press start" line, lerp 1) as a GS sprite whose alpha is 0x60 + 32 sin(2 pi t / 60 - pi)
(func_00102090 % 60, vu0Micro00); its own flash (30 - f18D, 0x1D) while f18D < 31; f18D counts
down, at 0 a 180-frame pause, then a 1-in-100 chance per frame (st_rand) starts the next flash
(f18D 60); lerp 2 drawn as image 2.

What mattered:
- `StWork *const w = &D_005C1860; StObj *const o = &D_005C1830;` (s1 / s0 as in the unit's
  other functions); `(u32)func_00102090() % 60` cast to float (divu + the unsigned convert).
- The ST_SY / ST_X / ST_Y macros were defined further down: moved (with their comment) above
  the function, unchanged; the packet words in func_002A6F90's order (p[4], p[5], p[7], p[6],
  p[8]).
- The centre offset: `r[0] -= (s16)(r[2] >> 1); r[1] -= (s16)(r[3] >> 1);` in this order. A
  block-local pair, an inline with s16 parameters or the reverse order all load r[2] / r[3] /
  r[0] / r[1] in another order (96-98%).
- The random start: `static inline int st_one_in(u32 n) { if (st_rand() % n == 0) { return 1; }
  return 0; }` keeps the original's materialised 0 / 1 (`b; li 1` / `li 0`, then `beqz`);
  `return st_rand() % n == 0;` folds it into the branches.
- func_001B1B30 (cmnparts.c, asm) has no prototype anywhere: a local one in SceneTitle.c
  `(s16 *r, s16 *uv, int, int, u64 tex, int k, int n)` from the two call sites.

`--data` 61/61 MATCH (whole unit), sha1 OK, harness_all 178 / bad 0, check_parked unchanged.

## What remains

- tu_00210B60: func_00211A80 (84.4%, `nonmatching/tu_00210B60/func_00211A80.c`, two leads in
  its header); when it is C, make D_0037BCF0 `static` and drop the `D_0037BCF1` line from
  `config/symbol_addrs.txt`.
- Carried over, not retried: func_002DCC40 (99.1%), func_002DD150 (94.5%), func_00150080
  (91.5%).
- Untried, the next ones off item 257's list (`tools/untried.py --list --max 0x700`):
  PartsSugo6 0x299650 (0x5A0), tu_0027C110 0x287030 (0x5E0), cmnparts 0x1B04F0 (0x620),
  SceneTitle 0x29E680 (0x630) / 0x29F470 (0x690) - both look like func_0029DE40's relatives
  (the same packet / lerp helpers), tu_00151020 0x156450 (0x6A0), PartsSugo6 0x2933F0 (0x6C0).
- Item 257's own list (MiniMap 0x21ABF0 ... effect 0x1D0F10) was left to item 257.

## For the next review

- **Join test result**: the row tu_00211A80 was tu_00210B60.c's tail (sha1 OK with the table
  from C before the jump table). The decision said `static const`; with the function still in
  asm the table has to be global (the asm reads it by name) plus a symbol line for the folded
  label D_0037BCF1. The guide (§5, next to D_0039C140) says so.
- func_00143D60 was made static though `tools/static_scan.py` did not list it (its only caller
  is in the unit; sha1 OK) - promotion 5.
- tu_00167600.c keeps its local `func_00150F80` prototype: including model.h there breaks the
  parked func_00168AD0.c (`func_0014FD40(void *)` redeclared) - promotion 7.
- Prototype disagreements left local (the callers' views kept, the definitions' types in the
  new headers): the other functions of tu_002DC210 / tu_002DC670, and tu_0014FF00's two camera
  functions (`T14FCam *`, only in its own list) - promotions 3, 4, 7.
- func_001523B0 (tu_00151020.c) and func_001B1B30 (cmnparts.c) have local prototypes in
  MotionManager.c / SceneTitle.c - candidates for a tu_00151020 / cmnparts header step.
