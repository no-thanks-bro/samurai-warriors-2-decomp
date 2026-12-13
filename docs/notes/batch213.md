# Batch 213 (real build): the rows 0x310490-0x313FD0 join tu_00313FD0's unit (now tu_00310490)

## Summary

Queue item 213, steps 1-3 done (step 4 had nothing left: batch 212 matched all 27 functions,
the large ones too). Two commits; progress 57.666% -> 58.351% (3521 ->
3548 functions, 122 C units), sha1 OK at every step.

- **Merge** (part 1): the file map's rows tu_00310490, tu_00312030, tu_003126C0 and tu_00312BE0
  joined tu_00313FD0's unit as one C unit **tu_00310490** 0x310490-0x31D9C0 (78 functions);
  `src/tu_00313FD0.c` -> `src/tu_00310490.c`. sha1 OK, the same progress.
- **Promotion** (part 2): the 27 functions of `staging/tu_00310490.c` (0x3B40 bytes) pasted over
  their `INCLUDE_ASM` lines: **76 of 78 C** (func_00315430 parked 80.9%, func_0031B3D0 0x1DA0
  untried). sha1 OK at the first build.
- **Data from C, all in one go**: the `.rodata` column is the one contiguous range the queue
  asked for, **0x398410-0x3986B0** (ten jump tables, D_003985F0, the four short strings,
  func_00315240's jump table), and the `.sdata` column **0x39C294-0x39C298** (func_003126C0's
  initialiser template). No function had to stay `INCLUDE_ASM` for its table.
- **Linkage**: func_003108B0, func_00311390, func_00312720 static; func_00312030 stays global.
- **func_00311E40's shared declaration** (step 3): new `include/tu_00310490.h`; the three local
  copies (StatePostBattle.c, StatePreBattle.c, StateShop.c) are gone, the callers cast. Every
  unit and every parked score unchanged.
- Functions added: 27 (0x3B40 bytes). Parked: none new.

## Step 1: the merge alone (commit e251cd3)

- `config/units.csv`: `tu_00310490,c,0x310490-0x31D9C0,0x398670-0x3986B0,,` in place of
  `tu_00313FD0,c,0x313FD0-0x31D9C0,0x398670-0x3986B0,,` (between tu_00300360 and
  BriefingCmnParts).
- `config/file_map.csv`: the `.text` rows tu_00310490 (0x310490-0x312030), tu_00312030,
  tu_003126C0, tu_00312BE0 and tu_00313FD0 (0x313FD0-0x31D9C0) joined into one row tu_00310490
  0x310490-0x31D9C0 (78 funcs); the `.rodata` rows 0x398410-0x3985F0 (tu_00310490) and
  0x3985F0-0x398940 (tu_00313FD0) joined as tu_00310490 0x398410-0x398940; the `.data` row
  0x36DFE0-0x36E280 and the `.sdata` row 0x39C294-0x39C2A0 (was tu_003126C0) renamed
  tu_00310490.
- `config/functions.csv`: tu_name of the 78 functions 0x310490-0x31D9C0 set to tu_00310490.
- `src/tu_00313FD0.c` -> `src/tu_00310490.c` (git mv), the INCLUDE_ASM paths renamed, 27
  `INCLUDE_ASM("asm/nonmatchings/tu_00310490", ...)` lines in front of func_00313FD0;
  `nonmatching/tu_00313FD0/` -> `nonmatching/tu_00310490/` (func_00315430.c, its re-run line).
- configure + ninja: sha1 OK at the first build, progress unchanged (57.666%, 3521 functions).

## Step 2: the promotion

Done with a script (`scratch_b213/step2.py`, not kept: a one-off text merge):

