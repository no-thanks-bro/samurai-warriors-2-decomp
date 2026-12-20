# Batch 298 - study (harness-only): fresh functions from the asm, one a part

## Part A

### Summary

func_0015DF70 (tu_00151020, 0xA60, 661 insns; never tried, no twin at 0.40 or more) written
from the asm: **MATCH** as the fix file `staging/fixes/tu_00151020__func_0015DF70.c` in 12
compile runs (80.5% on the first template). No edit outside the function: the head of the fix
file (macros for three Mov / Act pad fields, a weapon-slot view, `D_0039BF68`, four inlines)
goes above it. Global (its only caller func_0015EE50 is asm). Functions tried 1, matched 1.

Check (study mode runs none; brief section 6):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00151020__func_0015DF70.c
MATCH        staging/fixes/tu_00151020__func_0015DF70.c  661/661  head +67
unit tu_00151020: 64/64 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x15DF70 | 0xA60 | 12 | dt as the parameter (`dt *= mv->f54`); the model pointer read before the action pointer; Act +4 / Mov pads as pad derefs, not cast views; a third frame-count inline that reads the motion set first; `o->pad290 + idx * 0x70`; one block-local float for the two f74 compares |

What the function is: the per-frame motion clock of a character, called from func_0015EE50
with the frame step (dt = step * Mov f54). The model blend timer (`Chara.f11C` + 0x210, the
`MdlSub` of study 269's `Mdl` view; both weapon models' with it) counts down and clears Mov bit
9C.5 at its end. While no blend runs (or bit 9C.5 is set): the action frame Mov f3C advances
against the action's last frame (`mot_last`: the attack record's f06 with flag 0x800000,
otherwise the animation header's count - 1, the three-table lookup of func_00157C70) and loops
(Act f1C bit 0x40: up to 4 loops in Mov +0x40, then the next action Act +0x04), ends (f118
0x3C with no next action: a queued action, else a random 0 / 1 / 2 by 50 / 25 / 25) or chains
to Act +0x04; the two weapon slots' own animations (WSlot +0x60 / +0x64, slot order from
`D_0039BF68[2]`) advance. Without a blend the overlay action Mov +0x70 (frame +0x74) advances
and chains, calling func_00156450 (model sync) and setting bit 9C.5. Last: a character on a
horse in action 0x58 takes its frame from the horse (actions 7 / 0x13). Mov +0x5C advances by
dt.

How it got there (runs): 1 - template, 80.5% [code] (`ACT_NEXT` as `((u16 *)a)[2]`: a + 4 kept
in s4); 2 - head order perm (24), a third-frame-count inline reading `ms` / `tab` first: 82.6%;
3 - Act +4 as a header field (scratch copy of types.h): 95.8% - so the cast was the [code]
miss; 4 - the third frame count with `ms`, `tab`, `a`, `t` in that order and the slot index
forms (o first in the addu): 97.1%; 5 - a cast view of Mov (`((MovV *)mv)->f74`): addiu x3,
worse; 6 - Mov fields as header fields: 98.2%, and `*(u16 *)&a->pad02[2]` for Act +4 equals the
header field; 7 - a 120-version perm of the head with `m = MDL(o)` as a separate statement:
MATCH with header fields (the f11C load before the f30 load); 8-10 - standalone forms for the
f74 compare (an `i2f` inline, cast views only in the compare, a view-pointer local: still
swapped or worse; regwhatif / `--keep` showed the codegen emits the f74 deref before the
conversion); 11 - one block-local `f32 fl` for both compares: MATCH with the live headers;
12 - `tools/check_fixes.py` on the fix file.

### Forms that worked (one line each, for `docs/guide/index.md`)

- `mov.s f20, f12` before a `mul.s f20, f20, fX` at the top: the float parameter is reused
  as the product (`dt *= mv->f54;`), not a new local `dt = k * mv->f54`.
- A field read via a cast struct view (`((V *)p)->f04`) keeps `p + 4` in an s-register across
  calls (`addiu s4, v1, 4`, the loads at 0(s4)): write it as a deref of the pad,
  `*(u16 *)&p->pad02[2]` - same code as a real field (the same for `((MovV *)mv)->f74`).
