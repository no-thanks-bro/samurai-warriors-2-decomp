# Main-session playbook

How the main session (Fable, the "brain") runs the decomp loop. `CLAUDE.md` holds the
user's rules; `STATE.md` holds where the project is; `docs/queue.md` holds the work that
is lined up; this file holds **how to operate**, so a brand-new chat (maybe on another
Claude account) can carry on with no chat history. `docs/agent_brief.md` is the standing
brief every agent follows and `docs/decomp_guide.md` is the core of the agents' manual (its
reference files are `docs/guide/`; the idioms by symptom are `docs/guide/index.md`, since
batch 275) — none of them is for the main session to read through.

**Since 2026-11-28 the project runs in light-Fable mode ("option A", CLAUDE.md §7):**
agents verify and commit their own work through scripts, the work comes from the queue,
and the main session only dispatches between checkpoints. It ran for batches 60–318
(fifty-eight checkpoints) without a failed commit; the user kept it. One commit (batch 90) took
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

**The decomp is finished** (2026-12-22, 100%): on "continue" there is no batch to launch; read
`STATE.md` "Running / next" and ask the user what comes next.

If the user asks for speed again, this worked in the last stage (seven to eight agents, 152
functions in one stage): one study lane per group of units, one fresh session per part of one
to four functions, a commit after every matched function; one single real-build agent that only
puts committed fix files in, at most eight at a time; leads shared through a list at the head
of the queue the moment a report names them; the checkpoint only between two sessions of the
real-build agent. The git index is shared: nobody runs `git add` / `git reset` by hand. "Nothing
to commit" after an edit of the queue means that another agent's commit carried it (`git show
HEAD:docs/queue.md`); a `PUSH: FAILED` is mostly two pushes at the same moment.

**Launch.** Two Opus agents at a time, one per lane (`Agent` tool, `model: "opus"`,
`subagent_type: "decomp-worker"` — `.claude/agents/decomp-worker.md`, six tools, 12k
tokens of fixed context instead of the general-purpose type's 53k; the type is loaded when
a chat starts; they run in the background and report back). **An item runs as its parts,
one fresh session per part** (process review of 2026-12-19, `docs/process_review.md`: a
session's cost is turns × context, so two half-length sessions cost about half of one
long one): the third line of the brief then reads "Your task is Part B of item N of
docs/queue.md." Parts of one item run one after the other; when a part reports, launch
the item's next open part, and after the last one the lane's next item. The checkpoint
count stays in items. The whole brief is this, with the numbers filled in:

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
- Agents' own tools worth knowing by name (usage lines in each; all in the guide's core,
  sections 1–3):
  `tools/promote.py` (staging → src), `tools/gen_variants.py` (variant templates; every
  large function is written this way), `tools/apply_variant.py`, `tools/harness_all.py`
  (all units in about 30 s), `tools/check_parked.sh` (every parked attempt compiled and scored
  in ~7 s, report-only), `tools/store_decode.py` / `tools/case_stores.py` (store blasts),
  `tools/local_protos.py` (header clean-up worklist).
- At a `CHECKPOINT` line the two batches of the pair rarely end together: start the
  review of the finished side (own `tools/verify.sh`, its notes) while the other batch
  runs, but edit `docs/queue.md` / `STATE.md` only when no agent is running — an agent's
  commit includes `docs/queue.md`.
- A small decision an agent's report asks for (or a lead its notes name for the next part)
  is written into the queue item it concerns and committed at once with `--only
  docs/queue.md` — the exception to the line above; check that `.git/batch_commit.lock`
  is absent first. The next part's launch message stays the four lines.
- A notice that an agent "is waiting on its own background work" needs nothing: its
  report comes when its commit check ends.
- A study writes fix files (`staging/fixes/`); the next real-build part puts them in
  (standing line 3 of that lane in the queue). When the real-build lane has no part left
  before a checkpoint or a stop, write a short apply item (item 279: one session of 37
  turns put in eleven) so that the number shows the study's result.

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
- **Size and cost** (batches 137–248; the figures of every sitting are in
  `docs/playbook_history.md`): a batch takes an Opus agent 25–95 minutes and 100k–355k
  tokens — a promotion is the cheap end, a from-scratch group of 40 functions or a study
  the dear end. A sitting of 8 batches costs 1.6M–2.1M agent tokens and brings +1.9–2.7%
  of progress. The 5-hour usage limit is hit once in some sittings (section 5). The sitting
  of 2026-12-18 / 19 (2 real-build and 10 harness batches, about 3.2M agent tokens) shows
  the other shape: +1.3% in the build and 272 functions more waiting in staging.
- **The shape of a sitting of 8 batches** (used eight times, 177–240): four real-build and
  four harness batches. Launch the real-build opener (it needs no staging file) and two
  harness items together; start the other two harness items as slots come free, so all
  four harness batches have reported early; own `tools/verify.sh` when the opener has
  reported (no real-build agent runs then); then the three promotion items one after the
  other. Example: 225 + 226 + 228 → 230 (when 228 reported) → 232 (when 226 reported) →
  own verify when 225 reported → 227 → the report when four batches had reported → 229 →
  231. What makes it run without idle time:
  - Each from-scratch report changes its promotion item (rows that are one file, a row
    that stays apart, data ranges, prototypes): rewrite the item at once — the decisions,
    then the fallbacks in order — in a `--only docs/queue.md` commit.
  - A rule one lane finds that fits the other lane's running item is sent to that agent
    with `SendMessage` (2026-12-17: batch 225's index rule to study 232; batch 240's enum local
    to batch 235, which matched a parked function with it in one run).
  - Write the next sitting's items while the last real-build batches run alone, in the
    scratch directory (the agent's commits sweep `docs/queue.md` and `STATE.md`), and
    apply them with one Python script after the last report (`encoding='utf-8'`, keep the
    line endings with `newline=''`). The final own verify runs meanwhile.
  - A queue step that asks an agent to change `docs/agent_brief.md` must say so in the item
    (the brief's hard rule allows it only then; batch 275 rewrote the brief that way);
    otherwise the main session makes that edit itself.
  - `tools/funcasm.py`, `tools/users.py` and `tools/rodata_range.py` can fail while a
    configure or the own verify rewrites `asm/` — retry after a minute.
- **A sitting the user stops after its first round** (241–248, 2026-12-18: "finish this
  round and wrap up, don't start the next round"): the running agents finish, nothing new
  is launched — not the promotion item either. Because the shape above starts all harness
  batches first, their staging files then wait (fourteen files, 122 functions that time).
  The next sitting's queue opens with one promotion item per harness batch (or pair), each
  with its decisions written out, and two fresh harness items beside the first.
- **The harness lane outruns the real-build lane on small rows** (2026-12-19, batches
  251–276): a harness batch of 20–45 small functions took 35–50 minutes, the real-build
  batch with seven or eight promotions and an "as budget allows" tail two and a half
  hours, so with two harness agents about fifty staging files waited after ten harness
  batches. What to do: run **one** harness agent while more than about ten staging files
  wait; cut a promotion item at about eight small files (or two large ones) and keep its
  "as budget allows" list to large functions of the units it just promoted; write the
  decisions under the promotion item the moment a harness report arrives, so the
  real-build lane never waits for the main session. `tools/rows.py 100000-356100` filtered
  for rows without `(C UNIT` lists every row nobody opened — group them by address into
  items of 35–45 functions; a row's neighbours come from `config/units.csv`.
- **The full check was most of a promotion's time** (measured 2026-12-19, when the user
  asked why the checkpoints took longer): a promotion of a small file took about 12
  minutes, 7.7 of them `tools/verify.sh`, and its unit loop (one container per unit, one
  after another) grew with every unit - about 2 minutes at 70 units, 6 at 186. Since
  then the loop is one parallel run (`tools/harness_all.py`) plus a re-check of each
  unit that run calls BAD; the full check takes about 2.5 minutes (134 s at 205 units).
  **The round of batches 255 / 259 measured it**: a small promotion took 6.5–7 minutes,
  as estimated; 25 commits passed and were pushed at the first try, nothing was
  re-checked. What is left of a promotion is fixed cost as well — of batch 259's 410 s
  per file about 330 s do not depend on the file: `tools/promote.py` needs a configure
  (about 80 s), the commit's check runs another, and every `config/units.csv` change
  makes ninja rebuild nearly every object (about 115 s). Hence the **promotion in
  groups** from item 261 on (the rule is in `docs/agent_brief.md` §5 since batch 275): one
  configure and one commit for four to seven plain files; a file with data from C, a row
  join or a named fallback goes alone. Batch 261 is the pilot: read its "Timing" table at
  the next checkpoint and say whether the groups held (batch 275 already moved the rule into
  the brief).
  Two habits from this: (a) time a promotion from the first edit to the commit script's
  `RESULT:` line, not the commit alone — an agent that runs its own `ninja` before each
  commit (batch 255) pays the rebuild in its own time and the commit looks fast;
  `tools/verify.sh` prints a `timing:` line per phase since batch 259; (b) measure a step
  before estimating what a change to it brings — the 20% first given for grouped
  promotion assumed the rest of a promotion was the agent's own work. When a sitting
  feels slow, time the fixed steps before changing how the agents work.
- **A staging file whose functions are all parked** (a one-function row at 60–90%) is not
  promoted: the row stays an asm row and the attempt is kept as a standalone parked file
  (batch 254's way). Say so in the promotion item.
- **`tools/rows.py <start>-<end> …`** prints the file-map rows of an address range with
  every function as address/size, the totals, and `(C UNIT)` behind a row that
  `config/units.csv` already has — paste its lines into a from-scratch item (item 246
  named BriefingCmnParts, a C unit since batch 2, as an unopened row).
- **A sitting of 12 batches** (153–176) ran as two rounds of 6 with the same shape: three
  harness items of the second round are written in the first minutes, two promotions per
  real-build batch.
- **Small rows nobody opened are the best source** (batches 228 and 230: 75 of 80
  functions in two batches, from rows of 1–16 functions each). The file map cuts many
  source files into several small rows; take a contiguous group of them (30–50
  functions) in one harness item and let the agent settle the borders. The queue's
  backlog lists the groups that are left.
- **A twin search in `src/` before a large function** (batch 229: 0xF30 in 3 runs from its
  twin in another unit): put it into every item with large functions.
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

**Size of a part** (measured in the round of batches 261–282, `docs/process_review.md`,
last section): a session's cost goes with the square of its turns. About 50 turns (0.5M
token equivalents) is the target: one group of four to seven files to promote; six
register leads at three forms each; one large function, or two small ones, from scratch;
one tool. A part of 100 turns costs four times as much, not twice.
An "as budget allows" step at the end of a promotion item is a part of its own (batch
267: such a tail doubled the session). A promotion that is not plain - a join of rows, data
from C, a unit of many functions with a new header - is a part alone.

**Study parts are written from named leads** (round of batches 265–290): a lead that an
earlier batch wrote down with its next step matched every time (twelve of twelve); a form
swept over files that only look alike matched nothing (two parts). A sweep gets one small
part at most; a study's "for the next review" leads become the next study item's parts.
The cost of a parked function is rising (0.36M, then 0.5M token equivalents): when it
passes what a fresh function costs (about 0.6M), the harness lane goes back to fresh code.
It passed it in the round of batches 269–294 (0.67M): from item 298 on the harness lane
is half named leads, half fresh functions from the asm (one a part, `tools/card.py`
first, at most ten runs), handed over as fix files like a study's matches. A parked first
draft below about 60% is written again from the asm, not patched. For a miss of the
classes "order" and "code" the register check names nothing; the PCode stages that
`tools/regwhatif.py --keep` saves show which statement a misplaced store or `lui` came
from. With no staging file left to promote, a round's points are what it matches: about
half of the three rounds before for the same cost.

The round of batches 283–298 measured it: 1.1 points for 25.4M (23.0M a point; 17.8M
without the tools item and the header part). What follows from it for the queue: **a part
is one function** (a fresh one, or a parked one with its lead; three a part ran 86–93
turns); **fresh functions with a matched twin first** (`tools/next.py`; the one with a
twin of the same shape matched at the first compile for 0.63M); **each lane has its own
units** (a fix file is checked against `src/` as it is); **fix files get an apply part of
their own**, written into the running real-build item when two or more wait
(`tools/check_fixes.py --apply`, 45–55 turns for four or five; the launch message says
"an untracked file in staging/fixes/ or staging/improved/ belongs to the running study
and is left alone"); **tool wishes wait** until they fill one part of three small steps
and a coming item needs them.

The round of batches 287–302 ran on those rules: 1.47 points for 25.6M (17.4M a point).
Two more rules came out of it. **The relay:** a session that has not matched its function
at about 60 tool calls saves the best version with the next step and ends its `RESULT:`
line with `| CONTINUE` (`docs/agent_brief.md`); the main session launches one fresh
session for the same part - the same four-line message plus "This part was started: go on
from <the saved file>, its header names the next step." - and no second one. **The
model:** a fresh function is put in the queue with the matched function it can be written
after (the twin of `tools/next.py`, a sibling of its unit, a C function that calls the
same callees); seven of seven such functions matched, none of three without. And one
rule became final: **one form is never tried across look-alike files** - the main
session does not add such a part either (item 291 Part B was its own idea: 0 of 5).

The round of batches 293–306 (the first with Opus 5.6 agents): 2.70 points for 15.4M
(5.7M a point), ten of ten fresh functions and four of four parked ones. What it adds:
**name the unit's own matched functions as the model** (the card's "same unit" line; the
twin of another unit was the model in none of seven parts); **a parked function whose
sibling matched later gets a part "written again as a copy of the sibling"** (two runs);
**an apply part waits until the study has left the units of the fix files** - write it
into the running real-build item as "launched once study N Part X has reported" and
launch it between two function parts; **leads from a report go into the next part of
the same item before it is launched** (306 Part B's lead closed Part C; 295 Part A's
lead became Part E). A part's tick in `docs/queue.md` can land in the other lane's
commit - trust the `RESULT:` line and `git log`. The harness lane (four fresh functions
in 25 minutes, 15–18 turns each) finishes long before the real-build lane: with only
fresh functions left, give the harness item five or six parts, or let the lane rest.

The round of batches 297–310: 1.97 points for 8.6M (4.4M a point), eleven of eleven
fresh functions and three of three parked ones, no continuation needed. What it adds:
**a lead a report names for the item's own unit is written into that item as a new part
before the next launch** (three parts, three matches); **a `NEEDS FABLE: yes` that asks
for one more form on a function two instructions short gets one more part** with the
newest matched function that has the same construct named as its model; **the two fix
files a study leaves at its end go in through the next real-build item's first part**
(standing line 3) - tell that session in the launch message that the study has finished
and the files are its to apply; a list part ("which parked functions have a new lead")
costs 0.5M and writes the next study item - give it the newer idioms to read against
the parked headers, not a similarity filter.

The sitting of batches 301–318 (two rounds): 6.22 points for 19.3M (3.1M a point), 24 of
24 fresh functions and 28 parked ones. What it adds: **when the user names more than one
round, a lane that has finished its items of the round starts the next round's item at
once** (write it into the queue, commit, launch) - the checkpoint between the rounds is
then made when the slower lane ends, on what has reported; **an apply part is written
into the running real-build item whenever a study part reports a fix file of a unit the
study has left** (say in the launch message which files in `staging/` are the session's
and which belong to the running study); **a task that ends without a hand-back report**
while `git status` shows its files modified was still in its commit check - send it one
message (`SendMessage` to its id: finish the commit, hand in the report) and wait; **the
part ticks of `docs/queue.md` land in whichever commit runs next**, also the main
session's `--only docs/queue.md` commit - check `git status -sb` before that commit and
expect the other lane's tick in it.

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
1. Run `tools/verify.sh --clean` yourself (since batch 271: an empty `build/`, a fresh
   configure, nothing reused — about 2 minutes; the agents' commits use the incremental
   check, about 45 s; it uses the build directory, so do
   not launch a real-build agent until it has finished — a harness-only agent can
   start at once). Start it once, as a background command of the Bash tool, with its
   output in a log file: a run started with `&` inside another command stays alive, and a
   second run beside it collides in `build/` (2026-12-18: both stopped with `kill` and
   `docker kill` of their own containers, then one clean run). Pass = last line `VERIFY PASS` with the
   same progress line as the last build commit; the sha1 line is
   `OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches
   disc/SLUS_214.62 (2739504 bytes)`. Check each staging file waiting for promotion with
   `tools/verify.sh staging/<Unit>.c`.
2. `git log --oneline` since the last checkpoint: one commit per batch, messages in the
   usual form, nothing unexpected in `git status`.
3. Read the **Summary**, **Parked** and **For the next review** sections of each new
   `docs/notes/batchN.md` (not the per-function tables).
3a. `python tools/agent_cost.py <the chat's subagents folder>` (on the host; the folder is
   in Claude Code's own project directory, next to the chat's transcript): turns, cache
   read and mean context per session; `python tools/agent_cost_sum.py <its output file>
   <batch numbers>` sums it per session and per item in token equivalents (keep the
   output file outside the repo: it names the host folder). Compare with the baseline of
   `docs/process_review.md` (§4 and the measured round at its end); a session above
   about 70 turns or 120k mean context means its part was cut too large — cut the next
   ones smaller (§3, "Size of a part").
