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

## Part B

### Summary

func_001769A0 (MotionManager, 0xD00, 829 insns; never tried) written from the asm: **MATCH at the
fourth round of variants**. Fix file: `staging/fixes/MotionManager__func_001769A0.c`.

Check (against the live `src/MotionManager.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/MotionManager__func_001769A0.c
MATCH        staging/fixes/MotionManager__func_001769A0.c  829/829  head +38, desc +1 line
unit MotionManager: 43/43 MATCH, data OK
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x1769A0 | 0xD00 | 4 rounds (32, 2, 24, 7 versions) | MiniMap.c's pad test (mn_pb / mn_pok), int / u32 locals for the pad values, the button loop with its own counter and its table pointer declared in the body |

What the function is: the pad input of player k -> the movement of his character. The left stick
or the direction buttons, turned by the current camera's heading, and the buttons through the
player's button table (GameState + 0x2E1C) go to func_00150660; the pressed direction buttons set
0x800 .. 0x4000 of f13C; the characters 0x89 + 3 * k + i copy or clear f1D0 / f13C.

How it got there: round 1 93.5% (the three stack objects in reverse order), round 2 95.9%,
round 3 99.3% (u32 button words, own counter), round 4 MATCH. The twin func_0021CC70 gave the
pad test only; its macro (float arguments first) has no counterpart here.

Edits outside the function: none (no data, no linkage, no prototype change; it stays global,
StateBattle.c and the asm func_0025F040 call it). The camera is read through a cast
(`MMP_CAM(0x1C0)`) because struct MmCam is defined below the function; after the apply the struct
could move up and the macro go (not tested). `/* asm */` at its prototype in
`include/MotionManager.h` is stale then.

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[code]` `daddiu v0, zero, 0x80` for the default of a pad stick read, **without** the
  rebuildconditionals pragma: a u8 inline that returns early (`if (!ok(n)) return 0x80; return
  ..;`), or its if / else into a u8 local, over the two-level pad test (mmp_on / mmp_ok), its
  result kept in an `int` local. The pragma on or off gives the same code here.
- `[code]` an extra `andi rX, 0xFF` at each use of a u8 inline's result: the result is kept in a
  u8 local; make it int (64.6% -> 93.5%; the pad index the same, 89.8%).
- `[order]` `andi v0, 0xFFFF` of a u16 inline's result right after the call's code (in the delay
  slot of the next inline's first branch), ours both masks at the end: a u32 / int local, not u16.
- `[order]` / `[regs]` a loop preheader with the hoisted constant 1 (`addiu a0, zero, 1`) before
  the table address, ours after it: declare the table pointer inside the loop body (`u8 *it =
  T->it[k]; int b = it[j];`) - MWCC hoists it itself, after j = 0. Set in the for-init 99.3%,
  before the loop 99.4%, no pointer at all 98.1%.
- `[regs]` two loops in one function, the first one's counter in a register too low: give each
  loop its own counter (97.7% -> 99.3%).

### For the next review

- func_0034CC10 (tu_0034B300, parked at 97.6% on the same `daddiu 0x80` select, and on the a0 / a1
  numbering of padn_ok's pointer): its attempts all use types.h's padn_ok. The two-level pad test
  of this function has no such pointer and gives `daddiu` without the pragma - one run with
  these inlines is worth it (a lead, not tested). PartsSugo6 func_00299650 has the same select.
