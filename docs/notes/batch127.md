# Batch 127 (real build): tu_00258A10 promoted, tu_00161620 at 19 of 22

Queue item 127.

## Summary

- **Item 1 (tu_00258A10)**: the 13 file-map rows 0x258A10-0x25CDA0 are one C unit,
  `src/tu_00258A10.c` (88 functions), done like batch 107. The merge alone came first: sha1 OK,
  progress unchanged at 31.221%. Then batch 128's 45 staging functions were promoted with
  `tools/promote.py`. All 45 match, so 45 of 88 are C, and progress was 31.636% (2059 functions).
  `staging/tu_00258A10.c` is deleted. It had no parked files.
- **Item 2 (tu_00161620's 14 small functions)**: all 14 match, so the unit had 15 of 22 in C.
- **Item 3 (the four larger functions)**: all four match: 0x161FA0, 0x1631E0, 0x163D30 and
  0x164090. tu_00161620 now has **19 of 22** functions in C. The three left are 0x161920 (0x600),
  0x1623E0 (0x490) and 0x162DC0 (0x420).
- Final: **32.039%** (2077 of 4974 functions). The batch started at 2014. Every unit matches, sha1
  is OK, and `tools/check_parked.sh` reports 107 OK, 0 broken.
- The session was cut off once by the usage limit. After the restart, `tools/verify.sh` passed
  on the edits as left (32.000%, 2076 functions) before the work went on.

## Item 1: the merge (config)

- `config/units.csv`: a new row, `tu_00258A10,c,0x258A10-0x25CDA0`.
- `config/file_map.csv`:
  - `.text`: one row 0x258A10-0x25CDA0, 88 functions.
  - `.data`: tu_00257480's row now ends at 0x36C6D0. The three old rows 0x36C6D0-0x36C750 are
    joined into one row for tu_00258A10.
  - Renamed to tu_00258A10: `.rodata` 0x38AD40-0x38BBE0, `.sdata` 0x39C128-0x39C138, `.sbss`
    0x39C6F0-0x39C6F4 and `.bss` 0x5A4F60-0x5BDC00.
- `config/functions.csv`: all 88 rows now name tu_00258A10.
- Header moves. Each prototype had the same type in every unit, and the local copies are removed:
  - `types.h` `int func_0016B230(Chara *)`, from effect.c, tu_00151020.c, tu_001D5740.c,
    tu_002488C0.c, tu_00257480.c and tu_00258A10.c.
  - `types.h` `void func_00222FF0(int, QVec *)`, from tu_00257480.c and tu_00258A10.c.
  - `effect.h` `void func_001CE920(int, QVec *, QVec *, int, int)`, from tu_00258A10.c.

## Items 2 and 3: tu_00161620 (the battle camera)

The unit's types, defined in `src/tu_00161620.c`:
- `T161Rec`: the 0xF0 record D_004C3F50[side]. It is types.h `Rec0F0` seen from this unit.
- `T161Cam`: the 0x240 camera D_004C4130[side], types.h `Rec240`.
- `T161Shake`: the shake block at record + 0x40.
- `T161Ray`: func_001FB4C0's ray test.
- `T161Gnd`: func_001FA780's ground probe.
- `T161Ev` / `T161EvKeys` / `T161Key`: the event camera and its keys.

Field changes in this batch: `T161Rec.f28` is now `T161Ev *`, `f30` is `f32`, and `fA0` is a
`QVec` (it was padding). func_00161FA0 writes `NULL` / `0.0f` to f28 / f30, which is the same
code as before.

| address | size | static | how it matched |
| --- | --- | --- | --- |
| 0x161620 | 0x90 | yes | the draft |
| 0x1616B0 | 0xE0 | no | the draft; header parameter `Chara *` (was `void *`) |
| 0x1617E0 | 0x140 | yes | the draft |
| 0x161F20 | 0x80 | yes | the draft |
| 0x161FA0 | 0x320 | no | typed parameters `(T161Rec *, Chara *, T161Cam *)` (a few runs) |
| 0x1622C0 | 0x120 | no | the draft |
| 0x162870 | 0x160 | yes | the draft |
| 0x1629D0 | 0x2C0 | yes | the outer products use the hit normal `r1.f30` |
| 0x162C90 | 0x130 | yes | `s = 5.0f; t161_decay(&r->f14, s);` (keeps the `neg.s`) |
| 0x1631E0 | 0x330 | yes | the second wrap in a block variable `a`; volatile `abs.s`; 3 runs |
| 0x163510 | 0x270 | yes | the draft |
| 0x163780 | 0x1C0 | yes | the draft |
| 0x163940 | 0x270 | yes | the draft |
| 0x163BB0 | 0x180 | yes | `eye.y = pos.y - 200.0f; if (h - 50.0f < eye.y) eye.y = h - 50.0f;` |
| 0x163D30 | 0x360 | yes | `cam`, `c`, `o` locals read in that order; `h - 50.0f` shared; 5 runs |
| 0x164090 | 0x370 | yes | the exact constant `0.17453293f`; `(f32)(n - 1) < r->f30`; 2 runs |
| 0x164400 | 0x1D0 | yes | `if (r->f20 == NULL \|\| r->f24 == NULL) return;`, `160000.0f < vu0Distance2XZ(...)` |
| 0x1645D0 | 0x240 | no | a function-level `QVec *v;` set before each vu0 call (head and tail) |

"The draft" means the first full draft of item 2, compiled once, or that draft with its locals
reordered to fit the original's stack offsets. Which rows needed the reorder was not recorded.
0x161790 already matched before this batch. The rows marked "static" are called only inside the
unit. Making 0x1631E0, 0x163D30 and 0x164090 static (and dropping their prototypes) left their
callers 0x163940 and 0x1645D0 matching.

The four larger functions were each written as a `tools/gen_variants.py` template:
`scratch_b127/t_fa0.c`, `t_1e0.c`, `t_d30.c` and `t_090.c` (git-ignored).

### Header changes

- `include/tu_00161620.h` declares `typedef struct T161Rec T161Rec;` and
  `typedef struct T161Cam T161Cam;` as incomplete types (the MmCam pattern). It also declares
  `func_00161FA0(T161Rec *, Chara *, T161Cam *)` and the new `func_001645D0(T161Rec *, f32, f32)`.
- `src/StateBattle.c` casts its `Rec0F0` / `Rec240` blocks at its four calls. This is the same
  code. Its local `func_001645D0(Rec0F0 *, ...)` prototype is removed.
- `include/types.h` Chara: byte 0x199 now has the bits `b199_0` .. `b199_3`, after an unnamed
  `s8 : 6` that closes byte 0x198. The size and offsets are unchanged; `u8 pad19A[2]` follows.
  0x164090 sets `b199_3` on the character and on its `m.f90`.

## Parked

None.

## New idioms (also in guide §6, block "tu_00161620, the battle camera")

- **A constant through a local keeps its `neg.s`**: `s = 5.0f; t161_decay(&r->f14, s);`. A
  literal argument folds `-5.0f` to `lui 0xC0A0`.
- **Swapped vu0 operand registers**: one function-level `QVec *v;`, assigned right before each
  helper call.
- **A wrapped angle in a new block variable**: `{ f32 a = t - yaw; ...wrap...; vu0Micro70(m, SPR,
  a); }`. Reusing `t` gave another FPR order (88.6%).
- **Member loads in source order**: `T161Cam *cam = r->cam; Chara *c = r->c; Chara *o = r->f2C;`
  at the top. This gave the original's `lw` order.
- **A clamp with a shared `h - 50.0f`**: `h = call(); if (eye.y > h - 50.0f) eye.y = h - 50.0f;`.
- **A volatile `abs.s`** stays first in its block, so it fills the delay slot of the branch
  before it.
- **An unsigned count to float**: `(f32)(u32 n - 1) < t`.
- **The `||` early return**: `if (a == NULL || b == NULL) return;`.
- **A preset store, then a clamp**: `eye.y = x; if (y < eye.y) eye.y = y;`.
- **Stack order**: the first-declared local gets the highest stack address.
- **Exact float digits**: `0.17453293f` gives 0x3E32B8C3.
- **Typed parameters, not `void *` with typed local copies**, for 0x161FA0. The header uses
  incomplete struct typedefs, and the other units cast at their calls.

## What remains

- tu_00161620: 0x161920 (0x600), 0x1623E0 (0x490) and 0x162DC0 (0x420), all large. The unit's
  types and helpers are in place for them.
- tu_00258A10: 43 of 88 functions are still asm (group 2 onward, the harness lane's items).

## For the next review

- `func_0025CD50` now belongs to tu_00258A10 but is still asm. SecretsScene.c and
  tu_00161620.c declare it locally (`void (void)`). It is a header candidate once there is a
  `tu_00258A10.h`.
- `func_0016B260` is declared locally in ItemModel.c, StateBattle.c and tu_00161620.c. It is a
  types.h candidate; the types were not compared in this batch.
- There are two views of the camera record and the camera: types.h `Rec0F0` / `Rec240`
  (StateBattle.c, MotionManager.c's MmRec0F0 / MmCam), and `T161Rec` / `T161Cam` here.
  StateBattle.c casts at its calls. They could be unified once the layouts agree.
- Chara 0x176 (u16) is read in tu_00258A10.c through a cast macro, `T258_F176(c)`. types.h
  has `pad176` there. It is a types.h member candidate and was not moved.
- types.h Chara got the 0x199 bits (`s8 : 6` pad). The full verify and the parked check are
  unchanged.
