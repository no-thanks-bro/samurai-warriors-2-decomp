# Batch 322 (harness-only study): parked functions with a lead from the rounds of batches 301-318

## Part A

### Summary

func_002AC6E0 (SceneCharaSel, 0xE40, the ring of the character pictures; parked at 68.5% since batch
111): **MATCH**, fix file `staging/fixes/SceneCharaSel__func_002AC6E0.c`. Checked against the live unit
and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/SceneCharaSel__func_002AC6E0.c
MATCH        staging/fixes/SceneCharaSel__func_002AC6E0.c  912/912  marker -2 lines, proto static (line 139), head +109, desc +2 lines
unit SceneCharaSel: 23/23 MATCH, data OK
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2AC6E0 | 0xE40 | 9 (142 versions) | `vu0CopyMatrix` for the matrix copy; then five small order / declaration fixes, below |

9 of the 12 runs of a large function. The item allows three forms; the work went on past them because each
run raised the score. The last run only checked simpler spellings.

### What moved the score

- The item's lead (`w->n > i` in both loops) alone: 68.5% -> 68.7%. It is right, but only counts at the
  end: with `i < w->n` in the finished function 4 instructions differ (99.6%).
- 68.7% -> 84.3%: `vu0CopyMatrix(&m2, &m)` instead of `m2 = m` (it brings the constants and the eight table
  pointers out of the loop, which the parked header listed as an open register question), together with
  `sc` set before `a0v` in the `k == 0` arms, `mode` / `a0v` set before `alpha`, and `id * 3 + 0x1A` in a
  local `img`.
- -> 91.4%: `a` declared before `step`; `img, id, mode, a0v, c` in this order; the character id read
  through its own `CsWork *const v = &W` *before* the four stores of the rectangle.
- -> 99.8%: the control point copy back to the parked file's plain `m.r[j].x = D[..][0]; m.r[j].y = ..`.
  Reading x and y into locals first (tried because the original has both in registers) had looked better
  or equal while the rest was wrong; it costs 8 `nop`s.
- -> MATCH: `a = t * (step * i)` for directions 3 / 4, not `a = t * a`.

### Idioms

- `[code]` constants and table pointers not hoisted out of a loop, next to a four-quadword `lq` / `sq`
  copy: known (index: "A loop whose constants the original hoists"); this is one more function for it.
- `[regs]` only the operands of one `mul.s` swapped where a value set above the `if` is scaled in an arm,
  and `a * t` / `t * a` / `a *= t` all give the same code -> write the value out again,
  `a = t * (step * i)`: the compiler shares the product and keeps the operand order.
- `[order]` stores of constants mixed with an address load and a `lbu`, one register for all the constants,
  ours two -> the statement that loads stands before the stores in the C.
- Method: a form that was right in an old draft can score worse than a wrong one while another part of
  the function is wrong. After a large step, try the plain form of the remaining part again before
  reading register numbers.

### For the apply part

- `check_fixes.py --apply` with this one file; no change of `config/units.csv` (the unit's `.rodata` range
  0x38D8F0-0x38DB90 already holds jtbl_0038D8F0 / jtbl_0038D960, since batch 111).
- The parked `nonmatching/SceneCharaSel/func_002AD970.c` has the same inline `cs_slot` (without it: still 99.4% on the fixed unit): delete its copy in
  the same commit, or `tools/check_parked.sh` calls it BROKEN.
- By hand: the unit's head comment (the count, the parked list, "both still asm"), and the comment
  `asm (batch 169 ...)` behind the prototype.
- 23 of 25 functions are C then; func_002AABA0 (97.7%) and func_002AD970 (99.4%) stay parked.

### For the next review

Nothing to decide. The `.rodata` match of the two tables is checked by `--data`; the full build was not run
(harness-only).

## Part B

### Summary

func_00277A00 (tu_002691D0, 0x550, starts the KO count display: the digits of v rounded down to a multiple of 50;
parked at 48.8% since batches 226 / 257): **MATCH**, fix file `staging/fixes/tu_002691D0__func_00277A00.c`. It was the
unit's last asm function. Checked against the live unit and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_002691D0__func_00277A00.c
MATCH        staging/fixes/tu_002691D0__func_00277A00.c  340/340  marker -1 line, desc +3 lines
unit tu_002691D0: 25/25 MATCH, data OK
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x277A00 | 0x550 | 5 (106 versions, the parked one included) | the x of each arm in a local next to the y, both read before the colour; `i` declared before `j` |

### What moved the score

- 48.8% -> 90.3%, one run of forms changed together, not scored one by one: `x = (int)px;` once per arm (the parked file wrote
  `(int)px` in all four corners), and the start of func_00277330 (`T26AHud *const h = &D_00583100; T26ARec *r = &h->r[k];`
  first, then the two flags; the flags before `r` cost 2.7%).
