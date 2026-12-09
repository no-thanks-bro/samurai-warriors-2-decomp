# Batch 158 — the officer-kind units tu_002F5C40 and tu_00240CE0 from scratch (harness only)

## Summary

- New staging file `staging/tu_002F5C40.c`: **21 of 21 functions MATCH** (0x1980 bytes of
  code), nothing parked. The officers' fight routines of character kinds **8, 9, 10, 11**
  (dispatchers func_002F6B50 / func_002F7520 / func_002F5DA0 / func_002F7010, picked by
  tu_0020ABD0's func_0020C430) and the helpers the four kinds share.
- New staging file `staging/tu_00240CE0.c`: **8 of 8 functions MATCH** (0x4B0 bytes),
  nothing parked. The fight routine of character **kind 1** (dispatcher func_002410F0) with
  its helpers (three of them are also called from tu_002B75C0 / tu_002F75C0 /
  tu_0020ABD0).
- Both files reuse tu_002413E0.c's (batch 150) battle-entry view and helpers under their own
  prefixes: `T2F5E` / `t2f5_*` and `T240E` / `t240_*` (rand in tu_001D5740's form, chance
  with `u32 n`, stop, state, act8).
- Boundaries: both file-map rows stay as they are; tu_00241190 is **not** shown to be the end
  of tu_00240CE0's file (no evidence either way) and stays out of the staging file — its two
  functions and tu_00243DB0's two match in a scratch file at the first compile (C in
  "What remains").
