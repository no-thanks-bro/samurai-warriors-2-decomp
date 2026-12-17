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

Last checkpoint: after batch 239 (2026-12-17; own verify PASS at 66.316%, 3978
functions, 156 C units; batches 233–240 are in `git log`). **Stopped there — the
sitting's 8 batches (two checkpoint intervals, as the user asked) are done, nothing is
running, nothing waits in staging.** The standing interval is 4 batches. First when the
user says "continue": launch 241 (real build), 242 and 244 (harness, different staging
files) together; 246 when 242 or 244 has reported, 248 when the other has; run the first
checkpoint's own `tools/verify.sh` as soon as 241 has reported (no real-build agent runs
then), then launch 243 (needs 241, 242 and 244); the checkpoint's report when four
batches have reported; 245 when 243 and 246 have reported; 247 after 245 (needs 248). A
from-scratch report always ends `NEEDS FABLE: yes — boundary`: write the decision under
the promotion item (`--only docs/queue.md` commit) before launching it. If the user names
a number of rounds or batches for the sitting, write it here at the start (8 batches =
241–248; 12 batches = write two more pairs from the backlog's list of row groups as the
harness reports come in, `docs/playbook.md` §3).
Next free batch number: **249**.

---

## Real-build lane

### [ ] 241 | real build | the open units' untried functions without VU0 (needs no staging file)

The harness lane writes the rows 0x24A2C0–0x24E980 (242) and 0x102A50–0x104290 (244),
later 0x31D9C0–0x31FC30 (246), 0x210220–0x211C00 and 0x190780–0x191540 (248); it reads
`src/tu_002488C0.c`, `src/tu_0024EDC0.c`, `src/file.c`, `src/tu_0030BFF0.c`,
`src/saveload.c`, `src/Field.c`, `src/tu_00211C00.c` — do not work in those units in this
item. If you change a prototype in a shared header, say so in your notes.

**For each function first a twin search in `src/`** (the same calls, constants and table
shapes). Cap 6 runs per function; every function that stays asm gets its file in
`nonmatching/<unit>/`. Batches 233–239's idioms are in guide §6.

1. Header step (small): `src/ScenePreBattle.c` declares func_001A5660 .. func_001A5900 as
   `void`, the definitions in tu_001A1EB0 return `int` (tu_0019D020.c has local
   `int (int ch)` prototypes of func_001A5660 .. func_001A5C80). One shared declaration
   with the definitions' types, only if `tools/harness_all.py` and
   `tools/check_parked.sh` stay the same; else the local views stay.
2. Sweep (one scan, then at most one run per hit): parked files at 95% and more whose
   residual is one `mov.s f13, f12` (or another float argument move) on the wrong side of
   the loads of a callee's int arguments. Give that callee's prototype its floats **before**
   the trailing ints (batch 239: PartsSugo6 func_0028CF00, func_0028D020 — the parked
   function matched with no other change). The callee's other C callers must still match.
3. Functions without VU0 or FPU first, as templates (`tools/gen_variants.py`), as far as
   the budget goes — say in your notes where you stopped:
   - tu_0027C110: 0x286110 0x780, 0x288190 0x810 (no calls), then 0x283830 0xD90.
   - cmnparts: 0x1AF330 0x5F0 (no calls), 0x1AEAF0 0x700.
   - PartsSugo6: 0x2962F0 0x940 (`docs/notes/batch239.md` lists what is left of the unit).
4. With budget left, FPU only: PartsSugo6 0x2970C0 0x750, 0x29B250 0x7C0; MotionManager 0x172DD0 0x5B0, 0x178440 0x660; tu_002BBF00 0x2BEE40
   0x880; tu_0027C110 0x27FCE0 0x840.

Notes → `docs/notes/batch241.md` (what is left per unit).
Commit: `tools/commit_batch.sh build 241 "<what>"` — commit after each unit.

### [ ] 243 | real build | promote the units of batches 242 and 244

Needs: 241, 242 and 244 ticked.

1. Promote the staging files batches 242 and 244 wrote with `tools/promote.py` (guide §2),
   following their notes (`docs/notes/batch242.md`, `docs/notes/batch244.md`: promotion
   lists, "Unit boundary") and the main session's decisions under this item; without them
   each unit is its file-map row. Joined rows go in directly; the join alone first only if
   the direct promotion does not build. The sha1 gate is the judge, fall back to the file
   map's rows. A `LABELS:` line of `tools/mwcc_try.py` on a staging file is settled before
   the promotion. Data ranges only where `tools/rodata_range.py <unit>` says every user is
   C; `.bss` / `.sbss` stay extern; `staging/nonmatching/<Unit>/` moves to `nonmatching/`;
   idioms into guide §6; `tools/static_scan.py` / `tools/make_static.py` for each new unit.
