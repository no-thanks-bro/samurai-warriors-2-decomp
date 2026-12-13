# Work queue

Written by the main session (Fable) a few batches ahead; refilled at every checkpoint.
Agents: do **your** item exactly as written, following `docs/agent_brief.md`.
`tools/commit_batch.sh` ticks `[ ]` → `[x]` when a batch is committed — do not edit this
file by hand.

Two lanes run side by side: one **real-build** agent and one **harness-only** agent.
Items of a lane are done top to bottom. An item with "Needs" may start only when the
batches it names are ticked.

**CHECKPOINT** lines are for the main session: stop launching, do the full review
(`docs/playbook.md` §4), refill this queue, report to the user.
A checkpoint comes after every **4 batches** (two pairs) — the user set this on 2026-11-28.

Last checkpoint: after batch 192 (2026-12-13; own verify PASS at 51.727%, 3365
functions, 113 C units; batches 185–192 are in `git log`). **Stopped there — the
sitting's 8 batches (two rounds, as the user asked) are done, nothing is running,
nothing waits in staging.** The standing interval is 4 batches. First when the user
says "continue": launch 193 (real build), 194 and 196 (harness, different staging
files) together; 198 when 194 or 196 has reported, 200 (a study) when the other has;
195 when 193 and 196 have reported; first checkpoint when 195 has reported; 197 when
195, 194 and 198 have reported; 199 (to be written at the first checkpoint: what 193
/ 195 left, the fix files of study 200) after 197. A from-scratch report always ends
`NEEDS FABLE: yes — boundary`: write the decision under the promotion item
(`--only docs/queue.md` commit) before launching it. If the user names a number of
rounds or batches for the sitting, write it here at the start (8 batches = 193–200;
12 batches = write two more pairs from the backlog as the harness reports come in,
`docs/playbook.md` §3).
**This sitting (started 2026-12-13, a new chat; the user: "only do 2 checkpoints or
rounds … something like 8 batches. After that I want you to stop and wrap up"): the 8
batches are 193–200; the main session stops by itself after the last one, with the
full handoff.**
First checkpoint done 2026-12-13 when 193 / 194 / 196 / 198 had reported (own verify
PASS at 52.263%, 3371 functions, 113 C units, with no real-build agent running; 195
and 200 were running). Item 199 is written below.
Next free batch number: **201**.

---

## Real-build lane

### [x] 193 | real build | large functions of the units promoted in batches 189 / 191 (needs no staging file)

The harness lane writes `staging/tu_00315390.c` (194) and `staging/tu_00327170.c`,
`staging/tu_0016B1C0.c`, `staging/tu_001652F0.c` (196) while you work, and later a
study (200) reads the parked files `nonmatching/tu_00329680/func_0032B210.c`,
`func_0032ED80.c`, `func_0032FC60.c`, `func_0032FFA0.c`, `func_003302E0.c` and
`func_00330620.c` — do not edit those six. If you change a prototype in a shared
header, say so in your notes. Every function as a template (`tools/gen_variants.py`),
a twin search in `src/` before each, in this order, as far as the budget goes:

1. **tu_002C2160** (44 of 59 C; `docs/notes/batch189.md`: "the big set-up functions
   that look like scheduling traps matched at once when written with the unit's
   existing inlines in record order — try that before reading the store order"):
   func_002C2160 0x6B0 first — its jump table lies at 0x38E860, before the unit's
   `.rodata` range 0x38E8A0–0x38E900. Decision (main session): if
   `tools/rodata_range.py tu_002C2160` shows that everything in 0x38E860–0x38E8A0 is
   used only by this function, grow the unit's range in `config/units.csv` to
   0x38E860–0x38E900 together with the C (the sha1 gate is the judge); if another
   user is asm, leave the function asm and say so. Then 0x2CC9B0 0x770 FPU (called
   by the matched func_002CD5D0), 0x2C9DE0 0x7C0, 0x2C7350 0x800, 0x2CAFD0 0xC00
   (may be the third of the matched func_002CA5A0 / func_002CAA70 family — check
   with a diff before stamping).
2. **tu_001B5390** (32 of 44 C; `docs/notes/batch191.md`, `batch192.md`; the packet
   type T1B5Pk3 of func_001B5E40 is a start for the window drawers): 0x1B70C0 0x510
   VU0 FPU, 0x1BAF20 0x580 FPU, 0x1BB4A0 0x700 FPU.
3. **tu_001A9210** (4 of 6 C): 0x1A9DE0 0x560, 0x1A9210 0x710. If another unit
   needs its prototypes, create `include/tu_001A9210.h`.
4. **tu_00329680** (17 of 33 C; untried, some with jump tables — the unit's
   `.rodata` range is 0x398EA0–0x398FD0): 0x32E8C0 0x4C0 FPU, 0x32AD30 0x4E0 FPU,
   0x32F1C0 0x630, 0x32A530 0x800.
5. Only if everything above is done: tu_00167600 func_00167AD0 0x1000 (the unit's
   types and helpers are in place; func_00168AD0 stays parked at 84.8%).

Not for this item (no lead): the parked functions of these units (tu_002C2160's five,
tu_001B5390's 0x1B6660 / 0x1BF3A0, tu_00329680's eight, tu_003498E0's two).

Commit: `tools/commit_batch.sh build 193 "<what>"` — commit after every two or three
matched functions, so nothing is lost if the batch is cut off.

### [x] 195 | real build | promote tu_00327170, tu_0016B1C0 and tu_001652F0

Needs: 193 and 196 ticked.

1. Promote `staging/tu_00327170.c`, `staging/tu_0016B1C0.c` and
   `staging/tu_001652F0.c` (batch 196) with `tools/promote.py` (guide §2),
   following the promotion lists and the "Unit boundary" sections of
   `docs/notes/batch196.md`. The main session writes its boundary decisions under
   this item before it is launched; without such a line each staging file is a
   unit of its own with the file map's rows. A boundary change is made alone first
   (the row changes: sha1 OK, the same progress number), then the C; the sha1 gate
   is the judge, fall back to the file map's rows. Data ranges go to a C object
   only where `tools/rodata_range.py <unit>` says every user is C. A prototype
   conflict the notes list (func_0016B230 / func_0016B260 are declared in three
   units each) gets one shared declaration if `tools/harness_all.py` and
   `tools/check_parked.sh` show no unit or parked score getting worse, otherwise
   local ones; `staging/nonmatching/<Unit>/` moves to `nonmatching/`; idioms into
   guide §6; `tools/static_scan.py` / `tools/make_static.py` for each new unit.
2. What batch 196 left of the three units, smallest first, as templates with a
   twin search in `src/` before each: tu_001652F0 0x165DC0 0x4C0 FPU, tu_00327170
   0x327EA0 0x500, tu_001652F0 0x165450 0x560, tu_00327170 0x327840 0x570 /
   0x3271F0 0x5E0 / 0x328850 0x680.
3. As budget allows: what item 193 did not reach (`docs/notes/batch193.md` "What
   remains").

Decision (main session, after batch 196's report): the three units are the file
map's rows as they stand, each a file of its own, with the `config/units.csv` rows
`docs/notes/batch196.md` gives (tu_00327170 is not SceneMugenSel.c's tail;
tu_0016B6D0 does not join tu_0016B1C0 — a weak hint only; tu_001652F0 joins
nothing). func_00328670's `#pragma opt_rebuildconditionals off` is accepted as
the earlier sweep pragmas were — note it in the function's comment. func_0016B370
returns `int` in its definition while three files declare it `void`: the same
rule as func_0016B230 / func_0016B260 (one shared declaration if
`tools/harness_all.py` and `tools/check_parked.sh` show nothing getting worse,
otherwise local ones). The four parked files (func_003283A0 93.3%, func_00329370
96.9%, func_00166C40 77.8%, func_00166FC0 72.4%) move to `nonmatching/` and are
not retried in this item.

Commit: `tools/commit_batch.sh build 195 "<what>" staging/tu_00327170.c staging/tu_0016B1C0.c staging/tu_001652F0.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [x] 197 | real build | promote tu_00315390 and tu_001BF8E0, then their large functions

Needs: 195, 194 and 198 ticked.

1. Promote `staging/tu_00315390.c` (batch 194) and `staging/tu_001BF8E0.c` (batch
   198) as two new C units with `tools/promote.py` (guide §2), following the
   promotion lists and the "Unit boundary" sections of `docs/notes/batch194.md` and
   `batch198.md` (the main session writes its boundary decisions under this item;
   without them the units are the file map's rows 0x315390–0x31D9C0 and
   0x1BF8E0–0x1C3350). Row changes alone first (sha1 OK, the same progress
   number). Data ranges go to a C object only where `tools/rodata_range.py <unit>`
   says every user is C (tu_00315390 has `.data` 0x36DFE0–0x36E280 and `.rodata`
   0x3986B4–0x398940). Shared declarations only where `tools/harness_all.py` and
   `tools/check_parked.sh` show no score getting worse (`func_0031B090`,
   `func_00317C40` / `func_00317F30` are declared locally in several units);
   `staging/nonmatching/<Unit>/` moves to `nonmatching/`; idioms into guide §6;
   `tools/static_scan.py` / `tools/make_static.py` for each unit.
2. The two units' large functions as templates, smallest first, a twin search in
   `src/` before each — leave out what the harness batches already did:
   tu_00315390 0x317F30 0x400 FPU, 0x318DB0 0x470, 0x319220 0x4F0; tu_001BF8E0
   0x1C0380 0x500 FPU, 0x1C1470 0x570; tu_00315390 0x31AA60 0x5E0, 0x319710 0x630.
   The rest (0x6C0 and up) is for a later item.

Decision (main session, after batch 194's report): tu_00315390 is promoted as the
file map's row 0x315390–0x31D9C0 as it stands — the C object owns no data, so no
data row changes now (leave the `.data` / `.rodata` rows alone, also the two
tu_0030BFF0 tables and D_00398320 / D_00398330 in tu_00300360's `.rodata` row: map
notes for the backlog, not for this item). 24 of 33 are C in the staging file
(func_00317F30 and func_00318DB0 are done — leave them out of step 2). The rows
tu_00314CC0 / tu_00315070 before it are very likely the same source file (one
pooled "%d" at 0x398668): do **not** merge them in this item; a later from-scratch
item takes their 8 functions and makes the merge with the sha1 gate.
`func_0031DC50` (types.h `u8 alpha`, this unit passes an unmasked `int`): first
try `int alpha` in types.h and run `tools/harness_all.py` + `tools/check_parked.sh`;
if no unit and no parked score gets worse, that is the declaration and the rename
around the include goes away; otherwise keep the staging file's local form.

Decision (main session, after batch 198's report): tu_001BF8E0 is the file map's
row 0x1BF8E0–0x1C3350 as it stands (both ends). The `.bss` row
`unknown_004E5BE0` (0x4E5BE0–0x4FC4B4) is this unit's — rename the row to
tu_001BF8E0 in `config/file_map.csv`, the split to tu_001C3350's row stays at
0x4FC4B4 (D_004FC4AC / D_004FC4B0 undecided); the `.bss` stays extern (not
defined from C). 15 of 20 are C in the staging file (func_001C1470 is done —
leave it out of step 2; func_001C0380 is parked at 93.1%, func_001BFC90 at
95.4% — both move to `nonmatching/` and are not retried; step 2's list for this
unit is therefore empty, take tu_00315390's four). The prototype questions of
`docs/notes/batch198.md` (func_001BFC90 in tu_001D5740.c, func_001C1E70 in
tu_001DB650.c, func_001659B0's third parameter) by the usual rule: one shared
declaration if `tools/harness_all.py` and `tools/check_parked.sh` show nothing
getting worse, otherwise local ones. Copy the three guide candidates of
batch 198's notes into guide §6. Commit after each promotion that builds.

Commit: `tools/commit_batch.sh build 197 "<what>" staging/tu_00315390.c staging/tu_001BF8E0.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

### [ ] 199 | real build | fix files of study 200, then the large functions items 193 / 195 / 197 left

Needs: 197 and 200 ticked. The sitting's last batch — no harness agent runs beside
you.

1. If `staging/fixes/` holds fix files of study 200 (`tu_00329680__func_XXXXXXXX.c`,
   `docs/notes/batch200.md`): apply each to `src/tu_00329680.c` (guide §2), one
   build — batch 200 reported six fix files (func_0032B210, 0x32ED80, 0x32FC60,
   0x32FFA0, 0x3302E0, 0x330620), all MATCH in the harness, 23 / 23 with all six
   on a scratch copy: apply func_00330620's fix in full first, then the other
   five with `--func-only` (they share helpers); copy the study's two rules into
   guide §6 —, the parked file of each function that now matches is removed; a fix that
   does not hold in the real build stays parked with one line in its header. If the
   study wrote a rule, try it once on each of its scan-list members that is in the
   build (one harness run each, no fight).
2. Large functions as templates (`tools/gen_variants.py`), a twin search in `src/`
   before each, in this order, as far as the budget goes — leave out what items 195 /
   197 already did (their notes' "What remains"):
   - **tu_001A9210** (4 of 6 C): 0x1A9DE0 0x560 (batch 195 worked its layout out
     from the asm without compiling it — `docs/notes/batch195.md` "What remains":
     start from that), 0x1A9210 0x710 (func_001AA7E0's
     prototype is local in tu_001B5390.c — if another unit needs the unit's
     prototypes, create `include/tu_001A9210.h`).
   - **tu_00329680** (17 of 33 C; `.rodata` range 0x398EA0–0x398FD0; some with jump
     tables): 0x32E8C0 0x4C0 FPU, 0x32AD30 0x4E0 FPU, 0x32F1C0 0x630, 0x32A530 0x800.
   - **tu_00315390** (after item 197): 0x319220 0x4F0 and 0x319710 0x630 if item 197
     did not reach them (func_00318DB0 is their template —
     `docs/notes/batch194.md` "What remains"), then 0x317500 0x740 (func_00317440's
     body; func_00316E10 / func_00317C40 as models), 0x315430 0x6C0, 0x315AF0 0x720.
   - Only if everything above is done: tu_00167600 func_00167AD0 0x1000.
3. Chore, if a few minutes are left: remove the empty directories under
   `staging/nonmatching/` (untracked).

Not for this item (no lead): the parked functions of these units — func_002C7350
(99.0%, scheduling), func_001B70C0 (92.5%: a once-used global address numbered
first — a study candidate with its twin callback func_001B97C0, do not fight it),
the parked files of batches 196 / 198.

Notes → `docs/notes/batch199.md`.
Commit: `tools/commit_batch.sh build 199 "<what>"` (add the `staging/fixes/…` files
you applied) — commit after every two or three matched functions.

### [ ] 201 | real build | large functions left in the units of batches 193–199 (needs no staging file)

The harness lane writes `staging/tu_00314CC0.c`, `staging/tu_00313FD0.c` (202) and
`staging/tu_001FEBA0.c` (204) while you work, later `staging/tu_00260250.c` (206);
batch 202 reads `src/tu_00315390.c` — if you change a prototype in a shared header
or a type in that file, say so in your notes. Every function as a template
(`tools/gen_variants.py`), a twin search in `src/` before each, in this order, as
far as the budget goes — first look at `tools/funcasm.py --unit <unit>` for what is
still asm (the lists below were written before batch 199 ended; its notes'
"What remains" holds where they disagree):

1. What `docs/notes/batch199.md` "What remains" lists of item 199's step 2
   (tu_001A9210 0x1A9DE0 0x560 / 0x1A9210 0x710; tu_00329680 0x32E8C0 0x4C0 FPU /
   0x32AD30 0x4E0 FPU / 0x32F1C0 0x630 / 0x32A530 0x800; tu_00315390 0x319220
   0x4F0 / 0x319710 0x630 / 0x317500 0x740 / 0x315430 0x6C0 / 0x315AF0 0x720).
2. **tu_001652F0** (since batch 195; 7 of 10 C — batch 195 matched 0x165DC0 and
   0x165450): 0x166280 0x9C0 VU0, the unit's last untried function
   (`docs/notes/batch195.md`). tu_00327170 has nothing untried left (15 of 17 C;
   0x327EA0 parked 98.4%, 0x3271F0 parked 90.2%).
3. **tu_001BF8E0** (since batch 197): 0x1C1F90 0x7E0 (the battle-start set-up
   called by func_001C32E0), 0x1C2770 0xAF0, 0x1C0930 0xB40 (a jump table — the
   unit's `.rodata` row is 0x377DD0–0x377DF0: grow the unit's range in
   `config/units.csv` together with the C if `tools/rodata_range.py tu_001BF8E0`
   says every user is this unit's C; the sha1 gate is the judge).
4. **tu_002C2160**: 0x2CBBD0 0xC40, 0x2C69E0 0x8B0, 0x2C5FC0 0x8E0 ("the big
   set-up functions matched at once when written with the unit's existing inlines
   in record order" — `docs/notes/batch189.md`, `batch193.md`).

Not for this item (no lead): the parked functions of these units (func_002C7350
99.0%, func_001B70C0 92.5%, the parked files of batches 196 / 198, tu_002C2160's
five, tu_00329680's 0x331B60 / 0x332030).

Notes → `docs/notes/batch201.md`.
Commit: `tools/commit_batch.sh build 201 "<what>"` — commit after every two or three
matched functions, so nothing is lost if the batch is cut off.

### [ ] 203 | real build | tu_00314CC0 / tu_00315070 join tu_00315390's unit, promote tu_00313FD0

Needs: 201 and 202 ticked.

1. Decision (main session, unless a line under this item says otherwise after batch
   202's report): the rows tu_00314CC0, tu_00315070 and tu_00315390 are one source
   file. Merge them into one C unit 0x314CC0–0x31D9C0 named after the first row
   (`src/tu_00315390.c` becomes `src/tu_00314CC0.c`; `nonmatching/tu_00315390/` and
   the `config/units.csv` / `config/file_map.csv` rows follow), one `INCLUDE_ASM`
   line per function: two builds — the merge alone first (sha1 OK, the same
   progress number), then the 8 functions of `staging/tu_00314CC0.c`
   (`docs/notes/batch202.md`, promotion list) and the static linkage
   (`tools/static_scan.py` / `tools/make_static.py`). The sha1 gate is the judge;
   fall back to the old rows with `staging/tu_00314CC0.c` promoted as a unit of
   its own if the merge does not build. The `.rodata` rows 0x398650–0x3986B4 and
   tu_00315390's 0x3986B4–0x398940 go to the C object only where
   `tools/rodata_range.py <unit>` says every user is C.
2. Promote `staging/tu_00313FD0.c` with `tools/promote.py` (guide §2) as the unit
   batch 202's "Unit boundary" section and the main session's line under this item
   give (without a line: a unit of its own, the file map's row
   0x313FD0–0x314CC0). `staging/nonmatching/<Unit>/` moves to `nonmatching/`;
   idioms into guide §6. Apply fix files of batch 202 (`staging/fixes/`), if any.
3. As budget allows, large functions of the merged unit as templates, smallest
   first — what is still asm (`tools/funcasm.py --unit`): 0x3183B0 0x7A0 (the body
   of func_00318B50 / func_00318C70), 0x31A050 0x880, then what item 201 left.

Commit: `tools/commit_batch.sh build 203 "<what>" staging/tu_00314CC0.c staging/tu_00313FD0.c`
(add the `staging/nonmatching/<Unit>` directories and fix files that exist) — commit
after each promotion that builds.

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [ ] 205 | real build | promote tu_001FEBA0 and tu_00260250

Needs: 203, 204 and 206 ticked.

1. Promote `staging/tu_001FEBA0.c` (batch 204) and `staging/tu_00260250.c` (batch
   206) as two new C units with `tools/promote.py` (guide §2), following the
   promotion lists and the "Unit boundary" sections of `docs/notes/batch204.md` and
   `batch206.md`. The main session writes its boundary decisions under this item;
   without them the units are the file map's rows 0x1FEBA0–0x204B00 and
   0x260250–0x268030. A boundary change is made alone first (the row changes: sha1
   OK, the same progress number), then the C; the sha1 gate is the judge, fall back
   to the file map's rows. Data ranges go to a C object only where
   `tools/rodata_range.py <unit>` says every user is C (tu_001FEBA0: `.data`
   0x369130–0x369150, `.rodata` 0x37BB40–0x37BB80; tu_00260250: `.rodata`
   0x38BC40–0x38BC80); `.bss` stays extern. A prototype conflict the notes list
   gets one shared declaration if `tools/harness_all.py` and
   `tools/check_parked.sh` show no unit or parked score getting worse, otherwise
   local ones; `staging/nonmatching/<Unit>/` moves to `nonmatching/`; idioms into
   guide §6; `tools/static_scan.py` / `tools/make_static.py` for each new unit.
2. What batches 204 / 206 left of the two units' large functions, smallest first,
   as templates with a twin search in `src/` before each (three or four, not more):
   tu_001FEBA0 0x203970 0x4B0, 0x203E20 0x530 FPU, 0x1FEBA0 0x730; tu_00260250
   0x2645E0 0x490, 0x262240 0x500 VU0 FPU.

Commit: `tools/commit_batch.sh build 205 "<what>" staging/tu_001FEBA0.c staging/tu_00260250.c`
(add the `staging/nonmatching/<Unit>` directories that exist) — commit after each
promotion that builds.

### [ ] 207 | real build | fix files of study 208, then the large functions left

Needs: 205 and 208 ticked. The sitting's last batch — no harness agent runs beside
you.

1. If `staging/fixes/` holds fix files of study 208 (`docs/notes/batch208.md`):
   apply each to its `src/` unit (`tools/apply_variant.py`, guide §2; the notes' "For
   the next review" says in which order), one build per unit, the parked file of
   each function that now matches is removed; a fix that does not hold in the real
   build stays parked with one line in its header. Copy the study's rule into
   guide §6 if the study agent could not.
2. Large functions as templates, a twin search in `src/` before each, smallest
   first, as far as the budget goes: what items 201 / 203 / 205 left of their lists
   (their notes' "What remains") — look at `tools/funcasm.py --unit <unit>` first.
   The still-asm camera functions of tu_00329680 / tu_0027C110 with the tail
   `if (x < 0x50) D_005C1570[0] = x;` + the k-first cell block (0x32AD30,
   0x32E8C0, 0x330AD0, 0x27DF30) take Rule 1 of `docs/notes/batch200.md` from the
   start.

Notes → `docs/notes/batch207.md`.
Commit: `tools/commit_batch.sh build 207 "<what>"` (add the `staging/fixes/…` files
you applied) — commit after every two or three matched functions.

---

## Harness-only lane

### [x] 194 | harness-only | the new unit tu_00315390 from scratch (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

The unit **tu_00315390** (0x315390–0x31D9C0, 33 functions, 0x8630 bytes, no VU0, 14
use the FPU; file map, low: `.data` 0x36DFE0–0x36E280, `.rodata` 0x3986B4–0x398940;
the text row's start is "next to functions with no bonding evidence [data
interleaves: data, rodata]") lies after the asm rows tu_00314CC0 (2 functions) and
tu_00315070 (6 functions) and before tu_0031D9C0 (2 functions) and
BriefingCmnParts.c; nobody tried it. **Take every function under 0x400 — 22 of
them**, smallest first (sizes from `tools/funcasm.py --unit tu_00315390`): 0x316DE0
0x30, 0x315390 / 0x3153E0 / 0x31B040 0x50, 0x318330 0x80, 0x317150 0xA0, 0x317440
0xC0, 0x318B50 0x120, 0x318C70 0x140, 0x31A8D0 0x190, 0x316880 0x200 FPU, 0x3171F0
0x250 FPU, 0x31D750 0x270, 0x3165C0 0x2C0 FPU, 0x31D170 0x2C0 FPU, 0x317C40 0x2F0,
0x319D40 0x310, 0x31D430 0x320 FPU, 0x316E10 0x340 FPU, 0x31B090 0x340 FPU,
0x316A80 0x360 FPU, 0x316210 0x3B0 FPU. The 11 large ones (0x400–0x1DA0) are for
the promotion batch — do not start them; if the budget is left, the two smallest
as templates: 0x317F30 0x400 FPU, 0x318DB0 0x470. Known conflicts (header
candidates of the backlog): `func_0031B090` (tu_002C2160.c passes `int lv`, other
units differ), `func_00317C40` / `func_00317F30` are declared locally in several
units — take the definitions' real types and list every unit that disagrees.

Find the unit's callers with `tools/refs.py` and take prototypes and types from the C
units among them before inventing any. Check both ends as the brief's §5 says and
report (`NEEDS FABLE: yes — boundary`): are the rows tu_00314CC0 / tu_00315070
before it and tu_0031D9C0 after it parts of this file — a callee that must be
static, the order of the `.data` / `.rodata` rows against the text order (the
rodata-order experiment of `docs/notes/batch186.md`, idiom 2). Run
`tools/loop_guards.py --unit tu_00315390` first. Every function you park gets one
`tools/pragma_variants.py` run first. List what the C functions use of the `.data` /
`.rodata` rows (`tools/rodata_range.py --staging`).

Notes → `docs/notes/batch194.md` with the promotion list and a "Unit boundary" section.
Commit: `tools/commit_batch.sh staging 194 "<what>" staging/tu_00315390.c`
(add `staging/nonmatching/tu_00315390` if the group has parked files).

### [x] 196 | harness-only | tu_00327170, tu_001652F0 and tu_0016B1C0 from scratch (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Three small asm units next to units that are C, three staging files, one batch:

1. **tu_00327170** (0x327170–0x329680, 17 functions, no VU0; file map: `.rodata`
   0x398E70–0x398EA0 (the split to tu_00329680 moved to 0x398EA0 in batch 191 —
   check the row), `.sdata` 0x39C2A8–0x39C2B0, `.sbss` 0x39C7D0–0x39C7D8) between
   SceneMugenSel.c and tu_00329680.c (batch 190 found it a unit of its own). Its 13
   functions under 0x400, smallest first: 0x3271D0 / 0x3271E0 0x10, 0x329210 0x20,
   0x328ED0 0x40, 0x327170 / 0x329230 0x60, 0x3277D0 0x70, 0x329290 0xE0, 0x327DB0
   0xF0, 0x328670 0x1E0, 0x3283A0 0x2D0, 0x328F10 0x300, 0x329370 0x310 FPU; the
   four large (0x327EA0 0x500, 0x327840 0x570, 0x3271F0 0x5E0, 0x328850 0x680) are
   for the promotion batch → `staging/tu_00327170.c`. Is it SceneMugenSel.c's tail
   (read `src/SceneMugenSel.c` first and take its types)?
2. **tu_0016B1C0** (0x16B1C0–0x16B6D0, 7 functions after tu_00167600.c, all under
   0x400: 0x16B210 0x20, 0x16B230 0x30, 0x16B260 0x40, 0x16B1C0 / 0x16B680 0x50,
   0x16B2A0 0xD0 VU0, 0x16B370 0x310 FPU) → `staging/tu_0016B1C0.c`. Its
   func_0016B230 and func_0016B260 are declared locally in three C units each
   (backlog "Header candidates") — list every declaration and the definitions'
   real types.
3. **tu_001652F0** (0x1652F0–0x167600, 10 functions before tu_00167600.c, 5 use VU0;
   file map, low: `.data` 0x362F10–0x363010, `.rodata` 0x376ED0–0x376F08). Its
   seven under 0x400: 0x1659B0 0x40, 0x1659F0 0xA0 VU0, 0x1652F0 0x160, 0x167390
   0x270 VU0, 0x165A90 0x330, 0x166C40 0x380 VU0, 0x166FC0 0x3D0 VU0; the three
   large (0x165DC0 0x4C0 FPU, 0x165450 0x560, 0x166280 0x9C0 VU0) are for the
   promotion batch → `staging/tu_001652F0.c`. Read `src/tu_00167600.c` and
   `docs/notes/batch185.md` ("Unit boundary": it shares tu_00167600's T167E access
   form and troop test, no hard evidence) first and take its types.

Check both ends of each row as the brief's §5 says and report (`NEEDS FABLE: yes —
boundary`). Run `tools/loop_guards.py --unit <unit>` for each first. Every function
you park gets one `tools/pragma_variants.py` run first.

Notes → `docs/notes/batch196.md` with one promotion list and one "Unit boundary"
section per staging file.
Commit: `tools/commit_batch.sh staging 196 "<what>" staging/tu_00327170.c staging/tu_0016B1C0.c staging/tu_001652F0.c`
(leave out a file you did not write; add the `staging/nonmatching/<Unit>` directories
that exist).

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [x] 198 | harness-only | the new unit tu_001BF8E0 from scratch (staging)

Needs nothing (tu_001B5390, the unit before it, is `src/tu_001B5390.c` if batch 191
promoted it, otherwise `staging/tu_001B5390.c` — read it and
`docs/notes/batch192.md` first and take its types).

The unit **tu_001BF8E0** (0x1BF8E0–0x1C3350, 20 functions, 0x3A70 bytes, no VU0, 8
use the FPU; file map: `.rodata` 0x377DD0–0x377DF0 low) lies between tu_001B5390
and the asm unit tu_001C3350 (4 functions); nobody tried it. **Take every function
under 0x400 — 15 of them**, smallest first: 0x1C32D0 0x10, 0x1BF8E0 / 0x1BF920
0x40, 0x1BF960 0x60, 0x1C3260 0x70 FPU, 0x1C32E0 0x70, 0x1C0880 0xB0, 0x1C02B0
0xD0, 0x1BF9C0 0x110, 0x1C1E70 0x120, 0x1BFAD0 0x1C0, 0x1C19E0 0x220, 0x1C0060
0x250 FPU, 0x1C1C00 0x270, 0x1BFC90 0x3D0 FPU. Then, as the budget allows, the
smallest large ones as templates: 0x1C0380 0x500 FPU, 0x1C1470 0x570 (0x1C1F90
0x7E0, 0x1C2770 0xAF0 and 0x1C0930 0xB40 are for the promotion batch).

Find the unit's callers with `tools/refs.py` and take prototypes and types from the C
units among them before inventing any. Check both ends as the brief's §5 says and
report (`NEEDS FABLE: yes — boundary`). **Name the owner of the `.bss` after
0x4E5BE0** (batch 192: tu_001B5390's `.bss` ends at 0x4E5BE0; D_004E5BE0,
D_004F2A00 and D_004F5940 are used by this unit — the row up to 0x4FC4B4 is
`unknown_004E5BE0` if batch 191 made the change): which words are this unit's, in
which order against its text. Run `tools/loop_guards.py --unit tu_001BF8E0` first.
Every function you park gets one `tools/pragma_variants.py` run first.

Notes → `docs/notes/batch198.md` with the promotion list and a "Unit boundary" section.
Commit: `tools/commit_batch.sh staging 198 "<what>" staging/tu_001BF8E0.c`
(add `staging/nonmatching/tu_001BF8E0` if the group has parked files).

### [x] 200 | harness-only | study: the order of two loads after a loop / a load kept after a store (tu_00329680's six)

Needs nothing (the unit is in the build since batch 191). A study as
`docs/agent_brief.md` describes: scratch in `scratch_loadorder/`, about 25 harness
runs, **copy the member files to the scratch directory first** (the real-build agent
may work in the same unit), results as fix files.

Members (`docs/notes/batch191.md` "For the next review"; parked files in
`nonmatching/tu_00329680/`): func_0032B210 and its twin func_0032ED80 (97.0%),
func_0032FC60 / func_0032FFA0 / func_003302E0 (96.7%) — each misses only the order
of two loads after a loop (the original loads `k` before the board size) — and
func_00330620 (96.7%), where the original keeps a size load after two stores into
the game state. Tried without effect: every spelling of the two reads, volatile
reads, pointer locals, the pragma sweep. Read first: guide §6 on the issue order of
independent load chains (batch 76: a volatile head read or a twice-assigned local),
`docs/notes/batch102.md` (value numbering) and the `func_0025E070` form (a pointer
local defined after a test that already read through the same field). Work on
miniatures: the smallest loop + two-loads tail that shows the original's order, then
one variable at a time (which variable is live across the loop, the declaration
order, whether the size is read through the game-state pointer or a global, the
loop's exit form, a struct member against a cast view, an inline that returns the
size). **Scan step**: grep the parked headers under `nonmatching/` for the same
miss ("load order", "loads after the loop", "kept after a store", "reloads after")
and try the rule on up to four further members.

Notes → `docs/notes/batch200.md` (the rule, or what was ruled out; the members'
results; the scan list).
Commit: `tools/commit_batch.sh study 200 "<what>" staging/fixes/tu_00329680__func_XXXXXXXX.c …`
(one fix file per function that reaches MATCH in the harness; none if none does).

### [ ] 202 | harness-only | the rows before tu_00315390: tu_00314CC0 + tu_00315070 (its front) and tu_00313FD0 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Batch 194 found that the rows tu_00314CC0 and tu_00315070 share one pooled "%d"
(0x398668) with tu_00315390 — very likely one source file. tu_00315390 is
`src/tu_00315390.c` (promoted by batch 197): read it and `docs/notes/batch194.md`
("Unit boundary", "What remains") first and take its types. Two staging files:

1. `staging/tu_00314CC0.c` — the 8 functions 0x314CC0–0x315390 (two file-map rows),
   written as the front of tu_00315390's file (its types, its inlines), all under
   0x400, smallest first: 0x315070 / 0x3151F0 0x50, 0x315170 0x80 (called by the
   asm func_00317500), 0x315300 0x90, 0x3150C0 0xB0 FPU, 0x315240 0xC0, 0x314F00
   0x170 FPU, 0x314CC0 0x240 FPU. File map: `.rodata` 0x398650–0x398670
   (tu_00314CC0) and 0x398670–0x3986B4 (tu_00315070).
2. `staging/tu_00313FD0.c` — the row tu_00313FD0 (0x313FD0–0x314CC0, 10 functions,
   no VU0, all under 0x400; `.rodata` 0x3985F0–0x398650 low), smallest first:
   0x314A70 0x10, 0x3149C0 0x20, 0x3149E0 0x90, 0x313FD0 0xB0, 0x314500 0x160 FPU,
   0x314660 / 0x314810 0x1B0, 0x314080 0x230, 0x314A80 0x240 FPU, 0x3142B0 0x250.

Find the callers with `tools/refs.py` and take prototypes and types from the C units
among them before inventing any. Check the ends as the brief's §5 says and report
(`NEEDS FABLE: yes — boundary`): is tu_00313FD0 part of the same file too (a callee
that must be static, pooled literals, the `.rodata` rows against the text order —
`docs/notes/batch186.md`, idiom 2), what about tu_00312BE0 (8 functions) before
it; who owns the `.data` tables 0x36E160 / 0x36E180 (used by tu_0030BFF0, inside
tu_00315390's `.data` row 0x36DFE0–0x36E280) and D_00398320 / D_00398330 (used
only by func_00318DB0, inside tu_00300360's `.rodata` row). Run
`tools/loop_guards.py --unit <unit>` for each row first. Every function you park
gets one `tools/pragma_variants.py` run first. If the budget is left: the two
smallest large functions of tu_00315390 that are still asm, as harness fix files
(`staging/fixes/tu_00315390__func_XXXXXXXX.c`) — look at `tools/funcasm.py --unit
tu_00315390` for what is left.

Notes → `docs/notes/batch202.md` with one promotion list and one "Unit boundary"
section per staging file.
Commit: `tools/commit_batch.sh staging 202 "<what>" staging/tu_00314CC0.c staging/tu_00313FD0.c`
(add the `staging/nonmatching/<Unit>` directories and fix files that exist).

### [ ] 204 | harness-only | the new unit tu_001FEBA0 from scratch (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

The unit **tu_001FEBA0** (0x1FEBA0–0x204B00, 16 functions, 1 uses VU0; file map:
`.data` 0x369130–0x369150, `.rodata` 0x37BB40–0x37BB80 low, `.bss`
0x583498–0x583570; the text row's start is a "gap between two bonded units [data
interleaves: bss, rodata]") lies before `src/tu_00204B00.c` — read that file first
and take its types where the code agrees; nobody tried this unit. **Take every
function under 0x400 — 9 of them**, smallest first (sizes from `tools/funcasm.py
--unit tu_001FEBA0`): 0x204730 0x60, 0x202090 0x70, 0x1FF2D0 0x90, 0x204A20 0xE0,
0x201FA0 0xF0, 0x204790 0x290, 0x203690 0x2E0, 0x202100 0x340, 0x204350 0x3E0.
Then, as the budget allows, the smallest large ones as templates
(`tools/gen_variants.py`): 0x203970 0x4B0, 0x203E20 0x530 FPU, 0x1FEBA0 0x730. The
rest (0x202440 0x860 FPU, 0x202CA0 0x9F0 FPU, 0x201470 0xB30, 0x1FF360 0x2110 VU0
FPU) is for the promotion batch and later — do not start it.

Find the unit's callers with `tools/refs.py` and take prototypes and types from the C
units among them before inventing any. Check both ends as the brief's §5 says and
report (`NEEDS FABLE: yes — boundary`): is it the front of tu_00204B00.c (a callee
that must be static, the order of the `.rodata` / `.bss` rows against the text
order), what is the unit before it. Run `tools/loop_guards.py --unit tu_001FEBA0`
first. Every function you park gets one `tools/pragma_variants.py` run first. List
what the C functions use of the `.data` / `.rodata` rows (`tools/rodata_range.py
--staging`; if it stops on a missing asm file while the real-build agent
configures, retry after a minute or check by hand and say so).

Notes → `docs/notes/batch204.md` with the promotion list and a "Unit boundary" section.
Commit: `tools/commit_batch.sh staging 204 "<what>" staging/tu_001FEBA0.c`
(add `staging/nonmatching/tu_001FEBA0` if the group has parked files).

### [ ] 206 | harness-only | the new unit tu_00260250 from scratch (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

The unit **tu_00260250** (0x260250–0x268030, 16 functions, 6 use VU0; file map:
`.rodata` 0x38BC40–0x38BC80, `.bss` 0x5BE0E0–0x5BE120 low — D_005BE0E0 /
D_005BE100 are also used by tu_00352680's func_00352740) lies after
`src/tu_0025CDA0.c` — read that file and `docs/notes/batch175.md` first and take its
types where the code agrees; nobody tried this unit. **Take every function under
0x400 — 7 of them**, smallest first (sizes from `tools/funcasm.py --unit
tu_00260250`): 0x262740 0x30, 0x262140 0x100 FPU, 0x260650 0x110, 0x261B50 0x260
FPU, 0x261870 0x2E0 FPU, 0x261DB0 0x390 VU0 FPU, 0x260E80 0x3F0. Then the smallest
large ones as templates (`tools/gen_variants.py`), as far as the budget goes:
0x260250 0x400, 0x2645E0 0x490, 0x262240 0x500 VU0 FPU, 0x261270 0x600 VU0 FPU,
0x260760 0x720 VU0 FPU. The rest (0x267350 0xCE0 FPU, 0x264A70 0x1160 VU0 FPU,
0x265BD0 0x1780, 0x262770 0x1E70 VU0 FPU) is for later — do not start it. VU0
code: `include/vu0.h` has the macros the other units use — search `src/` for the
same instruction run before writing a new one.

Find the unit's callers with `tools/refs.py` and take prototypes and types from the C
units among them before inventing any. Check both ends as the brief's §5 says and
report (`NEEDS FABLE: yes — boundary`): is it tu_0025CDA0.c's rest, is tu_00268030
(5 functions) after it part of it, who owns the `.bss` row 0x5BE0E0–0x5BE120. Run
`tools/loop_guards.py --unit tu_00260250` first. Every function you park gets one
`tools/pragma_variants.py` run first. List what the C functions use of the
`.rodata` row (`tools/rodata_range.py --staging`).

Notes → `docs/notes/batch206.md` with the promotion list and a "Unit boundary" section.
Commit: `tools/commit_batch.sh staging 206 "<what>" staging/tu_00260250.c`
(add `staging/nonmatching/tu_00260250` if the group has parked files).

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [ ] 208 | harness-only | study: a reload the original keeps where MWCC forwards the value (second reread study)

Needs nothing. A study as `docs/agent_brief.md` describes: scratch in
`scratch_reload2/`, about 25 harness runs, **copy the member files to the scratch
directory first** (the real-build agent may work in the same units), results as fix
files.

The class came up three times in batches 193–200: the original reads a global
again after a store (or after a loop) where MWCC here reuses the value it has.
Read first: guide §6 "Re-reads: when MWCC loads a value again (the reload model)"
and `docs/notes/reread_study.md` (batch 42: the first study, five matches), then
the three new levers — `docs/notes/batch200.md` Rule 2 (a load kept below a store:
read it through the block the store goes into), `docs/notes/batch195.md` ("a
global read both `%lo`-folded and as base + offset in one function = the owner's
struct global"; func_00327840) and `docs/notes/batch193.md` (func_001BB4A0 matched
only with a `*(volatile u8 *)D_004E5BD8` second read — the plain spelling is not
known). Members (parked files under `nonmatching/`):

- tu_00327170 func_003271F0 (90.2%): D_0039C7D1 is read again for the remainder
  guard of an unrolled first loop; eleven spellings, the loops as an inline, a cast
  view, the pragma sweep and a file-scope definition did not give it; untried: a
  volatile view of the guard read, the struct-global form of func_00327840.
- tu_001F6F20 func_001F8580 (95.2%): x and z are reloaded after the `> 0` tests.
- tu_00236970 func_002374F0 (96.9%): k is reloaded from its stack home in the
  third loop's else arm.
- tu_001E2F60 func_001E8BE0 (93.9%): here it is the other way round — ours reloads
  the side index D_0039C5C0 at the second loop's head, the original does not.
- The matched func_001BB4A0 (`src/tu_001B5390.c`): find the plain spelling that
  gives its second read without `volatile` (a miniature question; if found, replace
  the volatile view in a fix file).

Work on miniatures first: a store into a block then a read of a neighbouring
member — which combinations of (struct global / cast view / pointer local / inline
parameter) for the store and for the read make MWCC forget the value; the same
with a loop between them and with an unrolled loop's remainder guard. One variable
at a time. **Scan step**: grep the parked headers under `nonmatching/` for "reload",
"re-read", "reads … again", "forwards" and try the rule on up to four further
members (candidates seen: StatePostBattle func_0022DAF0, MovieTelop func_001F1960,
tu_00236970 func_00238780).

Notes → `docs/notes/batch208.md` (the rule, or what was ruled out; the members'
results; the scan list).
Commit: `tools/commit_batch.sh study 208 "<what>" staging/fixes/<Unit>__func_XXXXXXXX.c …`
(one fix file per function that reaches MATCH in the harness; none if none does).

### [ ] 210 | harness-only | three small units from scratch: Bullet.c, tu_001C3350, tu_0016B6D0 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.
Not part of the sitting 201–208: for the sitting after it, or when a harness slot is
free and the user asked for more than 8 batches (its promotion item is not written
yet — next free number 209).

Three small asm units next to units that are C, three staging files, one batch:

1. **Bullet.c** (0x1B4A30–0x1B5390, 8 functions, named by `__FILE__`; file map:
   `.rodata` 0x377D40–0x377D50 low) before `src/tu_001B5390.c` (batch 192: that
   unit is not Bullet.c's rest). Its 7 under 0x400, smallest first: 0x1B4ED0 0x20,
   0x1B4B40 0x30, 0x1B4E90 0x40, 0x1B4B70 0x60, 0x1B4A30 0x110, 0x1B4D70 0x120 VU0
   FPU, 0x1B4BD0 0x1A0 VU0 FPU; then 0x1B4EF0 0x4A0 FPU as a template →
   `staging/Bullet.c`. Known conflicts (backlog "Header candidates"):
   `func_001B4EF0` is declared locally with different types in several units
   (tu_002ED2E0.c keeps its own), `func_001B3A30` / `func_001B4B40` are in the list
   of declarations with different types — take the definitions' real types and list
   every unit that disagrees. Is tu_001B2E80 (6 functions before it, 5 VU0) part of
   Bullet.c? Report only, do not write it.
2. **tu_001C3350** (0x1C3350–0x1C40D0, 4 functions, no VU0; file map: `.bss`
   0x4FC4B4–0x4FC500) between tu_001BF8E0 (`src/tu_001BF8E0.c` after batch 197 —
   read it and `docs/notes/batch198.md` first, take its types) and ModelManager.c:
   0x1C3D80 0x30, 0x1C3DB0 0x320 FPU, 0x1C39D0 0x3B0, then 0x1C3350 0x680 FPU as a
   template → `staging/tu_001C3350.c`. Is it tu_001BF8E0's tail (D_004FC4AC /
   D_004FC4B0 at the `.bss` split were undecided in batch 198)?
3. **tu_0016B6D0** (0x16B6D0–0x16B970, 2 functions after tu_0016B1C0 —
   `src/tu_0016B1C0.c` since batch 195; batch 196 saw a weak hint that it is that
   file's tail): 0x16B830 0x140 FPU, 0x16B6D0 0x160 → `staging/tu_0016B6D0.c`. If the
   budget is left, the row tu_0016B970 (3 functions) after it goes into the same
   staging question — report what it is.

Check both ends of each row as the brief's §5 says and report (`NEEDS FABLE: yes —
boundary`). Run `tools/loop_guards.py --unit <unit>` for each first. Every function
you park gets one `tools/pragma_variants.py` run first.

Notes → `docs/notes/batch210.md` with one promotion list and one "Unit boundary"
section per staging file.
Commit: `tools/commit_batch.sh staging 210 "<what>" staging/Bullet.c staging/tu_001C3350.c staging/tu_0016B6D0.c`
(leave out a file you did not write; add the `staging/nonmatching/<Unit>` directories
that exist).

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- From batches 185–192 (the newest state; where an older bullet below disagrees, this
  one holds): seven new units in the build — tu_00341060 (0x341060–0x342260, four
  file-map rows joined, 9 of 9), tu_0033BAB0 (5 of 5), tu_003498E0 (1 of 3),
  tu_002C2160 (44 of 59), tu_00329680 (17 of 33), tu_001B5390 (32 of 44),
  tu_001A9210 (4 of 6); tu_00167600 is 28 of 30. The whole tree is swept for
  linkage (batches 177 / 179 / 185: what `tools/static_scan.py` still lists breaks
  a matched or parked caller when static). Matched from the old lists: StateShop
  0x2DEA60, tu_00167600's 0x169A70 / 0x1676C0 / 0x16A420 / 0x169C30. Still asm in
  the new units — parked: tu_003498E0 0x349C10 (97.4%) and 0x34A040 (98.3%,
  register numbering, declaration orders exhausted); tu_002C2160 0x2C7B50 (97.3%,
  two padding nops), 0x2C2AA0 (96.1%), 0x2C44C0 / 0x2C4840 (94.6%, twins,
  scheduling), 0x2C4DA0 (85.1% — the original leaves an if/else join inside a loop
  unpadded: the opposite direction of `docs/notes/select_study.md`, worth one look
  by an agent that reads that study); tu_00329680 0x32B210 / 0x32ED80 (97.0%),
  0x32FC60 / 0x32FFA0 / 0x3302E0 (96.7%), 0x330620 (96.7%) — study 200 —, 0x331B60
  (96.8%), 0x332030 (95.7%); tu_001B5390 0x1B6660 (93.3%, an empty `beq; nop` delay
  slot ours fills — the SceneCharaSel 0x2AD970 class) and 0x1BF3A0 (91.0%);
  tu_00167600 0x168AD0 (84.8%, a loop counter against a compiler-made pointer IV —
  the open class). Untried large: item 193's lists, then tu_002C2160 0x2C69E0
  0x8B0, 0x2C5FC0 0x8E0, 0x2C5390 0xAC0, 0x2CBBD0 0xC40, 0x2C8EA0 0xD90;
  tu_00329680 0x330AD0 0x8F0 VU0, 0x32C910 0xA50 VU0, 0x32D360 0xAF0 VU0, 0x32B650
  0x12C0; tu_001B5390 0x1BE520 0x9B0, 0x1BA1F0 0x9E0, 0x1B97C0 0xA30, 0x1BDA90
  0xA90, 0x1B8CB0 0xB10, 0x1B75D0 0x16E0, 0x1BBBA0 0x1EF0. Dead leads: the three
  cheap forms of batch 183 / 181 on the old parked files (no file fits), the
  dispatcher form `int r = 0; … r = f(); break; … return r;` outside switches whose
  cases all end in a call result. Header notes: `func_0031B090` keeps a local
  declaration per unit (a shared one broke two units, batch 189);
  `include/tu_002C2160.h` has func_002C2810 (`int c`), func_002C9D70, func_002CC990;
  func_002C2FA0's `e` is `int` in its unit and `u32` in StatePostBattle.c (both
  match); types.h has func_001BF590 returning `int` and D_004E3090 as an incomplete
  struct; `include/vu0.h` took `vu0MinMaxVector`, `vu0GrowRectXZ`,
  `vu0FTOI0Vector`. File map: `.bss` 0x4E5BE0–0x4FC4B4 is `unknown_004E5BE0`
  (item 198 names its owner); tu_00167600's ends stay as they are (batch 185: no
  hard evidence; item 196 writes both neighbours). A boundary tool: `.rodata` in
  the reverse of its users' text order across rows = one file with file-scope
  consts (`docs/notes/batch186.md`, idiom 2). From-scratch candidates after items
  194 / 196 / 198: tu_001FEBA0 (16 functions before tu_00204B00.c, 9 under 0x400),
  tu_00260250 (16 functions after tu_0025CDA0.c, 7 under 0x400), Bullet.c
  (0x1B4A30–0x1B5390, 8 functions, named by `__FILE__`) with tu_001B2E80 (6)
  before it, tu_001AD1A0 (3) / tu_001AD7E0 (4) / tu_001ADFD0 (3) between
  tu_001AABA0.c and cmnparts.c, tu_00314CC0 (2) / tu_00315070 (6) / tu_00313FD0
  (10) before tu_00315390, tu_001C3350 (4), tu_00164C10 (4), tu_00245B50 and
  tu_00248460. Chore: `staging/nonmatching/` holds empty directories (untracked) —
  a real-build item may remove them.

- From batches 177–184 (the newest state; where an older bullet below disagrees, this
  one holds): nine new units in the build — tu_00346AD0 (12 of 13), tu_00348540 (10
  of 11), tu_0033BE60 (19 of 23), tu_002081B0 (11 of 11), tu_002ECBE0 (6 of 6),
  tu_001AABA0 (0x1AABA0–0x1AD1A0, 26 of 26), tu_0033F050 (0x33F050–0x341060, 14 of
  14), tu_001F5F00 (10 of 11), tu_00167600 (17 of 30, item 185). 929 same-unit
  callees are `static` (`tools/static_scan.py` / `tools/make_static.py`; the units
  without parked files are item 185 step 3). Matched from the old lists: 0x250690,
  0x25E070, 0x1E4C10, 0x1DF190, 0x161920, 0x148F30, 0x1E9420 — tu_00161620 is
  complete. Still asm in the new units — parked: tu_00346AD0 0x346AF0 (99.6%, the
  order of two register copies before a loop) and 0x346ED0 (98.8%, delay slots
  only); tu_00348540 0x348540 (93.4%, three register pairs); tu_0033BE60 0x33C5A0 /
  0x33C8C0 (98.5%, scheduling of one owner-byte address — one study could serve
  both), 0x33D680 (98.7%, one register pair), 0x33DA40 (88.5%, the sort's reload);
  tu_001F5F00 0x1F6A10 (77.2%); tu_00167600 0x169A70 (97.3%), 0x1676C0 (95.5%),
  0x16A420 (64.9%). Old parked functions that moved: StateShop 0x2DEA60 (99.8%, one
  `bne` operand order — item 185), tu_001E2F60 0x1E8BE0 (93.9%, two register
  differences) and 0x1E9A80 (85.2% — a range test `addiu -61; sltiu 3` with -61
  held in a register: maybe an inline that returns the test), tu_00147B30 0x14DDB0
  (78.3% — its jump tables follow the parked func_0014DBB0's table, so the two
  enter the build only together) and 0x14F880 (81.2%), StateShop 0x2DF5C0 (76.4%);
  0x205150 (96.2%) and 0x2EE2A0 (91.7%) did not move in three more runs each.
  Untried giants: tu_0025CDA0 0x25F040 (0xE70, 51 calls); tu_002F9D10 0x2F9D10
  (0xEB0) and tu_002ED2E0 0x2ED2E0 (0xF70) are one kind — a switch of 29 / 23 cases
  whose cases are runs of 380 constant stores to separate `.bss` symbols: a batch of
  their own with a generator from the asm (store order after scheduling, which
  symbols are one struct). Leads: the pad-array read of an object word without a
  member, the SPR macro in every expression, `[(u32)k]` against a strength-reduced
  loop (item 185 step 5); the `func_0025E070` form (a pointer local defined after a
  test that already read through the same field) for parked functions whose only
  miss is a permutation of s-registers; `#pragma
  opt_returnloopdepthinstatementvalue on` is in three matched functions now — a
  miniature question what source spelling it stands for. Header notes:
  tu_00212E40.h keeps `int` returns for func_00208310 / 8340 while tu_002081B0.h
  has the definitions' `u8` — a file must not include both; `include/tu_001AABA0.h`
  declares the wrappers' `w` / `h` as `u32` (with `int` font.c's func_001463B0
  falls to 46.5%); tu_001E2F60.c types D_00582340 as `E2Ev []`, tu_001DDC50.c and
  tu_001DEA00.c keep their own views. File map: `unknown_005F2C50` (`.bss`
  0x5F2C50–0x5F3150, item 186 names its owner); whether 0x33F050–0x342260 is one
  file (item 186); tu_00167600's ends (item 185 step 2). From-scratch candidates
  after items 186 / 188 / 190 (sizes from `tools/funcasm.py --unit`): tu_001B5390
  (0x1B5390–0x1BF8E0, 44 functions, 31 under 0x400, 2 VU0; `.rodata`
  0x377D50–0x377DD0, `.bss` 0x4E3390–0x4FC4B4 low) together with tu_001A9210 (6
  functions before tu_001AABA0.c, called from tu_001B5390; `.rodata`
  0x377D10–0x377D30); tu_00315390 (33 functions, 22 under 0x400; `.data`
  0x36DFE0–0x36E280, `.rodata` 0x3986B4–0x398940); tu_00327170 (17 functions
  between SceneMugenSel.c and tu_00329680); tu_001652F0 (10) and tu_0016B1C0 (7)
  around tu_00167600.c; tu_001AD1A0 (3 functions after tu_001AABA0.c, a general
  sprite helper with 15 callers); tu_001FEBA0 (16 functions before tu_00204B00.c, 9
  under 0x400, the rest 0x4B0–0x2110); tu_00260250 (16 functions after
  tu_0025CDA0.c, 7 under 0x400, large ones up to 0x1E70); tu_00245B50 and
  tu_00248460. Chore: `staging/nonmatching/` holds empty directories (untracked) —
  the next real-build item may remove them.

- From batches 165–176 (the newest state; where an older bullet below disagrees, this
  one holds): seven new units in the build — tu_00250FD0 (25 of 30), tu_00204B00 (32
  of 34), tu_002F9D10 (29 of 31), tu_002ED2E0 (28 of 30), tu_00343F40 (24 of 24),
  tu_00342260 (14 of 15), tu_0025CDA0 (17 of 23); tu_002F3C20 and tu_002F75C0 are
  complete (21 of 21 each), tu_002EC250 is 15 of 16. Still asm there — parked:
  tu_00250FD0 0x254940 (98.0%), 0x254AB0 (97.7%), 0x252270 (94.0%), 0x254440,
  0x254090 (the HUD block D_00583100 and its state D_005833E8 behave as one object —
  a wrapper struct for both is the untried idea, `docs/notes/batch167.md`);
  tu_00204B00 0x204C50 (98.0%), 0x205150 (96.2%, item 177); tu_002F9D10 0x2FF940
  (83.1% — its packet reads look like another macro or an inline); tu_002ED2E0
  0x2EE2A0 (91.7%, item 177); tu_00342260 0x343290 (65.1%); tu_0025CDA0 0x25D030
  (95.5%, FPU colouring, needs `opt_common_subs off`), 0x25D480 (88.3%, v0 / v1
  swapped), 0x25E070 (81.2%, item 177), 0x25FFA0 (71.8%), 0x25ED70 (58.0% — MWCC
  keeps an 8-float copy loop rolled where the original unrolls it: an open miniature
  question); tu_002EC250 0x2EC600 (88.8%: every FPR right, the place of one bit-field
  extraction left; the unit's `.rodata` 0x38F4F0–0x38F510 waits for it). Untried:
  tu_0025CDA0 0x25F040 0xE70, tu_002F9D10 0x2F9D10 0xEB0, tu_002ED2E0 0x2ED2E0 0xF70
  (item 177 step 4). tu_001A1EB0's remainder class (0x1A6FD0 / 0x1A72A0 / 0x1A7580)
  is explained and open: MWCC numbers a scalar assignment's right side before the
  left side's address, the original has the address first; a 1-byte struct copy gives
  the remainder but changes the unrolled main loop; the hand-unrolled loop is the one
  form not tried (`docs/notes/batch165.md`). Leads: static same-unit callees (item
  177 step 1; five parked files say "needs a callee static" — SceneTitle 0x2A9360,
  StateShop 0x2DEA60 / 0x2DF5C0, sc_ctrl 0x18ADD0, tu_00147B30 0x14F880 — their
  callees are still asm); the `nop; nop` before `div.s` fix of batch 167 (one local
  carried through three statements) for the ItemModel / MotionManager cases
  `docs/notes/batch168.md` names; the two-definition local that reorders hoisted
  float constants (batch 165) for parked functions whose only miss is the numbering
  of FPU constants. Header candidates: `func_001057D0` (local in PartsSugo6.c,
  im_manager.c, tu_002F9D10.c), `func_0019D220` (`u8` in SceneTitle.c, `u16` in
  tu_002F9D10.c), `func_0031B090`, `func_00317C40` / `func_00317F30`, `func_001B4EF0`
  (kept local in tu_002ED2E0.c, the types differ between units). File map: the row
  `unknown_0038FA30` (`.rodata` 0x38FA30–0x398070, split off tu_002F9D10's row in
  batch 169) has no checked owners; the `.bss` row 0x5BE0E0–0x5BE120 went to
  tu_00260250 with low confidence (tu_00352680 uses it too). From-scratch candidates
  after items 178 / 180 / 182 (file map, sizes from `tools/funcasm.py`): tu_001F5F00
  (11 functions; item 182 takes it only with budget to spare), tu_001FEBA0
  (0x1FEBA0–0x204B00, 16 functions before tu_00204B00.c, 9 under 0x400, the rest
  0x4B0–0x2110), tu_00260250 (0x260250–0x268030, 16 functions after tu_0025CDA0.c, 7
  under 0x400, large ones up to 0x1E70), tu_003498E0 (3 functions after
  tu_00348540), tu_00341D40 (3 functions before tu_00342260.c), tu_0033BAB0 (5) and
  tu_0033F050 (1) around tu_0033BE60, tu_00245B50 and tu_00248460; the larger rows
  nobody opened: tu_002C2160 (59 functions), tu_001B5390 (44), tu_00329680 (33),
  tu_00315390 (33), tu_00167600 (30), tu_001AABA0 (22), tu_0033F1B0 (13). Tool
  notes: `tools/promote.py` knows only the two placeholder forms of the brief;
  `tools/commit_batch.sh` commits only the listed paths — a staging parked file
  deleted during a batch must be named in the commit (batch 171 needed a second
  commit); `tools/rodata_range.py`, `tools/funcasm.py` and `tools/users.py` can
  fail while a real-build agent's configure rewrites `asm/` (rodata_range now stops
  with a message) — retry after a minute. Chore: `staging/nonmatching/` holds
  empty directories (untracked) — the next real-build item may remove them.

- From batches 153–164: eleven new units in the build — tu_002E9440 (41 of 41), tu_00212E40
  (0x212E40–0x2167F0, 40 of 40), tu_002F5C40 (21), tu_00240CE0 (8), tu_00241190 (2),
  tu_00243DB0 (2), tu_00211C00 (8), tu_002EC250 (14 of 16), tu_002F3C20 (18 of 21),
  tu_002F75C0 (20 of 21), tu_00245B90 (24 of 25); HorseModel.c runs to 0x2F3C20 now.
  Parked and in item 165: tu_002F3C20 0x2F3C20 / 0x2F4000 (+ 0x2F4DD0), tu_001A1EB0
  0x1A6FD0 / 0x1A72A0 / 0x1A7580, tu_002EC250 0x2EC2D0 / 0x2EC600, tu_002F75C0
  0x2F8690. Parked without a lead: tu_00245B90 0x247FA0 (93.0%, a variable coalesced
  with a constant before numbering), tu_001A1EB0 0x1A1F20 (30.3% — the original uses
  no s-register), tu_0027C110's selection class (0x280520, 0x280960, 0x284FB0,
  0x285670 parked, 0x287030 asm — batch 155's ternary lead is dead; it needs a fresh
  look at the loop shape), StgAmbient 0x2210F0 (96.2%, one more run gave nothing).
  Header candidates: the battle-entry view of the officer-kind files exists in six
  copies (tu_0020ABD0.c `T20AE`, tu_002413E0.c `T241E`, tu_002F5C40.c `T2F5E`,
  tu_00240CE0.c `T240E`, tu_00241190.c `T2411E`, tu_00243DB0.c `T243DE`) with the same
  rand / chance / stop / state inlines — one header when a real-build item has spare
  budget and no harness item writes a unit of that family; a `sc_ctrl.h` (the window
  block, the command slots, `sc_unit_ok`, the message line) for sc_ctrl.c and
  tu_00245B90.c; D_00397FE0 has two views (`const` in tu_002F75C0.c, u8 in
  tu_0020ABD0.c); tu_002EC250's figure types stay local because model.h's `ModelInst2`
  lacks their members. From-scratch candidates next to finished units (file map, sizes
  from `tools/funcasm.py`): tu_0025CDA0 (0x25CDA0–0x260250, 23 functions, after
  tu_00258A10.c), tu_001F5F00 (11 functions, after tu_001F2180.c; its 0x1F6A10 0x510
  is an unchecked loop-alignment pragma candidate), tu_00343F40 (24) and tu_00342260
  (15) around RelayCamera, tu_002ED2E0 (0x2ED2E0–0x2F3750, 30 functions, between
  tu_002EC250.c and HorseModel.c; pragma candidate 0x2F1470), tu_00245B50 (2 tiny
  functions before tu_00245B90, possibly SeManager's tail) and tu_00248460
  (0x248460–0x2486C0); larger rows nobody opened: tu_002C2160 (59 functions),
  tu_001B5390 (44), tu_00329680 (33), tu_00315390 (33), tu_00167600 (30),
  tu_0033BE60 (23), tu_001AABA0 (22). Tool note: `tools/users.py` /
  `tools/funcasm.py` can fail or hang for a moment while the real-build agent runs
  configure (`asm/` is being rewritten) — retry after a minute.

- From batches 149–152: three new units in the build — tu_001A1EB0 (0x1A1EB0–0x1A7980,
  item 153 takes its large functions; parked classes: 0x1A52A0 / 0x1A6FD0 / 0x1A72A0
  keep strict memory order or GS-relative addressing where ours schedules freely — one
  look at how the source pointer is spelled may move all three; 0x1A3FA0 95.3% is a
  register-numbering pair, a declaration-permutation candidate; 0x1A4AD0 62.6%,
  timer-loop induction variables), tu_002413E0 (41 of 41) and tu_001F2180 (47 of 49;
  parked 0x1F4A20 67.1% — two values hoisted above the first loop — and 0x1F51C0
  97.1%, two s-registers swapped; `func_001F4A20` takes `u32 k` in
  `include/tu_001F2180.h` because tu_00197AB0's func_00197E20 needs it). The
  size-byte lead for tu_0027C110's 0x280960 / 0x280520 / 0x285670 is spent (batch
  152). tu_001F5F00 (0x1F5F00–0x1F6F20, 11 functions, between tu_001F2180 and
  tu_001F6F20; soft evidence that it belongs to tu_001F2180's family; its 0x1F6A10 is
  an unchecked loop-alignment pragma candidate) is a small from-scratch candidate.
  Tool chore: `tools/apply_variant.py` copies a template's head (inline helpers) into
  the file and can put externs in the middle — the next real-build item with spare
  budget may fix it. Guide chore: one line for "statement boundaries fix operand
  order" (`int now = global; dt = now - field;`, `dmg *= r` as its own statement —
  `docs/notes/batch151.md`) if batch 152 did not write it.

- From batches 145–148: tu_00332E20 is 0x332310–0x337D30 now (59 of 65 C; parked
  0x3372D0 98.1%). tu_0024EDC0 is in the build as 0x24E980–0x250FD0 (54 of 56 C;
  parked 0x24F6B0 92.6%, an FPR pair, and 0x250690 46.8% — `$v0` avoided for
  temporaries after an indirect call whose result is only tested; the matched sibling
  0x250850 uses only `$v1`: a colouring-study member, not more forms). tu_001E2F60
  0x1E73A0 parked 96.6% at its cap (untried: the zero inside the one clamp asm,
  `mtc1 zero` + `max.s` + `min.s` with an `"=f"` scratch output — three runs failed
  on string syntax only). tu_0027C110: 0x284FB0 parked 88.6% (a colour swap of
  square / size byte, the kind of 0x285670's — one study could serve the three).
  tu_001A1EB0 (staging until item 149): the tail-of-function store scheduling of
  0x1A4E30 / 0x1A4F70 / 0x1A50E0 is one class (a `lui` per word, no shared register —
  probably stores to distinct symbols / direct members; a small study with a header
  that has the game-state words as members); its five large functions (0x1A7580
  0x400, 0x1A32C0 0x410, 0x1A2830 0x420, 0x1A2C50 0x670, 0x1A1F20 0x870) are untried;
  tu_001A1CA0 (0x1A1CA0–0x1A1EB0) may be its front (soft evidence). func_002081F0 /
  func_002081D0 stay `u16` in types.h (plain `int` moved two units and two parked
  files); the guard `T_2081B0_U16` is the pattern for a shared prototype whose
  callers disagree. Untouched: Stage.c's func_003525B0 prototype conflict.
  SeManager.c's `.bss` row was cut at 0x59E9C0 (batch 147). The per-kind officer rows
  tu_00240CE0, tu_00241190, tu_00243DB0 (around tu_002413E0, callers of its helpers)
  and tu_002F5C40 are from-scratch candidates of one family; tu_00240BA0 /
  tu_00240C90 are stubs nothing calls.

- **Units in the build with untried functions** (kept current with
  `tools/funcasm.py --unit <unit>`; functions still asm / total after batch 143):
  tu_0027C110 17 / 97 (16 large of 0x400–0x1700 — items 145 / 147 take the six
  smallest; then 0x286110 0x780, 0x288190 0x810, 0x27FCE0 0x840, 0x281420 0xA60,
  0x27C110 0xAA0, 0x27EBA0 0xBE0, 0x27DF30 0xC70, 0x283830 0xD90, 0x27CBB0 0x1380,
  0x281FD0 0x1700; 0x285670 parked 76.9%), tu_001E2F60 14 / 73 (0x1E73A0 is item 145;
  0x1E4C10 0x550, 0x1E8BE0 0x5E0, 0x1E9A80 0x600, 0x1E9420 0x660 untried; 9 parked),
  tu_00332E20 7 / 56 (+ the nine functions before it, item 145; parked 0x3372D0
  98.1%, 0x3355B0 96.9%, 0x3376F0 / 0x3379F0 97.9% — one shape, a load into v0 copied
  to a0 in the `jal`'s delay slot, unique in the game —, 0x335220, 0x335830),
  tu_00147B30 7 / 65 (0x148F30 0x650, 0x14DDB0 0x5E0, 0x14EAC0 0x9D0, 0x149B00
  0x3C60; parked 0x147B90, 0x14DBB0 81.2%, 0x14F880 81.2% — make func_0014F720 static
  first), tu_0023C8C0 5 / 23 (item 149; 0x23FD00 parked 99.0%, 0x23C9A0 0xD00,
  0x23D6A0), tu_0020ABD0 5 / 57, tu_002BBF00 4 / 24 (0x2BC070 0xA50, 0x2BE460 0x960,
  0x2BEE40 0x880 untried), tu_00197AB0 4 / 43 (parked), tu_001DEA00 1 / 80 (0x1DF190
  parked 88.6%), tu_00161620 1 / 22 (0x161920 0x600). The small functions of the open
  units are used up; the harness lane opens new units now (items 146, 148, 150), then:
  tu_001F2180 (49 functions, 0x3D80, one large 0x1F2780 0x520; `.rodata`
  0x37B350–0x37B400), tu_002E9440 (41 functions, 0x2910), tu_00212E40 (39 functions,
  0x38A0), tu_0024A2C0 (7 functions, after tu_002488C0; its func_0024A440 reads that
  unit's D_0059AB28), tu_001DE8B0 (4 shared helpers before tu_001DEA00 — a unit of
  its own, batch 144) and tu_001DD9B0 (4), and the units of the bullet "A from-scratch
  unit followed by its promotion" below — check a row of small neighbouring rows for
  one source file first (batch 128). A from-scratch item takes every function of the
  unit under 0x400 (batches 140, 142, 144: 71, 38 and 77 functions each in one batch).
- From batches 141–144: the guard / end two-spelling loop (batch 141, guide §6)
  matched four functions of tu_001E2F60 — a lead for parked functions whose loop test
  differs. Parked: tu_001E2F60 0x1E3290 (94.7%) and 0x1E7040 (84.7%, registers of two
  loop counters — the swap class of 0x14DBB0; a study candidate with 0x14F880).
  Header candidates: `func_0016F6D0` (tu_0016E9E0's own Mat type); `func_002210F0`
  (Stage.c `(int, int)`, tu_001E2F60.c `(int, u8)` — different code at the call site,
  wait for StgAmbient). Chore: `staging/nonmatching/` holds empty directories
  (untracked) — the next real-build item may remove them.
- From batches 137–140: the pragma sweep (batch 138) matched 6 parked functions; 104
  of 122 did not move by 2 points. `tools/pragma_variants.py` runs it for one function
  — every newly parked function gets one run. Not done: the sweep's many-file mode as
  a tool (`scratch_sweep/sweep.py` is git-ignored, described in
  `docs/notes/batch138.md`). `#pragma scheduling` does not exist (`schedule` does).
  Leads: tu_00236970 0x2374F0 98.0% with opt_optimizecontrolflow off, tu_00151020
  0x152B30 97.4% with opt_arithtransformation off; the best NOT A MATCH results —
  Field 0x18D8E0 99.3%, ScenePreBattle 0x2D0970 98.2%, tu_0020ABD0 0x20F690 97.1%;
  a miniature study of what the matching pragmas stand for (smallest samples 0x1F6F20,
  0x30AFA0). The u8 / int inline-parameter pair of 0x285C70 keeps an address the
  original computes twice — scan parked headers for "recompute" / "CSE". Chores:
  parked headers whose score differs from today's compile (list in
  `docs/notes/batch138.md`), a fixed `Context:` line for parked files that need a
  static callee above; `tools/rodata_range.py` runs on over extern tables that follow
  a unit's own (0x38C430 here); header candidates local in src/tu_0027C110.c
  (`docs/notes/batch139.md` "For the next review").
- From batches 133–135: parked — tu_001E2F60 0x1E44D0 (88.0%, a loop counter against
  its IV), 0x1E8020 (99.4%), 0x1E5D60 (88.9%); leads are in item 141. Idioms worth a
  scan of the parked files: a cast `(f32)(a * call())` stops the compiler from fusing
  a multiply and a subtract into `adda.s` / `msub.s` (batch 135; try it where the only
  difference is `adda.s/msub.s` against `mul.s` + `sub.s`); a float variable of
  another branch reused for the web that must be numbered last (0x20F2E0 — maybe
  tu_0020ABD0's parked 0x20F690). Chore: `staging/nonmatching/` holds two empty
  directories (untracked) — the next real-build item may remove them.
- From batches 129–136: parked — tu_00197AB0 (batch 134, in `staging/nonmatching/`
  until item 133) 0x197C10 (97.5%, a branch delay slot; 0x198C20 matches only with it
  as static C above), 0x199120 (98.5%, load order), 0x199510 (55.6%, operand order);
  tu_00147B30 (batch 136) 0x14DBB0 (78.6%: one more sign extension of `b1`) and
  0x147B90 (45.1%: 0x14DBB0's loop as an inline with constant arguments — solve
  0x14DBB0 first). Levers found: an optimizer pragma around one function, a `.rodata`
  table declared `const` (both in item 138's study), a sparse switch that becomes a
  jump table only when its empty cases are listed, `volatile` reads for per-arm
  reloads (0x25C020's plain spelling is not found — a miniature question). Header
  candidates: `func_0030C330` (tu_002BBF00.c and ScenePreBattle.c), `D_0036DFA0`
  (tu_00300360.c and tu_00196E60.c), Stage.c's type conflicts with tu_00196E60
  (`docs/notes/batch131.md`), `func_0025C9D0` (`int k` in tu_00151020.c, `u8 k` in the
  definition). Look in ScenePreBattle.c for siblings of tu_002BBF00's three untried
  large functions (0x2BD0F0 was related to func_002D4CE0 but not a copy).
- From batches 125–130: parked — tu_0020ABD0 0x20B750 (78.3%: a global loaded before
  an inline LCG), 0x20D840 (88.2%), 0x20F690 (94.2%), 0x210120 (85.9%); tu_001E2F60
  (batch 130, in `staging/nonmatching/` until item 129) 0x1E39D0 (99.1%, argument
  order), 0x1E4730 (95.1%, scheduling), 0x1E6640 (89.9%; 0x1E6A60 matches only with
  its C above it), 0x1E4150 (85.4%), 0x1E4370 (70.8%, drafted only). A declaration
  permutation run is the best first try for a register-only difference (batch 126:
  5 of 15 fixes). Header candidates: `func_0025CD50` (SecretsScene.c and
  tu_00161620.c declare it; a `tu_00258A10.h`), `func_0016B260` (three units), the two
  views of the camera record (types.h `Rec0F0` / `Rec240` against tu_00161620's
  `T161Rec` / `T161Cam`; StateBattle.c casts at its calls), Chara 0x176 (u16, read
  through `T258_F176`), the `mode_req` inline's fourth copy (`t23_mode_req`), a header
  for tu_0020ABD0; type conflicts left in place: `func_0020FBB0`, `func_001FC110`
  (void in StgTexture.c, int in tu_0020ABD0.c and tu_001F6F20.c), `func_0018C740`,
  `func_002F3990` (u8 in HorseModel.c, int in tu_001E2F60's staging file). Open: the
  owner of D_003690F0 (`.data` 0x3690F0–0x369110, read by StateConfig and PartsSugo6).
  Chore: `tools/check_parked.sh` reads the first number of a header that says
  "75.5% -> 94.2%".
- From batches 121–124: parked — tu_001F6F20 0x1F6F20 (99.0%, one `addu` operand order,
  9 runs) and 0x1F8580 (95.2%: the original reloads x and z after the `> 0` tests);
  the pair study's lever did not move tu_00300360 0x301530 (48 forms) or tu_00236970
  0x236C40 (24 forms) — both wait for a study of the FP side / compiler IVs. New
  levers worth one `//%%perm` run on parked functions whose only difference is spill
  offsets or which locals spill: spill homes and slots are laid out in declaration
  order (batch 122), a copy through an inline against a declared block local (batch
  123, 0x1F7160). Header candidates: `mode_req` / `mode_step` have a third copy
  (tu_001DDC50's `tdc_mode_req` / `tdc_mode_step`) — one inline in types.h;
  `func_0018C890` (tu_0018C480.c) is declared locally in two units with two types;
  tu_002488C0's conflicts with effect.c (`int side` against `u8 k` for func_00249D30 /
  D60 / E00, `Fx59AB28` against `T24Rec`, func_001CEFA0 missing from effect.h,
  func_0016B230 in three units; effect.c's comment on func_0016B230 names the wrong
  unit). Chores: `config/file_map.csv` line 813 (SeManager.c's `.bss` row
  0x59AA90–0x5A1C04) covers tu_002488C0's D_0059AB28 — split it when the map is next
  corrected; `rodata_range.py` words an extern that has an `INCLUDE_RODATA` line both
  as "keep it an extern" and "ok".
- From batches 117–120: parked — tu_002BBF00 0x2C04C0 (98.9% after its 12-run cap; two
  forms, each one difference short: a loop counter's second web, or a goto loop's
  closing test inverted in a middle else-if arm — `docs/notes/batch117.md`);
  tu_00300360 0x301530 (92.0%, FPR numbering; lead in `docs/notes/batch120.md`, item
  121 step 4) and 0x30AFA0 (97.0%, 3 more runs changed nothing); tu_001D5740 0x1D5740
  (95.7%) / 0x1D5B10 (83.3% best form). The pair study (batch 120) gave a rule — a
  value still over the degree limit when the allocator reaches it is coloured first;
  a local escapes when the loop counters and short temps are numbered before it — and
  one match; its lever is worth one `--variants` run (declaration orders that include
  the loop counters) on any parked function whose original gives a parameter the
  lowest s-register. Not reached by it: large groups with spills (ScenePreBattle
  0x2D0970, tu_00236970 0x2374F0 — the spill choice, a possible next study), the
  parameter's spill slot (tu_00257480 0x257A50, ObjAction 0x2B9B40 — a slot-order
  question), operand order (tu_00300360 0x309C20 / 0x30A990, RelayCamera). Scan list
  of 16 register-only parked functions: `docs/notes/batch120.md` "Scan". Leads from
  batch 119: a callee prototype that is too wide (`int` for a byte the callee masks)
  costs a saved register in the caller — scan asm callees that pass an argument
  register unmasked to a masking callee; the materialised `||` (an assignment, then
  `if (!v) v = …`) for parked functions with `xori; sltiu; bnez` where ours has `beq`.
  Header candidates: `D_0039C4A4` (MotionManager.c and tu_00300360.c), `T301_MICRO20`
  as a vu0.h macro when a second unit needs it, `func_002CEE80` into
  ScenePreBattle.h when 0x2C04C0 matches, `D_004FC4AC` once `Obj4F5940` has a type.
- From batches 113–116: parked — StatePostBattle 0x22DAF0 (74.4% after 7 runs: the
  original computes the seen-bit address and mask a second time for the store, and
  reloads a value after a struct copy; when it is promoted `D_004E584B`, `D_005EC594` /
  `596` / `598` / `59C` move to types.h and `func_0031FE60(int)` to saveload.h);
  tu_00236970 0x238A50 (91.4% after its cap), 0x2374F0 (96.9%), 0x2391A0 (97.1%);
  ScenePreBattle 0x2D0970 (89.1%, 3 more runs changed nothing) — the last three are
  members of the pair study (item 120); tu_00300360 0x309C20 / 0x30A990 / 0x30AFA0
  (99.0 / 98.6 / 97.0%); tu_001D5740 0x1D5740 (95.7%, the last two stores of each
  branch in the wrong order) and 0x1D5B10 (77.8%, a table address built in another
  order). Stage 0x195130 / 0x1954B0 match only standalone; in the unit they need
  func_00194F50 (parked 87.3%) as C above them — retry all three together when someone
  has an idea for 0x194F50. Idioms worth a scan of parked headers: a `volatile` local
  where the original reloads a stack variable whose address was passed out (batch 115
  fixed a sibling at once: grep "reload"); the `||` chain of early returns (`beqz at;
  nop; b epilogue` in the middle) and a load written before a return test that fills
  its delay slot (batch 116); a header prototype with `int` where the callee takes a
  pointer keeps the cast argument in a saved register (batch 114: effect.h, fixed in
  batch 115) — the argument-load study below has one more known case now.
  tu_001DD9B0 (4 functions) after tu_001DB650 and tu_001D5280 (2 functions) before
  tu_001D5740 are small asm neighbours of the two new units — candidates for a
  harness group together.
- From batches 109–112: parked — tu_00236970 0x2391A0 (97.1%, a swapped register pair:
  a load pair around a store to the same object, both values feed the next compare),
  0x238A50 (86.5%, item 115 gives it 3 runs); SceneCharaSel 0x2AC6E0 (68.5% after 3
  runs: its first loop is a register-allocation problem; the unit's `.rodata` range
  starts at 0x38D8F0 now); tu_001DB650 0x1DBC10 (97.4%, scheduling of the /44 magic
  constant and one nop) and 0x1DD0D0 (82.9%: parameters get the low registers,
  accumulators the high ones — batch 96's open case, a clean small sample). **Study
  candidate** with 3+ members now: "swapped pair / parameters coloured first"
  (0x1DD0D0, 0x2391A0, ObjAction 0x2B9B40, the RelayCamera pair below). tu_002BBF00
  0x2C04C0 (0x10B0) is not a twin of ScenePreBattle 0x2D3850 (item 117 has it as a
  template). tu_001DD9B0 (0x1DD9B0–0x1DDC50, 4 functions, called only from tu_001C3350)
  may be the rest of tu_001DB650's file — no hard evidence; test it when the unit is
  in the build. Idioms worth a scan of the parked files: a stray `nop` before a loop
  or after a `b` is an inline helper of the original (batch 112: a do-while count with
  `i = n = 0`; `if (f) return MIN(..); return 7;`); an extern `.rodata` table declared
  `const` is loaded once before a loop (batch 111: 57% → 82% on 0x238A50); an enum
  loop written `k <= 10` gives `slti at` (batch 109). D_0039C288 (`.sdata`,
  `{NULL, func_00308700}`) sits in tu_002F9D10's file-map row but belongs to
  tu_00300360 (also read by tu_0024EDC0 0x2500A0). Chore: `staging/nonmatching/`
  holds empty or old directories (`tu_00302200`, `StgAmbient`, `font`, `tu_0021DBE0`) —
  the next real-build item may look and remove what is empty or already in
  `nonmatching/`.
- From batches 105–108: the unit **tu_00300360**'s front still has 23 functions nobody
  tried (0x3003E0–0x301FC0: 0x3003E0 0x100, 0x300590 0x150, 0x3006E0 0x1C0, 0x3008A0
  0xE0, 0x300980 0x1C0, 0x300B80 0x100, 0x300C80 0x60, 0x300CE0 0x50, 0x300D30 0x120,
  0x300E50 0x130, 0x300F80 0x460, 0x3013E0 0x130, 0x301510 0x20, 0x301530 0x230,
  0x301760 0xB0, 0x301810 0x220, 0x301B80 0xC0, 0x301C40 0x140, 0x301D80 0xD0, 0x301E50
  0x50, 0x301EA0 0x60, 0x301F00 0xC0, 0x301FC0 0x240) — a harness group after items
  110 / 112; parked there: 0x3037D0 (98.2%), 0x306150 (94.3%, one extra copy of the
  size parameter). The boundary evidence that found this file (static callee needed,
  `.bss` / `.sbss` in reverse text order across file-map units, a table mixing units)
  is a cheap scan for other wrongly split files: the group around tu_0025A2A0
  (0x258A10–0x25CDA0, below) is the next candidate. Matrix study (batch 108): the
  grouped **vector** copy of StgAmbient 0x21EB30 and tu_00221B50 0x221C40 has a
  candidate form that is not proven (`docs/notes/batch108.md` "Not solved") — a short
  follow-up; tu_0034B300 0x34B680 has the matrix shape B (unit not open). The alignment
  rule (objects of 16+ bytes count as 16-aligned; a 4-aligned array member at offset
  16 / 32 / 48 is copied word by word) may explain parked functions with an unexpected
  `lwc1/swc1` row copy or `lq/sq`. tu_00236970: parked 0x2384D0 (97.1%); three
  prototypes wait for a header (`docs/notes/batch107.md`). `nonmatching/Stage/
  func_00195130.c` and `func_001954B0.c` show MATCH standalone but 87.3% in their
  headers — one look in the unit.
- From batches 101–104 (the temps study and what the real build left): batch 102's
  results for the register-only parked list of the bullet "From batches 93–96" below —
  sc_ctrl 0x18B130 needs its callees func_0018ADD0 / 0x18AAF0 / 0x18AC90 as static C
  above it first (0x18AAF0 is itself parked on the reread of `D_004E2F70`); StateShop
  0x2E3720 is not a register problem (the original reaches n628 through its own symbol
  D_005C5A58 — externs / data labels); RelayCamera 0x343710 / 0x343800: the `or` operand
  order is tied to the sums' colouring, lead = rule C's exception (a two-definition
  operand goes first); tu_00332E20 0x335220 is explained (the call result is numbered at
  its definition) but the code order cannot change; Bullet 0x1B4B70 / StgTexture
  0x1FCB90 did not move in 30 miniature forms each; scan leads not tried: tu_00151020
  0x152B30 (5 bad), StatePreBattle 0x231C50 (10 bad). Parked in tu_00236970 by batch
  103: 0x236970 (96.9%, the entry test reads a0, ours the s0 copy), 0x236C40 (92.3%, two
  strength-reduced IVs in swapped s-registers), 0x2374F0 (91.6%, s0 / s1 of dir / goal),
  0x238780 (70.1%). ScenePreBattle 0x2D0970 (89.1%, item 107 gives it 3 runs). The
  spill slot of a **parameter** is still open (ObjAction 0x2B9B40 89.7%, tu_00257480
  0x257A50 99.4%): the merge form of batch 98 works for a local (StgTexture 0x1FDAA0
  matched) but a parameter has one definition only. tu_00302200 0x3037D0 (98.2%: MWCC
  does not fold the frame offset into a stack-array read inside a vu0 `"r"` operand) —
  a small `tools/od.sh` question. Lead from 0x2374F0: the holes in the original's stack
  frame give the locals' real sizes (`int k[2]`, `u16 c[2]`) — try it on parked
  functions whose frame offsets are off by 4 or 8. One look: `tools/check_parked.sh`
  reports `nonmatching/Stage/func_00195130.c` and `func_001954B0.c` as MATCH standalone
  (they probably only match outside the unit — a linkage / unit-context question).
  Header candidates: ObjAction.c's `ActSlot`, `act_on` and its record for
  `include/ObjAction.h` (tu_00302200 copies them); `T302Hdr` is types.h's `Rec2081F0`;
  `D_00398E00` (floor prices, now in types.h) has no confirmed owner.
- From batches 97–100: MiniMap 0x21CC70 is parked at 95.7% since batch 97 (five same-unit
  callees made static closed the `v0` gap); its last 10 bad need func_0021A820 /
  func_0021ABF0 as static C above it (both parked on one FPU-colouring block), the other
  42 are the two MN_ARROW heads (index / base schedule, 8 spellings tried). The rule
  behind it — a temp stays out of `v0` when a static callee defined above never writes
  `v0` — is in guide §6 "Batch 97": check the same-unit callees' linkage in other parked
  functions with a "shifted by one register" diff. tu_00257480 0x257A50 (0xB20, 99.4%:
  only the 16-byte stack slot of parameter pb; `docs/notes/batch98.md`). tu_0021DBE0
  0x21DBE0 (97.6%) is still open after batch 97. tu_00258A10 and tu_00258DC0 belong to
  the group around tu_0025A2A0 (they share its `.bss` D_005A4FF0 / D_005BD9C0 with
  tu_00259330, tu_002595C0, tu_00259B30, tu_0025A0E0 — probably one file
  0x258A10–0x25CDA0, 80+ functions; a from-scratch candidate once its boundary is
  checked). The file map's `.data` row of tu_00257480 (0x36C6C0–0x36C708) reaches into
  tu_0025A2A0's data.
- Next study after item 102 (written out in the queue of the checkpoint after batch 96,
  `git show 4c47656:docs/queue.md`, item 102): **header prototypes and the order of a
  caller's argument loads** — batch 87's rule (the prototype a caller sees decides the
  order of its argument loads; an `(int)` cast of a pointer argument is evaluated
  first; a `u8` parameter moves a pass-through byte), batch 93's (an asm callee can take
  more arguments than its C callers pass); one known member (SceneCharaSel 0x2AF680),
  so scan for members first.
- At most two promotions per real-build batch.
- From batches 93–96: MiniMap 0x218550 (0x6C0, VU0, parked 60.9% — leads in its parked
  file: int return of func_00191070, a helper that takes the map pointer for the draw,
  the level byte in a form MWCC does not CSE) and 0x21CC70 (0xDE0, parked 60.2%, queue
  item 97 takes one look); StateShop 0x2E3720 (88.4%: batch 96's rule does not reach it —
  its swap is in hoisted compiler values of one loop preheader; idea: write the preheader
  values as source variables in the original's order); cmnparts 0x1AF990 (83.2% with
  batch 96's fix file; untried: make the code's web later so fn stays one web); the
  register-only parked functions batch 96 listed and item 97 does not take (StgTexture
  0x1FCB90, tu_00151020 0x152B30, Bullet 0x1B4B70, ModelSugo6 0x2E64B0, sc_ctrl
  0x18B130, StatePreBattle 0x233120 — temps, batch 84's recipe rather than batch 96's);
  header candidates: `D_004E3070` (MiniMap.c local extern, cmnparts' CpTex member),
  `SHOP_INFO2B` / `ShopGsOff` (StateShop.c only).
- Study candidate: **"shifted by one register" — MWCC skips `v0` as a temporary after a
  call** (MiniMap 0x21CC70, `docs/notes/batch95.md`); look for the same gap in other
  parked large functions first (`tools/scan_parked.py`), a study only with 3+ members.
- From batches 89–92: MiniMap 0x2191D0 (parked 93.6%: the order of one scissor word's
  terms; the volatile pins of 0x219F60 may stand for a spelling not yet found);
  `D_005C5418` is declared locally in StatePreBattle.c and StatePostBattle.c (a header
  candidate); the file map's `.data` row of ItemModel should end at 0x36C630 (D_0036C630
  is read only by tu_001B2E80) — correct it when that data moves into C; Field 0x18E410
  (parked 95.3%, prologue scheduling only) and StateShop 0x2DEA60 (parked 92.8%, a `b`
  with a filled delay slot + colouring); units not yet in C that keep a loop guard are
  listed in `docs/notes/batch90.md` (0x30BFF0 of tu_0030BFF0 is matched there in a
  minimal file).
- A from-scratch unit followed by its promotion in the next real-build batch is the
  best-paying pattern (batches 78 → 81, 82 → 83, 86 → 87: 55 functions, each promoted
  without a code change). Every named unit is open now; the next ones are unnamed
  `tu_*` units — prefer units next to a finished one (same family, shared types).
  Unopened units next to a C unit, 6+ functions (2026-12-06): tu_001DB650 (31 functions,
  0x2360, after StateBattle) and tu_001D5740 (20, 0x2D30, before it); tu_002488C0 (20,
  0x1A00, after sc_sysmsg); tu_00143B80 (14, 0x7C0, before font); tu_0029D080 (13, 0xA50,
  PartsSugo6 / SceneTitle); tu_00221B50 (12, 0x1720, before im_main; has the matrix
  template trap 0x221C40); tu_0015FFD0 (11, 0x1140, StateInitialize); tu_002EC250 (16,
  0x990, after FlagModel); tu_00342260 (15, 0x14B0) / tu_00343F40 (24, 0x2B90) around
  RelayCamera; tu_002DC670 (8, 0xD20, before StateShop); tu_002AF810 (7, 0xBB0,
  SceneCharaSel / SceneStageSel); the tiny tu_00217CC0 / tu_00217F50 (2 + 2 functions)
  before MiniMap.
- MiniMap's remainder (20 of 25 are C after batch 95): 0x21A820 (parked 97.5%) and its
  sibling 0x21ABF0 (0x410) share one FPU-colouring block — solve it once for both;
  0x2191D0, 0x218550 and 0x21CC70 are parked (above).
- StgAmbient's remainder (0x21FE00 matches since batch 93): 0x21EB30 (0xA20, the matrix-template trap);
  parked 0x21F9B0 (99.6%, one `mtc1` before a store instead of after), 0x2210F0 (96.2%,
  the filled `b` delay slot). 0x220860 matches since batch 91.
- Large functions of open units, as templates (good real-build filler): StatePostBattle
  0x22DAF0 (0x1AD0, the update, three jump tables — last); SceneCharaSel 0x2A9410
  (0x8A0, FPU); ScenePreBattle 0x2CDBF0, 0x2D0070, 0x2D0970, then the very large ones
  (`docs/notes/batch67.md`); tu_00147B30 0x14EAC0 (0x9D0, VU0 / FPU, has the vector
  template copy).
- VU0 functions beyond items 89 / 93 (ordinary large-function work since batch 80):
  SceneStageSel 0x2B1D00 (0x1290) / 0x2B2F90 (0x14D0) (both call func_002A76E0),
  ScenePreBattle 0x2D5580, SceneTitle's group starting with 0x2A7270 (0x29DE40,
  0x29E680, 0x29ECB0, 0x29F470, 0x2A11B0, 0x2A1970), MotionManager's 11 large ones.
- The colouring rule of batch 84, parked functions its notes name as the same class and
  nobody tried: Bullet 0x1B4B70, Stage 0x1941E0, StateConfig 0x1EB700 (stores with
  swapped base registers), StgTexture 0x1FE330 (FPU `min.s`), tu_00332E20 0x335830 (FPU
  `msub`). A retry needs a test first that shows the rule on that function.
- Parked, open subclasses (do not retry without a new idea): the value to rank first
  feeds the block's own branch (StatePreBattle 0x233120 — batch 87's `bne` operand /
  evaluation-order result in guide §6 "Batch 87" is an untried idea for it); a constant
  assignment in the switch block (StateTreasures 0x1EED10, 99.5%); a preset flag
  (StgTexture 0x1FCB90); StateShop 0x2E3720 (88.4%, a cyclic shift of five t-registers
  in a loop preheader) / 0x2DF380 (69.9%) / 0x2DF5C0 (76.4% with func_002DEA30 static) /
  0x2E18F0 (91.4%); SceneCharaSel 0x2AABA0 (97.7%: the original keeps the u16 index in
  an s-register and recomputes the table slot after a call) / 0x2AD970 (load after a
  branch); ScenePreBattle 0x2D9EA0 / 0x2CF4C0 / 0x2D1A40 (register pressure
  across the block); StatePostBattle 0x22BD20 (CSE of a duplicated division);
  tu_001E2F60 0x1E3580; RelayCamera 0x343710 / 0x343800, ModelSugo6 0x2E64B0, Field
  0x18D840; Stage 0x191570; SceneStageSel 0x2B5960 (63.8%, structure).
- cmnparts: 0x1AFF60 reaches 97.5% when func_001AF990's float parameters sit between its
  ints (batch 79; not applied because func_001AF990 is asm, parked 67.6%). When
  func_001AF990 is matched, use that parameter order there and in both callers.
- `= {0}` clear loop (batch 80; PartsSugo6 0x29B0B0 matched with it in batch 83): the
  same loop is in PartsSugo6 0x29967C and tu_00332E20 0x33603C.
- Template double copy, more members (`docs/notes/batch68.md`, `batch69.md`): the matrix
  shape — ScenePreBattle 0x2D48F0 (72.7%, third copy open), 0x2D3850, tu_002BBF00
  0x2C04C0, StgAmbient 0x21EB30 — a small second study; five hits in asm-only units
  (tu_00208EC0 0x2096E0, tu_00221B50 0x221C40, tu_00257480 0x257650, tu_0034B300
  0x34B680, tu_00352ED0 0x353990).
- SceneMugenSel is complete; optional: "%4d" / "%2d" (0x398E18 / 0x398E20) from C with
  the range 0x398E18–0x398E70 (`docs/notes/batch71.md`).
- Older units: PartsSugo6's remaining 21 (`docs/notes/batch55.md`), cmnparts' remainder,
  ModelSugo6's last 4, effect's remainder, sc_ctrl's last 32 (incl. 0x1851C0),
  tu_002BBF00's 0x2BCC40 / 0x2BD0F0 / 0x2C1570, Field, StgTexture 8, tu_00332E20,
  SceneTitle's LZ family / 0x2A9360.
- More study candidates for a harness-only slot: the matrix triple copy; "argument left
  in a register" prototypes in older units (batch 71 found sc_ctrl's `func_00183090`
  declared with one parameter instead of two); the reread of `D_004E2F70` (a `GameState`
  member at 0x44C0 — sc_ctrl 0x18AAF0 is parked on it); functions that should be
  `static` (batches 81 and 83: three callers matched only once their same-unit callee
  was static C — scan the C units for global functions with no caller outside the unit
  and no address in a table, and check their parked callers); `lui; sw; mtc1` vs
  `lui; mtc1; sw` (StgAmbient 0x21F9B0, if a second function shows it).
- Small chores: the file map's `.bss` boundary SceneTitle / SceneCharaSel is wrong by
  0xF8 (the work block starts at 0x5C1B00, batch 70) — correct `config/file_map.csv`
  when one of the two units next defines data; rewrite each parked file's score line
  from `tools/check_parked.sh` (several headers differ from the measured score, batches
  79 and 84); `tools/local_protos.py` for the next header clean-up (e.g. `func_001B4EF0`
  declared in five C files with five types; the inlines `mode_req` / `mode_step` /
  `spo_dd` exist in StateBattle, StatePreBattle, StatePostBattle, StateTreasures and
  Field — one copy in types.h; the table externs Field.c and MiniMap.c share); other
  units' views of MiniMap's work block (sc_ctrl ScMap / ScMapBuf, ScenePreBattle
  PbRec290, StatePreBattle SpbPlF) could share `MnMap` through MiniMap.h; StateConfig's
  `D_00582990` is probably StateTreasures' `TrList` shape; `ShopBits` in types.h carries
  StateShop's name (cosmetic).