4. Ask the three questions of CLAUDE.md §2: still on the right path? is the result really
   verified? what did these batches teach that should change the next ones? Put the
   answers where agents will read them: a rule or habit → `docs/agent_brief.md`; a
   matching idiom → make sure it reached the end of `docs/guide/idioms.md` with a line in
   `docs/guide/index.md` (a queue item can say "copy the idioms of batch N into the guide";
   `tools/guide_index.py --check`); a tool gap → a queue item.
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
- **The limit cut the last real-build agent off after it had committed everything**
  (2026-12-17, batch 231): tree clean, item ticked, notes without their closing part.
  Because such an agent ended before its work was reviewed, look through its diff first
  (`git diff <last reviewed commit> HEAD --stat`, then docs / config / tools), then one
  `SendMessage`: what is committed, "run `tools/verify.sh` first, start no new function,
  complete the notes, commit, hand back with the two closing lines".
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

- **A power cut or an app restart while an agent runs** (2026-12-18, batch 249): after
  the restart the app sends a "stopped — didn't finish before the previous session
  ended" notice with the agent's id. Check `git log` / `git status -sb`, that
  `.git/batch_commit.lock` and `.git/index.lock` are gone and that Docker is up again,
  then resume the agent with `SendMessage` to that id: list what is committed and what
  lies uncommitted, tell it that `build/` may hold half-written files (a clean
  `configure.py --clean` and rebuild before trusting any result) and whether it may
  start anything new. It closed the batch in 14 minutes.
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

