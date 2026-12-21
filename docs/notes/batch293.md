# Batch 293 (real build): the card names a function's models, then fresh functions of tu_00151020

## Part A

### Summary

Tools only, no function added, no C changed. `tools/card.py` has a new part `models` (steps 1
and 2) and `tools/case_stores.py` a new option `--base NAME:ADDR` (step 3). Standing line 3:
`staging/fixes/` and `staging/improved/` were empty at the start, nothing to apply.

| step | what | test |
| --- | --- | --- |
| 1 | `card.py`, `models` part, "same unit": matched functions of the own unit that share a caller or three or more callees | func_001B8CB0: func_001BABD0 (its real model, batch 300 Part B) is second of 4, tied on score with func_001BE520, which is nearer in size |
| 2 | `card.py`, `models` part, "same callees": C functions of other units that call its callees with at most 40 callers, best five | func_002BC070 (batch 287 Part B): ScenePreBattle.c func_002CDBF0 is fourth of 10, by func_0030C190 (6 callers); the first three (func_0034D1E0, func_002F9D10, func_002ED2E0) are the same family |
| 3 | `case_stores.py --base W:0x5D2E10` | func_002ED2E0: with `--rec` and `--draft` the 649 lines of output are byte-identical to the `--reg k0=W:0x5D2E10` run; `--base W` without an address stops with a message |

Order in both lists: the sum of log(all functions / callers) over the shared callees, so a rare
callee counts more; at equal scores the function nearest in size first. A shared caller adds
nothing to the score, it only lets the function into the "same unit" list. The number behind a
callee is how many functions call it. `--only models` / `--skip models` work as for the other
parts. No unit was rebuilt by hand: the tools are not part of the build, the commit script's
full check is the unit check.

Guide: `docs/decomp_guide.md` (tool list), `docs/guide/procedure.md`, and the store-blast idiom in
`docs/guide/idioms.md` (now `--base`).

### What the new part says for the waiting functions

| function | same unit | same callees |
| --- | --- | --- |
| func_0015EE50 (Part B) | none (it shares no caller and fewer than three callees; its models are the callees the item names) | 20; first: func_0024E5C0, func_00163940, func_0024E240 |
| func_00159A80 (Part C) | 8, all through the caller func_0015EE50; func_0015AEF0 first | 25, only through func_001B4A30: weak |
| func_0015C640 (Part D) | the same 8, func_0015AEF0 first | none |
| func_0026F750 (295 A) | none | 4 small ones through func_001A7980 |
| func_001D37B0 (295 B) | none | 105; first five include its twin func_002561A0 and func_00154380, func_00153770 |
| func_0019F230 (295 C) | func_0019E2E0, same caller | func_001851C0 (sc_ctrl.c), through func_001829C0 (2 callers) |

### Limits

- Calls through a function pointer (`jalr`) are not seen.
- A "same caller" hit alone is weak evidence: with a caller that calls most of the unit
  (func_0015EE50) the list is the unit's work functions, sorted by size only.
- All twins of the six functions above are below 0.30 in `card.py`, so the twins the queue
  names for them are weak too.

### For the next review

- Nothing blocked. When an item is written, `card.py ADDR --only twins,models` (nine functions
  took 7 s) gives the candidates to name.
