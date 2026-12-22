# Batch 309: real build - parked sweeps, then tu_00147B30

## Part A

### Summary

The order sweep, one seed, on the parked files of class order from 85% and class code / flow from 95%: 49 files
(31 + 18; the units of items 320 / 322 left out). **+3 functions, 2,192 bytes, all MATCH**: two straight from the sweep, one
from the sweep's better version plus one edit. StateBattle and tu_00204B00 have no asm function left. Two more parked files got
better (89.7 -> 98.8%, 97.9 -> 98.9%). The two Stage files still wait.

| address | unit | size | linkage | what made it match |
| --- | --- | --- | --- | --- |
| 0x204C50 | tu_00204B00 | 0x340 | static | `p[0] = &w;` in front of `p[1] = &y;` (the sweep; parked at 98.0% since batch 168) |
| 0x25D480 | tu_0025CDA0 | 0x200 | static | `h.f4 = &n;` in front of `h.f0 = &a->f90;` (the sweep; parked at 88.3% since batch 176) |
| 0x1D9530 | StateBattle | 0x350 | static | the else arm: `id = ...` before `W.fA = 0` (the sweep), and chara 1 through the block's own pointer, `c = &D_00484350[1];` (11 forms in one run, 5 match) |

- StateBattle's `.rodata` range is now 0x37AEE8-0x37AF20 (`config/units.csv`): it takes in the string "StateBattle.c" of func_001D9530.
- `tools/static_scan.py` still lists StateBattle func_001D8950 and func_001DAA90: known, they stay global (batch 177).
- Three idioms at the end of `docs/guide/idioms.md`, one index line each.

### The sweep

"runs" = runs of statements the tool may reorder; in brackets: versions, versions with the start's score. The files above 95% of
class order had seeds 1 and 2 in batch 307; seed 3 is new for them and changed nothing.

