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

Last checkpoint: after batch 112 (2026-12-07; batches 105–112 are in `git log`). **Stopped
there on the user's request — nothing is running.** First when the user says "continue":
launch 113 and 114 together.
Next free batch number: **119**.

---

## Real-build lane

### [x] 113 | real build | promote tu_001DB650, large functions

Needs: 111 and 112 ticked.

1. Promote `staging/tu_001DB650.c` (29 of 31 functions match; parked files in
   `staging/nonmatching/tu_001DB650/`: 0x1DBC10 97.4%, 0x1DD0D0 82.9%), following the
   promotion list of `docs/notes/batch112.md` (type and prototype conflicts with
   `src/sc_ctrl.c` / `include/types.h` are listed there — settle them with the
   "change the shared declaration, run `tools/harness_all.py` + `tools/check_parked.sh`,
   keep it only if nothing moves" test). Decision (main session): batch 112 found
   nothing that joins it to StateBattle's file, so it is a **new unit**,
   `tools/promote.py`, with the file map's row 0x1DB650–0x1DD9B0. The sha1 gate is the
   judge. Copy the notes' new idioms into guide §6.
2. One look at `nonmatching/Stage/func_00195130.c` and `func_001954B0.c`:
   `tools/check_parked.sh` reports both as MATCH standalone while their headers say
   87.3% (three batches noticed it). Try them in the unit (`tools/apply_variant.py`);
   if the build's sha1 holds they are done, if not write the reason (linkage / unit
   context) into their headers.
3. As budget allows, as templates, in this order: tu_00236970 0x239920 (0x4B0);
   StatePostBattle 0x22DAF0 (0x1AD0, the update, three jump tables).

Do NOT touch `staging/tu_00300360.c` (batch 114 is writing it; it reads
`src/tu_00300360.c` from a copy).
Commit: `tools/commit_batch.sh build 113 "<what>" staging/tu_001DB650.c`
(add `staging/nonmatching/tu_001DB650` if the unit has parked files).

### [ ] 115 | real build | promote tu_00300360's group B, tu_00236970 0x238A50, large functions

Needs: 113 and 114 ticked.

1. Promote `staging/tu_00300360.c` (batch 114: the functions of 0x309350–0x30B0B0) into
   `src/tu_00300360.c`, following the promotion list of `docs/notes/batch114.md` — a
   merge by hand as batch 111 did for group A (`docs/notes/batch111.md` part 1): the
   staging definitions replace their `INCLUDE_ASM` lines in address order, the types go
   to the top, parked files move to `nonmatching/tu_00300360/`, linkage as the list
   says. Decision (main session): if batch 114 reported that tu_0030B0B0 belongs to the
   file, widen the unit as batch 107 did (the merge alone first, sha1 OK and the same
   progress number; fall back if it does not match). Copy the notes' new idioms into
   guide §6.
2. tu_00236970 0x238A50 (0x430, parked 86.5%): one `--variants` run over the two
   scheduling spots its parked file's header names (the `&q[head]` start above the loop
   guard; the order of nd / the D_0037C410 base / `&blk[k][m]` in the inner preheader),
   at most 3 runs.
3. As budget allows, as templates, in this order: tu_00236970 0x237EE0 (0x440),
   0x237A90 (0x450); ScenePreBattle 0x2D0970 (0xA70, parked 89.1%: the font pointer
   `&D_00361E70` and `t->f460` are in swapped a-registers; batch 102's numbering rules
   and batch 107's "order of the assignments at a function's head", guide §6; at most
   3 runs).

Do NOT touch `staging/tu_001D5740.c` (batch 116 is writing it).
Commit: `tools/commit_batch.sh build 115 "<what>" staging/tu_00300360.c`
(add `staging/nonmatching/tu_00300360` if the group has parked files).

**CHECKPOINT after 115 and 116 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 117 | real build | promote tu_001D5740, large functions

Needs: 115 and 116 ticked.

1. Promote `staging/tu_001D5740.c`, following the promotion list of
   `docs/notes/batch116.md`. Decision (main session): a new unit with
   `tools/promote.py`, unless batch 116 found that it is part of a neighbour's source
   file — then merge the contiguous file-map rows as batch 107 did
   (`docs/notes/batch107.md` section 1). The sha1 gate is the judge. Copy the notes'
   new idioms into guide §6.
2. As budget allows, as templates: what item 115 did not reach, in its order; tu_002BBF00
   0x2C04C0 (0x10B0: starts with the matrix shape B copy of ScenePreBattle 0x2D3850,
   then its own UI routine — `docs/notes/batch109.md`); StatePostBattle 0x22DAF0
   (0x1AD0) last.

Do NOT touch `staging/tu_00300360.c` (batch 118 is writing it; it reads
`src/tu_00300360.c` from a copy).
Commit: `tools/commit_batch.sh build 117 "<what>" staging/tu_001D5740.c`
(add `staging/nonmatching/tu_001D5740` if the unit has parked files).

---

## Harness-only lane

### [ ] 114 | harness-only | tu_00300360 group B: 0x309350–0x30B0B0 (staging)

Needs: 110 and 111 ticked (batch 111 moved group A's `staging/tu_00300360.c` into
`src/`; you write a new `staging/tu_00300360.c`).