- `c.le.s` with the two floats swapped (f0 / f1) on `(f32)n <= *(f32 *)&mv->pad70[4]`: MWCC
  emits the pad deref before the conversion (a real field the other way); one block-local
  `f32 fl;` assigned `fl = n;` before each compare gives the original's numbering (two
  separate block locals leave one compare swapped).
- `lw t1, 0x110(s2)` before an `Atk` test with `lw t0, 8(t1)` in its delay slot, where two
  other copies of the same lookup load them inside the else block: an inline that reads the
  motion set and its table first (`ms = o->f110; tab = ms->f08; a = o->m.f30; t = a->f14;`).
- The original loads the test pointer (`lw a1, 0x11C(a0)`) before an unrelated pointer
  (`lw s4, 0x210(a0)`) in the entry block: read it into a local in its own statement before
  the other assignment (`m = MDL(o); a = o->m.f30; if (m) s = &m->s210;`).
- `addu v1, s2, v1` (base first) for a slot `o + idx * 0x70 + 0x290`: `(WSlot *)(o->pad290 +
  idx * 0x70)` or a struct with the slot array; `&WSL(o)[idx]` gives `addu v1, v1, s2`.
- A bitfield write through an inline with a constant 0 (`andi a0, zero, 1; sll a1, a0, 5`)
  after two stores: the stores in source order first, then the inline - the `lb` then reuses
  the stores' base register (`set_b9C_5(mv, 0)`, as `set_b9C_0`).

### Notes for the real-build lane (fix-file step)

- `tools/check_fixes.py --apply staging/fixes/tu_00151020__func_0015DF70.c`; no data range, no
  header edit, no parked file. The head stays above the function ("head +67").
- A later header step could name the pads in `include/types.h` (Mov +0x40 int, +0x5C f32, +0x70
  `Act *`, +0x74 f32; Act +0x04 u16) and drop the macros. Do not do it in passing: with real
  fields the two f74 compares and the cast-free forms change (the fix's `fl` form was checked
  only with the pads), and tu_001D5740.c (`*(f32 *)mv->pad5C`) and tu_0024C7F0.c (`T24C_F40`)
  read the same pads.

### What remains in the unit, next

tu_00151020: 6 untried after this one (func_0015AEF0 0x1350, func_0015C640 0x1930,
func_00159A80 0x1470, func_00154380 0x1290, func_00156EB0 0xD40, func_0015EE50 0xD20), 2
parked. func_0015EE50 is this function's only caller (and calls func_00156EB0); func_00156EB0
is Part B. The inlines of the fix file (`mot_last`, `act_queued_r`, the pad macros) are
candidates for both: func_00157C70's frame-count block is `mot_last` written out.

### For the next review

- Nothing blocked. The cap was exactly enough (12 runs). The biggest single step was finding
  that a cast struct view of a shared struct is not neutral in MWCC (address kept in a
  register, operand evaluated first): the pad-deref macros were neutral for the address but
  not for the evaluation order in a float compare. Worth one line in the guide's conventions
  next to "a local view of a shared struct".
- Tool calls used: about 50.

## Part B

### Summary

