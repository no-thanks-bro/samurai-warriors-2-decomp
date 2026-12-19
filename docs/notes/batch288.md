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
