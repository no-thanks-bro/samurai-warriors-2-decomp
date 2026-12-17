# Batch 232 (harness only, study): first definitions, loop forms and the counter against the IV

## Summary

- **Two parked functions MATCH in the harness**, each as a fix file in `staging/fixes/` (nothing
  in the build changed):
  - tu_001E2F60 **func_001E44D0** (0x260, parked 88.0%) - the "counter above the IV" case of
    batch 223, the queue's miniature (part 4): the two if-arms' instance pointers declared at the
    function head **before the counter**, the model pointer after it;
  - tu_0033BE60 **func_0033D680** (0x3C0, parked 98.7%) - the compare's operands: sq[i] in a local
    defined first, the f11[k] byte read through a volatile pointer (the brief's section 5 pin).
- One lead without a match: tu_00348540 **func_00348540** 94.3% -> **97.8%** (5 bad): the packet
  loop's locals q / f / n declared at the function head, n first and the outer counter j last.
  Left: the hoisted 0xF4 divisor and &t (t5 / t6), compiler temps.
- No change on 16 more members (table below). The coordinator's rule (B) lead (a signedness
  conversion on the index) was tried in the func_00168AD0 miniature: it removes the IV, and the
  original keeps one there - it does not fit that function.
- Budget: 27 template runs on real functions (about 3 300 versions), 5 miniature compiles
  (`tools/od.sh`, 30 forms), the fix checks below. Scratch: `scratch_defs/` (git-ignored; the
  member units, their parked files and `include/*.h` were copied there first and every run used
  `-I scratch_defs/inc`; the templates are `scratch_defs/t*.c`, the results `scratch_defs/r*.txt`,
  the miniatures `scratch_defs/m1.c` .. `m4.c`).

## Members

