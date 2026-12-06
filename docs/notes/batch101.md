# Batch 101: promote tu_00234E40, merge tu_00302200, large functions (real build)

**Summary.** Progress 24.829% -> 25.516% (1574 -> 1597 functions in matching C, 70 -> 71 C
units). tu_00234E40 promoted (18 functions); tu_00302200 / tu_00304700 / tu_00304880 merged into
one C unit tu_00302200 (sha1 OK at the first build); func_003024E0 (static) and func_00304AB0
MATCH; large functions: StateShop 0x2DD770 (0xD40) MATCH, SceneCharaSel 0x2A9410 (0x8A0) MATCH,
ScenePreBattle 0x2D0070 (0x900) MATCH, ScenePreBattle 0x2D0970 (0xA70) parked 89.1%,
ScenePreBattle 0x2D3850 parked on sight (matrix copies). 0x2CDBF0 and SceneCharaSel 0x2AC6E0
not reached. Guide: the tu_00234E40 block, a block for this batch's large functions, header
rows.

| function | size | result | runs |
|---|---|---|---|
| tu_00234E40 (18 functions) | 0x1B30 | promoted, 18 MATCH | - |
| tu_00302200 func_003024E0 | 0x20 | MATCH (static) | 1 |
| tu_00302200 func_00304AB0 | 0x130 | MATCH (from its parked file) | 1 |
| StateShop func_002DD770 | 0xD40 | MATCH | 3 |
| ScenePreBattle func_002D3850 | 0x10A0 | parked on sight, no file | 0 (1 od.sh miniature) |
| SceneCharaSel func_002A9410 | 0x8A0 | MATCH | 9 |
| ScenePreBattle func_002D0070 | 0x900 | MATCH | 7 |
| ScenePreBattle func_002D0970 | 0xA70 | parked 89.1% (colouring) | 9 |


## 1. Promotion of tu_00234E40

Promoted as batch 100's promotion list says.
- `config/units.csv`: `tu_00234E40,c,0x234E40-0x236970,,,` between the `StatePreBattle` row and
  the `tu_00236970` row. No data columns (no C-emitted data; all data stays extern).
- configure, `tools/dk.sh python3 tools/promote.py tu_00234E40` (18 functions, 18 C, nothing
  parked), `git rm staging/tu_00234E40.c`. `mwcc_try.py --data`: 18/18 MATCH; ninja: sha1 OK at
  the first build.
- New header `include/tu_00234E40.h` (tu_00234E40.c includes it): func_002359A0, **`int
  func_00235B70(int k)`** (tu_00257480.c had `void`; its caller ignores the result), func_00235C00,
  func_00235C60, `int func_00235E10(int)`, **`u32 *func_00235E60(u32 *p, int a, int tex)`**
  (effect.c had `void *p`), func_00236320, func_00236560, func_00236940, func_00236950. effect.c
  (six lines) and tu_00257480.c (one line) dropped their copies and include the header.
  `tools/harness_all.py`: 71 units, 0 bad; `tools/check_parked.sh`: 87 OK, 0 broken.
- Guide: the four idioms of batch 100 are in §6 "tu_00234E40 packet steps" (after the font
  block), the open MIN note in "Float clamps" is closed (the game's MIN is
  `((a) > (b) ? (b) : (a))`), and the headers table has a row for the new header.

## 2. Merge: tu_00302200 + tu_00304700 + tu_00304880 = one C unit tu_00302200

Done; **sha1 OK at the first build as one unit** (no fall-back needed).
- `git mv src/tu_00304880.c src/tu_00302200.c` (there was no header);
  `git mv nonmatching/tu_00304880 nonmatching/tu_00302200`.
- `src/tu_00302200.c`: 45 `INCLUDE_ASM("asm/nonmatchings/tu_00302200", ...)` lines for
  0x302200-0x304880 in address order in front of the old ones (whose path changed to
  `tu_00302200` too).
- `config/units.csv`: the row `tu_00304880,c,0x304880-0x305AE0,,,` became
  `tu_00302200,c,0x302200-0x305AE0,,,`.
