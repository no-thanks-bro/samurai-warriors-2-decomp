# Batch 314 (harness-only study): parked functions with a lead from study 310's lists

## Part A

### Summary

func_001E73A0 (tu_001E2F60, 0x6E0, was 96.6%) and func_00223EB0 (im_manager, 0x2F0, was 90.4%):
both **MATCH at the first form**, lead 1 of `docs/notes/batch310.md` Part C. Fix files in
`staging/fixes/`. No edit outside the functions is needed.

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001E2F60__func_001E73A0.c staging/fixes/im_manager__func_00223EB0.c
MATCH        staging/fixes/tu_001E2F60__func_001E73A0.c  438/438  marker -1 line, head +25, desc +2 lines
MATCH        staging/fixes/im_manager__func_00223EB0.c   186/186  marker -1 line, head +8, desc +2 lines
unit im_manager: 81/81 MATCH, data OK
unit tu_001E2F60: 64/64 MATCH, data OK
fix files: 2   MATCH 2
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x1E73A0 | 0x6E0 | 1 (2 spellings) | the clamp's `max.s` / `min.s` in one asm statement between `VU0_NR` and `VU0_RE` |
| 0x223EB0 | 0x2F0 | 1 | the same, in place of two one-instruction statements |

The rest of both parked versions was already right; only the clamp inline changed. For
func_001E73A0 the lower bound as a literal in the operand list (`"f"(0.0f)`, kept) and as an
argument `lo` (as `psp_clamp` has it) give the same code. The noreorder block removed the `nop`
after `mtc1 zero` and also put the bound in f0: the register difference followed from it.

### Idiom (already in the guide)

`docs/guide/index.md` has the line (`mtc1; mtc1; max.s; min.s` with no `nop` between). Two
symptoms to add to it: `max.s` and `min.s` in two registers where the original uses one (ours from
two one-instruction statements), and the bound in f1 where the original has f0. MWCC accepts an
asm that names %0 twice; "refused" in the old header of func_00223EB0 was wrong.

### Who else has the clamp

A scan of the asm of every function still in assembly for `max.s` directly followed by `min.s`
(or the reverse): besides these two only

- func_001FF360 (tu_001FEBA0, 0x2110, never tried): two `max.s; min.s` pairs - use this clamp from
  the first draft;
- func_001C0380 (tu_001BF8E0) and func_002AF950 (tu_002AF810), both parked: one `min.s; max.s`
  pair each, the reverse order. Not looked at; whether their misses are at that pair is open.

### For the next review

- Apply both fix files (`tools/check_fixes.py --apply`, real-build lane). Comments that go stale
  then: `src/im_manager.c`'s head ("80 of 81 match", "Still asm: 0x223EB0", "called by the asm
  function 0x223EB0") and "the parked func_00223EB0" above func_002236C0. With func_00223EB0 in,
  im_manager has no asm function left.

## Part B

### Summary

func_00188660 (sc_ctrl, 0x3C0, was 93.7%) and its twin func_00188A20 (0x438, was 87.0%): both **MATCH**. Fix
files in `staging/fixes/`; both bring the same `ScBool` enum (`check_fixes.py` drops the second copy). No edit
outside the functions is needed.

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/sc_ctrl__func_00188660.c staging/fixes/sc_ctrl__func_00188A20.c
MATCH        staging/fixes/sc_ctrl__func_00188660.c  237/237  marker -1 line, head +1, desc +2 lines
MATCH        staging/fixes/sc_ctrl__func_00188A20.c  270/270  marker -1 line, dup -1 (ScBool), desc +2 lines
unit sc_ctrl: 126/126 MATCH, data OK
fix files: 2   MATCH 2
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x188660 | 0x3C0 | 1 (40 versions) | no pragma; the grab-partner test through an enum local; the 0 / 1 index as an enum `?:` |
| 0x188A20 | 0x438 | 2 (24 + 168 versions) | the same (91.9%), then the cell in an int local and the declarations e, found, n, u |

- The item's lead was right for w and for dropping the pragma. `live` needs no enum: a plain `int live = A && !B;`
  has the original's form without the pragma, the enum initialised with the same expression too; an enum `?:` or
  if / else there is worse.
