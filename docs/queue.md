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

Last checkpoint: after batch 104 (2026-12-06; batches 97–104 are in `git log`). **Stopped
there on the user's request — nothing is running.** First when the user says "continue":
launch 105 and 106 together.
Next free batch number: **111**.

---

## Real-build lane

### [x] 105 | real build | promote the front of tu_00302200, the unit's back, ScenePreBattle 0x2CDBF0, the `vcallms` form

1. Promote `staging/tu_00302200.c` into `src/tu_00302200.c`, following the five points of
   the promotion list in `docs/notes/batch104.md` (the unit exists already, so this is a
   merge by hand, not `tools/promote.py`: the staging definitions replace the
   `INCLUDE_ASM` lines of 0x302200–0x304820 in address order; func_003024E0 keeps the
   src copy; func_003037D0 stays `INCLUDE_ASM` and its parked file moves to
   `nonmatching/tu_00302200/`; the types go to the top of the file, T304Idx / T304Cam
   move up; `func_00305500` / `D_005EBF50` are rewritten as point 4 says; linkage as
   point 2 lists). 43 functions, 0x2140 bytes. Copy the "New idioms" of
   `docs/notes/batch104.md` into guide §6.
2. The back of the unit (0x304880–0x305AE0; 0x304AB0 and 0x305500 are C): first the
   siblings of the front's twelve wrappers — 0x3054A0 (0x30), 0x3054D0 (0x30), 0x305530
   (0x60) with the front's macros and `D_005EBF50` (check 0x305530's two constants) —
   then the other 15, "draft all, compile once", smallest first: 0x305590 (0x30),
   0x304910 (0x50), 0x3055C0 (0x50), 0x304960 (0x80), 0x304880 (0x90), 0x305180 (0xA0),
   0x3053F0 (0xB0), 0x3049E0 (0xD0), 0x3050A0 (0xE0), 0x3059A0 (0x140), 0x304F40
   (0x160), 0x3057F0 (0x1B0), 0x305220 (0x1D0), 0x305610 (0x1E0), 0x304BE0 (0x360).
   Their callees in the front are static C above them now (the registers kept across
   those calls come from that).
3. ScenePreBattle 0x2CDBF0 (0x1290) as a template (`docs/notes/batch67.md`). It was
   deferred by three batches in a row — do it before anything below; the
   70%-after-3-runs rule applies.
4. A `vcallms` form for `include/vu0.h`: SceneCharaSel 0x2AC6E0 has `qmtc2.ni $t1, $vf1;
   vcallms 0x0; qmfc2.i $t1, $vf1` and ScenePreBattle 0x2D3850 has a `vcallms 0x70`
   (`docs/notes/batch99.md`, `batch101.md`). Find a spelling with `tools/od.sh` (at most
   6 small compiles) and put it into `include/vu0.h` with a guide line; if none gives
   those words, write down what was tried. If one does: SceneCharaSel 0x2AC6E0 (0xE40,
   10 calls; func_002A76E0 with batch 81's prototype) as a template.

Do NOT touch `staging/tu_00305AE0.c` (batch 106 is writing it; it reads
`src/tu_00302200.c` — it works from a copy).
Commit: `tools/commit_batch.sh build 105 "<what>" staging/tu_00302200.c staging/nonmatching/tu_00302200`.

### [x] 107 | real build | promote tu_00305AE0, tu_00236970's remainder, Field 0x18DE30

Needs: 105 and 106 ticked.

1. Promote `staging/tu_00305AE0.c`, following the promotion list of
   `docs/notes/batch106.md`. Decision (main session, after batch 106's report —
   `docs/notes/batch106.md` "Unit boundary"): the 24 contiguous file-map text rows
   tu_00300360 … tu_0030AAD0 (0x300360–0x30B0B0) are one source file. Merge them into
   **one C unit named `tu_00300360`** (0x300360–0x30B0B0): the three C files
   `src/tu_00300360.c`, `src/tu_00300B80.c`, `src/tu_00302200.c` joined in address order
   (settle clashing local names / types; their `nonmatching/` directories and headers
   follow the new name), then the staging file's functions at 0x305AE0–0x3077F0, one
   `INCLUDE_ASM` line per function for everything still asm (tu_00301FC0 and
   0x3077F0–0x30B0B0); `func_00300360` and `func_00302500` become `static`, the linkage
   of the rest as the notes of batches 104 and 106 list; `config/units.csv` gets one row
   and the file map's text / data rows are corrected as the promotion list says (the
   `.bss` 0x5E7BD0–0x5EC590 and `.sbss` rows; D_0039C7C0 / C4 / C8 belong to the old
   tu_00302200 part). Do it in two builds: first the merge alone with every function
   as it is now (sha1 must stay OK and the progress number the same), then the
   staging functions and the static linkage. The sha1 gate is the judge — if the wide
   merge does not match, fall back to the narrowest merge that does and say so in the
   notes. With `func_00300360` / `func_00302500` static, re-check the parked files of
   the three old units once (`tools/check_parked.sh`: 0x3037D0 calls func_00300360).
   Copy the unit's idioms into guide §6.
