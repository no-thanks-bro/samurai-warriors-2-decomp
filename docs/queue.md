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

Last checkpoint: after batch 184 (2026-12-12; own verify PASS at 49.133%, 3241
functions, 106 C units; batches 177–184 are in `git log`).
**This sitting (started 2026-12-12, a new chat): the user asked for 2 checkpoints /
rounds, about 8 batches, then stop and wrap up by yourself.** The eight batches are
185–192: real build 185, 187, 189, 191; harness 186, 188, 190, 192. Launch order: 185
+ 186 + 188 together; 190 when 186 or 188 has reported, 192 when the other has; 187
when 185 and 186 have reported; first checkpoint (own verify, report) when 187 has
reported; 189 when 187 and 188 have reported; 191 when 189 and 190 have reported —
191 also promotes 192's staging files if 192 has reported by then (the main session
writes that step under item 191), otherwise they wait for the next sitting. After
191: final checkpoint, full handoff, stop. A from-scratch report always ends
`NEEDS FABLE: yes — boundary`: write the decision under the promotion item
(`--only docs/queue.md` commit) before launching it.
Next free batch number: **199** (193 — the next sitting's first real-build item, large
functions of the units promoted in this sitting — is written at the final checkpoint;
194–198 are written out below).

---

## Real-build lane

### [x] 185 | real build | tu_00167600's remainder, linkage of the unswept units, parked functions with new linkage (needs no staging file)

The harness lane writes `staging/tu_00341060.c`, `staging/tu_003498E0.c`,
`staging/tu_0033BAB0.c` (186) and `staging/tu_002C2160.c` (188) while you work; if
you change a prototype in a shared header, say so in your notes. In this order, as
far as the budget goes:

1. **tu_00167600's remainder** (the unit is in the build since batch 184 with the
   file map's row 0x167600–0x16B1C0: 17 of 30 C, nine callees static; sizes and
   state from `tools/funcasm.py --unit tu_00167600`; `docs/notes/batch183.md` and
   `batch184.md` have its types and idioms): the parked 0x169A70 (97.3%) and
   0x1676C0 (95.5%) once more, at most 3 runs each (0x16A420 64.9% only with a new
   idea); then the ten functions nobody wrote, smallest first — the VU0 ones under
   0x400 (0x1692B0 0xA0, 0x16A740 0xE0, 0x16A910 0x130, 0x16AA40 0x160; forms in
   `include/vu0.h` and the matched VU0 functions of tu_0033F050.c /
   tu_00343F40.c), then the FPU / recursive ones under 0x400. 0x169C30 0x570,
   0x168AD0 0x7E0 and 0x167AD0 0x1000 only if everything else of this item is
   done.
2. **The boundary of tu_00167600** (brief §5; not checked yet): tu_001652F0 before
   it (10 functions; it calls func_0016AF20 / func_00169350; `.data`
   0x362F10–0x363010, `.rodata` 0x376ED0–0x376F08) and tu_0016B1C0 after it (7
   functions; this unit calls its func_0016B230) — one file, two or three? Look
   for a callee that must be static for a caller in the neighbour row, and at the
   order of the three rows' data. Report what you find in the notes ("Unit
   boundary"); change no row in this item.
3. **Linkage of the units the scan did not sweep** (batches 177 / 179 swept the
   units that have parked files): run `tools/static_scan.py` over every other C
   unit, apply with `tools/make_static.py` one unit at a time, keep a unit's change
   only if `tools/harness_all.py` shows the unit still matching completely and
   `tools/check_parked.sh` shows no score getting worse. Then the 15 candidates
   that a shared header declares (`docs/notes/batch179.md` "What remains"): move
   the header line into the unit and make the function static where the same two
   checks stay clean. Cap: about 60 tool calls for this step; list what became
   static and what had to stay global (that is linkage evidence) in the notes.
