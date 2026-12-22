# Batch 320 (harness-only study): the fresh functions outside tu_00147B30

## Part A

### Summary

func_002B1D00 (SceneStageSel, 0x1290, never tried before): **MATCH**, fix file
`staging/fixes/SceneStageSel__func_002B1D00.c`. It draws the ring of the group pictures (game mode
D_004E2DC0 == 1): each entry of `glist` on a closed Bezier path, sorted by y, the chosen one last.

**Edits outside the function**: its prototype becomes `static` (the only caller is func_002B6D50, C,
same unit; `check_fixes.py` does it). The fix file's head brings the types SsPt / SsMat / SsKey, the
extern D_0038DC10 (`.rodata`, 13 points, stays in asm), the prototype of func_00118670 with the
unit's own record type, the inline `ss_out` and the macros `SS_CSEG` / `SS_CURVE`. No data range.
Checked against the live unit and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/SceneStageSel__func_002B1D00.c
MATCH        staging/fixes/SceneStageSel__func_002B1D00.c  1188/1188  proto static (line 129), head +61, desc +5 lines
unit SceneStageSel: 36/36 MATCH, data OK
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2B1D00 | 0x1290 | 4 + 2 for the clean fix file | SceneTitle's `ST_CURVE` (func_002A1970) with the control points copied by a loop: 94.3% on the first run; then the three idioms below |

### Idioms

- `[code]` `lh` from an int local's stack slot (`lh a0, 0x4BC(sp); addiu -0x59; sh`) where ours has `lw`
  -> the point is stored into the rect first and corrected there: `r.v[0] = x; r.v[1] = y; r.v[2] = -1;
  r.v[3] = -1; r.v[0] -= 0x59; r.v[1] -= 0x41;` (the first stores vanish). `(s16)x - 0x59` gives the
  `lh` with two registers swapped; the `-1` pair before or after the other four moves the loads.
- `[regs]` `slt at; bnez` on a `cond ? 3 : 1` argument where ours has `slt v0` -> the bound first,
  `w->gn / 2 <= i ? 3 : 1` (not `i >= w->gn / 2`): the loop rule holds for a select too.
