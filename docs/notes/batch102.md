# Batch 102: study - how MWCC numbers compiler values (harness-only)

## Summary

- 2 MATCH fix files (0x90 + 0x3B0 bytes), both for functions parked for a long time:
  `staging/fixes/ModelSugo6__func_002E64B0.c` (94.4% since batch 41) and
  `staging/fixes/MovieTelop__func_001F0E30.c` (96.2% since batch 42, found by the step-3 scan).
- The numbering rules are now known well enough to predict most register swaps between two
  values (sections A-E below). The headline: **batch 96's "declaration order" rule only holds
  for a local that is copied somewhere (passed directly as a call argument, or returned). Every
  other local is numbered at its first definition in code order, and a copied local ranks
  before a non-copied one whatever the declarations say.** An unnamed CSE value is numbered at
  its first occurrence in evaluation order (right operand first, call arguments right to
  left), unless its last use is a call argument. A named local ranks before an unnamed value
  (this solved MovieTelop's prologue).
- Members of the queue list: 1 MATCH (ModelSugo6 0x2E64B0); the rest unchanged, each with the
  reason written down below (one needs static callees first, one is a data / extern problem,
  the others are not a numbering question or did not move).

Numbering words used below (guide §6, batch 84 / 96): values are numbered, then coloured from
the highest number down, each taking the lowest free register. So a value numbered EARLIER is
coloured LATER and ends in the HIGHER register (s1 rather than s0, t3 rather than t1).

## Step 1: miniatures (scratch_temps/m01.c .. m20.c, `tools/od.sh` + `tools/od_regs.py`)

All miniatures are scratch (git-ignored, not published); the tables below give every source
form that decides something. Each form keeps two values alive across a call `hh()`, so they go
in s0 / s1. "Higher" = the value that got s1.

### A. Unnamed CSE values (m01, m02, m03, m04, m06)

Two sums `x + w` / `y + h` of four parameters, computed before a call and used again after it.

| Form | Higher | Reading |
|---|---|---|
| e1 `q[0] = y+h; q[1] = x+w; hh(); q[2] = x+w; q[3] = y+h;` | y+h | first occurrence decides |
| e2 the two first stores swapped | x+w | |
| e3 / e4 e1 / e2 with the stores after the call swapped | as e1 / e2 | the later uses do not count |
| e11 `q[0] = (y+h) \| (x+w);` first | x+w | right operand numbered first |
| e12 `(x+w) \| (y+h)` | y+h | |
| f5-f9 `(y+h) OP (x+w)` for + - & * << | x+w | right operand first for every binary operator |
| f16 / f17 `if ((y+h) < (x+w))` / reversed | x+w / y+h | compares too |
| f10-f15 u64 forms `((u64)(y+h) << 16) \| (u64)(x+w) [\| C]` | x+w | casts / a third term change nothing |
| e15 / e16 first use `g2(y+h, x+w)` / `g2(x+w, y+h)` | x+w / y+h | call arguments right to left |
| c1 / c2 first stores y,x / x,y, last use `g2(x+w, y+h)` | y+h / **y+h** | **a sum whose LAST use is a call argument takes that call's order** |
| c5 last use `g2(y+h, x+w)` | x+w | |
| c10 / c11 `g2(y+h, x+w); g2(x+w, y+h);` / reversed | y+h / x+w | the last call decides |
| c9 commutative operands of the first occurrence swapped (`h + y`) | as c1 | operand order inside a sum: nothing |
| c6 / c7 named `int a = x+w; int b = y+h;`, last use `g2(a, b)` | a / b | the declared-first local is higher (rule B: copied) |
| c8 `int a; int b; b = y+h; a = x+w;`, last use `g2(a, b)` | a | declaration order (rule B: copied) |
| c14 / c15 only x+w named (single or two definitions) | the named one | a named local ranks before an unnamed CSE value |

So an unnamed CSE value is numbered where its FIRST occurrence is evaluated: statements in
order, inside an expression the right operand of a binary operator first, call arguments right
to left. A CSE value whose last use is a call argument is numbered by that call instead
(arguments right to left: the leftmost argument is numbered last and gets the lowest register)
- probably the value is merged with the call's argument copy. More register pressure (m20,
the sums next to six other live values) did not change this order.

### B. Named locals: declaration order or definition order? (m04, m11, m17, m18, m19)

b is always DEFINED first (`b = ...; a = ...;`), and both declaration orders are compiled
(`int a, b;` / `int b, a;`).

