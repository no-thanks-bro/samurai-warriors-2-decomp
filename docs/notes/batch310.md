# Batch 310 - harness-only study: parked functions with a new lead

## Part A

### Summary

func_001D34B0 (tu_001D34B0, 0x238, 142 insns; parked at 95.1% since batch 264): **MATCH**. Fix file:
`staging/fixes/tu_001D34B0__func_001D34B0.c`. Functions matched 1, parked 0. Nothing in the build changed.

Check (against the live `src/tu_001D34B0.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001D34B0__func_001D34B0.c
MATCH        staging/fixes/tu_001D34B0__func_001D34B0.c  142/142  marker -1 line, head +10, desc +2 lines
unit tu_001D34B0: 8/8 MATCH, data OK
```

### Rounds (three variants files)

| round | what | score |
| --- | --- | --- |
| 1 | the item's lead: a copy of the unit's t1d3_life, `v -=` in three places | 85.4%, 85.4%, 73.9% |
| 2 | six spellings of the clamp, five ways to compute and pass the drained value | MATCH |
| 3 | which part of the clamp is needed (table below) | MATCH |

### What decided it

`tools/regwhatif.py` on the parked file: one value in ours (r39) is two in the original, v0 and its
sign-extended copy v1. The lead itself does not fit: t1d3_life passes the raw s16 as a third argument and the
second MIN arm then extends that one; here both arms use the extended copy.

The clamp that matches is an inline with two s16 parameters around an inline MIN with int parameters and an
s16 result, used for both MINs. The rest of the function is the parked version.

| clamp | score |
| --- | --- |
| s16 clamp inline, the MIN inline twice (written out, or the second one by the MAX macro) | MATCH |
| s16 clamp inline, the MIN / MAX macros | 95.1% |
| the MIN inline with s16 parameters | 95.1% |
| the MIN inline without the clamp inline | 93.7% |
| the clamp inline with int parameters | 93.7% |

The floor at 1 has to be an `if` that assigns (in the function or in an inline); as `a > 0 ? a : 1` in an inline
it adds two instructions.

The reverse was tried once: func_001D37B0 with this clamp in t1d3_life falls to 97.2% (45 bad), so the two
functions keep different clamps.

### New idiom (one line, for `docs/guide/index.md`)

- `[regs]` a clamp of an s16 where ours keeps the value in one register and the original also keeps its
  sign-extended copy, used in both MIN arms (`regwhatif.py`: "one value in ours but v0 at .. and v1 at ..", a split
  web): an inline `s16 clamp(s16 n, s16 max)` around `s16 lower(int a, int b)`, not the MIN / MAX macros.

### Remaining in the unit

No `INCLUDE_ASM` line once the fix is applied: tu_001D34B0 is complete (8 / 8).

### For the next review

- The fix file needs an apply part in the real-build lane (`tools/check_fixes.py --apply`; no other edit).
- At the apply: the unit's older comment on the function stays above the new inlines and says the same as the
  fix file's sentence above the tag; one of the two can go.
- Part C could look for other parked files with a MIN / MAX clamp of an s16 and a `[regs]` miss: this form was
  not tried on any other function.