- `[regs]` f8 / f9 swapped all through a loop (45 places, `regwhatif.py`: "swap the numbers of r34 and
  r35") -> the loop's float is a function-level local declared **before** the one that must get the
  lower register (`f32 t; f32 step;`), not a local of the loop.
- `[regs]` that float used again for the curve calls after the loop: 89.7% -> a variable of its own
  in that block (`f32 e`).

### For Part B (func_002B2F90)

By its calls and data it is this function's sibling for the stage list (game mode 0): the path table
D_0038DC10 with the same four segments and four-turn loops, func_00118670, vu0Micro00, the images by
func_002A76E0, plus func_002B05B0 / func_002B06D0 per entry, D_00378680 / D_004E2DC4 (func_002B1360's
`st` choice looks like the same code) and the small tables D_0038DD1C / DD20 / DD24 / DD3C. Start from
the fix file: `SS_CURVE(N, t)`, the declaration order (colours, x / y pairs, rect, places, keys, then q,
out, m per curve, the mc copies last), `f32 t; f32 step;`. Both fix files may carry the same head
(`check_fixes.py` leaves out what the unit already has word for word).

### For the next review

Nothing to decide.

## Part B

### Summary

func_002B2F90 (SceneStageSel, 0x14D0, never tried before): **MATCH**, two fix files that go in
**together**: `staging/fixes/SceneStageSel__func_002B2F90.c` and
`staging/fixes/SceneStageSel__func_002B05B0.c`. It draws the ring of the stage pictures (the stage
list `list` / `n` / `cur`), Part A's sibling.

**Edits outside the function**: func_002B05B0 (static, already C, its only caller is func_002B2F90)
takes the floats before the last two ints, `(int i, int j, s16 *pt, u8 *col, f32 sx, f32 sy, int c,
int b)` - its own fix file; it matches in both forms. The prototype of func_002B2F90 becomes `static`
(the only caller is func_002B6D50, C, same unit; `check_fixes.py` does it). The head is Part A's word
for word (left out where the unit has it) plus the extern D_0038DD1C (`.rodata`, 17 floats, stays in
asm) and the inline `ss_min` (EE `min.s`). No data range. Checked against the live unit and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/SceneStageSel__func_002B*.c
MATCH        staging/fixes/SceneStageSel__func_002B05B0.c  25/25
MATCH        staging/fixes/SceneStageSel__func_002B1D00.c  1188/1188
MATCH        staging/fixes/SceneStageSel__func_002B2F90.c  1332/1332
unit SceneStageSel: 37/37 MATCH, data OK
```

func_002B2F90 without the func_002B05B0 file: 98.1%.

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2B2F90 | 0x14D0 | 2 + the check of the fix files | Part A's fix file as the model: 98.6% on the first run; then the two forms below |
| 0x2B05B0 | 0x70 | (same runs) | was C already; parameter order only |

### Idioms

- `[order]` `mula.s s, b; madd.s (1 - s), a` where ours has `mula.s (1 - s), a; madd.s s, b` -> in a sum
  of two products the **second** one is the `mula`: write `(1.0f - s) * a + s * b`.
- `[order]` a call's `mov.s f12` before `t0` / `t1` with an int in the `jal` slot, ours the ints first ->
  the floats stand before the last ints in the callee's parameter list (as func_002B0480 / 04E0 / 0550
  of this unit); the callee's own code is the same in both forms.
- One table read as `lui %hi(D + 0)`, `(D + 4)`, `(D + 8)` with one index register: one array and
  `T[k]`, `T[k + 1]`, `T[k + 2]`; its first symbol (D_0038DD1C) is the array, the later ones are not
  objects of their own (D_0038DD3C is `T[8]`).

### For the apply part

Put the three SceneStageSel fix files in with one `check_fixes.py --apply`. By hand after it: the
unit's head comment still says func_002B1D00 / func_002B2F90 are not attempted (then 37 of 38 match,
func_002B5960 stays parked) and the comment above func_002B0550 calls its two callers asm.

### For the next review

Nothing to decide. Left in the unit after the apply part: func_002B5960 (parked, 63.8%).

## Part C

### Summary

func_0017DAE0 (tu_0017DAE0, 0x1BE0, never tried before; the unit's last asm function): **MATCH**, fix
file `staging/fixes/tu_0017DAE0__func_0017DAE0.c`. It draws one battle unit's markers on the
mini-maps: a player's horse, the dots of the unit or of its soldiers, the growing ring of a unit with
flag 0x200.

**Edits outside the function**: its prototype becomes `static` (the only caller is func_0017FD00, C,
same unit; `check_fixes.py` does it). The fix file's head brings the types TdaQuad / TdaBuf / TdaFl /
TdaMap / TdaCol (views of MiniMap.c's MnQuad / MnBuf / MnFlags / MnMap, as tu_00181470.c has them),
the extern D_0037BD40 (`.rodata`, 13 colours, stays in asm), the macro `TDA_QUAD` and four inlines.
No data range, no include. Checked against the live unit and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0017DAE0__func_0017DAE0.c
MATCH        staging/fixes/tu_0017DAE0__func_0017DAE0.c  1782/1782  proto static (line 191), head +161
unit tu_0017DAE0: 12/12 MATCH, data OK
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x17DAE0 | 0x1BE0 | 9 (four with a variants file of many versions) + 1 for the clean fix file | tu_00181470's func_00181470 as the model (marker quad, distance test, early returns), one inline per kind of marker: 76.1% on the first run; then the forms below |

### What moved the score

- 76.1% -> 80.8%: the two players' index as an if / else on the unit's enum, `D_004DEAB0.f44C0` in place
  of `D_004E2F70[0]` (the array form was hoisted out of the loop), the function as one if / else-if
  chain, `1.1666666f * ((f32)sy - d)` (idioms.md 7655-7660, third function).
- -> 93.6%: the colour copied **after** the two corner stores (`TDA_QUAD(...); c = D_0037BD40[..];`).
- -> 96.7%: `TdaFl *fl` set in the caller and passed to the inline next to `m` (the `addiu s0, s1,
  0x283` in the delay slot); the entry's character through a local; two declaration orders.
- -> MATCH: `0.5f - t` before `0.5f + t`, and the reassigned `t` below.

### Idioms

- `[code]` a product computed again after a float -> u8 cast (`mul.s f1, f3, f3` twice) where ours
  reuses the first -> reassign the variable for the second use: `al = (u8)(128.0f * (1.0f - t * t *
  t)); ... t = t * t; d = 12.0f * t;`. A no-op cast, an inline, `d = t * t; d = 12.0f * d` do not stop
  the reuse. (A case of the open class "a duplicated expression the original does not CSE".)
- `[order]` / `[regs]` a 4-byte colour struct's `lbu` / `sb` pairs mixed into the block before the first
  float constant, ours; the original loads the constants first -> the struct copy stands after the
  statement with the floats.
- `[regs]` `sw` spill where the original has `sq` -> the flag is an `int`, not the unit's enum.
- `[regs]` two float weights in each other's registers -> declare and compute the one that must get
  the lower number first (`f32 r; f32 p; r = 0.5f - t; p = 0.5f + t;`).

### For the apply part

`check_fixes.py --apply` with this one file; by hand after it: the unit's head comment still calls
func_0017DAE0 the giant INCLUDE_ASM ("11 of 12 functions C", "the giant, still asm"). tu_0017DAE0 is
complete then (12 of 12).

### For the next review

Nothing to decide.

## Part D

### Summary

func_0031B3D0 (tu_0030BFF0, 0x1DA0, never tried before): **MATCH**, fix file
`staging/fixes/tu_0030BFF0__func_0031B3D0.c`. It draws the text of a level plate: the item kind's name
sprite, then the numeral of its level (another texture at the kind's highest level), scaled by `s`.

**Edits outside the function**: none but the fix file's head: three `extern const` tables D_00398710,
D_00398800, D_003988A0 (`.rodata`, stay asm data) and the macros `T31B_SPR` / `T31B_TXT`. The unit's
prototype is right; the function **stays global** (func_00315430, asm, calls it). No data range, no
include. Checked against the live unit and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0030BFF0__func_0031B3D0.c
MATCH        staging/fixes/tu_0030BFF0__func_0031B3D0.c  1896/1896  head +39, desc +2 lines
unit tu_0030BFF0: 109/109 MATCH, data OK
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x31B3D0 | 0x1DA0 | 8 (variants files) + the check of the clean fix file | func_0031D430 of the same unit as the model, one macro for the five ranges of `id`: 87.9% on the first run; then the forms below |

The five ranges (`id < 9`, `== 9`, `< 0x13`, `== 0x13`, `< 0x28`) are one body with another texel corner:
D_00398710[id], (0x90, 0x10C), D_003986C0[id], (0, 0x11C), D_003986C0[id]. D_003986C0 is the table of the
ten digits; from id 10 on it runs into D_00398710 (entry id - 10), so the source may have written
`D_00398710[id - 10]` (not tried, the same address).

### What moved the score

- 78.2% -> 87.9%: the table's u, v in the function's locals (v first) before the packet words, as
  func_0031D430 has them.
- -> 88.7%: the level's index `int n = lv - 1;` used as `(u8)n`.
- -> 99.7%: the numeral's RGBAQ store first, then `x2`, then v, u.
- -> MATCH: D_003988A0 declared `const`.

### Idioms

- `[order]` `addiu s2, a0, -1` with an `andi v1, s2, 0xFF` at every use where ours masks once at the
  definition (`andi s2`) -> an `int` local and a `(u8)` cast at each use, not a `u8` local.
- `[order]` one `lwc1` of an int table entry straight after a packet store and before the next statement's
  `andi`, ours the `andi` first, everything else exact -> the table that is loaded there declared `const`
  (the neighbouring tables' `const` makes no difference). The same rule as "A `.rodata` table declared
  const", with a float conversion of the entry.

### For the apply part

`check_fixes.py --apply` with this one file; by hand after it: the unit's head comment still says "108 of
111 functions are C (... func_0031B3D0 asm)" (then 109 of 111; func_00315430 and func_0031D9C0 stay
parked).

### For the next review

Nothing to decide.

## Part E

### Summary

func_001BBBA0 (tu_001B5390, 0x1EF0, never tried before): **MATCH**, fix file
`staging/fixes/tu_001B5390__func_001BBBA0.c`. It draws the plate of slot 3 (the side line): an icon or a
portrait, then one glyph, a name or a number of up to four digits, sliding in at the right edge, and on
each mini-map the line from the plate to its map point.

**Edits outside the function**: `config/units.csv`: tu_001B5390 gets the `.rodata` range
**0x377D50-0x377DD0** (the function's four jump tables; `tools/rodata_range.py` says the same), then
configure. Its prototype becomes `static` (the only caller is func_001BEFC0, C, same unit;
`check_fixes.py` does it). The fix file's head brings the extern D_00361E88, the prototype of
func_001B04F0, the type T1B5Map and the macros T1B5_MAP / T1B5_XY / T1B5_FX / T1B5_FZ / T1B5_LINE /
T1B5_ICON. No include. Checked against the live unit and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001B5390__func_001BBBA0.c
MATCH        staging/fixes/tu_001B5390__func_001BBBA0.c  1980/1980  proto static (line 317), head +69, desc +3 lines
unit tu_001B5390: 43/43 MATCH, data OK; new data items: .rodata +4
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x1BBBA0 | 0x1EF0 | 5 (variants files, most with many versions; two more runs only printed the differences) + the check of the clean fix file | the unit's func_001BB4A0 / func_001BE520 as the model (slot switches, `T1B5_SY` in every word), one macro per map line and per icon: 84.4% on the first run; then the forms below |

The item's text expected the unit's `t1b5_scr` / `T1B5_PT` corner code; the function has no VU0 code. Its
corners are the integer form (`T1B5_SY(y) * 8 + 0x7900`), the digits the `T1B5_PX` / `T1B5_PY` form.

### What moved the score

- 84.4% -> 94.3%: the two clear loops unrolled (below), `d` declared before `s`, the first map's flags
  through D_0058DE23, the icon's texture number through a local.
- -> 99.5%: `z` and the digit's u, v as locals, the floats of func_001B04F0 before `out`.
- -> MATCH: the order u, v, `num /= 10`, the quad pointer, z (a sweep of the 120 orders).

### Idioms

- `[flow]` a loop from a call's result to a small constant unrolled 8x with the `0x7FFFFFFF` /
  `0x80000000` checks, ours rolled -> the call into a local of its own, then the loop with an init from
  it, indexing the array: `j = func(..); for (k = j; k < 2; k++) pk->c[k].xyz0 = 0;`. With the call in
  the for-init it stays rolled.
- `[code]` `addiu v0, v1, 0x34; addiu a1, v0, 0x3EE3` (two constants added one after the other), ours one
  folded constant -> the first sum in an int local: `t = s->f2EE + 0x34; f(.., t + 0x3EE3)`. An inline
  with the second sum folds it too.
- `[code]` `(v + 0x30) << 4` and `(u + 0x28) << 4` computed from u, v, ours `(digit / 5 + 1) * 0x30` and a
  folded `0xF0` -> u and v as int locals (a digit's texel corner).
- `[referent]` two maps of one array, the first one's flag byte by `%lo(D_0058DE23)`, the second's by
  `addiu; lbu 0` -> the first through its own symbol, the second as `MAP[1].fl`; both tests of the byte
  through the same expression (`m->fl` for the second one loads it again).
- `[order]` a call's `mov.s f13` before the `jal` with the last int in its slot, ours the other way round
  -> the floats stand before the last int in the callee's parameter list (Part B's idiom).

### For the apply part

- `check_fixes.py --apply` with this one file and the `.rodata` range above in `config/units.csv`
  (then configure), in one commit.
- By hand after it: the unit's head comment says "no data of its own in C (the .rodata row
  0x377D50-0x377DD0 belongs to asm functions)". 43 of 44 functions are C then; func_001BF3A0 stays parked.
- func_001B04F0: its real parameter order is `(.., int e, f32 sx, f32 sy, u32 *out)`. Change the
  prototype, the definition and the one call in `src/cmnparts.c` and the prototype in
  `src/tu_00268030.c`: copies of both units with it are all MATCH (38/38, 4/4). The parked
  `nonmatching/tu_00268030/func_00268A00.c` calls it and needs the same order (not tried: it may
  help that function).
- Possible clean-up (not tried): T1B5Sub3's f2E0 / f2E4 are floats and f2E8 / f2EA are u16 here; with
  the struct changed the casts go.

### For the next review

Nothing to decide. Item 320 is complete: five parts, five functions matched.
