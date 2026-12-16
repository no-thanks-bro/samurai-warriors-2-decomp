# Main-session playbook

How the main session (Fable, the "brain") runs the decomp loop. `CLAUDE.md` holds the
user's rules; `STATE.md` holds where the project is; `docs/queue.md` holds the work that
is lined up; this file holds **how to operate**, so a brand-new chat (maybe on another
Claude account) can carry on with no chat history. `docs/agent_brief.md` is the standing
brief every agent follows and `docs/decomp_guide.md` is the agents' manual — neither is
for the main session to read through.

**Since 2026-11-28 the project runs in light-Fable mode ("option A", CLAUDE.md §7):**
agents verify and commit their own work through scripts, the work comes from the queue,
and the main session only dispatches between checkpoints. It ran for batches 60–224
(thirty-nine checkpoints) without a failed commit; the user kept it. One commit (batch 90) took
in three renames another agent had staged — the cause was the local post-commit hook,
fixed in batch 91 (section 5).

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
or large tools). A new chat must be opened in this same folder.

**The repo is published, working files included** (user, 2026-12-02; `CLAUDE.md` §9).
Every batch commit is pushed at once (user, 2026-12-02): `tools/commit_batch.sh` runs
`tools/push.sh` after its commit, and the main session runs `tools/push.sh` after its
own commits (checkpoint, handoff). Nobody runs a bare `git push`. `tools/push.sh` pushes
`main` to `origin`, never forces, asks nothing on the keyboard and ends `PUSH: OK …` or
`PUSH: FAILED - <why>`; a failed push leaves the commits local and the next push carries
them. If the reason is the GitHub login, the user signs in again by running
`git push origin main` once in their own terminal. The history is never
rewritten (no amend of pushed commits, no force-push). Because everything is public, no
file and no commit message may contain a personal detail (a user-profile path, an e-mail
address, a real name, a machine name): `tools/check_personal.sh` refuses such a commit
through local git hooks, and its full check (`tools/check_personal.sh`, no argument,
last line `PERSONAL CHECK OK`) runs before every push. The hooks, the public commit
identity (`git config --local user.name` / `user.email`) and the list of personal
strings (`.git/personal_patterns`) live inside `.git`: on another PC or a fresh clone
they are missing — set the identity, write the patterns file and run
`tools/check_personal.sh --install-hooks` before the first commit there.

## 2. The loop between checkpoints (cheap on purpose)

**Launch.** Two Opus agents at a time, one per lane (`Agent` tool, `model: "opus"`,
`subagent_type: "general-purpose"`; they run in the background and report back). The
whole brief is this, with the numbers filled in:

