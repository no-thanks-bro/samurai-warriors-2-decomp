# Batch 117 (real build): promotion of tu_001D5740, tu_00300360 0x30AFA0, tu_002BBF00 0x2C04C0

Queue item 117. Three parts: (1) promote batch 116's `staging/tu_001D5740.c`, (2) one more try at
the parked tu_00300360 0x30AFA0, (3) tu_002BBF00 0x2C04C0 (0x10B0) as a template.

## Summary

- **tu_001D5740 promoted**: new unit `src/tu_001D5740.c` (file map 0x1D5740-0x1D8470, `.rodata`
  0x378640-0x378680), **17 / 20 functions in C** (0x1550 bytes), 2 parked files moved to
  `nonmatching/tu_001D5740/`, 0x1D5B60 stays asm. The unit's shared declarations are unified
  (below). Progress 28.390% -> **28.636%** (1846 functions, 71 C units), sha1 OK.
- **0x30AFA0**: 3 runs (56 forms), still parked at 97.0%; the header of
  `nonmatching/tu_00300360/func_0030AFA0.c` has the new reading. `src/tu_00300360.c` unchanged.
- **0x2C04C0**: 12 runs (the cap), 83.8% -> **98.9%**, parked as
  `nonmatching/tu_002BBF00/func_002C04C0.c` with two forms, each one difference short.

## Per-function table

| Function | Size | Result | Runs |
|---|---|---|---|
| tu_001D5740 (17 functions) | 0x1550 | promoted, all MATCH in the build | - |
| func_001D5740 | 0x290 | parked file moved (95.7%) | 0 |
| func_001D5B10 | 0x50 | parked file moved (best form 83.3%) | 0 |
| func_001D5B60 | 0x1500 | asm (no template yet) | 0 |
| tu_00300360 func_0030AFA0 | - | still parked, 97.0% | 3 |
| tu_002BBF00 func_002C04C0 | 0x10B0 | parked, 98.9% (12 bad of 1066) | 12 |

## Shared declarations (the promotion's test: change, `tools/harness_all.py` + `tools/check_parked.sh`, keep only if nothing moves)

- `include/tu_001D5740.h` (new): the unit's functions other units call (func_001D5740 ..
  func_001D7FF0, func_001D83F0). `src/tu_00151020.c` dropped its 8 local prototypes;
  `func_001D83F0` left `include/types.h` (StateBattle.c and StatePreBattle.c include the header).
- `struct Atk`: the full typedef went into `include/types.h` (was a forward declaration);
  tu_00151020.c and four of its parked files dropped their own older copies (same offsets).
- `D_0057E0A0`: `extern int D_0057E0A0[][2];` in `include/effect.h`; tu_00151020.c's `Pair8`
  view and the parked effect 0x1C6870's flat `int[]` view use `[n][0]` / `[n][1]`;
  tu_001D5740's `T57Fx *[][2]` uses a cast at the one store.
- `D_004FC4AC`: **not shared**. ScenePreBattle.c also matches with a struct form, but its two
  users see the elements as two different types (T57E / PbFlag) of the still opaque
  `Obj4F5940`; share it when that type exists.
- `tools/harness_all.py`: 71 units, bad 0; `tools/check_parked.sh`: no change against the
  batch's own baseline after every step; ninja sha1 OK.

## Parked

- **func_0030AFA0** (97.0%, 3 runs, 56 forms: one-n forms 11 bad, best-form anti-fold tricks
  3 bad). Reading: with one definition the cell value folds into the `&&` and the `r` test is
  hoisted; a reused `n` keeps the block order but numbers the parameters after `r`. Same class as
  queue item 120's study of swapped register pairs.
- **func_002C04C0** (98.9%): the pre-battle message window (frame; for sel 1 the last two entries
  of the list D_004C7970, for sel 0 the last two lines of the log ring `t->f4`; a map marker at
  the entry's point; a scroll bar). Two forms in the parked file:
  - `split` (12 bad): case 0's two loops in an inline - case 0 exact, but case 1's loop then
    numbers `i` one register up (i s5 / r s0 against s0 / s5): its counter is a single web.
    A second web (`i = 0; e[i]`), a separate pointer, block locals, a loop-1 inline, the whole
    case-1 text in an inline and declaration orders did not move it.
  - `direct` (14 bad): all loops in place - registers right, but loop 2 (middle arm of
    `if (n == 1) / else if (f1100 < 0x10) / else`) is closed with `slti at; beqz join; nop; b body;
    lw a2` instead of `slti v0; bnez body; nop; b join; nop`. Miniatures (`scratch_b117/lp5.c`,
    `lp6.c`, not kept) with the same arm do not invert; a do-while(0), an explicit `goto join`, the
    if shape and a body without the block local did not help.

## New idioms (in guide §6, "tu_002BBF00 0x2C04C0")

- `int ok = 1;` declared before a shape B matrix initializer puts the copy in another issue order;
  `int ok; ... T2CMB m = D_0036CE50; ...; ok = 1;` gives the original's (95.5% -> 98.9%).
- `r->f50[r->m - 1u]` keeps the -1 out of the load (`addiu -1; sll; addu; lw 0x50`).
- A pointer select as an inline returning the pointer keeps its `b; nop` join block.
- `f32 *q = l->pt; if (q[0] > 0.0f || q[1] > 0.0f) f(&pos, q);` puts `addiu a1, v0, 8` in the
  `bc1f` delay slot.
- `b test; daddu s0, 0` loop entry with `addiu; nop; slti v0; bnez; nop`: only the goto form with
  an enum counter.
- Nops in front of an in-loop join are the 8-align pads; they move with any difference above.
- Stack frame: locals are laid out from the top down in declaration order (`str`, `buf`, `m`,
  `dm`, `pos` give the original's 0x270 / 0x1F0 / 0x1B0 / 0x170 / 0x160).

## Other changes

- `src/tu_002BBF00.c` includes `macros.h`, `types.h`, `vu0.h`, `font.h` for the parked file
  (func_002C0490 still matches).
- Guide: headers table row for `include/tu_001D5740.h`; §6 paragraph with batch 116's idioms
  (tu_001D5740) and one for 0x2C04C0.

## What remains

- tu_001D5740: func_001D5B60 (0x1500, FPU, 32 calls) has no template; 0x1D5740 / 0x1D5B10 parked.
- 0x2C04C0: one of the two differences above. When it matches, `func_002CEE80`'s prototype
  (ScenePreBattle.c) should move into `include/ScenePreBattle.h` (second user).
- tu_002BBF00: the unit's other asm functions.

## For the next review

- 0x30AFA0 belongs to queue item 120's class (swapped register pairs); no new lead of its own.
- 0x2C04C0's two open questions are general: what makes MWCC invert a goto loop's closing test in
  a middle else-if arm in a large function, and how a counter gets a second web without code.
  Both may show up again in the twin functions ScenePreBattle 0x2D3850 and tu_0034B300 0x34B680.
- `D_004FC4AC` is to be shared once `Obj4F5940` gets a type.
- `nonmatching/tu_001D5740/func_001D5B10.c`'s first line still says 77.8% while its best form
  is 83.3% (both in the header; the order of the versions could be swapped).
- `staging/nonmatching/` still holds the empty old dirs StgAmbient / font / tu_0021DBE0 /
  tu_00302200 (untracked, not touched).
