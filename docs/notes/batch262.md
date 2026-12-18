# Batch 262 (harness only): two single rows, tu_0015FFD0 and tu_00221B50

## Summary

Item 262 of docs/queue.md: the rows tu_0015FFD0 (0x15FFD0-0x161110, 11 functions, between
src/tu_00151020.c and src/StateInitialize.c) and tu_00221B50 (0x221B50-0x223270, 12
functions, between src/StgAmbient.c and src/im_main.c), neither in config/units.csv,
written from scratch as two staging files (each row is one source file, see the boundary
sections).

- staging/tu_0015FFD0.c: **11 / 11 MATCH**, `--data` OK (`data OK @146 .rodata size 0x20 @
  0x376e40`: the jump table jtbl_00376E40 is C). The title screen state (init / exit / two
  extra entries / update / draw, the same shape as StateInitialize.c) and its small setters.
- staging/tu_00221B50.c: **12 / 12 MATCH**, no .rodata of its own. The swing trails: four
  slots of a 64-point ribbon drawn through VU1. All four large functions of the item
  (0x160800 0x8E0, 0x2222B0 0x4A0, 0x221C40 0x670, 0x222810 0x750) match: 0x2222B0 at the
  fourth compile run, 0x221C40 at the fourth, 0x222810 at the second.
- Nothing parked. `tools/loop_guards.py --unit` 0 for both. No `LABELS:` line. Final
  check against the live `include/` (no scratch copy): 11/11 and 12/12.

## Per-function table

### staging/tu_0015FFD0.c (the title screen state)

| function | size | result | note |
|---|---|---|---|
| func_0015FFD0 | 0x10 | MATCH | `D_0039BF76 = on != 0` (saveload.c) |
| func_0015FFE0 | 0x10 | MATCH | `return D_0039BF76 == 1` |
| func_0015FFF0 | 0x10 | MATCH | sets D_0039BF75 (StateBattle.c, StateDemo.c) |
| func_00160000 | 0x390 | MATCH | switch 0..7 through jtbl_00376E40, `int r = 1`, default 0 |
| func_00160390 | 0x280 | MATCH | init: switch on the previous mode; `int func_001C5F00(void)` view |
| func_00160610 | 0x110 | MATCH | exit: if chain on the current mode, `(u32)(cur - 3) < 3` |
| func_00160720 | 0xC0 | MATCH | switch on the previous mode (0x14 / 0x15 body; 0, 3, 4, 5 break) |
| func_001607E0 | 0x20 | MATCH | `func_002447C0()` |
| func_00160800 | 0x8E0 | MATCH | update (pad, menu, messages); from 92.9% through a template: `u32 rep = pad_rep()` / `trig`, the clamp `x > 1 ? 1 : x`, `tt_pad_btn() != 0` over `pad_ok()` |
| func_001610E0 | 0x10 | MATCH | empty |
| func_001610F0 | 0x20 | MATCH | draw: `func_002A6BF0()` |

### staging/tu_00221B50.c (the swing trails)

| function | size | result | note |
|---|---|---|---|
| func_00221B50 | 0x80 | MATCH | take a free slot; `r = NULL` single return; the search loop indexes D_005906B0[D_0039C670] |
| func_00221BD0 | 0x70 | MATCH | end a slot; `D_0039C670 >= f->idx` (value compare `sltu v1; bnez`) |
| func_00221C40 | 0x670 | MATCH | start def->n slots; union template copy, vu0CopyVector, LCG inline |
| func_002222B0 | 0x4A0 | MATCH | step one slot; clamp `a < 0 ? 0 : a`, rows loaded before columns |
| func_00222750 | 0xC0 | MATCH | clip test, `static` (draw-all keeps its packet pointer in a1 then) |
| func_00222810 | 0x750 | MATCH | write one slot's VU1 packet; copies with the pointer advanced first |
| func_00222F60 | 0x90 | MATCH | clear all (effect.c) |
| func_00222FF0 | 0x50 | MATCH | start definition id at a position; `int r = 0; if (id < 7) r = ...; return r;` |
| func_00223040 | 0x40 | MATCH | start definition id on a character (tu_002488C0.c) |
| func_00223080 | 0x60 | MATCH | step all (effect.c) |
| func_002230E0 | 0x170 | MATCH | draw all: packet head through two word-group inlines, `f` before `i` |
| func_00223250 | 0x20 | MATCH | `func_00221BD0(f)` (tu_002488C0.c) |

