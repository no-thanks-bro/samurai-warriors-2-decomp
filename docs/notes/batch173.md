# Batch 173 (real build): tu_00343F40 and tu_00342260 promoted

## Summary

Step 1 done: both staging units of batch 174 promoted as C units, sha1 OK at the first build
each. tu_00343F40: 23 of 24 C, its whole `.data` row (24 initialised-local templates) and its
three jump tables from the C object. tu_00342260: 11 of 15 C, its two `.sdata` words from C.
Progress 45.656% (3053) -> 46.170% (3087 functions), 96 C units. Two new headers.
`tools/rodata_range.py` now stops when `asm/` lacks a tagged function (the cause of batch
174's "no .rodata").

Step 2: four more functions match - func_00342260 (was parked at 91.2%), func_00342A90
(0x510, first compile), func_003423D0 (0x6A0 VU0, 3 runs) and func_00344C00 (0x550, was
parked at 85.0%, 4 runs): tu_00343F40 is complete (24 of 24), tu_00342260 has 14 of 15 (only
the parked func_00343290 is asm). Progress 46.383% (3091 functions).

Step 3 (item 171's leftovers in tu_002ED2E0): func_002F2AC0 (0x520) and func_002EF6A0 (0x670)
match at the first run; func_002EE2A0 (0x790) parked at 91.7%. tu_002ED2E0 has 28 of 30 C.
Progress 46.517% (3093 functions).

## Step 1: the promotions

- `config/units.csv` (the main session's decision, the file map's rows unchanged):
  `tu_00342260,c,0x342260-0x343710,,,0x39C2F0-0x39C2F8` before RelayCamera and
  `tu_00343F40,c,0x343F40-0x346AD0,0x399650-0x3996B0,0x36F610-0x36FA90,` after it.
- One unit at a time: configure, `tools/promote.py <Unit>`, the parked files moved
  (`git mv`) from `staging/nonmatching/<Unit>/` to `nonmatching/<Unit>/` with their check line
  pointing at `src/`, `--data` clean (23/23 and 11/11, every data item `data OK`), `ninja`
  sha1 OK at the first build for both. tu_00343F40 is the first unit whose `.data` row comes
  from function-local initialised arrays (batch 174's idiom 1): the 24 templates (0x24 bytes,
  0x30 apart) and the jump tables @976 / @975 (emitted in that order, at 0x399670 / 0x399690)
  all land where the original has them - no spacing problem.
- Progress: 45.656% (3053) -> 46.098% (3076, tu_00343F40) -> 46.170% (3087, tu_00342260).
- `staging/tu_00343F40.c` and `staging/tu_00342260.c` deleted (the units are verified in the
  build; no other agent was running).
- RelayCamera's parked 0x343710 (96.6%) / 0x343800 (92.1%): unchanged after both promotions
  (`tools/check_parked.sh`); the three moved parked files keep their scores (91.2%, 65.1%,
  85.0%).

### Shared declarations

- `include/tu_00342260.h` (new; tu_00342260.c, StateBattle.c, StgAmbient.c, tu_001DDC50.c,
  tu_001DEA00.c include it): `func_00343410(int)`, `func_003434B0(void)`,
  `func_00343530(f32)`, `func_003435A0(int, int)`, `func_00343660(void)`. The last two moved
  from types.h (batch 123); StateBattle.c dropped three local copies, tu_001DEA00.c one.
- `include/tu_00343F40.h` (new; tu_00343F40.c, ItemModel.c, sc_ctrl.c include it):
  `func_00346390(int i, int n)`, `func_00346750(int first)`; ItemModel.c and sc_ctrl.c dropped
  their copies (same types, other parameter names).
- `tools/harness_all.py`: 96 units, 0 bad; `tools/check_parked.sh`: 157 OK, none moved;
  ninja sha1 OK.

### `tools/rodata_range.py` and batch 174's "no .rodata"

On the same staging file (unchanged since batch 174) the tool now gives the right answer
(`rodata 0x399650-0x3996B0`, three jump tables `ok`). The tool had not changed since batch 89,
and nothing it reads besides `asm/` can hide the jump tables (symbol and function addresses
fall back to their names when the build map lacks them). So batch 174 ran it while a
real-build agent's configure.py was rewriting `asm/` (batches 169 / 171 ran at the same time):
the unit's functions had no asm, so no C function used anything. The fix: the tool now checks
that every `//@`-tagged function of the file has its code in `asm/` (C functions are under
`asm/matchings/`) and stops with "configure.py is probably rewriting asm/ ... run this again in
a minute" otherwise (tested with a fake tag). The brief's batch-92 rule (re-run an odd answer)
is now enforced for this tool.

## Step 2: what batch 174 left of the two units

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_00342260 | 0x170 | MATCH (was 91.2%) | 1 | the source address in two steps, `u8 *p; p = (u8 *)&D_004C4130[side]; p += 0x1C0; vu0CopyVector(&e, p);` (a two-definition local): &e is then formed after `side` is used and gets $a0 for both the copy and the call. A `vu0CopyVector` copy with its operands listed source first (`"r"(s), "r"(d)`) and `void *src = ...; QVec *ep = &e;` locals matched too; one-step `p = (u8 *)&D_004C4130[0] + side * 0x240 + 0x1C0` did not (93.4%). The parked file is deleted |
| func_00343290 | 0x160 | PARKED 65.1% (unchanged) | 1 | 15 forms of the set-up (x before u, both orders of the a / b values, the step shifts first or last, the y / v shifts as locals, the packet pointer loaded late): 47.7-57.0%, all worse than the parked form. The original's set-up order (x1 - x0, v0 << 4, dx, y0 << 4, y1 << 4, ...) does not follow any statement order tried; left as it was |
| func_00342A90 | 0x510 | MATCH | 1 | no VU0 at all: seven GS packet blocks around three func_00343290 calls, written with func_00342FA0's PKTDMA / PKT32 / `q[]` forms and tu_00234E40.c's TEX0 expression `(u64)func_00106D10(0x200) << 26 \| 0x20800 \| (u64)func_00106D10(0xE0) << 30 \| 0x400000000`; first compile MATCH. `func_00106D10` (tu_00106C10_gs, asm) moved to types.h (tu_00234E40.c dropped its copy) |
| func_003423D0 | 0x6A0 | MATCH | 3 | two camera-facing quads (sizes / colours from `D_0036E800[D_0039C2F0]`, ST words from `D_0036F330`) at func_00342260's point for the current camera `D_0039C4C0`, through two vu0MulMatrix'd camera matrices; a strip with an ADC bit from the clip history. Run 1 72.9% (frame order, compares, no IV), run 2 88.9%, run 3 MATCH. What it took: the locals declared from the highest frame slot down (MWCC gives the first declared local the highest address); the clip test `if (v->x < -w \|\| !(v->x <= w)) return 1;` per axis in an inline (`w < v->x` gives `c.lt.s; bc1f`, the original has `c.le.s; bc1t`); explicit pointer locals `vq = quad[j]; tp = D_0036F330[0];` stepped at the end of the inner loop (indexes `&quad[j][k]` were not strength-reduced); `p += 12` in both branches of the ADC store (after the if/else MWCC does not copy it); the declarations `j, vq, tp, p, k` after the others give their registers (t7 / t6 / t5 / t4 / t3) |
| func_00344C00 | 0x550 | MATCH (was 85.0%) | 4 | the marker inline gets a third parameter `on`, tested after its initialised locals (`b`, `r`, `best = NULL`, `min = 0xF0`): the original sets them up for the second map before the `D_004E2F70 & 2` test (`t343_mark(1, x, D_004E2F70[0] & 2)`; 85 -> 90.2%); `D_004DEAB0.pl[(int)i]` - the cast stops strength reduction there, so i * 0x48 is recomputed each pass while `D_004E5BE0.e[i]` stays an IV (92.3%; the cast view gave the same); `u32 i` declared before `u32 k` (i shares the register of t, k the lower one) and the player word `v` read before the height `y` (97.0 -> MATCH). The parked file is deleted |

tu_00343F40 is now complete (24 of 24 C). tu_00342260: 14 of 15 (func_00343290 parked).

## Step 3: what item 171 did not reach (tu_002ED2E0)

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_002F2AC0 | 0x520 | MATCH | 1 | the sale list, written as func_002F2240 with an 11-word message table `T2EDI11 t = *(T2EDI11 *)D_0036D920;`, the row limit `m = n > 8 ? 8 : n` (`n < 9 ? n : 8` 99.4%: the arms swap), the scroll bar `func_001A8860(0x106, 0x7E, 0, 0x10, 0xBE, 0x80, n, 8, cur - s, 0)` for more than 8 entries and the rows `e[cur - s + i]`. func_001A8860 (tu_001A7EA0, asm) moved to types.h (ScenePreBattle.c dropped its copy) |
| func_002EF6A0 | 0x670 | MATCH | 1 | the 3-part gradient bar of func_002EFD10 (alpha a at the top, c at the bottom, colour col): func_002EF1D0's form with the ends 0x10 wide, `cw = w - 0x20`, `x2 = x + 0x10 + cw; x3 = x + 0x20 + cw;`, no clamps; the packet words in groups per part (four RGBAQ, four UV, four XYZ; per vertex 20%) and the bottom `sy + h` (`h + sy` 99.8%) |
| func_002EE2A0 | 0x790 | PARKED 91.7% | 5 | the 9-part frame of func_002EEA30 (nine 10-word sprite packets; rows y / y + 8, y - 4 + h / y + 8 + h / y + 0x10 + h - the middle h - 12 is func_002EEA30's own call). The first row is exact; from the second row on the temporaries differ (register allocation only, same instruction count). Tried: five store orders per row, x / y locals in two declaration orders, `h - 12` as a local, other operand orders; all 43.6-91.7%. Parked in nonmatching/tu_002ED2E0/func_002EE2A0.c |

Not reached: tu_002ED2E0's func_002ED2E0 (0xF70, FPU, 8 calls); tu_002F9D10's 0x2F9D10 (needs
the rodata range of jtbl_0038F960) and 0x2FF940 (83.1%); tu_00250FD0's parked 0x252270 /
0x254090 / 0x254440 / 0x254940 / 0x254AB0; tu_00204B00's 0x204C50 (98.0%) / 0x205150
(96.2%); tu_00342260's func_00343290 (65.1%, a set-up order question).

## For the next review

- The two units of item 173 are done: tu_00343F40 24 of 24, tu_00342260 14 of 15
  (func_00343290 parked at 65.1%). The queue item was ticked at the step-1 commit c573935;
  steps 2 and 3 came in f19ab91 and this commit.
- tu_002ED2E0 is at 28 of 30 (func_002ED2E0 0xF70 asm, func_002EE2A0 parked at 91.7% - a
  pragma sweep or a fresh look at its temporaries is the next try).
- New shared prototypes in types.h: func_00106D10 (log2 rounded up) and func_001A8860 (the
  scroll bar).
- Lessons for the brief: the first compile of a GS packet function written in a matched
  sibling's form matched three times this batch (0x342A90, 0x2EF6A0, 0x2F2AC0) - for packet
  functions, start from the nearest matched sibling and vary only the store grouping.