- `tools/loop_guards.py --unit tu_002F5C40` / `--unit tu_00240CE0`: no constant-init guards.
- Checks: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_002F5C40.c --data` (live
  `include/`) → 21/21 match; `... staging/tu_00240CE0.c --data` → 8/8 match;
  `tools/verify.sh staging/tu_002F5C40.c` and `tools/verify.sh staging/tu_00240CE0.c` →
  VERIFY PASS. `tools/rodata_range.py --staging` on both: no `.rodata` from C.

## Per-function table

tu_002F5C40 (runs = compile runs after the first all-file compile, which matched 14 of 21):

| function | size | what | runs | what made it match |
|---|---|---|---|---|
| func_002F5C40 | 0x160 | kind 10, class 0 | 0 | first try (batch 150's chance forms) |
| func_002F5DA0 | 0xA0 | kind 10 dispatcher (switch f7C) | 0 | first try; case 1 is `func_00243530(e, 1)` (a1 reuses the case constant) |
| func_002F5E40 | 0x1B0 | step away from / around the target (VU0: distance, sub, outer product) | 2 | the coin flip without the 0xFFFF mask (`t2f5_roll`, below) |
| func_002F5FF0 | 0x180 | combo length (up to 6 rolls) → action 6 + n, or 0x25 / move | 2 | chance byte in a u32 local before the loop; `for (k = 6, i = 0; ...)` |
| func_002F6170 | 0x180 | combo length (n − 1 rolls) → action k, or 0x24 / move | 1 | same two fixes |
| func_002F62F0 | 0xB0 | jump attack 0x19 (chance p[7] / 2) | 1 | nested ifs with one `return 0`; `u32 n = p[7]; n >>= 1;` |
| func_002F63A0 | 0x90 | attack start (kinds 8 / 10 / 11) | 0 | first try |
| func_002F6430 | 0x110 | item chance from the life percentage | 0 | first try: `1.0f + 0.01f * (50.0f - 100.0f * a / b)`, `f * (0.5f * p[9])` |
| func_002F6540 | 0x140 | use an item (table D_0038F900[D_004E18C5]) | 1 | `e->f80.f2 * 2 > e->f80.f0` (not `f0 < f2 * 2`) |
| func_002F6680 | 0x1C0 | musou start when life is low (tu_002413E0's func_00242E20 shape) | 0 | first try |
| func_002F6840 | 0x280 | kind 8, class 0 | 0 | first try (the shared tail is MWCC's own cross-jump) |
| func_002F6AC0 | 0x20 | far class: func_00210220 | 0 | first try |
| func_002F6AE0 | 0x70 | far class 3 test (item first) | 0 | first try |
| func_002F6B50 | 0xA0 | kind 8 dispatcher | 0 | first try |
| func_002F6BF0 | 0xA0 | combo choice 0x15..0x18 (two rolls) | 2 | both rolls first, then `r == 0 ? c + 0x15 : c + 0x17` |
| func_002F6C90 | 0x380 | kind 11, class 0 | 0 | first try; one roll is `t2f5_chance((int)p[1] * f)` (float → u32 through the parameter) |
| func_002F7010 | 0xA0 | kind 11 dispatcher | 0 | first try |
| func_002F70B0 | 0x160 | combo length from two roll series → action | 1 | one u32 local c per series, counts set before the index |
| func_002F7210 | 0x90 | attack start (kind 9) | 0 | first try |
| func_002F72A0 | 0x280 | kind 9, class 0 | 0 | first try |
| func_002F7520 | 0xA0 | kind 9 dispatcher | 0 | first try |

tu_00240CE0 (first all-file compile: 6 of 8):

| function | size | what | runs | what made it match |
|---|---|---|---|---|
| func_00240CE0 | 0x40 | state 2 + func_0020D9E0(e, 1) | 0 | first try |
| func_00240D20 | 0xA0 | wait: state 1, stop, timer 80 + 8 × (rand & 7) | 0 | first try |
| func_00240DC0 | 0x60 | state 0, flag 1, stop, func_0020D9B0(e, 0x40000) | 0 | first try |
| func_00240E20 | 0x90 | reach test func_001FC170 (else stop and func_00210220) | 0 | first try |
| func_00240EB0 | 0x80 | class 0: chance (D_004E2F94 + 11) × 3 | 3 | volatile read of D_004E2F94 as its own statement |
| func_00240F30 | 0x180 | class 1: chance p[8] × (0.5 for character ids 0x2D / 0x1E) | 1 | materialised `||`: `z = k == A; if (!z) z = k == B;` |
| func_002410B0 | 0x40 | class 2 | 0 | first try |
| func_002410F0 | 0xA0 | kind 1 dispatcher | 0 | first try |

## Parked

None.

## New idioms (for the guide at the promotion)

- **A chance rolled in a loop reads its byte once** (func_002F5FF0, func_002F6170,
  func_002F70B0): `u32 n = p[4];` before the loop. `t2f5_chance(p[4])` inside the loop reloads
  the byte after every seed store (the store through SPR may alias it).
- **for-init order is register order**: `for (k = 6, i = 0; ...)` puts the count's `addiu`
  before the index's `daddu 0` (the original's order); `i = 0, k = 6` swaps the two (and a
  `beqz` guard's delay slot in func_002F6170).
- **An unmasked coin flip** (func_002F5E40: `srl v0, v1, 16; andi v0, v0, 1`, no 0xFFFF): a
  roll inline that returns `SPR >> 16` (`t2f5_roll`). With the masked `t2f5_rand() & 1` MWCC
  keeps 0xFFFF in a register and adds an `and` there; in func_002F6BF0 the masked form folds
  to `andi 1` and matches - so the game has both helpers.
- **Two rolls, then a select of the sum** (func_002F6BF0: `bnez t0; sltu v0 (slot); b; addiu
  a1, v0, 0x15; addiu a1, v0, 0x17`): `r = rand() & 1; c = chance(p[1]);
  f(e, r == 0 ? c + 0x15 : c + 0x17);` - `r ?` and `!r ?` give `beqz`.
- **A float → u32 chance** (func_002F6C90, `c.le.s 2^31; sub.s; trunc; or 0x80000000`): pass
  the float straight to the `u32 n` parameter, `t2f5_chance((int)p[1] * f)`; the original's
  other rolls in the same function are `(int)((int)p[k] * f)`.
- **Operand order of a compare whose operands are passed on** (func_002F6540: `slt at, a2, v1`
  with a1 / a2 then passed to func_002F6430): `e->f80.f2 * 2 > e->f80.f0`; `f0 < f2 * 2` puts
  the result in v1 (but matches in func_002F6680, where it is not passed straight on).
- **An incomplete-array global read before the seed** (func_00240EB0: `lw D_004E2F94` before
  `lw 0x15C`): `int n = *(volatile int *)D_004E2F94 + 11;` - the plain read is scheduled after
  the seed store; a cast view of the game state (`GS->f44E4`) gets the order but other
  registers (67.7%); a sized redeclaration (`[4]`) did not help.
- **The materialised `||`** (`xori; sltiu; bnez; nop; xori; sltiu; beqz`): `z = k == 0x2C;
  if (!z) z = k == 0x1F; if (z) ...` - batch 119's lead, confirmed (`a || b` gives `beq`).
- **The character id of a motion set** (`lw 0x110; beqz; b; lbu 0x1C; li 0x3E; andi 0xFF`):
  StateBattle.c's `c->f110 ? ((T *)c->f110)->f1C : 0x3E` as a `u8` inline (`t240_id`);
  called twice, it reloads the byte but not f110.
- `1.0f + 0.01f * (50.0f - 100.0f * a / b)` gives the original's `adda.s zero, 1.0; madd.s`,
  and `f * (0.5f * p[9])` with a plain u8 the unsigned conversion path (func_002F6430,
  first try).

## Unit boundary (NEEDS FABLE: yes — boundary)

Result: **no row changes.** Evidence:

- **tu_002F5C40 (0x2F5C40–0x2F75C0) is one file**: its four kinds share the helpers
  func_002F5E40, func_002F63A0, func_002F6680, func_002F6AC0, func_002F6AE0 (the kind-10
  dispatcher at the top calls helpers defined below it). Its only data is the `.rodata` table
  D_0038F900 (0x38F900–0x38F940, int[4][4]; only func_002F6540 reads it, `tools/refs.py`),
  which is the file map's `.rodata` row of this unit.
- **Start**: the row before, tu_002F3C20, ends with effect code (func_002F5290 / 53D0 / 5560 /
  5690 are called from effect.c; 0x2F5310 / 0x2F5340 from tu_0024EDC0 / tu_00300360) and has
  its own `.sdata` / `.sbss` / `.bss` rows that no function of this unit touches. Nothing of
  this unit calls into it or it into this unit.
- **End**: the row after, tu_002F75C0, holds the flag-driven special behaviours that
  tu_0020ABD0's func_0020C590 picks by `e->f68->f28` (func_002F7A50, 0x2F8110, 0x2F8970,
  0x2F9270, 0x2F98A0, 0x2F9C50) - another dispatcher, and no call in either direction
  between it and this unit (its func_002F8920 calls tu_00240CE0's func_00240E20).
- **tu_00240CE0 (0x240CE0–0x241190)**: the rows before it are the uncalled stubs
  tu_00240BA0 / tu_00240C90 (not part of the item). Its functions read only D_004E2F94.
- **tu_00241190 (0x241190–0x2413E0, kind 7: func_00241190 class 0, func_00241300
  dispatcher)**: no static evidence (func_00241300 sets a0 again before its call of
  func_00241190; no register is kept across any call), no data in common, no shared callee.
  Like tu_00243DB0 (kind 4) it is a thin routine over helpers in the 0x2B6E30–0x2B9xxx rows
  (func_002B82D0 / 8410 / 8450 / 8730), while tu_00240CE0 (kind 1) has helpers of its own -
  if anything it looks more like tu_002413E0's kind 3 (func_002413E0 calls func_002B6EB0)
  than like tu_00240CE0, but that is not evidence. It stays a row of its own and is **not**
  in `staging/tu_00240CE0.c`. Every kind file seems to end with its dispatcher (0x2410F0,
  0x241300, 0x243F20), but inside tu_002F5C40 the dispatchers sit between the kinds, so this
  does not mark files either.
- Linkage (no evidence for `static` anywhere): every same-unit-only function compiles to the
  same code as `static` or global (checked with a copy of each file), so nothing ties a
  neighbour in by a static call.

## Promotion list

### staging/tu_002F5C40.c

- `config/units.csv`: new row `tu_002F5C40,c,0x2F5C40-0x2F75C0,,,` between `HorseModel` and
  `tu_00300360`. No rodata / data columns (`rodata_range.py --staging`: no `.rodata` from C;
  D_0038F900 stays an extern - it is only read).
- Nothing parked, no `nonmatching/` directory.
- Linkage: global with callers in other units - 0x2F5DA0 (tu_0020ABD0, tu_0033B5C0),
  0x2F5E40 (tu_002B79A0, tu_002B9230), 0x2F6170 (tu_002413E0), 0x2F63A0 (tu_0020ABD0,
  tu_002B6E30, tu_002B79A0, tu_002B9230), 0x2F6B50, 0x2F7010, 0x2F7520 (tu_0020ABD0,
  tu_0033B5C0), 0x2F7210 (tu_0020ABD0). Same-unit callers only (left global; `static`
  gives the same code): 0x2F5C40, 0x2F5FF0, 0x2F62F0, 0x2F6430, 0x2F6540, 0x2F6680,
  0x2F6840, 0x2F6AC0, 0x2F6AE0, 0x2F6BF0, 0x2F6C90, 0x2F70B0, 0x2F72A0.
- Includes: types.h, macros.h, vu0.h, tu_00258A10.h (func_0025C020). No header change needed.
- Prototype views (fine while each file declares its own, as batch 150 said): tu_0020ABD0.c
  declares func_002F5DA0 / 63A0 / 6B50 / 7010 / 7210 / 7520 with `T20AE *`, tu_002413E0.c
  func_002F6170 with `T241E *`; this file declares tu_002413E0's helpers (func_00242860,
  func_00242A10 `u16 t`, func_00242CB0, func_00242E20, func_00242FC0, func_00243530) and
  tu_0020ABD0's entry actions (func_0020D840, func_0020D970, func_0020D9B0, func_0020EC00)
  with `T2F5E *`. Other local prototypes: func_001F96F0, func_00210220, func_0024A700,
  func_002561A0, func_00278750 (same types as tu_002413E0.c).

### staging/tu_00240CE0.c

- `config/units.csv`: new row `tu_00240CE0,c,0x240CE0-0x241190,,,` between `tu_0023C8C0`
  and `tu_002413E0`. No data columns.
- Nothing parked.
- Linkage: global with callers in other units - 0x240D20 (tu_002B75C0), 0x240DC0
  (tu_0020ABD0's func_0020EC00, tu_002B75C0), 0x240E20 (tu_002B75C0, tu_002F75C0), 0x2410F0
  (tu_0020ABD0). Same-unit only (left global, same code as `static`): 0x240CE0, 0x240EB0,
  0x240F30, 0x2410B0.
- Includes: types.h, macros.h, vu0.h. Local prototypes: func_001FC170 (StgTexture.c, asm;
  `int (QVec *, QVec *)` here - no header has it), func_0020D930 / D9B0 / D9E0 / EC00
  (tu_0020ABD0.c, `T20AE *` there), func_00210220, func_002436B0 (tu_002413E0.c, `T241E *`
  there), func_001F96F0. tu_0020ABD0.c declares func_00240DC0 / func_002410F0 with `T20AE *`.
- func_00240EB0 reads `D_004E2F94` through a volatile cast (types.h's `extern int
  D_004E2F94[]` is unchanged).

## What remains

- Nothing of these two units.
- **tu_00241190 (kind 7) and tu_00243DB0 (kind 4)**, 2 + 2 functions: drafted in a scratch copy
  with tu_00240CE0.c's head (`T240E` view, `t240_chance`, plus prototypes of func_00242860 /
  func_00242E20 / func_00243600 / func_002436B0 and func_002B82D0 / 8410 / 8450(e, int) / 8730
  / 8BA0 / 8C40(e, int) / 8DF0, func_0033B430(e, int)) - **4 of 4 MATCH at the first
  compile**. The C, for whoever stages them (a row of their own each, or joined to a
  neighbour if the review decides so):

```c
void func_00241190(T240E *e) {          /* 0x241190, kind 7 class 0 */
    f32 f; u8 *p;
    if (func_00242860(e, &f)) {
        p = func_001F96F0(e);
        if (t240_chance((int)((int)p[0] * f))) func_002B8450(e, 0);
        else if (t240_chance((int)((int)p[1] * f))) func_002B8410(e);
        else if (!func_00242E20(e)) {
            if (t240_chance(p[3])) func_002B82D0(e); else func_0020EC00(e);
        }
    }
}
void func_00241300(T240E *e) {          /* 0x241300, kind 7 dispatcher */
    if ((D_004E2F70[0] & 8) && D_004E2DC8[0] == 5) { func_0033B430(e, 0); return; }
    switch (e->f7C) {
    case 0: func_00241190(e); break;
    case 1: func_002B8730(e); break;
    case 2: func_00243600(e, 0); break;
    case 3: if (!func_002436B0(e)) func_00243600(e, 0); break;
    }
}
/* 0x243DB0 (kind 4 class 0) = func_00241190 with func_002B8C40(e, 0), func_002B8C40(e, 1),
   func_002B8BA0(e); 0x243F20 (kind 4 dispatcher) = func_00241300 without the stage test,
   case 0 func_00243DB0, case 1 func_002B8DF0(e). */
```

- Next of this family: tu_002F75C0 (the next row, 21 functions: the `f68->f28` behaviours,
  VU0 / FPU) and the small rows 0x2B6E30–0x2B9xxx (tu_002B6E30, tu_002B7310, tu_002B75C0,
  tu_002B79A0, tu_002B7E10, tu_002B8110, tu_002B85C0, tu_002B8870, tu_002B8AF0, ...: officer
  kinds 12–17 and the helpers of kinds 3 / 4 / 7) - check them for one file first.

## For the next review

- **Boundary**: confirm "no change" for both rows; decide where tu_00241190 / tu_00243DB0 go
  (their C is above, 4 of 4 match).
- The officer-kind files now have four copies of the same battle-entry view and helpers
  (tu_0020ABD0.c `T20AE`, tu_002413E0.c `T241E`, and here `T2F5E` / `T240E`): a shared
  header for the entry and the rand / chance / stop / state inlines would remove the copies
  and the per-file prototypes of tu_002413E0's and tu_0020ABD0's functions. The forms are
  identical in all four files (the unmasked `t2f5_roll` is the one addition).
- Cost: about 75 tool calls for 29 functions; the file template of batch 150 made 20 of 29 match
  at the first compile.
