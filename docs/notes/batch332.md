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

What remains in the unit: func_00202CA0 (Part B). Try it with func_00202090's static in place.
