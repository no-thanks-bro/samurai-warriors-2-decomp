# Batch 275 (real build, process tooling 4): what an agent reads at the start

## Summary

No decomp. The guide is split into a short core and reference files, the idioms got an index
by symptom, and the brief was rewritten around a smaller reading list. What an agent reads at
the start (brief + the guide's §0–§5, which the old brief sent it to) went from about
**37.5k tokens to 8.1k** (brief 7.2k → 3.6k, guide 30.3k → core 4.5k; chars / 4). The index
(6.9k) is read only when a function does not match, and then only the idiom lines it names.
Nothing was deleted: every line of the old guide is in one of the new files (checked by script:
all 7442 lines, the 77 rows of the headers table as heading + description in `headers.md`).

## Where the old guide went

| old | now |
|---|---|
| §0–§3, §8, §9 | `docs/decomp_guide.md` = the core, rewritten short (procedure, one to three lines per tool, build errors, park rule, open classes); the full old text with history in `docs/guide/procedure.md` |
| §4 rules | core section 4 (short) + `docs/guide/conventions.md` (full) |
| §4 headers table | `docs/guide/headers.md`: one short row per header, then each old row's text under a `### include/X.h` heading |
| §5 | `docs/guide/data.md` |
| §6 | `docs/guide/idioms.md` (unchanged; two blocks appended, below) |
| §7 | `docs/guide/vu0.md` |

Every reference file starts with the map of the old section numbers, and so does the core, so a
"guide §6 ..." in old notes still resolves. The core keeps the numbers 0–4, 8, 9 and a stub line
for 5–7, so "guide §2 / §3 / §4 / §8 / §9" in the brief, queue and tools point at real text.

## The index (`docs/guide/index.md`)

Built from the lead-ins of all 1691 bullets and 116 paragraphs of §6 (a script listed the
first words of each with its line). 125 lines, 363 references, grouped by `tools/wall.py`'s
classes: before any spelling / referent / calls / flow / regs / order / code. One line per
symptom; where §6 has the same rule in many batches, the line names the rule first and two or
three examples. A reference is `START-END "words of the lead-in"`. Study 286's forms (its step 2
list, items 1–22, and its three new idioms — our own summaries) are appended to `idioms.md` as
a block and indexed under regs / order / code.

`tools/guide_index.py` (plain Python, also via `tools/dk.sh python3`):
- `--check` — each reference still starts its idiom and ends where it ends (`INDEX OK n`).
- `--fix` — after lines were inserted in `idioms.md`, moves each reference to the one block
  whose lead-in carries its words and recomputes the ends.
- `--show "words"` — the blocks whose lead-in carries the words, with ranges (for a new line).
`tools/commit_batch.sh build` prints a `note:` when the index is stale (report only).

## The brief

- §1: read the core, your item (by `grep -n`, plus the lane's standing lines — not the whole
  queue), the notes it names; the index and only the named idiom lines when a function does not
  match; the other reference files by search.
- §5 starts with the cost rule (every call re-reads the context: combine independent commands;
  `card.py`, `mwcc_try.py --brief`, `promote_group.py`; no whole-file prints when a search
  answers; a session ends when its part of the item is done, the main session starts a fresh
  one). The promotion-in-groups rule moved here from the top of the queue's real-build lane (a
  pointer stays there).
- 31 bullets of the old §5 that are forms, not working habits (prototypes and load order, the
  loop guards, linkage, the volatile pin, register colour / numbering, enum 0 / 1 values, the
  `.bss` struct, direct member vs cast view, VU0, store blasts, `u8` parameters, ...) moved
  unchanged to the end of `idioms.md` ("Rules of thumb from the agent brief") with index lines.
- Two old rules disagreed ("a large function under 70% after **6** runs" and "after **3**
  runs"): the brief keeps the later, stricter one (3 runs).
- §6: notes without a per-step diary; new idioms go to the end of `idioms.md` with an index
  line; commit descriptions one line, no totals.
- §2: an agent may edit the brief / playbook / a queue item when its item says so (this item
  did; the playbook's line about it was updated).

## Other references updated

`tools/commit_batch.sh` (build mode commits `docs/guide`; usage comment), the messages of
`cc.py`, `funcasm.py`, `loop_guards.py`, `mwcc_try.py`, `od.sh`, `pragma_variants.py`,
`regwhatif.py`, `static_scan.py`, `twins.py`; `tools/agent_cost.py` counts reads of
`docs/guide/` as "Read guide"; `docs/playbook.md` (manual, tool list, brief edits, group rule,
idioms at checkpoints, handoff checklist); `docs/queue.md` (top lines, the lane's standing line
on idioms, the group rule → pointer); `docs/build.md`, `docs/compiler.md`. A grep of brief,
core, playbook, build / compiler docs and tools for `guide §N` / `guide section N` finds only
§2, §3, §4, §8, §9 — all in the core. Not edited: `STATE.md`, `CLAUDE.md`, old notes and the
backlog files (their "guide §6 ..." resolve through the map).

## Check

- Token counts above (chars / 4 of the files).
- Every old guide line present in the new files; `tools/guide_index.py --check` → INDEX OK 363.
- Nothing in the build changed; the commit's `tools/verify.sh` is the check.

## For the next review

- Measure it: the first-turn context and the mean context of the next batches with
  `tools/agent_cost.py` against batch 259 / 278 (process review §4).
- `docs/guide/procedure.md` is the old long text and will age: when a tool changes, its line in
  the core and its docstring are what counts. Drop the file later if nobody searches it.
- The index is 6.9k tokens, more than "a few thousand"; the per-batch blocks of `idioms.md` are
  indexed only where their lead-in names a general symptom. If agents still grep `idioms.md`
  blindly, a study could re-index from the parked diffs' symptoms.
- The playbook's launch line still says `subagent_type: "general-purpose"`; the queue says
  `decomp-worker` (the main session's call).