| Form (both declaration orders) | Higher | Reading |
|---|---|---|
| k1-k8 / j1-j8 last uses `q[0] = a; q[1] = b;` for call results, pointer loads, gp globals, absolute SPR loads, parameter arithmetic, load + arithmetic, call result + arithmetic | b in all 16 | **definition order**; the declaration does not count |
| n1 / n2 used before the call too, last uses stores | b / b | definition order |
| p1 / p2 last use `g2(a + 1, b + 1)` | b / b | an argument EXPRESSION is not a copy: definition order |
| p3 / p4 last use `q[0] = a - b` | b / b | definition order |
| n3 / n4 last use `g2(a, b)` | a / b | **declaration order** (the declared-first one is higher) |
| n5 / n6 used before, last use `g2(a, b)` | a / b | declaration order |
| n9 / n10 parameter sums, `g2(a, b)` | a / b | declaration order |
| p9 / p10 `g2(a, b)` first, then stores | a / b | declaration order: the call does not have to be the last use |
| p5 / p6 `q[0] = b; g1(a);` | a / a | **only a is copied: a is higher in both** |
| p7 / p8 `q[0] = a; g1(b);` | b / b | only b is copied: b higher |
| p11 / p12 `q[0] = b; return a;` | a / a | a return counts as a copy |
| f1 / f2 `int a = g0(); int b = g0(); hh(); g2(a, b)` / `g2(b, a)` | a / a | copied locals: declaration order, not the call's argument order (unlike an unnamed value) |

The rule: a local that is COPIED somewhere (passed directly as a call argument, anywhere in the
function, or returned) is numbered with the real variables, in declaration order, before
everything else. Any other local is numbered at its first definition in code order, among the
compiler values. Batch 96's FIN loop passed its locals to `g3(x, y, z)`, so it saw declaration
order; batch 96's o3 / k-series "definition order" results were the non-copied case.

### C. Operand order of a commutative operator (m11)

`q[0] = a | b` gives `or rd, a, b` and `b | a` gives `or rd, b, a` for real variables, a real
variable and a load, `+`, `&`, `^` (o1-o16): the left operand is `rs`. Two plain global loads
(o5 / o6) keep the source order too (`A | B`: A loaded first, A in the higher register).
One exception found in RelayCamera 0x343800 (below): with a two-definition local in one
operand, MWCC put that operand first whatever the source order.

### D. A constant built for a float compare (m07, m08)

`lui v0; ori v1, v0` (the two halves of a float constant in different registers) comes from a
compare RETURNED AS A VALUE: `return 0.0017453294f > 3.1415927f - t;` (c.le.s; bc1f with
`li v0, 1` in the delay slot; `daddu v0, zero, zero`). Every preset form (`int r = 1; if (..)
r = 0; return r;`, the inline lt_eps, `if (..) return 0; return 1;`, `?:`, `!(..)`) gives
`lui v1; ori v1, v1` or `lui v0; ori v0, v0`. `return d < eps` gives c.lt.s / bc1t.
-> ModelSugo6 0x2E64B0 MATCH.

### E. A clamp assigned back to its own variable (m15, Stage 0x194F50's front)

