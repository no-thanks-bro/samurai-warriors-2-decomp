# Batch 238 — harness-only: the five rows after tu_00197AB0.c, 0x19AD10-0x19E2E0 (staging)

## Summary

- Queue item 238: the five file-map rows 0x19AD10-0x19E2E0 (38 functions, none in
  config/units.csv), written from scratch as **four staging files**: tu_0019AD10, tu_0019BA20
  and tu_0019CBE0 one per row, and **tu_0019D020 for the two rows tu_0019D020 + tu_0019D310**
  (their strings share one .rodata row - see "Unit boundary").
- Result: **34 of 38 MATCH** in the harness; **3 PARKED** (func_0019C3F0 99.0%,
  func_0019C050 82.8%, func_0019D730 96.0%); **1 not tried** (func_0019DA50, 0x890, no budget
  left - placeholder `/* func_0019DA50: asm */`).
- `tools/verify.sh staging/tu_0019AD10.c staging/tu_0019BA20.c staging/tu_0019CBE0.c
  staging/tu_0019D020.c` passes (7/7, 8/8, 6/6, 13/13); every file also checked with `--data`
  against the live include/ (all data items OK: AD10 2 .data + 3 .sdata + 2 jump tables,
  BA20 1 jump table, D020 the three strings). The three parked files re-run as --variants
  files against their staging file: 99.0%, 82.8%, 96.0%.
- loop_guards.py: 0 constant-init guards in all five units.
- **func_0019D220**: the definition is `u16 func_0019D220(int i)` - returns the u16 `f00` of
  sc_ubase's record `func_0019A520(i)`; the parameter goes to func_0019A520 unmasked, so it is
  int-wide (a `u8` parameter adds `andi 0xFF`: 93.8%, tested). tu_002F9D10.c's (and
  tu_002C2160.c's) `u16 func_0019D220(int ch)` is right; SceneTitle.c's `u16
  func_0019D220(u8 i)` has the wrong parameter (same code at its calls, the caller masks).
  The same holds for func_0019D1E0 (`u16 (int)`, u8 tested 93.8%; SceneTitle.c says u8).
- Boundary: **NEEDS FABLE: yes — boundary** (rows tu_0019D020 + tu_0019D310 joined into one
  file; tu_0019E2E0 open).

## Per function