2. Prototypes: the definition's type goes into a shared header only where
   `tools/harness_all.py` and `tools/check_parked.sh` stay the same; a unit that changes
   keeps its local view.
3. As budget allows: what item 241 left (`docs/notes/batch241.md`).

Decision (main session, after batch 244 — `docs/notes/batch244.md`): the two units are
the file map's rows, **tu_00102A50** (0x102A50–0x103060) and **tu_00103060**
(0x103060–0x104290, the unit drops `_pad_multitap`); main (row tu_001029F0) stays its own
asm row. Pad record type: first make `Pad68` in `include/types.h` a name for the pad
unit's full record (T103Pad / T103Flags moved into a header) and run
`tools/harness_all.py` + `tools/check_parked.sh`; if every unit and parked score stays the
same, that is the declaration; if anything changes, tu_00103060.c stays free of
`types.h` with its local type. The file map's `.bss` row of the pad unit ends at
0x43FC10 (the rest, 0x43FC10–0x46FC20, becomes a row of its own without an owner):
correct it only if the build stays sha1 OK, else leave the row and say so in the notes.
The three parked functions (0x102BA0, 0x102FF0, 0x1038F0) are not retried here.

Decision (main session, after batch 242 — `docs/notes/batch242.md`, promotion list): four
units, as the staging files are: **tu_0024A2C0** (0x24A2C0–0x24A750), **tu_0024D360**
(0x24D360–0x24DAA0, the rows tu_0024D360 + tu_0024D480), **tu_0024DAA0**
(0x24DAA0–0x24DFE0, func_0024DB00 stays `INCLUDE_ASM`) and **tu_0024DFE0**
(0x24DFE0–0x24E980, the rows tu_0024DFE0 + tu_0024E5C0; func_0024DFE0 / func_0024E100
static, the parked func_0024E240 stays asm and calls them). The two joins go in directly;
the sha1 gate is the judge, fall back to the file map's rows. The rows tu_0024A750,
tu_0024BF70 and tu_0024C7F0 stay asm rows. Data columns empty (D_0039C6A4 and D_0036C370
stay extern; the asm data stays in the build as in batch 240 — the sha1 line confirms it).
func_001CEF70: give `effect.h` the type of effect.c's definition if it returns the effect
and `tools/harness_all.py` + `tools/check_parked.sh` stay the same; else tu_0024A2C0.c
keeps its local prototype. Order: batch 244's two units first, then these four; none of
the parked functions of 242 / 244 is retried in this item.

Notes → `docs/notes/batch243.md`.
Commit: `tools/commit_batch.sh build 243 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — commit after each promotion.

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [ ] 245 | real build | promote the units of batch 246, then large functions

Needs: 243 and 246 ticked.

1. Promote batch 246's staging files (`docs/notes/batch246.md`) as item 243 steps 1 and 2
   describe, with the main session's decisions under this item.
2. As budget allows: what items 241 / 243 left.

Notes → `docs/notes/batch245.md`.
Commit: `tools/commit_batch.sh build 245 "<what>" staging/<each promoted file>.c` — commit
after each promotion.

### [ ] 247 | real build | promote the units of batch 248, then large functions

Needs: 245 and 248 ticked. The last batch of a sitting of 8.

1. Promote batch 248's staging files (`docs/notes/batch248.md`) as item 243 steps 1 and 2
   describe, with the main session's decisions under this item.
2. As budget allows: what items 241 / 243 / 245 left, then the largest pools
   (`tools/untried.py`).

Notes → `docs/notes/batch247.md`.
Commit: `tools/commit_batch.sh build 247 "<what>" staging/<each promoted file>.c` — commit
after each promotion.

---

## Harness-only lane

### [x] 242 | harness-only | the nine rows after tu_002488C0.c, 0x24A2C0–0x24E980 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Nine contiguous asm rows between `src/tu_002488C0.c` and `src/tu_0024EDC0.c`, 32
functions, 28 of them under 0x400, none in `config/units.csv`. Their borders are the file
map's guesses: check first which rows are one source file (calls both ways, shared private
data, one string pool, `.rodata` / `.sbss` order) and write one staging file per source
file, named after its first row. Sizes (address/size, hex):

- tu_0024A2C0: 24A2C0/B0 24A370/D0 24A440/C0 24A500/80 24A580/110 24A690/70 24A700/50
  (`.sbss` 0x39C6A4)
- tu_0024A750: 24A750/390, then 24AAE0/1490 is **not** part of this item (leave its asm
  placeholder) (`.rodata` 0x389C98–0x389CA0)
- tu_0024BF70: 24BF70/2D0 24C240/5B0
- tu_0024C7F0: 24C7F0/280 24CA70/760 24D1D0/190 (`.rodata` 0x389CA0–0x389CB0)
- tu_0024D360: 24D360/120 — tu_0024D480: 24D480/350 24D7D0/1D0 24D9A0/60 24DA00/10
  24DA10/10 24DA20/80
- tu_0024DAA0: 24DAA0/30 24DAD0/30 24DB00/4E0 (`.data` 0x36C370–0x36C390)
- tu_0024DFE0: 24DFE0/120 24E100/140 24E240/380 — tu_0024E5C0: 24E5C0/200 24E7C0/60
  24E820/120 24E940/30 24E970/10

The functions of 0x400 and more (0x24C240, 0x24CA70, 0x24DB00) come last, with budget to
spare.

Report the borders (`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit
<unit>` first; every function you park gets one `tools/pragma_variants.py` run first;
list the data the C functions use (`tools/rodata_range.py --staging`); a `LABELS:` line of
`tools/mwcc_try.py` is a wrong store / load order: fix it.

Notes → `docs/notes/batch242.md`, one promotion list and one "Unit boundary" section
per staging file.
Commit: `tools/commit_batch.sh staging 242 "<what>" staging/<each file you wrote>.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

