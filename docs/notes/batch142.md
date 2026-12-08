# Batch 142 — tu_00332E20 in staging (harness-only)

Summary: `staging/tu_00332E20.c` holds the whole unit tu_00332E20 (0x332E20-0x337D30, 56
functions): **44 of 44 C functions MATCH** in the harness (`--data` clean, live `include/`) —
src's 6 plus **38 new (0x1688 bytes)**: the 35 small functions and three of the six templates
(0x332F90 0x380, 0x334DF0 0x3B0, 0x336F40 0x390). **3 parked** in
`staging/nonmatching/tu_00332E20/`: 0x3355B0 96.9%, 0x3376F0 97.9%, 0x3379F0 97.9%. The two
parked functions of src (0x335220, 0x335830, in `nonmatching/`) are untouched. Still asm: the
seven of 0x418-0x880.

Check: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_00332E20.c --data`; a parked one:
`tools/dk.sh python3 tools/mwcc_try.py staging/tu_00332E20.c --variants staging/nonmatching/tu_00332E20/func_003376F0.c`.

## Functions

Runs = harness compiles of the function (a `--variants` run with many versions counts once;
the small ones were compiled together with the whole file, so their counts are approximate).

| address | size | runs | what made it match |
|---|---|---|---|
| 0x332E20 | 0x50 | 2 | `return p->f04 >= e->f40.z;` (the `li 1; bc1f; li 0` select), `e = &D_0036E650.e[(u8)(p->f0D - 1)]` |
| 0x332F90 | 0x380 | 4 | `tb = &D_0036E650` assigned after the first call; `cur = &tb->e[p->f0D - 1]` before the angle math; k written with the inlines inside the expression (`1.0f + e->f40.y * vu0Micro00(a) * vu0Sqrt(..)`, no locals - fixes the madd operand order); `T33Vec *s = &r[1]; vu0SubVector(&d, s, r);` (the address of r[1] before &d) |
| 0x333310 | 0x1A8 | 1 | first compile: `u8 k = func_0024F210(o, i); if (k != 3)`, the f5A / count loop as written |
| 0x333560 | 0x40 | 2 | free-list init: `p = D; n = 0x80; head = p; while (--n) { p->next = p + 1; p = p + 1; } p->next = NULL;` |
| 0x3335A0 | 0x74 | 2 | allocation with `else p = NULL` |
| 0x333620 | 0x14 | 1 | free |
| 0x333640 | 0xD4 | 2 | T33Phys on the stack, `if (!(p->f8 < m->f4)) return 1;` |
| 0x333720 | 0x94 | 3 | `if (!(t <= 0.0f))`; func_002065B0's id parameter u16 (load order lhu / lw) |
| 0x333910 | 0x40 | 1 | init form above |
| 0x3340D0 | 0x14 | 1 | free |
| 0x334510 | 0x40 | 1 | init form above |
| 0x334DD0 | 0x14 | 1 | free |
| 0x334DF0 | 0x3B0 | 5 | `O33 *o = w->f14;` before `p = w->f10` (s1 / s0), `u32 i` declared before `u16 *e`, `int n`, func_002081D0's parameter u16 (no andi for `u16 id` in either arm), `vu0MulMatrix(p, &m, &u)`, `vu0InnerProduct` into a local first (as an argument it is a call: "inconsistent: vu0InnerProduct"), the box record as a typed `h` and `ax = p->fB4; c.pos = ..; c.box = &h->lo;` |
| 0x3351A0 | 0x4C | 2 | the double-test allocation |
| 0x3351F0 | 0x24 | 1 | free |
| 0x335370 | 0x1FC | 4 | `u8 *cam = D_0039C4C0; u8 *pos = (u8 *)o + 0x40;` before the angle wrap (keeps their loads early), min.s / max.s inline asm |
| 0x335570 / 0x335590 | 0x14 | 1 | `|= 7` / `&= ~7` |
| 0x335A40 | 0xC | 1 | |
| 0x335E90 | 0x48 | 2 | `O33 *o` declared before `T33Cam *c` |
| 0x335EE0 | 0x40 | 1 | init form above |
| 0x335F20 | 0x44 | 2 | memcpy of 8 bytes into `&p->lim` |
| 0x335F70 / 0x335F90 | 0x14 / 0x4C | 1 | |
| 0x336700 0x336730 0x336760 0x336790 0x3367F0 | 0x28 each | 2 | one macro `T33_START(name, block)`; the last parameter u16 (and func_00335FE0's) |
| 0x336820 / 0x336860 | 0x3C | 1 | forwarding + `func_0024EB20(o, D_00399160, D_00399300 / D_00399308)` |
| 0x336D60 | 0x50 | 2 | `u8 *f = &o->f69; *f &= ~1; if (!func_0024EB20(..)) *f |= 1;` |
| 0x336DB0 | 0x2C | 1 | `int t[2]` |
| 0x336DE0 | 0x78 | 2 | `b == NULL ? (u8 *)0x700000C0 : b + 0x90` (the bnez layout) |
| 0x336E60 | 0xAC | 3 | `u16 k = func_002081D0(id);` local + u16 last parameter of func_00336700 |
| 0x336F10 | 0x24 | 1 | |
| 0x336F40 | 0x390 | 2 | `int n = h->f4` against `u32 i` (a u16 n is re-masked: andi + 2 more), the LCG as `static inline u32 t33_rand(void)` (SPR 0x15C), `2000.0f + 1600.0f * (f32)t33_rand() / 65535.0f`, the T33A50 copy declared first (stack 0xF8 / 0xE0 / 0xA0) |
| 0x337D00 | 0x28 | 1 | `int t = b; func_0024EB50(o, a, D_00399000, &t);` |

## Parked

| function | best | diff class |
|---|---|---|
| 0x3355B0 (0x280) | 96.9% (5 bad) | FPR colouring: the distance and its fabs in f1 / f0 (original f0 / f1); 8 runs + pragma sweep |
| 0x3376F0 (0x300) | 97.9% (5 bad) | first argument: original `lhu v0, 0x54(a0); jal; daddu a0, v0`, ours `lhu a0` in the delay slot; 7 runs + sweep |
| 0x3379F0 (0x310) | 97.9% (4 bad) | the same first-argument copy, plus the loop-exit alignment nop it shifts; 2 runs + sweep |

The 0x3376F0 / 0x3379F0 shape (a load into v0 before a `jal` and the copy into a0 in the delay
slot) appears nowhere else in `asm/` (searched all matchings and nonmatchings). Tried: u16 / int /
u32 locals, `& 0xFFFF`, inlines returning the id or wrapping the call, a copy of `o`, a `void *`
parameter, a K&R definition, an unprototyped call through a cast (gives `jalr`), every pragma.
Everything else in both functions is exact, so a fix for this one line matches both.

## New idioms

- **A float expression with two inlines (`vu0Micro00`, `vu0Sqrt`) written inline** in the
  expression, not through locals, gives the original's `madd.s f0, f0, f3` operand order
  (locals gave `f3, f0`; reordering the source operands changed nothing) - 0x332F90.
- **The address of `r[1]` computed before `&d`**: `T33Vec *s = &r[1]; vu0SubVector(&d, s, r);`
  (`&r[1]`, `r + 1`, a cast, `&r[0]` all gave the `&d` address first) - 0x332F90.
- **Register order of three float temps follows statement order, the first statement gets the
  highest FPR**: 0x3376F0 matched its block only as `a.y = ..; a.z = ..; a.x = ..;` (all six
  orders tried in one run).
- **A function-scope u16 id passed to a callee with an `int` parameter in one arm** gets an
  `andi` there when the id lives across a float branch; with a `u16` parameter none (0x334DF0).
- **`vu0InnerProduct` as an argument of another vu0 inline** is emitted as a call (the harness
  says "inconsistent: vu0InnerProduct"); give it a local first (as the guide says for vu0Sqrt).
- **vu0MulMatrix operand order**: the loop pointer is the third argument (`vu0MulMatrix(d, rows,
  loop)`), so `lqc2 vf4..vf7` from m and the loop over u is `vu0MulMatrix(p, &m, &u)`.
- The free-list init form (all four inits matched with it), the `b == NULL ? C : b + off` bnez
  layout, `x >= y` for `li 1; bc1f; li 0`, `u8 *f = &o->f69` for a field address kept in s0, and
  u16 prototype parameters fixing argument load order and a double mask (0x333720, 0x336E60).

## Promotion list

Merge into src the way batch 139 did for tu_0027C110 (promote.py refuses a src file that already
has C bodies): take `staging/tu_00332E20.c` as the new `src/tu_00332E20.c` (it contains src's six
functions unchanged in their code), or replace the placeholders in src by hand.

- **units.csv row**: unchanged, `tu_00332E20,c,0x332E20-0x337D30,,,`. `tools/rodata_range.py
  --staging` names 0x399154-0x39915C, but those floats are reached through src's existing
  `extern f32 D_00399150[]` (0x3358B0 / 0x335920), so no rodata range: every .rodata item of the
  unit (class tables 0x398FD0..0x399160, parameter blocks 0x399180..0x3992C0, D_00399300 /
  D_00399308, D_00399350, D_00399060, D_00399090, D_00398FD0) stays an extern. No new .data / .bss.
- **Linkage**: all global (the class tables reference every callback). func_00336700 has no
  caller but 0x336E60 and is in no table found - a `static` candidate, left global.
- **Changes to src's existing functions / types** (all six still MATCH): `T33Own.f10` is
  `void *`; `O33` = types.h's `Obj70`; `T33Ent.pad` became `f40` (T33Vec); `T33O` moved up with a
  typed `f10` (T33Tm, extended with f0C); the T33_START family / func_00335FE0 last parameter u16;
  `func_002065B0(T33Mat *, u16, T33Mat *, f32)`; `func_002081D0(u16)`; `#include "macros.h"`
  added (SPR).
