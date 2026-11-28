# Main-session playbook

How the main session (Fable, the "brain") runs the decomp loop. `CLAUDE.md` holds the
user's rules; `STATE.md` holds where the project is; `docs/queue.md` holds the work that
is lined up; this file holds **how to operate**, so a brand-new chat (maybe on another
Claude account) can carry on with no chat history. `docs/agent_brief.md` is the standing
brief every agent follows and `docs/decomp_guide.md` is the agents' manual — neither is
for the main session to read through.

**Since 2026-11-28 the project runs in light-Fable mode ("option A", CLAUDE.md §7):**
agents verify and commit their own work through scripts, the work comes from the queue,
and the main session only dispatches between checkpoints. The user is trying this for a
few batches to see whether Fable usage drops enough.

Updated only at a stop / wrap-up (CLAUDE.md §8), or when the way of working changes.

## 1. Resume checklist (new chat, the user said "continue")

1. Read `CLAUDE.md`, `STATE.md` from the top down to `## Done`, this file, and
   `docs/queue.md`. Do not read the "Done" / "Lessons learned" parts of `STATE.md`, the
   guide, the agent brief or old notes through — search them when a question comes up.
2. `git status --short` and `git log --oneline -5`. A clean tree = start from the first
   open item of each lane in `docs/queue.md`. A dirty tree = a batch was cut off (crash,
   usage limit): the files on disk are usually good — run `tools/verify.sh` (or
   `tools/verify.sh staging/<Unit>.c`); if it passes, commit with
   `tools/commit_batch.sh` yourself (the notes file must exist; write a three-line one
   if the agent did not get that far); park or revert what does not pass.
3. Docker must be running — every build and compare step runs in it. Check with
   `docker info`. If it is down, start it from PowerShell:
   `Start-Process "C:\Program Files\Docker\Docker\Docker Desktop.exe"`, then wait until
   `docker info` answers (1–3 minutes). The image is `sw2-decomp-toolchain:latest`
   (rebuild only if missing: `tools/dk.sh --build`).
4. Say in one or two lines what you are resuming, then launch the first open item of
   each lane. No question to the user first.
5. If the main session is not Fable, say so once and carry on (CLAUDE.md §1): the roles
   stay the same — the main session dispatches and reviews at checkpoints, and the
   agents are still launched with `model: "opus"`.

Everything the work needs is local to this folder on this PC: the ISO, `disc/`, `asm/`,
`build/`, `tools/compilers/`, `.venv/` and the Docker image are **not in git** (game data
or large tools). There is **no git remote; never push**. A new chat must be opened in
this same folder.

## 2. The loop between checkpoints (cheap on purpose)

**Launch.** Two Opus agents at a time, one per lane (`Agent` tool, `model: "opus"`,
`subagent_type: "general-purpose"`; they run in the background and report back). The
whole brief is this, with the numbers filled in:

```
You are batch N, the <real-build | harness-only> agent of the Samurai Warriors 2 (PS2)
matching decompilation. Repo: <repo root>
Read docs/agent_brief.md and follow it exactly. Your task is item N of docs/queue.md.
The other agent running now is batch M (<role>) — stay inside your own paths.
```

Do not add scope, lessons or rules to the launch message — if something is missing, it
belongs in the queue item or in `docs/agent_brief.md`, where the next agent finds it too.

**When an agent reports.** Its report ends with two lines:

```
RESULT: COMMITTED <hash> | Batch N: … — progress X% (…), sha1 OK
NEEDS FABLE: no
```

- `COMMITTED` and `NEEDS FABLE: no` → one command,
  `git log --oneline -3 && git status --short` (the commit is there; nothing of that
  agent is left uncommitted), then launch the next open item of that lane whose "Needs"
  are ticked. No own verify run, no reading of the notes, no `STATE.md` edit, at most one
  line in the chat. If the lane's next item needs a batch that is still running, leave
  the lane idle until that batch is committed.
- `NOT COMMITTED`, `NEEDS FABLE: yes`, a report without those two lines, an agent cut
  off, or a lane with no open item → that is a checkpoint now (section 4), at least for
  the part that needs a decision.
- A `CHECKPOINT` line reached in the queue → section 4.

The scripts do what the main session used to do by hand:

- `tools/verify.sh` — full check: configure, ninja, the sha1 line, the progress line,
  `mwcc_try.py --data` on every `src/*.c`. Ends `VERIFY PASS …` / `VERIFY FAIL` + reasons.
  `tools/verify.sh staging/<Unit>.c` — harness check of a staging file only, no build.
