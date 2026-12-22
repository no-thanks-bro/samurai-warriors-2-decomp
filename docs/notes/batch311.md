# Batch 311: real build - the fix files of studies 320 / 322, and two list parts

## Part E

### Summary

The seven fix files of study 322 (Parts C / E / F / G) are in: **+7 functions, 2,816 bytes, all MATCH**. Bullet, StateConfig,
tu_0017CEA0 and tu_0023C8C0 have no asm function left. cmnparts has one (func_001AF1F0, parked at 81.2%), StatePostBattle two
(func_0022BEA0, func_0022DAF0, both parked).

| address | unit | size | was | linkage | unit edit |
| --- | --- | --- | --- | --- | --- |
| 0x17CFA0 | tu_0017CEA0 | 0x120 | 66.7% | global (MotionManager.c) | `#include "vu0.h"` |
| 0x1B0150 | cmnparts | 0x100 | 96.8% | global (cmnparts.h) | the two scales of the static func_001AF990 between alpha and f |
| 0x1B4B70 | Bullet | 0x60 | 85.7% | global (tu_00151020.c) | BulletOwner.f1A |
| 0x1EA8C0 | StateConfig | 0x1F0 | 82.1% | static | none |
| 0x1EAAB0 | StateConfig | 0xC0 | 57.8% | static | none |
| 0x22BD20 | StatePostBattle | 0xE0 | 70.4% | static | none |
| 0x23FD00 | tu_0023C8C0 | 0x4F0 | 99.0% | global (StatePreBattle.c) | D_0059AA60 a struct, T23Pick |

What made each match: `docs/notes/batch322.md`. The three `sed` edits of the fix files' headers were run as they stand, then one
`tools/check_fixes.py --apply` with all seven: 7 of 7 MATCH, the six units clean.

### By hand, after the apply

- `func_0015E9D0(int *out, int id)`: the prototype is in `include/types.h` now, next to func_002EACD0; the local ones of Bullet.c and
  tu_0024D360.c are gone.
- StateConfig: the fix file's local prototype of func_001036C0 is gone (`include/tu_00103060.h` has it, through types.h). The argument
  is `off` there (0 = vibration on), so the local `on` of func_001EA8C0 is named `off` and its enum CfgBool / CFG_NO / CFG_YES.
- Three functions static (`tools/make_static.py`): the two of StateConfig and func_0022BD20. `tools/static_scan.py` also lists
  func_001B0150 (the shared header declares it, like its siblings; not tried static) and func_001B2820 (known: static, it is
  inlined, batch 241).
- Head comments of the units brought up to date; stale `asm` marks out of `include/tu_0023C8C0.h` and tu_00151020.c.
- The guide: nine idioms at the end of `docs/guide/idioms.md` with their index lines; the class "a duplicated division the original
  does not CSE" rewritten with its second solved case (`docs/decomp_guide.md` and `procedure.md` section 8, the two old entries on
  0x22BD20, the one on func_001AF990).
