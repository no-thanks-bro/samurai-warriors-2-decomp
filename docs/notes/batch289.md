# Batch 289 (real build): four small tool steps, then fresh functions of tu_00151020

## Part A

Summary: the item's four tool steps, no decomp (nothing in `src/` changed). Each tool is
tested below; every unit still passes (the commit's `tools/verify.sh`).

| step | tool | change |
| --- | --- | --- |
| 1 | `tools/case_stores.py` | a `jr` through a jump table (not `jr ra`) records its register state for every label of the table it dispatches on (the last `jtbl_X` an instruction named above it; all tables into the function if none), so those labels are its successors: the entry block's constants reach the cases |
| 2 | `tools/mwcc_try.py` | `--version NAME` (repeatable or a comma list) with `--variants`: only that version is compiled and printed, so `--short` / `--diff` / `--opdiff` show one version (as `tools/regwhatif.py --version`); an unknown name exits with the file's version names |
| 3 | `tools/check_fixes.py` | puts one `/* ... */` comment directly above each function's `//@` tag: what the function does from the fix file's header (below), wrapped at 100 columns; the per-file line notes `desc +N lines` |
| 4 | `tools/make_static.py` | `--help` / `-h` print the docstring (exit 0); no arguments, one argument or an unknown `-option` print the usage (exit 1); a missing file says so (before: `--help` was taken as the file name, a traceback) |

Step 3, which sentence: a sentence of the header that starts `What it is:` / `What it does:`
(the older headers' form, e.g. study 298's func_002F9D10), else the header's first sentence (a
`.` followed by a blank at parenthesis depth 0, not after `e.g` / `i.e`; a blank line ends it)
with its leading `func_X (Unit, 0xSIZE):` label left out. No comment when the file has no
header, when the first sentence is a match report (`Fix file (...) ... MATCHES`, `func_X (...) -
MATCH, batch N ...` - 37 of the last 40 fix files start that way), or when a comment already
ends on the line right above the tag (the unit's own; `desc: the unit's comment above the tag
kept`). The comment is as long as the sentence: study 300's func_001B8CB0 header gives six
lines - **a study should start a fix file's header with one short sentence of what the function
does** (written into `docs/decomp_guide.md` §2.4 with the tool line).

### Tests

- Step 1: `tools/case_stores.py 0x2F9D10 --rec W.a=0x8A0,0x14,19 --rec W.cur=0xA1C,0x18,2 --rec
  W.pl=0xA4C,0x14,2 --rec W.plk=0xA74,0x14,2 --rec W.c=0xA9C,0x14,2 --member W.frame=0xAC4
  --draft`: unknown values `?a3` / `?t0` 122 -> 4 (now 0x80 / 0x28, as m2c has them); the 4 left
  are real loads (`lbu a3, D_005E7B22` in case 25 and its twin block). The old and the new tool
  on 0x2ADEE0 (`--reg a2=O:0x5C1830`), 0x2CDBF0 and 0x2B5D10 (`--reg s1=W:0x5C1D30 --reg
  s0=O:0x5C1830`): identical output.
- Step 2: `tools/mwcc_try.py src/tu_001652F0.c --variants nonmatching/tu_001652F0/func_00166C40.c`
  (three versions) - `--version brk_ocf --short` prints one line and that version's diff;
  `--version brk,loop_cond --brief` two lines and their best; `--version nosuch` exits 1 with
  `no version nosuch in ... (brk_ocf, loop_cond, brk)`.
- Step 3: the 40 last deleted fix files (from git history, in `scratch_b289/fixes/`): the
  sentence comes out for func_001B8CB0, func_002ED2E0 (first sentence) and func_002F9D10 (`What it
  is:`), none for the 37 match-report headers. `tools/check_fixes.py --keep scratch_b289/keep` on
  four of them against today's units (their functions are C now, so the `//@` definition is the
  spot): 4 MATCH, every unit clean; func_002F9D10 `desc +2 lines`, func_001B8CB0 `desc +6 lines`,
  func_002ED2E0 `desc: the unit's comment above the tag kept` (the unit has `/* the windows of
  step k slide in ... */` there), sc_ctrl func_0018ADD0 none.
