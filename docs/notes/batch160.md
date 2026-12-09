# Batch 160 (harness only): tu_002F3C20 and tu_002F75C0 from scratch

## Summary

- **tu_002F3C20** (0x2F3C20-0x2F5C40, 21 functions) as `staging/tu_002F3C20.c`: **17 MATCH**
  (4752 bytes), 3 parked (func_002F3C20 81.6%, func_002F4000 22.8%, func_002F4DD0 = MATCH as
  soon as the other two are C), func_002F5690 (0x5B0, VU0) not started (session cap).
- **tu_002F75C0** (0x2F75C0-0x2F9D10, 21 functions) as `staging/tu_002F75C0.c`: the 9 smallest
  functions, **9 MATCH** (1808 bytes); the other 12 stay asm.
- Both files: `tools/verify.sh staging/<Unit>.c` PASS against the live include/
  (17/17 and 9/9). `tools/loop_guards.py --unit`: 0 guards in both units.
- Boundary: tu_002F3AD0 (4 functions between HorseModel.c and tu_002F3C20) looks like
  HorseModel.c's tail; the `.bss` row of tu_002F3C20 starts 0x40 * 255 bytes too late. See
  "Unit boundary". tu_002F75C0's end against tu_002F9D10 holds.

## Per function

tu_002F3C20 (runs = compile runs, a variants run counts once):

| addr | size | result | runs | what made it match |
|------|------|--------|------|--------------------|
| 0x2F3C20 | 0x3E0 | PARKED 81.6% | 12 | see Parked |
| 0x2F4000 | 0x2B0 | PARKED 22.8% | 7 | see Parked |
| 0x2F42B0 | 0xC0 | MATCH | 3 | `static`; both matrix destinations and the end pointer before the copies: `m = (QVec *)p; q = m + 4; vu0CopyMatrix(m, ..+0x100); p = (u32 *)(q + 4); vu0CopyMatrix(q, ..+0xC0);` |
| 0x2F4370 | 0x20 | MATCH | 1 | `static` packet tail |
| 0x2F4390 | 0x80 | MATCH | 2 | `static int`, `int r = 0x40` + while loop |
| 0x2F4410 | 0xB0 | MATCH | 2 | `static`; `if (D_0039C760 >= s->f59) D_0039C760 = s->f59;` |
| 0x2F44C0 | 0x310 | MATCH | 6 | slot pointer in a block (`{ T2F3Fx **e = &D_005E4B40[k]; fx = *e; if (fx == NULL) {...; *e = fx;} }`), a copy `n = fx` used by the tests and the final call, the flag argument in a local before the call (`fl = D_0038F840[k] \| 1`), the packet end pointer set before the SPR copy |
| 0x2F47D0 | 0xD0 | MATCH | 2 | `vu0CopyVector(&v, r->f04); v.y += r->f08; vu0Micro50(s->m, &v, &r->f30);` |
| 0x2F48A0 | 0xD0 | MATCH | 1 | same |
| 0x2F4970 | 0x180 | MATCH | 2 | the global re-read after the store (`D_005E4B40[k] = f(); if (D_005E4B40[k] != NULL && on) ...`) |
| 0x2F4AF0 | 0x2E0 | MATCH | 4 | declarations `fx` before `pos`; the camera matrix through a block-local `void *m` (set twice) |
| 0x2F4DD0 | 0x150 | PARKED (MATCH with C callees) | 3 | see Parked |
| 0x2F4F20 | 0x100 | MATCH | 5 | `vu0CopyVector(&r->f30, pos)`; free-slot scan `for (; D_0039C75C < 0xFF; D_0039C75C++) if (!D_005E0B80[D_0039C75C].f0C) break;`; statement order f1C, f10, f0D, `D_0039C220--`; the sign flip as `r->f08 = D_0038F810[k] ? -1.0f * y : y;` |
| 0x2F5020 | 0x90 | MATCH | 2 | `switch ((u8)mode)` |
| 0x2F50B0 | 0x1E0 | MATCH | 2 | `u32 id` (sltiu) |
| 0x2F5290 / 0x2F5310 / 0x2F5340 | 0x80 / 0x30 / 0x90 | MATCH | 1 each | |
| 0x2F53D0 | 0x190 | MATCH | 2 | `u32 n = D_0039C76C;` first, `for (s = D_005E4BE0, i = 0; ...)` |
| 0x2F5560 | 0x130 | MATCH | 2 | `for (s = D_005E4BE0, i = 0; ...)`, `u64 mask` |
| 0x2F5690 | 0x5B0 | asm | 0 | not started (VU0; plan below) |

