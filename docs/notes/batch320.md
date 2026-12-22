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