func_00156EB0 (tu_00151020, 0xD40, 846 insns; never tried, no twin at 0.40 or more) written
from the asm: **MATCH** as the fix file `staging/fixes/tu_00151020__func_00156EB0.c` in 8
variants runs (70.2% on the first draft; plus 3 regwhatif runs and 2 check_fixes runs). It needs
**one edit outside the function**: `func_00156350` must be global (see below). Its head reuses
Part A's `MV_LOOPS`, `MV_T5C`, `ACT_NEXT` and `set_b9C_5` word for word, so the two fix files go
into the unit together (Part A's four items are dropped as "dup"). Global (25 callers in the
unit, tu_0015FB70's func_0015FB70). Functions tried 1, matched 1.

Check (study mode runs none; brief section 6), the unit copy with `func_00156350` global:

```
tools/dk.sh python3 tools/check_fixes.py --unit-file scratch_b298b/ua/tu_00151020.c staging/fixes/tu_00151020__func_00156EB0.c staging/fixes/tu_00151020__func_0015DF70.c
MATCH        staging/fixes/tu_00151020__func_00156EB0.c  846/846  head +80
MATCH        staging/fixes/tu_00151020__func_0015DF70.c  661/661  dup -4 (MV_LOOPS, MV_T5C, ACT_NEXT, set_b9C_5), head +61
unit tu_00151020: 65/65 MATCH, data OK
fix files: 2   MATCH 2
```

Against the unit as it is (func_00156350 static): `diff 98.9% ... 11 bad` (unit 63/64 MATCH,
data OK) - so `check_fixes.py --apply` alone does not put it in.

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x156EB0 | 0xD40 | 8 | func_00156350 global; the two early returns as one condition with the record assigned inside; the animation index read into a block-local int first; one function-level loop counter declared first (the slot loops as a macro); inline / ternary wraps; `0.0001f < d`; `if (y > g)`; GameState cast view |

What the function is: the character's action setter (`func_00156EB0(o, id)`). With id below the
motion set's count, the record not empty (f02 != 0xFFFF) and, for a second-table record, the set's
second table loaded (`D_004C45D0[set].b6C_0`, MotionManager.c's MmRec s60.bC_0): the motion step of
the old action (func_00156350, not for 0x55 / 0x56), Mov f34 = old action, f30 = the new record;
speed f48 = f4C (old action flags 0x800 / not 0x40, not id 0x45); the jump actions 0x34 / 0x35
(f44 5, speed * 0.5) and 0x36 / 0x37 (7, * 0.75) with bit 9C.1 and a rumble on the player's pad
(func_0016BD30(o, pl[f14E].f42, 1, 0xFF, 0xF)); the hold / grab hooks (func_00156230 on a
0x8000000 change, func_00156190 for an attack record with 0x800 while held); f16C cleared; a
landing height from the new animation (Anm20 +0x14) against the ground block (GND f10); the
facing - toward the scratchpad vector for actions 1..4 (vu0Distance2XZ, vu0Micro30) or +pi / -pi/2
/ +pi/2 by flag (a rider, f155 == 1, then skips the model resync) - wrapped into Mov f58 / Chara
f50.y (bit 9C.0 = not kind 0x3C) and into the model's part angles 1 / 8 (MdlSrc f10); the four
weapon slots released (func_0016D940 on each used slot, func_00164CD0(o, v), bit 19D.0 = v) when
the action's 0x2000000 flag and bit 19D.0 disagree; func_00148F30(model, 0xE, 0x15) after an
action with 0x10; the blend timers of the model and both weapon models stopped (bit 9C.5
cleared); func_00156450 (model sync) when the action has f06 > 0, is not the old action's
follower with 0x80000, and the animation changed; Mov f3C = the attack record's f05 (flag
0x800000), f5C / f40 / f38 cleared, f54 = 1, bit 9C.4 = 9C.3, 9C.3 = 0, Mov +0x98 = 0xFFFF, 9C.6 =
1, bits 19F.0 / 19F.6 cleared by flag; func_00150D00, func_001693A0, func_00156AF0.

How it got there (runs): 1 - draft, 70.2% [flow]; 2 - the three static helpers global in a unit
copy: 70.7%, id in s5 (only func_00156350 matters, checked at the end); 3 - template of 96
(lookup operand order, three early-return forms, three wrap forms, two k forms): 75.2%, length
equal; 4 - six early-return forms: `n <= id || (e = ...)->f02 == 0xFFFF` 75.9%; 5 - 120
declaration orders: nothing (75.8 / 75.9); regwhatif: no single move; 6 - the index into a
block-local int in the two D_004C45E8 arms: 82.3%, regwhatif "number r57 (x, the second
mot_anm's local) after r65 (the first slot loop's counter), before r73"; 7 - x passed to a k
inline as a parameter: nothing; 8 - one function-level counter declared first, the slot loops as
a macro: MATCH.

### Forms that worked (one line each, for `docs/guide/index.md`)

- A caller keeps values in t-registers across `jal` to a same-unit callee that
  `tools/static_scan.py` made static while its only caller was asm; the original keeps them in
  s-registers → the callee must be global (the reverse of "a static callee keeps registers").
- The second test of an early return as `bne; nop; b epilogue+4; ld ra` with a record pointer
  computed between the two tests → one condition with the assignment inside it:
  `if (n <= id || (e = &ms->f08[id])->f02 == 0xFFFF) return;` (the bound on the left gives its
  load the higher register; two ifs merge into one `beq`).
