# The procedure, long form (guide §0–§3, §8, §9 before batch 275)

Reference file of the guide. The core `docs/decomp_guide.md` is the short form an agent reads; this is the full text of the same sections as they stood before batch 275, with every tool's details and the history of each rule. Search it (`grep -n`); do not read it through.

Old section numbers (`guide §N`, `section N` in notes, tools and this text) point here:
§0–§3, §8, §9 = the core `docs/decomp_guide.md` (long form: `docs/guide/procedure.md`);
§4 = `docs/guide/conventions.md` + `docs/guide/headers.md`; §5 = `docs/guide/data.md`;
§6 = `docs/guide/idioms.md` (by symptom: `docs/guide/index.md`); §7 = `docs/guide/vu0.md`.

---

# Decompiling functions — the procedure

For an agent that has to turn a batch of functions of one unit into matching C.
Everything runs in the toolchain container through `tools/dk.sh` (Git Bash) or
`.\tools\dk.ps1` (PowerShell). How the build works inside: `docs/build.md`.
Compiler facts: `docs/compiler.md`. Unit map: `docs/segments.md`, `config/file_map.csv`,
`config/functions.csv`. Files the tools read must be inside the repo (the container only
sees the repo): keep scratch files in a git-ignored `scratch_<name>/` folder.

## 0. Once per checkout

```sh
tools/dk.sh --build                                  # toolchain image (pinned tools, incl. mwccgap)
.venv/Scripts/python tools/extract_iso.py "Samurai Warriors 2 (USA).iso" disc
tools/fetch_compilers.sh mwcps2-3.0.1b210-060308     # the one compiler the build uses
tools/dk.sh python3 configure.py                     # splat split + build.ninja   (~20 s; docs/build.md)
tools/dk.sh ninja                                    # must end with the OK line  (~11-14 s)
```

The gate for everything below is this line from `tools/dk.sh ninja`:

```
OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches disc/SLUS_214.62 (2739504 bytes)
```

## 1. Pick the work

- Units and their functions: `config/file_map.csv` (`.text` rows), `config/functions.csv`
  (`tu_name`, `size`, `class`). Only `class = mwcc` functions count; GCC library code
  (`gcc`) and hand-written asm (`asm`) stay assembly.
- Good starting points: small integer-only functions with few calls
  (`docs/segments.md`, "First-target candidates"). Work through one unit at a time:
  decompiling a unit's functions together lets you share its types and statics.
- **What next, by twins (batch 273):** `tools/dk.sh python3 tools/next.py [-n 40] [--state
  untried,parked] [--unit U] [--max 0x400]` - every function not matched yet (untried, parked with
  its triage score / class, staging, asm unit) with its nearest matched twin, best first by
  similarity x size (twins under 0.40 last); `tools/twins.py <func>` for one function's twins.
- **Overview of a unit:** `tools/dk.sh python3 tools/funcasm.py --unit SecretsScene` - one
  line per function: address, size, `C`/`asm` (still an `INCLUDE_ASM` line), number of calls,
  `VU0` (uses COP2: write it with `include/vu0.h`, section 7), `FPU`, and the class if not `mwcc`.
- **Read a function:** `tools/dk.sh python3 tools/funcasm.py 0x1F90B0 [0x1F9200 ...] --refs`
  (addresses or names). Compact view: `ADDR  mnemonic operands`, a delay-slot instruction
  indented one more space, labels `.L<addr>:`, alignment nops after the end dropped. Line
  ends note the section of each data symbol and the address of renamed symbols, raw
  `OFF($gp)` and unpaired `lui` constants (`--raw` turns the notes off). `--refs` lists the
  symbols used and which are gp-relative. `--full` prints splat's lines, `--path` only the file.
- **Everything to start a function in one call (batch 273):** `tools/dk.sh python3 tools/card.py
  0x1F90B0 [func_X ...] [--skip asm,m2c | --only callees,twins]` - size / unit / file-map row /
  state, the parked header, the nearest matched twins (`tools/twins.py`: edit distance over the
  opcode sequence) and unmatched siblings, the `models` part (batch 293: matched functions of the
  own unit that share its caller or three callees, and C functions of other units that call its
  rarest callees, with the number of callers of each), each callee's declarations (`DISAGREE` when they
  differ), the callers, the data with its users, the asm and the m2c draft. Use it instead of
  separate funcasm / m2c / refs / users calls.
