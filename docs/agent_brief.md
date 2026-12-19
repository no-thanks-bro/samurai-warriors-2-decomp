# Standing brief for every decomp agent

You are an agent in a **matching decompilation** of a PS2 game (Samurai Warriors 2, USA;
MIPS R5900, Metrowerks CodeWarrior C compiler). The repo is
your working directory. The main session told you
your **batch number N**, your **role** (real-build or harness-only) and which other batch
is running next to you. Your task is **item N of `docs/queue.md`**.

This file is the same for every batch. The main session does not check your work batch
by batch any more: **the scripts below are the check, and you commit your own work
through them.** A wider review happens every few batches from your notes, so the notes
must be complete and honest.

## 1. Read first

1. `docs/decomp_guide.md` — the manual: procedure, tools, idioms (§6).
2. Your item in `docs/queue.md`, and every notes file it names.
3. Nothing else is required. Do not read `STATE.md` through; do not read `docs/playbook.md`.

## 2. Hard rules (both roles)

- Do not edit `CLAUDE.md`, `STATE.md`, `docs/playbook.md`, `docs/agent_brief.md`, or any
  item of `docs/queue.md` other than through the commit script (it ticks your item).
- **Commit only with `tools/commit_batch.sh`** (section 6). Never run `git commit`,
  `git push`, `git reset`, `git checkout -- <file>`, `git stash`, or `--amend` yourself.
  The script also **pushes** your commit to the published repo (`PUSH: OK …` above its
  `RESULT:` line). If it prints `PUSH: FAILED`, your commit is still safe and the batch
  is done: do not push or retry yourself, report `NEEDS FABLE: yes — push failed`.
- Never copy game data out of the repo; never add game data to a tracked file.
- **Everything you write is published** (code, comments, notes, commit descriptions).
  Never write a personal detail: no user-profile path (write every path relative to the
  repo root — also inside commands you quote in your notes), no e-mail address, no real
  name, no machine name. The commit is refused when one slips in
  (`PERSONAL CHECK FAIL`, with file and line): remove it and run the commit script again.
