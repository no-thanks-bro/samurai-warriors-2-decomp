# Batch 174 - tu_00343F40 and tu_00342260 from scratch (staging, harness only)

## Summary

- **tu_00343F40** (0x343F40-0x346AD0, 24 functions): `staging/tu_00343F40.c`, **23 of 24
  match** (0x2640 bytes), func_00344C00 (0x550) parked at 85.0%. The C object also emits
  the unit's whole .data row (24 position-table templates, 0x36F610-0x36FA90) and its three
  jump tables (0x399650-0x3996B0), all `data OK`. The battle mission rules of the special
  game modes (D_004E2DC8[0] = mode 0..7): the driver func_00346750 (sc_ctrl.c), the mode
  starts, the unit placements on random cells, the kill counter func_00346390 (ItemModel.c).
- **tu_00342260** (0x342260-0x343710, 15 functions): `staging/tu_00342260.c`, **11 of 13
  small functions match** (0x630 bytes) plus both .sdata words (0x39C2F0-0x39C2F8, defined
  in C, `data OK`); func_00342260 parked at 91.2%, func_00343290 parked at 65.1%; the two
  large VU0 drawers func_003423D0 (0x6A0) / func_00342A90 (0x510) left as asm (budget). The
  stage's weather / sky layer: a per-stage switch table picks which of three effect systems
  run (tu_00348540, tu_00346AD0, this unit's own screen layer).
- Total: 34 functions, 0x2C70 bytes; 3 parked; 2 left as asm.
- Boundary: **rows unchanged** for both units; neither is one source file with
  RelayCamera.c (see the two "Unit boundary" sections). `NEEDS FABLE: yes - boundary` as
  the queue item asks.

## Per-function table - tu_00343F40

Run counts before the context summary of this session are approximate (marked ~).

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_00343F40 | 0x2C0 | MATCH | 4 | cast view `(Sc4C794C *)(u8 *)&D_004C794C` (base in a register), a u8 inline bool `t343_used(r)` (`xori; sltu; beqz`) |
| func_00344200 | 0x50 | MATCH | ~1 | |
| func_00344250 | 0x80 | MATCH | ~1 | |
| func_003442D0 | 0xA0 | MATCH | ~1 | |
| func_00344370 | 0x1C0 | MATCH | ~3 | range tests `lo1 <= k && k <= hi1`; `r = 0;` after `k = T343_RAND() % 9;` |
| func_00344530 | 0x280 | MATCH | 2 | `Sc4C794C *s = &D_004C794C;` (spilled with sq), locals `int k; UnitCell h; UnitCell g;` in that order, `u->f46.w = g.w` word copies |
| func_003447B0 | 0xA0 | MATCH | ~1 | |
| func_00344850 | 0x160 | MATCH | ~2 | initialised local arrays (idiom 1) |
| func_003449B0 | 0x250 | MATCH | ~2 | same |
| func_00344C00 | 0x550 | PARKED 85.0% | 5 + sweep | see "Parked" |
| func_00345150 | 0x2E0 | MATCH | ~3 | `for (j = 0; j < 18; j += 6) for (k = 0; k < 6; k++)` with u32 p / j, int k |
| func_00345430 | 0x160 | MATCH | ~1 | idiom 1 |
| func_00345590 | 0x250 | MATCH | ~1 | idiom 1 |
| func_003457E0 | 0x70 | MATCH | ~1 | |
| func_00345850 | 0x2F0 | MATCH | ~4 | `T343Mode *m` declared last, set after the switch; the volatile reread (idiom 2) |
| func_00345B40 | 0x150 | MATCH | 7 | the accessor inline `t343_pt(t, j)->x` (idiom 3), both rolls before the table pointer |
| func_00345C90 | 0xC0 | MATCH | ~1 | |
| func_00345D50 | 0x2D0 | MATCH | ~1 | idiom 1 |
| func_00346020 | 0x120 | MATCH | ~1 | idiom 1 |
| func_00346140 | 0x250 | MATCH | ~1 | idiom 1 |
| func_00346390 | 0x150 | MATCH | 2 | the clamp inside the call (idiom 4) |
| func_003464E0 | 0x20 | MATCH | 1 | |
| func_00346500 | 0x250 | MATCH | 4 | `T343Mode *m` pointer local; the cell index in two steps (idiom 5) |
| func_00346750 | 0x380 | MATCH | 2 | `m = &D_004CA840;` after `mode = ...`; `lim = -1;` before the call in cases 6 / 7; the last two stores written in reverse (idiom 6) |

## Per-function table - tu_00342260

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_00342260 | 0x170 | PARKED 91.2% | 7 + sweep | see "Parked" |
| func_003423D0 | 0x6A0 | asm | - | not tried (VU0, budget) |
| func_00342A70 | 0x10 | MATCH | 1 | |
| func_00342A80 | 0x10 | MATCH | 1 | |
| func_00342A90 | 0x510 | asm | - | not tried (VU0, budget) |
| func_00342FA0 | 0x1B0 | MATCH | 1 | MotionManager.c's PKTDMA / PKT32 + `q[]` form (func_00178AA0) |
| func_00343150 | 0x80 | MATCH | 1 | tu_00234E40.c's `sf_ad` steps (func_00234E40 with 0x13000000) |
| func_003431D0 | 0xC0 | MATCH | 1 | same (func_00234EC0) |
| func_00343290 | 0x160 | PARKED 65.1% | 7 + sweep | see "Parked" |
| func_003433F0 | 0x20 | MATCH | 1 | |
| func_00343410 | 0xA0 | MATCH | 3 | `if (k >= 0xA7 \|\| k < 0) return;`; the kind bytes passed to func_003488E0 / func_00346ED0 (idiom 7) |
| func_003434B0 | 0x80 | MATCH | 1 | |
| func_00343530 | 0x70 | MATCH | 1 | |
| func_003435A0 | 0xC0 | MATCH | 3 | func_00349590 gets the first parameter (idiom 7) |
| func_00343660 | 0xB0 | MATCH | 1 | |

## Parked

- **func_00344C00** (tu_00343F40, 85.0%, `staging/nonmatching/tu_00343F40/func_00344C00.c`):
  register allocation. Mode 3 / 4's timer rule: at t == 0 the message 0x28 / 0x29 and two
  mini-map markers per player (`t343_mark`, four inlined searches over 12 marker records
  of D_0058DBA0 + k * 0x290), then each player's count raised by a unit's height. The
  structure and the instruction count are right; left: the parameters land in s3 / s2
  (original s4 / s3), and D_004DEAB0.pl[i] becomes a second induction variable (the
  original recomputes i * 0x48). The pragma sweep: `strength_reduction` off gives 86.7%
  with 346 words and another relocation form.
- **func_00342260** (tu_00342260, 91.2%, `staging/nonmatching/tu_00342260/func_00342260.c`):
  one address in another register. The eye vector copy is `vu0CopyVector` (the original's
  `lq a2 / sq a2` pair); the original forms &e once in $a0 for the copy and the
  func_001FA700 call, here in $a1 then moved. The rest is exact.
- **func_00343290** (tu_00342260, 65.1%, `staging/nonmatching/tu_00342260/func_00343290.c`):
  prologue scheduling. The loop body (eight sprites, running coordinates already shifted
  by 4) is exact; the setup before the loop comes in another order. `prim` is a u64
  parameter (dsll32 15 without sign extension).

## New idioms

1. **Initialised local arrays are the original's form for per-function position tables**:
   `f32 tx[9] = {...}; int tk[9] = {...};` give the per-element `lwc1 / swc1` copies from a
   .data template (int arrays too); an extern struct copy gives `lq / sq`, explicit element
   copies schedule differently (79.5%). The C object then emits the templates - here the
   unit's whole .data row - so the promotion needs the .data column (and every template
   user in C).
