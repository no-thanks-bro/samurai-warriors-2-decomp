# Batch 172 - tu_002ED2E0 from scratch (staging, harness only)

## Summary

- `staging/tu_002ED2E0.c` (new): **24 of 30 functions match**, 0x3860 of 0x6470 bytes - all
  19 small ones (0x22B0 bytes) and five large ones (0x2F01B0, 0x2F07D0, 0x2F1470, 0x2F1E40,
  0x2F2240; 0x15B0 bytes). One large function parked (0x2F0FC0, 98.7%), five large ones left
  as asm (0x2ED2E0, 0x2EE2A0, 0x2EF6A0, 0x2F1920, 0x2F2AC0).
- Final check against the live `include/`: `tools/verify.sh staging/tu_002ED2E0.c` ->
  `24/24 match`, `VERIFY PASS`.
- What the unit is: the shop's screens (StateShop.c's func_002E5BD0 calls one per mode;
  SceneMugenSel.c uses func_002EF4D0): the frame, the money / mode header, the item and
  record lists with their rows, the cursor window, the front menu picture. The whole .bss
  row (0x5D2E10-0x5D3010) is one work struct (T2EDWork: interpolators of every window part,
  the cursor blink records, the `busy` flag at 0x1F0, the mode word at 0x1F4).
- Boundary: both rows stay (see "Unit boundary").
- 0x2F1470 does **not** need the loop-alignment pragma (it matches plain; see below).

## Per-function table

