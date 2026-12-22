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

## Part B

### Summary

func_0027EBA0 (tu_0027C110, 0xBE0, 759 insns; parked at 93.5% by study 300 Part D): **MATCH**.
Fix file: `staging/fixes/tu_0027C110__func_0027EBA0.c`. Nothing outside the function changes.

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0027C110__func_0027EBA0.c
MATCH        staging/fixes/tu_0027C110__func_0027EBA0.c  759/759  marker -1 line, head +45, desc +2 lines
unit tu_0027C110: 86/86 MATCH, data OK
```

| address | size | result | what did it |
| --- | --- | --- | --- |
| 0x27EBA0 | 0xBE0 | MATCH | the path read / written through two inlines that take `D_005BE12A[0]` itself; the board size through the block; no local for the player's block |

More than the item's three forms were compiled (about 20 variants files, most of them grids):
the score passed 94% only after the stages had shown the rule below.

The three residuals and what each one was:

1. *The pop's path store* (both arms). The stages (`before_scheduling` / `after_scheduling`)
   gave the source order from the original's: load of the counter, record address, 0x50, `+ 1`,
   store of the counter, path store. A probe with a volatile load, `x = D; path[n] = 0x50;
   D = x + 1;`, put the block in the original's order (97.2%). The plain form is
   `t27_ps(j, D_005BE12A[0], 0x50); D_005BE12A[0]++;` with `t27_ps` an inline that writes
   through the record pointer.
2. *The board size above the two stores in step 2*: the known alias rule ("Rule 2"):
   `int z = *(u8 *)(D_005BE140 + 0x313F);` as one local, set before the square `m` (after it,
   a0 / a1 are swapped). Study 300 had tried the block form inside the `t27_cells` calls, twice:
   the address is then shared and kept in a register (78%).
3. *s0 / s1 and the a1 / a2 of the second arm*: neither value was a local in the source. A
   value the optimiser shares itself (a common subexpression) got another number than the same
   value in a local: `t27_gb(j)` (an inline returning the pointer) at each use instead of
   `u8 *gb`, and `D_005BE12A[0]` as the argument of both inlines instead of `int n`.

Tried without effect: volatile counter / square / size, sized externs for the three objects, the
declaration order of i / k, a second variable for step 2's square, gb assigned twice or in two
arms, aggregates for gb and n (one sign extension each), the pragma sweep (57) at 97.2%.

### New idioms (one line each, for the guide)

- `[regs]` two callee-saved registers (or a1 / a2) swapped, regwhatif says "swap the numbers of rA
  and rB" with one of them a single-definition local: declaration order cannot move it - drop the
  local and write the expression (or an inline that returns it) at every use, so the optimiser
  makes the shared value.
- `[order]` `x++` of a global index beside a store of an array element it indexed, the index
  reloaded for the `++`: a getter and a setter inline that both take the global as the argument,
  `k = get(j, D[0]); ... set(j, D[0], v); D[0]++;` - with `int n = D[0];` the counter's store
  lands before the element's address.
- `[order]` a size byte read through the block's byte offset (Rule 2) that then adds a `la`: read
  it ONCE into a local, before the other value the block needs, and pass the local to both calls.
- Method: when an order miss resists the spellings, write down the original's order, find which
  source order gives it in `before_scheduling` with a volatile probe, then look for the plain form.
  Score the block alone (`difflib` on the mnemonics of the block, registers dropped): the
  function's score did not show which form was nearest.

### Applying it (real-build lane)

`tools/check_fixes.py --apply staging/fixes/tu_0027C110__func_0027EBA0.c`; no data range, no linkage
change (global: func_00285E50 calls it). The parked `nonmatching/tu_0027C110/func_0027C110.c`
defines `T27E` too: after the apply run `tools/check_parked.sh nonmatching/tu_0027C110` and drop the
line there if it clashes. The fix file declares `int func_0027DF30(int j);` (asm).

### Remaining in the unit, next

func_0027DF30 (0xC70, never tried) is the caller's other half: its asm pushes and pops the same path
(`D--; path[D] = k` and `path[D] = 0x50; D++`), so t27_pg / t27_ps are its forms. func_00280520
(95.5%, "the board-size byte loaded twice") is worth one run with the size read once through the
block.

### For the next review

- Part C (func_0027C110, "the camera block pointer is numbered last") is a numbering miss too: try
  the first idiom above first - drop the locals that hold a shared address.
