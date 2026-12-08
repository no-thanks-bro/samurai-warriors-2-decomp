# Batch 132 (harness only): tu_00258A10 group 2, 0x25ADF0-0x25CDA0

Queue item 132. Staging file `staging/tu_00258A10.c`. Nothing parked.

## Summary

- **Group 2: 43 / 43 functions MATCH** in the harness (0x25ADF0-0x25CDA0, 0x1FB0 bytes).
  With group 1 (45 functions, in the build since batch 127) the staging file is the **whole
  unit: 88 / 88 MATCH**, `--data` OK (5 jump tables), checked against a copy of `include/`
  (`-I scratch_b132/inc`) and against the live `include/`. `tools/verify.sh
  staging/tu_00258A10.c`: VERIFY PASS.
- The staging file = `src/tu_00258A10.c` as of batch 127 (group 1 unchanged) plus group 2 in
  place of its 43 `INCLUDE_ASM` lines. It has no `INCLUDE_ASM` line and no placeholder left.
- 34 of 43 matched at the first compile ("draft all, compile once"); the other 9 took 2-7 runs.
- **0 parked.** Group 1 left nothing untried (batch 128: 45 / 45), so the item's "as budget
  allows" list was empty after group 2.
- No boundary change, no header edited.
- What group 2 is (see the header comment of the file): the per-type families 17 / 18 / 19 /
  20-22 / 23 (start, step, end test), the four dispatchers (switch on the record type:
  0x25B760 start, 0x25BA30 restart, 0x25BC30 step, 0x25BDC0 end test), and the entry points
  other units call: 0x25BF70 init, 0x25C020 start type k, 0x25C1A0 the per-frame loop,
  0x25C3B0 stop type k, 0x25C4B0 / 0x25C520 stop all, 0x25C5E0 set strength, and the small
  game hooks 0x25C710 ... 0x25CD50.

## Per-function table

"Runs" = mwcc_try compiles that included the function (the first full-file compile counts 1).

| address | size | runs | what made it match |
|---|---|---|---|
| 25ADF0, 25AE10 | 0x20 each | 1 | draft (wrappers) |
| 25AE30 | 0xB0 | 1 | draft, stamped from 0x259960 (ids 0x43 / 0x44, no `fl`) |
| 25AEE0 | 0xC0 | 1 | draft, stamped from 0x259A50 |
| 25AFA0, 25AFC0 | 0x20 each | 1 | draft |
| 25AFE0 | 0xB0 | 1 | draft (0x25AE30 with 0x39 / 0x3A) |
| 25B090 | 0xC0 | 1 | draft (= 0x25AEE0) |
| 25B150 | 0xB0 | 1 | draft; one parameter (the dispatcher passes only `c`), returns 1 |
| 25B200 | 0xF0 | 1 | draft: `if (fAC) { if (!func_0024A690(c)) END } else END` (two END copies) |
| 25B2F0, 25B310 | 0x20 / 0x40 | 1 | draft |
| 25B350 | 0xC0 | 1 | draft (`vu0CopyVector` = the `lq / sq $a2` copy) |
| 25B410 | 0x80 | 2 | inline `t258_busy(c)` returning `c->f157 \|\| T258_F194(c)` (idiom 6) |
| 25B490 | 0x70 | 1 | draft |
| 25B500, 25B520 | 0x20 / 0x40 | 1 | draft |
| 25B560 | 0xC0 | 3 | `QVec *p = &st->f70;` assigned before `SPR(0xD60) = 0` (idiom 11) |
| 25B620 | 0x70 | 1 | draft (`b19D_3`) |
| 25B690 | 0xD0 | 2 | `QVec *p` as in 0x25B560; `a->f00 == 0xA5 \|\| a->f00 == 0xA6` gives the range test |
| 25B760 | 0x2D0 | 2 | case order from the asm layout; inner `switch (c->f182)` with `case 2` before `case 1` (idioms 1, 3) |
| 25BA30 | 0x200 | 1 | draft (case order from the layout, `default: r = 0`) |
| 25BC30 | 0x190 | 1 | draft |
| 25BDC0 | 0xD0 | 2 | the types without an end test listed as empty cases (idiom 2) |
| 25BE90 | 0xE0 | 1 | draft: `t258_clr(c, st->type); T258_END(c, st);` (the double clear, idiom 12) |
| 25BF70 | 0xB0 | 1 | draft (MWCC unrolls the 16 NULL stores by 8 itself) |
| 25C020 | 0x180 | 7 | the bit set through a volatile index read and a pointer local (idiom 8) |
| 25C1A0 | 0x210 | 4 | declaration order (idiom 9) + volatile read of the type in the test (idiom 7) |
| 25C3B0 | 0x100 | 1 | draft (double clear) |
| 25C4B0 | 0x70 | 1 | draft: keeps t4 / t5 across the static 0x25BE90 defined above it (batch 80 rule) |
| 25C520 | 0xC0 | 1 | draft (double clear) |
| 25C5E0 | 0x130 | 1 | draft: `(f32)(int)v / 128.0f` with `u8 ch, u8 v`; switch cases 6, 17, 9/10, 13/14, 15/16 |
| 25C710 | 0x70 | 1 | draft |
| 25C780 | 0xF0 | 3 | `u8 side = c->f14E;` assigned before `a` (idiom 10) |
| 25C870 | 0x120 | 1 | draft (`k == 1 \|\| k == 2` gives `addiu -1; sltiu 2`) |
| 25C990 | 0x40 | 1 | draft |
| 25C9D0 | 0x70 | 2 | `k == 0 \|\| k == 1` (idiom 5) |
| 25CA40 | 0x120 | 1 | draft: `u8 i`, `int m = 1 << i`, `*p \|= (u8)m`, `t258_rand() % 100 == 0` |
| 25CB60 | 0x60 | 1 | draft: `(int x, u8 v, u8 k)`, T258Fx got `u8 f105` |
| 25CBC0 | 0x90 | 1 | draft (`u8 ch, u8 k`, if-chain 0xB / 0xD / 0xC) |
| 25CC50 | 0x90 | 1 | draft |
| 25CCE0, 25CD50 | 0x70 / 0x50 | 1 | draft (`D_00484350[1].b198_1` = D_00484B18 bit 1) |

