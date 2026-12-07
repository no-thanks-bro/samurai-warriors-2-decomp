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
- **Item 2**: tu_00236970 0x238A50 still parked, 86.5% -> 91.4% (3 runs, the cap).
- **Item 3, part 2**: tu_00236970 0x237EE0 (0x440) and 0x237A90 (0x450) MATCH; progress
  28.291% -> 28.390% (1829 functions). ScenePreBattle 0x2D0970 (part 3): 3 runs, no change
  (89.1%).
- **Part 3, same-unit follow-ups of the new idioms**: parked 0x2374F0 91.6% -> 96.9% (`volatile
  int k[2]`, `n > 0xFF`, `(e + (u8 *)cur)[0x18]`; 2 runs); parked 0x2391A0 2 runs, no change.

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

## Item 2: tu_00236970 0x238A50 (3 runs) - still parked, 86.5% -> 91.4%

One template per spot (`scratch_b115/t_8a50*.c`), 41 versions in 3 runs:

| run | versions | result |
|-----|----------|--------|
| 1 | 12: nd as `d = d + 1` / `d++` copies, nd / ne order, `k = tail = head = 0` | no change (86.5%) |
| 2 | 17: d used for nd directly, 4 init chains, head / tail declaration order | `head = k = tail = 0;` 91.0% |
| 3 | 12: `TuBlk *cb = &blk[k][m]` named, D_0037C410 through `int *dt` | cb 91.4% |

- Spot 1 (the &q[head] IV start above the guard): `head = k = tail = 0;` (or `k = head = tail
  = 0;`) moves it below the guard, but then head is not known to be 0 there: the guard becomes
  `beq s2, s3` (orig `beqz s3`), the IV start `addu v0, s2, sp; addiu 0xF0`, and the nop after
  the fn call's `b` goes. Net +7 insns right.
- Spot 2 (nd / the D_0037C410 base / &blk[k][m] in the inner preheader): a named `TuBlk *cb`
  gives &blk[k][m] the original's t1; nd and the D_0037C150 row are then swapped (t0 / a3, orig
  a2 / t0). `d = d + 1` used for nd changes nothing; `d++` is worse (60%); a named `int *dt`
  for D_0037C410 is worse (50%).
- The parked file has the new best as `best` and batch 111's as `b111`, its header the details.

## Item 3: tu_00236970 0x237EE0 and 0x237A90 - both MATCH

| addr | size | runs | what made it match |
|------|------|------|--------------------|
| 0x237EE0 | 0x440 | 3 | the edge walk as `e = p->fC; if (e != NULL) { i = 0; do { .. } while (e != NULL); }` (a for / while puts `i = 0` into the guard's delay slot: 2 insns short, 98.2%); the bounds as `n > 4` / `i > 0x80` (`>= 5` / `>= 0x81` give `sltiu v0` instead of the original's `sltiu at`); the route's cell bytes through a new `u8 c[2]` member (`((u8 *)&r->cell)[1]` was hoisted into s7); the edge's two entries read into locals before the stores |
| 0x237A90 | 0x450 | 7 | `volatile int k[2]` (the original reloads k at each of its five uses; see below); `u16 start[2]`, `u16 c[2]`, `int k[2]` = the original's stack slots; `(e + (u8 *)cur)[0x18]` for `addu e, cur`; `q.a = start[0] = cur->cell;` (no reload of start); `int fa = r->fA;` read before that chain and stored to q.f0 after it (load order and v0 / v1 exact) |

Both are global (called only by the unit's func_00238E80 / func_002391A0; left global because
they match so, and the callers matched against a global declaration).

Unit changes (src/tu_00236970.c, all 30 C functions still MATCH): TuRoute's `f18` is a union
with a bit view `f18b.b0` (0x237EE0 stores bit 0 with the bit-field insert sequence), its
`cell` a union with `u8 c[2]`.

### Run log

0x237EE0: 1 first draft 81.2% (frame +0x10 from the hoisted `&r->cell + 1`, `sltiu v0`, the
while-walks with the test at the bottom); 2 `n > 4` / `i > 0x80` and `r->c[]` 98.2%; 3 the
if + do-while edge walk MATCH.

0x237A90: 1 draft 81.8% (frame 0xA0: scalar start / c / k); 2 arrays and a 24-order perm of
the head statements 90.9%; 3 `volatile int k[2]` 98.9%; 4 (diff only); 5 `(e + (u8 *)cur)[0x18]`
99.3%; 6 the start load split from its stores 97.8-98.2% (instruction order exact, v0 / v1
swapped); 7 `int fa = r->fA;` before the start chain MATCH.

## New idioms (also in guide §6)

