# Batch 138 — study: optimizer pragmas and `const` tables over the parked functions

Harness-only study (queue item 138). Nothing in the build changed; the results are 17 fix files
in `staging/fixes/` for item 139.

## Summary

- **Step 1, pragma sweep:** all 122 parked files of `nonmatching/` (a copy taken at the start),
  each one's best version compiled plain and once per pragma setting — 58 settings, every
  optimizer pragma the compiler accepts, each set to its non-default value. **5 functions MATCH**
  with one pragma around the function (one of them also needs a cast found in a follow-up run),
  13 more gain 2 points or more.
- **Step 2, `const` tables:** the 23 parked functions that read an extern `.rodata` object
  declared in C, one compile with the extern `const`: **Field 0x18E410 MATCH** (95.3%, both of
  its tables const); nothing else moved (one got worse).
- **Step 3, declaration order:** 5 permutation runs on parked functions at 97%+ with a register /
  spill residual (0x30A990, 0x2391A0, 0x1EB700, 0x257A50, 0x20F690 under its pragma): no change.
- **MATCH fix files (6 functions, 0x8E0 bytes):** StgTexture 0x1FE330 (0x1F0), effect 0x1CF3D0
  (0x110), tu_001F6F20 0x1F6F20 (0x190), tu_00300360 0x30AFA0 (0x110), SceneCharaSel 0x2AF680
  (0x190), Field 0x18E410 (0x1B0). **NOT A MATCH fix files (11):** Field 0x18D8E0 99.3%,
  ScenePreBattle 0x2D0970 98.2%, tu_0020ABD0 0x20F690 97.1%, and 8 lower ones (table below).
- No pragma is a unit-wide setting: put at the top of every C unit, each of the 12 tested breaks
  between 15 and 1568 of the 2299 matched functions.

## Facts about the pragmas (useful beyond this batch)

- **Which pragma names exist:** put `#pragma warn_illpragma on` and `#pragma warning_errors on`
  in front of a test file - every unknown pragma becomes `illegal #pragma` (an error). Without
  them **an unknown pragma is ignored silently**. Batch 131's "scheduling: no effect" was such a
  no-op: `scheduling` does not exist; the real one is **`#pragma schedule off`** (it changes code,
  research1 §10). Also illegal: `fp_contract`, `opt_schedule`, `instr_scheduling`,
  `optimizewithasm`, `opt_inline`, `opt_coalesce`, `opt_tail_call`, `register_coloring`,
  `opt_loop_unswitch` and similar guesses.