The variant files and templates are in the git-ignored `scratch_b132/` (`t_c020.c`,
`t_c1a0.c`, `t_c780.c`, `v_*.c`).

## Parked

None.

## New idioms (for the guide)

1. **A small nested switch (compare chain): tests in reverse source order, bodies in source
   order, the default in the fall-through.** 0x25B760's `switch (c->f182)` tests 1 then 2 and
   lays out default, body of 2, body of 1. Source: `case 2: ...; case 1: ...; default: ...`.
   The natural `case 1, case 2` order swapped both the tests and the bodies.
2. **A sparse switch that the original compiles as a table from 0: list the empty cases.**
   0x25BDC0 (6 bodies over 12 values of 0..23) came out as a 26-instruction compare chain.
   With `case 0: case 2: ... case 19: break;` added (anywhere in the switch) MWCC built the
   original's 24-entry table with no `addiu -min` (MATCH, `data OK`). A lone `case 0: break;`
   was not enough. 0x25BA30 / 0x25BC30 / 0x25B760 have enough cases on their own.
3. **The case bodies of a jump-table switch are laid out in source order.** Read the source
   order off the asm addresses of the case labels (the table itself is in value order). All
   four dispatchers matched at the first compile this way (orders such as 2, 1, 7, 0, 3, ...).
4. **`(f32)(int)v` for a u8 parameter** too (0x25C5E0: `andi; mtc1; cvt.s.w`), like batch 128
   idiom 2 for u8 members.
5. **`k == 0 || k == 1` on a u8 gives `sltiu 2`; `k < 2` gives `slti 2`** (0x25C9D0). `(u32)k < 2`
   and `k < 2U` match too; a `switch` did not (54.8%).
6. **A materialised `||` (`sltu; bnez; ...; sltu` then one test) = an inline returning `a || b`**
   (0x25B410: `static inline int t258_busy(Chara *c) { return c->f157 || T258_F194(c); }`).
   A local `int b = a || b;` matches too. The `lhu` of the s16 member 0x194 needs a u16 view
   (`T258_F194`, or `(u16)c->f194 != 0`); `c->f194 != 0` gives `lh`.
7. **A field reloaded in every arm with nothing stored in between: read it through `volatile`
   in the test** (0x25C1A0: `if (*(volatile int *)&st->type != 0x18) { ... }`; the arms read
   `st->type` plainly and reload it, as the original does). Guide §6 "Re-reads": with nothing
   between two reads only `volatile` gives the second load. 56.6% -> MATCH.
