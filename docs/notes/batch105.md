# Batch 105 (real build): tu_00302200 promoted and completed

Queue item 105: merge `staging/tu_00302200.c` into `src/tu_00302200.c`, the back of the unit,
ScenePreBattle 0x2CDBF0, a `vcallms` form for `include/vu0.h`.

## Summary

- **Item 1 (merge)**: the 43 staging functions of 0x302200-0x304880 are in `src/tu_00302200.c`
  (address order; func_003024E0 kept once; func_003037D0 stays `INCLUDE_ASM`, its parked file
  moved to `nonmatching/tu_00302200/`). 46/46 MATCH, sha1 OK at the first build.
  `staging/tu_00302200.c` deleted. The batch 104 idioms are in guide §6.
- **Item 2 (the back)**: all 18 asm functions of 0x304880-0x305AE0 MATCH (0x1080 bytes). The
  unit is complete except the parked func_003037D0: 64 of 65 functions in C.
- **Item 3**: ScenePreBattle func_002CDBF0 (0x1290) MATCH in 5 compile runs from the
  `tools/case_stores.py` draft. The tool carried the previous block's register values into a
  label; fixed (values at a label = what all its predecessors agree on).
- **Item 4**: the `vcallms` forms exist since batch 10 (`vu0Micro00` = SceneCharaSel 0x2AC6E0's
  `qmtc2.ni $t1,$vf1; vcallms 0x0; qmfc2.i $t1,$vf1`, `vu0Micro70` = ScenePreBattle 0x2D3850's
  four `vcallms 0x70` sites, lqc2 vf16..19 / sqc2 vf16..19 included). No compile was needed.
- Progress 25.643% -> 26.223% (1609 -> 1670 functions) at the part-1 commit; see the commit line
  for the final number.

## Item 1: the merge

- Promotion list points of `docs/notes/batch104.md`: types at the top (T304Idx / T304Cam
  moved up, the src copies dropped), `func_00305500(ActSlot *s)` calls the static
  `func_00302C20(&D_005EBF50, s)` with `extern T302Par D_005EBF50;` (the old `Blk` type and
  the extern prototype are gone), linkage as listed, the externs added.
- func_00304AB0's `T304Obj` view is `ActSlot` now (same byte at 0xB); func_00304880 /
  func_00304910 are static C above it, so their prototypes went too. `D_00398180` is
  `extern f32 D_00398180[]` (5 floats passed to func_002E9E20; was `u8 []`).
- `T302Snd.pad08` is `u16 id` (0x08) + pad: the sound id that func_00304880 restarts.

## Item 2: the back, per function

Runs = harness compiles that included the function (whole-file compiles and variant runs).

