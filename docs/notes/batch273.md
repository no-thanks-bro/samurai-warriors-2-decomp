# Batch 273 — process tooling 2: one call per question, triage of the parked files

Real-build lane, queue item 273. No decomp: tools only. The build is unchanged (no `src/`,
`include/` or `config/` edit).

## Summary

- Step 1: `tools/card.py` (with `tools/twins.py`, and `tools/m2c.py --ctx-file`). Commit 8dcf926.
- Steps 2-4: `tools/mwcc_try.py --brief`, `tools/wall.py` (the class), `docs/parked_triage.md`
  (262 parked files, no model) and `tools/check_parked.sh --triage`. One commit for the three:
  `--brief` prints the class of `wall.py`, and the triage is `wall.py` run over the parked files.
- Step 5: `tools/next.py` — the ranking of what is not matched yet (349 functions) by nearest
  matched twin. (Its first draft slipped into the steps 2-4 commit 1c2c770, because the commit
  script adds all of `tools/` and the file existed while the check ran; the finished version is
  in the step 5 commit.)
- Guide: four short entries (§1 card.py and next.py, §2 item 4 the triage, §3 `--brief`). The full
  usage is in each script's docstring.

## Tools — usage in three lines each

**`tools/card.py <func> [...] [--skip P,..] [--only P,..] [-k N]`** — one call per function:
head (size, unit, file-map row, state), parked header, matched twins + unmatched siblings,
callees with every declaration form (DISAGREE when they differ), callers (original image),
data symbols with their users, compact asm, m2c draft. Parts: parked twins callees callers data asm m2c.
About 2 s (the first call after a configure: about 10 s, it builds `build/card_refs.json`).

**`tools/twins.py <func> [...] [-k N] [--min S]`** — the nearest matched functions by
Levenshtein over the operation sequence (opcode + function field; registers and immediates
dropped); `Index().nearest()` for scripts (card.py, next.py). About 2 s per call.