- -> 92.4%: the other declaration order. Later narrowed down: only `i` before `j` counts (with `j` first 7 instructions
  have the two counters' registers swapped); the places of the other locals do not matter.
- -> 99.7%: `x = (int)px; y = (int)py;` as the first statements of each arm, before the colour and the UVs (the
  original starts the y division and loads px above the first store), and the step written as `36.0f * 6.4f` / `36.0f * 12.8f`:
  the original's constants are 0x43666667 / 0x43E66667, `230.4f` / `460.8f` give ...66.
- -> MATCH: the second corner's UV with its halves swapped, `(u64)T26A_TO(w) << 16 | (u64)T26A_TO(u + 39)`, as in func_0026EBA0.

The item's two leads do not apply: `j < n` and `n > j` both match (the loop ends with a plain `slt a3`, not `slt at`), and
`v /= 10` in the loop head loses two `nop`s (86.5% against 90.3%); it stays in the body before the inner loop.

### Idioms

- `[regs]` a loop body in quite other registers, one instruction or two too many, and a float cast to int several times in
  a block (`(int)px` in four macros) -> the cast once into a local at the top of the block.
- `[referent]` a float constant one bit off a round decimal (0x43E66667 against 460.8f) -> a product of two constants the
  function already uses (`36.0f * 12.8f`).
- `[regs]` only the counters of two nested loops swapped -> swap their declarations (inner one first here).

### For the apply part

- `check_fixes.py --apply` with this one file; no change of `config/units.csv`, no new type or prototype.
- By hand: the unit's head comment (all 25 functions are C).
- Static candidate: its only callers are func_0026EBA0 / func_0026F750 of the same unit; `static` in the prototype and the
  definition was tried on a copy of the unit: 25/25, data OK.

### For the next review

Nothing to decide. The full build was not run (harness-only).

## Part D

### Summary

func_002210F0 (StgAmbient, 0xE0, returns a published ambience vector; parked at 96.2% since batch 88): **MATCH**, fix file
`staging/fixes/StgAmbient__func_002210F0.c`. func_0021F9B0 (0x450, 99.6%): not matched, no gain; only that one stays asm
in the unit. Checked against the live unit and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/StgAmbient__func_002210F0.c
MATCH        staging/fixes/StgAmbient__func_002210F0.c  53/53  marker -1 line, head +16, desc +2 lines
unit StgAmbient: 22/22 MATCH, data OK
```

| address | size | runs | result |
| --- | --- | --- | --- |
| 0x2210F0 | 0xE0 | 2 (24 versions) | MATCH: the flag test inside the inline that maps the slot |
| 0x21F9B0 | 0x450 | 17 (about 3,900 versions, 3,600 of them order sweeps) | 99.6%, unchanged |

The item allows three forms a function and the brief 12 runs; func_0021F9B0 went well over both (cheap runs, 2-4 s each).

### func_002210F0

The original's camera-2 path is `b J+4` with J's first instruction in the delay slot, ours `b J; nop`. The stages
(`regwhatif.py --keep`) show why: our `b` went to an **empty block**, the exit of the inline amb_map (the inlined
`return b;`), which falls through to J. In the four versions that match, the `b` gets its slot filled. That the empty
block is what stops the filler is read from the stages and from what matched, not from the compiler itself.
Matching: the flag test and the map in one inline (with `return b;` for camera 2, or a `return` in every arm), or no inline
at all with the result in a second local (`int n = b; ... if (c == 2) { n = b; } else if ...`). Not matching: the call as
the only statement under the flag test (`n = amb_map(b)`, `? :`, `goto out` after it), 85-96%.
func_002211D0 has the `nop` with either form (its J starts with the `lui` of an address).

### func_0021F9B0

The original has `lui v1; sw v1, D_0039C0DC; mtc1 v1, f20`, ours `lui; mtc1; sw`. The item's lead (the forms of
func_0021EB30) does not apply: there is no vector template in the function. New facts for whoever takes it again:

- In the parked form the front end puts its 1.0f temporary before the statement of the first 1.0f, so `mtc1` comes before the `sw`
  already in `codegen_entry`.
- That is not the cause: with D_0039C0DC stored as an int through a union and `one = 1.0f;` after it, `codegen_entry` and
  `before_scheduling` have the original's order (`lui; sw; mtc1`), and the **scheduler** swaps them. No statement order
  is known to help: none of the 3,600 order-sweep versions matched.
- The only form with the original's place for the instruction: the int store, then `one = D_0039C0DC;` - it gives
  `sw v1; lwc1 f20, D_0039C0DC` where the original has `sw v1; mtc1 v1, f20` (2 bad as well). There the load depends on the store. A
  source where the later value depends on the store in the same way, but ends as `mtc1`, is what is missing; a float store
  read back is forwarded by the front end and gives the parked code.
- Tried, all 2 bad or worse: the value through inlines, locals, `const` / `static const`, int and double constants, unions,
  one-member structs, arrays, enum locals; volatile on each of D_0039C0DC / E0 / 634 / 640 in 24 combinations; `one = 1.0f;` at
  every place of the store run; a block boundary (label, `do while (0)`, dead `if`) between the store and the rest; 12 order
  sweeps of 300 from five starting forms; the 57 pragmas on the int-store form.

Parked unless a new idea about the scheduler turns up. For the header of `nonmatching/StgAmbient/func_0021F9B0.c`
(real-build lane): "batch 322 Part D: the scheduler moves the mtc1 up (before_scheduling can have the original's order), no
statement order found; `sw; lwc1 f20` is the nearest other form; list in docs/notes/batch322.md".

### Idioms

- `[flow]` `b J+4` with J's first instruction in the delay slot, ours `b J; nop`, and the branch comes from a `return` of an
  inline called under an `if` -> move the `if` into the inline (its exit block then is J), or write the block out with a second
  local for the result. Check in `codegen_entry`: the `b` goes to an empty block.
- `[order]` before an order sweep for one swapped pair, look at `before_scheduling` in a form that has the pair in the
  original's order: when the scheduler swaps it back, a sweep is unlikely to help.

### For the apply part

- `check_fixes.py --apply` with this one file; no change of `config/units.csv`, no prototype.
- By hand, so that the unit has one slot map: func_002211D0's body becomes `return D_0058E370[amb_slot(b)];` under its range
  test and amb_map goes with its comment. Tried on a copy of the unit: 22/22 MATCH, data OK, the layout line OK.
- The unit's head comment: 23 of 24 in C, only func_0021F9B0 parked.

### For the next review

- The empty exit block may explain other parked "delay slot filled from the target" functions (guide section 8 lists the class as
  open). Two headers name it: func_00346ED0 (tu_00346AD0) and func_00166C40 (tu_001652F0). Neither was looked at here; one
  look at their `codegen_entry` for a `b` to an empty block decides it.
- The full build was not run (harness-only).

## Part E

### Summary

func_0017CFA0 (tu_0017CEA0, 0x120, adds an item to the battle's search grid; parked at 66.7% since batch 260): **MATCH**, fix
file `staging/fixes/tu_0017CEA0__func_0017CFA0.c`. It was the unit's last asm function. It is the only parked file the
lead applies to (scan below), so one file was worked on, not four. Checked against the live unit and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0017CEA0__func_0017CFA0.c
MATCH        staging/fixes/tu_0017CEA0__func_0017CFA0.c  69/69  marker -1 line, head +1, desc +2 lines
unit tu_0017CEA0: 5/5 MATCH, data OK
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x17CFA0 | 0x120 | 3 (11 versions; the first run lacked the `#include`) | `vu0CopyVector(&n->pos, p)` for `n->pos = *p` (66.7% -> 92.8%); `g->n++` as its own statement after `n = &g->node[g->n]` (-> MATCH) |

The parked header had read the difference as a register question (the new node, p and the item rotated) and spent 7 runs
and a pragma sweep on declaration orders; the data register of the copy, `lq a2`, was named in it as a consequence.

### How the files were chosen

The word "hoist" in a header is a poor filter: of the 30 parked files that have it, only func_002AC6E0 (matched in Part A)
has a copy that should be a helper call. func_0017CFA0 does not have the word, and no loop around the copy.
The asm decides it: `include/vu0.h` says an adjacent `lq $a2, 0x0(..)` / `sq $a2, 0x0(..)` pair is always the helper. A scan
of every parked file (`nonmatching/`, `staging/nonmatching/`, `staging/improved/`) counted those pairs in the original (and
`lq a2, 0; lq a3, 0x10` for a matrix) against the `vu0CopyVector(` / `vu0CopyMatrix(` calls in the file's `best` version,
comments removed. Three files differ:

| file | original vector / matrix | C | |
| --- | --- | --- | --- |
| SceneCharaSel func_002AC6E0 | 0 / 1 | 0 / 0 | matched in Part A |
| tu_0017CEA0 func_0017CFA0 | 2 / 0 | 0 / 0 | matched here |
| tu_001E2F60 func_001E5D60 | 2 / 0 | 1 / 0 | no miss: one inline (`e2_cp`) used twice |

So the lead is used up for the parked files as they are now.

### Idioms

- `[regs]` / `[order]` a parameter, a new record and an item in rotated registers, no loop needed, and `lq a2, 0(s1); sq a2, 0(s2)`
  in the original -> the copy is `vu0CopyVector(&d, &s)`, not a struct assignment. Look at the data register of every
  one-vector copy before any order sweep: a2 with offset 0 on both sides is the helper.
- `[order]` `sll v1, a1, 1; addiu v0, a1, 1` (the index computed before the raised count), ours the other way round ->
  `n = &g->node[g->n]; g->n++;`, not `g->node[g->n++]` (the same as `g->node + g->n++` or a copy `i = g->n++`).

### For the apply part

- `check_fixes.py --apply` with this one file; it adds `#include "vu0.h"` to the unit. No change of `config/units.csv`, no
  prototype. The function stays global (caller: MotionManager.c).
- After it, tu_0017CEA0 is all C. The unit has its own comment for the function above the parked marker ("add an item at p
  ..."): keep one of the two by hand.

### For the next review

- An apply part has to be queued for the fix file (nothing in items 309 / 311 names it yet).
- The scan is a cheap check for new parked files: `tools/card.py` could print "N vu0CopyVector pairs in the asm" for a
  function (real-build lane).
- The full build was not run (harness-only).