- Step 4: `--help`, `-h` (usage, exit 0), no arguments / only the file / `--frob` (usage, exit
  1), `src/nosuch.c` (says so), `--dry` on a copy of src/tu_002F9D10.c (works as before).

Docs: `docs/decomp_guide.md` - the `--version` option on the `--variants` line (§3) and the
description comment of `check_fixes.py` (§2.4); each tool's docstring says the same.

### For the next review

- Nothing blocked. The step-3 comment needs the studies' fix-file headers to open with one short
  sentence of what the function does (the old opening, "func_X (...) - MATCH, batch N ...", gives
  none): worth a line in the harness lane's standing lines.
- Tool calls used: about 30.

## Part B

### Standing line 3 (a commit of its own)

`staging/fixes/` was empty; `staging/improved/` held study 300's two tracked files of
tu_0027C110. Both checked with `tools/check_parked.sh` (OK 66.8% / OK 93.5%, the headers'
scores), moved to `nonmatching/tu_0027C110/func_0027C110.c` and `func_0027EBA0.c` (the
re-run lines now name those paths), and a `NON-MATCHING ... best attempt in ...` marker put
above each `INCLUDE_ASM` line in `src/tu_0027C110.c`. Nothing in the build changed.

### Summary

func_00154380 (tu_00151020, 0x1290, 1188 insns; never tried, no twin at 0.40 - best 0.27
func_0015DF70) written from the asm: **MATCH** in 10 compile runs (66% on the first template,
86% once the repeated block was a macro). Global (its caller func_00169C30 is in tu_00167600).
tu_00151020: 66 of 72 functions C now. Functions tried 1, matched 1.

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x154380 | 0x1290 | 10 | the hit reaction written three times as a block macro (HIT_REACT; the vu0 inlines and mot_anm are `jal`s inside an inline); its compare chain as if / else-if; remap with the record pointer in a local (remap_e); func_00153B50's k parameter u8; `o->f110 = ...; flag = 1;` order; the record test through `mot_rec`; the side loop's base written into an inline's parameter (side_ch) |

What the function is: the reaction of character o to a hit by p (prm = the attack record, a
local view HitPrm of the record types.h calls Atk; v = push direction; h = hit strength; f =
guard). k = hit from behind (`!(0 < f70 . v)`); the life record's flag 2 / prm f2C 0x400 clear
f172; prm f1C 8 calls func_0024E7C0; bit 19D.3 cleared; a boss in its last quarter
(func_001542D0) gets motion set D_004C6690, its weapons released and an effect at bone 0x15;
actions 0x3D..0x3F only play sound 0x229 and return 0. Then: the grab (Mov fA8:
func_00153B50, its result returned), the stagger timer (f172 > 0: func_00153FF0), a counter
(func_00153ED0 / func_00154070), and by prm f2C 0x400 and the action flags func_00154180 /
func_00152330 / func_00152820 / func_00152760 / func_00152480, the guard (f: Mov f64 = 5, done)
or the hit reaction (HIT_REACT: pushed, the action prm f0C + k remapped with random variants of
0x1A / 0x20 / 0x92, f44 from f09, f54 = n / (n + min(h / 2, 25))) / knock-down (HIT_FALL,
action k + 0x2C). Last: prm f28 0x10000 sets f54 = frames / prm f15, the side's three helper
characters (D_00484350[side * 3 + 0x89 + i]) get f160 capped at 30, and func_0015EB70 (asm)
unless bit 19C.7.

Runs: 1 - template with two inlines: 65.8% [calls] (vu0Normalize / vu0ScaleVector / mot_anm
became calls inside the inline); 2 - the inlines as block macros: 86.0% [flow]; 3 - the switch
as an if chain, remap through a record pointer, k forms: 96.2%; 4 - func_00153B50's k u8 (test
run: func_00153B50 still MATCH), a perm of the flag block: 96.9% (`o->f110` first); 5 - `(u32)i`
in the side index (rule B): 98.9%; 6 - the record test forms (`mot_rec` inline) x index forms:
99.2%, regwhatif "interference graph differs"; `--keep` showed the front end hoisting the index
base into the for-init block (codegen_entry) - the guide's shift rule (idioms 7286-7292);
7 - the core pragma sweep: nothing better; 8 - the base written into an inline's own parameter
(`s = s * 3 + 0x89; return &D_00484350[i + s];`): MATCH (also `s *= 3; s += 0x89;`; `[s + i]`
leaves one register); 9 - the clean version; `--data` 66/66, data OK.

