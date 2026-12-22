# Batch 301 - one fresh function and parked ones with a model (real build)

## Part A

### Summary

func_00281FD0 (tu_0027C110, 0x1700, 1470 insns) **MATCH**, +1 function, 5888 bytes: the unit's last untried function. A
player stands on another player's square in the war version of func_00281420: he pays a third of its price (steps 1 to 7,
that function's), is asked if he fights for the square (8, 9: he pays its price), the strip of battles rolls (10 to 12), the
battle is set up (13 to 15), or he buys new icons for 500 each (20 to 22). It is static now: both callers
(func_00283810, func_00285EF0) are C functions of the unit. Its jump table at 0x38C340 comes from C; the
unit's range already covered it. Standing line 3: `staging/fixes/` and `staging/improved/` were empty at the start.

| step | score |
| --- | --- |
| first draft, func_00281420's steps with new ones from the asm, 108 versions | 82.2% |
| a third of the price, not half (0xAAAAAAAB); a pointer local for the money; `-price + money` | 91.5% |
| the money pointer defined after the pad value | 93.5% |
| the pad inlines with an int index (t27_trigi) | 93.7% |
| the stores of steps 5, 12, 13 and 22 in the right order, step 7's square in a local read through the enum index | 99.9% |
| that local an int, cast to u32 for t27_look; the flag byte's first store apart | MATCH |

Runs: 16 variants files, over the item's ten: eight are one-part sweeps started together in one call. 18 more, with
no new result, were lost to a mistake: the template was `T.c` and the output `t.c`, one file on Windows, so the first
sweep overwrote the template.

### New idioms (in the guide)

Three entries at the end of docs/guide/idioms.md, one index line each: a flag byte stored three times, a pointer local for a
member defined after the first values, one permutation sweep per switch arm.

### What changed outside the function

- `sugoroku.h`: func_0028A820, func_002892D0 (from their units), func_00337ED0 / func_00338910 / func_00339300 (from
  tu_00329680.c); `PartsSugo6.h`: func_00296290, func_002962C0.
- T27_MODE and t27_b0 moved up in the unit, unchanged.
- `tools/mwcc_try.py --data`: the unit 92 / 92; `tools/harness_all.py`: 238 units, 0 bad; `tools/check_parked.sh`: 200 parked
  files, 0 broken, the unit's five keep their scores.

### What remains in the unit

Parked: func_00280520, func_00280960 (Part C), func_00284FB0, func_00285670 (Part D), func_00288190.

### For the next review

- The first b4 store of step 8 (`((SgBits *)((u8 *)&D_005C1310 + 0x505))->b4`) is a form that gives the original's code, not
  a likely source: it works because the offset lies past the declared struct. The source may have been written otherwise.
- `tools/gen_variants.py` could refuse an `-o` that is its own template (compared as real paths). Not done here.

