# Batch 224 (harness only, study): `//%%perm` sweeps over parked register-numbering misses

## Summary

- **Four parked functions MATCH in the harness**, each as a fix file in `staging/fixes/`
  (nothing in the build changed):
  - tu_001B5390 **func_001B70C0** (0x510, parked 94.1%) - two declaration orders together;
  - tu_001F2180 **func_001F51C0** (0x2C0, parked 97.1%) - a declaration order, then one
    statement out of the for-init;
  - tu_003498E0 **func_0034A040** (0x660, parked 98.3%) - the order of two first definitions
    in the FIRST loop decides the colours of the SECOND loop (later webs);
  - tu_00250FD0 **func_00252270** (0x1D0, parked 94.0%; a scan member) - the "loop counter
    against a compiler pointer IV" class the brief calls open: the counter reused from the
    loop before (a later web).
- One lead without a match: tu_00348540 func_00348540 93.4% -> **94.3%** (`for (e = p, i = 0;
  ...)` in the first loop; the parked file is not touched - harness agent).
- No change: func_00268A00, func_0033D680, func_00327EA0, func_001BFC90, func_001A3FA0,
  func_00349C10 and the scan members func_002374F0, func_002C2AA0, func_001C2770,
  func_001E8BE0, func_00231C50. The func_00167AD0 miniature (4 compiles, 23 forms) found no
  form; what it shows is below.
- Every applied fix was checked on a scratch copy of its unit (`tools/apply_variant.py` +
  `mwcc_try.py --data`): tu_001B5390 40/40, tu_001F2180 48/48, tu_003498E0 2/2, tu_00250FD0
  26/26, data OK; the units' other parked files keep their scores (func_001BF3A0 91.0%,
  func_001F4A20 67.1%, func_00254090 79.0%, func_00254440 61.0%, func_00254940 98.0%,
  func_00254AB0 97.7%).
- Budget: 26 template runs (about 2 200 versions), 4 miniature compiles, 4 fix checks against
  the scratch copies, 4 against the live `src/` / `include/`, 10 whole-unit / parked checks.
  Scratch: `scratch_perm/` (git-ignored; the member files, units and `include/*.h` were copied
  there first and every run used `-I scratch_perm/inc`).

## Members

| # | unit / function | before | after | runs (versions) | what moved it |
|---|---|---|---|---|---|
| 1 | tu_001B5390 func_001B70C0 | 94.1% | **MATCH** | 2 (48 + 54) | fs's initialised declaration after c / code / rec (96.6%) AND `int u;` before `int v;` (MATCH) |
| 2 | tu_00268030 func_00268A00 | 63.5% | 63.5% | 2 (72 + 52) | nothing; only p / o assignment order changes the score (60.5%) |
| 3 | tu_001F2180 func_001F51C0 | 97.1% | **MATCH** | 4 (144 + 11 + 16 + 11) | i declared before v and r (99.4%, 2 bad); then `v = T1F2_UNIT;` as its own statement after the position copy, `for (i = 0; ...)` (MATCH) |
| 4 | tu_0033BE60 func_0033D680 | 98.7% | 98.7% | 1 (168) | nothing (two declaration parts 5 + 4, n / best order) |
| 5 | tu_00327170 func_00327EA0 | 98.4% | 98.4% | 1 (72) | nothing (rep / trig / i / l initialised and plain, the two assignments) |
| 6 | tu_001BF8E0 func_001BFC90 | 95.4% | 95.4% | 2 (240 + 72) | nothing (pointer / scalar declaration parts; branch statement orders, the e->fBC / e->fB8 / g order) |
| 7 | tu_00348540 func_00348540 | 93.4% | 94.3% (lead) | 2 (168 + 8) | `for (e = p, i = 0; ...)` in the first loop: the e / i pair right for every declaration order |
| 8 | tu_001A1EB0 func_001A3FA0 | 95.3% | 95.3% | 1 (96) | nothing (row / p, s / c / i / ok declarations; row before ok - the other order 77.9%) |
| 9 | tu_003498E0 func_0034A040 | 98.3% | **MATCH** | 1 (50) | first loop: `s = 0.0f;` before `ds = ...;`, `for (i = 0; ...)` (all five second-loop forms MATCH) |
| 10 | tu_003498E0 func_00349C10 | 97.4% | 97.4% | 1 (36) | nothing (cam / t / transpose blocks, the three tm.w stores) |
| 11 | tu_00167600 func_00167AD0 | 71.3% | - | 4 miniature compiles | no form; see "The func_00167AD0 miniature" |

