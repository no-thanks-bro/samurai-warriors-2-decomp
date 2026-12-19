# Batch 271 — process tooling 1: a promotion without the fixed costs

Real-build lane, no decomp (queue item 271). Nothing was promoted; the test promotion of
step 1 was undone.

## Summary

- **Step 1 (configure leaves unchanged outputs alone): done.** The cause of "313 of 315
  steps" was `configure.py` itself: it deleted `asm/` and let splat write all ~5,100 files
  into the repo, so every `.s` file got a new mtime and every asm object and every C object
  (its `INCLUDE_ASM` files are implicit inputs) was out of date. splat's own
  `include/macro.inc` and linker-script writers already compare before writing. Now the split
  runs in a temporary directory inside the container and only the files whose bytes differ go
  into the repo (`configure.py` `split_beside()` / `mirror_tree()`).
  A second cause, found on the way: **ninja re-ran configure after every hand-run configure
  that followed a `config/units.csv` edit** (ninja 1.12 compares the mtime of `build.ninja`
  recorded in `.ninja_log` when ninja itself last ran the configure edge). Batch 259's "ninja"
  phases of 105-125 s were mostly this hidden third configure. A hand-run configure now ends
  with `ninja -t restat build.ninja`.
- **Step 2 (`tools/verify.sh --clean`): done.** Deletes `asm/ assets/ build/ .ninja_log
  .ninja_deps`, `configure.py --clean`, full build, the unit check; PASS in 112 s.
- **Step 3 (skip the configure when nothing changed): done, inside `configure.py`** (so every
  configure benefits, the verify's too): `build/configure_stamp.json` = a digest of every input
  of the split + size / mtime of every file it wrote. Details and the input list below.
- **Step 4 (`tools/promote_group.py`): done.** Rows → config, one configure, per unit
  promote / parked move / `--data` / parked scores, one static scan, one table. Two staging
  files in 33 s, the commit's check after it 66 s (before: about 410 s per file); the scratch
  run was undone.
- **Step 5 (persistent container): left out** - runs would share the container's `/tmp`, where
  two compiler copies are trusted without a check. Measured 1.0 s per new container against
  0.26 s per `docker exec`; what it would need is in its section.

## Step 1 — where the time went, what changed

Measured with no other real-build work running (batch 286, a study, ran beside).

| case | before (old configure.py) | after |
| --- | --- | --- |
| `configure.py`, nothing changed | 70 s (profile: ~55 s of it file system calls on the bind mount: open 20 s, stat 12 s, close 9 s, mkdir 5 s, unlink 3 s) | 21 s (split 13 s in the container, copy-back 3 s); with the stamp of step 3: 5-7 s |
| next `ninja` | 305 of 306 steps, 40 s | 1 step (CHECK), 2 s |
| a new row in `config/units.csv` (tu_001A7980 from `staging/tu_001A7980.c`): configure + ninja | batch 259: configure 62-151 s, ninja 105-125 s (313 of 315 steps, plus the hidden configure) | 21 s + 5 s: `asm/ 3 written, 1 deleted, 5132 unchanged`; ninja: CC src/tu_001A7980.c, LD, OBJCOPY, CHECK |
| then `tools/promote.py` + configure + ninja (what the verify does) | the same again | 22 s + 5 s: `asm/ 3 written, 3 deleted` (three functions moved from `nonmatchings/` to `matchings/`); ninja: the unit's CC + link |
| the undo (row removed, skeleton deleted) + configure + ninja | | 25 s + 7 s, sha1 OK |
| (c) `touch include/common.h` → `ninja -n` | | 205 CC = every C unit (the depfile lists every header for every unit, as before) |

The test promotion was undone: `config/units.csv` restored from a copy, `src/tu_001A7980.c`
deleted, configure + ninja, sha1 OK; `git status` showed only this batch's files. The staging
file was only read.

The outputs of the new configure are byte-identical to the old one's: the first run after the
change reported `asm/ 0 written, 0 deleted, 5133 unchanged`, `assets/ 0 written ... 22
unchanged`, no build/ file changed (the repo's tree had just been written by the old
configure.py). A full configure of the same inputs in a container directory also gave
identical `asm/`, `assets/`, linker script, `undefined_*_auto.txt`, `splat.yaml` and
`build.ninja` (`diff -r`).

Why no content-addressed object cache: with the mtimes of unchanged files kept, ninja's own
graph already rebuilds only what changed (the item allowed one only if this was not enough).

## Step 2 — `tools/verify.sh --clean`

`tools/verify.sh --clean` (no other arguments): deletes `.ninja_log` / `.ninja_deps`, runs
`configure.py --clean` (deletes `asm/ assets/ build/`, a split with no stamp) and a full ninja,
then progress and the unit check as always. The PASS line ends `| (clean)`, the timing line
reads `timing (clean): ...`. Measured: **configure 31 s, ninja 47 s, progress + units 34 s,
total 112 s** (the checkpoint's own incremental verify after batch 259 took 134 s). The
incremental `tools/verify.sh` with nothing changed: **43 s** (configure 5, ninja 3, units 35).

verify.sh also checks configure's exit code now (before, a failing configure showed only as a
failing ninja) and prints configure's summary lines instead of only the last line.

## Step 3 — the stamp (`build/configure_stamp.json`)

The split is skipped when (1) the digest of its inputs equals the stamp's and (2) every file
the split wrote still has the size and mtime the stamp recorded, and no file was added
(`asm/`, `assets/`, `build/splat.yaml`, the linker script, `undefined_*_auto.txt`,
`include/macro.inc`). `--force` splits anyway, `--clean` always splits.

The input list, from splat 0.50.1's source (every `read_text` / `read_bytes` / `open` in
`splat/`) and configure.py's fixups:
- the yaml splat reads = the generated `build/splat.yaml` text (covers `config/units.csv`,
  `config/file_map.csv`, `config/SLUS_214.62.yaml`);
