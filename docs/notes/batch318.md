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

## Part D

### Summary

func_00177CB0 (MotionManager, 0x590, 355 insns, was parked at 69.6%): **MATCH**, fix file
`staging/fixes/MotionManager__func_00177CB0.c`. It runs one battle frame: the two search grids, the effects,
every character. It was the unit's last asm function. No edit outside the function, no data range; it stays
global (caller: StateBattle.c). Checked against the live unit and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/MotionManager__func_00177CB0.c
MATCH        staging/fixes/MotionManager__func_00177CB0.c  355/355  marker -1 line, head +28, desc +2 lines
unit MotionManager: 50/50 MATCH, data OK
```

| address | size | was | runs | what made it match |
| --- | --- | --- | --- | --- |
| 0x177CB0 | 0x590 | 69.6% | 6 sweeps of forms (20, 192, 49, 21, 21, 24 versions) and two pragma sweeps (no gain) | the four steps below |

The item allowed three forms: the first two sweeps reached 98.9%, four more went into the last nop.

The item's lead (a pointer in two steps, loop variables shared by the passes) was not needed: the parked file
already had `c` and `i` at function level, and its different loop registers came from the missing hoists.

1. The rider's f1D0 copied with `vu0CopyVector`, not a struct assignment, and `c->b198_4` itself instead of the
   cast view: 93.2% (`vu0CopyVector` with the cast view 78.0%). The original's `addiu v1; addiu v0; lq a2; sq a2`
   is that asm. The matched file with the struct assignment put back: 71.8%.
2. The action test as a value, `return a->f00 == 0x4E || a->f00 == 0x4F;`: 97.2%.
3. The rider in a local (`l = c->m.fA8`): 98.9%.
4. The kind tests with an int byte and the first compare in a local: MATCH.

### Idioms

- `[code]` / `[regs]` a loop whose constants (`1.0f`, `lui; ori` masks) the original hoists and ours rebuilds in the
  body, next to `addiu v1, a1, K; addiu v0, s2, K; lq a2, 0(v0); sq a2, 0(v1)` -> `vu0CopyVector(&d, &s)`, not a
  struct assignment: the one-vector case of the `vu0CopyMatrix` idiom (effect func_001D0F10, batch 257).
- `[code]` `addiu s0, s1, 0x198` and `lb 0(s0)` for a bitfield, the original `lb 0x198(s2)` -> the struct's own
  bitfield (`c->b198_4`), not a cast view of the byte; test this again after the hoisting is right (the parked
  header said the two gave the same).
- `[flow]` `xori; sltiu; bnez J; nop; xori; sltiu; J: bnez` with **no** pad nop before J (a rebuilt `||` value), ours
  the same code with J 8-aligned (`int r = k == X; if (!r) r = k == Y;`) -> `int k = (u8)KIND(c); int r = k == X;
  return r || k == Y;`. The type of k decides: `u8 k` branches on each compare, `u32 k` with `u32 r` or an enum r
  adds a `sltu v0, zero, v0`.

### For the next review

- Queue an apply part for the fix file (real-build lane): nothing to change in `config/units.csv`. With it in,
  MotionManager has no asm function left.
- **Lead**: parked loops with "constants not hoisted" and a 16-byte struct assignment in the body: try
  `vu0CopyVector` first (a grep of `nonmatching/` headers for "hoist"). Not tried here.

## Part E

### Summary

func_001A0380 (tu_0019E2E0, 0x200, 125 insns, was parked at 62.2%): **MATCH**, fix file
`staging/fixes/tu_0019E2E0__func_001A0380.c`. It makes a player's four item timers run for at least 300 frames, longer
by his item kind 0x26. It was the unit's last asm function. No data range; it stays global. Checked against the live unit and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0019E2E0__func_001A0380.c
MATCH        staging/fixes/tu_0019E2E0__func_001A0380.c  125/125
unit tu_0019E2E0: 8/8 MATCH, data OK
```

| address | size | was | runs | what made it match |
| --- | --- | --- | --- | --- |
| 0x1A0380 | 0x200 | 62.2% | 4 sweeps (16, 32, 12, 6 versions) | the form below |

The first form was written again from ItemModel.c's IM_TIMER (func_002561A0: the same timers, one at a time), with the
unit's own types. Scores of the steps (the timer expression written out each time):

