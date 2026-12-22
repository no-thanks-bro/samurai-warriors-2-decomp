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
