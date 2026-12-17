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

Last checkpoint: after batch 231 (2026-12-17; own verify PASS at 63.796%, 3816
functions, 138 C units; batches 225–232 are in `git log`). **Stopped there — the
sitting's 8 batches (two checkpoint intervals, as the user asked) are done, nothing is
running, nothing waits in staging.** The standing interval is 4 batches. First when the
user says "continue": launch 233 (real build), 234 and 236 (harness, different staging
files) together; 238 when 234 or 236 has reported, 240 when the other has; run the first
checkpoint's own `tools/verify.sh` as soon as 233 has reported (no real-build agent runs
then), then launch 235 (needs 233, 234 and 236); the checkpoint's report when four
batches have reported; 237 when 235 and 238 have reported; 239 after 237 (needs 240). A
from-scratch report always ends `NEEDS FABLE: yes — boundary`: write the decision under
the promotion item (`--only docs/queue.md` commit) before launching it. If the user names
a number of rounds or batches for the sitting, write it here at the start (8 batches =
233–240; 12 batches = write two more pairs from the backlog's list of row groups as the
harness reports come in, `docs/playbook.md` §3).
**This sitting (2026-12-17, the user: "only 2 checkpoint intervals … just 8 batches …
just wrap up"): 8 batches = 233–240, then stop with the full handoff.**
Next free batch number: **241**.

---

## Real-build lane

### [x] 233 | real build | the open units' middle-sized functions and cheap leads (needs no staging file)

The harness lane writes `staging/tu_00100240.c` / `staging/tu_00100DE0.c` (234), the rows
0x208760–0x20ABD0 (236), later 0x19AD10–0x19E2E0 (238) and 0x2B6E30–0x2B9890 (240); it
reads `src/file.c`, `src/tu_002081B0.c`, `src/tu_0020ABD0.c`, `src/tu_00197AB0.c`,
`src/ObjAction.c` — do not work in those five units in this item. If you change a
prototype in a shared header, say so in your notes.

**For each function first a twin search in `src/`** (the same calls, constants and table
shapes): item 229 wrote a 0xF30 function in 3 runs from its twin in another unit. Cap 6
runs per function; every function that stays asm gets its file in `nonmatching/<unit>/`.

1. tu_0034D1E0 func_0034D1E0 (0xD10; `docs/notes/batch229.md` and `batch223.md`). Its jump
   table 0x399F50 lies below the unit's C `.rodata` range. **Decision (main session):**
   the range may start at 0x399F50 — the asm tables 0x399F50–0x39A190 become const
   objects of the C file, external linkage, in address order ("%d" at 0x399FF0 is then the
   file's own literal); the data step alone first (sha1 OK, same number), fall back to
   0x39A190 and leave the function parked if the order cannot be built. Then
   func_00351000 (0xC30) from func_0034FF80's parked forms.
2. Cheap leads, at most two runs each: tu_001A1EB0 func_001A36D0 (88.7%, its header:
   the store's address and the bonus block's load order); tu_00278E50 func_00278FD0
   (0x1470, 99.4%: one register swap in case 3, a constant stored right after a `k * 14`
   index — `docs/notes/batch229.md`).
3. The untried functions of 0x400–0x900, as templates (`tools/gen_variants.py`,
   `//%%perm` parts), as far as the budget goes — say in your notes where you stopped:
   - sc_ctrl (its types are fresh from items 225 / 231; 0x183F40 is parked at 70.2%):
     0x1851C0 0x8C0 FPU, 0x18B1B0 0x8E0 FPU.
   - PartsSugo6's 15 (`docs/notes/batch55.md`; the ones without VU0 first): 0x299BF0
     0x470, 0x2922D0 0x4B0, 0x297CC0 0x510, 0x298590 0x690, 0x29A830 0x880, 0x290F20
     0x410 FPU, 0x291D20 0x5B0 FPU, 0x295CA0 0x5F0 FPU, 0x2970C0 0x750 FPU, 0x29B250
     0x7C0 FPU, 0x29C7A0 0x8E0 FPU, 0x299220 0x430 VU0, 0x2916A0 0x4B0 VU0, 0x299650
     0x5A0 VU0, 0x2933F0 0x6C0 VU0.
   - MotionManager 0x177CB0 0x590 FPU, 0x172DD0 0x5B0 FPU, 0x178440 0x660 FPU, 0x172790
     0x540 VU0, 0x173380 0x890 VU0; ModelSugo6 0x2E6990 0x510 VU0; effect 0x1D0F10 0x570
     VU0; MiniMap 0x21ABF0 0x410 (sibling of the parked func_0021A820; park it at once if
     it stops at the same block).

Notes → `docs/notes/batch233.md` (what is left per unit).
Commit: `tools/commit_batch.sh build 233 "<what>"` — commit after each unit.

### [x] 235 | real build | promote the units of batches 234 and 236 (the engine's front; the rows before tu_0020ABD0.c)

Needs: 233, 234 and 236 ticked.

0. Tool first (small, about 10 calls): the harness masks labels, so stores or loads to
   separate labels in the wrong order pass as MATCH and only the sha1 catches them
   (batches 231, 233). Let `tools/mwcc_try.py` compare the symbol + addend sequence of each
   function's relocated references with the original asm's and print one extra line
   (`LABELS: …`, first differing pair) when they differ in a function whose code matches.
   Report-only: the score, the MATCH lines and the exit code stay as they are (two harness
   agents use the tool while you work). Aliases (a label inside an object, `sym + off`)
   compare by address. Run it over all units: every function in the build must be silent;
   one line in guide §2. If it cannot be made silent within the budget, keep it behind an
   option. Then use it on the staging files before promoting them.
1. Promote the staging files batches 234 and 236 wrote with `tools/promote.py` (guide §2),
   following their notes (`docs/notes/batch234.md`, `docs/notes/batch236.md`: promotion
   lists, "Unit boundary") and the main session's decisions under this item; without them
   each unit is its file-map row. Joined rows go in directly; the join alone first only if
   the direct promotion does not build. The sha1 gate is the judge, fall back to the file
   map's rows. Data ranges only where `tools/rodata_range.py <unit>` says every user is C;
   `.bss` / `.sbss` stay extern; `staging/nonmatching/<Unit>/` moves to `nonmatching/`;
   idioms into guide §6; `tools/static_scan.py` / `tools/make_static.py` for each new unit.
2. Prototypes: the engine functions of 234 are called from almost every unit. The
   definition's type goes into the shared header (`include/linkdata.h` or a new
   `include/tu_00100DE0.h`) only where `tools/harness_all.py` and `tools/check_parked.sh`
   stay the same; a unit that changes keeps its local view.
3. As budget allows: what item 233 left (`docs/notes/batch233.md`).

**Decision (main session), batch 236's rows:** the row tu_0020A1F0 is the head of
tu_0020ABD0.c (calls both ways, the same entry type and helpers): join them into one unit
named after the first row, **tu_0020A1F0** (0x20A1F0–0x210220, its `.rodata` range as now;
rename `src/`, `nonmatching/` and the CSV rows with it). The sha1 gate is the judge; fall
back to two units if the join does not build. The other five rows (tu_00208760,
tu_00208B40, tu_00208D40, tu_00208EC0, tu_00209B20) stay units of their own: no hard
evidence for a join. Tables stay extern. The new idioms of `docs/notes/batch236.md` go
into guide §6.

**Decision (main session), batch 234's rows:** the split is confirmed: three units,
**tu_00100240** (0x100240–0x100840, mode loop), **tu_00100840** (0x100840–0x100DE0, CD read
queue) and **tu_00100DE0** (0x100DE0–0x1023E0, the file map's `_gs_dma` row under its short
name), with the corrected `config/file_map.csv` rows of `docs/notes/batch234.md` "Unit
boundary". Fallback: the first two as one unit. Prototypes by step 2 and the notes' list;
func_00102040 stays global; correct func_00102090's comment in `include/types.h` (vsync
counter, not a random number). The notes' idioms go into guide §6.

