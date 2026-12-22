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

## Part C

### Summary

func_0027C110 (tu_0027C110, 0xAA0, 677 insns; parked at 66.8% by study 300 Part C): **MATCH**.
Fix file: `staging/fixes/tu_0027C110__func_0027C110.c`. It needs one `.data` range in the unit's
row (below); it also matches together with Part B's fix file.

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0027C110__func_0027C110.c
MATCH        staging/fixes/tu_0027C110__func_0027C110.c  677/677  marker -1 line, head +75, desc +2 lines
unit tu_0027C110: 86/86 MATCH, data OK; new data items: .data +1
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0027C110__func_0027C110.c staging/fixes/tu_0027C110__func_0027EBA0.c
MATCH / MATCH, unit 87/87 MATCH, data OK
```

| address | size | result | what did it |
| --- | --- | --- | --- |
| 0x27C110 | 0xAA0 | MATCH | no local for the player index, the camera move as an inline with its own vector, the cell inlines with `c += 80`, two int getters in the compares |

More than the item's three forms were compiled (about 20 variants files, most of them grids; the
last eight or so were each aimed at one number of the colouring trace below).

What each residual was:

1. *The load pair of the trig arm* was registers, not order: the two loads are scheduled again
   after colouring. The square was numbered as a temporary; it has to be numbered lower.
2. *The s-registers*: the camera pointer is NOT numbered before the others. The simplify stack
   runs in passes: ps (r2xx) goes in pass 2 while a0 / rep / btn still have 25 neighbours or more
   and go in pass 3. That needs the player index numbered after rep and btn. A declared `j` is
   always numbered before them; `T27_CUR` written at each use is numbered after them.
3. *The square in the two rep arms* (v0 against a0): 26 neighbours against the limit of 25, one
   too many. `c = table + sq * 14; c += 80;` in the cell inline makes one value of two.
4. *The square of the arrows' block*: loaded in the condition, `(sq = ps->f260) == ...`.
5. *Operand order of two `bne`*: the byte through a small inline that returns int.

The enum parameter for all three pad inlines (study 300 had u8 / int / enum) makes each compute
the player record again when the argument is `T27_CUR`.

Tried without effect: declaration order of trig / rep / btn / ps / j (they are numbered in code
order), a copy of a0, const pointer / const data, the board size as a local (any order, any
cast), a cell pointer local, chains of casts on the square (a cast to long adds instructions).
Only as probes: volatile size and square loads (gives a0, wrong place of the `li 1`).

### Method: read the colouring passes, not only the verdict

regwhatif said "the interference graph differs" to the end, although order changes and one
merged value were enough. What named the fix: a scratch script (30 lines, on regwhatif's
`load_model` / `ClassModel` and a `--keep` capture) that runs the simplify loop and prints, per
pass, each value that is stuck (degree >= 25) or pushed, with its degree at that moment, and
takes `N=M` to move value N after M:

```python
W = R.load_model(); m = R.ClassModel(W, DIR + "/capture/000008-after_colorgraph_assignment.json").m
deg, done, p = dict(m._deg0), set(), 0          # pos = {i: i}, moved values: pos[index[N]] = index[M] + .5
scan = sorted(m._act, key=lambda i: pos[i])
while True:
    p += 1; prog = False; left = []
    for i in scan:
        if i in done: continue
        if deg[i] < 25:
            done.add(i); prog = True             # print "push" from pass 2 on
            for j, w in m._nbw[i]:
                if j in deg and j not in done: deg[j] -= w
        else: left.append(i)                     # print "stuck"
    if not prog or not left: break
```

A value that is stuck in pass 1 is coloured among the first and takes the lowest register.

### New idioms (one line each, for the guide)

- `[regs]` a rotation of the s-registers whose first use is one shared index (`int j = CUR;`):
  drop the local, write the global expression at every use, and give every inline it goes to the
  same enum parameter type (each then computes the record address again).
- `[regs]` a value of a table lookup in v0 where the original has a0 / a1 (and the base / product
  temps shifted by one): the value has 25 or 26 neighbours. Write the lookup's second arm as two
  assignments of the returned pointer, `c = T + i * n; c += K;`, not `return T + i * n + K;`.
- `[regs]` several stack vectors after the last declared array, each used by one arm: they are
  the local of one inline that is expanded several times (`t27_look(sq)`), not declared locals.
- `[regs]` the operands of a `bne` / `beq` between a loaded word and a loaded byte swapped, no
  source order moves it: read the byte through an inline that returns int.
- `[regs]` a compare's loaded operand used again in the guarded block: assign it in the condition.

### Applying it (real-build lane)

1. `config/units.csv`, tu_0027C110: add the `.data` range 0x36C9B0-0x36C9F0 (the template of
   `tbl`) - the `.rodata` range stays.
2. `tools/check_fixes.py --apply staging/fixes/tu_0027C110__func_0027C110.c` (with Part B's file in
   the same call or after it; T27E is in both heads, the tool leaves the second out).
3. The function stays global (func_0027FCE0, func_00285670, tu_00329680 call it).

The parked `nonmatching/tu_0027C110/func_0027C110.c` goes with the apply. The other parked files of
the unit: `tools/check_parked.sh nonmatching/tu_0027C110` afterwards (T27E, t27_padbtn).

### Remaining in the unit, next

func_0027CBB0 also uses D_005C1310; func_00285940 and func_0027FCE0 (matched) could share t27_look's
form. The `c += 80` cell inline is worth one run on the parked func_00280520 / func_00280960 /
func_00288190 where a square sits in v0.

### For the next review

- The pass trace above should become an option of `tools/regwhatif.py` (`--passes`, with `N=M`
  moves): its verdict stops at "the graph differs" and does not show a value one neighbour over
  the limit. Real-build lane, `tools/` is its path.
- Item 295 Part D's list of waiting fix files gets this one, with its `.data` range.
