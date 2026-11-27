# Batch 41: ModelSugo6.c opened (harness only)

Scope: the first 30 functions of a new unit. I worked in `staging/ModelSugo6.c` only (not in
the build: no `configure.py`, no `ninja`). Scratch files are in `scratch_batch41/` (git-ignored).

**Result: 28 of 30 attempted functions MATCH, 2 parked.** Matched: 2,864 of 12,976 bytes
(22.1%). Final harness run on the whole file:
`mwcps2-3.0.1b210-060308 -O4,p ... 28/28 match`, exit 0, `--data` clean. The C emits no
data items: every table and literal stays an extern.

## Unit summary

`ModelSugo6.c` covers 0x2E6190-0x2E9440: 57 functions, 0x32B0 bytes, largest 0x510
(func_002E6990).

| size | <0x40 | 0x40-0x7F | 0x80-0xFF | 0x100-0x1FF | 0x200-0x3FF | >=0x400 |
|---|---|---|---|---|---|---|
| functions | 4 | 19 | 14 | 17 | 2 | 1 |

- 13 functions use VU0. 15 use the FPU, and 8 of those have no VU0.
- File-map data: .data 0x36D730-0x36D830, .rodata 0x38EFF0-0x38F0C0, .bss 0x5C5C48-0x5C5E20.
  The unit's block actually starts at **0x5C5C30**, not 0x5C5C48: `D_005C5C30` is used by 17
  of its functions (see below).
- Every other user of the unit's globals and functions is still asm: tu_0027C110,
  tu_00329680, PartsSugo6.c, tu_00288D20, tu_002890D0, tu_00337D30, tu_00327170, StateBattle.c,
  tu_0033BE60. So no C unit needs a header for it yet.
- **What the unit is (inference):** it holds the model objects of the board-game ("sugoroku")
  mode. Each object is a block from `func_00102D80` holding one, two or four `ModelInst`s plus
  position vectors, kept in pointer tables. It also has a 21-entry model table and one
  texture state. `D_005BE140` is the board-game state block, with per-player records of 0x30
  bytes at 0x2E50. The .rodata table at 0x38F020 has 8 entries of {x, z, facing angle}:
  (0, 412.5, pi/2), (247.5, 330, 3pi/4), (247.5, 0, pi) ... These are most likely board
  positions.

## Per-function table

"runs" counts every compile-compare run that served the function, up to and including the
one where it matched. The final confirmation run is not counted.

| addr | size | VU0/FPU | result | runs | helpers / notes |
|---|---|---|---|---|---|
| 0x2E6330 | 0x40 | - | MATCH | 1 | SPR(0xD60) = 0; func_001CE720(id, pos, 0, 0) |
| 0x2E6370 | 0xF0 | - | MATCH | 2 | alloc SgObjA (0x1E0): `a[i] = alloc(); p = a[i];` |
| 0x2E6460 | 0x50 | - | MATCH | 1 | free SgObjA |
| 0x2E64B0 | 0x90 | FPU | **parked 94.4%** (2 bad) | 6 | constant-temp colouring, see below; `fabsf_m` |
| 0x2E6EA0 | 0x70 | - | MATCH | 1 | D_0038EFF0[t][1] folds to %lo(D_0038EFF1) |
| 0x2E7080 | 0x50 | FPU | **parked 89.5%** (3 bad) | 7 | FPU colouring / load order of a 2-float entry |
| 0x2E7280 | 0x70 | VU0 | MATCH | 1 | vu0CopyVector / vu0AddVector |
| 0x2E7580 | 0x110 | - | MATCH | 2 | alloc SgObjC (0x300); `t1 == 9 \|\| t1 == 10`, `c % 4` |
| 0x2E7690 | 0x60 | - | MATCH | 1 | free SgObjC |
| 0x2E7A60 | 0x90 | - | MATCH | 1 | func_00150070 x2 |
| 0x2E7AF0 | 0x60 | - | MATCH | 1 | |
| 0x2E7B50 | 0x70 | VU0 | MATCH | 1 | vu0CopyVector / vu0AddVector |
| 0x2E7CE0 | 0x50 | - | MATCH | 1 | free SgObjB via func_002EC550 |
| 0x2E7ED0 | 0x60 | - | MATCH | 1 | vu0CopyVector x2 (no COP2: lq/sq) |
| 0x2E7F30 | 0x30 | - | MATCH | 1 | |
| 0x2E7F60 | 0x40 | - | MATCH | 1 | |
| 0x2E7FA0 | 0x70 | VU0 | MATCH | 1 | vu0CopyVector / vu0AddVector |
| 0x2E8010 | 0x40 | - | MATCH | 1 | cast base `SG_GAME->pl[j].f22` keeps 0x2E72 in the lbu |
| 0x2E8050 | 0xC0 | - | MATCH | 1 | alloc SgObjD (0x190), same form as 0x2E6370 |
| 0x2E8110 | 0x60 | - | MATCH | 1 | free SgObjD; `d[a][b]` |
| 0x2E83A0 | 0x80 | VU0 | MATCH | 1 | vu0CopyVector / vu0AddVector |
| 0x2E8500 | 0x70 | - | MATCH | 1 | rolled 4-iteration loop with a call (no pragma) |
| 0x2E8770 | 0x40 | - | MATCH | 1 | `D.e->f5D0[k] = 8` x4 (D.e reloaded after each store) |
| 0x2E87B0 | 0x20 | - | MATCH | 1 | |
| 0x2E8870 | 0x40 | - | MATCH | 1 | |
| 0x2E8A30 | 0x50 | - | MATCH | 1 | |
| 0x2E8A80 | 0x10 | - | MATCH | 1 | |
| 0x2E8E70 | 0x40 | - | MATCH | 1 | |
| 0x2E9060 | 0x20 | - | MATCH | 1 | |
| 0x2E9080 | 0xC0 | - | MATCH | 5 | `SgBlk *const b` declared first + header pointer `e`, see idioms |