2. **A reload after pointer stores**: `*(volatile u32 *)D_004E2F70 & 2` (D_004E2F70 is an
   incomplete array in types.h; the plain read is CSE'd; ScenePreBattle.c uses the same).
3. **addu operand order of a table entry**: `t[i].x` gives `addu v0, v0(index), a2(base)`;
   the original's `addu v0, a2, v0` came from a pointer-returning accessor inline
   `static inline T343XZ *t343_pt(T343XZ *t, u32 j) { return &t[j]; }` (also `(t + i)->x`
   and `i[t]` stay index-first).
4. **A clamp in the call argument**: `func_001A36D0(i, (u32)n < lim - v ? n : lim - v);`
   gives `subu; sltu at; beqz` + `b` (the if-form clamp before the call gives `sltu v0;
   bnez`).
5. **A two-step array index**: `row = (cz - 0x1F) * 3; if (p == 0) col = cx - 0x33; else
   col = cx - 0x47; row += col; m->g[p].a[row] = 1;` (one expression or `a[row + col]`
   schedules the add and the 1 differently, 87.7%).
6. **Two global stores at a function's end come out in reverse**: the original stores
   D_004E2F80 = 4 before D_004E2F70 |= ...; the source writes the `|=` first.
7. **Callee arguments read from the caller's registers**: a byte loaded into $a0 right
   before a call to an asm function (343410: `lbu a0, 2(s0); beq a0, 1; jal`) is that
   function's argument; a parameter left in $a0 across a test (3435A0: `daddu s2, a0` in a
   delay slot, then `jal func_00349590` with $a0 untouched) is passed on too. Check the
   callee's entry (`daddu s2, a0`) to confirm.
