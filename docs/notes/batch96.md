# Batch 96: study - which value gets which s-register (harness-only)

## Summary

- **The rule (step 1, nine miniatures with `tools/od.sh`):** MWCC numbers the values (webs) of a
  function and colours them from the **highest number down**, each taking the lowest free
  register of its class (v0 v1 a0..a3 t0..t7 for values not live across a call, s0..s7 for
  values live across a call). So **the value numbered later gets the lower register**. The
  numbering: parameters first, then the real local variables **in declaration order**
  (block-local ones at their place in the text), then the values the optimiser makes itself
  (strength-reduction pointer IVs, hoisted invariants, `andi` of a u8), and **after all of them
  every later web of a reused variable**. Details and evidence below.
- **Members solved (MATCH):** StateShop **0x2E0BD0** (0xC60, was 97.2%), Stage **0x194420**
  (0x160, was 92.0%). Two more parked functions found by a scan of the parked files, solved with
  the same rule: ScenePreBattle **0x2DAAA0** (0x260, was 89.4%) and SeManager **0x245560**
  (0x1B0, was 87.7%).
- **Improved (NOT A MATCH):** StatePreBattle 0x231C50 92.7% -> **96.2%** (what is left is the
  copy-back loop's preheader); cmnparts 0x1AF990 67.6% -> **83.2%** (with 3 extra instructions:
  a pointer to the colour order, not the final source).
- **No gain:** StateShop 0x2E3720 (88.4%): its swap is in compiler-made temps of one loop
  preheader, which none of the levers found here reach.
- Six fix files in `staging/fixes/` (4 MATCH, 2 NOT A MATCH), each checked against the live
  unit at the end of the batch (commands and results below).
- Harness use: 21 `--variants` runs on members (+ 11 `--diff` displays of an existing version)
  + 1 scan of all parked files + the fix-file checks. No `ninja`, no `configure.py`, no file
  outside `scratch_web/`, `staging/fixes/` and this note written.

## The rule

### How the order is decided

1. **Numbering.** Parameters get the first numbers, in parameter order. Then the local
   variables that stay variables (are not forward-substituted), in **declaration order**; a
   block-local declaration is numbered at its place in the text (after the function-level ones
   above it). Then the values the optimiser creates: strength-reduction pointer IVs, hoisted
   loop invariants, the `andi 0xFF` of a u8, and so on.
2. **Later webs are numbered last.** A variable assigned again after its first use is split into
   webs. Its **first web in code order keeps the variable's own number**; every **later web is
   renumbered after everything else**, the compiler's IVs included. The later webs are numbered
   variable by variable, **in the order in which each variable's first web comes in the code**
   (not the order of the later webs themselves).
3. **Colouring** goes from the highest number down; each value takes the lowest register of its
   class that none of its already-coloured neighbours holds.
4. So, of two values live at the same time: the one declared later, or the later web of a reused
   variable, gets the **lower** register; a later web beats every first web and every compiler
   value.

What makes a value a variable of its own (a "real web") and what does not:
- **Real:** a call result (`x = g0();`), a load through a pointer or an absolute address
  (`x = *(int *)0x70000884;`), a counter / accumulator, a variable with two definitions that
  are not folded, a variable live across a call.
- **Not real (forward-substituted, makes no web, its declaration place does not count):** a
  plain gp global read used once or only before the next call (`x = N1; g1(x);`,
  `x = N1; if (x) g1(x);`), a single-definition expression (`int w = A[0] + A[1];` - it ranks
  even below the parameters: s4 in h6 below), copies into other locals (batch 84).
- **Reuse AFTER a loop does not change that loop's colours; reuse BEFORE it does** (c3 / e11
  against c2).
- **Types do not matter** for the order (enum, int, u32: k2); a u8 adds `andi` temps (k3).
- **The for-init order does not change the numbering** (e14: `z = 2, y = 1, x = 0` = e1). It
  does change the order of independent `daddu` / `lui` / `addiu` (scheduling): 0x2E0BD0's
  `for (k = 0, s2 = 0; ...)`, 0x245560's `w = list` in the for-init.

This qualifies two earlier statements:
- batch 84 ("declaration order of locals: no effect"): true for the values batch 84 tested,
  which were forward-substituted loads; **for real variables the declaration order decides**
  (e13, h2-h5, k10 / k11, 0x2E0BD0). The guide's old line "declared first = higher s-register"
  is right for those.
