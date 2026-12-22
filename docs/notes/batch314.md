# Batch 314 (harness-only study): parked functions with a lead from study 310's lists

## Part A

### Summary

func_001E73A0 (tu_001E2F60, 0x6E0, was 96.6%) and func_00223EB0 (im_manager, 0x2F0, was 90.4%):
both **MATCH at the first form**, lead 1 of `docs/notes/batch310.md` Part C. Fix files in
`staging/fixes/`. No edit outside the functions is needed.

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001E2F60__func_001E73A0.c staging/fixes/im_manager__func_00223EB0.c
MATCH        staging/fixes/tu_001E2F60__func_001E73A0.c  438/438  marker -1 line, head +25, desc +2 lines
MATCH        staging/fixes/im_manager__func_00223EB0.c   186/186  marker -1 line, head +8, desc +2 lines
unit im_manager: 81/81 MATCH, data OK
unit tu_001E2F60: 64/64 MATCH, data OK
fix files: 2   MATCH 2
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x1E73A0 | 0x6E0 | 1 (2 spellings) | the clamp's `max.s` / `min.s` in one asm statement between `VU0_NR` and `VU0_RE` |
| 0x223EB0 | 0x2F0 | 1 | the same, in place of two one-instruction statements |

The rest of both parked versions was already right; only the clamp inline changed. For
func_001E73A0 the lower bound as a literal in the operand list (`"f"(0.0f)`, kept) and as an
argument `lo` (as `psp_clamp` has it) give the same code. The noreorder block removed the `nop`
after `mtc1 zero` and also put the bound in f0: the register difference followed from it.

### Idiom (already in the guide)

`docs/guide/index.md` has the line (`mtc1; mtc1; max.s; min.s` with no `nop` between). Two
symptoms to add to it: `max.s` and `min.s` in two registers where the original uses one (ours from
two one-instruction statements), and the bound in f1 where the original has f0. MWCC accepts an
asm that names %0 twice; "refused" in the old header of func_00223EB0 was wrong.

### Who else has the clamp

A scan of the asm of every function still in assembly for `max.s` directly followed by `min.s`
(or the reverse): besides these two only

- func_001FF360 (tu_001FEBA0, 0x2110, never tried): two `max.s; min.s` pairs - use this clamp from
  the first draft;
- func_001C0380 (tu_001BF8E0) and func_002AF950 (tu_002AF810), both parked: one `min.s; max.s`
  pair each, the reverse order. Not looked at; whether their misses are at that pair is open.

### For the next review

- Apply both fix files (`tools/check_fixes.py --apply`, real-build lane). Comments that go stale
  then: `src/im_manager.c`'s head ("80 of 81 match", "Still asm: 0x223EB0", "called by the asm
  function 0x223EB0") and "the parked func_00223EB0" above func_002236C0. With func_00223EB0 in,
  im_manager has no asm function left.
