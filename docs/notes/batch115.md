# Batch 115 (real build): tu_00300360 group B promoted, tu_00236970 0x238A50, large functions

Queue item 115.

## Summary

- **Item 1 (promotion), part 1**: the 39 matching staging functions of 0x309350-0x30B0B0
  (batch 114) are in `src/tu_00300360.c` in place of their `INCLUDE_ASM` lines; the three
  parked ones (0x309C20, 0x30A990, 0x30AFA0) keep theirs, their attempts moved to
  `nonmatching/tu_00300360/`. 173/173 MATCH in the harness, sha1 OK at the first build,
  progress 27.995% -> 28.291% (1788 -> 1827 functions). `staging/tu_00300360.c` and
  `staging/nonmatching/tu_00300360/` deleted. tu_0030B0B0 is not part of the file (batch 114),
  so the unit keeps its row.
- Header moves (all four "header candidates" of batch 114's list): effect.h's
  func_001CEB30 / func_001CECA0 take `void *b`; types.h `Obj70.f60`; Stage.h and
  StgAmbient.h got the declarations the unit used locally.

## Item 1: the merge

A small script (`scratch_b115/merge.py`, described here because scratch is not tracked):
cut from the staging file the six new types (`/* (new) an effect.c record` up to the data
section), the data externs block `/* 0x309350-0x30B0B0 */`, the effect.c prototype block,
the helpers t309_cell / t309_amb and everything from `/* ==== action type 22` to the end
(the static copy func_00300360 and the copied types / inlines / externs / prototypes stay
behind); replace the three `/* func_X: asm -- PARKED ... */` placeholders by their
`INCLUDE_ASM` lines; insert types after T309Par, data after D_005E8300, prototypes after
func_002DCC20; replace the src lines from `INCLUDE_ASM(..., func_00309350)` to the end with a
section comment, the helpers and the functions; check that the `//@` tags plus the remaining
`INCLUDE_ASM` lines are in address order (201 entries, group B's 42 in the old order).

Promotion list points of `docs/notes/batch114.md`, as done:

1. Functions in address order, section comments kept; the staging file's header (the type-table
   rows of each function) is the comment at the top of the new section.
2. The copies dropped (ActSlot, T302Rec, T302Grp, T302Hdr, OBJ_POS, act_on, t302_rand,
   t302_stage, the static copy func_00300360, D_0036E760, D_0036DEB0, the ObjAction
   prototypes, func_002084D0, func_002F5340, func_00309990).
3. `void func_002F5020(u32 k, int mode);` (was `u8 mode`): group A's two callers still MATCH.
4. New types T309Fx, T309Row, T309Obj, T30ASlot, T30BRec, T30BPar after T309Par.
5. The data externs (block `/* 0x309350-0x30B0B0 */` after D_005E8300).
6. New prototypes func_0024EC30, func_002504A0, func_002504C0 (asm units); func_00309990 /
   func_00309B30 moved to the unit's "defined further down" list (their "asm" comments gone).
7. Linkage as listed (8 statics, each above its callers).
8. Header candidates, all done:
   - `include/effect.h`: `int func_001CEB30(int id, void *a, void *b, int c)` and the same for
     func_001CECA0 (comment says why); `src/effect.c`'s two definitions take `void *b` and store
     `(int)b` into their int fields fF4 / fF8 (both still MATCH). The other C callers pass 0.
     `src/tu_00300360.c` includes effect.h and dropped its local block.
     The parked `nonmatching/tu_00257480/func_00257A50.c` passed `(int)dir` (BROKEN with the
     new prototype: "illegal implicit conversion"): now `dir`, same 99.4% (header says so).
   - `include/types.h`: `Obj70.pad60` -> `u8 f60` (the grid id passed to func_00194CC0); the
     unit and the parked 0x309C20 use `o->f60`.
   - `include/Stage.h`: `f32 func_00193780(int)`, `int func_00194CC0(int, int, int)`
     (Stage.c includes it - still MATCH).
   - `include/StgAmbient.h`: `extern u8 D_0058E1A0[]`, `void func_00220B60 / 00220C90 /
     00220D10(int)`; StgAmbient.c dropped its local extern. tu_00300360.c includes Stage.h and
     StgAmbient.h and dropped its local copies.
   - The guide's headers table says so (effect.h, Stage.h, types.h, StgAmbient.h rows).

Checks: `mwcc_try.py src/tu_00300360.c --data` 173/173, `harness_all.py` 70 units bad 0,
`tools/check_parked.sh` 98 OK / 0 BROKEN, `ninja` sha1 OK.

The batch 114 idioms are in guide §6 (new paragraph "tu_00300360 0x309350-0x30B0B0").

### 0x30AFA0 in the unit (2 runs)

Batch 114's lead (group A's one-`int n` spelling, 11 bad) read in the unit: the 11 bad are
registers only (o / st / r in s1 / s0 / s2, the original s2 / s1 / s0), block order and length
right. Tried: r initialised at its declaration, n declared first, a separate `q` for the select,
`n = 0;` first, `n--`, u32 n (all 11 bad); a u8 n (registers right, the test moves above again
and an extra andi: 6 bad, 67 insns); a separate u8 / int k with an int n, `n = t309_cell(o)`
(= best, 3 bad). Still parked at 97.0%; the parked file's header has this.
