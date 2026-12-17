# Batch 237 (real build): batch 238's units promoted, then large functions

## Summary

- **Part 1: batch 238's four units promoted** (38 functions, 34 C, 3 parked, 1 untried) by the
  main session's decision: tu_0019AD10 (7 / 7 C, `.rodata` / `.data` / `.sdata` from C),
  tu_0019BA20 (8 / 10 C, `.rodata` 0x377B80-0x377BA0), tu_0019CBE0 (6 / 6 C) and **tu_0019D020**
  (0x19D020-0x19E2E0 = the file-map rows tu_0019D020 + tu_0019D310 joined, 13 / 15 C, `.rodata`
  0x377BA0-0x377BC0). **sha1 OK at the first build.**

## Part 1: the promotion

- `config/file_map.csv`: the two `.text` rows 0x19D020-0x19D310 / 0x19D310-0x19E2E0 joined into
  one tu_0019D020 row (15 funcs); `config/functions.csv`: tu_name of 0x19D310-0x19DA50 =
  tu_0019D020 (9). Then `tools/rodata_range.py --staging` gave exactly the decided ranges
  (AD10 0x377B00-0x377B80, BA20 0x377B80-0x377BA0, CBE0 none, D020 0x377BA0-0x377BC0 with all
  three strings `ok`).
- `config/units.csv`, after sc_ubase:
  ```
  tu_0019AD10,c,0x19AD10-0x19BA20,0x377B00-0x377B80,0x363270-0x3632A0,0x39BF90-0x39BFA8
  tu_0019BA20,c,0x19BA20-0x19CBE0,0x377B80-0x377BA0,,
  tu_0019CBE0,c,0x19CBE0-0x19D020,,,
  tu_0019D020,c,0x19D020-0x19E2E0,0x377BA0-0x377BC0,,
  ```
- configure, `tools/promote.py` for each (7 / 8 + 2 / 6 / 13 + 2), the three parked files
  `staging/nonmatching/<Unit>/` -> `nonmatching/<Unit>/` (re-run lines now name `src/` and
  `nonmatching/`), `--data` on the four units: every function MATCH, every data item OK
  (AD10: 2 `.data` + 3 `.sdata` + 2 jump tables; BA20: 1 jump table; D020: 3 strings).
  `ninja`: **sha1 OK at the first build**. The four staging files are deleted.
- `tools/static_scan.py`: 0 candidates in all four (AD10 6 static, BA20 5 static already).
- `harness_all`: units 150, bad 0, no LABEL line. `check_parked`: 215 files, OK 215 (MATCH 2 -
  the two Stage standalone ones, as before), the three moved files at their staging scores.
- Idioms of batch 238 copied into guide §6 ("The unit-name / placement rows 0x19AD10-0x19E2E0").
- tu_0019E2E0 stays a row of its own (decision).

## Part 2: one declaration of the unit's functions (`include/tu_0019D020.h`)

- New header `include/tu_0019D020.h` (15 prototypes, the definitions' types; types.h includes
  it at the top, as it does tu_00100DE0.h, so the unit's own definitions are checked against
  it). types.h's five lines (func_0019D120 / D260 / D310 / D340 / DA50) are comments now.