- batch 91 ("declaration order of i changed nothing" for 0x2E0BD0): wrong - 12 of the 24 orders
  of `k, m, n, i` (every one with m before i) give 99.9%.

### Evidence (miniatures in `scratch_web/w01.c` .. `w09.c`, scratch, not published)

All with `tools/od.sh scratch_web/wNN.c` and the scratch helper `scratch_web/regs.py` (groups the
functions of an od.sh disassembly and prints, per function, the instructions that match a regex
on one line). Final loop "FIN" = `for (x = 0, y = 1, z = 2; x < n; x++, y += 2, z += 3)
g3(x, y, z);` (x, y, z live across the call: s-registers), locals declared `int x, y, z;`.

| Miniature | Source | x / y / z in FIN (others) | Reading |
|---|---|---|---|
| w03 e1 | FIN only | s2 / s1 / s0 (n s3) | declared later = lower register |
| w03 e13 | declared `z, y, x` | s0 / s1 / s2 | declaration order decides |
| w03 e14 | for-init `z, y, x` | s2 / s1 / s0 | for-init order does not |
| w03 e2 | a loop on x before | **s1** / s3 / s2 | x's later web coloured first |
| w03 e3 / e5 | loops on x then y (e5: x, x, y) | s2 / **s1** / s3 | y's first web comes later, so y's later web is numbered last |
| w03 e4 / e6 | loops on y then x (e6: y, x, y) | **s1** / s2 / s3 | ordered by each variable's FIRST web, not its last |
| w03 e7 / e8 / e9 | z only; x, y, z; z, y, x | s3 s2 s1; s3 s2 s1; s1 s2 s3 | same |
| w03 e10, w04 f1 f5 f6 f9 | `x = N1; g1(x);` (or z, or `if (x)`) before | as e1 | substituted: no web |
| w04 f3 / f4 | `x = g0(); g1(x);` / `x = *(int *)0x70000884;` | **s0** / s2 / s1 | call result and absolute load make a web |
| w04 f7 | `z = g0(); g1(z);` | s2 / s1 / s0 | z later web, already lowest |
| w03 e11 | a loop on x AFTER FIN | as e1 | reuse after does not count |
| w05 h2 / h3 / h4 | x (or y) declared in a block around FIN | x s0 / y s2 / z s1 (h3: s2 / s0 / s1) | block-local numbered at its place |
| w05 h5 | `int y; { int z; { int x; FIN } }` | s0 / s2 / s1 | same |
| w05 h6 - h9 | `w = A[0] + A[1]` used in the loop (single or two definitions, declared first or last) | s2 / s1 / s0, w s4, n s3 | a folded expression ranks below everything |
| w06 k2 | x an enum | as e1 | type does not matter |
| w06 k5 | params a, b used in the loop | x s1, z s0, b s2, a s3 | params numbered first, in order |
| w06 k4 | the param y as the loop variable | y **s0**, x s2, z s1 | a param assigned in the body: its later web |
| w06 k7 / k8 | `int t = g0();` (k8: `w = g0(); if (w < 0) w = 0;`) declared last | t **s0**, x s3, y s2, z s1 | a real single-definition local is numbered at its place |
| w06 k9 | the same w declared first | w s3, x s2, y s1, z s0 | same |
| w06 k10 / k11 | x outer counter, y z inner; declared `x, y, z` / `z, y, x` | s2 s1 s0 / s0 s1 s2 | nesting does not matter, declaration does |

The Stage 0x194420 shape (w01, w02): an outer counter k, an inner relocation loop over `*t`
(inner counter and a compiler-made pointer IV), all in a-registers. Original: k a0, inner
counter a1, IV a2.

| Miniature | Source | k / inner counter / IV |
|---|---|---|
| w01 c1 (= parked) | the inner loop as an inline with its own counter | a2 / a1 / a0 (IV numbered after the locals: coloured first) |
| w01 c2 | k used by a loop BEFORE | **a0** / a2 / a1 |
| w01 c3 | k used by a loop AFTER | as c1 |
| w01 c7 | the inner counter j reused before | a2 / **a0** / a1 |
| w02 d1 | one j for the first relocation loop and the inner loop | a2 / a0 / a1 |
| w02 d2 | j used by the first relocation loop, then k by a loop, then the k loop with inner j | **a0 / a1 / a2** (the original) |
| w02 d5 | d2 with j declared first (`u32 j; u32 **t; int k;`) | a0 / a1 / a2 |
| w02 d3 | the k loop before the first relocation loop | a1 / a0 / a2 |