**`tools/mwcc_try.py ... --brief`** — each function / version line ends with `[class] detail`;
the rows around the first difference follow (for `--variants` only the best version's); on a
whole file only the non-matching functions get a line; `--data` prints only what is not clean.

**`tools/wall.py [paths] [--md FILE]`** — `classify()` is the one definition of the classes
(1 referent, 2 calls, 3 flow, 4 regs / order / code; the first test that differs wins). Over
parked files it prints one line per file and the totals; `tools/check_parked.sh --triage` rewrites
`docs/parked_triage.md` (about 35 s for all 262).

**`tools/next.py [-n N] [--state S,..] [--unit U] [--max SIZE] [--sort value|sim|size]`** —
every mwcc function not matched yet with its state (untried / parked / staging / staging-parked /
asm-unit), size, nearest matched twin and file, and for parked ones the triage score and class;
best first by similarity x size, twins under `--floor` 0.40 after all others. About 25 s.

## What next.py shows (2026-12-19)

- **349 functions are not matched**: untried 70 (0x43D80 = 277,888 bytes — every one 0x400 or
  more, 20 of them under 0x900), parked 238 (0x3AC00), staging 7, staging-parked 23, asm-unit 11. So
  nearly all the remaining work sits inside C units; only 11 functions (0x59E0 bytes) are in
  units with no C or staging file at all.
- Real twins (0.40 or more) exist for the top of the list: func_00278FD0 (parked 99.4% regs,
  0x1470) ~ func_0027A620 0.62 in its own unit; func_002F9D10 (untried, 0xEB0) ~ func_0034D1E0
  0.60; func_001ADFD0 (parked 90.4% code) ~ func_001AD7E0 0.78; func_0019E7D0 (staging-parked
  95.7%) ~ func_0019DA50 0.72; func_0016ED30 (parked 88.9%) ~ func_0016E9E0 0.80.
- The giant untried functions (func_00149B00 0x3C60, func_00273AA0 / func_00270C00 0x2EE0)
  have no twin above 0.14-0.16: no shortcut there.
- One parked file is stale: `nonmatching/tu_00332E20/func_00335220.c` — the function has the fix
  file `staging/fixes/tu_00332E20__func_00335220.c` (batch 286, MATCH); next.py counts it as
  matched.

## Checks

- `--brief` leaves the default output alone: the old and the new `mwcc_try.py` gave
  byte-identical output on `src/StateShop.c --data`, `src/tu_002C2160.c --data`, a `--variants`
  run with `--short`, a standalone parked file with `--short` and `staging/tu_001145F0.c --data`.
- The levenshtein of `twins.py` equals a plain dynamic-programming distance on 3000 random pairs.
- The 13 functions batch 286 names (its register-only pilot and the ones around it) are `regs`
  in the triage, except func_00166C40 (`order`) — the same picture as batch 286's own scan.

## Class definitions (as built; two refinements of the queue's text)

1. **referent**: the same operation and registers at every position; only relocation targets
   (`MATCH*`, a `LABELS:` line) or immediates differ that are not stack offsets and not branch
   offsets.
2. **calls**: the multiset of call targets differs (ours resolved through `func_XXXXXXXX`,
   `config/symbol_addrs.txt`, and a parked file's alias `func_X_suffix`), or the same calls come in
   another order.
3. **flow**: the counts of conditional / likely branches, jumps, returns, jr, basic blocks differ;
   or (refinement) the same counts with other branch kinds (`beq` / `bnez`: a condition the other
   way round), or a branch of an otherwise equal sequence aims elsewhere.
4. **register / schedule**: `regs` = the same operation at every position, registers (or, when no
   register differs, only stack-slot offsets) differ; `order` = the same multiset of operations at
   other positions; `code` (refinement: the queue named two parts, but 71 files are neither) =
   operations added or missing with the same calls and the same control flow.
   A function whose only differences are stack offsets (`sw a2, 0xE0(sp)` / ours `0xEC(sp)`) is
   `regs` with "other stack slots", not referent: a declaration order, not an address.

## Triage totals (2026-12-19, 262 parked files)

| class | functions | bytes |
|---|---:|---:|
| 1 referent | 0 | 0 |
| 2 calls | 1 | 2336 |
| 3 flow | 52 | 69568 |
| 4 regs | 51 | 48480 |
| 4 order | 84 | 74304 |
| 4 code | 71 | 68960 |
| match (as it is) | 3 | 2064 |
| total | 262 | 265712 |

- **No cheap class to speak of.** Not one parked function is a pure referent case, and only one
  is call-set: func_0034C1E0 (staging tu_0034B300, 59.9%) calls `_dpfle` / `fptodp` where the
  original calls func_00124CC8 / func_00143B50 — float arithmetic promoted to double (a missing
  prototype or a double constant; guide §3 `fptodp`). The earlier agents fixed referent and
  call-set misses before parking; the parked files are what is left after that.
- **Class 4 is 206 of 262 (79%, 191,744 bytes)**: `order` 84, `code` 71, `regs` 51. `regs` is
  the input of item 277's colouring check; its ten best are func_00156AF0 (99.6%), func_00346AF0
  (99.6%), func_00257A50 (99.4%, stack slots only), func_00278FD0 (99.4%), func_002970C0 (99.1%),
  func_0019C3F0, func_0026A520, func_00309C20 (99.0%), func_002C04C0 (98.9%), func_001EB700 (98.6%).
- **flow 52 (69,568 bytes)**: mostly one block or one jump more / less (func_001C2770 99.1%
  jump 42 / ours 40; func_003379F0 97.9% blocks 13 / 12) — tail merging / a shared exit.
- The 3 `match` files are known waits: Stage func_00195130 / func_001954B0 and staging
  tu_0024C7F0 func_0024D1D0 match only with their static C callee above them (headers say so).
- The ten highest-scoring referent / call-set cases the item asked for: there is one (above).

## For the next review

- Referent / call-set triage found nothing to harvest; the value of `wall.py` is in routing:
  `regs` → item 277's `tools/regwhatif.py`, `order` → a `//%%perm` sweep, `flow` / `code` →
  the guide's idioms by symptom (item 275 can group the index by these classes).