Runs = harness compile runs with that function's code changed (variant files count once).

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_002EE250 | 0x50 | MATCH | 1 | |
| func_002EEA30 | 0x1B0 | MATCH | 1 | |
| func_002EEBE0 | 0x160 | MATCH | 1 | |
| func_002EED40 | 0xC0 | MATCH | 1 | |
| func_002EEE00 | 0x3D0 | MATCH | 1 | `T2EDI9 t = *(T2EDI9 *)D_0036D8B0;` |
| func_002EF1D0 | 0x300 | MATCH | 1 | |
| func_002EF4D0 | 0x1D0 | MATCH | 3 | `char s[12]; u64 *p[3];` (s is 12 bytes, not 16) |
| func_002EFD10 | 0x120 | MATCH | 1 | |
| func_002EFE30 | 0x380 | MATCH | 3 | unfolded message index `int j = e->id + 0xD4;`, `e->price > money` |
| func_002F01B0 | 0x460 | MATCH | 2 | `r->price > money \|\| r->price == 0` (see idioms) |
| func_002F0610 | 0xF0 | MATCH | 1 | |
| func_002F0700 | 0xD0 | MATCH | 1 | |
| func_002F07D0 | 0x440 | MATCH | 2 | `int v = e->price;` before `u8 z[4] = {0};` |
| func_002F0C10 | 0x3B0 | MATCH | 2 | `QVec pos = {0};` in a block after the colour bytes |
| func_002F0FC0 | 0x4B0 | PARKED 98.7% | 12 + sweep | see "Parked" |
| func_002F1470 | 0x4B0 | MATCH | 5 + sweep | the `switch` return (idiom 1) |
| func_002F1DF0 | 0x50 | MATCH | 1 | a 10th parameter j (passed by func_002F1E40, not read) |
| func_002F1E40 | 0x400 | MATCH | 2 | `&r[i]` instead of a moving pointer, `k <= n` |
| func_002F2240 | 0x460 | MATCH | 2 | locals `u8 a; s16 r[4]; T2EDI6 t = ...; char msg[256];`, b1 in the loop |
| func_002F26A0 | 0x240 | MATCH | 3 | ScenePreBattle.c's busy form (idiom 4) |
| func_002F28E0 | 0x1E0 | MATCH | 3 | same |
| func_002F2FE0 | 0x230 | MATCH | 1 | |
| func_002F3210 | 0xC0 | MATCH | 1 | |
| func_002F32D0 | 0x270 | MATCH | 3 | idiom 4 + `t2ed_mine` (ScenePreBattle.c's pb_mine) |
| func_002F3540 | 0x210 | MATCH | 3 | same |
| func_002ED2E0 | 0xF70 | asm | - | not tried (a switch, jtbl_0038F510: its C would emit .rodata) |
| func_002EE2A0 | 0x790 | asm | - | not tried |
| func_002EF6A0 | 0x670 | asm | - | not tried |
| func_002F1920 | 0x4D0 | asm | - | not tried (looked at: func_002F2240's list + func_002F1470's alpha loop) |
| func_002F2AC0 | 0x520 | asm | - | not tried |

## Parked

- **func_002F0FC0** (0x4B0) 98.7%, 4 bad (298 / 300):
  `staging/nonmatching/tu_002ED2E0/func_002F0FC0.c` (a `--variants` file, check command in
  its header). Everything is exact except the bar limit `lim = min(j + 5, 9)` of the
  8-bar loop: the original computes `lim = j + 5`, then `slti at, lim, 10; bnez at` over
  `lim = 9` (an if without else); the ternary gives `beqz at` + `b` (2 insns more); every
  if form (`>= 10`, `10 <=`, `> 9`, `!(< 10)`, if / else) gives the branch with `$v0` and
  swaps the registers of the u8 copy i and the func_0019D340 result (85.6%). The rest needed:
  `int id` parameter, its u8 copy `i` declared first and assigned after func_0030DBC0, the
  kind read through `D_00379F10[(u8)id]`, func_003109D0 declared with an int id (idiom 8),
  `s[128]`, the template copy of idiom 10. The pragma sweep changed nothing.

## New idioms

1. **A mid-function `return` as a switch** (func_002F1470): the original has
   `beqz x, body` / `b epilogue` with `ld ra` in the delay slot. `if (x) return;` and every
   if / else / goto form give one `bnez x` to the epilogue (98.0%). Exact:
   `switch (x) { case 0: break; default: return; }`.
2. **Which compare spelling uses `$at`**: in a branch condition MWCC puts the compare in
   `$at` for some spellings and in `$v0` for others, and the operand order of a compare
   picks which load gets the lower register. Found here: `r->price > money || r->price == 0`
   (not `money < price || ...`) for `sltu at` inside `||` (func_002F01B0); `if (k <= n)`
   (not `n >= k`) for `slt at` (func_002F1E40); `(e->price > money) ? 0x4A : 0x80` for the
   original's register order of the two loads (func_002EFE30). In func_002F0C10 /
   func_002F07D0 plain `money < price` was right. Try both spellings in one variants run.
3. **A load before an aggregate's clear loop**: `int v = e->price;` declared before
   `u8 z[4] = {0};` (an unused local the original has) puts the load in front of the loop
   (func_002F07D0).
4. **The "still moving" flag over a list** (26A0 / 28E0 / 32D0 / 3540, 1E40, 2240): the form of
   ScenePreBattle.c's func_002DA3F0 - `int b1 = i == s;` (and b0) declared in the loop body,
   `d = !func_001B4EF0(...); W.busy = d || W.busy;`, and the value for the last call (`m`)
   computed **before** the last func_001B4EF0 call. `W.busy = !f() || W.busy` in one
   expression is far off (55-60%).
5. **Index, not a moving pointer**: `&r[i]` / `&e[i]` in the call (MWCC makes the pointer
   IV) gives the original's registers; `for (...; e++)` swaps them (func_002F1E40,
   func_002F2240).
6. **One table under two labels**: the original reads D_00378680's records at +0x1890 and
   +0x1D06 sometimes through `D_00378680` (`lbu 0x1891(v0)`) and sometimes through the
   labels D_00379F10 / D_0037A386 (`lbu 0(v0)`); the asm shows which. Declared here as
   separate externs of the record type.
7. **A u8-parameter callee that masks itself** (func_003109D0 starts with `andi a0, 0xFF`):
   the original passes the caller's raw incoming register. Declare the callee with an int
   parameter and give the caller an int parameter (+ a u8 copy for the other uses); a u8
   prototype makes the caller mask.
8. **Two-word template copies**: `T2EDI2 t = *(T2EDI2 *)D_0039C210;` with
   `extern int D_0039C210[2];` (sized: gp-relative) gives the per-word `lwc1` / `swc1`; a
   `T2EDI2` extern copied by value gives `ld` / `sd`.

## Promotion list

