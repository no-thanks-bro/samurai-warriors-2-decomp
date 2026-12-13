# Batch 209 (real build): parked functions one step away, two cheap checks, large functions

## Summary

- **tu_00260250**: func_00261DB0 **MATCH** (0x390, VU0 FPU; parked 97.8% since batch 206), now
  static C. func_00267350 retried with it: parked 80.2% -> **87.6%** (still parked).

## Step 1: tu_00260250

| function | size | runs | result / what made it match |
| --- | --- | --- | --- |
| func_00261DB0 | 0x390 | 1 | MATCH: a 480-version sweep (`scratch_b209/t1db0.c`: the declarations as a `//%%perm` part x four spellings of the column) - every version **without the local m** matched: `v.x = 8.0f + ((f32)x + 14.0f * (f32)(r->f19 - 1));` as in the matched sibling func_00262240. The local `m = r->f19 - 1` swapped the FPRs of 14.0f and (f32)m in the madd.s and dropped a nop; the declaration order changed nothing. Made static (its callers func_00264A70 / func_00267350 are in the unit). |
| func_00267350 | 0xCE0 FPU | 6 | PARKED 87.6% (was 80.2%; 82.2% at once with func_00261DB0 static). See below. |

func_00267350, four template runs (`scratch_b209/t7350*.c`, 216 + 48 + 96 + 8 versions):

- seg computed **after** w80 / w84 / w82 (before the mmax part): the FPU block exact, 84.7%.
  The 250.0f constant and (f32)l->max had their FPRs swapped while seg (the first use of
  250.0f) came first in the source - the same class as func_00261DB0's 14.0f / (f32)m.
- `if (n <= m)` for the m loop's clear arm: the original's `slt at` and its padding nop
  (`m >= n` gives a GPR compare).
- `if ((u8)(e->fC != NULL))` gives the original's `sltu v0, zero, v1; beqz v0` (`!=`, `== 1`,
  `(u32)e->fC > 0` and a pointer `> 0` all give a plain `beqz v1`): 85.4%.
- the icon loop's x as its own local (not the x of the bar ends), i declared last: 87.6%.
- No effect: the declaration order of pl / dy / l (all six), l assigned at the top or twice,
  the life-colour tests as `>` or `!(>=)`, the order of `a = 0; b = 0;`.
- Left (in the parked header): pl / l in s1 / s0 (original s0 / s1), the life-colour
  compares in at (original a GPR), the icon x in s2 (original s3), and scheduling in two
  store blocks.

## Step 2: the two cheap checks of batch 203 - yield 0

(a) **Sized externs** - done for every parked file at once instead of ten picked by hand
(the headers' "load order" / "late" / "reload" texts named almost no unsized table read after
stores): new tool `tools/sized_check.py` (usage in its docstring) re-runs each parked
`--variants` file with **one** unsized extern (`extern T X[];`) of its unit file / include/ /
its own head sized at a time (N from the link map's gap to the next symbol), objects over 8
bytes only (a first version that also sized the scalar-like `X[]` of 1-8 bytes and all of a
file's tables together made 30 files worse: a small sized object becomes gp small data).
Result: **80 (file, table) pairs over 62 tables, no score changed** (two compile errors:
D_00581E90 for func_001E9A80, D_00379F10 for func_002C69E0 - their element types are not a
basic type, the over-sized redeclaration clashes). The mechanism itself checked on
func_0031A050: a copy of tu_00313FD0.c with `D_0036DFE0[]` gives batch 202's 69.9%, the unit's
`[16]` MATCH. So the sized-table class has no other member among today's 195 parked files.

(b) `tools/check_parked.sh` over all 195 parked files (covers the units merged / promoted in
batches 203 / 205: tu_00313FD0, tu_001FEBA0, tu_00260250): **no parked function rose**; every
score equals its header except `nonmatching/tu_00327170/func_003283A0.c`, which **fell**
94.4% -> 93.3% (not touched here; probably batch 207's T327Sb change in the same unit - see
"For the next review"). The two Stage `MATCH` files are the known ones (they need a static C
callee, their headers say so).

**Yield of both checks: 0.** A study of (a) is not worth queueing.

## Step 3: large functions as templates

| function | size | runs | result / what made it match |
| --- | --- | --- | --- |
| func_001BA1F0 (tu_001B5390) | 0x9E0 FPU | 3 | MATCH. The font callback of slot 2's pop-up (twin search: the glyph part is the parked func_001B70C0's, the box maths func_001BAF20 / func_001BB4A0's). 92.9% at the first compile; then u / v as **u32** declared u first (the UV words zero-extend: `dsrl32`); `else { return; }` after the `if (st == 2) / 7 / 4` chain with **one** func_00105A20 call after it (the original's two `b` to a shared `jal`; a call per arm 93.6%); alpha in a local `a` assigned **after h** (inside the RGBAQ macro the colour bytes and the float constants swap registers; before w: 90.6%). The original's y offset subtracts `c->w`, not `c->h` (kept). |
| func_001B97C0 (tu_001B5390) | 0xA30 FPU | 3 | MATCH. The window font callback of slots 0 / 1 (a 4-vertex strip: func_00105C70 / func_00105D10). func_001BA1F0's form gave 92.0% at the first compile; then case 2 `r = time / 10` before the loads, y before x; case 4 x before y; case 7 the clamp `t = t < -c->w ? -c->w : t` (an `if`: 98.0%) and `h = c->h` in a local read before c->y (the original loads h first) - one 24-version run. |

The font types of the parked func_001B70C0 (T1B5FRec, T1B5Rgba, T1B5FCtx, T1B5FSt), its inline
t1b5_gtex and the macro T1B5_GLYPH_UV moved into `src/tu_001B5390.c` (types section / above
func_001B70C0); `T1B5_SY` moved up there from above func_001BB4A0 (one definition). The parked
file's head lost those copies (still 94.1%). func_001BA1F0's u32 u / v carried to
func_001B70C0 (one run, both orders): worse (91.3% / 92.8%) - its int u / v stay; its residual
(the fs register rotation) is untouched by the two new siblings.

## New idioms

- **A constant and a converted int in swapped FPRs** (func_00261DB0, func_00267350): the
  original gives the constant the lower FPR when the converted value appears first in the
  source. A local for the int (`m = r->f19 - 1; ... 14.0f * (f32)m`) or an earlier statement
  that uses the constant first turns it round - write the conversion inline and move the
  constant's first use after the conversion's.
- **`(u8)(x != NULL)` as an if condition** keeps the original's materialised
  `sltu v0, zero, v1; beqz v0` (func_00267350).