The last group of the C unit **tu_00300360** (see item 110 for the unit's facts and the
way of working; read `docs/notes/batch110.md` first — its types, families and linkage
continue here; copy `src/tu_00300360.c` into your scratch directory at the start): the
42 functions 0x309350 0xD0, 0x309420 0x90, 0x3094B0 0xE0, 0x309590 0x2A0, 0x309830
0xC0, 0x3098F0 0x70, 0x309960 0x30, 0x309990 0x140, 0x309AD0 0x40, 0x309B10 0x20,
0x309B30 0xC0, 0x309BF0 0x30, 0x309C20 0x190, 0x309DB0 0x1A0, 0x309F50 0x150, 0x30A0A0
0x90, 0x30A130 0xA0, 0x30A1D0 0x160, 0x30A330 0x30, 0x30A360 0x30, 0x30A390 0x40,
0x30A3D0 0x20, 0x30A3F0 0xD0, 0x30A4C0 0xA0, 0x30A560 0xA0, 0x30A600 0x1F0, 0x30A7F0
0x30, 0x30A820 0x70, 0x30A890 0x40, 0x30A8D0 0x80, 0x30A950 0x40, 0x30A990 0x120,
0x30AAB0 0x10, 0x30AAC0 0x10, 0x30AAD0 0x30, 0x30AB00 0x40, 0x30AB40 0x50, 0x30AB90
0x40, 0x30ABD0 0x30, 0x30AC00 0x80, 0x30AC80 0x320, 0x30AFA0 0x110 (all small). Item 115 promotes this group. The
unit ends at 0x30B0B0: check that end as `docs/agent_brief.md` §5 says (tu_0030B0B0,
0x30B0B0–0x30BFF0, may belong to the file too — evidence as in `docs/notes/batch106.md`
"Unit boundary"; if so, say it under "Unit boundary" and report
`NEEDS FABLE: yes — boundary`). "Draft all, compile once", smallest first.

Notes → `docs/notes/batch114.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 114 "<what>" staging/tu_00300360.c`
(add `staging/nonmatching/tu_00300360` if the group has parked files).

### [ ] 116 | harness-only | tu_001D5740 from scratch (staging)

New file `staging/tu_001D5740.c` for the unit before StateBattle (a C unit,
0x1D8470–0x1DB650; tu_001DB650 after it is the battle group module of batch 112 —
`docs/notes/batch112.md` for its types and the callers tool): text 0x1D5740–0x1D8470,
20 functions (0x1D5740 0x290, 0x1D59D0 0x140, 0x1D5B10 0x50, 0x1D5B60 0x1500, 0x1D7060
0x190, 0x1D71F0 0x100, 0x1D72F0 0x240, 0x1D7530 0xB0, 0x1D75E0 0xB0, 0x1D7690 0x20,
0x1D76B0 0x170, 0x1D7820 0x1F0, 0x1D7A10 0x140, 0x1D7B50 0x90, 0x1D7BE0 0x350, 0x1D7F30
0xC0, 0x1D7FF0 0xC0, 0x1D80B0 0x1D0, 0x1D8280 0x170, 0x1D83F0 0x80; file map: `.data`
0x368D90–0x368EA0, `.rodata` 0x378600–0x37AE40 — check both with `tools/refs.py` and
`tools/rodata_range.py`, the rodata row is suspiciously large). The file map's
confidence is low at both ends (before it: tu_001D5280, 2 functions): check them first
as `docs/agent_brief.md` §5 says, with the evidence of `docs/notes/batch106.md` "Unit
boundary" (a register kept across a call into the neighbour, a neighbour's static
callee, `.bss` / `.sbss` in reverse text order across the units, a table mixing units);
if the unit is part of a neighbour's file, say so under "Unit boundary" and report
`NEEDS FABLE: yes — boundary`. Run `tools/loop_guards.py --unit tu_001D5740` first. All
small functions "draft all, compile once"; 0x1D5B60 (0x1500) only as budget allows, as a
template.

Notes → `docs/notes/batch116.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 116 "<what>" staging/tu_001D5740.c`
(add `staging/nonmatching/tu_001D5740` if the unit has parked files).

**CHECKPOINT after 115 and 116 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 118 | harness-only | tu_00300360's front: 0x3003E0–0x301FC0 (staging)

Needs: 114 and 115 ticked (batch 115 moved group B's `staging/tu_00300360.c` into `src/`;
you write a new `staging/tu_00300360.c`).

The 23 functions of the C unit **tu_00300360**'s front that nobody tried (see item 114
and `docs/notes/batch110.md` for the unit's facts and the way of working; copy
`src/tu_00300360.c` into your scratch directory at the start): 0x3003E0 0x100, 0x300590
0x150, 0x3006E0 0x1C0, 0x3008A0 0xE0, 0x300980 0x1C0, 0x300B80 0x100, 0x300C80 0x60,
0x300CE0 0x50, 0x300D30 0x120, 0x300E50 0x130, 0x300F80 0x460, 0x3013E0 0x130, 0x301510
0x20, 0x301530 0x230, 0x301760 0xB0, 0x301810 0x220, 0x301B80 0xC0, 0x301C40 0x140,
0x301D80 0xD0, 0x301E50 0x50, 0x301EA0 0x60, 0x301F00 0xC0, 0x301FC0 0x240. Several are
matrix / vector helpers (func_00300590 is `(void *m, QVec *v)`), so VU0 forms of
`include/vu0.h` are likely. The unit starts at 0x300360 by the file map only (the
lowest proven address): check that start as `docs/agent_brief.md` §5 says. "Draft all,
compile once", smallest first; 0x300F80 (0x460) as a template.

Notes → `docs/notes/batch118.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 118 "<what>" staging/tu_00300360.c`
(add `staging/nonmatching/tu_00300360` if the group has parked files).

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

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
