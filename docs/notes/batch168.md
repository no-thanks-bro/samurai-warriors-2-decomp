# Batch 168 — tu_00204B00 from scratch (harness)

## Summary

- New staging file `staging/tu_00204B00.c` for the file map's row 0x204B00-0x2081B0
  (34 functions): the stage objects' draw code (model packets, the two-pass draw list
  D_00583570, the distance fade, the grid walkers around the camera).
- **29 of 34 match** (0x2540 of 0x36B0 bytes) in the harness (`tools/verify.sh staging/tu_00204B00.c`: PASS,
  29/29, `--data` OK for jtbl_0037BBB0).
- Parked (4): func_00204C50 98.0%, func_00206E40 94.0%, func_002070E0 95.8%,
  func_002073E0 95.2% → `staging/nonmatching/tu_00204B00/`. Every one had the full pragma
  sweep (`tools/pragma_variants.py`), none moved.
- Not tried (1): func_00205150 (0x7E0, VU0): the second list (o2 / f2) drawn as sprites
  with a clip test, two outer products and a TransMatrix. Left for a later batch.
- func_002075F0 matches only with `#pragma opt_strength_reduction off` (found by the
  sweep; the row pointer `rows + j` is recomputed per row in the original).
- Boundary: no hard evidence either way; the row stays as it is (section "Unit boundary").

## Per-function table

| Function | Size | Result | Notes |
|---|---|---|---|
| func_00204B00 | 0x150 | MATCH | `static`, above 204C50 (its caller keeps a3 across the call); `!(1e-4f <= d)` tests |
| func_00204C50 | 0x340 | PARKED 98.0% | light matrix of ambience slots a / b; a1 reuse (see Parked) |
| func_00204F90 | 0x70 | MATCH | returns int (callers declare void) |
| func_00205000 | 0xE0 | MATCH | pointer walk; `f32 *fp; u32 i; Obj70 **op;` order |
| func_002050E0 | 0x70 | MATCH | returns int |
| func_00205150 | 0x7E0 | not tried | asm placeholder |
| func_00205930 | 0x40 | MATCH | |
| func_00205970 | 0x260 | MATCH | needs the entry DMA tag through an inline (t204_dma) |
| func_00205BD0 | 0x40 | MATCH | |
| func_00205C10 | 0x30 | MATCH | |
| func_00205C40 | 0x140 | MATCH | all locals declared at the top in reverse register order |
| func_00205D80 | 0x40 | MATCH | |
| func_00205DC0 | 0x20 | MATCH | |
| func_00205DE0 | 0x250 | MATCH | |
| func_00206030 | 0x1A0 | MATCH | |
| func_002061D0 | 0x3E0 | MATCH | local list pointer `l`, `f32 tm`, `g = D[k]; g *= tm;`, t204_dmb / t204_entb |
| func_002065B0 | 0x140 | MATCH | `int a; int c; T204List *l;` assigned l, a, c |
| func_002066F0 | 0x1D0 | MATCH | `QVec v; QVec u;` order |
| func_002068C0 | 0x130 | MATCH | |
| func_002069F0 | 0xB0 | MATCH | |
| func_00206AA0 | 0x1D0 | MATCH | |
| func_00206C70 | 0xE0 | MATCH | |
| func_00206D50 | 0xF0 | MATCH | mode 4: `if (k != 3 \|\| (o->f69 & 1)) return 0; return 2;` |
| func_00206E40 | 0x2A0 | PARKED 94.0% | two nops before div.s |
| func_002070E0 | 0x300 | PARKED 95.8% | two nops before div.s |
| func_002073E0 | 0xB0 | PARKED 95.2% | v0 / v1 temp |
| func_00207490 | 0x160 | MATCH | local `ObjNode *p = n` walk |
| func_002075F0 | 0x110 | MATCH | `#pragma opt_strength_reduction off`; `int x, j, s; ObjNode **l;` |
| func_00207700 | 0x3C0 | MATCH | `u8 *cam = D_0039C4C0;` after the call; cell macro |
| func_00207AC0 | 0x3F0 | MATCH | same with func_00194960(i, x, z) |
| func_00207EB0 | 0xC0 | MATCH | |
| func_00207F70 | 0x200 | MATCH | `int func_002105B0` + `(u8)` casts; `case 9: break;` for the 10-entry jtbl |
| func_00208170 | 0x10 | MATCH | empty |
| func_00208180 | 0x30 | MATCH | clears D_00583570 (0xEA0) |

