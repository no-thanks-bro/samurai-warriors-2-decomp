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

tu_001A9210 is complete (6 of 6 C).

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
