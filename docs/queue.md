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

Last checkpoint: after batch 223 (2026-12-16; own verify PASS at 61.924%, 3715
functions, 127 C units; batches 217–224 are in `git log`). **Stopped there — the
sitting's 8 batches (two rounds, as the user asked) are done, nothing is running,
nothing waits in staging.** The standing interval is 4 batches. First when the user
says "continue": launch 225 (real build), 226 and 228 (harness, different staging
files) together; 230 when 226 or 228 has reported, 232 (a study) when the other has;
run the first checkpoint's own `tools/verify.sh` as soon as 225 has reported (no
real-build agent runs then), then launch 227 (needs 225, 226 and 228); the
checkpoint's report when four batches have reported; 229 when 227 and 230 have
reported; 231 after 229 (needs 232). A from-scratch report always ends
`NEEDS FABLE: yes — boundary`: write the decision under the promotion item
(`--only docs/queue.md` commit) before launching it. If the user names a number of
rounds or batches for the sitting, write it here at the start (8 batches = 225–232;
12 batches = write two more pairs from the backlog as the harness reports come in,
`docs/playbook.md` §3).
**This sitting (2026-12-17, a new chat): the user asked for 2 checkpoint intervals = 8
batches (225–232), then a full wrap-up ("after that, just wrap up, I'll continue in the
new chat later"). Launch nothing after 232; stop by yourself with the full handoff.**
First checkpoint of this sitting: done 2026-12-17 after 225 / 226 / 228 / 232 (own verify
PASS at 62.306% after 225); 227 and 230 were running then.
Next free batch number: **233**.

---

## Real-build lane

### [x] 225 | real build | the open units' leftovers: leads with a written idea, the untried functions under 0x900 (needs no staging file)

The harness lane writes `staging/tu_0026A1B0.c` (226), `staging/tu_00289490.c` /
`staging/tu_00289F90.c` (228), later `staging/tu_00277F50.c` /
`staging/tu_00352ED0.c` (230), and a study (232) reads parked files under
`nonmatching/` — do not edit the parked files it names (tu_00348540 func_00348540,
tu_00268030 func_00268A00, tu_0033BE60 func_0033D680, tu_00327170 func_00327EA0,
tu_001BF8E0 func_001BFC90, tu_001A1EB0 func_001A3FA0, tu_0016E9E0 func_0016ED30,
tu_0027B5C0 func_0027BC30, tu_00167600 func_00168AD0, tu_001E2F60 func_001E44D0 /
func_001E7040, tu_00147B30 func_0014DBB0). Batch 228 reads `src/tu_0027C110.c`,
batch 230 reads `src/tu_00278E50.c` and `src/tu_0034D1E0.c` — **do not work in
tu_0027C110, tu_00278E50 or tu_0034D1E0** in this item. If you change a prototype
in a shared header, say so in your notes.

A count after batch 223 (`tools/untried.py`): 99 asm functions inside the C units
have no parked file (293,712 bytes; 4 under 0x400, 50 under 0x900); 201 are parked
(194,496 bytes). This item takes the small and middle ones, directly in the build.
**For each unit first** grep `docs/notes/` and the unit's source for the function
names (a function a note calls hand-written asm or already tried under another name
is skipped with one line and a header-only parked file). Every function that stays
asm gets its file in `nonmatching/<unit>/`. Cap 6 runs per function.

1. Leads with a written idea, at most three runs each: Field func_0018E700 (91.7%,
   the two ideas of its parked header); effect func_001D1740 (96.6%, only the last
   loop — ours strength-reduces `&D_0057E7D0[i]`: one `tools/pragma_variants.py`
   run, then the forms of its header and batch 223's lesson, a loop value written
   `i * step` against a pointer of our own); and batch 223's other lesson — an
   extern `.rodata` table declared **const** lets MWCC hoist its loads out of a
   loop with calls (func_0034FF80, 62% → 77%): grep the parked headers for a table
   load that ours keeps inside a loop (or hoists where the original does not) and
   try the `const` / non-`const` view on up to four of them.
2. The four untried functions under 0x400: effect 0x1D1480 0x2C0 FPU, 0x1CAC20
   0x310 FPU, 0x1C99C0 0x370 VU0; SceneTitle 0x2A7270 0x2E0 VU0 FPU.
3. The untried functions of 0x400–0x900, unit by unit, as templates
   (`tools/gen_variants.py`, `//%%perm` parts; a twin search in `src/` first), as
   far as the budget goes — say in your notes where you stopped:
   - sc_ctrl's 8 (its types are fresh from batch 221, `docs/notes/batch221.md`):
     0x186470 0x410, 0x188EC0 0x430 FPU, 0x188A20 0x440 FPU, 0x182BE0 0x4B0,
     0x18A5A0 0x550, 0x183F40 0x810, 0x1851C0 0x8C0 FPU, 0x18B1B0 0x8E0 FPU (the
     switch rule of batch 221: a compare chain is the case labels in exact reverse
     source order, also inside a group of labels).
   - PartsSugo6's 15 (`docs/notes/batch55.md`; the ones without VU0 first):
     0x299BF0 0x470, 0x2922D0 0x4B0, 0x297CC0 0x510, 0x298590 0x690, 0x29A830
     0x880, 0x290F20 0x410 FPU, 0x291D20 0x5B0 FPU, 0x295CA0 0x5F0 FPU, 0x2970C0
     0x750 FPU, 0x29B250 0x7C0 FPU, 0x29C7A0 0x8E0 FPU, 0x299220 0x430 VU0,
     0x2916A0 0x4B0 VU0, 0x299650 0x5A0 VU0, 0x2933F0 0x6C0 VU0.
   - effect 0x1CDD10 0x4F0, 0x1D0F10 0x570 VU0; MotionManager 0x177CB0 0x590 FPU,
     0x172DD0 0x5B0 FPU, 0x178440 0x660 FPU, 0x172790 0x540 VU0, 0x173380 0x890
     VU0; ModelSugo6 0x2E6990 0x510 VU0; MiniMap 0x21ABF0 0x410 (the sibling of the
     parked func_0021A820, 97.5% on one FPU-colouring block — write it from that
     file; park it at once if it stops at the same block).
4. Small data step (batch 223's note): tu_003498E0 is complete and its four
   `.rodata` items 0x3996B0–0x399710 have only C users — define them in C if
   `tools/rodata_range.py tu_003498E0` gives the range (the units.csv row change
   with the sha1 gate; back to externs if it does not build).

Notes → `docs/notes/batch225.md` (the skip list with reasons; what is left per
unit).
Commit: `tools/commit_batch.sh build 225 "<what>"` — commit after each unit.

### [x] 227 | real build | promote the units of batches 226 and 228 (tu_0026A1B0; tu_00289490, tu_00289F90)

Needs: 225, 226 and 228 ticked.

1. Promote the staging files batches 226 and 228 wrote (`staging/tu_0026A1B0.c`;
   `staging/tu_00289490.c`, `staging/tu_00289F90.c` and, if it exists,
   `staging/tu_002889A0.c` — or the files their notes name) with
   `tools/promote.py` (guide §2), following `docs/notes/batch226.md` /
   `docs/notes/batch228.md` (promotion lists, "Unit boundary") and the main
   session's decisions under this item; without them each unit is its file-map
   row, a unit of its own. A join of rows (the two rows of 228 as one file, the
   small rows as tu_0027C110.c's tail) is made alone first (the row change: sha1
   OK, the same progress number), then the C; the sha1 gate is the judge, fall
   back to the file map's rows. Data ranges only where `tools/rodata_range.py
   <unit>` says every user is C; `.bss` stays extern; `staging/nonmatching/<Unit>/`
   moves to `nonmatching/`; idioms into guide §6; `tools/static_scan.py` /
   `tools/make_static.py` for each new unit; after a join `tools/check_parked.sh`
   for the joined unit's parked files. More than two promotions in one batch is
   allowed here only because 228's files are small (accessors); commit after each.
   **Decision (main session), batch 228:** it wrote six files, one per file-map row —
   `staging/tu_002889A0.c`, `tu_00288B80.c`, `tu_00288D20.c`, `tu_002890D0.c`,
   `tu_00289490.c`, `tu_00289F90.c`. No evidence joins them (the home-square inline even
   needs `int` in one and `u32` in the other): promote them as six units, the file map's
   rows as they stand, no join build; the units.csv rows are in its "Promotion list"
   (`.rodata` 0x38C9A0-0x38C9F0 for tu_00289F90 only, if the tool confirms it; the file
   map's row for it then ends at 0x38C9F0 and D_0038C9F0 goes to the row after it).
   All six may go in one build and one commit. tu_0028AFD0 stays a unit of its own.
   func_002890D0 returns `int` (the definition): change the `void` declarations in
   tu_00329680.c and tu_0033BE60.c to it, keep that only if every unit and parked score
   stays the same (`tools/harness_all.py`, `tools/check_parked.sh`), else they stay
   local. Moving the prototypes into sugoroku.h: the same rule, only where all users
   already agree on the types.
   **Decision (main session), batch 226:** the row tu_002691D0 (0x2691D0-0x26A1B0, 2
   functions) is the head of this file (same per-player record and buffer part, same
   callers): one C unit **tu_002691D0**, 0x2691D0-0x277F50, 25 functions, named after the
   first row. Two builds: the join alone first (all asm placeholders, sha1 OK, same
   progress number), then the staging functions and the static linkage of its "Promotion
   list". Fall back to the row 0x26A1B0-0x277F50 as a unit of its own (tu_0026A1B0) if it
   does not build. The end at 0x277F50 holds. No `.rodata` from C. Correct the two wrong
   prototypes with the definitions' types: func_00270420 `(int k)` in tu_001A1EB0.c,
   func_0026B6D0's parameter (the player k) in tu_001FEBA0.c - every unit must stay MATCH.
   Copy batch 226's idioms 4-7 into guide section 6 (one line each). Promote this unit
   first, then the six small ones.
2. tu_002691D0's (old name tu_0026A1B0) large functions that batch 226 left as "pairs"
   (its notes, "The pairs" and "What remains"; first func_00277330 0x6D0): where its notes
   say a pair differs in few lines, write the smaller one as a template
   (`tools/gen_variants.py`, `//%%perm` parts) and stamp the other — smallest pair
   first, cap 6 runs per function.
3. As budget allows: what item 225 left of its list (`docs/notes/batch225.md`).
   Batch 230 may still be reading `src/tu_00278E50.c` and `src/tu_0034D1E0.c`
   while you run — do not work in those two units in this item.

Notes → `docs/notes/batch227.md`.
Commit: `tools/commit_batch.sh build 227 "<what>" staging/tu_0026A1B0.c staging/tu_00289490.c staging/tu_00289F90.c`
(plus `staging/tu_002889A0.c staging/tu_00288B80.c staging/tu_00288D20.c
staging/tu_002890D0.c`; the staging files and `staging/nonmatching/<Unit>` directories that exist) —
commit after each promotion that builds.

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [x] 229 | real build | promote the units of batch 230 (tu_00277F50, tu_003524F0, tu_00352680, tu_00352ED0), then the giants of tu_00278E50 / tu_0034D1E0

Needs: 227 and 230 ticked.

1. Promote batch 230's four staging files (39 of 39 functions MATCH, nothing parked) with
   `tools/promote.py`, following `docs/notes/batch230.md` ("Promotion lists", the units.csv
   rows are there). **Decisions (main session):**
   - `staging/tu_00277F50.c` = one unit tu_00277F50, 0x277F50-0x278E50 (the row
     tu_00278980 joins it: calls in both directions, no data of its own); `.rodata` from C
     0x38C0B0-0x38C150.
   - `staging/tu_003524F0.c` = one unit tu_003524F0, 0x3524F0-0x352680 (the row
     tu_00352660 joins it, the save block); `.rodata` from C 0x39A270-0x39A2D0.
   - `staging/tu_00352680.c` (0x352680-0x352ED0) and `staging/tu_00352ED0.c`
     (0x352ED0-0x353EC0, `.rodata` from C 0x39B5A0-0x39B5C0) are units of their own.
   - Each join alone first (file map and units.csv row, all asm, sha1 OK, same number) only
     if the direct promotion does not build; the sha1 gate is the judge, fall back to the
     file map's rows.
   - File-map rows to correct, with the sha1 gate: tu_0034D1E0's `.bss` row ends at
     0x5F4200 (the save block 0x5F4200-0x614230 is tu_003524F0's); tu_00352680's `.data`
     row ends at 0x36FF30 (0x36FF30-0x36FF90 becomes a row `unknown_0036FF30`, used only
     by Field.c and MiniMap.c).
   - Prototypes: the definitions decide. `u8 *func_003525B0(int k)` and `u8 *
     func_00193CD0(u8 *)` (defined in Stage.c as `void (void)`): first change Stage.c to
     them; keep each only if Stage.c's matched functions and every parked score stay the
     same (`tools/harness_all.py`, `tools/check_parked.sh`), else Stage.c keeps its local
     view. The shared prototypes go into one `include/tu_003524F0.h` by the same rule.
   Idioms 1, 2, 4, 5, 6 of `docs/notes/batch230.md` into guide section 6, one line each.
   `tools/static_scan.py` / `tools/make_static.py` for the new units. Commit after each
   promotion (two small ones in one commit is fine).
2. The file map chores that wait for a unit that defines data nearby, each alone
   with the sha1 gate, only where the notes of 226 / 228 / 230 give the evidence:
   the `.rodata` row `unknown_0039A2D0` (owners), the `.bss` row
   0x5BE0E0–0x5BE120 (tu_00260250 with low confidence; tu_00352680 uses it too).
3. As budget allows, the large functions of the units of batches 221 / 223, as
   templates with `//%%perm` parts (a twin search first, cap 6 runs each):
   tu_00278E50's two giants — 0x27A620 0xF30 first, then 0x278FD0 0x1470 stamped
   from it where the layout repeats (`docs/notes/batch220.md`); tu_0034D1E0's
   func_00351000 0xC30 and func_0034D1E0 0xD10 (`docs/notes/batch223.md`, the
   const-table and `i * step` lessons of func_0034FF80). Then what items 225 /
   227 left.

Notes → `docs/notes/batch229.md`.
Commit: `tools/commit_batch.sh build 229 "<what>" staging/tu_00277F50.c staging/tu_003524F0.c staging/tu_00352680.c staging/tu_00352ED0.c`
(the staging files and `staging/nonmatching/<Unit>` directories that exist) —
commit after each promotion that builds.

### [x] 231 | real build | fix files of study 232, then large functions

Needs: 229 and 232 ticked. The last batch of a sitting of 8.

1. If `staging/fixes/` holds fix files of batch 232 (`docs/notes/batch232.md`):
   apply each to its `src/` unit (`tools/apply_variant.py`, guide §2), one build
   per unit; the parked file of each function that now matches is removed; a fix
   that does not hold in the real build stays parked with one line in its header.
   Copy the study's idioms into guide §6.
   The study left two: `tu_001E2F60__func_001E44D0.c` and `tu_0033BE60__func_0033D680.c`
   (its volatile read is accepted, noted in the function's comment).
2. Leads, one or two runs each: tu_00348540 func_00348540's 97.8% form into its parked
   header (`docs/notes/batch232.md`); then, over the parked files with a loop whose
   if-arms have their own block-local pointers live across calls (study 232's idiom 1), and
   over those whose original recomputes `i * stride` where ours makes a pointer IV (rule
   (B) of guide section 6, batches 225 / 228): at most six functions in total, one run each.
3. As budget allows, in this order: tu_001A1EB0 func_001A36D0 (80.0% since item 227's
   prototype fix, one or two runs); the untried functions of sc_ctrl 0x182BE0 0x4B0,
   0x188EC0 0x430 FPU, 0x183F40 0x810 and PartsSugo6 0x299BF0 0x470, 0x2922D0 0x4B0,
   0x297CC0 0x510, 0x298590 0x690 (a twin search in `src/` first - it gave item 229 a
   0xF30 function in 3 runs); then the untried giant of
   tu_0030BFF0 (0x31B3D0 0x1DA0, as a template, cap 5 runs) and the largest
   pools (`tools/untried.py`).

Notes → `docs/notes/batch231.md`.
Commit: `tools/commit_batch.sh build 231 "<what>"` (add the fix files that exist)
— commit after each unit.
---

## Harness-only lane

### [x] 226 | harness-only | the new unit tu_0026A1B0 from scratch (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

The row **tu_0026A1B0** (0x26A1B0–0x277F50, 23 functions, 0xDDA0 bytes — the largest
row nobody opened, 2.6% of the game code; 6 use VU0; `.rodata` row 0x38BC80–0x38BCF8;
not in `config/units.csv`) lies between the HUD rows after tu_00268030.c and
tu_00277F50. Find its callers with `tools/refs.py` first and take prototypes and
types from the C units among them (tu_00268030.c and tu_00260250.c are the nearest C
files — read their types before inventing any). One staging file
`staging/tu_0026A1B0.c`.

1. **Every function under 0x400 — 11 of them**, smallest first (sizes from
   `tools/funcasm.py --unit tu_0026A1B0`): 0x270570 0x80, 0x2704E0 0x90, 0x276980
   0xB0 FPU, 0x270420 0xC0, 0x2705F0 0xE0, 0x26A9A0 0xF0, 0x26B6D0 0x170, 0x2706D0
   0x240, 0x276A30 0x270, 0x270910 0x2F0, 0x26A1B0 0x370. Draft all, compile once.
2. Then the large ones as templates (`tools/gen_variants.py`, `//%%perm` parts),
   smallest first, as far as the budget goes. The sizes come in pairs — the pairs
   may be related; **check with a diff before stamping** (write the smaller one,
   then try it as the other's template): 0x26A520 0x480 (with 0x26A1B0 0x370?),
   0x277A00 0x550 FPU, 0x26AA90 0x5D0 / 0x26B060 0x670, 0x276CA0 0x690 / 0x277330
   0x6D0 (VU0 FPU). The rest — 0x26EBA0 0xBB0 / 0x26F750 0xCD0 (FPU), 0x26B840
   0x1990 / 0x26D1D0 0x19D0 (VU0), 0x270C00 0x2EA0 / 0x273AA0 0x2EE0 (VU0) — is for
   the promotion batch and later; do not start it, but say in your notes what each
   pair is and how far the two differ (a `diff` of the two asm files, the count of
   differing lines).

Check both ends as the brief's §5 says and report (`NEEDS FABLE: yes — boundary`):
the row before it (tu_002691D0, 2 functions, 0xFE0 — the HUD family after
tu_00268030.c) and tu_00277F50 after it (13 functions; item 230 writes that row —
do not write it) — report only. Run `tools/loop_guards.py --unit tu_0026A1B0`
first. Every function you park gets one `tools/pragma_variants.py` run first (`--set all`
with `--timeout 60` since batch 221: a version that does not finish compiling is one
TIMEOUT line). List what
the C functions use of the row's data (`tools/rodata_range.py --staging`).

Notes → `docs/notes/batch226.md` with the promotion list and a "Unit boundary" section.
Commit: `tools/commit_batch.sh staging 226 "<what>" staging/tu_0026A1B0.c`
(add `staging/nonmatching/tu_0026A1B0` if the group has parked files).

### [x] 228 | harness-only | the rows after tu_0027C110.c: tu_00289490 and tu_00289F90 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Two asm rows of small functions, none uses VU0, most call nothing (accessors of one
work block — `.bss` 0x5BE144–0x5C1294 is in the file map as tu_0028AFD0's, the row
after them; check who reads it). Not in `config/units.csv`. Two staging files, each
"draft all, compile once":

1. `staging/tu_00289490.c` — the row tu_00289490 (0x289490–0x289F90, 13 functions):
   0x289780 0x40, 0x2896A0 0x60, 0x289630 0x70, 0x289700 0x80, 0x289BE0 0xB0,
   0x289C90 0xC0, 0x2898A0 / 0x289D50 0xD0, 0x2897C0 0xE0, 0x289AF0 0xF0, 0x289E20
   0x170, 0x289970 0x180, 0x289490 0x1A0.
2. `staging/tu_00289F90.c` — the row tu_00289F90 (0x289F90–0x28AFD0, 16 functions;
   `.rodata` row 0x38C9A0–0x38C9FE): 0x28A7F0 0x30, 0x28AD50 0x60, 0x28AE70 /
   0x28AF20 0xB0, 0x28A3D0 / 0x28ADB0 0xC0, 0x289F90 0xD0, 0x28A1F0 0xE0, 0x28A2D0
   0x100, 0x28A820 0x140, 0x28A960 / 0x28AAB0 / 0x28AC00 0x150 (three of one size —
   may be one family, check before stamping), 0x28A490 0x160, 0x28A060 0x190,
   0x28A5F0 0x200.
3. With budget to spare, the twelve functions of the four small rows between
   `src/tu_0027C110.c`'s end (0x2889A0) and 0x289490, as a third file
   `staging/tu_002889A0.c` — only if your boundary check says they are one file,
   else one file per row you take: tu_002889A0 (0x2889A0 0xD0, 0x288A70 0xC0,
   0x288B30 0x50), tu_00288B80 (0x288B80 0x110, 0x288C90 0x90 FPU), tu_00288D20
   (0x288D20 0x90 FPU, 0x288DB0 / 0x288F40 0x190), tu_002890D0 (0x2890D0 0x1A0,
   0x289270 0x60, 0x2892D0 0x80, 0x289350 0x140).

Find the callers with `tools/refs.py` and take prototypes and types from the C units
among them (`src/tu_0027C110.c` first) before inventing any. Check the ends as the
brief's §5 says and report (`NEEDS FABLE: yes — boundary`): are the two rows one
file, are the four small rows before them tu_0027C110.c's tail or this file's
front, does tu_0028AFD0 (2 functions, 0x28AFD0 0x1240, 0x28C210 0xA50, owner of the
`.bss` block) belong to it. Run `tools/loop_guards.py --unit <unit>` for each
first. Every function you park gets one `tools/pragma_variants.py` run first.
List what the C functions use of the rows' data (`tools/rodata_range.py --staging`).

Notes → `docs/notes/batch228.md` with one promotion list and one "Unit boundary"
section per staging file.
Commit: `tools/commit_batch.sh staging 228 "<what>" staging/tu_00289490.c staging/tu_00289F90.c`
(the staging files you wrote; add the `staging/nonmatching/<Unit>` directories that
exist).

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [x] 230 | harness-only | tu_00277F50 + tu_00278980, and tu_00352ED0 with the rows before it (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Small rows next to units that are C since items 221 / 223. Not in
`config/units.csv`. Up to three staging files, each "draft all, compile once":

1. `staging/tu_00277F50.c` — the row tu_00277F50 (0x277F50–0x278980, 13 functions,
   all under 0x400; `.data` row 0x36C7E0–0x36C820, `.rodata` row 0x38BCF8–0x38C150
   with 40 items — probably strings and a jump table) and, if your boundary check
   says so, the row tu_00278980 (0x278980–0x278E50, 3 functions: 0x278980 0xB0 VU0
   FPU, 0x278A30 0x180 VU0 FPU, 0x278BB0 0x2A0 — batch 220 found one call from it
   into tu_00277F50, no more): 0x277F50 / 0x2780C0 FPU / 0x2780E0 FPU 0x20,
   0x278310 0x50 FPU, 0x277F70 / 0x278060 0x60, 0x278290 0x80, 0x277FD0 / 0x278100
   0x90, 0x278190 0x100, 0x2785B0 0x1A0, 0x278750 0x230, 0x278360 0x250 FPU.
   `src/tu_00278E50.c` (the unit after them, C since item 221) is the nearest C
   file — read it first.
2. `staging/tu_00352ED0.c` — the row tu_00352ED0 (0x352ED0–0x353EC0, 11 functions,
   all under 0x400; `.data` row 0x36FF90–0x370000, `.rodata` row 0x39B568–0x39B5C0,
   `.sbss` 0x39C848–0x39C850, `.bss` 0x6145B0–0x614730): 0x353520 0x70, 0x352ED0
   FPU / 0x353030 FPU / 0x3530B0 FPU 0x80, 0x352F50 0xE0 FPU, 0x353370 0x1B0,
   0x3537D0 0x1C0, 0x353CC0 0x200, 0x353130 / 0x353590 0x240, 0x353990 0x330 VU0
   FPU (it has the vector-template double copy — `docs/notes/batch68.md`).
3. With budget to spare, `staging/tu_003524F0.c` — the three rows between
   `src/tu_0034D1E0.c` and tu_00352ED0, only as far as your boundary check joins
   them (else one file per row you take): tu_003524F0 (0x3524F0 0x90, 0x352580 /
   0x3525B0 0x30, 0x3525E0 / 0x352620 0x40; its `.rodata` row starts at 0x39A270
   since item 223; many C units call these — take their prototypes; Stage.c's
   func_003525B0 prototype conflict is known, report it, do not settle it),
   tu_00352660 (0x352660 0x20), tu_00352680 (0x352680 0x80, 0x352700 0x40, 0x352B50
   / 0x352E70 0x60, 0x352BB0 0x2C0 VU0 FPU, 0x352740 0x410 VU0 FPU).

Find the callers with `tools/refs.py` and take prototypes and types from the C
units among them before inventing any. Check the ends of each row as the brief's
§5 says and report (`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py
--unit <unit>` for each first. Every function you park gets one
`tools/pragma_variants.py` run first. List what the C functions use of the rows'
data (`tools/rodata_range.py --staging`).

Notes → `docs/notes/batch230.md` with one promotion list and one "Unit boundary"
section per staging file.
Commit: `tools/commit_batch.sh staging 230 "<what>" staging/tu_00277F50.c staging/tu_00352ED0.c`
(the staging files you wrote; add the `staging/nonmatching/<Unit>` directories that
exist).

### [x] 232 | harness-only | study: sweeps of the first definitions over the register-only parked functions

Needs nothing. A study as `docs/agent_brief.md` describes: scratch in
`scratch_defs/`, about 30 harness runs, **copy the member files to the scratch
directory first** (the real-build agent may work in the same units), results as fix
files.

Study 224 (`docs/notes/batch224.md` — read "What moved, what never moved" and the
three idioms first) matched four register-only parked functions; three of the four
came from the order of the **first definitions**, not of the declarations, and the
declaration order of plain uninitialised locals never moved a score. This item
sweeps that lever over the members 224 left and over new ones. For each member one
template from its parked file with these `//%%perm` / variant parts, in this order,
at most three runs per member, no hand-written forms unless a sweep gets within two
instructions:

(1) the independent first assignments at the function's head as a perm part;
(2) each loop's init: `for (i = 0; …)` against `i = 0; for (; …)`, and a second
variable taken into or out of the for-init (`for (e = p, i = 0; …)` — the form that
lifted func_00348540); (3) where two variables are reused in a later loop, the
order of their definitions in the **first** loop (idiom 1); (4) one counter reused
for two loops against two counters (idiom 2), where the miss is a counter against
a pointer the compiler made; (5) batch 222's doubled guard for a loop whose
constant bound the original tests twice: an enum counter with `if (i < N) { for (;
i < N; …` (`docs/notes/batch222.md`, idiom 3); (6) batch 223's two forms where a
header names a table load inside a loop or a counter of our own: the extern
`.rodata` table `const` against non-`const`, and a loop value written `i * step`
against a stepped variable (`docs/notes/batch223.md`, "Lesson").

**A miniature first, for part (4)** (about eight forms, `tools/od.sh`): batch 223
found that in tu_00167600 func_00168AD0 (84.8%) and tu_001E2F60 func_001E44D0
(88.0%) the ORIGINAL has the loop counter in the higher s-register and the
compiler's induction variable in the lower one, while ours already numbers the
counter after the IV — the reverse of study 224's idiom 2, and the reused-counter
form made both worse. Build a small loop with a counter, a strength-reduced index
and a call, and find which source form gives the counter the **higher** register
(where the IV's base is first defined, a pointer local of our own that the
compiler then reduces, the index type, a counter that counts down); then carry
the form over to the two functions, one run each.

Members (parked files under `nonmatching/`): tu_00348540 func_00348540 (94.3% — the
lead form is in its header), tu_00268030 func_00268A00 (63.5%: only the p / o
assignment order moved it), tu_0033BE60 func_0033D680 (98.7%), tu_00327170
func_00327EA0 (98.4%), tu_001BF8E0 func_001BFC90 (95.4%), tu_001A1EB0 func_001A3FA0
(95.3%), tu_0016E9E0 func_0016ED30 (88.9%, register colouring in the loop-body stores,
batch 217), tu_0027B5C0 func_0027BC30 (92.0%: the record pointer in a3 instead of
a2, batch 220), and the scan members of `docs/notes/batch224.md` "Scan step" that
did not move. Do not take func_00167AD0 (its miniature is spent: 23 forms).

**Scan step**: `tools/check_parked.sh` for the scores, then the parked headers
that name a loop counter, an induction variable, "IV" or a doubled test — up to six
further members for parts (4) and (5) (known: tu_00167600 func_00168AD0 and
tu_001E2F60 func_001E44D0 — the miniature's two —, tu_001E2F60 func_001E7040,
tu_00147B30 func_0014DBB0, effect func_001D1740 unless item 225 matched it); list every member with its score before and after.

Notes → `docs/notes/batch232.md` (which part moved which member; what never moves;
the scan list).
Commit: `tools/commit_batch.sh study 232 "<what>" staging/fixes/<Unit>__func_XXXXXXXX.c …`
(one fix file per function that reaches MATCH in the harness; none if none does).

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- From batches 217–224 (the newest state; where an older bullet below disagrees, this
  one holds): three new units in the build — tu_0027B5C0 (0x27B5C0–0x27C110, the row
  tu_0027C0C0 joined; 20 of 21 C), tu_00278E50 (12 of 14; `.rodata`
  0x38C260–0x38C320 from C) and tu_0034D1E0 (21 of 25; `.rodata` 0x39A190–0x39A270,
  `.data` 0x36FD00–0x36FD40 and `.sdata` 0x39C318–0x39C320 from C; "%d" stays the
  asm item D_00399FF0 because a unit has one range per section); the unit
  tu_00310490 is **tu_0030BFF0** now (0x30BFF0–0x31D9C0, 107 of 109 C; `.data`
  0x36E160–0x36E1A0 and `.sdata` 0x39C290 from C; `include/tu_0030BFF0.h`).
  Complete now: tu_0018C480, tu_002179F0, tu_0017BFE0, tu_003498E0. **Where the
  rest is** (`tools/untried.py` after batch 223): 843,424 bytes are not C yet —
  about 355,216 in rows nobody opened, 293,712 in 99 untried functions inside C
  units (4 under 0x400, 50 under 0x900 — item 225 has the lists; pools: tu_0027C110
  11 functions / 33,552 bytes, tu_00151020 8 / 32,480, PartsSugo6 18 / 30,576,
  MotionManager 10 / 28,592, tu_00260250 3 / 18,256, tu_00147B30 2 / 17,968,
  SceneTitle 7 / 17,104, tu_001B5390 3 / 16,608, sc_ctrl 8 / 12,336, SceneStageSel
  2 / 10,080, tu_00278E50 2 / 9,120, tu_001FEBA0 1 / 8,464, cmnparts 4 / 7,648,
  tu_0030BFF0 1 / 7,584, tu_002BBF00 3 / 7,216, tu_0034D1E0 2 / 6,464, effect 5 /
  5,024) and 194,496 in 201 parked functions. Parked in this sitting: tu_0016E9E0
  0x16ED30 (88.9%, colouring of the loop-body stores), Field 0x18E700 (91.7%, two
  ideas in its header), effect 0x1D1740 (96.6%, one loop's induction variable),
  sc_ctrl 0x183A20 (91.0%) and 0x188660 (93.7%, a materialised `sltu; bnez`),
  tu_0027B5C0 0x27BC30 (92.0%, a3 instead of a2), tu_0034D1E0 0x34FF80 (98.0%, one
  load order in the tail) and 0x34DEF0 (21.5%, one block of 45 stores), tu_00348540
  0x348540 (94.3%), SceneTitle's LZ family 0x2A9000 / 0x2A90F0 / 0x2A91E0 (56.7%,
  records only — no retry). Untried large in the new units: tu_00278E50 0x27A620
  0xF30 / 0x278FD0 0x1470, tu_0034D1E0 0x351000 0xC30 / 0x34D1E0 0xD10, tu_0030BFF0
  0x31B3D0 0x1DA0 (item 219 did not reach it). Study 224 gave four matches and
  three idioms (guide §6 "Register numbering": the order of the first definitions;
  one counter reused for two loops; the doubled guard); batch 223 found the
  reused-counter idiom points the wrong way for func_00168AD0 / func_001E44D0
  (there the original has the counter in the HIGHER register) — study 232's
  miniature. Header notes: tu_002ED2E0.c keeps a `u8 a` view of func_0031B090 (the
  shared `int a` costs func_002EFE30 three instructions); func_00315300 /
  func_00317F30 have different views in ScenePreBattle.c and tu_002ED2E0.c, so
  tu_0034D1E0.c keeps local prototypes; `D_0039C3C8` is declared in tu_001B5390.c
  and cmnparts.c (a header candidate); `ScBe` (sc_ctrl.c) is tu_0020ABD0.c's T20AE
  (one header type when a third unit needs it); func_0034F9B0 must stay global
  (static, its caller func_0034FA70 falls to 33.3%); `tools/static_scan.py` lists
  tu_001B5390's func_001BE520 (not touched); `#pragma opt_rebuildconditionals off`
  is around sc_ctrl's func_00186880 and func_001876E0 (maybe one region in the
  original); Field.c's prototype of func_0018F590 has tu_00236970's types. File
  map: the `.rodata` row `unknown_0039A2D0` (0x39A2D0–0x39B568) has no checked
  owners; tu_003498E0's `.rodata` 0x3996B0–0x399710 has only C users (item 225
  step 4). Tools: `tools/untried.py` (the count above), `tools/mwcc_try.py
  --timeout SEC` (a compile that hangs is one TIMEOUT line; `pragma_variants.py
  --set all --timeout 60`). From-scratch candidates after items 226 / 228 / 230
  (asm rows): tu_0017DAE0 (12 functions, 0x3510), tu_0034A6A0 / tu_0034B300 /
  tu_0034CB00 (16, mostly VU0, between tu_003498E0.c and tu_0034D1E0.c),
  tu_001D34B0 (8, 0x1DD0), tu_00337D30 (4, 0x1EE0), tu_001B2E80 (6, 5 VU0, before
  Bullet.c), tu_00221B50 (12), tu_0019BA20 (10), tu_0014FF00 (17), tu_0015FFD0
  (11), tu_00210B60 (11), tu_0030B0B0 (14 font / text wrappers before
  tu_0030BFF0.c), tu_002691D0 (2 functions, 0xFE0), tu_0028AFD0 (2 large
  functions after item 228's rows), tu_00164C10 (4), tu_00245B50 and tu_00248460.

- From batches 209–216 (the newest state; where an older bullet below disagrees, this
  one holds): four new units in the build — tu_0016B6D0 (2 of 2), tu_0016B970 (3 of
  3), tu_001AD1A0 (0x1AD1A0–0x1AE940, three rows joined, 9 of 10) and tu_00268030
  (4 of 5); the unit tu_00313FD0 is **tu_00310490** now (0x310490–0x31D9C0, 76 of
  78 C; `.rodata` 0x398410–0x3986B0 and the `.sdata` template 0x39C294 from C;
  `include/tu_00310490.h` has func_00311E40), tu_001BF8E0 took the row tu_001C3350
  (0x1BF8E0–0x1C40D0, 21 of 24), tu_002C2160 is 53 of 59, tu_001B5390 39 of 44
  (its font-callback family is done), tu_00329680 32 of 33, tu_00260250 12 of 16.
  **Where the rest is** (a count at the checkpoint after batch 215): 902,848 bytes
  are not C yet — about 434,000 in rows nobody opened, 319,840 in 176 untried
  functions inside C units (item 217 takes the small ones; the big pools are
  tu_0027C110 11 functions 0x8310, tu_00151020 8 / 0x7EE0, PartsSugo6 18 / 0x7770,
  MotionManager 11 / 0x71F0, sc_ctrl 24 / 0x5350, tu_00260250 3 / 0x4750,
  tu_00147B30 2 / 0x4630, SceneTitle 10 / 0x45A0, tu_001B5390 3 / 0x40E0) and
  191,184 in parked functions. Parked in this sitting's units: tu_001AD1A0
  0x1ADFD0 (90.4%), tu_00268030 0x268A00 (63.5%, s-registers — study 224),
  tu_002C2160 0x2CBBD0 (99.9%, one `subu` of the last loop), 0x2C44C0 / 0x2C4840
  (97.3% with D_0038E800 `const`), 0x2C7B50 (97.3%), 0x2C2AA0, 0x2C4DA0;
  tu_00260250 0x267350 (87.6%); tu_001B5390 0x1B70C0 (94.1%, study 224), 0x1BF3A0;
  tu_001BF8E0 0x1BFC90 (95.4%), 0x1C0380 (93.1%), 0x1C2770 (99.1%) — the merge did
  not move them; tu_00329680 0x331B60 (96.8%); tu_00310490 0x315430 (80.9%).
  Untried large in these units: tu_00310490 0x31B3D0 0x1DA0; tu_001B5390 0x1B8CB0
  0xB10, 0x1B75D0 0x16E0, 0x1BBBA0 0x1EF0; tu_00260250 0x264A70 0x1160 VU0,
  0x265BD0 0x1780, 0x262770 0x1E70; tu_001FEBA0 0x1FF360 0x2110 VU0; tu_001652F0
  0x166280 0x9C0 VU0. Studies: 216 (one slot off) gave three functions and two
  forms in guide §6 — `.rodata` tables read as arguments are `extern const`; a
  volatile read inside an argument list pins the order of the argument set-up (no
  plain spelling found). The two cheap checks of batch 203 over all 195 parked
  files gave nothing (`tools/sized_check.py` does the sized-extern one) — no study
  of them. Study candidates after 224: the plain spelling behind the volatile
  pins (func_001F8580, tu_002C2160's icon loops); func_00167AD0's pointer local.
  Header notes: `include/cmnparts.h` has func_001AFF60 in the definition's order
  (tu_001B5390.c and tu_00250FD0.c keep local prototypes, they do not include
  it); types.h's Mov has `f68`; func_002C3AD0 must stay global although
  `tools/static_scan.py` lists it (func_002C5390 needs it so); the u8 chain
  func_002C8EA0 → func_002C7EC0 → func_0031B090 / func_0031D170 agrees with
  tu_00310490.c's prototypes — ScenePreBattle.c and tu_002ED2E0.c still declare
  func_0031B090 locally (a shared declaration is possible now that the owner is
  C); other units still carry local prototypes of tu_00310490's front functions
  with their own types (StatePostBattle.c func_00310490 / func_00310830,
  tu_002C2160.c func_003132F0 / 0x313350 / 0x313740, tu_002F9D10.c func_00313BB0
  — a small header item, after item 219); `u8 func_0033E530(int)` in
  tu_00329680.c against the definition's `int` in tu_0033BE60.c (not tried);
  Bullet.c's conflicts (func_001B4EF0's first parameter differs in 11 units,
  func_001B3A30 / func_001B4B40 `Bullet *` against `Eff *`) stay; T16B9Pose =
  tu_00151020.c's Pose40 (a header would remove one copy). File map: `.sbss`
  D_0039C4F0 is probably Bullet.c's, not Stage.c's; the `.bss` rows
  0x4E5BE0–0x4FC4B4 and 0x4FC4B4–0x4FC500 are one object, tu_001BF8E0's.
  From-scratch candidates after items 218 / 220 / 222 (asm rows, sizes from the
  file map): tu_0026A1B0 (23 functions, 0xDDA0 — the largest unopened row),
  tu_0017DAE0 (12, 0x3510), tu_0034A6A0 / tu_0034B300 / tu_0034CB00 (16, mostly
  VU0, after tu_003498E0.c), tu_001D34B0 (8, 0x1DD0), tu_00337D30 (4, 0x1EE0),
  tu_001B2E80 (6, 5 VU0, before Bullet.c), tu_00221B50 (12), tu_0019BA20 (10),
  tu_00289F90 (16) / tu_00289490 (13), tu_00352ED0 (11), tu_0014FF00 (17),
  tu_0015FFD0 (11), tu_00210B60 (11), tu_0030B0B0 (14 font / text wrappers before
  the tu_00310490 file), tu_002691D0 (2 functions, 0xFE0, the HUD family after
  tu_00268030), tu_00164C10 (4), tu_00245B50 and tu_00248460.

- From batches 201–208 (the newest state; where an older bullet below disagrees, this
  one holds): two new units in the build — tu_001FEBA0 (12 of 16 C) and tu_00260250
  (11 of 16); tu_00315390 is gone as a name: the rows tu_00313FD0 / tu_00314CC0 /
  tu_00315070 / tu_00315390 are the unit tu_00313FD0 (0x313FD0–0x31D9C0, 49 of 51 C;
  `.rodata` from C 0x398670–0x3986B0), and the rows
  0x310490–0x313FD0 before it are the same file (items 212 / 213), probably back to
  tu_0030BFF0. tu_001BF8E0 is 17 of 20 (its jump table is C: `.rodata`
  0x377DD0–0x377DF0), tu_00329680 31 of 33, tu_001B5390 36 of 44, tu_00327170 14 of
  17. Study 208 (reloads) is solved: two rules in guide §6 "Re-reads", five fix
  files applied. Still asm in these units — parked: tu_00167600 0x167AD0 (71.3%: a
  `Mov *m = &o->m` local gets a register below every loop local — a miniature
  question); tu_001BF8E0 0x1C2770 (99.1%); tu_002C2160 0x2C69E0 (98.7%) with
  0x2C7350 (99.0%) and 0x2CBBD0 (94.9%) — study 216; tu_001B5390 0x1B70C0 (94.1%, a
  register rotation; its twins 0x1BA1F0 / 0x1B97C0 are item 209); tu_001FEBA0
  0x203690 (96.7%), 0x202100 (89.4%), 0x202CA0 (58.1%, load order); tu_00260250
  0x261DB0 (97.8%) and 0x267350 (80.2%, waits for 0x261DB0 as static C) — item
  209; tu_00313FD0 0x315430 (80.9%). Untried large: tu_002C2160 0x2C5FC0 0x8E0
  (waits for study 216), 0x2C5390 0xAC0, 0x2C8EA0 0xD90; tu_001652F0 0x166280 0x9C0
  VU0 (skipped twice — the family's curve registers need a study of their own);
  tu_001B5390 0x1BA1F0, 0x1B97C0, 0x1BDA90, 0x1B8CB0 0xB10, 0x1B75D0 0x16E0,
  0x1BBBA0 0x1EF0; tu_00329680 0x32B650 0x12C0; tu_001FEBA0 0x1FF360 0x2110 VU0
  (the per-frame step of func_00201470's sprites, its C twin); tu_00260250
  0x264A70 0x1160 VU0, 0x265BD0 0x1780, 0x262770 0x1E70; tu_00313FD0 0x31B3D0
  0x1DA0. Study candidates after 216: the sized-extern check over all parked files
  (item 209 step 2 measures the yield first); other units whose `.bss` / `.sbss`
  bytes are separate `u8 X[]` externs and whose parked functions miss a reload or
  a store / load order (study 208's struct rule); func_00167AD0's pointer-local
  register. Header notes: `struct Atk` in types.h has `u16 f12`; the table externs
  D_00379F10 and D_003985F0 are `const` in tu_00313FD0.c (tu_002ED2E0.c keeps its
  non-const view); tu_001FEBA0's and tu_00260250's types are local (T260E /
  T260Life / T260Gs live in func_00267350's parked prelude); comments in
  ScenePreBattle.c, tu_002C2160.c, tu_002ED2E0.c, tu_002F9D10.c and
  SceneMugenSel.c still name tu_00315390 (comments only); tu_00329680 reads
  tu_0027C110's event bytes as T329Ev — the same struct belongs in tu_0027C110
  when its functions touch them. File map: the `.bss` split StgTexture.c /
  tu_001FEBA0 is 0x583100 (batch 205); tu_00300360's `.rodata` row
  (0x398070–0x398410) is too long — its own items end at D_003981B0, 0x3981C0 …
  0x398314 are text tables of SceneStageSel.c / SceneTitle.c / SceneCharaSel.c /
  PartsSugo6.c (owner open), from 0x398318 on the run is tu_00313FD0's file
  (`docs/notes/batch202.md`); the `.data` tables 0x36E160 / 0x36E180 are that
  file's (tu_0030BFF0 is their only user — very likely the file starts there).
  From-scratch candidates after items 210 / 212 / 214: the rows 0x30BFF0–0x310490
  (tu_0030BFF0 … tu_00310000, eleven small rows, probably the same file's front),
  tu_001B2E80 (6 functions before Bullet.c, 5 VU0), tu_0016B970 (3), tu_00164C10
  (4), tu_00245B50 and tu_00248460. Tool notes: `tools/commit_batch.sh staging`
  checks only `staging/<Unit>.c` paths now (fix files ride along as extra paths).

- From batches 193–200 (the newest state; where an older bullet below disagrees, this
  one holds): five new units in the build — tu_00327170 (13 of 17), tu_0016B1C0 (7 of
  7), tu_001652F0 (7 of 10), tu_00315390 (28 of 33), tu_001BF8E0 (15 of 20);
  tu_001A9210 is complete (6 of 6), tu_00329680 is 27 of 33, tu_002C2160 48 of 59,
  tu_001B5390 34 of 44. Study 200's class (two loads after a loop / a load kept
  below a store) is solved — six functions, two rules in guide §6. Still asm in
  these units — parked: tu_002C2160 0x2C7350 (99.0%, scheduling); tu_001B5390
  0x1B70C0 (92.5%: the once-used global address `&D_0047C0A0` is numbered first in
  the original — its twin callback 0x1B97C0 is asm and will show whether this is a
  class); tu_00327170 0x327EA0 (98.4%, registers), 0x3271F0 (90.2%, a reload —
  study 208), 0x3283A0 (93.3%), 0x329370 (96.9%, one alignment nop); tu_001652F0
  0x166C40 (77.8%), 0x166FC0 (72.4%, registers only); tu_001BF8E0 0x1BFC90 (95.4%,
  three registers), 0x1C0380 (93.1%); tu_00315390 0x31AA60 (97.6%: a1 is avoided
  with no instruction using it) and 0x315430 (80.9%: D_0039C298 is reached by
  `lui / addiu` and by gp in one file — would a definition of the bytes in the
  unit's `.sdata` give that? a miniature question). Untried large: item 201's
  lists, then tu_00315390 0x3183B0 0x7A0, 0x31A050 0x880 (item 203), 0x31B3D0
  0x1DA0; tu_00329680 0x32B650 0x12C0; tu_002C2160 0x2C5390 0xAC0, 0x2C8EA0 0xD90;
  tu_001B5390 0x1B97C0 0xA30, 0x1BDA90 0xA90, 0x1B8CB0 0xB10, 0x1B75D0 0x16E0,
  0x1BBBA0 0x1EF0; the camera functions of tu_0027C110 with the k-first tail
  (0x27DF30 …) take study 200's Rule 1 from the start. Header notes: types.h has
  `int func_0016B260(Chara *)`, `int func_0016B370(Chara *, f32)` and Chara.f1BC;
  `include/tu_001652F0.h` has func_001659B0 (`int v`); func_0031DC50 stays `u8
  alpha` in types.h (`int` made two units worse; tu_00315390.c renames around the
  include); func_0031B090, func_00317C40 / func_00317F30, func_001BFC90
  (tu_001D5740.c) and func_001C1E70 (tu_001DB650.c) stay local — each needs a
  per-unit view type or a caller's width settled first; D_005BE140 has sugoroku.h's
  SgGame and per-unit views (tu_00327170's struct, tu_00329680's T329GameX — SgGame
  could replace them if the field names fit). `config/symbol_addrs.txt` names MWCC's
  double helpers (litodp, dpdiv, dptoul, dptoli; tu_00313FD0 calls pow too). File
  map: the `.bss` row 0x4E5BE0–0x4FC4B4 is tu_001BF8E0's (D_004FC4AC / D_004FC4B0
  at the split undecided); tu_00327170's `.rodata` from C ends at 0x398E9C (the
  zero word up to 0x398EA0 is an asm chunk); open — the `.data` tables 0x36E160 /
  0x36E180 of tu_0030BFF0 inside tu_00315390's `.data` row, D_00398320 /
  D_00398330 (used only by func_00318DB0) inside tu_00300360's `.rodata` row (item
  202 reports). From-scratch candidates after items 202 / 204 / 206 / 210:
  tu_001B2E80 (6 functions before Bullet.c, 5 VU0), tu_001AD1A0 (3) / tu_001AD7E0
  (4) / tu_001ADFD0 (3) between tu_001AABA0.c and cmnparts.c, tu_00312BE0 (8) and
  the small rows before it, tu_0016B970 (3), tu_00268030 (5 functions after
  tu_00260250), tu_00164C10 (4), tu_00245B50 and tu_00248460. Tool notes:
  `tools/rodata_range.py --staging`, `tools/funcasm.py` and `tools/users.py` fail
  while a real-build agent's configure (or the main session's verify) rewrites
  `asm/` — retry after a minute. The empty directories under `staging/nonmatching/`
  are gone (batch 199).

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
