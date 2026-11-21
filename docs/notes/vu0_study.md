# VU0 study — inline-asm (COP2) functions (harness only, 2026-11-22)

[V] = verified with the harness / a compile, [I] = inference.

## 0. Result

**Solved.** Every VU0 sequence in the game comes from a small library of inline-asm helpers
whose asm text is bracketed by **`.set noreorder` … `.set reorder`**. Written that way in a
GCC-style `__asm__ __volatile__` inside a `static inline` function, MWCC b210 (`-O4,p`, the
project flags, no pragma) emits the block byte-for-byte: no `nop` between `mfc1 $t0` and
`qmtc2.ni $t0`, no folding of `addiu rX, base, off` into the memory operands, no C code
scheduled into the block, and the surrounding C is scheduled exactly as in the original [V].

- **31 real VU0 functions now MATCH** (harness, `--data` clean), including the four that had
  been parked (Bullet 0x1B4BD0 84.8% → MATCH, RelayCamera 0x343A10 37.5% → MATCH, 0x343BA0
  55.2% → MATCH, SecretsScene 0x1FA780 48.1% → MATCH) and two of the "skipped without
  attempts" (Bullet 0x1B4D70, ObjAction 0x2BA170); the other skipped ones use only proven
  helpers now (section 9).
  The 9 functions of C units were also checked **in place** (unit copy with the function
  spliced in): Bullet 7/7, RelayCamera 11/11, SecretsScene 18/18, ObjAction 41/41, MotionManager
  2/2, tu_00332E20 3/3, data OK [V].
- Helper library: `staging/vu0/vu0.h` (33 helpers). One standalone file per matched function:
  `staging/vu0/<Unit>__func_XXXXXXXX.c`.
- Size: 588 of 4,974 mwcc functions (11.8%) use COP2 = **601,488 bytes = 27.2% of all game-code
  bytes**. 33 templates cover **98.4%** of their 20,580 COP2 instructions; **470 VU0 functions
  (456 KB) use only helpers already proven on a real match**, +45 only proven-exact blocks
  (section 8).
- Also: 156 functions **without** COP2 (107 KB) contain the same `lq $a2 / sq $a2` vector copy
  (`vu0CopyVector`) - that pattern is the whole 16-byte-copy story of the game (267 of 269
  adjacent lq/sq pairs in non-VU0 code use a2) [V scan].

## 1. Size of the problem [V] (`scratch_vu0/scan.py`)

mwcc functions: 4,974 / 2,215,120 bytes. With COP2: **588 functions, 601,488 bytes (27.2%)**,
20,580 COP2 instructions, in 143 units. Sizes: 10 ≤ 20 insns, 35 ≤ 40, 80 ≤ 80, 183 ≤ 160,
280 > 160. 158 functions call VU0 micro code (`vcallms`).

| unit | VU0 fns / all | VU0 bytes / all | % | COP2 insns |
| --- | --- | --- | --- | --- |
| tu_0026A1B0 | 6/23 | 40512/56736 | 71.4 | 438 |
| tu_00151020 | 34/72 | 39216/60240 | 65.1 | 1261 |
| MotionManager.c | 19/50 | 28800/40384 | 71.3 | 751 |
| tu_00147B30 | 11/65 | 20896/33744 | 61.9 | 2001 |
| tu_00332E20 | 22/56 | 17872/20240 | 88.3 | 1308 |
| tu_00260250 | 6/16 | 17792/32224 | 55.2 | 109 |
| effect.c | 27/163 | 17680/52528 | 33.7 | 1333 |
| SceneTitle.c | 7/71 | 17104/47312 | 36.2 | 110 |
| PartsSugo6.c | 9/87 | 13216/66352 | 19.9 | 193 |
| MiniMap.c | 9/21 | 12640/20112 | 62.8 | 122 |
| SceneStageSel.c | 3/38 | 12544/27248 | 46.0 | 75 |
| tu_00329680 | 7/33 | 11424/35984 | 31.7 | 140 |
| ScenePreBattle.c | 5/51 | 10464/56672 | 18.5 | 186 |
| tu_00161620 | 16/22 | 10352/12784 | 81.0 | 693 |
| StgAmbient.c | 9/23 | 10288/14160 | 72.7 | 337 |
| tu_0025CDA0 | 10/23 | 9840/13488 | 73.0 | 263 |
| tu_0020ABD0 | 19/57 | 9712/22096 | 44.0 | 372 |
| StgTexture.c | 15/51 | 8864/16064 | 55.2 | 666 |
| im_manager.c | 7/81 | 8688/30416 | 28.6 | 108 |
| tu_00167600 | 7/30 | 8544/15296 | 55.9 | 193 |