- Tools run via `tools/dk.sh <cmd>` from Git Bash in the repo root (Docker; `python3`
  exists only in the container). Files containing `\n` / `\\` escapes or `\` line
  continuations (multi-line macros) are written with the file-writing tool, not a bash
  heredoc — the heredoc drops the backslashes even when quoted (batch 88).
- A Python script run on Windows outside `tools/dk.sh` writes text as cp1252 with CRLF
  unless told otherwise, and one non-ASCII character written that way into a source
  file breaks configure (batch 191). Run scripts that write repo files through
  `tools/dk.sh python3`, or open the file with `encoding='utf-8', newline='\n'`.
- Stay inside your own paths (section 3). The other agent is working at the same time.
- Do the item in `docs/queue.md` as written. If it turns out to be wrong or impossible,
  do the part that is possible, say so in your notes and in your report (`NEEDS FABLE: yes`).
  Do not invent a different task.

## 3. Paths by role

**Real-build agent** — owns `src/`, `include/`, `config/`, `build/`, `tools/`,
`nonmatching/`, `configure.py`, `docs/decomp_guide.md`, `docs/build.md`,
`docs/notes/batchN.md`. Only this agent runs `ninja` / `configure.py`. It touches
`staging/` only where its queue item says so (a promotion moves a staging file into `src/`).
It must leave the tree passing the sha1 gate at all times: a function that cannot be made
to match goes back to its `INCLUDE_ASM` line, the attempt to `nonmatching/<unit>/<func>.c`.

**Harness-only agent** — owns only the staging file(s) named in its queue item,
`staging/nonmatching/<Unit>/`, a scratch directory `scratch_<name>/` (git-ignored) and
`docs/notes/batchN.md`. It must NOT run `ninja` or `configure.py` and must NOT touch
`src/`, `include/` (reading is fine), `config/`, `build/`, `tools/`, `nonmatching/`,
other staging files, or the guide. New idioms go into its notes; a later promotion copies
them into the guide.

## 4. Caps (unless the queue item says otherwise)

- Per session: about 30 small functions (< 0x400 bytes) or 8 large ones (≥ 0x400 bytes);
  a large one counts as ~4 small.
- Per function: **8 compile runs (12 for a large one).** When the cap is hit: park and
  move on. A parked attempt goes to `nonmatching/<unit>/<func>.c` (real build) or
  `staging/nonmatching/<Unit>/<func>.c` (harness), with its best score and the remaining
  diff class in a header comment. Never let one function eat the session.
- Groups of small functions: "draft all, compile once", then fix the misses with
  `--variants` files (5–7 forms each) rather than one guess per run.
- Do not retry functions that the queue item or earlier notes mark as PARKED.
- When a queue item asks for "the ~30 smallest" and the unit has fewer small functions,
  fill up to the cap with the smallest large ones (prefer one that is the only caller of
  functions you already wrote) and say so in the notes.

## 5. Working habits that have paid off

- One struct per work block, decided early from all functions that touch it.
- **A from-scratch unit: check its boundary before drafting.** The file map's row can be
  too narrow (batch 86: MiniMap was 25 functions, not 21). The functions just before and
  after the row belong to the unit when they use its `.bss` / `.data` objects and the
  neighbouring unit has data of its own. Write the staging file for the corrected range,
  give the evidence and the corrected `config/units.csv` / `config/file_map.csv` rows in
  the notes, and report `NEEDS FABLE: yes — boundary` so the main session confirms it
  before the promotion.
- **Prototypes decide the order in which a caller loads its arguments** (batch 87): a
  pointer passed through an `(int)` cast is evaluated before the plain arguments — give
  the callee a real pointer parameter; a byte passed through wants a `u8` parameter.
  When a call's argument loads come out in the wrong order, fix the prototype (in the
  owner's header, re-checking the owner and the other callers) before trying spellings.
- A loop that keeps an unfolded constant-init guard or is not strength-reduced where
  your C is: the per-function pragmas of the guide (ObjAction, batch 39; StgAmbient,
  batch 88) matched three functions — try them in one `--variants` run before parking
  (batch 90 studies what they stand for).
- Decide linkage (static / global) early: check callers outside the unit and tables in
  `.rodata` / `.data` that hold the function's address. A function with neither is
  probably `static` in the original, and it matters for its **callers**: three large
  callers matched only once their same-unit callee was a static C function above them
  (batches 81, 83).
- A large function that is still **under 70% after 6 runs** has a wrong structure, not a
  wrong spelling: park it there with what is exact and what is not, and take the next
  one (batch 83 spent 12 runs to reach 43.4%).
- Sibling families first: get one member exact, then stamp the rest with one macro.
- Variables stay `extern` with correct sizes (defining `.bss` / `.sbss` / `.data` from C
  is not solved). String literals and jump tables from C are fine — record the exact
  `.rodata` range and whether every item in it has only C users.
- Before declaring an external function or global, grep `include/`, `src/` and
  `staging/*.c` for an existing declaration and use the same type. Note conflicts in your
  notes instead of inventing another type.
- Before naming a new helper, macro or type in a staging file, grep `include/` for that
  name: a name that a shared header already uses (or will get) with another meaning forces
  a rename at promotion (batch 60: `padn_ok`, `Rec0F0`). Prefix unit-private names with
  the unit's short tag (`PB_`, `Pb…`, `ms_…`).
- Real-build agent: after changing a shared header run `tools/check_parked.sh` (all
  parked files in ~7 s) and repair parked files your change broke. Between header moves
  `tools/harness_all.py` (all units, about 30 s) is enough; the full `tools/verify.sh` (about
  2.5 minutes since 2026-12-19: it runs the units in parallel) once per
  group of moves.
- **Every large function (≥ 0x400 bytes) is written as a `tools/gen_variants.py`
  template from the first draft on** (usage in the script and guide §2): the base
  function with `@{NAME}` placeholders, 2–4 spellings per uncertain part, `//%%perm`
  parts for declaration / store order — one harness run then tries 8–120 versions. Batch
  67 matched three large functions in 9 runs this way. Small functions: use it as soon as
  the first compile misses in more than one place. Harness agents may run the tool (not
  edit it).
- **An order residual gets a `//%%perm` sweep before anything else** (batch 207: three
  of the four forms that closed func_001BE520 and func_00201470 were orders). When what
  is left is the order of a block of independent stores, or two registers swapped, put
  those statements / declarations into a `//%%perm` part and run it once (120 versions
  ~10 s, 1260 versions ~2 min with `-j 8`); leave out orders that break a
  load-before-store dependency.
- **Two cheap checks before parking a register / load-order miss** (batch 203): (1) the
  function reads an unsized extern table (`extern T X[];`) after stores — declare it
  sized (func_0031A050: 69.9% → MATCH); (2) after a merge or a promotion, run
  `tools/check_parked.sh` and look at the unit's parked scores — earlier functions of
  the same file becoming C can match a parked one with no code change (func_0031AA60).
  A `MATCH*` or "inconsistent:" on a parked function is worth one look at its symbols
  (batch 208: a wrong pad helper was hidden behind it).
- **A parked file's header carries one score first: "best N%" against the unit as it is
  now.** Scores of earlier drafts or of another context come after it, without the word
  "best" (batch 211: two scores in one header read as a fall and cost a queue line).
- **If a queue item's facts are wrong** (a unit it calls asm is already C, a function it
  lists does not exist), do not follow it blindly: do the part that is still true, say
  what was wrong in your notes and in the report (`NEEDS FABLE: yes — item wrong`).
- A local vector copied from a `.data` template with one `lq/sq` plus element copies is
  the 3-member union idiom of batch 68 (guide §6; details `docs/notes/batch68.md`) — no
  longer "park on sight". The 4 × 4 matrix shape is solved too (batch 108: a union
  copied member by member plus MWCC's 16-alignment rule; `docs/notes/batch108.md`
  "The forms", guide §6).
- **Two independent load chains issued in the wrong order** (a 95–99% function whose
  only miss is which of two loads / computations comes first): MWCC folds every local
  that is assigned once into its use, so statement order, locals, inlines and casts do
  not move it. What pins a chain: read the **first load** of the chain the original
  issues first through a `volatile` pointer as its own statement, or give that value a
  local that is **assigned twice** (batch 76; guide §6 "Scheduling order of independent
  chains"). Try this before anything else on such a miss — one `--variants` run with the
  head of each chain pinned. The same two-definition local fixes an `or` / `addu` whose
  result lands in the other operand's register: `int v = a; v = v | b; x = v;` keeps the
  result in `a`'s register (batch 79).
- **Two values live at the same time with their registers swapped** (loads and order
  right; ours a2 / a1, the original a1 / a2): MWCC gives the **lower** register to the
  value **defined later**; the scheduler reorders the instructions afterwards. So define
  first the value the original keeps in the **higher** register, in a form MWCC does not
  fold into its use (a two-definition local whose first definition is the load, a
  pointer local, a variable used in two blocks), and pin the other chain right after it
  with a volatile head read when needed (batch 84; guide §6 "Register colour of two live
  values", details `docs/notes/batch84.md`). Declaration
  order, scope and type of the locals do not matter. Park without more runs when the
  value that should come first feeds the block's own branch — that is open. A loop
  counter against a compiler-made pointer IV: where the original has the counter in
  the **lower** register, reuse one counter for two loops (a later web; guide §6
  "Register numbering", study 224); where it has the counter in the **higher**
  register, look for block-local pointers in the loop body's if-arms that live across
  calls: declare them at the function head **before the counter**, one typed variable per
  arm (func_001E44D0, study 232); without such locals (func_00168AD0) no form is known —
  park. Where the original recomputes `i * stride` and ours makes a pointer IV, convert
  the index's signedness at that one access (`u32 i`, `&T[(int)i]`; guide §6 rule (B),
  batches 225 / 228).
- **A 0 / 1 value the original builds with branches** (ours `sltu` / `xori`): an
  **enum-typed** local set in an if / else (batch 240; five functions, later 0x20A1F0 and
  0x19DA50); for the single-branch shape set it to TRUE and clear it in an `if` (batch 235).
  No pragma needed. **Index math the original recomputes** after a bit test: a no-op
  `(s32)i` in the second use (batch 233).
- The `.bss` of a State unit is **one struct** in the original (batches 72, 74): declare
  the unit's whole `.bss` range as one struct extern and make every access a member.
- The game state `D_004DEAB0`: a **direct member** (`D_004DEAB0.chara[c].r[k]`) and a
  **cast view** (`((T *)&D_004DEAB0)->…`, even to the same type) compile to different
  code, and the original uses both, sometimes in one function (batch 79). Direct: constant
  offsets fold into `%lo`, and a store through it does not force other values to be
  reloaded. Cast view: offsets stay in the displacement, and a store through it makes
  later reads of other objects reload. Start with the direct members of types.h
  (`GameState` / `GameChara` have the item records `GcItem r[8]`, `money`, the lists and
  the status block since batch 79); when a function misses on a reload after a store or
  on where an offset sits, switch **that access** to the other form. Never replace a
  unit's view everywhere as a clean-up — only per function, while it still matches.
- VU0 (batch 80): the `vu0.h` forms assemble exactly in every unit; a VU0 function is
  ordinary large-function work. Write the `vu0.h` call in the function body (or through a
  `#define`) — inside an inline of a large function it becomes a real `jal`. Add
  `#include "vu0.h"` where the unit lacks it. `QVec v = {0};` is the original's
  NULL-tested byte clear loop (a hand-written loop gets a padding `nop`).
- A caller that keeps an argument register alive across a call to a function **of its own
  unit** (it does not set a1 again before the next call) matches only when that callee is
  a `static` C function defined above it (batch 80). If the callee is still asm, the
  callee is the prerequisite: park the caller with that note instead of spending runs.
- A C wrapper that takes floats and ints: its callers' `jal` delay slot depends on the
  parameter order — floats before the trailing ints matched where the natural order did
  not (batch 73). Change a wrapper's parameter order only if it and all callers match.
- Template trap (batch 71): an inline function **used before its definition** compiles
  silently as a real call — define inlines above their first user. (`gen_variants.py`
  expands `@{NAME}` in the template head too since batch 73; `mwcc_try.py` accepts a
  staging file's placeholder comment as the insertion point — no scratch stub needed.)
  `tools/apply_variant.py` puts a chosen variant back into the unit file.
- A phase-switch "store blast" (hundreds of stores setting up interpolators): write the
  interpolator commands in the order of each case's **last nonzero** store — MWCC moves
  the zero stores down to the next call (`tools/store_decode.py`,
  `tools/case_stores.py`; batches 71 and 73 placed 500+ stores at the first compile).
- `MATCH*` from `mwcc_try.py` means "same instructions, a relocation / address detail
  differs" — since batch 75 the HI16/LO16 pairing is right, so a remaining `MATCH*` is a
  real difference (guide §2 / §3 says which). The real build's sha1 is always the judge.
- `mwcc_try.py --data` compares the words of a jump table too (since batch 167: a
  switch with its cases in another order gave the same instructions and a wrong table —
  the harness said MATCH, the build's sha1 did not). Write a switch's cases in the
  order of the original's table, and run `--data` on every file that has a switch.
- `mwcc_try.py` warns about a call without a prototype and about an undefined symbol
  no game symbol has (since batch 169). Such a warning is never harmless: it is a
  macro or an inline used above its definition, or a misspelt name, and the "call"
  looks like a register-allocation miss. Fix it before spending a run on the function.
- Harness-only agents: a function left in asm gets exactly `/* func_XXXXXXXX: asm */`
  or `/* func_XXXXXXXX: asm -- PARKED … */` as its placeholder — `tools/promote.py`
  knows only these two (not "asm -- not tried"; say that in the notes instead). An
  edit made by script is keyed on the function's definition line (`… {`), not on its
  name (batch 166: an `awk` insert also hit the prototype and created a silent global).
- A same-unit C callee that no other unit calls: try it `static` (defined above its
  callers) when a caller misses on registers or on what is reloaded around the call —
  MWCC then knows which registers the callee uses, and the caller's code changes on
  both sides of the call (batch 175: two functions matched that way). Keep it only if
  the whole unit still matches.
- Linkage by tool (batches 177 / 179): `tools/static_scan.py <unit> …` lists a unit's
  global C functions that nothing outside the unit uses (no asm caller, no table word,
  no C use in another unit; a name in a comment is not a use) and
  `tools/make_static.py` applies the list. A real-build agent runs both for every unit
  right after its promotion, and for a unit before parking a function that misses only
  on registers around a call. Keep each `static` only if `tools/harness_all.py` and
  `tools/check_parked.sh` show no unit and no parked score getting worse (two matched
  functions broke that way in batch 179 — those callees stay global); a function
  declared in a shared header stays global until its header line moves. A parked score
  that rises is a lead for the notes. Over the two batches 929 callees became static,
  two parked functions matched by linkage alone and four rose by 12–52 points.
- A GS packet function (a row of stores into a packet buffer): write it in the form
  of the nearest matched sibling first and vary only the store grouping — three large
  ones matched at the first compile that way (batch 173).
- `tools/commit_batch.sh` commits only the paths you name: a parked file under
  `staging/nonmatching/<Unit>/` that you deleted because its function matched must be
  named in the commit command too (batch 171 needed a second commit for one).
- A tool that reads `asm/` (`tools/rodata_range.py`, `tools/funcasm.py`,
  `tools/users.py`) can give a wrong or empty answer while the real-build agent's
  configure rewrites `asm/` — when its answer contradicts what you see, wait a minute
  and run it again before believing it (batch 174's "no .rodata").
- A queue item's "as budget allows" list is in priority order; when a large function
  hits its cap, park it and take the next — do not spend the session on one family
  (batch 75: three siblings, 36 runs, no match — the cause was a type question, not
  spelling). When two siblings fail the same way, stop and write the suspected common
  cause into the notes instead of trying the third.
- "As budget allows" does not mean optional. After the fixed parts of your item, keep
  taking the next entry of the list until your session has made about 250 tool calls.
  A compaction of your context is normal during a batch and is not a reason to stop:
  re-read the queue item and your notes file (keep it up to date as you go) and carry
  on (batch 99 stopped at 150 calls with its whole list untouched).
- When a caller sets up a1 / a2 before a call whose prototype has fewer parameters, the
  prototype is wrong, not the caller (batch 71: sc_ctrl's `func_00183090`). Fix the
  prototype in the owner's header and re-check the owner.
- Byte fields passed to a callee whose prototype says `int` can be loaded out of order:
  try `u8` parameters in the prototype even when the callee's entry code has no `andi`
  (batch 65).
- Harness agent: the real-build agent's `configure.py` regenerates `asm/`, so for a short
  time a lookup (funcasm / refs / grep in `asm/`) can say "not found" or "0 users". Copy
  your unit's asm into your scratch directory at the start, and re-run any empty lookup
  before believing it. The real-build agent also edits `include/` while you work: copy
  `include/*.h` to `scratch_<name>/inc/` at the start and pass `-I scratch_<name>/inc` to
  `mwcc_try.py` (its `-I` directories are searched before `include/`), so you never
  compile against a half-edited header; repeat the final check against the live
  `include/` before you commit (batch 80).
- Set parameter widths from the callee's entry code (`sb` / `andi` = u8, `sw` = int).
- For runs of field stores use `tools/store_decode.py`; `MATCH*` there means two stores
  are swapped. Always include the natural source order among the variants.
- Useful scripts you write go into `tools/` with a usage line (real-build agent) or are
  described in your notes (harness agent) — never leave the only copy in `build/` or
  `scratch*/`.
- Loops (batches 90 / 91, guide §6 "Loop pragmas as plain C" and "Loop unrolling and
  register webs"): never write a loop pragma or a volatile re-read of a count first. Run
  `tools/dk.sh python3 tools/loop_guards.py --unit <Unit>` when you open a unit: a loop
  that keeps its constant-init guard has an enum-typed counter; an index or a loop test
  with an int / u32 conversion stops strength reduction / unrolling for that one place;
  a `for` without an init statement is never unrolled.
- Two values in swapped registers and nothing else wrong (batch 96, guide §6 "Register
  numbering", `docs/notes/batch96.md`): the value the original gives the **lower**
  register must be numbered **later**. Parameters come first, then real locals in
  declaration order, then the compiler's own values, and last every later reuse of a
  variable that was already used. So: declare that variable later, or make it a later
  web (reuse a variable that already held a call result or a pointer load); a dedicated
  local per loop does the opposite (batch 91). Try this before any other spelling.
- When the last mismatch of a caller is an argument register, read the callee's entry
  code: an asm callee can take more arguments than its C callers pass (batch 93,
  func_0021EB30 reads `a1`).
- A large function that is still below 70% after 3 runs is parked there, with its leads
  in the parked file (batch 95: two at 60% after 6 runs each).
- `tools/rodata_range.py` reads `asm/`, which the real-build agent's configure rewrites:
  an empty or odd answer ("uses no .rodata") is re-run a minute later before it is
  believed (batch 92).
- Resumed after a cut-off with "do not start any new function": finish what is in hand,
  the notes and the commit — nothing else.

- Never run `mwcc_try.py` (or anything that writes temp files) on a `src/` file while
  `tools/commit_batch.sh` is running, and do not start the commit script detached
  (`&`): its `git add` takes all of `src/` (batch 145).
- A unit whose original writes `GS->arr[i].x` everywhere has no local record pointer:
  when a small function misses on an extra address register, drop the pointer first
  (batch 148: seven functions).
- A register-only miss: sweep the order of the **first definitions** (the first
  assignments at the head, a statement moved into or out of a for-init, the
  definitions inside an earlier loop) before the order of declarations — three of
  study 224's four matches; when one `//%%perm` part changes the score without
  matching, sweep it jointly with the next part (`docs/notes/batch224.md`).
- A `.rodata` table that still has an `INCLUDE_RODATA` line in its unit is declared
  `extern const u8 X[]` and read through a cast: a typed `extern const f32 X[2]`
  matches in the harness and stops the real build (batch 217).
- A table load that ours keeps inside a loop with calls (the original loads it once
  before the loop): declare the extern `.rodata` table `const`. A stepped value the
  original builds as its own induction variable: write `x + i * step` in the body
  instead of a `d += step` variable of our own (batch 223, func_0034FF80).
- A value returned by an inline is numbered where the inline expands, after the
  declared locals: when only that value's s-register is wrong, write the inline's
  body out in the function (batch 219, func_0018FF00).

- **A harness MATCH with a `LABELS:` line under it is not a match.** The score masks the
  label names, so stores to separate labels "match" in any order (two stores of one value
  come out in reverse source order; batches 231, 233). Since batch 235 `mwcc_try.py`
  prints `LABELS: …` with the first wrong reference: fix the order before you commit or
  promote (guide §3). A function
  that never reads `a0` but keeps it free has a parameter it only passes on.

## 6. Finishing: notes, then the commit script

1. Write `docs/notes/batchN.md` (required — the commit script refuses without it):
   - **Summary** (first lines): what was done, functions added, per unit.
   - Per-function table: address, size, runs, what made it match.
   - Parked functions: best score and diff class.
   - New idioms (real-build agent: also add them to guide §6, and update the guide's
     headers table if a header changed).
   - For a staging unit: the **promotion list** — the exact `config/units.csv` row and
     between which rows it goes, data ranges, linkage, header moves, type conflicts.
   - What remains in the unit and a suggested next group.
   - **For the next review**: anything the main session should decide or change
     (a wrong queue item, a tool problem, a recurring mismatch class worth a study).
2. Run the commit script from Git Bash in the repo root. Set `COAUTHOR` to the
   co-author line your session is told to use for commits (leave it out if you have none).

   Real-build agent (runs the full check — configure, ninja, sha1, every unit; a few
   minutes alone, 10–12 minutes while harness agents run: start it without a `timeout`
   and as a background command — a timeout that kills it commits nothing, batch 243):
   ```
   COAUTHOR="Co-Authored-By: ..." tools/commit_batch.sh build N "<short description>" [extra paths]
   ```
   After `tools/promote.py`, delete the promoted staging file (and its
   `staging/nonmatching/<Unit>` once moved) **before** `tools/static_scan.py`: the scan
   reads `staging/*.c` too (batch 243).
   Extra paths = files outside the default set that your batch changed, e.g. the staging
   file and `staging/nonmatching/<Unit>` that a promotion moved or deleted.

   Harness-only agent (checks only your staging file, no build):
   ```
   COAUTHOR="Co-Authored-By: ..." tools/commit_batch.sh staging N "<short description>" staging/<Unit>.c
   ```
   Harness-only **study** (no staging unit file; the script runs no check, so check each
   fix file yourself with `mwcc_try.py` and write the command and its result in the notes):
   ```
   COAUTHOR="Co-Authored-By: ..." tools/commit_batch.sh study N "<short description>" [staging/fixes/<Unit>__func_XXXXXXXX.c ...]
   ```
3. If it prints `RESULT: NOT COMMITTED`: read the reason, fix it (park the failing
   function if you are out of budget) and run it again. Do not work around the script.
   If you changed a header, the full check already covers every unit that includes it.
4. `tools/verify.sh` (same check, no commit) can be run at any time; a harness agent
   runs it only as `tools/verify.sh staging/<Unit>.c`.

## 7. Final report to the main session — short

At most ~150 words; the details belong in the notes. End with exactly these two lines:

```
RESULT: <the last line the commit script printed>
NEEDS FABLE: no        (or: yes — <one line why>)
```

Above them: functions added (count, bytes), parked (count), and one line on anything
surprising. Say `NEEDS FABLE: yes` when the commit did not go through, the push failed,
the queue item was wrong or blocked, a tool is broken, or you had to leave something
half-done.