- Head: `#include "vu0.h"` added; the staging file's types (T310St, T310Chr, T310Off, T310Gs +
  `T310_GS`, T310Row / T310Tbl340 / T310TblD40, T310Val, T310Pl, T310Rgb / T310Col, T310Part,
  T310Vtx, T310IVec) in front of the unit's types; `extern int D_0039C3C8`; the 16 prototypes of
  tu_001A1EB0.c's stat functions (func_001A5660 .. 0x1A6070). Dropped as duplicates or now
  defined above their users: the unit's prototypes of func_00313070 and of "tu_00310490 (asm;
  tu_002ED2E0.c)" (func_00311CD0 / 0x311390 / 0x311710 / 0x3108B0 / 0x3109D0 - the same types
  as the definitions); func_001056F0 / func_001057D0 kept once.
- The 27 functions in front of func_00313FD0, unchanged from the staging file (1 run: 76 / 76
  MATCH with `--data`, every data item OK).

### `.rodata`: one range 0x398410-0x3986B0

Between the ten jump tables (0x398410-0x3985EC, functions of the front) and func_00315240's
table (0x398670) lie the glyph table D_003985F0 (0x60 bytes of words) and the strings "'",
"\"", "0", "%d" at 0x398650 / 58 / 60 / 68 (8 apart). All of them have only C users in this
unit (`tools/refs.py` / `tools/users.py`: func_00313FD0; func_00314CC0, func_00314F00,
func_00316A80, func_00316E10, func_00317500). They are now **defined in C** between the front's
last function (func_00313BB0) and func_00313FD0:

```c
const T313Glyph D_003985F0[6] = { {0x1C8, 0xC0, 0x10, 0x10}, ... };   /* 16-aligned */
const char D_00398650[8] = "'";
const char D_00398658[8] = "\"";
const char D_00398660[8] = "0";
const char D_00398668[8] = "%d";
```

