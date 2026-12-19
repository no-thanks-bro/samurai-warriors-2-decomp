# Batch 276 (harness lane): the rows tu_0017DAE0 and tu_0017B170_gs_dma

## Summary

Two staging files written from scratch, 16 of 18 functions MATCH (MWCC with the project flags,
`--data` clean, no LABELS line, checked against the live include/):

- `staging/tu_0017DAE0.c` - 11 of 12: all eleven below 0x800 including the two large ones
  (func_00180290 0x640 and func_001808D0 0x720, both from templates); the giant func_0017DAE0
  (0x1BE0) stays a placeholder (`/* func_0017DAE0: asm */`), not attempted, as the queue item said.
- `staging/tu_0017B170.c` - 5 of 6: func_0017BA50 / 0x17BB20 / 0x17BB80 / 0x17BC60 / 0x17BD10;
  func_0017B170 (0x8E0, the font glyph callback) parked at 74.4%
  (`staging/nonmatching/tu_0017B170/func_0017B170.c`).

tools/loop_guards.py --unit: 0 constant-init guards in both rows. tools/rodata_range.py
--staging: neither file's C functions use .rodata (rodata column empty).

## Per function

| address | size | runs | result / what made it match |
| --- | --- | --- | --- |
| 0x17F6C0 | 0x1D0 | ~4 | MATCH. TdaBool k by if / else (player 1 / 2); `TdaBool z = *t == 0; if (z && ...)` (xor; sltiu; beqz); the mask is `~0x101` |
| 0x17F890 | 0x140 | 1 | MATCH at the first compile |
| 0x17F9D0 | 0x330 | ~3 | MATCH. u64 copy `*(u64 *)&u->f28 = *(u64 *)&p` then the compare on `*(u64 *)&p` shares the ld; `(u32)(u->f7B - 3) < 2`; `TdaBool has = t != NULL; if (has && ...)` |
| 0x17FD00 | 0x110 | ~3 | MATCH. `for (u = TDA_UNIT, i = 0; ...)`; `int ok = (flags & 1) && !(flags & 0xC40002); if (ok)`; b by if / else |
| 0x17FE10 | 0x170 | 3 | MATCH. s16 min as an inline evaluated twice in MAX (44% -> 84.6%), then `s16 n; TdaE *e = ...` in that order |
| 0x17FF80 | 0x30 | 1 | MATCH |
| 0x17FFB0 | 0x40 | 1 | MATCH |
| 0x17FFF0 | 0x120 | ~2 | MATCH (static, f32 v in / out) |
| 0x180110 | 0x180 | ~3 | MATCH (variant: locals e, ok, d, c, p in that order; `else { return 0; } return 1;`) |
| 0x180290 | 0x640 | 4 | MATCH. Template: the gate test as a macro `lo <= c && c <= hi` (72.2% -> 94.0%), the tail `if (!(*d < SPR)) {and} else {or}` / `else if (!(*d < SPR)) return 0; return 1;` (97.8%), the cell bytes from repeated casts `(int)p.x / 5000` ... instead of int locals x / z (MATCH) |
| 0x1808D0 | 0x720 | 6 | MATCH. Template: the players' points by a source-first vu0CopyVector (tda_cpy), the insertion sort with `if (!(dist[k] < dist[k - 1])) break;`, the list pointers in the for initialiser `for (u = .., i = 4, pl = list, pd = dist; ...)` |
| 0x17DAE0 | 0x1BE0 | 0 | placeholder (the giant, not attempted) |
| 0x17BA50 | 0xD0 | 1 | MATCH: `q = (u64 *)(p + 4); q = t17b_ad(q, v, reg); ...` (tu_00100DE0.c's t100_ad) |
| 0x17BB20 | 0x60 | 1 | MATCH (same form) |
| 0x17BB80 | 0xE0 | 2 | MATCH: `n > 0x1E` (not `n >= 0x1F`: `sltiu v0` instead of `sltiu at`, 96.2%) |
| 0x17BC60 | 0xB0 | 1 | MATCH: `D_0039C4CC && (pad_trig() & 0x800)` (types.h pad inlines) |
| 0x17BD10 | 0x2D0 | 2 | MATCH (72 versions): the three ids as a switch with ascending cases (the `||` chain 97.2%, descending cases 98.9%), the locals declared frame, skip, k, save; `SPR(int, 0x150) = D_0039C4DC; SPR(u32 *, 0x158) = func_001014B0(SPR(int, 0x150));` |
| 0x17B170 | 0x8E0 | 5 + sweep | parked 74.4% |

(~ = counted from the batch's scratch files, not exact.)

## Parked

- **func_0017B170** (tu_0017B170) - best 74.4% (188 bad, 567 / 567 insns), diff class:
  scheduling / register allocation. Control flow, packet layout, the 128-bit spills of the loop
  constants and the DMA tags are the original's; the four RGBAQ byte loads interleave
  differently with the first XYZ and one register is shifted. The pragma sweep (57 pragmas)
  gave nothing better. Header of the parked file lists what was tried and a lead.

## New idioms

- *A range test `lo <= c && c <= hi` (the bound on the left in the low test)* gives
  `slt at, c, lo; bnez at` like the high test; `c >= lo` gives `slt v1` for the low test
  (func_00180290, 72.2% -> 94.0%).
- *Byte cells from repeated casts*: `c5[0] = (int)p.x / 5000; c5[1] = (int)p.z / 5000; c1[0] =
  (int)p.x / 1000; ...` - MWCC CSEs the two cvt.w.s and gets the original's registers; int locals
  x / z gave a rotation of the magic-number register (97.8%). In func_001808D0 the int locals are
  the original's form (the values are reused across a call) - try both.
- *vu0CopyVector with the source operand first* (`"lq $6, 0(%0)" "sq $6, 0(%1)" : : "r"(s),
  "r"(d)`) sets up the source address (`lui; addiu v1`) before the destination (`addiu v0, sp`);
  the vu0.h order is the other way round. A union `{ f32 a[4]; QVec q; }` cast copy gives the
  lq / sq but stores to an sp offset directly (no address register).
- *A float flag set by a compare whose true path is placed second*: `if (!(x < y)) { clear }
  else { set }` gives `c.lt.s; bc1t <set>`; a following `else if (!(x < y)) return 0; return 1;`
  shares the `return 1` label (func_00180290's tail).
- *Insertion sort*: `for (k = i; k != 0; k--) { if (!(a[k] < a[k - 1])) break; swap }` - the
  `&&` in the for condition gives a different loop shape.
- *Statement order inside the for initialiser moves set-up instructions past a div*: the list
  pointers set in `for (u = .., i = 4, pl = list, pd = dist; ...)` come after the `div` of the
  statement before; set before the loop they come first.
- *An unsigned compare against a constant*: `n > 0x1E` gives `sltiu at, a0, 0x1F; bnez at`,
  `n >= 0x1F` gives `sltiu v0` (func_0017BB80).
- *Three ids skipping a call*: a switch with the cases ascending (0x48, 0x4A, 0x4D) gives the
  original's beq chain; the `||` chain or descending cases do not (func_0017BD10).
- *A packet-alloc inline that reads the buffer index once for both paths*: initialise the index
  local at its declaration, before the used / end loads (`int h = D_0039C4DC;`); without it each
  path loads it (func_0017B170, 67.1% -> 74.4%).

## Promotion list: staging/tu_0017DAE0.c

- config/units.csv row `tu_0017DAE0,c,0x17DAE0-0x180FF0,,,` between `tu_0017D360` and
  `tu_00180FF0`. rodata column empty (the C functions use none).
- The giant: `INCLUDE_ASM("asm/nonmatchings/tu_0017DAE0", func_0017DAE0);` in place of the
  placeholder (keep the prototype `void func_0017DAE0(TdaU *u, int *n, int a, int b);` above
  it). The giant reads .rodata D_0037BD40 and D_0037BD70-0x37BD73, which the file map puts in
  the rows ev_config.c (0x37BD30-0x37BD6C) and MiniMap.c (0x37BD6C-0x37BD90) - low-confidence
  rows; they stay asm data.
- Data: none of its own (no .data / .sbss / .bss row of this unit); everything extern. New
  extern labels used: D_004E5C60 / D_004E5CE8 (= D_004E5BE0.unit[0 / 1].flags, the original
  addresses them through their own labels), D_004843E0 / D_00484A10 (QVec, the players' points,
  .bss, owner unknown), D_004FC4F0 (`int []`, as tu_001BF8E0.c).
- Linkage: static func_0017F6C0, 0x17F890, 0x17F9D0, 0x17FFF0, 0x180110, 0x180290 (no caller
  outside this file: src/, include/, asm/, staging/ searched); global func_0017FD00, 0x17FE10,
  0x17FF80, 0x17FFB0, 0x1808D0 (src/tu_001BF8E0.c; 0x17FE10 also src/tu_00180FF0.c).
- Header moves: none needed (the callers declare their own prototypes). If a header
  include/tu_0017DAE0.h is made, its prototypes need one unit view type.
- Type conflicts (callers disagree): func_0017FE10 - `T180U *` (tu_00180FF0.c), `T1BFU *`
  (tu_001BF8E0.c), `TdaU *` here (the same 0x88 layout); func_0017FD00 / 0x17FF80 / 0x17FFB0 /
  0x1808D0 - `T1BFU *` in tu_001BF8E0.c vs TdaU here; func_001C02B0 - `T1BFU *` / `T1F2U *` /
  TdaU; func_001F8220 - `T1F6C2 *` (tu_001F6F20.c) vs TdaC2 here (same 2-byte cell).

## Unit boundary: tu_0017DAE0

- tu_0017D360 (before): no call either way (batch 260 already says so); different subject
  (kill counting). Kept apart.
- tu_00180FF0 (after, promoted by batch 253): its func_001811C0 calls func_0017FE10, which is
  global anyway (tu_001BF8E0.c calls it too), and its route clear (`f14 = 0x8F; flags &=
  ~0x20000`) mirrors func_0017FF80. No shared static, no shared data, no .rodata. No evidence
  to join the rows; kept as two files (joining would be a file-map decision).
- Inside the row: one source file - func_0017FD00 calls the static 0x17F9D0 / 0x17F6C0 and the
  giant; func_001808D0 calls the static 0x180290 / 0x180110 / 0x17FFF0.

## Promotion list: staging/tu_0017B170.c

- config/units.csv row `tu_0017B170,c,0x17B170-0x17BFE0,,,` between `MotionManager` and
  `tu_0017BFE0` (the file map's row name is tu_0017B170_gs_dma; the C file is tu_0017B170.c).
  rodata column empty.
- The parked function: `INCLUDE_ASM("asm/nonmatchings/tu_0017B170", func_0017B170);` in place of
  the placeholder (the prototype `void func_0017B170(T17BFCtx *c, void *s);` stays above).
- Data: .sbss 0x39C4CC-0x39C4E0 (D_0039C4CC, D_0039C4D8, D_0039C4DC) is this unit's (file map,
  medium) but stays extern (.sbss from C is not solved). Everything else extern.
- Linkage: func_0017BD10 global (types.h `int func_0017BD10(int)`; StateInitialize.c,
  tu_0017C2F0, StateDemo.c, StatePostBattle.c, StateTreasures.c). func_0017B170 / 0x17BB80 /
  0x17BC60 are address-taken (the font callback, the stream's frame / skip callbacks), no
  caller outside; func_0017BA50 / 0x17BB20 have no caller outside either - all kept global
  (static would change nothing in the code).
- Type conflicts: `func_00115160` is defined `u8` in staging/tu_00114ED0.c; this caller needs
  `int` (`func_00115160() == 3` without `andi 0xFF`). Checked: `int func_00115160(void) {
  return D_0039C418; }` also MATCHES in tu_00114ED0, so make it int there. D_0047C0A0 is
  `extern FontState D_0047C0A0` in font.c, `extern void *D_0047C0A0[]` here (as
  tu_001B5390.c). sceDmaSend (func_0011B6F0) takes this unit's T17BDmaChan view.

## Unit boundary: tu_0017B170

- MotionManager.c (before) and tu_0017BFE0.c (after) are C units; no function of this row is
  called from them, and this row calls tu_0017BFE0 only through its header's public functions
  (func_0017C020, func_0017C150). Its .sbss lies between MotionManager.c's (0x39C4A0-0x39C4CC)
  and tu_00181470's (0x39C4E0), the link order of the .text rows. One file of its own.
- Inside the row: one source file - func_0017BD10 stores func_0017B170 / 0x17BB80 / 0x17BC60 and
  calls 0x17BA50; 0x17BB80 calls 0x17BB20 / 0x17BA50; all share the .sbss packet pointer.

## What remains / next group

- func_0017DAE0 (0x1BE0), the giant: not attempted. Its .rodata (above) and the 0xFFFB /
  1.1666666f marker pattern noted in batch 260 for func_00181470 are leads.
- func_0017B170: parked 74.4% (scheduling).
- Both files are ready for the real-build lane (INCLUDE_ASM for the giant and the parked one).

## For the next review

- `func_00115160` should be `int` in staging/tu_00114ED0.c (checked to match).
- The joined-row question tu_0017DAE0 / tu_00180FF0 stays open (no evidence either way).
- New labels D_004843E0 / D_00484A10 (players' points, .bss) and the unit-slot labels
  D_004E5C60 / D_004E5CE8 must exist as symbols at promotion.