Not attempted (27): 0x2E6190, 6540, 6690, 67E0, 6990 (0x510), 6F10, 70D0, 72F0, 76F0, 78E0,
79A0, 7BC0, 7D30, 8170, 8280, 8420, 8570, 86D0, 87D0, 88B0, 8A90, 8B20, 8CA0, 8D30, 8EB0, 9140,
9350. No function is "blocked by" a parked one: the two parked functions are called only
through plain extern calls (0x2E64B0 by 0x2E6690 / 0x2E6990, 0x2E7080 by tu_0027C110).

Data owned by the functions done: none. They emit no literals and no jump tables.

## Runs and bytes per run

16 compile-compare runs in total: 4 whole-file runs and 12 `--variants` runs.

| run | kind | new MATCH bytes |
|---|---|---|
| 1 | whole file, group 1 (14 functions) | 816 (9 functions) |
| 2 | variants 0x2E6370 | 240 |
| 6 | whole file | 272 (0x2E7580, fix carried over from 0x2E6370) |
| 9 | variants 0x2E9080 (third set) | 192 |
| 14 | whole file, group 2 (16 functions) | 1,312 (16/16 on the first compile) |
| others | 64B0 x4, 7080 x5, 9080 x2, final check | 0 |

That is 2,864 bytes in 16 runs, about 179 bytes per run. The two parked functions used 13
runs between them (some shared). "Draft all, compile once" matched 25 of 30 functions on
their group's first compile.

## New idioms (verified in this batch)

- **abs.s with a matching constraint.** The original has `mov.s f0, f12; abs.s f0, f0` while
  the input stays live, and an in-place `abs.s f12, f12` once it is dead (0x2E64B0). That is
  `"abs.s %0, %0" : "=f"(r) : "0"(x)`. StgTexture's `"abs.s %0, %1"` gives `abs.s f0, f12`.
  ```c
  static inline f32 fabsf_m(f32 x) { f32 r; __asm__ __volatile__("abs.s %0, %0" : "=f"(r) : "0"(x)); return r; }
  ```
  0x2E6540 (not attempted) has both forms: `mov.s; abs.s` and also `abs.s f2, f0` with f0 live.
- **Address of the table slot computed before the allocation call** (`sll; addu s1, base, i*4`
  before `jal func_00102D80`, then `sw v0, 0(s1); ...; daddu s1, v0`). Store, then reload:
  `D.a[i] = func_00102D80(0x10, 0x1E0); p = D.a[i];` (0x2E6370, 0x2E7580, 0x2E8050). With
  `p = D.a[i] = alloc();` the address is computed after the call. A `T **s = &D.a[i];` local
  also matches.
