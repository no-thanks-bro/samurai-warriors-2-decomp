# Batch 214 (harness only): small units from scratch - tu_001AD1A0 (three rows) and tu_00268030 (staging)

## Summary

- Queue item 214. Two new staging files, both written from scratch (m2c / funcasm drafts):
  - `staging/tu_001AD1A0.c` for the file map's three rows tu_001AD1A0 (0x1AD1A0-0x1AD7E0),
    tu_001AD7E0 (0x1AD7E0-0x1ADFD0) and tu_001ADFD0 (0x1ADFD0-0x1AE940), taken as **one file**
    (see "Unit boundary - tu_001AD1A0"): **9 of 10 functions MATCH** (0x1040 bytes), one parked
    (func_001ADFD0, 0x760, 90.4%).
  - `staging/tu_00268030.c` for the row 0x268030-0x2691D0: **4 of 5 MATCH** (0xAF0 bytes), one
    parked (func_00268A00, 0x6B0, 63.5%).
- Together 13 functions / 0x1B30 bytes in C (harness, `--data` against the live `include/`),
  2 parked in `staging/nonmatching/tu_001AD1A0/` and `staging/nonmatching/tu_00268030/`
  (`tools/check_parked.sh`: both OK at their header scores).
- `tools/loop_guards.py`: 0 guards in all four rows. `tools/rodata_range.py --staging`: neither
  file uses .rodata of its own (leave the rodata column empty). No `.data` / `.bss` of their own.
- The batch was interrupted by a PC crash; the staging files were written again from the
  transcript and the header snapshot was refreshed after batch 209 part 2.

## Per-function table

| function | size | runs | result | what it took |
|---|---|---|---|---|
| func_001AD1A0 | 0x440 | 1 | MATCH | the window's two packets (band + fade); `MIN(0x200, MAX(w, 0xF0))` |
| func_001AD5E0 | 0xF0 | 2 | MATCH | `u64 *p[2]` (or q declared before p); plain p, q 76.7% |
| func_001AD6D0 | 0x110 FPU | 2 | MATCH | `f32 ch; f32 cw;` declared in this order (saved font sizes) |
| func_001AD7E0 | 0x630 FPU | 10 | MATCH | two definitions of fh / fb, `l` as a local used as `l + x` (idiom 1) |
| func_001ADE10 | 0x130 FPU | 1 | MATCH | five packets in a loop, filler, five draws |
| func_001ADF40 | 0x60 FPU | 1 | MATCH | `(f32)v / (f32)w`, the same colour twice, 0.0f |
| func_001ADFA0 | 0x30 | 1 | MATCH | wrapper |
| func_001ADFD0 | 0x760 FPU | 6 + pragma | parked 90.4% | see below |
| func_001AE730 | 0x1C0 FPU | 1 | MATCH | six packets, two ALPHA register packets (additive, then blend) |
| func_001AE8F0 | 0x50 | 1 | MATCH | wrapper (u8 alphas on the stack) |
| func_00268030 | 0x100 | 2 | MATCH | `T268Rec *const r` (idiom 2), sprites cleared per part |
| func_00268130 | 0x8D0 | 4 | MATCH | pointer IV `&p->q[3] + i`; the font inline with early returns (idiom 3) |
| func_00268A00 | 0x6B0 FPU | 8 + pragma | parked 63.5% | see below |
| func_002690B0 | 0xF0 | 6 | MATCH | `UBaseRec *b = e->f68` first, index stored right after f0 (idiom 4) |
| func_002691A0 | 0x30 | 2 | MATCH | `T268Rec *const r` |

## Parked functions

- `staging/nonmatching/tu_001AD1A0/func_001ADFD0.c` (90.4%, register allocation): the three-part
  bar's filler, func_001AD7E0 with a third bar. The original computes bar A's length
  `(int)((f32)w * va)` before the p[33] call and keeps it (then `+ x`) in s7; every spelling that
  keeps the length before the call (`l = ...; l += x;`) also makes MWCC keep GX(x) in s7 and spill
  l (82.2%); the one with frame 0xF0 and all spill slots right (90.4%) sinks the length after the
  call and colours the float parameters differently. Leads in the file's header.
