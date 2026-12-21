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

## Part C

### Summary

Two functions tried, **one matches**:

- func_0021CC70 (MiniMap, 0xDE0, 885 insns; parked at 96.8%) **matches**:
  `staging/fixes/MiniMap__func_0021CC70.c`. The one change: in the arrow macro MN_ARROW the three
  float arguments are read first (`f32 aa = (ANG), az = (Z), ax = (X);` declared before `MnMap *am
  = &MN[K];` and the strip address r). Third form, first run. Nothing outside the function.
- func_0034CC10 (tu_0034B300, 0x5D0; parked at 97.6%): three forms, no gain - the cause of the
  `daddiu 0x80` is found (below), but its fix (`#pragma opt_rebuildconditionals off`) breaks the
  stage-word selects of the same function (69.4%). Header line: "func_0034CC10 - 97.6%, no gain
  (study 302 Part C: pragma sweep; rebuildconditionals off + 4 stage-word spellings 67-69%; an
  offset local for the a0 / a1 swap 95.5-97.6%)".

Nothing in the build changed.

Check (study mode runs none; brief section 6), against the live `src/` / `include/`:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/MiniMap__func_0021CC70.c
MATCH        staging/fixes/MiniMap__func_0021CC70.c  885/885  marker -1 line, head +51, desc +4 lines
unit MiniMap: 24/24 MATCH, data OK
fix files: 1   MATCH 1
```

(`tools/mwcc_try.py src/MiniMap.c --variants staging/fixes/MiniMap__func_0021CC70.c`: MATCH, no
`LABELS:` line.)

| address | size | forms (versions) | result | what did it |
| --- | --- | --- | --- | --- |
| 0x21CC70 | 0xDE0 | 3 (1; 58-pragma sweep; 5) | MATCH | MN_ARROW reads aa / az / ax before am / r (also: am / r / sx / sy declared first, am and r assigned after the floats) |
| 0x34CC10 | 0x5D0 | 3 (58-pragma sweep; 6; 6) | 97.6% [code] | nothing: the daddiu needs rebuildconditionals off, which costs the stage-word selects |

### func_0021CC70: what the stages showed

- The miss (21 bad per arrow): the original computes k * 0x29 alone (`sll; ori at, 0xB3F0; addu;
  sll; addu; lui D_0058DBA0; sll 4; addiu; lui 0x7000; addu am; lw 0x150; lwc1 x3`), ours pairs
  the chain with the base `la`, the SPR `lui` / `lw` and the three stack `lwc1` (`sll; lui MN;
  addu; addiu; lui 0x7000; sll; lw 0x150; lwc1; ...`, `ori at` late).
- `regwhatif.py --keep`: the `after_scheduling` stage (the pre-allocation scheduler) already has
  ours (`sll; la MN; addu; lui 0x7000; sll; lw spr; addu; lwc1; sll; lwc1; ...`), so the order is
  made before allocation; the original's registers (v1 reused for the chain and then the base, a0
  for k * 0x29 and then 0x7000) show its pre-allocation order had the base after the chain.
- Form 1 (1 version): the SPR word read through `volatile int` - no change (42 bad). Form 2: the
  pragma sweep on `best` - nothing below 42. Form 3 (5 versions, `scratch_b302/c/gen_c.py`): the
  macro's declarations in five orders - floats first MATCH, declared-then-assigned with the floats
  first MATCH, am / floats / r 98.6%, an `int ai = K * 0x29` index and the SPR word in a local
  after am 96.8%. With the three lwc1 first in code order the scheduler fills the chain's slots
  with nothing of the address part.

### func_0034CC10: why `daddiu 0x80` (miniatures `scratch_b302/c/m1.c` .. `m8.c`, `tools/od.sh`)

- `if (padn_ok(k) == 0) r = 0x80; else r = <read>;` is turned by MWCC's
  **opt_rebuildconditionals** into one conditional expression: at `codegen_entry` the arm is
  `addiu r51, 0x80; dmove r52, r51` (a temp, then a copy into r) - `addiu`. Not rebuilt, the
  constant is assigned to the variable directly - `daddiu`. So `daddiu` for a constant of a
  select = the if / else stayed assignments to a variable.
- Not rebuilt (all `daddiu`): `#pragma opt_rebuildconditionals off` (around the function; around
  only the inline's definition does nothing), a third arm (`else if`), a switch, a preset (`r =
  0x80; if (ok) r = ...`). The last three change the branch shape (switch: `beq` and an extra `b`;
  preset: the 0x80 in the first test's delay slot). Still rebuilt (`addiu`): goto / do-break
  forms, the arms' order, u8 / u16 / u32 / u64 / int / volatile result variables, `0x80U`, the
  constant or the read through an inline, a volatile read, a dead extra assignment in the arm, a
  block-local in the arm, a use of r between, a call between.
- In the real function (form 2, 6 versions): rebuildconditionals off gives the original's select
  (`bnez; b; daddiu 0x80`) but moves the stage word (D_004E2DC0, CSE'd over the six t34b_dd
  expansions) from a1 to v0 and reorders the MAX block: 69.4%; the stage word as a ternary (both
  polarities) or an if / else assignment: 67.2-69.4%. With the pragma the a0 / a1 swap stays - the
  two misses are independent.
- Form 3 (6 versions, the a0 / a1 swap: `regwhatif` says the CSE variable of the pad address r57
  must be numbered after the k * 0x68 temporary r172): k * 0x68 as a declared `int off` / `u32
  off` passed to the stick inline, or declared in the inline before padn_ok: 95.5% (an extra
  addiu each) or copy-propagated back to 97.6%.
- The asm twins (MotionManager func_001769A0, PartsSugo6 func_00299650) have the same `bnez; b;
  daddiu 0x80` select AND a branchy, not-rebuilt padn_ok (`bnez; b; daddu 0; addiu 1`, `bne v1,
  a1(=1)`): they look like whole functions compiled with rebuildconditionals off. In func_0034CC10
  padn_ok's own code is the same either way, so only the stage-word selects decide.

### New idioms (one line each, symptom first)

- *[order] an index chain (`sll; addu; sll; addu; sll` of k * 0x29) run alone with the table
  base `lui` after it and `ori at, 0xB3F0` in the second slot, where ours pairs the base `la`, an
  SPR read and stack `lwc1` with the chain* -> in code order, read the float locals first
  (`f32 aa = .., az = .., ax = ..;` before `T *am = &TBL[k]; ... *r = &am->buf[SPR]->f;`): the
  pre-allocation scheduler then has nothing of the address part to pair with the chain
  (func_0021CC70, 96.8% -> MATCH, both arrows of the macro).
- *[code] `daddiu rX, zero, C` where ours has `addiu` for a constant arm of a two-arm if / else
  into one variable* -> the original's select was not rebuilt into a conditional expression:
  `#pragma opt_rebuildconditionals off` around the function gives `daddiu` (a rebuilt `?:` arm
  is a temp: `addiu` + copy); a third arm, a switch or a preset also give `daddiu` but change the
  branches. Check the function's other selects first - the pragma changes all of them
  (func_0034CC10: select exact, stage-word selects 69.4%).
