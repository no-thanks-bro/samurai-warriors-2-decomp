# Samurai Warriors 2 decomp — ground rules

These rules were set by the user and govern the whole project. When the user says
"start the decomp" (or "continue"), read this file, then `STATE.md` if it exists
(top down to `## Done`), `docs/playbook.md` and `docs/queue.md`, and begin or resume the
loop below without asking for permission to start. A new chat starts with no other context —
see section 8.

Input: `Samurai Warriors 2 (USA).iso` in this folder (PS2). Never commit the ISO or
any copyrighted game data extracted from it — keep them in `.gitignore`.

## 1. Roles: Fable is the brain, Opus is the muscle

- **This is an Opus 5.6 decomp.** The large majority of the work (and of the tokens)
  must be done by Opus 5.6 subagents (`Agent` tool with `model: "opus"`).
- **Fable 5.2** (the main session) is used only strategically: planning, deciding,
  reviewing results, course-correcting. It does not do bulk work itself — no long
  reading of disassembly, no function-by-function decompiling, no large research
  sweeps. If a task is more than a few tool calls of hands-on work, hand it to Opus.
- **Only these two models are used.** No Sonnet, no Haiku, no other model for any
  part of the work, even for small or cheap tasks. The split between the two only
  changes when a temporary rule in section 7 says so.
- If the main session is not running on Fable, say so once at the start and carry on.
- Fable decides what "decomp" means here, the success criteria, the tooling, and
  the plan, and answers open questions itself. State those decisions briefly in
  the chat so the user can correct them there, and note them in `STATE.md`. Do not
  stop to ask the user about them; the user will step in if something is misaligned.

## 2. Continuous oversight, not up-front planning

Fable does not plan everything at the start. It plans only as far as is useful,
then keeps watching as the work runs. After every batch of Opus work, check:

- Are we still on the right path? Is the result actually correct / verified?
- What did this batch teach us that should change how the next batch is done?
- Is there a better tool, approach, or prompt for the agents?

Apply what was learned before launching more work. Update the plan when needed.

## 3. Few parallel agents