- *A stack variable whose address a callee gets is reloaded at every use, even with no store or
  call in between* (`lw a2, 0xA0(sp)` twice in one block pair, where MWCC CSEs a plain `int k`):
  declare it `volatile` (`volatile int k[2]`, passed as `(int *)k`). 0x237A90 matched with it;
  the parked sibling 0x2374F0 has the same miss ("one k reload").
- *A walk `for (i = 0, e = head; e; ..)` whose `i = 0` sits after the guard, not in its delay
  slot*: `e = head; if (e != NULL) { i = 0; do { .. } while (e != NULL); }` (0x237EE0).
- *`addu idx, base` instead of `addu base, idx` for a byte array member*: `(e + (u8 *)cur)[0x18]`
  where `cur->f18[e]` / `e[cur->f18]` give `addu cur, e` (0x237A90).
- *Two loads whose v0 / v1 are swapped and whose store order is right*: read the value the
  original gives the higher register into a named `int` local first (`int fa = r->fA;`), then the
  chain the original keeps in v0, then store the named local (0x237A90; batch 96's numbering).
- *A byte store into a `u16` member hoisted as `&r->cell + 1` into an s-register*: give the
  struct a `u8 c[2]` view of the member (union) and store `r->c[1]` (0x237EE0).

## Item 3: ScenePreBattle 0x2D0970 (3 runs) - still parked, 89.1%

The residual (batch 101): the font pointer `&D_00361E70` and the `t->f460` compare value in
swapped a-registers (original font a1 / f460 a2, ours a2 / a1). 34 versions, none better:

| run | versions | result |
|-----|----------|--------|
| 1 | 18: the head as statements (struct copy / `f = &D_00361E70;` / `n = t->f460;`) in all 6 orders, with no n, a u8 n, an int n | 89.1% (all) |
| 2 | 7: the font pointer as a later web of f (first web `(PbFont *)D_0036D220` for the copy), in `p` (whose later webs are the sprites), from an inline `pb_font()` | 87.9-89.1% |
| 3 | 9: t->f460 read into x0 / x1 / xa / xb (reused later) or a first-declared `int n`, each with f declared last or assigned by a statement | 88.6-89.1% |

Reading of it: the original gives the font the LOWER register, so the font must be numbered
after the f460 value; a constant address assigned once is not a real web (guide: forward-
substituted, it ranks below the parameters), and a first web that is a constant address does
not split f either (run 2's fweb: f460 moves to a0, the font stays a2). Left as an idea in the
parked file: a font pointer that is a real web (a load, a call result, two unfolded definitions).

## Part 3: the new idioms on the unit's parked siblings

- **0x2374F0** (parked 91.6%, the "one k reload" sibling of 0x237A90): `volatile int k[2]` 96.1%
  (the k reload and the pad nop now right, 358 insns); `n > 0xFF` (`sltiu at`) 96.6%;
  `(e + (u8 *)cur)[0x18]` (`addu v1, a2, t8`) 96.9%, 12 bad. The head's statement order changes
  nothing. The 12 left: dir / goal / (goal & 0xFFFF) / &D_0037C410[dir] in s1 / s0 / s1 / s0,
  the original s0 / s1 / s0 / s1 - both interfering pairs (dir-goal, andi-table pointer) are the
  other way round; the parked file's header says so (version `best`, batch 103's as `b103`).
- **0x2391A0** (parked 97.1%, a v0 / v1 swap of four loads in its advance step): the old entry as
  a later web of a reused `e` (first web the `xy = e->pos` read) and its cell in cc / in the call
  result's variable c: no change (5 bad) - batch 96's numbering does not reach these short temps
  (as the guide's RelayCamera note says). Named locals for st.e / st.cell / the old cell in all
  orders: worse (16-20 bad).

## What remains

- tu_00236970 parked: 0x238A50 91.4%, 0x2374F0 96.9%, 0x2391A0 97.1%, 0x2384D0 97.1%,
  0x236970 96.9%, 0x236C40 92.3%, 0x238780 70.1%.
- tu_00300360 parked: 0x309C20 99.0%, 0x30A990 98.6%, 0x30AFA0 97.0%.
- ScenePreBattle 0x2D0970 89.1%.

## For the next review

- The `volatile` reload idiom fixed one sibling's miss at once (0x2374F0): worth a grep of other
  parked headers for "reload" / "reloads" misses where a stack variable's address is passed out.
- 0x2374F0 and 0x2D0970 now both end in "two pairs of values swapped where the numbering rule
  says the one to move is a parameter or a constant address" - a type / prototype question
  (e.g. 0x2374F0's `dir` parameter type, or whether 0x2D0970's font pointer came from a load in
  the original) more than a spelling one.
- 0x30AFA0: group A's one-`int n` form gives the right blocks with the s-registers rotated; a
  u8 n gives the right registers with an extra andi (notes above).