8. **Early-return guard**: `if (k >= 0xA7 || k < 0) return;` gives `slti; beqz exit; bgez
   body; b exit-with-ld-ra` (the `&&` body form gives `bltz`).
9. **A struct global's address in a register**: the cast view `(Sc4C794C *)(u8 *)&G` keeps
   `lui; addiu a0; lw 0(a0); lw 4(a0)` (a plain `&G` pointer local folds both into `%lo`),
   as the guide's cast-view rule for arrays.

## Promotion list - tu_00343F40

- `config/units.csv` row, between `RelayCamera` and `SceneLoading`:
  `tu_00343F40,c,0x343F40-0x346AD0,0x399650-0x3996B0,0x36F610-0x36FA90,`
- .rodata: the three jump tables jtbl_00399650 (func_00346390), jtbl_00399670 /
  jtbl_00399690 (func_00346750) come from C (`--data` OK at 0x399650 / 0x399670 /
  0x399690). The drop table D_00399600 (0x399600-0x399650, 10 x/z pairs, only
  func_00345B40) stays an extern in the shared asm data. Note: `tools/rodata_range.py
  --staging` says "its C functions use no .rodata - leave the rodata column empty" - it
  does not see the jump tables here; the `--data` check shows the C object emits them, so
  the column above is from that check (the review should confirm before the build).
- .data: the whole row 0x36F610-0x36FA90 (24 templates of 0x24 bytes, 0x30 apart) comes
  from C; its users func_00344850 / 3449B0 / 345150 / 345430 / 345590 / 345850 / 345D50 /
  346020 / 346140 are all C. The parked func_00344C00 uses no .data / .rodata.
- .bss: none of its own; D_004CA840 (T343Mode, also read by tu_00339C10 / tu_0033A640),
  D_004C90A0, D_004C91B0 stay extern.
- Linkage: every C function global (callers in ItemModel.c, sc_ctrl.c and asm).
- Prototypes: ItemModel.c's `void func_00346390(int a, int b)` and sc_ctrl.c's
  `void func_00346750(int a)` agree with the file. Local views T343U (Unit88), T343Mode,
  T343Msg, T343Rec would go to a header `include/tu_00343F40.h` if another unit needs them.
