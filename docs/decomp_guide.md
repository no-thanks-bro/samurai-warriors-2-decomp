# Decompiling functions — the core of the guide

For an agent that turns functions of one unit into matching C (PS2, MIPS R5900, Metrowerks
CodeWarrior / MWCC). This file is what every agent reads. The rest of the guide is reference,
**searched, never read through** (`grep -n`, then `Read` with offset / limit):

| file | what |
| --- | --- |
| `docs/guide/index.md` | the idioms **by symptom**, each with its line range in `idioms.md` — read it when a function does not match |
| `docs/guide/idioms.md` | what made the matched functions match (the old §6, about 140k tokens): only the lines the index names |
| `docs/guide/headers.md` | what each `include/*.h` declares (one short row each, then the full history) |
| `docs/guide/conventions.md` | section 4 below in full |
| `docs/guide/data.md` | functions that own data: rodata ranges, literals, jump tables, data defined in C |
| `docs/guide/vu0.md` | VU0 functions with `include/vu0.h` |
| `docs/guide/procedure.md` | sections 0–3, 8, 9 below in their long form: every tool's details, build errors, the history of each rule |

**"guide §N"** in notes, tools and older text: §0–§3, §8, §9 = this file (long form
`procedure.md`); §4 = section 4 here, `conventions.md`, `headers.md`; §5 = `data.md`;
§6 = `idioms.md` (by symptom: `index.md`); §7 = `vu0.md`.

Everything runs in the toolchain container: `tools/dk.sh <cmd>` from Git Bash in the repo root
(`python3` exists only there) — a `tools/X.py` named below runs as `tools/dk.sh python3
tools/X.py ...`, a `tools/X.sh` directly. The container sees only the repo: scratch files go into a
git-ignored `scratch_<name>/`. Build internals: `docs/build.md`; compiler facts:
`docs/compiler.md`. Every tool prints its usage with `--help` or in its docstring; the lines
below say only what it is for.

## 0. Once per checkout

```sh
tools/dk.sh --build                                  # toolchain image (pinned tools)
.venv/Scripts/python tools/extract_iso.py "Samurai Warriors 2 (USA).iso" disc
tools/fetch_compilers.sh mwcps2-3.0.1b210-060308     # the one compiler the build uses
tools/dk.sh python3 configure.py                     # splat split + build.ninja
tools/dk.sh ninja                                    # must end with the OK line
tools/dk.sh --build-study                            # only for tools/regwhatif.py
```

The gate for everything is this line of `tools/dk.sh ninja`:

```
OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches disc/SLUS_214.62 (2739504 bytes)
```

## 1. Pick the work, read a function

- Units: `config/file_map.csv` (`.text` rows); functions: `config/functions.csv` (`tu_name`,
  `size`, `class`). Only `class = mwcc` counts; `gcc` / `asm` functions stay assembly. Work
  one unit at a time (its functions share types and statics).
- `tools/next.py [-n 40] [--state untried,parked] [--unit U] [--max 0x400]` — what to do next:
  every function not matched yet with its nearest matched twin, best first by similarity ×
  size. `tools/untried.py [--list]` — untried / parked counts per unit.
- **`tools/card.py 0x1F90B0 [func_X ...] [--skip asm,m2c | --only callees,twins]` — everything
  to start a function in one call**: size, unit, state, a parked file's header, the nearest
  matched twins (`tools/twins.py`) and unmatched siblings, the **models** ("same unit": matched
  functions of its unit with the same caller or callees; "nearest parked in the unit": a parked
  sibling with the same branches and calls, or with most of its callees, a draft to start from; "same callees": C functions of other
  units that call its rarest callees - take one when no twin is near), each callee's declarations
  (`DISAGREE` when units differ), the callers, the data with its users, the asm, the m2c draft.
  Use it instead of separate calls.
- `tools/funcasm.py --unit U` — one line per function (C / asm, calls, `VU0`, `FPU`);
  `tools/funcasm.py ADDR [...] --refs` — the compact asm and the symbols it uses (gp-relative
  ones marked).
- `tools/refs.py SYM` / `tools/users.py SYM ... | --unit-funcs U` — who uses a symbol / calls a
  unit's functions (linkage, unit boundaries).
