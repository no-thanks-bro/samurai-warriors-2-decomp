# Main-session playbook

How the main session (Fable, the "brain") runs the decomp loop. `CLAUDE.md` holds the
user's rules; `STATE.md` holds where the project is; this file holds **how to operate**,
so a brand-new chat (maybe on another Claude account) can carry on with no chat history.
`docs/decomp_guide.md` is the manual for the Opus agents, not for the main session.

Updated only at a stop / wrap-up (CLAUDE.md section 8), or when the way of working changes.

## 1. Resume checklist (new chat, the user said "continue")

1. Read `CLAUDE.md`, `STATE.md` from the top down to `## Done`, and this file. Do not
   read the "Done" / "Lessons learned" parts of `STATE.md` through — search them with
   grep when a question comes up. Do not read `docs/decomp_guide.md` either (agents do).
2. `git status --short` and `git log --oneline -5`. A clean tree = start from STATE.md
   "Running / next" (the last commit is the handoff commit of the previous chat). A dirty tree = a batch was cut off (crash,
   usage limit): the files on disk are usually good — run the verify command (section 4)
   before deciding anything; commit what passes, park or revert what does not.
3. Docker must be running — every build and compare step runs in it. Check with
   `docker info`. If it is down, start it from PowerShell:
   `Start-Process "C:\Program Files\Docker\Docker\Docker Desktop.exe"`, then wait until
   `docker info` answers (1–3 minutes). The image is `sw2-decomp-toolchain:latest`
   (rebuild only if missing: `tools/dk.sh --build`).
4. Say in one or two lines what you are resuming, then launch the next batch from
   STATE.md "Running / next". No question to the user first.
5. If the main session is not Fable, say so once and carry on (CLAUDE.md section 1):
   the roles stay the same — the main session still only plans and reviews, and the
   agents are still launched with `model: "opus"`.

Everything the work needs is local to this folder on this PC: the ISO, `disc/`, `asm/`,
`build/`, `tools/compilers/`, `.venv/` and the Docker image are **not in git** (game data
or large tools). There is **no git remote; never push**. A new chat must be opened in
this same folder.

## 2. Shape of a batch

- **2 Opus agents at a time** (CLAUDE.md allows 2–3; 2 is what has worked) (`Agent` tool, `model: "opus"`,
  `subagent_type: "general-purpose"`; they run in the background and report back).
  Three heavy agents at once have hit the 5-hour usage limit more than once.
- **Only one agent in the real build** (`src/`, `include/`, `config/`, `build/`,
  `docs/decomp_guide.md`). The second agent is **harness-only**:
  - a from-scratch file `staging/<Unit>.c` for a unit not yet in the build, or
  - a full copy of a `src/` unit in `staging/`, or
  - a **study** of one recurring mismatch class (scratch in `scratch_<name>/`, notes in
    `docs/notes/<name>_study.md`, verified results as fix files
    `staging/fixes/<Unit>__func_XXXXXXXX.c`, about 25 harness runs).
  Later a real-build batch **promotes** the staging file or applies the fix files.
