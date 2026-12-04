# Batch 89: promote StgAmbient, two tool fixes, StatePreBattle 0x22FB10, MiniMap 0x219F60

**Summary.** Real build, sha1 OK throughout. **+20 functions, +0x2DD0 = 11,728 bytes in C**:
- StgAmbient promoted from `staging/StgAmbient.c` (batch 88) to `src/StgAmbient.c`: 18 of 23
  functions, 0x1BE0 bytes; units.csv row `StgAmbient,c,0x21E350-0x221AA0,0x37BD90-0x37BE18`; the
  three parked files moved to `nonmatching/StgAmbient/` (not retried; check_parked 99.6 / 97.9 /
  96.2 as their headers say). New header `include/StgAmbient.h` with what four other units used of
  the unit (their local copies replaced). 66 C units.
- StatePreBattle func_0022FB10 (0xCF0, VU0, the camera of each pre-battle step, 13-case switch):
  MATCH in 10 runs. The unit's rodata row grows to 0x37C060-0x37C150 (its jump table
  jtbl_0037C060, 13 entries, used by no other function).
- MiniMap func_00219F60 (0x500, the zoomed map view): MATCH in 7 runs, after func_00218C10 /
  func_00218F10 were made `static`.
- MiniMap func_002191D0 (0x8D0): parked at 93.6% after 6 runs (one scissor word).
- Tools: `tools/rodata_range.py` ends a unit's range at the first item another unit uses;
  `tools/case_stores.py` follows a `--reg` base per block.
- Not attempted (budget): SceneCharaSel 0x2AC6E0 (0xE40, VU0).

## Per-function table

| function | size | runs | result |
|---|---|---|---|
| StgAmbient (18 functions of batch 88) | 0x1BE0 | promotion | 18/18 MATCH, data OK (0x37BD90, 0x37BE08) |
| StatePreBattle func_0022FB10 | 0xCF0 | 10 | MATCH (98.2% after 7, 99.9% after 9) |
| MiniMap func_00219F60 | 0x500 | 7 | MATCH (20% at run 1, 79% with static callees, 98.1% at run 6) |
| MiniMap func_002191D0 | 0x8D0 | 6 | parked 93.6% (`nonmatching/MiniMap/func_002191D0.c`) |

## Parked

- **MiniMap func_002191D0** (93.6%, 46 bad, 561 = 561 insns). Everything matches but the fl.b3
  arm's first scissor word: the original computes the y1 term (0.5 * (y + 120 * f240) - 1)
  first, then x0 (496 - w), then the y0 term (0.5 * y, which it keeps for the second word); ours
  computes y0 first and y1 last. Tried: y / w locals in both orders, no locals, x0 / y1 locals,
  the word written by hand in two orders, a float-argument inline, volatile reads of f240 in
  each term, `dy` as `?:`. The on-arm scissor had the same kind of miss and matched with a
  volatile read of v.z in its y0 term. Header comment in the file has the details.

## New idioms (also in guide §6, "StatePreBattle 0x22FB10 and MiniMap 0x219F60 (batch 89)")

- Region-wise templates: several small selections (one part varied, the rest at the best key)
  joined into one `--variants` file, then one combining run. 0x22FB10: 92.9% -> 98.2% -> MATCH.
- `MATCH*` naming two neighbouring globals = two swapped stores (here two byte stores with one
  `%hi`); only the sha1 check saw it. Swapping the statements gave MATCH.
- A per-byte loop on the struct pointer itself: `u8 *ch = ...; i = 0; while (i < 0x28) { ...;
  i++; ch++; }`.
- A list count through a cast view (`SpbList *l = (SpbList *)D_00598C50; l->n`) keeps the
  offset in the displacement; a block local `int c = l->id[i]; if (c == it)` gave the original
  `bne` operand order.
- A function with no `$v0` in its asm: make its same-unit callees `static` (254 -> 53 bad at once).
- Two float chains: volatile reads of the first `s` bits and of the first m->f264 pinned the
  original's order; a local defined twice (`x = a - b; x = x / c;`) gave its colouring.

## Tool changes

- `tools/rodata_range.py`: the range ends at the first item after its start that another unit
  uses (folded labels inside a shared table no longer widen it: StatePreBattle 0x37C0A0-0x37C150,
  was 0x37C0A0-0x389358). A `static` C function has no symbol in the build map; its address is
  now taken from its name (without that, StateShop's static func_002DE5C0 made its own jump table
  look shared and cut StateShop's range at 0x38ED40). Checked on StgAmbient, StateShop,
  StatePreBattle (= units.csv); SceneTitle, ObjAction, ModelSugo6, tu_001F6F20 give the same
  output as the old tool (their differences from units.csv are older).
- `tools/case_stores.py`: a `--reg` base register is followed per block until it is redefined
  in that block (a per-block set of killed registers; values carried across a label stay);
  `addiu r, x, %lo(SYM)` with SYM at a base address makes r that base; `jalr` counts as a call.
  SceneCharaSel 0x2ADEE0 now shows both `cs_to(&o->lerp, ...)` lines; 0x2B5D10 unchanged.

## Other changes

- `include/Stage.h`: `u8 *func_00194670(void);` (StatePreBattle.c uses it).
- `src/StatePreBattle.c`: SpbChara / SpbCam / SpbObj / SpbF12 views widened for func_0022FB10,
  the SPB_CNT / spb_on block moved up, `mode_step()` copied from StatePostBattle.c, a local
  `extern int D_005C5418[]` (StatePostBattle.c has the same one).
- `src/MiniMap.c`: `MN_ST` moved up to the helpers; func_00218C10 / func_00218F10 `static`;
  prototypes of func_00100F80 / func_00100F90 (used by the parked func_002191D0).

## What remains

- MiniMap (6 functions, 0x3040 bytes): func_002191D0 (parked 93.6%), func_0021A820 (parked
  97.5%) and func_0021ABF0 (0x410, the same distance block), func_0021B470 (0xAF0),
  func_00218550 (0x6C0, VU0), func_0021CC70 (0xDE0).
- StatePreBattle: see docs/notes/batch87.md for the rest of the unit.
- SceneCharaSel 0x2AC6E0 (0xE40, VU0) was not started.

## For the next review

- `MATCH*` was a real miss here (two swapped byte stores); the guide already says so for store
  blasts, now also for two plain statements.
- `D_005C5418` is declared locally in both StatePreBattle.c and StatePostBattle.c: a candidate for
  ScenePreBattle.h.
- rodata_range.py's static-function fallback: any unit with `static` C functions was affected
  before (StateShop, SceneTitle, StgAmbient were). The SceneTitle range still differs from
  units.csv as before batch 89.
- The volatile pins in MiniMap 0x219F60 / 0x2191D0 work but may stand for a spelling not yet
  found; 0x2191D0's remaining word is the same kind of miss.