```
You are batch N, the <real-build | harness-only> agent of the Samurai Warriors 2 (PS2)
matching decompilation. The repo is your working directory.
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
  `git log --oneline -3 && git status -sb` (the commit is there; nothing of that
  agent is left uncommitted; the first line shows no `[ahead N]`, so it is pushed — if
  it does, run `tools/push.sh` once and read its last line), then launch the next open
  item of that lane whose "Needs"
  are ticked. No own verify run, no reading of the notes, no `STATE.md` edit, at most one
  line in the chat. If the lane's next item needs a batch that is still running, leave
  the lane idle until that batch is committed.
- `NOT COMMITTED`, `NEEDS FABLE: yes`, a report without those two lines, an agent cut
  off, or a lane with no open item → that is a checkpoint now (section 4), at least for
  the part that needs a decision.
- A `CHECKPOINT` line reached in the queue → section 4.
- **A small `NEEDS FABLE: yes`** (a conflict to decide at a later promotion, a mislabelled
  function, a tool fix someone must make) is not a full checkpoint: take the decision,
  write it into the queue item that will act on it (or into the backlog), and commit only
  that — `git commit --only docs/queue.md -m "Queue item N: …"` after checking that
  `.git/batch_commit.lock` does not exist. Then go on dispatching. A rule every agent
  should know at once goes into `docs/agent_brief.md` the same way. Tool fixes are made
  by the next real-build item, not by the main session.
- **Decision patterns that worked** (write them into the item as "Decision (main
  session): …"). A prototype or declaration two units want differently: "first change
  the shared declaration and run `tools/harness_all.py` + `tools/check_parked.sh`; if
  every unit and parked score stays the same, that is the declaration; if anything
  changes, each unit keeps its own local one" (batches 77, 83, 87: adopted twice,
  rejected once — the agent settles it in a few minutes). A unit boundary a harness
  agent corrected (`NEEDS FABLE: yes — boundary`): read the evidence in its notes
  ("Unit boundary"), look at the neighbouring `config/file_map.csv` rows; if the
  neighbours are plain asm units, confirm the corrected row with "the sha1 gate is the
  judge; fall back to the narrower row if the build does not match" (batch 86 → 87).
  Two or three file-map units that are one source file (a real-build agent reports that
  a function matches only with a function of the neighbouring unit defined above it —
  an argument register kept across the call, or a temp kept out of `v0`): look at the
  `config/file_map.csv` rows between the two addresses; if they are contiguous, write
  "merge them into one C unit named after the first, one `INCLUDE_ASM` line per
  function, the sha1 gate is the judge, fall back to the old rows if it does not match"
  into the next real-build item, and give the unit's untouched functions to the harness
  lane as a from-scratch item that takes its types from the existing `src/` file
  (batches 97 → 101 → 104: sha1 OK at the first build, 43 functions in one batch).
  A harness agent that reports a whole source file (`NEEDS FABLE: yes — boundary`, a
  callee that must be `static` for callers in several file-map units, `.bss` / `.sbss`
  in reverse text order across those units, a table mixing units): if the rows are
  contiguous, write "merge the rows A … B into one C unit named after the first; two
  builds — the merge alone first (sha1 OK, same progress number), then the staging
  functions and the static linkage; fall back to the narrowest merge that matches"
  into the promotion item (batches 106 → 107: 24 rows, 201 functions, sha1 OK at the
  first build). Then feed the merged unit's untouched functions to the harness lane in
  groups of 40–50 (batch 110: 48 of 48), each group a new `staging/<unit>.c` promoted
  by the next real-build item — and put another unit between two groups of the same
  file, so the second group never waits for the first one's promotion.
- **A lane must not idle while the other one works.** When the harness lane's next
  item needs a promotion that is still running, launch the next harness item that
  needs nothing instead (write one ahead at every checkpoint; 134 ran beside 127 this
  way). A second harness agent beside the first is fine when the two write different
  staging files — three agents (one real build, two harness) ran through batches
  129–136 without a path conflict; never more than three, never two real-build
  agents.
- **Not a report:** a notice that an agent "is waiting on its own background work"
  (its check or commit is still running) — wait for the hand-back with the two
  closing lines. A hand-back can also arrive a second time; compare its commit hash
  with `git log` before acting on it. After the hand-back the same agent may still
  send "waiting" and "finished" notices (batches 147, 149, 152) — they need nothing.
- **Leads go into the next item at once.** When a report or a notes file names a
  cheap lead for a unit the lane's next item works in (a form that will probably
  match a parked function, one declaration to share), add it to that item as a step
  and commit the queue (the small-decision way above) before launching it.
- **A ticked item does not mean its agent has finished.** Real-build agents often commit
  twice (the promotion first, the rest later); the tick appears at the first commit.
  Launch the lane's next item only after the agent's report arrived (`ListAgents` shows
  it as completed) — two real-build agents must never run at once.
- The harness lane's next item may be launched while the real-build agent of the old
  pair is still finishing, as long as its "Needs" are ticked; say in the launch message
  which real-build batch is running now and which comes next.
- An uncommitted edit of the main session in `docs/queue.md` or `STATE.md` is swept into
  the next agent commit (the script commits those files). So: edit, then commit at once.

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
- Agents' own tools worth knowing by name (usage lines in each; all in guide §2):
  `tools/promote.py` (staging → src), `tools/gen_variants.py` (variant templates; every
  large function is written this way), `tools/apply_variant.py`, `tools/harness_all.py`
  (all units in ~5 s), `tools/check_parked.sh` (every parked attempt compiled and scored
  in ~7 s, report-only), `tools/store_decode.py` / `tools/case_stores.py` (store blasts),
  `tools/local_protos.py` (header clean-up worklist).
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
- **Count what is still asm in the units that are already in the build before
  opening new ones**: `tools/funcasm.py --unit <unit>` prints every function with
  `C` / `asm`. At the checkpoint after batch 120 this showed eleven units that had
  entered the build early for one or two functions and were otherwise untried (about
  480 functions); they brought 1.1–1.6% per interval (batches 121–136). The current
  counts are the first backlog bullet of `docs/queue.md`. Two item shapes work for
  them: (a) harness lane — "the unit's 40–50 untried functions under 0x200 (or
  0x260)" as a staging group that takes its types from a copy of the `src/` file,
  merged by the next real-build item; (b) real-build lane, as steps after the
  promotion — "the 10–15 small functions of unit X, directly in the build, draft
  all, compile once", and a unit's large functions as templates **once its small
  ones are C** (then they go in 3–5 runs each: put them into the item that merges the
  small ones or the one after it, 8–10 functions in order). The three-or-four-entry
  limit for "as budget allows" lists holds for parked retries and for units whose
  types are not known yet.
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
- Size and cost (batches 60–76): a batch takes an Opus agent 23–60 minutes and
  250k–625k tokens — a promotion plus a few functions is the cheap end, a from-scratch
  unit or 8 large functions the dear end. One checkpoint interval (4 batches) is
  1.5M–2.1M tokens and brought +0.7–1.0% each time.
  Batches 77–88: 340k–600k tokens per batch (one from-scratch unit with a wrong file-map
  boundary: 810k, 72 minutes); the three intervals cost 1.8M / 1.9M / 2.3M tokens and
  brought +0.88% / +1.47% / +1.19%. Twelve batches (three intervals) fit in a bit more
  than one 5-hour usage window: the limit hit during the third interval.
  Batches 89–92 (one interval, 2026-12-04/05): +0.556% in the build (22.338% → 22.894%)
  plus ItemModel complete in staging (+0.47% when promoted). The 5-hour limit hit during
  the second pair, so with the main session on Fable **one interval of 4 batches is about
  one usage window**; the user now asks for one interval per sitting.
  Batches 93–96 (one interval, 2026-12-06): +1.136% (22.894% → 24.030%, +38 functions,
  three units promoted) for about 1.16M agent tokens (304k / 306k / 328k / 221k) and
  43–62 minutes per batch — the cheapest interval per percent so far. It fitted in one
  sitting with room left, PC crash included.
  Batches 97–104 (two intervals in one sitting, 2026-12-06): +0.799% and +0.814%
  (24.030% → 25.643%, +61 functions, 69 → 71 units, 43 more functions waiting in
  staging) for about 0.86M and 0.91M agent tokens (115k–307k per batch, 34–52 minutes
  each). Two intervals fitted in one sitting without a cut-off.
  Batches 105–112 (two intervals in one sitting, 2026-12-07): +1.346% and +0.622%
  (25.643% → 27.611%, +149 functions, 29 more waiting in staging) for about 1.06M and
  0.86M agent tokens (189k–355k per batch, 31–55 minutes each). No cut-off.
  Batches 113–116 (a third interval in the same sitting, 2026-12-07): +0.779%
  (27.611% → 28.390%, +71 functions, 17 more waiting in staging) for about 0.83M agent
  tokens (159k–278k per batch, 39–46 minutes each). Three intervals fitted in one chat.
  Batches 117–136 (five intervals in one chat, 2026-12-07 / 08; the user asked for
  "maximum 4 or 5 rounds"): +0.785% / +1.232% / +1.632% / +1.189% / +1.139%
  (28.390% → 34.367%, +470 functions, 70 → 74 units) for about 0.83M / 0.94M / 0.83M /
  0.82M / 0.74M agent tokens (70k–365k per batch, 20–55 minutes each). The 5-hour
  usage limit hit once, after about ten and a half batches; the rest fitted in the
  next window.
  Batches 137–144 (two intervals in one chat, 2026-12-08 / 09): +0.944% and +1.712%
  (34.367% → 37.023%, +226 functions, 74 → 75 units) for about 1.31M and 1.15M agent
  tokens (246k–366k per batch, 19–62 minutes each). No cut-off. The second interval
  ran as one real-build agent beside two harness agents, then one real-build agent
  that merged both staging files.
  Batches 145–152 (two intervals in one chat, 2026-12-09): +0.734% and +1.563%
  (37.023% → 39.320%, +201 functions, 75 → 79 units) for about 1.19M and 0.73M agent
  tokens (129k–365k per batch, 31–60 minutes each). No cut-off. Four from-scratch
  units (146, 148, 150, 151) and four real-build batches; nothing waits in staging.
  Batches 153–164 (two rounds of 6 in one chat, 2026-12-09 — the user asked for "2
  rounds, about 12 batches"): +1.969% and +1.488% (39.320% → 42.777%, +210 functions,
  79 → 90 units) for about 1.3M agent tokens plus batch 156 (not reported — it was
  cut off after its commit) and about 1.4M (138k–351k per batch, 20–45 minutes
  each). The 5-hour limit hit once, a few minutes after the first launch.
  Batches 165–176 (two rounds of 6 in one chat, 2026-12-09 / 10 — the same request
  again): +1.937% and +2.078% (42.777% → 46.792%, +174 functions, 90 → 97 units) for
  about 1.37M and 1.27M agent tokens (107k–355k per batch, 25–60 minutes each; the
  from-scratch batches are the dear ones at 180k–355k, a promotion with five large
  functions cost 242k). The 5-hour limit hit once, during the twelfth batch.
  Batches 177–184 (two intervals in one chat, 2026-12-12 — "2 checkpoint intervals,
  just 8 batches"): +0.755% at the checkpoint after batch 179 and +1.586% after it
  (46.792% → 49.133%, +131 functions, 97 → 106 units, nothing waiting in staging) for
  about 1.8M agent tokens (107k–275k per batch, 30–75 minutes each; the last
  promotion batch took four units for 107k). No usage cut-off; one power loss.
  Batches 185–192 (two rounds in one chat, 2026-12-12 / 13 — "2 checkpoints or
  rounds, something like 8 batches"): +0.685% at the checkpoint after batch 187
  and +1.909% after it (49.133% → 51.727%, +124 functions, 106 → 113 units, nothing
  waiting in staging) for about 1.84M agent tokens (104k–315k per batch, 33–63
  minutes each; a promotion of three small units plus two large functions cost
  104k, a promotion plus nine large functions 315k). No cut-off.
  Batches 193–200 (two rounds in one chat, 2026-12-13 — the same words): +0.536%
  at the first checkpoint (one real-build batch in) and +2.287% after it (51.727%
  → 54.550%, +88 functions, 113 → 118 units, nothing waiting in staging) for about
  2.1M agent tokens (120k–364k per batch, 28–61 minutes each; the study cost 120k
  and gave six functions, the four real-build batches 305k–364k each for the
  promotions plus 6–8 large functions). No usage cut-off; one power loss.
  Batches 201–208 (two rounds in one chat, 2026-12-13 — the same words again):
  +0.570% at the first checkpoint (one real-build batch in) and +1.724% after it
  (54.550% → 56.844%, +54 functions, 118 → 120 units, nothing waiting in staging)
  for about 1.8M agent tokens (104k–338k per batch, 25–86 minutes each; the study
  cost 338k and gave five functions, a merge of four rows plus 18 promoted
  functions 236k). Fewer functions than the sittings before, more bytes each:
  what is left in the open units is large. No cut-off.
  Batches 209–216 (two more rounds in the same chat, 2026-12-13 — "continue for 2
  more checkpoints"): +0.395% at the first checkpoint (one real-build batch in)
  and +2.003% after it (56.844% → 59.242%, +59 functions, 120 → 124 units,
  nothing waiting in staging) for about 1.6M agent tokens (117k–275k per batch,
  23–55 minutes each; a from-scratch batch that matched 27 of 27 cost 117k, the
  study 117k for three functions). One PC crash, no usage cut-off. Sixteen
  batches in one chat worked.
  Batches 217–224 (two rounds in a new chat, 2026-12-15 / 16 — "only do 2
  checkpoints or rounds. In total it should be 8 batches"): +0.530% at the first
  checkpoint (one real-build batch in) and +2.152% after it (59.242% → 61.924%,
  +149 functions, 124 → 127 units, nothing waiting in staging) for about 1.9M
  agent tokens (101k–316k per batch, 24–80 minutes each; the study cost 292k and
  gave four functions, the opener that took untried small functions of old units
  301k for 41 functions, a merge of ten rows plus 31 promoted functions 244k).
  The chat's context was summarised once in the middle; the queue head and
  `STATE.md` "Running / next" carried the sitting across it. No cut-off.
- **A sitting of 12 batches** (153–164) ran as six harness and six real-build batches:
  the harness items finish in half the time, so three of the second round's items
  (159, 160, 162) were written and launched before the first checkpoint; the
  real-build lane then ran 155 → 157 → 161 → 163 → 164 one after the other, two
  promotions each, and nothing waited in staging at the stop. Write the real-build
  promotion items as soon as the harness reports are in (a `--only docs/queue.md`
  commit), so the lane never waits for the checkpoint; the checkpoint itself (own
  verify, `STATE.md`) runs while only harness agents work.
- **The same sitting a second time (165–176), a little tighter**: the three harness
  items of round 2 and then the three promotion items were written into the queue in
  the first minutes (function lists from `tools/funcasm.py --unit`, rows from
  `config/file_map.csv` — a few commands), so every later step of the main session
  was: read the two closing lines, write the "Decision (main session): …" lines the
  report asks for into the promotion item (`--only docs/queue.md` commit), launch
  the next item. A from-scratch item that asks for a boundary report always ends
  `NEEDS FABLE: yes — boundary`, also when nothing changes — that is a small
  decision (playbook §2), not a checkpoint. Launch order that kept three agents busy
  without two real-build agents: 165 + 166 + 168 → 170 (when 166 reported) → 167 +
  172 (when 168 reported) → 174 → 176 → 169 → checkpoint → 171 → 173 → 175. The
  round-1 checkpoint's own verify ran after 169 with no agent running; the ticked
  items stayed in the queue until the handoff because later items pointed at one of
  them ("as item 167 step 1 describes") — write each promotion item complete in
  itself instead.
- **A sitting of 8 batches as four harness and four real-build batches (177–184)**:
  the real-build lane opened with an item that needs no staging file (177: the
  static-callee scan, leads, large functions) beside two from-scratch harness items
  (178, 180); the other two harness items (182, 183 — 183 was written in the first
  minutes from `tools/funcasm.py --unit` lists) started as harness slots came free,
  so all four harness batches had reported before the second real-build batch
  ended. The real-build lane then ran 179 → 181 → 184 alone, each promoting two to
  four staging files (a complete sibling-family unit with no data and no parked file
  costs a promotion a few minutes, so four in one batch is fine when two of them
  are of that kind). The first checkpoint's own verify ran when 179 had reported —
  six batches in, because the build directory is the real-build agent's while it
  runs; the report to the user went out then. While the last two real-build batches
  ran alone, the main session wrote the next sitting's harness items and the
  playbook's handoff parts, so the stop itself was short.
- **The same shape again (185–192), with an eighth item written in the first
  minutes**: the queue held seven items, so the eighth (192, a from-scratch unit
  from the backlog; its function list from `tools/funcasm.py --unit`, its rows
  from `config/file_map.csv`) and the sitting's launch order were written into the
  queue before the first launch. Launch order: 185 + 186 + 188 → 190 (when 188
  reported) → 192 (when 186 reported) → 187 (when 185 reported) → checkpoint (own
  verify with only a harness agent running) → 189 → 191. Each from-scratch report
  got its "Decision (main session): …" lines under the promotion item at once; the
  last promotion item (191) was rewritten to take 192's two files too, with a
  shorter list of large functions, and "commit after each promotion that builds".
  The next sitting's items were written while 189 ran alone. The main session's
  own edit scripts (queue, `STATE.md`) run with the Windows Python: open files
  with `encoding='utf-8'` and keep the file's line endings (`newline=''`).
- **And again (193–200), with a study as the fourth harness item**: launch order
  193 + 194 + 196 → 198 (when 194 reported) → 200 (when 196 reported) → the own
  verify at once when 193 reported (no real-build agent running, four minutes) →
  195 → the checkpoint's report when the fourth batch (198) reported → 197 → 199.
  Item 199 (the study's fix files, what the earlier items left) was written at
  the first checkpoint; the next sitting's eight items went into the queue while
  195 ran and were corrected with one small commit after each later report, so
  the stop needed only the queue's head, the backlog bullet, `STATE.md` and this
  file (one Python script, written while the last batch ran). An "as budget
  allows" entry that three items in a row did not reach (func_00167AD0) went to
  the top of the next item. Running `tools/funcasm.py` while the own verify runs
  fails for some units (`asm/` is being rewritten) — take the lists before or
  after.
- **And again (201–208)**: launch order 201 + 202 + 204 → 206 (when 204 reported)
  → 208 (when 202 reported) → the first checkpoint's report when four batches
  (all harness) had reported → the own verify when 201 reported (86 minutes in)
  → 203 → 205 → 207. A harness report that widens a merge (202: four rows, not
  three) means rewriting the promotion item at once — step by step, with the
  fallbacks in order (the wide merge, the narrow one, the old rows) — and it
  built at the first try. The next sitting's six promotion / harness items were
  written while 203 ran alone (function lists from `tools/funcasm.py --unit`,
  which worked while the real-build agent was not configuring); the real-build
  opener (209) and the backlog bullet went in with the final script, when the
  last batch's "What remains" was known. Docker Desktop is down after a reboot:
  check it before the first launch, not after an agent fails.
- **And again (209–216)**: launch order 209 + 210 + 212 → 214 (when 212 reported)
  → 216 (when 210 reported) → the own verify and the report when 209 reported →
  211 → 213 → 215. Every from-scratch report changed its promotion item (a row
  that is another unit's tail, three rows that are one file, a merge that needs
  `.sdata` and one `.rodata` range from C) — rewrite the item at once, with the
  fallbacks in order. Hand-overs between real-build items ("item 215 can make
  this change with its promotion") go into the next item as one more step the
  moment the report arrives.
- **And again (217–224)**: launch order 217 + 218 + 220 → 222 (when 220 reported)
  → 224 (when 218 reported) → the own verify and the report when 217 reported →
  219 → 221 → 223. The real-build opener needed no staging file (the untried
  small functions of old units, found by a new tool) and was the best batch of
  the sitting. The next sitting's four harness items were written while 219 ran
  alone (in the scratch directory — the real-build agent owns the tree), the
  promotion items while 221 ran, the opener after the last report, when
  `tools/untried.py` gave the current lists; one Python script then wrote the
  queue, `STATE.md` and this file. A queue step that asks an agent to change
  `docs/agent_brief.md` cannot be done by the agent (the brief's hard rule) —
  the main session makes that edit itself at the checkpoint. The final own
  verify runs in the background while the handoff is written.
- **Before writing a from-scratch item, look the unit up in `config/units.csv`**
  (item 210 asked for Bullet.c, which had been a C unit for a long time — the
  line came from an old backlog bullet). And once per sitting, count what is
  still asm **inside** the C units and has no parked file (`tools/untried.py`
  after batch 217; before it: `tools/funcasm.py --unit` for every unit of
  `config/units.csv` against `nonmatching/<unit>/`): at the checkpoint after
  batch 215 that was 176 functions, 319,840 bytes — as much work as the rows
  nobody opened (about 434,000 bytes), and easier.
- **When the harness lane finishes its interval early** (both harness items reported
  while the first real-build item still runs): do not wait for the checkpoint — write
  the next from-scratch item at once (a `--only docs/queue.md` commit), launch it,
  and let the next real-build item take two promotions. The batch count of the
  sitting stays the user's number: count every launched batch, whichever interval
  its number belongs to (145–152 ran as 145 / 146 / 148, 150, 147, 151, 149, 152).
- **Shape of an interval that worked best (141–144)**: write the real-build item so
  that it needs no staging file (leads, large functions of open units) and launch it
  together with two harness items that each take a whole unit's functions under 0x400
  into different staging files; the fourth batch is the real-build item that merges
  both (two promotions) and takes what they left. Write the decisions the harness
  reports ask for (prototype conflicts, parked files to move, the commit paths) into
  that merge item as each report arrives — a `--only docs/queue.md` commit while the
  other agents run is fine.
- **What fits in a batch**: agents treat about 250 tool calls as a batch (the brief says
  so since the checkpoint after batch 100). A real-build item's fixed parts (a
  promotion, fix files, a merge) plus two or three large functions fill it; what stands
  further down an "as budget allows" list is not reached. So keep those lists to three
  or four entries, and move an entry that was deferred twice to the top of the next
  item (or back to the backlog) instead of copying the tail forward again.
- Numbers in an item ("N functions of the unit are C") come from a tool's own line
  (`mwcc_try.py`'s N / N, `tools/verify.sh`), not from counting lines with `grep`
  (the checkpoint after batch 100 counted `INCLUDE_ASM` lines as C functions).
- Do not write "twin of" / "stamp of" into an item unless a notes file shows it with a
  diff: two such guesses in item 109 were wrong (checkpoint after batch 112). Write
  "may be related — check before stamping".
- A step that changes a shared declaration (a header move, one prototype for three
  local ones) must not be queued while the harness lane writes a staging group of the
  same unit — put it into the promotion item after that group.
- Every study item gets a scan step for further members: batch 102's larger match came
  from its scan, not from the member list it was given.
- **The best-paying pattern is a from-scratch unit in the harness lane and its promotion
  in the next real-build batch** (78 → 81, 82 → 83, 86 → 87, 88 → 89, 92 → 93, 94 → 95):
  16–22 functions each, every one promoted without a code change. Keep one going per pair while there
  are units to open; put a study in the harness slot only every second pair.
- The dear real-build batches were the ones that retried parked functions or took large
  functions to the full run cap (79: 555k for +2 functions; 83: 600k). Queue a retry only
  with an idea that a test already showed on that function, with a lower cap.
- What a batch yields: a from-scratch unit gives 85–90% of its functions when it is a
  sibling of a unit already done, 55–65% (the small half plus one or two large) for a
  new family. A real-build batch of large functions written as templates: 4–8 functions,
  2–7 runs each. A study of one mismatch class with 3+ members: 4–5 functions at once
  plus a rule for the guide (both studies so far solved their class).
- Mix that worked: real-build lane = promotion of what waits + large functions of open
  units; harness lane = alternate a from-scratch unit with a study. Never more than two
  staging units waiting.
- Writing items: give every function's size; never call a function "cheap" from a scan
  hit alone. Put "as budget allows" lists in priority order. Name the files the other
  lane will move or edit during the batch, and tell a study to copy its member files to
  its scratch directory first. When an item retries parked functions, say what the new
  idea is and give a lower run cap. Decisions of the main session go into the item as
  "Decision (main session): …" so the agent does not re-open them.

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

0. Timing: start `tools/verify.sh` in the background as soon as the interval's last
   real-build batch has reported, and read the notes meanwhile. Edit `docs/queue.md` /
   `STATE.md` only when no agent is running, and commit only after the verify result is
   in. The `STATE.md` edits are easiest as one small Python script (replace the
   "Checked with …" paragraph, the "Running / next" block, add the Done lines before
   `## Lessons learned` and the lessons before `## How to build / verify`).