Notes → `docs/notes/batch235.md`.
Commit: `tools/commit_batch.sh build 235 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — commit after each promotion.

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [ ] 237 | real build | promote the units of batch 238, then large functions

Needs: 235 and 238 ticked.

1. Promote batch 238's staging files (`docs/notes/batch238.md`) as item 235 step 1
   describes, with the main session's decisions under this item. The notes say what
   func_0019D220 returns: one shared declaration by the rule of item 235 step 2.
2. tu_002691D0's pair 0x26EBA0 0xBB0 / 0x26F750 0xCD0 (FPU; both call the parked
   func_00277A00, 48.5% — one look at it first, its header names a declaration-order
   permutation as the next step), as templates, cap 6 runs each (`docs/notes/batch226.md`
   "The pairs", `docs/notes/batch227.md`).
3. As budget allows: what items 233 / 235 left.

**Decision (main session), batch 238's rows:** four units: tu_0019AD10
(0x19AD10–0x19BA20, its `.rodata` / `.data` / `.sdata` ranges from C), tu_0019BA20
(0x19BA20–0x19CBE0, `.rodata` 0x377B80–0x377BA0), tu_0019CBE0 (0x19CBE0–0x19D020) and
**tu_0019D020** (0x19D020–0x19E2E0: the rows tu_0019D020 and tu_0019D310 joined, one string
pool, `.rodata` 0x377BA0–0x377BC0; change the file-map rows first, then
`tools/rodata_range.py` sees the whole range). tu_0019E2E0 stays a row of its own.
func_0019D1E0 and func_0019D220 are `u16 (int)`: one shared declaration by the rule of
item 235 step 2 (SceneTitle.c's `u8` parameters go). The notes' idioms go into guide §6.
After the promotion, before step 2: func_0019DA50 (0x890, untried, its types are fresh; cap
6 runs), and one run on the parked func_0019D730 (96.0%) with batch 233's no-op cast on
the base rate (`(f32)(s32)rate`), which may stop the fold into 100.0f.

Notes → `docs/notes/batch237.md`.
Commit: `tools/commit_batch.sh build 237 "<what>" staging/<each promoted file>.c` — commit
after each promotion.

### [ ] 239 | real build | promote the units of batch 240, then large functions

Needs: 237 and 240 ticked. The last batch of a sitting of 8.

1. Promote batch 240's staging files (`docs/notes/batch240.md`) as item 235 step 1
   describes, with the main session's decisions under this item.
2. As budget allows: what items 233 / 235 / 237 left, then the largest pools
   (`tools/untried.py`).

**Decision (main session), batch 240's rows:** six units, one per character kind, as the
staging files have them: tu_002B6E30 (0x2B6E30–0x2B75C0), tu_002B75C0 (0x2B75C0–0x2B79A0),
tu_002B79A0 (0x2B79A0–0x2B8110), tu_002B8110 (0x2B8110–0x2B8AF0), tu_002B8AF0
(0x2B8AF0–0x2B9230), tu_002B9230 (0x2B9230–0x2B9890). No data ranges. Fallback: the file
map's rows. The notes' idioms go into guide §6.

Notes → `docs/notes/batch239.md`.
Commit: `tools/commit_batch.sh build 239 "<what>" staging/<each promoted file>.c` — commit
after each promotion.

---

## Harness-only lane

### [x] 234 | harness-only | the engine's front: tu_00100240 and tu_00100DE0_gs_dma (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Two asm rows of small functions before `src/file.c` (0x1023E0), not in
`config/units.csv`. Two staging files, each "draft all, compile once"; name them after
the file-map rows without a suffix a C name cannot carry (`staging/tu_00100240.c`,
`staging/tu_00100DE0.c` — the unit may drop `_gs_dma`). Sizes (address/size, hex):

1. `staging/tu_00100240.c` — the row 0x100240–0x100DE0 (16 functions; `.rodata` row
   0x374300–0x374778, `.bss` 0x39C880–0x39D900): 100240/20 100260/190 1003F0/90
   100480/50 1004D0/A0 100570/2D0 100840/50 100890/C0 100950/B0 100A00/70 100A70/20
   100A90/D0 100B60/D0 100C30/A0 100CD0/A0 100D70/70.
2. `staging/tu_00100DE0.c` — the row 0x100DE0–0x1023E0 (35 functions; `.data`
   0x35D600–0x35D6A0, `.sdata` 0x39BF00, `.sbss` 0x39C380–0x39C400, `.bss`
   0x39D900–0x43F460): 100DE0/C0 100EA0/C0 100F60/20 100F80/10 100F90/10 100FA0/10
   100FB0/10 100FC0/410 1013D0/70 101440/60 1014A0/10 1014B0/20 1014D0/1A0 101670/A0
   101710/90 1017A0/220 1019C0/90 101A50/1A0 101BF0/70 101C60/390 101FF0/50 102040/50
   102090/10 1020A0/10 1020B0/70 102120/B0 1021D0/90 102260/B0 102310/20 102330/20
   102350/30 102380/10 102390/10 1023A0/10 1023B0/30.

These functions are called from almost every unit: take each prototype from the C
units' declarations (`include/linkdata.h`, `include/common.h`, `include/types.h`,
then a grep over `src/`) and list in your notes every function whose callers disagree
(the definitions decide at the promotion). They call Sony library functions (GCC
islands, asm): declare those with the SDK's usual types. A function that is plainly
hand-written asm (`sync`, `ei` / `di`, COP0) or an SDK inline gets one line in the
notes. The file map's borders between these rows are weak: check them as the brief's
§5 says, also against `src/file.c` (`NEEDS FABLE: yes — boundary`).

Run `tools/loop_guards.py --unit <unit>` for each first. Every function you park gets
one `tools/pragma_variants.py` run first. List what the C functions use of the rows'
data (`tools/rodata_range.py --staging`).

Notes → `docs/notes/batch234.md`, one promotion list and one "Unit boundary" section
per staging file.
Commit: `tools/commit_batch.sh staging 234 "<what>" staging/tu_00100240.c staging/tu_00100DE0.c`
(the files you wrote; add the `staging/nonmatching/<Unit>` directories that exist).

### [x] 236 | harness-only | the six rows between tu_002081B0.c and tu_0020ABD0.c (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Six contiguous asm rows, 31 functions, all under 0x400, none in `config/units.csv`.
Their borders are weak in the file map: check first which rows are one source file
(calls both ways, shared private data, `.rodata` / `.sbss` in the reverse of the text
order) and write **one staging file per source file**, named after its first row.
Sizes (address/size, hex):

- tu_00208760: 208760/80 2087E0/190 208970/170 208AE0/20 208B00/20 208B20/20
- tu_00208B40: 208B40/10 208B50/1F0
- tu_00208D40: 208D40/20 208D60/160 (`.rodata` 0x37BBE0–0x37BC00)
- tu_00208EC0: 208EC0/D0 208F90/70 209000/C0 2090C0/310 2093D0/310 2096E0/230
  209910/210 (`.data` 0x369150–0x369160, `.rodata` 0x37BC00–0x37BC30; 0x2096E0 has the
  matrix / vector template double copy — `docs/notes/batch68.md`, `batch108.md`)
- tu_00209B20: 209B20/140 209C60/180 209DE0/230 20A010/90 20A0A0/150
- tu_0020A1F0: 20A1F0/1E0 20A3D0/130 20A500/60 20A560/80 20A5E0/2A0 20A880/70
  20A8F0/90 20A980/100 20AA80/150

Neighbours in C: `src/tu_002081B0.c`, `src/tu_00204B00.c` before, `src/tu_0020ABD0.c`
after — read their types first; take prototypes from the C callers (`tools/refs.py`).
Report the borders (`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit
<unit>` first; every function you park gets one `tools/pragma_variants.py` run first;
list the data the C functions use (`tools/rodata_range.py --staging`).

Notes → `docs/notes/batch236.md`, one promotion list and one "Unit boundary" section
per staging file.
Commit: `tools/commit_batch.sh staging 236 "<what>" staging/<each file you wrote>.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [x] 238 | harness-only | the five rows after tu_00197AB0.c, 0x19AD10–0x19E2E0 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Five contiguous asm rows, 38 functions, 37 of them under 0x400, none in
`config/units.csv`. Check first which rows are one source file (as item 236 says) and
write one staging file per source file, named after its first row. Sizes (address/size,
hex):

