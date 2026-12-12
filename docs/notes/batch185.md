# Batch 185 (real build): tu_00167600's remainder, its boundary, linkage of the unswept units, parked functions with new linkage

## Summary

- **Step 1: tu_00167600 17 -> 27 of 30 in C** (+10 functions, 0x1C20 bytes): the three parked
  ones matched (func_00169A70, func_001676C0, func_0016A420 - nonmatching/tu_00167600/ is gone)
  and all seven smaller VU0 / FPU / recursive ones (func_001692B0, func_0016A740, func_0016A910,
  func_0016AA40, func_00169580, func_0016A1A0, func_0016ABA0). Left in asm: func_00167AD0
  (0x1000), func_00168AD0 (0x7E0), func_00169C30 (0x570) - the queue's "only if everything else is
  done" ones. func_001676C0 and func_00169580 became static (`tools/static_scan.py`; their only
  callers are the unit's asm func_00167AD0 / func_00169C30). **49.363% (3251 functions, 106 C
  units)**, sha1 OK.
- **Step 2: the boundary** of tu_00167600 with tu_001652F0 / tu_0016B1C0: no callee must be static
  for a neighbour, the data order follows the text order; only code-style hints (tu_001652F0
  shares the T167E access form and the troop test). Rows unchanged; see "Unit boundary" below.
- **Step 3: 293 functions became static** - 273 in the 26 units the earlier sweeps skipped, the
  16 "header-declared" candidates of batch 179 (all only named in header comments), 4 of
  cmnparts.c (prototypes taken out of cmnparts.h) and file.c's func_00102850 (out of linkdata.h;
  counted in the 273). 7 stay global (static breaks a matched caller: the 6 of the table and cmnparts func_001B2820). harness_all: 106 units
  clean; the parked scores of the nine touched parked folders unchanged.
- **Step 4: StateShop func_002DEA60 matched** (99.8% -> MATCH, a block local for the bne operand
  order) - 49.4%+ (see the commit line); func_002DF5C0 (76.4%) and func_0014F880 (81.2%) one run
  each, no change.
- Not reached: step 5 (the three cheap forms on parked files) and tu_00167600's three large
  functions.

## Step 1: tu_00167600