| unit | function | class | start | runs | seed: best (versions, ties) | result |
|---|---|---|---:|---:|---|---|
| Field | func_0018D8E0 | order | 99.3% | 5 | 3: 99.3% (300, 1) | same |
| tu_0023C8C0 | func_0023FD00 | order | 99.0% | 5 | 3: 99.0% (300, 191) | same |
| tu_00197AB0 | func_00199120 | order | 98.5% |  | order_sweep: no run of two assignments | same |
| tu_001A1EB0 | func_001A72A0 | order | 98.3% | 3 | 3: no legal move | same |
| tu_00250FD0 | func_00254940 | order | 98.0% | 3 | 3: 98.0% (3, 1) | same |
| tu_0034D1E0 | func_0034FF80 | order | 98.0% | 5 | 3: 98.0% (87, 1) | same |
| tu_00250FD0 | func_00254AB0 | order | 97.7% | 2 | 3: 95.4% (300, 0) | same |
| tu_002C2160 | func_002C44C0 | order | 97.3% | 1 | 3: no legal move | same |
| tu_002C2160 | func_002C4840 | order | 97.3% | 1 | 3: no legal move | same |
| tu_0020A1F0 | func_0020F690 | order | 97.1% | 2 | 3: 96.4% (1, 0) | same |
| tu_00236970 | func_00236970 | order | 96.9% | 3 | 3: 93.8% (18, 0) | same |
| tu_00236970 | func_002374F0 | order | 96.9% | 5 | 3: 96.9% (300, 100) | same |
| tu_0025CDA0 | func_0025D030 | order | 96.2% | 3 | 3: 95.5% (300, 0) | same |
| tu_001D5740 | func_001D5740 | order | 95.7% | 4 | 3: 95.7% (18, 1) | same |
| tu_001E2F60 | func_001E8BE0 | order | 93.9% | 4 | 3: 93.9% (97, 17) | same |
| tu_00289F90 | func_0028ADB0 | order | 93.8% | 1 | 3: 93.8% (5, 2) | same |
| tu_00245B90 | func_00247FA0 | order | 93.0% | 1 | 3: no legal move | same |
| StateShop | func_002E18F0 | order | 92.0% | 3 | 3: 90.4% (9, 0) | same |
| SceneLoading | func_003542E0 | order | 91.8% | 8 | 3: 91.8% (300, 6) | same |
| tu_0014FF00 | func_00150080 | order | 91.5% |  | order_sweep: no run of two assignments | same |
| Stage | func_001941E0 | order | 91.0% | 1 | 3: no legal move | same |
| sc_ctrl | func_00183A20 | order | 91.0% | 4 | 3: 91.0% (46, 11) | same |
| tu_00114ED0 | func_001166C0 | order | 90.4% | 4 | 3: 90.4% (58, 12) | same |
| ObjAction | func_002B9B40 | order | 89.7% | 4 | 3: 98.8% (273, 44) | **98.8%**, parked file rewritten |
| tu_001E2F60 | func_001E5D60 | order | 89.5% | 1 | 3: 88.9% (5, 0) | same |
| tu_0023BAE0 | func_0023C070 | order | 89.4% | 7 | 3: 89.4% (91, 6) | same |
| StateShop | func_002E3720 | order | 88.4% | 2 | 3: no legal move | same |
| tu_001A1EB0 | func_001A50E0 | order | 88.3% | 6 | 3: 88.3% (300, 60) | same |
| tu_0025CDA0 | func_0025D480 | order | 88.3% | 2 | 3: 100.0% MATCH (118, 4) | **MATCH, in the build** |
| tu_00103060 | func_001038F0 | order | 87.8% | 3 | 3: 87.2% (30, 0) | same |
| Field | func_0018D840 | order | 86.8% | 2 | 3: 86.8% (58, 5) | same |
| tu_001BF8E0 | func_001C2770 | flow | 99.1% | 17 | 3: 99.1% (300, 8) | same |
| tu_00332E20 | func_003379F0 | flow | 97.9% | 4 | 3: 97.9% (300, 4) | same |
| tu_00197AB0 | func_00197C10 | flow | 97.5% | 1 | 3: 92.4% (23, 0) | same |
| tu_001DB650 | func_001DBC10 | flow | 97.4% | 7 | 3: 97.4% (71, 2) | same |
| tu_002C2160 | func_002C7B50 | flow | 97.3% | 2 | 3: no legal move | same |
| tu_00236970 | func_002384D0 | flow | 97.1% | 1 | 3: 85.5% (23, 0) | same |
| tu_00346AD0 | func_00346ED0 | code | 98.8% | 4 | 3: 97.7% (300, 0) | same |
| ScenePreBattle | func_002D0970 | code | 98.2% | 1 | 3: no legal move | same |
| tu_00300360 | func_003037D0 | code | 98.2% | 5 | 3: 98.2% (300, 2) | same |
| tu_00204B00 | func_00204C50 | code | 98.0% | 5 | 3: 100.0% MATCH (300, 4) | **MATCH, in the build** |
| tu_00332E20 | func_003376F0 | code | 97.9% | 4 | 3: 98.9% (300, 44) | **98.9%**, parked file rewritten |
| tu_00151020 | func_0015EB70 | code | 97.8% |  | order_sweep: no run of two assignments | same |
| tu_0021DBE0 | func_0021DBE0 | code | 97.6% | 11 | 3: 97.6% (300, 7) | same |
| tu_00327170 | func_00329370 | code | 96.9% | 3 | 3: 96.9% (300, 28) | same |
| PartsSugo6 | func_00298590 | code | 96.6% | 7 | 3: 96.6% (300, 62) | same |
| StateBattle | func_001D9530 | code | 96.2% | 6 | 3: 97.6% (10, 0) | 97.6% by the sweep, then **MATCH** (below), in the build |
| tu_001E2F60 | func_001E4730 | code | 95.9% | 1 | 3: 70.4% (1, 0) | same |
| sc_ctrl | func_001894D0 | code | 95.7% | 1 | 1: 95.7% (46, 1); 2: 95.7% (46, 1) | same (run again after the tool fix) |
| Stage | func_00194F50 | regs | 87.3% | 1 | 1: 87.3% (300, 1); 2: 87.3% (300, 1) | same (not in the item: what the two Stage files wait for) |

- Does it pay: order 85-95% 1 match and 1 large gain of 17 files; order above 95% nothing new of 14; code 1 match and 2 gains of
  12; flow nothing of 6. Both lanes of the sweep together took under two minutes.