- Parked: `staging/nonmatching/tu_00343F40/func_00344C00.c` (its body stays asm).

## Unit boundary - tu_00343F40

- **Start 0x343F40**: RelayCamera.c (C, 0x343710-0x343F40) precedes. No calls either way,
  no shared .bss / .sbss / .data symbol, RelayCamera has no .data / .sdata. Its .rodata
  (0x3995F0) sits right before this unit's (0x399600), in text order - what two separate
  objects in link order give too, so it is no evidence of one file. RelayCamera's
  `__FILE__` string names only itself. The start stays.
- **End 0x346AD0**: tu_00346AD0 (an effect system called from tu_00342260) follows; no
  calls from this unit into it, its .data (0x36FA90) starts right after this unit's
  templates. The end stays.
- So: **rows unchanged**, not one file with RelayCamera.c.

## Promotion list - tu_00342260

- `config/units.csv` row, before `RelayCamera`:
  `tu_00342260,c,0x342260-0x343710,,,0x39C2F0-0x39C2F8`
- .sdata: D_0039C2F0 = 6 and D_0039C2F4 = 0xA7 are defined in C (`--data` OK); the asm
  func_003423D0 reads D_0039C2F0 through the C symbol.
- .data 0x36E800-0x36F610 (D_0036E800, D_0036E8C0 direction vectors, D_0036F330,
  D_0036F370 the 167-entry stage table) stays in the shared asm data: the asm
  func_003423D0 and the parked func_00342260 use it, the C functions reach D_0036F370 /
  D_0036E8C0 through externs. No .rodata.
- Linkage: every C function global (StateBattle.c, StgAmbient.c, tu_001DDC50.c,
  tu_001DEA00.c, tu_00217F50 (asm) call them).
- Prototypes: types.h `func_00343530(f32)` / `func_00343660(void)`, StateBattle.c's
  `func_003434B0(void)`, `func_003435A0(int, int)`, `func_00343410(int)` agree. New here:
  func_003488E0 / func_00349590 / func_00346ED0 take an int (asm units tu_00348540 /
  tu_00346AD0); func_00343290's first parameter is u64.
- Parked: `staging/nonmatching/tu_00342260/func_00342260.c`, `func_00343290.c`.

## Unit boundary - tu_00342260

- **Start 0x342260**: tu_00341D40 (asm, 3 functions) precedes; no calls or data across.
  The start stays.
- **End 0x343710**: RelayCamera.c follows. No calls either way (checked both the asm of
  this unit and RelayCamera.c), no shared data symbol except the common camera pointer
  D_0039C4C0 (read by eight other units too). This unit's .data / .sdata rows are followed
  directly by tu_00343F40's (RelayCamera has none), consistent with link order tu_00342260,
  RelayCamera, tu_00343F40. The end stays.
- So: **rows unchanged**, not one file with RelayCamera.c.

## What remains

- tu_00342260: func_003423D0 (0x6A0) and func_00342A90 (0x510), the two VU0 drawers
  (func_00342A90 calls func_00343150 / 31D0 / 3290 and func_00106D10; both read
  D_0036E800 / D_0036F330) - a later batch with vu0.h's helpers; and the two parked.
- tu_00343F40: only the parked func_00344C00.
- Suggested next: promote tu_00343F40 (23 / 24, one parked) first; tu_00342260 can be
  promoted as it is (11 / 15).

## For the next review

- `tools/rodata_range.py --staging staging/tu_00343F40.c` reports no .rodata although the
  C object emits the unit's three jump tables (`--data` OK); it may not index this unit's
  jtbl references - worth a look before the promotion.
- The tu_00343F40 promotion moves a whole .data row to C (idiom 1) - the first unit whose
  data are initialised-local templates, as far as I know; worth a note in the guide.
- Callee prototypes of asm functions (idiom 7) were found from register use only; the
  promotion should keep them in one header when tu_00348540 / tu_00346AD0 come to C.