- Only Fable (main) + Opus 5.6 (agents). Few parallel agents. Infinite loop until "stop".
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
- **How the user runs sittings** (the dated record is in `docs/playbook_history.md`): a new
  chat with "continue", usually "only 2 checkpoint intervals / rounds, 8 batches, then wrap
  up". One round = one checkpoint interval = 4 batches; a batch total that does not fit is
  split into the number of rounds they name (12 batches = 2 rounds of 6). Write the number
  into the queue's head at the start, report at each checkpoint without pausing, and stop
  by yourself after the last batch with the full handoff. "One more round" / "N more
  checkpoints" in the same chat = N more intervals, then stop again. A maximum ("4 or 5
  rounds") = plan for the larger number.
- After a cut-off (usage limit, PC crash, power loss) the user says "continue" in the same
  chat: section 5.
- 2026-12-17, two new chats, the same words in each: "Continue, but I want you to do only 2
  checkpoint intervals. Meaning just 8 batches. After that, just wrap up. And I'll continue
  in the new chat later." Batches 225–232 ran (one usage cut-off, section 5),
  then 233–240 (no cut-off). After 239 the checkpoint and the full handoff were done;
  241 / 242 / 244 were not started. Light-Fable mode (option A) stays;
  option B was not asked for.
- 2026-12-17 / 18, a new chat, only "continue": 241, 242 and 244 were launched, then 246
  and 248 as 244 and 242 reported. Then the user: "I want you to finish this round and
  wrap up. Don't start the next round. I'll let you know when to continue." The three
  running agents finished, 243 was not launched, the checkpoint and the full handoff
  followed. The user says when the next sitting starts. Option A stays.