| # | unit / function | before | after | runs (versions) | parts swept / what moved it |
|---|---|---|---|---|---|
| 1 | tu_001E2F60 func_001E44D0 | 88.0% | **MATCH** | 1 (480) | the five declarations as a perm x e assigned / body-local x one or two instance variables: both arm pointers before i, md after i (20 of 20 MATCH) |
| 2 | tu_00167600 func_00168AD0 | 84.8% | 84.8% | 3 (240 + 240 + 120) | p0 / p1 hoisted before / after i (max 82.6%), e0 / e1 / sp / v hoisted with a / i (84.8%; i before a 81.4%), q / g / n / fl / i orders (all 84.8%), the loop init (no effect) |
| 3 | tu_0033BE60 func_0033D680 | 98.7% | **MATCH** | 1 (32) | loop inits of both loops x 8 compare forms: only the volatile pin matched (4 of 4 inits) |
| 4 | tu_00348540 func_00348540 | 94.3% | 97.8% (lead) | 3 (180 + 36 + 18) | the inner loop's q / f / n at the head with n first, j last (97.8%); the 0xF4 roll as its own statement, t block-local, a `QVec *tp = &t` pointer: no further change |
| 5 | tu_00327170 func_00327EA0 | 98.4% | 98.4% | 2 (20 + 7) | the f15 value as a local before / after the decrement, three decrement spellings, the 5 through a local, volatile reloads of the index: nothing |
| 6 | tu_001BF8E0 func_001BFC90 | 95.4% | 95.4% | 1 (18) | pos / f definition forms (else first, block-locals with a shared variable after, pos = &xz first, f = 0 first) x f u32 / int / u8: nothing above 95.4% |
| 7 | tu_001A1EB0 func_001A3FA0 | 95.3% | 95.3% | 1 (24) | row / ok definition order, the loop as for / statement init / doubled guard: 95.3% / 92.0% (guard) / 77.9% (ok first); a const row does not compile (t1a_find3 takes u8 *) |
| 8 | tu_0016E9E0 func_0016ED30 | 88.9% | 88.9% | 1 (128) | second loop init x counter i / j x q s t scope x the table through a const view x helper / plain body: 88.9% (helper), 61.6% (plain) everywhere |
| 9 | tu_0027B5C0 func_0027BC30 | 92.0% | 92.0% | 1 (48) | the inline body written out, the 24 orders of q / d / a / b first definitions x d void * / u16 *: max 92.0% |
| 10 | tu_00268030 func_00268A00 | 63.5% | 63.5% | 1 (8) | the header's leads: r const / plain / defined after the f0 test / a second definition, x the p / o order: max 63.5% |
| scan | tu_001E2F60 func_001E7040 | 84.7% | 84.7% | 2 (240 + 96) | i / nb / jj / j / type declarations x e2_valid / E2_VALID (84.7% / 82.9%); the head's m / b, t, h / p, i = 0 first definitions x four loop-init forms (max 84.7%) |
| scan | tu_00147B30 func_0014DBB0 | 81.2% | 81.2% | 2 (720; one template fix) | i / w / cnt / type / j at the head (120) x the n / q / cnt extraction order (6): only the extraction order moves (81.2 / 78.6 / 70.5%) |
| scan | tu_002C2160 func_002CBBD0 | 99.9% | 99.9% | 1 (7) | the last loop: volatile pin of the first tgt load, statement init, a record pointer, do-while, the index first: 99.9% (do-while 99.6%) |
| scan | ScenePreBattle func_002D9EA0 | 92.3% | 92.3% | 1 (120) | the tail block's five first definitions (bool, record pointer, done store, copy, `cur == sel`) as a perm: max 92.3% |
| scan | tu_001E2F60 func_001E4730 | 95.9% | 95.9% | 1 (16) | an int / u32 copy of k (head / in the if) x j u8 / int x the loop init: max 95.9% (u8 j; int j 91.9%) |
| 224 scan | tu_001BF8E0 func_001C2770 | 99.1% | 99.1% | 1 (240) | kind / side / n / e / t at the head (e and t hoisted): all 97.0% (t hoisted costs 1.6 points; declarations nothing) |
| 224 scan | tu_002C2160 func_002C2AA0 | 96.1% | 96.1% | 1 (120) | the loop locals img / ti / p / q hoisted with i: 96.1% / 86.6%, img / ti stay swapped |
| 224 scan | tu_001E2F60 func_001E8BE0 | 93.9% | 93.9% | 2 (122; one head fix) | the last loop's u / v as new locals at the head (120 orders with k / u / v) or in the block: 92.3%; the reuse 93.9% |
| 224 scan | tu_00236970 func_002374F0 | 96.9% | 96.9% | 1 (120) | mask / cur / e hoisted with goal / i: 96.9% / 94.1% |
| 224 scan | StatePreBattle func_00231C50 | 96.5% | - | 0 | not run: study 224 swept the header's lead form (240), and no block-local pointer is live across a call in its loops |

effect func_001D1740 was dropped from the scan (item 225 matched it).

### func_001E44D0: the arm pointers decide the counter / IV order

The parked form had `E2Mi *mi` / `ModelInst *mi` as block-locals of the two arms of the
`if (e->fC)` test. Ours: i s1, IV (i * 0x10) s3, e s2, md s0; the original: i s3, IV s1, e s0,
md s2, mi s4. Template `scratch_defs/t44d0.c`: the five declarations `u32 i; E2TEnt *e; Model
*md; E2Mi *mi; ModelInst *mi1;` as a `//%%perm` part (120) x e assigned in the body or a
body-local x the arms on two typed variables or on one shared `E2Mi *` (casts in the second
arm). **Every order with mi and mi1 both before i and md after i matches** (20 versions: e's
place free, e assigned or body-local) - but only with two typed variables; the shared variable
never matched. The fix file uses `E2Mi *mi; ModelInst *mi1; u32 i; E2TEnt *e; Model *md;`.

### func_0033D680: a pin, not a definition order

