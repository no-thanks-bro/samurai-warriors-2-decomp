# Batch 304 - harness-only study: fresh functions from the asm

## Part A

### Summary

func_001B75D0 (tu_001B5390, 0x16E0, 1464 insns; never tried) written from the asm: **MATCH at the
second compile run**. Fix file: `staging/fixes/tu_001B5390__func_001B75D0.c`.

Check (against the live `src/tu_001B5390.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001B5390__func_001B75D0.c
MATCH        staging/fixes/tu_001B5390__func_001B75D0.c  1464/1464  head +14, desc +1 line
unit tu_001B5390: 42/42 MATCH, data OK
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x1B75D0 | 0x16E0 | 2 | the unit's func_001B97C0 (glyph strip, colours, UVs, `else return;`) + func_001B70C0 (the corner through VU0, `t1b5_scr`); `(f32)(1.1666666f * q.y)`; in state 7 c->x read into an int first |

What the function is: the font callback of the text in the windows of slots 0 / 1 (func_001B8CB0
sets it). `c->f00` is the address of the slot number (`&i` in func_001B8CB0), the entry
`W.e[*(int *)c->f00]`. States 2 and 4..6 draw the glyph plainly, 7 squeezes it to its bottom edge
(top y + h * (1 - time), height h * time), any other state draws nothing.

How it got there: the card's twin (func_001BDA90, similarity 0.27) was not used; the models were
the unit's two other font callbacks, found by the shared D_0039C3C8 / D_0047C0A0 and the callees
func_00105C70 / func_00105D10. Run 1 (4 versions): 96.0% `[code]` with the macro form, 23.9% with
the inline form. Run 2 (20 versions): both casts + `x = c->x;` before y = MATCH (four equal
spellings of the y expression; the fix file has the plainest).

Edits outside the function: none in `config/`, no data of its own, no prototype change. Linkage:
only func_001B8CB0 in this unit takes its address (`tools/refs.py`) - a static candidate, not
tested; the unit's other callbacks are global. After it is applied, `/* font callback (asm) */`
at its prototype above func_001B8CB0 is stale (`tools/tidy_comments.py`).

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[code]` / `[regs]`: `mul.s fd, const, y` with the constant first, and in `0.5f * (k * y)` the
  first product finished before 0.5f is loaded: a cast on the inner product, `(f32)(1.1666666f *
  q.y)` - also where the product is the whole right side. Without it the operands come out
  swapped (`y * k`; writing `y * k` gives the same swapped form).
- `[calls]` vu0FTOI4Vector called instead of inlined: one inline level too many (an inline around
  an inline that calls the vu0.h inlines); make the outer one a macro with block-local variables.
- `[code]` an int load in the delay slot of a u32 -> f32 conversion's `bltz`, its `cvt.s.w` after
  the conversion: the value is read into an int local before the statement with the conversion
  (`x = c->x; y = c->y + (int)((f32)(u32)c->h * ..); pos.x = (f32)x;`).

### Remaining in the unit

func_001BBBA0 and func_001BF3A0 are still `INCLUDE_ASM` in `src/tu_001B5390.c`.

### For the next review

- `tools/card.py` named only func_001BDA90; the real models were same-unit functions that share
  both callees and the callback role. Batch 293's planned "same unit" line should also catch a
  function with only two callees when both are shared (its rule is three or more).

## Part B

### Summary

func_001769A0 (MotionManager, 0xD00, 829 insns; never tried) written from the asm: **MATCH at the
fourth round of variants**. Fix file: `staging/fixes/MotionManager__func_001769A0.c`.

Check (against the live `src/MotionManager.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/MotionManager__func_001769A0.c
MATCH        staging/fixes/MotionManager__func_001769A0.c  829/829  head +38, desc +1 line
unit MotionManager: 43/43 MATCH, data OK
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x1769A0 | 0xD00 | 4 rounds (32, 2, 24, 7 versions) | MiniMap.c's pad test (mn_pb / mn_pok), int / u32 locals for the pad values, the button loop with its own counter and its table pointer declared in the body |

What the function is: the pad input of player k -> the movement of his character. The left stick
or the direction buttons, turned by the current camera's heading, and the buttons through the
player's button table (GameState + 0x2E1C) go to func_00150660; the pressed direction buttons set
0x800 .. 0x4000 of f13C; the characters 0x89 + 3 * k + i copy or clear f1D0 / f13C.

How it got there: round 1 93.5% (the three stack objects in reverse order), round 2 95.9%,
round 3 99.3% (u32 button words, own counter), round 4 MATCH. The twin func_0021CC70 gave the
pad test only; its macro (float arguments first) has no counterpart here.

Edits outside the function: none (no data, no linkage, no prototype change; it stays global,
StateBattle.c and the asm func_0025F040 call it). The camera is read through a cast
(`MMP_CAM(0x1C0)`) because struct MmCam is defined below the function; after the apply the struct
could move up and the macro go (not tested). `/* asm */` at its prototype in
`include/MotionManager.h` is stale then.

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[code]` `daddiu v0, zero, 0x80` for the default of a pad stick read, **without** the
  rebuildconditionals pragma: a u8 inline that returns early (`if (!ok(n)) return 0x80; return
  ..;`), or its if / else into a u8 local, over the two-level pad test (mmp_on / mmp_ok), its
  result kept in an `int` local. The pragma on or off gives the same code here.
- `[code]` an extra `andi rX, 0xFF` at each use of a u8 inline's result: the result is kept in a
  u8 local; make it int (64.6% -> 93.5%; the pad index the same, 89.8%).
- `[order]` `andi v0, 0xFFFF` of a u16 inline's result right after the call's code (in the delay
  slot of the next inline's first branch), ours both masks at the end: a u32 / int local, not u16.
- `[order]` / `[regs]` a loop preheader with the hoisted constant 1 (`addiu a0, zero, 1`) before
  the table address, ours after it: declare the table pointer inside the loop body (`u8 *it =
  T->it[k]; int b = it[j];`) - MWCC hoists it itself, after j = 0. Set in the for-init 99.3%,
  before the loop 99.4%, no pointer at all 98.1%.
- `[regs]` two loops in one function, the first one's counter in a register too low: give each
  loop its own counter (97.7% -> 99.3%).

### For the next review

- func_0034CC10 (tu_0034B300, parked at 97.6% on the same `daddiu 0x80` select, and on the a0 / a1
  numbering of padn_ok's pointer): its attempts all use types.h's padn_ok. The two-level pad test
  of this function has no such pointer and gives `daddiu` without the pragma - one run with
  these inlines is worth it (a lead, not tested). PartsSugo6 func_00299650 has the same select.

## Part C

### Summary

func_00178CC0 (MotionManager, 0xC30, 780 insns; never tried) written from the asm: **MATCH at the
third round of variants**. Fix file: `staging/fixes/MotionManager__func_00178CC0.c`.

Check (against the live `src/MotionManager.c` and `include/`, together with Part B's fix file):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/MotionManager__func_00178CC0.c staging/fixes/MotionManager__func_001769A0.c
MATCH        staging/fixes/MotionManager__func_00178CC0.c  780/780  head +54, desc +2 lines
MATCH        staging/fixes/MotionManager__func_001769A0.c  829/829  head +38, desc +1 line
unit MotionManager: 44/44 MATCH, data OK
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x178CC0 | 0xC30 | 3 rounds (4, 96, 20 versions) | ItemModel.c's shadow (func_002558C0) and fog packet, a camera block pointer, the declaration order |

What the function is: the draw of the characters in the current camera's list. First loop: fog
value (f186), the flags b198_3 / b19F_2 by distance, the round shadow; second loop: the model
set-up when resource or frame changes, then func_00168AD0; the kind 0x3C ones with b198_3 are
collected in D_00484310 for func_001798F0. Then the items and the effect objects.

How it got there: round 1 89.2%, round 2 97.8%, round 3 MATCH (`tools/regwhatif.py` named the
swap of the list pointer and its walking copy). The named twin func_00205150 has the same shadow
code; the first draft took ItemModel.c's func_002558C0, which has it without the twin's macro.

Edits outside the function: its head includes `tu_00204B00.h` for func_00205150 (at the apply
the line belongs to the top of the unit). No data, linkage or `config/` change; it stays global
(StateBattle.c calls it). At the apply:
- `/* asm */` at its prototype in `include/MotionManager.h` is stale;
- the unit's own prototypes of func_00150080 / func_00168AD0 (below the function) become
  duplicates of the fix file's head;
- `struct Chara` could name 0xE0 (f32, the shadow's height), 0x100 (QVec, the ground normal) and
  bit 5 of 0x198; the fix file reaches them with casts (not tested as members).

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[code]` `addiu v0, zero, -0x3D; addu v0, a0, v0; sltiu`, ours `addiu v0, a0, -0x3D`: the
  constant added as unsigned, `(u32)(x + -0x3Du) > 2`; the plain `(u32)(x - 0x3D)` gives the
  folded form (this function has both, one per loop).
- `[code]` `c.le.s lim, z; bc1t`, ours `c.lt.s z, lim; bc1f`: `if (!(lim <= z))`, not `z < lim`.
- `[regs]` the two argument addresses of one call taken in the other order (`addiu a1` before the
  `jal`, `addiu a0` in its delay slot): the second argument in a block-local pointer set before
  the call. One block pointer for the shared base instead changes the code (98.2%).
- `[regs]` vu0ApplyMatrix with the matrix from a global pointer (cam in v1, the target in a0;
  ours a0 / v1): the global read into a block-local pointer first (ItemModel.c's note, confirmed).
- `[order]` / `[regs]` a loop whose counter is used again in a later loop: here one shared counter
  (a second counter for the first loop: 97.8% -> 93.6%) - the opposite of Part B's function.

### For the next review

- `tools/card.py`'s m2c draft failed for this function: "K&R-style function header is not
  supported: void func_0017A530(v)" (the context comes from the unit's source) - every function
  of MotionManager still in asm loses its draft.
- Still `INCLUDE_ASM` in the unit once Parts B and C are applied: func_001718D0, func_00172DD0
  (parked), func_00173380, func_00174150, func_00174ED0, func_00177CB0 (parked).

## Part D

### Summary

func_00265BD0 (tu_00260250, 0x1780, 1504 insns; never tried) written from the asm: **MATCH at the
fourth round of variants**. Fix file: `staging/fixes/tu_00260250__func_00265BD0.c`.

Check (against the live `src/tu_00260250.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00260250__func_00265BD0.c
MATCH        staging/fixes/tu_00260250__func_00265BD0.c  1504/1504  head +17, desc +2 lines
unit tu_00260250: 13/13 MATCH, data OK
fix files: 1   MATCH 1
```

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x265BD0 | 0x1780 | 4 rounds (4, 48, 60, 30 versions) | func_002645E0's start and order, func_00260E80's sprite set-up (T260_X / T260_Y / T260_SY), the screen y written out at every use, the last row's y in a local |

What the function is: the set-up of player k's part of the HUD frame when it shows sprites at
fixed places (func_002645E0 only clears them): 24 sprites and three strips, their texture header,
colour, UV corners and position (player 0 at y 0, player 1 at y 0xC0), 12 of them hidden again right
after; then two blend-mode packets at 0xC20 / 0xBB0 and the item row (func_00260E80).

How it got there: the models were the unit's own func_002645E0 (named by the card's "same unit"
line) and func_00260E80 (its callee); the named twin func_0028DA20 (0.37) was not opened. Round 1
98.7% (y written out) / 52.5% (y in one local), round 2 99.4% (i declared before s), round 3 no
gain (the last loop's y in a local as a whole, the for-init forms), round 4 MATCH.

Edits outside the function: none (no data, no linkage, no prototype change; it stays global,
func_00204350 of tu_001FEBA0 calls it). At the apply `/* tu_00260250 (asm) */` at its prototype in
`src/tu_001FEBA0.c` is stale. The fix file reaches T260Part's padBB0 / padC20 through a cast to
its T260Reg; they could become members (not tested).

### Forms that worked (one line each, for `docs/guide/index.md`)

- `[code]` 52% with `sll` / `addiu` / `lq` / `sq` missing in a run of sprites that share a row: the
  original keeps the GS y (`sy * 16 - 0xE00`) of each row in a saved register, ours the screen y:
  write `T260_SY(y + 0x86)` out at every use, no `sy` local (52.5% -> 98.7%).
- `[code]` / `[order]` a loop preheader where a hoisted `(y + K) * 640 / 480 ..` starts with the sum
  in a0 (the original v1) and lacks one `nop` before `mfhi`: only the sum in a local, `ty = y + K;`,
  used in the loop **and** after it (before the loop, in the for-init or in the body: all MATCH);
  used in the loop only 97.5%; the whole product in a local 99.4%.
- `[regs]` a loop counter and its block pointer swapped (s1 / s2): the counter declared before the
  pointer (`int i;` above `T260Strip *s;`; 98.7% -> 99.4%).

### Remaining in the unit

Still `INCLUDE_ASM` once this is applied: func_00262770, func_00264A70, func_00267350 (parked).
func_00262770 is set up by the same caller (func_00204350); T260_SPR and the two y rules above are
the first thing to try there (a lead, its asm was not read).

### For the next review

- `docs/queue.md`: this was the item's last part. The fix file waits in `staging/fixes/` for the
  next apply part of the real-build lane.
