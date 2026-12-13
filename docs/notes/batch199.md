# Batch 199 — real build: study 200's fix files, then the large functions items 193 / 195 / 197 left

Queue item 199. Scratch: `scratch_b199/` (git-ignored).

## Summary

- **Step 1 — study 200's six fix files applied to `src/tu_00329680.c`**: func_0032B210,
  func_0032ED80, func_0032FC60, func_0032FFA0, func_003302E0, func_00330620 all MATCH in the
  harness (`--data`: 23/23, both data rows OK) and in the build. The shared helpers of the fix
  files (T329GameX / T329_GX, t329_homeu, the enum T329E, t329_homes / t329_homese,
  t329_cells / t329_cellsu) went once into the unit's helper list (above `/* ---- code ---- */`,
  i.e. above func_0032B210, the first user); each function then with
  `tools/apply_variant.py … fix --func-only`. The six parked files of
  `nonmatching/tu_00329680/` and the six fix files of `staging/fixes/` are deleted; the
  unit's comments that pointed to them are updated. tu_00329680: 23 of 33 C.
- The study's two rules are in guide §6 ("Two loads that feed one inline; a load kept below a
  store", after "Which locals keep declaration order").
- The study's scan list (func_00199120, func_001BF3A0, func_002391A0): the study itself already
  tried each with the rules' forms (no change; other diff classes) — not repeated here.
- **Step 2 — large functions**: 8 of the list's 9 matched (func_001A9210, 0x1A9DE0; func_0032A530,
  0x32AD30, 0x32E8C0, 0x32F1C0; func_00315AF0, 0x317500), one parked (func_00315430, 80.9%).
  tu_001A9210 complete (6/6); tu_00329680 27/33; tu_00315390 28/33. func_00167AD0
  (tu_00167600, 0x1000, "only if all done") not started: the session's large-function budget
  was used up.
- **Step 3 — chore**: the two empty untracked directories `staging/nonmatching/tu_001B5390` and
  `staging/nonmatching/tu_00329680` removed (`staging/nonmatching/` itself kept, empty).
- Eleven callees made static (tu_00329680: nine + func_0032A530; tu_00315390: func_00317500),
  each unit checked with `--data` and its parked files after the change (scores unchanged).

## Per function

| function | unit | size | runs | what made it match |
|---|---|---|---|---|
| func_0032B210 | tu_00329680 | 0x440 | 1 (check) | study 200 fix (Rule 1) |
| func_0032ED80 | tu_00329680 | 0x440 | 1 (check) | study 200 fix (Rule 1) |
| func_0032FC60 | tu_00329680 | 0x340 | 1 (check) | study 200 fix (Rule 1) |
| func_0032FFA0 | tu_00329680 | 0x340 | 1 (check) | study 200 fix (Rule 1) |
| func_003302E0 | tu_00329680 | 0x340 | 1 (check) | study 200 fix (Rule 1) |
| func_00330620 | tu_00329680 | 0x4B0 | 1 (check) | study 200 fix (Rule 2) |
| func_001A9210 | tu_001A9210 | 0x710 | 1 | at the first compile: PartsSugo6.c's PS_FRAME layout as a sprite macro `T1A9_SPR` (texture, colour, UVs, two corners); `h = T1A9_Y(h)` + the two clamps, `x2 = m + (x + 0x10)`, `x3 = x + 0x20 + m`, middle row `h - 0x10 + (y0 + 8)`, bottom row `y0 + h - 8` / `y0 + h` |
| func_001A9DE0 | tu_001A9210 | 0x560 | 15 | func_001AA340's form; the converted y had to stay in y's s-register s3: `y = v >> 9; if (v < 0) y = (v + 0x1FF) >> 9;` (v = y * 640 / 480 * 448) - see "A reassigned parameter keeps its s-register" below |
| func_0032E8C0 | tu_00329680 | 0x4C0 | 1 | at the first compile: func_0032ED80's form (Rule 1's cell block, the 0.8 price line), `n = func_00289AF0(j, list, 1)` and `list[n != 0 ? t329_rand() % n : 0]` (an if / else spelling matched too) |
| func_0032AD30 | tu_00329680 | 0x4E0 | 3 | func_0032E8C0's twin; the empty `bne size, 1, next` at the entry = `c = t329_cell(j);` into a dead local (guide §6 "An empty `bne x, 1, next`") |
| func_0032F1C0 | tu_00329680 | 0x630 | 6 | jump table of 8 cases written in table order (`--data`: the table row OK); `fmt` declared before `buf` (fmt at sp+0x140); `t329_homes(D_005C127A.size, j)` keeps j in a1 (the u32 `t329_homeu` made MWCC save j: 88.8%); the die in a local `d` for `mult v0, v1` (guide §6) |
| func_0032A530 | tu_00329680 | 0x800 | 2 | the yes / no event: a `t329_trig(int j)` inline (tu_0027C110.c's t27_trig) for the current player's pad; the die's parity test in a local first, `even = func_002E6F10(0) % 2 == 0; if (even)` (`xor v0, v1, zero; sltiu; beqz` - written in the if: `bnez v1`, 96.9%); the offset vector by members after the message |
| func_00317500 | tu_00315390 | 0x740 | 1 | at the first compile: tu_002ED2E0.c's func_002F0FC0 (the shop's card) as the model; `u8 i; i = id;` once, `(u8)id` again for the kind name; the f switch with two loops per case (`j < 4` with `j + 5`, then `for (; j < 8; j++)` with 9); the 0x2C-byte records at D_004DEAB0 + 0x181C through a cast view (T315_GSI); made static (one caller, func_00317440) |
| func_00315AF0 | tu_00315390 | 0x720 | 3 | six frame pieces from a loop of six packets (`u64 *p[6]`), func_001A9210's frame form (`h = T315_SY(h)` + clamps, `m + (x + 0x10)`, `x + 0x20 + m`); `int a` with `(u8)a` in the colour word (the calls take a unmasked: as `u8 a` 96.7%); the x corner as `(v << 4) + 0x7000` (T315_PX's `* 16` swaps the `or` operands in four corner words); func_0030D170 without a prototype (this call passes seven arguments, t3 not set; func_00316210 passes eight) |
| func_00315430 | tu_00315390 | 0x6C0 | 11 | PARKED 80.9% - see below |

