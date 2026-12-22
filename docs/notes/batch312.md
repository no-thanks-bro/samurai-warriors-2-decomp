# Batch 312 (harness-only study): fresh functions from the asm

## Part A

### Summary

func_002933F0 (PartsSugo6, 0x6C0, 430 insns; never tried) written from the asm: **MATCH at the
third round of variants**. Fix file: `staging/fixes/PartsSugo6__func_002933F0.c`.

Check (against the live `src/PartsSugo6.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/PartsSugo6__func_002933F0.c
MATCH        staging/fixes/PartsSugo6__func_002933F0.c  430/430  desc +1 line
unit PartsSugo6: 80/80 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2933F0 | 0x6C0 | 3 rounds (8, 74, 17 versions) + 1 set of single-change checks | the sprite's x / width in int locals, the first x word through a u32 product, the pulse alpha in a local, r before q |

What the function is: a five-row menu panel of the board game with row `sel` highlighted. The
alpha comes from lerp[2] (0: nothing drawn); while that lerp is not running the cursor sprite
pulses between two GS ALPHA packets (as func_002916A0); with `lock` set rows 1 to 3 are dark; at
alpha 0x80 the selected row gets two flashes (func_001B1B30).

How it got there: 88.1% (first draft: constants in the row sprite), 93.3% (x and width as locals),
99.8% (the pulse alpha in a local, `(int)(x * 16) + 0x7000`), MATCH with the u32 product.

Edits outside the function: linkage only. It is `static` in the fix file: its one caller is
func_0029C7A0 of the same unit (`tools/refs.py`), still asm. No data range, prototype or
`#include` (func_001B1B30 comes from cmnparts.h, `ps_busy` stands above it in the unit).

### Forms that worked (one line each, for `docs/guide/index.md`)

The score is that of the matching version with only this form changed, unless it says "draft".

- `[code]` `addiu v1, zero, 0x70; addiu v1, v1, 0xC8; sll 4` where ours has one folded constant:
  a sprite's x and width in int locals (`int x = 0xC8; int w = 0x70;`), not literals in the macro
  (draft: 88.1% -> 93.3%). s16 locals give 92.1%, u32 ones 99.8%.
- `[referent]` `daddiu v1, zero, 0xC80; addiu v1, v1, 0x7000` (a constant x * 16 built with
  `daddiu`): `(int)((u32)x * 16) + 0x7000` with an int x; `<< 4` matches too. `x * 16 + 0x7000`
  gives 99.5%, `(int)(x * 16)` or `x * 16u` 99.8%, an s64 product 96.3%.
- `[order]` a float product and its `trunc.w.s` started before the position stores of a call that
  takes the result as its alpha: the int in a local before the stores (draft: 93.3% with it
  written in the call); a float local for the product
  97.7% (draft, before the u32 product).
- `[flow]` the 8-aligning `nop` before an else arm that sits between two calls: plain `if` / `else`
  on `sel == i` was right all along, the `nop` came back when the code before it had the right
  length. A ternary gives 95.1%, the arms swapped 99.3%.
- `[order]` two s16[4] rectangles filled before a call: r (screen) before q (texels); the other
  order 94.0%.

### Remaining in the unit

`INCLUDE_ASM` once this is applied: func_00293B70, func_002952B0, func_0029B250, func_0029C7A0
(parts B to E of this item), and the parked func_00298590, func_0029A6F0, func_0029C020.

### For the next review

- Nothing to decide. The fix file needs an apply part (standing line 3 of the real-build lane).
- PS_SPR_I is this row sprite with constants; parts B to E may need the same x / width locals and
  the u32 product where the asm adds x + w at run time.
