# Process review (2026-12-19): where the time and the tokens go, and what to change

Asked for by the user after the round of batches 255 / 259 / 278 / 280: look at a page of
links (a list of AI game-modding / decomp resources) and at our own process for anything
that makes the work faster, more efficient or cheaper — the result stays the same
(matching decomp, sha1 gate). Two Opus agents read the sources; the main session measured
our own agents with `tools/agent_cost.py`. **Status: approved by the user and carried out;
see "Decision and what was done" at the end.**

## 1. Measured: what a batch costs

`tools/agent_cost.py` over the four agent transcripts of the round (tokens; "eq" = input
token equivalents at the usual price ratios: cache read 0.1, cache write 1.25, output 5):

| batch | turns | cache read | cache write | output | context first / mean / max | eq |
|---|---|---|---|---|---|---|
| 259 real build (12 promotions) | 155 | 33.4M | 274k | 93k | 53k / 217k / 306k | 4.2M |
| 255 real build (7 promotions) | 227 | 56.2M | 442k | 111k | 53k / 249k / 366k | 6.8M |
| 278 harness (16 functions) | 199 | 46.1M | 660k | 205k | 53k / 235k / 366k | 6.5M |
| 280 harness (10 functions) | 174 | 38.9M | 593k | 196k | 53k / 226k / 365k | 5.6M |

- **Three quarters of a batch's cost is cache read = turns × context.** Every tool call
  re-reads the whole conversation so far. The "about 300k tokens per batch" the app
  reports is only the final context size.
- A worker starts at **53k** before it has read anything (the general-purpose agent type
  carries the schemas of every connected tool). A test agent with two tools started at
  **13.6k**.
- The first reads add 40–50k that stay for the whole batch: the guide's §0–§5 (about
  31k; one table row of §4 is 19 KB), the whole `docs/queue.md` with its backlog (11k),
  the brief (7k).
- Three of the four agents hit the context limit (about 366k) and were auto-summarised
  in mid-batch.
- The main session (Fable) in the same chat: 13.5M cache read, 369k cache write, 106k
  output — about a tenth of the agents' tokens, at a higher price per token.
- A container start is 1.3 s per tool run (150–250 runs per batch: a few minutes).

## 2. What the sources say (only what carries over to a matching decomp)

- **Short, fresh sessions beat long ones.** Chris Lewis's Snowboard Kids 2 write-ups
  (one function per headless call, exit after a match or about ten tries without
  progress), the KH2 project (PS2: one conversation per function, a script-built context
  bundle of disassembly + m2c draft + callee prototypes + nearest matched twin, park
  after four tries without improvement), macabeus: nearly half of all matches come at
  the first attempt; after the third the chance of ever matching is about a quarter.
- **The Persona 4 decomp uses our exact compiler (MWCC PS2 3.0.1 build 210)** and has
  published tools for it: a content-addressed object cache (warm build 37 min → 115 s),
  many renamed copies of a function in one compile (about 10× cheaper per variant), a
  debugger capture of the compiler's passes and a register-allocation "what-if" replay
  (their notes call it the most consistently useful tool on stuck functions), and a
  techniques collection with 16 register-allocation entries.
- **Order by twins and expected bytes**, not easiest-first, in the long tail (coddog:
  edit distance over opcode sequences; KH2: P(match) × size).
- **Classify a near-miss mechanically before working on it** (relocation target / call
  set / control flow / register-schedule, in that order) so effort goes to the right
  lever.
- **Index the guide by symptom**; briefs point at line ranges.
- **What does not pay**: blind sweeps of spellings / declaration orders on pure register
  swaps (KH2: 0 of 718; Persona 4: "moved nothing"); the random permuter (low or no
  yield on MWCC-like compilers, token burn when agents read its output — at most a
  deadline-bound background job on functions above 95%); more retries on the extreme
  tail; functions above about 1,000 instructions and vector math resist agents (our
  giants and VU0 code). Not adopted on purpose: readability / naming passes, more
  parallel agents, disassembler MCP servers, other models.

## 3. Proposals, ranked (saving × confidence ÷ effort)

