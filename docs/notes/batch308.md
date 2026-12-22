# Batch 308 - harness-only study: fresh functions from the asm

## Part A

### Summary

func_00173380 (MotionManager, 0x890, 547 insns; never tried) written from the asm: **MATCH at the
third round of variants**. Fix file: `staging/fixes/MotionManager__func_00173380.c`.

Check (against the live `src/MotionManager.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/MotionManager__func_00173380.c
MATCH        staging/fixes/MotionManager__func_00173380.c  547/547  head +71, desc +1 line
unit MotionManager: 45/45 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x173380 | 0x890 | 3 rounds (16, 30, 96 versions) + 1 clean-up run | int second argument of func_0016A1A0 / func_0016A420, the rider select reading the link twice, the 0x40-byte MmHit |

What the function is: the hits of the 64 effect objects (shots, pool D_004BD2F0) on the characters
near them, and of a player's shot on the stage; a player's lit weapon strikes a shot back.

How it got there: the item's models (func_001769A0, func_00178CC0) gave nothing for this one - it
has no pad, camera or packet code. The useful ones were the unit's func_00173C10 (the grid search),
its parked sibling `nonmatching/MotionManager/func_00172DD0.c` (the stack order, the callee chain),
tu_00300360.c's func_003065E0 / func_00306D20 and tu_00151020.c's func_00158600 (the restart of an
effect object). Round 1 91.6%, round 2 96.3%, round 3 MATCH.

Edits outside the function: the fix file's two `#include` lines (effect.h, tu_002E9440.h) go to
the top of the unit. No data, linkage or header prototype change. Its only caller is the asm
func_00177CB0 of the same unit (`tools/refs.py`).

Prototypes that disagree with the definition (all local to the fix file):
- func_0016A1A0 / func_0016A420: `u8 v` in tu_00167600.c (the definition), int here. With u8 the
  caller masks i (`andi`), the original does not (90.9% -> 91.6%);
- func_001B4BD0: void in Bullet.c, int here and in tu_00300360.c (the result is tested);
- func_001B3A30 / func_001B4B40 / func_001B3410 take the fix file's MmShot (Bullet.c's Bullet,
  MotionManager.h's Eff: three views of one 0xC0 object; a merge was not tested).

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[flow]` `beqz s1, else; nop; b join; nop` after loading the rider link into s1, ours one
  `bnez s1, join`: read the link twice, `if (o && o->f118 == 0x3C && o->m.fAC) p = o->m.fAC;
  else p = o;` (CSE leaves one load). `(p = o->m.fAC) != NULL` with an empty arm or `p = p;` in it
  gives the `bnez`. An inline with two returns also gives the branch.
- `[regs]` the two selected pointers p / q swapped (s0 / s1) with that form: declare p before q
  (q before p: 38 differences), or make the second select a ternary / an inline (then any order).
- `[regs]` two values kept over the first calls of an inline swapped (the owner `lw s0`, the record
  `addiu s1`): the order of the inline's parameters - the owner before the record; or two block
  locals in that order before the call.
- `[code]` an `andi rX, 0xFF` before a call that the original lacks while the callee's definition
  takes a u8: the caller saw an int prototype.

### For the next review

- `nonmatching/MotionManager/func_00172DD0.c` (74.4%): its difference (3), the rider select
  (`b join` after `beqz s0`, ours one `bnez`), is the first form above. A lead, not tested; its
  main differences (the hoisted loop start, the registers) are others.
- Parts B and C name the same two models; whether they fit those functions was not checked.