- `staging/nonmatching/tu_00268030/func_00268A00.c` (63.5%, s-register colours): the code is
  right but for 4 instructions; r / p / l / lw get s3 / s0 / s2 / s1 where the original has
  s0 / s1 / s2 / s3. By the guide's numbering rules the original numbers the record pointer
  last - not a plain `T268Rec *const r` (numbered first) and not the global form (folds every
  access, 51%). Tried declaration orders, statement orders, reuse of l for x; leads in the header.

## New idioms (for the guide, if the next review agrees)

1. *A product used twice is assigned twice* (func_001AD7E0): the frame's height `fh = 16.0f * s`
   is assigned before its first use and again (same value) before the third packet; the bars'
   `fb = 8.0f * s` before each bar. With one definition MWCC folds it and the product lands in
   f0, the original has f1. The same for an int: `l = (f32)w * v2; ... GX(l + x)` with a second
   `l = (f32)w * v;` for the next bar gives the original's `addu v1, v1, s4` (length first);
   `(int)(...) + x` written inline always gave `addu v1, s4, v1`, whatever the written order.
   Spellings (`*16` / `<<4`, the order of the 1.1666666f product, helper inlines) did not matter.
2. *`T *const r = &global` for a small record* (tu_00268030, all five functions): one base
   register for every access, as the guide's addressing block says; the plain pointer folds the
   first read into `%lo(D+2)` (func_002691A0 72.7% -> MATCH, func_00268030 21.7% -> MATCH).
3. *An inline used in a loop and once after it* (func_00268130): the font-texture choice of
   cmnparts.c's func_001B0B10 (`if (t == -1) t = tex; else if (n != 0) t = tex;`) gives the
   right code after the loop, but inside the loop the original keeps a redundant `b` to the join
   after the second arm (+ nop); writing the arms as early returns (`if (t == -1) return tex;
   if (n != 0) return tex; return t;`, or a `return` in every arm) matches both places.
4. *Store order moves the loads* (func_002690B0): the original loads e->f84 before e->f82 and the
   cap e->f80 after the mult; that is the source order f0, f2 (the index, a pointer difference
   / 0x2C), f4, f6, f8 with the base record read into a local first. Other orders: 70-93%.

## Unit boundary - tu_001AD1A0

- **One file for the three rows 0x1AD1A0-0x1AE940** (NEEDS FABLE: boundary). Evidence:
  - none of the three rows has data of its own (no .rodata / .data / .bss; D_004E3070 is
    cmnparts.c's, D_00377CD0 a shared .rodata table that lies in tu_001A1EB0's rodata row and is
    used by tu_001FEBA0 / tu_00250FD0 too);
  - rows 2 and 3 are one family: func_001ADFD0 is func_001AD7E0 with a third bar, the same frame
    code, the same side colour table; tu_002C2160's func_002C44C0 / func_002C4840 call both
    entries (func_001ADFA0 and func_001AE8F0);
  - row 1 has the same filler / wrapper / entry shape, the same texture pack, and SceneCharaSel
    calls both row 1 (func_001AD6D0) and row 2 (func_001ADFA0);
  - no calls between the rows (each row's functions call only inside the row and the GS / font
    helpers), so the split costs nothing either way.
- Front end: after tu_001AABA0.c's tail (the button icons, the same packet style - a common UI
  file before cmnparts.c). Back end: cmnparts.c (0x1AE940) starts its own object API (CpObj).
  The rows could also be cmnparts.c's front ("common parts", the same D_004E3070 pack) or
  tu_001AABA0.c's tail; nothing in the data decides it. As one new unit it is the smallest
  change: `config/units.csv` `tu_001AD1A0,c,0x1AD1A0-0x1AE940,,,` between the tu_001AABA0 and
  cmnparts rows, and the file map's rows 155-157 become one row (0x1AD1A0-0x1AE940).

## Unit boundary - tu_00268030

- **The row 0x268030-0x2691D0 stands as a unit of its own** (NEEDS FABLE: boundary). It is the
  HUD's officer box: tu_001FEBA0's frame buffer part at 0x8010 (T268Part, twelve sprites) and
  the record D_00583488 (used by these five functions only, `tools/refs.py`).