d2 against d3 is the "order of the first webs" rule: both k and j have later webs; the variable
whose first web comes later in the code is numbered last and coloured first. d5: the
declaration order does not change the order of later webs.

### Open (not explained by the rule)

- w04 f2 / f8 (`x = N1; g1(x); g1(x);` - the gp value kept across a call) and w06 k3 (u32 x,
  u8 z): the parameter n is coloured **first** (s0) and FIN comes out x s3, y s2, z s1. Perhaps
  a value with many neighbours (n is live through the whole function) is taken out of the order;
  not tested further.
- 0x231C50 / w07 / w08: which form of the copy-back loop gives the original's preheader (one
  guard, then `andi t1` and `addiu t0`) inside the member - the miniature's do-while (w08 q1)
  gives it alone, in the member it moves other things (below).

## Members

| Function | Size | Parked | Now | Runs (+ displays) | What did it |
|---|---|---|---|---|---|
| StateShop 0x2E0BD0 | 0xC60 | 97.2% (23 bad) | **MATCH** | 3 (+2) | `int k; int m; int n; ShopSp i;` (i declared after m: m's register is the higher one); `for (k = 0, s2 = 0; k < 3; k++)` for the last `daddu` |
| Stage 0x194420 | 0x160 | 92.0% (8 bad) | **MATCH** | 2 (+2) | one counter j for both relocation loops (a macro instead of the inline with its own counter) and an earlier web for k after j's first web: `k = func_00196AA0((void *)d); func_00194080(k);` |
| ScenePreBattle 0x2DAAA0 | 0x260 | 89.4% (16 bad) | **MATCH** | 2 | `u8 t` reused: first the level (`t = PGS->chara[i].f28 / 3; lv = t > 6 ? 6 : t;`), then the row byte, which is t's later web |
| SeManager 0x245560 | 0x1B0 | 87.7% (13 bad) | **MATCH** | 3 (+1) | one counter k for all three loops (the unit loop is k's later web); `w = list` in the unit loop's for-init after p |
| StatePreBattle 0x231C50 | 0x410 | 92.7% (23 bad) | 96.2% (11 bad) | 5 (+2), + 1 with the fix check | the order loop's second counter j instead of n, so the key-clear loop is j's later web |
| cmnparts 0x1AF990 | 0x5D0 | 67.6% (139 bad) | 83.2% (65 bad, 375 / 372 insns) | 1 (+2) | `fn = &D_00361E70;` a second time before `c = id \| 0x80000000;` |
| StateShop 0x2E3720 | 0x320 | 88.4% (27 bad) | 88.4% | 4 (+2) | - |

Per member, what the runs showed:
- **0x2E0BD0:** run 1 the parked best (97.2%); run 2 all 24 declaration orders of k, m, n, i
  (12 with m before i: 2 bad, 99.9%; the other 12: 23 bad) and two older forms (96.2%); run 3 the
  place of `s2 = 0` x two orders: `for (k = 0, s2 = 0; ...)` MATCH (`for (s2 = 0, k = 0; ...)`
  and `s2 = 0;` before the loop: 2 bad; s2 in the inner for-init: 82 - 250 bad).
- **0x194420:** run 1 the parked file (92.0%); run 2 five versions: the k web as a call result
  (`kret`) or as `k = SPR(int, 0x884); func_00197A10(k);` (`kspr`) both MATCH; only the shared j
  (`jonly`) 85.2%; k as the first loop's counter instead of j (`kfirst`) 87.5%.
- **0x2DAAA0:** run 1 five declaration orders x t reused or not: every order without reuse
  89.4%, with t reused as an int 99.3% (1 bad: the `andi 0xFF` after the division missing);
  run 2 t as a u8 (and two other spellings of the reuse): MATCH.
- **0x245560:** run 1 k as the first loop's counter (85.8%), as the first and the last loop's
  (99.1%), j as the first loop's counter (67.9%); run 2 the 99.1% version diffed: only the
  `addiu t1,sp,0x40` slot; run 3 eight places of `w = list`: in the for-init after p (before
  or after `k = 4`) MATCH; with `n = 0` also in the for-init, or as a statement: 2 bad.
- **0x231C50:** run 1 all 12 pairs of the order loop's and the key loop's counter: only j / j
  gains (96.2%; n / j is batch 72's 92.7%); then the copy-back spellings: ps at the top of the
  loop body 95.8%, in the if 93.1%, ps declared at the top (`u8 *ps;` or
  `u8 *ps = &gc->fC4; u8 sel = *ps;`) no change, the 8-loop's counter j / m / n no change.
  With the fix file's check, the miniature's guarded do-while (w08 q1) as a second version:
  96.2% too (13 bad) - the copy-back's colours become the original's, but the `daddu t3`
  leaves the `blez` delay slot and the t3 / t4 swap of the first unrolled `s[k + 1] += v`
  (batch 72's residual (1)) comes back.
- **0x1AF990:** one run, the extra `fn = &D_00361E70;` at four places, 16 combinations: before
  the code 83.2%, before the RGBAQ word 74.9%, before the cell part 73.5% (with several, the
  last one decides), after the width only 67.2%. The original has fn in v1 as one web, so the
  extra lui / addiu are wrong code; the colour order they give is the hint.
- **0x2E3720:** run 1 the parked best (88.4%); run 2 24 versions (declaration orders of the
  locals, the row through `b` or the T12 view, a record pointer `ShopDef12 *r`): 88.4% or a C89
  compile error (declarations after statements, wasted versions); run 3 the level / row
  spellings: 88.4% at best; run 4 the insertion-loop body as a macro and other loop forms: 87.4%
  at best.

## Residuals

- **StatePreBattle 0x231C50 (96.2%):** all 11 bad lines are in the copy-back loop's preheader:
  ours `addiu t1,s5,0xC4` (`&gc->fC4`) before the `blez`, `andi t0,s6,0xFF` after it; the
  original computes both after the guard, `andi t1` then `addiu t0`. Next ideas: the do-while
  with `sel` itself instead of a new `int s` (s is a new real web numbered last, which may be
  what moves the 8-loop's temps); `i = 0; if (i < n) do ... while (++i < n);`.
- **cmnparts 0x1AF990 (83.2%):** the colouring follows the original much better from the code
  on, but by a second web of fn that the original does not have. Untried: make the code's web
  later instead (the code in a reused variable, e.g. one that first holds a value used by the
  width test), so fn stays one web.
- **StateShop 0x2E3720 (88.4%):** the insertion loop (`for (k = n; k > 0; k--)`, 0x2E3950 -
  0x2E39F8): the counter is t3 in the original and t4 here, and the hoisted row values rotate
  (original: table base t2, row byte t0, `&f0` t1, `&f1` a2; ours: base t3, row pointer a0, byte
  t2, `&f0` t1, `&f1` t0) with a different preheader order. These are compiler values (hoisted
  invariants), not variables; declaration order and reuse do not reach them. Needs its own idea
  (the preheader values as source variables in the original's order?), not more spellings.

## Fix files (`staging/fixes/`)

Each was checked against the unit's INCLUDE_ASM line with batch 96's snapshot of `include/`
(scratch copy) and again against the live unit and `include/` at the end of the batch:

| File | Check command | Result |
|---|---|---|
| `StateShop__func_002E0BD0.c` | `tools/dk.sh python3 tools/mwcc_try.py src/StateShop.c --variants staging/fixes/StateShop__func_002E0BD0.c` | `fix MATCH 0 bad comp 789 100.0%` |
| `Stage__func_00194420.c` | `tools/dk.sh python3 tools/mwcc_try.py src/Stage.c --variants staging/fixes/Stage__func_00194420.c` | `fix MATCH 0 bad comp 88 100.0%` |
| `ScenePreBattle__func_002DAAA0.c` | `tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants staging/fixes/ScenePreBattle__func_002DAAA0.c` | `fix MATCH 0 bad comp 151 100.0%` |
| `SeManager__func_00245560.c` | `tools/dk.sh python3 tools/mwcc_try.py src/SeManager.c --variants staging/fixes/SeManager__func_00245560.c` | `fix MATCH 0 bad comp 106 100.0%` |
| `StatePreBattle__func_00231C50.c` (NOT A MATCH) | `tools/dk.sh python3 tools/mwcc_try.py src/StatePreBattle.c --variants staging/fixes/StatePreBattle__func_00231C50.c` | `fix diff 11 bad comp 260 96.2%` |
| `cmnparts__func_001AF990.c` (NOT A MATCH) | `tools/dk.sh python3 tools/mwcc_try.py src/cmnparts.c --variants staging/fixes/cmnparts__func_001AF990.c` | `fix diff 65 bad comp 375 83.2%` |

The MATCH files say in their head how to apply them (`tools/apply_variant.py <unit> <fix file>
fix`, which head lines go above the function, which parked file and comment to delete). The two
NOT A MATCH files replace the `//== best` version of their parked file (the function stays
parked). Batch 95 edits `src/ScenePreBattle.c` and `src/StateShop.c`: re-run the check before
applying.

## Other parked functions with a register-only diff

`tools/dk.sh python3 tools/scan_parked.py . --max-bad 40` (one run, 46 s) and a scratch
classifier (`scratch_web/classify.py`: counts the diff lines that differ only in register names)
give 13 parked functions whose diff is all or nearly all register names:

| Function | Size | Bad | What is swapped | Class |
|---|---|---|---|---|
| ScenePreBattle 0x2DAAA0 | 0x260 | 16 | s0 / s1 | **solved here** |
| StateShop 0x2E0BD0 | 0xC60 | 23 | s4 / s5 | **solved here** |
| SeManager 0x245560 | 0x1B0 | 13 | a3 / t0 (+ one slot) | **solved here** |
| tu_00332E20 0x335220 | 0x150 | 5 | s0 / s2: the u16 `andi` of a call result and a plain copy of it | two values from one call: try the rule (which one is the later web) |
| RelayCamera 0x343800 | 0x1A0 | 8 | s6 / s7 (two sums) and the operand order of two `or` | s-register pair + operand order |
| Stage 0x194F50 | 0x1E0 | 15 | t0 / t2 throughout (two values of one search loop) | temps of one loop: try reuse / declaration order of those values |
| StatePreBattle 0x233120 | 0x580 | 19 | a1 / a2 (13 reg-only lines, 3 other) | parked "for two colour swaps" (guide §6, batch 77 block) |
| StgTexture 0x1FCB90 | 0x100 | 5 | a0 / a1 | a-register pair |
| tu_00151020 0x152B30 | 0x270 | 5 | f3 / f4 and `mul.s` operand order | FPU; batch 84 has a two-definition idea for it |
| Bullet 0x1B4B70 | 0x60 | 3 | a0 / a1 (a byte loaded into its own base register in the original) | load into its base register |
| ModelSugo6 0x2E64B0 | 0x90 | 2 | v0 / v1 in a `lui; ori` float constant | constant build |
| sc_ctrl 0x18B130 | 0x80 | 2 | v0 / v1 | single temp |
| RelayCamera 0x343710 | 0xF0 | 2 | `or` operand order only | operand order, not colour |

The first two of the open ones (0x335220, 0x343800) are the same kind as the solved members
(two variables live across calls in swapped s-registers) and are the next candidates for this
rule; the a- / v- / f-register ones are temps and may need batch 84's recipe instead.

## Scratch tools (in `scratch_web/`, not published)

- `regs.py DIS [-g REGEX] [-f f1,f2] [-a]`: groups the functions of an od.sh disassembly
  (`scratch_od/k_<file>/dis.txt`) by identical normalised code; `-g` prints, per function, the
  matching instructions on one line (how the tables above were read); without `-g` it prints the
  groups and the lines in which each group differs from the first. Worth a place in `tools/`
  for the next study (a harness agent may not add it there).
- `classify.py SCAN`: reads `scan_parked.py` output and counts per function the diff lines that
  differ only in register names.

## For the next review

- **Guide §6:** the rule above as a block "Register numbering: declaration order and later webs
  (batch 96)", next to "Register colour of two live values (batch 84)"; in batch 84's block and in
  "Declaration order of locals" a qualifier: substituted values follow the definition order
  (batch 84), real variables the declaration order, later webs of reused variables come after
  everything. In "Loop unrolling and register webs (batch 91)": a later web is numbered after
  the compiler's IVs too, and the order among later webs follows each variable's first web.
- **Batch 91's note** "declaration order of i changed nothing" (0x2E0BD0) is wrong: i declared
  after m is half of the fix.
- **Batch 97:** apply the four MATCH fix files (`StateShop` and `ScenePreBattle` were edited by
  batch 95: re-run their checks first); put the two NOT A MATCH versions into their parked files.
- **Next candidates for the rule:** tu_00332E20 0x335220, RelayCamera 0x343800, then Stage
  0x194F50; for 0x231C50 the two copy-back ideas above (one run).
- **Recipe for a swapped pair:** (1) which of the two does the original give the lower
  register? That one must be numbered later. (2) Real variables: declare it later, or make it a
  later web (reuse a variable that already has an earlier web - a call result or a pointer load
  is enough, a plain global read used once is not). (3) The later webs of two variables come in
  the order of the variables' first webs. (4) A compiler IV is beaten only by a later web.
