# Batch 310 - harness-only study: parked functions with a new lead

## Part A

### Summary

func_001D34B0 (tu_001D34B0, 0x238, 142 insns; parked at 95.1% since batch 264): **MATCH**. Fix file:
`staging/fixes/tu_001D34B0__func_001D34B0.c`. Functions matched 1, parked 0. Nothing in the build changed.

Check (against the live `src/tu_001D34B0.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001D34B0__func_001D34B0.c
MATCH        staging/fixes/tu_001D34B0__func_001D34B0.c  142/142  marker -1 line, head +10, desc +2 lines
unit tu_001D34B0: 8/8 MATCH, data OK
```

### Rounds (three variants files)

| round | what | score |
| --- | --- | --- |
| 1 | the item's lead: a copy of the unit's t1d3_life, `v -=` in three places | 85.4%, 85.4%, 73.9% |
| 2 | six spellings of the clamp, five ways to compute and pass the drained value | MATCH |
| 3 | which part of the clamp is needed (table below) | MATCH |

### What decided it

`tools/regwhatif.py` on the parked file: one value in ours (r39) is two in the original, v0 and its
sign-extended copy v1. The lead itself does not fit: t1d3_life passes the raw s16 as a third argument and the
second MIN arm then extends that one; here both arms use the extended copy.

The clamp that matches is an inline with two s16 parameters around an inline MIN with int parameters and an
s16 result, used for both MINs. The rest of the function is the parked version.

| clamp | score |
| --- | --- |
| s16 clamp inline, the MIN inline twice (written out, or the second one by the MAX macro) | MATCH |
| s16 clamp inline, the MIN / MAX macros | 95.1% |
| the MIN inline with s16 parameters | 95.1% |
| the MIN inline without the clamp inline | 93.7% |
| the clamp inline with int parameters | 93.7% |

The floor at 1 has to be an `if` that assigns (in the function or in an inline); as `a > 0 ? a : 1` in an inline
it adds two instructions.

The reverse was tried once: func_001D37B0 with this clamp in t1d3_life falls to 97.2% (45 bad), so the two
functions keep different clamps.

### New idiom (one line, for `docs/guide/index.md`)

- `[regs]` a clamp of an s16 where ours keeps the value in one register and the original also keeps its
  sign-extended copy, used in both MIN arms (`regwhatif.py`: "one value in ours but v0 at .. and v1 at ..", a split
  web): an inline `s16 clamp(s16 n, s16 max)` around `s16 lower(int a, int b)`, not the MIN / MAX macros.

### Remaining in the unit

No `INCLUDE_ASM` line once the fix is applied: tu_001D34B0 is complete (8 / 8).

### For the next review

- The fix file needs an apply part in the real-build lane (`tools/check_fixes.py --apply`; no other edit).
- At the apply: the unit's older comment on the function stays above the new inlines and says the same as the
  fix file's sentence above the tag; one of the two can go.
- Part C could look for other parked files with a MIN / MAX clamp of an s16 and a `[regs]` miss: this form was
  not tried on any other function.

## Part B

### Summary

func_0034CC10 (tu_0034B300, 0x5D0, 372 insns; parked at 97.6%): **97.6% -> 99.5%, not a match** (2 bad:
`addiu 0x80` for `daddiu 0x80`, twice). Saved as `staging/improved/tu_0034B300__func_0034CC10.c`. Functions
matched 0. Nothing in the build changed. Stopped at the part's cap of two forms.

```
tools/check_parked.sh --unit tu_0034B300 staging/improved/tu_0034B300__func_0034CC10.c
OK     99.5%  staging/improved/tu_0034B300__func_0034CC10.c  [variants vs src/tu_0034B300.c]  header 99.5%
parked files: 1   OK 1 (MATCH 0)   BROKEN 0
```

### Forms

| form | versions | score |
| --- | --- | --- |
| 1. the pad test of func_001769A0 through its cast pad pointer, two levels | 2 | 89.8% (10 insns more, `addiu 0x80`) |
| 1. the same cast pointer, the test's second level (or both) as an expression | 6 | 98.4% |
| 1. the same eight without the cast (`D_0043FA00[n]`) | 8 | 83.3-88.7% |
| 2. `#pragma opt_rebuildconditionals off`, 7 stage-word spellings x 3 of the MAX | 21 | 58.0-71.2% |
| saved: form 1's one-level test in the parked file's stick inlines (`== 0`, if / else into a u8) | 1 | 99.5% |

The saved version was compiled after form 2; it joins form 1 with the select that study 296 had already solved
(form 1's drafts had `!ok(k)`, which gives `beqz`).

### What the lead was worth

- The a0 / a1 swap: solved. It is the cast pointer (`((Pad68 *)(u8 *)D_0043FA00)[k]`) in place of padn_ok's
  local `pd`, not the two levels.
- The `daddiu 0x80`: not solved, and the two-level test is not its cause: with it this function still gives `addiu`.
- What differs at codegen entry (`regwhatif.py --keep`): func_00299650 (MATCH, `daddiu`) has `addiu 0x80; zext 8;
  dmove` in the arm; the 99.5% version and the two-level one have the arm without a zext, and one zext after the
  join. That the zext in the arm makes the `daddiu` is an inference from these captures, not tested.

### Next step (not tried)

The original has `daddiu` and also an `andi 0xFF` after the join. So: a form with the extension in both arms and
again after them - the stick inline inside a second u8 inline, or its result in a u8 local (batch 304 Part B: a u8
local gives the extra `andi`) - on the saved version, with early returns and with if / else. Study 296 tried u8
locals only with padn_ok.

### New idiom (one line, for `docs/guide/index.md`)

- `[regs]` a pad test whose pad pointer and k * 0x68 are in each other's registers (`regwhatif.py`: the inline's
  pointer local must be numbered after the index temporary): no pointer local, read `((Pad68 *)(u8 *)D_0043FA00)[k]`
  at each test; without the cast the address is not shared (83%).

### For the next review

- One more form on func_0034CC10 looks worth it (the next step above); the cap of two stopped it here.
- `staging/improved/tu_0034B300__func_0034CC10.c` can replace `nonmatching/tu_0034B300/func_0034CC10.c`; the unit's
  comment above the `INCLUDE_ASM` line then says 99.5% and only the `daddiu 0x80`.

## Part D

### Summary

func_0034CC10 (tu_0034B300, 0x5D0, 372 insns; 99.5% after Part B): **MATCH**. Fix file:
`staging/fixes/tu_0034B300__func_0034CC10.c`; `staging/improved/tu_0034B300__func_0034CC10.c` is deleted.
Functions matched 1, parked 0. Nothing in the build changed.

Check (against the live `src/tu_0034B300.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0034B300__func_0034CC10.c
MATCH        staging/fixes/tu_0034B300__func_0034CC10.c  372/372  marker -1 line, head +24, desc +1 line
unit tu_0034B300: 9/9 MATCH, data OK
fix files: 1   MATCH 1
```

### Forms

The first form matched; the later files only looked for its smallest and most natural spelling.

| file | what | result |
| --- | --- | --- |
| 1 | 180 versions: inner inline u8 / int / u64 x if-else / early return / ternary x how an arm gets its value x how the result is used | 23 MATCH: a u8 pass-through inline in both arms, with a u8 inner inline (all 15), an int (5) or u64 (3) ternary |
| 2 | 10 versions: the pass-through on one arm only; the default as a parameter or a local; a select inline | 1 MATCH (on the load only) |
| 3 | an inline that does the read itself, given k | 94.2% (10 insns more) |
| 4 | 4 versions: the inline takes the byte / its address / the record / the record array and k | the byte: MATCH, the others 94.2% |

### What decided it

The byte read goes through a u8 inline by value (`static inline u8 t34b_byte(u8 v) { return v; }`) in the
load arm. The rest is Part B's saved version.

- The item's lead as written (the stick result in a second u8 inline, or in a u8 local) changes nothing: 99.5%.
- The pass-through on the constant arm only: 99.5%. On both arms: MATCH, as on the load arm only.
- The parameter has to be u8 when the constant goes through it as well: with an int parameter no version matched.
- With it in a u8 inline all three select shapes match, the early return included.

Not checked: the PCode stages of the matching version, so why it works is open. That this keeps the select
from being rebuilt (the pragma's effect, on one select) is a guess. The original source need not have had
such an inline.

### New idiom (one line, for `docs/guide/index.md`)

- `[code]` `daddiu rX, zero, C` for the constant arm of a u8 select where ours has `addiu`, other selects of the
  function staying as they are: pass the other arm's byte through `static inline u8 byte(u8 v) { return v; }`
  (func_0034CC10, 99.5% -> MATCH); no `opt_rebuildconditionals` pragma needed.

### Remaining in the unit

Once the fix is applied one `INCLUDE_ASM` line is left: func_0034C1E0 (parked, 59.9%).

### For the next review

- The fix file needs an apply part (`tools/check_fixes.py --apply`; no other edit); `nonmatching/tu_0034B300/func_0034CC10.c`
  goes with it. The unit's t34b_rx, t34b_ry and T34BPad then have no user and can be removed.
- The idiom corrects two guide lines: the `daddiu rX, zero, C` entry (the pragma is not the only way) and the
  "Method (the rebuild question)" entry's "stays `addiu` with every other spelling tried".
- No other parked file names this miss (searched `nonmatching/` headers for `daddiu`), so no follow-up study.

## Part C

### Summary

Lists only: no form was written or tried, nothing in the build changed. Of the 201 parked functions of
`tools/next.py --state parked -n 0`, 23 have a matched function of similarity 0.5 or more in their own unit, and
only **3** of those siblings are newer than the parked file; none of the three is a good lead. The useful leads
came from newer functions outside that filter (below 0.5, or in another unit): five parts are proposed at the end.

### Method

- Parked side: the last commit that touched the file (`git log -1`), and beside it the last commit that changed
  its code with comments stripped, so that a header-only note does not hide a sibling. Both give the same 3.
- Matched side: the first commit with the function's `//@` tag in `src/` or `staging/`. Commits are compared by
  their order, not by day. A tag committed before its function matched would date a sibling too early (not checked).
- Similarity: `tools/twins.py` (operations only). Scores and diffs: `tools/mwcc_try.py --brief / --short / --diff` on
  scratch copies of the units at commit e1321b4.

### Table 1: a newer matched sibling in the same unit, similarity 0.5 or more

| function | score | sibling (matched) | sim | what the sibling's form would change |
| --- | --- | --- | --- | --- |
| func_001E73A0 (tu_001E2F60, 0x6E0) | 96.6% | func_001E9420 (2026-12-12) | 0.60 | nothing: the residue is block 2's max.s / min.s clamp and func_001E9420 has none. Another function has it: lead 1 |
| func_001B0150 (cmnparts, 0x100) | 90.8% | func_001B0B10 (2026-11-28, a later commit) | 0.52 | nothing: same head already. The header blames the callee func_001AF990 (not static C); it is still asm (parked, 83.2%) |
| func_001B4B70 (Bullet, 0x60) | 85.7% | func_001B3A30 (2026-12-19) | 0.57 | nothing seen: it tests a byte through `e->f70`, not through the parameter whose register is the miss |

### Table 2: newer matched functions outside that filter

Not asked for in this form; read because table 1 was empty of leads. Other units' twins of 0.5 or more were listed
for every parked function (the 8 nearest each); only the rows with a visible link to the residue are here.

| function | score | newer function | sim | what its form would change |
| --- | --- | --- | --- | --- |
| func_00280520 (tu_0027C110, 0x440) | 95.5% | func_0032AD30 (tu_00329680, 2026-12-13) | 0.56 | lead 2 |
| func_00280960 (tu_0027C110, 0x400) | 95.3% | func_0032AD30 | 0.57 | lead 2 |
| func_0033DA40 (tu_0033BE60, 0x710) | 88.5% | func_0033D680 (same unit, 2026-12-17) | 0.47 | lead 4 |
| func_002EE2A0 (tu_002ED2E0, 0x790) | 91.7% | func_0030DCC0 (tu_0030BFF0, 2026-12-15) | 0.65 | lead 5 |
| func_0034DEF0 (tu_0034D1E0, 0x780) | 16.3% | func_001A8A00 (tu_001A8A00, 2026-12-18) | 0.65 | lead 5, weaker |
| func_002AD970 (SceneCharaSel, 0x570) | 99.4% | func_001EED10 (StateTreasures, 2026-12-20) | 0.54 | little: its reload is a volatile read, and the header lists a volatile read of d as tried |

### The leads

1. **func_001E73A0**: left is `mtc1 zero` directly before `max.s` with no `nop` (ours has the `nop`). That is the
   idiom of func_00299650 (study 308 Part D; `psp_clamp` in `src/PartsSugo6.c`): one asm statement between `VU0_NR` and
   `VU0_RE`. The parked file has the one statement without noreorder; its header does not list noreorder as tried.
   The bound's register (f0, ours f1) differs too; whether that follows is open.
   **func_00223EB0** (im_manager, 0x2F0, 90.4%) has all 20 bad rows in such a clamp. Its header says MWCC refuses an
   asm that names %0 twice; `psp_clamp` and func_001E73A0's `e2_clamp` both do and compile, so that note is out of date.
2. **func_00280520 / func_00280960**: the original loads the board size once and tests it twice; ours loads it twice.
   func_0032AD30's original has the same shape (one `lbu a1`, two `bne a1`) and matches with the size as an argument:
   `t329_cells(D_005C127A.size, k)->x` (int square), `t329_cellsu(D_005C127A.size, k)->z` (u32 square). The unit has had
   the same pair, t27_cells / t27_cellsu, since 2026-12-22. The headers list shared loads only with the size read
   inside the inlines (93.7%).
3. **func_00285670** (89.0%) and **func_00284FB0** (88.6%), same unit: the first has the same residue (size loaded
   twice), the second a square read twice beside the size; the same pair of inlines is the form to try. They follow
   lead 2.
4. **func_0033DA40**: the original loads sq[i] again after the sort's inner loop. func_0033D680 gets a reload with a
   volatile read (`*(volatile u8 *)&...f11[k]`); here `t = *(volatile int *)&sq[i];` in the swap. The header lists
   pointer inlines and pragmas, no volatile read.
5. **func_002EE2A0**: func_0030DCC0's slices go through the inline `tbf_sl(p, t, c, uv0, uv1, x, y, w, h, z)`, which
   computes `x + w` and `y + h` in its body; the parked file writes every packet out with macros. Its residue is which
   temporaries hold the divide result and the next y. The same inline is untried on func_0034DEF0, where 16.3% says
   the structure is wrong, so that one is a rewrite.

### The 13 files that name `D_004E2DC0[0]`

"Miss at the read" = the `lw` of 0x4E2DC0, or the loads beside it, differ in the file's own diff.

| file | score | at the read |
| --- | --- | --- |
| func_0031F300 (tu_0031EF00) | 77.7% | **yes**: the original loads the mode word before e->f10, ours after. The first read is the unit's tef_dd (`D_004E2DC0[0]`), the second already f4310; the header's main miss is the character pointer's register |
| func_001941E0 (Stage) | 91.0% | **yes, beside it**: the mode `lw` is in place, the constant 2 and D_0039C4EC around it have other registers and order |
| func_00199120 (tu_00197AB0) | 98.5% | no at 0x4E2DC0; **yes at the next two loads**, D_004E2DF0 / D_004E2DC4, also inside D_004DEAB0. The header lists member views of either one as tried, not of both at once |
| func_0023ADC0 (69.5%), func_0023B120 (47.9%) (DistantView) | | no |
| func_0018C9A0 (Field) | 85.4% | no |
| func_002AC6E0 (68.5%), func_002AD970 (99.4%) (SceneCharaSel) | | no |
| func_0022DAF0 (StatePostBattle) | 74.6% | no |
| func_0021F9B0 (StgAmbient) | 99.6% | no (the miss is an `mtc1` one slot early) |
| func_00306150 (tu_00300360) | 94.3% | no |
| func_002B9B40 (ObjAction) | 89.7% | no read in the function (the name is in a helper it does not use) |
| func_0034CC10 (tu_0034B300) | matched | Part D |

So the member view is worth one run on func_0031F300, func_001941E0 and func_00199120 (all small), no sweep.

### Parked files with the rebuild pragma

Only 4 parked files compile with `#pragma opt_rebuildconditionals off`; others only mention it in the header.

| file | score | register cycle left? |
| --- | --- | --- |
| func_00188660 (sc_ctrl) | 93.7% | **yes, at a select**: the 0 / 1 index w is a0 in the original, v1 in ours; also a missing `sltu` |
| func_00188A20 (sc_ctrl, its twin) | 87.0% | **yes**: the same index, and n / t.w swapped between s0 and s2 |
| func_001EA8C0 (StateConfig) | 82.1% | registers and order together, from the first flag on |
| func_0022BD20 (StatePostBattle) | 70.4% | no: four instructions short (a second division); the registers differ around it |

func_00188660 is the one to try batch 295 Part B's step on (no pragma, `live` and w as enum `?:` selects), then
func_00188A20. The header says the pragma is what gives `live` its value form, so the enum has to replace that.

### For the next review

- Proposed parts, best first: (a) lead 2, func_00280960 then func_00280520 (lead 3 after it); (b) lead 1,
  func_001E73A0 then func_00223EB0; (c) func_00188660 without the pragma, then func_00188A20; (d) lead 4,
  func_0033DA40; (e) lead 5, func_002EE2A0; (f) the member view on the three small functions above.
- tu_0027C110 is the real-build lane's unit in item 299, so (a) has to go there or wait.
- "Newer sibling in the same unit" is a poor filter (3 of 201). Newer idioms matched against the parked headers'
  residues gave lead 1.
- The list was made with a throw-away script (`git log --raw` for the parked files, `git log -p` for the tags,
  `twins.Index()` for the similarity); the method above is enough to write it again.
