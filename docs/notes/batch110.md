# Batch 110 (harness only): tu_00300360 group A, 0x3077F0-0x309350

Queue item 110. Staging file `staging/tu_00300360.c`.

## Summary

- **48 / 48 functions MATCH** in the harness (0x3077F0-0x309350, 0x1B60 bytes): stage-object
  action types 16-21 of ObjAction.c's type table D_0038DDC0 (rows 0x38E0C0 ... 0x38E1B0).
  Checked with and without `-I scratch_b110/inc` (the live `include/`), `--data` clean.
  Nothing parked.
- The file is the next part of `src/tu_00300360.c` (one C unit since batch 107). Types, data
  and helpers marked `from src/tu_00300360.c` are copies of the unit's own; func_00300360 /
  func_00302500 are static C copies of the unit's statics. The promotion drops the copies
  (promotion list below).
- `tools/loop_guards.py --unit tu_00300360`: in this range only func_00309110 has a
  constant-init guard (it has the `T304Idx` counter).
- No 0x30-wrapper macro family in this range. The two spawner groups (types 17 and 21) share
  four wrapper shapes, now macros `T307_RESET / T307_F00 / T307_F08 / T307_F18` (G = the
  group): 0x307DB0 / 0x308FE0, 0x307DD0, 0x307FB0 / 0x309060, 0x307FD0 / 0x309080.
- Type changes the unit needs (checked in a scratch copy of src: still 86 / 86 MATCH):
  T305Ent gets the flags word `u32 fC` at 0xC, T305Phys.f124 becomes `f32`, and
  func_00303D10 returns `int` (it was `u8`).

## Per-function table

"Draft" = matched in the first compile of the whole file (34 functions). "Runs" counts the
extra harness runs for that function (variant files run many versions in one run).

