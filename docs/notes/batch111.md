# Batch 111 (real build): tu_00300360 group A promoted, SceneCharaSel 0x2AC6E0, large functions

Queue item 111.

## Summary

- **Item 1 (promotion)**: the 48 staging functions of 0x3077F0-0x309350 (batch 110) are in
  `src/tu_00300360.c` in place of their `INCLUDE_ASM` lines (address order checked by script).
  134/134 MATCH in the harness, sha1 OK at the first build, progress 27.295% -> 27.611%
  (1710 -> 1758 functions). `staging/tu_00300360.c` deleted (there was no
  `staging/nonmatching/tu_00300360/`: nothing parked).
- **Item 2**: SceneCharaSel 0x2AC6E0 parked at 68.5% after 3 runs (frame and prologue exact);
  the unit's `.rodata` range widened to 0x38D8F0 so that its jump tables can come from C.
- **Item 3**: tu_00236970 0x238A50 parked at 86.5% after 12 runs (frame, s-registers and spill
  slots exact); `D_003775E0` made `const` in `src/tu_00236970.c`. 0x237EE0 / 0x237A90 and
  ScenePreBattle 0x2D0970 not reached.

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

## Item 2: SceneCharaSel 0x2AC6E0 (0xE40) - parked, 68.5%

Template with parts (the Bezier weights, the angle chain, the colour), three runs, then parked
under the 70%-after-3-runs rule:

| run | result | what changed |
|-----|--------|--------------|
| 1 | 51.6% | first shape; no `&W` in s1, t in f21 |
| 2 | 59.2% | `CsWork *const w = &W;` at function scope (s1), sc declared before t (f20); the `vu0ApplyMatrix` inside a static inline was a real `jal` |
| 3 | 68.5% | `m2 = m; vu0ApplyMatrix(&res, &m2, &wts);` in the body, m2 declared last: frame and prologue exact |

Best attempt: `nonmatching/SceneCharaSel/func_002AC6E0.c` (check_parked OK); its header has
the leads (the first loop's register allocation: the hoisted &x / &m2 / &res / &wts, the
constants 1..4 and the eight table pointers; the second loop's `id * 3 + 0x1A` in s3).

**Rodata range widened**: `config/units.csv` SceneCharaSel `.rodata` is now
0x38D8F0-0x38DB90 (was 0x38DB20-0x38DB90), so the function's two jump tables (0x38D8F0 /
0x38D960) can come from C. The asm function 0x2AD970's three tables (0x38D9D0 / 0x38DA40 /
0x38DAB0) moved into its `.s` file by themselves; build sha1 OK with both still asm.
D_0038D800 (shared with tu_002F9D10) and D_0038D7C0 stay externs.

## Item 3: tu_00236970 0x238A50 (0x430) - parked, 86.5%

12 runs (the cap for a large function), 38.3% -> 86.5%. The steps, each read off a diff (the
idioms are in guide §6, paragraph "SceneCharaSel 0x2AC6E0 / tu_00236970 0x238A50"):

| step | result | change |
|------|--------|--------|
| 1 | 38.3% | first shape (`u8 *blk / *out`, `int k = 0`) |
| 2 | 41.2% | `head = 0; k = tail = 0;` keeps k in s0 (`int k = 0` is copy-propagated) |
| 3 | 44.8% | `int m` with `(u8)(...)`: a u8 m had a byte home at 0xE0 |
| 4 | 82.3% | `n->f4` instead of the TU_ENTS macro, and `extern const u8 D_003775E0[]` (the mask is hoisted into s0) |
| 5 | 83.1% | `ne = (TuEnt *)n->f4 + m;` before the inner loop |
| 6 | 86.5% | ne declared first in the loop block (perm run, 240 versions) |

`src/tu_00236970.c`: `D_003775E0` is now `extern const u8` (all 27 C functions of the unit
still MATCH; Field.c keeps its own non-const extern). The function stays `INCLUDE_ASM` with a
PARKED comment; best attempt and leads in `nonmatching/tu_00236970/func_00238A50.c`
(check_parked OK). Its signature uses `TuBlk (*blk)[8], u8 (*out)[8]`; the only caller,
func_00238780, is asm.

Not reached (budget): tu_00236970 0x237EE0 / 0x237A90, ScenePreBattle 0x2D0970.

## For the next review

- 0x238A50 at 86.5% has two scheduling spots left (header of its parked file): the &q[head]
  IV start above the loop guard, and the numbering of nd / the D_0037C410 base /
  &blk[k][m] in the inner-loop preheader. A fresh run of a few versions may close it.
- 0x2AC6E0's first loop is a register-allocation problem in a 0xE40 VU0 function; low
  priority.
- Next of the queue's step 3: tu_00236970 0x237EE0 / 0x237A90, ScenePreBattle 0x2D0970.
