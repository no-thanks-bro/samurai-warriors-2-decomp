# Batch 304 - harness-only study: fresh functions from the asm

## Part A

### Summary

func_001B75D0 (tu_001B5390, 0x16E0, 1464 insns; never tried) written from the asm: **MATCH at the
second compile run**. Fix file: `staging/fixes/tu_001B5390__func_001B75D0.c`.

Check (against the live `src/tu_001B5390.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001B5390__func_001B75D0.c
MATCH        staging/fixes/tu_001B5390__func_001B75D0.c  1464/1464  head +14, desc +1 line
unit tu_001B5390: 42/42 MATCH, data OK
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x1B75D0 | 0x16E0 | 2 | the unit's func_001B97C0 (glyph strip, colours, UVs, `else return;`) + func_001B70C0 (the corner through VU0, `t1b5_scr`); `(f32)(1.1666666f * q.y)`; in state 7 c->x read into an int first |

What the function is: the font callback of the text in the windows of slots 0 / 1 (func_001B8CB0
sets it). `c->f00` is the address of the slot number (`&i` in func_001B8CB0), the entry
`W.e[*(int *)c->f00]`. States 2 and 4..6 draw the glyph plainly, 7 squeezes it to its bottom edge
(top y + h * (1 - time), height h * time), any other state draws nothing.

How it got there: the card's twin (func_001BDA90, similarity 0.27) was not used; the models were
the unit's two other font callbacks, found by the shared D_0039C3C8 / D_0047C0A0 and the callees
func_00105C70 / func_00105D10. Run 1 (4 versions): 96.0% `[code]` with the macro form, 23.9% with
the inline form. Run 2 (20 versions): both casts + `x = c->x;` before y = MATCH (four equal
spellings of the y expression; the fix file has the plainest).

Edits outside the function: none in `config/`, no data of its own, no prototype change. Linkage:
only func_001B8CB0 in this unit takes its address (`tools/refs.py`) - a static candidate, not
tested; the unit's other callbacks are global. After it is applied, `/* font callback (asm) */`
at its prototype above func_001B8CB0 is stale (`tools/tidy_comments.py`).

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[code]` / `[regs]`: `mul.s fd, const, y` with the constant first, and in `0.5f * (k * y)` the
  first product finished before 0.5f is loaded: a cast on the inner product, `(f32)(1.1666666f *
  q.y)` - also where the product is the whole right side. Without it the operands come out
  swapped (`y * k`; writing `y * k` gives the same swapped form).
- `[calls]` vu0FTOI4Vector called instead of inlined: one inline level too many (an inline around
  an inline that calls the vu0.h inlines); make the outer one a macro with block-local variables.
- `[code]` an int load in the delay slot of a u32 -> f32 conversion's `bltz`, its `cvt.s.w` after
  the conversion: the value is read into an int local before the statement with the conversion
  (`x = c->x; y = c->y + (int)((f32)(u32)c->h * ..); pos.x = (f32)x;`).

### Remaining in the unit

func_001BBBA0 and func_001BF3A0 are still `INCLUDE_ASM` in `src/tu_001B5390.c`.

### For the next review

- `tools/card.py` named only func_001BDA90; the real models were same-unit functions that share
  both callees and the callback role. Batch 293's planned "same unit" line should also catch a
  function with only two callees when both are shared (its rule is three or more).