A. No download needed, result unchanged (the main session's call):

1. **A slim worker agent type** (`.claude/agents/decomp-worker.md`: Bash, Read, Edit,
   Write, Grep, Glob; model opus). About 35k less fixed context on every turn: roughly
   12% of a batch. Loaded at the start of a chat: launch workers with
   `subagent_type: "decomp-worker"`; check the first-turn context with
   `tools/agent_cost.py` (expected under 20k) and that a batch completes as usual.
2. **Shorter sessions**: one agent per promotion group or per staging file / row (about
   60–90 turns) instead of one per queue item (150–230). Cost per turn follows the
   context, so half-length sessions should cut the cache reads of the same work by about
   half and end the mid-batch auto-summaries. The price: about twice as many dispatches
   by the main session (keep its own context small: a fresh chat per sitting, a short
   queue file). The 2–3 agent rule and the checkpoint interval (the user's number) do not
   change — whether a "batch" for that count is an item or a session is the user's call.
3. **Less to read at the start**: the backlog out of `docs/queue.md` into its own file
   (agents and the main session read the queue whole); a guide core of a few thousand
   tokens (procedure + tools) with the headers table and §6 reached through a symptom
   index (`grep`), not read through.
4. **Fewer, fatter tool calls**: a bundle script per function (asm, m2c draft, callee
   prototypes, nearest twin — one call), a promote-group script (units.csv rows,
   configure, promote, data check, static scan — one call), terse default output of the
   compare tool (score, class, first divergence), and a brief line: every call re-reads
   the context, so combine commands.
5. **Build**: promotion in groups (decided, item 261); then an object cache keyed on
   source + includes + flags so a `config/units.csv` change does not recompile the C
   units that did not change; one configure per promotion instead of two.
6. **Triage of the parked files without a model**: the four-class check as a tool, run
   over all 235; referent and call-set cases are cheap fixes, register / schedule cases
   wait for B.
7. **Queue order**: twins first (the nearest matched function goes into the bundle),
   then expected bytes; park after four tries without improvement.

B. Needs the user's yes (a download of public tools from GitHub, run locally):

8. **The Persona 4 project's MWCC b210 tools** on our parked functions (10% of the code
   bytes): first check that our `mwccps2.exe` is byte-identical to the build they
   support, then pilot the register-allocation what-if and the many-copies scoring on
   five parked register-swap functions. The gate stays wibo + sha1; these tools only
   search.

Expected together (to be measured, not promised): items 1–4 roughly halve the tokens per
batch of the same work; item 5 takes a promotion from about 7 minutes to a few; item 8 is
the only thing the sources back for the near-misses, where our sweeps are weakest.

## 4. How to tell whether it worked

Baseline from this round: batch 259 — 4.2M eq for 9,888 promoted bytes (12 files);
batch 278 — 6.5M eq for 13 matched functions; batch 280 — 5.6M eq for 5. After a pilot,
run `tools/agent_cost.py` on the new transcripts and compare eq per promoted file and per
matched function, and the mean context.

## Decision and what was done

The user, 2026-12-19: "I like your fixes and sure you can download. Persona 4 projects,
public compiler. Do whatever you need to do. Add any fixes you want to add. And then let
me know. Don't start anything until I tell you."

| proposal | done by | result |
|---|---|---|
| 1 slim worker type | the main session | first-turn context 12k instead of 53k (five sessions measured) |
| 2 shorter sessions | queue + playbook §2 + brief | items run as parts, one fresh session each; not yet measured on decomp work |
| 3 less start reading | batch 275, the main session | brief + guide core 8.1k tokens instead of 37.5k; the backlog is `docs/backlog.md` |
| 4 fatter tool calls | batches 271, 273 | `tools/promote_group.py`, `tools/card.py`, `tools/mwcc_try.py --brief` |
| 5 build | batch 271 | a new unit: configure 21 s + ninja 5 s (was 70 s + 115 s); incremental full check 43 s; `tools/verify.sh --clean` 112 s; two files promoted in a test in about 100 s (about 820 s before); the persistent container left out (shared /tmp) |
| 6 triage | batch 273 | `tools/wall.py`, `docs/parked_triage.md`: 262 parked files — 206 register / schedule (regs 51, order 84, code 71), 52 control flow, 1 call set, no referent case |
| 7 queue order | batch 273 | `tools/next.py` (nearest matched twin × size); parking after three runs without improvement |
| 8 Persona 4 tools | batches 286, 277 | the same compiler binary; `tools/regwhatif.py` in a study image: of the 51 `[regs]` parked files 26 get a renumber lead, 13 "graph differs" (no order sweep is worth a run), 7 order only; one function matched in the pilot (a fix file), one more has a matching version recorded; sweeps with many copies per compile 3 times faster |

The tooling sessions themselves (already on the slim type): 66–152 turns, mean context
165–220k — the context still grows by 2–3k tokens a turn, so the part size is what keeps
a session cheap. Target for a decomp part: under about 120 turns.

## Measured: the first round with the changes (batches 261–282, 2026-12-19 / 20)

One round on the user's word: items 261, 263 (real build), 288 (harness study), 282
(harness) and the short apply item 279 — twelve sessions of the `decomp-worker` type.
Token equivalents (eq) as in section 1; all numbers from `tools/agent_cost.py`.

| | round 255–280 (before) | round 261–282 (after) |
|---|---|---|
| progress | 70.176% → 71.424% (+1.248) | 71.424% → 73.229% (+1.805) |
| functions into the build | 106 | 76 (5,168 bytes in three large ones; 21 from parked files) |
| staging files promoted | 19 | 19 |
| agent time, first launch to last commit | about 3 h | about 1 h 45 |
| eq, all sessions | 23.1M | 18.0M |
| eq per point of progress | 18.5M | 10.0M |
| sessions, turns each | 4, 155–227 | 12, 37–132 |
| context, first turn / mean | 53k / 217k and more | 12k / 62–161k |

By kind of work:

| work | before | after |
|---|---|---|
| promote a plain staging file | 0.35M eq, 6.5–7 minutes (batch 259: 12 files, 4.2M) | 0.08M eq, a little over a minute (three groups of 6, 7, 6 files: 0.49M, 0.57M, 0.51M; 7–8 minutes a group, fix files included) |
| the commit's full check | 134 s | 75 s (115 s from an empty build) |
| match a function | fresh rows: 0.5M (278: 13 for 6.5M) to 1.1M (280: 5 for 5.6M) | parked functions through the register check: 0.36M (288: 21 for 7.5M); fresh rows: 0.6M (282: 6 for 3.7M); three large functions without a twin: 0.66M each |
| put a study's fix files in | — | 0.05M each (279: eleven in 37 turns, 0.50M) |

Per session (turns, mean context, eq): 261 A 46 / 62k / 0.49M; 261 B (prototype sweep and
its tool) 44 / 95k / 0.82M; 261 C 98 / 134k / 1.97M; 263 A 42 / 75k / 0.57M; 263 B 46 /
66k / 0.51M; 263 C 89 / 140k / 1.98M; 279 37 / 68k / 0.50M; 288 A 96 / 137k / 2.15M; 288
B 98 / 138k / 2.18M; 288 C 132 / 161k / 3.13M; 282 A 110 / 137k / 2.24M; 282 B 72 / 123k
/ 1.47M.

What it says:

- **It worked, and about as the review expected.** The same result (every commit `VERIFY
  PASS` at the first try, `tools/verify.sh --clean` at the same number) for less: the
  round cost 22% less and brought 45% more progress. Most of it comes from three things:
  grouped promotion, sessions that start at 12k instead of 53k, and parts.
- **Not as expected: the parts were still too long.** The target was "under about 120
  turns"; the cost goes with the square of the turns (2–3k tokens more context every
  turn, read again every turn), so the sessions of about 45 turns cost 0.5M and those of
  about 100 turns 2M. Nine register leads in one part was too many. New target: about 50
  turns a part (playbook §3, "Size of a part"); the queue's next study items have six
  leads a part.