## Parked

- **func_00204C50** (98.0%, 6 bad): the original recomputes `&y` (`addiu v0, sp, 0x60`)
  before the third call of func_00204B00; MWCC here reuses a1 from the second call. So
  MWCC knows the static callee keeps a1, while the original compiler did not (it does keep
  a3 there). Tried: store orders, a block-local pointer, `(u8 *)&x - 0x10` (98.5%, a hack,
  not kept), pragma sweep. Lead: a func_00204B00 body that writes a1 in MWCC's view
  without changing its code.
- **func_00206E40 / func_002070E0** (94.0% / 95.8%): the original has `nop; nop` at the
  label in front of `div.s` (the fade `4 * (1 - d / lim)`); otherwise the same code
  (206E40 also has the div in f1 instead of f2). In matched units such nops follow an FPU
  op writing the divisor (`add.s; L: nop; nop; div.s`, ItemModel / MotionManager) or an
  inline asm block (func_00205150 here, twice). Tried: ternaries, inline fade / draw
  helpers, `if (d < lim) {...}` forms, an empty asm, the pragma sweep.
- **func_002073E0** (95.2%, 3 bad): `*bits |= m` gets v1 here, v0 there (the original
  stores before `lui v0, 0x7000`). Tried six forms + the pragma sweep. Possibly the guide's
  "v0 live at the exit of a void function" rule.

## New idioms (for the guide at the promotion)

- *Two DMA-tag writers in one file*: `p[0] = w0; p[1] = w1; SPR = p + 2;` (205970 /
  205DE0 / 206030: words read before the pointer only when passed through an inline,
  `t204_dma`) and `*p++ = w0; *p++ = w1; SPR = p;` (2061D0: the pointer formed as
  p + 4 + 4).
- *Register order = reverse declaration order* (again): 205000, 205C40 (all locals at the
  top), 2065B0, 2075F0. Assigning in the original's load order while declaring in reverse
  fixed them.
- *A callee's byte return masked by the caller* (`jal; andi v0, 0xFF; bnez`): declare the
  callee `int` and cast `(u8)` at the call (func_002105B0, whose own code ends in `lbu`).
- *A 10-entry jump table with cases 1..8*: add `case 9: break;` (sltiu 0xA).
- *A float constant one ulp under 0.002*: 0x3B03126E = `0.0019999998f`.
- *Strength reduction off*: a row pointer `rows[j]` recomputed as `base + j * 4` in the
  original, strength-reduced here; only the pragma matched (2075F0).
- *A `QVec` local pair* (`QVec v; QVec u;`) swaps their stack slots when declared the other
  way (2066F0).
- New VU0 helpers (unit-prefixed here, candidates for `vu0.h`):
  - `t204_MulMatrix3(d, a, b)`: vu0MulMatrix with 3 rows of b, then row 3 of a stored as
    row 3 of d (`addi $7, $0, 3 ... sqc2 $vf7, 0(d)`); 204C50 / 205970 / 205DE0 / 2061D0.
  - `t204_MinVector(d, a, b)`: `vmini.xyzw` of two vectors (204C50).

## Unit boundary

- **Start 0x204B00**: tu_001FEBA0 before it is battle-setup code with its own .bss /
  .rodata rows; no calls in either direction. The start stays.
