# Batch 39 - retry pass over parked functions (real build)

Capped retry pass: apply the recipes found since parking (v0-live / static callee, callee
parameter widths, `wrap_h`, per-function pragmas) to the parked functions they fit. Caps: at
most 15 functions, at most 4 compile-compare runs each. Result: **54 triaged (effect skipped),
10 retried, 1 matched** (func_002BA650, 0x180 bytes), 2 much closer (0x2BB4A0 3 bad, 0x2BA400
67% -> 83%). Build: sha1 OK; progress 9.950% -> 9.967% (220,784 B; 937 / 4,974 functions).

## Triage (one line per parked file, nonmatching/effect/ excluded)

| unit | function | size | score | residual class | status |
|---|---|---|---|---|---|
| Bullet | 0x1B4B70 | 0x60 | 85.7% | GPR colouring (a1/a0) | skipped (study open case) |
| DistantView | 0x23AC90 | 0x130 | 91.9% | global re-read (D_004E2DC0) | not a fit |
| DistantView | 0x23ADC0 | 0x360 | 69.5% | store scheduling | not a fit |
| DistantView | 0x23B120 | 0x700 | 42.6% | stack frame / extra s-register | not a fit |
| DistantView | 0x23B820 | 0x230 | 17.1% | structure (2 runs only) | not a fit |
| Field | 0x18C9A0 | 0x1A0 | 85.4% | 64-bit sign-extending pointer copy | not a fit |
| Field | 0x18D230 | 0x1C0 | 36.0% | GPR colouring of an unrolled loop | not a fit |
| Field | 0x18D840 | 0xA0 | 86.8% | loop-bottom scheduling | retried: 86.8% |
| Field | 0x18D8E0 | 0x4B0 | 96.6% | operand order + FPU roles | not a fit |
| Field | 0x18E410 | 0x1B0 | 73.6% | s/t colouring (frame 0x60 vs 0x50) | retried: 73.6% |
| Field | 0x18F0F0 | 0x1D0 | 93.9% | stack re-read | not a fit |
| Field | 0x18F370 | 0xC0 | 83.3% | field re-read | not a fit |
| MotionManager | 0x178240 | 0x200 | 94.4% | GPR colouring (a1/a2) | skipped (study open case) |
| MovieTelop | 0x1F0E30 | 0x3B0 | 90.6% | prologue order / loop-test reload | not a fit |
| MovieTelop | 0x1F1960 | 0x3D0 | 67.5% | loop-test reload | not a fit |
| ObjAction | 0x2B9B40 | 0x2A0 | 89.7% | GPR colouring + spill slot | retried: 89.7% |
| ObjAction | 0x2BA400 | 0x240 | 67.4% | unfolded loop guard (pragma) | retried: 83.0% |
| ObjAction | 0x2BA650 | 0x180 | 85.4% | unfolded loop guard (pragma) | retried: **MATCH** |
| ObjAction | 0x2BB4A0 | 0x170 | 91.2% | unfolded loop guard (pragma) | retried: 96.7% |
| RelayCamera | 0x343710 | 0xF0 | 96.6% | commutative OR operand order | not a fit |
| RelayCamera | 0x343800 | 0x1A0 | 92.1% | commutative OR operand order | not a fit |
| SceneLoading | 0x3542E0 | 0x840 | 89.2% | GPR colouring (static callees already applied) | not a fit |
| SceneLoading | 0x354B20 | 0x260 | 94.1% | constant-store scheduling | not a fit |
| SeManager | 0x245190 | 0x250 | 77.2% | stack frame size | not a fit |
| SeManager | 0x245560 | 0x1B0 | 88.7% | GPR colouring, no call on that path | not a fit (only callee comes after the loop) |
| Stage | 0x191570 | 0x50 | 70.6% | constant materialisation scheduling | not a fit |
| Stage | 0x1941E0 | 0x110 | 91.0% | v0/v1 temp at entry | not a fit (only extern callees, every path calls one) |
| Stage | 0x194420 | 0x160 | 92.0% | loop GPR colouring | not a fit (static check done in batch 12) |
| Stage | 0x194F50 | 0x1E0 | 87.3% | leaf t-register colouring, BLOCKER | retried: 87.3% |
| Stage | 0x195130 | 0x380 | 87.3% | blocked by 0x194F50 | not a fit (blocked) |
| Stage | 0x1954B0 | 0x300 | 87.3% | blocked by 0x194F50 | not a fit (blocked) |
| Stage | 0x1957B0 | 0x310 | 87.3% | FPU colouring of long-lived floats | not a fit |
| StateConfig | 0x1EA8C0 | 0x1F0 | 82.1% | store/load scheduling | not a fit |
| StateConfig | 0x1EAAB0 | 0xC0 | 57.8% | scheduling + IV colouring (pragmas tried in b19) | not a fit |
| StateConfig | 0x1EB700 | 0x470 | 98.6% | v0/v1 of two luis | skipped (study open case) |
| StateConfig | 0x1EC600 | 0x680 | 90.1% | global re-read | not a fit |
| StgTexture | 0x1FCB90 | 0x100 | 92.2% | GPR colouring (a0/a1) | skipped (study open case) |
| StgTexture | 0x1FDAA0 | 0x1F0 | 96.7% | stack slot | not a fit |
| StgTexture | 0x1FE330 | 0x1F0 | 95.2% | min.s FPU colouring | not a fit |
| im_manager | 0x223EB0 | 0x2F0 | ? | max.s/min.s sharing a register | not a fit |
| saveload | 0x3205E0 | 0x540 | 84.7% | scheduling | not a fit |
| sc_ctrl | 0x1894D0 | 0xC0 | 95.7% | argument coalescing (widths applied in b36) | not a fit |
| sc_ctrl | 0x1898D0 | 0x110 | 90.8% | branch layout of one early return | retried: 90.8% |
| sc_ctrl | 0x18AAF0 | 0x1A0 | ~8% | structure (rolled loop), BLOCKER | retried: no gain |
| sc_ctrl | 0x18AC90 | 0x140 | 36.2% | loop structure / global re-read, BLOCKER | retried: 36.2% |
| sc_ctrl | 0x18ADD0 | 0x60 | 36.4% | blocked by 0x18AAF0 / 0x18AC90 | not a fit (blocked) |
| sc_ctrl | 0x18B130 | 0x80 | 93.5% | v0/v1, explained but blocked | not a fit (blocked) |
| tu_00151020 | 0x152B30 | 0x270 | 94.8% | FPU mul operand order | not a fit |
| tu_00151020 | 0x156AF0 | 0x3C0 | 96.7% | delay-slot filling | not a fit |
| tu_00151020 | 0x1589F0 | 0x350 | 86.3% | local vector copied twice from .data | not a fit |
| tu_00151020 | 0x159190 | 0x1B0 | 89.6% | entry GPR colouring (v0 rule already met) | not a fit |
| tu_00151020 | 0x15EB70 | 0x2E0 | 97.8% | delay-slot filling (widths applied) | not a fit |
| tu_00332E20 | 0x335220 | 0x150 | 91.7% | field re-read | not a fit |
| tu_00332E20 | 0x335830 | 0x80 | 80.0% | FPU colouring | not a fit |

