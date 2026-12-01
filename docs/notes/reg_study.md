# One-register residual study (v0 vs v1, and related swaps)

Harness-only study, about 26 compile runs. [V] = verified by a compile, [I] = inference.

## The rule found (v0 vs v1)

**In a void function, MWCC treats v0 as live at the function's exit.** [V in miniature, I for
the mechanism] A short temp therefore avoids v0 (takes v1, or the next free register) whenever
some path from it reaches the exit without a call that clobbers v0. When every path goes
through such a call first, v0 is dead and the temp takes v0, which the allocator prefers.

- A call to an extern function, an asm (INCLUDE_ASM) function, or a function defined *later*
  in the file clobbers v0, so v0 is dead before it.
- A call to a **`static` function defined earlier in the file whose code never writes v0**
  does not clobber v0. MWCC knows that callee's register use, so v0 stays live through the call.
  The knowledge follows the callee's own calls (a static callee that calls an extern function
  clobbers v0). A void static leaf almost never writes v0, because the same rule keeps its own
  temps out of v0.
- An `int` function that ends in `return CONST;` has v0 dead before that return (temps take
  v0). An `int` function that falls off the end acts like a void one (v0 live at the exit).

This is the same mechanism as the guide's existing "static callee picks the copy register"
entry (0x182150 copies a0 to v1 because the static func_00182130 leaves v0 live).

### Recipe

The original has v1 (ours v0) for a temp in a void function, and the next call on that path is
to a same-unit function → make that callee `static`. It must be defined in C above the caller.

```c
/* before: andi v0, a0, 2; beqz v0        after: andi v1, a0, 2; beqz v1 (original) */
void func_00182150(u8 *c, int sel) {      static void func_00182150(u8 *c, int sel) {
    func_00182130(sel ? D_004C952C : D_004C9528, c);   /* body unchanged */
}                                         }
...  if (q->f0 & 2) func_00182150((u8 *)q, 0); else func_00182190((u8 *)q);
```

**How to spot it in assembly:**
- The function is void: its exits never set v0, and its callers do not read v0.
- Its short temps use v1 everywhere, with v0 only next to calls to extern / asm functions.
- The call after the differing temp goes to a same-unit function whose asm has no `$v0` and
  calls only same-unit functions of the same kind.
- The reverse also holds: the original uses v0 where ours uses v1 → the callee is static in
  our C but should not be. Another cause is an `int` function with a final `return CONST`.

## Evidence per case

| Case | What the original does with v0 | Verdict |
|---|---|---|
| sc_ctrl 0x182380 `q->f0 & 2` | Void. The `c[0] & 2` temp is v0: both arms call func_00182040 (returns int) or asm func_00182090, so v0 is dead. The `q->f0 & 2` temp is v1: one arm calls func_00182150, a same-unit function with no v0 (only v1/a0/a1 plus the static leaf func_00182130). | **SOLVED**: `static` func_00182150 [V] |
| effect 0x1CCD70 mask | Void. The mask goes to v1 before `jal func_001CC4A0`, a same-unit function with no v0 whose only callee is the static func_001CC370 (no v0). | **SOLVED**: `static` func_001CC4A0, plain `f38 &= ~0x11;` form [V] |
| sc_ctrl 0x18B130 `n + 1` | Void. v1 for `n + 1` before `jal func_0018ADD0` (no v0; its callees func_0018AAF0 / func_0018AC90 are leaves with no v0). Their t5/t6-across-call signature already showed they are static C. | **EXPLAINED, blocked**: MATCH [V] with static stand-ins for 0x18AAF0 / 0x18AC90 / 0x18ADD0 (draft body). A real match needs those three in C as static, and 0x18AAF0 is parked at ~8%. |
| effect 0x1CF3D0 compare constants | `int`. `li v0, 1` for the `k == 1` compare is reused as the final `return 1`. So v0 is live (holds the result) from there on, and the 4 / 2 / 3 constants take v1. Before that point v0 is dead (slti, 5, 1 take v0). | **NARROWED**: the registers are explained, and the final `return 1` gives them exactly [V]. The rest is layout: an empty return block leaves `b +1; nop` after the k == 3 arm. Fall-off-end (layout exact) makes v0 live at the exit, so slti / 5 / 1 move to v1 [V]. |