- **Better than expected: the register check.** The review ranked it as a tool to sort
  parked files; it also names the change, and 21 of 33 parked functions matched with at
  most three source forms each — cheaper than a fresh function. Item 292 runs it over the
  two triage classes that have not been through it (155 files).
- **Small things the round asked for** are item 283: a checker for fix files, an
  opcode-only diff, three fixes to the tools.

## Measured: the second round (batches 265–290, 2026-12-20)

Items 265, 267 (real build), 284 and 290 (harness studies) — eight sessions.

| | before the changes (255–280) | first round (261–282) | second round (265–290) |
|---|---|---|---|
| progress | +1.248 | +1.805 | +1.180 |
| functions into the build | 106 | 76 | 123 |
| agent time | about 3 h | about 1 h 45 | about 1 h 10 |
| eq, all sessions | 23.1M | 18.0M | 11.2M |
| eq per point of progress | 18.5M | 10.0M | 9.5M |
| agent minutes per point | 147 | 58 | 58 |
| sessions, turns each | 4, 155–227 | 12, 37–132 | 8, 47–111 |

Per session (turns, mean context, eq): 265 A (one unit of 82 functions, its header) 79 /
105k / 1.30M; 265 B (five files in four commits, two fix files) 111 / 111k / 1.70M; 267
(two files, two fix files, then ten runs on a large function) 110 / 135k / 2.25M; 284 57
/ 85k / 0.89M; 290 A 93 / 139k / 2.02M; 290 B 76 / 113k / 1.34M; 290 C 55 / 96k / 0.97M;
290 D 47 / 86k / 0.77M.

