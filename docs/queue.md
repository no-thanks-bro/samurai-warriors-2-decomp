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

Last checkpoint: after batch 100 (2026-12-06; batches 97–100 are in `git log`).
**This sitting ends after batch 104** (the user asked for two intervals, 97–104, on
2026-12-06): after 103 and 104 the main session does the checkpoint and the full handoff
and launches nothing more.
Next free batch number: **105**.

---

## Real-build lane

### [ ] 101 | real build | promote tu_00234E40, merge tu_00302200 / tu_00304700 / tu_00304880, large functions

1. Promote `staging/tu_00234E40.c` with `tools/promote.py`, following the promotion list
   of `docs/notes/batch100.md` (the `config/units.csv` row goes between StatePreBattle
   and tu_00236970; 8 functions static, 10 global; no C-emitted data; both boundaries
   are confirmed). Copy its four idioms ("New idioms") into guide §6 — the packet steps,
   and the game's MIN form `(a > b) ? b : a`, which closes the guide's open note.
2. Decision (main session): **tu_00302200 (0x302200–0x304700, 39 functions), tu_00304700
   (0x304700–0x304880, 6 functions) and the C unit tu_00304880 (0x304880–0x305AE0) are
   one source file** (`docs/notes/batch97.md` "Unit boundary": 0x304AB0 keeps `a1` across
   its call of func_003024E0 at 0x3024E0, which MWCC does only for a callee defined
   earlier in the same file; that leaf reads D_005EC090, inside tu_00304880's `.bss`
   row). Merge them into one C unit named **tu_00302200**, text 0x302200–0x305AE0:
   `git mv src/tu_00304880.c src/tu_00302200.c` (its header and its `nonmatching/`
   directory the same way, if they exist), one `config/units.csv` row, one `INCLUDE_ASM`
   line per function of 0x302200–0x304880 in address order in front of the existing
   ones (45 functions — the list is in item 104), and the `config/file_map.csv` rows
   (text; the rodata row 0x398170–0x3981A0 and the `.bss` row 0x5EBF10–0x5EC590 keep
   their ranges under the new name). The sha1 gate is the judge: if the build does not
   match as one unit, fall back to the three rows, say so in the notes and skip step 3.
3. Then func_003024E0 (0x20, `return D_005EC090 + (u8)id * 32;`) as C in its place and
   0x304AB0 from its parked file (`nonmatching/tu_00304880/func_00304AB0.c`; its header
   has the static line). Check with `tools/refs.py` whether func_003024E0 has callers
   outside 0x302200–0x305AE0: if it has, it is not `static` — test whether a plain
   global definition above 0x304AB0 keeps `a1` too. Write **no other** function of
   0x302200–0x304880: batch 104 writes them in `staging/tu_00302200.c`.