- **End 0x2081B0 (is tu_002081B0 part of this file?)**: no hard evidence. What there is:
  - This unit ends with an empty function and a .bss clear (func_00208170 /
    func_00208180, the clear of D_00583570), a typical file tail.
  - tu_002081B0's helpers (func_002081B0 / 81D0 / 81F0 / 82B0 / 82E0 / 8310 / 8340, 8210,
    8260, 8390, 84D0) are global, called by about 10 units, and have no data of their own.
    They look like the SPR-table accessors of tu_00210220 (same shape), not like this
    file's code.
  - func_002084D0 calls this unit's func_002065B0, but tu_00208760 and tu_00208B40 call it
    too, so that says nothing.
  - So: keep the row 0x204B00-0x2081B0; tu_002081B0 is most likely its own file.
- tu_00196E60.c and tu_00212E40.c comment func_00208170 / func_00208180 as
  "tu_002081B0 (asm)": wrong, they are this unit's.

## Promotion list

### staging/tu_00204B00.c → src/tu_00204B00.c

- `config/units.csv` row: `tu_00204B00,c,0x204B00-0x2081B0,0x37BBB0-0x37BBE0,,`
  between StgTexture's row and tu_0020ABD0's.
  - `.rodata` provided: jtbl_0037BBB0 only (func_00207F70's switch, 0x28 + padding);
    `rodata_range.py --staging` and `--data` agree.
  - D_0037BB80 (0x37BB80-0x37BBB0, the f32 table of func_002061D0) stays extern
    (rodata_range.py says so): the asm side keeps it.
- Parked → `INCLUDE_ASM`: func_00204C50, func_00206E40, func_002070E0, func_002073E0, and
  func_00205150 (not tried). Their files move to `nonmatching/tu_00204B00/`.
  - func_00204B00 stays `static` (its only caller is the asm 204C50 then: the jal relocates
    against the local symbol, guide "static callee"; MWCC still emits the unreferenced
    static, checked).
- Data: D_00583570 (.bss 0x583570, `T204List[2]`) stays extern; D_0036DFA0 (.data draw
  table, tu_00300360), D_00399570 (.rodata, also tu_003412E0), D_0058D68C (tu_001DEA00),
  D_00357A10 (VU1 program) extern.
- Prototypes that differ from their homes:
  - `int func_00204F90(Obj70 *, f32)` / `int func_002050E0(Obj70 *, f32)`: they return
    1 / 0; tu_196E60.c, tu_00212E40.c and tu_00300360.c declare them `void`.
  - `void func_002065B0(Obj70 *o, u16 id, void *m, f32 f)`: tu_00300360.c has
    `(void *, int, void *, f32)`, tu_00332E20.c `(T33Mat *, u16, T33Mat *, f32)`.
  - `void func_00205BD0(int k, void *m)` (ScenePreBattle.c: `PbMat *`).
  - `int func_002105B0(u16 id, int k)` local (tu_00210220 asm; the callers here mask the
    byte).
  - `void func_00205150(void)` (no C declaration elsewhere; called by MotionManager asm).
  - func_00204C50 takes `int a, int b` (no `andi` on them).
- Local types: `T204Mdl` (model record: f2E pass, f2F flags, f38 count, f3C entries),
  `T204Ent` (0x10 DMA entry), `T204Blk`, `T204List` (0x750), `T204Mat`, `T204Tex`.
- New idioms above go to the guide; the two VU0 helpers can go to `vu0.h`.

## What remains

- func_00205150 (0x7E0): not started. It reads the list's second half (n2 / o2 / f2), calls
  func_002081F0 / func_002106B0 / func_001FA780 / func_002081B0(id, 10), uses
  vu0UnitMatrix, vu0OuterProduct (twice), a 4-row MulMatrix, TransMatrix, FTOI4 and a
  vsqrt distance; two branches (id class 0x36 or not) with the same packet tail.
- The two "nops before div.s" functions: one more idea is a block-local temporary for the
  division whose value comes from an inline asm (as in func_00205150).
- func_002073E0: the v0 / v1 temp; func_00204C50: the a1 reuse.

## For the next review

- Promotion as listed; no header change needed, no boundary change.
- The tu_00196E60.c / tu_00212E40.c comments on func_00208170 / func_00208180 can be fixed
  at the promotion (they are tu_00204B00's).
