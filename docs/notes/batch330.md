# Batch 330 (harness-only study): fast lane, 25 parked functions in 12 units

## Part A - StateShop: func_002E18F0, func_002E3720 (both MATCH)

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_002E18F0 | 0x2F0 | MATCH (was 92.0%) | the big table D_00378680 read as a member of a `const` struct object; a plain `for`; the level in a local |
| func_002E3720 | 0x320 | MATCH (was 88.4%) | the same object and `for`; the list's id in the variable that held the price before, assigned a second time on one path |

Fix files: `staging/fixes/StateShop__func_002E18F0.c`, `staging/fixes/StateShop__func_002E3720.c`. **Both need one line in
`config/symbol_addrs.txt`**: `// ld: D_00378680_CT = 0x378680;` (until it is there `check_fixes.py` warns about the undefined symbol; the compared
code masks the address, so the build is the check of that line). Both stay global. No data range.

Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/StateShop__func_002E3720.c staging/fixes/StateShop__func_002E18F0.c`
-> 2 MATCH, unit 41/41, only that warning.

### Idioms

- `[regs]` / `[order]` a loop's preheader loads a table value once (`lbu a3`), yet the same byte is read again through a hoisted address inside the
  loop (`lbu 0(t0)`); ours has the preheader in another order -> the table is a `const` struct **object**: `extern const Tbl T;` and `T.r[id].f0` written
  in the loop. A cast of an array (`((const Tbl *)D_X)->r[id]`) gives the order but another numbering; a `const u8 D_X[]` read through a cast gives nothing.
- `[regs]` a value kept across a loop in another t-register -> `(int)id > e2` with the cast although `id` is an int (func_002E18F0: 87.7% without it).
- `[regs]` two bytes compared twice (`<`, then `==`) in swapped registers -> the left one in a local set just before the first compare.
- `[regs]` a loop-local loaded value (`e2 = a[k - 1]`) takes a high t-register between the counter and the pointer IVs, ours a low one; `regwhatif.py`
  says "number rN anywhere after rA and before rB" with A = the last IV and B = the counter -> two conditions together: (1) the variable has an earlier
  use before the counter's first one (reuse the price's variable), (2) it is assigned twice in the loop, once on one path only (`v = a[k - 1];` again at
  the end of the inner `if`; the two loads are merged). A variable with one definition is always replaced by the load's own register: types, `const`,
  casts, dead assignments, 13 loop forms and 57 pragmas changed nothing (88.9%).
  A test whether this is the cause: a second definition under a real test (`if (k < 0) v = 0;`) - all registers right, only the test's instructions extra.

### Leads for others

- The table D_00378680 is const in the game. `extern const u8 D_00378680[]` in types.h with `const u8 *` for the pointers set from it: all 22 units
  that use it compile with the same result (checked in scratch copies). Not needed for the fix files.
- Parked functions that read this table through a cast and have a loop should be tried with the const struct object: StateShop func_002DF380
  (Part B), SceneCharaSel func_002AABA0, SceneStageSel func_002B5960, StatePostBattle func_0022BEA0, StatePreBattle func_00231C50, tu_001A1EB0
  func_001A3FA0 / func_001A63F0. `const u8 []` alone leaves the scores of all seven the same. The same goes for any other `.rodata` table read through a cast.

### For the next review

- `config/symbol_addrs.txt` needs the line above before `check_fixes.py --apply` of the two files.

## Part B - StateShop: func_002DF380, func_002DF5C0

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_002DF380 | 0x240 | MATCH (was 69.9%) | the slot written out as `D.item[p][j][i]` at every use, the table through T8 / T32, the level read before the kind |

Fix file: `staging/fixes/StateShop__func_002DF380.c` (no edit outside the function; stays global).
Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/StateShop__func_002DF380.c`.

The lead "D_00378680 as a const struct object" was wrong for this function: the object gives two more instructions
(the member offset folded into a second `lui` / `addiu` pair); the plain cast of the non-const array is right.
