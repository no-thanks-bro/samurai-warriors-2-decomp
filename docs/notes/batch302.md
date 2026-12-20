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