2. tu_00236970 (0x236970–0x23A040, 37 functions; batch 103 typed it — `TuNode`, `TuSet`,
   `TuLink`, `TuPath`, `TU_ENTS`, Field.h's `FldInfo.f1D` / `FldCell.f20`; guide §6
   "tu_00236970 (batch 103)"): the functions from 0x236D20 on that are still
   `INCLUDE_ASM` (sizes from `config/functions.csv`), all small ones "draft all, compile
   once", then the large ones as templates. PARKED, do not retry: 0x236970 (96.9%),
   0x236C40 (92.3%), 0x2374F0 (91.6%), 0x238780 (70.1%).
   (Step 1 is larger than first planned: steps 3 and 4 are "as budget allows".)
3. Field 0x18DE30 (0x5E0: the table D_0037C460 of 11 × {fn, arg}, shared with
   tu_00236970 0x238780 and Field 0x18F590, and a binary heap; a constant-init loop
   guard, `docs/notes/batch90.md`) as a template.
4. As budget allows: ScenePreBattle 0x2D0970 (0xA70, parked 89.1%: the font pointer
   `&D_00361E70` and `t->f460` are in swapped a-registers) with batch 102's numbering
   rules (guide §6, the block of the batch 102 study: a local that is copied to a call
   argument keeps declaration order, the others are numbered at their first
   definition), at most 3 runs.

Batch 108 (study) works on scratch copies; nothing of it is in your paths.
Commit: `tools/commit_batch.sh build 107 "<what>" staging/tu_00305AE0.c`
(add `staging/nonmatching/tu_00305AE0` if the unit has parked files).

**CHECKPOINT after 107 and 108 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 109 | real build | apply the matrix study, the matrix functions, large functions

Needs: 107 and 108 ticked.

1. Apply the fix files of batch 108 (`staging/fixes/`, table in `docs/notes/batch108.md`;
   re-run each file's check command first; MATCH → `tools/apply_variant.py`, delete the
   parked file; NOT A MATCH → the `//== best` of its parked file). Put the study's form
   for the 4 × 4 matrix template into guide §6 next to the vector form of batch 68.
2. If the study found the form: ScenePreBattle 0x2D3850 (0x10A0, four matrix copies, a
   `vcallms 0x70`, a byte-clear loop; `docs/notes/batch101.md`) and StgAmbient 0x21EB30
   (0xA20) as templates. If it did not, skip both.
3. As budget allows, as templates: what item 105 / 107 did not reach, in their order;
   then StatePostBattle 0x22DAF0 (0x1AD0, the update, three jump tables) last.

Do NOT touch `staging/tu_001DB650.c` (batch 110 is writing it).
Commit: `tools/commit_batch.sh build 109 "<what>" staging/fixes` (leave `staging/fixes`
out if batch 108 left no fix file).

---

## Harness-only lane

### [x] 106 | harness-only | tu_00305AE0 from scratch (staging)

New file `staging/tu_00305AE0.c` for the unit after tu_00302200: text 0x305AE0–0x3077F0,
17 functions (0x305AE0 0x470, 0x305F50 0x50, 0x305FA0 0xD0, 0x306070 0xE0, 0x306150
0x120, 0x306270 0x10, 0x306280 0x70, 0x3062F0 0x250, 0x306540 0xA0, 0x3065E0 0x3B0,
0x306990 0x40, 0x3069D0 0x350, 0x306D20 0x230, 0x306F50 0x300, 0x307250 0x260, 0x3074B0
0x1A0, 0x307650 0x1A0; `grep -n tu_00305AE0 config/file_map.csv`: rodata
0x3981A0–0x3981B0, `.sbss` 0x39C7AC–0x39C7CC — of which D_0039C7C0 / C4 / C8 belong to
tu_00302200, `docs/notes/batch104.md` "Boundary and data"; find the `.bss` with
`tools/refs.py`). It is the neighbour of tu_00302200 (0x302200–0x305AE0, the effect
spawner unit; its func_00302500 is called from here and this unit's 0x307250 calls
func_00301FC0): take the shared types (`T302*`, `T304*`, `ActSlot`) from
`src/tu_00302200.c` and `staging/tu_00302200.c` — **batch 105 moves the staging file
into `src/tu_00302200.c` while you work, so copy both files into your scratch directory
at the start** and copy the types you need into your staging file under a comment
`/* from src/tu_00302200.c */` (the promotion drops the copies). The file map's
confidence is medium: check both ends first as `docs/agent_brief.md` §5 says, and look
for the evidence that showed tu_00302200's real extent (`docs/notes/batch97.md` "Unit
boundary": an argument register kept across a `jal` into the neighbour, or a call of
one of its static functions — the linkage list is in `docs/notes/batch104.md`
"Promotion list" point 2): if this unit is part of tu_00302200's file, or takes in
tu_003077F0 (9 functions, to 0x307DB0), say so in the notes under "Unit boundary" and
report `NEEDS FABLE: yes — boundary`. Run `tools/loop_guards.py --unit tu_00305AE0`
first. All small functions "draft all, compile once", then 0x3065E0 (0x3B0) and
0x305AE0 (0x470) as templates.