- *Method*: `codegen_entry` tells rebuilt and not-rebuilt selects apart - `addiu rT; dmove rV, rT`
  (rebuilt) against a constant written straight into the variable.

### Promotion (real-build lane)

func_0021CC70: `tools/check_fixes.py --apply staging/fixes/MiniMap__func_0021CC70.c` puts the head
(func_00191070 / func_0021A820 / func_0021ABF0 prototypes, MnGsIt, MnPadT, MN_PAD, the mn_*
inlines, MN_ARROW) and the function into `src/MiniMap.c`, drops the parked marker and deletes the
fix file and `nonmatching/MiniMap/func_0021CC70.c`. No data, no header change. Linkage stays
global (prototype at the top of src/MiniMap.c); its only caller is the C func_0021DA50 in the same
unit, so `tools/static_scan.py MiniMap` will list it as a static candidate - keep `static` only if
func_0021DA50 still matches. MiniMap then keeps 1 asm function (func_00218550, parked at 60.9%).

### For the next review

- The new MiniMap form ("floats first in code order") is cheap to try on other parked files whose
  header names an address chain paired with independent loads (`lui` / `la` of a table base early,
  "the index first" in the original).
- func_0034CC10: the remaining lead is a two-arm select form that MWCC does not rebuild but that
  compiles to the same diamond - none of 30 miniature forms found one. Unless the review wants it,
  drop the function from study items (two misses, independent, both understood).