- `tools/commit_batch.sh build|staging N "<what>" [paths]` — runs the check, refuses to
  commit on failure, writes the progress line into `STATE.md` (between the
  `<!-- progress:begin/end -->` markers), ticks item N in `docs/queue.md`, commits only
  that agent's paths (`git commit --only`), one committer at a time (lock in `.git/`).
  `DRY_RUN=1` checks and prints without changing anything.
  `tools/commit_batch.sh study N "<what>" [staging/fixes/…]` — for a harness-only study
  (no staging unit file): no check is run, it ticks the item and commits the notes and the
  given paths only (the agent checks its fix files itself; the real build verifies them
  when a later batch applies them).
- At a `CHECKPOINT` line the two batches of the pair rarely end together: start the
  review of the finished side (own `tools/verify.sh`, its notes) while the other batch
  runs, but edit `docs/queue.md` / `STATE.md` only when no agent is running — an agent's
  commit includes `docs/queue.md`.

## 3. Shape of the work (what goes into queue items)

- **Only one agent in the real build** (`src/`, `include/`, `config/`, `build/`, `tools/`,
  the guide). The second agent is **harness-only**: a from-scratch file
  `staging/<Unit>.c` for a unit not yet in the build, the next group in an existing
  staging file, or a **study** of one recurring mismatch class (scratch in
  `scratch_<name>/`, notes in its batch notes, verified results as fix files
  `staging/fixes/<Unit>__func_XXXXXXXX.c`, about 25 harness runs).
- Kinds of real-build item: a **promotion** (staging file → `src/`, at most two per
  batch — each has header moves and type conflicts to settle); the next group in an open
  unit; applying fix files; opening a new unit directly with its ~30 smallest functions.
- Do not let staging units pile up: nothing counts until it is promoted. When three
  units are waiting, the harness lane extends an existing staging file that is not being
  promoted at that moment instead of opening another unit.
- **Every agent gets its own batch number** and its own `docs/notes/batchN.md`. The next
  free number is at the top of `docs/queue.md`.
- "Small" function = under 0x400 bytes; "large" = 0x400 bytes or more.
- Pick work in this order: results waiting outside the build (staging files, fix files)
  → next group of an open unit → a new named unit → a study when one mismatch class
  keeps coming back (each study so far unlocked several parked functions).
- Do **not** queue a blanket "retry everything parked" pass (yield was 1 of 10). Parked
  functions are revisited only through a study that explains their mismatch class.
- Size: a from-scratch staging unit of ~30 small functions, or a real-build batch of
  ~12–24 functions, takes an Opus agent about 45–55 minutes and 450–700k tokens. Two
  pairs fit in one 5-hour window; a third pair usually does not.

A queue item must be complete on its own (the agent sees nothing else from the main
session): unit, text range, function addresses in order, the notes files to read, known
facts and traps (prototype conflicts, data ranges, linkage, sibling families), what is
PARKED and must not be retried, what the other lane owns, "Needs" (batches that must be
ticked first), the notes file to write, and the exact commit command with its extra
paths. Caps, rules, definition of done and report format are **not** repeated — they are
in `docs/agent_brief.md`. Keep three batch pairs queued ahead (one pair more than a
checkpoint interval, so a lane never runs dry just before a checkpoint).

## 4. Checkpoint: the full review (every 4 batches = two pairs)

The interval is the user's number (2026-11-28: every 4 batches; 6 was too many, every
single batch was too much Fable). Do not change it without the user.
This is where Fable is spent. Do it at a `CHECKPOINT` line, when a report needs Fable,
when a lane runs dry, and always at a stop.

1. Run `tools/verify.sh` yourself (a few minutes). Pass = last line `VERIFY PASS` with the
   same progress line as the last build commit; the sha1 line is
   `OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches
   disc/SLUS_214.62 (2739504 bytes)`. Check each staging file waiting for promotion with
   `tools/verify.sh staging/<Unit>.c`.
2. `git log --oneline` since the last checkpoint: one commit per batch, messages in the
   usual form, nothing unexpected in `git status`.
3. Read the **Summary**, **Parked** and **For the next review** sections of each new
   `docs/notes/batchN.md` (not the per-function tables).
