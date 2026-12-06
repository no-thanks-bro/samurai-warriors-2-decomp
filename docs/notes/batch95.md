# Batch 95: promote font and tu_0021DBE0, large functions (real build)

## Summary

- **Part 1: two promotions** (both with batch 94's widened rows; sha1 OK at the first build
  each, no code change):
  - **font.c** (`staging/font.c` -> `src/font.c`): 0x144340-0x147B20, 17 functions, 10 C (0x1520
    bytes), 2 parked (`nonmatching/font/`), 5 glyph draws still asm.
  - **tu_0021DBE0** (`staging/tu_0021DBE0.c` -> `src/tu_0021DBE0.c`): 0x21DBE0-0x21E350 (the file
    map's tu_0021DFD0 merged in), 7 functions, 6 C (0x380 bytes), func_0021DBE0 parked 97.6%
    (`nonmatching/tu_0021DBE0/`).
- Part 2: large functions (below).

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