- 2026-12-18, the same chat, after that stop: "Continue, but I want you to do only 2
  checkpoint intervals. Meaning just 8 batches. After that, just wrap up. And I'll continue
  in the new chat later." Batches 243, 245, 247, 249 and 250, 252, 254, 256 ran (all four
  harness batches in the first round, so the second round was three promotions one after
  the other). A power cut hit during 249's last step; the user asked whether the work
  was finished, the agent was resumed (section 5). Then the checkpoint and the full
  handoff; 251 / 258 / 260 were not started. Option A stays.
- 2026-12-18 / 19, a new chat, only "continue": 251 (real build), 258 and 260 (harness)
  were launched, then 262, 264, 266, 268, 270, 272, 274, 276 as harness slots came free and
  253 after 251. The usage limit cut batch 270 off; the user said "continue" in the same
  chat and the agent was resumed (section 5). Then the user: "I want you to let this
  checkpoint/round gets finished and wrap up. Don't start the next checkpoint. I'll let
  you know when to continue." The two running agents (253, 276) finished, nothing new was
  launched, the checkpoint and the full handoff followed. Option A stays.
- 2026-12-19, a new chat. The user first asked why the last checkpoints took so much
  longer, then about a faster check: "I want you to make the decision. If it's worth it,
  let's go with it. You have complete authority here, as long as the result is the same.
  The goal is to optimize the process." **So a change to how the checks or the promotions
  run is the main session's call when the gate (sha1, every unit's `--data` check) and
  the committed result stay the same** — test it first, say in the chat what changed,
  write it into `STATE.md` "Decisions". After the faster full check was in: "Okay, I want
  you to continue, but do it only for one round or checkpoint. I want you to stop after
  that. And I want you to check how things went, how much faster it was, if it was
  exactly what you expected, or if you faced any issues." Batches 255 and 259 (real
  build), 278 and 280 (harness, one after the other) ran with no cut-off; then the
  checkpoint, the full handoff and the report on the faster check (section 3). 261 / 282
  were not started. Option A stays.
