# Batch 328 - study: fast lane, 29 parked functions in 13 units (harness-only)

## Part A

**Summary.** tu_00236970: func_00236970 (0x110) and func_002384D0 (0x2B0) **MATCH** (fix files in `staging/fixes/`);
func_002391A0 (0x2C0) still 97.1%, see below.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_00236970 | 0x236970 | 0x110 | 4 | the list parameter `TuNode *const head`, copied into a local before the test |
| func_002384D0 | 0x2384D0 | 0x2B0 | 1 (27 versions) | fld_cell with its bytes as `(u8)(int)c[0]` in the tests and in the index |

Check: `tools/check_fixes.py staging/fixes/tu_00236970__func_00236970.c staging/fixes/tu_00236970__func_002384D0.c` -> both MATCH.

Parked: func_002391A0, best 97.1% (5 rows, `[regs]`), unchanged after about 900 versions (sweeps included). The old r->cur and its cell are in v0 and
st.e / st.cell in v1 in the original, the other way round in ours. The form with the original's operand order (`cc != st.cell`) is a pure swap;
`tools/regwhatif.py`: the old cell's value must be numbered after st.cell's. The PCode (`--keep`) shows that both are load temps numbered in the
order the statements emit them, and that copies into named locals are propagated away. What was tried and the lead are in the header of
`staging/improved/tu_00236970__func_002391A0.c` (the same C as the parked file, only the header is new).

### Idioms

- `[order]` at the entry: the original tests the parameter register (`bnez a0`) with the copy `daddu s0, a0` in the
  delay slot, ours copies first and tests s0 -> a `const` parameter (`T *const p`) copied into a local before the test:
  MWCC does not propagate copies of a const value. `#pragma opt_propagation off` with the same copy matches too, so where a
  matched function needs that pragma, a const local or parameter is worth a try (func_00236970).
- `[flow]` / `[code]` one `andi rX, rX, 0xFF` missing where a byte loaded in an earlier block (a loop test) is used again
  -> the later read as `(u8)(int)c[0]`; plain `(u8)c[0]`, `& 0xFF`, a u8 local or a u8 inline parameter do not give it
  (func_002384D0).

### Leads for others

- tu_00190780 **func_001909B0 MATCHES** (was 90.5%) when its `fld_cell` is the inline `fld_cell_u8` of
  `staging/fixes/tu_00236970__func_002384D0.c`; func_00190B60 goes from 82.9% to 92.1% (`[regs]`, 6 rows left).
  The cast cannot go into Field.h itself: Field.c's func_0018F0F0 and func_00190220 stop matching, all other users stay.
- Field.c has two functions that need the plain fld_cell and tu_00236970 one that needs the cast; a parked function with a
  loop over cells and one missing `andi` should get the `fld_cell_u8` form first.

### For the next review

- func_002391A0 is the only open function of Part A; a fresh idea is needed, not more spellings of the step.
- `const` on a parameter or local is not in the pragma sweep: a sweep that puts `const` on each pointer parameter / local
  in turn (as `tools/const_tables.py` does for tables) could be worth running over the parked files of class order and regs.

## Part B

**Summary.** tu_00236970: func_002374F0 (0x5A0) **MATCHES** (was 96.9%, fix file).

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_002374F0 | 0x2374F0 | 0x5A0 | 18 (about 1600 versions) | `while (ok)` with the mask table read in the body; the parameter dir copied through its address, `start = *(u32 *)&dir;` |

Check: `tools/check_fixes.py staging/fixes/tu_00236970__func_002374F0.c` -> MATCH.

### Idioms (Part B)

- `[regs]` / `[order]` a parameter kept across a call and a value loaded after it in swapped s-registers (regwhatif: "number the
  parameter after the load") -> copy the parameter through its address, `v = *(u32 *)&param;`, after the load. MWCC folds the
  address away (no stack home) but does not substitute the parameter back in; `v = param` (also const, u32, enum) is
  propagated away. u32, enum, pointer, a one-int struct and `((int *)&param)[0]` all work; plain `*&param` is folded to the copy
  (func_002374F0).
- A loop's hoisted values numbered in the wrong order (a table address, a mask, a widened u16) -> the loop as `while (ok)` with the
  constant table read in the body instead of a local before `if (ok) { while (1) ..`; `#pragma opt_optimizecontrolflow off`
  helping is the sign (func_002374F0).
