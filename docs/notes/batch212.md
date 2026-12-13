# Batch 212 - the front of tu_00313FD0's file: the rows 0x310490-0x313FD0 (staging, harness only)

Harness-only (queue item 212). Scratch: `scratch_b212/` (git-ignored: copies of `include/` and of
the four rows' asm, the variant / template files named below, small edit scripts).

## Summary

- **`staging/tu_00310490.c`** (new): the file map's rows tu_00310490 (0x310490-0x312030, 15
  functions), tu_00312030 (2), tu_003126C0 (2) and tu_00312BE0 (8), written as the front of the
  source file whose unit is tu_00313FD0. **All 27 functions match** (0x3B40 bytes): the 21 under
  0x400 the queue asked for, then all six large ones (0x313BB0, 0x310F40, 0x311710, 0x313740,
  0x312720 and also 0x312030, which the queue had left for the promotion batch - it matched at
  its first compile, so item 213 has no large function left from this file).
- `--data`: the ten jump tables 0x398410-0x3985EC (every one of a function here) and
  func_003126C0's `.sdata` initialiser template (0x39C294, 4 bytes) are `data OK`.
- 19 of 21 small ones matched at the first compile; func_00311CD0 needed `(u8)` casts at the
  call, func_003126C0 the right shape of its colour initialiser (see idioms). About 17 compile
  runs in all (incl. the variant runs and the linkage / prototype checks). Final check against
  the live `include/` (no `-I`): 27/27, `tools/verify.sh staging/tu_00310490.c`: PASS.
- Nothing parked.
- `tools/loop_guards.py --unit` for the four rows: 0 guarded loops each.
- What the code is: a character's / an officer's ten values by index (0..7 the stats - with
  their item bonuses through tu_001A1EB0.c's func_001A5660 .. 0x1A6070, or the stored ones -, 8
  the experience, 9 the level), as words, as bar fractions (floats over 430 / 350 / 300 or
  320 / 250 / 200, experience over 99999) and as "reached the limit" tests against the rows of
  D_00378680 + 0x340 / + 0xD40; the player's item list and the two shop lists; then GS packet
  code: a frame of 0x1C-byte parts, the pack-image sprite (cmnparts.c's func_001B0E20 shape),
  the quad's XYZ / UV / RGBAQ words (im_manager.c's twins), texture sprites, a thick line.