What it says:

- **The gain is not a one-off.** Per point of progress the second round cost what the
  first did - about half of what the same progress cost before the changes, in about 40%
  of the time.
- **The studies are getting dearer, as expected:** twelve parked functions for 6.0M (0.5M
  each, 0.36M in the first round). Every match came from a lead with a named next step;
  the two parts that swept a form over similar files found nothing.
- **Sessions were still longer than the 50-turn target** where the work was not plain: a
  very large unit, a join, data from C, and a "budget allows" tail. The tail is a part of
  its own from the next round on.

## Measured: the third round (batches 269–294, 2026-12-20)

Items 269, 281 (real build), 292 and 294 (harness studies) and the short apply item 285 —
fifteen sessions.

| | before the changes | first round | second round | third round |
|---|---|---|---|---|
| progress | +1.248 | +1.805 | +1.180 | +1.706 |
| functions into the build | 106 | 76 | 123 | 46 |
| agent time | about 3 h | about 1 h 45 | about 1 h 10 | about 2 h |
| eq, all sessions | 23.1M | 18.0M | 11.2M | 15.6M |
| eq per point of progress | 18.5M | 10.0M | 9.5M | 9.1M |
| agent minutes per point | 147 | 58 | 58 | 70 |
| sessions, turns each | 4, 155–227 | 12, 37–132 | 8, 47–111 | 15, 33–90 |

Per item: 269 3.9M (four files promoted in two parts 1.7M, an apply part 0.7M, one fresh
function of 1.7 kB 1.5M); 281 1.65M (seven fix files 0.47M, a join 0.64M, two rows 0.54M);
285 0.63M; 292 3.4M (the check over 45 files 0.5M, twelve leads 2.9M: five matches); 294
6.1M (nine matches; the part that swept a form over six files 0.8M for nothing; the last
part 2.4M with a power cut in it).

What it says:

- **Three rounds in a row at 9–10M a point**: the saving is the process, not luck.
- **The parts are the right size now where the work is plain** (apply, join, promote: 39–53
  turns, 0.5–0.7M). Study and from-scratch sessions still run 78–90 turns; one function
  or one lead family a part is the cut for the next round.
- **A parked function cost 0.67M** (0.36M, 0.5M before): as dear as a fresh one. And the
  files that waited to be promoted are used up, so the next rounds earn their points from
  new matches only - about half as many points for the same cost is the honest forecast.

## Measured: the fourth round (batches 283–298, 2026-12-20) - the first without a backlog

