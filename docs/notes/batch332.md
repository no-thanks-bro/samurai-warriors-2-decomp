# Batch 332 - study, fast lane: 27 parked functions in 13 units

## Part A - tu_001FEBA0: func_00203690, func_00202100

Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001FEBA0__func_*.c` -> MATCH.

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_00203690 | 0x2E0 | MATCH (was 96.7%), 2 runs | the left side in one local set before each of the three tests, the bound first: `d = cur - base; if (base * 5 / 100 <= d)` |

New idioms:
- `slt at, d, pct; bnez at` where ours is `slt a0; bnez a0` for `d >= pct`, and `pct <= d` evaluates
  the bound first -> `d` in ONE local set before every test of the function (several definitions:
  not propagated), then `pct <= d`. A local per block is propagated and does not help.
