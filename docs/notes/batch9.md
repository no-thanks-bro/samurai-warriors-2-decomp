# Batch 9 - tu_00151020 (harness only), first cold run of the VU0 recipe

Target: unit `tu_00151020`, 0x151020-0x15FB70, file `staging/tu_00151020.c` (not in the build).
Check: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_00151020.c --data`
Result (end of batch): `... -O4,p -flag no-tailcall -flag no_branch_likely -str readonly -flag divbyzerocheck 50/50 match`,
`data OK @2256 .rodata size 0x38 @ 0x376e00` (the jump table), exit code 0.

## 1. Unit summary

72 functions, 0xEB50 bytes (60,240). 34 use COP2 (39,216 bytes, 65 % of the unit); 4 more use
only `vu0CopyVector` (`lq/sq $a2`, funcasm does not flag them). Sizes: 32 functions below 0x150,
15 between 0x150 and 0x300, 15 between 0x300 and 0x700, 10 above 0x700 (0x156EB0 0xD40,
0x15EE50 0xD20, 0x15DF70 0xA60, 0x154380 0x1290, 0x15AEF0 0x1350, 0x159A80 0x1470,
0x15C640 0x1930). Own data: .rodata 0x376DE8 float[2] {+-20 deg}, 0x376DF0 float[4]
{+-20, +-40 deg}, 0x376E00 jump table (func_0015EA30); .data 0x362DC0-0x362EE0 (u16 action
tables D_00362E28 [5] / D_00362E38); .sdata 0x39BF58 / 0x39BF60 u16[4] action tables. No string
literals. Every function takes a character (the 0x630-byte `Chara` of include/types.h) and most
keep `Mov *mv = &o->m` (o + 0x1E0) in a register.

What it is [I]: the character action / movement code - the action setter func_00156EB0
(called by almost every function with an action id), knock-back / hit reactions (HitPrm
records), grabs and throws (o->m.fA0 / fA4 link two characters, func_00155610 /
func_00153420 / func_00156190), lock-on (func_00158270, target in o->m.f90), effect slots
(o->m.f80[6] -> D_004BD2F0 effect pool, func_00158460 / func_00158600), random action picks
(LCG at SPR 0x15C). A source name like "ChrAction.c" fits; no evidence for the real name.

## 2. Results

**50 of 72 functions MATCH (`--data` clean), 13,808 of 60,240 bytes (22.9 %).**
- VU0 (COP2) functions: 19 of 34 matched, 5,952 of 39,216 bytes; 2 parked.
- Plain functions: 31 of 38 matched, 7,856 of 21,024 bytes (4 of them use only
  vu0CopyVector); 1 parked.
- Parked: 3 functions, 1,792 bytes (89.6 / 94.8 / 97.8 %). Not attempted: 19
  functions, 44,640 bytes (the smallest is 0x350, seven are 0xA60-0x1930).
- Iterations: 130 compile-compare runs over 53 functions.

Per function (iterations = compile-compare runs for that function, a --variants run counts as
one; "taken" = the four functions matched in staging/vu0/ before this batch):

| addr | size | VU0 | status | iter | helpers |
| --- | --- | --- | --- | --- | --- |
| 0x151020 | 0x1C0 | no | MATCH | 7 |  |
| 0x1511E0 | 0x1C0 | no | MATCH | 1 |  |
| 0x1513A0 | 0x1F0 | yes | MATCH | 3 | Sub,Micro30,Micro70,ApplyMatrix,Add |
| 0x151590 | 0x130 | no | MATCH | 3 |  |
| 0x1516C0 | 0x370 | yes | not attempted |  |  |
| 0x151A30 | 0x1D0 | no | MATCH | 3 |  |
| 0x151C00 | 0x480 | no | not attempted |  |  |
| 0x152080 | 0x1B0 | no | MATCH | 2 |  |
| 0x152230 | 0x90 | no | MATCH | 2 |  |
| 0x1522C0 | 0x70 | no | MATCH | 3 |  |
| 0x152330 | 0x80 | no | MATCH | 1 |  |
| 0x1523B0 | 0xD0 | no | MATCH | 1 | Copy (no COP2) |
| 0x152480 | 0x2E0 | yes | MATCH | 4 | Normalize,Micro30,Scale |
| 0x152760 | 0xC0 | yes | MATCH | 1 | Scale |
| 0x152820 | 0x170 | no | MATCH | 2 |  |
| 0x152990 | 0x50 | no | MATCH | 1 |  |
| 0x1529E0 | 0xC0 | no | MATCH | 1 |  |
| 0x152AA0 | 0x90 | no | MATCH | 1 |  |
| 0x152B30 | 0x270 | yes | parked 94.8% (FPU colouring) | 8 | InnerProduct |
| 0x152DA0 | 0x680 | yes | not attempted |  |  |
| 0x153420 | 0x230 | no | MATCH | 2 |  |
| 0x153650 | 0x80 | yes | MATCH | 1 | Normalize |
| 0x1536D0 | 0x20 | no | MATCH | 1 |  |
| 0x1536F0 | 0x80 | yes | MATCH | 1 | Scale |
| 0x153770 | 0x3E0 | yes | not attempted |  |  |
| 0x153B50 | 0x380 | yes | not attempted |  |  |
| 0x153ED0 | 0x120 | no | MATCH | 1 |  |
| 0x153FF0 | 0x80 | yes | MATCH | 1 | Normalize,Scale |
| 0x154070 | 0x110 | yes | MATCH | 1 | Normalize,Scale |
| 0x154180 | 0x150 | yes | MATCH | 9 | Normalize,Scale |
| 0x1542D0 | 0xB0 | no | MATCH | 6 |  |
| 0x154380 | 0x1290 | yes | not attempted |  |  |
| 0x155610 | 0x120 | yes | MATCH | 2 | Sub,Normalize |
| 0x155730 | 0xB0 | no | MATCH | 1 | Copy*2 (no COP2) |
| 0x1557E0 | 0x50 | yes | MATCH | 0(taken) | Scale,Add |
| 0x155830 | 0x530 | yes | not attempted |  |  |
| 0x155D60 | 0x100 | yes | MATCH | 0(taken) | Scale,Distance2XZ,Add |
| 0x155E60 | 0xA0 | yes | MATCH | 2 | Scale,Add |
| 0x155F00 | 0x290 | yes | MATCH | 4 | Sub,Normalize,Scale,Add,Micro30 |
| 0x156190 | 0xA0 | no | MATCH | 6 |  |
| 0x156230 | 0xA0 | no | MATCH | 1 | Copy*2 (no COP2) |
| 0x1562D0 | 0x80 | no | MATCH | 1 |  |
| 0x156350 | 0x60 | yes | MATCH | 1(taken,field) | Scale,Copy |
| 0x1563B0 | 0xA0 | no | MATCH | 1 |  |
| 0x156450 | 0x6A0 | no | not attempted |  |  |
| 0x156AF0 | 0x3C0 | no | not attempted |  |  |
| 0x156EB0 | 0xD40 | yes | not attempted |  |  |
| 0x157BF0 | 0x80 | yes | MATCH | 0(taken) | ApplyMatrix |
| 0x157C70 | 0x290 | no | MATCH | 6 |  |
| 0x157F00 | 0x370 | yes | not attempted |  |  |
| 0x158270 | 0x1F0 | yes | MATCH | 2 | Sub,Micro30 |
| 0x158460 | 0x1A0 | no | MATCH | 2 |  |
| 0x158600 | 0x1B0 | no | MATCH | 3 | Copy*2 (no COP2) |
| 0x1587B0 | 0x120 | yes | MATCH | 2 | Micro70,ApplyMatrix |
| 0x1588D0 | 0x120 | yes | MATCH | 2 | Micro70,ApplyMatrix |
| 0x1589F0 | 0x350 | yes | not attempted |  |  |
| 0x158D40 | 0x320 | yes | MATCH | 4 | Copy*3,OuterProduct,Normalize*2,Scale*2 |
| 0x159060 | 0xC0 | no | MATCH | 1 |  |
| 0x159120 | 0x70 | no | MATCH | 1 |  |
| 0x159190 | 0x1B0 | yes | parked 89.6% (register colouring) | 4 | Scale,Add,Copy*4 |
| 0x159340 | 0x600 | yes | not attempted |  |  |
| 0x159940 | 0xA0 | no | MATCH | 3 |  |
| 0x1599E0 | 0xA0 | no | MATCH | 3 |  |
| 0x159A80 | 0x1470 | yes | not attempted |  |  |
| 0x15AEF0 | 0x1350 | no | not attempted |  |  |
| 0x15C240 | 0x400 | no | not attempted |  |  |
| 0x15C640 | 0x1930 | yes | not attempted |  |  |
| 0x15DF70 | 0xA60 | no | not attempted |  |  |
| 0x15E9D0 | 0x60 | no | MATCH | 1 |  |
| 0x15EA30 | 0x140 | no | MATCH | 2 |  |
| 0x15EB70 | 0x2E0 | no | parked 97.8% (delay-slot fill) | 8 |  |
| 0x15EE50 | 0xD20 | yes | not attempted |  |  |

Parked (best attempt under `#if 0` in the staging file, with the residual):
- 0x159190 89.6 % - pure register colouring of the `D_00484350 + f15B * 0x630` address at entry
  (everything after the first 12 instructions matches).