- `config/file_map.csv`: the three `.text` rows joined into one
  `0x00302200,0x00305AE0,.text,mwcc,tu_00302200,...` (evidence says "merged by hand in batch
  101"); the `.bss` row 0x5EBF10-0x5EC590 renamed tu_00304880 -> tu_00302200; the `.rodata` row
  0x398170-0x3981A0 already had the name.
- `config/functions.csv`: tu_name of the 26 functions of 0x304700-0x305AE0 set to tu_00302200
  (as batch 87 did for MiniMap), so `funcasm.py --unit`, `refs.py` and `loop_guards.py --unit
  tu_00302200` see 65 functions.
- Note for batch 104: the old C unit tu_00304880 had **1** C function (func_00305500), not 19 as
  the queue text says; 0x304880-0x305AE0 is 20 functions, now 2 of them C (0x304AB0, 0x305500).

## 3. func_003024E0 and func_00304AB0

- `tools/refs.py func_003024E0`: 10 callers, all in tu_00302200 -> `static`.
- `static u8 *func_003024E0(u8 id) { return D_005EC090 + id * 32; }` with
  `extern u8 D_005EC090[];` at the top of the file (refs: only 4 functions of this unit use it).
  MATCH. The asm callers' `jal` links to the static (as func_00257520 in batch 99).
- func_00304AB0 from its parked file (types T304Idx / T304Cam / T304Obj, the prototypes of the
  still-asm func_00304880 / func_00304910, `extern u8 D_00398180[]`): MATCH 75 / 75, as batch 97
  predicted. Parked file deleted. Global (no caller in code: refs.py shows 0 functions).
- The file now includes `types.h` and `vu0.h`.
- Guide §6 "An argument register kept across a `jal` to a function of ANOTHER unit" says it is
  done.

## 4. Large functions

### StateShop 0x2DD770 (0xD40, 846 instructions): MATCH in 3 runs

The shop's per-frame step of the sub-states D_0039C74C 0-9 (the character choice of
SceneCharaSel and the floor menu of SceneMugenSel), with the D_004E584B / D_004E584C == 4 path
(the floor menu's own steps 5 / 6) in front of the switch.
- `config/units.csv` StateShop rodata widened to **0x38ECE0-0x38EFF0** (was 0x38ED10-) first;
  `rodata_range.py StateShop --also func_002DD770` gave that range (jtbl_0038ECE0 = this
  function's table). sha1 OK with the wider range while the function was still asm.
- Template `scratch_101/tdd770.c` (git-ignored); runs: 1 (89.7%), 2 (93.6%), 3 (8 versions MATCH).
  The first run had a compile error (`char *const` passed to `func_001B5390(int, u8 *, int)`:
  cast `(u8 *)`), not counted.
- What made it match:
  - the pad words as `int rep = pad_rep(); int trig = pad_trig();` - `u16` locals get an
    `andi 0xFFFF` before every bit test;
  - `func_00323850(D_0039C748, func_00325940()) > D_004E0BF8[0]`: the call first, then the money
    load (`D_004E0BF8[0] < func_...()` loads the money first and keeps it in s0);
  - the case-6 block `D_0039C894.next = 0x18; D_0039C894.req = D_0039C894.cur; D_0039C74C = 8;`
    (that order; the scheduler interleaves it as the original);
  - **a ready inline that reads the byte twice**, `if (D_004E5BCE[0] == 0 || D_004E5BCE[0] ==
    0xFF) return 0; return 1;` (`sh_ready`): case 8 reuses the a0 of the top test without an
    `andi`. types.h's `ready_4E5BCE()` (with `u8 x = ...`) adds `andi v1, a0, 0xFF` in case 8;
    the plain expression without an inline loses the materialised 0 / 1;
  - case 1's found block in the order `D_0039C74C = 2; GS->chara[i + 1].pad0[2] = 0;
    D_005C1CF7[0] = i;` (the byte at GameChara + 0xEE of the 26 characters, i.e. byte 2 of the
    next record). Source order decides the counter register here: with the D_005C1CF7 store
    second, i lands in a1 instead of a2 (15 bad);
  - `D_004E0BF8[0] = MAX((u64)D_004E0BF8[0], (u64)D_00398E00[g]) - D_00398E00[g];` (the
    `lwu` / `dsubu` / `dsll32; dsra32` money update, as StateShop 0x2E04D0) and, for a call
    result, `u32 p = func_00323850(...); ... MAX((u64)D_004E0BF8[0], (u64)p) - p;`;
  - `m = (0x33 > m) ? m : 0x33;` (game MIN, the empty `b` arm) for the floor announce;
  - three `u8 b[0x100]` buffers at function scope, declared b240, b140, b40 (sp 0x240 / 0x140 /
    0x40 = the order of the perm key `210`; the other 5 orders were 4-8 bad);
  - `ShopMsW *w = &D_005EC680;` after the two pad reads (the original's s0, used in case 6 only).
- Header moves (each the owner's header; the callers' declarations were the definitions' types):
  `include/SceneMugenSel.h` + `u8 func_00325920(void)`, `u8 func_00325940(void)`,
  `func_00325980`, `func_00325A70`, `u8 func_00326E20(void)`, `func_00327010`;
  `include/SceneCharaSel.h` + `func_002AD520`, `func_002AD730`, `func_002AD940(int)`,
  `func_002ADEE0(int)`, `u8 func_002AF320(void)`, `func_002AF4B0`; `include/types.h` + `extern u32
  D_00398E00[]` (floor prices; file_map says saveload.c's `.rodata`, low confidence; SceneMugenSel.c
  dropped its copy). New externs in StateShop.c: `ShopMsW D_005EC680` (a view of SceneMugenSel's
  MsWork: cur 0x14E, n 0x188), D_004E584C, D_004E0FF9, D_005C1CD5 / D6 / DA / DB / DC / F7 (SceneCharaSel's
  work block bytes, as SceneMugenSel.c declares D6 / DC), D_00389708 .. D_00389718.
  harness_all 71 units 0 bad; check_parked 86 OK.

### ScenePreBattle 0x2D3850 (0x10A0, 1064 instructions): parked on sight, no file

About 450 of its instructions are four copies of the 4x4 matrix template (row 0: two `sq` +
three `swc1`; rows 1-3: one `sq` + four `swc1`, each word loaded fresh), the shape batch 68 left
unsolved. One `tools/od.sh` miniature (`scratch_101/mx1.c`: a union of an H3 and three V16
members, filled member by member) did not give it (every word stored twice). The rest (a
`vcallms 0x70` micro call, a byte-clear loop, the draw calls) looks ordinary. Per the queue
("park it if the matrix-template copy is the only miss") it is left for a study of the copy
shape; no parked file was written (no C draft beyond the miniature).

### SceneCharaSel 0x2A9410 (0x8A0, 550 instructions): MATCH in 9 runs

Pack image i at rect r as two textured quads split at `D_0038D800[k][0] * s`, the CLUT image
chosen by `mode` (0: image i, 1: i + 1, 2: i + 2, else none), colours with alpha a0 / a1.
Template `scratch_101/ta9410.c` (git-ignored); runs: 1 (82.4%), 2 (86.7%), 4 (96.5%), 5-8 (no
gain), 9 (MATCH).
- `CpEnt *e = b->e;` in its own local (the original keeps `b + 0x10` in s6); `CP_IMG(b, i)`
  folds the 0x10 into each load's offset (82.4%).
- `i++;` / `i += 2;` in the switch cases, then `b->size * e[i].idx`: the original computes
  `addiu v0, s5, 1; sll v0, v0, 3` fresh. `e[i + 1]` is reassociated to `(e + i * 8) + 8` with
  `i * 8` kept in a saved register (86.7%); a static inline helper `cs_img(b, i + 1)` is the same
  as the plain macro (82.4%).
- `SCE_GS_SET_UV(uu, 8)` written at both uses, not a `u64 uv` local: with the local the
  0x80000 constant is materialised late and the colour words' constant early part is scheduled
  after the alpha shifts (34 bad in one block, run 4-8: the colour / UV statement order, five
  spellings of the RGBAQ expression and four store orders changed nothing or made it worse).
- The two alpha parameters are spilled to the frame (sp 0xB8 / 0xBC) because all of s0-s7 and
  fp are taken (b, e, img, t, h0, i, r, k, mode); without the `e` local fp held one of them.
- CS_SPY / CS_SPX moved up above it; CS_SY and CS_UV are new next to them; `extern s16
  D_0038D800[][2]` (rodata, also read by tu_002F9D10).

### ScenePreBattle 0x2D0070 (0x900, 576 instructions): MATCH in 7 runs

The unit-strength bar: a three-piece frame (texture 0x3F22) and three coloured pieces 108
pixels wide in all, the widths by the units' values `PGS->f44D8[i]` (0 past the count
D_004E2F84) over their float sum; a left-out unit (`f4508[i]`) gets no width. Template
`scratch_101/td0070.c` (git-ignored); runs 1 (83.5%), 3 (91.0%), 5 (95.5%), 6 (98.8%), 7 (MATCH).
- `int w[3]`: the original loads w[1] / w[2] from their frame slots at entry (uninitialised:
  nothing sets them when units 1 and 2 are both left out); three scalars give 81.4%.
- `PGS->f4508[(u32)i]` in the sum loop (rule B: no pointer IV for the flag bytes) and the
  getter as an inline with a `u32` parameter, `i >= D_004E2F84[0] ? 0 : PGS->f44D8[i]` (sc_ctrl.c
  func_00182B70's form).
- `long` locals xm / xr / xl for the x words the original computes before a division's zero
  check; xr (the orange piece's left edge) is assigned right after the packet calls, before the
  colour word.
- `w[0] + (x + 0xE)` (not `x + 0xE + w[0]`) and `w[1] + (w[0] + (x + 0xE))`.
- A separate counter `j` for the closing draw loop (with `i` the counter and the pointer IV
  swap s0 / s1).
- PbGs gained `int f44D8[3]` at 0x44D8; new in ScenePreBattle.c: `extern u64 D_004E3070[]`,
  `extern u32 D_004E2F84[]`, the prototype `func_00105910(u64 *, u64, int)` (as MiniMap.c),
  the inline `pb_unit` and the macro `PB_BARQ`. The forward prototype's last parameter renamed
  z -> k (same type).

### ScenePreBattle 0x2D0970 (0xA70, 668 instructions): parked 89.1% after 9 runs

The team's name row (1-3 names by `t->f460`, sprites between them, centred on the total width).
Structure and every instruction match; the residue is colouring only: the original keeps the
font pointer `&D_00361E70` in a1 and `t->f460` in a2 (ours a2 / a1), and the case-3 width
registers and the spill slots of x0 / x1 follow from that. Nothing of the font-pointer
placement, the switch value as a local, the total-width order or the declaration orders moved it
(details and ideas in `nonmatching/ScenePreBattle/func_002D0970.c`).

### Not reached

ScenePreBattle 0x2CDBF0 (0x1290) and SceneCharaSel 0x2AC6E0 (0xE40, needs the `vcallms 0x0`
form first) were not started: the batch's budget ran out after 0x2D0970.

## What remains (for batch 103, in this order)

1. ScenePreBattle 0x2CDBF0 (0x1290) as a template.
2. SceneCharaSel 0x2AC6E0 (0xE40, VU0): first a `vcallms 0x0` form in include/vu0.h (at most 6
   small od.sh compiles), skip if none works.
3. ScenePreBattle 0x2D0970 (parked 89.1%): try batch 102's numbering findings on the font
   pointer / `t->f460` pair (the original gives the font pointer the lower register).
4. ScenePreBattle 0x2D3850: only after a study of the 4x4 matrix-template copy shape.

## For the next review

- Queue item 104 says the old C unit tu_00304880 had 19 C functions; it had 1 (func_00305500).
  0x304880-0x305AE0 now has 2 C functions (0x304AB0, 0x305500), the merged unit 3 of 65.
- The matrix-template copy (row 0: two `sq` + three `swc1`, rows 1-3: one `sq` + four `swc1`,
  every word loaded fresh) blocks ScenePreBattle 0x2D3850 (about 450 of 1064 instructions) and
  is the shape batch 68 left open: worth a study item of its own.
- `D_00398E00` (floor prices) moved to types.h; file_map gives it to saveload.c's .rodata with
  low confidence - its real owner is still open.
- Two fixes for the same `(i + 1) << 3` shape now exist (ScenePreBattle's u32-index inline,
  SceneCharaSel 0x2A9410's `i++` in the case); both are in the guide.
