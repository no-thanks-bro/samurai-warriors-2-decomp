# Batch 318 (harness-only study): two fresh functions, then parked functions with a lead

## Part A

### Summary

func_002A1970 (SceneTitle, 0x1E30, never tried before): **MATCH**, fix file
`staging/fixes/SceneTitle__func_002A1970.c`. It draws the title menu: every entry on the curve, the
chosen entry's glow, the name plate below. Only the five parked LZ functions are left in the unit.

**One edit outside the function**: its 7-byte table is a local array's initialiser, so the unit's row in
`config/units.csv` needs the `.sdata` range (the next object, D_0039C198, stays in asm):

`SceneTitle,c,0x29DAD0-0x2A93A0,0x38D680-0x38D7C0,,0x39C190-0x39C198`

The object's `.sdata` is 7 bytes, 8-aligned, `37 35 36 3A 33 39 34` = D_0039C190 (read with objdump; the
eighth byte in the game is 0, padding). The build with that row was not run (harness lane). The function
is `static` (only caller func_002A6BF0, C, same unit); `check_fixes.py` changes the prototype above. The
fix file brings a prototype of func_002A7670 (defined below it). Checked against the live unit and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/SceneTitle__func_002A1970.c
MATCH        staging/fixes/SceneTitle__func_002A1970.c  1932/1932  proto static (line 117), head +47, desc +3 lines
unit SceneTitle: 66/66 MATCH, data OK; new data items: .sdata +1 (...)
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2A1970 | 0x1E30 | 3 + 4 for a cleaner macro | func_0029E680's curve code as a macro, five times (97.6% on the first run); then the three idioms below |

### Idioms

- `[code]` a `lb / sb / bgtz` loop of 7 turns from a `%gp_rel` label into a stack array -> a local array with
  its initialiser, `u8 tab[7] = {...};` (a struct copy from an extern gave `lwc1 / lh / lbu` copies).
- `[flow]` `xori; sltiu; beqz` in one table choice and a plain `bne` in another of the same function: the
  first is `(st_is1() ? &A[n] : &B[n])->x` (u8 inline), the second the macro `ST_V3(i)` (`f170 == 1`).
- `[regs]` two loop variables swapped (s3 / s4) -> their declarations swapped (`int i; int j;`); the loop test
  `slt at` -> the bound first, `cnt > i` (the known rule).
- Stack slots of a macro used five times: scalars may be locals of the macro's block, but the matrix copies
  lie below all the other locals, so q, out, m, mc are the function's locals (`mc1..mc5` last). As locals of
  the block, or of a nested block, only the slots differ (84.7%); the copy in an inline leaves
  `vu0CopyMatrix` / `vu0ApplyMatrix` as calls (32.4%).

### For the next review

Nothing to decide. The real-build item that applies this file changes the `config/units.csv` row first;
func_002A7670 keeps its parameter order (floats last: its call matches).
