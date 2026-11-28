# Batch 56 - real build: alignment fixes applied, SceneTitle 26 -> 46

Result: **+24 functions** (1,152 -> 1,176), progress 13.278% -> **13.904%** (294,128 -> 308,000
bytes), 54 C units, sha1 OK. effect +3, sc_ctrl +1, SceneTitle +20. Nothing parked from the
attempts; one function found blocked (0x29DB30, rodata). Headers: `include/ModelManager.h` and
`include/MotionManager.h` extended, new `include/FlagModel.h`.

## 1. The four verified fix files (docs/notes/align_followup.md)

| function | how | result |
| --- | --- | --- |
| effect 0x1C7E30 | parked body, `static`, wrapped in `#pragma push` / `#pragma opt_returnloopdepthinstatementvalue on` / `#pragma pop` | MATCH |
| effect 0x1C9D30 | parked body as it was | MATCH |
| effect 0x1C9FE0 | new function + the type edits (FxTbl f14/f18/f1C, FxNodeB f4..f10/f24, FxAnim f0, FxBfeObj f0/f14/f18), the declarations above it | MATCH |
| sc_ctrl 0x182B70 | ternary form (constant arm first), local `GsX` view + `extern int D_004E2F84[]` | MATCH |

The study's unit copy `scratch_align/effect9.c` differed from `src/effect.c` only by the fix
hunks, so it was copied over (same text as the fix files). `--data`: effect 150/150, sc_ctrl
98/98, exit 0; build OK at the first try. Deleted: the four `staging/fixes/*` files,
`nonmatching/effect/func_001C7E30.c`, `nonmatching/effect/func_001C9D30.c`.

## 2. Guide

§6 "Fixed by the flags" now states the label rule (MWCC 8-aligns every label whose preceding
code is in a loop, with the exceptions), and a new idiom "Loop labels never padded" gives the
pragma (wording of align_followup.md §6). New block "SceneTitle (batch 56)" (section 6 below).
Headers table: FlagModel.h row, ModelManager.h / MotionManager.h additions.

## 3. Pragma candidates in units already in the build - none needs the pragma

Checked by hand (labels after in-loop code, nops before labels), then one synthetic compile
(`func_002C0490` variants in tu_002BBF00.c, harness only) to settle the label kinds the study
did not list:

| candidate | unaligned labels after in-loop code | kind | labels the default rule aligns |
| --- | --- | --- | --- |
| sc_ctrl 0x1851C0 (0x8C0) | 4 (`.L00185564` / 5DC / 654 / 6CC) | signed `i % 8` expansion (`bgez; andi 7; beqz; addiu -8`, the same late expansion as `/2^n`) | `.L00185390`, `.L001853C8`, `.L00185400`: all at 8-aligned addresses already, no nop needed |
| tu_002BBF00 0x2BCC40 (0x4B0) | 7 | the `i == sel ? 1.0f : 0.45f` select, `(u8)f` and `(f32)u32` conversion joins, a float clamp select, `/512`, `break 7` | exit label `.L002BD0B8` 8-aligned |
| tu_002BBF00 0x2BD0F0 (0x5D0) | 10 | same kinds (two selects, two `(u8)f`, `(f32)u32`, clamp, `/512` x2, `break 7` x2) | if/else join `.L002BD350` and else head `.L002BD2C0` 8-aligned |
| tu_002BBF00 0x2C1570 (0x500) | 9 | same kinds | - |

