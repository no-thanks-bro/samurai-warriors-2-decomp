# Batch 302 - harness-only (study): named leads of the round of batches 283-298

## Part A

### Summary

func_0018B1B0 (sc_ctrl, 0x8E0, 565 insns; parked at 92.8% in study 298 Part D) **matches**:
`staging/fixes/sc_ctrl__func_0018B1B0.c` (a fix file against the live `src/sc_ctrl.c`, its head
is the parked file's head with one edited inline). Two edits did it: a `(f32)` cast on the screen
y in the two Y corners of the draw inline sc_spr (92.8% -> 99.6%), and the loop-2 head written
`for (j = 0, map = (ScMapV *)D_0058DBA0; ...)` (99.6% -> MATCH). Functions tried 1, matched 1.
Nothing in the build changed.

Check (study mode runs none; brief section 6), against the live `src/` and `include/`:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/sc_ctrl__func_0018B1B0.c
MATCH        staging/fixes/sc_ctrl__func_0018B1B0.c  565/565  marker -1 line, head +83, desc +4 lines
unit sc_ctrl: 124/124 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | forms (versions) | result | what did it |
| --- | --- | --- | --- | --- |
| 0x18B1B0 | 0x8E0 | 3 (7; 7; 6) | MATCH | `1.1666666f * ((f32)sy - 7.5f)` / `1.1666666f * (7.5f + (f32)sy)` in sc_spr; `for (j = 0, map = ...; ...)` in loop 2 |

### What the stages showed (the item's lead was the wrong way round)

- `tools/regwhatif.py ... --keep` on the parked version: `=> no renumbering: the interference graph
  differs` (7.5f's lui and the 0xFFFB ori live together in ours). Its `codegen_entry` stage showed
  ours ALREADY numbered 1.1666666f first (`lui r138 0x3F95; ori r137; mtc1; lui r139 0x40F0`); the
  original's final code builds 7.5f first (`lui v1, 0x40F0; mtc1 v1, f2; lui v1, 0x3F95; ori a0,
  v1, 0x5555`). So the miss was which constant MWCC emits first for `1.1666666f * (sy - 7.5f)`
  with sy a register variable (kept across func_00102090 in f20), not a numbering tie: the
  subtree must weigh more than the constant to be evaluated first.
- Form 1 (the item's form and its neighbours, 7 versions): sy assigned twice 91.7%, sx and sy
  twice 90.2% (an extra add.s each), `(sy - 7.5f) * 1.1666666f`, the Y conversion as an inline
  taking `sy - 7.5f`, X and Y both as inlines, y0 / y1 locals: all 92.8% (the codegen still emits
  1.1666666f first - MWCC puts the constant operand of the product first whichever side it is on).
- Form 2 (7 versions, 7.5f first in code order): the four corners as twice-assigned locals, a local
  array `f32 c[4]`, only x0 / x0 and x1 / y0 and y1 real, the half size as a twice-assigned local:
  92.8%; **the cast `(f32)sy` in both Y corners: 99.6%** (both draw blocks exact; the cast node
  makes `(f32)sy - 7.5f` heavier than the constant).
- Form 3 (6 versions, the loop-2 head): left was the preheader pair `daddu a0, zero, zero; lwc1
  f0, 0xA8(sp); addiu a1, %lo(D_0058DBA0)` (ours: the addiu first). The `after_register_allocation`
  stage has `la map` before `dmove j` (codegen order `map = ...; for (j = 0; ...)`); the
  post-allocation scheduler (after `la` becomes lui / addiu) takes ready instructions of equal
  priority in that order. `for (j = 0, map = ...; ...)`, `j = 0; map = ...; for (; ...)` and
  `j = 0; for (map = ...; ...)` MATCH; `for (map = ..., j = 0; ...)` and a block-local map for loop
  2 stay at 99.6%. Taken: `for (j = 0, map = (ScMapV *)D_0058DBA0; ...)`.

### New idioms (one line each, symptom first)

- *[regs] / [order] a product `K * (v - c)` of two float constants built with lui (v a register
  variable): the original builds c first (`lui c; mtc1; lui K; ori; mtc1`), ours K first; the
  constants then take each other's GPRs and the block schedules with an extra nop* -> a cast on
  the variable, `K * ((f32)v - c)`: the cast node makes the subtree heavier than the constant,
  so MWCC evaluates it first. `(v - c) * K`, v assigned twice, an inline taking `v - c`, locals
  or a local array of the corners do not change the order (func_0018B1B0, 92.8% -> 99.6%).
- *[order] in a loop preheader the original has `daddu a0, zero, zero` (j = 0) and a hoisted
  `lwc1` before the `addiu` of a pointer set from a symbol (`map = (T *)D_X`), ours the addiu
  first* -> set j before the pointer in code order: `for (j = 0, map = (T *)D_X; ...)` (the
  post-allocation scheduler keeps the input order among equal-priority instructions); `for (map
  = ..., j = 0; ...)` does not (func_0018B1B0, 99.6% -> MATCH).
- Correction to idioms.md "Hoisted float constants are numbered in evaluation order" (batch 165):
  before assuming which constant is numbered first, read `codegen_entry` (`regwhatif.py --keep`):
  here ours was already the "tie" order and the original's needed the heavier subtree.

### Promotion (real-build lane)

`tools/check_fixes.py --apply staging/fixes/sc_ctrl__func_0018B1B0.c`: puts the head (ScQuad,
ScMapBufQ, ScMapV, sc_fabs, sc_spr, sc_markA, sc_markB) and the function into `src/sc_ctrl.c`,
drops the parked marker and deletes the fix file and `nonmatching/sc_ctrl/func_0018B1B0.c`.
Linkage stays global (the C func_001832F0 calls it). No data of its own (every float constant
is built with lui / ori), no header change. sc_ctrl then keeps 6 asm functions, all parked
(func_00183A20, func_00183F40, func_00188660, func_00188A20, func_001894D0, func_001898D0).

### For the next review

- The item's lead (assign sy twice so that 1.1666666f is numbered first) had the direction
  inverted; one look at `codegen_entry` settled it. Worth keeping as a rule for leads about
  "which constant first": read the stage before writing the form.
- **func_00181470** (tu_00181470, parked 89.6%, `nonmatching/tu_00181470/func_00181470.c`) draws
  the same marker quad (6.0f / 1.1666666f, the Y product) and its header names the same miss
  ("the original loads 6.0f, then builds 1.1666666f late"). Its header lists `(f32)` casts as
  tried, but not clearly the cast on the screen y inside the 1.1666666f product; worth one form
  in a later study item.

### Scripts and scratch (not in `tools/`)

`scratch_b302/a/`: `h1.c` / `h2.c` (helper inlines of forms 1 / 2), `f1.c`, `f2.c`, `f3.c`
(the variants files), `mk3.py` (writes form 3's versions from the parked body), `keep*/` (the
captured stages). Nothing there is needed later.

## Part B

### Summary

func_001D0F10 (effect, 0x570, 347 insns; parked at 98.8% in batch 257 Part D) **matches**:
`staging/fixes/effect__func_001D0F10.c`. The one change: func_001D1480's float parameter before
its trailing int, `u32 *func_001D1480(u32 *p, FxHdr *h, f32 f, u32 a)`, the calls
`func_001D1480(p, h, t, r)` - the batch 73 rule (idioms.md "A float parameter's position decides
the jal delay slot"). First form, first run. Functions tried 1, matched 1. Nothing in the build
changed.

The fix needs three edits outside the function (its header names them; all tested in copies of
the units in `scratch_b302/b/`):

- `src/effect.c`, the definition of func_001D1480 (line 4033): `u32 *func_001D1480(u32 *p, FxHdr
  *h, f32 f, u32 a) {` (was `u32 a, f32 f`). **Before** `check_fixes.py --apply`: against the live
  unit the fix's prototype clashes with the old definition (CLASH, compile error). The callee's
  code is the same (f in f12, a in a2 by type): effect 161/161 MATCH with the fix in.
- `src/tu_00257480.c` line 110 / 226: `u32 *func_001D1480(u32 *p, HxFx *n, f32 t, int r);`,
  `func_001D1480(p, n, s->t, r)` - the unit stays 10/10 MATCH.
- `src/tu_002F3C20.c` line 129 / 493: `u32 *func_001D1480(u32 *p, T2F3Fx *n, f32 t, int r);`,
  `func_001D1480(p, n, t, r)` - the unit stays 21/21 MATCH, data OK.

No other caller (`tools/refs.py`, the asm: only these three units call it).

Check (study mode runs none; brief section 6), against the live `src/` / `include/`:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/effect__func_001D0F10.c
CLASH        staging/fixes/effect__func_001D0F10.c  compile error: identifier 'func_001D1480(unsigned int *, struct  *, float, unsigned int)' (line 4152: u32 *func_001D1480(u32 *p, FxHdr *h, u32 a, f32 f) {)  marker -2 lines, head +22, desc +4 lines
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b302/b/effect.c staging/fixes/effect__func_001D0F10.c
MATCH        staging/fixes/effect__func_001D0F10.c  347/347  marker -2 lines, head +22, desc +4 lines
unit effect: 161/161 MATCH, data OK
tools/dk.sh python3 tools/mwcc_try.py scratch_b302/b/tu_00257480.c --data   -> 10/10 match
tools/dk.sh python3 tools/mwcc_try.py scratch_b302/b/tu_002F3C20.c --data   -> 21/21 match, data OK
```

(`scratch_b302/b/effect.c` = the live `src/effect.c` with only the definition line changed -
`diff` checked before the commit.)

| address | size | forms (versions) | result | what did it |
| --- | --- | --- | --- | --- |
| 0x1D0F10 | 0x570 | 1 (1) | MATCH | func_001D1480 as `(p, h, f32 f, u32 a)` in its definition and all three callers |

### What the stages showed

`tools/regwhatif.py ... --keep` on the parked version and on the matched twin func_002F44C0
(tu_002F3C20):

- Ours: codegen order `sw 0xD64; dmove a0; dmove a1; dmove a2, r; fcopy f12, t; jal` (parameter
  order). The pre-allocation scheduler only moves `dmove a1` up into the lui's shadow; at
  `after_register_allocation` the order is still `dmove a2 (s5); fcopy f12; jal`, and the delay
  slot takes the last copy - `mov.s f12`. So no register or source order of the body could help:
  only the order of the argument copies, i.e. the prototype.
- The twin, same prototype: codegen `dmove a2, v0; fcopy f12`, but the **pre-allocation
  scheduler** (stage 5 -> 6) swapped them to `fcopy; dmove a2, v0` - r was still in the physical
  v0 there (the func_001D2E10 result, never copied to a virtual). That is why both matched callers
  matched with the wrong parameter order and hid it; with the swapped prototype they match too.

### New idioms (one line each, symptom first)

- *[order] at a call the original has `mov.s f12, fX; jal; daddu aN, sY` (the int argument in
  the delay slot), ours `daddu aN; jal; mov.s f12` - the callee's float parameter comes after
  its ints* -> the batch 73 rule again: put the float BEFORE the trailing ints in the callee's
  definition and every caller (same callee code). Matched callers are no evidence for the old
  order when their int argument is still in `v0` at the call (a direct call result): there the
  pre-allocation scheduler swaps the two copies by itself, so they match either way
  (func_001D0F10, 98.8% -> MATCH; callers func_00257650, func_002F44C0 unchanged).

### Promotion (real-build lane)

1. Edit the three places above (definition in `src/effect.c`, prototype + call in
   `src/tu_00257480.c` and `src/tu_002F3C20.c`).
2. `tools/check_fixes.py --apply staging/fixes/effect__func_001D0F10.c`: puts the head (the new
   prototype, the externs D_00524F2C / D_00377F50 / 60 / 70, the inlines fx_w2 / fx_clipw) and
   the function into `src/effect.c`, drops the parked marker, deletes the fix file and
   `nonmatching/effect/func_001D0F10.c`.
3. Linkage stays global (prototype at the top of effect.c; its callers func_001D02B0 /
   func_001D0E10 are C in effect.c). No data of its own, no header change. effect then keeps 2
   asm functions, both parked (func_001C6870, func_001CB770).

### For the next review

- The parked header's lead (r as a later web) was not needed: the stages showed the copies'
  order is fixed from codegen on, which points at the prototype. Worth a search over the other
  parked files whose header says "argument order" / "delay slot" of a call to a **C** callee
  with a float after an int (`grep -ln "delay slot" nonmatching/*/*.c`): one prototype edit, one
  run each.
- The fix touches two units outside effect (tu_00257480, tu_002F3C20): give the apply part those
  units (they are real-build units already; nothing of the harness lane is in them).

### Scripts and scratch (not in `tools/`)

`scratch_b302/b/`: `p.c` (the parked file), `f1.c` (the one-version variants file), the three
edited unit copies `effect.c`, `tu_00257480.c`, `tu_002F3C20.c`, `keep0/` / `keept/` (the stages
of ours and of the twin). Nothing there is needed later.