- **A pragma's default:** `#if __option(opt_dead_assignments)` is true when the setting is on at
  that point (MWCC's `__option`). Defaults at the build's flags (`-O4,p`): ON = every `opt_*` of
  the list below set to `off`, plus `global_optimizer`, `peephole`, `schedule`; OFF = the ones set
  to `on` below, plus `auto_inline`, `dont_inline`, `always_inline`.
- The 58 settings swept (the non-default value of each): `off` for opt_dead_assignments,
  opt_dead_code, opt_lifetimes, opt_loop_invariants, opt_propagation, opt_common_subs,
  opt_strength_reduction, opt_unroll_loops, schedule, opt_rotateloops, opt_rebuildconditionals,
  opt_strength_reduction_strict, opt_findoptimalunrollfactor, opt_vectorize_loops,
  opt_rebuildlogicals, opt_arithtransformation, opt_addtogetherconstantpartsoftreeexpressions,
  opt_collapselogicalselectionintobittest, opt_convertfpconsts, opt_createvectortemps,
  opt_decomposeaggregates, opt_foldconstants, opt_intrinsicfunctioncallscanhavesideeffects,
  opt_moveinvariantsinaddressexpr, opt_movepostops, opt_optimizecontrolflow,
  opt_optimizenonregaccess, opt_propagatemultiplydivideassignments, opt_pulloutconstants,
  opt_recomposeaggregates, opt_removeemptyloops, opt_scalarize, opt_scalarizebitfields,
  opt_scalarizeliveranges, opt_treetransformation, opt_unpromotemultipliestochartype,
  opt_unrollpostloop, peephole; `on` for opt_repositioncode, opt_returnloopdepthinstatementvalue,
  opt_reverseloops, opt_serializeassignments, opt_unpromotetypes,
  opt_unpromoteenumtointconversions, opt_useexpressioncostswhenlinearizingassignments,
  opt_rearrangemultiplesubscripts, opt_propagateequivalentscalartypes, opt_markcounterloops,
  opt_markvariablecounterloops, opt_marknonregtemps, opt_defineargorder,
  opt_docrossconversionofinductionreference, opt_dospecialmultiplyunpromotion,
  opt_branchlessexpensivethandiv, opt_addgotounrolledlooptest, opt_constnonchanging,
  optimize_for_size, opt_intelcompareoplinearizationhack. Left out: the dump / numeric ones
  (opt_alwaysdumpopts, opt_dumptypes, opt_unroll_count, opt_unroll_instr_count,
  opt_full_unroll_limit, opt_pointer_analysis_mode), C++-only opt_classresults,
  `global_optimizer off`, and the three that crash the compiler (research1: opt_prelinearize off,
  opt_generateconditionalassignments on, opt_pointer_analysis on). `peephole off` was swept for
  information only - it must not be used (guide §7); it never gave a step-1 gain.

## The tools (scratch, git-ignored — described here so they can be rebuilt)

- `scratch_sweep/sweep.py` (run as `tools/dk.sh python3 scratch_sweep/sweep.py [--set core|extra|all]
  [--base "<pragma> <value>"]... [--unit FILE] [-o OUT.tsv] [files / dirs]`): for every parked
  file, compiled the way `tools/check_parked.py` does (variants / standalone / fragment) but
  against copies `scratch_sweep/src/<Unit>.c` with `-I scratch_sweep/include` first. A variants
  file: one run finds the best version, then one variants file holds it plain and once per
  pragma, each wrapped `#pragma push` / `#pragma <name> <value>` / the version / `#pragma pop`,
  compiled in one `mwcc_try.py --variants` run. A standalone file: one copy per pragma with the
  target's `//@` tag + definition (to the first `}` in column 0) wrapped the same way. `--base`
  adds pragma lines to every version (the level-2 runs: best pragma + each other one). Output: a
  TSV row per file (score / bad per pragma) and a list of every MATCH or +2-point gain. The full
  run (122 files x 59 versions) took about 25 minutes with 20 parallel compiles.
- `scratch_sweep/constsweep.py LIST` (lines `<parked file> SYM[,SYM]`): rewrites every
  `extern ... SYM` declaration in copies of the parked file, of `src/<Unit>.c` and of all
  `include/` headers to `const` (`extern const T SYM[]`, a pointer table `extern T *const SYM[]`)
  and compiles the best version once per symbol and once with all. Compile errors (a non-const
  pointer taken from the table elsewhere in the unit) were patched by hand in the copies: a
  `(u8 *)` cast at the other functions' sites, `const T *` for the target's own locals.
- `scratch_sweep/mkfix.py SPEC`: writes a fix file from a parked file's best version plus pragma
  lines, runs its check and puts the result lines into the header.
- `scratch_sweep/glob.sh "<pragma> <value>"`: every `src/*.c` copy compiled with the pragma as its
  first line, match counts per unit (the whole-unit test below).

## Step 1 — the pragma sweep

Plain = the parked best compiled in today's unit (score / bad). "Worse" = how many of the 58
settings made it worse (how sensitive the function is). Two levels: the best single pragma, then
(for the near ones) that pragma plus each of the other 57 (`--base`).

| function | plain | best pragma (non-default value) | score | worse | level 2 |
|---|---|---|---|---|---|
| StgTexture 0x1FE330 | 95.2/7 | dead_assignments, optimizecontrolflow | **MATCH** | 6 | - |
| effect 0x1CF3D0 | 86.8/9 | dead_code, rebuildconditionals | **MATCH** | 3 | - |
| tu_001F6F20 0x1F6F20 | 99.0/1 | optimizecontrolflow | **MATCH** | 7 | - |
| tu_00300360 0x30AFA0 | 97.0/3 | dead_assignments, propagation, rebuildconditionals | **MATCH** | 3 | - |
| SceneCharaSel 0x2AF680 | 95.0/7 | arithtransformation | 98.0 | 6 | none; **MATCH with `(int)a` in one call** (below) |
| Field 0x18D8E0 | 96.6/12 | treetransformation, addtogetherconstantpartsoftreeexpressions | 99.3 | 7 | none |
| ScenePreBattle 0x2D0970 | 89.1/74 | dead_assignments | 95.5 | 12 | + pulloutconstants 98.2; level 3 none |
| tu_0020ABD0 0x20F690 | 94.2/10 | propagation | 97.1 | 4 | none |
| ScenePreBattle 0x2CF4C0 | 66.8/88 | lifetimes | 78.0 | 10 | none |
| tu_001E2F60 0x1E4370 | 70.8/31 | treetransformation, addtogetherconstantparts... | 79.8 | 11 | none |
| SceneTitle 0x2A9360 | 33.3/12 | common_subs | 75.0 | 1 | + peephole 81.2 (not allowed) |
| MiniMap 0x218550 | 60.9/236 | propagation | 73.9 | 5 | none |
| StatePostBattle 0x22BD20 | 64.8/19 | rebuildconditionals | 70.4 | 4 | none |
| DistantView 0x23B820 | 17.1/147 | movepostops, treetransformation | 52.8 | 2 | none |
| DistantView 0x23B120 | 42.6/325 | movepostops | 47.9 | 6 | - |
| PartsSugo6 0x29A6F0 | 34.6/81 | dead_assignments, propagation | 39.7 | 4 | - |
| effect 0x1CB770 | 58.2/67 | lifetimes | 61.8 | 6 | - |
| sc_ctrl 0x18AAF0 | 8.2/181 | unroll_loops | 14.0 | 9 | - |
| tu_00236970 0x2374F0 | 96.9/12 | optimizecontrolflow | 98.0 | 17 | none |
| tu_00151020 0x152B30 | 96.7/5 | arithtransformation | 97.4 | 4 | none |
| SceneLoading 0x3542E0 | 89.2/76 | dead_assignments, optimizecontrolflow | 89.4 | 8 | - |
| StatePostBattle 0x22BEA0 | 46.7/206 | pulloutconstants | 48.6 | 19 | - |
| StateShop 0x2DF5C0 | 64.6/203 | dead_assignments, strength_reduction | 65.4 | 8 | - |
| tu_001E2F60 0x1E4150 | 85.4/13 | treetransformation, addtogetherconstantparts... | 86.6 | 8 | - |
| tu_001E2F60 0x1E6640 | 89.9/11 | propagation | 90.0 | 6 | - |
| StateShop 0x2DEA60 | 40.3/426 | unpromotetypes | 40.4 | 22 | in its context 92.8, no gain |

**No pragma moved** (plain score / bad): Bullet 0x1B4B70 85.7/3; DistantView 0x23ADC0 69.5/98;
Field 0x18C9A0 85.4/16, 0x18D230 36.0/77, 0x18D840 86.8/7, 0x18E410 95.3/8 (const: MATCH);
MiniMap 0x2191D0 93.6/46, 0x21A820 97.5/7, 0x21CC70 95.7/52; MovieTelop 0x1F1960 66.7/83;
ObjAction 0x2B9B40 89.7/20; PartsSugo6 0x298390 95.2/10, 0x29C020 72.2/154; RelayCamera
0x343710 96.6/2, 0x343800 92.1/8; SceneCharaSel 0x2AABA0 97.7/20, 0x2AC6E0 68.5/387, 0x2AD970
99.4/3; SceneLoading 0x354B20 94.1/15; ScenePreBattle 0x2D1A40 33.9/278, 0x2D9EA0 92.3/22;
SceneStageSel 0x2B5960 63.8/56; SceneTitle 0x2A8F10 56.7/29; SeManager 0x245190 77.2/35; Stage
0x191570 70.6/7, 0x1941E0 91.0/7, 0x194F50 87.3/15, 0x195130 MATCH, 0x1954B0 MATCH (both
standalone, known), 0x1957B0 87.3/28; StateBattle 0x1D9530 96.2/11; StateConfig 0x1EA8C0
82.1/33, 0x1EAAB0 57.8/23, 0x1EB700 98.6/6; StatePostBattle 0x22DAF0 74.4/516; StatePreBattle
0x231C50 96.5/10, 0x233120 94.6/19; StateShop 0x2DF380 69.9/50, 0x2E18F0 91.4/23, 0x2E3720
88.4/27; StateTreasures 0x1EED10 99.5/3; StgAmbient 0x21F9B0 99.6/2, 0x2210F0 96.2/2;
StgTexture 0x1FCB90 92.2/5; cmnparts 0x1AF1F0 81.2/22, 0x1AF990 83.2/65, 0x1AFF60 97.5/5,
0x1B0150 90.8/8; effect 0x1C6870 42.3/83; im_manager 0x223EB0 90.4/20; saveload 0x3205E0
84.7/66; sc_ctrl 0x182810 98.1/4, 0x1894D0 95.7/2, 0x1898D0 90.8/6, 0x18AC90 61.2/37, 0x18ADD0
15.4/23, 0x18B130 93.5/2; tu_00147B30 0x147B90 45.1/58, 0x14DBB0 78.6/30; tu_00151020 0x156AF0
99.6/2, 0x159190 89.6/11, 0x15EB70 97.8/4; tu_00197AB0 0x197C10 97.5/2, 0x198C20 71.4/36,
0x199120 98.5/3, 0x199510 55.6/16; tu_001D5740 0x1D5740 95.7/11, 0x1D5B10 83.3/3; tu_001DB650
0x1DBC10 97.4/10; tu_001E2F60 0x1E3580 84.4/34, 0x1E39D0 99.1/2, 0x1E44D0 88.0/23, 0x1E4730
95.9/9, 0x1E5D60 88.9/22, 0x1E8020 99.4/1, 0x1E6A60 (does not compile alone: it needs
0x1E6640's C above it); tu_001F6F20 0x1F8580 95.2/10; tu_0020ABD0 0x20B750 78.3/18, 0x20D840
88.2/4, 0x210120 85.9/9; tu_0021DBE0 0x21DBE0 97.6/6; tu_00236970 0x236970 96.9/4, 0x236C40
92.3/4, 0x2384D0 97.1/6, 0x238780 70.1/67, 0x238A50 91.4/32, 0x2391A0 97.1/5; tu_00257480
0x257A50 99.4/4; tu_002BBF00 0x2C04C0 98.9/12; tu_00300360 0x301530 92.0/11, 0x3037D0 98.2/7,
0x306150 94.3/6, 0x309C20 99.0/1, 0x30A990 98.6/1; tu_00332E20 0x335220 94.0/5, 0x335830
80.0/8.

**Context:** a few parked files only reach their header score in a changed unit (a callee made
static C above them). The sweep ran in the plain unit, so their row is not their real score:
StateShop 0x2DEA60 / 0x2DF5C0 were swept again with func_002DEA30 static (92.8 / 76.4%, no
gain); SceneTitle 0x2A9360 (92.9% with the LZ family static C - not rebuilt here, so its
common_subs gain says nothing), sc_ctrl 0x18ADD0 (waits for 0x18AAF0), tu_001E2F60 0x1E6A60.

### What the matched pragmas fixed

- StgTexture 0x1FE330 (`opt_dead_assignments off`, also `opt_optimizecontrolflow off`): the FPR
  colouring of the first `func_001946E0` call (the 249.0001f constant and the two `min.s`
  results), VU0 part unchanged.
- effect 0x1CF3D0 (`opt_rebuildconditionals off`, also `opt_dead_code off`): the empty
  default-return block (`b +1; nop`) goes and the compare constants stay in v0.
- tu_001F6F20 0x1F6F20 (`opt_optimizecontrolflow off`, the only one): the operand order of one
  `addu` (the second entry address).
- tu_00300360 0x30AFA0 (`opt_rebuildconditionals off`, `opt_dead_assignments off`,
  `opt_propagation off`): the `r != NULL` test stays after the cell's if / else.
- SceneCharaSel 0x2AF680: `opt_arithtransformation off` removes the extra instruction of the mode
  range test (98.0%); the last 4 bad were the argument loads of
  `func_002ABF20(r, a, w->f1D8, 3)` - the original loads `a` (a stack u8) first. **`(int)a`**
  does it (one variants run of 8 call spellings): a cast argument is evaluated first (batch 87's
  rule, here for a u8 local). Without the pragma `(int)a` gives 97.0%. A `u8 sel` prototype also
  fixes the call but breaks func_002ABF20's own definition (75.4%).

### Whole-unit test (`scratch_sweep/glob.sh`): no pragma is the build's setting

Each pragma as the first line of every C unit (2299 matched functions with the default):
dead_assignments off 2127, optimizecontrolflow off 2240, dead_code off 2141,
rebuildconditionals off 2183, treetransformation off 2096, addtogetherconstantparts... off 2108,
arithtransformation off 2034, lifetimes off 2183, movepostops off 2284, loop_invariants off
2045, common_subs off 731, propagation off 1568. So every match above is a per-function setting
(or stands for a source spelling nobody has found - the main session's reading of batch 131).

## Step 2 — `.rodata` externs declared `const`

The parked functions whose asm reads a `.rodata` symbol that C declares as an extern
(`tools/funcasm.py --refs`, then the declarations in the parked file, `src/<Unit>.c` and
`include/`); float literals, jump tables and symbols C never names were left out.

| function | extern(s) made const (where declared) | plain | const |
|---|---|---|---|
| Field 0x18C9A0 | D_00377320, D_00377390 (parked file) | 85.4 | 85.4 |
| **Field 0x18E410** | D_003775D0 (src/Field.c + parked), D_0037C440 (parked) | 95.3 | **MATCH** (both; each alone 95.3) |
| cmnparts 0x1AF990 | D_00376C80 (parked) | 83.2 | 83.2 |
| StateTreasures 0x1EED10 | D_0039A000 (src) | 99.5 | 99.5 |
| StatePostBattle 0x22BEA0 | D_00378680 (types.h; const struct views in the target) | 46.7 | 46.7 |
| StatePostBattle 0x22DAF0 | D_00398E00 (types.h) | 74.4 | 74.4 |
| StatePreBattle 0x231C50 | D_00378680 (types.h) | 96.5 | 96.5 |
| tu_00236970 0x2374F0 | D_0037C150, D_0037C410 (src) | 96.9 | 96.9 |
| tu_00236970 0x238780 | D_0037C460 (src; `const TuFn *t` in two functions) | 70.1 | 70.1 |
| tu_00236970 0x238A50 | D_0037C150, D_0037C410, D_0037C460 | 91.4 | 91.4 |
| PartsSugo6 0x29C020 | D_0038C9F0 (types.h; `const s16 *` view) | 72.2 | 72.2 |
| SceneCharaSel 0x2AABA0 | D_00378680 / D_0038D870 (parked) | 97.7 | 97.7 / 96.4 (worse, as its header says) |
| SceneCharaSel 0x2AC6E0 | D_0038D800 (src) | 68.5 | 68.5 |
| SceneStageSel 0x2B5960 | D_00378680 (const views) | 63.8 | 53.0 (worse) |
| tu_002BBF00 0x2C04C0 | D_00381FA0 (parked) | 98.9 | 98.9 |
| StateShop 0x2DEA60 / 0x2DF380 / 0x2E18F0 / 0x2E3720 | D_00378680 (const views) | 40.3* / 69.9 / 91.4 / 88.4 | unchanged |
| StateShop 0x2DF5C0 | D_0037F0E0 (parked) | 64.6 | 64.6 |
| tu_00332E20 0x335830 | D_00399150 (src + parked) | 80.0 | 80.0 |

Not applicable: tu_00257480 0x257A50 (D_00377170 is read only by `vu0CopyVector`'s `lqc2`),
PartsSugo6's D_0038D300 (only in `vu0AddVector`), format strings passed as arguments
(SceneCharaSel D_0038D8D8 / D_0038D8E0, tu_002BBF00 D_0038E510, saveload D_00398C20 / C30 / C40:
only their address is used). Already const: D_003772E0 / D_00377300 (Field.h), D_003775E0,
D_00388EC0, D_0038A* (tu_00257480), D_00396490 / 494, D_0038D7C0, D_0038DDC0.
(*) 0x2DEA60 in the plain unit; in its context (func_002DEA30 static) 92.8%.

Why Field 0x18E410 matches: the original loads `w = D_003775D0[t]` before the prologue's last
`sq s0, 0(sp)`; MWCC moves a load above a store only when the load's object is const (a store
through sp could alias a plain extern). D_003775D0 is also read by Field.c's func_0018DE30: with
the extern const in a copy of src/Field.c all 42 C functions still match and `--data` is clean.

## Step 3 — declaration order (permutation runs)

| function | plain | run | result |
|---|---|---|---|
| tu_00300360 0x30A990 | 98.6 (1 bad, `and` operand order) | 120 orders of cnt / o / i / n / bits (declared apart from their initialisation) | best 1 bad - no change |
| tu_00236970 0x2391A0 | 97.1 (v0 / v1 swap) | 6 orders of c / e / se | no change |
| StateConfig 0x1EB700 | 98.6 (lui colouring) | 6 orders of t / r / p | no change |
| tu_00257480 0x257A50 | 99.4 (pb's spill slot) | 120 orders of ok / pl / kind / out / r | best 4 bad - no change |
| tu_0020ABD0 0x20F690 | 97.1 under opt_propagation off | 120 orders of t / side / has / best / pos | no change |

Also tried (spellings, not orders): Field 0x18D8E0's last call under its pragma (7 forms: `(long)`
/ `(s64)` casts, a long local twice, a pointer copy, a volatile read) - no change; SceneCharaSel
0x2AF680's call (8 forms) - `(int)a` MATCH. Not run: the other 97%+ files name a scheduling, delay
slot, load-order or sign-extension residual (no register pair / spill), or say the orders were
already tried (0x2384D0, 0x30AFA0, 0x21A820).

## Fix files (`staging/fixes/`, all checked against the live `src/` / `include/` before the commit)

Each file's header has its check command, the result lines and how to apply it.

| file | status | what |
|---|---|---|
| StgTexture__func_001FE330.c | MATCH | `opt_dead_assignments off` (alt: optimizecontrolflow); the head adds func_001946E0's prototype and `st_min` |
| effect__func_001CF3D0.c | MATCH | `opt_rebuildconditionals off` (alt: opt_dead_code off); effect.c already has one function under that pragma |
| tu_001F6F20__func_001F6F20.c | MATCH | `opt_optimizecontrolflow off` |
| tu_00300360__func_0030AFA0.c | MATCH | `opt_rebuildconditionals off` (alts: dead_assignments, propagation) |
| SceneCharaSel__func_002AF680.c | MATCH | `opt_arithtransformation off` + `(int)a` in the func_002ABF20 call |
| Field__func_0018E410.c | MATCH | no pragma: `extern const int D_0037C440[]` in the head and **`extern const u16 D_003775D0[]` in src/Field.c** (one line) |
| Field__func_0018D8E0.c | 99.3% | opt_treetransformation off (standalone: checked against the parked file) |
| ScenePreBattle__func_002D0970.c | 98.2% | opt_dead_assignments off + opt_pulloutconstants off |
| tu_0020ABD0__func_0020F690.c | 97.1% | opt_propagation off |
| tu_001E2F60__func_001E4370.c | 79.8% | opt_treetransformation off |
| ScenePreBattle__func_002CF4C0.c | 78.0% | opt_lifetimes off |
| MiniMap__func_00218550.c | 73.9% | opt_propagation off |
| StatePostBattle__func_0022BD20.c | 70.4% | opt_rebuildconditionals off |
| effect__func_001CB770.c | 61.8% | opt_lifetimes off |
| DistantView__func_0023B820.c | 52.8% | opt_movepostops off (standalone) |
| DistantView__func_0023B120.c | 47.9% | opt_movepostops off (standalone) |
| PartsSugo6__func_0029A6F0.c | 39.7% | opt_propagation off |

The checks, run against the live tree just before the commit (`fix` line of each; all other
version lines are in the file headers):

```
tools/dk.sh python3 tools/mwcc_try.py src/StgTexture.c --variants staging/fixes/StgTexture__func_001FE330.c          fix MATCH 0 bad comp 124 100.0%
tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants staging/fixes/effect__func_001CF3D0.c                  fix MATCH 0 bad comp  66 100.0%
tools/dk.sh python3 tools/mwcc_try.py src/tu_001F6F20.c --variants staging/fixes/tu_001F6F20__func_001F6F20.c        fix MATCH 0 bad comp 100 100.0%
tools/dk.sh python3 tools/mwcc_try.py src/tu_00300360.c --variants staging/fixes/tu_00300360__func_0030AFA0.c        fix MATCH 0 bad comp  66 100.0%
tools/dk.sh python3 tools/mwcc_try.py src/SceneCharaSel.c --variants staging/fixes/SceneCharaSel__func_002AF680.c    fix MATCH 0 bad comp 100 100.0%
tools/dk.sh python3 tools/mwcc_try.py <copy of src/Field.c with D_003775D0 const> --variants staging/fixes/Field__func_0018E410.c   fix MATCH 0 bad comp 106 100.0%
tools/dk.sh python3 tools/mwcc_try.py nonmatching/Field/func_0018D8E0.c --variants staging/fixes/Field__func_0018D8E0.c          fix diff 4 bad 99.3%
tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants staging/fixes/ScenePreBattle__func_002D0970.c  fix diff 14 bad 98.2%
tools/dk.sh python3 tools/mwcc_try.py src/tu_0020ABD0.c --variants staging/fixes/tu_0020ABD0__func_0020F690.c        fix diff 5 bad 97.1%
tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants staging/fixes/tu_001E2F60__func_001E4370.c        fix diff 19 bad 79.8%
tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants staging/fixes/ScenePreBattle__func_002CF4C0.c  fix diff 61 bad 78.0%
tools/dk.sh python3 tools/mwcc_try.py src/MiniMap.c --variants staging/fixes/MiniMap__func_00218550.c                fix diff 140 bad 73.9%
tools/dk.sh python3 tools/mwcc_try.py src/StatePostBattle.c --variants staging/fixes/StatePostBattle__func_0022BD20.c fix diff 16 bad 70.4%
tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants staging/fixes/effect__func_001CB770.c                  fix diff 56 bad 61.8%
tools/dk.sh python3 tools/mwcc_try.py nonmatching/DistantView/func_0023B820.c --variants staging/fixes/DistantView__func_0023B820.c  fix diff 83 bad 52.8%
tools/dk.sh python3 tools/mwcc_try.py nonmatching/DistantView/func_0023B120.c --variants staging/fixes/DistantView__func_0023B120.c  fix diff 303 bad 47.9%
tools/dk.sh python3 tools/mwcc_try.py src/PartsSugo6.c --variants staging/fixes/PartsSugo6__func_0029A6F0.c          fix diff 73 bad 39.7%
```

No fix file for two +2-point rows: SceneTitle 0x2A9360 (swept outside its context, see above)
and sc_ctrl 0x18AAF0 (its header already records 14% with opt_unroll_loops off, batch 39).
The shared headers are unchanged: no fix needs a `const` in a shared header (D_003775D0 is
declared only in src/Field.c).

## The rule for guide §6 (proposed text)

**A pragma sweep is the last try for a function that is one or two differences short (batch
138).** One `--variants` run with the best version once per optimizer pragma (`#pragma push` /
`#pragma <name> <non-default value>` / function / `#pragma pop`) matched 5 of 122 parked functions
(opt_dead_assignments off, opt_optimizecontrolflow off, opt_rebuildconditionals off,
opt_arithtransformation off) where 4-12 runs of C spellings had not - residuals: an FPR colouring,
an operand order, a test moved across an if / else, an empty return block, an extra range-test
instruction. No pragma is a unit-wide setting (each breaks 15-1568 matched functions when put
over every unit), so it is a per-function last resort, with a comment saying so. And a `.rodata`
table read by a parked function is worth one compile with its extern `const`: MWCC schedules a
load from a const object above stores (even the prologue's register saves), which matched Field
0x18E410.

## What did not move

- 104 of the 122 parked functions: no pragma changes them by 2 points or more (list above);
  the classes left are mostly delay-slot filling / scheduling (0x156AF0, 0x15EB70, 0x197C10,
  0x309C20), a reload or CSE choice (0x2AABA0, 0x2D0970's last 14), sign extensions (0x21DBE0),
  parameter spill slots (0x257A50, 0x2B9B40) and drafts with a wrong structure.
- `const` on 22 of 23 functions; declaration order on 5 functions.

## For the next review

- Item 139 can apply the 6 MATCH fix files (0x8E0 bytes): five need only the function (plus a
  comment line for the pragma), Field 0x18E410 also changes one extern in src/Field.c to `const`.
  The parked files of the 11 NOT A MATCH fix files get the new best.
- Four different pragmas matched five functions, each one a single function's setting. If the
  main session wants to know what they stand for, 0x1F6F20 (one `addu` operand order, 0x190
  bytes) and 0x30AFA0 (0x110) are the smallest samples for a miniature study.
- The sweep script is worth keeping as a tool (`tools/pragma_sweep.py`, from
  `scratch_sweep/sweep.py`, described above) for the real-build lane: one run per new parked
  function costs ~10-60 s. Its first job: the parked files a real-build batch writes.
- `#pragma scheduling` (batch 131's notes, maybe older notes) is not a pragma - drop it from any
  list; `schedule off` is the real one. `warn_illpragma on` + `warning_errors on` is the check.
- Parked headers whose score differs from today's compile (chore for `check_parked`): RelayCamera
  0x343800 92.1 (header 96.6), SceneCharaSel 0x2AF680 95.0 (97.0), sc_ctrl 0x18AC90 61.2 (36.2),
  0x18ADD0 15.4 (36.4), tu_001D5740 0x1D5B10 83.3 (77.8), tu_00332E20 0x335220 94.0 (91.7).
  Files that need a changed unit (a static callee above) say so only in prose; a fixed
  `Context:` line in their header would let a script (check_parked, a sweep) rebuild it.
- Leads under 2 points (no fix file): tu_00236970 0x2374F0 98.0% with opt_optimizecontrolflow
  off, tu_00151020 0x152B30 97.4% with opt_arithtransformation off (a second pragma: nothing).
