# Batch 146 — tu_0024EDC0 from scratch (harness only)

## Summary

- New staging file `staging/tu_0024EDC0.c`, written from scratch: **54 of 56 functions
  MATCH** in the harness, 2 parked (`staging/nonmatching/tu_0024EDC0/`).
- **Boundary changed** (needs the main session's OK before the promotion, see "Unit
  boundary"): the unit is **0x24E980–0x250FD0, 56 functions**, not the file map's
  0x24EDC0–0x250F30 (48). The last five functions of the tu_0024E5C0 row (the task pool,
  0x24E980–0x24EDC0) and the whole tu_00250F30 row (0x250F30–0x250FD0, 3 functions) belong
  to it. The name tu_0024EDC0 is kept (as tu_00332E20 kept its name in batch 145).
- What the unit is: the stage objects' **tasks** (a pool of 200 `T24Task`s in two lists,
  each running a class of init / free / update / draw functions — the classes of
  tu_00332E20 and three of this file) and their **hit points** (registration of an object
  into a slot, 2-bit part states, per-frame hit bits, the damage table D_0036C390, the
  break of an object).
- Checks: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_0024EDC0.c --short --data`
  (live `include/`) → 54/54 match; `tools/verify.sh staging/tu_0024EDC0.c` → VERIFY PASS.

## Per-function table

Runs = harness compiles that touched the function (the first whole-file compile counts
once for every function).

| addr | insns | runs | note |
|---|---|---|---|
| 0x24E980 | 18 | 1 | pool init (free-list idiom of the guide) |
| 0x24E9D0 | 81 | 1 | free all tasks of a pool (unlink inline) |
| 0x24EB20 | 10 | 1 | `return func_0024EB50(o, NULL, cls, arg)` |
| 0x24EB50 | 56 | 1 | start a task (class init, append to list a or b by `o->f69 & 1`) |
| 0x24EC30 | 97 | 1 | free the tasks of an object |
| 0x24EDC0 | 104 | 1 | free the tasks of an object with a key |
| 0x24EF60 | 151 | 4 | register an object (slot); ternary key, `x <= v` compares, byte loop order (idioms 3, 4, 10) |
| 0x24F1C0 | 17 | 1 | flip the hit-bit row and clear it |
| 0x24F210 | 41 | 1 | read a 2-bit part state |
| 0x24F2C0 | 26 | 2 | write a 2-bit part state (`int k`, not u8) |
| 0x24F330 | 19 | 2 | static; set the hit bit (`u32 i = o->f58`) |
| 0x24F380 | 26 | 2 | static; hit bit in either row: `return a \|\| b;` |
| 0x24F3F0 | 12 | 1 | static; hit points of a slot |
| 0x24F420 | 23 | 1 | static; subtract damage, 1 when used up |
| 0x24F480 | 63 | 3 | damage 0; `(f32)(int)a->f4`, `return r > 1 ? r : 1;` (idiom 1) |
| 0x24F580 | 76 | 6 | damage 2; `m = 200 + E; m /= 400;`, `e` declared before `a` (idiom 2) |
| 0x24F6B0 | 68 | 8 | **PARKED 92.6%** damage 3, see below |
| 0x24F7C0 | 59 | 3 | damage 4; `d = C * F; d += 200.0f;` (no madd, idiom 2) |
| 0x24F8B0 | 64 | 4 | effect of a hit; `int id`, func_002081F0 seen as `(int id)` (idiom 9) |
| 0x24F9B0 | 37 | 2 | sound of a hit; `int id` |
| 0x24FA50 | 25 | 1 | take a timer slot |
| 0x24FAC0 | 36 | 1 | run the 5 timers (`(f32)(u32)` byte) |
| 0x24FB50 | 14 | 1 | start the spin class for an object |
| 0x24FB90 | 16 | 1 | T24Rec free-list init |
| 0x24FBD0–0x24FCA0 | 13–33 | 1 | class D_00389CB0 init / free / update |
| 0x24FCE0 | 139 | 3 | class D_00389CB0 draw (VU0): vu0CopyMatrix save / restore, `cam` / `p` locals first, locals `m, ax, d` (idioms 6, 7) |
| 0x24FF10–0x24FF80 | 5–12 | 1 | class D_00389CD0 (fade out in 1 s) |
| 0x24FFB0–0x250080 | 5–15 | 1 | class D_00389CF0 (hidden for 0.5 s) |
| 0x2500A0 | 130 | 4 | break an object (VU0); `int id`, `id = (u16)(... == 0 ? id : func_002081D0(id))`, `int k` (idioms 3, 5, 9) |
| 0x2502B0 | 121 | 4 | hit the parts near a point (VU0); `int key;` declared before `int id`, `u8 k = 0` index (idioms 8, 11) |
| 0x2504A0 / 0x2504C0 / 0x2504F0 | 8–12 | 1 | wrappers |
| 0x250520 | 90 | 2 | break + effects; `u32 k`, `u32 b` (no andi) |
| 0x250690 | 109 | 6 + sweep | **PARKED 46.8%**, see below |
| 0x250850 / 0x2508E0 | 36 | 1 | call class f10 / f14 of every task |
| 0x250970 | 157 | 3 | apply a hit; `u32 side`, `u16 id` local (with func_002081B0 int) |
| 0x250BF0 / 0x250C90 / 0x250D20 | 36–40 | 1 | draw passes |
| 0x250DB0 / 0x250E00 / 0x250E60 | 18–50 | 1 | free / alloc / reset the hit tables |
| 0x250F30 / 0x250F60 / 0x250F90 | 9–13 | 1 | swap in / out the second pool; save the hit points (0x400 bytes) |

## Parked

- **func_0024F6B0** 92.6% (5 bad of 68), FPR colouring only: the quotient
  `(200 + level) / 400` goes to `$f2` (the 400.0f register) in the original, to `$f3` here;
  every other instruction is equal. 8 runs (expression orders, locals, compound forms,
  inlines, T24Ent / T24Sub base, pragma sweep). File:
  `staging/nonmatching/tu_0024EDC0/func_0024F6B0.c`.
- **func_00250690** 46.8% (94 bad of 109), GPR colouring only: same 109 instructions in
  the same order; the original keeps every temporary off `$v0` (`$v1` / `$a1` / `$a0`),
  this C uses `$v0` after the update call. 6 runs + the pragma sweep (nothing better).
  File: `staging/nonmatching/tu_0024EDC0/func_00250690.c`.
- Both park files are variants files: re-run with
  `tools/dk.sh python3 tools/mwcc_try.py staging/tu_0024EDC0.c --variants staging/nonmatching/tu_0024EDC0/<func>.c`.

## New idioms (for the guide at the promotion)

1. **`return r > 1 ? r : 1;`** (u32) gives `sltiu $at, r, 2; bnez $at; nop; b; nop; li v0,1`;
   `r >= 2 ? r : 1`, `if (r < 2) r = 1;`, `r < 2 ? 1 : r` give `sltiu $v1` / `beqz` forms.
2. **FP contraction and order through compound assignment**: `d = C * F; d += 200.0f;`
   gives `mul.s; add.s` where `C * F + 200.0f` (one expression, a local, or an inline)
   fuses to `adda.s / madd.s`; `m = 200.0f + E; m /= 400.0f;` computes the quotient first
   as in the original, while `(200.0f + E) / 400.0f` inside the product (or in a local /
   inline) is scheduled after the other factor.
3. **`if (x <= v)` for `slt $at, v, x; bnez $at`**: in 0x24EF60 `if (*hp * 2 <= v) m++;`
   matched, `if (v >= *hp * 2)` and `if (!(v < ...))` gave `slt $v0` and a register.
4. **Ternary with the call in the second arm**: `key = (fl & 0x8000) == 0 ? id :
   func_002081D0(id);` gives `bnez → call placed after; b merge; daddu v0, id` (the
   original's layout); `(fl & 0x8000) ? call : id` and `!(fl & 0x8000) ? id : call` give the
   beqz layout; the if/else statement gives the bnez layout with other registers.
5. **One mask at the merge**: `int id = o->f54; ... id = (u16)((fl & 0x8000) == 0 ? id :
   func_002081D0(id)); if ((u16)id == 0xFFFF)` gives `daddu s4, v0` in the call arm and
   one `andi s4, s4, 0xFFFF` at the merge (in the next jal's delay slot); later int uses
   are unmasked. A `u16 id` masks at every later int argument.
6. **Matrix save / restore around a draw = vu0CopyMatrix** (`lq a2..t1` / `sq` through a
   pointer register); a C struct copy of the 0x40 matrix is scalarised to fixed stack slots.
7. **Pointer locals initialised before float math are loaded first** (0x24FCE0:
   `u8 *cam = D_0039C4C0; QVec *p = T24_POS(o);` before `f32 s = ...`): the original loads
   the gp variable and `o + 0x30` before the float constants.
8. **A `u8` index variable set to 0 in the inner block** (`u8 k = 0; ... D_003993F8[k]`)
   gives `andi v1, $zero, 0xFF` (constant propagated, narrowing kept); `(u8)0` folds away,
   a `u8 k = 0` at function scope keeps a saved register, an inline u8 parameter folds.
9. **The callee's parameter type decides the mask, per caller**: types.h declares
   func_002081F0 / func_002081D0 with `u16 id`; this unit passes `int` ids unmasked (as
   batch 145 found for func_002081B0). The staging file sees both as `(int id)` through a
   rename around the includes (`#define func_002081F0 t24_func_002081F0_u16` before
   `types.h`, `#undef` + `void *func_002081F0(int id);` after). A clean switch in types.h
   (like batch 145's T_2081B0_U16) is for the promotion (see the promotion list).
10. **2-bit field loops**: `u8 *b = &part[n * 8]; int sh = s % 8; x = (b[s >> 3] >> sh) & 3;`
    (base first, shift amount second, index at the use) matched; `b = base + (s >> 3)`
    first, or the shift computed first with the pointer after, did not.
11. **Declaration order picks the saved registers**: 0x2502B0 matched only with
    `int key; int id = o->f54;` and `key = (u16)func_002081D0(id);` as a statement
    (id = s0, key = s1); `int id = ...; int key = ...;` swapped them.
12. `u32` for a byte that is compared unsigned and passed on (`u32 b = o->f5A; if (b < 0xFF)`,
    `u32 side` in 0x250970): no `andi 0xFF`, `sltiu`.

## Unit boundary (NEEDS FABLE: yes — boundary)

Evidence:

- **End**: the whole tu_00250F30 row belongs here. func_00250F30 sets
  `D_0039C6B4 = &D_0059E9C0` and calls func_0024E980 (pool init of this file);
  func_00250F60 calls func_0024E9D0(D_0039C6B4) and sets `D_0039C6B4 = &D_005A02E0`;
  func_00250F90 copies 0x400 bytes from `D_005A02E0.hp` (D_005A1C00) and returns `p + 0x400`.
  All three use this unit's `.sbss` D_0039C6B4 and `.bss` D_005A02E0. tu_00250FD0 starts
  the next unit (its own `.data` 0x36C3B0, `.bss` after 0x5A2210).
- **Start**: in the tu_0024E5C0 row, 0x24E980–0x24EDC0 (func_0024E980, func_0024E9D0,
  func_0024EB20, func_0024EB50, func_0024EC30) are the task pool: they use D_0039C6B4, share
  the unlink code with 0x24EDC0 / 0x250690, and are called from this unit (0x250E60,
  0x250F30, 0x250F60, 0x24FB50, 0x2504C0 ...) and from tu_00332E20 / tu_00300360.
  0x24E5C0–0x24E980 (func_0024E5C0, 0x24E7C0, 0x24E820, 0x24E940, 0x24E970) are Chara
  action helpers called only from tu_00151020 and using Chara fields, D_004E5BE0,
  D_00484350 and D_005BD9C0 — they stay a unit of their own.
- **.bss**: D_0059E9C0 (second pool, 0x1920), D_005A02E0 (T24Main, 0x1B30) and D_005A1E10
  (0x80 × 8-byte T24Rec) cover **0x59E9C0–0x5A2210**; nothing outside this unit references
  0x59E9C0–0x5A1C04 (D_005A0000 / D_005A00B0 are only splat labels inside it). The file map
  gives 0x59AA90–0x5A1C04 to SeManager.c, which is wrong at its end (and, as the queue
  already says, D_0059AB28 in it is tu_002488C0's).

Corrected rows:

- `config/units.csv` (new row, between `tu_002488C0` and `ItemModel`):
  `tu_0024EDC0,c,0x24E980-0x250FD0,,,`
- `config/file_map.csv` `.text`:
  - `0x0024E5C0,0x0024E980,.text,mwcc,tu_0024E5C0,low,...; 5 funcs`
  - `0x0024E980,0x00250FD0,.text,mwcc,tu_0024EDC0,low,...; 56 funcs (batch 146: the pool functions 0x24E980-0x24EDC0 and the row tu_00250F30 joined)`
  - the `tu_00250F30` row goes away.
- `config/file_map.csv` `.bss`: `0x0059E9C0,0x005A2210,.bss,mwcc,tu_0024EDC0,...` and the
  SeManager.c row ends at 0x59E9C0 (its exact split with tu_002488C0's D_0059AB28 is for the
  next map work).
- The other data rows of the map are right: `.data` 0x36C390–0x36C3B0, `.rodata`
  0x389CB0–0x389D10, `.sbss` 0x39C6A8–0x39C6C0 (the map's `.sbss` row already names
  tu_0024EDC0).

## Promotion list

- `src/tu_0024EDC0.c` = the staging file; `config/units.csv` row above (no rodata / data /
  sdata field: everything stays extern — the three class tables at 0x389CB0 and the damage
  table at 0x36C390 are function-pointer tables in the asm data files, no string literals,
  no jump tables). Map rows: see "Unit boundary"; re-run configure.py after the map change
  (tu_0024E5C0 shrinks, tu_00250F30 disappears).
- Two parked functions go back as INCLUDE_ASM lines (their placeholders in the staging
  file), the attempts to `nonmatching/tu_0024EDC0/`.
- **Linkage**: static (their only caller 0x250970 keeps t0 / t1 / a1 / v0 across the calls):
  func_0024F330, func_0024F380, func_0024F3F0, func_0024F420. Global (other units call
  them): 0x24EB20, 0x24EB50, 0x24EC30, 0x24EF60, 0x24F1C0, 0x24F210, 0x24F2C0, 0x24F8B0,
  0x24F9B0, 0x24FA50, 0x2504A0, 0x2504C0, 0x2504F0, 0x250690, 0x250850, 0x2508E0, 0x250970,
  0x250BF0, 0x250D20, 0x250DB0, 0x250E00, 0x250E60, 0x250F30, 0x250F60. Same-file callers
  only (left global here, all callers match; static candidates): 0x24E980, 0x24E9D0,
  0x24EDC0, 0x24FAC0, 0x24FB50, 0x24FB90, 0x2500A0, 0x2502B0, 0x250520, 0x250C90 (no
  users), 0x250F90 (no users); the class functions are reached only through the `.rodata`
  tables (extern, so global is fine).
- **func_002081F0 / func_002081D0 (types.h `u16 id`)**: this unit needs `(int id)` for both
  (F8B0, 2500A0, 2502B0 pass int ids unmasked). Suggest a types.h switch like batch 145's
  `T_2081B0_U16` (e.g. `T_2081xx_INT`) and drop the staging file's `#define / #undef`
  rename. The file uses types.h's default `int` func_002081B0 (it does not define
  T_2081B0_U16; with the u16 view 0x250970, 0x2500A0 and 0x24EF60 stop matching).
- **Prototype conflicts with other C units** (re-check those units after the promotion):
  - tu_00332E20.c: `int func_0024EB20(O33 *o, void *cls, void *arg)` and
    `int func_0024EB50(O33 *o, int a, void *cls, void *arg)` (here `void *` result,
    `T24Class *`, `void *key`); `void func_0024F2C0(int o, int i, u8 k)` (here
    `(Obj70 *o, int i, int k)`; tu_00332E20 passes `(int)o` — an argument-order matter,
    guide batch 87); `void func_0024F8B0(u16 id, T33Vec *pos)` /
    `void func_0024F9B0(u16 id, ...)` (here `int id`, `QVec *`); its
    `T33R6B8 *D_0039C6B8` is this file's `T24Rec *D_0039C6B8` (same object).
  - tu_00300360.c: `void func_0024F8B0(u16 id, QVec *pos)` / `func_0024F9B0(u16 ...)`
    (here `int id`).
  - StgTexture.c: `void func_00250970(Obj70 *o, float *pos, Chara *c, int n)` (here
    `QVec *pos`).
  - Stage.c: `int func_003525B0(int)`; ObjAction.c / SceneTitle.c and this file use
    `u8 *func_003525B0(int)`.
  - The shared task types (T24Task / T24Class / T24Pool) would belong in a header if
    tu_00332E20 is to use them (it has its own views today).
- The prototypes of tu_00332E20's functions used here (func_00332390, func_00332CF0,
  func_00333560, func_00333910, func_00334510, func_00335EE0, func_00333310) were taken
  from the scratch copy of `src/tu_00332E20.c` before batch 145's edits; they are
  `void (void)` / `void (Obj70 *, f32)` there too.

## What remains

- Only the two parked functions (both colouring-only; 0x24F6B0 is one register pair).

## For the next review

- **Boundary**: confirm the corrected range and map rows above before the promotion.
- The int view of func_002081F0 / func_002081D0 needs a types.h decision (switch or a
  plain `int` declaration if every other user still matches).
- func_00250690's mismatch class (an identical instruction stream, only `$v0` avoided for
  temporaries after an indirect call whose result is only tested) might be worth a small
  study: func_0024EC30 / func_0024EDC0, the same code without the update call, match.