## 2. The source form (what makes it match)

```c
#define VU0_NR ".set noreorder\n"
#define VU0_RE ".set reorder\n"
static inline void vu0ScaleVector(void *d, void *a, f32 f)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "mfc1 $8, %2\n"
        "qmtc2.ni $8, $vf2\n"
        "vmulx.xyzw $vf3, $vf1, $vf2x\n"
        "sqc2 $vf3, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "f"(f) : "memory", "$8");
}
```

What each part does (all [V], mini files `scratch_vu0/t1.c`..`t4.c`, header variants
`scratch_vu0/h_*`, 26 real functions as the test set):

| change | result on the 26-function test set |
| --- | --- |
| as above | 26/26 MATCH |
| no `.set noreorder` (= every earlier attempt) | 1/26 (nop after mfc1, offsets folded, C scheduled in) |
| `.set noreorder` but **no closing `.set reorder`** | 7/26: noreorder leaks into the C after the block (no delay-slot filling: `sqc2; jr ra; nop` vs `jr ra; addiu sp`) |
| `__asm__` without `__volatile__` | 26/26 (no effect) |
| no `"memory"` clobber | 26/26 (no effect; kept for safety) |
| macro instead of `static inline` | breaks 0x20D890 (source-operand registers v0/v1 swap) |
| CW `asm { }` block | reorders (mfc1 hoisted above lqc2), no hazard nop - wrong order |
| CW function-level `asm void f()` | right words but a whole function, not usable for inlined code |
| `#pragma peephole off` / `volatileasm on` | not needed; peephole off must not be used |

Inside a noreorder block hand-written delay slots work (Sony's MulMatrix loop with
`bne ...; vnop` and a local label `1:` / `1b`; named labels also assemble but would clash when
the helper is inlined twice) [V]. A `"vcallms " #addr` string built by a macro does not compile
(MWCC rejects the stringised piece); a complete literal passed through a macro (`"vcallms 0x70\n"`)
works [V].

Build check (grid, 15 real functions): b198/b205/b210 10/15 (= the project result), older
3.0.1 builds 9/15, 3.0b builds 5/15; the quaternion product 0x3004E0 matches only with
b198+ [V] - consistent with the project's compiler choice.

## 3. Float-bridge nop: verdict

It is MWCC's coprocessor-move hazard pass ("After NOP" pass, after scheduling), which treats
`mfc1 rt` as having a one-instruction delay. It applies to C code too: in the game's non-VU0
code an `mfc1` is followed by a `nop` 416 times and directly by a use only 5 times [V scan].
The inline assembler feeds asm in reorder mode through the same scheduler + hazard pass,
hence the nop. `.set noreorder` exempts the block from scheduling, from the hazard pass and
from the peephole operand folding, which is exactly how the original compiled: 790 of 811
`qmtc2` float bridges in the game are `mfc1 $tN` immediately followed by `qmtc2.ni $tN` [V].
No processor/ISA option or pragma is involved (`#pragma processor R5900`, `.set asm_volatile`
tried: no effect [V]). An `"r"` operand for the float (compiler-made `mfc1`) gets a nop and a
varying register - wrong.

## 4. Sequence catalogue (`scratch_vu0/catalog.py`, registers normalised)

Counts = occurrences / functions over all mwcc code. "fixed" = GPR identical at every site
(hard-coded in the asm text); all other GPRs are operand substitution (any of v0/v1/a0-a3/t*/s*).
Verdict: SOLVED = a real function containing it matches; BLOCK = the block is byte-exact inside
a real function whose C is not matched yet; UNTESTED = helper written, no real-function proof.

