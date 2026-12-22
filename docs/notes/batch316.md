# Batch 316 (harness-only study): fresh functions from the asm

## Part A

### Summary

func_0029E680 (SceneTitle, 0x630, never tried before): **MATCH**, fix file
`staging/fixes/SceneTitle__func_0029E680.c`. It draws the chosen menu entry while it slides from
its place on the menu's curve to x 256 (phase 0xE).

**One edit outside the function comes first**: the typedef `StV3` with its comment and the extern
line of `D_0038D3D0` / `D_0038D430` (above the macro `ST_V3`) move up above func_0029E680. Without
it the function does not compile. Checked against a copy of the live unit with only that move:

```
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b316/SceneTitle.c staging/fixes/SceneTitle__func_0029E680.c
MATCH        staging/fixes/SceneTitle__func_0029E680.c  394/394  head +34, desc +2 lines
unit SceneTitle: 62/62 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x29E680 | 0x630 | 5 | the model func_00352740 (tu_00352680: cubic Bezier weights, matrix copy, `vu0ApplyMatrix`); the three forms below |

### What the four VU0 functions of the unit share (Parts B, C and func_002A1970)

All four read `D_0038D390` (13 points `{s16 x, y}`, four cubic segments, shared end points). The
start of func_0029F470 (read only to its first segment) is the same code with 30.0 and
`3 - f5 / 10` added. Start from the fix file's `StPt`, `StMat`, `st_is1`, `ST_SEG`, `st_out`:

- The curve is **not** one inline: `vu0CopyMatrix` / `vu0ApplyMatrix` then stay calls (one inline
  level too many, `index.md` has the line). Written in the function with the macro `ST_SEG(k)`.
- Declaration order `x, y, r, q (weights), out, m, m2` gives the stack layout.
- When several fix files go in, `ST_SEG` and the types stand once, above the first of them.

### Idioms

- `[order]`/`[regs]` a rounded value stored to a rect, built from a value the rect also gets
  (`lh x; ...; sh`, a constant's `lui` in v1, ours in a3) -> store it first and read it back:
  `r[0] = x; r[1] = y; r[0] = r[0] * s + 256.0f * (1.0f - s); r[2] = -1; ...`. The place counts:
  after `r[1]`, before `r[2]` (after `r[3]` 97.5%). Locals, inlines and 24 store orders gave no gain.
- `[flow]` `xori v1, a0, 1; sltiu v1, v1, 1; beqz v1` for `f == 1 ? 3 : 2`, ours `bne` -> the test
  in an inline returning **u8** (`return f == 1;`; with an int return it still folds).
- `[flow]` `c.le.s 0, t; bc1t` / `c.lt.s 1, t; bc1t` that skip the arm -> `if (0.0f > t)` /
  `if (1.0f >= t)`, the constant on the left; `!(t >= 0.0f)`, `!(t > 1.0f)` and `t <= 1.0f`
  turn the operands round and give `bc1f`.

### For the next review

Nothing to decide. The real-build item that applies this file has to do the `StV3` move first.

## Part B

### Summary

func_0029F470 (SceneTitle, 0x690, never tried before): **MATCH**, fix file
`staging/fixes/SceneTitle__func_0029F470.c`. It draws the chosen menu entry at x 256 while it fades
out (phase 0x10): width 1 to 3, height 1 to 2 and down to 0.

**Three edits outside the function come first** (none changes code): the `StV3` typedef and extern
line move up (the same move as Part A's), the inline `st_fmax` moves up with them, and a prototype
`static void func_002A7610(int i, s16 *pt, int a, int c, int b, f32 sx, f32 sy);` stands above the
function. Checked against a copy of the live unit with only these edits, alone and with Part A's file
(live `include/`):

```
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b316b/SceneTitle.c staging/fixes/SceneTitle__func_0029E680.c staging/fixes/SceneTitle__func_0029F470.c
MATCH        staging/fixes/SceneTitle__func_0029E680.c  394/394  head +34, desc +2 lines
MATCH        staging/fixes/SceneTitle__func_0029F470.c  417/417  dup -6 (StPt, StMat, D_0038D390, st_is1, ST_SEG, st_out), desc +2 lines
unit SceneTitle: 63/63 MATCH, data OK
fix files: 2   MATCH 2
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x29F470 | 0x690 | 3 | Part A's file with a new tail; `v` declared before `s`; the store order `r[1], r[0], r[2], r[3]` |

### Idioms

- `[regs]` two float locals computed one after the other hold each other's register (f1 / f2) ->
  declare them in the other order and assign them in the original's order (`f32 v; f32 s; ... s = ..;
  v = ..;`). `tools/regwhatif.py` said "swap the numbers of r32 and r33". It also gave back the one
  `nop` ours was short of.
- `[code]` one `nop` more than the original around `mul.s; adda.s; madd.s` of `a + b * w * w` with
  `w = v - 1.0f` -> write `(v - 1.0f)` twice in the expression, not `v -= 1.0f` before it.
- `[order]` a rect with a constant x and a computed y -> `r[1] = y` before `r[0] = 0x100`
  (96.9%; `r[0]` first 95.4%, the two -1 first 94.7%, all with the register swap still open).

### For the next review

Nothing to decide. Parts A and B are best applied together: one move of `StV3` and `st_fmax`. For
Parts C and D: `st_out` with an unused `x` leaves a lone `addiu` of its address, as the original has.
