# Batch 95: promote font and tu_0021DBE0, large functions (real build)

## Summary

- **Part 1: two promotions** (both with batch 94's widened rows; sha1 OK at the first build
  each, no code change):
  - **font.c** (`staging/font.c` -> `src/font.c`): 0x144340-0x147B20, 17 functions, 10 C (0x1520
    bytes), 2 parked (`nonmatching/font/`), 5 glyph draws still asm.
  - **tu_0021DBE0** (`staging/tu_0021DBE0.c` -> `src/tu_0021DBE0.c`): 0x21DBE0-0x21E350 (the file
    map's tu_0021DFD0 merged in), 7 functions, 6 C (0x380 bytes), func_0021DBE0 parked 97.6%
    (`nonmatching/tu_0021DBE0/`).
- **Part 2: large functions** (templates, `scratch_b95/`): MiniMap 0x21B470 (0xAF0) **MATCH**
  in 7 runs; MiniMap 0x218550 (0x6C0, VU0) **parked 60.9%** after 6 runs
  (`nonmatching/MiniMap/func_00218550.c`). MiniMap.c: 20 functions C, 5 asm (0x218550, 0x2191D0
  and 0x21A820 parked, 0x21ABF0, 0x21CC70).

## Part 1: promotions

### font

- `config/file_map.csv`: rows tu_00144340 + font.c replaced by one `.text` row
  `0x00144340,0x00147B20,.text,mwcc,font.c,medium,...`; the `.bss` rows are now tu_00143B80
  0x47C080-0x47C0A0 and font.c 0x47C0A0-0x47C0D0 (as batch 94's "Unit boundary").
- `config/units.csv`: `font,c,0x144340-0x147B20,0x376D00-0x376D50,,` after `file`
  (`rodata_range.py --staging` re-run first: same range; jtbl_00376D00 and "font.c" `ok`).
- configure, `tools/promote.py font` (17 functions, 10 C, 7 INCLUDE_ASM), `mwcc_try.py src/font.c
  --data`: 10/10 MATCH, data OK for 0x376D00 / 0x376D40; `ninja` OK with the widened row (no
  fallback needed).
- Headers (`include/font.h`): `func_001471D0` / `func_001475B0` return `int` (the definitions
  return the width; every caller ignores it - all units unchanged); new `func_00147060` (the
  centred box draw; SceneMugenSel.c dropped its local `char *msg` copy); font.c includes font.h
  and dropped its own copies of func_00146630 / func_001471D0. The font types (FontRec, FontCtx,
  FontState, FnRgba) stay in font.c (no second user yet; cmnparts.c's CpFont is a view of font
  record [1] - a later header candidate).
- Linkage all global (as the promotion list); data stays extern (D_00361E40, D_0047C0A0,
  D_00376C80, D_00376CE0).
- Parked files moved to `nonmatching/font/` (re-run lines point at `src/font.c` now);
  `tools/check_parked.sh nonmatching/font`: 80.0% / 93.1%, as their headers.

### tu_0021DBE0

- `config/file_map.csv`: rows tu_0021DBE0 + tu_0021DFD0 replaced by
  `0x0021DBE0,0x0021E350,.text,mwcc,tu_0021DBE0,...`; the `.sbss` row 0x39C618-0x39C628 now
  belongs to tu_0021DBE0.
- `config/units.csv`: `tu_0021DBE0,c,0x21DBE0-0x21E350,,,` between MiniMap and StgAmbient (no
  `.rodata`: `rodata_range.py` "uses no .rodata").
- configure, `tools/promote.py tu_0021DBE0` (7 functions, 6 C), 6/6 MATCH, `ninja` OK with the
  merged row (no fallback to two units needed).
- Header moves:
  - `include/Field.h` gets Field.c's `FldQ`, `FldBits`, `FldInfo` (with tu_0021DBE0's `f18[5]` at
    0x18 in place of Field.c's pad), `FldCell`, the inlines `fld_cell` / `fld_rec` and `u16
    func_0018F9E0(StageHdr *, FldQ *)`; Field.h now includes `types.h` (every unit that includes
    Field.h already included types.h before it). Field.c and tu_0021DBE0.c dropped their copies
    (Field.c 40/40 MATCH, tu_0021DBE0.c 6/6). The parked standalone
    `nonmatching/Field/func_0018D230.c` had its own `FldCell` (same f10 / f17 offsets) and broke
    (redeclared): its copy dropped, 36.0% as before.
  - New `include/tu_0021DBE0.h`: `u8 *func_0021E060(u8 *c)`. sc_ubase.c dropped its local `int
    func_0021E060(s8 *)` and passes `(u8 *)&cp` (it only tests the result: sc_ubase 6/6 MATCH).
  - `FldBits` / `FLD_TBL` / `FldNode` / the enum `FldJ` stay in Field.c (only `FldBits` moved,
    because FldInfo needs it).
- Parked file moved to `nonmatching/tu_0021DBE0/`; check_parked: 97.6% as its header.
- After all moves: `tools/dk.sh python3 tools/harness_all.py`: 69 units, bad 0;
  `tools/check_parked.sh`: 89 files, all OK.

### Guide

- §6 "font / tu_0021DBE0 (batch 94 ...)": batch 94's idioms a-u.
- §4 headers table: font.h row (the int returns, func_00147060), new rows Field.h (the cell types)
  and tu_0021DBE0.h.

## Part 2: large functions

| function | size | result | runs | what decided it |
|---|---|---|---|---|
| MiniMap 0x21B470 | 0xAF0 | MATCH | 7 | loop-invariant colour / XYZ words written inside the loop (MWCC hoists and spills them: 85.8% -> 97%); quad store order rgbaq, uv0, uv1, xyz0, xyz1 (97.0% -> MATCH); ST words through f32 locals |
| MiniMap 0x218550 | 0x6C0 | parked 60.9% | 6 | CSE / register copies and half 0's distance test (see the parked file's header) |

### 0x21B470 (MATCH)

- Second half of the packet set-up of map k for both buffers (after func_0021B220): A+D block at
  f18A0 with the map scissor, the strip fB3F0, the quads f9E60 / dyn[0x184] / f9C30[6] /
  ent[8][3] / fA630[8] / pt[12][3] / f9E10 / f18F0[32] (texture ids 0x3F2D..0x3F32 of the pack
  D_004E3070), the full-screen scissor block fB470 and the corner quads q[0] / q[1].
- MiniMap.c type changes: new `MnStrip` (hdr[4], rgbaq, v[4][2], pad; 0x70) for `fB3F0`; new
  `MnTagB` + `MN_EOP(t)` (the GIF tag EOP bit as a 1-bit field); `MnBuf.f18A0[0x40]` became
  `u64 tag5[2]; u64 ad5[3][2];`; `fB470[8]` became `u64 fB470[4][2]`. Every other MiniMap
  function still MATCH (20/20).
- New prototypes / externs in MiniMap.c: `func_001051B0(u64 *)`, `func_00105B60(u64 *, u64, int)`,
  `extern u64 D_004E3070[]` (cmnparts.c's texture pack; local for now), `extern const u8
  D_0037BD6C[] / D_0037BD6D[] / D_0037BD6E[]` (three arrays: one array indexed 0..2 was
  "inconsistent").
- Steps: draft 85.8% (invariants before the loop) -> invariants inside the loop 97.0% -> store
  order uv0, uv1, xyz0, xyz1 MATCH. Also needed: `MnStrip *r = &p->fB3F0` (direct members fold
  each offset), the scissor of fB470[3] through a local `v` computed before the pointer.
- The helpers `MN_ST2` / `MN_YY` / `MN_QSET` sit above the function with a comment.
- Tried and dropped: a direct `MnMap D_0058DBA0[2]` declaration (types.h's `u8 []` renamed):
  20/20 MATCH too, but not needed - `MN[0].f282` already folds as the splat label.

### 0x218550 (parked 60.9%)

- Template `scratch_b95/t550.c`, 46 versions over 6 runs. Right: the data flow, the VU0 block,
  half 1's distance test and tail, the XYZ words. Wrong: half 0's p / distance test shape (the
  original uses folded MN[0] fields and a plain `bc1t`), a register copy of m for the draw in both
  halves (an inline helper with a MnMap * parameter? tried, 55-58.6%), the recomputed chara
  address for the level byte (ours CSEs it), func_00191070 returns int.

## Guide

- §6 new block "MiniMap 0x21B470 / 0x218550 (batch 95)": loop-invariant hoisting / spill, ST words
  through f32 locals, the EOP 1-bit field, quad store order, the sub-struct pointer, the local
  before a pointer taken after calls, three `.rodata` byte arrays, MN[0] constant folding.

## What remains of item 95

- Not reached (budget): MiniMap 0x21CC70 (0xDE0), SceneCharaSel 0x2AC6E0 (0xE40, VU0), StateShop
  0x2DD770 (0xD40), ScenePreBattle 0x2D3850 (0x10A0, VU0).

## For the next review

- 0x218550: start from the parked file's leads (int return of func_00191070; a helper that takes
  the map pointer for the draw; the level byte read in a form MWCC does not CSE with mn_has).
- `D_004E3070` (texture pack handle) is a local extern in MiniMap.c; cmnparts.c reaches it as
  a member of its block (CpTex at 0x90) and types.h has the neighbour `D_004E3078[]`: a types.h
  candidate (`extern u64 D_004E3070[]`) when a second unit needs it.