- Who else uses a symbol (static or global?): `tools/dk.sh python3 tools/refs.py D_0043F460`
  (or an address) - functions grouped by unit. Many symbols in one scan, or the callers of every
  function of a unit (the "who calls whom" check of a boundary or of linkage):
  `tools/dk.sh python3 tools/users.py --unit-funcs tu_001DB650` / `tools/users.py SYM ...`
  (batch 112's tool, in tools/ since batch 113).
- **Store sequences** (big init / set-up blocks): `tools/dk.sh python3 tools/store_decode.py
  0x2A3A10 [--src src/<unit>.c [--variants v.c [--side NAME]]]` - the stores in order as
  `target = value` lines, original vs ours (§6 "SceneTitle (batch 56)", usage in its docstring).

## 2. Make the unit a C unit (first function of a unit only)

1. Add one line to `config/units.csv` (address order): `name,c,text,,,` with `name` = the
   `file_map.csv` name without `.c` (`StateInitialize.c` -> `StateInitialize`, `tu_001F6F20`
   stays) and `text` = that unit's `.text` range from `file_map.csv`, e.g.
   `StateInitialize,c,0x161110-0x161620,,,`.
2. `tools/dk.sh python3 configure.py`. splat creates `src/<name>.c` holding one
   `INCLUDE_ASM("asm/nonmatchings/<name>", func_XXXXXXXX);` line per function, and the
   per-function asm in `asm/nonmatchings/<name>/`. Build: `tools/dk.sh ninja` -> OK.
   (Nothing is decompiled yet; mwccgap puts the assembled functions into the MWCC
   object, so the output is unchanged.) `src/<name>.c` is ours: commit it.
   configure.py may print `Rodata segment '...' may belong to the text segment '<name>'`:
   harmless splat noise.
3. **Promoting a harness-only staging file** (`staging/<unit>.c`, written from scratch with a
   `//@` tag per C function, placeholder comments for asm ones; first done for ModelSugo6,
   batch 46, `docs/notes/batch46.md`): put the rodata range the staging notes name into the
   `units.csv` row *before* configure (C literals / jump tables need it; a harness agent computes
   it with `tools/dk.sh python3 tools/rodata_range.py --staging staging/<Unit>.c`, batch 81 -
   section 5), run configure, then
   build `src/<unit>.c` from the staging file with a script: keep everything, replace each
   placeholder by the function's `INCLUDE_ASM` line, move each parked `#if 0` block to
   `nonmatching/<unit>/<func>.c` as a `--variants` file (helpers above the `//@` tag, then
   `//== best`) and leave `INCLUDE_ASM` there; compare the resulting function order with the
   skeleton's `INCLUDE_ASM` list (it must be identical). `--data` on the new file, then
   `ninja`; header moves come after, one verified step at a time. The staging file stays as
   it was while other staging agents may read its types, and is deleted once the unit is
   verified in the build (PartsSugo6, batch 55: `.rodata`, `.data` and `.sdata` ranges all set
   before configure, OK at the first build; then each header switch = one `--data` run).
   **Tool (batch 60): `tools/dk.sh python3 tools/promote.py <Unit>`** does the merge for the
   one-line placeholders the staging agents write (`/* func_X: asm */`, `/* func_X: asm --
   PARKED <why>, staging/nonmatching/<Unit>/func_X.c */`): it reads configure's skeleton
   `src/<Unit>.c`, checks the function order and overwrites it (`--check` only compares). Then
   `mv staging/nonmatching/<Unit>/*.c nonmatching/<Unit>/` (already `--variants` files), `--data`,
   `ninja`, the header moves, `tools/verify.sh`, and delete `staging/<Unit>.c` - it may define
   helpers that clash with what the moves put into headers. When a header gains a type or an
   inline, re-run the parked `nonmatching/` files of the units that include it: standalone ones
   with a local copy of the same name stop compiling (batch 60 fixed seven).
   **A group of plain files (batch 271): `tools/dk.sh python3 tools/promote_group.py tu_A tu_B
   ... [--dry-run]`** (a row is `name` = its one file-map `.text` row, no data, or the full
   `units.csv` row `name,c,0xS-0xE,data,rodata,sdata` - always the full row when the file-map
   name has a suffix, `tu_00103060_pad_multitap`; `--rows FILE`): checks the rows (a range off
   the rows' borders is refused - a boundary change goes alone, by hand; a range over several
   whole rows only with **`--join`** (batch 283; `--note TEXT` for the evidence): the rows become
   one file-map row, the other sections' rows of the joined names are renamed, a superseded
   `staging/<old>.c`'s parked files move along and each one that is BROKEN afterwards gets a
   WARNING line - its context is the old file's), inserts them in address order, sets the file-map names and tu_names below, runs
   configure **once**, then per unit `promote.py`, the move of `staging/nonmatching/<Unit>/` to
   `nonmatching/<Unit>/`, `--data`, `check_parked.py` on the moved files, and one
   `static_scan.py` for all; it prints one table (C / asm, match, data, parked scores, static
   candidates, LABELS) and details only for what is not clean (exit 0 = all clean); a function
   that only an `INCLUDE_ASM` function of its unit calls is "stays global (asm caller)", not a
   candidate (`static_scan.py`'s ASM lines, batch 283). It never
   makes a function static, edits a header, deletes a staging file or commits. Two files took
   33 s, the commit's check after it 66 s (batch 271; before: about 410 s per file).
   **Names (batch 255):** at every promotion make the unit's row name in `config/file_map.csv`
   (every section's row of the unit) and the `tu_name` of its functions in
   `config/functions.csv` equal to the unit's name (`tu_0023A040_memcard` -> `tu_0023A040`):
   `tools/static_scan.py` finds a unit's functions by the tu_name and lists no candidate for a
   unit whose functions still carry the old name (batch 253).
   **The `layout` line of `--data` (batch 255)** says where the build will put the unit's C
   data: the object's sections of one name (`.rodata`, `.data`, `.sdata`) laid out the way the
   linker does it (object order, each at its own alignment) from the first one whose original
   address is known, each compared with the original's address. `layout .rodata OK  3 items
   from 0x37c4c0: +0 +0x30 +0x50` = every C item lands at its original address. `layout
   .rodata GAP  <item> here 0x37c50c (+0x4c), original 0x37c510 (+0x50): 4 bytes ...` = the
   build puts that item (and everything after it) 4 bytes early, **unless an asm item fills
   the gap**: in a `src/` unit the line then names it (`the asm item jtbl_X starts there (the
   build fills them)` - the jump table of an `INCLUDE_ASM` function or an `INCLUDE_RODATA`
   item; five units in the build have such a line and are fine). A GAP with no asm item
   there is a C item that needs the original's size or alignment (batch 253: tu_0023A040's
   1-byte `""` after a jump table, 4-aligned in the C, 8-aligned in the original - fixed with
   `static const char s[8] = "";`, section 6 batch 164); in a staging file no asm is known,
   so check the original's data at the gap's start (`tools/funcasm.py`, the asm data file)
   before the promotion. A unit with one C item per section name has no line. Report only:
   the word DIFF is never in it, so `tools/harness_all.py` and `tools/verify.sh` ignore it.
4. **Parked files and variant files (tools, batch 67).**
   - `tools/check_parked.sh [paths...]` (Git Bash; ~10 s for all 78 files): compiles every
     `nonmatching/**/*.c` the way its header says - a `--variants` file (`//==` lines) against
     `src/<Unit>.c`, a standalone file (`#include "common.h"`) by itself, a bare function
     ("paste it over the INCLUDE_ASM line") as a one-version variants file against the unit -
     and prints `OK <score>  <file>  [mode]  header <score in its comment>` or `BROKEN <file>
     <first error>`, then a count. Report only (exit 0), not part of `tools/verify.sh`. Run it
     after every shared-header change and repair what it reports (usually a dropped duplicate
     declaration). `OK MATCH` = a parked attempt that matches as it is (Stage 0x195130 /
     0x1954B0 do, but only with a static C callee in the same file - read the header).
     `staging/nonmatching/<Unit>` paths work too (against `staging/<Unit>.c`; since batch 73 also
     for a function that is still a promote.py placeholder comment there - no scratch copy with a
     tagged stub needed).
   - `tools/dk.sh python3 tools/gen_variants.py T.c [NAME=k1,k2 | NAME='*' ...] -o v.c` writes
     one `--variants` file with every combination of the chosen spellings: the template has a
     `//%% BASE` section (the function with `@{NAME}` placeholders), one `//%% NAME key` section
     per spelling (the first key of a part is its default) and `//%%perm NAME` sections whose
     lines (or `//--`-separated blocks) are permuted (keys = item orders `0123`, `1023` ...;
     `'*'` = all). `--list` shows the parts; more than `--max` (200) versions is refused. Full
     format in the script's docstring; §6 "Variant generators" says when it pays off. A
     placeholder in the template's head (the text before the first `//%%` line: prototypes,
     inlines) is expanded per version too since batch 73 (the head then goes into every version;
     its `//@` tag stays shared); an unknown `@{NAME}` there stops the tool with the line.
     `tools/join_variants.sh T.c out.c "A:SEL" "B:SEL" ...` (batch 93) writes several selections
     of one template into one `--variants` file (names prefixed `A_`, `B_`): vary each region of a
     large function alone, read each region's best key off one run, combine them in the next.
   - `tools/dk.sh python3 tools/harness_all.py [files...]`: `mwcc_try.py --data` on every
     `src/*.c` in parallel (~5 s; one line per unit that is not clean) - the quick check between
     header moves; `tools/verify.sh` once at the end. `tools/dk.sh python3 tools/local_protos.py
     src/<Unit>.c`: the unit's local prototypes of other units' functions with owner, C / asm,
     defined-in-C, headers and other src copies - the worklist of a header clean-up.
   - (batch 73) `tools/dk.sh python3 tools/apply_variant.py src/<Unit>.c v.c NAME`: writes version
     NAME of a variants file into the unit (the same text mwcc_try compiled; the `//@` tag goes
     directly above the definition, the version's helpers / typedefs above it - move them to the
     unit's lists afterwards). `--func-only` (batch 93) takes only the function (definition line to
     the first `}` in column 0) and lists the head lines it left out - for fix files whose head
     repeats the unit's own typedefs / externs. Since batch 283 it leaves out the comment blocks at
     the top of the file (a parked / fix file's header; `--keep-comment` takes them; since batch 299 a
     later block right above a code line stays with that code) and refuses an
     option it does not know. (batch 283) `tools/dk.sh python3 tools/check_fixes.py [--apply]
     [FIX.c ... | DIR] [--unit-file F] [--keep DIR]`: the fix files of `staging/fixes/` (default)
     per unit in address order into a copy of the unit (`scratch_chkfix_*/`) with apply_variant's
     code, minus the old parked markers right above each function and the head items the unit
     already has above it word for word ("dup"), a global prototype made static for a static fix;
     one `--data` of the copy and one of the unit as it is: MATCH / `diff N%` / CLASH (a name the
     head defines otherwise, or the compile error the fix brings in - found by adding the fixes
     one by one) per file, and per unit what got worse plus "new data items" (a range for
     `config/units.csv`). `--apply` puts in each unit whose fixes all match and whose copy is clean,
     deletes the fix files and the parked files `nonmatching/<Unit>/func_X.c`,
     `staging/nonmatching/<Unit>/func_X.c`, `staging/improved/<Unit>__func_X.c`, prints the paths
     for the commit script. The scratch `chk.sh` of batches 279 / 288 did this by hand. `tools/dk.sh python3 tools/case_stores.py 0xADDR --reg s1=W:0x5C1D30
     --reg s0=O:0x5C1830 --rec W.lerp=8,0x14,22 --rec O.lerp=0x10,0x14,1 --member W.phase=0x1C0
     ... [--base W:0x5D2E10 for a block no register holds] --draft [--nonzero]`: a phase switch / store blast per label block (jump-table cases
     named), each store as `name = value`, the records in last-store order, and with `--draft` the
     interpolator commands as C (`ss_put` / `ss_at` / `ss_to`, calls at their place) - SceneStageSel
     0x2B5D10's 877 instructions matched in 3 runs from its draft (§6 "SceneStageSel (batch 73)").
   - (batch 76 / 77) `tools/od.sh scratch_x/m.c [func ...]` (Git Bash): compiles a minimal-test file
     (any `//@ name 0xADDR` tag) with the build's MWCC and prints the objdump of its functions - for
     "what does MWCC emit for form X" questions without a real function (§6 "Scheduling order of
     independent chains").
     (batch 96 / 97) `tools/dk.sh python3 tools/od_regs.py scratch_od/k_<file>/dis.txt -g REGEX`
     prints per miniature function the instructions matching REGEX on one line (which register
     each value got; without `-g` it groups identical functions and diffs the groups);
     `tools/dk.sh python3 tools/scan_regonly.py SCAN [0.8]` reads `tools/scan_parked.py` output and
     lists the parked functions whose diff is (nearly) all register names.
   - (batch 217) `tools/dk.sh python3 tools/untried.py`: per C unit the `mwcc` functions still
     `INCLUDE_ASM` with no `nonmatching/<unit>/<func>.c` (untried count, bytes, how many under
     0x400 / 0x900) and the parked count / bytes; `--list [--max 0x400] [--unit U ...]` lists the
     untried ones by size with the VU0 / FPU flags (`--parked`: the parked ones).
   - (batch 273) `tools/check_parked.sh --triage` (= `tools/dk.sh python3 tools/wall.py --md
     docs/parked_triage.md`, ~35 s) rebuilds `docs/parked_triage.md`: every parked file of
     `nonmatching/` and `staging/nonmatching/` with its score and mechanical class (1 referent,
     2 calls, 3 flow, 4 regs / order / code; the first test that differs) and the totals per class.
     `tools/wall.py [paths]` prints the same as one line per file. A row whose function is not
     open says so first (batch 283): `WAITS:` a matching fix in `staging/fixes/`, a better version
     in `staging/improved/`, or the file matches as it is; `STALE:` the function is C now.
   - (batch 283) `tools/dk.sh python3 tools/tidy_comments.py [--apply]`: stale comments in `src/`
     - parked markers of functions that match now (dropped), parked paths that moved (corrected),
     `(asm)` marks on callees that are C now (their unit's file); comments only.
     `tools/staging_order.py staging/<Unit>.c`: the `//@` tags and placeholders in address order
     (`tools/verify.sh staging/<Unit>.c` runs it and fails on it).
   - (batch 277) **A `[regs]` miss: ask the colouring model before any order sweep.**
     `tools/dk.sh --study python3 tools/regwhatif.py src/<Unit>.c func_X [--variants v.c
     --version NAME]` (or a parked file: `... tools/regwhatif.py nonmatching/<Unit>/func_X.c`;
     1-5 s a function) captures the compiler's virtual registers and interference graph for the
     function (`tools/regcapture.py`, GDB + the pinned mwccps2-debugger), maps each register of
     ours to its virtual and the original's register there, and prints `=> renumber: number rA after rB / swap
     rA and rB` (each virtual with the place it is first set - find it in the C, then apply the
     "Register numbering" block of section 6), `=> no renumbering: the interference graph differs
     - <why, where>` (no declaration-order sweep can work: change what is live, not the order),
     `=> not a colouring question` (commutative operands in the other order) or `no single move or
     swap`. It also names instructions that sit in the other order. Study image once per machine:
     `tools/dk.sh --build-study` (docker/Dockerfile.study; the toolchain image is unchanged).
     Without `--version` it takes the version `mwcc_try.py --brief` scores best (batch 283); a
     variants file outside `nonmatching/<Unit>/` (`staging/improved/`, a fix file) goes in as
     `regwhatif.py src/<Unit>.c func_X --variants FILE [--version NAME]`.
     (batch 299) `--passes [N=M ...]`, given last: the trace of the colouring passes when the
     verdict stops at "the graph differs" (the method of `docs/notes/batch306.md` Part C). A value
     stuck in pass 1 is coloured among the first and gets a low register; one with 25 or 26
     neighbours left needs one neighbour less (two values made one, a local dropped). `N=M` (float
     class `fN=fM`) moves value N after M and counts how many registers then agree.
   - (batch 283, from study 294 Part B) **An `[order]` miss: read the PCode stages** that
     `regwhatif.py ... --keep DIR` saves (`000001-codegen_entry`, `000005-before_scheduling`,
     `000006-after_scheduling`, `000007-before_register_allocation` ... `.pcode.txt`): they show
     which statement each store / `lui` came from, whether the order is already in the tree
     (codegen entry: a local's last definition stays in place, common subexpressions become temps
     before the statement that first uses them) or made by the scheduler (a store's PCode flags),
     and so which change can move it - the deciding tool of all three functions of that study.

## 3. The loop for one function

1. **Draft:** `tools/dk.sh python3 tools/m2c.py 0x1F90B0 --ctx`
   (m2c `mipsee-mwcc-c`; `--ctx` feeds it the unit's C file for types and prototypes;
   extra m2c options after `--`, e.g. `-- --valid-syntax`; the function's jump tables are
   copied in from the asm data files automatically). Known m2c gaps:
   - it assumes o32: arguments 5-8 (EE EABI: `$t0`-`$t3`) are missing from calls and
     signatures; m2c.py renames reads of unset `$t0`-`$t3` to `arg4`..`arg7` (add them
     to the parameter list), outgoing arguments 5-8 of calls you read from the asm;
   - VU0 macro ops, `lqc2/sqc2`, `min.s/max.s`, `vsqrt` stay as
     `M2C_ERROR(unknown instruction ...)` (replace each VU0 block by its `vu0.h` helper,
     section 7); the EE accumulator ops (`mula.s`, `madd.s` ...)
     are rewritten with `$f31` as ACC so the arithmetic shows;
   - `Read from unset register $tN` after a call: a value kept in a temp register
     across the call; use the variable from before the call;
   - conversions: m2c.py rewrites the unsigned int -> float branch to `(f32) (u32) x`; a
     compare with `2.1474836e9f` around two conversions is float -> unsigned, also just the
     plain cast (`(u32)f`, `(u8)f`).
2. **Write the C in place**: replace the function's `INCLUDE_ASM(...)` line in
   `src/<unit>.c` with the function, and put a tag line right above it:
   `//@ func_001F90B0 0x1f90b0` (the harness reads these).
3. **Compare** (about 1.5 s per run):
   ```sh
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_001F90B0          # MATCH / n bad
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_001F90B0 --short  # only differing lines
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_001F90B0 --diff   # whole side by side
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c --data                    # every //@ function + its data
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c --variants scratch_x/v.c  # several versions, one line each
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_001F90B0 --brief  # score + class + first diverging rows
   ```
   `--brief` (batch 273; works with `--variants` and `--data`): each line ends with the class of
   `tools/wall.py` - `[referent]` (only targets / immediates differ: a declaration or a constant),
   `[calls]`, `[flow]`, `[regs]` (same instructions, other registers or stack slots), `[order]`,
   `[code]` (instructions added / missing) - and the rows around the first difference follow (of
   the best version only); on a whole file only the functions that do not match get a line, and
   `--data` shows only what is not clean. Prefer it to `--short` / `--diff` for a first look.
   `--opdiff` (batch 283; with `--variants` of the best version) aligns the two functions on the
   mnemonics only (difflib) and prints each stretch where they differ (`-` only in the original,
   `+` only in ours, `!` another mnemonic) with `ours has more / lacks`: for a `[code]` miss of
   one or two instructions in a large function, where `--diff`'s opcode + register alignment
   pairs the wrong rows after a register change.
   The harness compiles the file exactly as the build does (compiler and flags from
   `config/compiler.txt`, `-I` the source's directory and `include/`), takes the
   function's bytes and compares them with the game, masking relocated fields. `MATCH*` =
   matches but one symbol would need two addresses (usually a wrong extern) - fix it.
   Since batch 75 the HI16/LO16 pairs are taken in `.rel.text` table order (MWCC writes each
   HI16 directly followed by its LO16s; GNU ld pairs them the same way), so a block that
   straddles a 0x10000 `%hi` boundary (StatePostBattle's `.bss` struct: members from 0x3E0 on
   have `%hi` 0x5A, the rest 0x59) no longer gives a false `MATCH*` (before, each LO16 was paired
   with the last HI16 of the symbol in offset order). A `MATCH*` now really means that the
   original's addresses imply two different values for one of our symbols: a wrong extern, a
   member offset that differs from the original's layout, or one of our symbols standing for
   two of the original's objects.
   Per function: `orig` = the original's length in instructions (exact, from
   `functions.csv`), `comp` = yours, `bad` = differing + unpaired instructions, score =
   equal instructions / the longer length.
   **Labels (batch 235):** the comparison masks relocated fields, so stores / loads / calls to
   two separate labels in swapped order still say MATCH; under such a function mwcc_try prints
   `LABELS: +off SYM (its address) where the original has ADDR` (report only: score, status and
   exit code unchanged; `harness_all.py` shows it as a `LABEL` line). Every function in the build
   is silent; fix the order before building (sc_ctrl 0x1851C0's chained float store).
   **The code comparison never looks at data**: a wrong string literal still says MATCH.
   `--data` compares every data item of the object (literals, jump tables, defined
   variables) with the game's bytes at the address the original code uses for it
   (`data OK` / `DIFF` with both byte strings / `??` = address unknown) and makes the exit
   code non-zero on a DIFF.
   **Variants** (most fixes are register or order details: try 4-8 forms per run): a file
   with versions of one function, each after a line `//== NAME`; text before the first
   `//==` (extra externs, helpers) goes in front of every version, and a `//@ func_X 0xADDR`
   line there (or `-f func_X`) names the function. Each version replaces that function's
   `INCLUDE_ASM` line or its tagged definition in `src/<unit>.c`; the rest of the unit stays:
   ```c
   //@ func_001FA5E0 0x1FA5E0
   //== if_else
   int func_001FA5E0(int id) { int i; if (id == x) i = 0; else i = 1; return f(i); }
   //== flag_first
   int func_001FA5E0(int id) { int i = 1; if (id == x) i = 0; return f(i); }
   ```
   prints one line per version (`NAME  status  n bad  comp N  score`, or `COMPILE ERROR`
   with the message) and `best: NAME`; `--short` adds the differing lines of each version.
   **Many copies per compile (batch 277):** from 8 versions on, the versions go as renamed copies
   (`NAME__vK`, up to 64 per compile, the compiles in parallel) into one unit text each, so a sweep
   of 120 versions costs about one compile's time; the best version and the MATCH ones are compiled
   again alone (that is the line printed; the `multi:` line says what ran). `--single` (or
   `MWCC_TRY_SINGLE=1`) = one compile per version as before; `--multi` = copies below 8 versions.
   Measured: 120 / 174 / 116 versions in 3.5 / 3.2 / 4.6 s instead of 11.9 / 14.9 / 10.4 s, every
   line the same. So a pragma sweep (`tools/pragma_variants.py --set all`) is cheap: run it early.
   In a staging file the insertion point may also be the function's promote.py placeholder
   comment (`/* func_X: asm */`, `/* func_X: asm -- PARKED ... */`, batch 73).
   Keep the `//@` tag directly above the function's own definition: a `static inline` helper
   placed between the tag and the function is taken as the tagged definition, and every
   variant then fails with `object ... redefined` (batch 33).
4. **Full build:** `tools/dk.sh ninja` -> the OK line. If it fails:
   - `cc.py: the compiled C emits data in .rodata ...` -> the function owns data, see
     section 5;
   - link error `undefined reference to D_XXXXXXXX` -> the address you used is not a
     symbol in the asm (e.g. the middle of a struct): use the containing symbol plus an
     offset (mind the `%lo` folding rule, section 6), or add `D_XXXXXXXX = 0xXXXXXXXX;` to
     `config/symbol_addrs.txt` (the next `ninja` re-runs configure.py);
   - `FAIL ... first difference at ... nearest symbol ...` -> the symbol named is where
     the bytes start to differ; usually a function in your unit that does not match yet,
     or data placed at a wrong address. A first difference at `_start + 0x11C` with the
     build 16 bytes short = a section came out 16 bytes shorter (rodata spacing, section 5,
     or the end-of-text case below).
   - link error `undefined reference to '__fixunssfdi'` (or another `__` runtime helper):
     MWCC calls libgcc helpers by their own names (`(u64)` of a float -> `__fixunssfdi`). Name
     the game's copy in `config/symbol_addrs.txt` (`__fixunssfdi = 0x124A58; // type:func`,
     batch 18; find the address from the original's `jal`).
   - link error `undefined reference to 'fptodp'` (batch 50): a call of a float-taking function
     with no prototype in scope (an asm function you never declared) - MWCC promotes the float
     arguments to double. Declare the callee; `mwcc_try.py` does not catch it (the function just
     compares badly: 03C0 / 0C70 went from MATCH to 15% when their callees went back to asm).
   - Header edits rebuild every C unit (fixed in batch 52; `docs/build.md` "Dependencies").
     Batch 50's OK line with a broken header came from a header **created after the last
     configure.py run**: the build lines list only the headers present at configure time.
     Now each compile also records all `include/*.h` / `*.inc` and `src/*.h` that exist at
     that moment, so no `touch` is needed; a header edit costs a ~28 s rebuild of all 52 C
     units (`mwcc_try.py` is unaffected: it always compiles).
   - `File includes ASM asm/nonmatchings/<unit>/func_X.s that does not exist` after putting
     an `INCLUDE_ASM` line back -> run `tools/dk.sh python3 configure.py` (splat only writes
     the .s of functions that are INCLUDE_ASM at configure time).
   - The last function of the main text segment (SceneChapterTitle 0x3560D0, before
     `main_DATA_START` 0x356100) carries 16 zero bytes of padding in its asm; compiled from C
     the text ends 16 bytes early. Solved (batch 8): configure.py inserts `. = ALIGN(0x20);`
     before `main_TEXT_END` in splat's linker script; the function is C now.
5. **Progress:** `tools/dk.sh ninja progress` (headline % + table of C units).

### Done = all three

- [ ] `mwcc_try.py src/<unit>.c --data` says `MATCH` for the function and no `data DIFF`
- [ ] `tools/dk.sh ninja` prints the OK line
- [ ] `tools/dk.sh ninja progress` counts the function (it counts every function of a C
      unit that is not an `INCLUDE_ASM` line)

At the end of a batch, one command checks all of this for the whole build and commits
only if it passes: `tools/commit_batch.sh build <N> "<what>"` (a staging file:
`tools/commit_batch.sh staging <N> "<what>" staging/<Unit>.c`). `tools/verify.sh` is the
same check without the commit. Agents commit only through that script — the rules are in
`docs/agent_brief.md` §6.

## 8. A function that will not match

After reasonable effort (roughly: an hour of attempts, or the same 1-3 instructions
wrong for many variants):

1. Put the `INCLUDE_ASM` line back in `src/<unit>.c` (the build must stay OK).
2. Save the best attempt as `nonmatching/<unit>/<func>.c` (repo root, committed): the C
   with `#include "common.h"`, its externs and the `//@` tag, so
   `tools/dk.sh python3 tools/mwcc_try.py nonmatching/<unit>/<func>.c --diff` re-runs it.
   At the top, a comment with the result (the harness line: `n bad`, `orig`/`comp`, score),
   what differs (register swap, instruction order, a missing `andi`...) and what was tried.
3. Move on. Do not hold up the rest of the unit.

**Open mismatch classes** (no fix known: park without spending more runs; a new idea goes into a
study first). The details are in the §6 blocks named:
- the value the colour rule wants first feeds the block's own branch; a preset 0 / 1 flag; a
  constant assignment in a switch block ("Register colour of two live values (batch 84)", Open (a),
  (c), (d)). (A loop counter against a compiler-made pointer IV is half open: where the original has the
  counter in the lower register, a later web of the counter beats the IV - "Register numbering",
  the study 224 idioms; tu_00250FD0 0x252270. Where the original has the counter in the HIGHER
  register: block-local arm pointers live across calls declared at the head before the counter
  (study 232 idiom 1, tu_001E2F60 0x1E44D0); without such locals - tu_00167600 0x168AD0 - no
  form is known.)
- a pinned load the original keeps after a `beq; nop` while ours fills the delay slot ("Scheduling
  order of independent chains", SceneCharaSel 0x2AD970);
- a duplicated expression the original does not CSE (two cases solved by the variable reassigned for the
  second use: a product `t = t * t;`, tu_0017DAE0 0x17DAE0; a clamp's division in both arms of an if /
  else, StatePostBattle 0x22BD20, batch 311); a 0 / 1 value with
  branches next to a keep-max that needs rebuild-conditionals (0x22BEA0, "Batch 83");
- (batch 88) **an unconditional `b` whose delay slot the original fills from the target**: `b
  join+4; sll v1, a0, 4` (the join's first instruction copied into the slot), ours `b join; nop`.
  The same source matches the sibling whose join starts with a `lui` (the original leaves the nop
  there). StgAmbient 0x2210F0: solved in batch 322 (the `b` went to the empty exit block of an
  inline; the `if` around the call moved into the inline). tu_00346AD0 0x346ED0: solved in batch
  309 (an `if (0)` block in the loop). Lead (batch
  155): in tu_002E9440 0x2EA910 the same `b J+4; <J's first insn>` came from a branch to a label
  that two paths share (`default:` placed on a `set:` tail that another case reaches by `goto`)
  instead of a separate copy of the statement - try that shape first.
- (batch 89) **a scissor word whose terms the original computes in the other order** with a
  term kept for a second word: MiniMap 0x2191D0's fl.b3 arm computes y1, x0, then y0 (reused by
  the second word); ours y0 first. Pins, locals, hand-written OR orders and an inline did not move
  it (93.6%, `nonmatching/MiniMap/func_002191D0.c`).

## 9. When unit boundaries change

`config/file_map.csv` can be regenerated (`tools/segmap.py`) and units merged, split or
renamed. Asm units follow automatically (configure.py reads the map). For a C unit:

- configure.py prints `note: <unit>: 0x... is not a unit boundary in config/file_map.csv`
  when a `units.csv` range no longer lines up; it keeps building with the units.csv range
  (map units around it are clipped), so nothing breaks until you act.
- To follow the map: change the line in `units.csv` (name, range), rename the C file to
  the new name, run configure.py. Functions that left the range: delete their lines/C
  (move the C to the other unit's file). Functions that joined: configure.py prints
  `WARNING: func_X lies in <unit> but src/<unit>.c has neither its INCLUDE_ASM line nor
  a definition` - add `INCLUDE_ASM("asm/nonmatchings/<unit>", func_X);` lines in address
  order. A new C file for a range can always be had by moving the old one away; splat
  then writes a fresh one and the C functions are pasted back over their lines.
- Splitting a real file in two at a map boundary still matches (data order is kept);
  merging two units into one C file also works as long as the INCLUDE_ASM lines stay in
  address order. Batch 107 merged 24 map units (three of them C) into one C unit
  `tu_00300360` this way, sha1 OK at the first build: one `units.csv` row; configure's fresh
  skeleton for the new range (old C files moved away first) as the order reference; the old C
  bodies in address order with their `INCLUDE_ASM` paths renamed; one copy of each clashing
  type / prototype; the file map's `.text` rows joined, its data rows renamed / split (configure
  reads only the `.text` rows), `config/functions.csv`'s tu_name set for the range
  (`docs/notes/batch107.md`). A static function in C may be called by `INCLUDE_ASM` functions of
  the same unit (the `jal` links to the local symbol).