tu_001A9210 is complete (6 of 6 C). tu_00315390: 28 of 33 C.

tu_00329680: 27 of 33 C. `tools/static_scan.py tu_00329680` listed 9 global C functions no
other unit uses (the six of step 1 and three above; func_0032A530 later, the same way); all made static with
`tools/make_static.py`: the unit still 26/26 with `--data`, the two parked files unchanged
(96.8% / 95.7%). New in the unit: T329Pl.obj (0x2E72), T329Blk.b[4] (D_005C5C38) with
T329ObjB.f290, T329Pl.f04 (pad index, 0x2E4C), the inline t329_trig, the extern D_005BE12D
and eight prototypes of other units' functions.

## A reassigned parameter keeps its s-register only with two definitions (func_001A9DE0)

The original saves y in s3 for the call (`daddu s3, a2`), converts it after the call and keeps
the result in s3 although no call follows. Every single-definition form put it in a temp and
shifted all registers after it (50.9%): `y = T1A9_Y(y);`, a new local, two inlines, two
statements (`y = y * 640 / 480; y = y * 448 / 512;`), a copy `int y0 = y;` before the call
reassigned after it, `do { } while (0)`. Computing it before the call gives the deferred s0
(87.4%). The clue was func_001A9210: its `h = T1A9_Y(h); if (h < 0x10) h = 0x10;` keeps h in s0,
and without the clamp h goes to t3. A real clamp on y gave 98.8% (4 extra instructions); then
the division's own two `sra` written as source: `y = v >> 9; if (v < 0) y = (v + 0x1FF) >> 9;`
gives MWCC's `/ 512` instructions exactly and y two definitions -> MATCH (also with `v +=
0x1FF; y = v >> 9;` inside the if, or v declared without initializer). An if / else with a
shift in each arm: the right registers, a `b` over the else arm (98.8%). The same in x: `x +=
0x10` / `x += 8` in the arms stays in s4, the single `x += m` after them goes to v1. Guide §6
has the rule.

## func_00315430 (parked, 80.9%)

`nonmatching/tu_00315390/func_00315430.c` (11 runs). Three problems, in its header: (1) the
original keeps x / y / w in s5 / s4 / s3 and the slot word in fp, ours rotates them and spills
the slot word; (2) D_0039C298 is reached with lui / addiu in this function but gp-relative in
the unit's three later users - one declaration cannot give both (an unsized first declaration
and a sized second one keep lui / addiu everywhere: 24/27; a block-scope extern is an error);
(3) the count byte's address is folded differently (the original adds side after the record).
The unit keeps the changes made for it: t315_on moved above func_00315430, T315_GS /
T315_T1B98 / T315_T1550, the prototypes of func_0030C090 / func_00319D40 / func_0031D170.

## What remains

- tu_00329680 (27 of 33 C): func_0032B650, 0x32C910, 0x32D360, 0x330AD0 asm (not looked at);
  func_00331B60 (96.8%) and 0x332030 (95.7%) parked.
- tu_00315390 (28 of 33 C): func_003183B0 (0x7A0), 0x31A050 (0x880), 0x31B3D0 (0x1DA0) asm;
  func_00315430 (80.9%) and 0x31AA60 (97.6%) parked.
- tu_00167600 func_00167AD0 (0x1000): untouched.

## For the next review

- Run counts: func_001A9DE0 needed 15 runs (over the 12-run cap; the last ones were the
  two-definition idea paying off); func_00315430 was parked at 11.
- Four new guide section 6 rules from this batch (the two-definition s-register rule, an
  empty entry branch from a dead inline read, the call result first in a mult, an `== 0`
  test kept as a value) and three notes from tu_00315390 (`int a` with `(u8)a`, `<< 4` in
  the x corner, the open .sdata address question).
- The .sdata question (func_00315430) may be worth one study: does a definition of the bytes
  in tu_00315390 (the unit's .sdata row) give lui / addiu before it and gp after it?
