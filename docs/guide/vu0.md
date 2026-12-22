# VU0 functions (guide §7 before batch 275)

Reference file of the guide: how a VU0 function is written with `include/vu0.h`. Unchanged text.

Old section numbers (`guide §N`, `section N` in notes, tools and this text) point here:
§0–§3, §8, §9 = the core `docs/decomp_guide.md` (long form: `docs/guide/procedure.md`);
§4 = `docs/guide/conventions.md` + `docs/guide/headers.md`; §5 = `docs/guide/data.md`;
§6 = `docs/guide/idioms.md` (by symptom: `docs/guide/index.md`); §7 = `docs/guide/vu0.md`.

---

## 7. VU0 functions: `include/vu0.h`

A function whose asm uses COP2 (`lqc2`, `sqc2`, `qmtc2`, `qmfc2`, `cfc2`, `vcallms`, any
`v...` macro op) is decompiled like any other; each VU0 block becomes one call of a helper
from `include/vu0.h` (`funcasm.py --unit` marks such functions `VU0`). Background and the
evidence: `docs/notes/vu0_study.md` (70+ functions matched this way, batches 9-10).

**The recipe** (all helpers in `vu0.h` follow it; a new one must too): a `static inline`
function with `void *` parameters, destination first, whose body is one GCC-style
`__asm__ __volatile__("..." : outs : ins : clobbers)` with the text starting with
`".set noreorder\n"` and ending with `".set reorder\n"` (`VU0_NR` / `VU0_RE`). Inside such a
block MWCC does not schedule, does not insert the `mfc1`->`qmtc2` hazard nop and does not
fold `addiu rX, base, off` into the memory operands - exactly like the original. No
pragma and no flag (`#pragma peephole off` must not be used; CW-style `asm {}` and
reorder-mode text reorder the block). Floats are `"f"` operands moved with `mfc1` into the
fixed GPR the original uses (`$8`, or `$9` for micro calls/results); fixed registers and
`"memory"` are clobbers. A macro instead of the inline function swaps operand registers.

**Recognising the blocks** (`vu0_study.md` section 6; the header comment of each helper
gives its exact instruction sequence):