## Parked

None.

## New idioms (for guide §6 at the promotion)

- *The packet pointer advanced before each block copy*: the original computes the next
  pointer (`addiu a0, s1, 0x40`, then `a1 = a0 + 0x40`, ... alternating registers) **before**
  each `lq / sq` block of vu0CopyMatrix / vu0CopyVector, and the words after the last copy are
  stored on the new base. `{ u32 *q = p; p += 16; vu0CopyMatrix(q, src); }` matches
  (func_00222810); `vu0CopyMatrix(p, src); p += 16;` folds the offsets into the next stores
  (98.5%), `p += 16; vu0CopyMatrix(p - 16, src);` and an inline returning `p + 16` are far
  worse (73.6% / 62.7%, "inconsistent").
- *An adjacent `lq $a2 / sq $a2` pair is vu0CopyVector*, also for a plain struct copy into
  a slot field (`vu0CopyVector(&f->pos, pos)`; `f->pos = *pos` stores at `0x90(v0)` and
  shifts the registers of everything after: 92.0% -> MATCH, func_00221C40). vu0.h says so;
  worth repeating where struct copies are discussed.
- *Two byte tables multiplied*: the original's register order of the two table bases follows
  the order of two int locals, not the order of the operands: `int r = D_00378140[k]; int c =
  D_003781B0[k]; ... c * r` (func_002222B0); in func_00222810 the other order (`cols` first)
  matched - write them as locals and try both orders.
- *A clamp to zero with the branch over the store*: `a = a < 0 ? 0 : a;` gives `bgez; b; li 0`
  (the original); `a = a >= 0 ? a : 0` gives `bltz` (93.3%), `if (a < 0) a = 0;` if-converts
  the shape away (78.0%).
- *`T *r = NULL; if (cond) { ... r = ...; } return r;`* for a function whose original puts
  `daddu v0, zero, zero` in the delay slot of the first test and has one epilogue
  (func_00221B50, 0x222FF0, 0x223040); the early `return NULL` form is 82.4%.
- *A loop searching a global index* (`for (; D_x < 4; D_x++) if (tbl[D_x].on == 0) break;`):
  MWCC walks it with a pointer of its own; a pointer IV written in the C (`p = r; ... p++`) is
  93.8%.