### [x] 244 | harness-only | the pad / multitap rows after file.c, 0x102A50–0x104290 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Two asm rows of small functions, 33 functions, none in `config/units.csv`; `src/file.c`
and the row tu_001029F0 (main, 0x1029F0/60, one function) lie before them. Check the
border between the two rows and whether main belongs to the first (write it there if so).
Name the files `staging/tu_00102A50.c` and `staging/tu_00103060.c` (the unit drops
`_pad_multitap`). Sizes (address/size, hex):

- tu_00102A50: 102A50/60 102AB0/80 102B30/20 102B50/50 102BA0/160 102D00/80 102D80/C0
  102E40/50 102E90/100 102F90/40 102FD0/20 102FF0/40 103030/30 (`.sbss` 0x39C400, `.bss`
  0x43F4A0–0x43F500)
- tu_00103060: 103060/120 103180/E0 103260/40 1032A0/190 103430/50 103480/90 103510/120
  103630/90 1036C0/C0 103780/90 103810/10 103820/D0 1038F0/4E0 103DD0/110 103EE0/100
  103FE0/70 104050/90 1040E0/30 104110/E0 1041F0/A0 (`.sbss` 0x39C404–0x39C418, `.bss`
  0x43F500–0x46FC20)

They are called from almost every unit and call Sony's libpad / libmtap: take the
prototypes from the C units' declarations (`include/`, then a grep over `src/`), the SDK's
usual types for the library, and list every function whose callers disagree.
`docs/notes/batch234.md` (the engine's front) has the idioms of this family: `volatile`
words shared with an interrupt, register structs as u32 bitfields.

Report the borders (`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit
<unit>` first; every function you park gets one `tools/pragma_variants.py` run first;
list the data the C functions use (`tools/rodata_range.py --staging`); a `LABELS:` line of
`tools/mwcc_try.py` is a wrong store / load order: fix it.

Notes → `docs/notes/batch244.md`, one promotion list and one "Unit boundary" section
per staging file.
Commit: `tools/commit_batch.sh staging 244 "<what>" staging/<each file you wrote>.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [ ] 246 | harness-only | the eight rows before saveload.c, 0x31D9C0–0x31FC30 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Eight contiguous asm rows between `src/tu_0030BFF0.c` and `src/saveload.c`, 32 functions,
all under 0x400, none in `config/units.csv`. One of them is BriefingCmnParts.c by its
`__FILE__` string: check first how far that file reaches, and which other rows are one
source file (as item 242 says); one staging file per source file, named after its first
row (`staging/BriefingCmnParts.c` for that one). Sizes (address/size, hex):

- tu_0031D9C0: 31D9C0/290 31DC50/B0 (`.rodata` 0x398940–0x398B80)
- BriefingCmnParts.c: 31DD00/50 31DD50/20 31DD70/60 (`.rodata` 0x398B80–0x398BA0, `.bss`
  0x5EC5DC)
- tu_0031DDD0: 31DDD0/A0 31DE70/70 31DEE0/10 31DEF0/90 31DF80/40
- tu_0031DFC0: 31DFC0/140 31E100/150 — tu_0031E250: 31E250/3B0 31E600/1F0
- tu_0031E7F0: 31E7F0/1B0 31E9A0/120 31EAC0/80 31EB40/20 31EB60/3A0 (`.rodata`
  0x398BA0–0x398BC0)
- tu_0031EF00: 31EF00/1A0 31F0A0/1F0 31F290/70 31F300/2B0 31F5B0/90 31F640/160 31F7A0/190
  31F930/1D0 31FB00/B0 (`.rodata` 0x398BC0–0x398C10)
- tu_0031FBB0: 31FBB0/30 31FBE0/30 31FC10/10 31FC20/10

Types from `include/tu_0030BFF0.h`, `src/ScenePreBattle.c` and the C callers.

Report the borders (`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit
<unit>` first; every function you park gets one `tools/pragma_variants.py` run first;
list the data the C functions use (`tools/rodata_range.py --staging`); a `LABELS:` line of
`tools/mwcc_try.py` is a wrong store / load order: fix it.

Notes → `docs/notes/batch246.md`, one promotion list and one "Unit boundary" section
per staging file.
Commit: `tools/commit_batch.sh staging 246 "<what>" staging/<each file you wrote>.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

### [ ] 248 | harness-only | two groups of small rows: 0x210220–0x211C00 and 0x190780–0x191540 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Two groups of contiguous asm rows, 51 functions, all but one under 0x400, none in
`config/units.csv`. Check first which rows are one source file (as item 242 says) and
write one staging file per source file, named after its first row. Sizes (address/size,
hex):

- Between `src/tu_0020A1F0.c` (or `src/tu_0020ABD0.c` if the join fell back) and
  `src/tu_00211C00.c` — tu_00210220: 210220/390 2105B0/20 2105D0/20 2105F0/20 210610/20
  210630/20 210650/20 210670/20 210690/20 2106B0/30; tu_002106E0: 2106E0/A0 210780/110
  210890/D0 210960/70 2109D0/60 210A30/130; tu_00210B60: 210B60/170 210CD0/90 210D60/C0
  210E20/20 210E40/250 211090/80 211110/A0 2111B0/C0 2118E0/170 211A50/30, then 211270/670
  only with budget to spare (`.data` 0x369190–0x3693E0, `.sdata` 0x39C0D8, `.sbss`
  0x39C5F4, `.bss` 0x584410–0x58D384); tu_00211A80: 211A80/180 (`.rodata`
  0x37BCF0–0x37BD30)
- After `src/Field.c` — tu_00190780: 190780/60 1907E0/B0 190890/80 190910/A0 1909B0/130
  190AE0/80 190B60/130; tu_00190C90: 190C90/180 190E10/80 190E90/80; tu_00190F10:
  190F10/30 190F40/10 190F50/90 190FE0/80 191060/10 191070/80 1910F0/70; tu_00191160:
  191160/180 1912E0/140 191420/90 1914B0/30 1914E0/30 191510/30

Report the borders (`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit
<unit>` first; every function you park gets one `tools/pragma_variants.py` run first;
list the data the C functions use (`tools/rodata_range.py --staging`); a `LABELS:` line of
`tools/mwcc_try.py` is a wrong store / load order: fix it.

Notes → `docs/notes/batch248.md`, one promotion list and one "Unit boundary" section
per staging file.
Commit: `tools/commit_batch.sh staging 248 "<what>" staging/<each file you wrote>.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

Older bullets (batches 60–216: parked functions with their leads, study candidates, header
candidates, chores) are in `docs/backlog_archive.md` — search it for a unit or function
name when an item is written; do not read it through.

- From batches 233–240 (the newest state; where an older bullet disagrees, this one
  holds): units new in the build: tu_00100240, tu_00100840, tu_00100DE0 (complete),
  tu_00208760, tu_00208B40, tu_00208D40, tu_00208EC0, tu_00209B20 (complete),
  **tu_0020A1F0** (the old tu_0020ABD0 with the row before it), tu_0019AD10, tu_0019CBE0
  (complete), tu_0019BA20 (8 of 10), tu_0019D020 (14 of 15),
  and the six fight-routine units tu_002B6E30, tu_002B75C0, tu_002B79A0, tu_002B8110,
  tu_002B8AF0, tu_002B9230 (complete). Parked in this
  sitting: tu_0034D1E0 0x351000 (97.0%, loop 2's register numbers); PartsSugo6 0x298590
  (96.6%, the prologue's materialised address);
  tu_0019BA20 0x19C3F0 (99.0%, the order of two induction steps) and 0x19C050 (82.8%);
  tu_0019D020 0x19D730 (96.0%); tu_002691D0 0x26EBA0 (46.4%, right logic; its twin 0x26F750
  untried — no retry without a new idea); MotionManager 0x177CB0 (69.6%, hoisted
  constants). SgPl (sugoroku.h) probably starts 8 bytes earlier, at 0x2E48.
  Groups of small rows still unopened after items 242–248: 0x104290–0x107928 (89 /
  0x3698), 0x1145F0–0x119208 (109 / 0x4C18, check the compiler class first),
  0x2DB8E0–0x2DD390 (20), tu_0014FF00 (17), tu_0030B0B0 (14), tu_00143B80 (14) and the
  rest of the list in the next bullet. tu_0019E2E0 (3) stays a row of its own.

- From batches 225–232 (where an older bullet disagrees, this one holds): eleven new units in the build — tu_002691D0 (0x2691D0–0x277F50, the rows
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