## Related cases (other registers)

| Case | Hypothesis | Result |
|---|---|---|
| sc_ctrl 0x182090 (p[1] through a0, original through s0) | Callee parameter width. MWCC loads an `int` argument early, still through a0. It loads a `u8` argument after the first argument has overwritten a0, so through s0. | **SOLVED** [V]: `void func_0018A5A0(u16 *p, u8 a1, int a2);`. The other caller func_00185EE0 then needs `u8 a = p[1];` (it was `u32`) to keep matching [V]. `u16` / `u32` / `short` parameters and `(int)` / `(u32)` casts on the argument: no change. |
| StateConfig 0x1EB700 (lui v1/v0 of two stores swapped) | Order of the two `extern volatile s8` declarations | No change (6 bad) [V]. **OPEN**. |
| StgTexture 0x1FCB90 (index / flag a0-a1 swapped) | Inline forms: two returns, if/else r, `?:`, index as a parameter with two returns | All worse (9 bad, 2 instructions shorter) [V]. **OPEN**. |
| Bullet 0x1B4B70 (a1 vs a0 for q->f1A) | Not run. The rule explains why 0xFF is in v1 (exit reachable, v0 live) but not a1 vs a0. | **OPEN**: best next guess is that a0 (p) is live in the IR at the load, i.e. something orders the p→s0 copy after it. |
| MotionManager 0x178240 (a1/a2) | Not tried (budget) | **OPEN** |

## Hypothesis table (miniature, `scratch_regstudy/m1.c` to `m3.c`)

| Miniature (temp = `q[0] & 2` unless noted) | Register |
|---|---|
| void, `if (t) G = 1; else G = 2;` (no call, exit reachable) | v1 |
| same, `int` with `return 0;` | v0 |
| void, `if (t) f2(q); G = 0;` (one path reaches the exit without a call) | v1 |
| void, both arms call extern functions (with / without a store after, in a loop, with an exit at the loop top) | v0 |
| void, one arm calls a static leaf defined earlier, the other an extern | **v1** |
| same, static callee → static leaf (chain) | **v1** |
| same, static callee → extern | v0 |
| same, static callee returning `int` (writes v0) | v0 |
| same, static leaf defined *after* the caller | v0 |
| `int` caller with `return 0`, static leaf arm | v0 |
| `n + 1` before a final static-leaf call / extern call / no call | v1 / v0 / v1 |
| extern callee declared `int` vs `void` (result unused) | no difference (v0) |

Real functions: see the evidence tables. The 0x1CF3D0 layout forms tried (all ≥ 8 bad):
switch (with or without the leading `k >= 6`, sorted or original case order, `default`) gives a
jump table; `if (k < 6) {chain} return 1;`; last test inverted (`k != 3` → return 1);
`r = 1; ... r = call; return r;`; assigning through `x`; `goto` to the first return (layout
exact, but the 4 / 2 / 3 constants go to v0).

## Functions now at MATCH (harness, `--short --data` clean)

Fix files are under `staging/fixes/`. Each top comment has the unit change and the re-run command.

- `sc_ctrl__func_00182380.c`: `fix MATCH 0 bad comp 96 100.0%` (src/sc_ctrl.c + `static` on
  func_00182150; unit 82/82)
- `sc_ctrl__func_00182090.c`: `fix MATCH 0 bad comp 38 100.0%` (u8 second parameter of
  func_0018A5A0 + `u8 a` in func_00185EE0; unit 82/82)
