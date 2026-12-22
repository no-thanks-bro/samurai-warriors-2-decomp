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

## Part B

### Summary

func_001FF360 (tu_001FEBA0, 0x2110, never tried before): **MATCH**, fix file
`staging/fixes/tu_001FEBA0__func_001FF360.c`. It draws the big number's animation, one arm per span of the
200 frames that func_00201470 starts. Left in asm in the unit: func_00202100, func_00202CA0 and
func_00203690.

**Outside the function** (all in the fix file, no data range): `#include "vu0.h"`, the extern
`s16 D_00369130[]`, the inlines `t1fe_scr` / `t1fe_pt` (MiniMap.c's `mn_scr` / `mn_xyz`) and `t1fe_clamp`
(`psp_clamp`). The function is `static` (only caller func_00204790, C, same unit); `check_fixes.py` changes
the prototype. It matches as a global too. Checked against the live unit and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001FEBA0__func_001FF360.c
MATCH        staging/fixes/tu_001FEBA0__func_001FF360.c  2116/2116  proto static (line 247)
unit tu_001FEBA0: 13/13 MATCH, data OK
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x1FF360 | 0x2110 | 6 (three of them sweeps) | the unit's macros and the two models; 62% -> 96.6% with the inner loops' statement order and the box size in locals, then the two orders below |

### Idioms

- `[regs]` a sprite loop's inner loop, all registers shifted, the preheader hoists `j * 2` (the s16 tables)
  before `j * 0xA0` (the sprites) -> the sprite pointer is set after the lerps and before the alpha
  (`g = ..; x = ..; y = ..; q = &b->spr[j][m]; c = ..;`): 72.4% with it before the lerps, 49.7% after `c`.
- `[code]` `trunc.w.s` of a float constant and its whole `* 640 / 480 * 448 / 512` chain at run time -> the
  constant is in a local (`h = 67.0f;`, then `(int)h`); as `(int)67.0f` MWCC folds it (42 instructions
  fewer here).
- `[order]` a loop preheader with the same hoisted constants in another order -> move the statements of
  the loop body that use them (here `w` / `h` before the `rgbaq` store), not the declarations.
- `[order]` the constants of two straight-line float values (`a = (int)(..)`, `ang = ..`) in another order ->
  swap the two assignments.

### For the next review

Nothing to decide. The real-build item that applies this file needs no `config/units.csv` change.

## Part C

### Summary

The key-loop lead closed all three parked functions, **MATCH** as fix files (0x700 bytes): func_002EC600
(tu_002EC250; the unit's last asm function), func_0014DBB0 and func_00147B90 (tu_00147B30). The plain lead
(`ty = type; switch (ty)`, both u32) changed nothing in any of them: the second name must have **another
type**.

**Outside the functions**: their jump tables come from C now, so `config/units.csv` needs the `.rodata`
ranges first (the build with these rows was not run, harness lane):

```
tu_00147B30,c,0x147B30-0x14FF00,0x376D50-0x376DB0,,       (was 0x376D70-0x376D90; both fix files)
tu_002EC250,c,0x2EC250-0x2ECBE0,0x38F4F0-0x38F510,,       (was empty)
```

With only one of the two tu_00147B30 files: func_00147B90 `0x376D50-0x376D90`, func_0014DBB0
`0x376D70-0x376DB0`. Checked against the live units and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_002EC250__func_002EC600.c staging/fixes/tu_00147B30__func_00147B90.c staging/fixes/tu_00147B30__func_0014DBB0.c
MATCH        staging/fixes/tu_002EC250__func_002EC600.c  230/230
MATCH        staging/fixes/tu_00147B30__func_00147B90.c  102/102
MATCH        staging/fixes/tu_00147B30__func_0014DBB0.c  112/112  dup -1 (T147Ty)
unit tu_00147B30: 61/61 MATCH, data OK; new data items: .rodata +2
unit tu_002EC250: 16/16 MATCH, data OK; new data items: .rodata +1
```

| address | size | was | runs | what made it match |
| --- | --- | --- | --- | --- |
| 0x2EC600 | 0x3A0 | 88.8% | 2 (+1 for the enum spelling) | `type` at the start of the bone block, a second name of another type, key order k, n, cnt, q |
| 0x14DBB0 | 0x1C0 | 81.2% | 6 with the inline form (over the cap of 2) | the same, and the upper bound as `!(hi < idx)`; the loop stays in the function (as the shared inline 93.8%) |
| 0x147B90 | 0x1A0 | 45.1% | 4 (over the cap of 2) | the same second name in the inline; key order idx, n, cnt, q (q first: 45.1%) |

The runs over the cap were sweeps after `regwhatif.py` had named the one value to renumber.

### Idioms

- `[regs]` a decoder loop where `regwhatif.py` says "number (the switch value) anywhere first", and
  `ty = type; switch (ty)` changes nothing -> give the second name **another type**: `u32 type; T147Ty ty;`
  (an enum). A copy of the same type is folded. `int ty` is enough in func_002EC600 but not in
  func_0014DBB0 or func_00147B90; the enum matched in all three. In func_0014DBB0 a cast in the switch (`(int)type`, `(T147Ty)type`) is
  folded too, and u8 / s8 / u16 / 64-bit names add instructions.
- `[regs]` `sltu t3, hi, idx; bnez t3` for an upper bound, ours `sltu at` -> `!(hi < idx)` (`hi >= idx` gives the
  register too; `idx <= hi` gives `at`). The score fell (81.2% -> 48.2%) until the switch value was fixed as
  well: the temporary is one more neighbour for the loop's values, so the two residuals only close together.
- When a form gives the right instructions but a lower score, run `regwhatif.py` on **that** version before
  dropping it: it went from "no single move or swap" to one move (func_0014DBB0's parked header listed
  `!(idx > hi)` and `!(hi < idx)` as no help).

### For the next review

- **Lead: func_0014DDB0** (tu_00147B30, 0x5E0, parked at 78.3%). Its header names the same residuals (the
  upper bound in a register, the w / cnt / type registers): try the enum second name in both loops, the bound
  as `!(hi < idx)` and the key order idx, n, cnt, q. Its tables (0x376DB0, 0x376DD0) follow func_0014DBB0's
  directly. Not tried here (not in the item).
- An apply part for the three fix files can be queued for the real-build lane (three `.rodata` tables).