### 1. func_001B70C0 (tu_001B5390): two parts that only work together

Template `scratch_perm/t70c0.c` / `t70c0b.c`. Run 1 (48 versions): the four initialised head
declarations `fs` (= `(T1B5FSt *)D_0047C0A0`), `c = cp`, `code = c->code`, `rec = c->rec` as a
`//%%perm` part, and the same four as plain declarations with the assignments permuted. Only
`c, code, rec, fs` (fs last) beat the parked 94.1%: 96.6% (13 bad; fs now right, u / v still
swapped). Run 2 (54 versions): with that order, the plain-declaration orders and the three
declarations `v, u, n` as a perm part - every order with **u before v** is MATCH (`u, v, n`,
`u, n, v`, `n, u, v`). Batch 207 had found v before u better - true only while fs comes first,
and batch 207's 720-version perm had all declarations plain (fs's initialiser was not in it).
The batch 209 twins (func_001BA1F0 / func_001B97C0: u32 u / v, `else return;`, an alpha local)
had nothing to carry over beyond their head order (c, e, code, rec, u, v; fs first there because
it is used many times).

### 3. func_001F51C0 (tu_001F2180): declaration order, then the init block's statement order

Run 1 (144 versions: `side, r, v, i` as a perm part x the three head blocks): every order with
**i declared before v and v before r** gives 99.4% (2 bad; side anywhere): r / i colours right.
Left: `daddu s2, zero, zero` (r = NULL) one slot before the `addiu s3` of the unit array (v's
init). Two runs of r = NULL placements (after the copy / after a.z / after m / in the for-init /
an initialiser, r declared first / last) moved nothing or broke the colours. Run 4 (11
placements of `v = T1F2_UNIT;` as a statement): after the position copy with r = NULL after a.z
(or after m) and `for (i = 0; ...)` - MATCH.

### 9. func_0034A040 (tu_003498E0): the first loop decides the second loop's colours

The miss was in the second loop (s / ds in f6 / f7, the original f7 / f6); the first loop
matched. Run 1 (50 versions: five head forms per loop x the place of `k = 150.0f`): the first
loop written `s = 0.0f; ds = 1.0f / (b->f1C - 1); for (i = 0; ...)` gives MATCH with **every**
second-loop form; nothing else does. In the second loop both are reused variables (later webs),
and later webs are numbered in the order of each variable's FIRST web (guide §6 "Register
numbering", rule 3): with s defined first in loop 1, s is numbered first in loop 2 too and takes
the higher register. The parked header's "declaration orders are exhausted" was right - the
lever is the definition order of the earlier loop.

### Scan member func_00252270 (tu_00250FD0): counter against a compiler IV

Template `scratch_perm/t2270.c`: the counter variable of each of the three inner loops (a[] /
b[] / c[]) as a dict part (k / n / m) x the declaration order of n, m, k - 162 versions. Every
version where the **a[] and b[] loops use the same counter** matches (54 of 54, whatever the c[]
loop uses and whatever the declaration order). The b[] loop's counter is then the second web of
that variable: a later web, numbered after the compiler's pointer IV, so it takes the lower
register (counter s4 / IV s5 as in the original). Batch 167's 468 versions had a separate
counter per loop. The fix file uses one k for all three loops.

### 7. func_00348540 (tu_00348540): one of three pairs (lead)

