# Batch 332 - study, fast lane: 27 parked functions in 13 units

## Part A - tu_001FEBA0: func_00203690, func_00202100

Both functions match. Check: `tools/dk.sh python3 tools/check_fixes.py
staging/fixes/tu_001FEBA0__func_*.c` -> 3 fix files MATCH, unit 15/15 MATCH, data OK.

**Put in together:** `func_00202090` and `func_00202100` (the first only makes a matched function
static, the second needs it; alone it scores less).

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_00203690 | 0x2E0 | MATCH (was 96.7%), 2 runs | the left side in one local set before each of the three tests, the bound first: `d = cur - base; if (base * 5 / 100 <= d)` |
| func_00202100 | 0x340 | MATCH (was 89.4%), 9 runs (sweeps) | func_00202090 static; buffer local first, then `T1FEEnts *const d`, then k; msg read before the font size stores; the four `= 5` stores in address order |
| func_00202090 | 0x64 | matched before, now static | needed by func_00202100 |

New idioms:
- `slt at, d, pct; bnez at` where ours is `slt a0; bnez a0` for `d >= pct`, and `pct <= d` evaluates
  the bound first -> `d` in ONE local set before every test of the function (several definitions:
  not propagated), then `pct <= d`. A local per block is propagated and does not help.
- A void function whose head never uses v0 (temps v1, a0; longer-lived values a1, a2) while ours
  gives v0 to a base pointer -> look at the same-unit callee of the early exits: it is a C
  function without v0 in its asm -> make it `static` (the known rule "Static callee keeps
  registers"; the score fell first, 89.4% -> 83%, and the rest then fell into place). The old
  file's lead (the pointer's value numbering) was a symptom.
- After that, regwhatif `--passes` showed two values just over the neighbour limit (28 and 25 of
  25 registers), coloured first instead of last: fewer values alive around them -> move the other
  initialised local (`b = D[SPR]`) in front of the pointer and its load, so its address is not
  formed before them.
- `T *const d = &D_X;` keeps the address in a register, a plain `T *d = &D_X;` folds the first
  load into `%lo` (95.7%); both work only at the right place in the initialiser order.

What remained in the unit: func_00202CA0 (Part B, matched below).

## Part B - tu_001FEBA0: func_00202CA0

Matches. Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001FEBA0__func_*.c` ->
4 fix files MATCH, unit 16/16 MATCH, data OK (also with only this fix file named: it does not
depend on Part A's). The unit has no parked function left.

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_00202CA0 | 0x9F0 | MATCH (was 67.0%), 3 runs of variants | the X word of every vertex in a `long` before the Y word's division; the sum forms `w[0] + (x + 0xE)` / `w[1] + (x + 0xE + w[0])` |

The fix file makes it static and adds the type T1FEGs, the macro T1FE_GS and the inline t1fe_xyz
above it.

New idiom:
- `SCE_GS_SET_XYZ(X, Y / divisor, z)` where the original sign-extends X (`dsll32 / dsra32`) before
  the `div` and loads its terms (stack array) before the previous vertex's `sd`, while ours does
  both after the division (the macro) or only the sign extension after it (an `int` local) -> X in
  a **`long`** local first (`xl = X; q->xyz0 = SCE_GS_SET_XYZ(xl, Y, z);`), or an inline with a
  long / u64 parameter or local. 13 of 15 spellings give the same bytes (one shared `long` or `u64`,
  one local per word, seven inlines); the two that do not: Y in an unshifted `long` local too
  (92.1%; with the `<< 16` in the Y statement it matches), and an inline that returns only X
  (62.4%).

Leads for others: any parked function that builds vertex words with a `/ SPR(int, 0x154)` in the Y
word and has an `[order]` or `[code]` miss there (loads or `dsll32` on the other side of the `div`):
try the `long` X local before anything else.

## Part C - DistantView: func_0023ADC0, func_0023B820

Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/DistantView__func_*.c`.

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_0023ADC0 | 0x360 | MATCH (was 69.5%) | a counter of its own (`n`) for the last nest (82.6%); the three small packets through `T *const` pointers, each opened in a nested block where its first store stands (92.0%); the texture word in the loop read through a one-member struct (100%) |

New idioms:
- A later loop nest has its counter in the highest of its registers, ours in the lowest, everything
  else one off -> the nest has its own counter variable, not the `i` of the first loop.
- A global (or other load) hoisted out of a loop whose register lies between those of the constants
  hoisted with it, ours beside the straight-line code's -> in the original only the back end hoists
  it. A plain `u64` read is hoisted by the front end (codegen-entry stage: `ld` already before the
  loop). Read through another type (`((struct { u64 v; } *)D)->v`, a one-member struct assignment, a
  cast through `u8 *`) it stays in the loop until `after_loop_invariants`, where it is numbered in
  loop order.
- Several small global packets, each address in a register -> `u64 *const p = D;` in a nested block
  opened directly before its first store; at the top of the block they are in the wrong place
  (92.0% against 90.1%). A constant in a local (also `const u64`) is always propagated and never
  changes anything.