1. Run `tools/verify.sh` yourself (a few minutes; it uses the build directory, so do
   not launch a real-build agent until it has finished — a harness-only agent can
   start at once). Pass = last line `VERIFY PASS` with the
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
   <noreply@anthropic.com>`), then `tools/push.sh` (last line `PUSH: OK …`).
7. Print the progress report to the user (section 6) and launch the next pair.

## 5. Cut-offs and odd cases

- **The usage limit cut agents off and the user says "continue" in the same chat**:
  check `git status`, then resume each cut-off agent with `SendMessage` to its agent id
  (it keeps its context; tell it to re-run `tools/verify.sh` first and fix anything
  half-written, then finish with the commit script). This worked on 2026-11-30 for both
  agents of a pair: `SendMessage` is a deferred tool (load it with `ToolSearch`
  `select:SendMessage`), the `to` is the agent id from the failed-task notification, and
  the message says what was committed meanwhile by the other lane (a header change, a
  promotion) so the agent refreshes its header snapshot. In a new chat that is not possible:
  do step 2 of the resume checklist, then re-launch the same queue item — its brief is
  unchanged, add one line: "an earlier agent was cut off; your files on disk are its
  partial work, check them first".
  Done again on 2026-12-05 (batches 91 / 92): add "do not start any new function: finish
  what is in hand, the notes, and commit" to the resume message when the user wants the
  round closed — the two agents then needed 10 and 2 minutes.
  Done a third time on 2026-12-08 (batches 127 / 134, cut off in the middle of their
  work): the failed-task notices give the ids; each message listed the agent's own
  uncommitted files from `git status`, what others had committed meanwhile, and "run
  `tools/verify.sh` first" — both finished normally (10 and 22 minutes).
- **The PC (or the app) crashed while agents ran, and the user says "continue" in the
  same chat** (2026-12-06, batches 93 / 94): the chat shows a notice that the agents
  "didn't finish before the previous session ended", with their ids. Check
  `git status` / `git log` and that no `.git/batch_commit.lock` or `.git/index.lock` is
  left; start Docker Desktop first (it is down after a reboot — section 1 step 3) and
  wait until `docker info` answers; then resume each agent with `SendMessage` to its id
  exactly as after a usage cut-off (what is committed, what is uncommitted on disk and
  may be half-written, what the other lane committed meanwhile, "re-run
  `tools/verify.sh` first"). Both agents carried on from their transcripts and finished
  normally; a file an agent's tool was writing at the crash was intact.
- **A power loss while three agents ran** (2026-12-12, batches 177 / 182 / 183; the
  user said "I lost power. Please continue." in the same chat): the same recovery a
  fourth time. The chat shows one notice with the three agent ids ("didn't finish
  before the previous session ended"). `git status` showed each agent's uncommitted
  files, no lock was left; Docker was down — start it (section 1 step 3) and wait
  for `docker info` in a loop before anything else; the user may start it
  themselves at the same moment, which is harmless. Then one `SendMessage` per
  agent: what of its work is committed, which uncommitted files on disk are its own
  and may be half-written (a real-build agent also: `build/` and `asm/` may hold
  half-written files, so `tools/verify.sh` first), what the others committed
  meanwhile, who runs beside it. An agent that had written nothing yet simply
  started its item again. No file was damaged; all three finished normally.
- **A PC crash with one real-build and two harness agents running** (2026-12-13,
  batches 209 / 214 / 216; the user: "My pc crashed. Please continue."): the
  notice with the three ids, a clean tree (the real-build agent had committed two
  parts, the harness agents nothing yet), no lock, Docker down. Start Docker,
  wait for `docker info`, then one `SendMessage` per agent as before (what is
  committed, that its scratch directory may hold a half-written file, what
  others committed meanwhile, who runs beside it; the real-build agent:
  `tools/verify.sh` first). All three finished normally.
- **A power loss with one real-build agent running whose work was all committed**
  (2026-12-13, batch 195; the user: "I lost power. Please continue. I'm not sure
  if we were finished or not."): the chat shows the notice with the agent id;
  `git log` had four commits of the batch, `git status` was clean and the queue
  item ticked, but the notes held only the summary and no report had come. Tell
  the user in one line where the sitting stands (6 of 8 batches done), start
  Docker and wait for `docker info`, then one `SendMessage`: what is committed,
  that nothing after it is on disk, what others committed meanwhile, "run
  `tools/verify.sh` first, start no new function, complete the notes, commit,
  hand back with the two closing lines" — 12 minutes, then the lane went on.
- **The limit cut agents off and one of them had already committed** (2026-12-09,
  batch 156): its queue item is ticked, `git log` has its commit and `git status`
  shows none of its paths — it needs no resume; read its notes for the decision it
  asks for. Resume only the agents whose files are uncommitted. The user's "Try
  again" after such a cut-off means "continue from where you left off".
- **`tools/push.sh` says `PUSH: FAILED` although the push went through**: an agent's
  commit and push ran at the same moment as the main session's (2026-12-06). Run
  `tools/push.sh` once more and read its last line; `git status -sb` without
  `[ahead N]` settles it.
- **Staged files of another agent in a commit** (batch 90): the local post-commit hook
  (UTC time) amended with the whole index. Since batch 91 the hook amends from the
  commit's own tree and `tools/commit_batch.sh` writes UTC dates itself, checks that its
  commit holds only its own paths and does not push if not (`NEEDS FABLE: yes — commit
  holds foreign paths`). The hook lives in `.git`: after a fresh clone, or if
  `tools/check_personal.sh` changes, run `bash tools/check_personal.sh --install-hooks`.
  The main session's own commits stay `git commit --only <files>`.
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
4. Go through the checklist in section 9, commit, run `tools/push.sh`, confirm
   `git status -sb` shows a clean tree with nothing ahead of `origin/main`.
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
- 2026-11-29: the user stopped with "let the running batches finish, do the checkpoint,
  then wrap up; I'll say when to continue" — the checkpoint and the full handoff were
  done after batches 75 / 76 and nothing new was launched. Light-Fable mode (option A)
  stays as it is; the user did not ask for option B.
- 2026-11-30: the user said "continue" (batches 77–88 ran). The 5-hour limit cut off
  batches 87 / 88 once; after the reset the user said "continue from where you left off"
  in the same chat and both agents were resumed. Then: "finish this round, wrap up and
  report, but don't launch the next pair; I'll let you know when to continue" — the
  running batch finished, the checkpoint after batch 88 and the full handoff were done,
  89 / 90 were not started. Light-Fable mode (option A) stays; option B was not asked for.
- 2026-12-04: the user said "continue" in a new chat (batches 89–92 ran). During the
  round: "do this batch, commit, push and wrap up; don't start the next batch — we only
  do these 4 and don't start the next 4; wrap up so a new chat continues from where we
  left off". The 5-hour limit cut off batches 91 / 92; after the reset (2026-12-05) the
  user said "continue from where you left off" in the same chat, both agents were
  resumed and finished, then the checkpoint after batch 92 and the full handoff were
  done. 93 / 94 were not started. Light-Fable mode (option A) stays; option B was not
  asked for.
- 2026-12-06: the user said "continue" in a new chat (batches 93–96 ran; the PC crashed
  once during 93 / 94, the user said "continue" in the same chat and both agents were
  resumed). During 95 / 96: "let this round finish, but don't start the next round; wrap
  up everything and stop after this batch; commit and push as well; the next batch I
  will start in a new chat". The checkpoint after batch 96 and the full handoff were
  done; 97 / 98 were not started. Light-Fable mode (option A) stays; option B was not
  asked for. One round of 4 batches per sitting is how the user runs it now.
- 2026-12-06, second sitting: the user said "Continue, but I want you to do only 2
  checkpoint intervals. Meaning just 8 batches. After that, just wrap up. And I'll
  continue in the new chat later." Batches 97–104 ran with the checkpoint after batch
  100 in between (report printed, work not paused); after 104 the checkpoint and the
  full handoff were done and 105 / 106 were not started. No cut-off happened. When the
  user names a number of intervals, write it into the queue's head and `STATE.md`
  "Running / next" at the first checkpoint, so a cut-off chat knows where to stop.
  Light-Fable mode (option A) stays; option B was not asked for.
- 2026-12-07: the user said the same words in a new chat ("Continue, but I want you to
  do only 2 checkpoint intervals. Meaning just 8 batches. After that, just wrap up. And
  I'll continue in the new chat later."). Batches 105–112 ran with the checkpoint after
  batch 108 in between; after 112 the checkpoint and the full handoff were done and
  113 / 114 were not started. No cut-off happened. Light-Fable mode (option A) stays;
  option B was not asked for. Two intervals per sitting is how the user runs it now.
- 2026-12-07, same chat, after the final report: "Let's continue for one more round" —
  one more interval (batches 113–116), then the checkpoint and the full handoff again;
  117 / 118 were not started. "One more round" = one checkpoint interval of 4 batches.
- 2026-12-07, a new chat (into 2026-12-08): "I want you to continue, but do maximum 4
  or 5 checkpoints or rounds, which with each round being 4 batches … you assume that
  I won't say a stop. So after 4 or 5th batch, if I'm not stopping you, you should
  stop by yourself." Five rounds ran (batches 117–136, a report at each checkpoint,
  work never paused); the usage limit cut two agents off once and the user said
  "it has reset now, please continue from where you left off"; after the checkpoint
  after batch 136 the main session stopped by itself with the full handoff; 137 /
  138 were not started. When the user names a maximum number of rounds, plan for the
  larger number, say so at the start, and stop by yourself after the last one.
  Light-Fable mode (option A) stays; option B was not asked for.
- 2026-12-08, a new chat (into 2026-12-09): "Continue, but I want you to do only 2
  checkpoint intervals. Meaning just 8 batches. After that, just wrap up. And I'll
  continue in the new chat later." Batches 137–144 ran with the checkpoint after
  batch 140 in between (report printed, work not paused); after 144 the checkpoint
  and the full handoff were done and 145 / 146 / 148 were not started. No cut-off
  happened. Light-Fable mode (option A) stays; option B was not asked for.
- 2026-12-09, a new chat : the same words again ("Continue, but I
  want you to do only 2 checkpoint intervals. Meaning just 8 batches. After that,
  just wrap up. And I'll continue in the new chat later."). Batches 145–152 ran with
  the checkpoint after batch 148 in between (report printed, work not paused); after
  152 the checkpoint and the full handoff were done and 153 / 154 / 156 were not
  started. No cut-off happened. Light-Fable mode (option A) stays; option B was not
  asked for.
- 2026-12-09, another new chat: "continue, but only do 2 checkpoints or rounds. In
  total it should be something like 12 batches. After that I want you to stop and
  wrap up. I'll continue in a new chat later." Read as two rounds of 6 batches
  (153–158, 159–164) with a checkpoint and a report after each; the standing interval
  of 4 was not changed. The usage limit cut the first three agents off right after
  the launch; the user said "Try again" and they were resumed. After 164 the
  checkpoint and the full handoff were done and 165 / 166 / 168 were not started.
  Light-Fable mode (option A) stays; option B was not asked for. When the user names
  a batch total that does not fit the 4-batch interval, split it into the number of
  rounds they name and say so at the start.
- 2026-12-09, a third chat (into 2026-12-10): the same words again ("continue, but
  only do 2 checkpoints or rounds. In total it should be something like 12 batches.
  After that I want you to stop and wrap up. I'll continue in a new chat later.").
  Two rounds of 6 ran (165–170, 171–176) with a checkpoint and a report after each.
  The usage limit cut the last agent (batch 175) off; the user said "Try again" and
  it was resumed with `SendMessage`. After 176 the checkpoint and the full handoff
  were done and 177 / 178 / 180 were not started. Light-Fable mode (option A) stays;
  option B was not asked for. Two rounds of 6 per sitting is how the user runs it now.
- 2026-12-12, a new chat: "Continue, but I want you to do only 2 checkpoint
  intervals. Meaning just 8 batches. After that, just wrap up. And I'll continue in
  the new chat later." Batches 177–184 ran (real build 177, 179, 181, 184; harness
  178, 180, 182, 183) with a checkpoint and a report after batch 179 (six batches
  had reported by then) and the final one after 184. A power loss cut three agents
  off; the user said "I lost power. Please continue." and they were resumed. After
  184 the checkpoint and the full handoff were done and 185 / 186 / 188 were not
  started. Light-Fable mode (option A) stays; option B was not asked for.
- 2026-12-12, a second new chat (into 2026-12-13): "continue, but only do 2
  checkpoints or rounds. In total it should be something like 8 batches. After that
  I want you to stop and wrap up. I'll continue in a new chat later." Batches
  185–192 ran (real build 185, 187, 189, 191; harness 186, 188, 190, 192) with a
  checkpoint and a report after batch 187 (five batches had reported by then) and
  the final one after 191. No cut-off happened. After 192 the checkpoint and the
  full handoff were done and 193 / 194 / 196 were not started. Light-Fable mode
  (option A) stays; option B was not asked for.
- 2026-12-13, a new chat: the same words ("continue, but only do 2 checkpoints or
  rounds. In total it should be something like 8 batches. After that I want you to
  stop and wrap up. I'll continue in a new chat later."). Batches 193–200 ran (real
  build 193, 195, 197, 199; harness 194, 196, 198, 200) with a checkpoint and a
  report when four batches had reported and the final one after 199. A power loss
  cut batch 195 off; the user said "I lost power. Please continue. I'm not sure if
  we were finished or not. If we were finished just tell me if not just continue
  until you finish." and the agent was resumed. After 199 the checkpoint and the
  full handoff were done and 201 / 202 / 204 were not started. Light-Fable mode
  (option A) stays; option B was not asked for.
- 2026-12-13, a second new chat: the same words ("continue, but only do 2
  checkpoints or rounds. In total it should be something like 8 batches. After that
  I want you to stop and wrap up. I'll continue in a new chat later."). Batches
  201–208 ran (real build 201, 203, 205, 207; harness 202, 204, 206, 208) with a
  checkpoint and a report when four batches had reported and the final one after
  207. No cut-off happened. After 207 the checkpoint and the full handoff were
  done and 209 / 210 / 212 were not started. Light-Fable mode (option A) stays;
  option B was not asked for.
- 2026-12-13, the same chat, after the final report of batches 201–208: "continue
  for 2 more checkpoints." — two more rounds of 4 (batches 209–216: real build
  209, 211, 213, 215; harness 210, 212, 214, 216) with a checkpoint and a report
  when four batches had reported and the final one after 215. The PC crashed
  once ("My pc crashed. Please continue." — the three agents were resumed). After
  215 the checkpoint and the full handoff were done and 217 / 218 / 220 were not
  started. "N more checkpoints" = N more rounds of 4 batches, then stop by
  yourself again. Light-Fable mode (option A) stays; option B was not asked for.
- 2026-12-15, a new chat: "continue, but only do 2 checkpoints or rounds. In total
  it should be 8 batches. After that I want you to stop and wrap up. I'll continue
  in a new chat later." Batches 217–224 ran (real build 217, 219, 221, 223;
  harness 218, 220, 222, 224) with a checkpoint and a report when five batches
  had reported (217 was the fifth) and the final one after 223 (2026-12-16). No
  cut-off happened. After 223 the checkpoint and the full handoff were done and
  225 / 226 / 228 were not started. Light-Fable mode (option A) stays; option B
  was not asked for.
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
      and the progress sentence in `README.md` agree with its output.
- [ ] `tools/push.sh` ended `PUSH: OK …` after the final commit (it runs the personal
      check first), and `git status -sb` shows nothing ahead of `origin/main`. If the
      push failed, say so and why in the final report — the user then pushes.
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
