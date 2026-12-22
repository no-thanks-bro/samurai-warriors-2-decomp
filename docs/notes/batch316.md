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

## Part C

### Summary

func_0029ECB0 (SceneTitle, 0x7C0, never tried before): **MATCH**, fix file
`staging/fixes/SceneTitle__func_0029ECB0.c`. It draws the chosen menu entry at x 256 and three glow
copies that grow to 10, 5 and 3 times its size while they fade out (phase 0xF).

**Edits outside the function come first**: Part B's moves (`StV3` with its extern line, `st_fmax`) and
**a new parameter order of func_002A7610**, floats before the two trailing ints, in its definition and
in a prototype above func_0029ECB0:
`static void func_002A7610(int i, s16 *pt, int a, f32 sx, f32 sy, int c, int b);`
No C function in `src/` calls it yet. **Part B's fix file was changed to this order** (header and call;
it still matches), so its prototype line in the Part B section above is superseded. Checked against a
copy of the live unit with only these edits (live `include/`), the three files together and this one alone:

```
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b316c/T.c staging/fixes/SceneTitle__func_0029E680.c staging/fixes/SceneTitle__func_0029ECB0.c staging/fixes/SceneTitle__func_0029F470.c
MATCH        staging/fixes/SceneTitle__func_0029E680.c  394/394  head +34, desc +2 lines
MATCH        staging/fixes/SceneTitle__func_0029ECB0.c  495/495  dup -6 (StPt, StMat, D_0038D390, st_is1, ST_SEG, st_out), desc +2 lines
MATCH        staging/fixes/SceneTitle__func_0029F470.c  417/417  dup -6 (StPt, StMat, D_0038D390, st_is1, ST_SEG, st_out), desc +2 lines
unit SceneTitle: 64/64 MATCH, data OK
fix files: 3   MATCH 3
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x29ECB0 | 0x7C0 | 4 | Part A's file with a new tail (99.6% on the first run); then func_002A7610's parameter order |

### Idioms

- `[order]` `mov.s f13, f12; jal; addiu t0` (the last int in the delay slot), ours `addiu t0; jal;
  mov.s` -> the callee's floats before its trailing ints (the known rule, `index.md` "the int in the
  delay slot"). Eleven spellings of the call (locals, inlines, blocks) moved nothing. Floats before
  the last int alone match too; before both was chosen because func_002A76E0 has that order.
- `[code]` a grey level into four colour bytes -> one float local, `c[0] = v; ... c[3] = v;` (one
  conversion a byte). `64.0f - 64.0f * s * s` gives the `adda.s; msub.s`; `64.0f + -64.0f * s * s`
  gives `madd.s` and three instructions more.

### For the next review

Nothing to decide. Apply Parts A, B and C together, with the new parameter order. func_002A7670 (the
same wrapper with one more int) still has its floats last: if a caller shows this `[order]` miss,
change it the same way. func_002A1970 calls func_002A7610 twice: use the new order there.

## Part D

### Summary

func_002A11B0 (SceneTitle, 0x7C0, never tried before): **MATCH**, fix file
`staging/fixes/SceneTitle__func_002A11B0.c`. It draws pack image 0x3F centred on x, y at twice its
size; over t 0..1 it fades in, then grows to double that size while it fades out.

**No edit outside the function is needed.** Written `static` like its siblings (its only caller is
func_002A1970, asm, this unit). Checked against the live unit alone, and with Parts A, B and C's files on a
copy with the edits those need (all four MATCH, unit 65/65, data OK):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/SceneTitle__func_002A11B0.c
MATCH        staging/fixes/SceneTitle__func_002A11B0.c  494/494  head +28, desc +2 lines
unit SceneTitle: 62/62 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2A11B0 | 0x7C0 | 4 | the model `t1b5_scr` / `T1B5_PT` (tu_001B5390.c, func_001B75D0) for the four corners; func_002A0C60 for the packets; then the place of the alpha and colour statements |

### Idioms

- `[order]` / `[regs]` / one `nop` short in a block of GS words (UV stores first, the four colour
  stores last, the alpha's `trunc.w.s ... mfc1` in the middle of the UV words) -> the alpha in an int
  local **before** the UV words, the colour word into a u64 local **after** them, then the four
  stores (100%; the conversion inside the colour expression at the same place 96.0%, the colour
  before the UV words 93.3%). One sweep over the places of the two statements found it.
- `[code]` `mtc1; nop` where the original has a second `lwc1` of an int local whose address was
  taken -> `w *= 2.0f; h *= 2.0f;`, not `w = (int)((f32)w * 2.0f)`.
- `[flow]` a clamp `c.le.s 1, s; bc1t` -> `if (1.0f > s) { s = 1.0f; }` (Part A's rule: the constant
  on the left); an fmax inline gives other branches.

### For the next review

Nothing to decide. `t1b5_scr` / `T1B5_PT` now has the same code in tu_001B5390.c and here (MiniMap.c and
PartsSugo6.c hold the 1936-only form): a candidate for a shared header. func_002A1970 calls this
function with two s16 values and a float.

## Part E

### Summary

func_001B04F0 (cmnparts, 0x620, never tried before): **MATCH**, fix file
`staging/fixes/cmnparts__func_001B04F0.c`. It writes one glyph (code a + 0x297: texture, RGBAQ, two
ST and two XYZ2 words) into the sprite packet p, gives its advance to `*out` and returns 1.

**One edit outside the function comes first**: its prototype near the top of `src/cmnparts.c` becomes
`int func_001B04F0(u64 *p, int a, QVec *v, int col, int alpha, int e, u32 *out, f32 sx, f32 sy);`
(it was `void` with `int f`; `src/tu_00268030.c` already has this form). Its caller func_001B0B10 still
matches with it. Checked against a copy of the live unit with only that edit (live `include/`):

```
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b316e/cmnparts.c staging/fixes/cmnparts__func_001B04F0.c
MATCH        staging/fixes/cmnparts__func_001B04F0.c  392/392  head +26, desc: the unit's comment above the tag kept
unit cmnparts: 36/36 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x1B04F0 | 0x620 | 4 | the parked sibling func_001AF990's draft (its inline `cp_font_tex`), then the three forms below |