4. As templates, in this order (the list is the main part of the batch, see
   `docs/agent_brief.md` on "as budget allows"; a large function still below 70% after
   3 runs is parked there):
   - StateShop 0x2DD770 (0xD40, 88 calls): findings in `docs/notes/batch99.md` "What
     remains" — its jump table `jtbl_0038ECE0` is below the unit's `.rodata` start in
     `config/units.csv` (0x38ED10), so widen that range first (check with
     `tools/rodata_range.py`; the file map has StateShop's `.rodata` from 0x38EC50);
     externs to declare; most callees are C already. Batch 99's m2c draft was scratch —
     make a fresh one.
   - ScenePreBattle 0x2D3850 (0x10A0, VU0; it has the matrix copy from a `.data`
     template, the shape that is not solved — if that copy is the only miss after 4
     runs, park it with that note).
   - SceneCharaSel 0x2A9410 (0x8A0, FPU); ScenePreBattle 0x2D0070 (0x900), 0x2D0970
     (0xA70), 0x2CDBF0 (0x1290) (`docs/notes/batch67.md`).
   - SceneCharaSel 0x2AC6E0 (0xE40, VU0, 10 calls; func_002A76E0 with batch 81's
     prototype) last: it has a VU0 micro call `qmtc2.ni $t1, $vf1; vcallms 0x0;
     qmfc2.i $t1, $vf1` (`docs/notes/batch99.md`) and `include/vu0.h` has no form for
     it. First find a spelling with `tools/od.sh` (at most 6 small compiles) and put it
     into `include/vu0.h`; if none gives those words, skip the function and write down
     what was tried.

Batch 102 (study) works on scratch copies; nothing of it is in your paths.
Commit: `tools/commit_batch.sh build 101 "<what>" staging/tu_00234E40.c`.

### [ ] 103 | real build | apply the temps study's fixes, the stack-slot lead, loop-guard and large functions

Needs: 101 and 102 ticked.

1. Apply the fix files of batch 102 (`staging/fixes/`, table in `docs/notes/batch102.md`;
   re-run each file's check command first). A MATCH file: apply it as its head says
   (`tools/apply_variant.py <unit> <fix file> fix`), delete its parked file and comment.
   A NOT A MATCH file replaces the `//== best` version of its parked file. Put the
   study's rule (or its list of what does not matter) into guide §6 next to the block
   "Register numbering: declaration order and later webs (batch 96)".
2. The stack-slot lead of batch 98 (`docs/notes/batch98.md` "New idioms" 1,
   `docs/notes/research1.md` §8: a value that merges two named variables at a join gets
   the 16-byte slot at +0; a single named variable gets a 4-byte home): one try each, at
   most 2 runs, on the two functions parked on a spill slot — func_001FDAA0 and
   func_002B9B40 (`ls nonmatching/*/func_001FDAA0.c nonmatching/*/func_002B9B40.c`) —
   and a guide line either way.
3. Loop-guard templates left from item 97 (`docs/notes/batch90.md` "Other functions
   with the same loop shape"): tu_00236970 0x238780 (0x2D0), 0x2374F0 (0x5A0), Field
   0x18DE30 (0x5E0).
4. Then what item 101 did not reach of its step 4 list (`docs/notes/batch101.md` "What
   remains"), in its order and with its notes. The 70%-after-3-runs rule applies.

Do NOT touch `src/tu_00302200.c`, its header or `staging/tu_00302200.c` (batch 104 is
writing the staging file and reads the other two).
Commit: `tools/commit_batch.sh build 103 "<what>" staging/fixes` (leave `staging/fixes`
out if batch 102 left no fix file).

**CHECKPOINT after 103 and 104 are both ticked (every 4 batches) — and the end of this
sitting: full handoff, nothing is launched after it.**

---

## Harness-only lane

### [ ] 102 | harness-only | study: how MWCC numbers compiler values (temps, CSE'd and hoisted values)

A study (about 25 harness runs plus small `tools/od.sh` compiles; scratch in
`scratch_temps/`; copy the member files and `include/*.h` there first — batch 101 edits
`src/StateShop.c`, `src/ScenePreBattle.c`, `src/SceneCharaSel.c` and headers while you
work). Batch 96's rule (guide §6 "Register numbering: declaration order and later webs
(batch 96)", `docs/notes/batch96.md`, `docs/notes/reg_study.md`): MWCC numbers a
function's values — parameters, real locals in declaration order, compiler values, then
the later webs of reused variables — and the later number gets the lower register.
Batch 97 found that the rule does not reach **compiler values**: in the members below
the swapped registers hold CSE'd sums, an `andi` result, values hoisted into a loop
preheader, a constant being built (`docs/notes/batch97.md` "The temps study candidates").

Members (parked files in `nonmatching/<Unit>/`; table in `docs/notes/batch96.md` "Other
parked functions with a register-only diff"), smallest first: sc_ctrl 0x18B130 (0x80, 2
bad, v0 / v1); ModelSugo6 0x2E64B0 (0x90, 2 bad, v0 / v1 in a `lui; ori` float
constant); Bullet 0x1B4B70 (0x60, 3 bad, a byte loaded into its own base register);
StgTexture 0x1FCB90 (0x100, 5 bad, a0 / a1); tu_00332E20 0x335220 (0x150, 5 bad, s0 /
s2: the `andi` of a call result and a plain copy of it); RelayCamera 0x343800 (0x1A0, 8
bad, s6 / s7 for two sums, and two `or` operand orders); Stage 0x194F50 (0x1E0, 15 bad,
t0 / t2 through one search loop); StatePreBattle 0x233120 (0x580, 19 bad, a1 / a2);
StateShop 0x2E3720 (88.4%, a cyclic shift of five t-registers in one loop preheader).

Step 1, in miniature with `tools/od.sh` and `tools/od_regs.py`: in which order do
compiler values get their numbers — order of first appearance in the source text,
evaluation order of the expression tree, order in which CSE / hoisting creates them?
Does naming the value (a local for the CSE'd sum, declared early or late) move it into
the real variables' order? What do the operand order of a commutative operator, two
values from one call result (the masked one and the plain copy), and a constant built
before or after its first use change? Step 2: per member one `--variants` run with what
step 1 showed, at most 4 runs per member. Step 3, only if a rule was found:
`tools/scan_parked.py` + `tools/scan_regonly.py` for further members, one run each.

Result: fix files `staging/fixes/<Unit>__func_XXXXXXXX.c` for what matches (an attempt
that only improves goes there too, marked NOT A MATCH). Notes →
`docs/notes/batch102.md`: the rule (or the list of what does not matter), members
solved, residuals.
Commit: `tools/commit_batch.sh study 102 "<what>" staging/fixes` (leave `staging/fixes`
out if there is no fix file).

### [ ] 104 | harness-only | the front of tu_00302200 from scratch (staging)

Needs: 101 ticked (it merges tu_00302200 / tu_00304700 / tu_00304880 into one C unit,
`src/tu_00302200.c`, text 0x302200–0x305AE0, and writes func_003024E0 as C; if its notes
say the merge fell back to three units, your work is the same and the file to read is
`src/tu_00304880.c`).

New file `staging/tu_00302200.c` for the functions of 0x302200–0x304880 that are still
asm — 45 in the list, less func_003024E0 if it is C in `src/` when you start: 0x302200
0xA0, 0x3022A0 0x90, 0x302330 0x20, 0x302350 0xC0, 0x302410 0x40, 0x302450 0x50,
0x3024A0 0x40, 0x3024E0 0x20, 0x302500 0xD0, 0x3025D0 0xE0, 0x3026B0 0x1A0, 0x302850
0x100, 0x302950 0x2B0, 0x302C00 0x20, 0x302C20 0xF0, 0x302D10 0x110, 0x302E20 0x130,
0x302F50 0x40, 0x302F90 0x80, 0x303010 0x70, 0x303080 0x110, 0x303190 0x10, 0x3031A0
0x3B0, 0x303550 0x280, 0x3037D0 0x520, 0x303CF0 0x20, 0x303D10 0x20, 0x303D30 0xB0,
0x303DE0 0x40, 0x303E20 0x3E0, 0x304200 0xD0, 0x3042D0 0x120, 0x3043F0 0x1C0, 0x3045B0
0x30, 0x3045E0 0x30, 0x304610 0x30, 0x304640 0x60, 0x3046A0 0x30, 0x3046D0 0x30,
0x304700 0x30, 0x304730 0x60, 0x304790 0x30, 0x3047C0 0x30, 0x3047F0 0x30, 0x304820
0x60. The back of the file (0x304880–0x305AE0, 20 functions, 19 of them C) is in the
build: take its types, work-block structs and externs from `src/tu_00302200.c` and its
header and do not invent second names for them — your file is that file's first part
and is put in front of its functions at the promotion. A type that lives only in the
`.c` file: copy it into the staging file under a comment `/* from src/tu_00302200.c */`
(the promotion drops the copies). Data: rodata 0x398170–0x3981A0, `.bss`
0x5EBF10–0x5EC590 (D_005EC090 is an array of 32-byte records); find the rest with
`tools/refs.py`. The start of the unit (0x302200) has low confidence in the file map:
check it first as `docs/agent_brief.md` §5 says. The twelve 0x30 / 0x60 functions of
0x3045B0–0x304820 look like one sibling family (one macro). Run
`tools/loop_guards.py --unit tu_00302200` first. All small functions "draft all, compile
once", then 0x3031A0 (0x3B0), 0x303E20 (0x3E0) and 0x3037D0 (0x520) as templates.

Notes → `docs/notes/batch104.md` with the promotion list (the functions go into
`src/tu_00302200.c` in address order in front of 0x304880; which declarations move to
the header; linkage of each function from `tools/refs.py`).
Commit: `tools/commit_batch.sh staging 104 "<what>" staging/tu_00302200.c`
(add `staging/nonmatching/tu_00302200` if the unit has parked files).

**CHECKPOINT after 103 and 104 are both ticked (every 4 batches) — and the end of this
sitting: full handoff, nothing is launched after it.**

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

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