4. **Parked functions whose callees got the original's linkage in batches 177 /
   179** — one fresh look, at most 3 runs each: StateShop func_002DEA60 (99.8%
   since batch 184, one instruction left: the operand order of a `bne v1, a1` —
   guide §6 "Batch 87" has the operand / evaluation-order rule), StateShop
   func_002DF5C0 (76.4%), tu_00147B30 func_0014F880 (81.2%; its callee
   func_0014F720 is the lead its parked file names). tu_001E2F60 func_001E8BE0
   (93.9% after batch 184's three runs, two register differences) not again.
5. As budget allows, one run each, the three cheap forms of the last sitting on the
   parked files that fit (grep the parked headers; at most 6 functions in all): a
   Chara / object word read through its pad array instead of a cast view where the
   miss is an address kept in a register (batch 183, idiom 6); a scratchpad pointer
   read through the SPR macro in every expression instead of a local where the
   miss is a GPR / FPR swap (batch 183, idiom 1); an index written `[(u32)k]` where
   ours strength-reduces a loop the original does not (batch 181).

Not for this item (no lead): tu_0033BE60's four parked (98.5 / 98.5 / 98.7 / 88.5%),
tu_00346AD0's two (99.6 / 98.8%), tu_00348540's 0x348540 (93.4%), tu_001F5F00's
0x1F6A10 (77.2%), the two switch-of-stores giants tu_002F9D10 0x2F9D10 and
tu_002ED2E0 0x2ED2E0 (a batch of their own with a generator, backlog).

Commit: `tools/commit_batch.sh build 185 "<what>"`.

### [x] 187 | real build | promote the hit-system rows, tu_003498E0 and tu_0033BAB0

Needs: 185 and 186 ticked.

Decisions (main session, after batch 186's report; evidence in
`docs/notes/batch186.md`, "Unit boundary" sections — follow its merge steps):
the four file-map rows 0x341060–0x342260 (tu_00341060, tu_003412E0, tu_00341980,
tu_00341D40) are **one source file, the C unit tu_00341060** (their `.rodata` lies in
the reverse of the users' text order, which one file's declaration order gives) —
merge the rows alone first (sha1 OK, the same progress number), then the C; fall
back to the narrowest merge that matches. tu_0033F050.c does **not** join (both
readings build the same; it stays the unit it is). The `.bss` row
`unknown_005F2C50` (0x5F2C50–0x5F3150) gets the owner tu_00341060 in the file map.
tu_003498E0 is a unit of its own (rope code for tu_001E2F60, not tu_00348540.c's
tail); tu_0033BAB0 is a unit of its own. Batch 186 matched 15 of 17; the two parked
(0x349C10 97.4%, 0x34A040 98.3%, register numbering only) get no retry without a
new idea — so step 2 below has nothing left but one declaration-permutation run
each, and the budget goes to step 3.

1. Promote `staging/tu_00341060.c`, `staging/tu_003498E0.c` and
   `staging/tu_0033BAB0.c` (batch 186) with `tools/promote.py` (guide §2),
   following the promotion lists and the "Unit boundary" sections of
   `docs/notes/batch186.md`. The main session writes its boundary decisions under
   this item before it is launched (one file 0x33F050–0x342260 with tu_0033F050.c,
   one unit for the four rows, or four units; tu_003498E0 on its own or as
   tu_00348540.c's tail; tu_0033BAB0 on its own or as tu_0033BE60.c's front);
   without such a line each staging file is a unit of its own with the file map's
   rows. A boundary change is made alone first (the row changes: sha1 OK, the same
   progress number), then the C; the sha1 gate is the judge, fall back to the file
   map's rows. The `.bss` row `unknown_005F2C50` (0x5F2C50–0x5F3150, split off in
   batch 181) gets its owner from the notes if they name one. A prototype conflict
   the notes list gets one shared declaration if `tools/harness_all.py` and
   `tools/check_parked.sh` show no unit or parked score getting worse, otherwise
   local ones; `staging/nonmatching/<Unit>/` moves to `nonmatching/`; idioms into
   guide §6; `tools/static_scan.py` / `tools/make_static.py` for each new unit.
2. What batch 186 left of the three files, smallest first (0x341520 0x460 VU0,
   0x349C10 0x430 VU0 and 0x34A040 0x660 VU0 as templates, a twin search in `src/`
   before each).
