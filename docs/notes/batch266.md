# Batch 266 (harness only): eleven small rows, 0x15FB70-0x16E9E0 and 0x18BC80-0x18C480

## Summary

Queue item 266: the eleven small asm rows nobody had opened, written from scratch as six
staging files (one per source file as far as the evidence goes). **36 of 36 functions MATCH
(0x1A00 bytes), none parked.** loop_guards: 0 for every row. Every file passes
`tools/mwcc_try.py staging/<file>.c --data` against the live include/ (no scratch headers).

| staging file | rows | functions | bytes |
|---|---|---|---|
| staging/tu_0015FB70.c | tu_0015FB70 | 4 | 0x2B0 |
| staging/tu_0015FE20.c | tu_0015FE20 | 5 | 0x1B0 |
| staging/tu_00164810.c | tu_00164810 + tu_00164C10 | 8 | 0xAB0 |
| staging/tu_0016BB80.c | tu_0016BB80 | 5 | 0x220 |
| staging/tu_0016E910.c | tu_0016E910 | 1 | 0xD0 |
| staging/tu_0018BC80.c | tu_0018BC80, tu_0018BDA0, tu_0018C1A0, tu_0018C230, tu_0018C2C0 | 13 | 0x800 |

Two functions match only with a sweep pragma (`tools/pragma_variants.py`; push / pop around
the function, said in its comment): func_0016BBE0 (`opt_dead_assignments off`) and
func_0018C280 (`opt_propagation off`).

## Per-function table

Runs = compile runs of `tools/mwcc_try.py` (a variants run counts once).

### staging/tu_0015FB70.c (character helpers on tu_00151020.c's types)

| function | size | runs | what decided it |
|---|---|---|---|
| func_0015FB70 | 0x20 | 1 | wrapper of tu_00151020's func_00156EB0 |
| func_0015FB90 | 0x1A0 | 2 | the target choice; `if (m->f90 != NULL) {...} else {...}` - the NULL arm laid out last (95.2% with the NULL test first) |
| func_0015FD30 | 0x20 | 1 | |
| func_0015FD50 | 0xD0 | 2 | declaration order `e, r, i` (24-version run; 76% before) |

### staging/tu_0015FE20.c (a small State: init / exit / update)