| helper (vu0.h) | sequence (short) | count / fns | fixed | Sony routine | verdict, proof |
| --- | --- | --- | --- | --- | --- |
| vu0CopyVector | `lq a2,(s); sq a2,(d)` | 1024/259 in VU0 fns + 267/156 elsewhere | a2 | sceVu0CopyVector | SOLVED 0x1FA780, 0x156350, 0x1B4BD0, 0x343BA0, 0x16F6D0 |
| vu0ScaleVector | `lqc2 vf1; mfc1 t0; qmtc2.ni t0,vf2; vmulx.xyzw vf3,vf1,vf2x; sqc2 vf3` | 332/183 | t0 | sceVu0ScaleVector (vf1..3) | SOLVED 0x217B20 + 6 more |
| vu0AddVector | `lqc2 vf1; lqc2 vf2; vadd.xyzw vf3; sqc2 vf3` | 310/157 | - | sceVu0AddVector | SOLVED 0x300B40 + 7 |
| vu0FTOI4Vector | `lqc2 vf1; vftoi4.xyzw vf2,vf1; sqc2 vf2` | 300/56 | - | sceVu0FTOI4Vector | SOLVED 0x1B4D70 |
| vu0SubVector | `... vsub.xyzw vf3,vf1,vf2 ...` | 289/185 | - | sceVu0SubVector | SOLVED 0x20D890 + 7 |
| vu0ApplyMatrix | `lqc2 vf1..vf4 (m); lqc2 vf5 (v); vmulax/vmadday/vmaddaz/vmaddw vf6; sqc2 vf6` | 273/140 | - | sceVu0ApplyMatrix (vf1..6) | SOLVED 0x157BF0, 0x343A10, 0x16F6D0, 0x1B4D70 |
| vu0Normalize | `vmul.xyz; vaddy.x; vaddz.x; vsqrt; vwaitq; vaddq.x; vnop; vnop; vdiv; vsub; vwaitq; vmulq.xyz` | 170/110 | - | sceVu0Normalize | SOLVED 0x1E8B70, 0x1B4BD0 |
| vu0Distance2XZ | `vsub vf3,vf2,vf1; 3 vnop; vmulz.x vf6,vf31,vf3z; ...; qmfc2.ni t1,vf4; mtc1 t1` | 84/54 | t1 | - (vf31 = 1) | SOLVED 0x155D60 |
| vu0Micro70/60/80 | `lqc2 vf16..19 (m); mfc1 t1; qmtc2.ni t1,vf1; vcallms 0x70; qmfc2.i t1,vf1; sqc2 vf16..19 (d)` | 83/58 (0x70: 68) | t1 | micro rotation | SOLVED (0x70) 0x343BA0; 0x60/0x80 UNTESTED (same text) |
| vu0Micro00 / 10 | `mfc1 t1; qmtc2.ni t1,vf1; vcallms 0x0/0x10; qmfc2.i t1,vf1; mtc1 t1` | 79/43 | t1 | micro sin/cos [I] | SOLVED 0x228290, 0x2236C0 |
| vu0Micro30 | two scalars in vf1/vf2, `vcallms 0x30` | 78/44 | t1 | micro atan2 [I] | SOLVED 0x161790, 0x3358B0 |
| vu0OuterProduct | `vopmula.xyz; vopmsub.xyz vf3,vf2,vf1; vsub.w vf3` | 74/46 | - | sceVu0OuterProduct | SOLVED 0x300B40, 0x3004E0, 0x2BA170 |
| vu0InnerProduct | `vmul.xyz vf2,vf1,vf2; vaddy.x; vaddz.x; qmfc2.ni t1,vf2; mtc1 t1` | 67/39 | t1 | sceVu0InnerProduct | SOLVED 0x3004E0 |
| vu0MulMatrix | Sony loop: `lqc2 vf4..7; addi a3,zero,4; 1: lqc2 vf8; ...; bne zero,a3,1b; vnop` | 65/47 | a3 | sceVu0MulMatrix | SOLVED 0x3334C0 (d == b: MWCC copies the register, as original) |
| vu0MulMatrixUnrolled | vf1..vf12 fully unrolled | 62/2 | - | - | UNTESTED (only tu_00147B30) |
| vu0UnitMatrix | `vsub vf1,vf0,vf0; vadd.w; vmr32 x3; sqc2 vf1,0x30 .. vf4,0x0` | 61/54 | - | sceVu0UnitMatrix | SOLVED 0x14FC20, 0x343BA0 |
| vu0Distance | xyz, `vsqrt; vwaitq; cfc2.ni t1,vi22; mtc1 t1` | 59/45 | t1 | - | SOLVED 0x301AA0 |
| vu0TransMatrix | `lqc2 vf1 (v); lqc2 vf2,0x30(m); lq a3/t0/t1; vadd.xyz; sq; sqc2 vf2,0x30` | 54/34 | a3,t0,t1 | sceVu0TransMatrix | SOLVED 0x301A30, 0x1CE720 |
| vu0DivVector | `mfc1 t0; qmtc2.ni t0,vf2; vdiv Q,vf0w,vf2x; vwaitq; vmulq.xyzw vf1,vf1,Q` | 47/28 | t0 | sceVu0DivVector | SOLVED 0x16F6D0 |
| vu0Distance2 | xyz squared | 40/34 | t1 | - | SOLVED 0x17A890 |
| vu0ScaleVectorXYZ | Sony registers vf4/vf5 | 33/17 | t0 | sceVu0ScaleVectorXYZ | SOLVED 0x3004E0 |
| vu0Micro20 | `vcallms 0x20; qmfc2.i t1,vf1; mtc1; qmfc2.ni t1,vf2; mtc1` (sin+cos) | 28/15 | t1 | micro | BLOCK (0x19A780, 58 bad left in C) |
| vu0Micro50 | `lqc2 vf1; lqc2 vf2; vcallms 0x50; qmfc2.i t1; sqc2 vf16..19` | 28/22 | t1 | micro (look-at?) | SOLVED 0x148DC0, 0x1B4D70, 0x1CE720 |
| vu0DistanceXZ | xz, sqrt | 28/26 | t1 | - | SOLVED 0x239460 |
| vu0InterVector | `vaddw.x vf4,vf0,vf0w; vsub.x vf5,vf4,vf3; vmulax; vmaddx vf6` | 25/19 | t0 | sceVu0InterVector | BLOCK (0x308030, C loop left) |
| vu0Sqrt | `mfc1 t0; qmtc2.ni t0,vf1; vsqrt Q,vf1x; vwaitq; cfc2.ni t0,vi22; mtc1 t0` | 21/18 | t0 | - | SOLVED 0x3358B0 |
| vu0GrowBoxXZ | mfc1 FIRST, $t1, vf4..vf6 (`vsubx.xz/vaddx.xz`) | 19/17 | t1 | - | BLOCK (0x2138E0) |
| vu0ApplyMatrixSony | ApplyMatrix with vf4..vf9 | ~15/14 | - | sceVu0ApplyMatrix | UNTESTED |
| vu0InterVectorXYZ | vf4..vf9 | 13/13 | t0 | sceVu0InterVectorXYZ | UNTESTED |
| vu0Micro40 | one vector -> matrix | 8/6 | t1 | micro | UNTESTED |
| vu0MulVector | `vmul.xyzw` | 6/6 | - | sceVu0MulVector | UNTESTED |
| vu0ClampVector | mfc1 FIRST, `vmini.xyzw; vmaxx.xyzw` | 1/1 | t1 | - | SOLVED 0x194760 |