- `config/units.csv` row, between `tu_002EC250` and `HorseModel`:
  `tu_002ED2E0,c,0x2ED2E0-0x2F3750,,,`
- Data ranges: none. `tools/rodata_range.py --staging` says "its C functions use no
  .rodata - leave the rodata column empty"; every string / table is an extern (D_0038F570,
  D_0038F578, D_00389134 .. D_0038920C, D_0037F7F0, D_0037FAE0, D_00381F40, D_00388EC0,
  D_00378680 and its two labels). .data 0x36D870-0x36D950 and the .sdata templates
  0x39C204-0x39C220 are read through their labels (the asm functions still use the ranges);
  .bss D_005D2E10 (T2EDWork, the whole row) extern.
- Linkage: every C function stays global (callers in StateShop.c and SceneMugenSel.c, and
  each other).
- Prototype conflicts to settle at promotion: StateShop.c declares the first parameter of
  its callees `void *buf` (here `CpBuf *`); func_00317C40 / func_00317F30 take `void *`
  first two parameters here and `int` in ScenePreBattle.c; func_0031B090's 6th parameter is
  `u8` here (the caller masks) and `int` in ScenePreBattle.c; func_002F1DF0 has a 10th
  parameter; func_002F0FC0's id is `int`; func_002F1470 is `(CpBuf *, u8 *, int)`;
  func_002F07D0 / func_002F01B0 take `(CpBuf *, CpBuf *, ...)`; `D_0047C0B8` is not in
  font.h yet (declared here); func_003109D0 is declared with an int id (idiom 7).
- Parked: `staging/nonmatching/tu_002ED2E0/func_002F0FC0.c` (its body stays asm).

## Unit boundary

- **Start 0x2ED2E0**: tu_002ECBE0 (0x2ECBE0-0x2ED2E0, six functions 0x60-0x200) is a
  different object: a pool of 0x110-byte records at D_005CFB10 with its own .sbss counters
  D_0039C754 / D_0039C758 and its own callers; nothing of it is used by this unit and it
  calls nothing here. It is neither this unit's front nor tu_002EC250's tail (batch 159
  came to the same for the tail). The start stays.
- **End 0x2F3750**: HorseModel (C, 0x2F3750-0x2F3C20) follows; this unit ends with the list
  pair func_002F32D0 / func_002F3540, no calls or data across. The end stays.
- Small file-map point: the .sdata template of func_002F01B0's colour bytes (`c[3]` =
  D_0039C207) starts at 0x39C204; the file map gives 0x39C204-0x39C206 to ScenePreBattle.
  It does not matter while the template is read through its label.
- So: **rows unchanged** (`NEEDS FABLE: yes - boundary` only because the queue item asks
  for the report).

## Loop-alignment question (0x2F1470)

Not needed. 0x2F1470 matches with plain code; its in-loop labels at addresses ending in 4 /
C carry no pads in the plain compile either. Before the switch fix (98.0%) the full pragma
sweep, `opt_returnloopdepthinstatementvalue` included, changed nothing.

## What remains

- asm: func_002ED2E0 (0xF70, a switch over jtbl_0038F510 - as C it would emit .rodata, then
  the row needs a range), func_002EE2A0 (0x790, the 9-part message box), func_002EF6A0
  (0x670), func_002F1920 (0x4D0, the item list of the a620 kind: func_002F2240's list loop
  with func_002EFE30 rows, func_002F1470's alpha loop, `i == s && mode >= 5` flags; it has a
  `b` / `nop` / `nop` pad before an in-loop label), func_002F2AC0 (0x520).
- parked: func_002F0FC0 (98.7%, one branch shape).
- `scratch_172/` holds the helper copies (asm dumps, variant files); they are not tools.

## For the next review

- Boundary: both rows stay; tu_002ECBE0 is its own file.
- Idiom 1 (switch for a mid-function return) and idiom 2 (compare spellings for `$at`) are
  new and worth a guide line; idiom 4 confirms ScenePreBattle.c's busy form for every list.
- Next for this unit: func_002F1920 and func_002F2AC0 (siblings of the matched lists), then
  func_002EF6A0 / func_002EE2A0; func_002ED2E0 last (jump table).
