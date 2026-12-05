# Batch 91: apply the loop study's fixes, StateShop 0x2E0BD0, commit-script fix (real build)

## Summary

- **Part 1 (batch 90's fix files, all 16 applied):** every loop pragma of the matched C units is
  gone (rules (A)-(D) of guide §6 "Loop pragmas as plain C"); StgAmbient **0x220860 is new in
  C (MATCH, 0x240 bytes)** - it was parked at 97.9% with pragmas. Units: StgAmbient (3),
  Field (3 + parked 0x18E410 file), Stage (1), ObjAction (3), cmnparts (1), saveload (1),
  MiniMap (2), StateShop (parked 0x2DEA60 file). The 16 fix files are deleted from
  `staging/fixes/`. Rule block in guide §6.
- **Part 3 (tool):** the cause of batch 90's commit taking in batch 89's staged renames was the
  local **post-commit hook** (UTC time fix): its `git commit --amend` commits the whole real
  index. Fixed in the hook (`tools/check_personal.sh`) and in `tools/commit_batch.sh` (UTC
  dates from the start, a check that the commit holds only its own paths, DRY_RUN lists what
  someone else staged). Tested in scratch repos.
- **Part 2:** StateShop **0x2E0BD0 parked at 97.2%** (12 runs; 28% at the first run). Not
  started: 0x2E2980, 0x2DD770, MiniMap 0x21B470 (budget).
- Functions added: 1 (StgAmbient func_00220860). Progress after part 1: 22.894%
  (1510 / 4974 functions, 66 C units), sha1 OK.
- New: `tools/loop_guards.py` (batch 90's guard scanner, with a usage line); guide §6 blocks
  "Loop pragmas as plain C" and "Loop unrolling and register webs".

## Part 1: batch 90's fix files applied

Each fix file was checked again against the unit first (`mwcc_try.py --variants`), then put in
with `tools/apply_variant.py`; the fix files' head comments and duplicate typedefs were
removed again by hand (one enum type per unit, with the unit's types). Every unit was then
checked whole (`mwcc_try.py src/<Unit>.c` and `--data`): all MATCH, data OK.

| Unit | Function | Size | What replaced the pragma | Unit check |
|---|---|---|---|---|
| StgAmbient | 0x21E350 | 0xC0 | `AmbSlot i` (enum counter, rule A) | 19/19 MATCH |
| StgAmbient | **0x220860** | 0x240 | new C: `AmbSlot i`, m read through `o->set[k]` before `s = &o->set[k]` (was parked 97.9%) | |
| StgAmbient | 0x221860 | 0x240 | `D_00369930[(int)j]` (rule B); 0x2213B0's propagation pragma stays (not a loop) | |
| Field | 0x18CCD0, 0x18DD90 | 0x1D0, 0xA0 | `FldJ j`, plain `for` loops | 40/40 MATCH |
| Field | 0x190350 | 0x250 | `FldJ j` | |
| Stage | 0x193AB0 | 0x80 | `StgSlot i` | 65/65 MATCH |
| ObjAction | 0x2BA400 | 0x240 | `OaIdx j, k` | 45/45 MATCH |
| ObjAction | 0x2BA650 | 0x180 | `OaIdx m = 0x100000;` (an enum local is not constant-propagated), `OaIdx j`, plain loops | |
| ObjAction | 0x2BB4A0 | 0x170 | `OaIdx k` in the second loop | |
| cmnparts | 0x1AE940 | 0xE0 | `(u32)i` in both accesses (rule B) | 32/32 MATCH |
| saveload | 0x31FC90 | 0x60 | `int i; i < 0x23000u` (rule C) | 37/37 MATCH |
| MiniMap | 0x218C10 | 0x300 | `MN[k].n27E > i`, `int j = m->n27E - i - 1;` (rule D); `static` kept (the fix file had dropped it - batch 89 made it static) | 19/19 MATCH |
| MiniMap | 0x21BF60 | 0x450 | `if (!MN[k].n27E)` (rule D, the volatile read gone) | |

Parked files replaced by batch 90's better attempts (headers updated, `tools/check_parked.sh`
OK): Field 0x18E410 73.6% -> 95.3%, StateShop 0x2DEA60 60.3% -> 92.8% (with func_002DEA30
static, as its header says; 40.3% against src as it is). `nonmatching/StgAmbient/func_00220860.c`
deleted (now in C).

`tools/verify.sh` after part 1: `VERIFY PASS | progress: 22.894% ... 1510 / 4974 functions |
66 C units`. `tools/loop_guards.py` now lists no `C+pragma` function.

## Part 3: why batch 90's commit took in batch 89's staged renames

**Cause.** `tools/check_personal.sh --install-hooks` installs a local post-commit hook that
re-stamps every commit in UTC (`git commit --amend --date=... `) when its time is not +0000 -
on this machine that is every commit. `tools/commit_batch.sh` commits with `git commit --only
<paths>`, which builds the commit from a temporary index and leaves whatever else is staged in
the real index untouched. The hook's plain `git commit --amend` then commits the **whole real
index** - including another agent's staged entries (batch 89 had staged its `git mv` renames
when batch 90 committed). Reproduced in a scratch repo: the amended commit held
`{a => b}/x.c`.

**Fix.**
- Hook (`tools/check_personal.sh`, install text): the amend now runs on a temporary index read
  from the new commit's own tree (`GIT_INDEX_FILE=<git dir>/index.post-commit git read-tree
  HEAD`), so the amended commit has exactly the tree of the commit it replaces. Reinstalled in
  this checkout before the commit (`bash tools/check_personal.sh --install-hooks`; the
  installed `.git/hooks/post-commit` checked equal to the script's text before the batch
  commit); **another PC must run `bash tools/check_personal.sh --install-hooks` again**.
- `tools/commit_batch.sh`: author and committer dates are set in UTC already
  (`date +%s` + `+0000`), so the hook has nothing to amend even where the old hook is still
  installed; after the commit it compares `git diff-tree --name-only -r --no-renames HEAD`
  with its own path list and, if a foreign path got in, prints `WARNING: the commit holds
  paths outside this batch's list: ...` and does **not push** (`note: not pushed - report
  'NEEDS FABLE: yes — commit holds foreign paths'`). `DRY_RUN=1` now also prints `DRY RUN -
  staged by someone else, stays out of the commit: ...`.

**Tests** (scratch repos outside the project): old hook - leak reproduced; new hook - the
other agent's rename stays staged, not in the commit; new script with the old hook - no leak,
dates +0000; old date logic with the old hook - the WARNING is printed and nothing is pushed;
`DRY_RUN=1` with a staged rename outside the paths lists both sides of the rename as staying
out.

## Part 2: StateShop

| Function | Size | Runs | Result |
|---|---|---|---|
| 0x2E0BD0 | 0xC60 | 12 | parked, 97.2% (23 bad) - `nonmatching/StateShop/func_002E0BD0.c` |
| 0x2E2980 | 0xC70 | 0 | not started (see below) |
| 0x2DD770 | 0xD40 | 0 | not started |
| MiniMap 0x21B470 | 0xAF0 | 0 | not started |

**0x2E0BD0** (leaf; builds the sale list D.e280 / D.n7AA from the 12 records at
`D_00378680 + 0x1D06`, header of the parked file says what it does). Score by run: 28.3% ->
20.8% -> 63.4% (an init statement on the shift loops: unrolled 8x as in the original) -> 84.5%
(record pointer `d = &T2->r[i]`, direct / cast views per access) -> 95.1% (`SHOP_RAND()` as a
macro in the drop loop's for-init, row pointer `int *l = list[row]`, the store duplicated in
both arms, the chara sum through `GS->`) -> 95.9% (`i <= 11`, `for (k = 0, found = 0; ...)`)
-> 96.1% (`for (k = 0, n = 0; ...)`) -> 97.2% (a local used only for the second sum).
- **Diff class left (23 bad):** (1) register colour: the main loop's counter i (enum ShopSp,
  s4 in the original) and the shift counter m (s5) swapped - 21 lines; a dedicated shift
  counter (declared first, last or block-local) made it worse (64-117 bad); declaration order
  of i changed nothing. Next idea: i reused by a second loop (so its web is a later node, see
  the new guide block), or m kept as is and something else reused; (2) the `daddu` of the
  second sum's 0 one slot early.
- Tried without gain: `i < 12` / `12 > i`; `!(cnt[row] >= 2)` / `2 > cnt[row]`; `sum = 0`
  before the list copy (86.8%); n = 0 at the top (63.6%); the second sum in m / lv (both
  reused: no change); `for (k = 0, sum = 0; ...)` and `k = 0; sum = 0; for (; ...)`.
- The list init is `for (k = 0; k < 6; k++) for (m = 0; m < 2; m++) list[k][m] = 0x10;` over
  `int list[3][2]`: the original writes 12 words, past the array into cnt[] (cleared right
  after) - kept as the original's own out-of-bounds write.

**0x2E2980** (for the next attempt; read, no run): the same family as 0x2E0BD0 with a larger
table - D at `D_005C5710` here, `list[11][7]` (init 0x36, outer 11 rolled, 3 stores per row:
`for (k = 0; k < 11; k++) for (m = 0; m < 3; m++)` over a 7-wide row), `cnt[11]` cleared
(unrolled 5 + 1), a 26-chara f28 sum (no +1 here), then 54 records of D_004DEAB0 + 0x1820
(stride 0x2C) added as `b * 4`, the total divided by 40 (`0x66666667`, `sra 4`). Main loop
over 0x36 records at `D_00378680 + 0x1890` (stride 12: f0 row, f1 level < 5 and <= sum / 40,
f2 flag) with a constant-init guard (`slti at, t1, 0x36` -> enum counter, rule A); when the
flag is set and the character `D_004E2DF0` is not 12 / 6, a 26-case switch (jtbl_0038EEC0,
in the unit's rodata range) maps the character to an argument of `func_002DE520(arg, buf)`
and the record is skipped unless one of the returned ids (< 0x54) matches through
`D_004C7844`; then the same "already listed" (8 entries of D.a620) and insert / random
replace logic as 0x2E0BD0, with up to 3 per row. Start from the parked 0x2E0BD0 file's
lessons (enum main counter, init statements on shift loops, dedicated locals per loop).

## New idioms (also in guide §6, block "Loop unrolling and register webs (batch 91)")

- A `for` without an init statement is never unrolled; with one it is unrolled 8x (with the
  safety checks for a count from memory).
- An unrolled constant loop's count: the bottom test is `slti x, N - 8`, then N % 8 single
  steps (the 26-chara sum, not 18). Other counts get other factors (5 + 1 for 11).
- A nested constant loop keeps the outer loop rolled.
- The unroller re-evaluates the for-init expression: a global read again there = a macro in
  the init, not an inline.
- A variable reused by several loops gets a later register web (coloured first, lower
  register) than a variable used in one place only; a dedicated local fixed a rotated k /
  pointer / sum.
- `for (k = 0, n = 0; ...)` vs `n = 0; for (k = 0; ...)` orders the two `daddu`s.

## What remains

- StateShop: 0x2E0BD0 (parked 97.2%), 0x2E2980, 0x2DD770 (88 calls), and the older parked
  0x2DEA60 / 0x2DF380 / 0x2DF5C0 / 0x2E18F0 / 0x2E3720.
- MiniMap 0x21B470 (0xAF0, sibling of matched 0x21B220), parked 0x2191D0 (93.6%).
- Suggested next group: 0x2E2980 with the notes above (one session), then MiniMap 0x21B470.

## For the next review

- **Hooks must be reinstalled on every other checkout** (`bash tools/check_personal.sh
  --install-hooks`): the old post-commit hook can still leak another agent's staged files into
  a commit made outside `tools/commit_batch.sh` (e.g. the main session's own `git commit`).
  The commit script itself is safe with either hook (UTC dates; it warns and does not push if
  a foreign path is in its commit).
- `tools/apply_variant.py` copies a fix file's whole head (comments, typedefs) into the unit;
  with 16 fix files that was a lot of manual cleaning. A mode that takes only the function
  (or fix files without a head) would help.
- `tools/loop_guards.py` misses a guard whose `beqz` is > 8 instructions after the `slti`
  (0x2E0BD0); widen the window when it is next used.
- 0x2E0BD0's last class (s4 / s5 of two s-register values in a high-pressure unrolled loop)
  may be a good small study for the harness lane: the "reused variable = later web" rule may
  also explain other parked colour swaps.
