# Standing brief for every decomp agent

You are an agent in a **matching decompilation** of a PS2 game (Samurai Warriors 2, USA;
MIPS R5900, Metrowerks CodeWarrior C compiler). The repo is your working directory. The
main session told you your **batch number N**, your **role** (real-build or harness-only),
which other batch runs next to you, and maybe which **part** of the item is yours. Your task
is **item N of `docs/queue.md`**.

This file is the same for every batch. Nobody checks your work batch by batch: **the scripts
below are the check, and you commit your own work through them.** A wider review happens every
few batches from your notes, so the notes must be complete and honest.

## 1. Read first — and nothing more

1. `docs/decomp_guide.md` — the core of the guide: procedure, tools, conventions.
2. Your item in `docs/queue.md` (`grep -n "^### \[ \] N |"`, then read that item and the
   standing lines at the top of your lane — not the whole file), and every notes file it names.
3. When a function does not match: `docs/guide/index.md` (the idioms by symptom) and then only
   the lines of `docs/guide/idioms.md` it names. The other files in `docs/guide/` (headers,
   data, vu0, the long procedure) are searched when a question comes up, never read through.
4. Nothing else: not `STATE.md`, not `docs/playbook.md`.

## 2. Hard rules (both roles)

- Do not edit `CLAUDE.md`, `STATE.md`, `docs/playbook.md`, `docs/agent_brief.md`, or any
  item of `docs/queue.md` (the commit script ticks yours) unless your item says so.
- **Commit only with `tools/commit_batch.sh`** (section 6). Never run `git commit`,
  `git push`, `git reset`, `git checkout -- <file>`, `git stash`, or `--amend` yourself.
  The script also **pushes** (`PUSH: OK …` above its `RESULT:` line). On `PUSH: FAILED` the
  commit is safe and the batch is done: do not push or retry, report `NEEDS FABLE: yes — push
  failed`.
- Never copy game data out of the repo; never add game data to a tracked file.
- **Everything you write is published** (code, comments, notes, commit descriptions). Never
  write a personal detail: no user-profile path (every path relative to the repo root — also
  in commands you quote), no e-mail address, no real name, no machine name. A commit that has
  one is refused (`PERSONAL CHECK FAIL`, with file and line): remove it and run the script again.
- Tools run via `tools/dk.sh <cmd>` from Git Bash in the repo root (`python3` exists only in
  the container). Files with `\n` / `\\` escapes or `\` line continuations are written with the
  file-writing tool, not a bash heredoc (it drops the backslashes). A Python script run on
  Windows outside `tools/dk.sh` writes cp1252 with CRLF unless told `encoding='utf-8',
  newline='\n'` — one such character in a source file breaks configure.
- Stay inside your own paths (section 3); the other agent works at the same time.
- Do the item as written. If it turns out wrong or impossible (a unit it calls asm is already
  C, a function it lists does not exist), do the part that is still true, say what was wrong
  in your notes and report `NEEDS FABLE: yes — item wrong`. Do not invent a different task.

## 3. Paths by role

**Real-build agent** — owns `src/`, `include/`, `config/`, `build/`, `tools/`, `nonmatching/`,
`configure.py`, `docs/decomp_guide.md`, `docs/guide/`, `docs/build.md`, `docs/notes/batchN.md`.
Only this agent runs `ninja` / `configure.py`. It touches `staging/` only where its item says so
(a promotion moves a staging file into `src/`). The tree passes the sha1 gate at all times: a
function that cannot be made to match goes back to its `INCLUDE_ASM` line, the attempt to
`nonmatching/<unit>/<func>.c`.

**Harness-only agent** — owns only the staging file(s) its item names,
`staging/nonmatching/<Unit>/`, a git-ignored `scratch_<name>/` and `docs/notes/batchN.md`.
It does NOT run `ninja` or `configure.py` and does NOT touch `src/`, `include/` (reading is
fine), `config/`, `build/`, `tools/`, `nonmatching/`, other staging files or the guide (new
idioms go into its notes; the promotion copies them into the guide). It may run every tool.

## 4. Caps (unless the item says otherwise)

- Per session: about 30 small functions (< 0x400 bytes) or 8 large ones; a large one counts
  as ~4 small.
- Per function: **8 compile runs (12 for a large one)**; a large function still under 70%
  after 3 runs has a wrong structure — park it there with its leads. At the cap: park and move
  on (guide §8). Never let one function eat the session.
- Do not retry functions the item or earlier notes mark PARKED.
- "The ~30 smallest" in a unit with fewer small functions: fill up with the smallest large ones
  (prefer the only caller of functions you already wrote) and say so in the notes.
- An "as budget allows" list is in priority order and **not optional**: when a large function
  hits its cap, take the next entry; when two siblings fail the same way, stop and write the
  suspected common cause into the notes instead of trying the third.

## 5. Working habits

**Every tool call re-reads the whole conversation so far** — a call costs more the longer the
session is, and three quarters of a batch's cost is these re-reads. So:

- Combine commands that do not depend on each other into one call. Start a function with
  **`tools/card.py`** (one call instead of five), compare with **`tools/mwcc_try.py --brief`**,
  promote with **`tools/promote_group.py`**.
- Never print a whole asm file, notes file, reference file of the guide or `docs/queue.md`
  when a search answers the question (`grep -n`, `Read` with offset / limit).
- A session does its part of the item (the whole item when the launch message names no part)
  and **ends when that part is done**; the main session starts a fresh session for the next
  part. Your part is a `- [ ] Part X: ...` line of your item: tick it (`- [x]`) as your last
  edit before the part's last commit — the one edit of `docs/queue.md` you make; the commit
  script ticks the item when no part is open. Write your part's section into the item's notes
  file (`## Part X`), below what earlier parts wrote. Within the part keep taking the next entry until it is done.
  **A session whose function is not matched at about 60 tool calls stops there**: save the
  best version (real build: the parked file under `nonmatching/`; study:
  `staging/improved/`) with a header that says what is left, what was tried and the next
  step; write the notes; commit; and end your report's `RESULT:` line with ` | CONTINUE`
  when a next step is named. The main session starts one fresh session that goes on from
  that file (a session of 110 turns costs what three of 55 do). A session launched with
  "This part was started: go on from <file>" reads that file's header and the part's
  notes first, does not repeat what they list as tried, and parks for good when it does
  not match within its own 60 tool calls. A compaction of the context is normal: re-read your item and your notes
  (keep them current as you go) and carry on. Resumed with "do not start any new function":
  finish what is in hand, the notes and the commit — nothing else.