- **func_0019D1E0 / func_0019D220 are `u16 (int i)`** (the item's point): SceneTitle.c's `u8 i`
  copies are gone; its calls pass the u8 members `s.fA` / `s.fB` (lbu) - same code.
- Dropped local copies (17 in 11 units): sc_ctrl.c (D020 `void (u8 *, ..)`, D730 `void`),
  ItemModel.c (D730 `void`), PartsSugo6.c (D0B0 `void (void *, int)`), ScenePreBattle.c (D370),
  SceneTitle.c (D0B0 / D410 / D4B0 with `void *` / `u8`, D220 / D1E0 `u8`), tu_0016B1C0.c (D650),
  tu_001A1EB0.c (D550 / D650), tu_00245B90.c (D020 `void (u8 *, ..)`), tu_002C2160.c (D220 /
  D1E0 / D370), tu_002F9D10.c (D370 / D220 / D1E0), tu_00329680.c (D0B0 `void *buf`).
- MWCC refuses `u8[N]` for a `char *` parameter ("illegal implicit conversion"): 15 calls cast
  `(char *)` (sc_ctrl.c 2, tu_00245B90.c 8, SceneTitle.c 3, PartsSugo6.c 1, and the parked
  nonmatching/tu_00245B90/func_00247FA0.c 1).
- func_0019D730 is declared `int` (the asm returns the stored total in v0; its callers ignore it).
- `harness_all`: units 150, bad 0; `check_parked`: 215 files, every score as before.

## Part 3: the item's leftovers of batch 238

| function | size | runs | result |
|---|---|---|---|
| tu_0019D020 func_0019DA50 | 0x890 | 6 (93 versions) | **MATCH** (global: StateDemo.c, StatePreBattle.c, sc_ctrl.c, tu_0027C110.c call it) |
| tu_0019D020 func_0019D730 | 0x320 | 1 (4 versions) | still parked at 96.0% |

func_0019DA50 (a player's character into its battle record: the eight stats of the sc_ubase
record 0x24E + a, clamped to 1..n while bit 31 of its f28 is set, the selected item's id, the
GsPlayer word at 0x3C from the base stat 1 and the item bonuses, and with `b` the battle
entry's stats at `D_004E5BE0.e[k] + 0x80`). Written as a `gen_variants.py` template from the
first draft (87.5%); what made it:
- *The clamp* `MAX(MIN(n, v), 1)` (macros.h): `MIN(n, v)` gives the original's `slti v, n + 1`,
  the outer MAX `slti 2` and the store duplicated into both arms.
- *The side index* `a == 0 ? 0 : 1` gives `sltu`; the original's branches come from an
  enum-typed local set in an if / else (`T19DBool k; if (a == 0) k = FALSE; else k = TRUE;`),
  batch 240's form again (87.5% -> 92.1%).
- *Registers s3 / s4 swapped* (ch / base): declare `u32 base;` before `int ch;` (92.1% -> 99.4%,
  the numbering rule of the brief).
- *`addiu a1, s6, 4` in a delay slot, then `lbu 0xC2(a1)`*: a second view of the character,
  tu_001A1EB0.c's T1AChr (= GameChara + 4), as a local pointer **set after the division** and
  read only for item byte 1 (`p = (T19DChr *)&c->f04; ... p->bon[1]`); the other reads stay on
  the GameChara pointer (`c->f08[0]`, `c->fC5[9]` folded into s6's offsets). Set before the
  division it is scheduled first (99.5%); a cast expression without a local is folded.
- *`addu v1, s6, v1` (base first) for the item record*: `*(GcItem *)((u8 *)c + c->fC4 * 19 +
  0x2C)`; `c->r[c->fC4]`, `*(c->r + c->fC4)`, `c->fC4[c->r]` and `(u8 *)c->r + ...` give
  `addu v1, v1, s6`.
- The divisions: `u32 d` (divu for the item terms), `func_0019D650(ch, 1) / (int)d` (div);
  `v - (300 - v) / 7`, `v / 3 + 80` from the magic multiplies; the floats through min.s / max.s
  inlines (`t19d_fmax(t19d_fmin(0.1f * v, 24.0f), 1.0f)`); the flag as `u32` mask operations
  (`&= ~0x80000000` gives the `dsll32 1; dsrl32 1`).
- New types in the unit: T19DTbl (D_00378680: cst[0x34][8], kind[0x28][8]), T19DChr, T19DSt,
  T19DGsPl; T19DRec got f09 / st[8] / f28 from its pads. Local prototypes of tu_001A1EB0's
  func_001A5660 .. func_001A5C80 as `int (int ch)` (ScenePreBattle.c declares four of them
  `void`; no shared header).

func_0019D730: the queue's one run with batch 233's no-op cast on the base rate (`(f32)(s32)rate`,
also `(f32)(u32)rate`, the sum's other order, `(s32)rate + ...`): all 96.0%, the fold into
100.0f stays. Its header says so.