- `lhu idx` before the `lbu` of the table selector in `&D_X[set].tab[idx]` (ours: base first) →
  the index into a block-local `int n = e->f02;` in that arm first (`idx + base` gives the same
  code as `&base[idx]`).
- regwhatif "number X (an inline's local) after r (the loop counter of a later inline)" → make
  that counter one function-level local declared first and the loop a macro over it (the counter's
  number moves before X; passing X to a later inline did nothing).
- `addu v1, s2, v0` (object first), `lb 0x2DC(v1)` and `addiu a0, v1, 0x290` in the `jal`'s delay
  slot → the slot pointer `(WSlot *)(o->pad290 + i * 0x70)` written in the test and in the argument,
  no local (a local puts the `addiu` before the test).
- An if / else-if angle wrap in one arm of an if / else whose `+= 2 pi` arm falls into a separate
  `b join; lw ...` block → the wrap as an inline returning the value (`ang = wrap(x)`); the ternary
  wrap gives `b +1` after the `2 pi + x` arm (add.s f1, f0, f1).
- `c.lt.s const, d; bc1f` → `0.0001f < d`; `c.le.s y, g; bc1t <y store>` with the g store falling
  through → `if (y > g) f = g; else f = y;`.
- `lbu a1, 0x4382(v0)` (the member offset kept in the load) → `((GameState *)&D_004DEAB0)->pl[k].f42`
  (the direct member folds 0x4382 into %lo).

### Notes for the real-build lane (fix-file step)

1. In `src/tu_00151020.c` drop `static` from `func_00156350`'s definition (line 1568:
   `void func_00156350(Chara *o, Vec *out) {`) and add to the unit's head comment that it must
   stay global (func_00156EB0 needs it; `tools/static_scan.py` will list it as a static candidate
   again - do not apply that line). func_00156190 / func_00156230 can stay static.
2. `tools/dk.sh python3 tools/check_fixes.py --apply staging/fixes/tu_00151020__func_00156EB0.c
   staging/fixes/tu_00151020__func_0015DF70.c` (both: Part A's head finds its four shared items in
   this file's head). No data range, no parked file, no header edit.
3. Later header step (not in passing): Mov +0x98 (u16, 0xFFFF) joins Part A's list of Mov pads;
   Anm20 +0x14 (f32); `MotRec` is a fourth local view of MotionManager.c's `D_004C45D0` records
   (MmRec, T165Set in tu_001652F0.c, T1F6Mm in tu_001F6F20.c); `func_0016D940` has a fourth
   prototype (`WSlot *`; Weapon.c `Wp *`).

### What remains in the unit, next

tu_00151020: 5 untried after Parts A and B (func_0015AEF0 0x1350, func_0015C640 0x1930,
func_00159A80 0x1470, func_00154380 0x1290, func_0015EE50 0xD20), 2 parked. func_0015EE50 calls
both new functions and func_00156EB0's inlines (`mot_anm`, the Mov pad macros, `turn_to`) are
ready for it.

### For the next review

- Nothing blocked. One edit outside the function (a `static` removed); written into the fix
  file's header and above. A general lesson: the static scan can make a callee static whose
  only caller is still asm, and that later costs the caller its match - worth a line in the
  guide next to "Static callee keeps registers" (check the callee's linkage when an asm caller
  becomes C and its values sit in t-registers where the original has s-registers).
- Tool calls used: about 55.

## Part C

### Summary

func_002F9D10 (tu_002F9D10, 0xEB0, 940 insns; never tried; twin func_0034D1E0 in tu_0034D1E0.c,
similarity 0.60) written from the asm: **MATCH** as the fix file
`staging/fixes/tu_002F9D10__func_002F9D10.c` at the **first compile** (one 32-version template).
It needs **one edit outside the function**: the unit's `config/units.csv` row gets the `.rodata`
range of the switch's jump table (below). Global (StateConfig.c, StateTreasures.c, PartsSugo6.c,
tu_0034D1E0.c call it). Functions tried 1, matched 1.