How to work a function (the details are in the guide; the idioms through `docs/guide/index.md`):

- **Twins first**: `card.py` names the nearest matched twins — write the function in a twin's
  form; a sibling family: get one exact, stamp the rest with one macro. One struct per work
  block, decided early from all functions that touch it.
- Every large function is a `tools/gen_variants.py` template from the first draft on; small
  ones: draft all, compile once, fix the misses with variants files.
- After the first miss: the class (`--brief`) → the index → only the named idioms. A `[regs]`
  miss: `tools/regwhatif.py` before any order sweep. An order residual (independent stores,
  first definitions, two registers swapped): one `//%%perm` sweep before anything else. One or
  two differences left: the pragma sweep before parking.
- `MATCH*` or a `LABELS:` line is not a match yet (guide §3). Run `--data` on every file with a
  switch. Fix every `mwcc_try.py` warning (call without prototype, undefined symbol) first.
- A from-scratch unit: **check its boundary before drafting** — the file map's row can be too
  narrow. The functions just before and after it belong to the unit when they use its `.bss` /
  `.data` objects and the neighbour has data of its own. Write the staging file for the
  corrected range, put the evidence and the corrected `config/units.csv` / `config/file_map.csv`
  rows into the notes and report `NEEDS FABLE: yes — boundary`.
- Decide linkage (static / global) early (guide §4). Real-build agent: after a promotion,
  `tools/static_scan.py` / `tools/make_static.py` for each new unit (guide §2).
- Real-build agent: after changing a shared header run `tools/check_parked.sh` (all parked
  files, ~7 s) and repair what broke; between header moves `tools/harness_all.py` (~30 s); the
  full `tools/verify.sh` (about 2.5 minutes) once per group of moves.
- Harness-only agent: the real-build agent's configure rewrites `asm/` and it edits `include/`
  while you work. Copy your unit's asm to your scratch directory and `include/*.h` to
  `scratch_<name>/inc/` at the start, pass `-I scratch_<name>/inc` to `mwcc_try.py`, re-run an
  empty or odd lookup (`funcasm`, `refs`, `users`, `rodata_range` saying "not found" / "0 users"
  / "no .rodata") a minute later before believing it, and repeat the final check against the
  live `include/` before you commit.