| asm | helper |
| --- | --- |
| `lq $a2, 0(rA)` right before `sq $a2, 0(rB)` (also in functions without COP2) | `vu0CopyVector(dst, src)` |
| `lqc2 vf1/vf2`, `vadd/vsub/vmul.xyzw vf3`, `sqc2 vf3` | `vu0Add/Sub/MulVector` |
| `lqc2 vf1; mfc1 t0; qmtc2.ni t0,vf2; vmulx.xyzw vf3` | `vu0ScaleVector` (vf4/vf5 + `.xyz`: `vu0ScaleVectorXYZ`) |
| `... vdiv Q,vf0w,vf2x; vwaitq; vmulq` | `vu0DivVector` |
| `vmul.xyz vf2,vf1,vf1; vaddy.x; vaddz.x; vsqrt ...; vmulq.xyz vf3` | `vu0Normalize` |
| `vmul.xyz; vaddy.x; vaddz.x; qmfc2.ni t1` | `vu0InnerProduct` |
| `vopmula.xyz; vopmsub.xyz; vsub.w` | `vu0OuterProduct` |
| `lqc2 vf1..vf4, 0..0x30(m); lqc2 vf5; vmulax/vmadday/vmaddaz/vmaddw vf6` | `vu0ApplyMatrix` |
| `vsub vf1,vf0,vf0; vadd.w; vmr32 x3; sqc2 0x30..0` | `vu0UnitMatrix` |
| `lqc2 vf4..vf7; addi a3,zero,4; 1: ...; bne; vnop` | `vu0MulMatrix` |
| the same with `addi a3,zero,3` and a final `sqc2 vf7, 0(d)` | `vu0MulMatrix3` (batch 167; tu_00204B00) |
| `lqc2 vf4; lqc2 vf5; vmini.xyzw vf6, vf4, vf5; sqc2 vf6` | `vu0MinVector` (batch 167) |
| `lq a3/t0/t1; vadd.xyz vf2; sqc2 vf2, 0x30` | `vu0TransMatrix` |
| `lq a2/a3/t0/t1, 0..0x30(s)` then four `sq` (no COP2) | `vu0CopyMatrix` (batch 10) |
| `vftoi4.xyzw vf2, vf1` | `vu0FTOI4Vector` |
| `$vf31` + runs of `vnop` | distance helpers: `vmuly.x vf5` present = xyz, absent = xz; `cfc2.ni t1,vi22` at the end = with sqrt, `qmfc2.ni t1,vf4` = squared; `vmuly.x vf6, vf31, vf3y` + `vmaddy.x` (y where xz has z) = `vu0Distance2XY` (batch 82/83, Weapon 0x16C420) |
| `mfc1 t0; qmtc2.ni t0,vf1; vsqrt; vwaitq; cfc2.ni t0,vi22` | `vu0Sqrt` |
| `mfc1 t1; qmtc2.ni t1,vf1; ...; vcallms N` | `vu0MicroN` by the immediate (00/10/20/30 scalars, 40/50 vectors -> matrix, 60/70/80 matrix rotate) |
| `mfc1 t1` *before* `lqc2 vf4/vf5` | second family: `vu0ClampVector`, `vu0GrowBoxXZ` |
| `lq t0/t1/t2, 0..0x20(s); lqc2 vf1, 0x30(s); ... pextlw/pextuw/pcpyld ...; qmtc2.ni vf3-vf5; vmulax/vmadday/vmaddz.xyz vf1` | `vu0InversMatrix` (batch 13, Sony's sceVu0InversMatrix) |

`vu0MulMatrix` lists its operands in Sony's order (`"r"(d), "r"(b), "r"(a)`, batch 13): MWCC
evaluates asm operands in list order, so the original computes `b` before `a`
(`daddu a0,s0; addiu v1,s0,0x40`, MotionManager 0x17A1F0).

A sequence with no helper: add one at the END of `vu0.h` in the same form, with a comment
giving the instruction sequence and the function it was proven on.

**Usage rules**
- Pass plain addresses (`&o->pos`, `&local`, `(void *)0x700000C0` for scratchpad vectors);
  arguments are evaluated in operand order, destination first. A member at offset 0 is
  passed in the base register itself.
- Never pass a helper call as an argument of another helper: the inner one is then not
  inlined (`jal vu0Sqrt`). Use a local: `s = vu0Sqrt(x); r = vu0Micro30(t, s);`.
- Helpers called from inside another (non-static `inline`) function that is itself used twice
  were not inlined either (`jal vu0Normalize`, `jal vu0ScaleVector`; tu_00151020 0x153B50):
  write such a duplicated block out at each place (a `#define` of the block also works).
- **Depth-1 rule (batch 80): in a LARGE function (~0x500 bytes and more) a vu0.h helper inside a
  `static inline` is called, not inlined** - also helpers without an `"=f"` output, and also when
  the inline is used once. ScenePreBattle 0x2D7320: a `static inline` with func_002CEE80's body got
  vu0CopyVector inlined but `jal vu0ApplyMatrix` / `jal vu0ScaleVector`; the same text as a macro
  (`PB_PROJ`) matched. A plain-C inline that calls another inline was not expanded either. Write
  every vu0.h call of a large function in its body or through a `#define` of the block. (In a
  small function the nesting works - func_002CEE80 itself.) Add `#include "vu0.h"` where the unit
  lacks it (SceneCharaSel.c has it since batch 81, SceneStageSel.c since batch 85;
  StatePreBattle.c, SceneTitle.c do not yet - no name clashes with vu0.h there).
  A third way, batch 309: the inline stays and holds the helper's asm as a statement macro (`VU0_MULMATRIXUNROLLED` in t147_mtx,
  30 copies in func_00149B00, 0x3C60 bytes).
- **A helper with an `"=f"` output (every float-returning helper: vu0Distance*, vu0Sqrt,
  vu0InnerProduct, vu0Micro30 ...) is NEVER inlined inside another inline function** - static
  or not, used once or twice, straight-line or not, also when rewritten to return through a
  pointer (batch 20 test on 0x155830: `jal vu0Distance2XZ` / `jal vu0Sqrt`; vu0AddVector, which
  has no output, was inlined in the same position; im_manager's static wrappers work because
  vu0FTOI4Vector has no output). Inside such a wrapper write the asm as a statement macro:
  `VU0_DISTANCE2XZ(d, &a->f20, SPR_VEC);` (end of vu0.h; copy its form for other helpers).
