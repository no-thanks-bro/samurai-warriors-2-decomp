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

Last checkpoint: after batch 72 (2026-11-29; batches 69–72 are in `git log`).
Next free batch number: **79**.

---

## Real-build lane

### [x] 73 | real build | promote SceneCharaSel, two tool fixes, SceneStageSel's non-VU0 large functions

1. `staging/SceneCharaSel.c` → `src/SceneCharaSel.c` with `tools/promote.py`, following
   the promotion list of `docs/notes/batch70.md` (16 of 25 functions; three parked
   attempts move to `nonmatching/SceneCharaSel/`, do not retry). Copy its idioms into
   guide §6. Decisions for the two conflicts batch 70 reported (main session, 2026-11-29):
   - `D_005C1B04`: the work block at 0x5C1B00 belongs to SceneCharaSel. Move its
     declaration from `SceneTitle.h` (batch 69 put it there) to a new `SceneCharaSel.h`
     with the type SceneCharaSel.c uses, and include that header in the other users. If a
     user stops matching with the owner's type, that user keeps a local declaration /
     cast and the notes say so — never change matching code to fit a header.
   - `func_002ABF20`: the defining unit wins — prototype with `u8 a` in
     `SceneCharaSel.h`. If SceneStageSel.c's caller no longer matches with it, that file
     keeps its own local declaration (precedent: tu_002BBF00's local `func_002DA990`).
2. Two small tool fixes (keep them small; usage lines and guide §2 updated):
   - `tools/mwcc_try.py` (and so `tools/check_parked.py`): accept promote.py's
     placeholder comment (`/* func_X: asm -- PARKED ... */` and the not-attempted form)
     in a staging file as the insertion point for `--variants` / a parked file, the same
     way an `INCLUDE_ASM` line is accepted. Batches 70 and 72 each had to build a
     scratch copy with a tagged stub (`scratch_b72/mkstage.py`) for every large function.
     Check: `tools/check_parked.sh staging/nonmatching/StatePreBattle` reports the two
     parked files with their scores (92.7% / 96.2%) instead of BROKEN.
   - `tools/gen_variants.py`: a `@{NAME}` placeholder in the template **head** is not
     expanded today (batch 71 lost ~5 runs to it) — expand it there too, or stop with an
     error that names the line.
3. SceneStageSel (`src/SceneStageSel.c`; `docs/notes/batch66.md` "What remains",
   `batch69.md`), as templates: 0x2B0730 (0x420), 0x2B49C0 (0x470; once it is C its "%d"
   / "" strings at 0x38DD60 can come from C — rodata procedure), 0x2B4460 (0x560), then
   0x2B5D10 (0xDC0, the phase switch — a store blast: `tools/store_decode.py --base
   W=0x5C1D30,0x1F0 --rec W.lerp=0x5C1D38,0x14,22,lerp`; batch 71's method for
   SceneMugenSel 0x326250 in `docs/notes/batch71.md`: the interpolator commands in the
   order of each case's last store), 0x2B0B50 (0x600). The three VU0 functions stay for
   later.

PARKED, do not retry: SceneStageSel 0x2B5960; the three SceneCharaSel ones.
Do NOT touch `staging/StatePreBattle.c` (waits for batch 75) or
`staging/StatePostBattle.c` (batch 74 is writing it).
Commit: `tools/commit_batch.sh build 73 "<what>" staging/SceneCharaSel.c staging/nonmatching/SceneCharaSel`.
Expected from part 1: +16 functions, 60 C units.

### [ ] 75 | real build | promote StatePreBattle, then StateShop's next group

Needs: 73 ticked.

1. `staging/StatePreBattle.c` → `src/StatePreBattle.c` with `tools/promote.py`, following
   the promotion list of `docs/notes/batch72.md` (18 of 27 functions; the units.csv row
   with the rodata range 0x37C0A0–0x37C0F0 for the "StatePreBattle.c" string and
   jtbl_0037C0C0 — reasoned in the harness, check it with the guide's rodata procedure;
   header moves; the `func_00311E40` / ScenePreBattle prototype conflicts — the defining
   unit's type wins, a caller that stops matching keeps a local declaration; drop the
   local `func_001A4910` copy, types.h has it). The two parked attempts (0x231C50,
   0x232CF0) move to `nonmatching/StatePreBattle/` — do not retry; batch 76 studies
   0x232CF0's class from its own scratch copy. Copy the 12 idioms into guide §6.
2. StateShop (`src/StateShop.c`; `docs/notes/batch71.md` "What remains"), as templates:
   0x2E2310 (0x670, the sibling of the matched 0x2E1BE0 / 0x2E3A40 / 0x2E3ED0 — same
   shape), 0x2E04D0 (0x700, the only caller of 0x2DFF40), 0x2DF5C0 (0x760), then
   0x2DEA60 (0x920) as budget allows. Layout question left by batch 71: ShopWork has an
   array at 0x7F0 that runs past the 0x800 work block — settle it from these functions'
   accesses and write the answer into the notes.

3. **Do this first, before part 1** (decided by the main session after batch 74's
   report): the HI16/LO16 pairing fix in `tools/mwcc_try.py`, exactly as
   `docs/notes/batch74.md` section "MATCH* artifact" describes (`compare()` pairs each
   LO16 with the last HI16 of the symbol in offset order; MWCC writes each HI16 directly
   followed by its LO16 in `.rel.text` and GNU ld pairs in table order — pair in table
   order; the three-line change is described there, the scratch copy
   `scratch_b74/mwcc_pair.py` may be gone). Proof it is right: `tools/harness_all.py`
   still says every unit clean, `tools/check_parked.sh` scores do not get worse, and
   `tools/dk.sh python3 tools/mwcc_try.py staging/StatePostBattle.c --data` plus the three
   parked files `staging/nonmatching/StatePostBattle/func_0022C6A0.c`, `func_0022CC80.c`,
   `func_0022F5D0.c` now say MATCH instead of MATCH*. Do **not** edit
   `staging/StatePostBattle.c` or those parked files (batch 77 promotes them). Note in
   guide §2 what MATCH* still means after the fix.

PARKED, do not retry: StateShop 0x2DF380, 0x2E18F0, 0x2E3720.
Commit: `tools/commit_batch.sh build 75 "<what>" staging/StatePreBattle.c staging/nonmatching/StatePreBattle`.
Expected from part 1: +18 functions, 61 C units.

**CHECKPOINT after 75 and 76 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 77 | real build | promote StatePostBattle, apply study fixes, large functions of the new units

Needs: 74, 75 and 76 ticked.

1. `staging/StatePostBattle.c` → `src/StatePostBattle.c` with `tools/promote.py`,
   following the promotion list of `docs/notes/batch74.md` (11 of 19 functions match in
   the harness; the unit's `.bss` 0x597C20–0x598480 is one struct extern). Three more
   functions are true matches that the old harness showed as MATCH* (func_0022C6A0,
   func_0022CC80, func_0022F5D0, 3,536 bytes; parked files in
   `staging/nonmatching/StatePostBattle/`): batch 75 fixed the harness pairing — put the
   three into the C file too; the sha1 gate of the real build is the judge (if one of
   them breaks the sha1, it goes back to `INCLUDE_ASM` and the notes say why). Really
   parked, do not retry: 0x22BD20, 0x22BE00. Copy its idioms into guide §6.
2. Apply the fix files of batch 76 (`staging/fixes/*.c`, if any; method in
   `docs/notes/batch76.md`); delete each fix file and the parked attempt it replaces; put
   the idiom into guide §6.
3. As templates, as budget allows: StatePreBattle's menu pages 0x230F30 (0x520), 0x233120
   (0x580), 0x232060 (0x520) (`docs/notes/batch72.md` "Suggested next group"), then
   SceneCharaSel 0x2AABA0 (0xB00, the sibling of the parked 0x2AB6A0).

Commit extra paths: `staging/StatePostBattle.c staging/nonmatching/StatePostBattle staging/fixes`.

---

## Harness-only lane

### [x] 74 | harness-only | StatePostBattle from scratch (staging)

New file `staging/StatePostBattle.c` for the unit StatePostBattle.c: text
0x22AF30–0x22FAA0, 19 functions (`grep -n StatePostBattle config/file_map.csv`: rodata
0x37BEA0–0x37C060, `.bss` 0x597C20–0x598480). All small functions, then the smallest
large ones up to the cap (templates). Models: `docs/notes/batch72.md` and
`staging/StatePreBattle.c` (StatePreBattle, the unit right after it in the image — reuse
its types and helpers and say so; read the file, do not edit it), the State units in
`src/`. Batch 72 found that StatePreBattle's `.bss` is probably **one static struct**
(one function reaches a far member through the first label + offset): check from the
start whether this unit's `.bss` accesses show the same, decide the work-block type
accordingly, and write what you find into the notes ("For the next review").
Until batch 73 has fixed `mwcc_try.py`, a large function that is still a placeholder
comment needs a scratch copy of the staging file with a tagged stub (batch 72's notes
describe the 10-line helper).

Notes → `docs/notes/batch74.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 74 "<what>" staging/StatePostBattle.c`.

### [ ] 76 | harness-only | study: which load chain / argument MWCC issues first

Needs: 73 ticked (it moves three of the member files; start after it).

A study, not a unit (about 30 harness runs in all; scratch in `scratch_sched/`). The
class: functions that are 95–99% exact where the only difference is the **order in which
MWCC issues two independent loads / computations**, or what lands in a branch delay
slot. Members (copy each file and its unit file into `scratch_sched/` first — batch 75
moves the StatePreBattle ones while you work):

- `nonmatching/SceneCharaSel/func_002AB6A0.c` (95.8%: the order in which a `sprintf`'s
  arguments are computed) — `docs/notes/batch70.md`.
- `nonmatching/SceneCharaSel/func_002AD970.c` (99.4%: one load lands in a delay slot).
- `staging/nonmatching/StatePreBattle/func_00232CF0.c` (96.2%: two compares differ in
  load order and `bne` operand order; unit file `staging/StatePreBattle.c`, or
  `src/StatePreBattle.c` once batch 75 has promoted it) — `docs/notes/batch72.md`.
- `nonmatching/ScenePreBattle/func_002D1A40.c` (33.9%, but structure exact: an inline
  sprite block whose record loads and temporaries are scheduled differently —
  `docs/notes/batch62.md`). Take it last; it may be a different class.
- More candidates: `grep -il "load order\|argument order\|delay slot\|schedul" -r
  nonmatching docs/notes` (the guide's §7 residual list names ~13 "scheduling" cases).

Method: for the smallest member, cut the function down to a minimal test that still
shows the original's order in its asm; then find what decides the order — the guide
already knows pieces (batch 54: "value arguments loaded last to first"; batch 65: byte
fields passed to `int` parameters → `u8` prototypes; batch 62 idiom 9: packet inputs read
into block locals in the original's load order). Vary: expression nesting and operand
order of a comparison (`a == b` vs `b == a`), a local introduced for one operand,
declaration order of such locals, the prototype's parameter types (width, signedness,
`const`), a call argument that is itself a call or an inline, `register`-like hints via
an early use, comma expressions, the `if` shape (`if (a != b) return;` vs nested).
Use `tools/gen_variants.py` templates (you may run it, not edit it) so that one run
tries a few dozen spellings.

Result: for every member you can make match, a fix file
`staging/fixes/<Unit>__func_XXXXXXXX.c` (the whole function, tagged for `mwcc_try.py`,
header: unit file it was checked against, exact command, its MATCH line). Notes →
`docs/notes/batch76.md`: the rule(s) in a form that can go into guide §6, which members
match, which do not and why, a list of other parked functions the rule should be tried
on. "This is what it is not" is a result too.
Commit: `tools/commit_batch.sh study 76 "<what>" staging/fixes` (leave `staging/fixes`
out if there is no fix file).

**CHECKPOINT after 75 and 76 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 78 | harness-only | StateTreasures from scratch (staging)

New file `staging/StateTreasures.c` for the unit StateTreasures.c: text
0x1EE660–0x1F0AA0, 17 functions (`grep -n StateTreasures config/file_map.csv`: rodata
0x37B110–0x37B340, `.bss` 0x582A40–0x582B70). All small functions, then the smallest
large ones up to the cap (templates). Models: the State units in `src/` (StateShop,
StateBattle, StatePreBattle), `docs/notes/batch72.md`, `batch74.md`.

Notes → `docs/notes/batch78.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 78 "<what>" staging/StateTreasures.c`.

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- Promote StateTreasures (after 78). At most two promotions per real-build batch.
- Large functions of open units, as templates (2–7 runs each since batch 67 — good
  real-build filler): StateShop's last (0x2DD770, 0x2E0BD0, 0x2E2980 after item 75);
  ScenePreBattle 0x2D0070, 0x2D0970, then the very large ones (`docs/notes/batch67.md`);
  SceneCharaSel 0x2A9410 (FPU), 0x2ADEE0 (phase switch, store-decode arguments in
  `docs/notes/batch70.md`); StatePreBattle 0x230900, 0x232580, 0x2345D0;
  tu_00147B30 0x14EAC0 (0x9D0, VU0 / FPU, has the vector template copy).
- VU0 functions (none attempted in the new units yet): ScenePreBattle pair 0x2D7320 /
  0x2D78C0 (check against vu0.h first), SceneStageSel 0x2B1360 / 0x2B1D00 / 0x2B2F90,
  SceneCharaSel 0x2A9CB0 / 0x2AA470 / 0x2AC6E0, StatePreBattle 0x22FB10, StateBattle
  0x1D8B50 (0x3D0, looks like `vu0Distance2XZ`), SceneTitle's group starting with
  0x2A7270 — a pilot batch on the smallest two would show whether the MotionManager VU0
  idioms carry over.
- SceneMugenSel is complete; optional: "%4d" / "%2d" (0x398E18 / 0x398E20) from C with
  the range 0x398E18–0x398E70 (`docs/notes/batch71.md`).
- Template double copy, more members (`docs/notes/batch68.md`, `batch69.md`): the matrix
  shape — ScenePreBattle 0x2D48F0 (72.7%, third copy open), 0x2D3850, tu_002BBF00
  0x2C04C0 — a small second study; tu_001E2F60 0x1E3580 parked at 84.4% (several
  templates in one block: the `lui` registers follow what the block loads first); six
  hits in asm-only units (StgAmbient 0x21EB30, tu_00208EC0 0x2096E0, tu_00221B50
  0x221C40, tu_00257480 0x257650, tu_0034B300 0x34B680, tu_00352ED0 0x353990).
- Older units: PartsSugo6's remaining 22 (`docs/notes/batch55.md`), cmnparts' remainder,
  ModelSugo6's last 5, effect's remainder, sc_ctrl's last 32 (incl. 0x1851C0),
  tu_002BBF00's 0x2BCC40 / 0x2BD0F0 / 0x2C1570, ObjAction 0x2BB4A0, Field, StgTexture 8,
  tu_00332E20, MotionManager's 11 large VU0 functions, SceneTitle's LZ family / 0x2A9360.
- Named units not opened yet: font (11 functions, 0x146310–0x147B20), Weapon (23,
  0x16BDA0–0x16E910), MiniMap (21, 0x218C10–0x21DAA0), StgAmbient (23,
  0x21E350–0x221AA0), ItemModel (19, 0x254C10–0x257480); then the unnamed `tu_*` units.
- Study candidates for a harness-only slot: the matrix triple copy (above); "argument
  left in a register" prototypes in older units (batch 71 found sc_ctrl's
  `func_00183090` declared with one parameter instead of two — a scan for callers that
  set a1 / a2 before calling a function declared with fewer parameters); the reread of
  `D_004E2F70` (a `GameState` member at 0x44C0 — sc_ctrl 0x18AAF0 is parked on it);
  register-assignment misses (most remaining parked functions of the staging-born units:
  SceneStageSel 0x2B5960, StatePreBattle 0x231C50, ScenePreBattle 0x2D9EA0 / 0x2DAAA0 /
  0x2CF4C0, SceneCharaSel 0x2AF680).
- Small chores: the file map's `.bss` boundary SceneTitle / SceneCharaSel is wrong by
  0xF8 (the work block starts at 0x5C1B00, batch 70) — correct `config/file_map.csv`
  when one of the two units next defines data; rewrite each parked file's score line
  from `tools/check_parked.sh`; `tools/local_protos.py` for the next header clean-up
  (e.g. `func_001B4EF0` declared in five C files with five types).