| address | size | file | result / what made it match |
|---|---|---|---|
| 0x19AD10 | 0x80 | tu_0019AD10 | MATCH: static filler (ids into the list) |
| 0x19AD90 | 0x290 | tu_0019AD10 | MATCH: static; its id template (.data 0x363270) as an initialised local int array (lwc1 / swc1 copy); the early exit as if / else (no duplicated return) |
| 0x19B020 | 0x1F0 | tu_0019AD10 | MATCH: static; local template (.data 0x363280) |
| 0x19B210 | 0x170 | tu_0019AD10 | MATCH: static; local template (.sdata 0x39BF90) |
| 0x19B380 | 0x1E0 | tu_0019AD10 | MATCH: static; local template (.sdata 0x39BF98); a static callee above it fixes its registers |
| 0x19B560 | 0x170 | tu_0019AD10 | MATCH: static; local template (.sdata 0x39BFA0) |
| 0x19B6D0 | 0x350 | tu_0019AD10 | MATCH: global (tu_001BF8E0.c calls it); jump tables 0x377B00 / 0x377B50; the f10 switch in the else branch |
| 0x19BA20 | 0x230 | tu_0019BA20 | MATCH: static; jump table 0x377B80 |
| 0x19BC50 | 0x140 | tu_0019BA20 | MATCH: static; switch on w->f00 0x24C / 0x24D (0x24C body first), `int b` tested as `(u8)b`, `if (c <= n) c = n + 1;` (sltu at) |
| 0x19BD90 | 0x1A0 | tu_0019BA20 | MATCH: global (sc_ctrl.c calls it) |
| 0x19BF30 | 0x120 | tu_0019BA20 | MATCH: static; flags materialised by `T19B_ON(x) ((T19BBool)((x) != 0))` |
| 0x19C050 | 0x3A0 | tu_0019BA20 | PARKED 82.8% (see Parked) |
| 0x19C3F0 | 0x1A0 | tu_0019BA20 | PARKED 99.0% (see Parked) |
| 0x19C590 | 0x320 | tu_0019BA20 | MATCH: global (sc_ctrl.c); s assigned after the early return, `d = i == 0 ? -2 : -1;` as its own variable, `[d + *s->p]`, statement order of the slot set-up |
| 0x19C8B0 | 0x230 | tu_0019BA20 | MATCH: static; declaration order (i first), `T19B_U((u32)i)` after the search (no strength reduction), `if (!i) f \|= 0x10; else f \|= 0x20;`, `rec[n + (i == 0 ? -4 : -3)]` |
| 0x19CAE0 | 0xB0 | tu_0019BA20 | MATCH: static; `Sc4C794C *const s = &D_004C794C;`, n declared before w, the list append through `D_004E5BE0.n` |
| 0x19CB90 | 0x50 | tu_0019BA20 | MATCH: global (sc_ctrl.c) |
| 0x19CBE0 / 0x19CC60 | 0x80 each | tu_0019CBE0 | MATCH: const s; declaration order `u32 n = *s->p; u32 i; u8 *w = s->f4;` |
| 0x19CCE0 | 0x10 | tu_0019CBE0 | MATCH: empty |
| 0x19CCF0 | 0x100 | tu_0019CBE0 | MATCH: const s; `s->f4 = (u8 *)(w = (T19CW *)(a + 0x10));` |
| 0x19CDF0 | 0xD0 | tu_0019CBE0 | MATCH: the mode word read again through `D_004DEAB0.f4310` after stg_cur(); `Info64 *r = &D_004C7844[0][k];` local; `(T19CBool)(r->pad5 != 0) ? 0x18 : 0x17` |
| 0x19CEC0 | 0x160 | tu_0019CBE0 | MATCH: `T19CFont *const f`; glyph width macro `(c) >= 0x2C8 ? 0 : (int)(sc * (f32)(u32)f->width[c] / 20.0f)`; `int bw = ...; w += bw + sp;` |
| 0x19D020 / 0x19D0B0 / 0x19D120 / 0x19D260 | 0x70-0xC0 | tu_0019D020 | MATCH on the first compile (name strings into a buffer, "%s %s") |
| 0x19D1E0 / 0x19D220 | 0x40 each | tu_0019D020 | MATCH: `u16 (int i)` (see Summary) |
| 0x19D310 / 0x19D340 | 0x30 each | tu_0019D020 | MATCH: `T19DRec *r = T19D_REC(i + 0x1A4); return r->f02;` (the direct `return T19D_REC(i + 0x1A4)->f02;` folds 0x1A4 * 0x2C into the lhu offset) |
| 0x19D370 | 0xA0 | tu_0019D020 | MATCH: `GameChara *c = &D_004DEAB0.chara[ch]; int lv = c->f28;` (keeps `lbu 0x28`; the direct member folds it into the address) |
| 0x19D410 / 0x19D4B0 | 0xA0 each | tu_0019D020 | MATCH: `char *(char *buf, int i)`, the mode index written into the parameter (`i = 0x54` / `0x55`), `Info64 *r;` declared first, `r = &D_004C7844[0][i];` |
| 0x19D550 | 0x100 | tu_0019D020 | MATCH: `T19DRow *r = (T19DRow *)(D_00378680 + i * 12 + 0x1890);` (a T19DTbl view with a 0x1890 pad also matches) |
| 0x19D650 | 0xE0 | tu_0019D020 | MATCH: `GcItem it = ((GameChara *)&D_004DEAB0)[c].r[((GameChara *)&D_004DEAB0)[c].fC4];` and the bonus through a view `((T19DBon *)D_00378680)->b[it.id]` (keeps 0x1B18 in the lbu) |
| 0x19D730 | 0x320 | tu_0019D020 | PARKED 96.0% (see Parked) |
| 0x19DA50 | 0x890 | tu_0019D020 | not tried (budget) |

## Parked

- **func_0019C3F0** (0x1A0), staging/nonmatching/tu_0019BA20/func_0019C3F0.c, best 99.0%: the
  only miss is the order of the two induction steps (the original steps the group pointer
  `s1 += 0x6C` before the unit-slot pointer `s2 += 0x88`). 9 runs + one pragma_variants run,
  nothing better. Not tried: see the file's header.
- **func_0019C050** (0x3A0), staging/nonmatching/tu_0019BA20/func_0019C050.c, best 82.8%: the
  per-side counters through a T19BSide view of D_004E5BE0 (like tu_001BF8E0.c's T1BFSide);
  misses: k / u swapped (s5 / s3), the stack slots of stop / i / m (orig 0xF0 / 0x100 /
  0x11C, ours 0x100 / 0x110 / 0xFC), prologue load order. 8 runs + one pragma_variants run.
- **func_0019D730** (0x320), staging/nonmatching/tu_0019D020/func_0019D730.c, best 96.0%
  (8 bad of 200, one instruction short): the original converts the base rate 100 from its
  register (`mtc1 s0; cvt.s.w`), ours folds it into 100.0f; and the mask copies of the bonus
  byte. The function returns the new total (sc_ctrl.c / ItemModel.c declare it void). 5 runs +
  one pragma_variants run (--set all), nothing better.

## New idioms (for the guide, if the review agrees)

- **A field offset that must stay in the load's immediate** (`lbu 0x28(v1)`, `lhu 2(a0)` after
  `addiu a0, 0x1A4`, `lbu 0x1B18(v1)`, `lbu 0x1893(a2)`): compute base + index first and take
  the member afterwards - through a pointer local (`GameChara *c = &D_004DEAB0.chara[ch];
  c->f28`, `T19DRec *r = T19D_REC(i + 0x1A4); r->f02`) or a struct view with a pad
  (`((T19DBon *)D_00378680)->b[id]`). The direct expression folds the constant into the
  %lo address or the index product.