All five MATCH at the first compile (1 run each): func_0015FE20 / 0x15FE30 (empty),
func_0015FE40 (update: the mode change through copies of tu_0015FFD0's mode inlines),
func_0015FF30 (init), func_0015FFB0 (exit).

### staging/tu_00164810.c (the character model set-up; rows tu_00164810 and tu_00164C10)

| function | size | runs | what decided it |
|---|---|---|---|
| func_00164810 | 0x40 | 1 | |
| func_00164850 | 0x2D0 | 4 | `o->c.f1BA <= 3u` (`sltiu at`; `< 4u` gives `sltiu v0`, `<= 3` gives `slti`); the record loop `for (r = o->x.r, i = 0; ...)` (r first, i = 0 in the delay slot) |
| func_00164B20 | 0x30 | 1 | |
| func_00164B50 | 0xC0 | 2 | records `for (r = o->x.r, i = 0; i < 10; i++, r++)` with r declared uninitialised; weapons in a plain loop (18.8% before) |
| func_00164C10 | 0x60 | 1 | |
| func_00164C70 | 0x60 | 1 | |
| func_00164CD0 | 0x260 | 4 | a pair pointer `T164Pr *e = t->e[a]` with `e++, i++` (in that order) in the loop; declarations `big, two, skip` |
| func_00164F30 | 0x3C0 | 7 | `int kind = o->c.f118;` and the two tests through `D_0051F8A0[kind].fE0.f8` (the folded label D_0051F988), apart from `res = &D_0051F8A0[kind]`; the float pair clear through `f32 *p = &q->f210` defined BEFORE the `q->f214 > 0.0f` test; `o->x.f138 > 5` (`sltiu at`) |

### staging/tu_0016BB80.c (small character helpers)

func_0016BB80, 0x16BBD0, 0x16BCF0, 0x16BD30: MATCH in 1 run each. func_0016BBE0 (0x110, 6
runs): plain C stays at 80% in every declaration / statement order tried (the f15A / f15B
loads and their registers swapped; without the record pointer 61%); the pragma sweep's
`opt_dead_assignments off` matches.

### staging/tu_0016E910.c (start a blade trail)

func_0016E910: MATCH in 1 run.

### staging/tu_0018BC80.c (sc_ctrl.c's unit groups and flag pairs)

| function | size | runs | what decided it |
|---|---|---|---|
| func_0018BC80 | 0x120 | 2 | `5000.0f * (int)u->f40.x + 2500.0f`: the `(int)` cast (a u8 converts through the unsigned path with `bltz` without it; an `int` local gives 85.5%) |
| func_0018BDA0 | 0x40 | 3 | `if (id < 0x22C \|\| (id > 0x23E && id < 0x28D)) return 1; return 0;` - `> 0x23E` gives `slti at, 0x23F`, `>= 0x23F` gives `slti v0` |
| func_0018BDE0 | 0x3C0 | 4 | see below |
| func_0018C1A0 / 1E0 / 220 / 230 | | 1 each | |
| func_0018C280 | 0x40 | 5 | the original keeps the group pointer in s0 across the first call; plain C (pointer local, loops, inline, array pointer) rebuilds the constant address (23%); `opt_propagation off` matches |
| func_0018C2C0 | 0x50 | 2 | `u32 i;` declared before `T18Flag *f = ...` |
| func_0018C310 / 380 / 3F0 | | 1 each | |
| func_0018C400 | 0x80 | 2 | pointer form: `f = D_004C7840.f1AE8; f->a = 1; f->b = 0; for (i = 1, f = &...f1AE8[1]; ...)` (the original's two labels D_004C9328 / D_004C9330) |

func_0018BDE0 (71.7% -> 75.9% -> 97.9% -> MATCH): the colours are a local `u8 c[3] = {3, 1, 4}`
(MWCC's own .sdata template, D_0039BF88..8A); the group-0 arm stores `g = D_004C91F0;` again
(an empty arm loses the double `a < 0x1F` test); `u8 *m` (the `'%'` test is `lbu`); the
message index in its own local `u32 id = a + 0x168;` (folded into the table address
otherwise); `char *msg = g->msg;` computed before the loop (spilled: frame 0x520); the
arrays declared `lines, out, tmp`; and the order `id = ...; m = D_00388EC0[id]; msg = g->msg;`.

## Parked

None.

## New idioms (for guide §6 at the promotion)

- *`<= 3u` vs `< 4u`* (0x164850): an unsigned compare against an immediate written `<= 3u`
  gives `sltiu at` (branch only); `< 4u` gives `sltiu v0`. Same for signed: `id > 0x23E`
  gives `slti at, 0x23F`, `id >= 0x23F` gives `slti v0` (0x18BDA0); `f138 > 5` (0x164F30).
- *A pointer to a field pair defined before the test* (0x164F30): `f32 *p = &q->f210; if
  (q->f214 > 0.0f) { p[0] = 0; p[1] = 0; }` gives `addiu v0, v1, 0x210` + stores at 0 / 4;
  the same pointer defined inside the `if` folds the offset into the stores.
- *A global indexed directly beside a pointer to the same element* (0x164F30): the tests read
  `D_0051F8A0[kind].fE0.f8` (address = the folded label D_0051F988 + index) while `res =
  &D_0051F8A0[kind]` serves the rest; one pointer for both loses the separate s0.
- *u8 to float* (0x18BC80): `(f32)` of a u8 field converts through the unsigned path
  (`bltz`, `srl/andi/or`, `add.s`); `(int)u->f40.x` gives one `cvt.s.w`.
- *An empty if-arm that re-assigns the initial value* (0x18BDE0): `T18Grp *g = D_004C91F0;
  if (a < 0x1F) { g = D_004C91F0; } else if (a >= 0x1F && a < 0x3F) { g++; } else return;`
  keeps the original's two evaluations of `a < 0x1F` (`sltiu at`, then `sltiu v1`).
- *An array index added in its own local* (0x18BDE0): `id = a + 0x168; m = D_00388EC0[id];`
  keeps `addiu; sll; addu base`; written inline MWCC folds 0x168 * 4 into the `%lo`.
- *Two sweep pragmas*: `opt_dead_assignments off` (0x16BBE0, a load order / register swap at
  the entry) and `opt_propagation off` (0x18C280, a constant address kept in s0 across a call
  instead of rebuilt).

## Promotion list: staging/tu_0015FB70.c

- `config/units.csv` (own file): `tu_0015FB70,c,0x15FB70-0x15FE20,,,` after `tu_00151020`
  (0x151020-0x15FB70). `tools/rodata_range.py --staging`: no .rodata. No data of its own.
- Linkage: all global. Callers: MotionManager.c (all four), tu_00167600.c, tu_001F2180.c,
  tu_0024DFE0.c, tu_0031EF00.c (func_0015FB70); nonmatching/MotionManager/func_00172DD0.c
  (func_0015FB90).
- Types: completes `struct MotSet` (types.h's tag; tu_00151020.c's MotSet layout) and has
  local views T15FHdr / T15FMot20 / T15FMot30 of tu_00151020.c's MotHdr / Mot20 / Mot30.
  At a join into tu_00151020.c use its types directly.
- Prototype disagreements:
  - **func_0015FB70**: defined `(Chara *o, u16 id)` (it passes id on to func_00156EB0, whose
    parameter is u16 - an `int` here would add an `andi`); tu_00167600.c, tu_0024DFE0.c,
    tu_0031EF00.c declare `(Chara *o, int k)`, tu_001F2180.c `(T1F2Chr *c, int k)`. Changing
    the callers to u16 may add an `andi` at their calls: keep their local `int` declarations
    (or check each caller) at the promotion.
  - **func_0015FD50**: defined `int (T15FHdr *, struct MotSet *, u8)` (returns 0 / 1);
    MotionManager.c declares `void func_0015FD50(void *p, void *q, u8 k)` (ignores it).
  - func_0015FD30: MotionManager.c `void (void *)` - agrees. func_0015FB90: `(Chara *, Chara *)`
    in the parked func_00172DD0 - agrees.

## Promotion list: staging/tu_0015FE20.c

- `config/units.csv` (own file): `tu_0015FE20,c,0x15FE20-0x15FFD0,,,` between tu_0015FB70 and
  `tu_0015FFD0` (staging, batch 262). No .rodata, no data of its own.
- Linkage: no callers - the five entries are a state table's (address-taken, DA in
  config/functions.csv); `static` like StateInitialize.c's entries may work, check then.
- Data read: D_004E18F2 / D_004E18F3 (settings bytes), D_004E5BCC / D_004E5BCE, the mode
  block D_0039C894 (types.h). Local prototypes of asm callees: func_001A72A0, func_001A50E0,
  func_00245B60 (all `void (void)`). The mode inlines t15e_mode_req / t15e_mode_step are
  copies of staging/tu_0015FFD0.c's tt_mode_req / tt_mode_step (a shared header would serve
  both at the promotion).

## Promotion list: staging/tu_00164810.c

- Preferred: join into **src/tu_001652F0.c** as its head (units.csv `tu_001652F0` becomes
  0x164810-0x167600; see the boundary section). As its own file instead:
  `tu_00164810,c,0x164810-0x1652F0,0x376E80-0x376ED0,,`.
- .rodata: 0x376E80-0x376EB0 is D_00376E80 (10 floats, the records' defaults; extern here,
  file map row tu_00164810) and 0x376EB0-0x376ED0 is jtbl_00376EB0 (func_00164CD0's switch,
  emitted by the C: `--data` "data OK .rodata size 0x1c @ 0x376eb0"; file map row
  tu_00164C10). tu_001652F0's own row 0x376ED0-0x376F08 follows - monotone.
- Linkage: global func_00164810 / 0x164850 / 0x164B20 (MotionManager.c), func_00164B50
  (tu_00151020.c, tu_001652F0.c), func_00164CD0 (tu_00151020's asm 0x154380 / 0x156EB0),
  func_00164F30 (MotionManager's asm 0x174ED0, tu_00161620.c, tu_001BF8E0.c, tu_0024DFE0.c);
  static candidates (only called here): func_00164C10, func_00164C70.
- Types: T165Ch (a view union over Chara with the weapon slots `w[4]` at 0x290 and the ten
  0x30 records at 0x450 - tu_001652F0.c's own T165Ch lines up), T165Wpn, T165Rec, T164Inst2
  (+ `T164_INST2(o)`), T164Wm / T164Pr (Weapon.c's WpMdl view), T164Res (ModelManager.c's
  MdlRes view). At a join, merge with tu_001652F0.c's T165 types.
- Prototype disagreements:
  - **func_00164F30**: defined `int (T165Ch *o, int k)` (returns 0 / 1); tu_00161620.c,
    tu_001BF8E0.c, tu_0024DFE0.c and the parked nonmatching/tu_0024DFE0/func_0024E240.c
    declare `void func_00164F30(Chara *c, int k)`.
  - func_00164810 / 0x164850 / 0x164B20 / 0x164B50: callers say `Chara *` (+ `u8 i`), the
    definitions take the view `T165Ch *` - same pointer; cast at the join or give the
    definitions `Chara *` with a cast inside.

## Promotion list: staging/tu_0016BB80.c

- `config/units.csv` (own file): `tu_0016BB80,c,0x16BB80-0x16BDA0,,,` between `tu_0016B970`
  (C, 0x16B970-0x16BB80) and `Weapon` (0x16BDA0). No .rodata, no data of its own.
- Linkage: all global. Callers: SeManager.c (0x16BB80), StateBattle.c (0x16BBD0), the staging
  tu_001D34B0's func_001D37B0 (0x16BBE0, not written yet), tu_0020A1F0.c (0x16BCF0),
  tu_00151020's asm 0x156EB0, tu_00167600.c, tu_001D5740.c (0x16BD30).
- Headers: tu_002E9440.h (func_002E9ED0 / func_002EAB30), tu_00103060.h (func_00103630).
  Local: T16BMs (MotSet + 0x1C), T16BChE8 (Chara byte 0xE8, in types.h's pad0D0: bit 2),
  `T16B_E(i, ofs)` (tu_0016B1C0.c's T16B_B8 for any word), `int func_001C5EA0(int)` (the
  staging tu_001C5DE0.c defines it `int (int i)` - agrees).
- Prototypes: SeManager.c `extern void func_0016BB80(void *)`, StateBattle.c
  `int func_0016BBD0(Chara *)`, tu_0020A1F0.c `int func_0016BCF0(Chara *)`, tu_00167600.c /
  tu_001D5740.c `void func_0016BD30(Chara *, int, int, int, int)` - all agree.
  func_0016BBE0 returns `f32`.

## Promotion list: staging/tu_0016E910.c

- `config/units.csv` (own file): `tu_0016E910,c,0x16E910-0x16E9E0,,,` between `Weapon`
  (0x16BDA0-0x16E910) and `tu_0016E9E0` (C). No .rodata, no data of its own (the two vectors
  start as copies of the scratchpad vector 0x70000030).
- Linkage: global; caller tu_00167600.c (func_00167600).
- Prototype disagreement: **func_0016E910** is `int (T16ERec *r, u8 side, f32 f)` (a third,
  float parameter in $f12: the trail's widening; returns 1 = started); tu_00167600.c declares
  `void func_0016E910(T167Rec *r, int side)` - its call matches because the caller's own
  `f32 f` (its fourth parameter) is still in $f12. Give the declaration the float (and a
  u8 side) at the promotion and recheck tu_00167600.c.
- Types: T16ERec is Weapon.c's WpRec (p, d, f64, f68); T16ETrail tag only.

## Promotion list: staging/tu_0018BC80.c

- Preferred: join into **src/sc_ctrl.c** as its tail (units.csv `sc_ctrl` becomes
  0x181EC0-0x18C480; see the boundary section). Its .rodata column would then reach
  0x377320 (rows 0x377280-0x3772A0 and 0x3772A0-0x377320), and .sdata 0x39BF88-0x39BF90
  joins (sc_ctrl has no .sdata row today).
- Data of the five rows: .rodata 0x377280-0x3772A0 = D_00377280 "The %s", D_00377288
  "the %s", D_00377290 "[%02d%s]" (func_0018BDE0's formats; extern in staging); .rodata
  0x3772A0-0x377320 = D_003772A0 (an empty string padded to 0x10, func_0018C230's default
  message; extern here) and the direction table D_003772B0 (8 floats from pi/2; read by
  tu_0017DAE0, sc_ubase.c, tu_001BF8E0 and one more unit, D_003772D0 = +0x20 by sc_ctrl.c
  0x1876E0 and tu_0031EF00) - whoever owns that row must define the table; .sdata
  0x39BF88-0x39BF8B = MWCC's template of the local `u8 c[3] = {3, 1, 4}` (emitted by the C:
  `--data` "data OK .sdata size 0x3 @ 0x39bf88").
- Data read: the work area D_004C7840 (local view T18Blk: the 24 flag pairs at 0x1AE8 =
  sc_ctrl.c's ScBlk.f1AE8 / ScFlag), the groups D_004C91F0[2] (= work + 0x19B0, inside
  sc_ctrl's .bss row 0x4C7848-0x4CA8D0; ScenePreBattle.c's PbGrp), D_004E5BE0.unit,
  D_004C7850 (sc_ubase.h), D_00388EC0 (message table), D_0037E520 / D_00381AA0..AC (other
  units' strings, extern as in ScenePreBattle.c), D_004E2DC0 / DC8 / FA8 (stg_cur()).
- Linkage: global func_0018BC80 (ScenePreBattle.c's parked func_002CF4C0), func_0018BDE0,
  func_0018C1A0 / 1E0 / 220 / 280 / 2C0 / 310 / 380 / 3F0 / 400 (all sc_ctrl.c). Static
  candidates: func_0018BDA0, func_0018C230 (only called here).
- Prototype disagreements:
  - **func_0018BC80** returns nothing (`void`); ScenePreBattle.c declares `int
    func_0018BC80(PbGrp *g, u32 i, int *idx, void *pos)` (its only use ignores the result).
  - **func_0018BDE0**: defined `(u32 a, int *b)` (the range tests are `sltiu`); sc_ctrl.c
    declares `void func_0018BDE0(int a, int *b)` - the call is the same code either way.
  - sc_ctrl.c's other declarations (`u8 *(u8 *p)` for 0x18C1A0 / 1E0 / 310 / 380, `void
    (void)` for the rest) agree. The group type: T18Grp here (id[6], n, f19, msg[0x80]),
    PbGrp in ScenePreBattle.c (pad + n + msg) - one shared type at the promotion.
- At a join, T18Blk / T18Flag become sc_ctrl.c's ScBlk / ScFlag (`D_004C7840.f1AE8`), and
  ScBlk needs the group array at 0x19B0 if the groups are reached through the work area.

## Unit boundary: tu_0015FB70

Own staging file; **probably tu_00151020.c's tail, but nothing forces it**. The four
functions work on tu_00151020.c's types (Chara, the MotSet layout of tu_00151020.c) and the
first wraps tu_00151020's func_00156EB0, but they have no data and share no private data
with it; MotionManager.c calls all four. tu_00151020.c's text ends at 0x15FB70 and its
.rodata row (0x376DE8-0x376E40) is followed by tu_0015FFD0's, so the data order says nothing.
The next row tu_0015FE20 is a State file (below) - not the same file.

## Unit boundary: tu_0015FE20

Own file: a small State (init 0x15FF30, exit 0x15FFB0, update 0x15FE40, two empty entries),
all entries address-taken and none called. It shares no data and no calls with tu_0015FB70
(character code) or with tu_0015FFD0 (the title screen State, its own .rodata / .sdata;
batch 262). Each State in this region is its own file (StateInitialize.c, tu_0015FFD0).

## Unit boundary: tu_00164810

The rows **tu_00164810 and tu_00164C10 are one source file** (one staging file named after
the first row): func_00164F30 (tu_00164C10) calls func_00164C10 / 0x164C70 (the model pools)
and func_00164CD0, and both rows' functions read the same Chara view (weapon slots at 0x290,
records at 0x450). **Very probably the head of src/tu_001652F0.c**: calls go both ways
(func_00164B20 -> tu_001652F0's func_00165A90; tu_001652F0's func_001652F0 ->
func_00164B50), tu_001652F0.c works on the same Chara regions (its T165Ch lines up), and the
.rodata is monotone across the three rows: 0x376E80 (D_00376E80, row tu_00164810), 0x376EB0
(jtbl, row tu_00164C10), 0x376ED0 (tu_001652F0's row). The row before, src/tu_00161620.c,
ends at 0x164810 and calls func_00164F30 only through a prototype - no other link.

## Unit boundary: tu_0016BB80

Own staging file. Five unrelated small helpers (stop a character's sound, a Chara flag bit,
the musou gain factor, the motion set's kind, the vibration) with no data of their own and
callers in six units. The row before, src/tu_0016B970.c, is a C unit with its own .bss
(the pose history); none of its functions is called from here or calls these. The musou
factor (func_0016BBE0) reads the same unit-block words as tu_0016B1C0.c's musou functions
(T16B_B8), but tu_0016B6D0 and tu_0016B970 sit between. The row after is Weapon.c
(`__FILE__` Weapon.c) - no link. Could be tu_0016B970.c's tail; nothing decides it.

## Unit boundary: tu_0016E910

Own staging file. One function on Weapon.c's blade record (WpRec): it starts the record's
trail (func_00211090 / func_00211110, tu_00210B60). Both neighbours work on WpRec too:
Weapon.c (ends at 0x16E910) and src/tu_0016E9E0.c ("the weapon blade trail points and the
blade glow quads"). The subject (the trail) is closest to **tu_0016E9E0.c's head**; no data
and no calls decide it (tu_0016E9E0.c does not call it; its only caller is tu_00167600.c).

## Unit boundary: tu_0018BC80

The five rows tu_0018BC80, tu_0018BDA0, tu_0018C1A0, tu_0018C230 and tu_0018C2C0 are **one
source file**, and **very probably src/sc_ctrl.c's tail** (one staging file, named after the
first row):
- all functions work on sc_ctrl.c's work area: the groups D_004C91F0 (= D_004C7840 + 0x19B0)
  and the flag pairs D_004C9328 (= + 0x1AE8, sc_ctrl.c's ScBlk.f1AE8); both lie inside the
  single .bss row 0x4C7848-0x4CA8D0 the file map gives sc_ctrl.c (no .bss row of their own);
- every caller but one is sc_ctrl.c (func_0018BDE0 from one of its script command handlers,
  the save / load / reset / per-frame calls of the others); func_0018BC80 is called by
  ScenePreBattle.c (which reads the groups too);
- inside the rows: func_0018BDE0 calls func_0018BDA0, func_0018C280 calls func_0018C230;
- .rodata order: sc_ctrl.c 0x377220-0x377280, then these rows 0x377280-0x3772A0 and
  0x3772A0-0x377320 - monotone; .sdata 0x39BF88 follows MotionManager.c's 0x39BF78 (sc_ctrl
  has no .sdata row of its own).
The next row, src/tu_0018C480.c, is a C unit of its own (0x18C480).

## What remains

- Nothing of item 266. For the review: the two joins (tu_00164810 + tu_00164C10 into
  tu_001652F0.c, the five 0x18BC80 rows into sc_ctrl.c) and the prototype fixes listed in
  the promotion lists (func_0015FD50, func_00164F30, func_0016E910 and func_0018BC80 return
  values; func_0016E910's float parameter; func_0015FB70's u16).

## For the next review

- Item 266 is from scratch: four new units.csv rows (tu_0015FB70, tu_0015FE20, tu_0016BB80,
  tu_0016E910) and two joins - boundary review needed before the promotion.
- Two matches rest on sweep pragmas (func_0016BBE0, func_0018C280); both found by one
  `tools/pragma_variants.py` run after the C forms stalled.