No parked residual was a `wrap_h` angle wrap, and none had a v0/v1 temp before a same-unit
callee that could still be made `static`. The static-callee and parameter-width recipes have
already been applied wherever they fit (0x3542E0, 0x223EB0, 0x1894D0, 0x15EB70).

## Per retried function

| function | recipe tried | runs | outcome |
|---|---|---|---|
| ObjAction 0x2BB4A0 | opt_propagation off; the first loop as `if (n != 0) do {...}` with a byte-offset local; opt_strength_reduction off | 4 | 91.2% -> 96.7% (3 bad); left: the `addu` base/index operands of `D_0039C71C + i*3` |
| ObjAction 0x2BA650 | opt_propagation + opt_strength_reduction + opt_loop_invariants off; the outer loop as do-while; the j loop written out with the table read after the guard; the mask in a local | 3 | **MATCH** (in src/ObjAction.c) |
| ObjAction 0x2BA400 | opt_propagation + opt_strength_reduction off; `ActEnt *e = &D_0039C71C[j]` | 3 | 67.4% -> 83.0% (28 bad); left: D_004E2DC0 re-read for the 0x54/0x55 override, the +8 byte index added to a1 first, the `bne` operand order |
| Stage 0x194F50 (blocker) | sweep of opt_* off (propagation, lifetimes, common_subs, strength_reduction, loop_invariants, dead_code) | 1 | no gain (15 bad) |
| sc_ctrl 0x1898D0 | opt_rebuildconditionals / opt_propagation off with 5 control-flow forms | 2 | no change (6 bad) |
| sc_ctrl 0x18AAF0 (blocker) | opt_loop_invariants / opt_unroll_loops / opt_propagation off | 1 | no fit (best 14%) |
| sc_ctrl 0x18AC90 (blocker) | opt_loop_invariants off (+ propagation / strength_reduction) | 1 | worse (68-84 bad vs 59) |
| Field 0x18D840 | strength_reduction / loop_invariants / lifetimes / common_subs on top of propagation off | 1 | no change (7 bad) |
| ObjAction 0x2B9B40 | propagation / strength_reduction / loop_invariants off | 1 | no gain (20 bad) |
| Field 0x18E410 | strength_reduction / loop_invariants / lifetimes on top of propagation off | 1 | no gain (37 bad) |