8. **`D[c->f14E] |= 1 << k` with the original's index in a2, base in a1, mask in a0**
   (0x25C020). About 30 spellings in 6 variant runs stayed at mask a1 / index a0 / base v1
   (90.6%), among them inlines
   with u32 / int / u8 parameters in every order, a mask local, `&D[i]` pointers and a
   two-definition index. `u32 *p = D; p += c->f14E;` got the mask right (94.8%) but swapped
   index and base. The match pins the index first with a volatile read:
   `u8 j = *(volatile u8 *)&c->f14E; u32 *p = D_005BD9C0; p += j; *p |= 1 << k;`
   (agent brief §5, volatile head read).
9. **Declaration order sets the s registers of loop pointers** (0x25C1A0, the batch 96 rule):
   `T258Rec *st; u32 j; u32 i; u32 k; u32 *bits; Chara *c;` gives st s4, j s3, i s2, bits s1,
   c s0 as in the original (the draft's order st, bits, c, i, j gave bits s3, c s2, i s1,
   j s0; with the reload of idiom 7 still missing it scored 56.6%, with this order 78.3%). The
   strength-reduced form (`D_005BD9C0[i]`, `&D_00484350[i]`) was worse (65.9%).
10. **Two values read before a call, kept in s registers: their assignment order decides the
    registers** (0x25C780: `side = c->f14E;` before `a = T258_E88(c->f178);` gives side s1 /
    c s2; the other order swaps them). `side` must be `u8` (an `int` side loses the `andi` the
    original has at the index: 89.7%). The declaration order did not matter (6 perms the same).
11. **A pointer local to a record member, assigned before an SPR store, keeps the member
    address in its own s register** (0x25B560 / 0x25B690: `p = &st->f70; SPR(0xD60) = 0;
    vu0CopyVector(p, ...); p->y = func_001FA700(p);` gives `addiu s2, s0, 0x70`; `&st->f70`
    written out folds to `0x74(s0)`; `p` initialised at its declaration: 53.2%).
12. **The double clear**: 0x25BE90, 0x25C3B0 and 0x25C520 clear the type bit twice:
    `t258_clr(c, st->type); T258_END(c, st);`. Where `st` points into the global record array
    (0x25C3B0 / 0x25C520) MWCC keeps the mask; where `st` is a parameter (0x25BE90) it reloads
    the type after the first store. Same source, both match.

## Promotion list (for batch 131)

1. **Merge.** `src/tu_00258A10.c` becomes `staging/tu_00258A10.c` as it is (88 C functions,
   no `INCLUDE_ASM` line, no placeholder, no parked file). `tools/promote.py` is not needed
   (it refuses a src with `//@` tags anyway): copy the file over src. Adjust the first lines of
   the header comment ("Staging file (batch 132)") if wanted. Then delete
   `staging/tu_00258A10.c`.
2. **`config/units.csv`**: `tu_00258A10,c,0x258A10-0x25CDA0,,,` ->
   `tu_00258A10,c,0x258A10-0x25CDA0,0x38AD40-0x38AEF0,,` (between tu_00257480 and
   tu_0027C110, as now). `tools/dk.sh python3 tools/rodata_range.py --staging
   staging/tu_00258A10.c`: the five jump tables jtbl_0038AD40 (0x25B760), jtbl_0038ADA0
   (0x25BA30), jtbl_0038AE00 (0x25BC30), jtbl_0038AE60 (0x25BDC0), jtbl_0038AEC0 (0x25C5E0),
   each "ok". The range ends at 0x38AEF0 = D_0038AEF0, which stays asm (tu_001F6F20 uses a
   folded label into it, batch 128).