| addr | size | runs | linkage | what made it match / note |
|---|---|---|---|---|
| 0x304880 | 0x90 | 2 | static | `p->h = func_002EACD0(...); if (p->h != 0x107) func_002E9E20(p->h, d[0..4])` |
| 0x304910 | 0x50 | 1 | static | stop the slot's sound, keep the slot |
| 0x304960 | 0x80 | 1 | global (table) | `return func_002BA7D0(i) != NULL \|\| act_on(st);` |
| 0x3049E0 | 0xD0 | 1 | global (table) | `if (act_on(st)) return s != NULL; return s == NULL;` |
| 0x304BE0 | 0x360 | 4 | global (table) | float arguments in block-scoped locals (guide §6 "tu_00302200 back") |
| 0x304F40 | 0x160 | 1 | global (.data table) | `v.x = 0; v.y = d; v.z = 0; v.w = 1.0f;` + vu0TransMatrix |
| 0x3050A0 | 0xE0 | 4 | global (table) | `u8 *p = data;` declared last, `for (r = D_005EBF80; n != 0 && cnt < sizeof/sizeof; p += 16, n--)` |
| 0x305180 | 0xA0 | 1 | global (table) | as the front's 0x302850 |
| 0x305220 | 0x1D0 | 8 | global (table) | `d = on ? d : -d;`; declarations in register order, assignments permuted |
| 0x3053F0 | 0xB0 | 2 | global (table) | `break;` to the final `return 0` |
| 0x3054A0 / 0x3054D0 / 0x305530 | 0x30 / 0x30 / 0x60 | 1 | global (tables) | the front's macros T302_F1C / F00 / F14 with D_005EBF50; 0x305530 = T302_F14(.., 0xB, 9) |
| 0x305590 | 0x30 | 1 | global (table) | `func_00118E30(&D_005EBF10, data, 0x40)` |
| 0x3055C0 | 0x50 | 1 | static (only 0x305610) | the height at time t (rise at `up`, sink at `down`) |
| 0x305610 | 0x1E0 | 3 | global (.data table) | `f32 tt = t302_total(); d = func_003055C0(tt + t);`; vu0Micro40 + the vu0MulMatrix loop (splat's "Handwritten function" is the libvu0 `addi` loop) |
| 0x3057F0 | 0x1B0 | 2 | global (table) | `QVec *pos = OBJ_POS40(o);` kept in a0 across the static func_003025D0 |
| 0x3059A0 | 0x140 | 4 | global (table) | `f32 t = t302_total(); s->f4 -= t;`; `t302_total` names `rise` / `fall` |

New types: `T302Row5` (D_005EBF80[4], 0x10: stage word, len, two speeds) and `T302Lift`
(D_005EBF10, 0x40: pivot, axis, two sound bytes, h / down / up, h1 / v1). New externs:
`D_0039C7BC` (.sbss, the row count of D_005EBF80), `func_00210670` (StgTexture.c's
declaration), `func_00309B30(Obj70 *, int)` (tu_00309B30, asm, a type table's f1C) and the
ObjAction.c functions func_002BA7D0 / 0x2BA7F0 / 0x2BAAA0 / 0x2BA9E0 (their definitions'
types).

## Boundary and data (for the reviewer)

- `D_0039C7BC` (.sbss) is used only by func_003050A0 (refs.py): like D_0039C7C0 / C4 / C8
  (batch 104) it lies inside the file map's tu_00305AE0 `.sbss` row 0x39C7AC-0x39C7CC but
  belongs to tu_00302200. Item 107's file-map correction should move 0x39C7BC-0x39C7CC to
  tu_00302200 (check 0x39C7AC-0x39C7BC with refs.py then).
- `.bss`: D_005EBF10 (0x40) and D_005EBF80 (0x40) are only used here (refs.py) - inside the
  unit's row 0x5EBF10-0x5EC590.
- The action type table D_0038DDC0 (.rodata, ObjAction's) holds the back's entry points: rows
  of 0x30 bytes, f00 init(data, size), f08 / f0C (int i, data, st), f10 count, f14 iterator
  func_003022A0, f18 step(ActSlot *), f1C start(Obj70 *, st). Types 5 (0x38DE50 row: 0x304960
  / 0x3049E0 / 0x304AB0 / 0x304BE0), 0x38DEB0 (0x3050A0 / 0x3053F0 / 0x305180 / 0x305220),
  0x38DFD0 (the D_005EBF50 family), 0x38E030 (0x305590 / 0x3057F0 / 0x3059A0).

## What remains in the unit

- func_003037D0 only (parked 98.2%, `nonmatching/tu_00302200/func_003037D0.c`; the backlog's
  small `tools/od.sh` question about the frame offset in a vu0 operand).

## Item 3: ScenePreBattle 0x2CDBF0

`void func_002CDBF0(int k)`: `W.f32D = 0x80; W.f334 = 0;` then a switch over 16 phase numbers
(compare chain in the order 0x1A, 0x18, ..., 3, 1 = the source cases 1, 3, 0, 4, 6, 0xA, 8, 0xC,
2, 0xE, 0x10, 0x12, 0x14, 0x16, 0x18, 0x1A); each case sets start and target of some of the 39
interpolators (`pb_at` / `pb_to`, the list rows with `pb_put` + `pb_to` in a loop) and some
restart the blink object (`func_0030C190(W.f30C, 1.0f, 0x40, 0x40, 0, 1)`, then `W.cnt = 0`).

| run | result | change |
|---|---|---|
| 1 | 75.7% | the draft as printed (`y` an `s16` loop counter) |
| 2 | 80.8% | `int y` (no `dsll32 / dsra32`) |
| 3 | 96.6% | four stored values were the compare chain's registers, not the draft's values: lerp[7] tgt x 0x10, lerp[0] tgt y 0xE (stage 2) and start / target x 0x10, target y 8 |
| 4 | 97.3% | gen_variants: declaration order x 4 loop spellings of case 0xE |
| 5 | MATCH | all three loops `i * 0x18 + 0x50` spelled out; case 0x10's loop has 3 rows, not 8 |

Prototypes added (ScenePreBattle.c, next to func_0030C1B0): `func_0030C160(void *o)` and
`func_0030C190(void *o, f32 t, u8 a, u8 b, u8 c, int n)` (tu_0030C0C0 is asm; from its stores
to o + 4 / 5 / 6 / 8 and f12 to o + 0).

**Tool fix** (`tools/case_stores.py`): a block's live-in register used to take the value of the
block printed above it (which ends in `b`, so it is not a predecessor). Now the state at a label
is the meet of the fall-through (if the code above does not end in `b` / `jr`) and of every
branch to it (recorded after its delay slot); a loop head drops the registers its body writes.
With it the 0x2CDBF0 draft has every value right (all `?t2` / `?v1` / `?a2` resolved, the four
wrong ones fixed); SceneStageSel 0x2B5D10's listing changed only in one `?v1` -> 0x1E, the value
of the matched source. The loop bodies' stores (pointer IV) are now listed raw.

## Item 4: the `vcallms` form

Nothing to add: `include/vu0.h` has had `vu0Micro00` (`mfc1 t1,x; qmtc2.ni t1,vf1; vcallms 0x0;
qmfc2.i t1,vf1; mtc1 t1,r`, SOLVED 0x228290 / 0x2236C0, used by SceneCharaSel.c func_002AA470
since batch 81) and `vu0Micro70` (the `VU0_MICRO_ROT_ASM` text: lqc2 vf16..vf19 from m, the
angle through t1 into vf1, `vcallms 0x70`, `qmfc2.i`, sqc2 vf16..vf19 to d; SOLVED 0x343BA0)
since batch 10. SceneCharaSel 0x2AC6E0 has one site (0x2AD3FC-0x2AD40C) and it is exactly
vu0Micro00; ScenePreBattle 0x2D3850's four `vcallms 0x70` sites are exactly vu0Micro70. The
"there is none yet" of batches 99 / 101 was a search miss. `vu0Micro40` is marked SOLVED now
(it matched in func_00305610, item 2).

## Not reached: SceneCharaSel 0x2AC6E0 (tool budget)

The queue's follow-up of item 4 (0x2AC6E0 as a template) was not started; the next agent can
begin from these facts (read-only look, no compile):

- Its only `vcallms` (0x2AD3FC-0x2AD40C) is `vu0Micro00` - no new helper needed.
- 0x3E0 frame, s0-s7 / fp and f20 / f21 saved; u8 -> float through the unsigned `bltz / srl /
  or` conversion (W bytes 0x1D5 / 0x1D7 of D_005C1B00 at the top).
- Two 26-case slot switches (jtbl_0038D8F0 / jtbl_0038D960): the slot-map inline of the parked
  `nonmatching/SceneCharaSel/func_002AD970.c` (`int s = 0;` with `case 0: s = 0; break;`).
- Local arrays copied from .rodata D_0038D7C0-D_0038D7E6 and D_0038D800 / 0x38D802: these need
  the unit's .rodata from C (same question as batch 70's "%d" / "%s" strings 0x38D8D8-0x38D8F0),
  so check the unit's rodata split before writing the function.
- Calls: func_002A76E0 / func_002A7550 / func_001B4EF0 (x 2 each), func_002A9410,
  func_001B1AF0, func_00118670, func_00102090; reads D_004E2DC0 and D_004DEAB0.

## For the next review

- Batch total: 62 functions in C (43 merged from staging + 18 of the unit's back + 0x2CDBF0),
  0x4450 bytes; nothing new parked (func_003037D0 moved to `nonmatching/tu_00302200/`).
- Item 105 was ticked at the part-1 commit; parts 2 / 3 were committed with the same command.
- D_0039C7BC-D_0039C7CC belong to tu_00302200, not tu_00305AE0 (see "Boundary and data").
- `tools/case_stores.py` drafts of earlier batches may have had wrong values in join blocks; all
  of them matched anyway, so only new drafts change.