4. Ask the three questions of CLAUDE.md §2: still on the right path? is the result really
   verified? what did these batches teach that should change the next ones? Put the
   answers where agents will read them: a rule or habit → `docs/agent_brief.md`; a
   matching idiom → make sure it reached guide §6 (a queue item can say "copy the idioms
   of batch N into the guide"); a tool gap → a queue item.
5. Refill `docs/queue.md`: three pairs ahead, remove ticked items that are older than
   the last checkpoint (they are in `git log`), update the backlog and the next free
   number, move the `CHECKPOINT` lines.
6. Update `STATE.md`: "Running / next" (short — it points at the queue), one line per
   batch at the end of "Done", lessons at the end of "Lessons learned". Commit
   (`git add STATE.md docs/queue.md docs/agent_brief.md docs/playbook.md && git commit`,
   message `Checkpoint after batch N: …`, ending with the co-author line the session is
   told to use — in a Fable session `Co-Authored-By: Claude Fable 5.2
   <noreply@anthropic.com>`).
7. Print the progress report to the user (section 6) and launch the next pair.

## 5. Cut-offs and odd cases

- **The usage limit cut agents off and the user says "continue" in the same chat**:
  check `git status`, then resume each cut-off agent with `SendMessage` to its agent id
  (it keeps its context; tell it to re-run `tools/verify.sh` first and fix anything
  half-written, then finish with the commit script). In a new chat that is not possible:
  do step 2 of the resume checklist, then re-launch the same queue item — its brief is
  unchanged, add one line: "an earlier agent was cut off; your files on disk are its
  partial work, check them first".
- `ListAgents` shows which agents are still running (useful after the chat's context
  was summarised).
- The two agents rarely finish together. Each lane simply moves to its next item; a
  promotion item waits for the batches it "Needs".
- If `tools/commit_batch.sh` reports a stale lock (`.git/batch_commit.lock`) and no
  other commit is running, remove the directory.
- Never commit the ISO or game data (`.gitignore` covers `disc/`, `asm/`, `build/`,
  `scratch*/`, `tools/compilers/`). `asm/` is generated disassembly = game code.
- The agents' commits end with the co-author line their own session is told to use
  (passed as `COAUTHOR=`); the main session's own commits use its own line.

## 6. Reports to the user

Short and plain, **at each checkpoint** (and at a stop), never pausing the work: where we
are (one number), what was done, any problem or plan change, what is next. No jargon.
Between checkpoints say at most one line when a batch lands.

## 7. Stop / wrap-up procedure

When the user says stop, wrap up, or that the usage limit is near:

1. "Finish this batch and wrap up" → let the running agents finish, launch nothing new.
   "Stop now" / limit near → stop the agents (`TaskStop`), do not wait for reports.
   Either way write the handoff notes (below) and commit them **while waiting**, so a
   cut-off chat still leaves a resumable repo.
2. Check the tree as in resume step 2: verify, commit what passes with
   `tools/commit_batch.sh`, park or revert what fails. Never leave the build broken in a
   commit.
3. Do a checkpoint (section 4) without launching anything, then the full handoff of
   CLAUDE.md §8: `STATE.md` "Running / next" (stopped, nothing running, what is first,
   anything half-done), `docs/queue.md` (open items in order, next free number), this
   playbook, any user decision or approval given in the chat.
4. Go through the checklist in section 9, commit, confirm `git status --short` is empty.
5. Final report: progress number, what was done, what is first when we continue.

## 8. Things the user has decided or approved (also in CLAUDE.md / STATE.md)

- Only Fable (main) + Opus 5.5 (agents). Few parallel agents. Infinite loop until "stop".
- **Light-Fable mode, option A (2026-11-28)**: agents verify and commit through the
  scripts; Fable dispatches from the queue and reviews at checkpoints. The user watches
  the usage for a few batches. If it is not low enough, the user may ask for option B
  (the main session on Opus runs the dispatching; Fable only for the checkpoint review)
  — do not switch on your own.
- Compiler download approved once (2026-11-21): PS2 MWCC builds from the
  `decompme/compilers` GitHub set only, run only inside the Docker container. Any other
  download or system-wide install needs a new yes from the user.
- Nothing is installed system-wide; tools live in `.venv/`, the Docker image, `tools/`.
- The user keeps chats short: stop → new chat → "continue" (CLAUDE.md §8).
- The user tells us when the 5-hour usage limit is near; treat that as "wrap up now" —
  unless they say "finish this batch and wrap up": then the running agents finish and
  nothing new is launched. After a stop the user comes back when the limit has reset and
  says "continue".
- Not a user rule, a fact to keep in mind: on 2026-11-28 the app warned that the weekly
  usage would run out early. Most of the usage is the Opus agents, so option A alone
  does not fix that; the user decides how many batches to run per day.

## 9. Handoff checklist (run at every stop)

- [ ] No agent running; nothing half-written outside git (`git status --short` empty
      after the final commit; `scratch*/` is ignored and disposable).
- [ ] `tools/verify.sh` passed on the last commit, and the progress line in `STATE.md`
      equals its output.
- [ ] `docs/queue.md` has the next items of both lanes written out completely enough for
      an agent to work from them without this chat, with "Needs" and the next free batch
      number correct; ticked items match `git log`.
- [ ] `STATE.md` "Running / next" says stopped, what is first, and lists the results
      waiting outside the build (`staging/`, `staging/fixes/`).
- [ ] Anything learned in this chat about *how to work* is in this playbook or in
      `docs/agent_brief.md`; anything learned about *how to match code* is in
      `docs/decomp_guide.md` or a notes file.
- [ ] Every user rule / approval from this chat is in `CLAUDE.md` or `STATE.md`.
- [ ] Nothing needed is only in chat history or in Claude's memory folder.
