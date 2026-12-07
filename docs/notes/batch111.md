# Batch 111 (real build): tu_00300360 group A promoted, SceneCharaSel 0x2AC6E0, large functions

Queue item 111.

## Summary

- **Item 1 (promotion)**: the 48 staging functions of 0x3077F0-0x309350 (batch 110) are in
  `src/tu_00300360.c` in place of their `INCLUDE_ASM` lines (address order checked by script).
  134/134 MATCH in the harness, sha1 OK at the first build, progress 27.295% -> 27.611%
  (1710 -> 1758 functions). `staging/tu_00300360.c` deleted (there was no
  `staging/nonmatching/tu_00300360/`: nothing parked).
- Items 2 / 3: see below.

## Item 1: the merge

A small script (`scratch_b111/merge.py`, described here because scratch is not tracked):
take the staging file from `/* ==== action type 16: cell switches ==== */` to the end,
drop the forward declaration of func_00307C60 (moved to the unit's "defined further down"
list), write `o->f67` for `OBJ_F67(o)`, replace the src lines from
`INCLUDE_ASM(..., func_003077F0)` to `INCLUDE_ASM(..., func_00309110)` with it, and check
that the `//@` tags plus the remaining `INCLUDE_ASM` lines are in address order.

Promotion list points of `docs/notes/batch110.md`, as done:

1. Functions in address order, the wrapper macros `T307_RESET / T307_F00 / T307_F08 /
   T307_F18`, the inline `t308_wait` and the section comments kept.
2. The copies dropped (types, OBJ_POS / SPR_C0, act_on / t302_rand / t305_fx, the static
   copies of func_00300360 / func_00302500).
3. Type changes in src: `T305Ent` got `u8 pad08[4]; u32 fC;`, `T305Phys.f124` is `f32` (src's
   `T305Box *box` kept), `func_00303D10` returns `int`.
4. New types T307It, T307Set, T308Par, T308Fall, T308Body, T309Par after T305Chara.
5. The 13 data externs (block `/* 0x3077F0-0x309350 */` after D_003981A0).
6. New prototypes: func_003006E0 / func_00309990 (this unit, asm), func_00190FE0,
   func_001910F0, func_002F5020, func_002F5340, func_00210650 (StgTexture.c's type),
   func_002DCC20, func_002BB2A0 (ObjAction.c's definition type); the statics func_00307890 /
   func_00307A50 / func_00307E50 and func_00307C60 in the unit's forward list.
7. Header candidates, all done:
   - `include/types.h`: `Obj70.pad67` -> `u8 f67` (no other user in src / include /
     nonmatching / staging); the staging macro OBJ_F67 is gone.
   - `include/ObjAction.h`: `#define OBJ_SEEN ((u8 *)0x700001E0)`, dropped from
     `src/ObjAction.c`. The parked `nonmatching/ObjAction/func_002B9B40.c` still defines the
     same text (a benign identical redefinition; check_parked OK).
   - `include/Field.h`: `void func_0018EE10(void)` / `void func_0018F2C0(u8 *c, int on)`
     (Field.c's definitions, now checked against it); tu_00300360.c includes Field.h.
   - The guide's headers table says so (types.h and Field.h rows).

Checks: `mwcc_try.py src/tu_00300360.c --data` 134/134, `harness_all.py` 69 units bad 0,
`tools/check_parked.sh` 90 OK / 0 BROKEN (the unit's two parked files are standalone, still
98.2% / 94.3%), `ninja` sha1 OK.

The batch 110 idioms are in guide §6 (new paragraph "tu_00300360 0x3077F0-0x309350").
