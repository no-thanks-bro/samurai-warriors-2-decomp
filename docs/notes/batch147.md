# Batch 147 (real build): tu_0024EDC0 promoted

Queue item 147.

## Summary

- **Step 1 (promotion)**: `staging/tu_0024EDC0.c` (batch 146) is the new C unit
  **tu_0024EDC0 = 0x24E980-0x250FD0** (56 functions, the main session's range): **54 C, 2
  parked** (0x24F6B0, 0x250690 → `nonmatching/tu_0024EDC0/`). The row changes alone built
  with sha1 OK and the same progress (37.233%, 2535 functions); with the C: sha1 OK,
  **37.643% (2589 functions, 76 C units)**.
- New header **`include/tu_0024EDC0.h`**: the unit's functions other C units call, with the
  definitions' types; six units dropped their local copies (every unit and parked score
  unchanged). func_002081F0 / func_002081D0 stay `u16` in types.h (the plain `int` moved two
  units and two parked files) with the unit's local rename.
- **Step 2**: the two parked functions got 3 runs (0x24F6B0) and 1 run (0x250690) with new
  ideas; neither moved.
- **Step 3** (tu_0027C110): **0x280FB0 and 0x27F780 matched**, the parked 0x285670
  76.9% -> 89.0%, 0x284FB0 parked at 88.6%; 0x287030 not started.
- **End of batch**: `tools/verify.sh` VERIFY PASS, sha1 OK, **37.757% (2591 functions, 76
  C units)**; check_parked for tu_0027C110: 4 OK (the new 0x284FB0 included).

## Step 1: the promotion