| flag word | timer | item byte | score |
| --- | --- | --- | --- |
| `T19E_GS->pl[pl].f1C` | `T19E_GS->pl[pl].f20[k]` | `T19E_GS->chr[q->chara].bon[0x26]` | 50.4% |
| `T19E_GS->pl[pl].f1C` | `q->f20[k]` | `D_004DEAB0.chara[q->chara].fC5[0x26]` | 89.0% |
| `T19E_GS->pl[pl].f1C` | `q->f20[k]` | `T19E_GS->chr[q->chara].bon[0x26]` | **MATCH** |
| the last row with the game state in a local `gs` for the head | | | 78.3% |

The product may be written in each timer or kept in an f32 local; converted to u32 once in a local it was
36.6-41.1% (tried with the flag / timer forms of the first row and its relatives, not with the matching one).

### Idioms

- `[code]` / `[regs]` two addresses of one record live side by side, `lw 0x435C(v1)` + `addiu t0, v1, 0x435C` (base +
  index, whole displacement) and `addiu v0, v1, 0x4340` with `0x28(v0)` -> two spellings in the C: the member at `v1`
  through the global view (`GS->pl[i].flags`), the member at `v0` through a pointer local (`q = &GS->pl[i]; q->cnt[k]`).
  Everything through q, or everything through the view, gives one address.
- `[code]` a second `lui; addiu %lo(SYM + K)` for a byte in the same global while the original adds K in the load
  (`lbu 0xEB(a1)`) -> the byte through the same cast view as the other accesses, not through the symbol's own type.

### For the next review

- Queue an apply part for the fix file (real-build lane): nothing to change in `config/units.csv`. With it in,
  tu_0019E2E0 has no asm function left.
- `D_0037A34F` gets a second local extern (src/ItemModel.c has the first, same type): one header for both. The fix file
  also carries the prototype of func_001D7F30, which no header declares.
- The parked header's lead (members f1C / f20[]) was half of it: the parked file had both through one pointer.

## Part F

### Summary

func_00288190 (tu_0027C110, 0x810, 513 insns, was parked at 99.6%): **MATCH with one header edit**, fix file
`staging/fixes/tu_0027C110__func_00288190.c`. It was the unit's last asm function. No data range; it stays global.

**Outside the function (real-build lane, needed first)**: the square table is `.rodata` and must be declared const.

| file | edit |
| --- | --- |
| `include/types.h` | `extern const u8 D_0038C9F0[];` (was `extern u8`) |
| `src/tu_0027C110.c` func_00280D60, `src/ModelSugo6.c` func_002E72F0, `src/PartsSugo6.c` func_00294590 | the local `u8 *e;` -> `const u8 *e;` |
| `src/SceneCharaSel.c` func_002AB6A0 | the local `u8 *t;` -> `const u8 *t;` |
| `nonmatching/tu_00327170/func_00329370.c` | t327_sq's `u8 *e;` -> `const u8 *e;` |

