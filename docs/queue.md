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

Last checkpoint: after batch 64 (2026-11-28; batches 60, 62, 63, 64 are in `git log`).
Next free batch number: **71**.

---

## Real-build lane

### [x] 65 | real build | promote SceneMugenSel, then StateShop / StateBattle next group

1. `staging/SceneMugenSel.c` → `src/SceneMugenSel.c` with `tools/promote.py`, following
   the promotion list of `docs/notes/batch64.md` (27 of 31 functions; three `static`:
   0x325B50 / 0x325C20 / 0x325CB0; everything else global). The rodata range
   0x398E28–0x398E70 in that list is reasoned, not built — the notes give the fallback;
   check it with the guide's rodata procedure. Copy the batch 64 idioms into guide §6.
   Model: `docs/notes/batch63.md` (the last promotion). Run `tools/verify.sh` before
   going on.
2. StateShop (`src/StateShop.c`): 0x2E5200 (0x420; the only user of the "StateShop.c"
   string at 0x38EF28), 0x2E57C0 (0x400), 0x2E5BD0 (0x500). With all three in C the
   unit's rodata range can grow to 0x38ED10–0x38EFF0 — check every item in the range with
   the guide's rodata procedure before changing `config/units.csv`. Notes:
   `docs/notes/batch57.md`, `docs/notes/batch60.md`.
3. If budget remains: StateBattle (`src/StateBattle.c`) 0x1D9880 (0x560). Notes:
   `docs/notes/batch59.md`.

Still PARKED, do not retry: StateShop 0x2DF380, 0x2E18F0, 0x2E3720; StateBattle 0x1D9530.
Do NOT touch `staging/SceneStageSel.c` (batch 66 is writing it).
Commit: `tools/commit_batch.sh build 65 "<what>" staging/SceneMugenSel.c staging/nonmatching/SceneMugenSel`.
Expected from part 1: +27 functions, 58 C units.

### [x] 67 | real build | parked-file check, variant tool, header clean-up, ScenePreBattle group

Needs: 65 ticked.

1. **`tools/check_parked.sh`** (new, report-only, never fails the build): compile every
   `nonmatching/**/*.c` the way its header's re-run line says (standalone files directly,
   `--variants` files against their unit) and print one line per file — `OK <score>` /
   `BROKEN <first error>` — and a count. Usage line in the script and in guide §2. Then
   repair the files it reports broken when the fix is a rename or a dropped duplicate
   declaration (known: `nonmatching/saveload/func_003205E0.c` — `Ent128` / `Big4E3090`
   redeclared, `func_00120C98` conflicting); list any other in the notes. Do not put this
   check into `tools/verify.sh` (it would slow every batch).
2. **`tools/gen_variants.py`** (new): the generic form of batch 64's
   `scratch_mugensel/gen_*.py` (described in `docs/notes/batch64.md`): a base function
   plus one small dictionary of spellings per part → one `--variants` file with all
   combinations of the chosen keys. Usage line in the script and in guide §2. If the
   scratch scripts are gone, write it from the notes' description.
3. **Header clean-up**, list in `docs/notes/batch60.md` ("Not done / left as it was"):
   StateBattle.c's ~43 local prototypes of functions that other C units define move to
   the owners' headers (new headers for sc_ctrl, StateDemo, DistantView, PartsSugo6,
   ModelSugo6 where missing); the camera-pointer conflict (func_0017A020 / 0x17A1F0 /
   0x179EC0: one `MmCam` in MotionManager.h plus casts at the other users). Every unit
   must still match after each move — `tools/verify.sh` after each group of moves; a move
   that breaks a match is reverted and noted, not forced.
4. As budget allows — ScenePreBattle (`src/ScenePreBattle.c`), in this order: 0x2D6610
   (0x560; same pattern as the matched 0x2DAF80 / 0x2D6170), 0x2CEF70 (0x550), 0x2D9010
   (0x650; calls 0x2D21C0). Notes: `docs/notes/batch62.md`, `batch63.md`.

