# Batch 306 - harness-only study: three parked functions that are close

## Part A

### Summary

func_0025F040 (tu_0025CDA0, 0xE70, 921 insns; parked at 99.8% by study 302 Part E): **MATCH**.
Fix file: `staging/fixes/tu_0025CDA0__func_0025F040.c`. It needs **two edits outside the
function**, so the plain `check_fixes.py` run says 98.3% until the first one is made.

Checks (live `include/`; the first against a copy of the live unit with edit 1 made):

```
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b306/tu_0025CDA0.c staging/fixes/tu_0025CDA0__func_0025F040.c
MATCH        staging/fixes/tu_0025CDA0__func_0025F040.c  921/921  marker -1 line, head +19, desc +1 line
unit tu_0025CDA0: 19/19 MATCH, data OK; new data items: .rodata +2
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0025CDA0__func_0025F040.c
diff  98.3%  staging/fixes/tu_0025CDA0__func_0025F040.c  16 bad, orig 921 comp 923
```

| address | size | forms | result | what did it |
| --- | --- | --- | --- | --- |
| 0x25F040 | 0xE70 | 3 (pointer to the flag; pragma sweep; `const` table) | MATCH | `extern const u8 D_00378000[];` + `s->f45 = 1; if (D_00378000[ch])` |

- The item's two leads gave nothing: the pointer to the flag 97.8%; the pragma sweep (57 pragmas
  each on off_stmt, on the store-first form and on the pointer form) no MATCH, best 98.4%.
- What named the form: the store-first version (98.3%, known since study 302) already had the
  original's registers in the block; only the `sb` stood in front of the `lbu` with a `nop` in
  the branch's delay slot. So the miss was the alias rule, not the numbering: with a `const`
  table the load may pass the byte store.
- `#pragma opt_rebuildconditionals off` stays needed (without it 99.9%, the `daddiu 0x3E`).

### Applying it (real-build lane)

1. `src/tu_0025CDA0.c`: `extern u8 D_00378000[];` -> `extern const u8 D_00378000[];` (the only
   declaration in `src/` / `include/`; the other user, func_0025E8B0, still matches).
2. `config/units.csv`, tu_0025CDA0: `.rodata` 0x38BBE0-0x38BC00 -> 0x38BBE0-0x38BC40 (the jump
   tables 0x38BC00 and 0x38BC20; `tools/rodata_range.py tu_0025CDA0 --also func_0025F040`).
3. `tools/check_fixes.py --apply staging/fixes/tu_0025CDA0__func_0025F040.c` after edit 1.

The function stays global (func_001FA370 of SecretsScene.c calls it).

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[code]` two nops more, a constant byte store in front of a table load whose branch has a `nop`
  in the delay slot (the original: the store in the delay slot): declare the `.rodata` table
  `const` and write the store first, `s->f = 1; if (TBL[i])`. This closes the open idiom "a comma
  condition costs a stack slot" (batch 287 / study 302): the comma was never in the source.

### Remaining in the unit

Parked: func_0025D030, func_0025D480, func_0025ED70, func_0025FFA0.

### For the next review

- The unit's other per-character tables (D_00377F90, D_00378020, D_00378040) are `.rodata` too and
  declared without `const`; not tested here. Worth one run where a parked function's diff shows a
  store in front of a table load - not as a sweep.
- `docs/guide/idioms.md` still calls the comma condition open; the apply part should change it.