- 0x152B30 94.8 % - pure FPU register colouring of two products (f1/f2/f3/f4 swapped).
- 0x15EB70 97.8 % - delay-slot fill: the original puts the `lbu` of the next condition into the
  delay slot of `blez`; ours leaves a nop (one instruction longer). Not a known pattern.

## 3. VU0 recipe in practice

**It worked cold.** Every COP2 sequence met in this batch (21 COP2 functions: 4 taken in from
staging/vu0, 17 written cold; 19 match, 2 parked for non-VU0 reasons; plus 4 copy-only
functions, all matched) was
recognised from vu0_study.md section 6 at first sight and the helper from include/vu0.h
matched byte-exact as written, first time, every time. No VU0 block ever needed a second
iteration; no new helper was needed (`staging/vu0_extra.h` not created). All residuals in VU0
functions were ordinary C issues.

Helpers used (functions using them, matched + parked): Scale 13, Normalize 8, Copy 7, Add 6, ApplyMatrix 4, Sub 4, Micro30 4, Micro70 3, Distance2XZ 1, OuterProduct 1, InnerProduct 1
Micro30 and Micro70 were new in a real match for this unit (both already SOLVED elsewhere).

Notes on applying the recipe:
- Operand register order inside the blocks (which of v0/v1/a1 holds which operand) never
  needed steering in this unit: writing `Mov *mv = &o->m;` as the first local (the original's
  habit) and passing `&mv->v10` / `&o->f70` gave the original allocation every time.
