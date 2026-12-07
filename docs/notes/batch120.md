# Batch 120 (harness-only study): swapped register pairs - parameters coloured first

Queue item 120.

## Summary

- **tu_001DB650 0x1DD0D0 MATCH** (was 82.9%, 29 bad): the loop counter `i` (and the member
  pointer `t`) declared before `n` / `sum`. Fix file `staging/fixes/tu_001DB650__func_001DD0D0.c`.
- **The rule** (section "The rule"): MWCC's register allocator is a Chaitin-style
  simplify / select. It removes values from the interference graph in number order, but only a
  value whose current interference degree is under a limit; a value still over the limit when
  it is reached is **deferred** to a later pass, and every deferred value is **coloured before**
  the values removed in the first pass, so it gets the **lowest** free register - "against the
  numbering rule" of batches 96 / 102. A long-lived parameter in a busy function is the typical
  deferred value (parameters are reached first, with their full degree). A local **escapes**
  deferral when the low-degree values it overlaps (a loop counter, short temps) are numbered
  before it: they are removed first and its degree has dropped when it is reached.
- When a whole group of values that live across calls is over the limit (8+ in the miniatures),
  the allocator first pushes the **least-used** value(s) - those get the **highest** registers.
- Parameter properties do not matter by themselves (type, K&R, `register`, `const`, unused
  extra parameters, a local copy): only how many values the parameter overlaps. Conversions
  that end the parameter's own value early (a u8 / s16 parameter: its `andi` / sign extension)
  change it through that.
- Side result for the "parameter's spill slot" members (ObjAction 0x2B9B40, tu_00257480
  0x257A50): a spilled parameter is stored with its own width at the top of a 16-byte slot, a
  spilled non-parameter value with `sq` at +0; neither is the originals' `sw` at +0 (their
  parameter area sits 12 bytes lower - a slot-order question). Not solved.
- Other members: not moved (table "Members"). The operand-order members (0x309C20, 0x30A990,
  RelayCamera) are not a colour question (their registers are already the original's).
- Scan: 16 parked functions whose diff is only register names (section "Scan").

## Set-up

Scratch in `scratch_pair/` (git-ignored): `inc/` = `include/` at commit 7cf6de6, `src/` = the
seven member units at that commit, `nm/` = the parked files. Miniatures `scratch_pair/mA.c` ..
`mO.c` (each compiled with `tools/od.sh`; `scratch_pair/regs.sh FILE f1 f2 ...` = od.sh plus
one line per function with the instructions that name an s-register), and a self-contained
copy of 0x1DD0D0 (`scratch_pair/dd0.c`: its types, D_004E5BE0, tdb_power; the same 29 bad as
the parked file) for quick `--variants` runs:
`tools/dk.sh python3 tools/mwcc_try.py scratch_pair/dd0.c --variants scratch_pair/v.c`.
About 28 harness runs and 15 od.sh compiles.

## The rule

### Evidence

**1. A parameter is deferred once it overlaps enough values** (miniatures `mF`, `mH`, `mG`;
all values live across the calls of a loop, so all in s-registers). Base: `int x, y, z; for
(x = 0, y = 1, z = 2; x < 9; x++, y += 2, z += 3) g3(x, y, z);` then a use of the parameter n.

| after the loop | values n overlaps | n gets |
|---|---|---|
| `*n = x;` | x y z, loop test | s3 (numbered first: highest) |
| `*n = 5;` / `*n = y + z;` | + 1 temp | s3 |
| `*n = x + y + z;` / `*n = *n + 1;` / `n[1] = x + y + z;` | + 2 temps | **s0** (deferred) |
| `return x + y + z + *n;` / `g1(*n + 1);` (n dies first) | + 0-1 | s3 |
| loop test `x < n` (3 locals) / `x < n + 1` (2 locals) | 4 / 5 | s3 / s2 |
| loop test `x < n + 1` (3 locals) / `(u32)x < (u32)n` | 6 | **s0** |

The step is always between 5 and 6 overlapping values of this kind (with 2, 3 and 4 loop
locals). Values in t-registers need far more (0x1DD0D0 probe below: 12 extra temps were not
enough, 16 were).

**2. The parameter's properties do not matter** (miniature `mI`: every form on the two
threshold shapes `*n = x + y + z` (deferred) and `*n = y + z` (not)): `int *n`, K&R definition,
an `int` / `u8 *` parameter cast to the pointer, a copy `int *n = n0;` (declared first or last,
assigned by a statement), two unused parameters after it, `register`, `int *const n`, an `int`
or enum parameter used in arithmetic - all give the same two results. A `u8` / `short` parameter
is not deferred on the first shape: its `andi` / sign extension is done early, so the
parameter's own value dies before the temps. A struct by value goes to the stack.