Synthetic check [V]: in a loop, the `(f32)u32` join, the `(u8)f` join and both labels of a float
clamp select came out at addresses ending in 4 / C with no padding, while an in-loop if-join got
its nop and the label after the back edge too (the default rule). So every unaligned label in the
four originals is an exception kind, and every label the rule would pad is 8-aligned by itself:
the pragma cannot show and is not needed. None of the four was decompiled (each is an ordinary
large target; not in this batch's scope). Notes for whoever takes them:
- 0x1851C0: calls `func_00183200(s2, s3)` with two arguments (batch 36: the C definition takes
  `(int m, int k)` already), `func_00183130`, `func_00186470(a, b, &D_004C7854)`; the bit loop
  `for (i = 0; i < 0x79; i++) D.f2DBE[i >> 3] &= ~(1 << (i % 8))` is unrolled 8x by MWCC.
- tu_002BBF00: the three share one loop body (GS packet words, the 1.0f / 0.45f highlight
  select); the unit has no types yet (1 of 24 functions in C).
The study's scan heuristic (`>= 2` unaligned in-loop labels, no in-loop padding) should also
exclude conversion joins, `% 2^n` and float selects; with that, these four drop out.

## 4. SceneTitle: 20 more functions (46 of 71)

| address | size | runs | how it matched |
| --- | --- | --- | --- |
| 0x2A8790 | 0x170 | 1 | `func_00118BC0(t, sizeof(StFlags))` + four `0xFF` fill loops (MWCC unrolls them by itself) |
| 0x2A8CB0 | 0x110 | 1 | four list loops, `u8 v = t->b[i]` for the bit-7 list |
| 0x2A8DC0 | 0x110 | 1 | same + `for k < 3` over `D_0039C198[k]` (`extern s16 D_0039C198[4]`, .sdata) |
| 0x2A8B20 | 0x190 | 4 | as 0x2A8CB0/8DC0, but the flag as `(v & 0x80) ? 1 : 0` (with `!= 0` the CSE'd `v & 0x7F` in s2 is scheduled first; 2 bad) |
| 0x2A37B0 / 0x2A38E0 | 0x130 x2 | 5 | one macro `ST_MENU_STEP`; the two tests as ONE `||` (4 bad with every other form, 14 tried) |
| 0x2A6910 | 0x170 | 2 | `w->f170 = D_005F4200[0] != 0;` as the second store (the `lw` is scheduled after the first store); `st_lerp_clr` x3 |
| 0x2A6A90 | 0x160 | 1 | if / else-if chain over `u8 p = w->phase` (the original's compare chain), `func_002A6680(6)` reusing the compare's a0 |
| 0x2A64F0 | 0x190 | 2 | `st_lerp_go` (pointer table, `n <= -1`) + `st_lerp_put` with value args + 13 fade-out stores |
| 0x2A4C70 | 0x1E0 | 1 | six `ST_TO` |
| 0x2A4A50 | 0x220 | 6 | `ST_PUT` body order cur, tgt, len, time, a0, a1 (5 other orders and a pointer form 18-79%) |
| 0x2A46E0 | 0x370 | 4 | record order 3, 4, 12, 9, 10, 11, 5, 6, put 0, 7 (the first-store order: 21%) |
| 0x2A44A0 | 0x240 | 4 | `ST_FROM` = `ST_AT` + `ST_TO`; `st_lerp_at` body cur, time, a0 |
| 0x2A5110 | 0x2E0 | 4 | completion order (11 before 14 before 7) |
| 0x2A5A10 | 0x340 | 5 | completion order with `D.f171 = 0;` LAST (scheduled to the middle) |
| 0x2A4E50 | 0x2C0 | 2 | `u8 p`; `if (p != 5) ST_PUT(...)`; `StWork *const w` for everything after the branch |
| 0x2A5630 | 0x200 | 2 | `if (p == 8) ST_TO(.., D_0038D560 ..) else ST_TO(.., D_0038D568 ..)`; w after the branch |
| 0x2A5830 | 0x1E0 | 2 | `if (p == 9) ST_PUT(...)`; w after the branch |
| 0x2A5D50 | 0x2D0 | 3 | as 0x2A4E50 with `D.f171 = 1;` first and no f171 at the end |
| 0x2A53F0 | 0x240 | 5 | all through w; the put of lerp 8 right after lerp 10's command (scheduled near the end) |

Runs = harness invocations that compiled the function until it matched (whole-file runs where
it first failed + its own `--variants` / view runs). Step 4 total: 7 whole-file runs, 26
`--variants` runs (one an accidental repeat of an old file), 5 diff views -> 10,080 bytes / 38
= 265 bytes per run. After the header moves: `--data` on every unit that includes a changed
header (SceneTitle 46/46, ModelManager 37/37, MotionManager 38/38, FlagModel 8/8, Bullet 7/7,
HorseModel 5/5, ModelSugo6 52/52, SecretsScene 20/20, effect 150/150, tu_00151020 59/59; all exit
0, no `MATCH*`, no data DIFF).

### Types added to src/SceneTitle.c

- `StWork`: `u8 f172[0x17]` (0x172, the list func_0029DB30 fills at `[f18A]`; was a scalar, its
  one user 0x29DD30 now writes `f172[0]`), `u8 f189`, `f18C`, `f18D`, `pad18E[2]`.
- 48 rect tables `extern const s16 D_0038Dxxx[4]` (0x38D478-0x38D678; splat labels, all still
  read by asm too - the unit keeps its rodata range 0x38D7B0-0x38D7C0), `extern int
  D_005F4200[]` (as StateConfig.c), `extern s16 D_0039C198[4]`.
- Local prototypes for the asm callees `func_0016BFF0(int, int)`, `func_0016C0A0(int, int, int)`,
  `func_0029DB30`, `func_002A3A10`, `void func_002A6680(u8)` (the callers mask its argument).
- The interpolator command inlines (all `static inline`, above the functions): `st_lerp_to`
  (moved up), `st_lerp_clr`, `st_lerp_from` (both rects, one inline - only the menu step pair
  uses it; its body is the original's store order, the plain order gave 9 bad there),
  `st_lerp_go`, `st_lerp_at`, `st_lerp_put`, and the macros `WL(k)` / `OL` / `WP(k)` (`&w->lerp[k]`)
  / `ST_TO` / `ST_PUT` / `ST_AT` / `ST_FROM`.

### Headers

- `include/ModelManager.h`: `void func_001C40D0(void)`, `int func_001C4BD0(int, int, int)`,
  `int func_001C4CF0(int)`, `void func_001C5490(void)` (ModelManager.c dropped its local copies).
- `include/MotionManager.h`: `int func_0017ADF0(int, int, int)`, `int func_0017AEF0(int)`
  (MotionManager.c dropped its local copies).
- New `include/FlagModel.h`: `int func_002EBE80(int, int)`, `int func_002EBF80(void)`;
  FlagModel.c and SceneTitle.c include it.

### Blocked: 0x29DB30 (0x200, jump table)

Its 24-entry table `jtbl_0038D680` would need the rodata range 0x38D680-0x38D7C0, which holds
`D_0038D6E0` / `D_0038D6E8` - two string items of the asm 0x29FB00 - and `INCLUDE_RODATA` of
string items fails in mwccgap (guide §5). It needs 0x29FB00 (0x670, 38 calls) in C first. The
body itself is simple: `for (i = 0; i < 0x18; i++) if (D_004DEAB0 byte at 0x254B + 4i > 0) {
switch (i) -> value (case constants hoisted into 20 registers by MWCC); w->f172[w->f18A] = v;
w->f18A++; }` then `func_0029DAD0()`; when `w->f18A != 0` at entry only `func_0029DAD0()`.

## 5. Idioms (also in guide §6, "SceneTitle (batch 56)")

- Big scheduled store blocks = sequences of small value-argument inline commands, each table in
  its own block; plain field order in the inline bodies; a two-rect record = two commands; the
  statement order = the order of each record's LAST store in the original, a 12-store put one or
  two places earlier, a lone constant store last.
- Folded stores before a branch, a base register after it = `StWork *const w` used only after
  the branch.
- `if (a || b) return;` keeps the original's `bnez at, body; nop; b epilogue+4; ld ra`.
- `(v & 0x80) ? 1 : 0` vs `!= 0` reorders two `andi` when one result is CSE'd into an s-register.
- `n <= -1` for `slti at, n, 0; beqz at`; `n < 0` gives `bgez`.
- Table read through an inline's pointer parameter: each load waits for the store before it.
- A global flag store `w->f170 = G != 0;` as the second statement puts the `lw` right after the
  first store.
- MWCC picked a 7x unroll for a 23-iteration byte-clear loop (0x2A6910) and 8x for 62 / 133: the
  plain `for` is right, no source change needed.

## Method: decoding the store blocks

The store-blast functions were matched by comparing store SEQUENCES, not diffs (the
position-based diff gives 4-20% for a nearly right order). Scripts (git-ignored, local in
`build/b56/`; worth promoting to `tools/` if 0x2A3A10 is next):
- `decode.py <funcasm output>`: for each function the stores in order as `W.lerp[k].tgt[2] =
  D_0038D528[2]` (tracks `lui/addiu` table bases, `lh` from them, constants, folded or
  register-based store addresses into StWork / StObj), plus a per-record grouping.
- `decode2.py <objdump -dr> <func>`: the same for our object (`mwcc_try.py --keep DIR`, then
  `mips-linux-gnu-objdump -dr -M no-aliases`, relocations give the symbols).
- `cmp.sh FUNC VARIANTFILE VARIANT`: both side by side with `|` where they differ.
- `compl.py`: per function the records sorted by last store (the order that matched) and by
  first store.

## What remains in SceneTitle (25 functions, 34,432 bytes) / next group

- Parked: LZ family 0x2A8F10 / 9000 / 90F0 / 91E0 (0xF0 each) and 0x2A9360 (0x40) - batch 54.
- Blocked: 0x29DB30 (above).
- **Suggested next group**: 0x2A6680 (0x280, 20 calls: the phase switch calling the set-ups; its
  jump table `jtbl_0038D760` ends at 0x38D7AC, so the range 0x38D760-0x38D7C0 holds only it and
  the C literal - no string item; old phase read before `D.phase = k`, the switch reloads the
  byte after the store - [I] two spellings of the field, as the two reads in 0x2A37B0),
  0x2A3A10 (0xA90, 0 calls, 189 StWork refs + 22 rect tables: the same kind of command block as
  the set-ups - use the inlines and the completion order; large),
  0x2A6090 (0x460, 0 calls), then 0x2A0C60 (0x550, 10 calls), 0x29E3C0 (0x2C0, FPU), 0x2A6F90
  (0x2E0, FPU), 0x2A07B0 / 0x2A0A40 (FPU, 0 calls), the pair 0x2A7790 / 0x2A7F90 (0x800 each, one
  macro). VU0: 0x29DE40, 0x29E680, 0x29ECB0, 0x29F470, 0x2A11B0, 0x2A1970 (0x1E30), 0x2A7270.
  0x29FB00 (0x670, 38 calls, jump table + two strings) unblocks 0x29DB30.
