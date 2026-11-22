# Wrap study: the angle wrap with `b join` after its last arm

A short compiler-behaviour study (harness only, 24 compile runs). Goal: find the C that makes
MWCC (3.0.1b210, `-O4,p ...`) keep the `b join` after the last arm of an inlined angle wrap
into -pi..pi. That one shape blocked four functions that were otherwise exact.

**Result: SOLVED.** Both sites match. 0x17A530, 0x17A840 and 0x17A950 now match in
`staging/MotionManager.c` (38/38). 0x152DA0 matches in a fix file for the real unit
(`staging/fixes/tu_00151020__func_00152DA0.c`). The same shape appears in 36 functions
across the game (61 sites).

## 1. The shape, and what sets the unsolved sites apart

The original, at every site (0x17A530 x3, 0x152DA0 second wrap):

```
    c.lt.s  pi, a        ; bc1f L1 ; nop          if (PI < a)
    lui/ori/mtc1 2pi     ; b J     ; sub.s a,a,2pi
L1: lui/ori/mtc1 -pi; nop; c.lt.s -pi, a ; bc1t J ; nop
    lui/ori/mtc1 2pi     ; b J     ; add.s a,2pi,a    <- `b` to the very next instruction
J:  ...
```

Our C (the guide's `wrap_pi` with if-returns) produced the same code except for the last arm:
`mtc1; nop; add.s` falling into J. The `b J` is gone and the mtc1 hazard `nop` takes its place.

What sets these sites apart:
- **Not** the destination: memory (0x17A530 `v->x = ...`, 0x2E67E0 `p->f190 = ...`), a
  local (0x152DA0 `ang`) and a call argument (0x1CA730, `f12` before `jal`) all show it.
- **Not** register pressure or the wrap being the last statement before a join.
- **The test form.** Whole-game scan (`scratch_wrap/scan_wrap.py`) of every two-sided 2pi wrap
  whose constants sit next to it:

  | second test in the asm | last arm | sites |
  |---|---|---|
  | `c.lt.s -pi, a; bc1t J` (the "wrap_pi" test form) | `b J` to the next instruction | **61 / 61** |
  | `c.lt.s a, -pi; bc1f J` (plain `a < -pi`) | falls through into J | 28 / 28 |
  | `c.lt.s a, -pi; bc1t` | falls through | 3 |

  This is a perfect split: the game uses one specific wrap construct, and it always leaves
  the `b`. Of the 61 sites, 58 are in straight-line code (`scratch_wrap/inloop.py`).
- **Loops vs straight code (miniature).** Inside a loop the old if-return `wrap_pi` does keep
  inline-return branches. Each arm gets `b J; op; nop` with a dead `nop` after the delay
  slot: the BNOP shape, which is what ModelManager 0x1C4330 has, and why `wrap_pi` matched
  there. In straight-line code the branch is always removed, whatever the form.

## 2. Forms tried

Miniature = a 10-30 line file (`scratch_wrap/m*.c`, compiled with
`scratch_research1/mini.py`, condensed with `scratch_wrap/sig.py`). Signature notation:
K = mtc1, `.` = nop, `b>N` = branch N instructions ahead (so `b>2` = branch to the next
instruction after the delay slot).

| # | form (straight code unless noted) | last arm | verdict |
|---|---|---|---|
| m1 | `wrap_pi` if-returns inline, result stored; local then store; if/else-if on a local | `K . add.s` | FALL |
| m1 | store inside each arm (`if .. p->x = a-2pi; else if .. p->x = 2pi+a; else p->x = a;`) | 3 stores | wrong |
| m2 | `do { ...; break; } while (0)`; `goto done` in both arms; void inline via pointer (on memory / on a local); `if (-pi < a) return a;` reversed; `while (..) { ..; break; }` | FALL / other layouts | no |
| m2 | `wrap_pi` **in a loop** (call in the body) | arm1 `K b sub.s .`, arm2 `K b>2 add.s` | `b` kept (loop only) |
| m3 | loops: invariant input (`b mov.s .`), no call (`b sub.s .` / `b>3 add.s .` = 0x1C4330 BNOP); 3 straight wraps; leaf; `for(;;){..break;}`; `do{if/else-if/else break;}while(0)` | loops keep `b` (+ dead nops), straight = FALL | - |
| m4 | 3-iteration loop (not unrolled, even with a tiny body); 1-iteration loop (flattened, FALL); n-iteration loop | loops BNOP | - |
| m5 | nested inline (`wrap2(a){return wrap_pi(a);}`); rand+wrap inline; inline with `f32 r = a; ... return r;`; `void wset(f32*,f32)`; `r = wrap_pi(a); return r;`; `do { v->x = wrap_pi(..); } while (0)` | FALL | no |
| p1 | **pragma grid**, straight code: every `opt_*` on/off + peephole / schedule / global_optimizer / optimize_for_size / auto_inline / optimization_level 0-3 (~150 variants) | never `b>2` | no |
| m6 | `#pragma auto_inline` with a plain static function (before / after use); `defer_codegen`; `always_inline`; ternary macro that assigns `(a) -= 2pi` | FALL | no |
| m7 | `#pragma cplusplus on`: inline with returns; `f32 &` reference parameter (if/else-if; returns); value-returning if/else-if; reference on memory | FALL | no |
| p2 | **pragma grid, loop context**: `opt_rotateloops off` gives `K b sub.s` (no dead nop) + `K b>2 add.s` = exactly the 0x17A530 shape, but only inside a loop; `opt_returnloopdepthinstatementvalue on` removes the branch in loops; `opt_propagation off` gives the dead-nop form | clue: the branch's survival depends on the IR, not the backend | - |
| m8 | `do {} while (zero_local)`, `goto top` loop with a zero local (both folded: FALL); do/while(--n) (BNOP); `for (i<3)` with a 1-line body (not unrolled) | - | no |
| m9 | the straight form on all 18 builds that accept the flags (b198/b205/b210 identical; older builds give other layouts) | - | not a compiler-version issue |
| m10 | GNU statement expressions (`#pragma gcc_extensions on`): if/else-if, inline inside, explicit `_r`; ternary inside `({..})` with `!(-pi < a)` | FALL / arms swapped | no, but: the ternary keeps the plain `a` arm as its own block |
| **m11** | **ternary with the second test spelled `-PI >= a`:** `(PI < a) ? a - 2PI : (-PI >= a) ? 2PI + a : a` | **`c.lt.s -pi,a; bc1t` + `K b>2 add.s`** | **exact shape** |
| m11 | same ternary with `a <= -PI` | `c.le.s a,-pi; bc1f` + `b>2` | branch kept, wrong test |
| m11 | if-return inline / if/else-if with `a <= -PI` | FALL | no |
| m12 | `wrap_h` (below) in loops: `b>2` with no dead nops; old `wrap_pi` in loops: dead nops (0x1C4330) | - | both have their uses |

Real functions (`tools/mwcc_try.py`):

| run | function | form | result |
|---|---|---|---|
| v530 | 0x17A530 | full ternary as an inline / as a macro on a local / 3 locals | 57 bad, 73.2 % (wrap right, but the u32->float conversion and the K constant got other FPRs) |
| v530b | 0x17A530 | **hybrid `wrap_h`** (if-return + ternary), with or without `else` | **MATCH** |
| v530b | 0x17A530 | full ternary through `f32 r` / with a `rnd_ang()` inline / conversion first / K in a local | 57-66 bad |
| v152 | 0x152DA0 | **hybrid `wrap_h`** and full ternary for the second wrap | **MATCH** (both) |

## 3. Verdict per site

- **0x17A530 (MotionManager): SOLVED.** MATCH with `wrap_h`. 0x17A840 and 0x17A950 match
  unchanged now that it is a `static` C function defined before them. `staging/MotionManager.c`:
  `38/38 match`, exit 0, `--data` clean (the unit has no data items to compare), all 35
  functions that matched before still match.
- **0x152DA0 (tu_00151020): SOLVED.** MATCH with `wrap_h` for the second wrap (the two plain
  wraps stay as if/else-if). The fix is in `staging/fixes/tu_00151020__func_00152DA0.c`, a
  `--variants` file for `src/tu_00151020.c` whose top comment says exactly what to change.
  Checked on a scratch copy of the whole unit with the change applied:
  `59/59 match` (base `58/58`), exit 0, `--data` `.rodata size 0x38 OK`.

## 4. The recipe

**Before** (the guide's `wrap_pi`): if-returns, `b join` lost in straight-line code:
```c
static inline f32 wrap_pi(f32 a) { if (3.1415927f < a) return a - 6.2831855f;
    if (!(-3.1415927f < a)) return 6.2831855f + a; return a; }
```
**After** (`wrap_h`): an if-return, then a ternary. Write the second test as `-PI >= a`:
```c
static inline f32 wrap_h(f32 a) {
    if (3.1415927f < a) {
        return a - 6.2831855f;
    }
    return (-3.1415927f >= a) ? 6.2831855f + a : a;
}
```
Call it as before: `v->x = wrap_h(k * x);`, `ang = wrap_h(3.1415927f + ang);`.

How to recognise it in the asm:
- `c.lt.s pi,a; bc1f` ... `b J; sub.s` ... `c.lt.s -pi,a; bc1t J` ... `mtc1; b J; add.s a,2pi,a`
  with J right after that delay slot: use **`wrap_h`**.
- The same, but each arm is `b J; op; nop` (a dead `nop` after every delay slot; seen only
  inside loops, e.g. ModelManager 0x1C4330): the old **`wrap_pi`** with if-returns.
- `c.le.s a,pi; bc1t` ... `c.lt.s a,-pi; bc1f J` ... `mtc1; nop; add.s` falling into J: plain
  `if (a > PI) a -= 2PI; else if (a < -PI) a += 2PI;` (tu_00151020 style).

Spelling rules found on the way (miniature, verified):
- `-PI >= a` gives `c.lt.s -pi,a; bc1t`.
- `a <= -PI` gives `c.le.s a,-pi; bc1f`.
- `!(-PI < a)` as a ternary condition makes MWCC swap the two arms.
- The full ternary `(PI < a) ? a - 2PI : (-PI >= a) ? 2PI + a : a` also matches 0x152DA0, but
  in 0x17A530 it changed the FPR colouring of the code before it (57 bad). Try `wrap_h`
  first and the full ternary second.

Why it works (inference, not proven): the ternary's last arm `: a` is a real copy into the
ternary's result temporary, so arm 2 ends with a `goto join` that jumps over it, and the
branch optimiser keeps that goto. The register allocator later gives the temporary the same
register as `a` and deletes the copy, but branch optimisation has already run, so the `b`
now targets the next instruction. The if-return and if/else-if forms carry no such copy into
the backend in straight-line code; inside loops the IR keeps the inline-return copies, which
is why `wrap_pi` keeps its branches there.

## 5. Now matching

- `func_0017A530`, `func_0017A840`, `func_0017A950` (`staging/MotionManager.c`: 35 -> 38).
- `func_00152DA0` (`staging/fixes/tu_00151020__func_00152DA0.c`. To apply it, replace the
  `INCLUDE_ASM(..., func_00152DA0);` line in `src/tu_00151020.c` with the file's body.)

## 6. Whole game: other functions with the shape

`scratch_wrap/scan_wrap.py -v` (61 sites in 36 functions, constants next to the wrap; wraps
with hoisted constants, e.g. in loops, are not counted). Besides the two solved ones:

- C units, still asm (11):
  - tu_00151020: 0x156EB0 (x4), 0x15AEF0, 0x15C640 (x3), 0x15EE50
  - effect: 0x1C87A0 (x3), 0x1C9260 (x3), 0x1CA580, 0x1CA730
  - tu_0020ABD0: 0x20AC50, 0x20BBB0
  - DistantView: 0x23B120
- asm units (23): 0x166280, 0x17F890, 0x17F9D0, 0x19C590, 0x1B2E80, 0x1C2770, 0x1C3350 (in
  a loop), 0x1D7BE0, 0x1F2CA0, 0x21FE00 (x5), 0x235670, 0x25D030 (x2), 0x25D680 (in a loop),
  0x2DBAB0, 0x2E67E0 (x3), 0x2E6990 (x3), 0x2F7B20, 0x2F8220, 0x2F8B30, 0x2F99C0 (x2 each),
  0x31EF00, 0x332500 (x2), 0x344530.

`b` to the next instruction occurs 79 times in the whole game, 71 of them with `add.s` in the
delay slot. The wraps above account for 61 of those (`scratch_wrap/scan_bnext.py`).

## 7. Open

- The two in-loop sites (0x1C3350, 0x25D680) have not been checked. In miniature, `wrap_h`
  in a loop gives `b>2` with no dead nops, which is probably their shape. Confirm when those
  functions are attempted.
- Not checked: whether 0x156450's double-evaluating macro (func_00137098 = fmodf re-evaluated
  per use) needs the same `-PI >= F` spelling. Its asm has the same `c.lt.s -pi,F; bc1t` test,
  so the natural guess is `(PI < F) ? F - 2PI : (-PI >= F) ? 2PI + F : F`.
- The guide (section 6, "Angle wrap with a `b join` after the last arm") still names
  `wrap_pi` for this shape. It should be split as in section 4 above: `wrap_h` for
  straight-line code, `wrap_pi` for the dead-nop form in loops.

## Files

- `scratch_wrap/` (git-ignored): miniatures `m1..m12.c` + `.out`, pragma grids `p1.c`/`p2.c`,
  `sig.py` (signature condenser), `scan_wrap.py`, `scan_bnext.py`, `inloop.py`,
  `v530*.c` / `v152.c` (harness variants), `tu_00151020_fixed.c` (scratch unit copy for the
  `--data` check), `mk152.py` / `mkfix152.py` (generators).
- Re-check:
  `tools/dk.sh python3 tools/mwcc_try.py staging/MotionManager.c --data` and
  `tools/dk.sh python3 tools/mwcc_try.py src/tu_00151020.c --variants staging/fixes/tu_00151020__func_00152DA0.c --short`.