Against the live headers the fix file is still 99.6% (4 bad), because it cannot carry the edit. With the edit in a scratch copy
(the unit and `types.h` side by side in one folder):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0027C110__func_00288190.c
diff  99.6%  4 bad, orig 513 comp 513        unit tu_0027C110: 96/97 MATCH, data OK
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b318f/live/tu_0027C110.c staging/fixes/tu_0027C110__func_00288190.c
MATCH        513/513                         unit tu_0027C110: 97/97 MATCH, data OK
```

All 13 units in `src/` that name D_0038C9F0 were compiled with the edit (`--data`, scratch copies): every C function
still matches and no data differs. The full build was not run (harness lane).

| address | size | was | runs | what made it match |
| --- | --- | --- | --- | --- |
| 0x288190 | 0x810 | 99.6% | 3 sweeps (14, 19, 2 new versions) | the const table; the C of the function is the parked form unchanged |

How it was found: `regwhatif.py --keep` shows the scheduler moving `k = 0` above the store only in the first direction
loop, the one block that also holds a load (`lh` of z). `int *__restrict out` put the store back in place (and broke the
loops, 46.4%), so the store was waiting for the load. The item's leads: the size through the board block into a
local gave the same 4 bad, an enum counter 28.5%; the form of `t27_cellpos` (size as an argument, u32 second square)
74.9%; the int local before a `% 4` test has no place here.

### Idioms

- `[order]` a constant store that the original keeps above `k = 0` (`sw; blez; daddu k`), ours below it, in a block that
  starts with a load from a `.rodata` table -> declare the table `extern const`. The store then does not wait for the
  load. A const cast at the access (`((const T *)p)->z`) does not do it, the extern itself must be const.
- `[order]` a probe for "is this store waiting for a load": `__restrict` on the pointer the store goes through. If the
  block becomes right, look for what makes the two independent (a const table); restrict itself is not the answer.

### For the next review

- The apply part must make the header edit and the five `const` edits above before it runs
  `tools/check_fixes.py --apply`; with it in, tu_0027C110 has no asm function left.
- The const table alone does not help the parked users of the same table: func_00329370 96.9%, func_0029C020 72.2%,
  func_0033B6D0 57.3%, all unchanged (one run each).
- Other `.rodata` tables declared without const in `include/` can hide the same miss: worth checking for the parked
  `[order]` functions that read one.

## Part G

### Summary

Both functions **MATCH** as fix files; no edit outside them, no data range. Neither had a wrong value or a table
that lacked `const`: both were the type / symbol a value goes through.

- func_00309C20 (tu_00300360, 0x190, was parked at 99.0%): type 7's iterator over the objects of this mode's cell kind;
  `staging/fixes/tu_00300360__func_00309C20.c`.
- func_001EB700 (StateConfig, 0x470, was parked at 98.6%): the option screen's input step;
  `staging/fixes/StateConfig__func_001EB700.c`.

Checked against the live units and headers:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00300360__func_00309C20.c staging/fixes/StateConfig__func_001EB700.c
MATCH        staging/fixes/tu_00300360__func_00309C20.c  99/99  head +2, desc +2 lines
MATCH        staging/fixes/StateConfig__func_001EB700.c  281/281  marker -2 lines, desc +2 lines
unit StateConfig: 32/32 MATCH, data OK
unit tu_00300360: 197/197 MATCH, data OK
```

| address | size | was | runs | what made it match |
| --- | --- | --- | --- | --- |
| 0x309C20 | 0x190 | 99.0% | 2 sweeps (39, 40 versions) | the cell kind in an **enum** local, `T309Kind c = t309_cell(o); if (D_0039C798[k] == c)` |
| 0x1EB700 | 0x470 | 98.6% | 1 sweep (64 versions) | the two bytes as members of the settings block, `x = p->fC; D_004E18F0.pad[3] = p->f8; D_004E18F0.pad[4] = x;` |

func_00309C20: with an int local the same test loads the table byte before the kind is known (90.9%); the operands
swapped, or the byte through an inline / a volatile read, give the 1 bad of the parked file. u8, s8, s16, long, u32
and a second name for c do not help; a cast to the enum in the test itself does not either (90.9% / 99.0%).

func_001EB700: the stored symbol decides. Through D_004E18F5 / D_004E18F6 (volatile or not, also as one two-byte
struct at D_004E18F5) the best is 98.6%; one of the two stores through D_004E18F0 is enough to match. The local for
p->fC is needed too: without it 98.6% / 98.2%.

`regwhatif.py --passes` said "graph differs: one value in ours, two in the original" for the first and "swap the
numbers of the two luis" for the second; neither names the cause.

### Idioms

- `[regs]` `bne v0(loaded byte), v1(value of a two-arm inline)`, ours swapped, and the byte's load moves above the
  arms when the C operands are swapped -> the inline's result in an **enum** local, the byte on the left of the test.
- `[regs]` the two `lui`s of a pair of byte stores in each other's register, instruction order right -> store
  through the members of the enclosing block (`D_BLOCK.pad[3]`), not through the bytes' own symbols, the value the original loads
  first in a local. Look for another unit that writes the same bytes (here tu_001A1EB0.c func_001A6E30).

### For the next review

- Queue an apply part for the two fix files (real-build lane): nothing to change in `config/units.csv`.
- tu_00300360 then has func_00301530, func_003037D0, func_00306150 and func_0030A990 left in asm, StateConfig has
  func_001EA8C0 and func_001EAAB0.
- **Lead** (not tried): parked `[regs]` functions where two `lui`s of neighbouring `.bss` bytes are swapped: the
  member form above.