| function | size | before | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_00169A70 | 0x1C0 | parked 97.3% | 1 (5 versions) | `mv = &p->m;` - the dead `Mov *mv` (= &o->m) reused for p's grab links; Chara f120 / f144 as types.h members (the `CH_AT` cast macro is gone) |
| func_001676C0 | 0x270 | parked 95.5% | 2 (24 versions) | the blade read into `p` already in the first branch's test (`p = w->r50[1]; if (p != NULL ...`), the last loop reusing `i` / `p` |
| func_0016A420 | 0x270 | parked 64.9% | 2 (16 versions) | `t = &e->f80; q = &e->f98;` before the roll (92.2%), the troop maximum in a local `mx` |
| func_001692B0 | 0xA0 | asm, VU0 | 2 | `int k` (the call's andi); vu0ApplyMatrix + vu0ScaleVector(1 / w) |
| func_0016A740 | 0xE0 | asm, VU0 | 3 (7 versions) | `QVec pos` declared before `QVec q[5]` (stack order); the last float argument read into `rad` first |
| func_0016A910 | 0x130 | asm, VU0 | 3 (37 versions) | volatile abs.s helper; `s` before `h`; `{ f32 y = c->f80.y; h = 0.5f * y; }` |
| func_0016AA40 | 0x160 | asm, VU0 | 2 | the form of func_0016A910 plus `if (10.0f > fabs(r - hr)) return func_0016A910(...)` |
| func_0016A1A0 | 0x280 | asm, FPU | 2 | ItemModel.c's item-0 code: an enum side `pl` with its default assigned before the if chain |
| func_00169580 | 0x330 | asm, FPU | 2 (23 versions) | the troop compare as a u8 flag (batch 183 idiom 7); `p->f1BA > 4` |
| func_0016ABA0 | 0x380 | asm, recursive | 1 (4 versions) | `t167_boss()` with if / return 1 / return 0; `t167_held()` as a value |

Types added in the unit: T167Rec `cur[2]` / `old[2]` (Weapon.c's WpRec), T167Obj `f8A` / `f8C`
(attack / defence s16), T167Sub `f13` (0xAB guard level), `enum T167Side`, the inlines
`t167_on` (ItemModel.c im_on), `t167_fabs` (volatile abs.s), `t167_boss`, `t167_held`; externs
`D_0037A30F` (ItemModel.c's declaration), prototypes func_0016C7B0 (Weapon.c's definition),
func_001C5EC0, func_0029D4D0, func_0029D760 (asm owners).

Prototype notes: MotionManager.c declares `int func_0016ABA0(Chara *p, Chara *o, int k, int m)`
- the third argument is the hit record (`T167Mot *`, read at 0x28 / 0x2C) here. Not changed
(MotionManager.c's callers pass an int they got as one; same code), recorded for a later header.
func_0016AA40 takes `(Chara *o, QVec *p, void *unused, QVec *out, f32 r, f32 hr)` - a2 is not read.

New idioms: guide §6 "tu_00167600 to 27 of 30 (batch 185)".

## Step 2: Unit boundary (tu_001652F0 | tu_00167600 | tu_0016B1C0)

Question: are the three rows one source file, two or three? Answer: **no hard evidence either
way; the rows stay as they are** (no row changed).

- **Static callees across a row edge: none.** `tools/users.py --unit-funcs` on all three rows:
  every function of tu_001652F0 and of tu_0016B1C0 has callers outside the three rows, so none
  has to be static for a neighbour. The calls that cross an edge are all to widely used globals:
  tu_001652F0 -> tu_00167600 func_0016AF20 / func_00169350; tu_00167600 -> tu_001652F0
  func_00166C40 (from func_0016AF70; MotionManager calls it too); tu_00167600 -> tu_0016B1C0
  func_0016B230 (17 units) / func_0016B370 (4 units); tu_001652F0 -> tu_0016B1C0 func_0016B260
  (func_00165A90, func_00165DC0) and func_0016B680 (func_00165DC0).
- **Data order follows the text order** and says nothing more: `.data` tu_00161620 0x362EE0,
  tu_001652F0 0x362F10-0x363010 (D_00362F10 / 50 / 90 / FD0), tu_00167600 0x363010-0x363040
  (D_00363010, read by the asm func_00168AD0), tu_0016E9E0 from 0x363040; `.rodata` only
  tu_001652F0's two jump tables 0x376ED0-0x376F08, then Weapon's 0x376F08. tu_00167600 and
  tu_0016B1C0 have no `.rodata`, tu_0016B1C0 no data at all - a gap in data between two rows is
  not available as a split point.
- **Code style (weak hints):** tu_001652F0 reads the unit record of D_004E5BE0.e[o->f178] in the
  same unfolded form as tu_00167600 (`ori at, 0xFD60` / `0xFDE0` plus a displacement, the T167E
  view) and has the same `MIN(f0 / 4, 50)` troop test as func_00169580 (func_00165DC0) - a hint
  that tu_001652F0 and tu_00167600 are one file (or share a header inline). tu_0016B1C0's
  func_0016B230 / func_0016B260 read the record's fB8 through the folded form (`lui 1;
  -0x1E8`, offset 0xFE18), and tu_00167600 tests fB8 & 2 inline (func_0016A1A0 / func_0016A420)
  rather than calling func_0016B260 - a weak hint that tu_0016B1C0 is a separate file. Neither
  neighbour uses tu_00167600's LCG (`0x41C6`); tu_001652F0 uses the scratchpad (0x7000xxxx) ten
  times. tu_0016B1C0's func_0016B2A0 reads Chara f140 as a pointer (types.h: `int f140`).
- Next if someone wants to decide it: write a tu_001652F0 function that calls a tu_00167600
  inline (the troop test) and see whether the unit's T167 types fit it unchanged.

## Step 3: linkage of the unswept units

`tools/static_scan.py` over the 46 C units without a parked folder (batches 177 / 179 swept only
the units with parked files): 279 candidates in 26 units. Applied with `tools/make_static.py`
unit by unit (scratch script: all of a unit's candidates at once, and on a failure one at a time,
keeping each only if `mwcc_try.py --data` still showed the whole unit matching). **273 functions
became static**, 6 stay global because static breaks a matched caller in their unit (the caller
in parentheses; most of them an inlining or a kept register across the call). These units have
no parked files, so `tools/check_parked.sh` has nothing of theirs to score. The function names
below drop the `func_` prefix.

| unit | static | functions | kept global (which match broke) |
| --- | --- | --- | --- |
| ItemModel | 0 | - | func_00254FD0 (func_00255030) |
| tu_00241190 | 1 | 00241190 | - |
| tu_00243DB0 | 1 | 00243DB0 | - |
| ModelManager | 14 | 001C41E0 001C4220 001C42A0 001C4BA0 001C4FC0 001C5550 001C5CC0 001C5CE0 001C5D00 001C5D20 001C5D40 001C5D60 001C5DA0 001C5DC0 | - |
| ModelSugo6 | 31 | 002E6190 002E6330 002E6370 002E6460 002E67E0 002E6EA0 002E70D0 002E7580 002E7690 002E78E0 002E79A0 002E7BC0 002E7CE0 002E7D30 002E7ED0 002E7F30 002E7F60 002E7FA0 002E8050 002E8110 002E8280 002E8420 002E8500 002E8570 002E86D0 002E87D0 002E8870 002E88B0 002E8A30 002E9060 002E9080 | func_002E76F0 (func_002E8D30) func_002E8170 (func_002E8D30) |
| MotionManager | 11 | 001713B0 00171540 00171650 00171860 00172CD0 00178AA0 0017AA40 0017AB00 0017ABC0 0017ACE0 0017B140 | - |
| SceneChapterTitle | 15 | 00355230 003554A0 00355810 00355870 00355CE0 00355DC0 00355E00 00355E30 00355F50 00355F60 00355F80 00355FB0 00355FE0 003560C0 003560D0 | - |
| SceneMugenSel | 16 | 00323930 00323970 003239C0 00323A30 00323A80 00323AD0 00323B20 00323B70 00323DE0 003246D0 00324E20 00324F80 003253A0 00325450 003255E0 003256E0 | - |
| StateDemo | 7 | 001C5F40 001C6010 001C64D0 001C64E0 001C6510 001C6760 001C6770 | - |
| StateInitialize | 8 | 00161110 001611A0 001612E0 001613D0 001613F0 00161420 001615A0 001615B0 | - |
| Weapon | 5 | 0016C190 0016D890 0016DB50 0016DBC0 0016DBE0 | func_0016BFB0 (func_0016D330) |
| ev_config | 19 | 00216810 00216860 00216890 002168B0 002168D0 00216920 00216970 002169C0 00216A10 00216C90 00216CC0 002173F0 00217500 00217570 002175D0 00217710 002177D0 00217860 002178D0 | func_00217640 (func_00217690) |
| file | 4 | 001023E0 001025E0 00102830 00102850 | - (00102850: its linkdata.h prototype moved into file.c) |
| font | 3 | 00146310 001463B0 00147930 | func_00146370 (func_001471D0, func_001475B0) |
| tu_00161620 | 2 | 00161790 00161920 | - |
| tu_001DDC50 | 6 | 001DDD50 001DDF60 001DE0A0 001DE500 001DE570 001DE860 | - |
| tu_001DEA00 | 1 | 001DF190 | - |
| tu_00212E40 | 28 | 00212E40 00213000 00213260 002133F0 00213630 002138E0 00213A00 00213BA0 00213D00 00213E20 00213EF0 00214090 00214180 002141E0 00214250 00214340 002143B0 002145F0 002146D0 00214840 00214970 00214CA0 00214DC0 002150D0 00215310 00215550 002156B0 00215780 | - |
| tu_00240CE0 | 4 | 00240CE0 00240EB0 00240F30 002410B0 | - |
| tu_002413E0 | 23 | 002413E0 002416F0 00241730 00241840 00241A40 00241A80 00241DC0 00241E00 00241E40 00241E90 00241ED0 00241FC0 00242130 00242640 00242B60 00242D50 00243150 002433A0 002437C0 00243800 00243860 002438F0 00243AA0 | - |
| tu_002488C0 | 12 | 002488C0 00248900 00248C30 00249090 002493A0 002496C0 00249960 00249A30 00249AD0 00249B90 00249BD0 00249C10 | - |
| tu_002E9440 | 22 | 002E9440 002E94F0 002E9B50 002E9C40 002E9DB0 002E9FA0 002EA0C0 002EA290 002EA390 002EA400 002EA480 002EA650 002EA670 002EA690 002EA700 002EA830 002EA910 002EB110 002EB3B0 002EB560 002EB670 002EB7B0 | - |
| tu_002F3C20 | 5 | 002F44C0 002F47D0 002F48A0 002F4970 002F4AF0 | - |
| tu_002F5C40 | 13 | 002F5C40 002F5FF0 002F62F0 002F6430 002F6540 002F6680 002F6840 002F6AC0 002F6AE0 002F6BF0 002F6C90 002F70B0 002F72A0 | - |
| tu_002F75C0 | 2 | 002F7800 002F8690 | - |
| tu_00343F40 | 20 | 00343F40 00344200 00344250 003442D0 00344370 00344530 003447B0 00344850 003449B0 00344C00 00345150 00345430 00345590 003457E0 00345850 00345B40 00345C90 00345D50 00346020 00346140 | - |

The 16 candidates that batch 179 listed as "declared in a shared header" (`docs/notes/batch179.md`,
What remains) are **all only named in comments** of those headers (Field.h, types.h,
sugoroku.h, MiniMap.h, ScenePreBattle.h, SceneCharaSel.h / SceneMugenSel.h, tu_00234E40.h,
tu_002ED2E0.h) and of other C files - no prototype had to move. `make_static.py` flags
func_0018D520 because types.h has `func_0018D520 (batch 23)` in a comment (its header check is a
`name\s*\(` regex). All 16 became static; `check_parked.sh` over the nine parked folders of these
units (25 files) gives the same 25 scores before and after:

| unit | static | functions |
| --- | --- | --- |
| Field | 4 | 0018CCD0 0018D520 0018E5C0 0018FCA0 |
| PartsSugo6 | 1 | 002948C0 |
| StateBattle | 1 | 001D9300 |
| StatePreBattle | 3 | 0022FB10 002336A0 002345D0 |
| StateShop | 2 | 002DD770 002E5BD0 |
| effect | 2 | 001C6AB0 001D02B0 |
| im_manager | 1 | 002254F0 |
| tu_00151020 | 2 | 00155830 00157F00 |

Two more with a real prototype in a shared header, found by the same scan: cmnparts.h declared
cmnparts.c's func_001B1300 / func_001B1360 / func_001B1410 / func_001B2600 / func_001B2820, which
no other unit calls. The first four became static (prototypes removed from cmnparts.h); static
func_001B2820 breaks func_001B2840 (81.8%, comp 93 vs 99: inlined), so it stays global with its
header line. linkdata.h's func_00102850 (file.c's load by path; only file.c calls it) became
static with a static prototype in file.c.

Totals: 273 + 16 + 4 = **293 functions static**; still global although static_scan lists them:
the 6 in the table above, cmnparts func_001B2820, and batch 177's sixteen (`docs/notes/batch177.md`)
plus RelayCamera func_00343B00 / tu_001F6F20 func_001F9580 (batch 179) and tu_0033BE60's
func_0033BEB0 / BFB0 / C2D0 (batches 180-181) in the parked units. `tools/harness_all.py`: 106
units, bad 0; `tools/dk.sh ninja`: sha1 OK.

## Step 4: parked functions with new linkage

| function | before | runs | result |
| --- | --- | --- | --- |
| StateShop func_002DEA60 | 99.8% (1 bad) | 2 (12 versions) | **MATCH** - the item's f8 read into a block local for the equality test: `{ int c = it[k - 1].f8; if (c == SHOP_CNT(i) + 1 && i > id) break; }` gives `bne v1, a1`. Seven spellings of the compare itself (swapped operands, `!=`, casts, if / else if, one `||`, a nested if) all stayed at `bne a1, v1`; the count + 1 in a local too. Now C in src (nonmatching/StateShop/func_002DEA60.c removed); guide §6 "Compare of two loaded bytes with swapped `bne` operands" has the case |
| StateShop func_002DF5C0 | 76.4% | 1 (18 versions) | no change: p as int / u32 / s32, k as int / u32, trig / rep as int / u16 / u32 - all 76.4%. The class is p in t1 against ours t0 from the first instruction (batch 79's residual 1); not a type question |
| tu_00147B30 func_0014F880 | 81.2% | 1 (9 versions) | no change: the head inline given the colour pointer or a struct of four u8 (`col->a`) instead of the u8 alpha, and the alpha store moved (m before b, the store after tex) - 70.0-81.2%, the original 81.2% best. The `andi t0, t0, 0xFF` in place of col[3] still open |

Step 5 (the three cheap forms on parked files) and the three large tu_00167600 functions were not
reached.

## What remains

- tu_00167600: func_00169C30 (0x570), func_00168AD0 (0x7E0, reads D_00363010), func_00167AD0
  (0x1000) in asm - the unit's types (T167Rec / T167Obj / T167Sub / T167Mot) and helpers are in
  place for them.
- Item 185's step 5 not started: the three cheap forms (a Chara word through its pad array, the
  SPR macro in every expression, `[(u32)k]`) on parked files, at most 6 functions.
- StateShop func_002DF5C0 76.4% (p in t1 / ours t0 from the first instruction), tu_00147B30
  func_0014F880 81.2% (the in-place `andi t0, t0, 0xFF` of col[3]).
- Linkage: cmnparts func_001B2820 and the 6 of step 3's table stay global (static breaks a
  matched caller); the static scan now has nothing left that is not explained.

## For the next review

- **The whole tree has been swept for linkage now** (batches 177 / 179 / 185): what static_scan
  still lists is a function whose static form breaks a matched or parked caller - that is
  evidence the original had it global (or the caller's C is not yet the original's).
- `tools/make_static.py`'s header check is a `name\s*\(` regex and takes comments such as
  `func_0018D520 (batch 23)` for a declaration (a false "HEADER:"); batch 179's "15 header-declared"
  were all comment mentions. Worth a one-line fix (strip comments before the check) - not done
  here (tools/ is shared; the fix is small but changes a tool other agents use).
- func_002DEA60's last miss was a `bne` operand order that no spelling of the compare moved; a
  block local for the loaded operand did. The guide had the rule (batch 13) for two loaded bytes;
  it holds when the other operand is computed too.