- `vu0Micro70(&m, (void *)0x70000000, ang)` reproduces the original's `lui v0, 0x7000` +
  offsets 0/0x10/0x20/0x30 in the asm text (matrix at the scratchpad base).
- A float local or scalar compared with an inline-asm result: the constant must be evaluated
  before the block (see idiom 6), the asm itself is a scheduling barrier.
- Non-volatile asm / no "memory" clobber changed nothing (tested on 0x152B30).
- VU0 vs plain functions: matched VU0 functions took 2.5 compile runs on average (16 written
  cold, incl. one only fixed by a later prototype change), plain ones 2.3 (31); first-try
  matches 5/16 VU0, 15/31 plain. The VU0 part cost nothing; the
  iterations went to C details around it (u16 argument widths, store order, stack slots).
- Common VU0-function shape here: `v->y = 0; vu0Normalize(v, v); mv->f58 = vu0Micro30(v->x,
  v->z); vu0ScaleVector(&mv->v10, v, -1.0f);` (face away from a hit direction).

## 4. New idioms (not in decomp_guide.md section 6)

1. **Early `beq body; nop; b exit; ld ra` with no v0 set = `return r;` of an uninitialised
   local** (an empty `return;` gives a plain `bne exit`). 0x156190:
   `int r; if (p) { if (p->fA4 != o) return r; ...; r = func_0016AF20(o); } return r;`
2. **`andi tN, zero, 1` shared by several 1-bit stores = an inline with an int value
   parameter called with 0/1** (MWCC does not fold the constant through the bit-field code).
   0x151590, 0x152080, 0x158460, 0x159190, 0x151020, 0x158270, 0x153420:
   `inline void clr_bits(Ch *o, int v) { o->b19E_1 = v; o->b19D_6 = v; ... }` + `clr_bits(o, 0);`
   A constant written directly (`o->b9C_0 = 1;`) gives `daddiu 1; and; or` without the andi.
