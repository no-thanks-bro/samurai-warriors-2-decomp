# Work queue

Written by the main session; agents do **their** item exactly as written, following
`docs/agent_brief.md`. `tools/commit_batch.sh` ticks an item when its last part is ticked. Do
not edit this file by hand except your tick.

**The decomp reached its goal on 2026-12-22: 100% of the game code is matching C** (batch 313
Part B; 4974 functions, 243 C units, sha1 OK). Fast mode is over (its items 313 and 324-336 are
in `git log`). What comes after is the user's choice (`STATE.md`, "Running / next"); item 315
below is clean-up and waits for the user's yes.

Next free batch numbers: **317** (real build), **338** (harness).

---

### [ ] 315 | real build | clean-up of the finished code (waits for the user's yes)

Needs: the user's go-ahead. Nothing here may change a byte of the build.

- [ ] Part A: comments that still call a function "asm" (`git grep -nE '\(asm\)|, asm|still asm' --
  src include`, about a hundred): correct each one; some are right (libgcc and SDK
  functions, asm data).
- [ ] Part B: tu_00236970: func_002391A0 matches only with a dead test and `#pragma
  opt_dead_assignments off` (`docs/notes/batch336.md`, Part E): look for a natural form, at most
  about 60 tool calls; the present form stays if none is found.

Notes → `docs/notes/batch315.md`.

---

## Backlog

Moved to `docs/backlog.md` (process review of 2026-12-19: agents read this file whole).
Agents do not read it; the main session searches it when it writes an item.