- Three more seeds from the better versions of func_002B9B40, func_003376F0 and func_001D9530 gave no further gain.
- `tools/sweep_parked.py`: `--not Unit,...` leaves units out; and a parked file without `#include "common.h"` keeps its own
  prototypes in front of the tag (func_001894D0 was swept from 72.3% instead of 95.7% before).

### Parked, better

- func_002B9B40 (ObjAction, 98.8%, 2 bad): only the spill slot of the parameter a0 is left (sp+0xBC, the original sp+0xB0). The
  colouring part was the order in the two arms (56 orders: `mask` not first in either arm, y before x0 in the else arm). 31 forms
  for the slot, none better; they and the next step are in its header.
- func_003376F0 (tu_00332E20, 98.9%, 2 bad): only `lhu v0; jal; daddu a0, v0` for our `lhu a0` in the delay slot is left, the same as
  in func_003379F0. 11 forms, none better (its header).

### The two Stage files

func_00195130 and func_001954B0 wait for func_00194F50 as C (they match only with it as a static function above them). It is still
parked at 87.3% (two registers swapped); its own sweep, seeds 1 and 2, gave nothing. So they stay parked. The three are 0x860 bytes:
one match gives all three.

### For the next review

- **Cheap next step**: the same sweep below this item's limits (order under 85%, code / flow under 95%, regs under 95%), one seed:
  not run, the item names the limits. func_0025D480 matched from 88.3%, so a low score does not rule a file out.
- A lead from func_001D9530: other parked files whose header says a member offset of a global array's second element folds into
  `%lo` (a search for "fold" in `nonmatching/`) - the block's own pointer given its second value.
- func_00194F50 (Stage) is worth a study part: it carries two finished functions.
- Timing: not measured from the first edit; the sweep itself 84 s and 101 s, side by side.

## Part E

### Summary

The three SceneStageSel fix files of study 320 (Parts A / B) are in the build, put in together with one
`tools/check_fixes.py --apply`. **+2 functions, 10,080 bytes, both MATCH, static**; func_002B05B0 was C already and only
has its parameters in another order. No function was written in this part, no data range and no header changed.

| address | unit | size | linkage | what made it match |
| --- | --- | --- | --- | --- |
| 0x2B1D00 | SceneStageSel | 0x1290 | static | study 320 Part A (`docs/notes/batch320.md`) |
| 0x2B2F90 | SceneStageSel | 0x14D0 | static | study 320 Part B; needs the new order of func_002B05B0 |
| 0x2B05B0 | SceneStageSel | 0x70 | static | (C before) the floats before the last two ints |

- By hand: the unit's head comment (37 of 38, the two functions, the static line, which was out of date, the two externs)
  and the comment above func_002B0550.
- The seven idioms of study 320 Parts A / B are at the end of `docs/guide/idioms.md`, with their lines in
  `docs/guide/index.md` under their classes.
- `tools/static_scan.py SceneStageSel`: 0 candidates.

### What remains in the unit

func_002B5960 only (parked at 63.8%).

### For the next review

Nothing to decide.

## Part B

### Summary

func_0014DDB0 (tu_00147B30, parked at 78.3% since batch 177) is in the build. **+1 function, 1,504 bytes, MATCH, global.** The
unit's `.rodata` range is now 0x376D50-0x376DE8 (`config/units.csv`): the function's two jump tables, `--data` OK. Not
0x376DF0, as the item and batch 305 had it: the 8 bytes at 0x376DE8 are D_00376DE8, an extern of tu_00151020 (func_001587B0),
and with the wider range the link fails (undefined reference; the first commit run). `tools/rodata_range.py` gives the right end.

| address | unit | size | runs | linkage | what made it match |
| --- | --- | --- | ---: | --- | --- |
| 0x14DDB0 | tu_00147B30 | 0x5E0 | 5 | global | the twin's form (enum second name, `!(hi < idx)`), the wrap as `-PI >= a`, one stream pointer, each arm's own locals |