3. **`return K >= x;`** gives `li v0,1; c.lt.s K,x; bc1f; li v0,0` (0x1542D0; `x <= K`
   gives c.le.s x,K, `!(K < x)` an xori).
4. **u16 argument widths decide masks**: func_00156EB0 takes `u16 id`. Callers pass a `u16`
   local/inline result without a mask; an `int` loop variable compared against
   `a->f00` (re-read, not the u16 copy) keeps the loop free of `andi` (mot_remap); a u16-returning
   inline whose result is stored in a u16 local adds an `andi` that the same loop written
   in place does not (0x155610). One wrong prototype width broke 3 matched functions at once
   (0x1522C0, 0x155610, 0x151020): pin callee widths before tuning callers.
5. **`(f32)` of a u8 field gives the unsigned sequence; `(f32)(int)` the plain one**
   (0x159940, 0x1599E0). An `int` local copy (`int lo = p->f05;`) also avoids the re-mask.
6. **0.0f compared with an inline-asm result is materialised before the asm only when it is a
   local set before the call**: `f32 z = 0.0f; if (z < vu0InnerProduct(a, b)) ...` (0x152B30);
   `0.0f < vu0InnerProduct(...)` puts `mtc1 zero` after the block (+1 insn).
7. **Static callee keeps t-registers too**: 0x157C70 keeps 5 values in t0-t3/a3 across
   `jal func_00157BF0` - make func_00157BF0 `static` (only caller is in the unit).
8. **Store groups through an inline with arguments**: arguments are evaluated before the
   inline's stores, so the original's "loads first, then 5 stores" came from
   `cmp_set(o->f14E, o->f159, k, 0, 1)` (0x157C70).
9. **`x = a + K` vs `x = a; x += K`**: the second keeps `add.s x, a, K` operand order
   (0x155F00); the first swapped the operands.
10. **Loop over a table with `sizeof(T)/sizeof(T[0])`** gives `b test` first + `sltiu`
   (0x1587B0, 0x1588D0) - the unsigned bound and the guard jump come from size_t.
11. **rand at SPR 0x15C written with the SPR() word** (`SPR(u32,0x15C) = SPR(u32,0x15C) *
   0x41C64E6D + 12345; return (SPR(u32,0x15C) >> 16) & 0xFFFF;`) - a local `u32 *seed` made
   0x152480 materialise the address (lui+ori); all other users match either form.
12. Small ones: `abs.s` via inline asm like fminf_ee (`fabsf_ee`, 0x158270); a pointer to a
   record far into a big global (`&D_004E5BE0.e[i]`, offset 0xFD60) gives `ori at,0xFD60;
   addu` (0x152B30) while `((Big *)&D)->e[i].data[k]` gives `lui 1; lbu -0x1F5` (0x154180);
   element pointer in an inner block (`Mot20 *e = &t->f08[id];`) fixed 0x152230;
   `if (25.0f <= x) return;` for `c.le.s 25,x; bc1t`.

## 5. Types and prototypes other units will need

- `Chara` (include/types.h) needs many more fields; the staging file's `Ch` is the layout
  found here (0x40 Vec, 0x50 Vec rot (.y = facing), 0x60 f32, 0x70/0x80/0x90/0xA0/0xB0/0xC0
  Vec, 0x110 MotSet *, 0x114 Ch *, 0x118 kind, 0x11C, 0x13C flags, 0x148/0x14A u16,
  0x14D/0x14E/0x154/0x157/0x159/0x15A/0x15B u8, 0x15C u16, 0x15E s16, 0x160 int, 0x164 f32,
  0x172/0x174 u16, 0x178 s16, 0x17E/0x17F/0x182 u8, 0x188 u16, 0x190/0x194 s16,
  bit bytes 0x198/0x19C/0x19D/0x19E/0x19F, 0x1B4 ptr, 0x1B8 s16, 0x1D0 Vec, 0x1E0 Mov).
  Merge into types.h when this unit becomes C (types.h Chara.f28C = Mov.fAC).
