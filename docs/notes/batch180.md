# Batch 180 - tu_0033BE60 from scratch (staging, harness only)

The new unit tu_0033BE60 (0x33BE60-0x33F050, 23 functions) is the board-game (sugoroku)
computer player: a Dijkstra search over the board squares in D_005F2B30 (0x50 = none /
infinite, 0x39 squares on the small board, 0x50 when D_005C127F == 1) with up to three
penalty squares, and the choices built on it (where to go, whether to buy).

**Result: 17 of 23 functions match** in `staging/tu_0033BE60.c` (harness, `--data` clean
against the live include/). 4 are parked with notes, 2 large ones (func_0033DA40 0x710,
func_0033EB00 0x550) are not written yet (budget).

## Per-function table

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_0033BE60 | 0x50 | MATCH | 1 | |
| func_0033BEB0 | 0x90 | MATCH | 1 | |
| func_0033BF40 | 0x70 | MATCH | 1 | |
| func_0033BFB0 | 0x70 | MATCH | 1 | |
| func_0033C020 | 0x1D0 | MATCH | 2 | `i` declared before `best`; the penalty record through the cast view `((T33Ai *)&D_005F2B30)->pen[k].b` per access (no pointer) |
| func_0033C1F0 | 0x60 | MATCH | 2 | `while ((s = func_0033C020(s)) < 0x50) {}` |
| func_0033C250 | 0x80 | MATCH | 2 | all locals declared before `best` / `r` |
| func_0033C2D0 | 0x50 | MATCH | 1 | |
| func_0033C320 | 0xE0 | MATCH | 2 | `k` declared before `bd` |
| func_0033C400 | 0x1A0 | MATCH | 3 | switch `case 1: case 2: if (o == 4) return t; break; case 3: case 4: return t;` then `return 0x50;` |
| func_0033C5A0 | 0x320 | PARKED 98.5% | 8 | see below |
| func_0033C8C0 | 0x320 | PARKED 98.5% | 5 | twin of C5A0 |
| func_0033CBE0 | 0x370 | MATCH | 3 | the home square through the inline `t33_home(j)` (its `return` joins give the original's branch-to-branch); `D_005F2B30.pl[j].next` written directly (no `u8 *`); compares written `sq == next` / `f3 == next` |
| func_0033CF50 | 0x1B0 | MATCH | 7 | `#pragma opt_propagation off` around it, `+ 12` inside the float expression: `lim = 0.01f * (4.0f * (n + 12));` (without the pragma MWCC sinks `lim` after the price division; best pragma-free form `lim = 4.0f * (n + 12); lim = 0.01f * lim;` is 1 bad - the operands of the 0.01 multiply) |
| func_0033D100 | 0x3B0 | MATCH | 2 | `u32 func_0028AD50(void)` (the goal compare is `sltu`), money / kind through `T33_GAME->pl[j]` (no `T33Pl *` pointer) |
| func_0033D4B0 | 0x1D0 | MATCH | 2 | `bsq` declared before `best` |
| func_0033D680 | 0x3C0 | PARKED 74.5% | 5 | see below |
| func_0033DA40 | 0x710 | not written | - | large, left as asm |
| func_0033E150 | 0x1E0 | MATCH | 2 | the bit test as the inline `t33_used(j, k)`; declared `k, best, bi, n, i` |
| func_0033E330 | 0x200 | MATCH | 1 | switch on the rank from func_00289970, `t33_rand() % 100 < p` |
| func_0033E530 | 0x1B0 | MATCH | 2 | declared `c, bs, i, best, n`; the last test written with the division first: `(u32)(price * 2) / (u32)money <= best * 2 / 10` |
| func_0033E6E0 | 0x420 | PARKED 98.1% | 8 | see below |
| func_0033EB00 | 0x550 | not written | - | large, left as asm |

## Parked

All four carry the diff class and what was tried in their file's head; each had one
`tools/pragma_variants.py` run (57 settings).

- `staging/nonmatching/tu_0033BE60/func_0033C5A0.c` 98.5% and `func_0033C8C0.c` 98.5%:
  only the scheduling of the owner byte `T33_GAME->sq[v].owner` (v * 3 into v1, %hi after
  it). Both need the inline `t33_pick` (the last test), which each file carries; when one
  matches, move `t33_pick` back into the unit.
- `func_0033D680.c` 74.5%: the route loop `T33_GAME->f30EA[k]` is strength-reduced to a
  pointer here, not in the original (which re-forms D_005BE140 + k each pass); the extra
  s-register spills j instead of the first loop's best index.
- `func_0033E6E0.c` 98.1%: the k >= 4 early `if (rand < p) return 1; return 0;` is
  if-converted to `sltu v0` here; the original branches to the shared `return 0`.

## New idioms

- *A table initialised in a local* (`f32 tbl[5] = {6.0f, 5.5f, 5.0f, 4.5f, 4.0f};`,
  .data 0x36E7E0, func_0033E6E0): the original loads each element with its own `lui`
  (splat labels D_0036E7E0..F0); the init list and element copies from a static array give
  the same score - the remaining diff was elsewhere.
- *A threshold read before an inline with a store* (the SPR seed): written in the compare
  next to `t33_rand()`, MWCC loads the seed first; `p = thr;` as a statement before keeps
  the original's order (func_0033E6E0, 88% -> 98%).
- *An inline returning one of two arguments* (`t33_pick`) gives the original's
  `slt v1; bnez; nop; b` where the same test written in place gives `slt at; beqz`.
- *`opt_propagation off`* keeps a float limit computed in its own statement before a
  division (func_0033CF50); `+ 12` belongs inside the float expression for the register
  numbering.

## Promotion list

- `config/units.csv` row: `tu_0033BE60,c,0x33BE60-0x33F050,,,` in address order after the
  row of tu_0033BAB0 (or the last row before 0x33BE60).
- Data: no .data / .rodata / .bss is defined in the C (all externs): D_005F2B30 (T33Ai,
  .bss of this unit, see "Unit boundary"), D_005BE140 (sugoroku.h), D_005C127A (the turn
  block), D_0038C9F0, D_004DEAB0 (types.h). The .data 0x36E7E0-0x36E800 is the
  initialiser of func_0033E6E0's local table: it stays asm while that function is parked.
- Linkage: func_0033BEB0, BF40, BFB0, C020, C250, C2D0, C320, C400, C5A0, C8C0, CBE0 are
  called only inside this unit (static candidates; all matched as global - try `static`
  at promotion with tools/make_static.py). func_0033C1F0 is also called by tu_00289490
  (func_00289E20), so it stays global.
- Prototype conflicts:
  - `func_00289970` returns int here (the rank of player j by money; it fills ord[4]);
    PartsSugo6.c and tu_0027C110.c declare `void func_00289970(int n, int *out)`.
  - `func_0028AD50` is compared unsigned (`sltu`): declared `u32 func_0028AD50(void)` here.
  - The money word at 0x2E48 + 0x30 * j is read signed (`lwc1` + `cvt.s.w`) in C5A0 /
    C8C0 / CF50 / D100 / E6E0 but divided unsigned (`divu`) in E530 (cast there);
    tu_0027C110.c's T27Pl has it as u32.
  - `func_0033EB00` is `int func_0033EB00(void)` in tu_0027C110.c; func_0033CF50 is
    `int (int j, int sq)` there too (matches).
- Fix made during the batch: T33Game's pad before f30EA (0x30E8-0x30EA; the first
  version put f30EA at 0x314A).