Run 1 (168: the outer declarations i / e / j / t x the inner block's q / f / n, and the first
loop's for-init order): `for (e = p, i = 0; ...)` gives 94.3% (13 bad) for the 12 declaration
orders that give 93.4% with `i = 0, e = p` - the original's "e = p before i = 0" pair is fixed.
Left: the 0xF4 divisor / &t (t6 / t5 swapped) and the packet loop's j / n (t3 / t6 swapped).
Run 2 (8): the second loop's counter as a reuse of i (a later web): worse (90.0%). The parked
file's header should take the 94.3% form when the real build next touches it.

## The func_00167AD0 miniature (member 11)

`scratch_perm/m1.c` .. `m4.c` (tools/od.sh + tools/od_regs.py): a function `k(Ch *o)` with
`atk = o->m.f30->f14` (a load), `m = &o->m` (param + constant, used at the top across two calls
and in the end block), five loop locals on0 / mi / i / w / on1 live across the calls of a loop.
Real function: original o s0, atk s1, m s2, on1 s3, w s4, i s5, mi s6, on0 s7 (m below the five
loop locals); ours m s7 above them.

- m1 (10 forms): m declared first / last, defined before / after atk, initialised, `const`,
  atk read through m, the top test through m, m passed once straight to a call, m defined after
  the top block, m as an int address - **m always takes the highest s-register but one** (s6,
  under o s8), i.e. above the loop locals: the parked "ours" reproduced, the original not.
- m2 (o also passed straight to calls, a copied parameter): o moves s8 -> s5, m still s7.
- m3 / m4 (13 forms): m from an inline, assigned in each arm, `o ? &o->m : 0`, a second
  definition before the loop or between the loop's set-up and the loop: m stays at the top
  (s6-s8). **Only a form where m is NOT live across the loop** (a second definition after the
  loop, or m used only at the top) gives its top web a low register (s1, above atk s0) - batch
  201's m_twice, with the loop's register left free.
- The miniature never puts o in s0 (the real function has o in s0 in both the original and
  ours): whatever makes the real o "coloured first" is missing here, and m's place probably
  depends on the same thing. A next miniature should start from a copy of the real function's
  head (cut down until o leaves s0), not from a model. The queue's phrase "gives it the lowest
  s-register" does not fit the original (m is s2, above o and atk) - the question is what
  numbers m after the five loop locals.

## Scan step

`grep -l -i "registers only\|s-register\|register pair\|swapped" nonmatching/*/*.c`: 56 files.
Six taken (register colouring is the whole residual, not already a member):

| unit / function | before | after | sweep |
|---|---|---|---|
| tu_00236970 func_002374F0 | 96.9% | 96.9% | 120 orders of the five head assignments (done, n, h, goal, d[0] = dir): all 96.9% |
| tu_002C2160 func_002C2AA0 | 96.1% | 96.1% | 48 orders of the loop block's declarations (img / ti / p / q x s / a): all 96.1% |
| tu_001BF8E0 func_001C2770 (`shape`) | 98.6% | 98.6% | 240 (kind / side / r / hp / n and c / st / v / p / k parts): max 98.6% |
| tu_00250FD0 func_00252270 | 94.0% | **MATCH** | 162 (counter per loop x declarations) - above |
| tu_001E2F60 func_001E8BE0 | 93.9% | 93.9% | 72 (k / u / v / j and cnt / bit / c / i parts; u / v named or passed straight in the second loop): max 93.9% |
| StatePreBattle func_00231C50 | 96.5% | 96.5% | 240 (gc / sel / i / j / n with the header's "ps as a later web" form): max 96.5% |

Not taken (another class by their headers): SceneCharaSel func_002AD970 (99.4%, branch shape),
SceneCharaSel func_002AABA0 (97.7%, now a reload / kept-value class), sc_ctrl func_00182810
(98.1%, scheduling), tu_0021DBE0 func_0021DBE0 (97.6%, a sign extension), tu_00327170
func_00329370 (96.9%, an alignment nop), RelayCamera func_00343800 / 0x343710 (96.6%, or-operand
order and CSE temps - guide: numbering does not reach temps), tu_00250FD0 func_00254940 /
func_00254AB0 (98.0% / 97.7%, scheduling / a temp register).

## What moved, what never moved

- **Two declaration parts at once** (func_001B70C0): fs's place among the initialised head
  declarations and the u / v order each gave nothing or a partial gain alone; their product
  (24 x 6) matched. When a perm part changes the score but does not match, sweep it jointly
  with the next part rather than one after the other.
- **Order of the first definitions** (func_0034A040, func_001F51C0): for reused variables the
  first web's place decides the colours of every later web, also in a later loop; a statement
  taken out of a for-init (or put in) moves the scheduling of an init block.
- **A later web beats a compiler IV** (func_00252270): one counter for two loops.
- **Never moved anything**: the declaration order of plain (uninitialised) locals in
  func_00268A00, func_002374F0, func_002C2AA0, func_001A3FA0, func_0033D680 (whole parts gave
  one score); a pointer `&o->m` live across a loop (miniature, 23 forms).

## New idioms (for guide §6 "Register numbering", at the promotion of the fix files)

1. *Later webs in a later loop* (func_0034A040): two variables reused in a second loop (s, ds)
   take their colours from the order of their FIRST definitions in the first loop - to swap
   them in loop 2, swap their definitions in loop 1 (`s = 0.0f; ds = ...; for (i = 0; ...)`).
2. *A counter against a compiler-made pointer IV* (func_00252270): reuse an earlier loop's
   counter for the loop whose counter must take the lower register (its later web is numbered
   after the IV). The brief's §5 line "a loop counter against a compiler-made pointer IV -
   those are open" can go.
3. *Joint sweeps* (func_001B70C0): an initialised `T *fs = &GLOBAL;` declared after the other
   initialised declarations, together with the next part's order - sweep both parts in one
   product run.

## Fix files (check commands and results)

Each was checked against a scratch copy of its unit and `include/` (`-I scratch_perm/inc`) and
again against the live tree:

```
tools/dk.sh python3 tools/mwcc_try.py src/tu_001B5390.c --variants staging/fixes/tu_001B5390__func_001B70C0.c
  -> fix MATCH 0 bad comp 321 100.0%
tools/dk.sh python3 tools/mwcc_try.py src/tu_001F2180.c --variants staging/fixes/tu_001F2180__func_001F51C0.c
  -> fix MATCH 0 bad comp 175 100.0%
tools/dk.sh python3 tools/mwcc_try.py src/tu_003498E0.c --variants staging/fixes/tu_003498E0__func_0034A040.c
  -> fix MATCH 0 bad comp 408 100.0%
tools/dk.sh python3 tools/mwcc_try.py src/tu_00250FD0.c --variants staging/fixes/tu_00250FD0__func_00252270.c
  -> fix MATCH 0 bad comp 116 100.0%
```

Whole unit with the fix applied (scratch copies, `tools/apply_variant.py <copy> <fix> fix`, then
`mwcc_try.py <copy> --data`): 40/40, 48/48, 2/2, 26/26 match, data OK.

## For the next review

- Batch 223 (item 2) applies the four fix files (each header says how). tu_003498E0's fix
  brings T349Mat, the two `.rodata` externs D_003996F0 / D_00399700 and T34A_MAX0 into the
  unit (its header comment's "Data:" lines change; the parked func_00349C10 is a standalone
  file with its own T349Mat - drop that copy when it becomes a --variants file against the
  unit). func_0034A040's fix file is a --variants file against the unit, unlike its parked
  standalone file.
- func_00348540's parked header: 94.3% with `for (e = p, i = 0; ...)` (real build only).
- The brief's §5 "loop counter against a compiler-made pointer IV - those are open" is
  answered by func_00252270 (idiom 2); worth one line in the brief / guide.
- Yield: 4 of 17 swept functions matched (two at the first sweep, two after a second one);
  three of the four were orders of definitions, not of declarations. A next study of this
  kind could sweep "first definitions in an earlier loop / for-init vs statement" across the
  register-only parked list.