**3. A local escapes deferral when its low-degree neighbours are numbered first** (0x1DD0D0).
The four values g, l (parameters) and n, sum (accumulators) all live across both
func_002484A0 calls. The original has n s3, sum s2, g s1, l s0: g / l deferred (coloured first),
n / sum not. Ours had g s3, l s2, n s1, sum s0 (the plain numbering order). A permutation of
the declarations n+sum / mode / i / t / ok (120 orders, `scratch_pair/t_dd0_8.c`): **exactly the
60 orders with `u32 i` before `n` / `sum` match** (0 bad); every other order 29 bad; where mode,
t and ok go does not matter. Reading: the loop counter i is a low-degree value (it does not
live across a call); numbered before n / sum, it is removed before n / sum are reached, and
their degree drops under the limit - they are removed in the first pass and keep the high
registers, while g / l (reached first, full degree) stay deferred and are coloured first.
Numbered after them, n / sum are deferred too, and the second pass takes all four in number
order again (g, l, n, sum) - the plain order. Nothing else moved this function (in
`scratch_pair/dd0.c`, ~60 forms): K&R, `void *` / `int` parameters with casts, `register`,
`const`, a third parameter, late copies, `g = g;`, the body or parts of it as inlines (also with
`(l, g)` parameter order or converted arguments), the loop as an inline returning sum, a
macro for tdb_power, `mode` reassigned, n / sum assigned in the for-init.

**4. The degree, not a type, decides** (0x1DD0D0 probe `scratch_pair/v_dd0_4.c`): 16 extra
values live together at the end of the function (only g / l live there) give the original's
four registers with the old declarations; 4, 8 and 12 do not. Those 16 temps are themselves
over the limit, stay in the graph and keep g / l blocked in the second pass while n / sum go.

**5. Groups too large for the limit** (miniature `mJ`: a param n as the loop bound plus L
copied locals x0..x(L-1), all live across the call; xk initialised to k):

| L | registers |
|---|---|
| 6 | n **s0**, x0 s6 .. x5 s1 (n deferred, the x's in number order) |
| 7 | n **s7**, x0 s6 .. x5 s1, x6 s0 |
| 8 | n **fp**, x6 **s7**, x0 s6 .. x5 s1, x7 s0 |
| 8, x6 given one more use | n fp, x5 s7, x6 s1 ... |

With every member over the limit, the allocator first picks the value with the fewest uses
(the loop bound n; then x6 - with x6 used more, x5 instead), pushes it first, and it is coloured
last: the **highest** register. The rest follow in number order.

### For guide §6 (to be copied by the real-build agent that applies the fix file)

**Deferred values: why a parameter takes the lowest register (batch 120; docs/notes/batch120.md)**
- *Model*: MWCC removes values from the interference graph in number order (batch 96's
  numbering), but only a value whose degree (the values it overlaps that are not yet removed)
  is under a limit; the others wait for a later pass. Colouring runs in reverse removal order,
  lowest free register first. So a value removed in a later pass is coloured before all values
  removed earlier: it gets the LOWEST register of its group, whatever its number. For values
  that live across a call the limit is about 6 overlapping values (a parameter used after a loop
  with x, y, z: `*n = y + z` keeps n in s3, `*n = x + y + z` moves it to s0).
- *Parameters* are reached first, with their full degree: a parameter that lives through a busy
  function is deferred and takes s0 / s1 (0x1DD0D0, 0x301530's dt, batch 96's "open" f2 / f8 / k3).
  Its type, K&R, `register`, `const`, copies and extra parameters change nothing.
- *A local escapes deferral* when the low-degree values it overlaps (loop counter, short locals)
  are numbered before it: declare it after them (copied locals) or define it after them (the
  others). tu_001DB650 0x1DD0D0: `u32 i; TdbUnit *t; ... int n = 0; int sum = 0;` - i before
  n / sum gives the original's n s3 / sum s2 / g s1 / l s0 (29 bad -> MATCH; all 60 orders with
  i before n / sum match, none of the others).