- *A pointer the original keeps in a register but MWCC folds* (original: `addiu a0, s0, 0xD0`
  before a test, `addiu v1, a0, 0x20` for a VU0 operand, while the test itself reads
  `0xE8(s0)`): pass it through an identity inline inside the wrapper, `Gnd *a = vp(g);`
  (`static inline void *vp(void *a) { return a; }`) and use `&a->f20` in the block. The order
  of the wrapper's locals then decides the argument registers (`E80 *s` before `Gnd *a` gave
  a0 = g, a1 = s; 0x155830).
- A local vector initialised from its `.data` template with BOTH an `lq/sq` block copy and
  one or two element-wise `lwc1/swc1` copies into the same slot: solved (batch 68), the
  3-member union of §6 "Template double copy" (0x1589F0 and four others match). The three-copy
  **4 x 4 matrix** shape (`lq/sq` of all rows, `sq` row 0 again + `lwc1/swc1` of rows 1-3, then
  all 16 words element-wise **with fresh loads**) is solved too (batch 108): §6 "Matrix template
  copy", shapes A and B (ScenePreBattle 0x2D48F0 matches, batch 109).
- Vector types need 16-byte alignment: `typedef struct { f32 x, y, z, w; }
  __attribute__((aligned(16))) Vec;` (attribute before the name).
- Only the helper's operand registers differ? Steer them like any register-allocation
  issue (section 6): a local pointer for one operand (`Vec *b = &o->f20;`), removing such a
  local, declaration order.
- The C around the blocks is ordinary MWCC work (section 6 idioms apply).
- Operand registers swapped (`lqc2 vf1, 0(v1)` where the original has v0): a local pointer
  for one operand fixed it every time in batch 10 (`T33Vec *q = &r[1]; vu0SubVector(&d, q, r);`
  0x332E70; `u8 *v = q + 0x10;` for TransMatrix's vector, 0x335920; `Vec *b = &o->f20;` 0x20D930).
- `vu0InnerProduct` initialises its result (`f32 r = 0.0f;`): MWCC keeps that dead zero when the
  caller uses 0.0f later and places its `mtc1 $zero` before the block (0x2BA210). If a
  `mtc1 $zero` sits right before another float-returning helper's block, try the same there.
- A static callee keeps FPRs too: the original kept f5-f8 / a2 / a3 live across calls of two
  small static functions (SceneLoading 0x354200 / 0x354240 made `static`, 0x3542E0).
- Scratchpad work areas: `#define SPR_HIT ((SecHit *)0x70000720)` (constant-propagated per
  access like the original); a `SecHit *w = (SecHit *)0x70000720;` local is kept in an s-register.

**Other small asm helpers** (EE FPU, not VU0, same idea): `min.s` / `max.s` / `abs.s` come
from one-instruction inline asm (`fminf_ee` in src/SecretsScene.c, `fabsf_ee` in
src/StgTexture.c). `abs.s` needed `__asm__ __volatile__` (a plain asm was scheduled after the
next constant load); `__fabsf()` goes through double (`fptodp`) - never use it.

**Where we stand** (batch 10): 16 of 21 attempted VU0 functions matched (most in 1-5 runs);
in 4 of the 5 parked ones the helper blocks were exact and only C differed (register
colouring, GS packet / pointer-increment forms); the fifth was too far off to tell. Classes from `scratch_vu0/estimate.py`: A = only proven
helpers, B = + block-exact helpers (now mostly proven), D = park.

**Park on sight**: a VU0 block with ordinary C-generated instructions inside it (a C
`addiu`/`lw`/`sw` between the block's own instructions, a lone `vnop`, `vmini/vmax` pairs
split by C) is not one of the helpers - the study's hypothesis is a helper written without
`.set noreorder`; untested. Put the best attempt in `nonmatching/` and note it.