The own-square test `!t33_used(j, k) && sq[i] == SG_GAME->pl[j].f11[k]`: the original builds the
f11 address first (a0) and loads sq[i] into a1; ours the other way round. Plain operand orders,
nested ifs, the for-init / statement inits of both loops and `v = sq[i]; v = v - f11` stay at
98.7% / 97.5%. `if (!t33_used(j, k)) { int v = sq[i]; if (v == *(volatile u8
*)&SG_GAME->pl[j].f11[k]) return sq[i]; }` matches with every loop-init form: the value the
original keeps higher (sq[i], a1) defined first, the other chain pinned by the volatile read.

### func_00348540: the inner loop's locals at the head

Template `scratch_defs/t8540.c`, run 1 (180: the inner loop's q / f / n at the head as a perm
with j x six init forms, or as block-locals x six init forms). The lead form (97.8%, 5 bad, for
the init forms a-d):

```c
void func_00348540(T348Pt *p, T348Pkt *k) {
    int i;
    T348Pt *e;
    int n;          /* the inner loop's locals at the head, n first ... */
    T348Ent *q;
    T348Pt *f;
    int j;          /* ... and the outer counter last */
    QVec t;
    for (e = p, i = 0; i < 120; i++, e++) { ... as the parked file ... }
    for (j = 0; j < 2; j++) {
        q = k[j].e;
        f = p;
        for (n = 0; n < 120; n++, f++, q++) { ... }
    }
}
```

That fixes the packet loop's j / n pair (t3 / t6). Left: `addiu t6, zero, 0xF4` / `addiu t5, sp,
0` swapped (the divisor of `t348_rand() % 0xF4` and &t, both hoisted out of the first loop).
Runs 2 / 3 (36 + 18): the roll as a u32 / f32 statement, t declared in the loop body, i / e / t
orders, a `QVec *tp = &t` pointer defined at the head or in the loop: 97.8% at best (e declared
before i: 88.2%). The parked header should take the 97.8% form when the real build next touches
it (harness agent: the parked file is not edited).

## The miniatures (part 4)

`scratch_defs/m1.c` .. `m4.c` (`tools/od.sh` + `tools/od_regs.py -g`):

- m1 (8 forms, func_001E44D0's loop cut down: counter, `&t->p[i]`, calls): the plain form
  already gives the ORIGINAL's order (i above the IV, e s0). So the parked's reversal came from
  something the cut-down lacked.
- m2 (4 forms, growing it back): the tail store through the table inline keeps the original's
  order; **the two-arm body with a block-local instance pointer in each arm turns it round**
  (i s1 / IV s3, the parked colours) - with or without the tail store.
- m3 (8 forms of the two-arm body): one shared mi at the top before i gives i above the IV and e
  s0 (md / mi still off); none of the eight is the original. The real-function sweep then found
  the original (two typed arm pointers before i, md after i).
- m4 (8 + 2 forms, func_00168AD0's slot loop: the IV `o + i * 0x70` started as a copy of o):
  `int i` declared before `u8 a` gives the original's IV s0, a s1, i s2, o s3 - but in the real
  function i before a gives 81.4% (a moves to s0). The real function's reversal (i s0, IV s3) is
  not reproduced by the cut-down; its block-locals (p0 / p1 in the loop, e0 / e1 / sp / v
  before it) and the reused q / g did not move it (three runs). Rule (B) of the coordinator's
  lead (`&o->w[(u32)i]`, `u32 i` with `&o->w[(int)i]`): MWCC drops the IV and recomputes i *
  0x70 (`sll ... 4` chains) - the original keeps the IV, so it does not fit here.

## What moved, what never moved

- **Moved**: (1) block-local pointers of the loop body's if-arms, live across calls, declared at
  the function head before the counter (func_001E44D0 MATCH); (2) an inner loop's locals at the
  head, before the outer counter (func_00348540 94.3 -> 97.8%); (3) the brief's pin (func_0033D680
  MATCH); (4) in func_0014DBB0 / func_001E7040 only the extraction order of the loop's word
  fields moves the score (already known).
- **Never moved**: declaration orders of plain locals in loops without calls (func_001E7040,
  func_0014DBB0: 120 orders each, one score); loop-init spellings (`for (i = 0; ...)` against
  `i = 0; for (; ...)`) in every member where both were tried (func_00168AD0, func_001E7040,
  func_0033D680, func_001A3FA0, func_002CBBD0, func_001E4730, func_00348540 forms a-d); hoisted
  compiler temps (func_00348540's 0xF4 / &t, func_00327EA0's 5 / reloaded index); the counter
  reused or new in func_0016ED30 / func_001E8BE0.

## New idioms (for guide §6 "Register numbering", at the promotion of the fix files)

1. *Block-local pointers in a loop's if-arms push the counter below the IV* (func_001E44D0): a
   loop whose body has two arms, each with its own block-local pointer that lives across calls,
   gives the counter the LOWER register and the compiler's IV the higher one. Declare the arm
   pointers at the function head **before the counter** (one typed variable per arm; one shared
   variable did not match) and the other body values after it. This is the open class of batch
   223 ("the original has the counter in the HIGHER register"): one of its two members matched
   this way; func_00168AD0 (no arm-local of that kind decides it) stays open.
2. *An inner loop's locals at the head* (func_00348540): the inner loop's pointer / counter
   locals declared at the function head before the outer counter (n, q, f, j) fixed a j / n
   colour pair that block-locals and every for-init order left swapped.

## Fix files (check commands and results)

Each was checked against a scratch copy of its unit and `include/` (`-I scratch_defs/inc`), with
the fix applied to a copy of the unit (`tools/apply_variant.py <copy> <fix> fix`, then
`mwcc_try.py <copy> --data`), and again against the live `src/` and `include/` (unchanged since
the copy):

```
tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants staging/fixes/tu_001E2F60__func_001E44D0.c
  -> fix MATCH 0 bad comp 150 100.0%