- *Recipe*: the original gives a parameter (or another early value) the lowest register of a
  group of s-registers and ours gives it the highest -> declare the group's locals after the
  loop counters / short locals. The reverse (ours gives the parameter the lowest) -> declare
  the locals before them, so that they are deferred with it.
- *Large groups*: when every value of a group is over the limit (8+ values across calls in the
  miniatures), the least-used one is taken first and gets the HIGHEST register (a loop bound
  parameter: s7 / fp). Declaration order does not reach those.

## Members

| function | score | runs | result |
|---|---|---|---|
| tu_001DB650 0x1DD0D0 | 82.9% | 3 + ~10 miniature runs | **MATCH** (i declared before n / sum) |
| tu_00236970 0x2374F0 | 96.9% | 3 | not moved: 120 orders of goal / i / n / done / ok (12 or 18 bad); goal's first definition at each of the 12 places in the head (12 bad, or 20 when the head's stores are rescheduled - dir / goal still swapped) |
| tu_00332E20 0x335220 | 94.0% | 2 | not moved: 24 orders of q / k / o / id, each with `func_0024F9B0(k)`, `((u16)k)`, `(k + 0)`, `((int)k)` (best 5 bad, as before) |
| tu_00257480 0x257A50 | 99.4% | 1 + 4 miniatures | not moved (spill slot, below): pb's address taken through a local `HxFx ***qb = &pb` (all stores, one store, set late): the frame grows by 0x10, 69 bad |
| ScenePreBattle 0x2D0970 | 89.1% | 0 (baseline only) | not tried: the function spills x0 / x1 in its third branch, so it is in the large-group regime (point 5) - its colours follow the spill choice (use counts), not numbering; batch 115's 34 numbering forms fit that |
| tu_00236970 0x2391A0 | 97.1% | 0 | not this class: v0 / v1 temps that live a few instructions, far under the limit |
| tu_00300360 0x309C20 / 0x30A990 | 99.0 / 98.6% | 0 | not this class: the registers are already the original's, only the `bne` / `and` operand order differs (an evaluation-order question: the other order moves a load) |
| ObjAction 0x2B9B40 | 89.7% | 0 | spill slot (below) |
| RelayCamera 0x343710 / 0x343800 | 96.6 / 92.1% | 0 | `or` operand order tied to the schedule (batch 79); not a colour pair |
| tu_00300360 0x301530 (scan) | 92.0% | 0 | fits the rule: ours defers the parameter dt (f20, coloured first), the original has dep f20, dt f21, d f22, vn f23 - i.e. dep deferred after dt. Lead for the next try: make dep / d / vn numbered before the short FP temps (batch 118 tried their 24 declaration orders, not their order against the other locals) |

### The spill slot of a parameter (miniatures `mK`, `mL`, `mM`, `mN`)

Nine s-values plus one more value used after the loop, so one value is spilled:

- A spilled **parameter** is stored with its own width at the top of a 16-byte slot: `u8` ->
  `sb` +0xF, `s16` -> `sh` +0xE, `int` / pointer -> `sw` +0xC, `u64` -> `sd` +8 (160..175 in the
  miniature: 175 / 174 / 172 / 168). A copy of it (`int *q = p;`, also assigned in both arms of
  an if, through an inline, `volatile`) and casts collapse into the parameter: the same.
- A spilled **non-parameter** value (a call result, a local with a real second definition such
  as `if (n > 3) q = p; else q = gp();`) is stored with `sq` at +0 (160).
- The parameter's address taken through a local (`int **pp = &p;`) moves its home into the
  locals' area (168 in the miniature); in 0x257A50 it grew the frame instead.