- Front end: not tu_00260250's rest (batch 206 said so already; no calls either way, that unit
  draws the 0x83D0 part with the T260Pl records).
- Back end: tu_002691D0 (2 functions) draws another part of the same buffers (0xA310..0xA5E0),
  uses D_004E2FAC / D_004E2FB0 and func_001A7AA0, not D_00583488 and none of these functions.
  The pattern so far: one unit per part of tu_001FEBA0's frame buffer (tu_00250FD0 0x0000,
  tu_00268030 0x8010, tu_00260250 0x83D0, tu_002691D0 0xA310).

## Promotion list - tu_001AD1A0

1. `config/units.csv`: `tu_001AD1A0,c,0x1AD1A0-0x1AE940,,,` (if the boundary is accepted), no
   rodata column; `config/file_map.csv` rows 155-157 merged.
2. `src/tu_001AD1A0.c` from the staging file; the placeholder of func_001ADFD0 becomes its
   `INCLUDE_ASM` line, the parked file moves to `nonmatching/tu_001AD1A0/`. Keep its prototype
   line above (func_001AE730 calls it); it is global while it is asm.
3. Linkage: global func_001AD6D0, func_001ADF40, func_001ADFA0, func_001AE8F0 (other units),
   func_001ADFD0 (asm); static func_001AD1A0, func_001AD5E0, func_001AD7E0, func_001ADE10,
   func_001AE730 (only callers in the file; the staging file has them static already and they
   match that way).
4. Headers: types.h already has func_001AD6D0 and func_001ADFA0 (the same shapes). Move
   ScenePreBattle.c's local `void func_001ADF40(int x, int y, int z, int c, int w, int v, int k,
   f32 s);` next to them. tu_002C2160.c's local prototype of func_001AE8F0 has `int f, int g`
   where the callee reads u8 alphas (`u8 ab, u8 ac`): fix it when func_002C44C0 / func_002C4840
   (asm) are matched, or move the staging prototype to types.h.
5. All data extern (D_004E3070, D_00377CD0, font.h's D_0047C0C0 / C4).

## Promotion list - tu_00268030

1. `config/units.csv`: `tu_00268030,c,0x268030-0x2691D0,,,` after the tu_00260250 row, no
   rodata column.
2. `src/tu_00268030.c` from the staging file; func_00268A00's placeholder becomes its
   `INCLUDE_ASM` line, the parked file moves to `nonmatching/tu_00268030/`.
3. Linkage: all five global (func_00268130 / func_00268A00 called by tu_001FEBA0,
   func_002690B0 / func_002691A0 by tu_001D34B0 (asm), func_00268030 by the asm func_00268A00).
4. Types local (T268Quad / T268Part / T268Buf / T268Hud / T268Rec / T268Off / T268E / T268Font);
   they mirror tu_001FEBA0's T1FEBuf / T1FEHud and tu_00260250's T260Quad. All data extern
   (D_00583100, D_005833E0, D_00583488, D_004E3070, D_004E2FBE, the font words D_00361E70..9A).
5. Prototype conflicts with other files (no compile clash, separate TUs): tu_001FEBA0.c declares
   `void func_00268130(void *p, CpObj *o)` (fine); cmnparts.c's local prototype of the asm
   func_001B04F0 is `void (..., int e, int f, f32, f32)`, func_00268A00 shows it returns the
   glyph count and its 7th argument is an out pointer (`u32 *`, the drawn width) - the staging
   file declares `int func_001B04F0(u64 *p, int a, QVec *v, int col, int alpha, int e, u32 *out,
   f32 sx, f32 sy);`.

## What remains

- func_001ADFD0 (90.4%) and func_00268A00 (63.5%), both register allocation; leads in their
  files. tu_002691D0 (next row, 2 functions, 0xFE0 bytes) is the obvious next small unit of the
  same HUD family.

## For the next review

- Boundary decisions (both "NEEDS FABLE"): one unit for 0x1AD1A0-0x1AE940, and tu_00268030 as
  its own unit.
- Idioms 1-4 for the guide (two definitions of a product, const record pointer in a whole unit,
  the inline with early returns inside a loop, store order moving loads).