- w: the enum `?:` matches, the enum if / else is 22 bad (0x188660, everything else equal).
- The grab partner: `ScBool held = e->f0C != NULL; if (!held)`. A select `e->f0C ? TRUE : FALSE` is 7 bad.
- 0x188A20: the halfword t.w is read once into an `int` (or u32) `key`; a u16 `key` or no local leaves it at
  85.2% with the same declarations. Only the order e, found, n, u matches; `key` can stand first or last.
  Batch 227 had tried `key` and the declaration orders, but under the pragma.

### Idioms (for the guide)

- *[code] Ours `bnez` on a loaded pointer, the original `sltu v, zero, p; bnez v`, in a negated test*: an enum local holds
  the test, `Bool held = p != NULL; if (!held)` - the entry at idioms.md 2842 (`if (has)`), here with the
  other sense.
- *[regs] A branchy 0 / 1 index*: the entry at idioms.md 7837 again (enum with `?:`, no pragma); the enum
  **if / else** of 6726 does not give the same code - try both.
- *[regs] A halfword compared all through a function has its register swapped with a loop counter, declaration
  orders do not help*: read it into an `int` local (not u16) and sweep the declaration orders again.
- A parked file's "tried, no change" list made under `opt_rebuildconditionals off` does not count once the pragma goes.

### For the next review

- Apply both fix files (`tools/check_fixes.py --apply`, real-build lane). Both are static candidates: the only
  caller found is func_0018A5A0 of the same unit, already C (`tools/refs.py` for 0x188660, a text search of `asm/`,
  `src/`, `include/` for 0x188A20). Their prototypes stand under "the command handlers still in asm" in
  `src/sc_ctrl.c`, a comment that goes stale for these two; not tried as static here.
- The pragma list of batch 310 is down to two files: func_001EA8C0 (StateConfig, 82.1%; its flags are built under the
  pragma, so the enum selects are the untried step) and func_0022BD20 (StatePostBattle, 70.4%; instructions missing,
  this lead does not fit).

## Part C

### Summary

func_0033DA40 (tu_0033BE60, 0x710, was 88.5%): **MATCH**. Fix file in `staging/fixes/`; no edit outside the
function is needed. With it in, tu_0033BE60 has two asm functions left (func_0033C5A0, func_0033C8C0).

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0033BE60__func_0033DA40.c
MATCH        staging/fixes/tu_0033BE60__func_0033DA40.c  451/451  marker -1 line, head +8, desc +1 line
unit tu_0033BE60: 21/21 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x33DA40 | 0x710 | 2 (6 + 44 versions) | a volatile read in the sort's swap; the sort's inner counter in a local of its own |

- Lead 4 was right: `t = *(volatile int *)&sq[i];` gives the original's reload (88.5 -> 96.0%, 18 bad, registers
  only). `((volatile int *)sq)[i]` and a `volatile int *p = &sq[i]` used for the load and the store keep a second
  copy of the array address (89.1%).
- The rest: `regwhatif.py` said "r81 is one value in ours but a1 at +0x198 and a3 at +0x5b8 in the original": the
  inner counter shared a local with an earlier loop. A new local for it alone matches with i, k, m or sum as the
  outer counter (not bj) and whether it is declared first or last; every version with an old local as the inner counter
  misses, and so do those with a new local for the outer counter.
- The route loop's u32 counter was named `r` in the parked file; it is `s` now, `r` is the sort's inner counter.

### Idioms (for the guide)

- *[code] A selection sort's swap loads a[i] again after the inner loop, ours keeps the value from the loop top*:
  `t = *(volatile int *)&a[i];` in the swap, the cast on the element's address, not on the array.
- *[regs] `regwhatif.py`: "rN is one value in ours but X at one place and Y at another in the original"*: a local
  reused by an earlier loop; give the later loop its own local before any order sweep.

### For the next review

- Apply the fix file (`tools/check_fixes.py --apply`, real-build lane). The only caller found is func_0032D360
  (tu_00329680), another unit: the function stays global.

## Part D

### Summary

func_002EE2A0 (tu_002ED2E0, 0x790, was 91.7%): **MATCH**. Fix file in `staging/fixes/`; no edit outside the
function is needed. With it in, tu_002ED2E0 has no asm function left.

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_002ED2E0__func_002EE2A0.c
MATCH        staging/fixes/tu_002ED2E0__func_002EE2A0.c  484/484  marker -1 line, desc +1 line
unit tu_002ED2E0: 30/30 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2EE2A0 | 0x790 | 3 (512 + 1 versions; the parked one again) | two slices start at y + 8, not at y - 4 + h |