Edits outside the function (all in src/tu_00151020.c unless named; the unit still 66/66):
- HitPrm gains f15 (u8), f1C (u16), f28, f2C (u32) - the fields of types.h's Atk at the same
  offsets (the record is one object; the unit keeps its view).
- func_00153B50's k parameter is `u8` (was int; it matches either way, and only u8 lets the
  caller pass its u8 k unmasked).
- Moved above func_00154380, unchanged: the Mdl / MdlSub / WSlot types with MDL / WSL, the
  WSLOT macro, the func_0016D940 / func_00164CD0 prototypes, set_b19D_0 and mot_anm (they were
  defined after it, for func_00156450 / func_00156EB0).
- New above the function: mot_rec, side_ch, set_b19D_3, set_b19F_4, remap_e, HIT_REACT,
  HIT_FALL; prototypes func_0024E7C0 (HitPrm * - its unit says T24EItem *: a fifth DISAGREE
  view), func_001692B0 (as its definition in tu_00167600.c), func_0015EB70 (as its parked file
  nonmatching/tu_00151020/func_0015EB70.c defines it: Atk *, so the call casts prm).
- src/tu_00167600.c: the caller's prototype comment no longer says "(asm)" (it keeps its own
  T167Mot view; prototype step: no change of types, the units stay as they are).
- `tools/check_parked.sh nonmatching/tu_00151020/*.c`: both OK at their scores (standalone).

### New idioms (into docs/guide/idioms.md 7605-7635 and the index)

- `jal vu0Normalize` / `jal mot_anm` from a block the original writes three times → a block
  macro with its own copies at the top.
- A compare chain on one value in ascending order → if / else-if, not a switch.
- `ori 0xFD60; addu; lbu 0xAB` where ours folds the member → the record address in a local.
- A u8 local passed unmasked to an `int` parameter → the callee's parameter is u8.
- The table base in the lower register for `o->f110->f08[p->f0C]` → an inline returning it.
- A loop's index base set up after the hoisted constants → the base written into an inline's
  own parameter (no front-end hoist).
- `c.lt.s 0, d; bc1t; ... xori` → `!(0.0f < d)`.

### What remains in the unit, next

tu_00151020: 66 of 72 C. Untried: func_0015AEF0 (0x1350, Part C), func_0015C640 (0x1930),
func_00159A80 (0x1470); parked: func_00156AF0 (99.6%), func_0015EB70 (97.8%). func_0015EB70 is
called by this function with seven arguments (t0 = bit 19F.4, t1 = flag 2 && !19F.4).

### For the next review

- Nothing blocked. The decisive step was the `--keep` capture (codegen_entry against
  after_loop_invariants) that pointed at the existing shift rule; worth keeping in the briefs:
  "a preheader order miss: compare those two stages first".
- Tool calls used: about 75.

## Part C

### Summary

func_0015AEF0 (tu_00151020, 0x1350, 1233 insns; never tried, no twin at 0.40 - best 0.33
func_001D5B60) written from the asm: **MATCH** in 5 compile runs (88.1% on the first template,
98.7% once the u8 frames were cast through int). Global (its caller func_0015EE50 is asm in the
same unit). tu_00151020: 67 of 72 functions C now. Functions tried 1, matched 1.

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x15AEF0 | 0x1350 | 5 | `(f32)(int)t->f05` for the u8 frames; the frame test as an inline `t151_cross` (tu_001D5740's t57_cross); `frm_open` for the f20 test; `wpn_kind` inline for the two weapon blocks; the `||` before `&& !o->b19C_7` as an inline returning `fl != 0 || elem_rec(s)->f08 != 0` with the record pointer from an inline; `o->f17F > 1` / `(int)MV_T5C(mv) > 0x1E` (slti at); `o->m.b9C_2` read through o; the clamp `(0.0f > x) ? 0.0f : x` |

What the function is: the per-frame update of a character's action. A pending action
(Mov h98 != 0xFFFF) is started (f44 = -1, f48 = 0, v20 = SPR vector, func_00156EB0; a held
character is released through func_0016AF20 / func_00150DE0). Then by o->f155: 0 = the facing
update (func_00157C70 / func_00157F00 / func_00158270, the f58 angle wrapped with PI_WRAP), the step
sounds (func_001D5B60 0/1/2), func_001D72F0, the ambience-slot dust every 8*dt frames, the
water effect func_0025CA40, the element flag word fl (bits from the attack record's f28 / f2C /
f1C, the frame window f05 / f06 / f16, o->f118, the Chara bits 19E.0/1/3, f168, f192, f17E / f17F)
passed to func_0024A0A0 when fl or the last word (D_0059AB28[side].f08) is nonzero, and to
func_0024A370 when bit 19E.5; at frame f05 the attack's start effect (weapon slots
func_00158D40 kind 0 / 1 / 3, func_001D7BE0, the eleven item starters func_0024D360 ..
func_0024DA10); f28 0x200000 / 0x400000 set / clear bit 19D.3; the step sounds of actions 0xE /
0xF / 0xB1 (frames 2 / 6), 0x79 (20 / 23) and 0xB4 (D_00362E70 per character id). 1 = the step
sounds of 14 action ids. Last the Mov f64 timer: counted down by dt, clamped at 0, returns 0
while it runs and 1 when it is out.