## Unit boundary

- Text: both ends stay. tu_0033BAB0 (0x33BAB0-0x33BE60, 5 functions) is entity code
  called from tu_0020ABD0 (func_0020C430) and uses none of this unit's data;
  tu_0033F050 (1 function) is called from tu_00212E40 (func_00213E20 / 2150D0 / 215310)
  and uses .rodata D_00399520 - unrelated.
- **.bss row is wrong in the file map**: it should be **0x5F2B30-0x5F2C50** (the T33Ai
  block D_005F2B30, 0x120 bytes, used by this unit and by tu_00289490's func_00289E20;
  D_005F2C44 / +1 used only by func_0033EB00). D_005F2C50 is used by tu_00212E40,
  tu_00341D40 and tu_00341980, so 0x5F2C50-0x5F3150 belongs elsewhere (RelayCamera.c's
  row starts at 0x5F3150). The map's previous row (tu_00332E20) should end at 0x5F2B30,
  not 0x5F2B32.
- .data 0x36E7E0-0x36E800 is this unit's (func_0033E6E0's table).

## What remains

- func_0033DA40 (0x710, called by func_0032D360) and func_0033EB00 (0x550, called by
  tu_0027C110's func_00286D40; uses D_005F2C44) - not written.
- The four parked functions above.

## For the next review

- The .bss boundary fix above needs Fable (file map / units.csv).
- One pragma match: func_0033CF50 matched only with `opt_propagation off` (kept in the
  file with push / pop).