tu_002F75C0:

| addr | size | result | runs | what made it match |
|------|------|--------|------|--------------------|
| 0x2F7A50 | 0xD0 | MATCH | 3 | the unit's routines take the target as a second argument: `func_002F7800(e, t)` (t is then born in a1) |
| 0x2F7D30 | 0x150 | MATCH | 4 | the leader's direction in a local before the loop, `u32 k` for the f7F step, `if (k > 1)` (gives `sltiu $at, k, 2; bnez $at`; `k >= 2` / `!(k < 2)` give `sltiu v1`) |
| 0x2F8110 | 0x110 | MATCH | 2 | `func_002F7E80(e, t)` |
| 0x2F8920 | 0x50 | MATCH | 1 | `static` |
| 0x2F97C0 | 0xE0 | MATCH | 1 | `static`, `(e, o)` |
| 0x2F98A0 | 0x120 | MATCH | 2 | `T2F7Bool has = e->f0C != NULL;`, `func_002F9430(e, t)` |
| 0x2F9B80 | 0x90 | MATCH | 1 | `static`; `e->f78 = (u8)(t2f7_rand() % 20 + 1);` |
| 0x2F9C10 | 0x40 | MATCH | 1 | `static` |
| 0x2F9C50 | 0xC0 | MATCH | 1 | |

## Parked (staging/nonmatching/tu_002F3C20/)

- **func_002F3C20** 81.6% (45 bad, 245/245) - colours of the hoisted float constants: the
  original gives 128.0 the second float register (f1), here it is coloured last (f9) and the
  rest move down by one. Everything integer is exact. Operand orders, inline / local forms of
  the colour expression and declaration orders change nothing; pragma sweep done.
- **func_002F4000** 14.1% plain, 22.8% with `#pragma dead_code off` - wrong structure: the
  original keeps the two x values in stack memory and stores all vertex constants from
  integer registers (-310 / -450 as `lui; dsll32; dsra32`, i.e. forwarded `lw`s of a
  memory-resident local array). Every array / QVec / pointer / volatile form here is promoted
  to float registers. Lead in the file header.
- **func_002F4DD0** MATCH (84/84) when func_002F3C20 and func_002F4000 are static C functions
  defined above it: both are leaves that never write v0, and the original keeps its loop
  temporaries out of v0 (guide: "v0 vs v1 for a short temp"). The parked file carries both
  drafts in its head and checks as MATCH. Promote the three together.

## func_002F5690 (not started) - the plan from the asm

p = SPR 0x158. If D_0039C768 || D_0039C764: p = func_002F42B0(p) (static, above). Then 64-bit
words 0x1000000000008004, 0xE, D_00368C00, 6, (0x80 << 32) | 0x48, 0x42,
`(u64)(u32)func_00100FB0() | 0x3A000000 | 1L << 32`, 0x4E, 0x5000D, 0x47. Loop over the 64
slots (entered with `b test` -> enum or u32 counter): t = D_005E0B80[s->f5C].f28[c] (stack);
skip when f50 and f54 are both NULL; vu0ApplyMatrix with D_0039C4C0 + 0x180 and the clip
test; t *= max(0, min(1, fog->f0 * (fog->fC - v.z))); func_001D2E10(0, &s->m[3]); words
0x10000001, 0, 0x11000000, 0x6C010008, r, r | 0x8000, 0, t-bits, 0x30000005, s, 0, 0.
f50: 4 x {0x30000014, &f50[k], 0, 0} then func_002F4370. f54: {0x10000003, 0, 0x11000000,
0x6C030013}, copies of *b, D_00377170, *a, then 5 x {w = {0, -3000, -500, 0}; vu0Micro70(&m,
SPR 0x70000000, 72 * k * PI / 180); vu0ApplyMatrix(&w, &m, &w); 0x10000001, 0, 0x11000000,
0x6C010016; vu0AddVector(p + 4, &w, &s->m[3]); 0x3000001A, &f54[k], 0, 0; func_002F4370}.
SPR 0x158 = p at the end. Callers: effect.c `func_002F5690(a, D_00364B80, D_00364B60,
D_00524F20)`.

