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
