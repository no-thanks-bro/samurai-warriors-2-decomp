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

Last checkpoint: after batch 248 (2026-12-18; own verify PASS at 66.659%, 3982 functions, 156 C units; batches
241, 242, 244, 246 and 248 are in `git log`). **Stopped there — the user asked to finish
the round and wrap up; nothing is running.** Fourteen staging files wait for their
promotion (batches 242, 244, 246, 248: 122 matched functions that do not count yet), so
the next sitting opens with promotions: launch 243 (real build), 250 and 252 (harness,
different staging files) together; 254 when 250 or 252 has reported, 256 when the other
has; run the first checkpoint's own `tools/verify.sh` as soon as 243 has reported (no
real-build agent runs then), then launch 245; the checkpoint's report when four batches
have reported; 247 after 245; 249 after 247 (needs 250 and 252). A from-scratch report
always ends `NEEDS FABLE: yes — boundary`: write the decision under the promotion item
(`--only docs/queue.md` commit) before launching it. If the user names a number of rounds
or batches for the sitting, write it here at the start (8 batches = 243, 245, 247, 249 and
250, 252, 254, 256; the promotion of 254 / 256 is then the first real-build item of the
sitting after, written at the last checkpoint).
**This sitting (the user, 2026-12-18): 2 checkpoint intervals = 8 batches — 243, 245, 247,
249 and 250, 252, 254, 256 — then the wrap-up with the full handoff.**
Next free batch numbers: **251** (real-build lane, odd numbers), **258** (harness lane).

---

## Real-build lane

### [x] 243 | real build | promote the units of batches 242 and 244

Needs nothing more (241, 242 and 244 are committed). The harness lane writes other staging
files meanwhile (items 250–256 name their rows) and reads `staging/tu_00103060.c` — or
`src/tu_00103060.c` once you have promoted it.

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

### [ ] 245 | real build | promote the four staging files of batch 246

Needs: 243 ticked (246 is committed). The harness lane writes other staging files
meanwhile (items 250–256 name their rows); it reads `src/file.c`, `src/StateShop.c`,
`src/tu_0030BFF0.c` and `src/tu_002488C0.c` — if you change a prototype in a shared
header, say so in your notes.

Promote with `tools/promote.py` (guide §2), following `docs/notes/batch246.md` (promotion
lists, "Unit boundary") and these decisions (main session, after batch 246 — do not
re-open them; the sha1 gate is the judge of each, the fallback is named):

1. `staging/tu_0031FBB0.c` **joins saveload.c**: the four functions go to the top of
   `src/saveload.c`, the unit's text range becomes 0x31FBB0–0x323850 (data columns as they
   are), the four prototypes there become `(SaveLoad *s)` with saveload.c's own type (the
   staging file's `T31FBSl` is a view of it). Fallback: a unit of its own, **tu_0031FBB0**
   (0x31FBB0–0x31FC30).
2. `staging/tu_0031DDD0.c` is **one unit, tu_0031DDD0** (0x31DDD0–0x31EF00, the rows
   tu_0031DDD0, tu_0031DFC0, tu_0031E250, tu_0031E7F0), `.rodata` 0x398BA0–0x398BC0 from C
   (the jump table of func_0031EB60), func_0031E250 static. Fallback: the file map's rows
   (the file is marked at the row borders), the jump table in tu_0031E7F0's row. The
   prototypes SeManager.c and sc_ctrl.c declare differently: the definition's type goes
   into a header only if `tools/harness_all.py` and `tools/check_parked.sh` stay the same;
   else the local views stay. `TddEv` stays a local view of ev_config.c's state.