The steps: the twin's form and the wrap's test 78.3 -> 90.9%; the 120 orders of the key fields changed nothing; one pointer `kp`
stepped with `kp++` instead of a second one `q` made it a register-only miss (90.9%); the flag-0 loop's `i, kp, type, n` declared
in its own block, in that order: MATCH. The item's three forms for a parked function were all variants files (1, 120, 108, 6 and
30 versions).

- It stays **global** although only func_0014E390 (same unit) calls it: with it static, func_0014E390 falls from MATCH to 69.0%.
  `tools/static_scan.py` goes on listing it.
- Three idioms at the end of `docs/guide/idioms.md`, one index line each. The parked file is deleted.

### What remains in the unit

func_0014EAC0 (Part C) and func_00149B00 (Part D). Both are fresh; the idiom of the block-local declaration order is worth a
first try where a function has a loop per arm.

### For the next review

Nothing to decide. `tools/static_scan.py` still lists func_00147FB0, func_00148000, func_00148080 and func_00148830 (also named by
batch 305); not tried here.

## Part F

### Summary

The two fix files of study 320 (Parts C / D) are in the build, put in together with one `tools/check_fixes.py --apply`.
**+2 functions, 14,720 bytes, both MATCH.** No function was written in this part; no data range, include or shared header changed.

| address | unit | size | linkage | what made it match |
| --- | --- | --- | --- | --- |
| 0x17DAE0 | tu_0017DAE0 | 0x1BE0 | static | study 320 Part C (`docs/notes/batch320.md`) |
| 0x31B3D0 | tu_0030BFF0 | 0x1DA0 | global (func_00315430, asm, calls it) | study 320 Part D |

- By hand: the head comments of both units. tu_0017DAE0's also called func_0017DAE0 the unit's "think"; it draws the unit's
  markers on the mini-maps.
- The six idioms of study 320 Parts C / D (four and two) are at the end of `docs/guide/idioms.md`, with their lines in
  `docs/guide/index.md`. The one on a product computed again is also named where the guide lists the open class of a duplicated
  expression: that entry of the index, `docs/guide/procedure.md` section 8 and `docs/decomp_guide.md` section 8.
- `tools/static_scan.py tu_0017DAE0 tu_0030BFF0`: one candidate, func_00312030 (tu_0030BFF0), which this part did not touch or try.

### What remains in the units

tu_0017DAE0: nothing, 12 of 12 functions are C. tu_0030BFF0: func_00315430 and func_0031D9C0, both parked (109 of 111).

### For the next review

- The duplicated-expression class has one solved case now (the variable reassigned for the second use). Not tried on the
  parked files of that class (StatePostBattle 0x22BD20, func_0033DA40); there it is a division, here a product.

## Part C

### Summary

func_0014EAC0 (tu_00147B30, fresh) is in the build. **+1 function, 2,512 bytes, MATCH, global** (its only caller
func_00149B00 is asm). No data range: the `.data` template D_00362D70 (0, 0, 1, 0) stays extern. And a cause for an open class:
**func_00346ED0 (tu_00346AD0, 0x570, parked at 98.8%) matches in the harness with the same form**; it is not in the build (not a unit
of this item), the matching version stands first in its parked file.

| address | unit | size | linkage | what made it match |
| --- | --- | --- | --- | --- |
| 0x14EAC0 | tu_00147B30 | 0x9D0 | global | an `if (0)` block with a vector in the second loop; the unit's t147_wrap; matrix operands as locals; h, e, i declared in this order |

What it does: places the hanging bones (group 1) of a model: their matrices from the parents', then each one's position, kept out of
the body on one of five sides and at its length from the tip. New types T147Hang (0x20, four at the head of T147Par), T147Par.f8C,
T147MatP.f8 (matrix up to date), T147VU (the template).

Runs: about 44 of `tools/mwcc_try.py` on this function, well over the item's ten, and about 45 more compiles by the script that cut
func_001718D0 down. The session also went past its 60 tool calls. After about 30 the function was exact but for the padding and the frame: the
original pads the labels of loop 1 and none of loop 2, and has 16 unused bytes in the frame. No pragma gives that mixture
(`opt_returnloopdepthinstatementvalue on` takes all padding). Scanning the whole ELF for functions with both kinds of loop and
cutting down the matched func_001718D0 by script pointed to code that MWCC removes late.

