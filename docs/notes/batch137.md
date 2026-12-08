# Batch 137 — tu_00147B30's group B, tu_0023C8C0's large functions (real build)

## Summary

- **Step 1, tu_00147B30 group B (the six functions under 0x400):** 5 MATCH (0x1480E0,
  0x148B60, 0x14F4B0, 0x14E390, 0x14E750), 1 parked (0x14F880, 81.2%). The unit is now
  58 of 65 C; the whole unit matches (58/58 in the harness).
- **Step 2, tu_0023C8C0's large functions:** 0x23F910, 0x23DDD0, 0x23E200, 0x23EB00 MATCH
  (1 / 4 / 1 / 2 runs); the unit is 17 of 23 C (17/17 in the harness).

## Step 1: per function

| address | size | runs | result | what made it match |
|---|---|---|---|---|
| 0x1480E0 | 0x210 | 4 | MATCH | `t147_tbw(s16 w)` inline (the s16 parameter re-narrows `f0C`: `dsll32 16; dsra32 16`), `t147_log2(u32)` inline for both exponents, the BITBLTBUF pointer as `q = (u64 *)((o->f04 = (u32)o->f00 + 0x20) + 0x30);`, Sony's BITBLTBUF / TEX0 macros (T147_BITBLTBUF / T147_TEX0) |
| 0x148B60 | 0x260 | 2 | MATCH | `int i; T147Bone *e; T147Src *s; int *q;` in this order, the three pointers advanced at the end of the loop body; the parent as `*q == -1 ? NULL : &p->f1F0[*q]` |
| 0x14F4B0 | 0x270 | 2 | MATCH | the frame head as an inline `t147_head(p, alpha)` (also used by 0x14F880), its `u32 *q` declared after `cnt` |
| 0x14E390 | 0x3C0 | 3 | MATCH | `ea` / `eb` declared first and initialised to NULL, `acc` declared before `i` in the search loop, the call's arguments first evaluated into `w0, w1, v0, v1` in this order; the game's MIN / MAX spellings `1.0f > u ? u : 1.0f`, `0.0f > u ? 0.0f : u` |
| 0x14E750 | 0x370 | 6 | MATCH | four copies are `vu0CopyVector` (41% -> 72%); the five angle wraps are vu0.h's `wrap_h`, not `wrap_pi` (72% -> 98.6%); the blend as `t = wrap_h(e->v10.x - w.x); e->v10.x = w.x + t * s;` (madd operand order, 98.6% -> MATCH); the bones choice as an if/else inline `t147_bones` |
| 0x14F880 | 0x360 | 7 | parked 81.2% | see below |

