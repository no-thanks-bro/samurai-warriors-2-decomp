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

## Part F

### Summary

Three of the four files taken **MATCH**, as fix files; the fourth did not move.

- func_001EA8C0 (StateConfig, 0x1F0, writes a pad set-up back into the game state; parked at 82.1%): `staging/fixes/StateConfig__func_001EA8C0.c`.
- func_001EAAB0 (StateConfig, 0xC0, tells whether that set-up was changed; parked at 57.8%): `staging/fixes/StateConfig__func_001EAAB0.c`.
- func_0023FD00 (tu_0023C8C0, 0x4F0, a page's set-up; parked at 99.0%): `staging/fixes/tu_0023C8C0__func_0023FD00.c`. **It needs one edit of
  its unit first** (below).
- func_001A50E0 (tu_001A1EB0, 0x180): 88.3%, unchanged, nothing saved.

The member lead itself matched only func_0023FD00. The two StateConfig functions the item puts first have no pair of `.bss` bytes: their
misses were enum locals and the spelling of the flags. Checks, against the live units and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/StateConfig__func_001EA8C0.c staging/fixes/StateConfig__func_001EAAB0.c
MATCH        staging/fixes/StateConfig__func_001EA8C0.c  123/123  marker -1 line, head +16, desc +2 lines
MATCH        staging/fixes/StateConfig__func_001EAAB0.c  45/45  marker -2 lines, head +1, desc +2 lines
unit StateConfig: 34/34 MATCH, data OK

tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b322/u23.c staging/fixes/tu_0023C8C0__func_0023FD00.c
MATCH        staging/fixes/tu_0023C8C0__func_0023FD00.c  315/315  marker -1 line, desc +2 lines
unit tu_0023C8C0: 23/23 MATCH, data OK
```

(`u23.c` = a copy of `src/tu_0023C8C0.c` after the `sed` of the fix file's header. Against the unit without that edit the fix file does not
compile.)

| address | size | was | runs | what made it match |
| --- | --- | --- | --- | --- |
| 0x1EA8C0 | 0x1F0 | 82.1% | 2 sweeps (120, 48 versions) | the flags stored as `a ? 1 : 0` through GSPAD(pl) each time (87.0%), then `on` as an enum local set in if / else; the pragma is gone |
| 0x1EAAB0 | 0xC0 | 57.8% | 3 sweeps (120, 80, 120 versions) | the bits tested as `(b1 ? 1 : 0)` (93.3%), then both actions in enum locals, the game state's first, `if (y != x)` |
| 0x23FD00 | 0x4F0 | 99.0% | 2 sweeps (32, 30 versions) | D_0059AA60 a struct: the default mark stored as its member, the player read from it inside the loop |
| 0x1A50E0 | 0x180 | 88.3% | 1 sweep (10 versions) | no match |

The item allows one run a file; the first three went over it because each run moved the score or tested a form without the unit edit.

### How the files were chosen

A scan compiled all 168 parked files with `--diff` (a script around `short()` of `tools/scan_parked.py`, `--short` replaced) and listed the rows where both sides are a `lui` of the same upper half in different
registers: 40 files. I read the differing rows of eight of them. Two have the pair on neighbouring `.bss` / game-state words: func_0023FD00
(D_0059AA60 / D_0059AA72) and func_001A50E0 (D_004E2F70 .. FD8). The others I read differ in one `lui` as part of a wider
register or code difference. The remaining files of the list were judged from the scan's line only, not from their diffs.

### func_0023FD00

Batch 296 Part C had named the cause: the player's load has to be hoisted by the back end, not by the front end. A store to a
member of the same object does that: `D_0059AA60.mark = 0x10;` in the loop, `t23_mark(D_0059AA60.p, i)` as the test. That the front
end keeps the read in the loop because of the store is my reading of the result; I did not look at the stages. Only the 0x10 store has to be
the member; the store in the `if` matches either way (the fix uses the member for both). The player in a local before the loop: 99.0%.
Through a cast of the int array: 94.0% / 92.4%, so the object's type has to change.

### func_001A50E0

The tail's words as members of a struct at D_004DEAB0 or at D_004E2F70, or as D_004E2F70[n], with `f(0)` or `i = 0; f(i)`: all 88.3%. The lead of
its header (v0 busy across the tail) stands; the member form is used up.

### Idioms

- `[flow]` `bnez; b; a1 = 0; a1 = 1` for a 0 / 1 value, ours `sltu`, and `opt_rebuildconditionals off` brings the branch back but leaves the rest
  out of order -> no pragma, the value in an enum local set in if / else.
- `[order]` a 0 / 1 int put into or compared with a bitfield, the flags' loads and the record's address in another order -> `a ? 1 : 0`
  (`(p->b1 ? 1 : 0)` in a compare), not `!= 0`, and the record indexed again at each use, no pointer local.
- `[regs]` a loop that compares a word with a table byte: `beq` operands and the two pointer steps swapped, no operand order helps ->
  both values in enum locals, the one loaded first declared first, the test `second != first`.
- `[order]` / `[regs]` a global read once before a loop, its `lui` in v1 and the loop constants before the next `lui`, ours v0 -> the loop
  stores to a member of the same object: declare the object as a struct (a cast view does not do it) and read the global inside the loop.

### For the apply part

- StateConfig: `check_fixes.py --apply` with its two files; no change of `config/units.csv`, no prototype. func_001EA8C0's head brings PadBits,
  PadPort, padp_ok and the prototype of func_001036C0. The unit's head comment (it lists both as parked) goes by hand. After it no
  function of the unit is asm (34 of 34).
- tu_0023C8C0: run the `sed` of the fix file's header on `src/tu_0023C8C0.c` first (the extern becomes the struct T23Pick, every
  `D_0059AA60[0]` becomes `D_0059AA60.p`; no other C file or header uses the symbol), then `--apply` with this file. Both in one commit.
  D_0059AA72 keeps its own extern for the unit's other functions.

### For the next review

- Queue an apply part for the three fix files; the tu_0023C8C0 one with its unit edit.
- **Lead** (not tried): func_0029A6F0 (PartsSugo6, 39.7%) is the twin of func_001EA8C0 by its header and has the same `a != 0` flags and a pointer
  local: the flags as `? 1 : 0` through the record each time, without its pragma.
- Lead: parked files whose header has `opt_rebuildconditionals off` for a 0 / 1 value: the enum local instead.
- The full build was not run (harness-only).

## Part C

### Summary

Both functions **MATCH**, as fix files; each **needs one edit of its unit first** (a `sed` line in the fix file's header).

- func_001B0150 (cmnparts, 0x100, draws one glyph in a packet of its own; parked at 96.8%): `staging/fixes/cmnparts__func_001B0150.c`.
- func_001B4B70 (Bullet, 0x60, plays the sound of an effect record; parked at 85.7%): `staging/fixes/Bullet__func_001B4B70.c`. It is the
  unit's last asm function.

Checks, against copies of the live units on which the `sed` line of the header was run (live headers):

```
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b322/C/cmnparts.c staging/fixes/cmnparts__func_001B0150.c
MATCH        staging/fixes/cmnparts__func_001B0150.c  63/63  desc +1 line
unit cmnparts: 39/39 MATCH, data OK

tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b322/C/Bullet.c staging/fixes/Bullet__func_001B4B70.c
MATCH        staging/fixes/Bullet__func_001B4B70.c  21/21  marker -1 line, head +1, desc +1 line
unit Bullet: 14/14 MATCH, data OK
```

Against the units without the edit neither holds: cmnparts 90.8% (the arguments are in the wrong places), Bullet a compile error (no member f1A).

| address | size | was | runs | what made it match |
| --- | --- | --- | --- | --- |
| 0x1B0150 | 0x100 | 96.8% | 1 sweep (49 combinations, one compile each) | func_001AF990's two scales between `alpha` and `f` |
| 0x1B4B70 | 0x60 | 85.7% | 1 (after one compile error) | func_0015E9D0 takes a second argument, `q->f1A` |

### func_001B0150

The sweep put the pair of scales at each of the 7 places in func_001AF990's prototype and at each of the 7 places in func_001B0150's own.
func_001AF990 itself matches everywhere. The rest:

| scales in func_001AF990 | func_001AFF60 | func_001B0150 |
| --- | --- | --- |
| at any place up to directly after `pos` | 98.4% | 96.8% |
| after `col` (the live prototype) | MATCH | 96.8% |
| **after `alpha`** | **MATCH** | **MATCH** |
| last | 97.5% | MATCH |

func_001B0150's own order does not change its score. Its caller func_001B0250 matches only with the scales after `alpha` or last (97.8%
at the other places), so the header's prototype (last) stays. The original could have either.

### func_001B4B70

The original loads the byte into a1 because a1 is the second argument of the call that follows. The parked file declared
func_0015E9D0 with one argument, so nothing asked for a1. The definition (src/tu_00151020.c) and the calls in src/tu_0024D360.c have two.
The step to the unit's types needs the member f1A in BulletOwner (padding until now).

I scanned the parked files under `nonmatching/` for prototypes with another number of parameters than the C definition: 14 other rows in 10 files.
I looked at the ones in Stage, tu_00151020 and tu_00300360: in Stage and tu_00151020 the declared function is not called in the parked file, and
tu_00300360's is a known, commented difference. ObjAction func_002B9B40 has `()` prototypes; the four rows of saveload func_003205E0
were not looked at.

### Idioms

- `[regs]` a value that is only tested is loaded into a1 (a2, ...) where ours takes a0, and a call follows -> it is an argument of that call:
  compare the callee's prototype with its definition, the parked draft may have too few parameters.
- `[order]` the `mov.s` of float arguments stand between the integer ones (or after them) and two callers of one static callee want different
  prototypes -> sweep every place of the floats in the callee's prototype and check all callers at once; the places give different schedules
  even though the registers are the same.

### For the apply part

- cmnparts: the `sed` of the fix file's header on `src/cmnparts.c`, then `check_fixes.py --apply` with the file. No header change, no
  `config/units.csv` change. The idiom at `docs/guide/idioms.md` line 8258 ("static with the scales after col gives ...") can name the place that
  serves both callers.
- Bullet: the `sed` on `src/Bullet.c`, then `--apply`. The fix file's head brings `int func_0015E9D0(int *out, int id);`. src/tu_0024D360.c has the
  same local prototype, so by the guide's rule it goes to a header (`include/types.h` holds func_002EACD0 already) and both local ones go. The
  unit has no asm function left then.
- Each `sed` line was run as it stands in the header (only the path changed to the copy).

### For the next review

- Queue an apply part for the two fix files, each with its unit edit.
- The full build was not run (harness-only).

## Part G

### Summary

func_0022BD20 (StatePostBattle, 0xE0, tells whether a player's character went up a rank in the battle; parked at 70.4%): **MATCH**, fix file
`staging/fixes/StatePostBattle__func_0022BD20.c`. No edit outside the function, no pragma.

**func_0033DA40 needed nothing: it is already C** (src/tu_0033BE60.c, put in by batch 303 Part E; run again here: MATCH, 451 / 451), so
the item was out of date there.

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/StatePostBattle__func_0022BD20.c
MATCH        staging/fixes/StatePostBattle__func_0022BD20.c  54/54  marker -1 line, desc +2 lines
unit StatePostBattle: 17/17 MATCH, data OK
```

| address | size | was | runs | what made it match |
| --- | --- | --- | --- | --- |
| 0x22BD20 | 0xE0 | 70.4% | 2 sweeps of 48 versions (without / with the old pragma), 1 of 3 for a clean spelling | the level's own variable takes the clamped value in both arms of an if / else |

### func_0022BD20

Its diff showed the item's miss: the second `level / 3` is computed again in the else arm (4 instructions). The form that keeps both:

```
int n = <level>;
if (n / 3 > 6) { n = 6; } else { n = n / 3; }
return a < (u8)n;
```

What the sweep says about it (without the pragma; `n` an int):

| form | score |
| --- | --- |
| if / else, both arms assign `n` | **MATCH** (`n /= 3` too) |
| if / else, `b = 6;` in one arm, `n = n / 3; b = n;` in the other | 64.8 - 68.5% |
| if / else, both arms assign another variable | 64.8 - 68.5% |
| `n = n / 3 > 6 ? 6 : n / 3;` | 64.8% |
| the matching form with `n` a u32 / a u8 | 72.2% / 68.5% |

The old pragma (`opt_rebuildconditionals off`) makes no difference to the match, so it goes.

### Idioms

- `[code]` / `[flow]` a clamp `x / 3 > 6 ? 6 : x / 3` whose division the original computes again in the else arm, ours reuses the quotient ->
  if / else, not `?:`, and both arms assign the divided variable itself: `if (n / 3 > 6) n = 6; else n = n / 3;`. A second solved case of
  "a duplicated expression the original does not CSE" (the first: `t = t * t;`, func_0017DAE0), and the first with a division.

### For the apply part

- `check_fixes.py --apply` with the file; no `config/units.csv`, prototype or header change. The unit's head comment names func_0022BD20 twice
  (the status line and the parked line) and its count is old: by hand.
- Static candidate: the only caller is func_0022C3E0 (C, same unit; `tools/refs.py`). With the prototype `static` in a copy of the unit the same
  check gives 54/54 and 17/17 MATCH.
- The open class "a duplicated division the original does not CSE" in `docs/decomp_guide.md` section 8, `docs/guide/procedure.md` section 8 and
  the two open entries on 0x22BD20 in `docs/guide/idioms.md` (lines 1409 and 4889) are solved with this.

### For the next review

- Queue an apply part for the fix file.
- **Lead** (from a grep of the parked headers, not tried): func_00218550 (MiniMap): its header says ours keeps a product in a1 that the original
  computes again; the reassigned variable is not among the forms it lists.
- The full build was not run (harness-only).

## Part H

### Summary

All four functions **MATCH**, each with a fix file and no edit outside the function: func_002C44C0 and func_002C4840 (tu_002C2160, 97.3%),
func_001F6A10 (tu_001F5F00, 77.2%), func_00166C40 (tu_001652F0, 77.8%). The item's `if (0)` form matched none of them (below); the empty exit
block of Part D was the right lead for func_00166C40. After them tu_001F5F00 has no asm function left, tu_001652F0 one (func_00166FC0),
tu_002C2160 two (func_002C4DA0, func_002C7B50).

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001652F0__func_00166C40.c staging/fixes/tu_001F5F00__func_001F6A10.c \
    staging/fixes/tu_002C2160__func_002C44C0.c staging/fixes/tu_002C2160__func_002C4840.c
MATCH        staging/fixes/tu_001652F0__func_00166C40.c  221/221  marker -1 line, head +54, desc +3 lines
MATCH        staging/fixes/tu_001F5F00__func_001F6A10.c  324/324  marker -1 line, head +12, desc +2 lines
MATCH        staging/fixes/tu_002C2160__func_002C44C0.c  221/221  marker -1 line, desc +2 lines
MATCH        staging/fixes/tu_002C2160__func_002C4840.c  221/221  marker -1 line, desc +2 lines
unit tu_001652F0: 9/9 MATCH, data OK
unit tu_001F5F00: 11/11 MATCH, data OK
unit tu_002C2160: 57/57 MATCH, data OK
```

| address | size | was | sweeps | what made it match |
| --- | --- | --- | --- | --- |
| 0x2C44C0 | 0x380 | 97.3% | 5 (208 versions) | the template as an initialiser read through a cast; the two clamps as selects, no pragma |
| 0x2C4840 | 0x380 | 97.3% | 0 | the twin's form, only checked |
| 0x1F6A10 | 0x510 | 77.2% | 5 (724 versions) | an s16 for the clamp result, the else branch's own locals, `u->f50` in an s16 in the last arm |
| 0x166C40 | 0x380 | 77.8% | 2 (276 versions) | the key loop in an inline that returns from inside it; the unit's t165_anm; the curve as in t165_keys |

Every sweep was a new set of forms, so func_002C44C0, func_001F6A10 and func_00166C40 differ in how far they went past the item's "three forms each":
the first two went over it (each round raised the score or removed a wrong idea), all three stayed under the brief's 12 runs.

### func_002C44C0 / func_002C4840

- `if (0)`: 124 versions without the pragma (a call, a store, `return` / `break` / `continue`, a statement after `continue;`; at eight places of the two loops) all give
  exactly the code without it, 93.7%, one padding `nop` too many. So a dead block does not always take the padding; why it does in
  func_0014EAC0 and func_00346ED0 and not here is not known.
- The missing `nop` belongs to the second clamp. `c1 = x > 15 ? 15 : x;` (also `MIN(15, x)`, an inline with that order, an if / else that sets it in both arms)
  gives the unpadded label; `if (c1 > 15) c1 = 15;` gives the pad. With it the pragma is not needed. `x < 15 ? x : 15` and `x <= 15 ? x : 15` are worse.
- The entry block: `T2C2T9 t = *(T2C2T9 *)&D_0036D070;`. `T2C2T9 t = D_0036D070;` is 94.6%, the cast as an assignment `t = *(T2C2T9 *)&D;`
  95.0%, the plain assignment 97.3%: only initialiser and cast together match. The type inside the cast does not matter (four others match too).

### func_001F6A10

Its diff has no padding miss (batch 309's note counted unaligned labels, but ours has no pads there either), so the `if (0)` form was not run. The steps:
77.2% -> 85.8% with the clamp result in an s16 (`v = MAX(MIN(max, n), 1);`, no cast later); -> 86.1% with the division and the product in two statements.
Then `regwhatif.py`: the copy of max must be numbered after v. Role sweeps (which local plays which part, 388 versions) and declaration orders (156) changed
nothing. `--passes` showed three stuck values, v, the max copy and `u->f50`: v as a local of the else branch alone gives 71.9%, `u->f50` in an s16 alone 86.1%, both
together MATCH (an int for either is worse). That both must be real locals so that the compiler's copy of max comes after them is my reading of the passes, not a
separate test.

### func_00166C40

- Written out (`break`, `goto out`): 83.7% at best, 215 instructions for 221, no label padding and the switch's default `b` filled from its target. The same loop as an inline
  with `return` (or `break`) in it: 221 instructions, 95.9% at once.
- The curve as in t165_keys (`d = s[0] - prev; u = (t - prev) / d;`, `u * u` written out) gives the FPRs (90.5% -> 95.9%); the bone number in a local, `found = 0;`
  after the length test (or first in the for-init), and `y = o->f114->f80.x; o->f80.y = -1.0f * y;` the last 13 instructions.

### Idioms

- `[order]` the element copy of a `.data` template and the first statements after it interleaved another way, as `t = D;` and as `T t = D;` -> an
  initialiser through a cast, `T t = *(T *)&D;` (func_002C44C0, 97.3% -> MATCH).
- `[code]` one `nop` too many before the label after a clamp in a loop (`slti at; bnez at; nop; li`) -> the clamp as a select with the limit first, `c = x > 15 ? 15 : x;`,
  not `if (c > 15) c = 15;`. Look for this before `#pragma opt_returnloopdepthinstatementvalue on` and before an `if (0)` block.
- `[flow]` a loop with an early exit: the original pads its labels and leaves the switch's default `b` with a `nop`, ours drops the pads and fills the `b` -> the whole loop in
  an inline, the exit a `return` (func_00166C40, 83.7% -> 95.9%). The opposite direction of the `if (0)` idiom.
- `[regs]` a compiler-made copy (`daddu v1, t2` of an s16 local at the first compare) must take the lower register, and `regwhatif.py` wants it numbered after a named value: give
  each stuck value of `--passes` a local of its own in that branch, all at the same time; one alone may score lower (func_001F6A10).
- `[regs]` a key curve with prev in f2 and `s[1]` loaded before `s[3]`: `d = s[0] - prev; u = (t - prev) / d;` and `u * u` written out, no `u2`.

### For the apply part

- `check_fixes.py --apply` with the four files; no `config/units.csv`, prototype or header change.
- By hand: the old "NON-MATCHING" / "parked" mentions - tu_001F5F00's head comment (line 16), the "twins ... 97.3%" remark at D_0038E800 in tu_002C2160,
  `docs/guide/idioms.md` line 5754 ("the parked twins func_002C44C0 / 0x2C4840").
- Linkage: func_002C44C0 and func_002C4840 are called only from their own unit (`tools/refs.py`): static candidates, not tried. func_001F6A10
  (sc_ctrl, tu_001DB650) and func_00166C40 (MotionManager, tu_00167600) stay global.

### For the next review

- Queue an apply part for the four fix files.
- **Lead:** func_00166FC0 (tu_001652F0, 72.4%, the unit's last asm function): its header lists the same misses this part solved (the motion lookup's registers, prev in f2
  and u2 in f3) and names func_00166C40 as its sibling. Forms to take: t165_anm, the curve and the locals of `staging/fixes/tu_001652F0__func_00166C40.c`, the key
  loop as an inline. Its header says inlines were worse, but not with this curve.
- func_002C7B50 and func_001A4250 name the padding pragma: check their clamps for the select form first.
- The full build was not run (harness-only).

## Part I

### Summary

func_0029A6F0 (PartsSugo6, 0x140, writes the pad set-up work copy back into a player's record; parked at 39.7%) **MATCH**:
`staging/fixes/PartsSugo6__func_0029A6F0.c`, no edit outside the function. After it the unit has two asm functions left (func_00298590, func_0029C020).

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/PartsSugo6__func_0029A6F0.c
MATCH        staging/fixes/PartsSugo6__func_0029A6F0.c  78/78  marker -1 line, desc +2 lines
unit PartsSugo6: 85/85 MATCH, data OK
```

| address | size | was | sweeps | what made it match |
| --- | --- | --- | --- | --- |
| 0x29A6F0 | 0x140 | 39.7% | 12 (5046 versions, 3016 of them one pragma sweep) | the twin's flags (51.3%, all 78 instructions right, order wrong), then each button's value and offset through two locals set again for every button |

The item allows three forms and the brief 8 runs for a small function; I went over both, because from 51.3% on only the order was left.

### func_0029A6F0

- The twin's form (enum locals, `? 1 : 0` through the record each time, no pragma) gives the original's instructions, but only the first 17 are in its order.
  Int locals set by `== 0 ? 1 : 0` do the same as the enum locals; int locals set by a plain `== 0` lose one `sltu`.
- What was left: ours computes the buttons' base (`addiu v1, a0, 0x2E48`) before the first offset is loaded, the original after it. The base in a
  local, written out each time, from an inline, or assigned inside the first store: all 51.3%. So did 600 versions of `order_sweep.py` with a local of its own
  for every value, offset and address, and no single pragma got above 52.5%.
- `o = D_003690F0[n] + 5;` with **one** `o` for all eight buttons: 83.3%. The value in one `v` as well, set before `o`: MATCH. Where the base is set (before the first button,
  in the middle of it, or written out each time) then makes no difference. `v` alone was not tried, and I did not look at the compiler's stages of the matching version.
- The twin func_001EA8C0 matches without the two locals.

### Idioms

- `[order]` a run of like statements `*(T *)(TABLE[n] + c + base) = src[n]`, all instructions right, the base's `addiu` too early and the loads in another order -> the value and
  the offset in two locals reused by every statement, `v = src[n]; o = TABLE[n] + c; *(T *)(o + base) = v;`. A local of its own per statement does
  nothing (func_0029A6F0, 51.3% -> MATCH).

### For the apply part

- `check_fixes.py --apply` with the one file; no `config/units.csv` or header change.
- Linkage: only func_0029A830 of the same unit calls it (`tools/refs.py`). Tried in a copy of the unit as `static`, with the prototype above func_0029A830
  (`void func_0029A6F0(int j);  /* asm, below */`) removed: every function still matches. If it stays global, that comment is out of date.
- By hand: the unit's head comment (line 8) lists it as parked.

### For the next review

- Queue an apply part for the fix file.
- Lead (not tried): parked `[order]` files with a run of like statements whose instructions are all right: the reused locals. An order sweep cannot find this form, it
  only moves statements.
- The full build was not run (harness-only).

## Part J

### Summary

func_00218550 (MiniMap, 0x6C0, puts a small marker on the map of each player whose officer has item kind 0x27; parked at 74.2%): **MATCH**,
fix file `staging/fixes/MiniMap__func_00218550.c`. No edit outside the function, and the old pragma (`opt_propagation off`) is gone. It was the
unit's last asm function.

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/MiniMap__func_00218550.c
MATCH        staging/fixes/MiniMap__func_00218550.c  430/430  marker -1 line, head +66, desc +2 lines
unit MiniMap: 25/25 MATCH, data OK
```

| address | size | was | sweeps | what made it match |
| --- | --- | --- | --- | --- |
| 0x218550 | 0x6C0 | 74.2% | 6 (242 versions) | the marker block in the form of the matched func_00181470, the second map through its own symbol, one of the two item reads with an unsigned index |

The item allows three forms; I went past that because each sweep raised the score.

### func_00218550

The lead of Part G (the reassigned variable) was right about the miss, a product the original computes again, but not about the form: `n = D[0];
n = ...chara[n]...` scores the same as without it (93.7%). What moved the score:

| step | score |
| --- | --- |
| the parked version | 74.2% |
| the marker block as an inline with one arm per map (func_00181470's form: symbols of the first map's members, early returns), with the old pragma; the first half then matches | 87.9% |
| the second map as `(MnMap *)D_0058DE30` in the function and in the inline, no pragma | 93.7% |
| one of the two item reads with an unsigned index | **MATCH** |

- Without the pragma all that was left at 93.7% was the character's address (`sll` / `subu`), shared by ours and computed twice by the original. The
  unsigned index may be on either read: `mn_has(u32 ch)` or `chara[(u32)D[0]]`. On both, it is shared again.
- With the second map as `&MN[1]` the inline's copy of the pointer (`daddu a0, s0`) is missing and f260 / f264 are not loaded again.
  The symbol in only one of the two places: 93.0%.
- Needed, each checked by taking it out: `D_0058DE30` declared as bytes (as `MnMap []`: 95.4%), the `(f32)` casts on sy (the parked header's "no change"
  was for the old structure), and the second item read through the cast view `MN_GS` (`D_004DEAB0.chara` puts the offset into the symbol: 2 immediates differ).
- Not needed: reading the point a second time in the inline's arms, which func_00181470 does.

I did not look at the compiler's stages, so why the symbol's type and the casts matter is not known.

### Idioms

- `[code]` a table element's address (`sll` / `subu` chain) computed again for a second read of the same index, ours shares it -> an unsigned index in one
  of the two reads (an inline's `u32` parameter is enough). A third solved case of "a duplicated expression the original does not CSE"; the same rule as
  the index's "x and z of one table cell" line, which should also be named under the duplicated-expression line.
- `[code]` a copy of a struct pointer (`daddu a0, s0`) before an inlined block and its members loaded again, ours uses the one pointer -> the object
  through its own symbol (`(T *)D_0058DE30`, a byte array) in the caller and in the inline, not `&TABLE[1]`.

### For the apply part

- `check_fixes.py --apply` with the one file; no `config/units.csv` or header change.
- By hand: the unit's head comment (its count, and func_00218550 in the parked list). The fix's `func_00191070` prototype makes the one further down in the file
  (above func_0021A820's prototype) a duplicate: remove the later one.
- Linkage: stays global (func_00197620 of tu_00196E60 calls it, `tools/refs.py`).
- D_0058DBA8, D_0058DDE4, D_0058DE00 and D_0058DE04 are now declared in two C files (tu_00181470.c, MiniMap.c), D_0058DBA8 with each file's own buffer type,
  and D_0058DE30 is `ScMap` in sc_ctrl.c but bytes here. They stay local unless the map types are joined; not tried.

### For the next review

- Queue an apply part for the fix file (item 311 Part H covers it).
- How the model was found: `card.py` named func_00181470 only as "none at 0.40 or more (best 0.27)", but its data table listed four symbols that only
  tu_00181470 also uses. For a parked function without a twin, the one other unit that uses its rarest data symbols is worth reading first.
- The full build was not run (harness-only).

## Part K

### Summary

func_00166FC0 (tu_001652F0, 0x3D0, the pose of a character's first bones at the current frame; parked at 72.4%): **MATCH**, fix file
`staging/fixes/tu_001652F0__func_00166FC0.c`. No edit outside the function. It was the unit's last asm function.

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001652F0__func_00166FC0.c
MATCH        staging/fixes/tu_001652F0__func_00166FC0.c  243/243  marker -1 line, head +56, desc +3 lines
unit tu_001652F0: 10/10 MATCH, data OK; new data items: .rodata +1 (the unit's config/units.csv row may need a data range: ...)
```

| address | size | was | sweeps | what made it match |
| --- | --- | --- | --- | --- |
| 0x166FC0 | 0x3D0 | 72.4% | 4 (132 versions, the last one a check of what is needed) | the unit's t165_anm and the loop of t165_keys as an inline that takes the character and picks bones and time itself |

### func_00166FC0

| step | score |
| --- | --- |
| the parked version | 72.4% |
| the unit's matched forms: t165_anm, the key loop of t165_keys as an inline, the root bone block of func_00166280 | 91.8% |
| `r` declared before `i` for the last loop | 97.1% |
| the inline takes `o` and has `bones`, `h`, `p`, `t` as its own locals | **MATCH** |

- With the bones as an argument of the inline the bones and the loop counter swap t2 / t3 whatever the argument order, the place of the declaration or a
  copy (36 versions, all 97.1%). The loop written out in the function's body matches too (five declaration orders, all MATCH); I took the inline because it is the
  unit's form.
- In the inline the bones must be picked before `h`; after `h`, `p` and `t`: 93.8%.
- Needed, each checked by taking it out of the final version: `ty = type;` (without: 97.1%), `!(lim < k)` (`k <= lim`: 97.1%), the difference in a local d
  (97.9%), `u * u` written out (with u2 and no d: 95.1%), the second name of the action (`Act *c = act;`, 95.9%), `r` before `i` (94.7%).
- t165_mtx as an inline for the last loop was dropped: MWCC then calls vu0Micro50 instead of inlining it. The same happens to t165_anm when its call stands in
  t165_pose's argument list.
- The item's "key loop in an inline that returns" does not apply here: this loop has no early exit. What carried over from func_00166C40 is t165_anm and the curve.

### Idioms

- `[regs]` a pointer picked just before an inlined loop and that loop's counter swapped, and no argument or declaration order changes it -> let the inline pick
  the pointer itself from the object it is given (or write the loop in the body), so that it is a local and not an argument (func_00166FC0, 97.1% -> MATCH).
- `[calls]` ours calls a small inline that it inlines elsewhere -> its call stands in another inline's argument list, or inside another inline: give the result
  a local in the outer function, or write that block out.

### For the apply part

- `config/units.csv`: the unit's .rodata range becomes `0x376ED0-0x376F08` (now `0x376ED0-0x376EF0`; the jump table at 0x376EF0 comes from C). This agrees with the
  file map's .rodata row and with the next unit's range (Weapon starts at 0x376F08).
- `check_fixes.py --apply` with the one file; no header or prototype change (MotionManager.c's local prototype already has `Chara *`).
- By hand: the unit's head comment (the .rodata 0x376EF0-0x376F08 "stay asm" remark).
- Linkage: stays global (func_00178440 of MotionManager calls it, `tools/refs.py`).

### For the next review

- Item 311 Part H covers the fix file; it needs the `config/units.csv` change above in the same commit.
- The full build was not run (harness-only).