- Tried and not the cause of missing padding: the loop's form (for / while / do / goto, continue, return, switch), calls, each
  vu0.h helper, conversions, an inline body.
- What does it: `if (0) { ... }`, or a statement after `continue;` / `break;`. What does not: `int off = 0; if (off) ...`.
- The content of the `if (0)` block is a guess: the bytes only say that it used a 16-byte vector declared between `front` and
  the two leg positions.
- Three idioms at the end of `docs/guide/idioms.md`, with their lines in `docs/guide/index.md`; also named in
  `docs/decomp_guide.md` section 8 (the filled `b` class).

### What remains in the unit

func_00149B00 (Part D) and func_0014F880 (parked, 81.2%). For Part D: func_0014EAC0's arguments are (model, root matrix,
rotation matrix, frame index); the second one is on the caller's stack at sp + 0x1320, the third at sp + 0x12E0.

### For the next review

- An apply part for func_00346ED0: version `if0` of `nonmatching/tu_00346AD0/func_00346ED0.c` into the unit.
- The same form is untried on the other parked files that use the pragma or miss padding: func_002C44C0 and func_002C4840
  (tu_002C2160, both 97.3% with the pragma), func_001F6A10 (tu_001F5F00: eight unaligned labels and no padding). func_001A4250
  and func_002C7B50 name the pragma in their headers too. func_001C7E30 and func_00161920 match with the pragma; an `if (0)` may be
  the original's form there as well.

## Part G

### Summary

Apply part, no function written in it. First commit: the fix file of study 320 Part E is in the build, `tools/check_fixes.py --apply`:

| address | unit | size | linkage | what made it match |
| --- | --- | --- | --- | --- |
| 0x1BBBA0 | tu_001B5390 | 0x1EF0 | static | study 320 Part E (`docs/notes/batch320.md`) |

- `config/units.csv`: tu_001B5390 has the `.rodata` range 0x377D50-0x377DD0 (its four jump tables, all four `ok` in
  `tools/rodata_range.py`). 43 of its 44 functions are C; func_001BF3A0 stays parked.
- func_001B04F0 has its floats before `u32 *out` now, in the definition and prototype and one call (`src/cmnparts.c`), the prototype in
  `src/tu_00268030.c` and the call in the parked `nonmatching/tu_00268030/func_00268A00.c`. Kept because nothing changed:
  `tools/harness_all.py` 238 units, 0 bad; func_00268A00 63.5% before and after (the order does not help it), the two
  parked cmnparts files the same.
- The five idioms of study 320 Part E are at the end of `docs/guide/idioms.md`, with their lines in `docs/guide/index.md`.

Second commit: three fix files of study 322 and the parked match of Part C. With the first one Part G is **+5 functions, 14,544 bytes, all MATCH**
(`tools/harness_all.py`: 238 units, 0 bad; `tools/check_parked.sh`: 164 files, 0 BROKEN, every remaining score as before).

