# Batch 126 - tu_0020ABD0 group A in staging (harness only)

Queue item 126: write `staging/tu_0020ABD0.c` with the 44 untried functions under 0x260 of
tu_0020ABD0 (0x20ABD0-0x210220, 57 functions; func_0020D890 and func_0020D930 are C in src
since batch 10). Types are this file's own (read from a copy of `src/tu_0020ABD0.c`).

## Summary

- **40 of 44 MATCH** in `staging/tu_0020ABD0.c`, plus src's func_0020D890 / func_0020D930
  rewritten against this file's types (both MATCH): **42 / 42** checked against the live
  `include/` without `-I`, `--data` OK (3 jump tables); `tools/verify.sh
  staging/tu_0020ABD0.c` PASS.
- 25 matched at the first compile ("draft all, compile once"), 15 more with `--variants`
  runs (most of them declaration-order permutations made with `tools/gen_variants.py`).
- **4 parked** (variant files in `staging/nonmatching/tu_0020ABD0/`): func_0020B750 78.3%,
  func_0020D840 88.2%, func_0020F690 94.2%, func_00210120 85.9%.
- Group B (11 functions, 0x260 and up) stays `/* func_X: asm */` placeholders.
- No boundary change. No header was edited. loop_guards: 0 guards in the unit.

Check: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_0020ABD0.c --short --data`

## Functions

Runs count compiles of the whole file plus `--variants` runs for that function.

| address | size | runs | result / what made it |
|---|---|---|---|
| 0x20ABD0 | 0x80 | 1 | MATCH - switch on e->f68->f1C (jtbl_0037BC30) |
| 0x20B060 | 0x200 | 2 | MATCH - side compare `u8 s = t->f10->f79; if (e->f10->f79 == s)` |
| 0x20B260 | 0x1E0 | 2 | MATCH - pointer locals for vu0SubVector declared pb, pa, pd (see idioms) |
| 0x20B750 | 0x150 | 5 | PARKED 78.3% - rand block: D_004E18C5 load order |
| 0x20BB00 | 0x90 | 1 | MATCH |
| 0x20BB90 | 0x20 | 1 | MATCH |
| 0x20C1A0 | 0xC0 | 4 | MATCH - LCG written out, `u8 b = e->f7B;` before it (see idioms) |
| 0x20C260 | 0x60 | 1 | MATCH |
| 0x20C2C0 | 0x90 | 1 | MATCH - switch on f7D (compare chain) |
| 0x20C350 | 0xE0 | 2 | MATCH - `if (!((T20ABool)(p->fC > 0)))` for the three timer tests |
| 0x20C430 | 0x160 | 1 | MATCH - switch (jtbl_0037BC60) |
| 0x20C590 | 0xC0 | 1 | MATCH |
| 0x20C650 | 0x1B0 | 1 | MATCH |
| 0x20C800 | 0xD0 | 1 | MATCH |
| 0x20C8D0 | 0x1D0 | 2 | MATCH - if / else nesting: `if (u->f7A != 2) { ... if (func_0020EE40(e)) { ... } else state 0 } else func_0020C800(e);`, tail `if (!has \|\| func_00241C30(e)) func_00210220(e);` |
| 0x20CAA0 | 0x150 | 1 | MATCH |
| 0x20CBF0 | 0x100 | 1 | MATCH - switch (jtbl_0037BCB0) |
| 0x20CCF0 | 0xC0 | 1 | MATCH |
| 0x20CDB0 | 0x240 | 2 | MATCH - `if (!(d0 <= r \|\| ((D_004E2F70[0] & 2) && d1 <= r))) func_00181A00(e); else stop;` |
| 0x20D600 | 0x240 | 2 | MATCH - declaration order f, e, i, k, h (120-way permutation) |
| 0x20D840 | 0x50 | 4 | PARKED 88.2% - &d computed one instruction early |
| 0x20D8D0 | 0x60 | 1 | MATCH |
| 0x20D970 | 0x20 | 1 | MATCH |
| 0x20D990 | 0x20 | 1 | MATCH |
| 0x20D9B0 | 0x30 | 1 | MATCH |
| 0x20D9E0 | 0x20 | 1 | MATCH |
| 0x20DA00 | 0x90 | 1 | MATCH |
| 0x20DA90 | 0xF0 | 1 | MATCH |
| 0x20DB80 | 0xC0 | 1 | MATCH |
| 0x20DC40 | 0x220 | 2 | MATCH - `switch (u->f7B) { case 4: case 3: ... }` and declarations i, cnt, lim, chk, p |
| 0x20DE60 | 0x50 | 1 | MATCH |
| 0x20DEB0 | 0x120 | 2 | MATCH - `f32 cur, max` set inside `if (k == 0x10)`, tail `if (v > 0) return v; return 0;` |
| 0x20DFD0 | 0x130 | 5 | MATCH - `r = D + 4;` before `l = &d->f80;`, `!((T20ABool)(l->f2 < MIN(l->f0 / 4, 50)))`, `!((T20ABool)(n - 1 < v))` |
| 0x20E100 | 0x40 | 1 | MATCH |
| 0x20EC00 | 0x240 | 2 | MATCH - `u8 b = p[0xD]; t = b + t20a_rand() % 40;` |
| 0x20EE40 | 0x1F0 | 5 | MATCH - u64 locals for the x / z copies (see idioms), `T20AE *t = e->f08` kept, `(e->fB8 & 0x400) \|\| !(has = e->f0C != NULL)` |
| 0x20F030 | 0x110 | 2 | MATCH - side compare as in 0x20B060, inside `if (has)` |
| 0x20F140 | 0x1A0 | 3 | MATCH - `for (p = &D_004F5940[4], i = 4; i < 143; i++, p++)`, declarations side, i, p, best |
| 0x20F690 | 0x230 | 5 | PARKED 94.2% - f14 / pos order and the best pointer split |
| 0x20F8C0 | 0xF0 | 1 | MATCH |
| 0x20F9B0 | 0x180 | 3 | MATCH - squares at run time (`lim = 800.0f / 400.0f; lim *= lim;`), `QVec *b = &e->f20; QVec *a = &e->f14->f40;` in a block |
| 0x20FB30 | 0x40 | 1 | MATCH |
| 0x20FB70 | 0x40 | 1 | MATCH |
| 0x210120 | 0x100 | 5 | PARKED 85.9% - rot vs c kept across the call |
| 0x20D890 | (src) | 1 | MATCH - src's body on T20AE |
| 0x20D930 | (src) | 1 | MATCH - src's body on T20AE |

## Parked

All four are `--variants` files with the best version as `//== best` and a header comment
(score, diff class, what was tried, re-run command):