- **A parameter that is overwritten by a mode-dependent constant stays unmasked in its
  argument register**: `char *f(char *buf, int i) { if (mode == 2) i = 0x54; ... }`; a u8
  parameter or a separate `int k = i;` masks it and moves it.
- **Initialised local int arrays** give the lwc1 / swc1 template copies from anonymous .data /
  .sdata (an extern struct copy gives ld / sd), and the data checks OK with `--data`.
- **`(c <= n)` vs `(n >= c)`**: the first gives `sltu at`, the second `sltu v0`.
- **A ternary whose first value is for `i == 0`** keeps the original bnez layout
  (`i == 0 ? -4 : -3`, `if (!i) f |= 0x10; else f |= 0x20;`).
- **A second read of the mode word after stg_cur()** needs the block member
  (`D_004DEAB0.f4310`), not the alias D_004E2DC0[0], to be reloaded.
- `(f32)(u32)u8value` gives the unsigned conversion path (bltz / srl / or); MWCC pools equal
  string literals per file (the D020 / D310 evidence).

## Promotion lists

### staging/tu_0019AD10.c

- config/units.csv: `tu_0019AD10,c,0x19AD10-0x19BA20,0x377B00-0x377B80,0x363270-0x3632A0,0x39BF90-0x39BFA8`
  after `sc_ubase` (line 44). rodata_range.py --staging: rodata 0x377B00-0x377B80 (the two
  jump tables of func_0019B6D0); the .data / .sdata items are the initialised local arrays
  (`--data`: .data 0x363270 (0x10), 0x363280 (0x1C); .sdata 0x39BF90, 0x39BF98, 0x39BFA0
  (8 each)) = the file map's rows tu_0019AD10 .data 0x363270-0x3632A0 and .sdata
  0x39BF90-0x39BFA8.
- Linkage: the six fillers static (only func_0019B6D0 calls them); func_0019B6D0 global.
- Type conflict (no shared header): tu_001BF8E0.c declares `void func_0019B6D0(T1BFW *w, int
  *id, int a, int b)`, the definition is `(T19AW *w, int *p, u32 n, int flag)` (same code).

### staging/tu_0019BA20.c

- config/units.csv: `tu_0019BA20,c,0x19BA20-0x19CBE0,0x377B80-0x377BA0,,` after tu_0019AD10.
  rodata: jtbl_00377B80 (func_0019BA20). func_0019C050 / 0x19C3F0 stay INCLUDE_ASM (parked).
- Linkage: func_0019BA20 / BC50 / BF30 / C8B0 / CAE0 static (callers only in this file);
  func_0019BD90 / C590 / CB90 global (sc_ctrl.c). The two parked functions are prototyped
  non-static (their only caller is func_0019CB90; static once they match).
  D_004FC4C0 is only used by parked func_0019C050.
- Type conflicts: sc_ctrl.c `s16 func_0019BD90(ScRec20 *r)` vs the definition `int
  func_0019BD90(T19BW *w)` (keep both; the caller matches with s16).

### staging/tu_0019CBE0.c

- config/units.csv: `tu_0019CBE0,c,0x19CBE0-0x19D020,,,`. rodata: none (rodata_range.py: no
  .rodata). D_00361E70 (font) is another unit's extern.
- Linkage: all global (sc_ctrl.c calls CBE0 / CC60 / CCE0 / CCF0; CDF0 / CEC0 have many
  callers). Prototypes in src agree (`u8 *func_0019CBE0(u8 *)`, `int func_0019CDF0(int)`,
  `int func_0019CEC0(int, int, f32)`, `void func_0019CCF0(u8 *)`).

### staging/tu_0019D020.c (rows tu_0019D020 + tu_0019D310)

- If the review keeps the join: file_map rows 142 / 143 become one unit, and units.csv
  `tu_0019D020,c,0x19D020-0x19E2E0,0x377BA0-0x377BC0,,`. The .rodata row holds "%s %s"
  (0x377BA0), "%s" (0x377BA8), "(%s)" (0x377BB0) and zero padding to 0x377BC0 (`--data`: all
  three OK). **rodata_range.py --staging prints only 0x377BA0-0x377BA8**: it takes the .text
  range from file_map row tu_0019D020 (0x19D020-0x19D310) and so counts func_0019D410 /
  0x19D4B0 as "other units" for 0x377BA8 / 0x377BB0; re-run it once the map row is joined.