| address | unit | size | linkage | what made it match |
| --- | --- | --- | --- | --- |
| 0x2AC6E0 | SceneCharaSel | 0xE40 | static | study 322 Part A (`docs/notes/batch322.md`) |
| 0x277A00 | tu_002691D0 | 0x550 | static | study 322 Part B |
| 0x2210F0 | StgAmbient | 0xE0 | global (other units call it) | study 322 Part D |
| 0x346ED0 | tu_00346AD0 | 0x570 | global (in the unit's header) | Part C above: two `if (0)` blocks, no pragma |

- SceneCharaSel: the copy of `cs_slot` is out of `nonmatching/SceneCharaSel/func_002AD970.c` (99.4%, unchanged). No units.csv change.
- StgAmbient: func_002211D0 uses the new inline amb_slot, amb_map is gone. func_002210F0's prototype is in `include/StgAmbient.h`
  (`QVec *`, as the header's own comment planned; the header includes `types.h` for it); tu_00204B00 and tu_00208EC0 dropped
  their `void *` copies. The header of the parked func_0021F9B0 has the result of study 322 Part D.
- Made static beyond the item, both found by `tools/static_scan.py` on these units: func_00346AF0 (tu_00346AD0; its only caller
  func_00346ED0 is C now) and func_0026A520 (tu_002691D0).
- Comments by hand: the head comments of SceneCharaSel, StgAmbient and tu_002691D0, the comment above func_00346ED0.
- Guide: eight entries from study 322 Parts A / B / D (six idioms, two on method; the `vu0CopyMatrix` one of Part A was known). The open
  class "a `b` whose delay slot is filled from its target" names its two solved cases in `docs/guide/procedure.md` section 8 and
  `docs/decomp_guide.md` section 8.

### What remains in the units

tu_002691D0 (25 functions) and tu_00346AD0 (13): nothing. SceneCharaSel: func_002AABA0 (97.7%), func_002AD970 (99.4%). StgAmbient:
func_0021F9B0 (99.6%). tu_001B5390: func_001BF3A0 (91.0%).

### For the next review

- `docs/parked_triage.md` still lists the four parked files that are gone; it was not rebuilt here.
- Study 322's guide text said for the swapped loop counters "inner one first here"; that is what the fix file has (`i` is the inner
  counter) and what the guide says now.

## Part D

### Summary

func_00149B00 (tu_00147B30, fresh, the largest function left) is in the build. **+1 function, 15,456 bytes, MATCH, static.** No data
range. With it func_0014EAC0 (Part C) is static too: its only caller is C now.

| address | unit | size | runs | linkage | what made it match |
| --- | --- | --- | ---: | --- | --- |
| 0x149B00 | tu_00147B30 | 0x3C60 | 6 | static | one inline (t147_mtx: a bone's matrix through its parents) 30 times, the matrix product's asm as a macro in it |

What it does: the bone matrices of a model for frame k. The root is a copy of the matrix of a bone of the model it hangs on
(new members f1FC / f201 of T147Inst2, in the two pads), else the model's own matrix times the scratchpad matrix at 0x70000080. By `flag`: 0 = a fixed list of
bones, group 2, then group 1 (func_0014EAC0 or plain); 1 = a shorter list; 2 = none; else group 0. T147Inst2.f204 is `u32` now
(compared by `sltiu`), a counter of the calls since the set-up.

The function is 30 copies of the block that stands in the first loop of func_0014EAC0 (each has its own `chain[40]` on the stack, which
gave the count and the order). The steps (`tools/mwcc_try.py`, 23 versions in 6 runs):

- the first draft, vu0MulMatrixUnrolled inside the inline: 4.7%, 60 `jal` to the helper;
- its asm as a macro in the inline: 89.6% (the whole block as a macro: the same);
- a missed test (`m->f29 > 26` around ten bones) and `chain[n]` written out instead of a local: 99.6%;
- `e = p->f208; e += m->f2C;` for groups 1 and 2: 2 instructions left;
- `f204 > 1` unsigned instead of `>= 2`: MATCH.

Three idioms at the end of `docs/guide/idioms.md`, with their lines in `docs/guide/index.md`; `docs/guide/vu0.md` (depth-1 rule) and
`docs/guide/headers.md` name the new macro. `include/vu0.h` has `VU0_MULMATRIXUNROLLED`, and vu0MulMatrixUnrolled is written with it:
`tools/harness_all.py` 238 units, 0 bad; `tools/check_parked.sh` 164 files, 0 BROKEN.

- `tools/static_scan.py` goes on listing func_00147FB0, func_00148000, func_00148080 and func_00148830 (open since batch 305). Tried now, one
  by one: they stay global. Static, the first three break func_0014E390 (85.4 / 95.8 / 98.7%), the fourth func_0014F4B0 and func_0014FD40.

### What remains in the unit

func_0014F880 (parked, 81.2%), 64 of 65 functions are C.

### For the next review

- Large functions that are one block repeated can be cheap: worth a look at the other giants for repeated stack arrays
  (`addiu rX, sp, N` at a constant step) before they are ranked by size. `tools/next.py` ranks by twin only and showed none here.
- The depth-1 cause (a helper called, not inlined) may sit in parked files whose class is `[calls]` with a `jal` to a vu0.h helper.
