# Batch 104 (harness-only): the front of tu_00302200 from scratch

Queue item 104: `staging/tu_00302200.c` for the still-asm functions of 0x302200-0x304880.

## Result

- **43 functions MATCH** in the harness (0x2140 bytes by address span): every function of
  0x302200-0x304880 except func_003024E0 (already C in `src/tu_00302200.c`, copied unchanged so
  that its callers compile) and **func_003037D0 (parked, 98.2%)**.
- The staging file has 44 tagged functions (43 new + the 0x3024E0 copy): 44/44 MATCH against the
  live `include/` (no `-I` override), `--data` clean (no data emitted; the one rodata table is
  an extern), `tools/verify.sh staging/tu_00302200.c` PASS.
- Parked: `staging/nonmatching/tu_00302200/func_003037D0.c` (one extra `addiu`, see below).

## Per function

Runs = harness compiles that included the function (whole-file compiles plus variant runs).
"1" = matched in the first whole-file compile of the drafted file ("draft all, compile once").

| addr | span | runs | linkage | what made it match / note |
|---|---|---|---|---|
| 0x302200 | 0xA0 | 2 | static | effect spawn wrapper (Eff *, func_001B3410) |
| 0x3022A0 | 0x90 | 2 | global (table) | `int cnt = 0; u32 i = 0; u32 n = func_00196F70(); for (; i < n; i++)` |
| 0x302330 | 0x20 | 1 | global (table) | |
| 0x302350 | 0xC0 | 2 | static | a second name `QVec *mm = (QVec *)o;` for the MulMatrix / last CopyMatrix keeps `o` in a0 for the rest |
| 0x302410 | 0x40 | 2 | global | `int n = 32; while (--n) { p->next = p + 1; p = p + 1; } p->next = NULL;` |
| 0x302450 | 0x50 | 1 | static | |
| 0x3024A0 | 0x40 | 1 | static | |
| 0x302500 | 0xD0 | 2 | global | T304Idx loop; direct `D_00484350[i].f40.x` reads in `!(a < b) && ...` |
| 0x3025D0 | 0xE0 | 1 | static | vu0Distance in the T304Idx loop |
| 0x3026B0 | 0x1A0 | 3 | static | `u8 id = 0xFF;` declared before `QVec *pos`; named `b = k & 0x40` so `k & 0x3F` gets v0 |
| 0x302850 | 0x100 | 3 | static | `return fabsf_ee(t * (v + 0.5f * a * t)) >= fabsf_ee(len);` |
| 0x302950 | 0x2B0 | 3 | static | locals `QVec v; QVec m[4]; QVec q;`; `else if (fabsf_ee(x) > fabsf_ee(d)) d = 0.0f; else d += x;`; switch case 0, case 2 falling into case 1 |
| 0x302C00 | 0x20 | 1 | static | family macro T302_F00 |
| 0x302C20 | 0xF0 | 1 | static | (also called by C func_00305500) |
| 0x302D10 | 0x110 | 1 | static | switch cases 0,1,2,3 (compares come out 3,2,1,0) |
| 0x302E20 | 0x130 | 2 | static | case order 0 (falls through), 2: return 1; 1; 3 |
| 0x302F50 | 0x40 | 1 | global | |
| 0x302F90 | 0x80 | 1 | static | func_003037D0's cell collector |
| 0x303010 | 0x70 | 3 | global | `u32 n; T302Ev *p; ... for (n = 15; n != 0; n--)` (5x unrolled count-down) |
| 0x303080 | 0x110 | 3 | global | `for (n = size / 32; n != 0; n--, data += 32)`; `T302Rec *r = &g->rec[k]; if (g->rec[k].d01 == k)` with u32 k |
| 0x303190 | 0x10 | 1 | global | |
| 0x3031A0 | 0x3B0 | 3 | global | `for (;;)` with breaks; `u32 span = (u16)(r->d0A - r->d08); ev->i = 0; ev->n = r->d08 + (span ? t302_rand() % span : 0);` |
| 0x303550 | 0x280 | 4 | global | `r = (r->d01 == g->f05) ? r : NULL;`, then an if / else for n (not ?:), nested ifs |
| 0x3037D0 | 0x520 | 12 | (global) | **PARKED 98.2%** |
| 0x303CF0 | 0x20 | 2 | global | `T302Rec *r = &g->rec[*k];` with `int v` |
| 0x303D10 | 0x20 | 2 | global | `T302Rec *r = &g->rec[*k];` |
| 0x303D30 | 0xB0 | 1 | global | |
| 0x303DE0 | 0x40 | 1 | global (table) | |
| 0x303E20 | 0x3E0 | 3 | global (.data table 0x36DFB0) | see the idioms (dead `= {0}` array, i / e order, `u32 b`) |
| 0x304200 | 0xD0 | 4 | static | `switch (on) { case 0: i = 1; break; default: i = 0; break; }` keeps the branchy 0 / 1 |
| 0x3042D0 | 0x120 | 1 | global (table) | |
| 0x3043F0 | 0x1C0 | 1 | global (table) | |
| 0x3045B0-0x304820 | 12 x 0x30 / 0x60 | 1 | global (tables) | one family: macros T302_F1C / F00 / F18 / F14, stamped for D_005EC020 (1, 5), D_005EBFF0 (2, 6), D_005EBFC0 (4, 7) |

