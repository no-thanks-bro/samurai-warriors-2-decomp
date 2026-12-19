# Batch 288 — study: the register leads of `tools/regwhatif.py`

## Part A

### Summary

The first nine of batch 277's 26 "renumber" leads: 00278FD0, 001EB700, 001A7580, 00327EA0,
003372D0, 0034AB30, 001A6FD0, 00348540 and 002C2AA0 (batch 277's 13th, named by the item; so
**Part B starts with func_00351000**, the 9th of batch 277's list, then 003355B0 ...).

- **4 matched** (fix files, 0x20B0 bytes): func_00278FD0 (tu_00278E50, 0x1470), func_00327EA0
  (tu_00327170, 0x500), func_00348540 (tu_00348540, 0x3A0), func_002C2AA0 (tu_002C2160, 0x3A0).
- 1 better, not matched: func_0034AB30 (staging tu_0034A6A0) 97.9% -> **99.4%**: every register
  right now, one pair of instructions in the other order (regwhatif: "not a colouring
  question"); its parked file has the new version as `best`.
- 4 not matched: func_001EB700, func_001A6FD0, func_003372D0 (no change), func_001A7580 (not
  tried: func_001A6FD0's sibling, same verdict, its forms failed - common cause).
- Every match took **one** form (one `--variants` sweep). Tool calls: about 70.

### Per function

| function | unit | size | regwhatif verdict | forms (versions) | result |
|---|---|---:|---|---|---|
| func_00278FD0 | tu_00278E50 | 0x1470 | constant 2 (r204) after the reloaded index (r210) | 1 (9) | **MATCH** - version `reid` |
| func_001EB700 | StateConfig | 0x464 | F6's lui (r194) after F5's (r195) | 3 (64) | 98.6%, no change |
| func_001A7580 | tu_001A1EB0 | 0x400 | dest address (r73) before the byte load | 0 | not tried (sibling of 001A6FD0) |
| func_00327EA0 | tu_00327170 | 0x500 | constant 5 (r211) after the reloaded index (r212) | 1 (5) | **MATCH** - version `ir` |
| func_003372D0 | tu_00332E20 | 0x414 | FPR: the first length (r34) after the fabs result (r46) | 2 (14) | 98.1%, no change |
| func_0034AB30 | staging tu_0034A6A0 | 0x548 | matrix (r174) after &v (r175) | 3 (33) + pragma sweep (58) | **99.4%** (was 97.9%), order left |
| func_001A6FD0 | tu_001A1EB0 | 0x2D0 | dest address (r74) before the byte load (r73) | 3 (24) | 97.8%, no change |
| func_00348540 | tu_00348540 | 0x3A0 | &t (r110) after the hoisted 0xF4 (r115) | 1 (16) | **MATCH** - version `r_o_r` |
| func_002C2AA0 | tu_002C2160 | 0x3A0 | swap ti (r74) / the B00 call result (r76) | 1 (8) | **MATCH** - all 8 versions |

### What made each match (one line each, for `docs/guide/index.md`, `[regs]`)

- *A constant stored through a reloaded index has the other register of the two* (the constant
  numbered before the index load; an assignment numbers its right side first) -> load the index
  into a variable that **already has a definition**, then store: `id = T278_TBL->st[k].last;
  G278->r2150[id].f8 = 2;` (func_00278FD0; `id` is the loop body's first read of the same
  field). The second definition keeps the load in its own statement, before the constant. A new
  single-definition local (`int j2 = ...`), a `(u8)` cast, store inlines: no change.
- *The same, with a loop counter at hand* -> the index into the **reused counter** for the first
  store only: `i = T327_SB.cur; GC->pl[i].f04 = 5; GC->pl[T327_SB.cur].f15 = ...;`
  (func_00327EA0; `i` for both stores or a block-local `j` gave no change).
- *A hoisted loop invariant (a divisor constant) numbered after `&local`* -> compute its
  expression in its own statement into a variable with **two definitions** (`u32 r` that also
  holds the loop's earlier roll): `r = rand() % 0xFFFF; e->d.x = K * r; ... r = rand() % 0xF4;
  vu0ScaleVector(&t, &e->d, 4.5f * r);` (func_00348540). With one definition, r is substituted
  back into the argument (the 0xF4 roll in its own statement was tried before: no change).
- *Two s-registers swapped: a pointer call result and an intermediate call result that is passed
  straight into the next call* -> **name the intermediate result**: `u64 g; ... g =
  func_00104B00(img, 0x1D00, k); p = func_00105980(func_00107000(g, func_00104E20(...)), 0);`
  (func_002C2AA0; a named local passed straight to a call ranks among the declared locals,
  batch 102's "copied local"; every declaration place of g matched).
- (partial) *A stack address `&v` argument of a vu0 inline in a loop, the hoisted pair in swapped
  registers* -> `&v` through a **reused** pointer variable assigned in the for-init: `for (k = 0,
  q = &v; k < 4; k++) vu0ApplyMatrix(q, ...)` (`q` is the packet cursor used later): registers
  right, the schedule of `lw D_0039C4C0` / `addiu &v` left (func_0034AB30, 99.4%).

The common rule: regwhatif's "number X after Y" becomes statement order **once the value lives
in a variable that is not forward-substituted** - a second definition, a reused variable (later
web), or a named local passed straight to a call. Single-definition locals, inline parameters
and pointer locals are substituted and never moved the numbering (all the failures below).

### Fix files and their checks (study mode: checked here, not by the commit script)

Each is the parked file's shared head plus the matching version as `//== fix` (header comment
first). Checked against the live `include/` right before the commit, and with
`tools/apply_variant.py` on a scratch copy of the unit followed by `--data` (no `LABELS:`, no
`DIFF`):

| fix file | command (`tools/dk.sh python3 tools/mwcc_try.py ...`) | result | `--data` on the unit copy |
|---|---|---|---|
| `staging/fixes/tu_00278E50__func_00278FD0.c` | `src/tu_00278E50.c --variants staging/fixes/tu_00278E50__func_00278FD0.c` | `fix MATCH 0 bad comp 1306 100.0%` | MATCH; 6 .rodata items OK, layout OK from 0x38c150 |
| `staging/fixes/tu_00327170__func_00327EA0.c` | `src/tu_00327170.c --variants staging/fixes/tu_00327170__func_00327EA0.c` | `fix MATCH 0 bad comp 319 100.0%` | MATCH, nothing else printed |
| `staging/fixes/tu_00348540__func_00348540.c` | `src/tu_00348540.c --variants staging/fixes/tu_00348540__func_00348540.c` | `fix MATCH 0 bad comp 229 100.0%` | MATCH, nothing else printed |
| `staging/fixes/tu_002C2160__func_002C2AA0.c` | `src/tu_002C2160.c --variants staging/fixes/tu_002C2160__func_002C2AA0.c` | `fix MATCH 0 bad comp 231 100.0%` | MATCH; layout .rodata OK (7 items) |

To apply (real-build lane): `tools/apply_variant.py src/<Unit>.c staging/fixes/<file>.c fix`, then
`--data`, delete the parked file `nonmatching/<Unit>/func_X.c`. **func_00278FD0 has three jump
tables**: its unit's row `tu_00278E50,c,0x278E50-0x27B5C0,0x38C260-0x38C320,,` needs its
`.rodata` range to start at **0x38C150** (tables 0x38C150 / 0x38C1C0 / 0x38C220, the parked
file's header) - check with `tools/rodata_range.py tu_00278E50`. The other three own no tables.

### Not matched: the leads (one line each, meant for the parked files' headers)

`tools/commit_batch.sh study` refuses `nonmatching/` paths, so these lines are **not** in the four
parked files under `nonmatching/` (written and taken out again); a real-build item can paste
them under each header's first line:

- `nonmatching/StateConfig/func_001EB700.c`: "Batch 288 (regwhatif: renumber - F6's lui r194
  after F5's r195; 3 forms, 64 versions, none better): macro expansion numbers the two luis in
  the order of the stores, and no form put F6's store first with F5's first in the source
  (stores volatile or not, values pinned by volatile reads or held in locals, store inlines)."
- `nonmatching/tu_001A1EB0/func_001A6FD0.c`: "Batch 288 (regwhatif: renumber - the dest address
  b + i (r74) before the byte load (r73); 3 forms, 24 versions, none better): codegen numbers an
  assignment's right side first; tried copy / store inlines with the dest argument last, a dest
  pointer local before / after p, the dest pointer reused in loops 2 / 3 (45-64%), the dest
  through the reused d (75%) or p (93%)."
- `nonmatching/tu_001A1EB0/func_001A7580.c`: "Batch 288: regwhatif says renumber - the dest
  address (r73) before the byte load (r71 / r72), the class of func_001A6FD0; not tried (its
  sibling's three forms failed alike)."
- `nonmatching/tu_00332E20/func_003372D0.c`: "Batch 288 (regwhatif: renumber - the first
  length's FPR web r34 = t33_small's x after the fabs result r46; 2 forms, 14 versions, nothing
  moved): a local for the fabs inside the inline, a copy of x, the fabs as the inline's
  argument, a ternary / no inline, a fabs local with two definitions (both tests)."

Details behind the leads:

- **func_001EB700**: in the capture the stores are `sb rX, D_004E18F6` / `sb rY, D_004E18F5` at
  codegen; macro expansion adds one `lui` per store, numbered in store order (r194, r195). The
  original needs F5's lui first, i.e. F5's store first in the IR and the scheduler putting F6's
  store first; with F5 first in the source (volatile or plain casts, either value pinned) the
  stores stayed in source order in all 56 versions. Open.
- **func_001A6FD0 / func_001A7580**: at codegen the loop body is `la GS; addu (GS + i); lbu;
  addu (i + b); sb` - right side first; the remainder of the unrolled loop is this body. Inline
  argument orders change nothing (substituted parameters); a non-substituted dest pointer
  changes the other loops or the main loop's strength reduction. Same as batch 165's verdict.
- **func_003372D0**: the FPR web of the first length is represented by t33_small's parameter x
  (r34; the inline's parameters are numbered before its nested fabs_bits' locals r46 / r47);
  without the inline the length web still holds fabs_bits' own parameter. No statement-level
  change moves it.
- **func_0034AB30**: see its parked file (`best` 99.4%; the old version is `b278`).

### Tools (scratch, described here; not in `tools/`)

- `scratch_b288/mk.py PARKED.c VERSION SPEC.py OUT.c` - a `tools/gen_variants.py` template from
  one version of a parked variants file (`-` = a standalone parked file, compiled against
  itself): SPEC.py holds `subs` (exact text -> `@{PART}`), `parts` (gen_variants parts) and an
  optional `prelude` (inlines / types put above the `//@` tag). Then `gen_variants.py OUT.c
  PART='*'` and `mwcc_try.py <unit> --variants`. One call makes a sweep of a parked function.
- `scratch_b288/mkfix.py VARIANTS.c VERSION OUT.c "comment"` - a fix file (comment, shared head,
  the version as `//== fix`).
  Worth a real tool (`tools/parked_sweep.py`?): every renumber lead is "take the parked best,
  swap one statement for 3-8 spellings".

### For the next review

- 4 fix files are ready for a real-build item (`staging/fixes/`, table above); func_00278FD0
  needs its unit's `.rodata` row widened to 0x38C150.
- The four header lines above could not go into `nonmatching/` in study mode; a real-build item
  can paste them, or `tools/commit_batch.sh study` could accept parked-file paths.
- The leads that matched were all "the value must be numbered later / earlier" where one
  statement could carry it; the misses were values the codegen or macro expansion creates
  (luis, an assignment's right side, an inline's parameter). Part B / C: try the non-substituted
  variable forms first (a second definition, a reused counter, a named call argument).

## Part B

### Summary

The next nine of batch 277's 26 "renumber" leads (list positions 9-12 and 14-18): 00351000,
003355B0, 00152B30, 00205150, 001BFC90, 001A3FA0, 001E3290, 00335220, 0028A820.
`tools/regwhatif.py` was run again on all eight parked files (live tree): every one still says
"renumber" (`scratch_b288/rw_func_*.txt`).

- **6 matched** (fix files, 0x1E04 bytes): func_00351000 (tu_0034D1E0, 0xC30), func_003355B0
  (tu_00332E20, 0x280), func_00152B30 (tu_00151020, 0x270), func_00205150 (tu_00204B00, 0x7E0),
  func_001BFC90 (tu_001BF8E0, 0x3C4), func_0028A820 (tu_00289F90, 0x140).
- 2 not matched (three forms each, no change): func_001A3FA0 (tu_001A1EB0), func_001E3290
  (tu_001E2F60); their header lines are in the list below (both parked files are under
  `nonmatching/`).
- **func_00335220 was already matched** (study 286's fix, applied by batch 261 Part A; no parked
  file left), so Part B had eight functions. The item's ninth slot is that one, not a function of
  Part C's list (Part C is still positions 19-26: 003283A0 ... 00335830).
- Forms: 4 of the 6 matches took one form (one sweep), 00205150 two, 00152B30 three plus the
  pragma sweep. Tool calls: about 60.

### Per function

| function | unit | size | regwhatif verdict | forms (versions) | result |
|---|---|---:|---|---|---|
| func_00351000 | tu_0034D1E0 | 0xC30 | B00 call result r199 after ti r49 (before r84) | 1 (24) | **MATCH** - version `ati_g1_e0` |
| func_003355B0 | tu_00332E20 | 0x280 | FPR: len r34 after the fabs result r36 | 3 (8 + 8 + 6) | **MATCH** - version `C_a_n_c_w` (form 3) |
| func_00152B30 | tu_00151020 | 0x270 | FPR: the f9C load r39 before the cvt r37 / r38 (+ an operand order) | 3 (30 + 15 + 24) + pragma sweep (58) | **MATCH** - `y2_x0` + `opt_arithtransformation off` |
| func_00205150 | tu_00204B00 | 0x7E0 | FPR: the 0.0 r43 after lim r32, before the 0.5 r37 | 2 (40 + 24) | **MATCH** - version `lim_top_z` |
| func_001BFC90 | tu_001BF8E0 | 0x3C4 | swap pos r37 / g r39 | 1 (24) | **MATCH** - declaration order f, g, k, pos |
| func_001A3FA0 | tu_001A1EB0 | 0x2B0 | row r48 after r38, before the TBL base r46 | 3 (16 + 10 + 6) | 95.3%, no change |
| func_001E3290 | tu_001E2F60 | 0x2F0 | &t r126 after r113, before the i*16 temp r123 | 3 (8 + 4 + 5) | 94.7%, no change |
| func_00335220 | tu_00332E20 | 0x150 | - | 0 | already matched (batch 261) |
| func_0028A820 | tu_00289F90 | 0x140 | ord[1] load r61 before j's money r60 | 1 (6) | **MATCH** - version `k5` |

### What made each match (one line each, for `docs/guide/index.md`, `[regs]`)

- *A call result passed straight into the next call, numbered as a temporary* -> **name it**
  (`u64 g;` declared after the local it must follow): `g = func_00104B00(img, 0x1D00, 1); tex =
  func_00107000(g, func_00104E20(img, 0x3FFC, 1));` (func_00351000; Part A's func_002C2AA0 form
  again; `g = ...` inside the argument list gives no change, declared before ti fails).
- *The result of an inline nested in another inline (fabs_bits inside the test inline) numbered
  after a top-level inline's value* -> **write the nested asm as a statement into a declared
  local**: a macro `T33_FABS(ab, len)` (the same five instructions as `fabs_bits`, `"=f"(ab) :
  "f"(len)`) and the test as an inline on the local, `if (t33_w(ab))` (func_003355B0). Nested
  inlines are expanded after all top-level ones, so their values are numbered late; a wrapper
  inline around `vu0Distance` / `fabs_bits` becomes a **call** (inline depth); the plain test
  `!(0.0001f <= ab)` loses the materialised `li 1 / 0; xori` ([flow]). Same class as Part A's
  func_003372D0 (see "For the next review").
- *Int -> float times float field: the field's FPR one off* -> a two-definition local holding
  the **field first**, `y = eo->f9C; y = eo->f8C * y;` (batch 84's x form, now for y), and *a
  two-definition local put first in a commutative `mul.s` where the original keeps it second*
  -> **`#pragma opt_arithtransformation off`** around the function (found by the pragma sweep;
  also seen in SceneCharaSel.c) (func_00152B30).
- *A hoisted loop-invariant float constant numbered after the inline values of the body* -> a
  **declared local assigned the constant as the first statement of the loop body** and used
  everywhere the constant is (the loop test and the asm clamp's operand): `zero = 0.0f; if (zero
  < *fp)` ... `t204_clamp(col, zero, lim)` (func_00205150). It is hoisted to the preheader after
  the guard like the other constants; assigned before the loop or in the for-init, its `mtc1`
  lands before the guard ([order], 96.2%); with the clamp's literal 0.0f nothing changes.
- *A plain swap verdict between two multi-definition locals* -> **swap their declarations**
  (func_001BFC90: `u32 f; u32 g; int k; QVec *pos;`). Batch 198's 720-order sweep predated the
  local g, so g was never put before pos - re-run a declaration sweep after adding a local.
- *Two loads of one comparison in swapped registers (the left one must be numbered later)* ->
  **the right side's load into a reused local first**: `top = T28A_GAME->pl[ord[1]].money; if
  (T28A_GAME->pl[j].money < top * 3 / 2)` (func_0028A820; `top` already held the first money;
  `top = ord[1]` as the index matches too; a new single-definition local is substituted, no change).

The rule of Part A holds: each match put the value into a variable the compiler does not
forward-substitute (a second definition, a named call argument, an asm output, a loop-body
assignment of a constant used as an asm operand) or reordered declarations of such variables.

### Fix files and their checks (study mode: checked here, not by the commit script)

Each is a variants file against the live unit (`//== fix`, header comment first). Checked against
the live `include/` right before the commit, and with `tools/apply_variant.py` on a scratch copy
of the unit followed by `--data` (every function of the copy MATCH, exit 0, no `DIFF` / `LABELS` /
`GAP`):

| fix file | command (`tools/dk.sh python3 tools/mwcc_try.py ...`) | result | `--data` on the unit copy |
|---|---|---|---|
| `staging/fixes/tu_0034D1E0__func_00351000.c` | `src/tu_0034D1E0.c --variants staging/fixes/tu_0034D1E0__func_00351000.c` | `fix MATCH 0 bad comp 779 100.0%` | 23 functions MATCH, data OK |
| `staging/fixes/tu_00332E20__func_003355B0.c` | `src/tu_00332E20.c --variants staging/fixes/tu_00332E20__func_003355B0.c` | `fix MATCH 0 bad comp 160 100.0%` | 61 functions MATCH |
| `staging/fixes/tu_00151020__func_00152B30.c` | `src/tu_00151020.c --variants staging/fixes/tu_00151020__func_00152B30.c` | `fix MATCH 0 bad comp 153 100.0%` | 61 functions MATCH, data OK |
| `staging/fixes/tu_00204B00__func_00205150.c` | `src/tu_00204B00.c --variants staging/fixes/tu_00204B00__func_00205150.c` | `fix MATCH 0 bad comp 503 100.0%` | 33 functions MATCH, data OK |
| `staging/fixes/tu_001BF8E0__func_001BFC90.c` | `src/tu_001BF8E0.c --variants staging/fixes/tu_001BF8E0__func_001BFC90.c` | `fix MATCH 0 bad comp 241 100.0%` | 22 functions MATCH, data OK |
| `staging/fixes/tu_00289F90__func_0028A820.c` | `src/tu_00289F90.c --variants staging/fixes/tu_00289F90__func_0028A820.c` | `fix MATCH 0 bad comp 78 100.0%` | 14 functions MATCH, layout .rodata OK |

To apply (real-build lane): `tools/apply_variant.py src/<Unit>.c staging/fixes/<file>.c fix`, then
`--data`, delete the parked file `nonmatching/<Unit>/func_X.c`. Points to watch:

- **func_00152B30**: its parked file was standalone (`#include "common.h"`, a copy of the unit's
  types); the fix file's head is only the `//@` tag (the unit has every type). The function is
  wrapped in `#pragma push` / `#pragma opt_arithtransformation off` / `#pragma pop` (in the
  version text, so `apply_variant.py` writes it).
- **func_003355B0**: the head adds two unit-private helpers above the tag, `t33_w` (inline) and
  `T33_FABS` (macro); the parked file's own `t33_z` inline is dropped (unused now).
- **func_00205150**: as in the parked file, the block between `//== fix` and the function (the
  T204Gnd type, the inlines, the T204_SHADOW macro) goes to file scope with it.
- None of the six owns a jump table or new `.rodata`; no `config/units.csv` change.

### Header lines for the real-build lane

`tools/commit_batch.sh study` does not take `nonmatching/` paths; the real-build lane pastes each
line under the first line of the parked file's header:

- `nonmatching/tu_001A1EB0/func_001A3FA0.c`: " * Batch 288 (tools/regwhatif.py: renumber - row's
  value r48 after find3's result r38 and before the TBL base la r46, or the base after row; 3
  forms, 32 versions, none better): the single-definition row is copy-propagated into its
  codegen temp, which the base's la always precedes; tried a dead first definition of row, the
  second use as TBL->stg[s] (CSE: 57-71%), nine spellings of the row address (same or [order]),
  the row statement after / inside the open_r test or through a block-local copy (78-95%)."
- `nonmatching/tu_001E2F60/func_001E3290.c`: " * Batch 288 (tools/regwhatif.py: renumber - &t
  (hoisted la, r126) after &a r113 and before the loop body's i*16 temp r123; 3 forms, 17
  versions, none better): codegen emits v's sll before the call's &t (the complex argument
  first); tried &t through a pointer at the body top (no change), in the for-init or before the
  loop (87%: the la before the guard), the first vu0SubVector as an asm macro with the operands in
  order, &o->f10[i] passed directly with v assigned after it or not at all (no change)."

Details behind the two misses:

- **func_001A3FA0**: at codegen `row = TBL->stg[s]` is `sll / subu / sll` (r43-r45), `la TBL`
  (r46), `addu` (r47), `addiu 0x1400` (r48), `dmove row(r33), r48`; before allocation r33 is
  replaced by r48. The model wants row's node among the frontend values after the inline values
  (r39-r42: find3's i, its CSE of row[i], the body's CSE temps). A frontend CSE of the row
  expression would be numbered there, but the second occurrence is after the switch and the CSE
  does not cross it. Open.
- **func_001E3290**: at codegen the body is `v = &o->f10[i]` (sll r123, lw, addu, dmove v),
  then the SubVector arguments left to right (&t r126, v, &a r127). With v as the argument
  expression the complex argument is still evaluated first. Open.

### Tools (scratch, described here; not in `tools/`)

- `scratch_b288/mk.py` / `mkfix.py` (Part A) did every sweep and fix file of Part B.
- `scratch_b288/pick.py OUT.c PRAGMA FILE:VERSION ...` - one variants file from named versions
  of several variants files, each also wrapped in `#pragma push` / `PRAGMA off` / `pop` (used to
  test one pragma on earlier versions: func_00152B30's `opt_arithtransformation off` matches with
  the y form alone, not with the old version).
- `regwhatif.py --keep DIR` plus a grep of `capture/000001-codegen_entry.pcode.txt` for the named
  virtuals told what each one is (a declared local, an inline value, a frontend CSE temp, a
  codegen temp) - worth a line in the guide: the numbering ranges were declared locals, then
  inline values (top-level expansions in code order, nested ones after), then frontend CSE /
  constant temps, then codegen temps in code order.

### For the next review

- 6 fix files are ready for a real-build item (table above), none needs a `units.csv` change.
- The two header lines above go into the parked files under `nonmatching/`.
- **func_003372D0** (Part A, not matched, same verdict class as func_003355B0: a length's FPR web
  must be numbered after the fabs result) - the `T33_FABS` statement form is untried there and
  is a likely match (same unit tu_00332E20; Part A used two forms, so one is left).
- **func_0028A960** (tu_00289F90, parked by batch 228 with "the same residue" as func_0028A820):
  the reused-`top` form is worth one run.
- `#pragma opt_arithtransformation off` decided a commutative operand order of a
  two-definition local (func_00152B30): the pragma sweep is worth its 1 s on every [regs]
  leftover of one or two instructions.

## Part C

### Summary

First the two leads of Part B (one run each), then the last eight of batch 277's 26 "renumber"
leads (003283A0, 0024F6B0, 00236C40, 00343800, 001A1CA0, 00159190, 00194F50, 00335830), then the
seven "order only" ones (002970C0, 0030A990, 00343710 - operands; 00156AF0, 00346AF0, 0019C3F0,
0020D840 - instructions). `tools/regwhatif.py` was run again on all fifteen parked files (live
tree, `scratch_b288/rw_func_*.txt`): the verdicts are batch 277's.

- **11 matched** (fix files, 0x18C0 bytes): func_003372D0 (tu_00332E20, 0x420), func_0028A960
  (tu_00289F90, 0x150), func_003283A0 (tu_00327170, 0x2D0), func_0024F6B0 (tu_0024EDC0, 0x110),
  func_00236C40 (tu_00236970, 0xD0), func_00159190 (tu_00151020, 0x1B0), func_00335830
  (tu_00332E20, 0x80), func_002970C0 (PartsSugo6, 0x750), func_00343710 (RelayCamera, 0xF0),
  func_00346AF0 (tu_00346AD0, 0x3E0), func_0020D840 (tu_0020A1F0, 0x50).
- 2 better, not matched: func_00343800 (RelayCamera) 92.1% -> **99.0%**, func_001A1CA0
  (tu_001A1CA0) 92.0% -> **93.1%** (the versions are below; both parked files are under
  `nonmatching/`, so they are not in the files).
- 4 not matched, no change (three forms each): func_00194F50, func_0030A990, func_0019C3F0,
  func_00156AF0.
- Both Part B leads matched on their one run. Of the 11 matches, 7 took one form (one sweep),
  3 took two, func_00346AF0 three. Tool calls: about 90.

### Per function

| function | unit | size | regwhatif verdict | forms (versions) | result |
|---|---|---:|---|---|---|
| func_003372D0 | tu_00332E20 | 0x420 | FPR: length r34 after the fabs result r46 | 1 (12) | **MATCH** - `f_s_o` (Part B's lead) |
| func_0028A960 | tu_00289F90 | 0x150 | (func_0028A820's class) | 1 (6) | **MATCH** - `n_k2` (Part B's lead) |
| func_003283A0 | tu_00327170 | 0x2D0 | constant 1 r110 after the ord[1] load r111 | 2 (16 + 12) | **MATCH** - `k1GC` |
| func_0024F6B0 | tu_0024EDC0 | 0x110 | FPR: quotient r38 after the attack cvt r40 (+ an add.s operand order) | 1 (30) | **MATCH** - `012_s5` |
| func_00236C40 | tu_00236970 | 0xD0 | node IV r38 after the offset IV r39 | 2 (24 + 12) | **MATCH** - `f_l_b_b_e2` |
| func_00343800 | RelayCamera | 0x1A0 | CSE x + w r72 after y + h r73 (+ or operands) | 3 (20 + 20 + 12) + the sibling's form (24) | **99.0%** (was 92.1%), one or of the scissor word |
| func_001A1CA0 | tu_001A1CA0 | 0x160 | base + kind r100 before the chara * 0xEC chain r94-r98 | 3 (4 + 12 + 8) | **93.1%** (was 92.0%) |
| func_00159190 | tu_00151020 | 0x1B0 | constant 1 r63 first, before the CH() chain r53 | 1 (12) | **MATCH** - `k1_a` |
| func_00194F50 | Stage | 0x1E0 | swap oz r37 / x0's MAX temp r45 | 3 (48 + 24 + 120) | 87.3%, no change |
| func_00335830 | tu_00332E20 | 0x80 | FPR: u r39 first, before vu0Sqrt's r36 / r37 | 2 (10 + 24) | **MATCH** - `012_m2` |
| func_002970C0 | PartsSugo6 | 0x750 | operand order of 4 `or` | 2 (12 + 9) | **MATCH** - `a_a_a` |
| func_0030A990 | tu_00300360 | 0x120 | operand order of one `and` | 3 (15 + 32 + 16) | 98.6%, no change |
| func_00343710 | RelayCamera | 0xF0 | operand order of 2 `or` | 3 (16 + 12 + 12) | **MATCH** - `i_n3` |
| func_00156AF0 | tu_00151020 | 0x3C0 | order: the base addiu one slot early | 3 (8 + pragma sweep 464 + 8) | 99.6%, no change |
| func_00346AF0 | tu_00346AD0 | 0x3E0 | order: e = p / i = 0 copies | 3 (24 + 24 + 96) | **MATCH** - `0123_ei_l` |
| func_0019C3F0 | tu_0019BA20 | 0x1A0 | order: the two IV increments | 3 (6 + 6 + pragma sweep 58) | 99.0%, no change |
| func_0020D840 | tu_0020A1F0 | 0x50 | order: &d before &e->f20 / the e->f14 load | 1 (6) | **MATCH** - `bad` |

### What made each match (one line each, for `docs/guide/index.md`)

- *[regs] FPR: a length numbered after the fabs of it (the test inline nests fabs_bits)* -> the
  fabs asm as a **statement into a declared local** (`T33_FABS(ab, l); if (t33_s(ab))`, t33_s
  the if / return 0 / return 1 form) - Part B's func_003355B0 form, again (func_003372D0; only
  the first test needs it).
- *[regs] two loads of one comparison swapped (index load numbered late)* -> the index into the
  **reused** local: `top = ord[1]; if (G->pl[j].money < G->pl[top].money * 3 / 2)`
  (func_0028A960; func_0028A820's `top = <money>` form gives [order] here).
- *[regs] a constant stored through a reloaded index* -> the index into the **reused loop
  counter** (`k = G->ord[1]; GC->pl[k].f2B = 1;`, func_00327EA0's form); and *[referent] a member
  offset folded into the base (`sb 0x0` / orig `sb 0x2E73`)* -> store through the unit's **cast
  view** `GC` (func_003283A0).
- *[regs] FPR: a quotient numbered before an independent cvt* -> **interleave the statements**:
  a two-definition local for the other term whose second definition follows the quotient:
  `m = 200.0f + E; a = (f32)A; m /= 400.0f; a = a + 5.0f; r = 250.0f * a * m / k;`
  (func_0024F6B0; any declaration order).
- *[regs] two strength-reduced IVs swapped (s + i*16 / i*16)* -> the expression of the IV that
  must come first in a **two-definition local before the other use**: `e = s->c->f4; e += i *
  16; p = &s->n[i];` (func_00236C40; a single-definition e is substituted: no change; spellings
  of both expressions, statement order: no change).
- *[regs] the constant of a compare numbered after an address chain* -> the constant in a
  **declared local**: `int k = 1; Chara *c = CH(o->f15B); if (o->f15A == k)` - it is not folded
  and takes a declared local's number (func_00159190; k assigned after c: no change).
- *[regs] FPR: a value coalesced with a VU0 inline's parameter numbered late* -> the other
  inline (vu0Micro30) as the **same asm as a statement macro into a declared local**
  (`T33_M30(t, u, s); return t;`), so u keeps its declared number (func_00335830).
- *[regs] `or` of a GS XYZ word with the y term as rs (orig x term)* -> the **y word in an s64
  local already shifted** and the **x word in an int local**: `y0 = (u64)(...) << 16; a = (int)x
  * 16 + 0x7000; p[6] = (u64)a | y0 | ((u64)z << 32);` (func_002970C0; func_00343710 with `a = x +
  w` and `(u64)GS_X(a)`; u64 locals or one reused y local keep the swap).
- *[order] two register copies before a loop (e = p / i = 0), the second loop's e / i swapped*
  -> the first loop `for (e = p, i = 0; ...)` and the **second loop with its own counter** `int l`
  (reusing i: its later web is numbered after e's) (func_00346AF0).
- *[order] &d computed before the other two addresses of a vu0 inline* -> the inline as an
  **asm statement with the operand list reordered** - `"r"(b), "r"(a), "r"(d)` (only this one of
  six) (func_0020D840; inline parameter orders never move it - parameters are substituted).

The rule of Parts A / B held for the [regs] leads (a value moves in the numbering once it lives
in a variable the compiler does not substitute: a declared constant local, a two-definition
local, a reused variable, an asm output). New in Part C: **an asm statement's operand list
order is evaluation order** (func_0020D840) and **an inline call that gives a value its
parameter's number can be replaced by its asm as a statement** (func_00335830).

### Fix files and their checks (study mode: checked here, not by the commit script)

Each is a variants file against the live unit (`//== fix`, header comment first), checked against
the live `include/` and the live `src/` right before the commit (the real-build lane's batch 263
had Part B's fixes for tu_00151020 / tu_00289F90 / tu_00332E20 in `src/` at that time), and with
`tools/apply_variant.py` on a scratch copy of the unit followed by `--data` (exit 0, every
function of the copy MATCH, no `DIFF` / `LABELS` / `GAP`); the script is `scratch_b288/chk.sh
UNIT FIX...` (below):

| fix file | command (`tools/dk.sh python3 tools/mwcc_try.py ...`) | result | `--data` on the unit copy |
|---|---|---|---|
| `staging/fixes/tu_00332E20__func_003372D0.c` | `src/tu_00332E20.c --variants staging/fixes/tu_00332E20__func_003372D0.c` | `fix MATCH 0 bad comp 261 100.0%` | with func_00335830's fix too: 63/63 MATCH |
| `staging/fixes/tu_00332E20__func_00335830.c` | `src/tu_00332E20.c --variants staging/fixes/tu_00332E20__func_00335830.c` | `fix MATCH 0 bad comp 30 100.0%` | (same copy) 63/63 MATCH |
| `staging/fixes/tu_00289F90__func_0028A960.c` | `src/tu_00289F90.c --variants staging/fixes/tu_00289F90__func_0028A960.c` | `fix MATCH 0 bad comp 83 100.0%` | 15/15 MATCH, .rodata layout OK |
| `staging/fixes/tu_00327170__func_003283A0.c` | `src/tu_00327170.c --variants staging/fixes/tu_00327170__func_003283A0.c` | `fix MATCH 0 bad comp 178 100.0%` | 16/16 MATCH, data OK |
| `staging/fixes/tu_0024EDC0__func_0024F6B0.c` | `src/tu_0024EDC0.c --variants staging/fixes/tu_0024EDC0__func_0024F6B0.c` | `fix MATCH 0 bad comp 68 100.0%` | 56/56 MATCH |
| `staging/fixes/tu_00236970__func_00236C40.c` | `src/tu_00236970.c --variants staging/fixes/tu_00236970__func_00236C40.c` | `fix MATCH 0 bad comp 52 100.0%` | 31/31 MATCH |
| `staging/fixes/tu_00151020__func_00159190.c` | `src/tu_00151020.c --variants staging/fixes/tu_00151020__func_00159190.c` | `fix MATCH 0 bad comp 106 100.0%` | 62/62 MATCH, data OK |
| `staging/fixes/PartsSugo6__func_002970C0.c` | `src/PartsSugo6.c --variants staging/fixes/PartsSugo6__func_002970C0.c` | `fix MATCH 0 bad comp 465 100.0%` | 75/75 MATCH, data OK |
| `staging/fixes/RelayCamera__func_00343710.c` | `src/RelayCamera.c --variants staging/fixes/RelayCamera__func_00343710.c` | `fix MATCH 0 bad comp 58 100.0%` | 12/12 MATCH, data OK |
| `staging/fixes/tu_00346AD0__func_00346AF0.c` | `src/tu_00346AD0.c --variants staging/fixes/tu_00346AD0__func_00346AF0.c` | `fix MATCH 0 bad comp 248 100.0%` | 12/12 MATCH |
| `staging/fixes/tu_0020A1F0__func_0020D840.c` | `src/tu_0020A1F0.c --variants staging/fixes/tu_0020A1F0__func_0020D840.c` | `fix MATCH 0 bad comp 17 100.0%` | 63/63 MATCH, .rodata layout OK |

To apply (real-build lane): `tools/apply_variant.py src/<Unit>.c staging/fixes/<file>.c fix`, then
`--data`, delete the parked file `nonmatching/<Unit>/func_X.c`. None owns a jump table or new
`.rodata`; no `config/units.csv` change. Points to watch:

- **func_003372D0**: its head brings `t33_s` (inline) and `T33_FABS` inside `#ifndef T33_FABS`
  (the macro is already in `src/tu_00332E20.c` with batch 263's func_003355B0 fix); the parked
  file's `t33_small` stays (the second test uses it).
- **func_00335830**: the head declares `extern f32 D_00399150[];` again (the unit's extern stands
  below this function) and the macro `T33_M30` (guarded); every declaration order matches.
- **func_00159190**: the parked file was standalone; the head brings the 0x40-byte work block as
  `T151Trace` (SecretsScene.h's `SecHit` is 0x30 and 16-aligned, the frame needs 0x40) and the
  call is `func_001FAA80((SecHit *)&w)`; func_001FA700 / func_001FAA80 come from SecretsScene.h.
- **func_00343710**: standalone parked file; the head is only the tag (GS_X / GS_Y are the
  unit's). Applied together with func_00343800's parked file nothing changes there.
- **func_0020D840**: the head defines `T20A_SUBV(d, a, b)` (vu0SubVector's asm, operands listed
  b, a, d).
- **func_002970C0**: the PS_WOB macro in the version changes (two locals `s64 _y0, _y1; int _a;`).

### Header lines for the real-build lane

All six parked files are under `nonmatching/`; paste each line under the first line of the header:

- `nonmatching/RelayCamera/func_00343800.c`: " * Batch 288 Part C: best 99.0% (1 bad) with the
  sums as int locals assigned right before p[5] (`yh = y + h; xw = x + w;`, used in p[5] and the
  scissor: the s6 / s7 swap of tools/regwhatif.py gone, 97.0%) plus func_00343710's matching
  XYZ form (`b = (u64)GS_Y(y) << 16; p[4] = (u64)GS_X(x) | b | ((u64)0xFFFF << 32); d =
  (u64)GS_Y(yh) << 16; p[5] = (u64)GS_X(xw) | d | ...`, s64 b / d) - left: the scissor word's last
  or has yh << 48 as rs (orig the accumulated x | xw << 16 | y << 32). The version is in
  docs/notes/batch288.md, Part C. Not tried: the scissor's yh term as an s64 shifted local."
- `nonmatching/tu_001A1CA0/func_001A1CA0.c`: " * Batch 288 Part C: best 93.1% (6 bad) with the
  test split and the byte's row base in a two-definition local, `if (need && kind < 0x28) { b =
  (u8 *)&D_004DEAB0; b += (u32)kind; if ((u8)(((u8 (*)[0xEC])b)[T1A1_GS->pl[pl].chara][0xC5] &
  ~0x80) < need) break; }` (`u8 *b;` after kind); tools/regwhatif.py then wants b's addu (r95)
  after the chara load (r96): a chara local (single or two definitions, before / between / after
  b's statements) and b through the reused h or e pointer changed nothing (3 forms, 24 versions)."
- `nonmatching/Stage/func_00194F50.c`: " * Batch 288 Part C (tools/regwhatif.py: swap oz r37 /
  the first MAX's ternary temp r45; 3 forms, 192 versions, none better): x0's conversion through
  oz's variable (oz reused, 24 declaration orders: 74-83%), conversion locals tx / tz (substituted
  away: no change), oz unnamed (r[1] at each use, 120 declaration orders: 59-64%, the andi
  0xFF on oz lost)."
- `nonmatching/tu_00300360/func_0030A990.c`: " * Batch 288 Part C (tools/regwhatif.py: operand
  order only; 3 forms, 63 versions, none better): the mask in a two-definition int / u32 / u8
  local and `b != 0` (91-92%, [flow]), the byte local as s64 / u64 / int / u16 with either
  operand order or a mask local (98.6%), the byte through a two-definition local (index first)
  with the mask first in the source (92.8%) - RelayCamera's matching or form (an s64 local for
  one term) does not carry over to the `and`."
- `nonmatching/tu_0019BA20/func_0019C3F0.c`: " * Batch 288 Part C (tools/regwhatif.py: order
  only, the two IV increments; 3 forms, none better): the group pointer `g` as a two-definition
  local before the calls (`g = D_004E5BE0.grp; g += k;`: 74.5%, [code]), with a dead first
  definition at function scope (NULL or the grp base) assigned at the block top / before either
  call (99.0%), and the pragma sweep --set all (58 forms, 99.0%)."
- `nonmatching/tu_00151020/func_00156AF0.c`: " * Batch 288 Part C (tools/regwhatif.py: order
  only, the loop base addiu before the CH() base's lo; 3 forms, none better): the element
  address spelt `(Chara *)D_00484350 + (i + base)`, `&((Chara *)D_00484350)[base + i]`, through a
  pointer local t, the 0x89 inside the loop expression in four spellings with base = f14E * 3
  (99.2-99.6%), `base += 0x89` in two definitions, and the pragma sweep --set all over these 8
  forms (464 versions): 99.6% at best."

Versions behind the two improved scores (for the real-build lane, against the live unit):

```c
/* func_00343800, 99.0% against nonmatching/RelayCamera/func_00343800.c (standalone) */
void func_00343800(int x, int y, int w, int h) {
    u64 *s = func_001051D0();
    u64 *p = func_00105510();
    u8 *c = func_002211D0(7, 0);
    int xw;
    int yh;
    s64 b;
    s64 d;
    p[3] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], 0x80, 0x3F800000);
    b = (u64)GS_Y(y) << 16;
    p[4] = (u64)GS_X(x) | b | ((u64)0xFFFF << 32);
    yh = y + h;
    xw = x + w;
    d = (u64)GS_Y(yh) << 16;
    p[5] = (u64)GS_X(xw) | d | ((u64)0xFFFF << 32);
    func_00105670(p);
    func_00343710(x, y, w, h, 0);
    s[2] = SCE_GS_SET_SCISSOR(x, xw, y, yh);
    s[3] = SCE_GS_SCISSOR_1;
    func_00105490(s);
}
/* func_001A1CA0, 93.1%: the parked best with `u8 *b;` after `int kind;` and this loop */
    for (i = 0; i < 3; i++) {
        kind = r->f22[i];
        need = r->f25[i];
        if (need && kind < 0x28) {
            b = (u8 *)&D_004DEAB0;
            b += (u32)kind;
            if ((u8)(((u8 (*)[0xEC])b)[T1A1_GS->pl[pl].chara][0xC5] & ~0x80) < need) {
                break;
            }
        }
    }
```

### Tools (scratch, described here; not in `tools/`)

- `scratch_b288/mk.py` / `mkfix.py` (Part A) made every sweep and fix file again; for a
  standalone parked file `mk.py PARKED.c - SPEC.py OUT.c` and the sweep runs against the parked
  file itself (`mwcc_try.py nonmatching/<Unit>/func_X.c --variants v.c`).
- `scratch_b288/chk.sh UNIT FIX [FIX ...]` (run as `tools/dk.sh sh scratch_b288/chk.sh ...`):
  each fix file `--variants` against `src/UNIT.c`, then all of them applied in order with
  `apply_variant.py` to a copy `scratch_b288/u/UNIT.c`, then `--data` on the copy (exit code, the
  MATCH count, any other line). One call checks a unit's fix files together - worth a real tool
  (`tools/check_fixes.py`?) for the real-build lane's apply step and for every study commit.
- `tools/regwhatif.py ... --variants v.c --version NAME` after each improved version told the
  next move (func_001A1CA0, func_00346AF0: the third form came from it).

### For the next review

- 11 fix files are ready for a real-build item (table above); none needs a `config/units.csv`
  change. Six header lines above go into parked files under `nonmatching/`.
- **func_00343800 is one `or` from a match** (99.0%): one run with the scissor's yh << 48 term as
  an s64 shifted local (the form that fixed the XYZ words) is the obvious next step.
- The GS-word `or` form (an s64 shifted y local, an int x local) matched both parked RelayCamera /
  PartsSugo6 functions of that class; other parked functions with an `or` operand swap in a GS
  packet word (docs/parked_triage.md, [regs] operand order) are worth one run of it.
- `tools/gen_variants.py`: a part used inside a `//%%perm` item (`@{T}` in the perm lines) does
  not add its key to the version name, so two versions get one name (`10_s1` twice in the
  func_00343800 sweep; mwcc_try reports both under it). Either name the nested keys or refuse.
- Of the 26 renumber leads (Parts A-C) 16 matched (func_00335220 had matched before), of the 7
  "order only" 4; the misses are values the codegen or macro expansion makes (luis, an assignment's right side, IV increments,
  ternary temps) - those need a different idea than a statement / declaration change.
