# Batch 237 (real build): batch 238's units promoted, then large functions

## Summary

- **Part 1: batch 238's four units promoted** (38 functions, 34 C, 3 parked, 1 untried) by the
  main session's decision: tu_0019AD10 (7 / 7 C, `.rodata` / `.data` / `.sdata` from C),
  tu_0019BA20 (8 / 10 C, `.rodata` 0x377B80-0x377BA0), tu_0019CBE0 (6 / 6 C) and **tu_0019D020**
  (0x19D020-0x19E2E0 = the file-map rows tu_0019D020 + tu_0019D310 joined, 13 / 15 C, `.rodata`
  0x377BA0-0x377BC0). **sha1 OK at the first build.**
- **Part 2**: `include/tu_0019D020.h`, one declaration of the unit's 15 functions (17 local
  copies in 11 units dropped). **Part 3**: func_0019DA50 (0x890) **MATCH** in 6 runs;
  func_0019D730 still 96.0%. **Part 4**: func_0026EBA0 parked at 46.4%, func_00277A00 one
  run (48.5%). **Parts 5 - 7**: PartsSugo6 func_00290F20 **MATCH**, func_00291D20 parked
  at 99.4%, MotionManager func_00177CB0 parked at 69.6%.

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

## Part 4: tu_002691D0's pair (item step 2)

| function | size | runs | result |
|---|---|---|---|
| func_00277A00 (parked) | 0x550 | 1 (720 versions) | 48.5% for every order of the declarations of h, r, two, off, n, j: the header's permutation does not move it |
| func_0026EBA0 | 0xBB0 | 3 (254 versions) | parked at **46.4%** (`nonmatching/tu_002691D0/func_0026EBA0.c`) |
| func_0026F750 | 0xCD0 | 0 | not tried (see below) |

func_0026EBA0 is the KO counter's rolling digits (r = `&D_00583100.r[k]`, the buffer
`D_005833E0[SPR 0x150]`, parts f3C0 / f410[5] / f640[5][2] / fAA0[5]). The C has the same
branches and 740 of 746 instructions; what is left is register colouring and the frame (0x1B0
in the original: four more quad spill slots, it spills g = (int)(16 f f) at once with
`sq / lq 0xA0`). Base 44.8%; 120 declaration orders x a pointer for f3C0: 46.0%; the order of
d, x, u, w, e and `e == d`: 46.4%. Below 70% after 3 runs, so parked (its header has the next
ideas: the six 64-bit GS constants as u64 locals before the loop, the fade block's xyz values
as locals).

func_0026F750 is its two-player twin (func_0026D1D0 instead of func_0026B840, the y offset 0xC0
for k != 0 with two players, the y coordinates of every strip computed before the loop into
quad stack slots, x from 0x1D4). Its core is EBA0's loop, so it waits for EBA0's colouring;
not tried.

## Part 5: PartsSugo6 func_00290F20 (item step 3)

**MATCH in 3 runs** (0x410, FPU): a message box (func_001475B0 into a 0x208 buffer, the frame
func_0028D210, the text, the marker 0x6F) and two tab sprites of image 0x27 under it, the first
at v = `f ? 0 : 0x18`, the second at `!f ? 0x30 : 0x48`. What made it (72.7% -> 76.5% -> MATCH):
- `w = MAX(w + 0x10, 0x98);`: w kept in a3 up to one store (an `if (w < 0x99) w = 0x98;` after
  `w += 0x10` stores twice and branches the other way).
- The second ternary on `!f`: the original computes `sltu / xori` once for both uses (`f == 0`
  and the swapped `f ? 0x48 : 0x30` give `beqz`).
- **`PS_SPR_I`**: PS_SPR with `PS_SY(y)` written out in both vertices instead of the `_sy`
  local - the scaled y is then computed into the register that held y + h (v0) and w is loaded
  into a2 (with `_sy`: 76.5%, a2 / v0 swapped through the whole xyz block). The x argument as
  `x - 0x46 + w` (`x + w - 0x46` / `w + x - 0x46`: 87.3%).