Type facts found on the way (tu_00147B30.c's own views): T147Bone `f60` = the parent bone (NULL
for the root), T147Buf `f0` = time, `f4` = length of the blend, T147Res `f0C / f0E` = s16
width / height. `func_0014DDB0` got a prototype (`(T147Inst2 *, T147Anm *, int k, int flag,
f32 x, f32 u, f32 v0, f32 v1, f32 w0, f32 w1)`, from 0x14E390's calls). The unused helper
`t147_wrap` (ModelManager's wrap_pi form) was dropped: `wrap_h` from vu0.h is the right one.

## Step 2: per function (tu_0023C8C0)

| address | size | runs | result | what made it match |
|---|---|---|---|---|
| 0x23F910 | 0x3F0 | 1 | MATCH | as drafted: the 0x23E660 pad branch with `pad1_rep()` too, a number cursor (0..39, 0xFF = the tens field kept in D_0059AA76); `% 10` gives `div`, `/ 10` the multiply |
| 0x23DDD0 | 0x430 | 4 | MATCH | the materialised `(D_004E2F70[0] & 2) && D_0059AA84[p]` as an inline returning int (`t23_waiting`; the `&&` in the `if` or as `!= 0` forms branch directly); `*c > 2` for `slti at; bnez` (`*c >= 3` gave `slti v0`); the 0x800 arms joined, then `return 1` |
| 0x23E200 | 0x460 | 1 | MATCH | `switch (D_0059AA74[p] + 7)` (the cursor plus 7 is the item); `t23_quit()` inline for the three "mode 10, page 0xB" exits; the 0x800 test as `if (*c + 7 != 10) {...} else {quit}` |
| 0x23EB00 | 0x490 | 2 | MATCH | StatePreBattle.c func_00231540's code (the sibling) on this unit's team record D_0059A5E0; `#include "macros.h"` (see below); const pointers in the order o, t, s; the volatile kind read |

**The unit did not include macros.h.** Run 1 of 0x23EB00 had k and trig in s-registers and
one instruction more: `MIN(c, 11)` without macros.h is an implicitly declared function call
(MWCC accepts it without a word). Including macros.h fixed it at once; the unit's other
functions still match.

New in the unit: `T23Team` (the team record D_0059A5E0, StatePreBattle.c's SpbTeam layout with
Unit88 pointers) and `T23PlF` (D_0058DBA0's 0x290 records, bit 2 of 0x283), the externs
D_0059A5E0, D_0059AA60, D_0059AA74, D_0059AA76..79, D_003890B4, and the helpers `t23_waiting`
and `t23_quit`. ScenePreBattle.h (func_002CDBF0) and macros.h are included.

**Not applied: 0x23FD00 (0x4F0), 99.0% after 4 runs** — `nonmatching/tu_0023C8C0/func_0023FD00.c`
(a --variants file; it never left INCLUDE_ASM). The residual is one scheduling swap in the marks
loop's preheader (`lui %hi(D_0059AA72)` vs `addiu a1, zero, 1`); both optimizer pragmas tried
(opt_loop_invariants off 93.0%, opt_dead_assignments off no change). Its second half is
StatePreBattle.c func_002336A0's camera block, so it needs StatePreBattle.c's stage tables /
SpbF2 / SpbF12 / func_0034BE10 / func_0034BB30 declarations moved to types.h before it can go
into src (the file's header lists all of them).

**Not tried: 0x23C9A0, 0x240230, 0x2406E0** — each has a jump table (`jtbl_` in .rodata; the
unit has no .rodata of its own yet), so the unit's .rodata range must go to the C file first
(guide §5; batch 135's tu_00147B30 merge did the same for jtbl_00376D70). 0x240230 is the
page dispatcher (switch on D_0059AA50 over the page handlers, all C now except 0x23F3F0 and
0x23D6A0); 0x2406E0 is a GS packet draw. 0x240230 / 0x2406E0 are not siblings (same size
only). 0x23F3F0 (0x520, no jtbl) was not reached.

## Parked

- **0x14F880 (0x360) — 81.2%, registers only, inside the head inline** —
  `nonmatching/tu_00147B30/func_0014F880.c`. Everything from the dot product on matches. The
  original keeps the head's u8 `alpha` in the register of the `lbu` of `col[3]` (`andi t0, t0,
  0xFF`) with b = v1, addr = v0; ours gives alpha v1, b v0. 7 runs (~45 variants): b's place
  among the head's locals (no effect), u8 / u32 / int parameter (u32 / int drop the andi:
  81.7%, 212 insns), (u8) casts, col[3] through a local, the outer `m` declared last or assigned
  after the head (65%). **The 81.2% needs `static void func_0014F720`** (batch 80's static
  callee rule: F880 keeps t0 across the call); src has F720 global again while F880 is asm
  (an unused static function would vanish from the object), so the file scores 64.2% as it is.

## New idioms (also in guide §6, "tu_00147B30's group B")

- *A CSE'd narrow value is re-narrowed at its later use*: the bitfield `b1` read once gives
  `lb; dsll32 30; dsra32 31`; read twice (T147_MDL twice in one function, or the model and the
  bones choice) MWCC shares the value and adds `dsll32 24; dsra32 24` (s8). The same for an
  `s16` field passed to an inline with an `s16` parameter (`dsll32 16; dsra32 16`, 0x1480E0).
- *An adjacent `lq a2 / sq a2` is vu0CopyVector even in the middle of plain C*: 0x14E750's `r->b =
  e->v00`, `u = r->a`, `w = u` and 0x14F880's `v = *n`. A C struct copy uses other registers,
  and MWCC splits it into field moves when the fields are also read (vu0.h says so; check first).
- *A volatile asm between the products and the sum stops FP contraction*: 0x14F880's
  `a = n->x * pt->x; b = n->y * pt->y; c = n->z * pt->z; vu0CopyVector(&v, n); v.w = c + (a + b);`
  gives the original's three `mul.s` + two `add.s`. Every one-expression form (casts, locals,
  compound `+=`, struct temps, `#pragma fp_contract off`) kept `mula / madda / madd`.
- *`wrap_h` or `wrap_pi` in a loop: look at the arm ends.* `b J; add.s` with J right after the delay
  slot (no nop) is `wrap_h`, also inside loops (0x14E750); `wrap_pi` gives `b J; op; nop`.
- *madd operand order*: `t = wrap_h(d); x = w + t * s;` gives `madd.s f, t, s`; `w + wrap_h(d) * s`
  and `w + s * wrap_h(d)` both give `madd.s f, s, t`; `t *= s; x = w + t;` loses the fusion.
- *Static callee*: making func_0014F720 static (its only caller 0x14F880 comes after it) took
  F880 from 64% to 81% (t0 kept across the call), and F720 still matched as static.

## Lead for a parked function (not tried; not part of this item)

- **0x14DBB0 (78.6%)**: its residual is exactly an extra `dsll32 24; dsra32 24` after the b1
  extraction — the CSE'd-bitfield pattern above. Try reading `b1` a second time (T147_MDL(p)
  twice, or the model and the bones choice from the same `p->b1`).

## What remains in tu_0023C8C0

17 of 23 C. Asm: 0x23C9A0 0xD00 (jtbl), 0x23D6A0, 0x23F3F0 0x520, 0x23FD00 0x4F0 (99.0%,
see above), 0x240230 0x490 (jtbl), 0x2406E0 0x490 (jtbl).

## What remains in tu_00147B30

58 of 65 C. Asm: 0x148F30, 0x149B00, 0x14DDB0, 0x14EAC0 (the four over 0x400) and the three
parked 0x147B90 (45.1%), 0x14DBB0 (78.6%), 0x14F880 (81.2%).

## For the next review

- 0x14F880 is one register puzzle away: the head's alpha coalescing. When it is retried, make
  func_0014F720 static first.
- The b1 lead for 0x14DBB0 is cheap (one run).
- tu_0023C8C0: 0x23FD00 is 99.0% and waits only for the shared declarations (move them out of
  StatePreBattle.c into types.h, then one or two runs on the loop). Three of the six left need
  the unit's .rodata (jump tables) - one item for the .rodata split, then 0x240230 is easy
  (a switch over the page handlers). 0x23F3F0 (0x520) is the next plain one.
- A unit that does not include macros.h compiles MIN / MAX as implicit calls without a
  warning. Checked: no other C unit in src/ uses MIN( / MAX( without including macros.h.