## Parked: func_003037D0 (0x520) - 98.2%, 12 runs

`staging/nonmatching/tu_00302200/func_003037D0.c` (self-contained, re-run line in its header).
Spawns one effect of a spawner row: d06 == 0 picks a random cell of the row's kind through
func_001907E0 / func_00302F90; else a random player whose cell has that kind, moved by
+-2000 on x / z. Then height, direction from the row's mean (f08 / f0C), func_00303D30.
- 91.1% at the first compile; 97.5% after the two nested if / else (each `return 0` in an
  else: the original's shared `b epilogue; v0 = 0` blocks after each arm); 98.2% after
  `col.n = 0;` before `col.f0 = r;` and the fx index inside an inline.
- Remaining: one insn. The original reads the player list element with the frame offset folded
  (`addu a0, v0, sp; lw a1, 0xD0(a0)`); here `addiu a0, a0, 0xD0; lw a1, 0(a0)`. The read sits
  in vu0CopyVector's operand `&D_00484350[lst[k]].f40`; MWCC folds the offset only in a value
  context (struct assignment, or `k = lst[k];` as its own statement - both change the
  surrounding code). Spellings tried are listed in the file header.

## New idioms (for the guide)

- *Switch compare order is the reverse of the source case order* (0x302D10: cases 0,1,2,3 ->
  compares 3,2,1,0; ObjAction's act_on 0,2,1,3 -> 3,1,2,0). Read the case order backwards.
- *`a >= b` on floats* gives `c.lt.s; bc1f; v0 = 1; else v0 = 0`; `!(a < b)` gives bc1t + xori.
- *A named local for one of two masks of the same byte* takes the higher register: `b = k & 0x40;
  s += k & 0x3F;` gave the original's v0 for the unnamed `k & 0x3F` (0x3026B0).
- *`switch (on) { case 0: i = 1; break; default: i = 0; }`* keeps a branchy 0 / 1 select where
  `on ? 0 : 1` and if / else become sltu / xori (0x304200, 0x303E20).
- *`r = (cond) ? r : NULL;`* gives the empty then-arm (`b` over `r = NULL`); an if / else in
  place of `?:` for the next value stops MWCC hoisting the later `r != NULL` test above it (0x303550).
- *`u32 span = (u16)(a - b);`* masks once, before the next store (0x3031A0).
- *Count loops*: `int n = 32; while (--n)` = a computed count with guard; `u32 n; for (n = 15; n
  != 0; n--)` = the 5x unrolled bnez count-down (0x302410, 0x303010).
- *A second pointer name keeps the parameter's register for the other uses* (`QVec *mm = (QVec
  *)o;` in the vu0 calls, 0x302350).
- *Shared "return 0" blocks after an arm = `if (x) { ... } else { return 0; }`*: an early
  `if (!x) return 0;` gives an inverted branch over an inline return (0x3037D0).
- *A dead local array cleared with the NULL-tested byte loop*: `int ids[2] = {0};` (8 bytes, never
  read; the original stores into it in its own loop). Its initializer runs where it is declared:
  the call before the clear (`ActSlot *s = func_002BA840(o);`) is declared first (0x303E20).
- *Loop variable order*: `u16 *e; u32 i;` (i declared after e) gave i s4 / e s5 as in the
  original; `u32 i; u16 *e;` swapped them. `e = func_002082B0(e), i++` keeps the increment after
  the call (0x303E20).
- *`u32 b = o->f5A; if (b < 0xFF)`* gives `sltiu` and `addu a0, s0, s4` with no `andi`; a u8
  local gives `slti` and an `andi 0xFF` before the add (0x303E20).
- *A stack array element read inside a vu0 asm operand keeps the frame offset in its own
  `addiu`* (see the parked 0x3037D0) - unsolved.

## Boundary and data

- Unit start 0x302200 confirmed: func_00301FC0 (unit tu_00301FC0) uses no data of this unit and
  is called only by tu_00305AE0's 0x307250; func_00302200 is called by 0x303D30 (this unit).
- `tools/loop_guards.py --unit tu_00302200`: constant-init guards in 0x302500, 0x3025D0,
  0x3037D0 (0x3039C8) and the back's 0x304AB0 - all player loops over `T304Idx i` (the enum
  counter keeps the guard), as in src's func_00304AB0.
- rodata: 0x303E20 reads `D_00398170` = {-1.0f, 1.0f} (+ 8 bytes pad) through
  `extern const f32 D_00398170[];`. The unit's rodata (0x398170-0x3981A0) stays asm (the
  `rodata` column of config/units.csv is empty); D_00398180 is read by 0x304AB0 / 0x3057F0.
  Nothing in the staging file emits data.
- `.sbss` D_0039C7C0 / C4 / C8 (rows of D_005EC050, free sound slots, free events) lie inside
  the file map's tu_00305AE0 sbss row 0x39C7AC-0x39C7CC, but refs.py finds only this unit's
  functions using them: a file-map correction for the reviewer (not changed here).

## Promotion list (for the real-build batch)

1. In `src/tu_00302200.c`, replace the INCLUDE_ASM lines of 0x302200-0x304820 (address order, in
   front of func_00304880) with the staging definitions; func_003024E0 is already there (keep
   the src copy); **func_003037D0 stays INCLUDE_ASM** (parked) - keep the staging placeholder's
   comment as the C comment above it.
2. Linkage (from refs.py): static = 0x302200, 0x302350, 0x302450, 0x3024A0, 0x3024E0, 0x3025D0,
   0x3026B0, 0x302850, 0x302950, 0x302C00, 0x302C20, 0x302D10, 0x302E20, 0x302F90, 0x304200
   (callers only in this unit, several of them in the back: 0x302350 by 0x304F40 / 0x305610,
   0x302450 by 0x304BE0 / 0x3059A0, 0x3024A0 by 0x3049E0 and others, 0x3025D0 by 0x3057F0,
   0x302950 / 0x302C00 / 0x302C20 / 0x302D10 + 0x302E20 by the family 0x3054A0 / 0x3054D0 /
   0x305500 / 0x305530 - same object, so static is fine, as for func_003024E0). Global = 0x3022A0, 0x302330,
   0x303DE0, 0x3042D0, 0x3043F0, 0x3045B0-0x304820 (tables), 0x302410 / 0x303010 (ObjAction
   func_002BB640), 0x302500 (tu_00305AE0, tu_00307DD0), 0x302F50 (tu_00307DB0, tu_00308FE0),
   0x303080 / 0x303190 / 0x3031A0 / 0x303550 / 0x303CF0 / 0x303D10 (tu_00307DD0, tu_00309000),
   0x303D30 (tu_0031EF00), 0x303E20 (.data table at 0x36DFB0). 0x3037D0 is static-able (only
   0x3031A0 calls it) once it is C.
3. Types: move the staging types to the top of src; **T304Idx / T304Cam move up** (src defines
   them at line ~116, after the front; drop the staging copies). Copies of ObjAction.c's
   `ActSlot`, `act_on` and its record (`T302ORec`) are candidates for `include/ObjAction.h`.
   T302Fx is tu_00151020.c's 0x48-byte Rec48 (D_0039C4F0 + 0x10). T302Hdr is types.h's
   Rec2081F0 with the u16 at 0x2 named (f2) - a header candidate too.
4. **func_00305500 / D_005EBF50**: src's `typedef struct { int a[8]; } Blk; extern Blk D_005EBF50;
   extern void func_00302C20(Blk *, int);` must go (func_00302C20 becomes a static definition
   above): write `extern T302Par D_005EBF50;` and `void func_00305500(ActSlot *s) {
   func_00302C20(&D_005EBF50, s); }` - the back family 0x3054A0 / 0x3054D0 / 0x305500 /
   0x305530 is the same family as the front's twelve (macros T302_F1C / F00 / F18 / F14 with
   D_005EBF50; check its two constants in 0x305530).
5. Externs to add: D_0039C7C0 / C4 / C8 (.sbss), D_005EC490, D_005EC050, D_005EBFC0 / F0,
   D_005EC020, D_00398170 (rodata, stays asm), plus the other units' prototypes in the staging
   file's "functions of other units" block.

## What remains in the unit

- func_003037D0 (parked 98.2%).
- The back (0x304880-0x305AE0): only 0x304AB0 and 0x305500 are C; the queue text's "19 C
  functions in the back" was wrong (it is 2 - batch 101 noted the same).

## For the next review

- The register rule held throughout: parameters, then named locals in declaration order, the
  later number gets the lower register (0x303E20's i / e and 0x3026B0's mask).
- The vu0 operand folding (0x3037D0) may be worth a small study with `tools/od.sh`: which
  spellings of a stack-array read inside an `"r"` asm operand fold the frame offset.