- static (its one caller func_0029C7A0 is asm in the unit); static_scan: 0 candidates.

## Part 6: PartsSugo6 func_00291D20 (item step 3)

Parked at **99.4%** after 6 runs (`nonmatching/PartsSugo6/func_00291D20.c`). A three-tab
panel: lerp[4] (`D_005C15E8`) gives the rectangle and alpha; while the lerp is not running
(an inline `ps_busy`, tu_00327170's t327_busy: the 0/1 value and `bnez`) func_0030C740's cursor
bar by sel; per tab a func_00291C20 bar, the tab sprite 0xA5 (colour 0x80 for the selected tab,
else 0x40; `col[3]` = alpha) and the on / off buttons 0xA3 / 0xA4 for b and c. The rects as q
first, then r (r first: 71%). The 4 bad lines: in the 2nd and 3rd func_0028CF00 calls the
original schedules `mov.s f13, f12` before `daddu t0` and the `sb` of col[3]; ours after (the
1st call, whose colour is stored before a func_00291C20 call, matches). No effect: the 24
declaration orders, the colour block as a chained store / an if-assign / `u8 v` / col[3] first
/ col[2..0] / v before the rects / an inline wrapper of colour + call, and the 57 pragmas.

## Part 7: MotionManager func_00177CB0 (item step 3)

Parked at **69.6%** after 4 runs (`nonmatching/MotionManager/func_00177CB0.c`; its header has
the whole picture). The per-frame character update: counters, the "any" flag, the two grids,
the effects, then per character the update with scale 1 (three arms) or 6 (every sixth frame by
index) and bit 4 of 0x198 = updated. Flow and calls right (347 of 355). What moved it: the
float parameter of func_0017CFA0 before the int flag (59.7% -> 61%), the flag as the global
D_0039C4A4 itself (no local; MWCC keeps it in v0, the `dsll32 / dsra32` at the test), the kind
tests as `int r = k == X; if (!r) r = k == Y; return r;` inlines (the xori / sltiu value form;
`||` gives the beq form, which is the action test 0x4E / 0x4F), declaration order (69.6%).
Left: the original hoists 1.0f / 6.0f / 0x40020 / 0x3FFF8000 into f21 / f20 / s1 / s0 before
the last loop; ours hoists 6.0f * dt and keeps c + 0x198 in s0 for the bit-4 stores after the
calls (a cast view, a direct-bitfield view and a named `b198_4` in types.h - tried and reverted
- all do that). Below 70% after 3 runs: parked.

## Where stopped / what remains

- Item 237 done: step 1 (promotion, header, func_0019DA50 MATCH, func_0019D730 one run),
  step 2 (func_00277A00 look, func_0026EBA0 parked 46.4%; func_0026F750 not tried), step 3:
  PartsSugo6 func_00290F20 MATCH, func_00291D20 parked 99.4%, MotionManager func_00177CB0
  parked 69.6%.
- Step 3 still open: PartsSugo6 0x299BF0 (0x470), 0x29A830 (0x880), 0x295CA0 / 0x2970C0 /
  0x29B250 / 0x29C7A0 (FPU), the VU0 ones; sc_ctrl 0x18B1B0; MotionManager 0x172DD0,
  0x178440, 0x172790, 0x173380; ModelSugo6 0x2E6990; effect 0x1D0F10; MiniMap 0x21ABF0.

## For the next review

- ScenePreBattle.c declares func_001A5660 .. func_001A5900 `void`, while tu_001A1EB0's
  definitions return int (tu_0019D020.c has local `int (int ch)` prototypes) - a shared
  declaration for tu_001A1EB0 would settle it.
- tu_0019E2E0 stays its own file-map row (as decided); not touched.
- The two FPU-heavy GS-packet functions of tu_002691D0 (0x26EBA0 / 0x26F750) are register-
  colouring work; a later batch with a fresh idea (u64 constant locals) rather than more
  declaration orders.