Check (study mode runs none; brief section 6), against the live `src/` and `include/`:

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_002F9D10__func_002F9D10.c
MATCH        staging/fixes/tu_002F9D10__func_002F9D10.c  940/940  head +45
unit tu_002F9D10: 30/30 MATCH, data OK; new data items: .rodata +1 (the unit's config/units.csv row may need a data range: tools/rodata_range.py tu_002F9D10)
fix files: 1   MATCH 1
```

`mwcc_try.py --data` on the checked copy (`--keep`): `data OK @181 .rodata size 0x74 @ 0x38f960`
(the 29 words of jtbl_0038F960 equal), no `LABELS:` line, no warning.

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2F9D10 | 0xEB0 | 1 | the twin's form: the all-zero records as one `from` command, every other record at + to; the cursor records through a TbfBlink-layout view; the cases in block order |

What the function is: the UI set-up of step k (k < 29, a jump table; 1-4, 7, 12 do nothing).
First the frame counter (W +0xAC4) = 0 and a[1] = all zero, alphas 0x80 / 0x80, length 0x28. Then
per k: the interpolators of the work block's windows (a[0], a[2], a[3], a[4..7], a[13], a[14],
a[16..18], the per-pad pl[] / plk[], c[]), the two cursor blinks D_005E7B1C / D_005E7B34
(func_0030C160 reset, func_0030C190 start with 1.0f, 0, 0x40 / 0x20, 0, 1; or alpha = lo with
dir / hold set), func_002CDBF0(8 / 10) (k 5 / 6), frame = 10000000 (k 17).

How it got there: `tools/case_stores.py 0x2F9D10 --rec W.a=0x8A0,0x14,19 --rec
W.cur=0xA1C,0x18,2 --rec W.pl=0xA4C,0x14,2 --rec W.plk=0xA74,0x14,2 --rec W.c=0xA9C,0x14,2
--member W.frame=0xAC4 --draft` gave every record's values (its `?a3` / `?t0` are the entry's
0x80 / 0x28, which the tool does not carry through the `jr`); written with the twin's
`t34d_at` / `t34d_to` / `t34d_from` as `t2f9_*`; a template with five parts (the entry record,
case 20's record, the a[0] blocks, c[1] of cases 14 / 15, c[1] of case 16; `from` or at + to
each): 32 versions, one MATCH (from / atto / from / atto / atto), the rest 94.7-99.6% `[order]`.

### Forms that worked (one line each, for `docs/guide/index.md`)

- A store blast of interpolator records: an all-zero record (both rects zero) is one `from`
  command (cur, tgt, time, a0, a1, len), a record with any nonzero coordinate at + to - even
  when its target rect is zero too (case 20's a[1], alphas 0x80 / 0; c[1] of cases 14-16); the
  32-version choice per record found it at once (the twin func_0034D1E0 uses the same split).
- A record a blink function (tu_0030BFF0.c TbfBlink) works on while the unit's struct has `s16`
  at +4 / +6 (the original: `lbu +6; sb +4`): a cast view of the global's address,
  `((T2F9Bk *)&D_005E7100.cur[i])->a = ...->lo` - with a `%lo`-folded global the view costs
  nothing (unlike a pointer kept in a register, Part A).

### Notes for the real-build lane (fix-file step)

1. `config/units.csv`: `tu_002F9D10,c,0x2F9D10-0x300360,0x38F960-0x38F9E0,,` (the rodata column
   = jtbl_0038F960, 0x74 bytes + padding to 0x38F9E0; `tools/rodata_range.py tu_002F9D10 --also
   func_002F9D10` prints exactly this range, the item `ok`, used only by this function). The
   other items of the unit's file-map `.rodata` row (D_0038F940 / 947 / 94E, D_0038F9E0 ..,
   D_0038FA20) stay extern. A file with a data range from C is promoted alone (brief section 5).
2. Configure, then `tools/dk.sh python3 tools/check_fixes.py --apply
   staging/fixes/tu_002F9D10__func_002F9D10.c`. The head (T2F9Bk, T2F9_BK, the three inlines)
   lands above the function; no name clashes with the unit or its parked func_002FF940.c.
3. Comments: the unit's head comment ("asm: 2F9D10, 2FF940") and `include/tu_002F9D10.h` line 13
   (`/* asm */` after func_002F9D10's prototype) are stale after the fix.
4. Later header step (not in passing): the unit's `T2F9Cur` is a TbfBlink (tu_0030BFF0.c: f32
   t; u8 a, hi, lo; int dir; int hold); its `s16 f4 / f6` fields are used nowhere by name, so the
   struct could take TbfBlink's layout and the view go.

### What remains in the unit, next

tu_002F9D10 after the fix: 30 of 31 C; only func_002FF940 (parked, 83.1%, nonmatching/) is left.

### For the next review

- Nothing blocked. The cheapest fresh function so far: a store-blast switch with a matched twin
  of the same shape goes through `case_stores.py --draft` + the twin's inlines + one template
  of the from / at + to choice per record, matched at the first compile. Worth a queue line:
  other untried store-blast set-ups with a twin of 0.5+ (`tools/next.py --state untried`, the
  switch functions whose twin is a `*_at` / `*_to` user).
- `case_stores.py` does not carry the entry block's constants (a3 = 0x80, t0 = 0x28) into the
  jump-table targets (`?a3` / `?t0`); m2c's draft has the values. A small tool fix for the
  real-build lane: treat every jump-table target as a successor of the block with the `jr`.
- Tool calls used: about 27.

## Part D

### Summary

func_0018B1B0 (sc_ctrl, 0x8E0, 565 insns; never tried; no twin at 0.40+) written fresh from
the asm: **not matched, best 92.8%** (64 bad, ours 567 insns) after the run cap - parked as
`staging/improved/sc_ctrl__func_0018B1B0.c` (a variants file against the live `src/sc_ctrl.c`,
the lead in its header). Its static callees func_0018AE30 / func_0018AAF0 / func_0018ADD0 (C
since batch 285) were enough: their register use made the `a0` / `v0` kept across the calls
come out by themselves. Functions tried 1, matched 0, parked 1. Nothing in the build changed.

Check (study mode runs none; brief section 6), against the live `src/` and `include/`:

```
tools/check_parked.sh --unit sc_ctrl staging/improved/sc_ctrl__func_0018B1B0.c
OK     92.8%  staging/improved/sc_ctrl__func_0018B1B0.c  [variants vs src/sc_ctrl.c]  header 92.8%
```

| address | size | runs | result |
| --- | --- | --- | --- |
| 0x18B1B0 | 0x8E0 | 11 (+ the pragma sweep) | 92.8% parked: [regs] / [order] of the float constants in the draw block |

What it is: the per-frame update of the current record e of D_004C7970 (16 ScEnt): every point
pt[0..n) becomes a blinking marker in a free quad of each mini map's packet buffer (MiniMap.c
MnBuf.fA630[8]; RGBAQ 0xDDDDDD with alpha 84 * |2t - 1|, t from the vsync counter % 90; two
XYZ2 words at +- 7.5 around the map's screen point; with map bit 0 only within 50 / zoom of the
player); every unit f50[0..m) moves its map entry ent[k] (x, y, side), or clears it (func_0018AAF0's
sc_map_clr on both maps) when the unit is gone. The record is switched (func_0018AE30 /
func_0018ADD0) when e->f3 is set or after 120 frames.

### Parked: residual and lead

- (1) Both copies of the draw block: 7.5f / 1.1666666f take the other GPRs (original 7.5f's lui
  in v1 after the abs.s, 1.1666666f's ori in a0; ours 7.5f in a0, built before the 0x3F95 lui):
  the block schedules differently with one nop more per copy (the 2 extra insns; the nop at the
  j-loop end of loop 1 follows from them). Lead: idioms.md 4552-4558 ("Hoisted float constants
  are numbered in evaluation order"): sy is forward-substituted, so `sy - 7.5f` needs more
  registers than 1.1666666f and its 7.5f is numbered first; make sy (and sx) real variables
  (assigned twice: `sy = 0.0f; sy = sy + map->f254 - py * map->f244;`) so the tie puts
  1.1666666f first. Not tried: run cap.
- (2) Loop-2 preheader: the original loads y (`lwc1 f0, 0xA8(sp)`) before map's
  `addiu a1, %lo(D_0058DBA0)`, ours after (one pair). Lead: a `//%%perm` of the loop-2 head
  after (1).
- The pragma sweep (`tools/pragma_variants.py --set all`, 57 settings): nothing above 92.8%.

### Forms that worked (one line each, for `docs/guide/index.md`)

- *A materialised `sltiu; xori 1; beqz` (`x >= K` as a value) as the second operand of `||`;
  ours folds it into the branch (plain) or adds `andi 0xFF` (`(u8)` cast)* ->
  `e->f3 || (++d->f1728 >= 120 ? 1 : 0)`.
- *One test written in both arms of an if inside a loop: the original hoists two separate loads
  of the flag word (two `lw D_004E2F70` in the preheader), ours one CSE'd load* -> read it as the
  member `D_004DEAB0.f44C0` in both arms (the array form `D_004E2F70[0]` is merged; mixed
  forms 73%); the stores in the loop go through the map view, so the member loads still hoist.
- *`&map->ent[k]` (map a pointer IV, k invariant): ours strength-reduces it into a second IV
  (`addiu t1, 0x290`) shared by both arms, the original adds `map + k * 0x1C` in each arm* ->
  the byte-offset cast `(ScMapEnt *)((u8 *)map + k * 0x1C + 0x160)`.
- *A pointer IV passed to a call (pt) that the original keeps in s0 below the inner loop's map /
  j* -> declare map and j at the function head; as block-locals of the loop body (after pt) they
  were numbered after pt (pt s2, map s1, j s0).
- *An `andi 0xFF` hoisted into a t register for a byte stored as a word (`sw s1, 0x18`)* -> the
  local u32 (`u32 side = u->f79;`), not u8 passed to a u32 parameter.
- *The struct base in an s-register from the prologue (`lui s5; addiu s5`; first load
  `lw a0, 0x1724(s5)`), ours folds the first load into `%lo` and reloads* -> the cast view
  `(ScEnts *)&D_004C7970` (idioms.md 1744, again).
- *`dy * dy + dx * dx` order (`mula` of the first-loaded difference)*: write `dx` first and
  `dx * dx + dy * dy` (the original loads f264 / dy first: MWCC evaluates the right product
  first).

### Notes for the real-build lane

- Put `staging/improved/sc_ctrl__func_0018B1B0.c` as `nonmatching/sc_ctrl/func_0018B1B0.c` (it is
  a variants file against `src/sc_ctrl.c`; its head - ScQuad / ScMapBufQ / ScMapV views,
  sc_fabs, sc_spr, sc_markA / sc_markB - is not in the unit) and add the parked marker above the
  `INCLUDE_ASM` line. No header changes; it uses `D_004DEAB0.f44C0` (types.h since batch 285),
  sc_unit_ok and sc_map_clr of the unit. Linkage when it matches: global (func_001832F0 calls it).
- Later header step (not in passing): ScMap could take MiniMap.c MnMap's fields (f240..f264,
  f283) in place of its pad, and ScMapBuf the fA630 quads; then the ScMapV / ScMapBufQ views go.