Items 283 (tools), 257 (real build), 296 and 298 (harness studies) — sixteen sessions.
Nothing waited to be promoted any more: all fourteen functions are new matches.

| | before the changes | first round | second round | third round | fourth round |
|---|---|---|---|---|---|
| progress | +1.248 | +1.805 | +1.180 | +1.706 | +1.103 |
| functions into the build | 106 | 76 | 123 | 46 | 14 |
| agent time | about 3 h | about 1 h 45 | about 1 h 10 | about 2 h | about 2 h 20 |
| eq, all sessions | 23.1M | 18.0M | 11.2M | 15.6M | 25.4M |
| eq per point of progress | 18.5M | 10.0M | 9.5M | 9.1M | 23.0M |
| agent minutes per point | 147 | 58 | 58 | 70 | 127 |
| sessions, turns each | 4, 155–227 | 12, 37–132 | 8, 47–111 | 15, 33–90 | 16, 41–125 |

Per kind of work (eq, points, eq a point):

| | eq | points | eq a point |
|---|---|---|---|
| three fresh large functions that matched (298 A–C) | 4.7M | 0.44 | 10.6M |
| the fourth, parked at 92.8% (298 D) | 2.3M | 0 | |
| nine named leads, six matched (296) | 6.0M | 0.41 | 14.7M |
| five small untried functions that matched (257 B, C) | 2.9M | 0.25 | 11.7M |
| a sixth, parked at 98.8%, and three one-run files (257 D) | 2.4M | 0 | |
| nine fix files put in (257 A, E) | 1.3M | | |
| tools (283) and header steps (257 F) | 5.7M | 0 | |

What it says:

- **The 9–10M a point of the three rounds before was half promotion.** A point of new
  matches costs 11–15M when the function matches and about 18M with the misses in it;
  this round paid 23M because a quarter of it went to tools and headers.
- **The sessions were too long again**: 9 of 16 at 79 turns or more. Three functions in a
  study part and four steps in a tools part are too many; one function a part from here.
- **A twin is worth more than anything else**: 3.8 kB matched at the first compile in 41
  turns for 0.63M, where its neighbours without one took 69–90 turns and 1.6–2.5M.
- **Forecast for the next round** (eight fresh functions with twins, five named leads, one
  small tools part): about one point for 18–20M.

## Measured: the fifth round (batches 287–302, 2026-12-21)

Items 287, 289 (real build), 300 and 302 (harness studies) and the short apply item 291 —
twenty sessions, one function a part.

| | fourth round | fifth round |
|---|---|---|
| progress | +1.103 | +1.471 |
| functions into the build | 14 | 11 |
| agent time | about 2 h 20 | about 2 h 30 |
| eq, all sessions | 25.4M | 25.6M |
| eq per point of progress | 23.0M | 17.4M |
| agent minutes per point | 127 | 102 |
| sessions, turns each | 16, 41–125 | 20, 26–115 |

Per kind of work (eq, points, eq a point):

| | eq | points | eq a point |
|---|---|---|---|
| seven fresh large functions that matched (each with a model) | 9.4M | 1.10 | 8.6M |
| three fresh ones that did not (99.7%, 93.5%, 66.8%; no model) | 8.1M | 0 | |
| four parked functions that matched (302 A–D) | 4.4M | 0.37 | 11.7M |
| one parked 99.7 → 99.8% and one form on five look-alikes | 2.1M | 0 | |
| six fix files and three improved files put in | 1.0M | | |
| four small tool steps | 0.6M | 0 | |

What it says:

- **With a model a fresh function costs 8.6M a point** - as little as the rounds that
  only promoted finished files. Without one it costs 2–3.5M and does not match.
- **Half the round went into five sessions of 88–115 turns**; the relay rule (stop at
  about 60 tool calls, one fresh session continues) is the answer to them.
- **Forecast for the next round** (seven fresh functions with models, three close parked
  ones, one tools part): 1.2–1.5 points for about 20M.

## Measured: the sixth round (batches 293–306, 2026-12-22) - the first with Opus 5.6 agents