- `tools/store_decode.py ADDR [--src src/U.c [--variants v.c]]` — a run of stores as
  `target = value`, original against ours; `tools/case_stores.py` — a phase switch's store blast
  per case, with `--draft` as C (`--base W:ADDR` for a block that no register holds).

## 2. Make a unit a C unit, promote a staging file

1. **New C unit:** one line in `config/units.csv`, in address order: `name,c,0xS-0xE,,,` (name =
   the `file_map.csv` name without `.c`, range = its `.text` row). `tools/dk.sh python3
   configure.py` writes `src/<name>.c` with one `INCLUDE_ASM` line per function (commit it);
   `ninja` gives the OK line. "Rodata segment ... may belong to" is harmless splat noise.
2. **Promote a staging file** (`staging/<Unit>.c`: `//@` tags, a placeholder comment per asm
   function — `/* func_X: asm */` or `/* func_X: asm -- PARKED <why>, staging/nonmatching/<Unit>/func_X.c */`):
   - the data ranges its notes name go into the `units.csv` row before configure
     (`tools/rodata_range.py --staging staging/<Unit>.c`; `docs/guide/data.md`);
   - **a group of plain files: `tools/promote_group.py tu_A tu_B ... [--dry-run] [--rows FILE]`**
     — inserts the rows, one configure, then per unit `promote.py`, the move of
     `staging/nonmatching/<Unit>/` to `nonmatching/<Unit>/`, `--data`, the parked check, and one
     `static_scan.py`; one table, details only for what is not clean (exit 0 = all clean;
     "stays global (asm caller)" = not a static candidate). It
     never makes a function static, edits a header, deletes a staging file or commits. A file-map
     name with a suffix needs the full unit row (`tu_00103060,c,0x103060-0x104290,,,`);
   - a file alone (a fallback, data from C, a `config/symbol_addrs.txt` line): row, configure,
     `tools/promote.py <Unit>` (checks the function order against the skeleton, `--check` only
     compares), move its parked files, `--data`. A join of several whole file-map rows: alone too,
     with `tools/promote_group.py '<full row>' --join [--note TEXT]` (joins the rows, renames the
     other sections', moves a superseded staging file's parked files and warns for each BROKEN one);
   - make the unit's row name in `config/file_map.csv` (every section) and its functions'
     `tu_name` in `config/functions.csv` equal to the unit's name;
   - header moves after, one verified step at a time (`tools/harness_all.py`,
     `tools/check_parked.sh`); delete `staging/<Unit>.c` before `tools/static_scan.py`;
   - the `layout` line of `--data`: `OK` = every C item lands at its address; `GAP` = the build
     puts an item early — fine when the line names an asm item that fills the gap, otherwise
     give the C item the original's size / alignment (`data.md`).
3. **Linkage after a promotion:** `tools/static_scan.py <unit> ...` lists the global C functions
   nothing outside the unit uses; `tools/make_static.py` applies the list. Keep a `static` only
   if `tools/harness_all.py` and `tools/check_parked.sh` show nothing worse; a function that an
   asm function calls or a shared header declares stays global.
