# Batch 295 (real build): fresh functions, one a part

## Part A

### Summary

func_0026F750 (tu_002691D0, 0xCD0, 818 insns; a player's KO counter on the two-player screen,
each frame) written from the asm: **MATCH** in 6 compile runs. Global (tu_001FEBA0's
func_00204790 calls it). tu_002691D0: 16 of 25 functions C now. Functions tried 1, matched 1.
The macro `T26A_TO` (a texture coordinate) and the prototype of func_001A7980 are in the unit now.
The files waiting in `staging/fixes/` were left alone (Part D).

| run | what | score |
| --- | --- | --- |
| 1 | draft in the form of the parked sibling's file (func_0026EBA0), 16 versions | 40.3% |
| 2 | the offsets `(int)(12.0f * f * f)` ... written out instead of int locals | 79.8% |
| 3 | the head's order (r, b, off) and the declarations j, a, c | 85.7% |
| 4 | last block: u, f, w first, the strip pointer last (24 orders) | 98.3% |
| 5 | the digit block's order d, u, w, x, e (24 orders) | 99.9% |
| 6 | the UV word of v[1] in the first arm, high half first | MATCH |

### What was wrong in the item

The named twin func_001AEAF0 (0.28) has nothing in common with it. The real model is the parked
one-player sibling func_0026EBA0 in the same unit: same branches, other constants, no y offset.

### Leads

- **func_0026EBA0 (parked, 46.4%)**: not touched (parked, and not in the item). Its parked file has
  the int locals `y`, `g`, `col` and the statement orders that held this function at 40%. Write it as
  a copy of func_0026F750 with its own constants (x = 432 - j * 27, y fixed at 0x174 / 320, width
  0x24, height 0x31, 24.0f / 16.0f / 4.0f, func_0026B840). Likely a cheap match.
- func_00276CA0 / func_00277330 / func_00277A00 (87.1% / 85.0% / 48.8%, unchanged): look for int
  locals that hold a float conversion there too; not checked.
- `tools/static_scan.py` lists func_0026A520 as a static candidate (only func_0026B060 calls it);
  not tried, no part of the item.

### New idioms (in the guide)

Four: float -> int offsets written out in each coordinate; two `blez` guards before one loop; the
record pointer as the last statement before its stores; one UV word with its halves swapped.

### For the next review

- func_0026EBA0 is worth a part of its own now that its sibling matches.
- `tools/card.py` lists only matched functions as twins; a parked sibling with the same branches
  (here the model) does not show up. A line "nearest parked in the unit" would have named it.

## Part B

### Summary

func_001D37B0 (tu_001D34B0, 0x1850, 1556 insns; the damage of a hit) written from the asm:
**not matched, best 96.6%** (57 bad), all 1556 instructions right and in order, one register cycle left.
Functions tried 1, matched 0. The attempt with its leads is `nonmatching/tu_001D34B0/func_001D37B0.c`;
nothing in the build changed (the unit's view types got the fields it needs: T1D3Mot f28, T1D3E f08 / f0C /
f68 / fB1). Part B stays open: CONTINUE, see "Next step".

| step | what | score |
| --- | --- | --- |
| 1 | first draft; the life code (three copies in the asm) as one inline taking the damage by pointer | 74.9% |
| 2 | `opt_rebuildconditionals off`; int side passed as (u8)side; declarations kill, dmg, out, e, t | 89.7% |
| 3 | the index's flags read through the Obj4F5940 view (a reload), the record as an array element | 91.8% |
| 4 | `v -= *dmg`, `*dmg -= 1`; u8 n; the kind compare through a u8 local | 95.8% |
| 5 | the unused result as a value (`(void)`), kill = 0 first, the product in an inline | 96.6% |

More compile runs than the part's ten: the later ones were sweeps of the one residue.

### What was wrong in the item

The named twin func_002561A0 (0.28) was no model; its im_set82 (the clamp) was of use. The closest models were
func_0029D860 (tu_0029D080.c, the MIN(f0 / 4, 50) chain with a stored compare) and func_00188340 (sc_ctrl.c, the
capped counter).

### Next step

Only the second expansion of the inline t1d3_hit (on e->f0C, result unused) differs: the original numbers kill as
a late temp (v0), ours merges it into the 0 / 1 index temp (a1) and *dmg / flags / entry move along. The parked
file's header lists what was tried (about 100 forms in 15 groups and the full pragma sweep). Do it in a miniature:
the inline cut to the kill / index part, called three times, compared at stages 1 and 2 of
`tools/regwhatif.py --keep`; the question is what keeps `dmove k, kill` through the backend's copy propagation
when the result is dead.

### New idioms (in the guide)

Five: `v -= *dmg` through an s16 pointer; u8 for a `sw` spill; a reload through another view; `(void)` for the
unfilled slot after an unused inline; a product's operand order through an inline.

### For the next review

- The callers' prototypes return void (tu_00151020.c) / int (tu_00167600.c); the function returns an s16
  (`daddu v0, s1`, no extension). When it matches, its prototype needs one form.
- func_001D34B0 (parked, 95.1%) has the same clamp; its residue may fall to `v -=` forms - not tried.
