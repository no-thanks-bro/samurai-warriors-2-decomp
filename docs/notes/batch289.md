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