- tu_0019AD10: 19AD10/80 19AD90/290 19B020/1F0 19B210/170 19B380/1E0 19B560/170
  19B6D0/350 (`.data` 0x363270–0x3632A0, `.rodata` 0x377B00–0x377B80, `.sdata`
  0x39BF90–0x39BFA8)
- tu_0019BA20: 19BA20/230 19BC50/140 19BD90/1A0 19BF30/120 19C050/3A0 19C3F0/1A0
  19C590/320 19C8B0/230 19CAE0/B0 19CB90/50 (`.rodata` 0x377B80–0x377BA0)
- tu_0019CBE0: 19CBE0/80 19CC60/80 19CCE0/10 19CCF0/100 19CDF0/D0 19CEC0/160
- tu_0019D020: 19D020/90 19D0B0/70 19D120/C0 19D1E0/40 19D220/40 19D260/B0
  (`.rodata` 0x377BA0–0x377BC0)
- tu_0019D310: 19D310/30 19D340/30 19D370/A0 19D410/A0 19D4B0/A0 19D550/100 19D650/E0
  19D730/320, then 19DA50/890 only with budget to spare

func_0019D220 is declared `u8` in SceneTitle.c and `u16` in tu_002F9D10.c — say what
the definition is. Report the borders, also whether tu_0019E2E0 (3 functions) belongs
to it (`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit <unit>` first;
every function you park gets one `tools/pragma_variants.py` run first; list the data
the C functions use (`tools/rodata_range.py --staging`).

Notes → `docs/notes/batch238.md`, one promotion list and one "Unit boundary" section
per staging file.
Commit: `tools/commit_batch.sh staging 238 "<what>" staging/<each file you wrote>.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

### [x] 240 | harness-only | the thirteen small rows before ObjAction.c, 0x2B6E30–0x2B9890 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Contiguous asm rows between `src/SceneStageSel.c` and `src/ObjAction.c`, 36 functions,
all under 0x400, none in `config/units.csv`, no data rows of their own in the file map.
Their borders are the file map's guesses: check first which rows are one source file
(as item 236 says; the same shape of function repeated per object kind is a hint, not
evidence) and write one staging file per source file, named after its first row. Sizes
(address/size, hex):

- tu_002B6E30: 2B6E30/80 2B6EB0/40 2B6EF0/120 2B7010/160 2B7170/120 2B7290/80
- tu_002B7310: 2B7310/2B0 — tu_002B75C0: 2B75C0/A0 2B7660/80 2B76E0/240 2B7920/80
- tu_002B79A0: 2B79A0/2E0 2B7C80/100 2B7D80/90 — tu_002B7E10: 2B7E10/300
- tu_002B8110: 2B8110/1C0 2B82D0/140 2B8410/40 2B8450/170
- tu_002B85C0: 2B85C0/40 2B8600/40 2B8640/F0 2B8730/C0 2B87F0/80
- tu_002B8870: 2B8870/280 — tu_002B8AF0: 2B8AF0/B0 2B8BA0/A0 2B8C40/90 2B8CD0/120
  2B8DF0/E0 2B8ED0/80
- tu_002B8F50: 2B8F50/2E0 — tu_002B9230: 2B9230/150 2B9380/120 2B94A0/80 —
  tu_002B9520: 2B9520/370

Types and prototypes from `src/ObjAction.c` and the C callers (`tools/refs.py`).
Report the borders (`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit
<unit>` first; every function you park gets one `tools/pragma_variants.py` run first;
list the data the C functions use (`tools/rodata_range.py --staging`).

Notes → `docs/notes/batch240.md`, one promotion list and one "Unit boundary" section
per staging file.
Commit: `tools/commit_batch.sh staging 240 "<what>" staging/<each file you wrote>.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

Older bullets (batches 60–216: parked functions with their leads, study candidates, header
candidates, chores) are in `docs/backlog_archive.md` — search it for a unit or function
name when an item is written; do not read it through.

- From batches 225–232 (the newest state; where an older bullet disagrees, this one
  holds): eleven new units in the build — tu_002691D0 (0x2691D0–0x277F50, the rows
  tu_002691D0 and tu_0026A1B0 joined, 12 of 25 C), the six board-game units tu_002889A0
  (3 of 3), tu_00288B80 (2 of 2), tu_00288D20 (1 of 3), tu_002890D0 (4 of 4), tu_00289490
  (13 of 13), tu_00289F90 (13 of 16), and tu_00277F50 (0x277F50–0x278E50, 16 of 16),
  tu_003524F0 (0x3524F0–0x352680, the save block, 6 of 6), tu_00352680 (the effect pool, 6
  of 6), tu_00352ED0 (11 of 11). Parked in this sitting: tu_002691D0 0x26A520 (99.0%) and
  0x270910 (98.4%, one residue: v0 / v1 of the record pointer's multiply), 0x276CA0
  (87.1%) / 0x277330 (85.0%, its twin; `opt_rotateloops off` fixes the colouring but
  leaves the main loop unrotated), 0x277A00 (48.5%); tu_00289F90 0x28A820 / 0x28A960 /
  0x28ADB0 (93.6–94.0%); tu_00288D20 0x288DB0 / 0x288F40 (99.0%, twins, a `lui` after an
  `sh`); tu_00278E50 0x278FD0 (99.4%); sc_ctrl 0x188A20 (87.0%) and 0x183F40 (70.2%, 0x810:
  stat-block register numbering and the spill choice); tu_001A1EB0 0x1A36D0 (88.7%); tu_00348540 0x348540
  (97.8%). Untried large in tu_002691D0: 0x2691D0 0x4D0, 0x2696A0 0xB10 VU0, the pairs
  0x26EBA0 / 0x26F750, 0x26B840 / 0x26D1D0 (0x1990, VU0), 0x270C00 / 0x273AA0 (0x2EA0,
  VU0; the unit's `.rodata` 0x38BC80–0x38BCF8 is their jump tables).
  **Groups of small rows nobody opened** (the best source, `docs/playbook.md` §3; after
  items 234–240; functions / bytes): 0x24A2C0–0x24E980 after tu_002488C0.c (32 / 0x46C0,
  28 under 0x400; the giant 0x24AAE0 0x1490); 0x102A50–0x104290 pad / multitap, plus
  main 0x1029F0 (34 / 0x18A0); 0x104290–0x107928 (89 / 0x3698, all under 0x400);
  0x1145F0–0x119208 between library islands (109 / 0x4C18, 108 under 0x400; check the
  compiler class first); 0x210220–0x211C00 before tu_00211C00.c (28 / 0x19E0);
  0x190780–0x191540 after Field.c (23 / 0xDC0); 0x31D9C0–0x31FC30 before saveload.c (32 /
  0x2270); 0x2DB8E0–0x2DD390 before StateShop.c (20 / 0x1AB0); 0x337D30–0x33BAB0 (19 /
  0x3D80); 0x17C2F0–0x181EC0 before sc_ctrl.c (31 / 0x5BD0); tu_0030B0B0 (14 / 0xF40);
  tu_0014FF00 (17 / 0x1120); tu_0015FFD0 (11 / 0x1140); tu_00221B50 (12 / 0x1720);
  tu_00143B80 (14 / 0x7C0); tu_0029D080 (13 / 0xA50); 0x23A040 / 0x23BAE0 (28 + 10);
  tu_001D34B0 (8 / 0x1DD0); tu_001B2E80 (6, VU0); 0x34A6A0–0x34D1E0 (16, mostly VU0);
  tu_0028AFD0 (2 large; owner of `.bss` 0x5BE144–0x5C1294 and very likely of D_0038C9F0).
  File map: `unknown_0036FF30` (`.data` 0x36FF30–0x36FF90, used by Field.c and MiniMap.c)
  and `unknown_0039A2D0` have no checked owners. Header candidate: func_001D1480's
  definition type against the local prototypes of tu_00257480.c and tu_002F3C20.c. Tool
  ideas: `tools/rodata_range.py` could say "used by no other unit: define it in C" for an
  extern the C file itself declares; `tools/mwcc_try.py` could print a warning when two
  stores to separate labels carry one value (it masks the labels). Study idea: parked loops
  whose body has block-local pointers live across calls (study 232's idiom 1) are used up;
  the open class is a counter in the HIGHER register without such locals (tu_00167600
  func_00168AD0).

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
