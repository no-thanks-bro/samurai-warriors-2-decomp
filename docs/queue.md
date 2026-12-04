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

Last checkpoint: after batch 88 (2026-11-30; batches 85–88 are in `git log`). **Stopped
there on the user's request — nothing is running.** First when the user says "continue":
launch 89 and 90 together.
Next free batch number: **95**.

---

## Real-build lane

### [ ] 89 | real build | promote StgAmbient, two tool fixes, VU0 and MiniMap functions

1. `staging/StgAmbient.c` → `src/StgAmbient.c` with `tools/promote.py`, following the
   promotion list of `docs/notes/batch88.md` (18 of 23 functions match; the unit row
   0x21E350–0x221AA0 is confirmed, rodata 0x37BD90–0x37BE18 from C; three functions carry
   per-function pragmas — keep them exactly as staged; the three parked files move to
   `nonmatching/StgAmbient/`, do not retry them). Copy its idioms into guide §6, and add
   the new mismatch class of its notes ("a `b` whose delay slot the original fills from
   the target") as a line in the guide's list of open classes.
2. Tools (both small): `tools/rodata_range.py` must end a unit's suggested range at the
   first item that another unit also uses (batches 81 and 87: folded labels of a shared
   table were counted as the unit's own); `tools/case_stores.py` must follow a `--reg`
   base per block until the register is redefined in that block (batch 85: stores through
   a base that other blocks reuse for a constant were missed).
3. As templates, in this order, as budget allows:
   - StatePreBattle 0x22FB10 (0xCF0, VU0, 39 calls; `docs/notes/batch87.md` "What
     remains" describes its start and its VU0 block — check `vu0.h` for the sub / length
     / scale helpers before writing it).
   - MiniMap 0x219F60 (0x500), then 0x2191D0 (0x8D0) (`docs/notes/batch86.md` "What
     remains": both reuse `mn_xyz` / `MN_ST`; when they are C, try `static` for the
     callees that only they call).
   - SceneCharaSel 0x2AC6E0 (0xE40, VU0, 10 calls; func_002A76E0 with batch 81's
     prototype).

Commit: `tools/commit_batch.sh build 89 "<what>" staging/StgAmbient.c staging/nonmatching/StgAmbient`.
Expected: +18 functions from part 1, 66 C units.

### [ ] 91 | real build | apply the loop study's fixes, StateShop's three untried large functions

Needs: 89 and 90 ticked.

1. Apply the fix files of batch 90 (`staging/fixes/*.c`, if any; `docs/notes/batch90.md`;
   re-run each fix file's check command first); put its rule into guide §6.
2. As templates, as budget allows: StateShop 0x2E0BD0 (0xC60), 0x2E2980 (0xC70),
   0x2DD770 (0xD40) — never attempted; the unit's idioms are in guide §6 "StateShop
   (batch 79)" (direct member vs cast view per access, the two-definition `or`). Then
   MiniMap 0x21B470 (0xAF0, sibling of the matched 0x21B220 — start from its loops).

3. Tool (small; decision of the main session): batch 90's study commit (a278422) also
   took in batch 89's staged `git mv` renames `staging/nonmatching/StgAmbient/*.c` →
   `nonmatching/StgAmbient/` although `tools/commit_batch.sh` commits with `--only` and
   those paths were not batch 90's (contents unchanged, no harm done). Find why (the
   `git add -A -- "$p"` step, the path list of the mode, or a rename with one side
   outside the given paths) and make a batch commit hold only that batch's own paths
   whatever another agent has staged; test it with `DRY_RUN=1` and a staged rename
   outside the paths. Say in the notes what the cause was.

Do NOT touch `staging/ItemModel.c` (batch 92 is writing it).
Commit: `tools/commit_batch.sh build 91 "<what>" staging/fixes` (leave `staging/fixes`
out if no fix file was applied).

**CHECKPOINT after 91 and 92 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 93 | real build | promote ItemModel, the remaining large functions of MiniMap / StgAmbient

Needs: 91 and 92 ticked.

1. `staging/ItemModel.c` → `src/ItemModel.c` with `tools/promote.py`, following the
   promotion list of `docs/notes/batch92.md`. Copy its idioms into guide §6.
2. As templates, as budget allows: MiniMap 0x218550 (0x6C0, VU0), StgAmbient 0x21FE00
   (0x9E0), MiniMap 0x21CC70 (0xDE0, the update with 14 calls), ScenePreBattle 0x2D3850
   (0x10A0, VU0; it has the matrix copy from a `.data` template, the shape that is not
   solved — if that copy is the only miss after 4 runs, park it with that note).

Commit: `tools/commit_batch.sh build 93 "<what>" staging/ItemModel.c staging/nonmatching/ItemModel`.

---

## Harness-only lane

### [x] 90 | harness-only | study: loops MWCC does not reduce or fold the usual way

A study (about 30 harness runs plus small `tools/od.sh` compiles; scratch in
`scratch_loop/`). Several functions miss — or match only with a per-function pragma — on
the *shape of a loop*, not on spelling:

- StateShop 0x2DEA60 (0x920, 60.3%): two of its loops keep an unfolded constant-init
  guard (`daddu t6, zero, zero; slti at, t6, 0x28; beqz`) and are not strength-reduced,
  while the other loops of the same function are. `#pragma opt_strength_reduction off`
  reproduces the main loop exactly, but then nothing else is reduced
  (`docs/notes/batch79.md` "Open" lists what was tried in miniature).
- StgAmbient (batch 88, `staging/StgAmbient.c` — batch 89 is promoting it to
  `src/StgAmbient.c` while you work; read whichever exists, do not edit it): 0x21E350
  matched only with the pragma trio, 0x221860 only with strength reduction off,
  0x2213B0 only with propagation off; 0x220860 (parked 97.9%) needs strength reduction +
  propagation off and still misses elsewhere. So in the original the loop shape is
  per function too. `docs/notes/batch88.md` has each case.
- MiniMap (batch 86, `src/MiniMap.c`): three functions needed a `volatile` re-read of the
  loop count (`docs/notes/batch86.md`, idioms and "For the next review").
- StatePreBattle 0x231C50 (0x410, 92.7%) and Stage 0x194420 (92.0%): a loop counter
  against a compiler-made pointer IV — registers swapped; init / increment orders and
  explicit pointers change nothing (`docs/notes/batch84.md`).
- StatePostBattle 0x22BEA0 (0x540, 43.4%): an 8×-unrolled shift loop that writes through
  one pointer IV and reads through another base (`docs/notes/batch83.md` "Parked").

The question: **what in the source makes MWCC treat one loop this way** — is there a C
construct that gives the pragma's code for a single loop, so the pragmas (and the
volatile re-reads) can be replaced by it and the parked functions matched?

Step 1, in miniature with `tools/od.sh`: candidates — the counter's address taken or the
counter stored to memory somewhere, the bound or the counter being a global / a struct
member re-read each pass, a `goto` / `continue` into the loop, `while (1)` with the test
inside, a counter that is also used after the loop, two counters stepped together, a
call in the body that could change the bound, the loop inside an inlined function,
`#pragma` pairs placed around one function-level inline. Start from the three StgAmbient
functions that match with a pragma: remove the pragma and find the spelling that gives
the same code. Step 2: one `--variants` run per parked member with what step 1 found, at
most 5 runs per member; work on scratch copies of the unit files.

Result: fix files `staging/fixes/<Unit>__func_XXXXXXXX.c` for what matches (also for a
matched function whose pragma can be replaced by plain C). Notes →
`docs/notes/batch90.md`: the rule (or the list of what does not matter), members solved,
residuals, and which other parked functions (`tools/check_parked.sh`,
`tools/scan_parked.py`) show the same loop shapes.
Commit: `tools/commit_batch.sh study 90 "<what>" staging/fixes` (leave `staging/fixes`
out if there is no fix file).

### [ ] 92 | harness-only | ItemModel from scratch (staging)

New file `staging/ItemModel.c` for the unit ItemModel.c: text 0x254C10–0x257480, 19
functions (`grep -n ItemModel config/file_map.csv`: `.data` 0x36C570–0x36C6C0, rodata
0x389D10–0x389D80, `.sbss` 0x39C6C0–0x39C6D4, `.bss` 0x5A2210–0x5A42E0). First check
the unit boundary as `docs/agent_brief.md` §5 says (the file map's confidence is
"medium"; the next unit tu_00257480 has a function at 0x257650 with the matrix template
copy). A model unit: models are `src/Weapon.c` (object + model instance + pool),
`src/ModelManager.c`, `src/ModelSugo6.c`. Decide the work-block types from all functions
before drafting. All small functions, "draft all, compile once", then the smallest large
ones up to the cap (templates). `.data` / `.sbss` / `.bss` stay `extern`.

Notes → `docs/notes/batch92.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 92 "<what>" staging/ItemModel.c`.

**CHECKPOINT after 91 and 92 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 94 | harness-only | font from scratch (staging), then the two units after MiniMap

Small units in one batch (one staging file per unit; verify each with
`tools/verify.sh staging/<Unit>.c`):

1. `staging/font.c` for the unit font.c: text 0x146310–0x147B20, 11 functions
   (`grep -n "font\.c" config/file_map.csv`: `.data` 0x361E40–0x362D30, rodata
   0x376CE0–0x376D50, `.bss` 0x47C0BC–0x47C0D0; the file map's confidence is low and
   Sony library code is near — check the boundary first, and check that the functions
   are MWCC code (`docs/decomp_guide.md` says how to tell GCC library code).
   `func_001475B0` of this range is declared in several C units, once with different
   types (MovieTelop — `docs/notes/batch55.md`): use the callee's entry code to decide.
2. `staging/tu_0021DBE0.c` (0x21DBE0–0x21DFD0, 1 function: the direction tables
   D_003772E0 / D_00377300, called by Field.c) and `staging/tu_0021DFD0.c`
   (0x21DFD0–0x21E350, 6 functions) — the two units between MiniMap and StgAmbient.
   Check first whether they are really two units or one (shared data, who calls whom);
   if one, write one file and say so in the notes.

Notes → `docs/notes/batch94.md` with one promotion list per unit.
Commit: `tools/commit_batch.sh staging 94 "<what>" staging/font.c staging/tu_0021DBE0.c staging/tu_0021DFD0.c`.

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- Promote font, tu_0021DBE0 and tu_0021DFD0 (after 94; the two small ones count as one
  promotion). At most two promotions per real-build batch.
- A from-scratch unit followed by its promotion in the next real-build batch is the
  best-paying pattern (batches 78 → 81, 82 → 83, 86 → 87: 55 functions, each promoted
  without a code change). Named units are running out (after ItemModel and font none is
  left unopened): the next ones are unnamed `tu_*` units — prefer units next to a
  finished one (same family, shared types), e.g. tu_00217F50 / tu_00217CC0 / tu_002179F0
  before MiniMap, tu_0021DFD0 before StgAmbient, tu_0016B970 / tu_0016E9E0 around Weapon,
  tu_00257480 after ItemModel.
- Study candidate (batch 87's result): **header prototypes decide the order in which a
  caller loads its arguments** — an `(int)` cast of a pointer argument is evaluated
  before the plain arguments; a `u8` parameter moves a pass-through byte. Scan the C call
  sites that pass `(int)`-cast pointers and the parked callers with scrambled argument
  loads (SceneCharaSel 0x2AF680 is one: "a call's argument order"); fix the prototypes
  in the owners' headers. A scan + about 20 runs.
- MiniMap's remainder after items 89 / 91 / 93: 0x21A820 (parked 97.5%) and its sibling
  0x21ABF0 (0x410) share one FPU-colouring block — solve it once for both.
- StgAmbient's remainder after item 93: 0x21EB30 (0xA20, the matrix-template trap);
  parked 0x21F9B0 (99.6%, one `mtc1` before a store instead of after), 0x220860 (97.9%),
  0x2210F0 (96.2%, the filled `b` delay slot).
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
  branch); ScenePreBattle 0x2D9EA0 / 0x2DAAA0 / 0x2CF4C0 / 0x2D1A40 (register pressure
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