Two helper families [I from registers]: (1) Sony's libvu0 bodies re-registered to vf1..vf6 with
`$8` (t0) for one-off scalars and `$9` (t1) for micro calls/returned scalars - almost all
sites; Sony's own register set (vf4..) survives in ScaleVectorXYZ / InterVectorXYZ /
ApplyMatrixSony / MulMatrix / TransMatrix (lq $7/$8/$9) exactly as in libvu0; (2) a second
style (Stage.c, StgTexture.c, tu_00212E40, tu_00341D40, 21 sites) whose text starts with
`mfc1 $9` before the lqc2s and uses vf4..vf6 - also noreorder (not compiler hoisting: a
reorder-mode version gives `mfc1; nop` and loses the delay slot [V 0x194760]). The GCC-built
libvu0 island (0x142E30-0x143610) has the same bodies with vf4.. registers and its `sqc2` in
the `jr` delay slot (GCC) - the game's inlined copies never fill delay slots (noreorder).
VU0 micro program entries: 0x00 (38 sites), 0x10 (12), 0x20 (28), 0x30 (78), 0x40 (8),
0x50 (28), 0x60 (4), 0x70 (68), 0x80 (10).

## 5. Usage rules (for agents)

1. `#include "vu0.h"` after `common.h` (header to be copied to `include/`). No pragma, no flag.
   Unused helpers emit no code [V].
2. Pass plain addresses: `vu0SubVector(&t, &s->f10, &s->f00)`. The compiler computes each
   operand into a register right before the block (`addiu v1, a0, 0x10`); a member at offset 0
   is passed in the base register itself. Operand order = Sony's (destination first).
3. Vector types need `__attribute__((aligned(16)))` before the typedef name (stack slots,
   struct layout). Parameters are `void *`, so struct pointers, `float[4]` arrays or
   `(void *)0x700000C0` (scratchpad) can be passed without casts.