- **Boundary** (`NEEDS FABLE: yes - boundary`): the file reaches back to **0x30BFF0** (the
  rows tu_0030BFF0 .. tu_00310000, 31 functions, are the same object; evidence in "Unit
  boundary"); tu_0030B0B0 before it has no data of its own - no evidence, leave it.

## Per-function table

| address | size | runs | what made it match |
|---|---|---|---|
| 0x310490 | 0x80 | 1 | first try: ten stores into a `T310Val` (lv + 1, exp, st[8]) from `T310_GS->chr[ch]` (cast view, no record pointer) |
| 0x310510 | 0x120 | 1 | first try: `int (u8 ch, u8 i)`, switch with the cases in code order 9, 8, 0..7; the u8 `ch` is masked at each use (andi per case) |
| 0x310630 | 0x200 | 1 | first try (stored stats instead of the bonus functions) |
| 0x310830 | 0x80 | 1 | first try (officer twin of 0x310490: `T310_GS->off[id]`, records of 0x2C at 0x17FC) |
| 0x3108B0 | 0x120 | 1 | first try; kept as `int id` with `(u8)id` at each use (same code as `u8 id`, and the callers' prototype) |
| 0x3109D0 | 0x1F0 | 1 | as 0x3108B0 |
| 0x310BC0 | 0x380 FPU | 1 | first try: `(f32)(u32)f(ch) / 430.0f` per case, `return -1.0f` after the switch |
| 0x310F40 | 0x450 FPU | 1 | first try: stamped from 0x310BC0 (stored stats, divisors 320 / 320 / 200 x6) |
| 0x311390 | 0x380 FPU | 1 | first try (officer twin of 0x310BC0) |
| 0x311710 | 0x450 FPU | 1 | first try (officer twin of 0x310F40; stat 2 over **250**, not 200) |
| 0x311B60 | 0x170 | 1 | first try: row pointer `u32 *t` before the switch, cases 8 (99999), 9 (50), 0..7; `(u32)func_00310630(ch, i) >= ...` (unsigned compares) |
| 0x311CD0 | 0x170 | 2 | as 0x311B60 (limit 20), and **`func_003109D0((u8)id, (u8)j)`**: the original masks both arguments at the call although the callee does not mask j itself |
| 0x311E40 | 0xA0 | 1 | first try: `p->r[i] = T310_GS->chr[ch].r[i];` (a 0x13-byte `GcItem` copy) then `if (p->r[i].id < 0x7F) p->n++;` |
| 0x311EE0 | 0x90 | 1 | first try with `u8 *l` (types.h declares `(u8 *l)`; a struct pointer parameter was a redeclaration error, not a code miss): eight explicit `l[k] = 0x36` stores, `u8 i` / `u8 v` |
| 0x311F70 | 0xC0 | 1 | first try: the stores as the original orders them (`l[5] = 3; l[4] = 3; l[3] = 0; l[3] = 0;` v[0..2] = 0x10, `l[3] = 0`), `v = l2E12[i] & ~0xC0`, the marks re-read through the element |
| 0x312030 | 0x640 | 1 | first compile (after moving `T310Part` above its prototype): four `T310_XYZ` corners at depth 0xFFFE, then a **switch** on the direction with cases 0..3 in order (an if-chain from 3 down: 94.5%) |
| 0x312670 | 0x50 | 1 | first try |
| 0x3126C0 | 0x60 | 3 | **`T310Col col = {{0x80, 0x80, 0x80}, a};`** - see idiom 1 |
| 0x312720 | 0x4C0 | 1 | first run (template, 6 versions; 4 MATCH): cmnparts.c's func_001B0E20 with `CP_IMG(b, i)`, `func_00104FF0(img, 0x1320 or 0x1D00, 0x3FFC)` by D_0039C3C8 (a `u64 tex` local set in both arms, or a `?:` argument; `p = func_00105980(...)` inside each arm: 52.1%) and `func_00105AE0(p)` at the end |
| 0x312BE0 | 0x350 VU0 FPU | 1 | first try: **byte-identical to im_manager.c's func_00223760** (copied with its `im_xyz` inline as `t310_xyz`) |
| 0x312F30 | 0xE0 VU0 FPU | 1 | first try: the same with im_manager.c's `im_uv` (p[5], p[8], p[11], p[14]: (u0, v0), (u1, v0), (u0, v1), (u1, v1)) |
| 0x313010 | 0x60 | 1 | first try: four `SCE_GS_SET_RGBAQ` (a0 top, a1 bottom) |
| 0x313070 | 0x280 | 1 | first try: func_001B0E20's sprite with the whole texture; `p` made before `t = func_001072C0(tim)` |
| 0x3132F0 | 0x60 | 1 | first try |
| 0x313350 | 0x3F0 | 1 | first try: the centred arm written `x - w / 2` / `w + x - w / 2` (the original computes `(w + x) - w / 2`, not via an x0 local) |
| 0x313740 | 0x470 | 1 | first try: 0x313350 with a texel rectangle and `if (d == 1) func_00105AE0(p); else func_00105A20(p, b);` |
| 0x313BB0 | 0x420 | 2 | the third corner takes **b's depth** (`0xFFFE - b->z` with a's x / y: a slip in the original, kept) |

## Parked

None.

## New idioms

1. *A colour initialiser with a variable alpha* (func_003126C0: `lh` + `lbu` from a gp-relative
   .sdata word, `sh` / `sb` into a 4-byte stack local, then `sb a`): the local is a struct whose
   first member is a **3-byte struct** - `typedef struct { u8 r, g, b; } T310Rgb; typedef struct
   { T310Rgb c; u8 a; } T310Col; T310Col col = {{0x80, 0x80, 0x80}, a};`. MWCC writes the
   constant part as a 4-byte template (80 80 80 00) into the object's `.sdata` and copies the
   3-byte member as a halfword + a byte (guide §6: a 2-byte struct copy is `lh`). A flat `u8
   col[4] = {0x80, 0x80, 0x80, a}` copies four single bytes (42.3%); an extern of the 3-byte
   struct (also with `aligned(2)` / `aligned(4)`, or through a cast) copies three single bytes
   (37.5-50%); a separately initialised `T310Rgb k` gets its own template. So this function
   emits `.sdata` from C (promotion list).
2. *A `u8` parameter is extended at each use, not at the entry* when every use is in its own
   switch case (func_00310510 / 0x310630: `andi a0` per case, `andi a1` once for the switch);
   `int id` with `(u8)id` at every use gives the same code (func_003108B0 / 0x3109D0).
3. *A caller masks an argument the callee does not mask*: func_00311CD0 passes `(u8)id, (u8)j`
   (both `andi` in front of each `jal`) to func_003109D0, whose own switch uses j unmasked -
   the call carries the casts (func_00311B60's callee func_00310630 is `(u8, u8)` instead).
4. *Unsigned "reached the limit" tests* (`sltu` / `sltiu` + `xori 1`): `(u32)f(...) >= t[k]` with
   an int-returning f, or f returning u32 - same code; written with the cast so that the
   callers' `int` prototypes stay right.
5. *Twins across units*: func_00312BE0 is im_manager.c's func_00223760 instruction for
   instruction, func_00312F30 is its UV sibling, func_00312720 / 0x313070 / 0x313350 / 0x313740
   are cmnparts.c's func_001B0E20 shape. Copying the matched sibling matched each of the six at
   its first run (func_00312720: its first variant run; the batch 173 rule for GS packet code
   holds across units).
6. *A four-case switch on a small int* (func_00312030, cases 0, 1, 2, 3 in source order):
   MWCC emits a `beq` chain testing 3, 2, 1, then `beqz`, with the bodies laid out 0, 1, 2, 3.
   The if-chain in the test order puts the bodies in the wrong order (94.5%).

## Promotion list - staging/tu_00310490.c

Item 213 merges the rows 0x310490-0x31D9C0 into one unit named tu_00310490. This file is the
merged file's front: its 27 functions come first (text order), then `src/tu_00313FD0.c`'s.

- **`config/units.csv`**: `tu_00310490,c,0x310490-0x31D9C0,<rodata>,,<sdata>` in place of the
  row `tu_00313FD0,c,0x313FD0-0x31D9C0,0x398670-0x3986B0,,` (between `tu_00300360` and
  `BriefingCmnParts`). `config/file_map.csv`: join the four `.text` rows with tu_00313FD0's
  (`.rodata` rows 0x398410-0x3985F0 and 0x3985F0-0x398940, `.sdata` row tu_003126C0
  0x39C294-0x39C2A0 likewise) and set `config/functions.csv` tu_name of the 27 functions.
- **`.rodata`**: `tools/rodata_range.py --staging staging/tu_00310490.c` -> `rodata
  0x398410-0x3985F0`, all ten items `ok` (jtbl_00398410 func_00310510, 440 func_00310630, 470
  func_003108B0, 4A0 func_003109D0, 4D0 func_00310BC0, 500 func_00310F40, 530 func_00311390, 560
  func_00311710, 590 func_00311B60, 5C0 func_00311CD0). **One column, one range**
  (`configure.py` `parse_range`): the merged unit's C also emits func_00315240's table at
  0x398670 (today's column 0x398670-0x3986B0). A single range 0x398410-0x3986B0 holds, between
  the two groups, D_003985F0 (the glyph table, 0x60 bytes of words, extern in the C) and the
  four short strings 0x398650-0x39866B ("'", "\"", "0", "%d", 8 apart, externs) - they would need
  `INCLUDE_RODATA` lines at their positions (words work; splat items holding strings fail in
  mwccgap, guide §5 "Not solved"). Choices for 213: try the wide range with `INCLUDE_RODATA` of
  D_003985F0 and the strings; if the strings fail, keep the ten getters' / limit tests' tables
  out (those ten functions stay `INCLUDE_ASM`, their tables migrate as asm data) or keep
  func_00315240 asm with the column 0x398410-0x3985F0. The sha1 gate decides.
- **`.sdata`**: func_003126C0's template 0x39C294-0x39C298 comes from the C (4 bytes, `--data`
  OK) - sdata column `0x39C294-0x39C298`. The items after it in the map's row (D_0039C298
  `u8[4]` colour bytes: tu_00313FD0.c, tu_002C2160.c, tu_002ED2E0.c; D_0039C29C: tu_002ED2E0,
  SceneMugenSel.c) are globals with users in other units: they stay asm data / externs. If the
  column cannot be set, func_003126C0 stays `INCLUDE_ASM` (no extern form matches).
- **`.sbss` / `.bss`**: none of this file's own; D_0039C3C8 (cmnparts.c's `extern int`) and the
  game state D_004DEAB0 stay extern.