3. `staging/tu_0031EF00.c` is the unit **tu_0031EF00** (0x31EF00–0x31FBB0), data columns
   empty (D_00398BC0 is func_0031F0A0's and stays asm data), func_0031F0A0 / func_0031F300
   / func_0031F7A0 stay `INCLUDE_ASM`, all functions global for now.
4. `staging/tu_0031D9C0.c` is **the tail of tu_0030BFF0.c**: func_0031DC50 moves into
   `src/tu_0030BFF0.c` (its `T31D_*` macros are that file's `T315_*`), func_0031D9C0 is one
   more `INCLUDE_ASM` line, the unit's text range becomes 0x30BFF0–0x31DD00 (data columns
   as they are; D_00398940 stays asm data). Fallback: a unit of its own, **tu_0031D9C0**
   (0x31D9C0–0x31DD00). func_0031DC50's last parameter is `int` (the definition): change
   the line in `include/types.h` and drop tu_0030BFF0.c's `#define` only if
   `tools/harness_all.py` and `tools/check_parked.sh` stay the same.
5. The idioms of batch 246's notes ("New idioms") into guide §6;
   `tools/static_scan.py` / `tools/make_static.py` for each new unit;
   `staging/nonmatching/<Unit>/` moves to `nonmatching/`.
6. Tool steps (small, from batch 243's notes): `tools/promote.py` writes its
   NON-MATCHING comments in the short form (no doubled parentheses, no staging path);
   `tools/static_scan.py` leaves `staging/*.c` out unless asked. And:
   `tools/rodata_range.py --staging` says "no .rodata" for a file whose
   only `.rodata` is a switch's jump table (tu_0031DDD0); let it print the range
   `tools/mwcc_try.py --data` reports for the file.
7. As budget allows, in this order: func_0031F0A0 (0x1F0, tu_0031EF00; no VU0), then what
   items 241 / 243 left (`docs/notes/batch241.md`, `docs/notes/batch243.md`). None of
   batch 246's parked functions (0x31D9C0, 0x31F300) is retried here.

Notes → `docs/notes/batch245.md`.
Commit: `tools/commit_batch.sh build 245 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — commit after each promotion.

### [ ] 247 | real build | promote the four staging files of batch 248

Needs: 245 ticked (248 is committed).

Promote with `tools/promote.py` (guide §2), following `docs/notes/batch248.md` (promotion
lists, "Unit boundary") and these decisions (main session, after batch 248 — do not
re-open them; the sha1 gate is the judge of each, the fallback is named):

1. `staging/tu_002105B0.c` is the unit **tu_002105B0** (0x2105B0–0x210B60); the file map's
   row tu_00210220 is split at 0x2105B0. func_002106E0 / func_00210780 / func_00210890 /
   func_00210960 static. The prototypes other units declare differently (func_00210650 /
   func_00210670 / func_00210690 `int id` against `u16`, func_002105B0 `int` against `u8`):
   the definition's type goes into a header only if `tools/harness_all.py` and
   `tools/check_parked.sh` stay the same; else the local views stay.
2. `staging/tu_00210220.c` **joins tu_0020A1F0.c** as its last function (the unit's text
   range becomes 0x20A1F0–0x2105B0): T20AE gets the fields f8C (u16) / f90 (f32) and the
   walker view at 0x38 only if every C function of the unit still matches
   (`tools/mwcc_try.py --data` on the file); else func_00210220 goes in with casts to the
   staging file's view. Fallback: a unit of its own, **tu_00210220** (0x210220–0x2105B0).
3. `staging/tu_00210B60.c` is the unit **tu_00210B60** (0x210B60–0x211A80), data columns
   empty (its `.data` / `.sdata` / `.sbss` / `.bss` stay extern: four of its functions are
   still asm), func_00210CD0 global while func_00210E40 is asm, func_00210B60 /
   func_00210E40 / func_00211270 / func_002118E0 stay `INCLUDE_ASM`. The row tu_00211A80
   stays a row of its own.
4. `staging/tu_00190780.c` is the unit **tu_00190780** (0x190780–0x191540, the rows
   tu_00190780, tu_00190C90, tu_00190F10, tu_00191160), statics as its promotion list
   says. The merge into Field.c is **not** done here (it is a backlog bullet: it pays only
   when a function needs Field.c's statics).
5. The idioms of batch 248's notes ("New idioms") into guide §6;
   `tools/static_scan.py` / `tools/make_static.py` for each new unit;
   `staging/nonmatching/<Unit>/` moves to `nonmatching/`.
6. As budget allows, in this order: func_002118E0 (0x170, tu_00210B60), func_00211270
   (0x670, as a template — twin search in `src/` first), then what items 241 / 243 / 245
   left. None of batch 248's parked functions (0x1909B0, 0x190B60, 0x210B60, 0x210E40) is
   retried here.

Notes → `docs/notes/batch247.md`.
Commit: `tools/commit_batch.sh build 247 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — commit after each promotion.

### [ ] 249 | real build | promote the units of batches 250 and 252

Needs: 247, 250 and 252 ticked.

1. Promote the staging files batches 250 and 252 wrote with `tools/promote.py` (guide §2),
   following their notes (`docs/notes/batch250.md`, `docs/notes/batch252.md`: promotion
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
3. As budget allows: what items 241–247 left, then the largest pools (`tools/untried.py`).

Decisions (main session, after batches 250 and 252 — their notes' promotion lists; do not
re-open them, the sha1 gate is the judge, the fallback is named). Order: the four files
below, a commit after each.

- `staging/tu_00104290.c` is **one unit, tu_00104290** (0x104290–0x106300): the four file-map
  rows tu_00104290, tu_00104560, tu_00104F90, tu_00105100 become one row; data columns
  empty; the `.bss` 0x43FC10–0x46FC20 stays extern (`.bss` from C is not solved — name the
  file-map row after this unit as its likely owner, nothing else); the eight statics of its
  promotion list. Fallback: the join alone first, then the functions.
- `staging/tu_00106300.c` is the unit **tu_00106300** (0x106300–0x106C80; the border
  0x106300 stands, the row tu_00106C10_gs is split at 0x106C80; the unit drops
  `_cdvd_dma`), `.rodata` 0x3747B0–0x3747F0 and `.data` 0x35D6B0–0x35D6F8 from C. Fallback:
  the data columns empty with the data extern.
- `staging/tu_00106C80.c` is the unit **tu_00106C80** (0x106C80–0x107928), no data.
- `staging/tu_0030B0B0.c` is the unit **tu_0030B0B0** (0x30B0B0–0x30BFF0), no data.
- Prototypes: the lines of `include/types.h` that disagree with the definitions
  (func_00104B00 / func_00104E20 return `u64`; func_00107000 takes two `u64`;
  func_001072C0, func_00107790 .. func_00107830; func_0030B0B0 .. func_0030BC00) and the
  local ones in PartsSugo6.c / ModelSugo6.c / effect.c get the definitions' types only if
  `tools/harness_all.py` and `tools/check_parked.sh` stay the same — then the new units may
  include `types.h`; else they stay without it, as written. One header for the packet
  records both files define (T104Ot / T106Ot, T104Fill / T106Fill, the alloc inline) only
  if both files still match with it.

Notes → `docs/notes/batch249.md`.
Commit: `tools/commit_batch.sh build 249 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — commit after each promotion.

---

## Harness-only lane

### [x] 250 | harness-only | the four rows after the pad unit, 0x104290–0x106300 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Four contiguous asm rows after the pad / multitap rows (`staging/tu_00103060.c`, or
`src/tu_00103060.c` once item 243 has promoted it — read it and `docs/notes/batch244.md` for the family's idioms:
`volatile` words shared with an interrupt, register structs as u32 bitfields), 57
functions, all under 0x400, none in `config/units.csv`. Their borders are the file map's
guesses: check first which rows are one source file (calls both ways, shared private data,
one string pool, `.rodata` / `.sbss` order) and write one staging file per source file,
named after its first row. Batch 244 found that `.bss` 0x43FC10–0x46FC20 (D_0043FC10, a
0x30000-byte buffer, D_0046FC10 / D_0046FC14) is used by these rows and the next ones, not
by the pad unit. Sizes (address/size, hex):

- tu_00104290: 104290/90 104320/60 104380/D0 104450/60 1044B0/B0
- tu_00104560: 104560/40 1045A0/A0 104640/E0 104720/180 1048A0/B0 104950/150 104AA0/60
  104B00/70 104B70/60 104BD0/110 104CE0/70 104D50/60 104DB0/70 104E20/170
- tu_00104F90: 104F90/60 104FF0/50 105040/C0
- tu_00105100 (35 functions; by their sizes several families of one shape — write one of
  each family first, then stamp the rest): 105100/90 105190/20 1051B0/20 1051D0/A0
  105270/A0 105310/C0 1053D0/C0 105490/50 1054E0/30 105510/A0 1055B0/C0 105670/80
  1056F0/40 105730/A0 1057D0/C0 105890/80 105910/70 105980/A0 105A20/C0 105AE0/80
  105B60/80 105BE0/90 105C70/A0 105D10/C0 105DD0/80 105E50/40 105E90/50 105EE0/40
  105F20/A0 105FC0/C0 106080/80 106100/70 106170/A0 106210/D0 1062E0/20

They are called from many units and call Sony's libraries: take the prototypes from the C
units' declarations (`include/`, then a grep over `src/`), the SDK's usual types for the
library, and list every function whose callers disagree.

Report the borders (`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit
<unit>` first; every function you park gets one `tools/pragma_variants.py` run first;
list the data the C functions use (`tools/rodata_range.py --staging`); a `LABELS:` line of
`tools/mwcc_try.py` is a wrong store / load order: fix it.

Notes → `docs/notes/batch250.md`, one promotion list and one "Unit boundary" section
per staging file.
Commit: `tools/commit_batch.sh staging 250 "<what>" staging/<each file you wrote>.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

### [x] 252 | harness-only | the rows 0x106300–0x107928 and tu_0030B0B0 (staging)

Needs nothing; a second harness agent may write other staging files at the same time
(batch 250 writes the rows directly before the first group: 0x104290–0x106300).

Two groups, 46 functions, all under 0x400, none in `config/units.csv`. Check first which
rows are one source file (as item 250 says) and write one staging file per source file,
named after its first row (the units drop the suffixes `_cdvd_dma` and `_gs`). Sizes
(address/size, hex):

- Before the first library island (the engine's CD / DMA / GS front; `src/tu_00100DE0.c`,
  `src/tu_00100840.c` and `docs/notes/batch234.md` have the family's idioms; main at
  0x1029F0 calls func_00106AE0 / func_00106B60 / func_00106BA0) —
  tu_00106300_cdvd_dma: 106300/230 106530/140 106670/140 1067B0/70 106820/1A0 1069C0/D0
  106A90/50 106AE0/80 106B60/40 106BA0/30 106BD0/40; tu_00106C10_gs: 106C10/30 106C40/40
  106C80/90 106D10/40 106D50/E0; tu_00106E30: 106E30/1D0 107000/40 107040/40 107080/130
  1071B0/90 107240/80 1072C0/10 1072D0/20 1072F0/20 107310/1E0 1074F0/160 107650/140
  107790/40 1077D0/20 1077F0/40; tu_00107830: 107830/F8 (the last function before the
  library island — check its compiler class first, leave it if it is not MWCC code)
- Before `src/tu_0030BFF0.c` (font / text wrappers; types from `include/tu_0030BFF0.h` and
  `src/font.c`) — tu_0030B0B0: 30B0B0/90 30B140/40 30B180/40 30B1C0/10 30B1D0/50 30B220/A0
  30B2C0/C0 30B380/A0 30B420/E0 30B500/110 30B610/140 30B750/C0 30B810/3F0 30BC00/3F0
  (the last two may be twins — check before stamping). Decided earlier: the row is a
  file of its own (not part of tu_00300360.c before it; nothing ties it to
  tu_0030BFF0.c) — one staging file, `staging/tu_0030B0B0.c`.

Report the borders (`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit
<unit>` first; every function you park gets one `tools/pragma_variants.py` run first;
list the data the C functions use (`tools/rodata_range.py --staging`); a `LABELS:` line of
`tools/mwcc_try.py` is a wrong store / load order: fix it.

Notes → `docs/notes/batch252.md`, one promotion list and one "Unit boundary" section
per staging file.
Commit: `tools/commit_batch.sh staging 252 "<what>" staging/<each file you wrote>.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [x] 254 | harness-only | the rows before StateShop.c, 0x2DB8E0–0x2DD390, and what batch 242 left (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Two groups, 25 functions (3 of 0x400 and more), none in `config/units.csv`. Check first
which rows are one source file (as item 250 says) and write one staging file per source
file, named after its first row. Sizes (address/size, hex):

- Four rows before `src/StateShop.c` (types from it and from its headers) — tu_002DB8E0:
  2DB8E0/160 2DBA40/70 2DBAB0/180 2DBC30/50 2DBC80/50 2DBCD0/50; tu_002DBD20: 2DBD20/C0
  2DBDE0/30 2DBE10/150 2DBF60/2B0; tu_002DC210: 2DC210/2F0 2DC500/170; tu_002DC670:
  2DC670/10 2DC680/20 2DC6A0/580 2DCC20/20 2DCC40/380 2DCFC0/190 2DD150/200 2DD350/40.
  Say in the boundary section whether they are the head of StateShop.c.
- Two rows batch 242 did not reach (`docs/notes/batch242.md`: "Unit boundary" and "What
  remains"; one file per row, the static helper above its pickers; the parked
  `staging/nonmatching/tu_0024A750/func_0024A750.c` holds the motion-set views all three
  helpers use — or `nonmatching/tu_0024A750/` if item 243 moved it) — tu_0024BF70:
  24BF70/2D0 (static: func_0024C240 keeps t9 across its calls) 24C240/5B0; tu_0024C7F0:
  24C7F0/280 24CA70/760 (uses `.rodata` D_00389CA0) 24D1D0/190. The three small ones
  first; the two large ones as templates (`tools/gen_variants.py`) with budget to spare.
  func_0024A750 (44.3%) is not retried.

Report the borders (`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit
<unit>` first; every function you park gets one `tools/pragma_variants.py` run first;
list the data the C functions use (`tools/rodata_range.py --staging`); a `LABELS:` line of
`tools/mwcc_try.py` is a wrong store / load order: fix it.

Notes → `docs/notes/batch254.md`, one promotion list and one "Unit boundary" section
per staging file.
Commit: `tools/commit_batch.sh staging 254 "<what>" staging/<each file you wrote>.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

### [x] 256 | harness-only | three single rows: tu_0014FF00, tu_00143B80, tu_0029D080 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

Three asm rows, 44 functions, all under 0x400, none in `config/units.csv`. One staging
file per row unless the evidence says a row is the head or the tail of its neighbour (say
so in the boundary section; do not edit the neighbour's `src/` file). Sizes (address/size,
hex):

- tu_0014FF00 (between the rows of `src/tu_00147B30.c` and `src/tu_00151020.c` — types
  from both): 14FF00/110 150010/60 150070/10 150080/150 1501D0/B0 150280/B0 150330/180
  1504B0/E0 150590/D0 150660/320 150980/340 150CC0/20 150CE0/20 150D00/E0 150DE0/110
  150EF0/90 150F80/A0
- tu_00143B80 (before `src/font.c`): 143B80/70 143BF0/60 143C50/70 143CC0/A0 143D60/90
  143DF0/B0 143EA0/30 143ED0/B0 143F80/A0 144020/40 144060/1B0 144210/60 144270/40
  1442B0/90
- tu_0029D080 (between `src/PartsSugo6.c` and `src/SceneTitle.c`; the board game's types
  are in `include/sugoroku.h`): 29D080/B0 29D130/70 29D1A0/100 29D2A0/A0 29D340/C0
  29D400/D0 29D4D0/F0 29D5C0/110 29D6D0/90 29D760/100 29D860/160 29D9C0/A0 29DA60/70

Report the borders (`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit
<unit>` first; every function you park gets one `tools/pragma_variants.py` run first;
list the data the C functions use (`tools/rodata_range.py --staging`); a `LABELS:` line of
`tools/mwcc_try.py` is a wrong store / load order: fix it.

Notes → `docs/notes/batch256.md`, one promotion list and one "Unit boundary" section
per staging file.
Commit: `tools/commit_batch.sh staging 256 "<what>" staging/<each file you wrote>.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

Older bullets (batches 60–216: parked functions with their leads, study candidates, header
candidates, chores) are in `docs/backlog_archive.md` — search it for a unit or function
name when an item is written; do not read it through.

- From batches 241–248 (the newest state; where an older bullet disagrees, this one
  holds): **waiting in staging** (items 243 / 245 / 247 promote them): tu_00102A50 (11 of
  13), tu_00103060 (19 of 20), tu_0024A2C0 (7 of 7), tu_0024D360 (7 of 7), tu_0024DAA0 (2
  of 3), tu_0024DFE0 (7 of 8), tu_0031D9C0 (1 of 2), tu_0031DDD0 (14 of 14), tu_0031EF00
  (6 of 9), tu_0031FBB0 (4 of 4), tu_00190780 (21 of 23), tu_00210220 (1 of 1),
  tu_002105B0 (15 of 15), tu_00210B60 (7 of 11). Parked in this sitting (no retry without
  a new idea): tu_0027C110 0x288190 (99.6%) and 0x283830 (99.3%), PartsSugo6 0x2970C0
  (99.1%) — scheduling / operand order; in staging: 0x102BA0 (94.3%, a padding nop before
  a label), 0x102FF0 (86.7%), 0x1038F0 (87.8%, two saved registers swapped), 0x24E240
  (99.1%; untried: u32 e / f / g declared at the top), 0x24DB00 (83.0%; cases 0–2 match
  only under `#pragma opt_propagation off` — fine as the final form if case 3 is solved),
  0x24A750 (44.3%), 0x31D9C0 (84.7%), 0x31F300 (77.7%), 0x1909B0 (90.5%) and 0x190B60
  (82.9%, one missing `andi 0xFF` in the inner loop), 0x210B60 (21.5%), 0x210E40 (34.7%
  with func_00210CD0 static). Not attempted: 0x24BF70 / 0x24C240 / 0x24C7F0 / 0x24CA70 /
  0x24D1D0 (item 254), 0x31F0A0 (item 245), 0x2118E0 / 0x211270 (item 247); VU0, left for
  later: 0x31F7A0, 0x211A80 (the row tu_00211A80; whether it joins tu_00210B60 is open).
  Untried from item 241's FPU list: PartsSugo6 0x29B250 (its `.data` 0x36CB20–0x36CB4C and
  `.sdata` 0x39C188–0x39C18E lie just past the unit's ranges and grow with it),
  MotionManager 0x172DD0 / 0x178440, tu_002BBF00 0x2BEE40, tu_0027C110 0x27FCE0. The
  float-before-ints sweep of the parked files found no member (class closed).
  Build: `config/symbol_addrs.txt` lists `D_0039C140` and `configure.py`'s
  add_unlinked_data_refs turns it into an absolute entry (PartsSugo6's ps_badge template,
  read by the asm func_002916A0) — accepted at the checkpoint (opt-in, sha1 OK); take the
  line out when func_002916A0 is C. Merge candidates, not done: tu_00190780 and
  tu_00191540 into Field.c (`docs/notes/batch248.md`, "Unit boundary" — it pays only when
  a function needs Field.c's statics). cmnparts func_001B2820 must stay global (static, it
  is inlined into func_001B2840). Groups of small rows still unopened after items 250–256
  (`tools/rows.py <start>-<end>` prints a group): 0x1145F0–0x119208 (109 / 0x4C18, check
  the compiler class first), 0x17C2F0–0x181EC0 before sc_ctrl.c (31 / 0x5BD0),
  0x337D30–0x33BAB0 (19 / 0x3D80), 0x23A040 / 0x23BAE0 (28 + 10), tu_00221B50 (12, 3
  large), tu_0015FFD0 (11, 1 large), tu_001D34B0 (8), and the rest of the list two bullets
  down.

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