- `effect__func_001CCD70.c`: `fix MATCH 0 bad comp 73 100.0%` (`static` func_001CC4A0;
  src/effect.c 119/119, d4ed6f6 staging copy 107/107)

## How many asm functions might be affected

`scratch_regstudy/scan_v0.py` [V counts, I relevance] defines Q as functions whose code never
mentions $v0, that are called only from their own unit, and that call only lower-address
functions in Q. That gives 416 functions:

- 312 in units with no C file yet
- 59 non-static C
- 31 static C
- 14 asm in C units

Callers of a lower-address Q function in the same unit, by caller status:

- 17 still-asm callers in C units call a Q function that is not static yet:
  - sc_ctrl: 0x182380, 0x1851C0, 0x18A5A0, 0x18ADD0, 0x18B130, 0x18B1B0
  - Field: 0x18CF00, 0x18FF00
  - Stage: 0x195130, 0x1954B0
  - effect: 0x1C9780, 0x1C9D30, 0x1C9FE0, 0x1CAC20, 0x1CCC00, 0x1CCD70, 0x1D0F10

  Some of them call a Q function that is still asm, so that one has to be in C first.
- 215 such callers in units with no C file yet.

These are only places to look: the rule matters only where a temp sits on a path to the exit.

The non-static C functions in Q, i.e. candidates for `static` when a caller shows the residual:

- sc_ctrl: 0x1826E0, 0x1826F0, 0x182700, 0x183130, 0x187290, 0x1892F0, 0x189370, 0x189410, 0x189B60, 0x18A4D0, 0x18A540, 0x18BB10
- effect: 0x1CAB10, 0x1CB580, 0x1CB6E0, 0x1D0D10, 0x1D1B20-0x1D1F40, 0x1D2C50
- Field: 0x18CEA0 / 0x18CEC0 / 0x18CEE0 / 0x18E5C0 / 0x18EA70
- StateDemo: 0x1C64D0 / 0x1C64E0 / 0x1C6760 / 0x1C6770
- ev_config: 0x216810 / 0x216890 / 0x2168B0 / 0x217640
- im_manager: 0x223760 / 0x224840 / 0x229A40 / 0x22A2B0
- RelayCamera: 0x343A10 / 0x343B00 / 0x343B40
- StgTexture: 0x1FCAD0 / 0x1FD330
- StateConfig: 0x1EA540 / 0x1EDFF0
- saveload: 0x31FC90 / 0x31FE70
- Stage: 0x195AC0 / 0x1961D0
- SceneChapterTitle: 0x355F50 / 0x3560C0
- SceneLoading 0x354D80, MotionManager 0x17A530, SeManager 0x2458E0, StateInitialize 0x1615A0

Making an already-matching callee static broke nothing in sc_ctrl or effect [V]. Still,
check the whole unit after each change.

## Open: what was ruled out and the best next step

- **0x1CF3D0**: the registers are settled. Only the empty `return 1` block's `b +1; nop`
  remains. Ruled out: all switch forms (jump table), `if (k < 6)` wrapper, inverted last test,
  r-local, the goto form (wrong registers). Next: a source shape where the k == 3 call arm is
  laid out last and its fall-through is the epilogue, while `return 1` still exists. One
  untried idea is `if (k == 3) return ...; return 1;` as a separate statement after the
  else-if chain.
- **0x18B130**: waits for func_0018AAF0 (then 0x18AC90, 0x18ADD0) as static C. This study
  confirms that these three are static in the original and never write v0.
- **0x1EB700**: declaration order of the two globals ruled out (and the 22 earlier forms).
  Next: whether the two stores sit inside an inline helper that takes `p` (the helper's IR
  order of the two `lui`s may differ).
- **0x1FCB90, 0x1B4B70, 0x178240**: these a0/a1/a2 choices are not v0-related, and the rule
  does not explain them. 0x182090's fix suggests checking parameter widths and the types of
  nearby calls first.