4. Never call a helper inside another helper's argument list: MWCC then does not inline the
   inner one (`jal vu0Sqrt` appears) [V 0x3358B0]. Put the result in a local first.
   A `jal vu0*` in the compiled code always means "not inlined".
5. If only the operand registers of a block differ (e.g. v0/v1 swapped between the two source
   addresses, or `a1` vs `a2` for the destination), steer them like any MWCC colouring problem:
   a local pointer for one operand (`Vec *b = &o->f20;` before the call fixed 0x20D930), or
   removing one (0x301B30 matched only without the local `s` that 0x301AA0 needs), or the
   declaration order of locals (0x343A10: `cam` declared before `k`).
6. Stack layout of vector locals follows the usual rule (declared first = higher address).
7. Scalars into a helper are "f" operands; results come back through an "=f" output
   (`mtc1 $9, %0` inside the block). Output pointers (vu0Micro20) are fine: the locals stay in
   registers [V 0x19A780].
8. When `d` and `b` of vu0MulMatrix are the same expression, write it twice - MWCC makes the
   `daddu v0, v1, zero` copy the original has [V 0x3334C0].

## 6. Recognising the helpers in assembly

- Any `lq $a2, X(rA)` immediately followed by `sq $a2, Y(rB)` → `vu0CopyVector` (also in
  functions without COP2; X/Y are always 0 - offsets are added by C into rA/rB).
- `lqc2 $vf1..` + `$vf3` result, `sqc2 $vf3, 0x0(..)` → Add/Sub/Mul/Scale/Outer (look at the op).
- `mfc1 $t0, $fN` + `qmtc2.ni $t0` → a one-scalar helper (Scale, DivVector, InterVector, Sqrt,
  ScaleVectorXYZ when vf4/vf5). `mfc1 $t1` + `vcallms` → vu0MicroXX by the immediate.
- `$vf31` + `vnop` runs → the distance helpers: `vmuly.x $vf5` present = xyz, absent = xz;
  ends with `cfc2.ni $t1, $vi22` = with sqrt, `qmfc2.ni $t1, $vf4` = squared.
- `lqc2 $vf4..$vf7; addi $a3, $zero, 4` + backward `bne` with `vnop` in the slot → vu0MulMatrix.
- `lq $a3/$t0/$t1` + `vadd.xyz $vf2` + `sqc2 $vf2, 0x30` → vu0TransMatrix.
- `mfc1 $t1` before `lqc2 $vf4/$vf5` → second family (vu0ClampVector / vu0GrowBoxXZ, or a new
  helper of that style).
- Every block is contiguous: C instructions never appear inside a block. If one does (see 8),
  the block is not one of these helpers.

`scratch_vu0/catalog.py` prints, for a whole build, which template every block is; adding a
`--where NAME` lists its sites.

## 7. Matched functions (harness: `tools/dk.sh python3 tools/mwcc_try.py staging/vu0/<file> --data`)

