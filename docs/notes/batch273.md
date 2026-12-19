# Batch 273 — process tooling 2: one call per question, triage of the parked files

Real-build lane, queue item 273. No decomp: tools only. The build is unchanged (no `src/`,
`include/` or `config/` edit).

## Summary

- Step 1: `tools/card.py` (with `tools/twins.py`, and `tools/m2c.py --ctx-file`).

## Tools — usage in three lines each

**`tools/card.py <func> [...] [--skip P,..] [--only P,..] [-k N]`** — one call per function:
head (size, unit, file-map row, state), parked header, matched twins + unmatched siblings,
callees with every declaration form (DISAGREE when they differ), callers (original image),
data symbols with their users, compact asm, m2c draft. Parts: parked twins callees callers data asm m2c.

**`tools/twins.py <func> [...] [-k N] [--min S]`** — the nearest matched functions by
Levenshtein over the operation sequence (opcode + function field; registers and immediates
dropped); `Index().nearest()` for scripts (card.py, next.py).