PARKED, do not retry: ScenePreBattle 0x2CF4C0, 0x2D1A40, 0x2D48F0 (batch 68 studies its
class), 0x2D6CB0, 0x2D9EA0, 0x2DAAA0. Batch 68 (harness-only study) reads
`nonmatching/tu_00151020/func_001589F0.c`, `nonmatching/cmnparts/func_001B0250.c`,
`func_001B0B10.c` and `nonmatching/ScenePreBattle/func_002D48F0.c` — if you repair one of
them in part 1, change only declarations, not the function body.
Commit: `tools/commit_batch.sh build 67 "<what>"`.

**CHECKPOINT after 67 and 68 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 69 | real build | promote SceneStageSel, apply study fixes, StateShop / StateBattle rest

Needs: 66, 67 and 68 ticked.

1. `staging/SceneStageSel.c` → `src/SceneStageSel.c` with `tools/promote.py`, following
   the promotion list of `docs/notes/batch66.md`. Copy its idioms into guide §6.
2. Apply the fix files of batch 68 (`staging/fixes/*.c`, if any; method in
   `docs/notes/batch68.md`): put each function into its unit, verify, delete the fix file
   and the parked attempt it replaces; add the solved idiom to guide §6 and remove the
   "park on sight" line of guide §7 if the class is solved.
3. As budget allows: StateShop 0x2E49C0, 0x2E4DE0 (0x420 each); StateBattle 0x1D8B50
   (0x3D0, VU0, looks like `vu0Distance2XZ` — look at how MotionManager / other units
   wrote VU0 code in C before starting; park quickly if it does not fit).

Commit extra paths: `staging/SceneStageSel.c staging/nonmatching/SceneStageSel staging/fixes`.

---

## Harness-only lane

### [x] 66 | harness-only | SceneStageSel from scratch (staging)

New file `staging/SceneStageSel.c` for the unit SceneStageSel.c: text 0x2B03C0–0x2B6E30,
38 functions (`grep -n SceneStageSel config/file_map.csv`: rodata 0x38DC10–0x38DDAF, one
`.sbss` item at 0x39C718; disassembly under `asm/`). Its ~30 smallest functions, smallest
first, "draft all, compile once". Models and idioms: `docs/notes/batch64.md`
(SceneMugenSel, a sibling select-screen unit — reuse its types and helpers where the code
is the same, and say so in the notes; its file `staging/SceneMugenSel.c` is being promoted
to `src/SceneMugenSel.c` by batch 65 while you work, read whichever exists), the earlier
from-scratch units (`docs/notes/batch57.md`, `batch59.md`, `batch61.md`, `batch62.md`),
SceneTitle (`docs/notes/batch56.md`, `batch58.md`; `src/SceneTitle.c` /
`include/SceneTitle.h` for shared Scene helpers).

Notes → `docs/notes/batch66.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 66 "<what>" staging/SceneStageSel.c`.

### [x] 68 | harness-only | study: the `.data` template double copy

A study, not a unit (about 25 harness runs in all; scratch in `scratch_tmpl/`). The class:
a local array / vector / matrix initialised from its `.data` template, where the original
copies the template to the stack **more than once** (e.g. `lq/sq` of the whole block and
then `lwc1/swc1` per element again) and our C copies it once. Guide §7 marks it "Unsolved
(park on sight, batch 15)" — read that entry and the guide's §6 entries on template copies
first (`grep -n -i template docs/decomp_guide.md`).

Known members, each with a parked attempt whose header says how to re-run it:
`nonmatching/tu_00151020/func_001589F0.c`, `nonmatching/cmnparts/func_001B0B10.c`,
`nonmatching/cmnparts/func_001B0250.c`, `nonmatching/ScenePreBattle/func_002D48F0.c`
(the 4 × 4 float template D_0036D450 copied three times; `docs/notes/batch62.md`). Find
more with `grep -ril template nonmatching docs/notes`.

Method: start from the smallest member; cut it down to a minimal test function in
`scratch_tmpl/` that still shows the double copy in the original's asm; then vary how the
local is declared and initialised (aggregate initialiser vs struct assignment from a
`const` / `static const` object vs a typedef'd array inside a struct; an initialised local
that is then **assigned again** or copied to a second local; a nested block-scope local
shadowing an outer one; an inline function or macro that takes the array by value /
returns a struct; `const` on the local; float vs int element types; a union of a 128-bit
and a float view) until the copies appear in the same number and form. Compare with the
element-wise template copies that are already solved (guide §6, the 5- / 7-word int
arrays). Read `nonmatching/` and `src/` freely but do not edit them (work on copies in
`scratch_tmpl/`); batch 67 may change declarations in those parked files while you work.