- `staging/nonmatching/tu_0020ABD0/func_0020B750.c` - 78.3%, 18 bad of 83. Scheduling of the
  LCG block only: the original loads D_004E18C5 first and computes (D + 1) * 20 before the
  mult; here the SPR seed load always comes first. A u8 local for the global (the trick that
  matched 0x20C1A0 for a struct member) does not move it.
- `staging/nonmatching/tu_0020ABD0/func_0020D840.c` - 88.2%, 4 bad of 17. One instruction:
  the destination address `addiu a1, sp, 0x10` is computed before &e->f20 / e->f14.
- `staging/nonmatching/tu_0020ABD0/func_0020F690.c` - 94.2%, 10 bad of 139. e->f14 / pos
  load order, and best = &D_004F5940[0] read through its register in the original (here the
  read is folded to its own lui).
- `staging/nonmatching/tu_0020ABD0/func_00210120.c` - 85.9%, 9 bad of 63. Which pointer
  survives the call to func_0020F9B0: the original keeps rot = c + 0x50, a Chara *c local
  makes MWCC keep c and fold rot->y.

## New idioms

- *A struct member loaded before an inline LCG* (0x20C1A0): `e->f78 = (rand % 20 * 5 + 80)
  / (e->f7B + 1)` loads f7B after the divu and divides unsigned; the original loads it first
  (t0) and divides signed. Fix: write the LCG out with the member in a u8 local declared
  first: `u8 b = e->f7B; u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039; SPR(u32, 0x15C) = x;
  e->f78 = (int)((x >> 16 & 0xFFFF) % 20 * 5 + 80) / (b + 1);`. The same for a global
  (0x20B750, D_004E18C5) does not work: the load is sunk to its use.