- Lead 5 was wrong here: the slices through an inline as `tbf_sl` (sums in its body, both operand orders, the
  colour in a local or not, two store orders, four forms of the row's start) give 70.0% at best, against 91.7%
  written out. This function has its sums written out.
- The parked version was not "the same instructions in other registers": it had one wrong value. The original
  divides v1 for the first point of the middle row's second and third slice, and v1 still holds the y + 8 of
  the first row; the parked version recomputed y - 4 + h into v1, so the instruction was the same word and only the
  registers of the block that computes the value differed.
- The original's middle row is uneven: its left slice starts at y - 4 + h, the other two at y + 8. Kept.

### Idioms (for the guide)

- *[regs] One block that computes a value for a later use has its registers swapped, `regwhatif.py` says "the
  interference graph differs" and one value is "v1 -> v1 at one place / t3 at another"*: follow that value's later uses
  in the original back to their definition. They may read an older value that is still in the register: a wrong
  expression in the C, not a colouring question.

### For the next review

- Apply the fix file (`tools/check_fixes.py --apply`, real-build lane). Comments that go stale then: `src/tu_002ED2E0.c`'s
  head ("29 of 30", "0x2EE2A0 is still asm (parked)").
- Static candidate: the only caller is func_002EEA30 of the same unit, already C (`tools/refs.py`), and only
  `src/tu_002ED2E0.c` declares it. Not tried as static here.

## Part E

### Summary

The member view `D_004DEAB0.f4310` on three small parked functions. func_0031F300 (tu_0031EF00, 0x2B0, was 77.7%):
**MATCH**, fix file in `staging/fixes/`, no edit outside the function; with it in, tu_0031EF00 has no asm function
left. func_001941E0 (Stage) and func_00199120 (tu_00197AB0): no gain, they stay at 91.0% and 98.5%.

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0031EF00__func_0031F300.c
MATCH        staging/fixes/tu_0031EF00__func_0031F300.c  172/172  marker -1 line, head +11, desc +1 line
unit tu_0031EF00: 9/9 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | result |
| --- | --- | --- | --- |
| 0x31F300 | 0x2B0 | 2 (17 + 15 versions) | MATCH: the character pointer and a copy of it in two locals; the goal's address in a local set before the choice of the unit's point |
| 0x1941E0 | 0x110 | 3 (21 + 20 + 3 versions) | no gain, 91.0% |
| 0x199120 | 0x218 | 3 (36 + 18 + 15 versions) and the pragma sweep (2 x 57) | no gain, 98.5% |

The item asked for one run each. The view alone changed no score, so the two misses got further forms, up to the item's
limit of three.

- **func_0031F300**: the view was not the miss. One of the two stage-word reads must be the member and the other
  the array symbol, as the parked version had it; which one does not matter (both through the array: 65.1%).
  `Chara *c = e->f14; Chara *o = c;` took it to 97.1%: MWCC keeps the copy (`daddu a0, a1`), c is used for the
  difference and the last call, o for the rest. The old load order was a result of the missing local.
- **func_001941E0**: with all reads through the member the code is the same as with all through the array; mixed
  views load the word again (69 instructions for 67). A better start than the parked version: `base` assigned **before** `m`
  gives every instruction and its order right, with only a1 / a2 swapped between the two (88.1%, a lower score but a
  register-only miss). `regwhatif.py`: m has to be numbered before base. The declaration order does not do that (`int m;`
  first, base assigned first: the same 8 bad), nor do the inline forms of base, nor no local for m. Next step: a form that numbers base
  late but still loads it first, e.g. the header word D_0039C4EC[1] in a local, then m, then `base = t + 4` (untried).
- **func_00199120**: member / array / cast view for either load or both, 12 pairs, each with the stage in a local too: the
  same 3 bad. Why: the stage value has one use, so MWCC moves its load down into the `switch`, after D_004E2DC4's.
  With `#pragma opt_propagation off` (or both loads volatile) the stage is loaded first, but then sits in v1 where
  the original has v0, and the table's `sll` moves (7 bad, 96.3%). Also tried: the switch in an inline with (s, c), (c, s) or s alone, comma
  forms, the stage kept in k, u32 / long / register locals. Next step: `regwhatif.py` on the version with propagation off (untried).

### Idioms (for the guide)

- *[code] The original copies a pointer at the top (`lw a1; daddu a0, a1`) and uses both registers; ours has one register
  and a move per call, or loads the member each time*: two locals, `T *c = e->p; T *o = c;`, each used where the original
  uses its register. `T *o = e->p;` gives the same code.
- *[code] `addiu a3, v0, 0x38` in a branch's delay slot, ours a `nop` and the offset in the later load*: the address in a
  local set before the `if`.

### For the next review

- Apply the fix file (`tools/check_fixes.py --apply`, real-build lane). Comments in `src/tu_0031EF00.c` that go stale then:
  the head ("8/9 MATCH", "parked", "still asm") and "asm (parked)" at the prototype.
- Static candidate: the only caller is func_0031F7A0 of the same unit, already C (`tools/refs.py`), and only
  `src/tu_0031EF00.c` declares it. Not tried as static here.
- The headers of the two parked files under `nonmatching/` were not edited (not this lane's path): their new leads are above.

## Part F

### Summary

func_00172DD0 (MotionManager, 0x5B0, 361 insns, was parked at 74.4%): **MATCH**, fix file in `staging/fixes/`, no edit
outside the function. With it and study 312's func_00174ED0 in, the unit's only asm function is the parked
func_00177CB0 (this one's caller).

Checked against the live unit alone, and together with the func_00174ED0 fix file (the unit file is the live unit with
only the type move that file's header names; `diff` checked):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/MotionManager__func_00172DD0.c
MATCH        staging/fixes/MotionManager__func_00172DD0.c  361/361
unit MotionManager: 48/48 MATCH, data OK
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b312f/u/MotionManager.c staging/fixes/MotionManager__func_00172DD0.c staging/fixes/MotionManager__func_00174ED0.c
unit MotionManager: 49/49 MATCH, data OK
fix files: 2   MATCH 2
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x172DD0 | 0x5B0 | 5 rounds (36, 18, 25, 20, 14 versions) | the start of the body-point loop in two steps, the two rider selects in two different forms, function-level loop variables but a local `a` in each pass, the 0x40-byte MmHit |

The item allowed three forms; the third round stopped the hoist, so two more rounds finished it.

The item's two leads:
- the rider select of func_00173380 (the link read twice) gives the original's branch; the inline `mm_rider` with two
  returns gives the same code and is the one kept;
- a separate local for each block did not stop the hoisted loop start (the same 74.4%, or lower with separate i and c).

How it got there: 72% to 74% with a dozen pointer forms of the loop start (by index: no hoist, but 67% at best; the pointer forms are all hoisted by the front end: the `addiu` is
outside the loop at `codegen_entry` already); the two-step assignment gives the original's instructions there; then
`regwhatif.py --passes` showed which values the original numbers late, which is a reused variable's later web:
99.7% with those at function level, MATCH with `f` before `k` in the last for-init.

### Idioms (for the guide)

- *[code] `addiu s0, s5, 0x450` (the start of an inner loop's pointer) stays in the outer loop in the original, ours
  computes it once before the outer loop and spills it*: assign the pointer in two steps, `f = (T *)c; f = MM_FX(f);`.
  A copy of c, an inline, an integer cast, `&x[0]` or a block-local pointer do not help.
- *[code] a `nop` before the join of `if (o->f118 == 0x3C) o = o->link;` that the original lacks*: the original has an
  if / else into a new variable (`q = o->link; else q = o;`) that got o's register, so the else arm vanished. In this
  function an if / else join is not aligned and a plain `if` join is.
- *[regs] two passes over the same data, the counters in s0 / s1 in the later pass, a value set early in it (the
  attack record) in s5*: the counters and the loop pointers at function level, shared by both passes (a later web is numbered
  late), the early value a local of each pass. Which counter each inner loop uses matters (k for the first loop and j for
  the second: 99.7%; k for both: 87.5%).
- *The frame 0x10 short and the hit record's neighbours shifted*: SecHit is only the first words; the block is the
  0x40-byte MmHit.

### For the next review

- Apply both MotionManager fix files in the real-build lane (item 303 Part F): the edit in the func_00174ED0 header
  first, then `tools/check_fixes.py --apply` with both files.
- func_00177CB0 (parked, 69.6%) is then the unit's last asm function. Its header's difference (2), loop
  registers that differ per loop, looks like the third idiom above. A lead, not tested.
- MmWpn / MmChW here and MmShWpn / MmShCh (func_00173380) are two views of the same weapon block; one type would do
  (not tested).