- **Base register for the later accesses only.** Here the first reads are folded
  `lui; lw %lo(D+off)`, but the stores after a call go through `s0 = &D` (0x2E9080). Declare
  `SgBlk *const b = &D_005C5C30;` first, write the early reads as `D_005C5C30.x` and the rest as
  `b->x`. Declaring `b` after the `t = D.tex` local swaps the two `lui` registers (6 bad).
- **Table right after a header, kept as its own pointer.** The original forms `addiu a0, t,
  0x10` once, in the branch delay slot, and both arms then index it with `addu v0, a0, k*8;
  lw 0(v0)`. Write `SgTexEnt *e = (SgTexEnt *)(t + 1);` with `t` a 0x10-byte header type.
  `t->ent[k].f0` and `((SgTexEnt *)(t + 1))[k].f0` fold the 0x10 into `lw 0x10(v0)`.
- **The alias model also orders the schedule** (0x2E7080, parked). A load from an incomplete
  `extern T X[]` lets an earlier pointer store be scheduled above it. With a sized
  `extern T X[7]`, both loads stay above the stores. This is the reread model's rule (pointer
  stores never kill incomplete arrays) showing up in the scheduler.

Confirmed, but already in the guide or the reread study:
- The reread model R2: `D.e->f5D0[k] = 8;` four times reloads `D.e` after each store when
  `e` is a member of a declared block struct (0x2E8770).
- The cast base `((SgGame *)D_005BE140)->pl[j].f22` keeps 0x2E72 in the load (0x2E8010).
- The u8 parameter is masked lazily at each use (`func_002E9080(int k, u8 c)`).

## Parked

- **0x2E64B0 (94.4%, 2 bad, 6 runs): constant-temp colouring.** The original builds pi as
  `lui v0, 0x4049; ori v1, v0, 0xFDB`. `r = 1` is scheduled between the `ori` and the `mtc1`,
  then moved into the `bc1f` delay slot. Every form tried gives `lui v1; ori v1, v1`: the
  inline `lt_eps` with `int r = 1; if (eps <= x) r = 0;`, a local, two arguments, and the
  `opt_rebuildconditionals off` if/return forms. The plain `return !(...)` / if-return forms
  materialise with `xori` (8 bad).
- **0x2E7080 (89.5%, 3 bad, 7 runs): FPU colouring of two table floats.** The original loads
  x into f1, z into f0, then stores x, 0, z, 0. In every form tried, the value loaded first
  gets f1, but z is loaded first when the array is sized. Reversed store order (w, z, y, x)
  gives the original registers.

## Types