- **Parked files**: `staging/nonmatching/tu_00332E20/func_003355B0.c`, `func_003376F0.c`,
  `func_003379F0.c` go to `nonmatching/tu_00332E20/` (their placeholders in the staging file say
  so); the existing `nonmatching/tu_00332E20/func_00335220.c` / `func_00335830.c` keep theirs.
- **Header candidates and type conflicts** (left local for now):
  - `func_002081D0`: `int (u16)` here, `int (int)` in tu_00300360.c (comment says "tu_00332E20.c's
    declaration") - with `u16` all of this unit matches; check tu_00300360's callers before a
    shared header (they pass `o->f54` directly, so u16 should be safe).
  - `func_002065B0`: `u16` id here, `int` in tu_00300360.c.
  - `T33Phys` = tu_00300360's `T305Phys` (0x130); func_003013E0 / 0x301510 / 0x301530 /
    0x301760 / 0x301A30 / 0x3008A0 / 0x300590 / 0x300980 / 0x300B40 / 0x3004E0 are tu_00300360's
    (its own types QVec / Vec / Mat there).
  - `func_001FAED0(T33Hit *, int)`: StgTexture.c defines it `(void *, int)`; the callers here keep
    a 0x40-byte record (types.h's `SecHit` is 0x30 - the frame needs 0x40).
  - `func_0024EB20` / `func_0024EB50` / `func_0024F210` / `func_0024F8B0` / `func_0024F9B0`
    (tu_0024E5C0, asm), `func_002084D0`, `func_002F50B0`, `func_002504F0`, `func_00250D20`,
    `func_001B3410`, `func_002106B0`.

## What remains

- asm: 0x333950 (0x778), 0x3340F0 (0x418), 0x334550 (0x880), 0x335A50 (0x434), 0x335FE0 (0x71C),
  0x3368A0 (0x4B8), 0x3372D0 (0x414).
- parked: 0x3355B0, 0x3376F0, 0x3379F0 (staging/nonmatching), 0x335220, 0x335830 (nonmatching).
- Suggested next group: first the merge (real build); then 0x3372D0 / 0x3340F0 / 0x335A50 (the
  ~0x420 ones), then 0x3368A0, 0x335FE0, 0x333950, 0x334550.

## For the next review

- The merge changes func_002081D0's parameter to u16 in this unit; tu_00300360.c declares it
  `int` with a comment pointing here - align the two when a header takes it.
- 0x3376F0 / 0x3379F0 share one unexplained instruction shape (load into v0, copy in the delay
  slot), unique in the game's asm; worth one look by someone with a fresh idea, both match at once.