`x0 = MAX(x0, ox);` (a ternary written back into x0) gives the result a NEW web, numbered
late and so coloured first (x0's later web in t0). Writing it into a separate variable
(`xa = MAX(xt, ox)`, w4) gives the same registers. The if-forms (`if (!(ox < x0)) x0 = ox;`,
w1 / w2 / y1) keep one web for x0 / z0 (coloured last, as in the original), but change the
branch shape (bne in place of beqz + b). Not applied to the member (no harness run left for it).

## Members (step 2)

| Member | Result | What was found |
|---|---|---|
| sc_ctrl 0x18B130 | not attempted | prerequisite: its callees func_0018ADD0 / 0x18AAF0 / 0x18AC90 must be static C above it first (same-unit static callees, batch 97's MiniMap lesson); not a numbering question yet |
| ModelSugo6 0x2E64B0 | **MATCH** | rule D: `return C > x;` for the last block; fix file below |
| Bullet 0x1B4B70 | unchanged | about 30 forms in miniature m10 (K&R, the parameter reused as int, an inline taking the pointer, early returns, switch): the byte is always in a0, the original wants it elsewhere; not a numbering effect found here |
| StgTexture 0x1FCB90 | unchanged | about 30 forms in miniature m09: the index is always in a0, same as Bullet |
| tu_00332E20 0x335220 | 94.0% unchanged | q (a call result that is not copied, so numbered at its definition = after call 2) is always coloured first (s0); the original needs k (s0) and o (s1) coloured before q (s2). Tried: declaration orders, k as a later web of a, o as a later web of w / p, the parameters through inlines fin1 / fin2, a helper inline t33_mid. Rule B says k / o would have to be defined after q, or q copied - the code order does not allow either |
| RelayCamera 0x343800 | 92.1% unchanged (8 bad) | base 8; Sony SCE_GS macros 23; named sums 22-28; `sce_pin` (Sony's x-first macro, the y terms through a two-definition local `gy = y; gy = GS_Y(gy);` / `gy = y + h; gy = GS_Y(gy);`) 10 bad: the s6 / s7 sums come out right, but p[5]'s `or` takes the gy operand first (rule C's exception); `sce_yv` 19. The sums still sit above the parameters (s6 / s7), which the miniatures do not predict |
| Stage 0x194F50 | miniature only | rule E above |
| StatePreBattle 0x233120 | unchanged | baseline only (19 bad), no rule of this batch applied |
| StateShop 0x2E3720 | not a numbering problem | the harness reports `inconsistent: D_005C5430, D_00378680`: the original reaches n628 through its own symbol D_005C5A58, one lui per base - an extern / structure problem |

## Step 3: scan (tools/scan_parked.py + tools/scan_regonly.py, one run each)

Register-only parked functions it listed (bad count): RelayCamera 0x343710 (2; same class as
0x343800: the `or` operands and the x / y chain schedule are tied, batch 79), tu_00151020
0x152B30 (5), StatePreBattle 0x231C50 (10), tu_00151020 0x159190 (11; the constant 1 is in a3
and the base in v1 in the original; miniature m16 did not reproduce it), StatePostBattle
0x22BD20 (19), im_manager 0x223EB0 (20), ModelSugo6 0x2E67E0 (26). With lui / ori lines also:
**MovieTelop 0x1F0E30 (11)** - tried, MATCH:

- The prologue (D_00582DD8 value and the D_0039C5EC base in t3 / t1 swapped; batch 42 had
  tried a named base, operand orders and declaration orders): `int off = D_00582DD8[0];`
  declared first, used as `D_0039C5EC + (off & ~3)` and written back as
  `D_00582DD8[0] = off + 8;`. A named local ranks before the unnamed CSE value of the base
  load (table A, c14 / c15), so off goes up to t3. Naming the base as well (`u8 *base`) brings
  the swap back: both are then named and non-copied, numbered at their definitions. 7 bad -> 0.
- The `cnt[0] = cnt[1] = 0` pair (`lui v0; sb DC0; lui v0; sb DC1` in the original, ours
  interleaved): `line = 0;` before the two stores in place of after them. 4 bad -> 0.
  A label between the stores, volatile stores and a loop over cnt[] did not help;
  `if (str) { DC0 = 0; }` gave 2 bad.

3 harness runs for it.

## Fix files

| File | Result | Check |
|---|---|---|
| staging/fixes/ModelSugo6__func_002E64B0.c | MATCH, 0x90 | `tools/dk.sh python3 tools/mwcc_try.py src/ModelSugo6.c --variants staging/fixes/ModelSugo6__func_002E64B0.c` -> `fix MATCH 0 bad comp 36 100.0%` (also as `static int`) |
| staging/fixes/MovieTelop__func_001F0E30.c | MATCH, 0x3B0 | `tools/dk.sh python3 tools/mwcc_try.py src/MovieTelop.c --variants staging/fixes/MovieTelop__func_001F0E30.c` -> `fix MATCH 0 bad comp 234 100.0%` |

Both checked against the committed units with a snapshot of include/ and with the live
include/. Apply with `tools/apply_variant.py ... fix --func-only` (each file's header says
what to add by hand: MovieTelop needs four externs D_00582DA0 / DA4 / DC0 / DC1).

## Suggested guide text (for item 103, next to "Register numbering: declaration order and later webs (batch 96)")

- *Which locals keep declaration order (batch 102)*: only a local that is copied - passed
  directly as a call argument (anywhere in the function) or returned - is numbered in
  declaration order with the real variables. Every other local (only stored, used in
  arithmetic, or passed inside an expression like `g(a + 1)`) is numbered at its first
  definition in code order. A copied local always ranks above a non-copied one (higher
  register), whatever the declarations. So to swap two non-copied locals, swap their
  DEFINITIONS; to swap two copied locals, swap their DECLARATIONS.
- *Unnamed CSE values (batch 102)*: numbered at their first occurrence in evaluation order -
  statements in order, the right operand of a binary operator before the left, call arguments
  right to left. Exception: a value whose last use is a direct call argument takes that call's
  order (leftmost argument = lowest register; the last such call decides). Operand order inside
  the CSE'd expression itself does not count. A named local ranks above every unnamed value:
  naming one of two swapped values (`int off = G[0]; ... G[0] = off + 8;`) moves it up
  (MovieTelop 0x1F0E30).
- *`lui v0; ori v1, v0` for a float constant (batch 102)*: the compare is returned as a value,
  `return C > x;` (ModelSugo6 0x2E64B0); preset-and-if forms give `lui v1; ori v1, v1`.
- *A clamp written back (`x = MAX(x, o)`) is a later web of x (coloured first)*; the if-form
  `if (!(o < x)) x = o;` keeps one web but changes the branch shape.

## For the next review

- Two fixes to apply (real-build lane): ModelSugo6 0x2E64B0 (make it `static`, then
  0x2E6690, which was BLOCKED on it, can be retried) and MovieTelop 0x1F0E30 (MovieTelop then
  15 of 16).
- sc_ctrl 0x18B130 needs its three callees as static C first (a real-build item).
- StateShop 0x2E3720 is an extern / data-label problem (D_005C5A58 / D_005C5430), not
  registers.
- RelayCamera 0x343710 / 0x343800: the `or` operand order is tied to the sums' colouring;
  rule C's exception (a two-definition operand goes first) is the new lead.
- tu_00332E20 0x335220 stays open: rule B explains it (q is numbered at its definition) but
  the code order cannot be changed.
- Scan leads not tried: tu_00151020 0x152B30 (5 bad), StatePreBattle 0x231C50 (10).
