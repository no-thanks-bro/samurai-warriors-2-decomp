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

Last checkpoint: after batch 164 (2026-12-09; batches 153–164 are in `git log`). **Stopped
there — the sitting's two rounds (153–158 and 159–164, rounds of 6 as the user asked for
that sitting) are done, nothing is running, nothing waits in staging.** The standing
interval is 4 batches again. First when the user says "continue": launch 165 (real
build), 166 and 168 (harness, different staging files) together; 167 when 165, 166 and
168 have reported; 170 when 166 or 168 has reported; 169 when 167 and 170 have reported.
Next free batch number: **177**.

**This sitting (2026-12-09, third chat):** the user said "continue, but only do 2
checkpoints or rounds. In total it should be something like 12 batches. After that I want
you to stop and wrap up." Read as two rounds of 6 again: round 1 = 165-170 (checkpoint
after all six are ticked, in place of the "after 165-168" lines below), round 2 = 171-176,
then the checkpoint, the full handoff and a stop by the main session itself. 165, 166 and
168 were launched together at the start.

---

## Real-build lane

### [x] 165 | real build | leads in the units of the last sitting (needs no staging file)

The harness lane writes `staging/tu_00250FD0.c` (166) and `staging/tu_00204B00.c` (168)
while you work; no shared declaration of theirs is known — if you change a prototype
in a shared header, say so in your notes. In this order, as far as the budget goes:

1. tu_002F3C20 (in the build since batch 163, 18 of 21 C): func_002F3C20 (81.6%) and
   func_002F4000 (90.0%) miss on one thing — the order in which MWCC colours the
   hoisted float constants (the original numbers them 100, 0.025, 128, 0.05, 0.1; ours
   100, 0.025, 0.05, 128, 0.1; the source order of the expression does not change it —
   `docs/notes/batch164.md`, `batch160.md`). One focused look: a `tools/od.sh`
   miniature of the constant block first, then the forms it suggests (a float local
   that takes 128 or 0.05 first, the constant's first appearance elsewhere in the
   function, one `tools/pragma_variants.py` run). One cap of 10 runs for the pair.
   When both match, func_002F4DD0 matches with the two as static C above it (its
   parked file says so) — three functions.
2. tu_001A1EB0's remainder swap: 0x1A6FD0 (97.8%), 0x1A72A0 (98.3%), 0x1A7580 (98.4%)
   — 4 bad each, one register pair in the remainder of the 0x801-byte copy loop. The
   miniature `docs/notes/batch161.md` proposes ("For the next review": which form
   gives the GS + i value the lower register); the forms already tried are in that
   table and in the parked headers. Cap: 10 runs on the miniature, then 2 per function.
3. tu_002EC250 (in the build since batch 161, 14 of 16): func_002EC2D0 (93.0%, two
   registers of the weapon loop swapped — one declaration-permutation run) and
   func_002EC600 (83.2% — its key loop has two stable colourings, switched by where the
   type extraction sits, `docs/notes/batch159.md`; 4 runs). When func_002EC600 matches,
   the unit gets its jump-table `.rodata` range 0x38F4F0–0x38F510.
4. tu_002F75C0's func_002F8690 (93.9%, the scheduling of the row / record-index
   block; 3 runs).
5. As budget allows — a chore: `tools/check_parked.sh` shows parked files whose header
   score differs from today's compile (three of tu_001A1EB0 and the others listed in
   `docs/notes/batch161.md` "For the next review") — rewrite those score lines.

Not for this item (no lead): tu_00245B90's func_00247FA0 (93.0%), tu_001A1EB0's
0x1A1F20 (30.3%), tu_0027C110's selection class and 0x287030, StgAmbient 0x2210F0.

Commit: `tools/commit_batch.sh build 165 "<what>"`.

### [x] 167 | real build | promote tu_00250FD0 and tu_00204B00

Needs: 165, 166 and 168 ticked.