3. **Data**: all of it stays extern; nothing else moves.
   - .data `D_0036C6D0[24]` / `D_0036C6F0[24]` (per-type tables, new) and the four group-1 tables
     `D_0036C708` ... `D_0036C738`; .sdata `D_0039C128[8]` / `D_0039C130[8]` (new). `tools/users.py`:
     every item of .data 0x36C6D0-0x36C750 and of .sdata 0x39C128-0x39C138 is used only by
     this unit, so both ranges could be defined from C later (not done; not needed).
   - .bss `D_005A5080[143][4]` (T258Rec, new), `D_005A4F60[]` (new), `D_005A4FF0[]`,
     `D_005BD9C0[]`; .sbss `D_0039C6F0` (T258Fx *, new), `D_0039C534`.
   - Read through types.h objects (same code as the original's labels): `D_00484350[1].b198_1`
     for D_00484B18 bit 1, `&D_004C4130[k] + 0x1C0` (`T258_CAM`) for D_004C42F0 / D_004C4530,
     `D_004E5BE0.e[k].data[0x88]` (`T258_E88`, s16).
4. **Linkage.** Static: every function of group 1 and 0x25ADF0-0x25BE90 of group 2 (only
   callers in this file). Global (callers in other units, `tools/users.py --unit-funcs`):
   0x25BF70, 0x25C020, 0x25C1A0, 0x25C3B0, 0x25C4B0, 0x25C520, 0x25C5E0, 0x25C710, 0x25C780,
   0x25C870, 0x25C990, 0x25C9D0, 0x25CA40, 0x25CB60, 0x25CBC0, 0x25CC50, 0x25CCE0, 0x25CD50.
   0x25C4B0 needs the static 0x25BE90 above it (it keeps t4 / t5 across the call).
5. **Headers** (nothing was moved; candidates for the promotion):
   - A new `include/tu_00258A10.h` for the globals that C units declare locally:
     `void func_0025C020(int k, Chara *c)` / `void func_0025C3B0(int k, Chara *c)`
     (tu_00151020.c, tu_001D5740.c: same types), `void func_0025C1A0(void)` (effect.c),
     `void func_0025C710(Chara *c)` / `void func_0025C780(Chara *c)` (ItemModel.c),
     `void func_0025CD50(void)` (SecretsScene.c `extern void`, tu_00161620.c), and
     **`void func_0025C9D0(Chara *c, u8 k)`**: tu_00151020.c declares `int k`, but the
     definition masks a1 (`andi 0xFF` at entry), so it needs `u8`. tu_00151020.c's one call
     passes `c->f15A` (u8, `lbu`), probably the same code; check it at the move.
     The other globals (0x25BF70, 0x25C4B0, 0x25C520, 0x25C5E0 `(u8 ch, u8 v)`, 0x25C870
     `(Chara *, u8 k)`, 0x25C990, 0x25CA40, 0x25CB60 `(int x, u8 v, u8 k)`, 0x25CBC0
     `(u8 ch, u8 k)`, 0x25CC50, 0x25CCE0) have only asm callers.
   - effect.h candidates, declared locally here: `int func_001CF000(int id, int x, int b, int c)`
     (C in effect.c, as defined there; 0x25CB60 casts its result to `T258Fx *`) and
     `int func_001CF3D0(int k, QVec *x)` (asm in effect.c, whose local prototype says `Vec *`
     = QVec).
   - Other new local prototypes: `int func_00277F70(Chara *c)` (tu_00277F50, asm; ItemModel.c
     and tu_00151020.c have the same local prototype: a types.h candidate),
     `int func_0024A690(Chara *c)` (tu_0024A2C0, asm).
   - New includes: `SecretsScene.h` (func_001FA700); `tu_00234E40.h` also gives
     func_00236940 / func_00236950.
   - types.h Chara: 0x194 is read as a u16 here (`T258_F194`; types.h says `s16 f194`), 0x176 as
     u16 (`T258_F176`, types.h `pad176`). Not changed.
   - Unit-private: `T258Fx` got `u8 padF4[0x105 - 0xF4]; u8 f105;` (0x25CB60); the inline
     `t258_busy`; the macros `T258_F194`, `T258_CAM`, `T258_E88`.

## What remains

- Nothing in tu_00258A10: after the merge all 88 functions are C.

## For the next review

- The unit is complete in staging. Batch 131 item 1 is then a plain copy plus the rodata
  column (above). The first real build will show whether the jump tables land as `--data`
  says. They are the unit's only .rodata, and the range is exact.
- Two matches rest on `volatile` reads (0x25C020's index, 0x25C1A0's type test), both forms the
  guide already uses (agent brief §5 / guide §6 "Re-reads"). 0x25C020 is the open case: about
  30 plain spellings of `D[c->f14E] |= 1 << k` did not give the original's register order. A
  miniature study could find the plain form, but it is not needed for the match.
- `func_0025C9D0`'s parameter conflict with tu_00151020.c (`int k` there, `u8 k` in the
  definition) is the only type conflict found.
