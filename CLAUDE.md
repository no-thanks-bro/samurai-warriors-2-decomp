# Samurai Warriors 2 decomp — ground rules

These rules were set by the user and govern the whole project. When the user says
"start the decomp" (or "continue"), read this file, then `STATE.md` if it exists,
and begin or resume the loop below without asking for permission to start.

Input: `Samurai Warriors 2 (USA).iso` in this folder (PS2). Never commit the ISO or
any copyrighted game data extracted from it — keep them in `.gitignore`.

## 1. Roles: Fable is the brain, Opus is the muscle

- **This is an Opus 5.5 decomp.** The large majority of the work (and of the tokens)
  must be done by Opus 5.5 subagents (`Agent` tool with `model: "opus"`).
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
  update `STATE.md`, and print a short final report.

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

_None active._