- Kinds of real-build batch: open a new unit with its ~30 smallest functions ("draft all,
  compile once"); a next group in an open unit; a promotion; applying fix files.
- **Every agent gets its own batch number** and its own `docs/notes/batchN.md` (two
  agents launched together = batch N for the real build and N+1 for the partner; a study
  uses a name instead, `docs/notes/<name>_study.md`). **Next numbers: see STATE.md.**
- "Small" function = under 0x400 bytes; "large" = 0x400 bytes or more.
- Pick work in this order: ready results waiting outside the build (fix files, staging
  files) → next group of an open unit → open a new named unit → a study when one mismatch
  class keeps coming back (each study so far unlocked several parked functions).
- The two agents rarely finish together. When the harness-only partner reports first,
  verify and commit its files, then launch the **next harness-only** job (a new staging
  unit or a study) — a promotion needs the real build and waits until the real-build
  agent has finished and is committed. When the real-build agent reports first, verify,
  commit, and launch the next real-build batch. The verify command (section 4) can be
  run while a harness-only agent is working. `ListAgents` shows which agents are still
  running (useful after the chat's context was summarised).
- A from-scratch staging unit of ~30 small functions and a real-build batch of ~20–24
  functions each take an Opus agent about 45–55 minutes and 500–600k tokens (batches
  56 / 57). Two such pairs fit in one 5-hour window with room for the handoff; a third
  pair usually does not.
- Do not let staging units pile up: from-scratch staging is the cheapest source of
  matches, but nothing counts until it is promoted. At most two promotions per
  real-build batch (each has header moves and type conflicts to settle); when three
  units are waiting, the harness-only partner extends an existing staging file that is
  not being promoted in that batch instead of opening a fourth unit.
- Do **not** run a blanket "retry everything parked" pass (yield was 1 of 10). Parked
  functions are revisited only through a study that explains their mismatch class. A
  notes file saying a parked function is "worth one more look" is a study candidate, not
  part of a normal batch.

## 3. What every agent brief must contain

The agent knows nothing. Write the brief fresh each time, in this order:

1. One line of context: matching decomp of a PS2 game (MIPS R5900, Metrowerks
   CodeWarrior), repo path `<repo root>`.
2. "Read `docs/decomp_guide.md` first" (+ the specific `docs/notes/*.md` that matter).
3. Hard rules: do not edit `CLAUDE.md` or `STATE.md`; do not `git commit`; never copy
   game data out of the repo; tools run via `tools/dk.sh <cmd>` (bash; `python3` exists
   only in the container); files containing `\n` / `\\` escapes are written with the
   file-writing tool, not a bash heredoc.
4. Who else is working and **which paths are yours / not yours** (real-build agent vs
   harness-only agent). A harness-only agent must not run `ninja` / `configure.py` and
   must not touch `src/`, `include/`, `config/`, the guide.
5. Exact scope: unit, address range, function addresses, known facts and traps from
   earlier notes (prototype conflicts, data ranges, linkage, sibling families).
6. **Caps**: N functions per session (30 small / 8 large), **8 compile runs per function
   (12 for a large one)**, a total run budget for studies. "Park and move on" when a cap
   is hit: attempt goes to `nonmatching/<unit>/<func>.c` with its best score and the
   remaining diff class. One large function once ate 22 of 30 runs — hence the cap.
7. **Definition of done**, with the commands and the outputs to paste: the sha1 `OK` line,
   the progress line (give the starting numbers), `mwcc_try.py --short --data` on every
   touched unit with every function `MATCH` (never `MATCH*`) and data OK; any unit that
   includes a changed header re-checked.
8. Deliverables: `docs/notes/batchN.md` (what was done, parked functions and why, new
   idioms, what remains / suggested next group); real-build agents also update guide §6
   (idioms) and the headers table. Staging agents cannot edit the guide, so a promoting
   agent copies their idioms in — say so.
9. "Leave the tree passing the sha1 gate — never leave it broken." Give a fallback.
10. Report format: under ~400 words — final progress line, sha1 line, what changed,
    surprises, lessons for the next batch.

A complete recent example of each kind of brief is described by its result notes:
promotion → `docs/notes/batch55.md`; opening a unit → `docs/notes/batch54.md`;
study → `docs/notes/align_followup.md`; from-scratch staging unit →
`docs/notes/batch57.md`; next group in an open unit → `docs/notes/batch56.md`.

Brief details that paid off (batches 56–59): give the starting progress numbers; name
the other agent's paths explicitly; for a staging agent, ask for the exact
`config/units.csv` row and where it goes; point a new staging agent at the notes of the
previous staging unit (its idioms are not in the guide until a promotion copies them);
when an agent leaves useful scripts in `build/` or `scratch*/` (git-ignored), make
"move them to `tools/` and document them" step 1 of the next real-build batch.

## 4. Review after every batch (main session, by hand)

An agent's report is a claim, not proof. Run this from Git Bash in the repo root (takes
a few minutes; it rebuilds, checks the sha1, prints progress, and runs the compare tool
with data checks on every C unit):

```
(tools/dk.sh python3 configure.py 2>&1 | tail -1; tools/dk.sh ninja 2>&1 | tail -1) && tools/dk.sh python3 tools/progress.py 2>&1 | head -1 && bad=0; for f in src/*.c; do tools/dk.sh python3 tools/mwcc_try.py $f --data >/tmp/o.txt 2>&1 || { bad=$((bad+1)); echo "FAIL $f"; }; grep -q 'DIFF\|MATCH\*' /tmp/o.txt && echo "DATA/STAR $f"; done; echo "src units=$(ls src/*.c | wc -l) failing=$bad"
```

Pass = the line `OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4
matches disc/SLUS_214.62 (2739504 bytes)`, a progress line equal to what the agent
reported, `failing=0`, and no `FAIL` / `DATA/STAR` lines. For a staging file:
`tools/dk.sh python3 tools/mwcc_try.py staging/<Unit>.c --short --data` (exit 0, all MATCH).

Then ask the three questions of CLAUDE.md section 2 (right path? verified? what should
change next time?) and put the answers into the next brief.

## 5. Commit and STATE.md after every batch

- Real-build batch:
  `git add STATE.md config include src nonmatching docs/decomp_guide.md docs/notes/batchN.md`
  (plus `configure.py`, `tools/`, `docs/build.md`, deleted `staging/` files when the
  batch changed them), then commit. Leave the other agent's in-progress files out.
- Staging / study batch while the build agent is still working: add the new files and
  commit only them: `git add <files> && git commit --only -m "…" -- <files>`.
- Message style: `Batch N: <what> — progress X% (F functions, U C units), sha1 OK`.
  Every message ends with the co-author line the current session is told to use for
  its own model (in a Fable session: `Co-Authored-By: Claude Fable 5.2
  <noreply@anthropic.com>`, on one line).
- Never commit the ISO or game data (`.gitignore` covers `disc/`, `asm/`, `build/`,
  `scratch*/`, `tools/compilers/`). `asm/` is generated disassembly = game code.
- `STATE.md` edits per batch: the progress paragraph (between `complete. **Progress:`
  and `### How C is built`), the "Running / next" list, one new entry at the end of
  "Done" (just before `## Lessons learned`), and a lesson at the end of "Lessons learned"
  when there is one. A small Python script that replaces text between those markers works
  well (`.venv/Scripts/python.exe` on the host, or `tools/dk.sh python3 - < script.py`).

## 6. Reports to the user

Short and plain, every few batches or at a milestone, never pausing the work: where we
are (one number), what was done, any problem or plan change, what is next. No jargon.

## 7. Stop / wrap-up procedure

When the user says stop, wrap up, or that the usage limit is near:

1. If they said "after batch N finishes": let it finish, launch nothing new. If they
   said stop now / limit near: stop the agents (TaskStop), do not wait for reports.
2. Check the tree: run the verify command. Commit what passes. A cut-off agent's work is
   usually usable — run the compare tool on its files before assuming breakage; park or
   revert only what fails. Never leave the build broken in a commit.
3. Do the full handoff of CLAUDE.md section 8: STATE.md "Running / next" (stopped,
   nothing running, exact next steps, next batch number, anything half-done), this
   playbook, any user decision or approval given in the chat.
4. Go through the checklist in section 9, commit, confirm `git status --short` is empty.
5. Final report: progress number, what was done, what is first when we continue.

## 8. Things the user has decided or approved (also in CLAUDE.md / STATE.md)

- Only Fable (main) + Opus 5.5 (agents). Few parallel agents. Infinite loop until "stop".
- Compiler download approved once (2026-11-21): PS2 MWCC builds from the
  `decompme/compilers` GitHub set only, run only inside the Docker container. Any other
  download or system-wide install needs a new yes from the user.
- Nothing is installed system-wide; tools live in `.venv/`, the Docker image, `tools/`.
- The user keeps chats short: stop → new chat → "continue" (2026-11-28, CLAUDE.md §8).
- The user tells us when the 5-hour usage limit is near; treat that as "wrap up now" —
  unless they say "finish this batch and wrap up" (2026-11-28): then the running agents
  finish, nothing new is launched, and the handoff notes are written and committed
  *while waiting*, so a cut-off chat still leaves a resumable repo.
- After a stop the user comes back when the limit has reset and says "continue".
- When the limit cuts agents off and the user says "continue" in the **same** chat:
  check `git status`, then resume each cut-off agent with `SendMessage` to its agent id
  (it keeps its context; tell it to re-run the harness / build first and fix anything
  half-written) instead of launching a fresh agent. In a new chat that is not possible —
  verify what is on disk and write a fresh brief for the remainder.

## 9. Handoff checklist (run at every stop)

- [ ] No agent running; nothing half-written outside git (`git status --short` empty
      after the final commit; `scratch*/` is ignored and disposable).
- [ ] The last commit passed the verify command, and STATE.md's progress line equals the
      output of `tools/progress.py`.
- [ ] STATE.md "Running / next" names the first step concretely enough to write an agent
      brief from it without this chat: files, addresses, order, notes to read, next
      batch number.
- [ ] Results waiting outside the build (`staging/`, `staging/fixes/`) are listed in
      STATE.md with how to apply them.
- [ ] Anything learned in this chat about *how to work* is in this playbook; anything
      learned about *how to match code* is in `docs/decomp_guide.md` or a notes file.
- [ ] Every user rule / approval from this chat is in `CLAUDE.md` or STATE.md.
- [ ] Nothing needed is only in chat history or in Claude's memory folder.