Result: for every member you can make match, a fix file
`staging/fixes/<Unit>__func_XXXXXXXX.c` (the whole function, tagged for `mwcc_try.py`,
with a header saying which unit file it was checked against and the exact command and
its MATCH line). Notes → `docs/notes/batch68.md`: what produces each copy form, the idiom
in a form that can go into guide §6, which members match now, which do not and why. A
clear "this is what it is not" is a result too.
Commit: `tools/commit_batch.sh study 68 "<what>" staging/fixes` (leave `staging/fixes`
out if there is no fix file).

**CHECKPOINT after 67 and 68 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 70 | harness-only | SceneCharaSel from scratch (staging)

New file `staging/SceneCharaSel.c` for the unit SceneCharaSel.c: text 0x2A93A0–0x2AF810,
25 functions (`grep -n SceneCharaSel config/file_map.csv`: `.data` 0x36CB50–0x36CB60,
rodata 0x38D7C0–0x38DB90, `.sdata` 0x39C1A0–0x39C1A8, `.sbss` 0x39C710–0x39C718). All of
its small functions, smallest first, "draft all, compile once", then the smallest large
ones up to the cap. Models: `docs/notes/batch64.md` and `batch66.md` (the sibling
select-screen units — reuse types and helpers, say so in the notes), `src/SceneTitle.c`.
The unit's `.data` / `.sdata` items stay `extern` (defining them from C is not solved).

Notes → `docs/notes/batch70.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 70 "<what>" staging/SceneCharaSel.c`.

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- Promote SceneCharaSel (after 70). At most two promotions per real-build batch.
- SceneMugenSel's last 4 (after promotion): 0x324F80 (0x420) first, then 0x326250 (0xBD0,
  store blast — `tools/store_decode.py`, arguments in `docs/notes/batch64.md`), the two
  panels 0x3246D0 / 0x323DE0 last.
- ScenePreBattle after item 67: the VU0 sibling pair 0x2D7320 / 0x2D78C0 (check against
  vu0.h first), 0x2D0070, 0x2D0970, then the very large ones (list in
  `docs/notes/batch63.md`).
- StateShop's never-attempted large functions (list in `docs/notes/batch60.md`).
- SceneTitle's last functions: the VU0 group starting with 0x2A7270 (0x29DE40, 0x29E680,
  0x29ECB0, 0x29F470, 0x2A11B0, 0x2A1970). Parked: the LZ family, 0x2A9360.
- PartsSugo6's remaining 22 (list in `docs/notes/batch55.md`), cmnparts' remainder,
  ModelSugo6's last 5, effect's remainder, sc_ctrl's last 32 (incl. 0x1851C0),
  tu_002BBF00's 0x2BCC40 / 0x2BD0F0 / 0x2C1570, ObjAction 0x2BB4A0, Field, StgTexture 8,
  tu_00332E20, MotionManager's 11 large VU0 functions.
- Named units not opened yet: font (11 functions, 0x146310–0x147B20), Weapon (23,
  0x16BDA0–0x16E910), StateTreasures (0x1EE660–0x1F0AA0), MiniMap (21,
  0x218C10–0x21DAA0), StgAmbient (23), StatePostBattle (19, 0x22AF30–0x22FAA0),
  StatePreBattle, ItemModel (19); then the unnamed `tu_*` units.
- Study candidates for a harness-only slot: inline / macro sprite-block scheduling
  (ScenePreBattle 0x2D1A40: how MWCC schedules the arguments of an inline — batch 54 saw
  "value arguments loaded last to first"); the SceneTitle LZ family; register-assignment
  misses in the promoted units (most parked functions of batches 57 / 59 / 61 / 62).
- `PB_ENT` idiom (batch 62: a cmnparts pack's entry table as a cast keeps the +0x10 in a
  register) — try it when a loop over pack images does not match in another unit.
- Header clean-up left after item 67: local declarations duplicated across C files (lists
  in `docs/notes/batch55.md`, `batch58.md`).
