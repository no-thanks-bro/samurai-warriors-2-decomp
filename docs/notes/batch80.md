# Batch 80 — study: VU0 pilot in the new units (harness only)

**Summary.** All four pilot members were decompiled; **every vu0.h block assembled byte-exact at the
first compile** in all three units (StateBattle, ScenePreBattle, SceneCharaSel): vu0Distance2XZ,
vu0CopyVector, vu0ApplyMatrix, vu0ScaleVector, vu0Micro00. Everything that did not match at once was
C around the blocks.

- **MATCH, fix files** (2 functions, 0x3D0 + 0x730 = 4,096 bytes):
  StateBattle 0x1D8B50 (`staging/fixes/StateBattle__func_001D8B50.c`, 6 runs) and SceneCharaSel
  0x2AA470 (`staging/fixes/SceneCharaSel__func_002AA470.c`, 2 runs; needs func_002A76E0's
  parameter order changed in src/SceneTitle.c, checked).
- **MATCH once a dependency is C, parked** (2 functions, 0x5A0 + 0x5C0): ScenePreBattle 0x2D7320 /
  0x2D78C0 (`staging/nonmatching/ScenePreBattle/`, 11 + 2 runs). Both match against a unit copy in
  which `func_002D2CF0` is a **static** C function above them; with it asm (as now) 98.6% each, the
  same 7 instructions.
- Answer to the queue's question: the remaining VU0 functions are **ordinary large-function work**,
  with three rules (below: depth-1 blocks, `#include "vu0.h"`, same-unit asm callees).