- *A struct copy into a stack local whose address is passed* (0x20EE40): with `T20AXZ p; p =
  *src; f(e, &p);` the `addiu a1, sp, k` is computed before the copy; the original computes it
  at the call. Copy through a u64 scalar instead: `u64 p; p = *(u64 *)src; f(e, (T20AXZ *)&p);`
  (and `u64 cur = *(u64 *)&e->f18; if (cur != *(u64 *)&old)`). The other local that must stay
  in memory (`old`, read back with ld) stays a T20AXZ.
- *Registers of vu0 inline operands* (0x20B260, 0x20F9B0): when the two source pointers come
  out in swapped registers, give them pointer locals in a block and permute the declarations:
  `{ QVec *pb = &c->f90; QVec *pa = &tc->f90; QVec *pd = &d; vu0SubVector(pd, pa, pb); }`
  (the second operand declared first); `{ QVec *b = &e->f20; QVec *a = &e->f14->f40; return
  vu0Distance2XZ(a, b) < lim; }`.
- *Squares computed at run time* (0x20F9B0): `lui; mtc1; mul.s f0, f0, f0` after a two-way
  choice is `if (c) lim = 800.0f; else lim = 400.0f; lim *= lim;` (the mul is tail-duplicated
  into the first arm's delay slot); an inline `x * x` folds to the constant.
- *beq 3 / beq 4 on the same byte* (0x20DC40): `switch (u->f7B) { case 4: case 3: ... }`; the
  `||` form gives the `addiu -3; sltiu 2` range check.
- *Materialised compares* (0x20C350, 0x20DFD0): `!((T20ABool)(a > b))` gives `slt v0; bnez`
  where the plain test gives `slt at`. In 0x20DFD0 the MIN operand of the compare is
  evaluated first with `!((T20ABool)(l->f2 < MIN(...)))` (lh duplicated in both MIN arms).
- *Float conversions in source order* (0x20DEB0): `cur = e->f80.f2; max = e->f80.f0;` as f32
  locals inside `if (k == 0x10)` gives the original's conversion order and reuses them for
  cur / max; the tail `if (v > 0) return v; return 0;` gives `blez; nop; b; nop; v = 0`.
- *One shared return 0* (0x210120): when every early exit branches to the one `return 0` at
  the end, write nested ifs (`if (!(a)) { if (!(b)) { if (c) { ...; return 1; } } } return 0;`).
- *Pointer before counter in a for init* (0x20F140): `for (p = &D[4], i = 4; ...; i++, p++)`
  puts the `lui; addiu` before the `li 4`.
- Declaration-order permutations (`//%%perm` in a gen_variants template) fixed five
  register-only misses in one run each (0x20D600, 0x20DC40, 0x20F140, 0x20B260, and 0x20F690
  from 75.5% to 94.2%). For a register-only diff this is the cheapest first run.

## Promotion list

**Merge.** `src/tu_0020ABD0.c` becomes `staging/tu_0020ABD0.c`. `tools/promote.py` refuses
the current src (`already has //@ tags (not a fresh skeleton)`: D890 / D930 are C there), so
either turn src back into the skeleton first (57 INCLUDE_ASM lines; the two bodies become
INCLUDE_ASM lines, the staging file has them) and run `tools/dk.sh python3 tools/promote.py
tu_0020ABD0`, or replace the 15 placeholders by hand: 11 group B `/* func_X: asm */` ->
`INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_X);` and 4 PARKED ones -> a NON-MATCHING
comment pointing at `nonmatching/tu_0020ABD0/func_X.c` + INCLUDE_ASM, then
`mv staging/nonmatching/tu_0020ABD0/*.c nonmatching/tu_0020ABD0/` (re-run lines in the
headers say `staging/...`; adjust them to `src/...`).

**Rows.** 40 functions become C (group A minus the 4 parked); with D890 / D930, 42 of 57.

**.rodata.** units.csv `tu_0020ABD0,c,0x20ABD0-0x210220,,,` ->
`tu_0020ABD0,c,0x20ABD0-0x210220,0x37BC30-0x37BCD0,,` (`tools/dk.sh python3
tools/rodata_range.py --staging staging/tu_0020ABD0.c`): jtbl_0037BC30 (0x20ABD0),
jtbl_0037BC60 (0x20C430), jtbl_0037BCB0 (0x20CBF0). jtbl_0037BCD0 (0x20CFF0, group B, asm)
stays outside; widen the range to 0x37BCF0 when 0x20CFF0 is C.
Externs outside the range: D_00377170 (types.h, used by other units), D_00397FE0
(`extern u8 D_00397FE0[][7];`, 0x20EC00).

**.data.** 0x369160-0x369190 belongs to group B's 0x20FBB0 only; not needed now.

**Linkage.** All global. Neighbours called as externs: func_0020AA80 (tu_0020A1F0, asm) and
func_00210220 (tu_00210220, asm).

**Headers.** Nothing moves. Includes: common.h, types.h, macros.h, sc_ubase.h, vu0.h. The
unit's own views stay in the file: T20AE (types.h Obj4F5940, 0xC0; `extern T20AE
D_004F5940[];` and `T20A_E(k)` over D_004E5BE0.e[k]), T20AU (Unit88), T20ARec (the 0x2C
sc_ubase record at e->f68), T20AXZ, T20ALife, T20A98, T20ABool.

**Type conflicts (other files, separate TUs, nothing breaks):**
- tu_001D5740.c declares `u32 func_0020DEB0(T57E *, int)`, `void func_0020D840(T57E *, int)`
  and `void func_002EB0E0(u8 side, int id)` (here `int`, `int`).
- SeManager.c declares `extern void func_0020DA00(void *)`.
- func_0018C890 takes `XY8 *` in tu_00236970.c (here `T20AXZ *`); func_00173DA0 takes
  `Vec *` in MotionManager.c (here `QVec *`).
- src/tu_001F6F20.c (batch 123) defines func_001F75A0 / 7D70 / 9410 / 9680 / 96F0 / 9CC0 on
  `T1F6E *` / `T1F6U *`; this file declares them on T20AE / T20AU.

## What remains

Group B, 11 functions, all asm placeholders. Sizes from the tags:
0x20B8A0 0x260, 0x20BF40 0x260, 0x20FE90 0x290, 0x20CFF0 0x2D0 (owns jtbl_0037BCD0),
0x20FBB0 0x2E0 (owns .data 0x369160-0x369190), 0x20B440 0x310, 0x20D2C0 0x340,
0x20BBB0 0x390, 0x20F2E0 0x3B0, 0x20AC50 0x410 (large), 0x20E140 0xAC0 (large).

Suggested next group: the nine under 0x400 in one item (two of them bring data: widen the
rodata row to 0x37BCF0 with 0x20CFF0, add the .data row with 0x20FBB0); 0x20AC50 and
0x20E140 as large functions afterwards. The four parked ones are not worth retrying without
a new idea (see their headers).

## For the next review

- The unit can be promoted now (42 of 57 C); the merge needs the skeleton step above since
  promote.py refuses a src with C bodies.
- The permutation run is the best first try for a register-only diff (5 of 15 fixes).
- The u64-copy idiom (0x20EE40) and the "member in a u8 local before the LCG" idiom
  (0x20C1A0) are new; worth a line in the guide.
- 0x20B750 is the open question: a global loaded before an inline LCG. If a later unit
  solves "global load first", retry it.

## Unit boundary

Checked both ends (file map confidence is low):
- tu_0020A1F0 before it: its 8 helpers are called only by its own 0x20AA80; 0x20AA80 is
  called by this unit's 0x20C650 and by 5 other units. No reference from those helpers into
  this unit.
- tu_00210220 after it: 0x210220 is called by 5 functions here and by other units.
- Neither neighbour has .data / .rodata of its own. The .data rows are tu_00208EC0
  0x369150-0x369160 and tu_0020ABD0 0x369160-0x369190 (used only by 0x20FBB0).
- No evidence that either neighbour is the same source file. The rows stay as they are.