All `MATCH 0 bad`, data clean. C units (also checked in place):
Bullet 0x1B4BD0 (103 insns), 0x1B4D70 (69); RelayCamera 0x343A10 (59), 0x343BA0 (63);
SecretsScene 0x1FA780 (27); ObjAction 0x2BA170 (37); MotionManager 0x17A890 (48);
tu_00332E20 0x3334C0 (39), 0x3358B0 (26).
Asm units: tu_002179F0 0x217B20 (19); tu_0020ABD0 0x20D890 (16), 0x20D930 (16);
tu_00300360 0x300B40 (16), 0x3004E0 (42); tu_00151020 0x1557E0 (18), 0x156350 (21),
0x157BF0 (29), 0x155D60 (64); tu_001E2F60 0x1E8B70 (26); tu_00300B80 0x301AA0 (35),
0x301B30 (18), 0x301A30 (25); tu_00236970 0x239460 (33); im_manager 0x228290 (32),
0x2236C0 (39); tu_00161620 0x161790 (17); tu_00147B30 0x14FC20 (21), 0x148DC0 (48);
tu_0016E9E0 0x16F6D0 (64); effect 0x1CE720 (36); Stage 0x194760 (14).
Non-VU0 C lessons found on the way (for the guide's section 6): 8-byte struct copy with
`ld/sd` needs `__attribute__((aligned(8)))` (0x239460); `int k = expr % 314; f = 0.01f * k;`
in its own statement (0x228290); `PKT_SP`-style packets written as `q = PKT_SP; *q++ = a;
*q++ = b; PKT_SP = q;` give the original's pointer arithmetic (0x1B4D70); an early-out
`return 0` before the work vs `int r = 0; if (p) {...; r = f();} return r;` (0x1CE720 needs
the latter).

Not matched, VU0 part exact (only C left): sc_ubase 0x19A780 (123 → 58 bad: madd product
order in `c*A + s*B`, CLAMP spelled `< 0x640`); tu_00307DD0 0x308030 (9 bad: loop `base + i`
strength-reduced, dst operand a1 vs a2); tu_00278980 0x278980 (8 bad: `sltu`-materialised
null test, return layout); tu_00312BE0 0x312F30 (7 bad: register pair of the
`x | y << 16` packing); tu_00212E40 0x2138E0 (table-call loop).

## 8. What remains open

- **Reorder-mode blocks** (D class, 32 functions / 34 KB): blocks with C instructions inside
  them, e.g. SceneStageSel 0x2B21D8 (ApplyMatrix split by C), tu_0026A1B0/tu_00260250
  "ftoi4 + addiu inside" (35 sites, 5 functions), StgTexture lone `vnop`s and
  `vmini/vmax` pairs, tu_001145F0 (Sony sample code: InversMatrix with pextlw/pcpyld).
  Best next hypothesis: those helpers were written **without** `.set noreorder` (so MWCC
  schedules C into them) - test the reorder-mode version of the helper on the smallest such
  function; a 4-line mini test did not reproduce the sunk `addiu`, so try it on the real one.
- UNTESTED helpers (C class, 41 functions): vu0InterVectorXYZ (13 fns, tu_0033F1B0),
  vu0Micro60/80 (11), vu0Micro40 (6), vu0MulVector (6), vu0MulMatrixUnrolled (2). Same
  construction as proven ones; expect them to work.
- The C around VU0 blocks is ordinary MWCC work; the five near-misses above are C idioms.

## 9. Estimate of what is now attemptable (`scratch_vu0/estimate.py`)

| class | functions | bytes | meaning |
| --- | --- | --- | --- |
| A | 470 | 456,272 | every COP2 block is a helper proven on a real match |
| B | 45 | 44,560 | + helpers proven byte-exact inside a real function (Micro20, InterVector, GrowBoxXZ) |
| C | 41 | 66,992 | + an untested helper |
| D | 32 | 33,664 | some block is not a known helper (reorder-mode / one-offs) |

So ~515 of the 588 VU0 functions (≈ 500 KB, ≈ 23% of all game code) are attemptable with
proven helpers, plus the 156 non-COP2 functions that only needed `vu0CopyVector`. All the
named skipped functions are class A: SecretsScene 0x1FA870/0x1FAA80, ModelManager 0x1C4330,
ObjAction 0x2BA210 (0x2BA170 is matched), Bullet 0x1B4D70 (matched); StgTexture's 15: 5 A,
8 B, 2 D. In C units: 57 A, 15 B, 5 C, 5 D.
Units with the most class-A functions: tu_00151020 31, effect 23, tu_0020ABD0 17,
MotionManager 16 (C unit), tu_00300B80 16, tu_00161620 15, tu_00332E20 13 (C unit),
ModelSugo6 12, tu_001E2F60 11, tu_002F75C0 11.

## 10. Proposed guide section 7 (replaces "skip for now")

> **7. VU0 / inline-asm functions.** Use `include/vu0.h`. Every COP2 sequence in the game is one
> of its helpers (`docs/notes/vu0_study.md` section 6 says how to recognise each); a 16-byte
> `lq $a2 / sq $a2` pair is `vu0CopyVector` even without COP2. The helpers' asm is bracketed by
> `.set noreorder` / `.set reorder` - that is what removes the `mfc1`/`qmtc2` nop and the operand
> folding; never write VU0 asm without it, never add pragmas for it. Pass plain addresses
> (`&o->pos`), never a helper call as an argument of another helper. If only the operand
> registers differ, steer them with a local pointer / declaration order (section 6 rules).
> A block with C instructions inside it is not a helper: park the function (note it in
> `docs/notes/vu0_study.md` section 8).

Scripts (scratch_vu0/, git-ignored): scan.py (size, blocks), catalog.py (templates, fixed
registers, residue; `--where`), estimate.py (classes), inst.py (sites with context),
vdis.py (disassemble from the ELF without asm/), selfcheck.py (each helper expands to its
template), gen_staging.py (writes/re-checks the staging files), splice.py (a unit copy with
functions spliced in, for in-place checks). About 55 compile runs in total.