Nothing in `src/`, `include/`, `config/` or `tools/` changed. Unit copies and a header snapshot in
`scratch_vu0/b80/` (git-ignored): the real-build agents edited `include/types.h` while this ran
(batch 77, then 79), so every harness run used `-I scratch_vu0/b80/inc` (a copy of `include/*.h`;
mwcc_try's `-I` dirs come before `include/`). The final checks were repeated against the live
`src/` files (commit ca291a2, batch 79's working-tree types.h): same results.

## Per function

| address | size | unit | runs | result | what made it match / the residual |
|---|---|---|---|---|---|
| 0x1D8B50 | 0x3D0 | StateBattle | 6 | **MATCH** | `QVec v = {0};` (the NULL-tested byte clear loop); `(u32)i` for D_004E5BE0.e[i] / CH(i) (no IVs); the second stick read `btl_ly((u32)k)` (address recomputed, no CSE); the bit-3 byte pointer formed before padn_ok |
| 0x2AA470 | 0x730 | SceneCharaSel | 2 | **MATCH** | func_002A76E0's prototype with the floats before the trailing ints (jal delay slot = `addiu t0, 2`) |
| 0x2D7320 | 0x5A0 | ScenePreBattle | 11 | parked: MATCH with static C func_002D2CF0; 98.6% now | VU0 projection written at depth 1 (macro); `if (d \|\| rec.b2) return;`; decl order; `(int)` cell bytes; `pp = q;` in both arms (kept in a1 across the static callee) |
| 0x2D78C0 | 0x5C0 | ScenePreBattle | 2 | parked: same | stamped from 0x2D7320 (n1B9 / f198, func_00146F10, the 0x84 & 0x8000 test, x - 0x18, arg 0) |

Runs: 21 variant runs on the four functions (6 + 11 + 2 + 2), 5 `tools/od.sh` minimal tests (the
clear-loop question), and about 15 single-version views / checks (diffs, fix-file checks, `--data`
of the patched unit copies, the SceneTitle reorder check). Per-function caps kept (8 / 12).

## (a) The VU0 blocks: which vu0.h forms work

All as written in vu0.h, no change to the header:

| helper | where | operand registers |
|---|---|---|
| vu0Distance2XZ | 0x1D8B50: `(&v, (void *)0x700000C0)`, `!(d <= 0.0001f)` | a = v1 (stack vector), b = v0 (scratchpad), result f1 |
| vu0CopyVector, vu0ApplyMatrix, vu0ScaleVector | 0x2D7320 / 0x2D78C0: func_002CEE80's body inlined (`(u8 *)D_0039C4C0 + 0x100` matrix, `1.0f / out.w`) | as in the matched func_002CEE80 |
| vu0Micro00 | 0x2AA470 twice: `vu0Micro00(0.05235988f * (f32)w->f1DB)` (pi/60 = 0x3D567750) | f0 -> t1 -> f3 / f4 |

**New rule (for guide §7): VU0 helpers called from a `static inline` inside a LARGE function are
not inlined** - also helpers without an `"=f"` output. In 0x2D7320 a `static inline int
pb_proj(QVec *out, void *pos)` with func_002CEE80's body (used once) got vu0CopyVector inlined but
`jal vu0ApplyMatrix` / `jal vu0ScaleVector` (and the stack slots moved); the same text as a macro
(depth 1) matched. A plain-C inline that calls another inline (pb_goal -> pb_inrect) was not
expanded either (74.5%). In a small function the same nesting works (func_002CEE80 itself, and the
batch 20 rule covers only `"=f"` helpers), so this looks like MWCC's inlining budget per function.
Rule: in a function of ~0x500 bytes and more, write every vu0.h call at depth 1 (in the function
body, or through a `#define` of the block), never inside a helper inline.

## What a new unit must declare / include

- `#include "vu0.h"`: StateBattle.c, ScenePreBattle.c, MotionManager.c, tu_00147B30.c have it;
  **SceneCharaSel.c, SceneStageSel.c, StatePreBattle.c, SceneTitle.c do not** (no name clashes with
  vu0.h in those four: grep for wrap_h / fabs_bits / VU0_NR / vu0[A-Z] finds nothing). The fix file of
  0x2AA470 carries the include in its head.
- QVec (types.h) for the vectors; nothing for vf31 (the distance helpers' (1,1,1,1) is set
  elsewhere) and nothing for the micro program.
- The scratchpad vector as `(void *)0x700000C0` (constant-propagated, as before).

## (b) The C around them: idioms (for guide §6 at promotion)

1. **`QVec v = {0};` is the NULL-tested byte clear loop** (`addiu v1, sp, X; beqz v1, L; li v0,
   0x10; L1: sb zero, 0(v1); addiu v0, -1; addiu v1, 1; nop; nop; bnez v0, L1; nop; L:`): MWCC's own
   aggregate zero-fill, with no 8-alignment pad at its exit label and no pad before its head. A
   hand-written `if (b) do { *b++ = 0; } while (--n);` gives the same loop but a padding `nop` at the
   exit (the label rule of `docs/notes/align_followup.md`) and, as an inline, pointer / counter in
   v0 / v1 swapped; a macro gets the registers right but keeps the pad. (`tools/od.sh` tests
   `scratch_vu0/b80/m1.c` .. `m5.c`; `m5.c` fb is the `{0}` form.) The same loop is in PartsSugo6
   0x29967C / 0x29B0B0 and tu_00332E20 0x33603C, whose exits happen to be 8-aligned - worth trying
   `= {0}` there (0x29B0B0 is parked on "preamble scheduling around a rolled 8-byte clear loop").
2. **Two inline expansions that index one table with the same `k`: MWCC CSEs the address**; the
   original recomputes it for the second (k itself is reused in v0). Give the second call a
   differently typed index: `x = -(btl_lx(k) - 0x80); z = -(btl_ly((u32)k) - 0x80);` (a `u8`
   parameter recomputes only the read, with an `andi`; a two-definition `k` changes nothing).
3. `(u32)i` stops the strength-reduced IV of an indexed record (D_004E5BE0.e[i], CH(i)) - the known
   rule, confirmed: the original keeps only the IVs of the records it reaches with plain `[i]`.
4. **A caller that keeps an argument register across a same-unit call needs that callee to be
   STATIC C defined above.** 0x2D7320 passes `&q` to func_002D2CF0 (a leaf that only reads a1) and
   then to func_001914B0 without setting a1 again; the then-arm sets a1 for the join. Reproduced
   only with (i) func_002D2CF0 static and defined above (a global definition: no), and (ii) a pointer
   variable assigned in BOTH arms, `pp = q;` (a plain `&q` is rematerialised after the call). Test
   stub used (replaces the INCLUDE_ASM line; the prototype at the top made `static` too):
   `static int func_002D2CF0(PbUnit *u, int *t) { t[0] = u->f79; return 0; }`.
5. **`if (d || rec.b2) return;`** as one statement gives the original's second test shape `beqz a0,
   cont; nop; b epilogue+4; ld ra` (two separate `if (...) return;` give `bnez a0, epilogue`; an
   if / else around the loop does not either).
6. **Wrapper parameter order (the batch 73 rule), confirmed on SceneTitle's func_002A76E0**: the
   caller's jal delay slot holds the last int only with the floats declared before the trailing
   ints, `(int i, s16 *pt, u8 *col, f32 sx, f32 sy, int c, int b)`; the definition matches either way.
7. Stack slots observed (0x2D7320): within one alignment class the later-declared local gets the
   lower address (`char buf[0x80]; QVec t; QVec o;` -> o 0xC0, t 0xD0, buf 0xE0; `f32 q[2]; f32
   p[2];` -> p 0x168, q 0x170); the u8 at the top (0x17F).
8. A u8 field converted to float as `int` (no unsigned path): `1000.0f * (int)u->f46 + 500.0f`.
9. A function inlined with its result unused keeps its volatile asm: func_002CEE80's body in
   0x2D7320 keeps the second `abs.s` but drops the 112.0f compare; write it as
   `if (256.0f < fabsf_ee(..x..) || 112.0f < fabsf_ee(..y..)) { }`.

## Fix files (for batch 81)

1. `staging/fixes/StateBattle__func_001D8B50.c` - paste over the INCLUDE_ASM line of
   src/StateBattle.c. Local declarations only (no header change): BtlCam (camera + 0x230 flags,
   types.h Rec240 has `u8 pad[0x200]` there), BtlPad / BtlPadBits (Pad68 has no members at 8 / 9 /
   a bit view of 0x64), `int func_0011BAB0(int)` (abs, asm; im_manager.c declares the same),
   `func_002DBF60(int, QVec *)` (tu_002DBD20, asm), `func_001645D0(Rec0F0 *, f32, f32)`
   (tu_00161620: INCLUDE_ASM in a C unit, no header declares it - tu_00161620.h is the place if a
   second user appears). Global (called from func_001D9300). Checked: patched copy of the live unit
   (`scratch_vu0/b80/StateBattle_fix.c`, apply_variant.py) `--data -q`: 32/32 match, data OK, exit 0.
   StateBattle.c then has 32 of 33 functions in C (only func_001D9530 parked).
2. `staging/fixes/SceneCharaSel__func_002AA470.c` - three steps, all in its header: reorder
   func_002A76E0's parameters in src/SceneTitle.c (checked: copy `scratch_vu0/b80/SceneTitle.c`,
   `-f func_002A76E0` MATCH, `--data -q` 59/59, data OK; all its other callers are asm), add the
   prototype to SceneTitle.h, `#include "vu0.h"` in SceneCharaSel.c, paste the function. Checked:
   patched copy `scratch_vu0/b80/SceneCharaSel_fix.c` `--data -q` 18/18, data OK, exit 0.

Commands and results (both against the live src/ files and the scratch copies):
```
tools/dk.sh python3 tools/mwcc_try.py src/StateBattle.c --variants staging/fixes/StateBattle__func_001D8B50.c
  -> fix MATCH 0 bad comp 242 100.0%
tools/dk.sh python3 tools/mwcc_try.py src/SceneCharaSel.c --variants staging/fixes/SceneCharaSel__func_002AA470.c
  -> fix MATCH 0 bad comp 459 100.0%
tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants staging/nonmatching/ScenePreBattle/func_002D7320.c
  -> static_callee 96.1% (15 bad), asm_callee 98.6% (7 bad)
tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants staging/nonmatching/ScenePreBattle/func_002D78C0.c
  -> static_callee 95.6% (17 bad), asm_callee 98.6% (7 bad)
(same two files against scratch_vu0/b80/ScenePreBattle_stub.c: static_callee MATCH 0 bad, comp 357 / 365)
```

## Parked

- **0x2D7320 / 0x2D78C0** (ScenePreBattle, `staging/nonmatching/ScenePreBattle/`, two versions each:
  `static_callee` = the form that matches once func_002D2CF0 is static C above, `asm_callee` = the
  best now). Residual class: argument register kept across a same-unit call (idiom 4), plus one
  label pad that follows from the 1-instruction shift. Not VU0. Their helpers need PbUnit members
  0x46 / 0x47 / 0x84 (local views PbUCell / PbUF84 in the files), PbRec290 (D_0058DBA0 as 0x290-byte
  records), the .rodata externs D_0038EBA0 / D_0038EBC0 / D_0038EBC4 (this unit's, kept extern).
  Move both to `nonmatching/ScenePreBattle/` at the next ScenePreBattle real-build batch.

## What remains / suggested next group

- **func_002D2CF0** (0x2D2CF0, 0xB60, ScenePreBattle, not VU0, a leaf with five in-unit callers):
  decompile it as a `static` C function first - it unblocks 0x2D7320 / 0x2D78C0 (then both match as
  stored) and may be the missing piece of 0x2D3850 / 0x2D48F0 / 0x2D7E80 (which call it). Its second
  parameter is really a float pair (`f32 *`, it stores two floats / one `sd` through a1); the unit
  declares `int *t` from 0x2D48F0's use.
- The other ~12 VU0 functions (backlog list): ordinary large-function work - templates from the
  first draft, vu0.h calls at depth 1, `#include "vu0.h"` where missing, and first check for calls
  of same-unit asm functions whose argument registers the original reuses after the call (then the
  callee is a prerequisite, as above). Good next ones, smallest first: SceneCharaSel 0x2A9CB0
  (0x7C0), SceneStageSel 0x2B1360 (0x9A0), StatePreBattle 0x22FB10 (0xCF0), SceneCharaSel 0x2AC6E0
  (0xE40), SceneStageSel 0x2B1D00 (0x1290) / 0x2B2F90 (0x14D0); 0x2AC6E0 / 0x2B1D00 / 0x2B2F90 call
  func_002A76E0 too (use the reordered prototype).

## For the next review

- Queue item 81 part 2 ("apply the fix files of batch 80"): two fix files, the SceneTitle.c
  reorder of func_002A76E0, and moving the two parked files to `nonmatching/ScenePreBattle/`.
  Suggest adding func_002D2CF0 (static) as a real-build item; then 0x2D7320 / 0x2D78C0 come for free.
- Guide §7 should get the depth-1 rule (VU0 helpers inside an inline in a large function are
  called, not inlined), and §6 the `= {0}` clear-loop idiom and the static-callee prerequisite.
- Harness practice worth putting into the brief: snapshot `include/` into the scratch dir and pass
  `-I scratch_x/inc` to mwcc_try.py while a real-build agent edits headers (`-I` dirs are searched
  before `include/`); the harness agent then never sees a half-edited header.
- `tools/od.sh` (batch 77) was the right tool for the clear-loop question: 5 small compiles
  answered what the full function could not.