| address | size | link | runs | what made it match |
|---|---|---|---|---|
| 3077F0 | 0x34 | global | draft | type 16 init (copies the masks to D_005E8B70) |
| 307830 | 0x54 | global | draft | f14 iterator; calls static 307890 (forward-declared) |
| 307890 | 0x188 | static | 2 | x declared before y, `yy = y0 + y` in the outer loop, a `u32 id` local per node |
| 307A20 | 0x2C | static | draft | |
| 307A50 | 0x4C | static | draft | forward-declared (307A20 passes its address to func_001907E0) |
| 307AA0 | 0x68 | global | draft | |
| 307B10 | 0xB4 | global | 1 | `int k` (a `u8 k` keeps an `andi 0xFF` before func_002BB2A0) |
| 307BD0 | 0x84 | global | 1 | loop `for (k = 0; k < n; k++) { e = &h->f10C[k]; ... }` (with `e++` in the for MWCC loads the base before the guard) |
| 307C60 | 0x144 | global | 3 | same loop; the bits as types.h's one array `D_0058DBA0[0x278 + (k >> 3)]` / `[0x508 + ...]` (Field.c's spelling) with the mask written in each statement |
| 307DB0 | 0x20 | global | draft | T307_RESET (ObjAction's func_002BB640 calls it) |
| 307DD0 | 0x2C | global | draft | T307_F00 |
| 307E00 | 0x48 | global | draft | |
| 307E50 | 0x160 | static | 2 | as 307890 |
| 307FB0 | 0x20 | global | draft | T307_F08 |
| 307FD0 | 0x24 | global | draft | T307_F18 |
| 308000 | 0x2C | global | draft | |
| 308030 | 0x128 | global | 1 | `u32 k = o->f5A;` read before func_002081F0 (see 3081E0) |
| 308160 | 0x20 | global | draft | |
| 308180 | 0x24 | global | 1 | func_00303D10 declared `int` (the original masks the result: `andi 0xFF` after the call) |
| 3081B0 | 0x24 | global | draft | |
| 3081E0 | 0x68 | global | 2 | `u32 k` + `u32 i`, `k + i`: a `u8` / `int` k makes MWCC strength-reduce `k + i` into an extra register (24 type pairs x 4 prototypes tried, only u32 / u32 matches) |
| 308250 | 0xC | global | draft | |
| 308260 | 0x28 | global | draft | |
| 308290 | 0xF8 | static | draft | |
| 308390 | 0xB4 | static | 1 | `Eff *e;` declared before `T302Fx *fx;` |
| 308450 | 0x70 | static | draft | |
| 3084C0 | 0x188 | global | 1 | the random byte as `SPR(u32, 0x15C) >> 16` without t302_rand's `& 0xFFFF` (with it MWCC keeps an `andi`) |
| 308650 | 0x74 | global | 2 | no `default`, `break` and one `return 0` after the switch (with a default MWCC folds the `if` into `sltu`) |
| 3086D0 | 0x8 | global | draft | |
| 3086E0 | 0x8 | global | draft | |
| 3086F0 | 0x8 | global | draft | |
| 308700 | 0x58 | global | draft | in the .sdata table D_0039C288 |
| 308760 | 0x24 | global | draft | |
| 308790 | 0x78 | global | 1 | `if (!act_on(st) && func_00308760(i)) return 0; return 1;` |
| 308810 | 0xA4 | global | draft | |
| 3088C0 | 0x4C | global | draft | |
| 308910 | 0x16C | global | 3 | test `(o->f69 & 7) ? 0 : 1` (sltu / xori); the byte at 0x67 as a member (`o->pad67`; a `((u8 *)o)[0x67]` cast puts `o + 0x67` into an s-register) |
| 308A80 | 0xBC | global | draft | in the .data draw table D_0036DFA0 |
| 308B40 | 0x28 | global | draft | |
| 308B70 | 0xC | global | draft | |
| 308B80 | 0x1FC | global | 1 | the quaternion normalize written out in the loop (see idioms); `c.f124` stored before `c.f120` |
| 308D80 | 0x260 | global | 5 | `vu0CopyVector` for the three vector copies; `for (i = 0, n = h->f4, e = (T305Ent *)h->e; ...)` |
| 308FE0 | 0x20 | global | draft | T307_RESET |
| 309000 | 0x54 | global | draft | |
| 309060 | 0x20 | global | draft | T307_F08 |
| 309080 | 0x24 | global | draft | T307_F18 |
| 3090B0 | 0x60 | global | draft | |
| 309110 | 0x238 | global | 1 | `T304Idx i;` declared before `int hit;` |

Linkage: static only where every caller is in this file and no table holds the function. The
others are global because of the ObjAction type table D_0038DDC0 (rows 0x38E0C0-0x38E1B0),
ObjAction's func_002BB640 (calls 307DB0 / 308250 / 308FE0), the .sdata table D_0039C288
(308700), the .data draw table D_0036DFA0 (308A80) and the groups' `fn` members
(D_0036DDE0.fn = 308030, D_0036DEB0.fn = 309110).

## Parked

None.

## New idioms

- *Two bit arrays updated together, the second load scheduled above the first store*: they are
  one object. Here types.h's `D_0058DBA0[0x278 + (k >> 3)]` and `[0x508 + (k >> 3)]` (the
  MiniMap map objects, Field.c's spelling). With two externs (0x58DE18 / 0x58E0A8) MWCC knows they
  do not alias and loads both bytes first; pointer locals do not change that. Write the mask
  in each statement, `|= (u8)(1 << (k % 8))` / `&= ~(u8)(1 << (k % 8))`: an `m` local swaps
  the mask and address registers (307C60).
- *`k + i` strength-reduced into an extra register although the guide's int-conversion trick is
  used*: make both `u32` (`u32 k = o->f5A; u32 i;`). With a `u8` k, or an `int` k or i, MWCC
  adds a pointer IV (3081E0 / 308030).
- *A `default: return 0;` makes MWCC fold `if (call()) return 1;` into `sltu`*: leave out the
  default, `break` from the case, and put one `return 0` after the switch. The branch to it gets
  the `daddu v0, zero, zero` in its delay slot (308650).
- *`sltu v0, zero, v0; xori v0, v0, 1; beqz` on a masked byte*: `if ((o->f69 & 7) ? 0 : 1)`.
  `== 0` and `!` give a plain `bnez`, a `(u8)` cast gives `xor / sltiu` (308910).
- *A byte written through `((u8 *)o)[0x67]` gets its address in an s-register*: use a
  struct member (types.h has `u8 pad67;`, a real member: rename it `f67` at promotion).
- *`vu0Sqrt` as an argument of `vu0DivVector`, or inside a static inline, is a `jal`* (vu0.h
  already says so). Write the normalize in the function:
  `vu0MulVector(&sq, q, q); len = vu0Sqrt(sq.x + sq.y + sq.z + sq.w); vu0DivVector(q, q, len);`.
  The extra s-register and the 0x10 bigger frame were symptoms of the `jal` (308B80).
- *`lq a2, 0(rA); sq a2, 0(rB)` (plus a `nop`) in a function that uses COP2* is
  `vu0CopyVector(dst, src)`. A plain struct assignment gives `lq v0 / sq v0` (308D80; guide's
  table near the end).
- *For-init order decides what goes into the guard's delay slot*: `for (i = 0, n = h->f4, e =
  h->e; ...)` matched; `n` before the for, or `e` first, put `e`'s `addiu` above the guard
  (308D80; the guide's note on 0x307250).
- *Two float members stored in the original's load order*: the original loads 0x18 before 0x14,
  so the source stores `c.f124` before `c.f120`. In the wrong order the harness reports
  "inconsistent: D_005E8B10" (308B80).

## Promotion list (into `src/tu_00300360.c`)

No `config/` change: the unit row `tu_00300360,c,0x300360-0x30B0B0,,,` and the file map
already cover the range; the data stays extern.

1. **Functions**: replace the 48 `INCLUDE_ASM` lines func_003077F0 ... func_00309110 (src lines
   2362-2456) with the staging file's functions, in address order (the staging order). Keep the
   forward declarations of the statics func_00307890 / func_00307A50 / func_00307E50 (callers sit
   above them in address order). Keep the wrapper macros `T307_RESET / T307_F00 / T307_F08 /
   T307_F18`, the inline `t308_wait` and the section comments.
2. **Drop the copies**: types Vec, Mat, PQ301, T304Idx, T304Cam, ActSlot, T305Box, T302ORec,
   T302Rec, T302Grp, T302Col, T302Fx, T302XZ, T302Hdr, T305Ent, T305Phys; macros OBJ_POS,
   SPR_C0; inlines act_on, t302_rand, t305_fx; the static copies func_00300360 / func_00302500.
3. **Type changes in src** (scratch copy of src with all three: 86 / 86 MATCH):
   - T305Ent: `u8 pad08[8];` becomes `u8 pad08[4]; u32 fC; /* 0x0C flags: 1 = at the object's
     position, 2 = no start angle */`;
   - T305Phys: `int f124;` becomes `f32 f124;` (0x3069D0's `c.f124 = 0` is the same `sw zero`);
     keep src's `T305Box *box` (staging has `void *box`; `c.box = func_00210650(*e)` converts
     from `void *` without a cast);
   - func_00303D10: return type `u8` becomes `int` (0x303D10 still matches; 0x308180 needs it).
4. **New types** (add to the unit's type list): T307It, T307Set, T308Par (D_005E8B30), T308Fall
   (D_005E8B10), T308Body (D_005E8310), T309Par (D_005E8300).
5. **New data externs** (staging lines "---- data ----"): D_0039C7A8, D_005E8B70[16],
   D_00398150[] (.rodata, asm), D_0036DDE0, D_0036DEB0, D_0039C7A4, D_005E8B30,
   D_0039C288[2], D_005E8310[2][16], D_005E8B10, D_0039C7A0, D_003981B0[] (.rodata, asm),
   D_005E8300. Data ranges of this group: `.bss` 0x5E8300-0x5E8BB0 (D_005E8300, D_005E8310,
   D_005E8B10, D_005E8B30, D_005E8B70), `.sbss` D_0039C7A0 / A4 / A8, `.data` D_0036DDE0 /
   D_0036DEB0 (and the draw table D_0036DFA0, referenced by asm only). No `.rodata` emitted. The
   bit arrays are types.h's `D_0058DBA0` (no new extern).
6. **New prototypes** of other units' functions: copy the staging block "other units"; the
   declaration comparison script found no clash with a declaration already in src (40 names are
   new). New macros OBJ_SEEN (the same as ObjAction.c's) and OBJ_F67.
7. **Header candidates** (real-build agent): types.h `Obj70.pad67` -> `f67 /* 0x67 */` (no
   other user; then OBJ_F67(o) becomes `o->f67`); OBJ_SEEN into ObjAction.h (two files define
   it); Field.c's func_0018EE10 / func_0018F2C0 prototypes into Field.h (local here).

## What remains in the unit

Group B, 0x309350-0x30B0B0 (queue item 114): 0x309350 ... 0x30AFA0, still asm. The
two prototypes func_00309990 / func_00309B30 (asm) in the staging file come from there.

## For the next review

- D_0039C288 (.sdata, `{NULL, func_00308700}`) is in tu_002F9D10's `.sdata` row of the file
  map (0x39C228-0x39C290) and is also read by tu_0024EDC0 0x2500A0. Probably a boundary
  question; it changes nothing while the data stays extern.
- The queue item asked for same-file callees "defined above their callers"; in address order
  307830 / 307A20 / 307E00 come before the statics 307890 / 307A50 / 307E50 whose address they
  pass to func_001907E0. A forward `static` declaration matched (no reorder needed).

## Scratch scripts (scratch_b110/, not tracked)

- `multirefs.py SYM ...`: refs.py for many symbols in one scan (functions, by unit).
- `applyvar.py VARIANTS NAME FUNC`: puts one version of a variants file into the staging file.
- `declcmp.py`: compares the extern declarations of src and the staging file.
- `srcchk.py`: writes `src_types.c`, a copy of src with the three type changes, for the harness.
- `gen*.py`: variants generators (type combinations, loop forms).