3. As budget allows: what item 185 did not reach (`docs/notes/batch185.md` "For the
   next review").

Commit: `tools/commit_batch.sh build 187 "<what>" staging/tu_00341060.c staging/tu_003498E0.c staging/tu_0033BAB0.c`
(add the `staging/nonmatching/<Unit>` directories that exist; a parked file that
matches during the batch: `git rm` its staging copy and name that path too).

**CHECKPOINT after four batches of the sitting have reported (185, 186, 188 and 187
or 190 — every 4 batches).** Items below may be revised at the checkpoint.

### [x] 189 | real build | promote tu_002C2160, then its large functions

Needs: 187 and 188 ticked.

Decision (main session, after batch 188's report): the unit is the file map's row
0x2C2160–0x2CDB80 as it stands — neither neighbour shares data with it. The
`config/units.csv` row the notes give is
`tu_002C2160,c,0x2C2160-0x2CDB80,0x38E8A0-0x38E900,,` (the two jump tables; confirm
with `tools/rodata_range.py tu_002C2160`, the sha1 gate is the judge, fall back to no
data range). The two prototype conflicts of `docs/notes/batch188.md`
(func_002C2810's `int c`, func_0031B090's `int lv`): first the shared declaration,
`tools/harness_all.py` + `tools/check_parked.sh`; if any unit or parked score
changes, each unit keeps its own local one. Batch 188 matched 35 of the 40 small
functions, parked 4 (0x2C2AA0 96.1%, 0x2C44C0 / 0x2C4840 94.6%, 0x2C4DA0 85.1% — no
retry without a new idea) and did not try 0x2C7B50 0x370 FPU: take it first in
step 2.

1. Promote `staging/tu_002C2160.c` (batch 188) as a new C unit with
   `tools/promote.py` (guide §2), following the promotion list and the "Unit
   boundary" section of `docs/notes/batch188.md` (the main session writes a
   boundary decision under this item if the report asks for one; without it the
   unit is the file map's row 0x2C2160–0x2CDB80). The unit has its own `.data`
   (0x36CE90–0x36D100), `.rodata` (0x38E520–0x38E990) and `.bss`
   (0x5C4D50–0x5C50F0) rows: give the C object a data range only where
   `tools/rodata_range.py tu_002C2160` says every user is C; otherwise the data
   stays asm and the functions use externs. A prototype conflict gets one shared
   declaration if `tools/harness_all.py` and `tools/check_parked.sh` show no unit
   or parked score getting worse, otherwise local ones;
   `staging/nonmatching/tu_002C2160/` moves to `nonmatching/`; idioms into guide
   §6; `tools/static_scan.py` / `tools/make_static.py` for the unit.
2. The unit's large functions as templates, smallest first, a twin search in `src/`
   before each (ScenePreBattle.c and tu_002BBF00.c are the likely relatives):
   0x2C2FA0 0x420, 0x2C3610 0x480, 0x2CD120 0x4B0, 0x2CA5A0 0x4D0, 0x2C8960 0x540,
   0x2C8410 0x550, 0x2CAA70 0x560, 0x2CD5D0 0x5B0, 0x2C3E80 0x5E0, 0x2C2160 0x6B0
   — leave out what batch 188 already did; the nine above 0x700 are for a later
   item.
3. Tool fix, a few minutes, any time in the batch (first checkpoint of the sitting,
   from `docs/notes/batch185.md` "For the next review"): `tools/make_static.py`'s
   header check is a `name\s*\(` regex and takes a comment such as
   `func_0018D520 (batch 23)` for a declaration (a false "HEADER:") — strip
   comments before the check, then run it once on a unit to see the same result as
   before for real declarations.

Not for this item: tu_00167600's func_00167AD0 (0x1000, untried) and func_00168AD0
(parked 84.8%), the two parked rope functions of tu_003498E0 — backlog.

Commit: `tools/commit_batch.sh build 189 "<what>" staging/tu_002C2160.c`
(add `staging/nonmatching/tu_002C2160` if it exists).

### [ ] 191 | real build | promote tu_00329680, tu_001B5390 and tu_001A9210, then large functions

Needs: 189 and 190 ticked.

Decision (main session, after batch 190's report; evidence in
`docs/notes/batch190.md`, "Unit boundary"): the text row 0x329680–0x332310 stands
and tu_00327170 stays an asm unit of its own (no shared calls or private data, its
own `.sdata` / `.sbss`). The `.rodata` split between the two moves to **0x398EA0**
(the string "%s" at 0x398EA0 is used only by func_00329C00): file map rows
tu_00327170 0x398E70–0x398EA0 and tu_00329680 0x398EA0–0x398FD0 — make this row
change alone first (sha1 OK, the same progress number), then the C with the
`config/units.csv` row `tu_00329680,c,0x329680-0x332310,0x398EA0-0x398FD0,,`; the
sha1 gate is the judge, fall back to the old split with the string as an extern.
Batch 190 matched 16 of the 21 small functions and parked 5 (0x32FC60 / 0x32FFA0 /
0x3302E0 96.7%, 0x331B60 96.8%, 0x332030 95.7%) — no retry without a new idea.

1. Promote `staging/tu_00329680.c` (batch 190) as a new C unit, as item 189 step 1
   does for its unit — complete in itself here: `tools/promote.py` (guide §2), the
   promotion list and the "Unit boundary" section of `docs/notes/batch190.md` (a
   boundary decision of the main session stands under this item if the report asked
   for one; without it the unit is the file map's row 0x329680–0x332310); the
   `.rodata` row 0x398EB0–0x398FD0 goes to the C object only if
   `tools/rodata_range.py tu_00329680` says every user is C; shared declarations
   only where `tools/harness_all.py` and `tools/check_parked.sh` show no score
   getting worse; `staging/nonmatching/tu_00329680/` moves to `nonmatching/`;
   idioms into guide §6; `tools/static_scan.py` / `tools/make_static.py` for the
   unit.
2. **Promote `staging/tu_001B5390.c` and `staging/tu_001A9210.c` (batch 192)** as
   two new C units with `tools/promote.py`, following the promotion lists and the
   "Unit boundary" sections of `docs/notes/batch192.md`. Decisions (main session,
   after batch 192's report): both are units of their own with the file map's text
   rows as they stand (tu_001B5390 0x1B5390–0x1BF8E0 is not Bullet.c's rest;
   tu_001A9210 0x1A9210–0x1AABA0 is not tu_001AABA0.c's front). File map only (the
   `.bss` stays extern in C): tu_001B5390's `.bss` row becomes 0x4E3090–0x4E5BE0,
   cmnparts.c's row ends at 0x4E3090, and 0x4E5BE0–0x4FC4B4 becomes a row
   `unknown_004E5BE0` (probably tu_001BF8E0's — no owner until someone checks) —
   make the row changes alone first (sha1 OK, the same progress number). The
   `.rodata` rows go to the C objects only where `tools/rodata_range.py <unit>`
   says every user is C. types.h's func_001BF590 `void` → `int` and D_004E3090's
   type: first the shared declaration, `tools/harness_all.py` +
   `tools/check_parked.sh`; if any unit or parked score changes, each unit keeps
   its own local one. `staging/nonmatching/tu_001B5390/` moves to `nonmatching/`
   (0x1B6660 93.3%, 0x1BF3A0 91.0% — no retry); `tools/static_scan.py` /
   `tools/make_static.py` for each unit; idioms into guide §6.
3. One lead, at most 4 runs in all (batch 190, idiom 4): the dispatcher form
   `int r = 0; … r = f(); break; … return r;` matched a case-0 `b; ld ra` shape the
   guide lists as an open class — grep the parked headers for that diff (a case's
   `b` that fills its delay slot from the target) and try the form on at most two.
4. As budget allows, large functions as templates, smallest first, a twin search in
   `src/` before each — tu_00329680: 0x32B210 0x440 FPU, 0x32ED80 0x440 FPU,
   0x32F7F0 0x470, 0x330620 0x4B0 VU0; then tu_001B5390's 0x1B5E40 0x480 (not
   started by batch 192). The rest (tu_00329680's 0x32E8C0 … 0x32B650,
   tu_001B5390's ten above 0x500, tu_001A9210's 0x1A9DE0 0x560 / 0x1A9210 0x710,
   what item 189 left of tu_002C2160) is for the next sitting.

Commit: `tools/commit_batch.sh build 191 "<what>" staging/tu_00329680.c staging/tu_001B5390.c staging/tu_001A9210.c`
(add the `staging/nonmatching/<Unit>` directories that exist; commit after each
promotion that builds, so nothing is lost if the batch is cut off).

### [ ] 195 | real build | promote tu_00327170, tu_0016B1C0 and tu_001652F0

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

Commit: `tools/commit_batch.sh build 195 "<what>" staging/tu_00327170.c staging/tu_0016B1C0.c staging/tu_001652F0.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [ ] 197 | real build | promote tu_00315390 and tu_001BF8E0, then their large functions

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

Commit: `tools/commit_batch.sh build 197 "<what>" staging/tu_00315390.c staging/tu_001BF8E0.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

---

## Harness-only lane

### [x] 186 | harness-only | the hit-system rows after tu_0033F050, tu_003498E0 and tu_0033BAB0 from scratch (staging)

Needs nothing.

Three groups of short rows next to units that are C (or in staging), three staging
files, one batch:

1. **The four rows 0x341060–0x342260** between tu_0033F050.c (0x33F050–0x341060, 14
   of 14 C since batch 184) and tu_00342260.c: tu_00341060 (0x341060 0x280 FPU), tu_003412E0 (0x3412E0 0x180
   VU0, 0x341460 0xC0, 0x341520 0x460 VU0), tu_00341980 (0x341980 0x150, 0x341AD0
   0x270 VU0), tu_00341D40 (0x341D40 0x200 VU0, 0x341F40 0x1F0 VU0, 0x342130 0x130
   VU0) — 9 functions, 0x1200 bytes; file map, low: `.rodata` 0x399560–0x3995F0
   (tu_00341980's row; D_00399550 is tu_00341D40's — its own row
   0x399550–0x399560 since batch 184 —, D_00399560 tu_00341980's, D_00399570
   tu_003412E0's — in **reverse** text order, batch 183), `.bss` D_005F2C50 shared
   by tu_00341980, tu_00341D40 and tu_00212E40.c (the file-map row
   `unknown_005F2C50`, 0x5F2C50–0x5F3150, has no owner yet — name it) →
   `staging/tu_00341060.c` (all nine in one file, one section comment per file-map
   row). They belong to the hit system of tu_0033F050 and tu_00212E40.c:
   func_00341980 / func_00341AD0 run the tables D_00399520 / D_00399540. Read
   `docs/notes/batch183.md` ("Unit boundary - tu_0033F1B0", idioms 1 and 4) and the
   unit file of tu_0033F050 first and take its types and VU0 forms. **The question
   to answer** (brief §5; `NEEDS FABLE: yes — boundary`): is 0x33F050–0x342260 one
   source file, are the four rows one file of their own, or four files — a static
   callee, the order of `.rodata` / `.bss` against the text order, shared data.
2. **tu_003498E0** (0x3498E0–0x34A6A0, 3 functions, all VU0: 0x3498E0 0x330,
   0x349C10 0x430, 0x34A040 0x660; file map, low: `.rodata` 0x3996B0–0x399714) after
   tu_00348540.c (C since batch 179; read it and tu_00346AD0.c first — the same
   weather-layer family, particles drawn through VU1 packets) →
   `staging/tu_003498E0.c`. Is it a third effect system of that family, or the tail
   of tu_00348540.c?
3. **tu_0033BAB0** (0x33BAB0–0x33BE60, 5 functions: 0x33BAB0 0x90, 0x33BB40 0x100,
   0x33BC40 0x60, 0x33BCA0 0x120 VU0, 0x33BDC0 0xA0) before tu_0033BE60 (the
   board-game computer player, `src/tu_0033BE60.c` since batch 181; batch 180
   found its start 0x33BE60 right) → `staging/tu_0033BAB0.c`.

Nobody tried any of them. From-scratch files as `docs/agent_brief.md` describes
(`docs/notes/batch182.md` and `batch183.md` are the latest examples). Run
`tools/loop_guards.py --unit <unit>` for each row first. Every function you park gets
one `tools/pragma_variants.py` run first.

Notes → `docs/notes/batch186.md` with one promotion list and one "Unit boundary"
section per staging file.
Commit: `tools/commit_batch.sh staging 186 "<what>" staging/tu_00341060.c staging/tu_003498E0.c staging/tu_0033BAB0.c`
(add the `staging/nonmatching/<Unit>` directories that exist).

### [x] 188 | harness-only | the new unit tu_002C2160 from scratch (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

The unit **tu_002C2160** (0x2C2160–0x2CDB80, 59 functions, 0xBA20 bytes, no VU0, 15
use the FPU; file map, medium: `.data` 0x36CE90–0x36D100, `.rodata`
0x38E520–0x38E990, `.bss` 0x5C4D50–0x5C50F0) lies between tu_002BBF00.c and
ScenePreBattle.c (starts 0x2CDB80); nobody tried it. **Take every function under
0x400 — 40 of them**, smallest first (sizes from `tools/funcasm.py --unit
tu_002C2160`): 0x2C5E50 0x10, 0x2C35B0 / 0x2CC990 0x20, 0x2C2F70 / 0x2C4460 /
0x2C4490 0x30, 0x2C35D0 / 0x2C3A90 / 0x2C52D0 / 0x2C5E60 / 0x2C6920 / 0x2C7290
0x40, 0x2C9C30 0x50, 0x2C33C0 0x60, 0x2C9D70 0x70 FPU, 0x2C5250 / 0x2C5310 /
0x2C68A0 / 0x2C6960 / 0x2C72D0 0x80, 0x2C5EA0 / 0x2C5F30 0x90, 0x2C4BC0 / 0x2C4CB0
/ 0x2C9C80 0xF0, 0x2C81F0 / 0x2C8300 0x110, 0x2C2E40 0x130, 0x2C50D0 / 0x2CC810
0x180, 0x2C3420 0x190 FPU, 0x2C3AD0 0x1D0, 0x2C3CA0 0x1E0, 0x2C2810 0x290,
0x2C4DA0 0x330 FPU, 0x2C7EC0 0x330, 0x2C7B50 0x370 FPU, 0x2C44C0 / 0x2C4840 0x380
FPU (twins; both are unchecked loop-alignment pragma candidates — check that
first), 0x2C2AA0 0x3A0 FPU. The 19 large ones (0x420–0xD90) are for the promotion
batch — do not start them; if the budget is left, the three smallest as templates:
0x2C2FA0 0x420 FPU, 0x2C3610 0x480 FPU, 0x2CD120 0x4B0. Many functions come in
pairs or triples of one size (0x80 × 5, 0x40 × 6, 0xF0 × 3, 0x110 × 2, 0x90 × 2):
match one of a kind completely, then write the others from it.

Find the unit's callers with `tools/refs.py` and take prototypes and types from the C
units among them (ScenePreBattle.c, tu_002BBF00.c and the scene units are the likely
ones; `include/ScenePreBattle.h`) before inventing any. Check both ends as the
brief's §5 says and report (`NEEDS FABLE: yes — boundary`). Run
`tools/loop_guards.py --unit tu_002C2160` first. Every function you park gets one
`tools/pragma_variants.py` run first. The unit has its own `.rodata` (0x470 bytes —
strings or tables): list what the C functions use (`tools/rodata_range.py
--staging`).

Notes → `docs/notes/batch188.md` with the promotion list and a "Unit boundary" section.
Commit: `tools/commit_batch.sh staging 188 "<what>" staging/tu_002C2160.c`
(add `staging/nonmatching/tu_002C2160` if the group has parked files).

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [x] 190 | harness-only | the new unit tu_00329680 from scratch (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

The unit **tu_00329680** (0x329680–0x332310, 33 functions, 0x8C90 bytes, 7 use VU0;
file map: `.rodata` 0x398EB0–0x398FD0 medium, the text row's ends low — "data
interleaves: bss, rodata") lies before tu_00332E20.c (which starts at 0x332310 since
batch 145); nobody tried it. **Take every function under 0x400 — 21 of them**,
smallest first: 0x32E1D0 0x150, 0x32E760 0x160, 0x3313C0 0x190, 0x32DE50 / 0x32E010
0x1C0, 0x32E320 0x1D0, 0x331550 / 0x331750 / 0x331B60 0x200, 0x329680 / 0x331950
0x210, 0x32E4F0 0x270, 0x329EF0 0x2B0, 0x331D60 0x2D0, 0x332030 0x2E0, 0x329C00
0x2F0, 0x32FC60 / 0x32FFA0 / 0x3302E0 0x340 VU0 (three siblings), 0x329890 0x370,
0x32A1A0 0x390. The 12 large ones (0x440–0x12C0) are for the promotion batch; if
the budget is left, the smallest as templates: 0x32B210 0x440 FPU, 0x32ED80 0x440
FPU, 0x32F7F0 0x470. The five functions 0x331550–0x331B60 (0x200–0x210 each) and
the pairs 0x32DE50 / 0x32E010 look like families: match one, then write the others
from it.

Find the unit's callers with `tools/refs.py` and take prototypes and types from the C
units among them (tu_00332E20.c after it first) before inventing any. Check both
ends as the brief's §5 says — the file map calls the start a "gap between two
bonded units"; the row before it is the asm unit tu_00327170 (0x327170–0x329680, 17
functions, after SceneMugenSel.c): say whether it is part of this file — and report
(`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit tu_00329680`
first. Every function you park gets one `tools/pragma_variants.py` run first.

Notes → `docs/notes/batch190.md` with the promotion list and a "Unit boundary" section.
Commit: `tools/commit_batch.sh staging 190 "<what>" staging/tu_00329680.c`
(add `staging/nonmatching/tu_00329680` if the group has parked files).

### [x] 192 | harness-only | the new units tu_001B5390 and tu_001A9210 from scratch (staging)

Needs nothing; a second harness agent may write other staging files at the same time.

1. The unit **tu_001B5390** (0x1B5390–0x1BF8E0, 44 functions, 0xA550 bytes, 2 use VU0,
   12 the FPU; file map, low: `.rodata` 0x377D50–0x377DD0, `.bss` 0x4E3390–0x4FC4B4)
   lies between the asm unit Bullet.c (0x1B4A30–0x1B5390, 8 functions, named by a
   `__FILE__` string) and the asm unit tu_001BF8E0; nobody tried it. **Take every
   function under 0x400 — 31 of them**, smallest first (sizes from
   `tools/funcasm.py --unit tu_001B5390`): 0x1B6640 0x20, 0x1B5750 / 0x1B5780 /
   0x1BF220 / 0x1BF340 / 0x1BF370 / 0x1BF560 / 0x1BF830 / 0x1BF860 0x30, 0x1B57B0 /
   0x1BF1E0 0x40, 0x1BF890 0x50, 0x1BEF60 0x60 FPU, 0x1BEED0 0x90 FPU, 0x1B6810 /
   0x1B69A0 / 0x1BF590 0xA0, 0x1B5D90 / 0x1BF130 0xB0, 0x1B68B0 / 0x1BF250 0xF0,
   0x1BEFC0 0x170, 0x1B5C00 0x190, 0x1B62C0 0x1A0, 0x1B6660 0x1B0 FPU, 0x1BF3A0
   0x1C0, 0x1B6460 0x1E0, 0x1BF630 0x200, 0x1B6A40 0x2D0, 0x1BABD0 0x350, 0x1B6D10
   0x3B0, 0x1B5390 0x3C0. The 13 large ones (0x410–0x1EF0) are for the promotion
   batch — do not start them; if the budget is left, the two smallest as templates:
   0x1B57F0 0x410, 0x1B5E40 0x480. → `staging/tu_001B5390.c`.
2. The unit **tu_001A9210** (0x1A9210–0x1AABA0, 6 functions before tu_001AABA0.c,
   called from tu_001B5390; file map, low: `.rodata` 0x377D10–0x377D30): its three
   functions under 0x400 — 0x1A9920 0x100, 0x1A9A20 0x3C0, 0x1AA7E0 0x3C0 — and, if
   the budget is left, 0x1AA340 0x4A0 as a template (0x1A9DE0 0x560 and 0x1A9210
   0x710 are for the promotion batch). → `staging/tu_001A9210.c`. Do step 1 first;
   this step only as far as the budget goes.

Find the units' callers with `tools/refs.py` and take prototypes and types from the C
units among them before inventing any (`src/tu_001AABA0.c` / `include/tu_001AABA0.h`
for step 2; cmnparts.c and the scene units are likely callers of step 1). Check both
ends of each unit as the brief's §5 says and report (`NEEDS FABLE: yes — boundary`):
is tu_001B5390 the rest of Bullet.c's file (the file map calls its start "next to
functions with no bonding evidence") — look for a callee that must be static, and at
the order of the `.rodata` / `.bss` rows against the text order; is tu_001A9210 the
front of tu_001AABA0.c's file or a file of its own (the row before it is tu_001A8A00,
2 functions). Run `tools/loop_guards.py --unit <unit>` for each first. Every function
you park gets one `tools/pragma_variants.py` run first. List what the C functions use
of the `.rodata` rows (`tools/rodata_range.py --staging`).

Notes → `docs/notes/batch192.md` with one promotion list and one "Unit boundary"
section per staging file.
Commit: `tools/commit_batch.sh staging 192 "<what>" staging/tu_001B5390.c staging/tu_001A9210.c`
(leave out a file you did not write; add the `staging/nonmatching/<Unit>` directories
that exist).

### [ ] 194 | harness-only | the new unit tu_00315390 from scratch (staging)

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

### [ ] 196 | harness-only | tu_00327170, tu_001652F0 and tu_0016B1C0 from scratch (staging)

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

### [ ] 198 | harness-only | the new unit tu_001BF8E0 from scratch (staging)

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

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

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