- the target binary `disc/SLUS_214.62`, `config/symbol_addrs.txt`, `config/reloc_addrs.txt`
  (the fixups read only the split's own output and `config/symbol_addrs.txt`);
- each C unit's `src/<unit>.c`: what `CommonSegC.scan` takes from it - the defined functions
  (`C_FUNC_RE` after `strip_c_comments`), the `INCLUDE_ASM` and `INCLUDE_RODATA` names (the
  non-legacy branch of `find_include_macro`), and whether the file exists (splat writes the
  skeleton of a missing one) - computed with splat's own functions;
- `include/macro.inc` and the linker script: splat reads them only to compare before writing;
  both are in the output manifest;
- `configure.py` itself, the Python / splat64 / spimdisasm / rabbitizer / PyYAML versions and
  the image's `/opt/toolchain-versions.txt`.
- Options under which this list would be incomplete (legacy `INCLUDE_ASM`, the IDO compiler,
  splat's cache, extensions, lib segments) make the digest `None`: then the split always runs.

The digest is taken *before* the split; a skeleton splat creates for a new unit therefore makes
the next configure split once more (the safe side: a split with the skeleton present marks its
functions as defined, one without it does not).

Tests (all as expected): a second configure after a split → skipped (7 s); one `asm/` file
deleted → split, file restored (`1 written`); a stray `asm/data/zz_stray.s` → split, file
removed (`1 deleted`); then skipped again. `tools/test_configure_stamp.py` (new; copies of
`src/sc_ctrl.c` in a temporary directory, exit 1 on a failure): an edited function body plus `INCLUDE_ASM` / `INCLUDE_RODATA` text inside
comments → same view; one `INCLUDE_ASM` line removed → different; one definition renamed →
different; a changed data range in the units → different digest; the same inputs → the same.

What the stamp cannot see: a file of `asm/` edited with its size and mtime kept (the same
assumption ninja makes).

## Timing of a promotion, expected

Before: about 410 s per file (batch 259): configure ~80 s × 2 (+ the hidden third in ninja),
ninja ~115 s, units ~40 s, commit + push ~8 s. Now per group of files: configure ~21 s (the
row edit), `tools/promote.py` per file, the verify's configure ~21 s (the src files changed, so
it splits), ninja a few seconds per new unit, units ~35 s, commit + push. A group should take
well under two minutes of tool time plus the agent's own steps; item 261's "Timing" table will
say.

## Step 4 — `tools/promote_group.py`

Usage in its docstring and guide §2 (step 3). One call does: the rows (`name` alone = its one
file-map `.text` row with empty data columns, or the full `units.csv` row; `--rows FILE`;
`--dry-run`) are checked - `staging/<name>.c` exists, the name is new, no `src/<name>.c`, the
range is exactly one file-map `.text` row (several rows = a join, off the borders = a boundary
change: **refused**, such a file goes alone, by hand), no overlap; inserted into
`config/units.csv` in address order; the file-map rows of the old name and the tu_names of the
range set to the unit name (one field per line edited: the files' evidence columns hold
unquoted commas, a csv round trip would rewrite them); **one** configure; per unit (in
parallel) `tools/promote.py`, the move of `staging/nonmatching/<name>/*.c` to
`nonmatching/<name>/` (never over an existing file), `tools/mwcc_try.py --data`,
`tools/check_parked.py` on the moved files; one `tools/static_scan.py` for all units; then the
table, details only for what is not clean, and the steps left to the agent. It never makes a
function static, edits a header or prototype, deletes a staging file or commits. Exit 0 = all
clean, 1 = something to look at, 2 = refused (nothing changed).

Scratch test (undone): `tools/promote_group.py tu_001A1CA0 tu_001A7980` - 33 s:

```
unit               C/asm       match data      parked                     static cand. LABELS
tu_001A1CA0          1/1   1/1 match OK        func_001A1CA0 92.0%                   0 -
tu_001A7980          3/0   3/3 match OK        -                                     0 -
```

then `tools/verify.sh` (the commit's check) PASS at 71.453% (207 units) in 66 s (configure 23,
ninja 6, units 37) - **about 100 s for the two files** against about 820 s before. Undone:
the three config files restored from copies, the two `src/` files deleted, the parked file moved
back to `staging/nonmatching/tu_001A1CA0/`, configure + ninja, sha1 OK, `git status` clean but
for the new tool. Refusals tested with `--dry-run`: a two-row range, an unknown name, an
existing unit. The map edits were tested on their own (a row and three tu_names renamed and back
gave the original bytes; no rename = no change).

## Step 5 — a persistent container for `tools/dk.sh`: left out

Measured: `tools/dk.sh true` (a new container per call) **1.0 s**; `docker exec` into a running
container **0.26 s** (`mwcc_try.py --help`: 1.07 s against 0.31 s); `docker inspect` 0.23 s.
So about 0.75 s per call, 2-3 minutes of wall time in a batch of 150-250 calls, no tokens.
Left out because runs would see each other's state, which the item names as the reason to leave
it out: they would share the container's `/tmp`, and two things there are trusted without a
check - `tools/mwcc_try.py`'s compiler copy `/tmp/mwcc_cc/<id>` (used while a `.ok` file exists,
never compared with `tools/compilers/<id>` again) and ninja's `/tmp/sw2_mwcc` (its copy rule is
`rm -rf` + `cp -p`, not atomic; a run killed during it would leave a half compiler that ninja
then treats as current). A fresh container per call makes both impossible. What it would need,
if the main session wants the 0.75 s: a container named by the image ID (a rebuilt image never
runs in an old container; `dk.sh` already pays one `docker image inspect` per call), a TMPDIR
per call, both compiler copies keyed by the compiler's hash and written by rename, and
`tools/dk.sh --stop`.

## For the next review

- The unit check (`tools/harness_all.py`, 33-43 s) is now the largest part of a verify. It
  recompiles every unit every time. A cache keyed by the unit file, every header, the compiler
  flags and the tool itself would make it a few seconds when little changed - not done here
  (not in the item; the check is the gate, so it needs its own careful item).
- The queue's "promotion in groups" rule can name `tools/promote_group.py` (item 275 moves the
  rule into the brief): a group is then one call, then step 2, the static decisions, deleting
  the staging files and one commit.
- A configure run by hand right after editing `configure.py` itself, `config/units.csv` & co.
  is now cheap; ninja no longer runs it a second time. If an agent's `ninja` ever prints
  `Re-running configure.py` after a hand-run configure, `.ninja_log`'s restat failed (configure
  prints a note then).