- 2026-12-19, the same chat, after the one round: the user gave a page of links to mine
  for process ideas and asked for the main session's own ("faster process and also more
  efficient process, and also would be great if it uses less credit"; "You decide which
  ones you want to look into"), then on the proposals of `docs/process_review.md`: "I
  like your fixes and sure you can download. Persona 4 projects, public compiler. Do
  whatever you need to do. Add any fixes you want to add. And then let me know. Don't
  start anything until I tell you." **The download approval covers the Persona 4
  project's public tools** (the debugger and the colour model are pinned in
  `docker/Dockerfile.study`); anything else from outside still needs a new yes. Batches
  271, 273, 277, 275 and 286 built the tooling; no decomp batch was started.
- 2026-12-19 / 20, the same chat: "Okay, start, but only one round, then stop and
  report" — items 261, 263, 288 and 282 (with the short apply item 279, added by the main
  session so the study's last fix files reached the build), the checkpoint, the handoff
  and a report on what the process changes brought. Midway the chat stood still until
  the user wrote "continue please"; nothing was lost (the agents had committed).
- 2026-12-20, the same chat: after the report the user asked for it again in plain words
  ("don't just give me the numbers. Explain to me in very simple terms and high level
  how much better we got. I consider I have no prior knowledge or context") - reports to
  the user say what a number means, in plain words, before the number. Then: "continue,
  one more round then stop and report" — items 265, 267, 284 and 290, the checkpoint,
  the handoff and the report.
- 2026-12-20, the same chat: "continue for 1 more round and then stop" — items 269, 281,
  292 and 294 (with the short apply item 285), the checkpoint, the handoff and the
  report. The user wrote "continue please" once while two sessions were running (nothing
  was stuck: say so in one line and go on), and after a power cut "I lost power please
  continue": the tree was clean, the one interrupted session was resumed with
  `SendMessage` (§5), and the round was finished.
- 2026-12-20, the same chat: "continue for 1 more round and then stop" again — items 283,
  257, 296 and 298, the checkpoint, the handoff and the report. No extra item was
  needed: the studies' fix files went in through apply parts written into item 257 while
  it ran.
- 2026-12-20/21, the same chat: "continue for 1 more round and then stop" a third time —
  items 287, 289, 300 and 302 with the short apply item 291, the checkpoint, the handoff
  and the report.
- 2026-12-22, a new chat: "continue", then while the first two agents ran:
  "Continue for one round / checkpoint only. When your done with the round / checkpoint
  don't start the next round / checkpoint. I'll continue in a new chat." Items 293, 295,
  304 and 306 ran (no cut-off), then the checkpoint and the full handoff; 297 / 308 were
  not started. Before this chat the user had set the agents' model to Opus 5.6
  (`CLAUDE.md` §1). Option A stays.
- 2026-12-22, the same chat, after that stop: "Continue for one more round / checkpoint" —
  items 297, 299, 308 and 310 (no cut-off), the checkpoint and the full handoff; 301 /
  312 were not started. Option A stays.
- 2026-12-22, the same chat, after that stop: "continue for 2 rounds" — items 301, 303, 312,
  314, a checkpoint without a stop, items 305, 307, 316, 318, the checkpoint and the full
  handoff; 309 / 320 were not started. Option A stays.
- 2026-12-22, a new chat: "continue"; then, while items 309 / 311 / 320 / 322 ran: "I want to
  speed things up ... as fast as you think is okay ... You make all the decisions. Keep it
  going until you finish the decomp, or I tell you to stop." Since then fast mode
  (`CLAUDE.md` §7): no stop between rounds. Later: "I think the progress might have gotten
  slower. What's going on?" - the number had stood still because the first apply group was
  too large; the answer gave measured rates (functions an hour before and after), said what
  was at fault and what was changed. The same day the decomp reached 100% and fast mode ended.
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
- [ ] No untracked file is left: a staging file an agent held back (2026-12-19: two
      files of batch 270 whose functions were all parked) is checked with
      `tools/verify.sh staging/<file>.c` and committed with the handoff.
- [ ] `docs/queue.md` has the next items of both lanes written out completely enough for
      an agent to work from them without this chat, with "Needs" and the next free batch
      number correct; ticked items match `git log`.
- [ ] `STATE.md` "Running / next" says stopped, what is first, and lists the results
      waiting outside the build (`staging/`, `staging/fixes/`).
- [ ] Anything learned in this chat about *how to work* is in this playbook or in
      `docs/agent_brief.md`; anything learned about *how to match code* is in
      the guide (`docs/decomp_guide.md`, `docs/guide/`) or a notes file.
- [ ] Every user rule / approval from this chat is in `CLAUDE.md` or `STATE.md`.
- [ ] Nothing needed is only in chat history or in Claude's memory folder.