78.689% → 81.386%: +2.697 points, 14 functions (ten fresh, four parked), 15.4M token
equivalents in 19 sessions, about 2 h 45 - **5.7M a point** (17.4M in the fifth round).

| what | cost | functions |
|---|---|---|
| item 293: one tools part, three fresh functions, one apply part | 2.7M | 3 |
| item 295: three fresh functions (two continued once), one parked sibling, one apply part | 7.7M | 4 |
| study 304: four fresh functions as fix files | 1.5M | 4 |
| study 306: three parked functions with a lead | 3.5M | 3 |

What it says:

- **A fresh function with a model in its own unit cost 0.35–0.9M** in one session of
  15–32 turns (eight of ten); the two that needed the continuation cost 3.0M and 3.5M.
- **No session passed 67 turns** (the round before: five of 88–115). The two longest
  were the first sessions of the two continued parts.
- **The named twin of another unit was the model in none of seven parts**; the unit's
  own matched (or parked) functions were.
- **Forecast for the next round** (seven fresh functions with models in their unit,
  four more in the harness lane, two parked ones with a lead, one tools part): 2–2.5
  points for 15–20M. The fresh functions left get larger and their units thinner in
  models, so the price of a point will rise again.

## Measured: the seventh round (batches 297–310, 2026-12-22)

81.386% → 83.357%: +1.971 points, 14 functions (eleven fresh, three parked), 8.6M token
equivalents in 18 sessions, about 1 h 40 - **4.4M a point** (5.7M in the sixth round).

| what | cost | functions |
|---|---|---|
| item 297: four fresh functions, one parked with a lead, one apply part | 3.3M | 5 |
| item 299: a tools part with an apply, three fresh functions | 2.4M | 3 |
| study 308: four fresh functions as fix files | 1.8M | 4 |
| study 310: two parked functions (one in two sessions), one list part | 1.1M | 2 |

What it says:

- **Every part closed in one session**; the longest had 42 turns (1.3M). The mean was
  0.48M a session.
- **The functions were smaller** (2.9 kB on average against 4.3 kB the round before),
  which is why fourteen functions gave fewer points.
- **Forecast for the next round** (five fresh functions in the real build and six in the
  harness lane, about ten parked ones with a lead): 2–2.5 points for 10–14M. Of the 31
  functions never tried, the twelve largest hold two thirds of the bytes and sit in
  units with few models; they will cost more.

## Measured: the eighth and ninth round (batches 301–318, 2026-12-22)

83.357% → 89.576%: +6.219 points, 52 functions (24 fresh, 28 parked), 19.3M token
equivalents in 49 sessions - **3.1M a point** (4.4M in the seventh round).

| what | cost | functions |
|---|---|---|
| item 301: one fresh function, six parked with a lead, one apply part | 2.4M | 12 (5 from study 312) |
| item 303: tools, three fresh functions, four apply parts | 3.4M | 20 (17 from studies) |
| study 312: six fresh functions as fix files | 3.2M | 6 |
| study 314: ten parked functions with a lead, eight matched | 1.5M | 8 |
| item 305: an apply part, two parked and two fresh giants | 1.6M | 11 (7 from study 318) |
| item 307: four fresh functions, an apply part, the parked sweep | 2.2M | 9 (3 from study 318) |
| study 316: six fresh functions, two parked ones | 2.3M | 8 |
| study 318: two fresh giants, eight parked ones | 2.7M | 10 |

(Round one, to the checkpoint after batch 303: 10.4M, 83.357% → 86.647%; it holds the
apply of eight functions of study 316, whose cost is in round two. Round two: 8.9M,
86.647% → 89.576%.)

What it says:

- **Every part closed in one session**; no continuation was needed. The mean was 0.39M
  a session.
- **A parked function with a lead cost 0.15–0.4M**, a fresh one 0.3–0.7M, the second of a
  sibling pair 0.2M.
- **Forecast for the next round** (six fresh functions, among them the 15 kB
  func_00149B00, about fifteen parked ones with a lead, two sweep parts): 2.5–3.5 points for
  9–12M. After it the fresh functions are gone and a round is worth what its parked
  matches weigh - about 0.4 points per ten.
