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
