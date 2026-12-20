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