### What remains in the unit

sc_ctrl keeps 7 asm functions, all parked: func_00183A20, func_00183F40, func_00188660,
func_00188A20, func_001894D0, func_001898D0 (nonmatching/sc_ctrl/) and func_0018B1B0 (this one).

### Scripts and scratch (not in `tools/`)

`scratch_b298/d/`: `t_b1b0.c`, `t2.c`, `t3.c` (gen_variants templates; t3 is the last), `v1`-`v6.c`
(the sweeps, joined with `tools/join_variants.sh` where the pt forms had to be tied), `diff*.txt`
and `rw*.txt` (the diffs and `tools/regwhatif.py` reports), `vp.c` (the pragma sweep),
`edit*.py` (template rewrites), `sc_ctrl_live.c` + `inc/` (the copies compiled against).

### For the next review

- Over the item's run cap by one (10): 11 `mwcc_try.py` runs (6 sweeps of 1-64 versions, 5
  single-version diffs) and the pragma sweep; the score went 64.7 -> 65.4 -> 73.4 -> 79.2 ->
  92.8%. Each jump came from reading the diff (not from regwhatif, whose verdict was "the
  interference graph differs" while code-level differences were left).
- The constant-numbering lead (1) is a known idiom and cheap: one 4-8-version sweep on the parked
  file should say whether it closes the function (the rest is one scheduling pair).
- Tool calls used: about 60.