- A test file (`tools/od.sh`, `objdump -h`) showed first: a global or static `const char [8]`
  (also `[5]`) gets its own `.rodata` section aligned 8 (not `.sdata`), a `const` struct table of
  0x60 bytes one aligned 16, and the sections keep source order between the functions' own
  `.rodata`. So the four 8-byte arrays fill 0x398650-0x398670 exactly where 1-4 byte literals
  would get 4-aligned sections (batch 202's reason to keep them extern).
- MWCC refuses a `const char[8]` for sprintf's / func_0030B420's `char *` parameter ("illegal
  implicit conversion from 'const char[8]' to 'char *'"): the 13 uses cast `(char *)D_X` - same
  code (76 / 76 MATCH). The `extern char D_00398650[]` .. lines are gone (a `const` definition
  after a non-const extern is a conflict); `extern const T313Glyph D_003985F0[]` stays (the same
  type).
- `--data`: every item OK (the ten tables, D_003985F0, the four strings, the `.sdata` template,
  func_00315240's table).
- `config/units.csv`: `tu_00310490,c,0x310490-0x31D9C0,0x398410-0x3986B0,,0x39C294-0x39C298`.
  configure + ninja: **sha1 OK at the first build**.

### `.sdata`: func_003126C0's template

The column `0x39C294-0x39C298` (the 4-byte template 80 80 80 00 MWCC makes of `T310Col col =
{{0x80, 0x80, 0x80}, a};`). D_0039C290 before it (tu_0030D340, asm) and D_0039C298 / D_0039C29C
after it (globals of other units) stay asm data. Built at the first try.

### Linkage

- `tools/static_scan.py tu_00310490` said **0 candidates** while `staging/tu_00310490.c` still
  existed (it counts a staging file's calls as uses); after deleting the staging file: 4
  (func_003108B0, func_00311390, func_00312030, func_00312720). `tools/make_static.py` on the
  three batch 212 cleared (func_00312720 has a forward declaration above func_003126C0, made
  static too); func_00312030 stays global (batch 212: static gives func_00312670 84.2%).
- `tools/harness_all.py`: 122 units, 0 bad; `tools/check_parked.sh`: 195 OK, 0 BROKEN, every
  score = its header (MATCH 2 = Stage's two known ones); func_00315430 80.9% as before.

## Step 3: func_00311E40's shared declaration

- New `include/tu_00310490.h`: `typedef struct T310Pl T310Pl;` (incomplete; the layout `struct
  T310Pl { GcItem r[8]; u8 n; u8 sel; }` stays in tu_00310490.c, which includes the header) and
  `void func_00311E40(T310Pl *p, int ch);` - the definition's type.
- StatePostBattle.c (`SpoPl *`), StatePreBattle.c (`SpbPl *`) and StateShop.c (`ShopPl *`):
  local prototypes dropped, the header included, the 9 calls cast `func_00311E40((T310Pl *)&...)`;
  the parked `nonmatching/StatePostBattle/func_0022DAF0.c` got the same cast at its 3 calls.
- Result: StatePostBattle 16 / 16, StatePreBattle 25 / 25, StateShop 39 / 39, tu_00310490
  76 / 76; their 10 parked files unchanged (70.4 / 46.7 / 74.4 / 96.5 / 94.6 / 69.9 / 76.4 /
  91.4 / 88.4 / 80.9%); `tools/harness_all.py` 0 bad. Kept.
- Comments only: types.h (func_00311EE0 / 0x311F70 / 0x310BC0 "C since batch 213"),
  tu_002C2160.h / tu_002C2160.c and `config/symbol_addrs.txt` name tu_00310490 now.

## Per-function table

| function | size | runs | what made it match |
| --- | --- | --- | --- |
| the 27 functions 0x310490 .. 0x313BB0 | 0x3B40 | 1 | batch 212's staging C as written (its notes have the per-function details) |
| func_00314CC0 / 0x314F00 / 0x316A80 / 0x316E10 / 0x317500 (already C) | - | 1 | `(char *)` casts of the now-defined strings; still MATCH |

## Parked

None new. In the unit: func_00315430 (80.9%, batch 199) and func_0031B3D0 (0x1DA0, untried).

## New idioms (also in guide §5 / §6)

1. *Short strings spaced 8 apart*: an 8-byte `const char` array per string, defined at its
   place in the source order (8-aligned `.rodata`, the global name stays); cast `(char *)` at
   a `char *` parameter.
2. *One `.rodata` column across const tables and strings*: define them in C between the
   functions whose tables surround them - no `INCLUDE_RODATA` needed (which fails for strings).
3. *An `.sdata` column of one initialiser template* next to asm `.sdata` items works.
4. *Delete a promoted staging file before `tools/static_scan.py`*.
5. *A shared declaration over callers' own views*: an incomplete typedef in the owner's header
   and casts at the calls.

## What remains in the unit / file

- tu_00310490: func_00315430 (parked 80.9%: registers + D_0039C298's address form) and
  func_0031B3D0 (0x1DA0, the level plate's text; the backlog's "untried giants").
- The file's front 0x30BFF0-0x310490 (the rows tu_0030BFF0 .. tu_00310000, 31 asm functions):
  queue item 218 (harness) / 219 (real build).

## For the next review

- Step 4 was empty (batch 212 matched all 27, as its notes said); nothing else was taken from
  outside the item.
- Other units still carry local prototypes of the front's functions with their own types
  (batch 212's notes, "Prototype differences": StatePostBattle.c's func_00310490 /
  func_00310830 `(int, u8 *)`, tu_002C2160.c's func_003132F0 / 0x313350 / 0x313740 with `void
  *`, tu_002F9D10.c's func_00313BB0 with T2F9Vtx, ...). They could move to
  `include/tu_00310490.h` the way func_00311E40 did (an incomplete typedef + casts) - a small
  header item if wanted.
- Item 219 (the rows 0x30BFF0-0x310490 join): the unit's `.rodata` column now starts at 0x398410;
  tu_0030C0C0's D_003983F0..F8 and the glyph strings D_003983B0..E8 before it would widen it
  downwards when those functions are C.