Unblocked: nothing. Neither blocker chain (0x194F50 -> 0x195130 / 0x1954B0; 0x18AAF0 /
0x18AC90 -> 0x18ADD0 -> 0x18B130) moved.

Each retried parked file has a dated "2026-11-28 batch 39" line at the top; the two ObjAction
files hold the new best bodies.

### What was learned

- **The full ObjAction loop recipe** (now in guide §6, under the Field "inner loop guard
  unfolded" entry). A loop that keeps a constant start in a register for its guard, recomputes
  the index multiply every iteration and leaves constant stores in the loop was compiled with
  `opt_propagation off` + `opt_strength_reduction off` + `opt_loop_invariants off`. Every fold,
  IV or hoist the original still has must then be written by hand. The batch 7 note on 0x2BA400
  ("prop off + SR off makes 0x2BB4A0 / 0x2BA650 worse, so it is not the explanation") was wrong:
  those two had got worse only because their other loops were not written out yet.
- `ActEnt *e = &D_0039C71C[j];` (a pointer local in the loop body) swaps which register holds
  the base and which the index in `base + j*3` (0x2BA400). 0x2BB4A0 has the same 3-bad residual
  and is the obvious next try. It was not run because of the per-function cap.
- 0x18AAF0 and 0x18AC90 re-read D_004E2F70 inside their loops because stores come before the
  read (an aliasing re-read). Our C hoists the read (and unswitches the loop) because it stores
  to known globals. Loop-invariant pragmas make things worse. The fix has to be in how the
  stores are written (through pointers MWCC cannot resolve), not in a pragma.
- Pragma sweeps on functions whose residual is pure colouring (0x194F50, 0x2B9B40, 0x18E410,
  0x18D840) changed nothing, so the pragma recipe is specific to the loop shape above.

## What is still parked, by residual class (53 files outside effect/)

| class | count | functions |
|---|---|---|
| GPR colouring, no recipe | 14 | 1B4B70, 178240, 1FCB90, 1EB700 (study open); 194F50, 194420, 245560, 159190, 1941E0, 1894D0, 2B9B40, 3542E0, 18E410, 18D230 |
| scheduling (stores, constants, delay slots, loop bottom) | 9 | 23ADC0, 354B20, 1EA8C0, 1EAAB0, 3205E0, 156AF0, 15EB70, 18D840, 191570 |
| field / global / stack re-read | 8 | 23AC90, 18F0F0, 18F370, 1EC600, 335220, 1F0E30, 1F1960, 2BA400 |
| FPU colouring | 4 | 1957B0, 152B30, 335830, 18D8E0 |
| structure / not tuned | 4 | 23B820, 18AAF0, 18AC90, 18ADD0 |
| blocked by another parked function | 3 | 195130, 1954B0 (by 194F50), 18B130 (by 18AAF0 chain) |
| commutative operand order | 3 | 343710, 343800, 2BB4A0 |
| stack frame / spill slot | 3 | 23B120, 245190, 1FDAA0 |
| max.s / min.s sharing | 2 | 223EB0, 1FE330 |
| branch layout | 1 | 1898D0 |
| 64-bit sign-extending copy | 1 | 18C9A0 |
| .data template double copy | 1 | 1589F0 |

The largest groups are GPR colouring with no call involved (14), scheduling (9) and re-reads
(8). The re-read group has a likely shared cause (aliasing: a store, or a different access path
between the two reads), so it is the best candidate for the next study. 0x18AAF0 / 0x18AC90 /
0x2BA400 / 0x23AC90 all re-read D_004E2DC0 / D_004E2F70.

## Guide changes

- §6, Field "inner loop guard unfolded" entry: added the full three-pragma form with the
  hand-written folds, the `ActEnt *e` base/index fix and the aliasing re-read caveat.
- §6: added the "sc_ctrl (batch 36)" block with 8 idioms from docs/notes/batch36.md. The
  callee-parameter-width idiom was already in the guide and was skipped.
- No `include/` change, so `staging/effect.c` was not affected and was not recompiled.
