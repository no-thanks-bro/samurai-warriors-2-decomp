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