- If the review does not join: tu_0019D020 = 0x19D020-0x19D310 with rodata
  0x377BA0-0x377BA8, and the tu_0019D310 functions get their own file - but then "%s" /
  "(%s)" would have to be externs into the other unit's .rodata, which MWCC string pooling
  does not produce; the join is the evidence-based choice.
- Placeholders: func_0019D730 (parked) and func_0019DA50 stay INCLUDE_ASM.
- Linkage: all global (every function has callers in other units).
- Type conflicts (no shared header): sc_ctrl.c / tu_00245B90.c `void func_0019D020(u8 *out,
  int a, int b)` (definition returns `char *` - the buffer); PartsSugo6.c `void
  func_0019D0B0(void *, int)` (definition `char *(char *, int)`); SceneTitle.c `char
  *func_0019D410(void *buf, u8 i)` / `func_0019D4B0` (definition `int i`, unmasked),
  `u16 func_0019D220(u8)` / `func_0019D1E0(u8)` (definition `int`); sc_ctrl.c / ItemModel.c
  `void func_0019D730(int a, int b)` (the asm returns the new money / points total in v0).
  types.h's func_0019D120 / D260 / D310 / D340 / DA50 agree.

## Unit boundary

The five rows are all "low" in config/file_map.csv. .rodata is monotone with the text order:
sc_ubase 0x3779E0-0x377B00, tu_0019AD10 0x377B00-0x377B80, tu_0019BA20 0x377B80-0x377BA0,
tu_0019D020 0x377BA0-0x377BC0, tu_001A1EB0 from 0x377BC0. No row has private .bss.

### tu_0019AD10 (0x19AD10-0x19BA20)

- Own .rodata, .data and .sdata rows; the fillers are only called by func_0019B6D0, which is
  called by tu_0019BA20's func_0019BC50 and tu_001BF8E0.c (one way). Follows sc_ubase.c
  (0x19A520-0x19AD10, which has no .data row): no call between them, no shared data. Own file.

### tu_0019BA20 (0x19BA20-0x19CBE0)

- Own .rodata row (jtbl_00377B80). Calls into tu_0019AD10 (B6D0) and sc_ubase only one way;
  its entry points are called from sc_ctrl.c. Own file.

### tu_0019CBE0 (0x19CBE0-0x19D020)

- No data. func_0019CBE0..0x19CCF0 save / load / reset the placement block that
  tu_0019BA20 uses (D_004C794C) - topic shared with tu_0019BA20, but no call between the two
  rows. func_0019CDF0 / 0x19CEC0 (name id / glyph width) are called by tu_0019D020's
  functions, SceneTitle.c and others (one way). No bonding evidence; kept as its own file.

### tu_0019D020 (0x19D020-0x19D310) + tu_0019D310 (0x19D310-0x19E2E0) — joined

- **Evidence**: func_0019D410 / 0x19D4B0 (row tu_0019D310) use the strings "%s" (0x377BA8)
  and "(%s)" (0x377BB0), which lie in the .rodata row 0x377BA0-0x377BC0 that the file map
  gives to tu_0019D020, right after func_0019D020's "%s %s". MWCC pools string literals per
  file, so one object holds the three strings and so the functions of both rows.
  Both rows also share the T19DRec view of sc_ubase's records (D1E0 / D220 / D310 / D340
  are the same accessor four times).
- **tu_0019E2E0 (0x19E2E0-0x19F230, 3 functions) - open**: its functions call func_0019D550 /
  0x19D650 (one way) and are called by StateDemo.c, StatePreBattle.c, tu_001A0380,
  tu_001A0B20, tu_001BF8E0.c; it uses only shared data (D_00378680's sub-labels, D_004C7850,
  D_004DEAB0, D_004E5BE0) and no .rodata row of its own (file map: "[data interleaves:
  rodata]"). No evidence that it belongs to the tu_0019D020 file; not written by this batch.

## What remains

- func_0019DA50 (0x890, not tried), func_0019D730 (96.0%), func_0019C3F0 (99.0%),
  func_0019C050 (82.8%).
- The boundary decisions: the D020 + D310 join, and tu_0019E2E0.

## For the next review

- 34 / 38 MATCH; all four files are ready for promotion (units.csv lines above).
- Decide the join of rows tu_0019D020 + tu_0019D310 (string-pool evidence) and whether
  tu_0019E2E0 continues that file (no evidence found).
- Candidate guide entry: "a field offset that must stay in the load's immediate - pointer
  local or struct view with a pad" (five functions in this batch).
