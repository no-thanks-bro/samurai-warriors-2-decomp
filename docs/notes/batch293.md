# Batch 293 (real build): the card names a function's models, then fresh functions of tu_00151020

## Part A

### Summary

Tools only, no function added, no C changed. `tools/card.py` has a new part `models` (steps 1
and 2) and `tools/case_stores.py` a new option `--base NAME:ADDR` (step 3). Standing line 3:
`staging/fixes/` and `staging/improved/` were empty at the start, nothing to apply.

| step | what | test |
| --- | --- | --- |
| 1 | `card.py`, `models` part, "same unit": matched functions of the own unit that share a caller or three or more callees | func_001B8CB0: func_001BABD0 (its real model, batch 300 Part B) is second of 4, tied on score with func_001BE520, which is nearer in size |
| 2 | `card.py`, `models` part, "same callees": C functions of other units that call its callees with at most 40 callers, best five | func_002BC070 (batch 287 Part B): ScenePreBattle.c func_002CDBF0 is fourth of 10, by func_0030C190 (6 callers); the first three (func_0034D1E0, func_002F9D10, func_002ED2E0) are the same family |
| 3 | `case_stores.py --base W:0x5D2E10` | func_002ED2E0: with `--rec` and `--draft` the 649 lines of output are byte-identical to the `--reg k0=W:0x5D2E10` run; `--base W` without an address stops with a message |

Order in both lists: the sum of log(all functions / callers) over the shared callees, so a rare
callee counts more; at equal scores the function nearest in size first. A shared caller adds
nothing to the score, it only lets the function into the "same unit" list. The number behind a
callee is how many functions call it. `--only models` / `--skip models` work as for the other
parts. No unit was rebuilt by hand: the tools are not part of the build, the commit script's
full check is the unit check.

Guide: `docs/decomp_guide.md` (tool list), `docs/guide/procedure.md`, and the store-blast idiom in
`docs/guide/idioms.md` (now `--base`).

### What the new part says for the waiting functions

| function | same unit | same callees |
| --- | --- | --- |
| func_0015EE50 (Part B) | none (it shares no caller and fewer than three callees; its models are the callees the item names) | 20; first: func_0024E5C0, func_00163940, func_0024E240 |
| func_00159A80 (Part C) | 8, all through the caller func_0015EE50; func_0015AEF0 first | 25, only through func_001B4A30: weak |
| func_0015C640 (Part D) | the same 8, func_0015AEF0 first | none |
| func_0026F750 (295 A) | none | 4 small ones through func_001A7980 |
| func_001D37B0 (295 B) | none | 105; first five include its twin func_002561A0 and func_00154380, func_00153770 |
| func_0019F230 (295 C) | func_0019E2E0, same caller | func_001851C0 (sc_ctrl.c), through func_001829C0 (2 callers) |

### Limits

- Calls through a function pointer (`jalr`) are not seen.
- A "same caller" hit alone is weak evidence: with a caller that calls most of the unit
  (func_0015EE50) the list is the unit's work functions, sorted by size only.
- All twins of the six functions above are below 0.30 in `card.py`, so the twins the queue
  names for them are weak too.

### For the next review

- Nothing blocked. When an item is written, `card.py ADDR --only twins,models` (nine functions
  took 7 s) gives the candidates to name.

## Part B

### Summary

func_0015EE50 (tu_00151020, 0xD20, 839 insns; never tried, no twin at 0.40) written from the asm:
**MATCH** in 9 compile runs (96.2% on the first draft). Global (called from MotionManager and
tu_0025CDA0). tu_00151020: 68 of 72 functions C now. Functions tried 1, matched 1.
Standing line 3: `staging/improved/` empty; the untracked files in `staging/fixes/` belong to the
running study and were left alone.

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x15EE50 | 0xD20 | 9 | `f32 dt = a; f32 d = a;`; small inlines returning 0 / 1 for the slow-downs (mounted_ok, unit_slow, world_slow) and the rider pointer (rider_of, if / return form); the timer and sound blocks as inlines with their own `Mov *mv`; the func_00159190 call inside act_timers; `f32 *z = &v->z` before the angle; the attack's frame read through `atk_f05(t)` |