Global: asm callers in tu_001B5390 (func_001BBBA0) and tu_00268030 (func_00268A00).

### Idioms

- `[regs]` from the first instruction on, a record pointer live through the whole function in t2 / t3
  instead of v1, and a derived value (`c = id | 0x80000000`) used in two parts -> assign the **value**
  again before the second part (`c = id | 0x80000000; p[3] = tex(c); ...; c = id | 0x80000000;
  if (c & ...)`): 66.4% -> 97.2%. The repeat folds away and costs no instruction (a block-local copy
  with the same expression does the same). Assigning the pointer again also moves the colours, but
  leaves an extra `lui; addiu` (83.3%).
- `[order]` / `[regs]` `u = cell[i][0]; v = cell[i][1]` with the sum in a1 against v0, the `addu`
  operands swapped -> a local `u16 *g = (u16 *)((u8 *)fn->cell + i * 4);` and `u = g[0]; v = g[1];` (as
  font.c's FN_GLYPH_UV); `g = fn->cell[i]` and v read first do not.
- `[order]` in a `vftoi4` screen word (`lw z; sra; sw` against `lw y; lw z; lw x`) -> the conversion, `z >>= 4`
  and the XYZ word in an inline that returns the u64 (`p[6] = cp_xyz(&va);`), its result vector a local of
  the inline; five spellings written in the function did not move it.

### For the next review

**func_001AF990 (cmnparts, parked at 83.2%) is worth one real try**: it is this function's sibling
(opcodes 0.94, the same residual) and its header's last lead, "make the code's web later instead, so fn
stays one web", is the first idiom above. Not run here (it is marked PARKED and not in the item). Take
this fix file, with `id` as the parameter, `w = 0.0f` first, the test `id < 0x298` and `return w`. Its
match would open func_001AFF60 (97.5%) and func_001B0150 (90.8%), whose headers blame it. Both functions
then share CpIVec, CP_ST, cp_font_tex and cp_xyz: one copy, above func_001AF990.

## Part G

### Summary

func_001AF990 (cmnparts, 0x5D0, parked at 83.2%): **MATCH on the first form**, and with it as static C
func_001AFF60 (0x1F0, parked at 97.5%) is **MATCH** too. func_001B0150 (0x100) goes from 90.8% to 96.8%
next to them; it is a MATCH with the other argument order of func_001AF990's prototype, which
func_001AFF60 rules out - see below. Fix files `staging/fixes/cmnparts__func_001AF990.c`,
`staging/fixes/cmnparts__func_001AFF60.c`; `staging/improved/cmnparts__func_001B0150.c`.

**Two prototype edits near the top of `src/cmnparts.c` come first** (the second is Part E's):

```
static f32 func_001AF990(u64 *p, int id, QVec *pos, int col, f32 sx, f32 sy, int alpha, int f);
int func_001B04F0(u64 *p, int a, QVec *v, int col, int alpha, int e, u32 *out, f32 sx, f32 sy);
```

Checked in a copy of the live unit with those two edits (live `include/`), all three fix files at once:

```
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b316g/cmnparts.c staging/fixes/cmnparts__func_001AF990.c staging/fixes/cmnparts__func_001AFF60.c staging/fixes/cmnparts__func_001B04F0.c
MATCH        staging/fixes/cmnparts__func_001AF990.c  372/372  head +26, desc: the unit's comment above the tag kept
MATCH        staging/fixes/cmnparts__func_001AFF60.c  122/122  desc +2 lines
MATCH        staging/fixes/cmnparts__func_001B04F0.c  392/392  dup -6 ("vu0.h", CpIVec, D_00376C80, CP_ST, cp_font_tex, cp_xyz), desc: the unit's comment above the tag kept
unit cmnparts: 38/38 MATCH, data OK
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x1AF990 | 0x5D0 | 1 | Part E's fix file with its three idioms; `id` a parameter, `w = 0.0f` in the declaration, `id < 0x298`, `return w` |
| 0x1AFF60 | 0x1F0 | 1 round | the draft unchanged; the callee static C above it, its scales after `col` |
| 0x1B0150 | 0x100 | 1 round | not matched, 96.8% |

The round for the two callers compiled each once against four forms of the callee (the item said one
run each; the callee's form was the open question, so it is one round of four compiles per caller):

| func_001AF990 | func_001AFF60 | func_001B0150 |
| --- | --- | --- |
| global, scales last | 95.1% | 90.8% |
| global, scales after col | 97.5% | 90.8% |
| static, scales last | 97.5% | MATCH |
| static, scales after col | MATCH | 96.8% |

func_001AF990 itself is MATCH in all four. `tools/refs.py`: its only callers are these two, so static is
free. The set with the scales after col was chosen because func_001AFF60 is the larger one.

### Parked

- func_001B0150: 96.8% (4 bad, `[order]`): the two `mov.s` of the scales come between the integer
  arguments, the original has them after all of them. Lead (not tried, the runs of the item were used):
  move the scales in its **own** parameter list (`include/cmnparts.h`; callers in C: func_001B0250 and
  whatever else uses the header), or a third position in func_001AF990's prototype (between `alpha` and
  `f`, before `col`) that serves both callers.

### Idioms

- `[order]` delay slot of a call / `[code]` two extra `daddu` for a pointer the original keeps in a0
  across a call -> the callee is a static C function above the caller (measured here with a leaf: static
  alone took func_001B0150 from 90.8% to MATCH, func_001AFF60 from 95.1% to 97.5%). A parked caller
  whose header blames an asm callee is worth one run as soon as that callee is C.
- The position of the float parameters in the callee's prototype changes only the callers, never the
  callee: when two callers disagree, try both orders against all callers at once.

### For the next review

- An apply part for the cmnparts fix files (Parts E and G, three files, one group) can be queued for the
  real-build lane: the two prototype edits, then `check_fixes.py --apply`; it adds 0xDE0 bytes. The
  parked files of func_001AF990 and func_001AFF60 go with it; func_001B0150's parked file under
  `nonmatching/cmnparts/` is replaced by the improved one.
- func_001B0150 deserves one more short try after that (the lead above).