| type | size | certain | notes |
|---|---|---|---|
| `SgBlk` (D_005C5C30) | 0x1F0 | offsets of every member below; the counts of `a` [2], `b` [4], `c` [0x50], `d` [4][3] and `mdl` [21] (from the offsets of the next labels and the loop bounds) | `a` SgObjA* @0, `b` SgObjB* @8, `c` SgObjC* @0x18, `d` SgObjD* @0x158, `e` SgObjE* @0x188, `f` ModelInst* @0x18C, `mdl` Model* @0x190, `tex` @0x1E4, `texk` int @0x1E8, `texc` u8 @0x1EC |
| `SgObjA` | 0x1E0 | ModelInst @0, QVec 0x170..0x1C0, ints 0x1D0 / 0x1D4 | 0x1B0 = effect position, 0x1D4 = draw flag |
| `SgObjB` | 0x2A0 | QVec 0x50 / 0x60 / 0x270 / 0x280, int 0x290 / 0x294, ModelInst2* 0x80 (from 0x2E7BC0's asm, not compiled) | set up by the next unit (func_002EC250) |
| `SgObjC` | 0x300 | ModelInst[2], QVec 0x2E0 / 0x2F0 | |
| `SgObjD` | 0x190 | ModelInst, QVec 0x170 / 0x180 | |
| `SgObjE` | >= 0x5E0 | ModelInst[4], int f5D0[4] | allocation not seen yet |
| `SgTex` / `SgTexEnt` | 0x10 header + 8-byte entries | f8 = entry size, entry f0 = index | |
| `SgGame` / `SgPl` | pl[4] at 0x2E50, stride 0x30 | bytes 0x2E5D / 0x2E72 + 0x30*j | the start 0x2E50 is a choice: only the relative offsets matter |

Shared types: `Model`, `ModelInst`, `ModelInst2` and `QVec` come from model.h / types.h,
unchanged. This unit reads ModelInst bytes 0x166 / 0x167 with `lbu` (model.h: `s8 f166`, pad
at 0x167), hence the cast macros `MI_B166` / `MI_B167`. No HorseModel / FlagModel /
ModelManager struct is the same object. The allocated objects are this unit's own, and the
three light tables at 0x36D730 / 760 / 790 follow ModelManager's `func_00149960` argument
pattern.

## What remains, suggested next group

- **Same kind as this batch**: 0x2E7BC0 (0x120). Its types are already set: the SgObjB
  allocation, a search loop over `SG_GAME->pl[j].f22`, then func_002EC2D0 and
  func_00149960(p->f80, D_0036D730, D_0036D760, D_0036D790).
- **Loops over the object tables**: 0x2E78E0 / 0x2E79A0 (0xC0 each), a pair of near-identical
  functions. Each loops i < (D_005C127F == 1 ? 0x50 : 0x39), reads `lw 0x18(s0)` off the
  SgBlk base, and the table read is `lbu 1(v0)` (not folded). Probably an inline count and
  a table-pointer local. Also 0x2E8280 (0x120) and 0x2E86D0 / 0x2E87D0 / 0x2E8420.
- **FPU / VU0**: 0x2E6190 (vu0ApplyMatrix on camera+0xC0 / +0x100, vu0ScaleVector by 1/w, clip
  tests), 0x2E6540 / 0x2E6690 (angle snapping with both abs.s forms), 0x2E6F10, 0x2E70D0,
  0x2E76F0 (jump table jtbl_0038F080).
- **Large or dispatcher**: 0x2E8EB0 (19 calls), 0x2E9140, 0x2E9350, 0x2E8D30, 0x2E72F0 (0x290),
  0x2E6990 (0x510, leave for last).

## For promotion

- **Linkage:** no `static` is needed. Every matched function matched as a plain global, and
  all are in address order. External callers (all asm): 0x2E7280, 0x2E7A60, 0x2E7AF0,
  0x2E7B50, 0x2E8010, 0x2E83A0, 0x2E8770, 0x2E87B0, 0x2E8A80, 0x2E8E70 (PartsSugo6.c) and the
  parked 0x2E7080. A header `include/ModelSugo6.h` is needed only once a C unit calls them.
- **Functions this unit calls:**
  - `int func_001CE720(int, QVec *, QVec *, int)` (effect.c, C) -> add to effect.h. Same as
    effect.c's definition, where `Vec` = QVec.
  - `void func_0014FD40(ModelInst *)` -> model.h. Bullet.c has a local
    `func_0014FD40(BulletInst *)`, so check it before including model.h there.
  - `void func_00104DB0(void *, int, int)`.
  - The next unit's (asm) `func_002EC550` / `func_002EC600` / `func_002EC9A0(SgObjB *)`.
  - 0x2E7BC0 will need `func_00149960`, today declared only inside ModelManager.c: move it to
    model.h then.
- **Header fields:** turn `MI_B166(p)` / `MI_B167(p)` into u8 fields of `ModelInst` at
  0x166 / 0x167. model.h's `s8 f166` would become `u8`. Check ModelManager.c first: it writes
  f166 with `sb`, so the type change should not move its code.
- **Data:** the C emits nothing. `D_0038EFF0` (u8[21][2], 0x38EFF0-0x38F01A, padded to
  0x38F020) is also read by asm functions of the unit (0x2E78E0, 0x2E79A0, ...), so keep it an
  extern. The other unit rodata is used only by asm so far: 0x38F020 float[8][3],
  jtbl_0038F080 (0x30, func_002E76F0), "ModelSugo6.c" at 0x38F0B0 (0xD). So no rodata range
  is needed yet. .bss `D_005C5C30` (0x1F0) and `D_005BE140` stay externs. Moving the file map's
  .bss start from 0x5C5C48 to 0x5C5C30 would fit the code. That is an inference: I did not
  check whether 0x5C5C30-0x5C5C48 has users outside the units above.