- **Head merge**: add `#include "vu0.h"` (tu_00313FD0.c has `cmnparts.h`, `types.h`,
  `macros.h` already). All type / macro / inline names are new (`T310*`, `T310_GS`,
  `T310_XYZ`, `T310_RGBA`, `t310_xyz`, `t310_uv`; grep of `include/` and `src/`: free).
  Same prototypes in both files (keep one copy): func_001056F0, func_001057D0, func_00313070;
  tu_00313FD0.c's block "tu_00310490 (asm; tu_002ED2E0.c)" (func_00311CD0 / 0x311390 /
  0x311710 / 0x3108B0 / 0x3109D0) agrees with the definitions and can go. The game-state views
  differ on purpose: `T310_GS` is tu_001A1EB0.c's T1AGs layout (characters from +4, officers at
  0x17FC); tu_00313FD0.c's `T315_GSI` sees the officers from 0x181C (their `exp` word) - same
  records, both cast views.
- **Linkage**: no `.data` table holds an address of these functions. Every function has a
  caller in another unit except: func_00312030 (only func_00312670) - **must stay global**
  (static: func_00312670 84.2%); func_00312720 (only func_003126C0) - static matches too (needs a
  `static` forward declaration above func_003126C0); func_003108B0 and func_00311390 (only
  tu_00313FD0's func_00317500) - same file after the merge, static candidates for
  `tools/static_scan.py`.
- **Prototype differences in other units** (same code; only a shared header would need one
  type): StatePostBattle.c `func_00310490(int ch, u8 *p)` / `func_00310830(int id, u8 *p)` (also
  `nonmatching/tu_002C2160/` func_002C69E0 / 0x2C7350) - here `T310Val *p`; StatePostBattle.c /
  StatePreBattle.c / StateShop.c `func_00311E40(SpoPl * / SpbPl * / ShopPl *, int)` - here
  `T310Pl *`; tu_002C2160.c `void *func_003132F0(u64 *, void *pk, u8, int)` - here `TexInfo
  *(u64 *, CpBuf *, u8, int)`; tu_002C2160.c `func_00313350(void *tim, u64, ...)` /
  `func_00313740(void *tim, u64, ...)` - here `TexInfo *t`; tu_002F9D10.c `func_00313BB0(T2F9Vtx
  *, T2F9Vtx *, int)` - here `T310Vtx` (same layout). ScenePreBattle.c declares func_001A5660 ..
  0x1A5900 `void (int)` - tu_001A1EB0.c defines them `int (int)` (not this file's, noted only).
  The definitions here use `int` returns for func_00310630 / 0x3109D0 (as all callers declare;
  `u32` matches too) and `int id` for func_003108B0 / 0x3109D0 (as tu_00313FD0.c declares).

## Unit boundary

The queue asked: do the rows before 0x310490 (back to tu_0030BFF0) belong to the file? **Yes,
from 0x30BFF0.** Batch 202 ("The wider file") already read it so from the `.rodata` and the
`.data`; this batch checked it against every data label of the run and every row's references
(asm of every row 0x30B0B0-0x313FD0 scanned):

1. **`.data`** (decisive): tu_00313FD0's `.data` run 0x36DFE0-0x36E280 holds only labels of
   tu_00313FD0's functions (D_0036E218 also tu_002C2160) - except **D_0036E160 / D_0036E180**
   in its middle (after D_0036E154, before D_0036E1A0), whose only user is tu_0030BFF0
   (func_0030C040: eight draw functions of tu_001AABA0 called by an index; func_0030C090: eight
   3-byte button-glyph strings). An object's `.data` is contiguous, so tu_0030BFF0 is in this
   object, and with it (contiguous `.text`) every row 0x30BFF0-0x313FD0. The strings
   D_003983B0..E8 head the object's `.rodata` run (batch 202).
2. **`.bss`**: the map's row 0x5EC590-0x5EC5DC (named tu_0030C0C0) is shared by tu_0030C0C0
   (D_005EC590..5C0), tu_0030CDE0 (590), tu_0030D340 (5A8), tu_0030EAA0 (5A8) and tu_0030F810
   (5C0), and ends with D_005EC5D8, which tu_00313FD0 reads (and StateConfig.c, StatePreBattle.c,
   StateShop.c, ...: a global). One object's `.bss`, between tu_00300360's and
   BriefingCmnParts.c's - text order of this file.
3. **`.sdata`**: D_0039C290 (80 80 80 00, a file-scope colour whose address tu_0030D340's
   func_0030DBC0 / 0x30E9A0 pass) sits right before func_003126C0's template D_0039C294.
   Consistent (it would also fit a previous object).
4. Calls (weak, calls cross units): tu_00313FD0.c calls func_0030C040 (32 times), 0x30C090,
   0x30D170, 0x30DBC0, 0x30E9A0, 0x30EE30, 0x30F700, 0x30FF00 of these rows - and also
   tu_0030B0B0's func_0030B420 / 0x30B610 / 0x30B750.

- The rows: tu_0030BFF0 (3), tu_0030C0C0 (9), tu_0030CAD0 (2), tu_0030CDE0 (2), tu_0030D340 (6),
  tu_0030EAA0 (2), tu_0030F010 (2), tu_0030F810 (1), tu_0030FB80 (2), tu_00310000 (2): 31
  functions, all asm. No jump table or literal of theirs; their only `.rodata` reference is
  tu_0030C0C0's D_003983F0..F8 (a global const table right after the glyph strings, batch 202).
  They can join the merged unit when they are written (the build does not need it before).
- **tu_0030B0B0** (0x30B0B0-0x30BFF0, 14 functions, font / text wrappers: func_0030B420,
  0x30B500, 0x30B750 ...): no `.data` / `.rodata` / `.sdata` of its own - it reads font.c's
  `.bss` D_0047C0A0.., sc_ctrl.c's D_004C9730, the pads D_0043FA00 and the game state. No
  evidence for or against; leave it a row of its own.
- The `.rodata` 0x3981C0-0x398314 (global text tables; batch 202) is still unowned: no row
  0x30B0B0-0x310490 references anything below 0x3983F0.
- Proposed map (for 213 or later): the file is 0x30BFF0-0x31D9C0; item 213's merge from
  0x310490 is a correct sub-range (an object may be split over two map rows while the front
  stays asm).

## What remains

- In these rows: nothing (27 of 27 C).
- In the file: the 31 asm functions 0x30BFF0-0x310490 (the rows above; small ones, GS / cursor
  / frame code like these), and tu_00313FD0.c's asm (func_00315430 parked, func_0031B3D0).
- Suggested next harness group: the rows tu_0030BFF0 .. tu_00310000 as one staging file
  `staging/tu_0030BFF0.c` (the front of the same file; `.bss` 0x5EC590-0x5EC5DC as one struct
  extern).

## For the next review

- Boundary decision (`NEEDS FABLE: yes - boundary`): the file starts at 0x30BFF0 (evidence
  above); item 213's merge from 0x310490 stays valid.
- Item 213's `.rodata` column: one range per unit - the jump tables 0x398410-0x3985EC and
  func_00315240's 0x398670 are separated by D_003985F0 and four short strings (see the
  promotion list). Worth a decision before the merge.
- func_003126C0 is the first function that needs an `.sdata` column for an initialiser
  template (0x39C294-0x39C298) in a unit whose neighbouring `.sdata` items stay asm.
- The queue's 0x312030 ("for the promotion batch") is done here - item 213 step 4 has nothing
  left from this file.