- `docs/parked_triage.md` rebuilt: 161 files (172 before; the last rebuild was older than batch 309's later parts).

### Checks

`tools/harness_all.py`: 238 units, 0 bad, after all edits. `tools/check_parked.sh`: no BROKEN file.

### For the next review

- The rebuilt triage marks four parked files `WAITS` for fix files of the running study: func_002C44C0 and func_002C4840 (tu_002C2160),
  func_00166C40 (tu_001652F0), func_001F6A10 (tu_001F5F00). They were not touched here and need an apply part.
- func_0029A6F0 (PartsSugo6, 39.7%), the twin of func_001EA8C0, can now copy its form from `src/StateConfig.c`.

## Part G

### Summary

The four fix files of study 322 Part H are in: **+4 functions, 3,984 bytes, all MATCH**. tu_001F5F00 has no asm function left, tu_001652F0
one (func_00166FC0, parked at 72.4%), tu_002C2160 two (func_002C4DA0 85.1%, func_002C7B50 97.3%, both parked).

| address | unit | size | was | linkage |
| --- | --- | --- | --- | --- |
| 0x166C40 | tu_001652F0 | 0x380 | 77.8% | global (MotionManager.c, tu_00167600.c) |
| 0x1F6A10 | tu_001F5F00 | 0x510 | 77.2% | global (sc_ctrl.c, tu_001DB650.c) |
| 0x2C44C0 | tu_002C2160 | 0x380 | 97.3% | static |
| 0x2C4840 | tu_002C2160 | 0x380 | 97.3% | static |

What made each match: `docs/notes/batch322.md`, Part H. One `tools/check_fixes.py --apply` with all four: 4 of 4 MATCH, the three units clean,
no edit outside the functions needed.

### By hand, after the apply

- func_002C44C0 and func_002C4840 static (`tools/make_static.py`). `tools/static_scan.py` still lists func_002C3AD0: it must stay global (batch 215).
- `void func_00166C40(Chara *o)` is in `include/tu_001652F0.h`; the local prototypes of MotionManager.c and tu_00167600.c are gone, both include the header.
- tu_001F5F00: the two types of func_001F6A10 moved to the unit's type section; the head comment no longer calls it parked.
- Old "parked" mentions of the four corrected: D_0038E800's comment in tu_002C2160, the idiom on `const` tables, the header of the parked func_00166FC0
  (it now points to func_00166C40's matched form).
- The guide: the five idioms of Part H with their index lines (822 references OK). `docs/parked_triage.md` rebuilt: 157 files (161 before).

### Checks

`tools/harness_all.py`: 238 units, 0 bad, after the code edits. `tools/check_parked.sh`: 153 files, 0 BROKEN.

### For the next review

- func_00166C40's forms are in `src/tu_001652F0.c` now (study 322 Part K names the deleted fix file's forms for func_00166FC0).
- func_002C7B50 and func_001A4250 name the padding pragma: their clamps have not been tried in the select form (study 322 Part H's lead).

## Part A

### Summary

**+1 function, 2,592 bytes: func_002FF940** (tu_002F9D10, 0xA20, the sound page of the options screen; parked at 83.1% since batch 171)
**MATCH**: its table D_0038F9E0 declared `const` gave 87.9%, the sweeps after it the rest. The unit is all C now. No other parked function gains from a const table:
284 `.rodata` objects are declared without const, 29 parked functions read one, 28 of them keep their score or lose.

New tool `tools/const_tables.py` (usage in its docstring): lists the tables with their parked readers (from the original's asm); `--run` compiles
each parked function with each of its tables const, and with all of them, in copies under `scratch_const/`. The probe does the item's "one run each";
nothing outside the copies changes.

### Results

The four tables the item names: D_00378680 has 13 parked readers (no gain); D_0039B550, D_0039BE40 and D_0039BE60 have none left.

| table | declared in | parked readers (score as parked -> const) |
| --- | --- | --- |
| D_0038F9E0 | the parked file | **func_002FF940 83.1 -> 87.9, then MATCH** |
| D_0038D870 | the parked file | func_002AABA0 97.7 -> 96.4 |
| D_00378680 | types.h | func_001A1F20 30.3, func_001A3FA0 95.3, func_001A4250 68.4, func_001A63F0 71.5, func_001A6730 7.6, func_0022BEA0 46.7, func_00231C50 96.5, func_002AABA0 97.7, func_002B5960 63.8, func_002DF380 69.9, func_002E18F0 92.0, func_002E3720 88.4, func_00315430 80.9: all the same |
| D_00377320, D_00377390 | the parked file | func_0018C9A0 85.4: the same |
| D_0038D300 | PartsSugo6.c | func_0029C020 72.2: the same |
| D_00398E00 | types.h | func_0022DAF0 74.6: the same |
| D_0037F0E0 | the parked file | func_002DF5C0 76.4: the same |
| D_0037A30F | ItemModel.c, tu_00167600.c | func_001A36D0 88.7: the same |
| D_003772B0 | tu_001BF8E0.c and three more | func_001C2770 99.1: the same |
| D_003775E0, D_0037C150, D_0037C410 | Field.c, tu_00236970.c | func_002374F0 96.9, func_00238A50 91.4: the same |
| D_0037C460 | Field.c, tu_00236970.c | func_00238780 70.1, func_00238A50 91.4: the same |
| D_00377CD0 | tu_00250FD0.c and two more | func_00254090 79.0: the same |
| D_00377170 | types.h | func_00257A50 99.4: the same |
| D_0038E730, D_0038E740, D_0038E750, D_0038E790 | the parked file | func_002C4DA0 85.1: the same |
| D_00380E20, D_00380EC0 | the parked file | func_002FF940 83.1: the same |
| D_0039A000 | StateTreasures.c | func_0034FF80 98.0: the same |
| the strings D_0038D8D8, D_0038D8E0, D_0038FA28, D_00398C20, D_00398C30, D_00398C40 | - | func_002AABA0, func_002FF940, func_003205E0: the same |
| the string D_00377220 | sc_ctrl.c | func_00183A20 91.0: the same (the tool says BROKEN here; measured with the casts put into the copy by hand) |

A reader is a function whose asm names the table or an address up to 0x400 above it with no nearer declared object; a table reached through a pointer
from another function is not seen. The scores are the best version of each parked file with its C unchanged: "the same" says the const alone does nothing for
that form, not that another form with it could not match.

### func_002FF940: what made it match

7 runs, 1,542 versions (most of them two sweeps of read orders), after the const:

1. The two button packets are not one form. The chosen button: h, x, v in locals (in this order), y as `(e).y` in both places. The loop over the others: h, y, x, v
   in locals, but the height read again as `(e).h` for the last corner (the `lw` the parked header could not place). One macro for both gives 88.8% at best.
2. The last instruction (`addu a1, a1, v0`): the scaled second height in an `int` local of its own.
3. A wrong constant the parked file had: the bar of image 0x4E ends at y 0xF8, not 0xFB (three `addiu 0x400` against `0x440`).

It stays global (StateConfig.c calls it). D_004E1889 and D_0036DCF0 went to `include/types.h` (three and two C units use them); the local externs of
StateConfig.c and tu_0017BFE0.c are gone.

### func_002AABA0 (97.7%, stays parked)

The only other function that reacts to a const. One sweep of 192 versions (index casts, views of D_00388EC0, the text block as an inline; const and not): none
better; written into its header. Still open: the original keeps the u16 index and computes the address of D_00388EC0[k] a second time.

### Idioms (in the guide)

- `[order]` / `[regs]` a packet's field loads from a `.rodata` table lie between its stores, one field loaded again -> the table const first, then the locals sweep.
- `[regs]` `addu` operands of a sum of two scaled values swapped -> the last one in a local of its own.

### Checks

`tools/harness_all.py`: 238 units, 0 bad. `tools/check_parked.sh`: 152 files, 0 BROKEN. `docs/parked_triage.md` rebuilt: 156 files. D_0038F9E0 is
used by no other unit.

### For the next review

- The const list is done for the parked files as they are; a new part for it is not worth it. A parked function that reads a `.rodata` table between stores should
  have the table const before its first sweep (now in the guide).
- One slip in this session: a `git reset -q` (no path, no `--hard`) was run by mistake after an unneeded `git rm --cached`; the brief forbids it. It moved nothing
  (reflog: HEAD to HEAD), it only cleared the index, and no file or commit was lost.

## Part H

### Summary

The three fix files of study 322 Parts I, J and K are in: **+3 functions, 3,024 bytes, all MATCH**. MiniMap and tu_001652F0 have no asm function
left, PartsSugo6 two (func_00298590, func_0029C020, both parked).

| address | unit | size | was | linkage |
| --- | --- | --- | --- | --- |
| 0x166FC0 | tu_001652F0 | 0x3D0 | 72.4% | global (MotionManager.c) |
| 0x218550 | MiniMap | 0x6C0 | 74.2% | global (tu_00196E60.c) |
| 0x29A6F0 | PartsSugo6 | 0x140 | 39.7% | static |

What made each match: `docs/notes/batch322.md`, Parts I, J, K. One `tools/check_fixes.py --apply` with all three: 3 of 3 MATCH, the three units clean.

### By hand

- `config/units.csv`: the `.rodata` range of tu_001652F0 is 0x376ED0-0x376F08 (the jump table of func_00166FC0 comes from C); it agrees with the file map.
- func_0029A6F0 static, its prototype above func_0029A830 removed.
- MiniMap.c: the second prototype of func_00191070 removed (the fix brought one further up). The head comments of the three units, the comment in
  `include/MiniMap.h` and its row in `docs/guide/headers.md` corrected.
- The guide: the five idioms of Parts I, J and K with their index lines (831 references OK), the open class "a duplicated expression the original does not
  CSE" names the unsigned index. `docs/parked_triage.md` rebuilt: 153 files.

### Checks

`tools/harness_all.py`: 238 units, 0 bad, after the edits. `tools/check_parked.sh`: 149 files, 0 BROKEN.

### For the next review

- D_0058DBA8, D_0058DDE4, D_0058DE00 and D_0058DE04 are declared in tu_00181470.c and in MiniMap.c (D_0058DBA8 with each file's own buffer type), D_0058DE30
  as `ScMap` in sc_ctrl.c and as bytes in MiniMap.c. Left local, as the study says; the three float arrays could go to `include/types.h`. Not tried.
- `tools/static_scan.py` lists func_002191D0 (MiniMap) as a static candidate: only three functions of its own unit call it. Outside this part, not tried.
- Lead of study 322 Part I, not tried: other parked `[order]` files with a run of like statements could take the two reused locals.

## Part D

### Summary

**+3 functions, 2,144 bytes, all MATCH**: func_00194F50 (Stage) and the two that waited for it. Stage has three asm functions left
(func_00191570 70.6%, func_001941E0 91.0%, func_001957B0 87.3%, all parked).

| address | unit | size | was | linkage |
| --- | --- | --- | --- | --- |
| 0x194F50 | Stage | 0x1E0 | 87.3% | static (its two callers need it so) |
| 0x195130 | Stage | 0x380 | 100% standalone, waiting | static |
| 0x1954B0 | Stage | 0x300 | 100% standalone, waiting | static |

### func_00194F50: what made it match

2 runs, 432 versions (192 + 240); no order sweep was needed. The saved PCode stages (`regwhatif.py --keep`) showed the cause of the swap oz / x0: x0's
conversion stands in the same block as its MAX, so the compiler folds it and x0's clamped value gets a late number (coloured first, t0). z0's MAX is a
block further on, so z0 keeps its local's number. The original has x0 in its local's number too. Three things together:

1. the two conversions through an inline (`stageCell`) - a plain expression return, a local or a float local in it all work; an inline that
   writes through a pointer, `do { } while (0)`, an `if (0)` or a second copy of x0 do not;
2. the first upper bounds as `if (hi < x0) { x0 = hi; }`; with `x0 = MIN(hi, x0)`: 78.8%;
3. the declaration order z0, x0, ox, oz (x0, z0, ox, oz: 88.1%).

The three MAX spellings tried with it (the macro, an inline with a pointer, `do { } while (0)` around it) all match; the macro is in the source.

### By hand

- `markA`, `stageCell` and `mark2` stand in `src/Stage.c` above their first users; the prototypes of func_00195130 and func_001954B0 further down
  are gone, both are static (`tools/make_static.py`). The head comment of the unit corrected.
- The three parked files deleted; the idiom of func_00194F50 with its index line in the guide; `docs/parked_triage.md` rebuilt.

### Checks

`tools/harness_all.py`: 238 units, 0 bad, after the edits. `tools/check_parked.sh`: 146 files, 0 BROKEN. Triage: 150 files (153 before).

### For the next review

- func_00194F50 had five earlier rounds (declaration orders, an order sweep, spellings) at the same 87.3%. What helped was reading which value the
  compiler had folded, in the PCode stages. A parked `[regs]` file whose regwhatif line names a MAX / MIN temp or a converted value is worth one run with
  the conversion in an inline and the bound as an `if`. Not tried on other files here.

## Part I

### Summary

The fix file of study 324 Part A is in: **+1 function, 6,864 bytes, MATCH**: func_0022DAF0 (StatePostBattle, 0x22DAF0, 0x1AD0, was 74.6%). It stays
global (the state table holds its address). StatePostBattle has 18 of 19 functions in C; func_0022BEA0 (46.7%, parked) is its last asm function.
What made it match: `docs/notes/batch324.md`, Part A. `tools/check_fixes.py --apply`: MATCH 1714/1714, the unit's `--data` clean, the three jump tables
at their addresses. No `config/units.csv` change.

### By hand

- StatePostBattle.c: `#include "SeManager.h"` moved from the middle of the file to the top; the head comment (18 of 19, the parked line, the jump tables).
- D_004E584B (local in five units) and D_004E188E (in two) are in `include/types.h` now, the local externs gone; func_0031FE60 is in `include/saveload.h`.
- tu_0023C8C0.c keeps its local prototypes of func_00322ED0 and func_0031FE60: it calls `func_00322ED0(5)`, the header (and the definition) say `(void)`, so
  it cannot include `saveload.h`. A comment there says so.
- func_0022BEA0's parked file was BROKEN by the new prototype: its caller passes `&W.b[p]` in a1, so it has two parameters. Repaired, still 46.7%. Two forms
  tried with it in one run: every `b->` as `W.b[p].` 21.2%, `b` as the parameter itself 19.6%.
- The guide: the four idioms of study 324 Part A with their index lines (836 references OK), two rows of `docs/guide/headers.md`; `docs/parked_triage.md` rebuilt.

### Checks

`tools/harness_all.py`: 238 units, 0 bad, after the edits. `tools/check_parked.sh`: 145 files, 0 BROKEN. Triage: 149 files (150 before).

### For the next review

- func_0022BEA0: that the original never reads its second parameter is new, but it did not help the two forms above; the shift loop is still the open part.
- Lead of study 324 Part A, not tried: other parked functions with repeated record copies could take the function-level locals.

## Part C

### Summary

The order sweep below the limits of batch 309 Part A: class order from 70%, class code / flow from 85%, one seed, 26 files (the ones 309 did not run, none in
a unit of item 324). **+1 function, 712 bytes, MATCH**: func_001A52A0 (tu_001A1EB0, 0x1A52A0, 0x2D0, parked at 77.5% since batch 149; global, tu_0015FFD0.c
calls it). Two parked files got better (74.4 -> 81.3%, 81.2 -> 82.2%).

### func_001A52A0: what made it match

The six bitfields saved from D_004E18F0 / F1 into the local record in the fields' own order: g0 (the next byte) last, not between b2 and f3. The parked file's
header said that all 24 orders of the save statements had been tried; this one matches, found by the first seed. In `src/` it uses the unit's own T1ASnd (8 bytes)
for the record: with types.h's Flags4E18F0 (0x10) the frame is 0x10 too large (98.9%).

### The sweep

Columns as in `docs/notes/batch309.md`, Part A.

| unit | function | class | start | runs | seed: best (versions, ties) | result |
|---|---|---|---:|---:|---|---|
| StgAmbient | func_0021F9B0 | order | 99.6% | 3 | 3: 99.6% (300, 86) | same |
| tu_001B5390 | func_001BF3A0 | order | 91.0% | 3 | 3: 91.0% (23, 23) | same |
| tu_0030BFF0 | func_0031D9C0 | order | 84.7% | 2 | 3: 84.7% (23, 1) | same |
| tu_00147B30 | func_0014F880 | order | 81.2% | 4 | 3: 82.2% (300, 22) | **82.2%**, parked file rewritten |
| tu_0020A1F0 | func_0020B750 | order | 78.3% |  | order_sweep: no run of two assignments | same |
| tu_001A1EB0 | func_001A52A0 | order | 77.5% | 3 | 3: 100.0% MATCH (300, 1) | **MATCH, in the build** |
| StateShop | func_002DF5C0 | order | 76.4% | 2 | 3: 75.3% (11, 0) | same |
| tu_0017B170 | func_0017B170 | order | 74.4% | 5 | 3: 78.3% (300, 10) | 78.3%, then **81.3%** (below), parked file rewritten |
| Stage | func_00191570 | order | 70.6% |  | order_sweep: no run of two assignments | same |
| tu_00102A50 | func_00102BA0 | flow | 94.3% | 3 | 3: 93.1% (5, 0) | same |
| tu_00236970 | func_00238A50 | flow | 91.4% | 5 | 3: 91.4% (300, 5) | same |
| sc_ctrl | func_001898D0 | flow | 90.8% |  | order_sweep: no run of two assignments | same |
| tu_00190780 | func_001909B0 | flow | 90.5% | 1 | 3: no legal move | same |
| tu_002C2160 | func_002C4DA0 | flow | 85.1% |  | order_sweep: no run of two assignments | same |
| tu_00300360 | func_00306150 | code | 94.3% | 1 | 3: 94.3% (5, 5) | same |
| tu_001145F0 | func_00114840 | code | 93.7% | 5 | 3: 93.7% (125, 23) | same |
| tu_00114ED0 | func_00115580 | code | 93.0% | 1 | 3: 93.0% (29, 2) | same |
| tu_00353EC0 (staging, standalone) | func_00353EC0 | code | 91.3% | 1 | 3: 87.4% (1, 0) | same |
| tu_001AD1A0 | func_001ADFD0 | code | 90.4% | 7 | 3: 90.4% (300, 9) | same |
| tu_001FEBA0 | func_00202100 | code | 89.4% | 3 | 3: 89.4% (300, 33) | same |
| tu_0016E9E0 | func_0016ED30 | code | 88.9% | 2 | 3: 73.2% (1, 0) | same |
| tu_001A1EB0 | func_001A36D0 | code | 88.7% |  | order_sweep: no run of two assignments | same |
| Stage | func_001957B0 | code | 87.3% | 4 | 3: 85.8% (5, 0) | same |
| tu_00102A50 | func_00102FF0 | code | 86.7% | 1 | 3: no legal move | same |
| tu_0020A1F0 | func_00210120 | code | 85.9% |  | order_sweep: no run of two assignments | same |
| Field | func_0018C9A0 | code | 85.4% |  | order_sweep: no run of two assignments | same |

- Does it pay: order 70-99% one match and two gains of 9 files; code / flow 85-95% nothing of 17. The whole sweep took under three minutes.
- func_0017B170: 15 more seeds from the better version: 78.3 -> 81.1 -> 81.3%, the last nine nothing. func_0014F880: three more seeds, nothing.
- Left out (units of item 324): func_002AD970, func_002AABA0, func_001E7040, func_001E3580, func_001E4150, func_001E9A80, func_002AF950, func_002CF4C0,
  func_002D9EA0, func_001C0380.

### By hand

- D_004E18F2 / F4 (`u8 []`) and D_004E18F5 / F6 (`volatile s8 []`) are in `include/types.h`; the local copies in StateConfig.c, tu_0015FE20.c, tu_0023BAE0.c and
  tu_0031DDD0.c are gone. func_001A52A0's prototype is in `include/tu_001A1EB0.h`, tu_0015FFD0.c includes it.
- One idiom in the guide with its index line; `docs/parked_triage.md` rebuilt.

### Checks

`tools/harness_all.py`: 238 units, 0 bad. The two rewritten parked files compile at their header's score.

### For the next review

- A header's "every order tried" is not proof: func_001A52A0's said so. The sweep is cheap enough to run on such files anyway.
- The study lanes of items 326-334 have func_0014F880 and func_0017B170: their parked files are the better versions now.
- `tools/sweep_parked.py`: the triage's "(staging)" rows cannot be opened by --class (skipped without a word); name such a file directly.
- A slip of this session: `git reset -q` (and a `git rm --cached`) was run once by hand against the rules, on an index other agents share. The reflog shows
  it moved nothing, it came after the commit of batch 332 Part A had finished, and no work was lost.