4. **Tools for misses, variants and parked files** (usage in each docstring):
   - `tools/check_parked.sh [paths]` — compiles every parked file (`nonmatching/`,
     `staging/nonmatching/`) the way its header says: `OK <score>` / `BROKEN <first error>`. Run
     it after every shared-header change and repair what breaks. `--triage` rebuilds
     `docs/parked_triage.md` (`tools/wall.py`: the class of every parked file; `WAITS:` / `STALE:`
     on rows whose function is not open). `tools/tidy_comments.py [--apply]` — stale comments in
     `src/` (parked markers of matched functions, moved parked paths, `(asm)` on C callees).
   - `tools/gen_variants.py T.c [NAME=k1,k2 | NAME='*'] -o v.c` — a template (`//%% BASE` with
     `@{NAME}`, `//%% NAME key` spellings, `//%%perm NAME` lines or `//--` blocks to permute) →
     one variants file with every combination (`--list`, at most `--max` 200).
     `tools/join_variants.sh` — several selections of one template in one file.
   - `tools/order_sweep.py V.c [NAME] -o OUT.c [--seed N] [--from TEXT]` — 300 random legal reorders of the
     function's statements, for an order residual whose place in the C is unknown (one seed first; batch 309 found
     matches from 88% up, also in class code).
   - `tools/sweep_parked.py --class order,code --min 85 [--not Unit,...]` — that sweep on many parked files, one row each.
   - `tools/const_tables.py [--run] [-f func_X]` — `.rodata` tables declared without `const` that a parked function reads; `--run`: its score with each of them const (in copies).
   - `tools/pragma_variants.py V.c --set all -o OUT.c` — the pragma sweep, cheap since many
     copies go into one compile.
   - `tools/apply_variant.py src/<Unit>.c v.c NAME [--func-only]` — writes a version into the unit
     (without the file's header comment; an unknown option is refused).
   - **`tools/check_fixes.py [--apply] [staging/fixes/<Unit>__func_X.c ...]`** — the fix-file step:
     puts a unit's fix files (address order) into a copy of it, drops the old parked markers above
     each, leaves out head lines the unit already has, puts one `/* what it does */` comment above
     each function (the header's `What it is:` sentence, else its first sentence - so a study
     starts a fix file's header with one short sentence of what the function does), runs `--data`
     once: one line per fix file
     (MATCH / score / CLASH), one per unit (only what got worse than before). `--apply` writes the
     units whose fixes all match over `src/`, deletes the fix and parked files, prints the commit
     paths. `tools/check_parked.sh [--unit U] staging/improved/<Unit>__func_X.c` checks a parked
     file outside `nonmatching/<Unit>/`; `--unit U` alone runs U's own folder.
   - `tools/harness_all.py` — `--data` on every `src/*.c` (about 5 s; one line per unit that is
     not clean); `tools/local_protos.py src/U.c` — a unit's local prototypes of other units'
     functions (header clean-up worklist).
   - `tools/od.sh scratch_x/m.c [func]` — what MWCC emits for a miniature (any `//@` tag);
     `tools/od_regs.py` — which register each value got.
   - **`tools/dk.sh --study python3 tools/regwhatif.py src/<Unit>.c func_X [--variants v.c
     --version NAME]`** (or a parked file; 1–5 s) — for a `[regs]` miss, before any order sweep:
     `=> renumber: number rA after rB / swap ...` (find each named value in the C, then the
     "Register numbering" idioms), `=> no renumbering: the interference graph differs` (no order
     can work: change what is live), `=> not a colouring question`. After "the graph differs":
     `--passes [N=M ...]` prints the colouring passes (values with too many neighbours, the order
     of colouring; `N=M` moves value N after M and shows the registers it would give). Without `--version`: the
     best-scoring version. An `[order]` miss: `--keep DIR` saves the PCode stages (codegen entry,
     before / after scheduling) - they show which statement a store or `lui` came from.

## 3. The loop for one function

1. **Draft:** `tools/m2c.py ADDR --ctx` (in `card.py` already). m2c gaps: arguments 5–8 are
   `$t0`–`$t3` (shown as `arg4`..`arg7`; outgoing ones read from the asm); VU0 ops stay
   `M2C_ERROR` (`vu0.md`); `Read from unset register $tN` after a call = a value kept across the
   call; float → unsigned conversions are plain casts.
2. **Write the C in place:** replace the function's `INCLUDE_ASM` line in `src/<unit>.c` and put
   the tag `//@ func_001F90B0 0x1f90b0` **directly** above the definition (an inline between tag
   and function breaks every variant). Define inlines above their first user — one used before
   its definition compiles silently as a call.
3. **Compare** (about 1.5 s a run):
   ```sh
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_X --brief   # score, class, first diverging rows
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_X --short   # only the differing lines
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_X --diff    # side by side
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_X --opdiff  # mnemonics only: [code] +-1 insn
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c --data              # every //@ function + its data
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c --variants v.c [--brief] [--version NAME]  # one version: its --short / --opdiff
   ```
   - The harness compiles exactly as the build does and compares the function's bytes with the
     game, relocated fields masked. Score = equal instructions / the longer length (`orig` /
     `comp` = lengths, `bad` = differing + unpaired).
   - `--brief`'s class (`tools/wall.py`): `[referent]` only targets / immediates differ (a
     declaration, a constant), `[calls]`, `[flow]`, `[regs]` same instructions in other
     registers, `[order]`, `[code]` instructions added / missing. Work on the first class that
     differs; **then read `docs/guide/index.md` for that class and only the lines it names**.
   - `MATCH*` = one of our symbols would need two addresses (a wrong extern, a member offset, one
     symbol for two objects). **A `LABELS:` line under a MATCH = not a match**: stores / loads
     to two labels in swapped order — fix before committing.
   - The code comparison never looks at data: `--data` compares every data item and the words
     of jump tables (`DIFF` makes the exit code non-zero). Run it on every file with a switch;
     write a switch's cases in the order of the original's table.
   - `mwcc_try.py` warns about a call without a prototype and an undefined symbol no game symbol
     has: never harmless (a macro or inline above its definition, a misspelt name) — fix first.
   - **Variants:** a file of versions, each after `//== NAME`, text before the first `//==`
     (externs, helpers, the `//@ func_X 0xADDR` line) goes in front of each. Each version replaces
     the function in the unit; one line per version and `best: NAME`. From 8 versions on they
     compile as renamed copies, many per compile (120 versions ≈ one compile's time); the best
     and the MATCH ones are compiled again alone (`--single` = one compile per version). In a
     staging file the insertion point may be the placeholder comment.
   - **Every large function (≥ 0x400 bytes) is a `gen_variants.py` template from the first
     draft on** (2–4 spellings per uncertain part, `//%%perm` parts for declaration / store
     order). Small functions: draft all, compile once, then fix the misses with variants files
     of 5–7 forms each.
4. **Full build** (real-build agent only): `tools/dk.sh ninja` → the OK line. If it fails:
   - `cc.py: the compiled C emits data in .rodata ...` → the function owns data: `data.md`;
   - `undefined reference to D_X` → not a symbol in the asm (the middle of a struct): use the
     containing symbol plus an offset, or add `D_X = 0xADDR;` to `config/symbol_addrs.txt`;
   - `FAIL ... first difference at ... nearest symbol ...` → the bytes start to differ there
     (a function that does not match yet, or data at a wrong address); at `_start + 0x11C` with
     the build 16 bytes short = a section came out short (`data.md`);
   - `undefined reference to '__fixunssfdi'` (a libgcc helper MWCC calls) → name the game's copy
     in `config/symbol_addrs.txt`; `'fptodp'` → a float-taking callee without a prototype;
   - `File includes ASM asm/nonmatchings/<unit>/func_X.s that does not exist` after an
     `INCLUDE_ASM` line came back → run `configure.py`;
   - more cases: `procedure.md` section 3 step 4.
5. **Progress:** `tools/dk.sh ninja progress`.

**Done** = `mwcc_try.py src/<unit>.c --data` says MATCH for the function and no `data DIFF`,
`ninja` prints the OK line, `ninja progress` counts it. Agents check and commit only through
`tools/commit_batch.sh` (it runs `tools/verify.sh`: build, sha1, every unit) — rules in
`docs/agent_brief.md` §6.

## 4. Conventions every function needs

Full text: `docs/guide/conventions.md`; what each header declares: `docs/guide/headers.md`.

- **Files.** One C file per unit, `src/<unit>.c`, starting with `#include "common.h"`. A
  declaration lives in the C file that uses it while only that file does; once a second C file
  needs it, it moves to the header of the unit that defines it (`include/types.h` when that unit
  is unknown or asm) and both include it — never two copies (a copy with another size silently
  changes gp-relative access). Before declaring a `func_` / `D_` symbol, grep `include/`, `src/`
  and `staging/*.c` and use the same type; note conflicts instead of inventing a type. Before
  naming a helper, macro or type, grep `include/`; prefix unit-private names with the unit's tag.
  Never game data or asm under `include/` or `src/`.
- **Types.** `int` 4, `long` **8**, `long long` 8, pointer 4, `short` 2, `enum` 4 bytes; plain
  `char` is signed; `u64` / `s64` are `long`.
- **Names.** `func_XXXXXXXX`, `D_XXXXXXXX`, `jtbl_XXXXXXXX` (upper-case hex). A real name:
  `RealName = 0xADDR; // type:func` in `config/symbol_addrs.txt`, configure, rename everywhere,
  keep the `//@` tag in step.
- **Externs.** MWCC reaches an extern gp-relative (`%gp_rel`, one instruction) when its declared
  size is **8 bytes or less**, with `lui` + `%lo` otherwise — so every extern needs its right
  size. `.sdata` / `.sbss` (0x39BF00–0x39C880) are the gp-relative ones; a small object elsewhere
  that the original reaches with `lui` is an incomplete array used as `[0]`. Variables stay
  `extern` (defining `.data` from C: `data.md`; `.bss` / `.sbss` from C is not solved).
- **Prototypes.** Declare every callee with the right types; a `u8` / `s16` parameter makes the
  callee extend it and the caller mask it. Set widths from the callee's entry code (`sb` /
  `andi` = u8, `sw` = int). The prototype also decides the order in which a caller loads its
  arguments (`index.md`, `[order]`).
- **`__FILE__`** in a unit with `INCLUDE_ASM` lines is a temporary name: write the file name and
  line as literals (`"file.c", 61`).
- **Linkage.** Decide static / global early: callers outside the unit (`refs.py`) and tables in
  `.rodata` / `.data` that hold the function's address. A same-unit callee that only its unit
  calls is often `static` and defined above its callers — that changes the callers' registers.

## 5. Data → `docs/guide/data.md`  ·  6. Idioms → `docs/guide/index.md`  ·  7. VU0 → `docs/guide/vu0.md`

## 8. A function that will not match

The caps are in `docs/agent_brief.md` §4 (8 compile runs, 12 for a large function; a large one
still under 70% after 3 runs has a wrong structure, not a wrong spelling).

1. Put the `INCLUDE_ASM` line back (the build must stay OK).
2. Save the attempt as `nonmatching/<unit>/<func>.c` (real build) or
   `staging/nonmatching/<Unit>/<func>.c` (harness): a variants file against the unit (`//==`
   lines; helpers above the tag) or a standalone file with `#include "common.h"`, so
   `tools/check_parked.sh` re-runs it. Its header comment gives **one score first, "best N%"
   against the unit as it is now**, then the class, what differs, what was tried and the leads.
3. Move on.

**Open mismatch classes** (no fix known: park without more runs; a new idea goes to a study).
Details in `idioms.md` (`index.md` names the lines; the long list is `procedure.md` section 8):
the value the colour rule wants first feeds the block's own branch; a preset 0 / 1 flag (fixes since batch 313: enum constants as the arms, or `b = !b;`, `index.md`); a
constant assignment in a switch block; a loop counter that the original keeps in the higher
register against our pointer IV with no block-local arm pointers to declare first (one fix: the calls nested in the argument list, func_00168AD0); a pinned load
the original keeps after a `beq; nop` while ours fills the delay slot; a duplicated expression the
original does not CSE (first try an inline with one `const` parameter, then the variable reassigned for the second use, `t = t * t;`, in a clamp in both arms of an if / else; for a table element's address an unsigned index in one of the two reads); an
unconditional `b` whose delay slot the original fills from the target (first try a label two paths
share, then an `if (0)` block in that loop, then the `if` moved into the inline whose `return` the branch is); a scissor word whose terms the original computes in the other order.

## 9. When unit boundaries change

`config/file_map.csv` can be regenerated (`tools/segmap.py`); asm units follow it by themselves.
For a C unit, configure prints `note: <unit>: 0x... is not a unit boundary` and keeps building
with the `units.csv` range. To follow the map: change the `units.csv` line, rename the C file,
configure. Functions that left the range: move their C to the other unit. Functions that joined:
configure prints `WARNING: func_X lies in <unit> but src/<unit>.c has neither ...` — add
`INCLUDE_ASM("asm/nonmatchings/<unit>", func_X);` lines in address order. Splitting a file at a
map boundary or merging units into one C file both match as long as the `INCLUDE_ASM` lines stay
in address order (batch 107 merged 24 map units; the recipe is in `procedure.md` section 9). A
static C function may be called by `INCLUDE_ASM` functions of its unit.