1. Map rows (the decision of the queue item, evidence `docs/notes/batch146.md` "Unit boundary"):
   - `config/file_map.csv` `.text`: `tu_0024E5C0` 0x24E5C0-**0x24E980** (5 funcs),
     `tu_0024EDC0` **0x24E980-0x250FD0** (56 funcs, "joined by hand in batch 147"), the row
     `tu_00250F30` deleted.
   - `config/file_map.csv` `.bss`: SeManager.c 0x59AA90-**0x59E9C0**, tu_0024EDC0
     **0x59E9C0**-0x5A2210 (configure reads only the `.text` rows; for the map's readers).
   - `config/functions.csv`: tu_name of 0x24E980, 0x24E9D0, 0x24EB20, 0x24EB50, 0x24EC30 and
     0x250F30, 0x250F60, 0x250F90 = tu_0024EDC0.
   - `config/units.csv`: `tu_0024EDC0,c,0x24E980-0x250FD0,,,` between tu_002488C0 and
     ItemModel (no data ranges: everything stays extern, no literals / jump tables).
   - configure (skeleton with 56 INCLUDE_ASM lines) + ninja: **sha1 OK, 37.233% (2535)**.
2. `tools/promote.py tu_0024EDC0` (order check OK), the two parked files `git mv`'d to
   `nonmatching/tu_0024EDC0/` (their re-run lines now name `src/`), `staging/tu_0024EDC0.c`
   deleted. `mwcc_try.py --data`: 54/54 MATCH; ninja **sha1 OK, 37.643% (2589)**.
3. **func_002081F0 / func_002081D0** (the queue's decision): plain `int id` in types.h
   moves tu_00300360 (3 functions, 1 bad each) and tu_00332E20 (4 functions: 0x333310 83.0%,
   0x3337C0, 0x333950, 0x3340F0) and the parked 0x3355B0 (96.9 → 96.2) / 0x3372D0 (98.1 →
   97.7). So types.h keeps `u16`, and src/tu_0024EDC0.c keeps batch 146's rename around its
   includes (`#define func_002081F0 t24_func_002081F0_u16` ... `#undef`, then `(int id)`
   prototypes). No new types.h switch.
4. **The header `include/tu_0024EDC0.h`** (new; includes types.h): `typedef struct T24Class
   T24Class;` (the layout `struct T24Class {...}` stays in tu_0024EDC0.c) and
   `void *func_0024EB20(Obj70 *, T24Class *, void *)`, `void *func_0024EB50(Obj70 *, void
   *key, T24Class *, void *)`, `func_0024EC30(Obj70 *)`, `func_0024F1C0`, `int
   func_0024F210(Obj70 *, int)`, `int func_0024FA50`, `func_002504A0` / `4C0` / `4F0(Obj70 *)`,
   `func_00250690` (asm, parked), `func_00250850` / `8E0`, `func_00250970(Obj70 *, QVec *,
   Chara *, int)`, `func_00250BF0`, `func_00250D20(Obj70 *, f32)`, `func_00250DB0` / `E00` /
   `E60`, `func_00250F30` / `F60`. Users that dropped their copies: ObjAction.c (F30 / F60),
   Stage.c (F1C0, 0690), StgTexture.c (0BF0, 0970: it passed `&c->f90.x` as `float *`, now
   `&c->f90` - same code), tu_00196E60.c (five), tu_00300360.c (EC30, FA50, 04A0, 04C0),
   tu_00332E20.c (EB20 / EB50 - it had `int` returns and `void *cls`; its class tables are
   `u8 []`, so its 14 calls cast `(T24Class *)D_00399xxx` and 0x337D00 passes `(void *)a` as
   the key; also F210, 04F0, 0D20; its parked 0x3355B0 / 0x3372D0 got the same casts).
   `harness_all`: 76 units, bad 0; `check_parked`: 128 OK (MATCH 2), the same scores as
   before.
5. **Kept local** (a shared type moves a unit):
   - `func_0024F8B0` / `func_0024F9B0(u16 id, ...)` in tu_00300360.c and tu_00332E20.c: the
     definitions take `int id` (batch 146: their own callers 0x2500A0 / 0x250970 pass int ids
     unmasked); an `int` prototype in the callers moves tu_00300360 0x306F50 (99.5%) and
     tu_00332E20 0x3340F0 / 0x334DF0 (93.5% / 92.8%).
   - `func_0024F2C0(O33 *, int, u8 k)` in tu_00332E20.c: the definition has `int k`; `int`
     there moves 0x332D30 to 86.0% (batch 145's andi idiom needs the u8 parameter).
   - Not touched: Stage.c's `int func_003525B0(int)` vs `u8 *` elsewhere (owner asm, not this
     unit).

## Step 2: the parked functions

| function | best | runs (batch 147) | what was tried |
|---|---|---|---|
| 0x24F6B0 (0x110) | 92.6% (5 bad) | 3 (45 + 27 + 24 forms) | the E read through a volatile (one expression: the quotient is then computed first, same 5 bad), `m = 400.0f; m = (200 + E) / m;` (MWCC folds the constant; same), the cvt of E into m first, the attack as a two-definition local `a = (f32)A; a = a + 5.0f;` (gives the original's `add.s f1, f3, f1` operand order) - the quotient always lands in the dividend's `$f3`, the original's in the divisor's `$f2` |
| 0x250690 (0x1B4) | 46.8% (94 bad) | 1 (8 forms) | the unlink written with `next` (`t->list->head = next`), an `int r` tested twice, `(r = update()) != 0` - no change |

Observation for 0x250690: the matched sibling func_00250850 (same loops, no call result) uses
only `$v1` for its temporaries, so MWCC prefers `$v1` there by itself. In 0x250690 ours use
`$v0` / `$a0` / `$v1` where the original has `$v1` / `$a1` / `$a0` - a one-register shift, as if
`$v0` were held through the free / unlink block and at the entry. Both parked files carry
these notes in their headers.

## Step 3: tu_0027C110

| function | size | before | after | runs | how |
|---|---|---|---|---|---|
| 0x285670 | 0x2D0 | 76.9% parked | **89.0%** parked | 1 | batch 145's lead: x via `t27_cell` (int, `size == 1`), z via `c1lw` (u32, `1 == D_005C127F[0]`) |
| 0x280FB0 | 0x470 | asm | **MATCH** | 5 | see below |
| 0x27F780 | 0x560 | asm | **MATCH** | 3 | see below |
| 0x284FB0 | 0x6C0 | asm | **88.6%** parked | 8 | see below |
| 0x287030 | 0x5E0 | asm | not started | 0 | VU0 + mode init: budget |

**0x285670** (one run, as the queue allowed): the four arms of the two square selections are
apart and every block after them matches; left (20 bad): the original loads the size byte
once and the second selection reuses it. The header has the next lead (and 0x284FB0's
finding below is the most direct one: both selections reading the label `D_005C127F` in two
spellings shared one load there).

**0x280FB0** (the "salary" step, 5 cases): matched with
- `t27_trigw(u32 j)`, a copy of t27_trig with a `u32` parameter (the u8 one left an
  `andi 0xFF` after the shared b1 test);
- case 2 as `int m = func_002896A0(j); m += func_00289780(j); m += pl[j].f00;` (one
  expression hoisted the field address above the calls), clamped with T27_MAX / T27_MIN;
- case 3 `u8 n = (*(GameState *)&D_004DEAB0).chara[c].f28 + 1;` (the direct member folded
  0x28 into the `%lo`);
- store orders found by perms in three cases. New in the unit: T27Pl.f18 (0x2E60), externs
  D_005C1810 / D_005C1812, prototypes func_002896A0 / 89780 / 89270 / 89490 (int j) and
  func_0019F230(int c, int n, int x).

**0x27F780** (buy-square question: yes / no with 0x8000 / 0x2000, 0x40 confirms, 0x10
cancels; a2 != 0 = CPU: a 0x78-frame timer, at 60 func_0033CF50 decides): matched in 3 runs:
the case-0 bits b4 / b3 set together through `t27_b43(int on)` (one `andi v1, v0, 1` of the
switch's constant 1), the message built with `func_00120C98(fmt, D_003964B0[0]);
func_00120820(buf, fmt, price); func_00120C98(D_005C1610, buf);` (`char fmt[0x100]` declared
before `u8 buf[0x100]`), and `D_005BE12C[0]++; D_005BE128[0] = 0x78;` in that order (the other
order was the only diff, 8 bad). New: extern `char *D_003964B0[]`, prototype
`int func_0033CF50(int j, int sq)`, the inline t27_b43.

**0x284FB0** (a message square's event: piece colour, camera on the square, the message for
0xB4 frames or button 0x40, then the lap bit / `square % 4 == money % 4` reward and the
CPU camera): 75.5% -> 88.6% in 8 runs (about 200 forms), parked in
`nonmatching/tu_0027C110/func_00284FB0.c` with everything that matched and what is left:
- `(u32)j` as the index of the f14 / fD reads stopped MWCC from CSE'ing the player's address
  into s0 across the SE call (the original recomputes it): 80.2% -> 82.5%;
- the size byte through `D_005C127F` in two spellings (u32 `1 == ..` for x, int `.. == 1` for
  z) shares one load like the original: 82.5% -> 85.6%;
- `(int)` casts on `% 4` (T27Pl.f00 is u32) and the case-1 store order: 88.6%;
- left: case 0 reads the square twice (written twice; read once = registers swapped, 83%),
  the `% 4` operand / load order, the tail's load schedule.

## New idioms

In guide §6, two new blocks before "Booleans, conditions, branches": "tu_0024EDC0, the
object-class helpers" (batch 146's twelve idioms, condensed, plus the func_002081F0 / 81D0
result) and "tu_0027C110's event steps, part 3" (the u32 pad-test inline, the call sum,
the cast view for `chara[c].f28`, the int-v two-bit inline, the counter / timer store
order, the `(u32)j` index against a cross-call CSE, one size-byte load through two
spellings of `D_005C127F`, `(int)` for `% 4` of a u32 field). Headers table: a row for
`include/tu_0024EDC0.h`.

## What remains

- tu_0024EDC0: 54 of 56 C; parked 0x24F6B0 (92.6%), 0x250690 (46.8%).
- tu_0027C110: 2 more C functions (0x280FB0, 0x27F780); parked 0x280520 (95.5%), 0x280960
  (95.3%), 0x284FB0 (88.6%, new), 0x285670 (89.0%); still asm: 0x287030 (0x5E0, VU0 +
  mode init: it needs D_005C1310 / D_005C1560 / D_005C1817-18 / func_00299BF0 /
  func_002E9140 / func_0033BE60 declarations), 0x281FD0 and the other large ones listed in
  the unit.

## For the next review

- 0x284FB0's single-size-load finding is a direct lead for 0x285670 and 0x280960 (both
  parked on "the original loads the size byte once"): x via a `u32` inline with
  `1 == D_005C127F[0]`, z via an `int` inline with `D_005C127F[0] == 1`.
- 0x284FB0's left colour swap (square / size byte) is the same kind as 0x285670's: one study
  could serve the three.
- 0x250690 (46.8%): the matched sibling 0x250850 uses only $v1 where ours shifts every
  register by one - a colouring study, not more forms.
- func_002081F0 / 81D0: `u16` stays in types.h; a unit-wide view (an `int` alias in a
  header) only if a later unit needs it too.
- Untouched: Stage.c's func_003525B0 prototype conflict (outside this item).