### Scripts and scratch (not in `tools/`)

`scratch_b302/c/`: `p1.c` / `p2.c` (the parked files), `p1_pr.c` / `p2_pr.c` (pragma sweeps),
`f2.c` / `f3.c` (func_0034CC10 forms 2 / 3), `f4.c` (MiniMap form 1), `gen_c.py` (writes MiniMap
form 3, `fc.c`, from the parked file: the macro's declarations in five orders), `mkfix.py` +
`fix_header.txt` (write the fix file), `m1.c` .. `m8.c` (the select miniatures), `k296/`, `kmm/`,
`kp1/` (stages). Nothing there is needed later.

## Part E

### Summary

func_0025F040 (tu_0025CDA0, 0xE70, 921 insns; parked at 99.7% in batch 287 Part D): **better,
not matched** - best 99.8% (2 bad: only the frame, 0xD0 against 0xC0), written as
`staging/improved/tu_0025CDA0__func_0025F040.c` (versions off_comma 99.8%, off_stmt 99.2%).
The `daddiu v0, zero, 0x3E` miss is solved: the function needs `#pragma
opt_rebuildconditionals off` (push / pop around it), with the tail's two motion-type tests
written through a `?:` inline (t25c_mt) so that they keep the original's `addiu`. The header's
lead (a masking redefinition before the chain) gave nothing. Functions tried 1, matched 0,
improved 1. Nothing in the build changed.

Check (study mode runs none), against the live `src/` / `include/`:

```
tools/check_parked.sh --unit tu_0025CDA0 staging/improved/tu_0025CDA0__func_0025F040.c
OK     99.8%  staging/improved/tu_0025CDA0__func_0025F040.c  [variants vs src/tu_0025CDA0.c]  header 99.8%
parked files: 1   OK 1 (MATCH 0)   BROKEN 0
```

| address | size | forms (versions) | result | what did it |
| --- | --- | --- | --- | --- |
| 0x25F040 | 0xE70 | 3 (6; 6; 8) | 99.8% [regs], frame only | `#pragma opt_rebuildconditionals off` + the tail's motion type as a written `?:` (t25c_mt) -> daddiu fixed; the comma condition's stack home stays |

- Form 1 (the header's lead, 6 versions): `t = t & 0xFF;` / `t = (u8)t;` before the compare
  chain written on t (with `t * 0x40` or `(u8)t * 0x40`), the masking line before
  `t25c_mk(t)`, the parked form as a control - all 99.7%, `addiu` everywhere. The code is the
  original's in shape (the chain works on a masked copy), only the constant stays `addiu`.
- Form 2 (6 versions): opt_rebuildconditionals off / on x the tail as t25c_mot (if / else) or
  t25c_mt (`?:`) x the f45 block as comma / statements. off + t25c_mt + comma: 99.8%, only the
  frame; off + t25c_mot: the tail's two `0x3E` become `daddiu` too (99.6%).
- Form 3 (8 versions, the f45 block under the pragma): the store first (`s->f45 = 1;` then the
  read, with or without e, or `if (s->f45 = 1, D_00378000[ch])`): 98.3%, two nops more; `e !=
  0`, `(u8)e`, `(int)` casts as the comma's last operand: 99.2%, the statement form's swapped v0
  / v1; `e = ...; if (s->f45 = 1, e)`: 99.8% with the 0xD0 frame again.

### What the stages showed (`tools/regwhatif.py --keep`, miniatures with `tools/od.sh`)

- At `codegen_entry` our step < 5 block is `addiu r152, 0x3E; dmove r153, r152; dmove r151,
  r153` and one `zext` after the join: MWCC's opt_rebuildconditionals made `if (b->f110) t =
  ...; else t = 0x3E;` one conditional expression (study 302 Part C found the same for
  func_0034CC10's `daddiu 0x80`). Not rebuilt, each arm keeps `zext` of its value; the backend
  folds `zext` of a constant into a 64-bit `li` - `daddiu`. A u8 local assigned a constant
  directly is therefore `daddiu` only while its if / else is not rebuilt.
- It is not rebuilt when the variable's web holds more definitions (the chain written on t
  without a mask: `daddiu`, but then the subtraction reads the unmasked t - batch 287's 94.3%).
  Every other form tried in miniatures was rebuilt: the mask redefinition, a u8 identity inline,
  `(u8)0x3E`, an enum, a static const, a const local, the arms swapped, the early-return inline
  of tu_00151020 (`cid`), a vu0 asm statement before / after, the select in a nested branch,
  t reused later for another u8.
- The other units: tu_0025CDA0's own func_0025D680 has the same t25c_mot select as `daddiu`
  (five times) and its PCode reads `b->f110` twice and keeps each arm's `zext` - that function
  behaves as compiled without the rebuild (it matches as it is). tu_00151020's func_001589F0
  (`daddiu 0x3E`) is the same case. A scan of the game's code for `b; lbu rX` + `li rX, 0x3E`
  + `andi rY, rX, 0xFF` found 21 sites (0x3E and two 0x80): `daddiu` in func_001589F0,
  func_0024AAE0 (asm), func_0025D680, func_0025F040's head; `addiu` in func_0015AEF0 (asm),
  func_00177CB0 (asm), func_00240F30, func_0024DFE0, func_002B76E0 (C units that write the
  select as `?:`), func_001D8B50 (0x80) and func_0025F040's tail.
- The comma condition `if (e = D_00378000[ch], s->f45 = 1, e)`: its value is the lvalue e, so
  `codegen_entry` has `sb e, -1(sp)`, `la r, -1(sp)` and an `lbu` from the stack; the backend
  forwards the store and the load away (the lbu becomes a new, late virtual r607 - which is why
  it gets the original's v0 and the 1 gets v1), but e's 16-byte home stays in the frame.

### Parked / improved

- func_0025F040, best 99.8%, class [regs] (frame only, 0xD0 against 0xC0). Lead: keep e out of
  memory but number its load after the 1 - a pointer to the flag, `u8 *ep = &D_00378000[ch];
  s->f45 = 1; if (*ep)` (address first, then the 1, then the load; the store-first versions show
  MWCC moves the load above the store), or the pragma sweep on off_stmt. The header of the
  improved file says all of it.

### New idioms (one line each, symptom first)

- *[code] `daddiu rX, zero, C` for the constant arm of a u8 select that ours rebuilds (`addiu`
  + copy) while other selects of the same function keep `addiu`* -> `#pragma
  opt_rebuildconditionals off` around the function and write the selects that must stay
  `addiu` as a written `?:` (an inline `return c ? x : C;`): a written conditional is a temp
  either way (func_0025F040 99.7% -> 99.8%, the daddiu fixed).
- *Method*: a function whose PCode reads the same field twice in a select's test and arm and
  keeps `zext` in each arm (func_0025D680, func_001589F0) was compiled without the rebuild; a
  `daddiu` constant arm next to `addiu` ones in one function = the `addiu` ones were written as
  `?:`.
- *[regs] A comma condition `if (e = X, s->f = 1, e)` gives the right registers through a stack
  round trip of e (the value of the comma is the lvalue e)*: the frame keeps e's 16-byte home.

### Promotion (real-build lane, when it matches)

Not yet: the improved file is 99.8%. When it matches: the head adds the inline `t25c_mt` (a
`?:` motion type) next to t25c_mot, the function goes between its `#pragma push` / `#pragma
opt_rebuildconditionals off` / `#pragma pop` lines in place of its `INCLUDE_ASM` line, and the
unit row needs the `.rodata` range 0x38BBE0-0x38BC40 (`tools/rodata_range.py tu_0025CDA0 --also
func_0025F040`; both jump tables `ok` in batch 287). The improved file then replaces
`nonmatching/tu_0025CDA0/func_0025F040.c`.

### For the next review

- The rebuild question is now answered twice (Part C, Part E): a `daddiu` constant arm is a
  select that was not rebuilt. When one function has both kinds, the pragma plus `?:` for the
  `addiu` ones solves it; worth a line in the guide's index next to Part C's.
- func_0025F040 is one stack slot from a match: one more run of the pointer form above (and the
  pragma sweep on off_stmt) is a small study item.
- func_0025D680 and func_001589F0 match without the pragma although their selects look not
  rebuilt; I did not find why (both read `b->f110` twice at `codegen_entry`) - the pragma made
  func_0025F040 behave the same way, so the trigger in those two is unknown.

### Scripts and scratch (not in `tools/`)

`scratch_b302/e/`: `p.c` (the parked file), `tu_0025CDA0.c` + `inc/` (copies), `mk.py` +
`parts1.c` (form 1 template), `mk2.py` (form 2: pragma x tail inline x f45), `mk3.py` (form 3:
f45 spellings), `mkimp.py` + `hdr.txt` (write the improved file), `scan.py` (the game-wide scan
for `b; lbu` + `li 0x3E` + `andi`, with each site's function and C / asm state), `m1.c` ..
`m8.c` (miniatures), `kc/`, `kd/`, `ks/`, `kcm/`, `km/`, `km5/` (stages). Nothing there is
needed later.

## Part D

### Summary

- **The named lead matches**: func_00181470 (tu_00181470, 0x430, 268 insns; parked at 89.6% since
  batch 260) is `staging/fixes/tu_00181470__func_00181470.c` - the `(f32)` cast on the screen y
  inside the 1.1666666f product of the marker quad's two Y corners (inline t181_quad:
  `1.1666666f * ((f32)sy - 6.0f)` / `1.1666666f * (6.0f + (f32)sy)`), Part A's func_0018B1B0 form.
  One run, two versions (the parked best 89.6%, the cast MATCH, no `LABELS:` line). Nothing else in
  the parked version changed.
- **The three rules of study 296: 0 of 6 files gained** (one run each, one form each; scores
  below). By the item's own rule (fewer than two matches) **no rule is tried across files again**.
- The enum rule had **no candidate**: no parked header (`nonmatching/`, `staging/nonmatching/`,
  `staging/improved/`) names an int constant folded into its float conversion (searched:
  "folded", "conver", "cvt", "mtc1", "constant" with register / local / literal); the six runs
  went to the other two rules.
- Nothing in the build changed. Functions matched 1 (0x430 bytes), parked 0 new.

Check (study mode runs none; brief section 6), against the live `src/` and `include/`:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00181470__func_00181470.c
MATCH        staging/fixes/tu_00181470__func_00181470.c  268/268  marker -1 line, head +92, desc +1 line
unit tu_00181470: 2/2 MATCH, data OK
fix files: 1   MATCH 1
```

| address | unit | size | rule (header's words) | versions | before | after |
| --- | --- | --- | --- | --- | --- | --- |
| 0x181470 | tu_00181470 | 0x430 | lead: `(f32)` cast on sy in the 7/6 product | 2 | 89.6% | **MATCH** |
| 0x199120 | tu_00197AB0 | 0x220 | pin the second read after the first ("lui v0; lui v1" before the switch) | 5 | 98.5% | 98.5% (s, c, k = 0 in that order; c volatile; c two definitions), 96.3% (the stage volatile) |
| 0x1EB700 | StateConfig | 0x470 | pin the second read after the first ("the two luis ... F6 -> v1, F5 -> v0") | 4 | 98.6% | 98.2% (a = p->fC; b = p->f8 as locals; b through a two-definition address local; b volatile) |
| 0x23ADC0 | DistantView | 0x360 | `opt_serializeassignments on` ("store scheduling") | 2 | 69.5% | 69.5% |
| 0x3205E0 | saveload | 0x540 | `opt_serializeassignments on` (the four D_0047C0A4..B0 stores, luis paired) | 2 | 84.7% | 84.7% |
| 0x298590 | PartsSugo6 | 0x690 | `opt_serializeassignments on` (the four 5s stored with two lui registers) | 2 | 96.6% | 96.6% |
| 0x29A6F0 | PartsSugo6 | 0x140 | `opt_serializeassignments on` ("load / store scheduling ... key stores"; batch 138's sweep predates the pragma's entry in `tools/pragma_variants.py`, batch 139) | 4 | 39.7% | 39.7% (with and without opt_propagation off) |

Every "versions" count includes the parked version as the baseline in the same compile. The
pragma left all four functions at exactly the old bad count.

### Header lines for the real-build lane (study mode does not commit `nonmatching/`)

- `nonmatching/tu_00181470/func_00181470.c`: delete it when the fix file goes in (it is the fix).
- `nonmatching/tu_00197AB0/func_00199120.c`: "study 302 Part D (1 run, 4 forms of the 296 pin):
  stage read into s, then c, then k = 0, switch (s) - 98.5%; c volatile or with two definitions
  98.5%; the stage read volatile 96.3%. Ours still reads D_004E2DC4 first."
- `nonmatching/StateConfig/func_001EB700.c`: "study 302 Part D (1 run): the two values in locals,
  p->fC first and p->f8 pinned after it (plain, two-definition, volatile) - 98.2%, worse."
- `nonmatching/DistantView/func_0023ADC0.c`, `nonmatching/saveload/func_003205E0.c`,
  `nonmatching/PartsSugo6/func_00298590.c`, `nonmatching/PartsSugo6/func_0029A6F0.c`: "study 302
  Part D: `#pragma opt_serializeassignments on` around the function - no change (same bad count)."

### New idioms (one line each, symptom first)

- Confirmation, no new idiom: Part A's *[regs] / [order] `K * (v - c)` with both float constants
  built by lui, the original building c first* -> `K * ((f32)v - c)` matched a second function,
  func_00181470 (6.0f / 1.1666666f, 89.6% -> MATCH; its "two nops fewer" `[code]` class came from
  the same constant order). The header there listed "`(f32)` casts" as tried without naming
  where; the cast that works sits on the variable inside the product with the constant.

### Promotion (real-build lane)

`tools/dk.sh python3 tools/check_fixes.py --apply staging/fixes/tu_00181470__func_00181470.c`:
puts the head (the externs D_0058DBA8 / D_0058DDE4 / D_0058DE00 / D_0058DE04, T181_FL0, the
inlines t181_quad / t181_mark / t181_esc - all from the parked file) and the function into
`src/tu_00181470.c` in place of its `INCLUDE_ASM` line, drops the parked marker, deletes the fix
file and `nonmatching/tu_00181470/func_00181470.c`. No data of its own (the float constants are
lui / ori). Linkage: global as now; its only caller is the C func_001818A0 in the same unit, so
it is a static candidate for `tools/static_scan.py`. No header change. tu_00181470 is then all C
(2/2).

### For the next review

- The rule part is closed: 0 of 6 (the enum rule had no candidate), so by the item no rule is
  tried across files again. The named lead of a sibling (same drawing code, same miss in the
  header) matched at once again - leads of that kind are the cheap ones.
- The 7/6 Y-product with a lui-built constant is in more parked files: `nonmatching/MiniMap/
  func_00218550.c`, `nonmatching/tu_001AD1A0/func_001ADFD0.c`, `nonmatching/tu_001FEBA0/
  func_00202CA0.c`, `nonmatching/tu_002691D0/func_00276CA0.c` / `func_00277330.c` (not read for
  their miss; a one-run candidate each where the header names a constant order or a missing nop
  near the product). The asm func_0017DAE0 (tu_0017DAE0, 0x1BE0, an asm unit) holds the same
  marker quad (0x17DF80, z 0xFFFA): write its Y corners with the cast from the start.
- The fix file waits in `staging/fixes/` for the real-build lane.

### Scripts and scratch (not in `tools/`)

`scratch_b302/d/`: copies of the units and parked files, `inc/`; `mk_cast.py` (the lead's two
versions), `mk_fix181.py` + `fixmark.py` (write the fix file), `mk_v199.py`, `mk_vb700.py` (the
pin forms), `mk_ser.py` (the pragma versions). Nothing there is needed later.