What the function is: one frame of a character (o, time step a, rate). Unless game flag 0x800000,
the step is scaled: a character with bit 19C.1 by func_002780C0(f182), else D_0039BF7C when
D_0039C4A4 is on and the unit record's flag 0x100000 is clear (bit 19C.5 = slowed), else the
slow-down kind f18A (0.3 / 0.2 / 0.1) while f187 runs; the players' 1.1 (twice with
func_0029DA60) while the timer f168 runs; func_002DD350; at most 1.2. Mov f68 / f6C keep it, then
it is multiplied by rate. The input flags f13C (and f1D0) are cleared by game flags and the unit
record. func_0015AEF0 returning 0 ends the frame. Then act_timers (func_00159190 with bit 19C.7,
f168 / f18B, the countdowns f15E / f187 / f192 / f194, func_0024DA20, func_0024E5C0), the
velocity Mov v00 (action 0x61: 8 along the facing - 135 degrees; else f1D0 * 0.2 * dt added, at
most 5), func_0015C240, func_0015DF70 (not with Mov bit 9C.6), func_00159A80, func_0015C640,
func_00159340 (bit 19C.7), the ground's own velocity Gnd f20, the players' func_001622C0 and
the pose record func_0016B9E0 / func_0016B970, and act_sounds (func_0015E9D0 / func_002EB0E0 at
Act f0D / f0F, func_0015EA30 / func_002EADC0 at Atk f1B).

Runs: 1 - first draft: 96.2% [flow]; 2 - rider_of, the E80 pointer through a record local, the
guarded call inside act_timers, the angle forms x the two dt copies: 98.8% [regs] (s2 / s3 of
act_timers: regwhatif "number mv after t"); 3-5 - declaration orders, the block written in the
function, function-level locals, mv as a parameter, t through a pointer inline: no change; 6 - t
passed to a nested inline: the s-registers right, the compare's branch wrong; 7-8 - its compare
forms: 99.4% (FPRs of the compare); 9 - only the frame read through an inline (`atk_f05(t)`;
`atk_fl(t, 0x80000)` for the flag test matches too): MATCH. `--data` 68/68, data OK.

### Edits outside the function

- include/types.h: Atk f1A / f1B, Act f0C..f0F, Chara f186 / f187 / f1CC / f1CE named; Chara f15E
  and f194 u16 (were s16). docs/guide/headers.md records it.
- src/tu_00151020.c: func_00159190 takes a second parameter `f32 dt` it does not use (the caller
  sets f12); the E80 view names f2.
- src/tu_0024D360.c (T24D_F1CC / F1CE) and src/tu_00167600.c (CH_F194): the cast macros are the
  fields now. src/tu_0025CDA0.c: the prototype's comment no longer says asm.
- nonmatching/tu_00167600/func_00168AD0.c: `pad186[0]` is `f186`.
- `tools/harness_all.py`: units 238, bad 0; `tools/check_parked.sh`: 207 OK, 0 BROKEN (the two
  MATCH as before).

### Linkage

`tools/static_scan.py tu_00151020`: four candidates; func_00159190, func_0015AEF0 and
func_0015DF70 are static now (each tried alone, then together: 68/68). func_00156350 stays
global.

### New idioms

Four, at the end of docs/guide/idioms.md with index lines: a record passed to a small inline is
numbered before the pointer it came from; a guarded call inside the inline that owns the pointer;
an output argument's address as a pointer local before a wrap; two locals from one f12 parameter.

### What remains in the unit, next

Untried: func_00159A80 (Part C), func_0015C640 (Part D); parked: func_00156AF0, func_0015EB70.
Both untried ones are called here as `(Chara *o, f32 dt)`, after func_0015DF70.

### For the next review

- Nothing blocked. Tool calls used: about 30.

## Part E

### Summary

Apply part: study 304's three fix files (Parts A-C) are in `src/`, all MATCH; +3 functions, 12304
bytes. `staging/improved/` was empty, `staging/fixes/` is empty now. No data range, no `config/` edit.

```
tools/dk.sh python3 tools/check_fixes.py --apply
MATCH  MotionManager__func_001769A0.c 829/829   MATCH  MotionManager__func_00178CC0.c 780/780
MATCH  tu_001B5390__func_001B75D0.c 1464/1464
unit MotionManager: 44/44 MATCH, data OK    unit tu_001B5390: 42/42 MATCH, data OK
```

| address | size | unit | after the apply |
| --- | --- | --- | --- |
| 0x1769A0 | 0xD00 | MotionManager | camera vectors as members (`&MM_CAM->at`), the cast macro MMP_CAM gone |
| 0x178CC0 | 0xC30 | MotionManager | `c->b198_5`, the ground block MmGnd (f10, f30) in place of three casts |
| 0x1B75D0 | 0x16E0 | tu_001B5390 | static |