- *Two `if`-tested floats `x > 0.0f || x < 0.0f`* give the original's `c.le.s; bc1f; c.lt.s;
  bc1f` pair (func_00222810, before vu0Micro60 / vu0Micro80).
- *Float words stored as words*: `pk->v[i].st[0] = *(u32 *)&s;` keeps s / t in stack slots
  (`swc1` then `lw`, the original's 0xC8 / 0xCC) - the vertex fields are u32 arrays.
- *A u8 compare of an int field*: `(u8)f->kind == 0x2E` and passing `f->kind` to a `u8`
  parameter read the field with one `lbu` (the field is an `int`, stored with `sw` in
  func_00221C40).

## Promotion list: staging/tu_0015FFD0.c

- `config/units.csv`: `tu_0015FFD0,c,0x15FFD0-0x161110,0x376E40-0x376E60,,` between
  `tu_00151020` (0x151020-0x15FB70; the asm rows 0x15FB70-0x15FFD0 follow it) and
  `StateInitialize` (0x161110). `tools/rodata_range.py --staging staging/tu_0015FFD0.c`:
  `rodata 0x376E40-0x376E60`, jtbl_00376E40 ok (used by func_00160000). The other
  "outside the row" lines are D_00389094 .. D_003890B0, folded offsets into the message
  table D_00388EC0 (entries 117-119, 121-124; extern, another unit's .rodata).
- Data, extern in staging: .sdata 0x39BF70-0x39BF78 (D_0039BF70 u32, D_0039BF74 /
  D_0039BF75 / D_0039BF76 u8) - the file map's row of this unit; it can own them at the
  promotion. Others' data read: D_005F4200, D_004E2FCC .. D_004E2FD2, D_004E584B / 4C,
  D_0043FA00 (pads, types.h), D_0039C894 (mode block, types.h).
- Linkage: global func_0015FFD0 (saveload.c `void func_0015FFD0(int)`), func_0015FFF0
  (types.h `void func_0015FFF0(int)`; StateBattle.c, StateDemo.c), func_00160720 (the file
  map marks it DR - read from data). The entries func_00160390, 0x160610, 0x1607E0, 0x160800,
  0x1610E0, 0x1610F0 are address-taken (DA: a state table in .data); StateInitialize.c
  keeps its own entries `static` - the same may work here, check at the promotion.
  func_0015FFE0 and func_00160000 are only called inside the unit: static candidates.
- Prototype disagreement: **func_001C5F00** is `u8` in StateDemo.c (its definition); this
  unit declares `int func_001C5F00(void)` locally - the original tests the result without
  an `andi` (func_00160390). Keep the local view or give the definition an `int` return if
  StateDemo.c still matches.
- Headers used: SeManager.h, SceneTitle.h, SceneCharaSel.h, SceneStageSel.h, tu_0017BFE0.h,
  tu_003524F0.h (all existing). Local prototypes of asm callees: func_002A37A0 / 37B0 /
  38E0 (u8 / void), func_002A6680(u8), func_002A6900 (u8), func_002A6A90, func_002A6BF0,
  func_002AD960, func_002B4FC0, func_001A52A0(u8 *), func_001A5640(u8 *, u8 *).

## Promotion list: staging/tu_00221B50.c

- `config/units.csv`: `tu_00221B50,c,0x221B50-0x223270,,,` between the one-function asm
  row tu_00221AA0 (0x221AA0-0x221B50, after `StgAmbient` 0x21E350-0x221AA0) and `im_main`
  (0x223270). No .rodata (`tools/rodata_range.py --staging`: "its C functions use no
  .rodata"); D_00378140 / D_003781B0 are effect.c's byte tables (declared there `extern u8
  D_00378140[]` with "also tu_00221B50"), extern here too.
- Data of the unit's own file-map rows, all extern in staging (it can own them at the
  promotion; each row ends where im_main.c's begins):
  .data 0x369BA0-0x369F60 = D_00369BA0[7] (T221Def, 0x80 each; func_00222FF0 / 0x223040),
  D_00369F20 (the VU1 packet head, 3 qwords; func_002230E0), D_00369F50 (a vector, read as
  the union T221VU; func_00221C40); .sdata 0x39C0EC (D_0039C0EC, free slots);
  .sbss 0x39C670 (D_0039C670, the lowest slot that may be free); .bss 0x5906B0-0x597AB0
  (D_005906B0[4], T221Fx 0x1D00 each). refs.py: every one of them is used only by this unit.
- Other data: D_00359570 (the VU1 micro program), D_003689F0 (u64 TEX0 per texture id;
  effect.c, tu_00342260, tu_00217F50 read it too), D_0039C568 (effect.c's pass), D_0039C4C0
  (camera, types.h).
- Linkage: global func_00222F60 / func_00223080 / func_002230E0 (effect.c declares all
  three `void (void)` - agree), func_00222FF0 (tu_00257480.c, tu_00258A10.c through
  types.h), func_00223040 / func_00223250 (tu_002488C0.c), func_00221BD0. Static:
  func_00222750 (required for the draw-all's registers). Static candidates (only called
  inside the unit): func_00221B50, func_00221C40, func_002222B0, func_00222810.
- Prototype disagreements:
  - **func_00222FF0**: types.h says `void func_00222FF0(int, QVec *)`; the definition returns
    func_00221C40's result (`int`). The staging file renames the types.h prototype around the
    include (`#define func_00222FF0 t221_func_00222FF0_void` / `#undef`). At the promotion:
    make types.h say `int` (callers ignore the result) and drop the rename.
  - **func_00249EB0 / func_00249F50** (tu_002488C0.c): defined with `T24Obj *`; this unit
    passes its `T221Fx *` (declared locally with T221Fx). **func_00223250**: tu_002488C0.c
    declares `void func_00223250(T24Obj *o)`, the definition takes `T221Fx *`. A shared tag
    (T24Obj is tu_002488C0.c's view of the slot) or `void *` would settle both.
  - func_00223040: agrees with tu_002488C0.c (`int func_00223040(int id, Chara *c, u8 k)`).
- Headers used: types.h, macros.h, vu0.h, effect.h (func_001D2E10), SecretsScene.h
  (func_001FA700). Local types T221Def / T221Vtx / T221Pk / T221Fx / T221VU / T221Bool and
  the inlines t221_rand (as Field.c's fld_rand), t221_w4 / t221_w2 (packet words).

## Unit boundary: tu_0015FFD0

One row = one source file, **neither tu_00151020.c's tail nor StateInitialize.c's head**.
It is a State file of its own: the title screen (init 0x160390, exit 0x160610, the extra
entries 0x160720 / 0x1607E0, update 0x160800, the empty 0x1610E0, draw 0x1610F0) - the same
entry set as StateInitialize.c, which has its own set and its `__FILE__` "StateInitialize.c"
(and its own .rodata 0x376E60). tu_00151020.c is battle / character code (its .text ends at
0x15FB70; the asm rows tu_0015FB70 .. tu_0015FE20 sit in between). The previous row
tu_0015FE20 (asm, 5 functions) is another small state using the mode block, but it shares
no data and no calls with this row. Data order agrees: .rodata 0x376E40 (this jump table)
after tu_00151020's (to 0x376E40) and before StateInitialize.c's 0x376E60; .sdata
0x39BF70-0x39BF78 is this row's alone.

## Unit boundary: tu_00221B50

One row = one source file. One subject (the four trail slots, their definitions and their
VU1 packet), every data row of its own used only here, no call to or from StgAmbient.c or
im_main.c; callers are effect.c, tu_002488C0.c, tu_00257480.c and tu_00258A10.c. Its data
rows follow StgAmbient.c's in every section (.data from 0x369BA0, .sdata 0x39C0EC, .sbss
0x39C670, .bss from 0x5906B0) and end where im_main.c's begin, so the data cannot be
StgAmbient's. **The one-function row tu_00221AA0** (0x221AA0-0x221B50) between them has no
data of its own, calls StgAmbient.c's func_002211D0 and builds a GS fog-colour packet - it
looks like StgAmbient.c's tail (StgAmbient.c's units.csv range stops at 0x221AA0); it is not
part of this unit (no shared data or calls with it).

## What remains

- Nothing of item 262. Open for the review: tu_00221AA0 as StgAmbient.c's tail (above).

## For the next review

- Item 262 is from scratch: two new rows for config/units.csv (above) - boundary review
  needed before the promotion.
- Two types.h / caller fixes at the promotion: func_00222FF0 `int`, and one type for the
  slot shared by tu_002488C0.c (T24Obj) and this unit (T221Fx).
- func_001C5F00: `u8` definition (StateDemo.c) vs. the `int` view this unit needs.