Notes → `docs/notes/batch106.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 106 "<what>" staging/tu_00305AE0.c`
(add `staging/nonmatching/tu_00305AE0` if the unit has parked files).

### [ ] 108 | harness-only | study: the 4 × 4 matrix copy from a `.data` template

A study (about 25 harness runs plus small `tools/od.sh` compiles; scratch in
`scratch_mtx/`; copy the member files and `include/*.h` there first — batch 107 edits
`src/tu_00236970.c`, `src/Field.c`, `src/ScenePreBattle.c` and headers while you work).
Batch 68 solved the **vector** shape of the template double copy with a 3-member union
(`docs/notes/batch68.md`, `batch69.md`, guide §6); the **matrix** shape is open and now
blocks about 2,000 instructions: in the original, row 0 is two `sq` plus three `swc1`
and rows 1–3 are one `sq` plus four `swc1` each, every word loaded fresh from the
template (`docs/notes/batch101.md` "ScenePreBattle 0x2D3850": a union of an H3 and three
V16 members filled member by member stored every word twice — not it).

Members: ScenePreBattle 0x2D48F0 (parked 72.7%, its third copy is the open part — the
smallest test bed in a C unit), ScenePreBattle 0x2D3850 (0x10A0, four copies, no parked
file), StgAmbient 0x21EB30 (0xA20), tu_002BBF00 0x2C04C0, tu_00147B30 0x14EAC0 (0x9D0,
has the vector template copy too), and in asm-only units tu_00221B50 0x221C40,
tu_00208EC0 0x2096E0, tu_0034B300 0x34B680, tu_00352ED0 0x353990.

Step 1, in miniature with `tools/od.sh` only: read the copy in two members' asm
(`tools/funcasm.py`) and write down the exact store pattern and which words come from
the template and which from registers. Then try source forms that could give "one `sq`
for the row, then `swc1` per word": an aggregate initialiser of a local matrix with some
non-constant elements (the constant part copied from a template, the rest stored after);
a struct assignment from a `static const` / `.data` matrix followed by member stores; a
union of a row-of-qwords view and a float view with the template assigned through one
and the elements through the other; the Sony `sceVu0FMATRIX` typedef (`float[4][4]`)
against a struct of four vectors; an inline that takes the template by value; the copy
as an inline-asm `lq` / `sq` macro of `include/vu0.h` followed by C stores. Step 2: the
form that gives the pattern goes into ScenePreBattle 0x2D48F0's third copy (one
`--variants` run, at most 4 runs), then one more member in a C unit. Step 3: a scan for
further members (`grep` the store pattern in `asm/`), listed with unit and size.

Result: fix files `staging/fixes/<Unit>__func_XXXXXXXX.c` for what matches (an attempt
that only improves goes there too, marked NOT A MATCH); for members without a parked
file only the form, not the whole function. Notes → `docs/notes/batch108.md`: the form
(or the list of what does not give it), members, residuals.
Commit: `tools/commit_batch.sh study 108 "<what>" staging/fixes` (leave `staging/fixes`
out if there is no fix file).

**CHECKPOINT after 107 and 108 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 110 | harness-only | tu_001DB650 from scratch (staging)

New file `staging/tu_001DB650.c` for the unit after StateBattle (a C unit,
0x1D8470–0x1DB650 — `src/StateBattle.c` and its header for shared types; check who
calls whom): text 0x1DB650–0x1DD9B0, 31 functions (0x1DB650 0x2D0, 0x1DB920 0x160,
0x1DBA80 0x170, 0x1DBBF0 0x20, 0x1DBC10 0x430, 0x1DC040 0x80, 0x1DC0C0 0x80, 0x1DC140
0x70, 0x1DC1B0 0x50, 0x1DC200 0x60, 0x1DC260 0x60, 0x1DC2C0 0x60, 0x1DC320 0x50,
0x1DC370 0x40, 0x1DC3B0 0xB0, 0x1DC460 0x60, 0x1DC4C0 0x60, 0x1DC520 0x80, 0x1DC5A0
0x50, 0x1DC5F0 0x50, 0x1DC640 0x60, 0x1DC6A0 0x2C0, 0x1DC960 0x240, 0x1DCBA0 0x90,
0x1DCC30 0x2E0, 0x1DCF10 0x1C0, 0x1DD0D0 0x2B0, 0x1DD380 0xE0, 0x1DD460 0x2C0, 0x1DD720
0x210, 0x1DD930 0x80; the file map has only its text row — find its data with
`tools/refs.py` and `tools/rodata_range.py`). The file map's confidence is low at both
ends: check them first as `docs/agent_brief.md` §5 says, with the evidence of
`docs/notes/batch97.md` "Unit boundary" in mind (it may be the end of StateBattle's
file). Run `tools/loop_guards.py --unit tu_001DB650` first. All small functions "draft
all, compile once", then 0x1DBC10 (0x430) as a template.

Notes → `docs/notes/batch110.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 110 "<what>" staging/tu_001DB650.c`
(add `staging/nonmatching/tu_001DB650` if the unit has parked files).

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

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