Runs: 1 - first template: 88.1% [flow] (`(f32)t->f05` of a u8 took the unsigned path, +106
insns); 2 - `(f32)(int)`: 98.7% (the `||` as a value, `lw 0x8` folded, the clamp compare); 3 - the
`||` inline forms x clamp forms: 99.5% [regs] (two `slti at`, `lb 0x27C(s4)`, `lw 0x0`); 4 - `>
K-1` forms, `o->m.b9C_2`, pointer forms of the record: 99.9% [referent] (`lw 0x8(v0)` only; a
pointer local inside the inline hoists the address above the `fl != 0` test); 5 - the record
pointer returned by an inline inside the `||` (also an inline with the pointer local, called as
the `||`'s right operand): MATCH. Clean version: `--data` 67/67, data OK.

Edits outside the function:
- include/types.h: `Atk.f16` (u8, 0x16; was in pad14), `Atk.f20` (s16, 0x20; was in pad1F) and
  Chara `u16 f192` (was pad192[2]). `tools/check_parked.sh`: 211 OK, 0 BROKEN (the two MATCH are
  the Stage files that already said 100%); `tools/harness_all.py`: 238 units, 0 bad.
  docs/guide/headers.md records it.
- src/tu_00151020.c: includes tu_0024A2C0.h and StgAmbient.h; the Gnd view names f1D (u8 at 0xED,
  the ambience slot); new above the function: prototypes of 18 callees (the item starters typed
  with `Atk *` - their units say T24DItem / T24DBItem / T24EItem: more DISAGREE views), the
  externs D_0039C56C, D_004E2FB4, D_0059AB28 (local view T151Elem, f08 = the last flag word),
  D_00362E70 (`s8 [][2]`; the asm names the second byte D_00362E71 - `[i][1]` gives the same
  code), the inlines t151_cross, amb_on, frm_open, elem_rec, elem_due, wpn_kind.
- include/StgAmbient.h: its comment no longer says the function is asm.

### New idioms (into docs/guide/idioms.md 7636-7654 and the index)

- `lw v0, 0x8(v0)` after the array base where ours folds the member into `%lo(D + 8)` → the
  record pointer returned by an inline.
- A materialised `||` (`sltu; bnez; ...; sltu; beqz`) before an `&&` → an inline returning
  `a != 0 || b != 0`.
- `slti at, v0, K; bnez at` (ours `slti v0, v0, K`) → `x > K - 1`; `x >= K` gives the v0 form.
- A clamp at zero with `c.le.s 0, x` → `(0.0f > x) ? 0.0f : x`.
- A Mov bitfield read as `lb 0x27C(s4)` (ours through mv) → `o->m.b9C_2`.

### What remains in the unit, next

tu_00151020: 67 of 72 C. Untried: func_0015C640 (0x1930), func_00159A80 (0x1470), func_0015EE50
(the caller of this function; asm); parked: func_00156AF0 (99.6%), func_0015EB70 (97.8%).

### For the next review

- D_0039C56C (.sbss) and D_004E2FB4 (.bss game state word) are local declarations in several C
  units now (effect.c / tu_00151020.c; StgAmbient.c, tu_001D5740.c, tu_001DEA00.c, tu_002E9440.c,
  tu_00151020.c), all with the same type: a header move (types.h next to D_004E2F80, or
  effect.h) is a small clean-up item for a real-build part.
- m2c showed extra arguments for func_001D7BE0 / func_0024DAA0 / func_001D80B0 (registers that
  happened to hold values); the definitions' prototypes were right - func_001D7BE0's `side` is
  o->f14E kept in a1 from the test above.
- Tool calls used: about 45.

## Part D

### Summary

Apply part (standing line 3): study 302's three tracked fix files are in the build - 3 functions
matched, 0x8E0 + 0xDE0 + 0x570 = 0x1CB0 bytes, no data, no header change:

- sc_ctrl: func_0018B1B0 (0x8E0) - study 302 Part A (the `(f32)` cast on the screen y in sc_spr,
  `for (j = 0, map = ...; ...)`). sc_ctrl keeps 6 asm functions, all parked.
- MiniMap: func_0021CC70 (0xDE0) - study 302 Part C (MN_ARROW reads its three floats first).
  MiniMap keeps 1 asm function (func_00218550, parked).
- effect: func_001D0F10 (0x570) - study 302 Part B. First (as the queue item said) the swap of
  func_001D1480's parameters to `(u32 *p, FxHdr *h, f32 f, u32 a)`: its definition in
  `src/effect.c`, then the prototype and the call in `src/tu_00257480.c` (`(p, n, s->t, r)`)
  and `src/tu_002F3C20.c` (`(p, n, t, r)`). Each unit kept its result: tu_00257480 10/10,
  tu_002F3C20 21/21 + data OK, effect 161/161. effect keeps 2 asm functions, both parked.

`tools/check_fixes.py --apply` on the three: MATCH 565/565, 885/885, 347/347; MiniMap 24/24,
effect 161/161, sc_ctrl 124/124, data OK. Its new description comment (Part A, step 3) is above
each of the three functions.

### Linkage

`tools/static_scan.py MiniMap effect sc_ctrl` listed the three new functions as candidates (plus
func_002191D0, func_00182BE0, func_00188EC0, func_0018B130, which earlier batches left global -
not touched). `tools/make_static.py` made func_0021CC70, func_001D0F10 and func_0018B1B0 static;
`tools/harness_all.py`: units 238, bad 0.

### Parked files

- `nonmatching/MiniMap/func_00218550.c` broke (`check_parked.sh`: func_00191070 redeclared): the
  fix's head brought `int func_00191070(u8 *c);` into src/MiniMap.c, the parked file had `u8`.
  Its header (item 4) already said the callee returns int: changed to `int` - now **74.2%** (was
  73.9%), the header's first score updated.
- `nonmatching/tu_0034B300/func_0034CC10.c`: study 302 Part C's header line copied in (no gain,
  the rebuildconditionals cause); still 97.6%.
- `tools/check_parked.sh` after all: 207 OK, 0 BROKEN (the two MATCH files are the standalone
  Stage files whose headers say 100%, as before).
- `tools/tidy_comments.py --apply`: one stale `(asm)` mark in src/MiniMap.c (func_00191070 is
  in tu_00190780.c now).

### Guide

Study 302's forms into `docs/guide/idioms.md` 7655-7692 (six entries: the `(f32)` cast for a
constant product, a correction note to 4552-4558, the loop preheader order, the float parameter
before trailing ints, the floats first before an index chain, the not-rebuilt select) and six
index lines; `tools/guide_index.py --check`: INDEX OK 554 references.

### Timing

One group (3 fix files, 5 units touched): from the first edit to the commit script's `RESULT:`
line - see the commit script's run (about 7 minutes of work before it).

### For the next review

- A fix file's head can add a prototype that clashes with a parked file of the same unit
  (`check_fixes.py` checks the fix against the unit, not the unit's other parked files): run
  `tools/check_parked.sh nonmatching/<U>/*.c` after each apply (here it caught one).
- The untracked `staging/fixes/tu_00181470__func_00181470.c` belongs to the running study 302
  Part D: left alone.
- Tool calls used: about 30.