### Clean-up (every step: both units all MATCH, data OK)

- src/MotionManager.c: `struct MmCam` moved above func_001769A0; the include of tu_00204B00.h at the
  top; the second prototypes of func_00150080 / func_00168AD0 removed; the private bit view of
  Chara 0x198 (MmBits / B198) replaced by the fields; MmGnd names f30 (Chara 0x100, the ground
  normal).
- include/types.h: `Chara` bits b198_4 and b198_5 named (an unnamed 2-bit gap before);
  include/MotionManager.h: the two `asm` comments. docs/guide/headers.md records both.
- Static: func_001B75D0, func_001BE520 (tu_001B5390), func_00172790 (MotionManager) - the last two
  were old candidates of `tools/static_scan.py`. The scan did not list func_001B75D0;
  `tools/refs.py` shows its address taken only by func_001B8CB0 in the same unit.
- `tools/harness_all.py`: units 238, bad 0; `tools/check_parked.sh`: 207 OK, 0 BROKEN.

### Idioms

Twelve entries at the end of docs/guide/idioms.md, one index line each in its class section. The
two opposite loop-counter findings of study 304 (Parts B and C) are one entry: try both.

### What remains

MotionManager: func_001718D0, func_00172DD0 (parked), func_00173380, func_00174150, func_00174ED0,
func_00177CB0 (parked). tu_001B5390: func_001BBBA0, func_001BF3A0 (parked).

### For the next review

- `tools/check_fixes.py --apply` drops a comment that stands directly below a fix file's header
  comment (here the ones on MMP_PAD and T1B5_PT; put back by hand). Not fixed.
- `tools/tidy_comments.py` would have turned `/* font callback (asm) */` into `/* font
  tu_001B5390.c */`: its report is worth reading before `--apply`.
- tu_00250FD0.c (T250_B198) and tu_0031EF00.c (TEF_B198) keep private views of Chara 0x198; they
  could use the fields now (not tested).
- Study 304's lead for func_0034CC10 / func_00299650 (the pad test without the pragma) is in the
  idiom entry; nobody has run it.

## Part C

### Summary

func_00159A80 (tu_00151020, 0x1470, 1305 insns; never tried, no twin at 0.40) written from the asm:
**MATCH** in 6 compile runs. Static. tu_00151020: 69 of 72 functions C now. Functions tried 1,
matched 1.

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x159A80 | 0x1470 | 6 | two macros (ATK_STEP, two uses; ATK_EFFECT, two uses in it) in place of inlines; block locals dir, pos, v in that order; the four idioms below |

What the function is: one frame (o, step dt) of the effects of a character's attacks. It clears
f148 / f14A. When the model (f11C) has f204 >= 2 and its timer s210.f4 is not running, ATK_STEP
runs for the attack of the current action (Mov f30, time f3C) and for that of the second action
(Mov f70, time f74): func_001599E0, then, when the step passes the attack's frames f16..f17
(equal: that one frame; both 0xFF: never), its effect record f18 (table D_0039C4F0 + 0x10) either
goes to func_00158600 (f2C bit 0x100) or starts one effect per bit of f12: bits 0-11 the body
part D_00362EB0[bit], bits 12-15 the weapon slots' bone bit - 12. ATK_EFFECT puts the effect at
the record's length f44 along the axis of its flags (0x200000 x, 0x800000 y, 0x1000000 z), and
the flags 0x20000 / 0x800 add func_001587B0 / func_001588D0's extra ones; its pool index goes to
func_00158460 (flag 8) or to Mov f78 (attack flag f28 0x40000). Then frame 1 of the actions 0x4E /
0x4F (func_001589F0, 0 / 7), the release of the effect f78 when the attack does not hold it, and
eff_trim: the effects of Mov f80 more than 10000 units away (xz) are released, the gaps closed.

Runs: 1 - nested static inlines: atk_effect stays a call (18%); 2 - the outer one a macro: the VU0
inlines stay calls (44%), and u8 -> f32 needs an (int) cast; 3 - both macros: 91.0%; 4 - local
order, the loop counter j before the slot pointer w: 98.0%; 5 - three of the idioms, j = 0 before
`if (any)`: 99.3%; 6 - nine variants of the distance block: MATCH. `--data`: 69/69, data OK.

### Edits outside the function