1. Promote `staging/tu_00250FD0.c` (batch 166) as a new C unit, following the promotion
   list and the "Unit boundary" section of `docs/notes/batch166.md` (a boundary finding
   is handled as in batches 155 / 163: the row changes alone first — sha1 OK, same
   progress number — then the C; the sha1 gate is the judge, fall back to the file
   map's rows). Prototype conflicts its notes list: one shared declaration if
   `tools/harness_all.py` and `tools/check_parked.sh` show no unit or parked score
   moving, otherwise local ones. After a header gives a callee its owner's type, look
   at `tools/check_parked.sh` for parked callers that moved (batch 155).
   `staging/nonmatching/tu_00250FD0/` moves to `nonmatching/`. Idioms into guide §6.
2. The same for `staging/tu_00204B00.c` (batch 168, `docs/notes/batch168.md`).
   Decision (main session): the unit is the file map's row 0x204B00–0x2081B0 as it
   stands; tu_002081B0 after it stays an asm unit of its own (batch 168 found no
   evidence that joins them). Its two new VU0 helpers (the 3-row MulMatrix, `vmini`)
   go into `include/vu0.h` if `tools/harness_all.py` shows no unit moving, otherwise
   they stay local. func_002075F0's `#pragma opt_strength_reduction off` is accepted
   (noted in the function's comment).
   Lead from batch 166: tu_00250FD0's three icon functions 0x2526C0 / 0x252AB0 /
   0x252D60 are parked at 88% on one thing (the load order of the first XYZ word) —
   solve it once on the smallest, then stamp; cap 6 runs for the class.
3. As budget allows: what the two batches left of their units under 0x400, smallest
   first; then their large functions as templates (look for a twin in `src/` first —
   grep a distinctive constant); then what item 165 did not reach
   (`docs/notes/batch165.md` "For the next review").

Commit: `tools/commit_batch.sh build 167 "<what>" staging/tu_00250FD0.c staging/nonmatching/tu_00250FD0 staging/tu_00204B00.c staging/nonmatching/tu_00204B00`
(leave out a `nonmatching` path whose group has no parked files).

**(This sitting: no checkpoint here — round 1 is 165-170, see the head.)**

### [ ] 169 | real build | promote tu_002F9D10, its remaining functions

Needs: 167 and 170 ticked.

1. Promote `staging/tu_002F9D10.c` (batch 170) as a new C unit, as item 167 step 1
   (notes: `docs/notes/batch170.md`).
   Decision (main session): the unit row is `tu_002F9D10,c,0x2F9D10-0x300360,,,` (no
   data ranges — the C object emits no data). The four prototype conflicts with
   StateConfig.c: one shared declaration if `tools/harness_all.py` and
   `tools/check_parked.sh` show nothing moving, otherwise local ones. Then, as a
   separate small step with the sha1 gate as the judge, correct `config/file_map.csv`:
   split the unit's `.rodata` row where batch 170's notes put its real end (near
   0x38FA30; the remainder becomes a row named after its start address, low
   confidence, evidence "split off in batch 169, owners open") and end its `.sdata`
   row at 0x39C288 (D_0039C288 belongs to tu_00300360). Skip the split, and say so
   in the notes, if it does not build byte-identical at the first try.
   Tool fix, if the budget allows (batch 170's finding): a macro used above its
   `#define` compiles silently as a call to an undeclared function — make
   `tools/mwcc_try.py` (and so the harness) warn when a compiled object references
   an undefined `func_`-less symbol or an undeclared function (a compiler flag that
   requires prototypes, if MWCC has one that does not change the code, or a check of
   the object's undefined symbols against the known names).
2. What batch 170 left of the unit under 0x400, smallest first, directly in the build;
   then its large functions as templates, smallest first (0x2FD460 0x580, 0x2FBC70
   0x690, 0x2FDD20 0x730, 0x2FB0F0 0x780, 0x2FE570 0x920, 0x2FF940 0xA20, 0x2F9D10
   0xEB0) — a twin search in `src/` before each.
3. As budget allows: what item 167 step 3 did not reach.

Commit: `tools/commit_batch.sh build 169 "<what>" staging/tu_002F9D10.c`
(add `staging/nonmatching/tu_002F9D10` if it exists).

**CHECKPOINT after 165-170 are all ticked (round 1 of this sitting).** The items below
are round 2 (171-176).

### [ ] 171 | real build | promote tu_002ED2E0, large functions of the round-1 units

Needs: 169 and 172 ticked.

1. Promote `staging/tu_002ED2E0.c` (batch 172) as a new C unit, following the promotion
   list and the "Unit boundary" section of `docs/notes/batch172.md` — as item 167
   step 1 describes (a boundary finding: the row changes alone first, sha1 OK and the
   same progress number, then the C; the sha1 gate is the judge, fall back to the file
   map's rows; one shared declaration only if `tools/harness_all.py` and
   `tools/check_parked.sh` show nothing moving; `staging/nonmatching/tu_002ED2E0/`
   moves to `nonmatching/`; idioms into guide §6).
   Decision (main session): the unit row is `tu_002ED2E0,c,0x2ED2E0-0x2F3750,,,` (no
   data ranges); tu_002ECBE0 before it stays an asm unit of its own (batch 172).
2. What batches 167 and 169 left of tu_00250FD0, tu_00204B00 and tu_002F9D10
   (`docs/notes/batch167.md` / `batch169.md` "For the next review"): first the
   functions under 0x400 that are still asm and were never tried, smallest first; then
   their large functions as templates, smallest first, a twin search in `src/` before
   each (grep a distinctive constant). Parked functions only where those notes name a
   lead that a test already showed, 3 runs each.
3. As budget allows: the large functions batch 172 did not start, smallest first
   (0x2F1920 0x4D0, 0x2F2AC0 0x520, 0x2EF6A0 0x670, 0x2EE2A0 0x790; 0x2ED2E0 0xF70 not
   in this item); its parked 0x2F0FC0 (98.7%, the branch shape of one min()) gets 3
   runs.

Commit: `tools/commit_batch.sh build 171 "<what>" staging/tu_002ED2E0.c`
(add `staging/nonmatching/tu_002ED2E0` if it exists).

### [ ] 173 | real build | promote tu_00343F40 and tu_00342260

Needs: 171 and 174 ticked.

1. Promote `staging/tu_00343F40.c` and `staging/tu_00342260.c` (batch 174) as new C
   units, each as item 167 step 1 describes, following the promotion lists and the
   "Unit boundary" sections of `docs/notes/batch174.md`. If batch 174 reports that
   one of them is one source file with RelayCamera.c, the main session writes its
   decision here before this item is launched; without such a line, each is a unit of
   its own with the file map's rows. After each promotion look at
   `tools/check_parked.sh` for RelayCamera's parked 0x343710 / 0x343800 (a shared
   header or a static callee may move them).
   Decision (main session): batch 174 found no boundary change — both units are the
   file map's rows as they stand, neither is one file with RelayCamera.c. Data
   columns: tu_00343F40 gets `.data` 0x36F610–0x36FA90 and `.rodata`
   0x399650–0x3996B0 (the range the `--data` check gives; what the row holds before
   0x399650 stays asm), tu_00342260 its two `.sdata` words — the sha1 gate is the
   judge; if a range does not build byte-identical, fall back to externs for that
   section and say so. `tools/rodata_range.py` said "no .rodata" for
   `staging/tu_00343F40.c` although the object emits three jump tables — find out why
   and fix the tool (a few minutes; otherwise describe the miss in the notes).
2. What batch 174 left of the two units under 0x400, smallest first; then their large
   functions as templates (0x342A90 0x510, 0x344C00 0x550, 0x3423D0 0x6A0 VU0).
3. As budget allows: what item 171 did not reach (`docs/notes/batch171.md` "For the
   next review").

Commit: `tools/commit_batch.sh build 173 "<what>" staging/tu_00343F40.c staging/tu_00342260.c`
(add `staging/nonmatching/tu_00343F40` / `staging/nonmatching/tu_00342260` where they
exist).

### [ ] 175 | real build | promote tu_0025CDA0, its remaining functions

Needs: 173 and 176 ticked.

1. Promote `staging/tu_0025CDA0.c` (batch 176) as item 167 step 1 describes (notes:
   `docs/notes/batch176.md`). If batch 176 reports that the unit is the tail of
   tu_00258A10.c, the main session writes its decision here before this item is
   launched; without such a line it is a unit of its own with the file map's rows.
   Decision (main session): batch 176 found it is a file of its own — the unit row is
   the file map's text row 0x25CDA0–0x260250, no data ranges for now (its `.rodata`
   row is three jump tables that are needed only once 0x25E070 or 0x25F040 is C — add
   the range then, `tools/rodata_range.py`). As a separate small step with the sha1
   gate as the judge, end the file map's `.bss` row of the unit at 0x5BE0E0
   (D_005BE0E0 and D_005BE100 belong to tu_00260250 and tu_00352680 — give them rows
   of their owners as batch 176's "Unit boundary" section says); skip it, and say so,
   if it does not build byte-identical at the first try. The two new rules of
   `docs/notes/batch176.md` go into guide §6.
2. What batch 176 left of the unit under 0x400, smallest first; then its large
   functions as templates, smallest first (0x25E8B0 0x4B0 VU0, 0x25E070 0x510,
   0x25D680 0x6A0 VU0; 0x25F040 0xE70 last and only with budget to spare).
3. As budget allows: what item 173 did not reach.

Commit: `tools/commit_batch.sh build 175 "<what>" staging/tu_0025CDA0.c`
(add `staging/nonmatching/tu_0025CDA0` if it exists).

**CHECKPOINT after 171-176 are all ticked (round 2): the sitting ends there — the full
handoff, nothing new is launched.**

---

## Harness-only lane

### [x] 166 | harness-only | the new unit tu_00250FD0 from scratch (staging)

The unit **tu_00250FD0** (0x250FD0–0x254C10, 30 functions, 27 under 0x400; the large
ones 0x2515F0 0x490, 0x252FC0 0x4D0 VU0, 0x251A80 0x650 VU0 last, as templates, if the
budget allows; file map, low confidence: `.data` 0x36C3B0–0x36C570, no other data rows
— find the rest with `tools/refs.py`; sizes from `tools/funcasm.py --unit tu_00250FD0`)
is not in the build; nobody tried it. A from-scratch file `staging/tu_00250FD0.c` as
`docs/agent_brief.md` describes (`docs/notes/batch158.md` and `batch162.md` are the
latest examples). It lies between two C units: tu_0024EDC0.c before (0x24E980–0x250FD0)
and ItemModel.c after (0x254C10–0x257480) — read both for shared types and take the
prototypes of the C units that call into this one before inventing any. Check both ends
as the brief's §5 says and report a boundary finding (`NEEDS FABLE: yes — boundary`).
Run `tools/loop_guards.py --unit tu_00250FD0` first. Every function you park gets one
`tools/pragma_variants.py` run first. A second harness agent (batch 168) writes
`staging/tu_00204B00.c` at the same time.

Notes → `docs/notes/batch166.md` with the promotion list and a "Unit boundary" section.
Commit: `tools/commit_batch.sh staging 166 "<what>" staging/tu_00250FD0.c`
(add `staging/nonmatching/tu_00250FD0` if the group has parked files).

### [x] 168 | harness-only | the new unit tu_00204B00 from scratch (staging)

The unit **tu_00204B00** (0x204B00–0x2081B0, 34 functions, 33 under 0x400; 0x205150
0x7E0 VU0 last, if the budget allows; file map: `.rodata` 0x37BB80–0x37BBE0 low
confidence, `.bss` 0x583570–0x584410 medium; sizes from
`tools/funcasm.py --unit tu_00204B00`) is not in the build; nobody tried it. A
from-scratch file `staging/tu_00204B00.c` as `docs/agent_brief.md` describes
(`docs/notes/batch158.md` and `batch162.md` are the latest examples). Neighbours, both
asm: tu_001FEBA0 before (0x1FEBA0–0x204B00, 16 functions), tu_002081B0 after
(0x2081B0–0x208760 — the small helpers func_002081B0 / 81D0 / 81F0 / 82B0 / 82E0 /
8310 / 8340 that many C units call; their prototypes are in `include/types.h` and
`include/tu_00212E40.h`; the callers disagree on some types, see the guard
`T_2081B0_U16`). Check both ends as the brief's §5 says — in particular whether
tu_002081B0 is the end of this file (then its functions go into the staging file and
the definitions settle the helpers' real types) — and report
(`NEEDS FABLE: yes — boundary`). Find the unit's callers with `tools/refs.py` and take
prototypes and types from the C units among them. Run
`tools/loop_guards.py --unit tu_00204B00` first. Every function you park gets one
`tools/pragma_variants.py` run first. A second harness agent (batch 166) writes
`staging/tu_00250FD0.c` at the same time.

Notes → `docs/notes/batch168.md` with the promotion list and a "Unit boundary" section.
Commit: `tools/commit_batch.sh staging 168 "<what>" staging/tu_00204B00.c`
(add `staging/nonmatching/tu_00204B00` if the group has parked files).

**(This sitting: no checkpoint here — round 1 is 165-170, see the head.)**

### [x] 170 | harness-only | the new unit tu_002F9D10 from scratch (staging)

Needs nothing; may start when 166 or 168 has reported.

The unit **tu_002F9D10** (0x2F9D10–0x300360, 31 functions, 24 under 0x400, no VU0;
seven large ones of 0x580–0xEB0 are not part of this item; file map: `.data`
0x36D9E0–0x36DDE0, `.rodata` 0x38F940–0x398070, `.sdata` 0x39C228–0x39C290, `.bss`
0x5E7100–0x5E7BD0, medium confidence; sizes from `tools/funcasm.py --unit tu_002F9D10`)
is not in the build; nobody tried it. A from-scratch file `staging/tu_002F9D10.c` as
`docs/agent_brief.md` describes. It lies between two C units: tu_002F75C0.c before
and tu_00300360.c after. Its first function func_002F9D10 is a UI routine that
PartsSugo6.c, StateConfig.c and StateTreasures.c call — take their prototypes and
types. Known about its data rows: D_0039C288 (`.sdata`, `{NULL, func_00308700}`) sits
in this unit's row but belongs to tu_00300360; D_00397FE0 (inside this unit's `.rodata`
row) is read by tu_002F75C0.c (declared `const` there) and tu_0020ABD0.c — the row's
ends may belong to the neighbours: say in the notes which `.rodata` / `.sdata` objects
this unit's functions really use. Check both ends as the brief's §5 says and report
(`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit tu_002F9D10` first.
Every function you park gets one `tools/pragma_variants.py` run first.

Notes → `docs/notes/batch170.md` with the promotion list and a "Unit boundary" section.
Commit: `tools/commit_batch.sh staging 170 "<what>" staging/tu_002F9D10.c`
(add `staging/nonmatching/tu_002F9D10` if the group has parked files).

**CHECKPOINT after 165-170 are all ticked (round 1 of this sitting).** The harness items
below belong to round 2; they need no promotion and may be launched before the
checkpoint when a harness slot is free (never more than two harness agents).

### [x] 172 | harness-only | the new unit tu_002ED2E0 from scratch (staging)

Needs nothing.

The unit **tu_002ED2E0** (0x2ED2E0–0x2F3750, 30 functions, 19 under 0x400, no VU0, most
of them FPU; the eleven large ones — 0x2F1E40 0x400, 0x2F07D0 0x440, 0x2F01B0 0x460,
0x2F2240 0x460, 0x2F0FC0 0x4B0, 0x2F1470 0x4B0, 0x2F1920 0x4D0, 0x2F2AC0 0x520,
0x2EF6A0 0x670, 0x2EE2A0 0x790, 0x2ED2E0 0xF70 — are not part of this item, except:
if the budget allows, the smallest two or three as templates, and one look whether
0x2F1470 needs the loop-alignment pragma (an unchecked candidate); file map, medium
confidence: `.data` 0x36D870–0x36D950, `.rodata` 0x38F510–0x38F580 (low), `.sdata`
0x39C207–0x39C220, `.bss` 0x5D2E10–0x5D3010; sizes from
`tools/funcasm.py --unit tu_002ED2E0`) is not in the build; nobody tried it. A
from-scratch file `staging/tu_002ED2E0.c` as `docs/agent_brief.md` describes
(`docs/notes/batch166.md` and `batch168.md` are the latest examples). After it comes
HorseModel.c (0x2F3750–0x2F3C20, C); before it the asm row tu_002ECBE0
(0x2ECBE0–0x2ED2E0, 6 functions), and before that tu_002EC250.c (C, figure types local
in that file). Check both ends as the brief's §5 says — in particular whether
tu_002ECBE0 is this file's front or tu_002EC250's tail (then say so; its six functions
go into the staging file only if they belong here) — and report
(`NEEDS FABLE: yes — boundary`). Take prototypes and types from the C units that call
into this one (`tools/refs.py`), from HorseModel.c / HorseModel.h and tu_002F3C20.h
where they share records. Run `tools/loop_guards.py --unit tu_002ED2E0` first. Every
function you park gets one `tools/pragma_variants.py` run first.

Notes → `docs/notes/batch172.md` with the promotion list and a "Unit boundary" section.
Commit: `tools/commit_batch.sh staging 172 "<what>" staging/tu_002ED2E0.c`
(add `staging/nonmatching/tu_002ED2E0` if the group has parked files).

### [x] 174 | harness-only | the two units around RelayCamera.c from scratch (staging)

Needs nothing.

Two units, two staging files, one batch — they lie on both sides of RelayCamera.c
(0x343710–0x343F40, C; its parked 0x343710 / 0x343800 are not part of this item):

1. **tu_00343F40** (0x343F40–0x346AD0, 24 functions, 23 under 0x400, no VU0; 0x344C00
   0x550 last, as a template; file map, medium: `.data` 0x36F610–0x36FA90 (216 items),
   `.rodata` 0x399600–0x3996B0; its `.bss` is not in the map — find it with
   `tools/refs.py`; after it the asm row tu_00346AD0) → `staging/tu_00343F40.c`.
2. **tu_00342260** (0x342260–0x343710, 15 functions, 13 under 0x400; 0x342A90 0x510 and
   0x3423D0 0x6A0 VU0 last, as templates, if the budget allows; file map: `.data`
   0x36E800–0x36F610 medium, `.sdata` 0x39C2F0–0x39C2F8 low; before it the asm row
   tu_00341D40, 3 functions) → `staging/tu_00342260.c`.

Nobody tried either. From-scratch files as `docs/agent_brief.md` describes
(`docs/notes/batch166.md` and `batch168.md` are the latest examples). Read
RelayCamera.c first for shared types and take the prototypes of the C units that call
into these two before inventing any. Check the four ends as the brief's §5 says — in
particular whether either unit is one source file with RelayCamera.c (a static callee,
shared `.bss` 0x5F3150–0x5F3400 / `.sbss` 0x39C7F0, data in reverse text order) — and
report (`NEEDS FABLE: yes — boundary`). Run `tools/loop_guards.py --unit <unit>` for
both first. Every function you park gets one `tools/pragma_variants.py` run first.

Notes → `docs/notes/batch174.md` with one promotion list and one "Unit boundary"
section per unit.
Commit: `tools/commit_batch.sh staging 174 "<what>" staging/tu_00343F40.c staging/tu_00342260.c`
(add `staging/nonmatching/tu_00343F40` / `staging/nonmatching/tu_00342260` where the
group has parked files).

### [x] 176 | harness-only | the new unit tu_0025CDA0 from scratch (staging)

Needs nothing; may start when 172 or 174 has reported.

The unit **tu_0025CDA0** (0x25CDA0–0x260250, 23 functions, 19 under 0x400, 10 use VU0;
the large ones 0x25E8B0 0x4B0 VU0, 0x25E070 0x510, 0x25D680 0x6A0 VU0 as templates
last, if the budget allows; 0x25F040 0xE70 is not part of this item; file map, medium:
`.data` 0x36C750–0x36C7E0, `.rodata` 0x38BBE0–0x38BC40, `.bss` 0x5BDC00–0x5BE120;
sizes from `tools/funcasm.py --unit tu_0025CDA0`) is not in the build; nobody tried
it. A from-scratch file `staging/tu_0025CDA0.c` as `docs/agent_brief.md` describes. It
comes right after tu_00258A10.c (0x258A10–0x25CDA0, C — one source file of 13 file-map
rows; read it for shared types, its `.bss` D_005A4FF0 / D_005BD9C0 ends just before
this unit's row) — check whether this unit is that file's tail or a file of its own
(the brief's §5) and what follows at 0x260250, and report
(`NEEDS FABLE: yes — boundary`). The VU0 functions: look for a twin in `src/` first
(grep a distinctive constant; vu0.h has the shared macros). Run
`tools/loop_guards.py --unit tu_0025CDA0` first. Every function you park gets one
`tools/pragma_variants.py` run first.

Notes → `docs/notes/batch176.md` with the promotion list and a "Unit boundary" section.
Commit: `tools/commit_batch.sh staging 176 "<what>" staging/tu_0025CDA0.c`
(add `staging/nonmatching/tu_0025CDA0` if the group has parked files).

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- From batches 153–164 (the newest state; where an older bullet below disagrees, this
  one holds): eleven new units in the build — tu_002E9440 (41 of 41), tu_00212E40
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