- `Mov` (o + 0x1E0, 0xB0): v00/v10 (knock-back dir)/v20 Vec, f30 Act * current action,
  f34 previous action, f3C, f44, f48 speed, f4C, f58 facing angle, f80 s16[6] effect ids,
  f90 Ch * lock-on target, f94/f95/f96 u8, bit byte 0x9C (b9C_0..7), fA0/fA4 grab link
  (holder/held), fA8/fAC.
- `Act` (current action record): f00 u16 id, f06 s16, f14 Atk *, f18/f1C flags.
- `MotSet` (o->f110): f04 -> counts, f08 Mot20[] by action id (f02 0xFFFF = none, f18/f1C
  flags), f0C Mot30[] remap list (f26 -> f02), f1C u8 character id (0x3A special).
- `HitPrm`: f08/f09/f0A/f0B s8, f0C/f0E/f10 u16 action ids, f14 s8.
- `Eff` (pool D_004BD2F0, 0xC0): f20/f30 Vec, bit byte 0x8C. `func_001776A0()` returns a free one.
- `void func_00156EB0(Ch *o, u16 id)` (u16 is load-bearing, idiom 4);
  `int func_001513A0(Ch *, Ch *, u16)`; `void func_002EB0E0(u8 side, int id)`;
  `void func_002EADC0(int side, int id)`; `int func_001D76B0(Ch *, Ch *, Atk *, Vec *)`;
  `void func_001FAA80(Trace *)` (SecretsScene.c, work block 0x40 bytes: f00/f04 Vec *, f08 Ch *,
  f0C f32, f10 int, f14 f32, f18 u8 result).
- D_0051F8A0 is ModelManager.c's MdlRes[64] (0x150 each); 0x152080 takes `&r->o130[1]`.

## 6. Name suggestions

- func_00156EB0 `ChrSetAction(Ch *, u16 id)` - high (every caller passes an action id; looks
  the id up in MotSet f08 and returns if 0xFFFF).
- func_00137080 `atan2f(x, z)`-like - medium (result stored as facing angle mv->f58).
- func_001513A0 "side of attacker" (returns 1 if p is to the left) - medium.
- func_00158270 lock-on angle check - medium; func_00158460 / func_00158600 effect slot
  add / flush - medium; func_00155610 grab start, func_00153420 grab pair set-up - low/medium.
- func_0015E9D0 maps an id to a sound/voice number (+0x100 / +0x1D8 / +0x664) - medium.

## 7. Throughput and what remains

Throughput: 53 functions attempted in one session (50 matched, 3 parked), about
130 compile runs; the bulk of the time went to (1) building the shared types (the
character struct, Mov, MotSet, HitPrm), which made the later functions mostly first-try, (2) one
prototype width hunt (func_00156EB0 u16, 7 runs on 0x151020 that fixed 0x154180 too), (3) C
details of the parked three. Reading the asm and writing a first version was the main cost per
function; VU0 blocks cost nothing extra.

Remaining in the unit (19 functions, 44,640 bytes), smallest first:
0x1589F0 0x350 VU0, 0x1516C0 0x370 VU0, 0x157F00 0x370 VU0, 0x153B50 0x380 VU0, 0x156AF0 0x3C0, 0x153770 0x3E0 VU0, 0x15C240 0x400, 0x151C00 0x480, 0x155830 0x530 VU0, 0x159340 0x600 VU0, 0x152DA0 0x680 VU0, 0x156450 0x6A0, 0x15DF70 0xA60, 0x15EE50 0xD20 VU0, 0x156EB0 0xD40 VU0, 0x154380 0x1290 VU0, 0x15AEF0 0x1350, 0x159A80 0x1470 VU0, 0x15C640 0x1930 VU0.
Notes for the next agent: 0x1589F0 starts with an initialised local Vec copied from .data
(D_00362E50, `lq` + four `swc1` + `sq` - an aggregate initialiser), 0x157F00 has a
`MIN(s16, 0)`-like inline on D_004E5BE0.e[] fields (bgez + dsll32/dsra32 16) used twice; the
big ones (0x156EB0 action setter 0xD40, 0x154380, 0x159A80, 0x15AEF0, 0x15C640) need m2c
control flow first. Keep `Mov *mv = &o->m;` as the first local everywhere; check callee
parameter widths (u8/u16/u32) before tuning registers.