- include/types.h: Mov f70 / f74 / f78, Atk f17 / f18 named; include/MotionManager.h: Eff f84 named,
  f94 u16 (was s16). docs/guide/headers.md records both.
- src/tu_00151020.c: Rec48 has f30 (flags) and f44, Mdl has f204; func_00158460 takes `u16 id`; the
  MV_SUB / MV_SUBT macros of func_0015DF70 are Mov f70 / f74 now; t151_cross moved up.
- `tools/harness_all.py`: units 238, bad 0; `tools/check_parked.sh`: 207 OK, 0 BROKEN (the two MATCH
  as before).

### Linkage

func_00159A80 is static (its one caller is func_0015EE50). `tools/static_scan.py tu_00151020` lists
only func_00156350, which stays global.

### New idioms

Four, at the end of docs/guide/idioms.md with index lines: an arm that only stores the preset
value keeps its block; two conversions compared through int locals; `lhu` for a halfword argument =
a u16 parameter; the two addresses of a VU0 distance block, the second declared first. The macro
in place of nested inlines is the known one (index, [calls]).

### What remains in the unit, next

Untried: func_0015C640 (Part D); parked: func_00156AF0, func_0015EB70. For Part D: Mov f70 / f74
have names now, and func_0015C640 is called as `(Chara *o, f32 dt)`.

### For the next review

- Nothing blocked. Tool calls used: about 20.

## Part D

### Summary

func_0015C640 (tu_00151020, 0x1930, 1612 insns; never tried, no twin at 0.40) written from the asm:
**MATCH**. Static. tu_00151020: 70 of 72 functions C now. Functions tried 1, matched 1.

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x15C640 | 0x1930 | 7 rounds (2 single, 5 variants files, one of them a syntax error run twice) | macros for the steps that hold a float-returning VU0 inline (FACE_DIR, TURN_STEP, WALK), inlines for the tests and speeds; the five idioms below |

What the function is: one frame of a character's movement. (1) FACE_DIR: unless action flag f18
0x4000000, the wanted facing Mov f58 is set to the direction f1D0 and the turn a frame f50 to 5 or
10 degrees (kinds < 0x3C) or the unit record's s16 at 0x8E; without a direction, or from the
attack's frame f20 on, the facing stays. (2) TURN_STEP: f50.y goes towards f58 by at most f50 * dt,
the position turning around the point f80. (3) f70 = the facing's sin / cos. (4) the step:
func_00155D60, func_001557E0 with the jump speed or 20, or WALK with walk_spd (the unit record's
f90; +1.5 when bit 19C.1 is set, +5 % per fA6, 20 with fA9, * 0.8 with fB5) times a factor (0.5 /
0.25 / 0.4 / 0.2, or D_00362DC0[character]). (5) func_00155830 (the fall), func_00155E60 (the
knock-back), func_00155F00 (action 0x62), func_001513A0 (0x55 / 0x56).

Rounds: 1 - all steps as macros, plain: 70.7%; 2 - TURN_STEP as an inline: the VU0 inlines stay
calls, 66.4%, taken back; 3 - 86.0%; 4 - the tested field read before the block pointer, the
ternary, chr_rate as an inline: 94.7%; 5 - the vector add in both arms of WALK, f50.y read
first: 98.6%; 6 - the rate chosen in the macro: 99.5%; 7 - the s16 local: MATCH. `--data`: 70/70,
data OK.

### Edits outside the function

- include/types.h: Act f10 named (f32). docs/guide/headers.md records it.
- src/tu_00151020.c: UnitE has f8E, f90, fA6, fA9, fB5; E80 has f10; func_00155F00 takes (o, dt)
  (dt unused in it: its one caller sets f12); the local prototype of func_0015C640 is gone.
- `tools/harness_all.py`: units 238, bad 0; `tools/check_parked.sh`: 207 OK, 0 BROKEN (two MATCH as
  before).

### Linkage

func_0015C640 is static (its one caller is func_0015EE50). `tools/static_scan.py tu_00151020` lists
only func_00156350, which stays global.

### New idioms

Five, at the end of docs/guide/idioms.md with index lines: an s16 local for pi * field / 180;
`!(x >= K)` for `slti v1`; the last returns of an inline as one ternary (unfilled `b; nop`); the
tested field read before the block pointer; a constant as an inline's argument for the lower FPR.

### What remains in the unit

Parked: func_00156AF0, func_0015EB70. Nothing untried.

### For the next review

- Nothing blocked. The item's parts are all done.
