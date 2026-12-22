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

## Part B

### Summary

func_0029B250 (PartsSugo6, 0x7C0, 493 insns; never tried) written from the asm: **MATCH**. Fix
file: `staging/fixes/PartsSugo6__func_0029B250.c`. It needs **four edits outside the function
before `--apply`** (below); against the live unit as it is it does not compile to a match.

Check (`scratch_b312b/u/PartsSugo6.c` = the live `src/PartsSugo6.c` with only edits 1 and 2,
`diff` checked; the live `include/`; together with Part A's fix file):

```
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b312b/u/PartsSugo6.c staging/fixes/PartsSugo6__func_0029B250.c staging/fixes/PartsSugo6__func_002933F0.c
MATCH        staging/fixes/PartsSugo6__func_0029B250.c  493/493  head +12, desc +1 line
MATCH        staging/fixes/PartsSugo6__func_002933F0.c  430/430  desc +1 line
unit PartsSugo6: 81/81 MATCH, WARNING: undefined symbol(s) no game symbol has ...: dpmul; new data items: .data +1, .sdata +1
fix files: 2   MATCH 2
```

The WARNING is edit 3 and the new data items are edit 4. `--data` on the patched copy: every item
and all three layouts OK, the new ones `.data` 0x30 @ 0x36CB20 and `.sdata` 8 @ 0x39C188. The
link itself was not tried (harness only).

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x29B250 | 0x7C0 | 5 rounds (4, 15, 44, 4 + 4 versions, the final file) | the float parameters of func_0028D090 before its ints, func_0029A5C0's result in the flag, PsBox for the rectangle, an `int i` of its own in state 2 |

What it is: the drawing side of the pad set-up panel whose input func_0029A830 handles (state
D_005C1290.f591); its twin in the settings screen is func_002FF2A0 / func_002FF790
(tu_002F9D10), which gave the arguments of the draws and the key-row loops.

How it got there: 95.9% (first draft), 99.2% (PsBox, `int i`), MATCH (the prototype).

### Edits outside the function (before `tools/check_fixes.py --apply`)

1. `src/PartsSugo6.c`, definition of func_0028D090: `(int i, s16 *r, u8 *a, f32 sx, f32 sy, int b,
   int c)` (was `int b, int c, f32 sx, f32 sy`). Still MATCH; func_0029B250 is its only caller.
2. `src/PartsSugo6.c`, definition of func_0029A5C0: `static int` (was `static void`), no return
   statement. Still MATCH, and so is func_0029A830, its other caller.
3. `config/symbol_addrs.txt`: `dpmul = 0x1251C0; // type:func`, next to dpdiv (MWCC emits
   `jal dpmul` for a double product; the callers of func_001251C0 are otherwise asm only).
4. `config/units.csv`, PartsSugo6: `.data` 0x36CB10-0x36CB20 -> 0x36CB10-**0x36CB50**, `.sdata`
   0x39C138-0x39C188 -> 0x39C138-**0x39C190** (this is the end of the file map's `.sdata` row).

Then configure, `--apply`. Linkage: static (its one caller is func_0029C7A0, same unit, asm).

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[order]` `lw a0; daddu a3, 0; sb; daddu t0, 0` before a `jal` where ours has the zero first: the
  callee's float parameters stand before its trailing ints (the func_0028CF00 rule). 99.2% ->
  MATCH; with one int before the floats 99.6%. Eleven spellings of the call and its stores did not
  move it.
- `[flow]` `beqz v0` on a value from the call before a switch, while a case that falls through makes
  another call in between: one local takes both results (`done = f(); switch (st) { case 0: done =
  g(j); case 1: if (done)`), g being an `int` function that falls off its end.
- `[order]` a four-s16 template copied as `lh 4; lh 0; lh 2; sh 4; lh 6`: a struct of four s16
  (`PsBox r = {...}`); an `s16 r[4] = {...}` loads 0, 2, 4, 6.
- `[regs]` one of several look-alike loops has its counter and its walking pointers in other
  s-registers: that case block has an `int i` of its own (95.9% -> 98.4% with nothing else).
- `[calls]` `jal func_001251C0; jal dptoul` on constants 0x40600000 / 0x3FF00000 / 0x3FE00000
  shifted up by 32: `u8 = 128.0 * (i == k ? 1.0 : 0.5)`.

### Remaining in the unit

`INCLUDE_ASM` once Parts A and B are applied: func_00293B70, func_002952B0, func_0029C7A0 (Parts C
to E), and the parked func_00298590, func_0029A6F0, func_0029C020.

### For the next review

- The apply part for this file is more than `--apply`: edits 1 to 4 first. Promote it alone, or
  after Part A's file, so that a sha1 miss names it.
