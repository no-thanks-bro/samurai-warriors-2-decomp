# Batch 129 (real build): tu_001E2F60 widened and group A merged; tu_002BBF00's large functions

Queue item 129. Written as the batch goes; the summary is updated at each commit.

## Summary

- **Item 1 (merge)**: tu_001E2F60 is **0x1E2F60-0x1EA370** now (the old file-map row tu_001EA080
  merged in, batch 130's boundary finding as the main session confirmed it). The widening alone
  first: sha1 OK and the same progress (32.039%, 2077 functions). Then the 41 matching staging
  functions of batch 130 (0x1C30 bytes) through `tools/promote.py`: **sha1 OK at the first
  build**, progress 32.039% -> **32.365%** (2077 -> 2118 functions); the unit is 42 / 73 C.
  `staging/tu_001E2F60.c` deleted; its six parked files moved to `nonmatching/tu_001E2F60/`.
- **Item 2 (tu_002BBF00's large functions)**: all four MATCH - 0x2BCC40 (0x4B0, 2 runs),
  0x2BDFE0 (0x480, 5 runs), 0x2C1570 (0x500, 5 runs), 0x2BDA50 (0x590, 3 runs); 0x13C0 bytes.
  The unit is 18 / 24 C. Progress 32.365% -> **32.593%** (2118 -> 2122 functions), sha1 OK.
  Three of the four are near copies of ScenePreBattle.c functions (PB_SLIDE, func_002D9870,
  func_002D13E0) - the drafts started from them.
- In all: **45 functions** added to the build (41 merged + 4), 0 newly parked; commit 1 (the
  merge) was made on its own, commit 2 has item 2.

## 1. The merge (item 1)

**Rows (the widening alone, first build).**
- `config/units.csv`: `tu_001E2F60,c,0x1E2F60-0x1EA080,,,` -> `tu_001E2F60,c,0x1E2F60-0x1EA370,,,`.
- `config/file_map.csv` `.text`: the rows tu_001E2F60 (0x1E2F60-0x1EA080) and tu_001EA080
  (0x1EA080-0x1EA370) joined into one row `0x001E2F60,0x001EA370,...,tu_001E2F60` (73 funcs).
- `config/file_map.csv` `.data`: `0x00369060,0x003690F0,...,tu_001E2F60` (the old row plus the
  handler tables D_00369090 / D_003690D0 of the old row tu_001EA080), and **a row of its own for
  D_003690F0**: `0x003690F0,0x00369110,.data,mwcc,unknown,low,...` - read by StateConfig.c and
  PartsSugo6.c, owner not decided (main session's decision; the name `unknown` is only a marker,
  no tool reads the `.data` rows' names). It stays in the data asm.
- `config/functions.csv`: tu_name of func_001EA080 / EA2D0 / EA320 set to tu_001E2F60.
- `src/tu_001E2F60.c` got three `INCLUDE_ASM` lines for them; `configure.py` wrote their `.s`
  into `asm/nonmatchings/tu_001E2F60/` and dropped `asm/tu_001EA080.s`. `ninja`: sha1 OK,
  progress 32.039% / 2077 (unchanged).

**The code.** src was turned back into the skeleton (func_001E8B70's body -> its `INCLUDE_ASM`
line; the staging file has the same body) and `tools/dk.sh python3 tools/promote.py
tu_001E2F60` wrote the unit from the staging file (73 functions in the skeleton's order, 42 C,
31 `INCLUDE_ASM`, 7 of them parked with a NON-MATCHING comment). func_001E2FB0 / func_001E3010
are `static` (as the staging file had them). The file's header comment now says where things
are. Harness `--data` 42 / 42 MATCH, no data items; `ninja` sha1 OK at the first build.

**Parked files.** `staging/nonmatching/tu_001E2F60/*.c` (six) -> `nonmatching/tu_001E2F60/`, the
re-run lines changed to `src/tu_001E2F60.c`. `tools/check_parked.sh`: 113 files, all OK after one
repair - **func_001E3580.c (batch 69) was BROKEN** (it defined its own `E2Link` / `E2Obj` /
`extern E2Rec38 D_00582670[]`, which the unit now has with other layouts). Repaired: it uses the
unit's E2Link / E2Obj and `u8 D_00582670[]`, keeps `E2Rec38` only as a cast view, and reads the
part pointer as `((E2Part *)l->f8)->f14` (E2Link.f8 is an int in the unit) - still 84.4%, as its
header. The batch 130 files score as their headers (39D0 99.1%, 4150 85.4%, 4370 70.8%, 4730
95.1%, 6640 89.9%); func_001E6A60 scores 95.9% against src (its header's 100% needs
func_001E6640's C above it - as the header says; both stay `INCLUDE_ASM`).

**Guide.** §6 got the block "tu_001E2F60 group A ... (batch 130 staging, merged in batch 129)"
with batch 130's idioms.

## 2. tu_002BBF00's large functions (item 2)

All as `tools/gen_variants.py` templates (`scratch_b129/`, not tracked); "runs" = mwcc_try runs.

| address | size | runs | what made it match |
|---|---|---|---|
| 0x2BCC40 | 0x4B0 | 2 | ScenePreBattle.c's PB_SLIDE with this unit's texture 0x3F60 and the texel rectangles `D_0038E3A0[q->k]`, the ALPHA packet and the cursor bar (`func_0030CD00(-0x3C, t[(u8)sel].y - 2, ..., func_0030C1B0(D_005C4D14))`) in front; first run 96.3%: the loop's packet pointer and the `i * 2` IV swapped (s2 / s3) - the ALPHA packet in its own variable `g` fixed it (with one `p` reused, the loop's p was a later web) |
| 0x2BDFE0 | 0x480 | 5 | func_002D9870's shape (ScenePreBattle.c): the list panel `func_002D6F20(.., l, 0, d)` with `D_005C4D40[0] = !d;`, two MIN / counter arms (6 / 7, D_0036CC40 / D_0036CC90), func_002BD0F0 or func_002BCC40 by flag 2. Fixes: the mode tests through `D_004DEAB0.f4310` after `stg_cur()` (61 -> 46 bad), `w = func_001471D0(..) / 2;` (-> 20), `x = r[0]; x = x - w;` (-> 5), the stage record through `Info64 *ri = &D_004C7844[0][st];` (MATCH) |
| 0x2C1570 | 0x500 | 5 | the slide loop of 0x2BCC40 over two fixed rectangles (D_0038E440, y = 0x5D + i * 0x1C), then the message window func_002C04C0 (asm, parked). Fixes: `g` declared at function level before `i` (i / g registers), **`extern const TbRect D_0038E440[2]`** (76% -> 96%: the original reads u / v / h before the RGBAQ store and never re-reads u / v), func_002C04C0's `unused` parameter `u8` (the three saved bytes are loaded in order), `D_005C4D40[0] = d || D_005C4D40[0];` (MATCH) |
| 0x2BDA50 | 0x590 | 3 | the 0x3F75 frame (UV constants) or func_0031B040 in mode 2, then with 0 < k < 10 func_002BD6C0 and with flag 2 ScenePreBattle.c func_002D13E0's icon sprite. Fixes: the corners read into block locals before the first packet store (39.6% -> 94.9%), then the icon locals in the order `y, v, x, u` (one 24-version `//%%perm` run; 0132 / 0312 match) |

Linkage: all four global (each has an outside caller: tu_0023C8C0's asm func_002406E0 calls
0x2BDFE0 / 0x2C1570 / 0x2BDA50; 0x2BCC40 is called by the C 0x2C1A70 / 0x2C1FA0 and 0x2BDFE0).

**Declarations added to src/tu_002BBF00.c** (unit-local): `TbPos` (x, y, k - ScenePreBattle.c's
PbPos), `TbRect` (u, v, w, h), `TbList` (the view of ScenePreBattle.c's PbList: count at 8);
externs D_0036CC40 / CC90 / CCF0 / CD20 (`TbPos []`, were `u8 []`), `const TbRect D_0038E3A0[]`
/ `D_0038E440[2]` (.rodata; D_0038E3A0 matches const or not, both made const), D_003983F0
(`TbPos []`, the icon table of 6 units - ScenePreBattle.c has it as its own `PbPos []`, not
shared: the types are per unit), D_003814F0 (`char *[]`), D_0047C0B8 (`int []`, font.c's
state; no other C user, so not in font.h), D_005C4D14, the TbLerp interpolators D_005C4A80 /
4A94 / 4ABC / 4AD0 / 4AF8 / 4B70 / 4C9C; prototypes func_0030C1B0 / func_0030CD00 (same as
ScenePreBattle.c's local ones), func_0030C740 (tu_0030C0C0, asm), func_0031B040 (as
ScenePreBattle.c), func_002BD0F0 (`(TbPos *, u8 n, u8 *sel, int k, int p)`, this unit, asm),
func_002C04C0 (`struct T2CSrc *t`, `u8 unused`), and func_002BCC40 is `(TbPos *t, u8 n, int
sel, int k)` now (was `(u8 *, u8, int, int)`; its two C callers still match).

**Header move**: func_002D6F20 / func_002D0970 / func_002D0070 into `include/ScenePreBattle.h`
(with `struct PbList *` / `struct PbTeam *`); ScenePreBattle.c dropped its two local prototypes
(func_002D0070 / func_002D0970). `tools/harness_all.py`: 73 units clean; `tools/check_parked.sh`
113 OK.

**Parked file touched**: `nonmatching/tu_002BBF00/func_002C04C0.c` - its `T2CSrc` typedef got the
tag `struct T2CSrc` (the unit declares func_002C04C0 with `struct T2CSrc *`); still 98.9%.

## What remains

- tu_002BBF00: 6 of 24 left - 0x2BC070 (0xA50), 0x2BD0F0 (0x5D0), 0x2BE460 (0x960), 0x2BEE40
  (0x880), 0x2BFA60 (0x730), 0x2C04C0 (parked 98.9%). **0x2BD0F0 is ScenePreBattle.c's
  func_002D4CE0 (PB_SLIDE with `u8 *sel` and the flag-2 double highlight) with this unit's
  texture and the cursor bar - a quick one now that 0x2BCC40 matches** (its prototype is in the
  unit). Look in ScenePreBattle.c for siblings of the other four too.
- tu_001E2F60: 42 / 73; group B (21) and the three functions of the old tu_001EA080 row (item 133).

## For the next review

- The `.data` row of D_003690F0 is named `unknown` in `config/file_map.csv` (owner not decided;
  no tool reads `.data` row names).
- The two commits of this batch: the commit script was run twice for batch 129 (the merge on its
  own first, so it was safe before item 2 started); the second run only notes that the item is
  already ticked.
- Idea for a study: `.rodata` tables as `const` externs. Many units declare `.rodata` tables as
  plain externs; where a parked function reads such a table between stores, `const` may be the
  missing piece (0x2C1570 went from 76% to 96% with nothing else changed).