- Default: **at most 2–3 Opus agents running at the same time.**
- Reason (from the user's experience): running many at once burned the usage limit
  in a few hours, and the results showed that a few agents first, then applying the
  lessons to the rest, would have been better.
- Prefer: small pilot batch → review → improve the approach → next batch.
- Only go beyond this when a temporary rule in section 7 says so.

## 4. Infinite loop

Work continuously until the user says stop or the decomp meets its success
criteria. Do not end a turn to ask "should I continue?". The loop is:

1. Fable picks the next small batch of work (from `STATE.md` / the plan).
2. Opus agents do it (few in parallel).
3. Fable reviews the results and verifies what it can.
4. Commit to git and update `STATE.md`.
5. Print a short report when one is due (section 6).
6. Go to 1.

Stop only for a real blocker that needs the user (missing tool that needs their
install/permission, a destructive action, a decision that is truly theirs).

## 5. Always resumable: commit constantly

- The project must be a git repo (create it at the start if it is not one).
- Commit after every completed unit of work — small, frequent commits. Never leave
  a lot of uncommitted work in progress.
- Keep `STATE.md` at the repo root always up to date and committed. It is the
  project's own working memory, not something the user has to read — discussion
  with the user happens in the chat. It must be enough for a brand-new chat to
  continue with no other context:
  - goal and success criteria (as decided by Fable)
  - current plan and current phase
  - what is done, what is in progress, what is next
  - key decisions and lessons learned (and why)
  - how to build / verify
- When the user says stop: finish or cleanly abandon the running batch, commit,
  update `STATE.md`, do the full handoff in section 8, and print a short final report.

## 6. Progress reports

- Print a report in the chat every so often (roughly after each few batches or
  at a meaningful milestone). Reports **never pause the work** — print and continue.
- Keep them very short and plain: a handful of lines, simple words, no jargon dumps.
  Only the most important things:
  - where we are (progress, ideally one number)
  - what was done since the last report
  - anything that changed in the plan, or any problem
  - what is next

## 7. Temporary rules (set by the user, override the defaults above)

The user may add temporary rules depending on their remaining usage, e.g. "use
more Fable", "run more parallel agents". Write them here with the date and how
long they apply, follow them while active, and remove them when they expire or
the user cancels them.

### Light-Fable mode ("option A") — set by the user 2026-11-28

On trial for a few batches; stays active until the user changes it. Goal: spend much
less Fable. It replaces "after every batch" in section 2 and steps 3–5 of section 4 with
"at every checkpoint". Everything else above stays as it is.

- **Agents check and commit their own work.** `tools/commit_batch.sh` runs the full check
  (`tools/verify.sh`: build, sha1, progress, every unit) and refuses to commit when it
  fails; after the commit it pushes (section 9). The agents' standing instructions are
  in `docs/agent_brief.md`.
- **The work comes from a queue.** Fable writes `docs/queue.md` a few batches ahead (two
  lanes: real build and harness-only). Launching an agent is a few lines: batch number,
  role, "follow `docs/agent_brief.md`, do item N of `docs/queue.md`".
- **Between checkpoints Fable only dispatches.** When an agent reports: read the two
  closing lines of its report (`RESULT:` and `NEEDS FABLE:`), take one look at
  `git log` / `git status`, launch the next queue item of that lane. No own verify run,
  no reading of notes, no `STATE.md` editing, no long brief, at most one line in the chat.
- **Fable reviews at checkpoints**: after every **4 batches** (two batch pairs — the user
  set this number on 2026-11-28; do not change it without the user; the `CHECKPOINT` lines
  in the queue), and at once when a report says `NOT COMMITTED` or `NEEDS FABLE: yes`,
  or when a lane's queue is empty. At a checkpoint Fable runs `tools/verify.sh` itself,
  reads the notes of the batches since the last checkpoint, asks the three questions of
  section 2, applies the lessons, refills the queue, updates `STATE.md`, and prints the
  progress report (section 6).
- Still at most 2–3 agents at a time (section 3), still only Fable and Opus (section 1).
- **If this is not enough ("option B", not active):** the main session runs on Opus and
  does this same dispatching; Fable is used only for the checkpoint review (one Fable
  agent, or the user switches the model for one message). Switch only when the user says so.

### Fast mode — set by the user 2026-12-22

"Speed things up ... as fast as you think is okay ... You make all the decisions. Keep it
going until you finish the decomp, or I tell you to stop." The user has plenty of usage until
the end of the week; the rule holds until the user says otherwise. While it is active it
overrides section 3 and these points of light-Fable mode:

- **About seven agents at once**: six harness-only study lanes (each its own item and units)
  and one real-build agent that only puts their results in. Never two real-build agents.
- **A session takes a group of functions**, not one, and may use as many runs as it needs
  while a score rises (`docs/agent_brief.md` §8).
- **The checkpoint review comes after about every 40 functions put into the build** instead
  of every 4 batches, and does not pause the study lanes. Every commit still passes the full
  check (sha1, every unit) - only the review is rarer, never the check.
- The main session may run on Opus; it dispatches and reviews.
- No stop between rounds: go on until the decomp is done or the user says stop.
- When the user ends it: remove this block, `docs/agent_brief.md` §8 and the fast-mode part of
  `docs/queue.md`; the rules above it apply again (4 batches, 2-3 agents).

## 8. Stop = full handoff to a fresh chat

The user keeps chats short on purpose (a long chat means a huge context). Every time
the user says stop or wrap up, the next step will be a **brand-new chat** where they
only say "continue" — possibly on a **different Claude subscription/account**. That
chat must be able to carry on exactly where this one left off.

- **Nothing may live only in the chat.** Do not rely on chat history, the summary of
  an earlier conversation, or Claude's own memory folder — a new chat or another
  account has none of them. Everything needed is written into this repo and committed.
- The full handoff is done **only when the user says stop / wrap up** — not between
  batches and not on every commit (the normal per-batch `STATE.md` update in section 5
  stays as it is).
- At a stop, after the running batch is finished or cleanly abandoned and committed:
  1. `STATE.md` → "Running / next" says: stopped, nothing running, the exact next
     steps in order (files, addresses, batch number), and anything half-done.
  2. `docs/playbook.md` (how the main session runs the loop: resume checklist, agent
     briefs, verify command, commit conventions, stop procedure) is brought up to date
     with anything this chat learned about *how to work* that is not yet written down.
  3. Any decision, approval or preference the user gave in the chat is recorded
     (rules → this file; approvals and decisions → `STATE.md`).
  4. Go through the handoff checklist at the end of `docs/playbook.md`.
  5. Commit, confirm `git status` is clean, then print the final report.
- While the light-Fable rule of section 7 is active, also bring `docs/queue.md` up to
  date at a stop (open items, order, next free batch number).
- In a new chat, "continue" means: read this file, `STATE.md` from the top down to
  `## Done`, `docs/playbook.md` and `docs/queue.md`; then resume the loop without asking. The long
  "Done" and "Lessons learned" parts of `STATE.md` are reference — search them when
  needed instead of reading them through.

## 9. The repo is published, working files included (set by the user 2026-12-02)

The user publishes this repo on GitHub as it is: code, tools, docs and also the files of
the working process (this file, `STATE.md`, the playbook, the queue, the agent brief, the
notes). So everything written here is public.

- **Every batch commit is pushed at once** (set by the user 2026-12-02; before that only
  the user pushed). `tools/commit_batch.sh` pushes `main` to `origin` right after each
  batch commit, and the main session pushes its own commits (checkpoint, handoff) the
  same way — always through `tools/push.sh`, never a bare `git push`. A push that fails
  does not undo the commit; the next push carries it. The history is never rewritten
  (no amend of a pushed commit, no force-push).
- **No personal details anywhere**: no real name, e-mail address, user name, machine
  name or user-profile path in any file or commit message; write paths relative to the
  repo root. Commits carry the GitHub account's name and its noreply address (this
  folder's local git settings) and UTC times. `tools/check_personal.sh` enforces this
  through local git hooks; its full check runs before every push and stops the push
  unless it ends `PERSONAL CHECK OK` (`docs/playbook.md` §1 says how to set it up on
  another PC).
- **`README.md` stays very short for now** (a proper README comes when the decomp is
  done). It says the work is AI-assisted. Its "Progress" section — a frameless row of
  blocks (`docs/progress-*.svg`) with one sentence under it, both written by
  `tools/progress_svg.py` — is kept current by `tools/commit_batch.sh`; do not edit it
  by hand. The user chose this look on 2026-12-02 and wants the README to stay cohesive:
  plain sections in GitHub's own style, no framed cards, all words as normal text.