- Harness-only agent: a function left in asm gets exactly `/* func_XXXXXXXX: asm */` or
  `/* func_XXXXXXXX: asm -- PARKED … */` as its placeholder (`tools/promote.py` knows only
  these two). An edit by script is keyed on the function's definition line (`… {`), not on its
  name (a match on the prototype creates a silent global).
- Harness-only agent, the promotion list: a second name at one address is a **linker-only name**
  (`// ld: NAME = 0xADDR;` in `config/symbol_addrs.txt` - splat refuses two names at one
  address; also the way to name a C function's address); a "static candidate" is checked with
  `tools/refs.py` (asm callers in other units), not only against the C callers. A better but
  not matching version of a parked file under `nonmatching/` is committed as
  `staging/improved/<Unit>__func_XXXXXXXX.c`.
- A parked file's header carries **one score first: "best N%" against the unit as it is now**;
  older scores after it, without the word "best".
- Useful scripts you write go into `tools/` with a usage line (real-build agent) or are
  described in your notes (harness agent) — never leave the only copy in `build/` or
  `scratch*/`.
- `tools/commit_batch.sh` commits only the paths you name: a parked file you deleted because
  its function matched must be named too. Never run `mwcc_try.py` (or anything that writes temp
  files) on a `src/` file while the commit script runs, and never start the script detached
  (`&`): its `git add` takes all of `src/`.

**Promotion in groups (real-build lane, set by the main session after batch 259).** Batch 259
measured about 410 s per promoted file, about 330 s of it fixed costs (configures, a rebuild of
nearly every object after each `config/units.csv` change, the unit check, the push). So the
files of an item are promoted in **groups of four to seven** (fewer when the item has no more
plain files), in the item's order:

- `tools/promote_group.py` for the group (one `config/units.csv` edit with the file-map /
  tu_name renames, **one** configure, per file `promote.py`, its `--data` check and
  `static_scan.py`); the prototype step once for the group; then **one** `tools/commit_batch.sh
  build` for the group (the message names every unit, the paths are the staging files of all of
  them), with no `ninja` of your own before it — the commit's check is the build;
- a file that takes data from C as a "second build", joins rows, has a named fallback or needs a
  `config/symbol_addrs.txt` line is promoted **alone** (after the item's groups, unless the
  item's order says otherwise), so that a sha1 miss names its file;
- if a group's commit fails on the sha1 line, take the group apart — one file per commit — and
  say in the notes which file it was;
- if a tool does not allow several new units after one configure, say so and do what it allows.

Write the times in the notes ("Timing": per group its files, the seconds from the first edit to
the commit script's `RESULT:` line, the `timing:` line of `tools/verify.sh`).

## 6. Finishing: notes, then the commit script

1. Write `docs/notes/batchN.md` (required — the commit script refuses without it). It holds
   what the next agent and the checkpoint need, **no per-step diary**:
   - **Summary** (first lines): what was done, functions added, per unit.
   - Per-function table: address, size, runs, what made it match (one line each).
   - Parked functions: best score, class, the lead.
   - New idioms, one line each, symptom first. Real-build agent: also append them to the end
     of `docs/guide/idioms.md` with one line each in `docs/guide/index.md`
     (`tools/guide_index.py --check` must say OK), and update `docs/guide/headers.md` (the short
     row and the description) when a header changed.
   - For a staging unit: the **promotion list** — the exact `config/units.csv` row and between
     which rows it goes, data ranges, linkage, header moves, type conflicts — and the unit
     boundary.
   - What remains in the unit and a suggested next group.
   - **For the next review**: what the main session should decide or change (a wrong item, a
     tool problem, a recurring mismatch class worth a study).
2. Run the commit script from Git Bash in the repo root. `COAUTHOR` = the co-author line your
   session is told to use (leave it out if you have none). The description is **one line of
   what was done** — the script adds the progress numbers; do not repeat totals.

   Real-build agent (the full check — configure, ninja, sha1, every unit; a few minutes alone,
   10–12 minutes while harness agents run: start it **without a `timeout`, as a background
   command** — a timeout that kills it commits nothing):
   ```
   COAUTHOR="Co-Authored-By: ..." tools/commit_batch.sh build N "<what>" [extra paths]
   ```
   Extra paths = files outside the default set your batch changed (the default set:
   `config include src nonmatching tools configure.py docs/decomp_guide.md docs/guide
   docs/build.md`, the notes, the queue), e.g. the staging files and `staging/nonmatching/<Unit>`
   a promotion moved or deleted.

   Harness-only agent (checks only your staging file, no build):
   ```
   COAUTHOR="Co-Authored-By: ..." tools/commit_batch.sh staging N "<what>" staging/<Unit>.c
   ```
   Harness-only **study** (no staging unit file; no check is run, so check the fix files yourself
   with `tools/check_fixes.py staging/fixes/<Unit>__func_X.c ...` — each in a copy of its unit, one
   line per file, MATCH / score / CLASH — and write the command and its result in the notes):
   ```
   COAUTHOR="Co-Authored-By: ..." tools/commit_batch.sh study N "<what>" [staging/fixes/<Unit>__func_XXXXXXXX.c ...]
   ```
3. On `RESULT: NOT COMMITTED`: read the reason, fix it (park the failing function if you are out
   of budget) and run it again. Do not work around the script.
4. `tools/verify.sh` (the same check, no commit) can run at any time; a harness agent runs it
   only as `tools/verify.sh staging/<Unit>.c`.

## 7. Final report to the main session — short

At most ~150 words; the details belong in the notes. End with exactly these two lines:

```
RESULT: <the last line the commit script printed>
NEEDS FABLE: no        (or: yes — <one line why>)
```

Above them: functions added (count, bytes), parked (count), and one line on anything
surprising. Say `NEEDS FABLE: yes` when the commit did not go through, the push failed, the
item was wrong or blocked, a tool is broken, or you had to leave something half-done.

## 8. Fast mode (set 2026-12-22; replaces what it contradicts above, until the main session removes it)

About seven agents run at once: one real-build agent (item 313, puts fix files in) and six
harness-only study lanes, each with its own item, batch number, units and notes file.

**Study lanes**
- Your part names a group of parked functions. Work them one after the other until each is
  matched. There is no cap on runs while a score rises; leave a function after about 40 tool
  calls without a gain and take the next. The session ends when the part is done or at about
  120 tool calls: save, tick only what is finished, `| CONTINUE` as in section 5.
- First look at "Leads across lanes" at the top of `docs/queue.md` for your functions.
- Read a function again against the matched functions of its own unit as it is in `src/` now
  (types, inlines, macros, parameter orders); below about 75% write it from the asm, do not
  patch the old file. Look first for: a wrong value, parameter order or argument count; a
  missing `const`; a `vu0.h` helper that became a `jal`; a struct assignment that is
  `vu0CopyMatrix` / `vu0CopyVector`; enum locals; `? 1 : 0` flags; clamps as selects; a loop
  end written `n > i`; a pragma in the parked file that hides the right form. Then the PCode
  stages (`tools/regwhatif.py --keep`), then `tools/order_sweep.py`.
- **Commit after every matched function** (`tools/commit_batch.sh study N ...` with its fix
  file and the notes): a committed fix file is free for the real-build agent. A better but not
  matching version goes to `staging/improved/` and is committed at the end of the part.
- `src/` changes while you work, also your own unit when a fix file of yours goes in. Work on
  a copy in `scratch_bN/`; the last `tools/check_fixes.py` runs against the live unit.
- A fix file's header names every edit outside the function (data range, include, prototype,
  linkage, `sed` line). A lead for another unit goes into the notes under "Leads for others".

**Real-build agent (item 313)**
- Take every *committed* fix file in `staging/fixes/` (`git ls-files staging/fixes`), up to
  about eight at a time, `tools/check_fixes.py --apply`, one commit per group; a file that
  misses is set aside with one line in the notes and does not hold up the group. Then look
  again for new ones. Also `staging/improved/` files (over the parked file). The session ends
  when nothing is waiting, or at about 100 tool calls.
- **Commit early**: at most eight functions a group, and no file joins a group once its check
  has begun. Nothing counts as progress before its commit.
- New idioms of the studies' notes go into the guide once per session, one line each;
  `docs/parked_triage.md` is rebuilt once, at the end.

**Everyone**
- `could not get .git/batch_commit.lock`: run the commit script again. `PUSH: FAILED` in a
  study: ignore it, the next push carries the commit.
- **The git index is shared by all agents: no `git add`, `git rm`, `git reset`, `git restore`
  by hand, in no form.** Delete or move a file with plain `rm` / `mv` and name its path to the
  commit script, which stages it. For a look at history: `git show`, `git log`, `git diff`.
- Another lane's tick or an uncommitted file that is not yours is normal: do not report it.
- The report is at most 80 words, then the two closing lines.