- The originals of 0x257A50 / 0x2B9B40 store the parameter with `sw` at 0xE0 / 0xB0 where ours
  uses 0xEC / 0xBC: 12 bytes lower in both. With the rule above, that is the +0xC word of a
  16-byte slot at 0xD4 / 0xA4 - i.e. something else of the frame is placed above the parameter's
  slot in the original. A slot-order question (which spill / home is allocated first), not a
  form of the parameter. Next step: compare the two frames slot by slot.

## Scan

`tools/dk.sh python3 tools/scan_parked.py . --max-bad 40` then `tools/scan_regonly.py` (0.8),
against the live tree during batches 117 / 119: parked functions whose diff is only register
names (bad = differing instructions):

| file | bad | class |
|---|---|---|
| tu_00300360/func_00309C20 | 1 | operand order (above) |
| tu_00300360/func_0030A990 | 1 | operand order (above) |
| RelayCamera/func_00343710 | 2 | `or` operand order |
| sc_ctrl/func_0018B130 | 2 | needs its callees as static C (batch 102) |
| Bullet/func_001B4B70 | 3 | a byte load in a1 (q's register) vs ours a0, leaf |
| tu_00236970/func_00236C40 | 4 | two strength-reduction IVs swapped in s0 / s1 |
| StgTexture/func_001FCB90 | 5 | preset flag (batch 84 open (c)) |
| tu_00151020/func_00152B30 | 5 | FPR pair f3 / f4 swapped |
| tu_00236970/func_002391A0 | 5 | v0 / v1 temps |
| tu_00332E20/func_00335220 | 5 | s0 / s2 of a u16 call result and a pointer call result |
| RelayCamera/func_00343800 | 8 | `or` operand order + sums |
| tu_00300360/func_00301530 | 11 | FPR: parameter deferred in ours (above) |
| Stage/func_00194F50 | 15 | t0 / t2 in a leaf |
| tu_001DB650/func_001DD0D0 | 29 | **this batch: MATCH** |
| StatePreBattle/func_00231C50 | 10 (13 reg-only lines) | t3 / t4 in a loop |
| StatePreBattle/func_00233120 | 19 (13 reg-only lines) | value feeds its own branch |

Members of this class (s-registers or callee-saved FPRs, a parameter or early value on one
side): 0x1DD0D0 (done), 0x301530, 0x2374F0, 0x335220, 0x236C40.

## Fix files

| file | function | check (scratch include copy and live tree) |
|---|---|---|
| `staging/fixes/tu_001DB650__func_001DD0D0.c` | 0x1DD0D0 | `tools/dk.sh python3 tools/mwcc_try.py src/tu_001DB650.c --variants staging/fixes/tu_001DB650__func_001DD0D0.c` -> `fix MATCH 0 bad comp 170 100.0%` (against commit 7cf6de6's unit with its include/, and again against the live src / include/ while batch 119 was running) |

Apply (item 121): `tools/dk.sh python3 tools/apply_variant.py src/tu_001DB650.c
staging/fixes/tu_001DB650__func_001DD0D0.c fix`, drop the INCLUDE_ASM line, its PARKED comment
and the prototype line under it, delete the fix file and `nonmatching/tu_001DB650/func_001DD0D0.c`,
`--data`, then copy the guide block above into §6.

## For the next review

- The rule explains batch 96's open note ("a parameter live through the whole function is
  sometimes coloured first") and gives one lever (declare / define the group's locals after the
  low-degree locals). It is worth one `--variants` run with declaration permutations that
  include the loop counters on every parked s-register pair whose original gives a parameter
  the lowest register: earlier batches permuted only the pair's own locals (0x1DD0D0's parked
  header: "decl orders of n / sum / mode / ok" - i was never moved).
- 0x301530 (batch 118's parked FPR case) is the next member: the parameter dt is deferred in
  ours, not in the original.
- 0x2D0970 and 0x2374F0 have large s-register groups (7+) and spills; their colours come from
  the spill choice (fewest uses first, highest register) - not reachable by numbering. A study
  of that choice (which use counts, how ties are broken) would be the next step for them.
- The parameter spill slot (0x257A50, 0x2B9B40) is a slot-order question; compare the frames.
