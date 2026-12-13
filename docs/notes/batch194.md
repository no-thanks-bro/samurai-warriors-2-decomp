# Batch 194 - tu_00315390, the item / character panels: the small functions (staging, harness only)

## Summary

- **tu_00315390** (`staging/tu_00315390.c`, new, from scratch): the file map's row
  0x315390-0x31D9C0 (33 functions, 0x8630 bytes). All **22 functions under 0x400 bytes
  match**, and the two template large ones the queue named, **func_00317F30 (0x400, FPU)
  and func_00318DB0 (0x470)**, match too: **24 of 33 functions, 0x3250 bytes**, nothing
  parked. The nine other large ones (0x4F0-0x1DA0) stay asm placeholders. About 45 compile
  runs. Final check against the live `include/` (`mwcc_try.py --data`, no `-I`): 24/24.
- What the unit is: the drawing helpers of the pre-battle / post-battle / shop screens
  (ScenePreBattle.c, tu_002BBF00.c, tu_002C2160.c, tu_002ED2E0.c, tu_002F9D10.c,
  tu_0034D1E0, SceneMugenSel.c, StateConfig.c, StateTreasures.c call them): the item card
  (func_00316E10 / func_00316A80: window, name, picture, kind plate, "%d" number, the
  (kind, value) pairs), the item-kind page of a character (func_00316210: 4 x 10 level
  plates from GameChara.fC5[]), the record rows and cards of the list (func_00317C40 /
  func_00317F30), the level plates and their texture texts (func_0031B090 / func_0031D170 /
  func_0031D430 / func_0031D750), the level gauge (func_00318DB0), the rank page texts
  (func_0031A8D0 / func_00318B50 / func_00318C70), a quad (func_00319D40) and the
  character-id list (func_00318330, StateTreasures.c's func_001F0060 twin).
- `tools/loop_guards.py --unit tu_00315390`: 0 guarded loops (run first).

## Per-function table

| address | size | runs | what made it match |
|---|---|---|---|
| 0x315390 | 0x50 | 1 | `func_001B1890(b, k + 0x2B, ...)`, `u8 k` |
| 0x3153E0 | 0x50 | 1 | as above, image 0x26, `u8 a` |
| 0x3165C0 | 0x2C0 | 2 | an `int id = it->id;` for the name test (the `(u8)(it->id % 4)` form gave one extra `andi`) |
| 0x316880 | 0x200 | 2 | `int d = (u8)(lv / 10);` (a u8 local re-masked it) |
| 0x316DE0 | 0x30 | 1 | wrapper of func_00316E10 |
| 0x316E10 | 0x340 | 1 | first try (twin of tu_002C2160.c's card code) |
| 0x317150 | 0xA0 | 1 | first try |
| 0x3171F0 | 0x250 | 2 | `extern u8 D_0039C298[4];` sized (gp-relative); `[]` (lui / addiu) moved the whole register allocation (77.9%) |
| 0x317440 | 0xC0 | 1 | first try |
| 0x318330 | 0x80 | 1 | first try (TrList twin) |
| 0x318B50 | 0x120 | 1 | inline `t315_rank` switch, then a switch on its result |
| 0x318C70 | 0x140 | 1 | the same with func_0031DD70 |
| 0x319D40 | 0x310 | 3 | the two x words as locals `long x0 = PX(x); long x1 = PX(x + w);` (in place the `or` operands of p[6] / p[10] came out swapped; ScenePreBattle.c's operand-order spelling did not help) |
| 0x31A8D0 | 0x190 | 4 | a u32-index inline `t315_msg(u32 j)` for D_00388EC0[]; **C0 before C4** (see idioms) |
| 0x31B040 | 0x50 | 1 | first try |
| 0x31B090 | 0x340 | 2 | `PX(w + x)` / `SY(h + y)` operand order for the far corner |
| 0x31D170 | 0x2C0 | 1 | first try (store order p[3], p[4], p[5], p[7], p[6], p[8]) |
| 0x31D430 | 0x320 | 2 | `v = D_00398820[n][1];` read before `u = D_00398820[n][0];` |
| 0x31D750 | 0x270 | 1 | first try |
| 0x316A80 | 0x360 | 1 | first try (func_00316E10's twin; even the stray `nop` before the epilogue came out) |
| 0x317C40 | 0x2F0 | 1 | first try, with the +0x1D06 two-byte record view (tu_002ED2E0.c's T2EDR2) |
| 0x316210 | 0x3B0 | 6 | `int a` + func_0031DC50 seen with `int alpha` (rename, see idioms); the record read in place `D_004DEAB0.chara[ch].fC5[i * 10 + j]` (a `GameChara *` local swapped the base / offset registers); colour `(t315_on(v) == 1) ? 0x80 : 0x4A` with the if-return inline and `(u8)col` at the call |
| 0x317F30 | 0x400 | 3 | an `int n = id;` copy (declared after the template copy) for the int-typed uses, the u8 parameter itself for func_00315300, `t + id` and D_0037A386[id] |
| 0x318DB0 | 0x470 | 2 | declaration order `dy1, dx1, dy2, dx2` (sets the spill slots) and `int cy2; int cy;` (the two row y's as separate locals, cy2 declared first); a `cx2 = cx + 0x16` local for the last four calls |

## Parked

- None.

## New idioms

- *Two stores of the same value to two symbols that share a `%hi` swap invisibly*: in
  func_0031A8D0 `D_0047C0C0[0] = 16.0f; D_0047C0C4[0] = 16.0f;` and the reverse order both
  report MATCH (the instruction words are equal, only the two `%lo` relocations trade
  places). Check such pairs with `--diff` (the relocation column): only C0-then-C4 has the
  original's relocations here.
- *A sized `.sdata` extern changes the whole function*: `extern u8 D_0039C298[];` gives
  `lui/addiu` for its address and with it a different register allocation (func_003171F0
  77.9%); `[4]` gives `addiu t1, gp, %gp_rel(...)` and the match. (tu_002C2160.c and
  tu_002ED2E0.c declare it `[]` and match that way: per unit, as the original compiled it.)
- *A caller that passes an int alpha unmasked to func_0031DC50* (types.h: `u8 alpha`, batch
  77): func_00316210 masks its int `a` (`andi`) for func_0030DBC0 / func_0030FF00 but passes
  it raw to func_0031DC50, func_0031B090 (`int b`) and func_0031D750; with `u8 a` the int
  callees func_0031B090 / func_0031D750 got the `andi` instead. The unit sees func_0031DC50
  as `(..., int alpha)` through the rename around the include of guide section "the
  callee's parameter type decides the mask, per caller" (tu_0024EDC0's func_002081F0):
  `#define func_0031DC50 t315_func_0031DC50_u8` before `types.h`, `#undef` + own prototype
  after the includes.
- *A u8 parameter with an `int` copy*: func_00317F30 masks `id` once at entry (`andi s1, t2`)
  for the record address, `t + id`, the level test and the name table, but passes the raw
  register to func_00315300 (`u8 id`) and re-masks after a join for D_0037A386[id].
  `int n = id;` (declared after the template copy, before the pointer it feeds) and `n` in
  the address / level / name uses gave it; `t + id` (not `t + n`) gives the original's
  `daddu v0, s1; addu a0, s7, v0` copy.
- *Spill slots follow declaration order*: in func_00318DB0 the four ints set in the
  if / else (all spilled to 16-byte slots 0x170-0x1A0) had to be declared `dy1, dx1, dy2,
  dx2` (first declared = highest slot); one reused `cy` local left the second row's y in the
  lowest slot, `int cy2; int cy;` put both where the original has them.
- *The item-count flag inline is shared again*: `static inline int t315_on(u8 v) { if (v ==
  0) return 0; return (v & 0x80) == 0; }` (StatePreBattle.c spb_on, batch 81) with
  `(t315_on(v) == 1) ? 0x80 : 0x4A` gives the materialised `bnez; b; daddu v1, zero; andi
  0x80; xor zero; sltiu 1` then `li 1; bne`; a plain `&&` / `!(v & 0x80)` folds into branches.

## Promotion list

- `config/units.csv` row, between `tu_00300360` (line 117) and `BriefingCmnParts` (line 118):
  `tu_00315390,c,0x315390-0x31D9C0,,,`
  No .rodata / .data range from C: every data item the C functions use is an extern (see
  below); the map's .data row 0x36DFE0-0x36E280 and .rodata row 0x3986B4-0x398940 stay asm.
  `tools/rodata_range.py --staging` offers `0x398824-0x398890` for "D_00398824": ignore it -
  that label is D_00398820 + 4 (the v column of the same table, which func_0031D430 reads
  as `D_00398820[n][1]`), not an object of its own.
- Data the C functions use (all extern, all asm data rows):
  .data D_0036DFE0 (rank records, func_0031A8D0), D_0036E060 (gauge layout, func_00318DB0),
  D_0036E1C0 / D_0036E1D0 / D_0036E1F0 (func_00316210's three template copies, `lwc1/swc1`),
  D_0036E218 (digit colours, func_00316880; tu_002C2160.c reads it too), D_0036E250
  (func_00317F30's template copy); .rodata D_00398820 (func_0031D430), D_00398890
  (func_0031B090), D_00398668 ("%d" in tu_00314CC0's row, func_00316E10 / func_00316A80 -
  kept extern, see "Unit boundary"), D_00398320 / D_00398330 (func_00318DB0's thresholds -
  they sit in tu_00300360's .rodata row, see below); .sdata D_0039C298 (`[4]`).
- Linkage: called only inside the unit and in C here: func_00315390, func_00316880,
  func_003171F0, func_0031D430 - static candidates (a test with all four `static` kept
  24/24). The asm ones called only inside (func_00317500, func_003183B0, func_0031B3D0)
  stay global while asm. Everything else has callers in other units (list below).
- Prototype differences in other units (the definitions' types are the ones above; same
  widths everywhere, so no call changes - only a header move would need them settled):
  - func_00316210: ScenePreBattle.c `u8 a` - the definition has `int a` (see idioms).
  - func_00318DB0: ScenePreBattle.c / tu_002F9D10.c `(int x, int y, int z, int a, u8 lv)` -
    the definition has `u8 a` (raw to the u8 params of func_002D2660 / 2AC0, `andi` for
    func_0030C040).
  - func_0031B090: ScenePreBattle.c as the definition; tu_002C2160.c `int lv`;
    tu_002ED2E0.c `u8 a`. A `u8 b` in the definition broke it (65%).
  - func_0031D170: tu_002C2160.c `int lv` (definition `u8 lv`).
  - func_00317150 / func_00317440 / func_00317C40 / func_00317F30: ScenePreBattle.c `int x,
    int y` for the first two (the definition: `CpBuf *`, image pointer); tu_002ED2E0.c `void
    *`. func_00317C40's parameter names in ScenePreBattle.c (z, r0, r1, f ...) are
    positional only.
  - func_003165C0 / func_00316A80: ScenePreBattle.c `PbItem *it` (definition `GcItem *`).
  - func_00316E10: tu_002C2160.c `void *` for pk / b / e (definition `CpBuf *`, `GcItem *`).
  - func_00318330: StateConfig.c `void *p` (definition `T315List *`).
  - func_0031AA60 (asm): SceneMugenSel.c `u8 alpha`; this file's forward declaration says
    `int alpha` - settle it when 0x31AA60 is written.
  - func_0031DC50 (tu_0031D9C0, asm): types.h `u8 alpha`, this file needs `int alpha` (the
    rename around the include).
- Other units' functions first declared here: func_0030FF00 (tu_0030FB80, asm),
  func_0030D170 (tu_0030CDE0, asm), func_00315070 / func_00315300 (tu_00315070, asm);
  func_001056F0 as ScenePreBattle.c, func_0030C040 / func_002D2660 / func_002D2AC0 as
  tu_002C2160.c declares them.
- Types: T315Def / T315Tbl and T315R2 / T315TblR2 are cast views of D_00378680 (+0x1890
  12-byte records, +0x1D06 2-byte records: StateShop.c ShopDef, tu_002ED2E0.c T2EDR2);
  T315UInfo is a view of sc_ubase.h UBaseRec (s16 at 0xC / 0x10 / 0x16); T315I4 / I6 / I8 /
  I9 are the word-copy template structs (guide "element-wise template copies").

## Unit boundary

- **Recommendation: keep the text rows as the map has them for the promotion** (tu_00314CC0,
  tu_00315070 before; tu_0031D9C0 after; all asm) and keep all data rows asm - the C file
  then owns no data and the build cannot move. The evidence below says the rows around it
  are very likely one source file, but nothing in this batch needs that decision.
- **tu_00314CC0 (2 functions) and tu_00315070 (6) belong to this file** (strong):
  - "%d" at D_00398668 is used by tu_00314CC0's func_00314F00 and by this row's
    func_00316A80 / func_00316E10 (and the asm func_00317500). MWCC pools equal literals
    per file and the linker does not merge them across files (the binary has several
    separate "%d"), so one "%d" for both rows means one file.
  - .rodata is monotone across the three rows in text order: 0x398650 "'" / 0x398658 "\""
    (func_00314CC0), 0x398660 "0" / 0x398668 "%d" (func_00314F00), jtbl_00398670
    (func_00315240), then this row's items from 0x3986B4 (D_003986B0..B4 func_003183B0 /
    func_0031A050, D_003986C0.. func_0031AA60 / func_0031B3D0, D_00398820 func_0031D430,
    D_00398890 func_0031B090).
  - tu_00315070's functions are called by this row (func_00315070 by func_00316E10,
    func_003150C0 by 0x3165C0 / 0x316A80 / 0x316E10, func_00315170 by 0x3171F0 /
    0x317500, func_00315300 by 0x317C40 / 0x317F30) and by other units, so they stay
    global; func_00314F00 is called only by func_00314CC0 (static candidate), func_00314CC0
    by tu_002BBF00's func_002C04C0.
  - func_003150C0's template copy D_0036E1A0 sits inside this row's .data, between other
    template copies of this row (D_0036E1C0 func_00316210 ... D_0036E250 func_00317F30) -
    the template order is text order through both rows.
- **The .data row 0x36DFE0-0x36E280 also holds tu_0030BFF0's data** (far before):
  D_0036E160 (a table of eight function pointers, func_0030C040) and D_0036E180 (eight
  pointers to the strings D_003983B0.., func_0030C090) sit between this row's tables
  (D_0036DFE0 .. D_0036E15F: func_0031A050, func_00318DB0, func_00319220, func_00319710 -
  file-scope tables) and its template copies (D_0036E1A0 ..). The strings D_003983B0.. and
  this row's D_00398320 / D_00398330 (func_00318DB0 only) sit in **tu_00300360's .rodata
  row** 0x398070-0x398410 (that row stays asm in tu_00300360.c, so nothing breaks now).
  One reading that fits all of it: a single file from tu_0030BFF0 (0x30BFF0) through this
  row - file-scope initialised data first (.data), initialiser literals and const tables
  first in .rodata (D_00398320.., D_003983B0..), then the functions' literals in text order
  (tu_00310490 0x398410, tu_00313FD0 0x3985F0, tu_00314CC0 0x398650, tu_00315070,
  this row). That would make tu_00300360's .rodata row end near 0x398320 and the .data /
  .rodata rows of tu_0030BFF0 .. tu_00315390 one each. Not tested (no build here);
  it is a question for the map, not for this promotion.
- **tu_0031D9C0 (2 functions) after**: func_0031D9C0 is called only by func_0031DC50;
  func_0031DC50 is called by 9 units including this one. Its .rodata row (0x398940-0x398B80)
  follows this row's directly and is used only by it - fits the same file as well as its
  own; no shared literal. BriefingCmnParts.c (C, 0x31DD00) starts its own .rodata at
  0x398B80 - the end of the group is clean there.
- Rows before tu_00314CC0: tu_00313FD0's functions are called by tu_002C2160.c,
  ScenePreBattle.c and inside the row; tu_00312BE0's func_00313070 is called here. No
  shared literal checked for them.

## What remains

- The nine large functions: 0x315430 (0x6C0), 0x315AF0 (0x720), 0x317500 (0x740),
  0x3183B0 (0x7A0), 0x319220 (0x4F0), 0x319710 (0x630), 0x31A050 (0x880), 0x31AA60
  (0x5E0), 0x31B3D0 (0x1DA0). func_00317500 is func_00317440's body (the record card:
  D_0036E230 template, "%d", func_00315170); 0x319220 / 0x319710 are called next to
  func_00318DB0 by the same two callers (ScenePreBattle.c func_002DAAA0, tu_002F9D10.c
  func_002FDD20) and read the .data tables D_0036E0E0 / D_0036E120 the same way;
  0x3183B0 is the body of 0x318B50 / 0x318C70; 0x31B3D0 the text of the level plate
  (func_0031B090 calls it with `(x, y, z, a, b, k + 1, id, lv, 1, w / 112.0f)`).
- Suggested next: promote this file (row above; the nine stay asm), then 0x319220 and
  0x319710 with func_00318DB0 as the template, 0x317500 with func_00316E10 / 0x317C40.

## For the next review

- **Boundary decision** (`NEEDS FABLE: yes - boundary`): the promotion can go ahead with the
  rows as they are (no data from C). Separately: tu_00314CC0 + tu_00315070 + tu_00315390
  share a pooled "%d" (one file); the .data / .rodata rows suggest the file may reach back
  to tu_0030BFF0 and that tu_00300360's .rodata row is too long (D_00398320.. belong to
  this group). Worth a map study before any of those rows goes to C.
- func_0031DC50 needs `int alpha` here and `u8 alpha` in SceneCharaSel.c: types.h keeps u8,
  this file renames around the include.