tools/dk.sh python3 tools/mwcc_try.py src/tu_0033BE60.c --variants staging/fixes/tu_0033BE60__func_0033D680.c
  -> fix MATCH 0 bad comp 239 100.0%
```

Whole unit with the fix applied: tu_001E2F60 62/62 MATCH, data OK; tu_0033BE60 20/20 MATCH, data
OK. The units' other parked files keep their scores with the fix applied: tu_001E2F60
func_001E3290 94.7%, func_001E3580 84.4%, func_001E39D0 99.1%, func_001E4150 85.4%,
func_001E4370 79.8%, func_001E4730 95.9%, func_001E5D60 88.9%, func_001E7040 84.7%,
func_001E73A0 96.6%, func_001E8BE0 93.9%, func_001E9A80 85.2%; tu_0033BE60 func_0033DA40 88.5%
(the same as before).

## For the next review

- Batch 231 applies the two fix files (each header says how). func_001E44D0's fix keeps the
  parked file's two inlines (e2_mdl_ok, e2_ent2) above the function.
- func_00348540's parked header: the 97.8% form above (real build only).
- The brief's section 5 line on "a loop counter against a compiler-made pointer IV ... where it
  has the counter in the higher register (func_00168AD0, func_001E44D0) no form is known - park"
  is half answered: func_001E44D0 by idiom 1. func_00168AD0 stays open (three runs, its
  miniature does not reproduce the reversal).
- Yield: 2 matches and 1 lead of 19 members; the levers of the queue item's parts (1)-(6) moved
  nothing by themselves except where a block-local became a head declaration (idioms 1 / 2).
  A next study could scan the parked headers for loops whose body has block-local pointers
  live across calls (the shape of idiom 1) instead of for register-only residuals in general.
- The coordinator's rule (B) is for an original WITHOUT a pointer IV; both part-4 members have
  one in the original.