## New idioms

- **A same-unit routine that keeps its argument register**: when the target pointer of a
  caller sits in a1 right up to a `jal` that only sets a0, the callee takes it as its second
  argument (`func_002F7800(e, t)`; check the callee's asm: `daddu s0, a1`). Three tu_002F75C0
  functions matched by this alone; with a one-argument prototype t is born one register up.
- **The constant stays first in a product when the other operand has one definition**:
  `y = -1.0f * y` (y a parameter that is reassigned) gives `mul.s f12, f12, f0` whatever the
  source order (guide: two-definition local first); `r->f08 = cond ? -1.0f * y : y` or a
  separate `h` keeps `mul.s f12, f0, f12`.
- **`if (k > 1)` on an unsigned counter** gives `sltiu $at, k, 2; bnez $at`; `k >= 2` and
  `!(k < 2)` give the same test in v1.
- **Two static leaf callees that never write v0** decide the v0 / v1 choice of a whole
  init function (func_002F4DD0): its temporaries avoid v0 only with both callees static C above.
- **Stage info through a record pointer and the mode through the GameState member**
  (`D_004DEAB0.f4310` after `stg_cur()`) - the known SceneStageSel / DistantView forms, needed
  again here.

## Promotion list

### staging/tu_002F3C20.c

- `config/units.csv`: `tu_002F3C20,c,0x2F3C20-0x2F5C40,,,` between `HorseModel` and
  `tu_002F5C40`. **No .rodata column**: `tools/rodata_range.py --staging` says the C functions
  use no .rodata; the tables D_0038F590 / 630 / 6D0 / 770 / 840 and D_0038F810 stay externs and
  the jump table jtbl_0038F8E0 belongs to the parked func_002F3C20.
- Asm in the unit: func_002F3C20, func_002F4000, func_002F4DD0 (parked), func_002F5690.
- Linkage: `static` func_002F42B0, func_002F4370, func_002F4390, func_002F4410 (and the parked
  func_002F3C20 / func_002F4000). func_002F44C0, 47D0, 48A0, 4970, 4AF0 have no outside callers
  either but match as globals (static not tried). Outside callers: effect.c (4DD0, 5290, 53D0,
  5560, 5690), StgTexture (4F20), tu_00300360 (5020, 50B0, 5340), tu_002081B0 / tu_00332E20
  (50B0), tu_0024EDC0 (5310, 5340).
- A header `include/tu_002F3C20.h` for the callers: `int func_002F4F20(int k, QVec *pos, QVec
  *dir, f32 y); void func_002F5020(u32 k, int mode); void func_002F50B0(u32 id, int mode, f32
  t); void func_002F5290(u32 id); int func_002F5310(int k); void func_002F5340(u32 k); void
  func_002F53D0(void); void func_002F5560(int c, void *b); void func_002F4DD0(void); void
  func_002F5690(int a, void *b, void *c, void *d);`. Conflicts: tu_00300360.c / tu_00332E20.c
  declare `func_002F50B0(int id, ...)` (the definition needs `u32`: sltiu); effect.c declares
  `func_002F5560(int a, void *b)` (the staging file takes `T2F3Fog *`; keep `void *` in the
  header and cast inside, or a pointer prototype - same code).
- The staging file declares `void func_002EAB30(u32 obj, int se);` itself because
  `include/tu_002E9440.h` is batch 155's (untracked when this ran); use the header after its
  promotion.
- Data: everything stays extern (.bss D_005E0B80, D_005E4B40, D_005E4BE0, D_005E63E0,
  D_005E68E0; .sdata D_0039C220 / 224; .sbss D_0039C75C..76C).

### staging/tu_002F75C0.c

- `config/units.csv`: `tu_002F75C0,c,0x2F75C0-0x2F9D10,,,` after `tu_002F5C40`. No .rodata
  (rodata_range: none), no data of its own.
- Asm in the unit: 12 functions (0x2F75C0, 7800, 7B20, 7E80, 8220 VU0, 8690, 8970, 8B30 VU0,
  8FC0, 9270, 9430, 99C0).
- Linkage: `static` func_002F8920 (asm callers 8970 / 9270 in the unit - the local symbol
  relocates, guide), 97C0, 9B80, 9C10 (forward `static` declaration at the top; 7A50 / 8110 /
  98A0 call it before its definition). Globals: 7A50, 8110, 98A0, 9C50 (tu_0020ABD0.c's
  func_0020C590), 7D30 (callers not checked: users.py timed out while batch 155 ran configure).
- Prototypes for the asm routines of the unit: `func_002F7800(T2F7E *e, T2F7E *t)`,
  `func_002F7E80(e, t)`, `func_002F9430(e, t)`, `f32 func_002F7B20(T2F7E *e)`.
- Types: `T2F7E` is tu_0020ABD0.c's T20AE layout (only the fields used); `func_00240E20` is
  declared on `T2F7E *` here, staging/tu_00240CE0.c defines it on its `T240E *` (same record).
  tu_0020ABD0.c's local prototypes of 7A50 / 8110 / 98A0 / 9C50 take `T20AE *`.

## Unit boundary

- **tu_002F3AD0 (0x2F3AD0-0x2F3C20, 4 functions) looks like HorseModel.c's tail**:
  func_002F3B40 uses HorseModel's .bss D_005E0AE0 (also used by HorseModel's func_002F3750 /
  func_002F38A0), and func_002F3B80 calls HorseModel's func_002F3990. tu_002F3C20 itself starts
  at 0x2F3C20 (its first function builds its own .bss D_005E68E0). Suggested: HorseModel.c's
  text row 0x2F3750-0x2F3C20 (decide with HorseModel's owner; the row is in the build).
- **The .bss row of tu_002F3C20 should start at 0x5E0B80**, not 0x5E4B40: D_005E0B80
  (255 x 0x40 = 0x5E0B80-0x5E4B40, the effect records) is this unit's, but the file map gives
  0x5D3010-0x5E4B40 to HorseModel.c. Corrected rows: HorseModel.c .bss 0x5D3010-0x5E0B80,
  tu_002F3C20 .bss 0x5E0B80-0x5E7100. tu_002AF810's func_002AF950 also touches D_005E0B80
  (not checked). Nothing in the C depends on it (all data extern).
- tu_002F75C0's end: tu_002F9D10 starts with a UI routine (func_002F9D10, called by
  PartsSugo6.c / StateConfig.c / StateTreasures.c) - the row holds. Its start follows
  tu_002F5C40 (one file, batch 158).

## What remains

- tu_002F3C20: func_002F5690 (VU0, plan above); the three parked ones (func_002F4000 needs the
  memory-local lead first).
- tu_002F75C0: 12 functions, suggested next: 8970 / 9270 / 99C0 (0x1C0 each; 8970 / 9270
  call the static func_002F8920), then 7800 / 75C0 / 7B20 / 7E80 / 8690 / 8FC0 / 9430, the VU0
  pair 8220 / 8B30 last.

## For the next review

- Boundary (above): HorseModel.c's text row and the .bss split need a main-session decision.
- users.py / funcasm.py fail or hang while a real-build agent runs configure (asm/ is being
  rewritten); a harness agent hit it once here (retry after a minute worked).
