# Research 1 — compiler-behaviour study of the parked residual patterns (harness only)

Date: 2026-11-22. Compiler b210 with the project flags (`config/compiler.txt`) unless stated.
**[V]** = verified by running the compiler/harness here. **[I]** = inference.
Scratch work (not committed, git-ignored): `scratch_research1/` — `mini.py` (compile a small C
file with `//== name` variants and print compact disassembly or one grep line per variant),
`gen_prag_var.py` (turn one function into a `--variants` file with every optimizer pragma on/off),
`scan_*.py` (whole-game asm scans, see section 9), `opt_pragmas.txt` (the 68 `opt_*` pragma names
found in `mwccps2.exe` b210).

## 0. Result

| # | pattern | verdict | real functions now MATCH |
| --- | --- | --- | --- |
| 1 | loop guard not folded / no strength reduction | NARROWED | — |
| 2 | switch join, `andi` in the delay slot | **SOLVED** | func_002BB340, func_002B9890 (ObjAction) |
| 3 | register colouring only | OPEN | — |
| 4 | stack frame 16 bytes too small | NARROWED | — |
| 5 | GS macro OR operand order | OPEN | — |
| 6 | 0/1 index from a two-armed if/else | **SOLVED** (per-file pragma) | func_001FA5E0 (SecretsScene) |
| 7 | 16-byte copy through a2 | NARROWED (inline asm) | — |
| – | MovieTelop func_001F0E30 | OPEN (2 runs) | — |
| – | new: 4-byte stack slot at the top vs bottom of its 16-byte area | OPEN | — |

Harness lines (standalone fix files, `--data`):

```
func_002BB340 MATCH    0 bad  orig  58  comp  58  100.0%   staging/fixes/ObjAction__func_002BB340.c
func_002B9890 MATCH    0 bad  orig 172  comp 172  100.0%   staging/fixes/ObjAction__func_002B9890.c
func_001FA5E0 MATCH    0 bad  orig  29  comp  29  100.0%   staging/fixes/SecretsScene__func_001FA5E0.c
```

In-unit checks [V]: current `src/ObjAction.c` + both ObjAction fixes = 40/40 tagged functions MATCH,
`--data` OK. Current `src/SecretsScene.c` + `#pragma opt_rebuildconditionals off` after the
includes + func_001FA5E0 = 17/17 MATCH, `--data` OK (also 17/17 with push/pop around the function).

Facts that hold for every pattern [V]:
- No other compiler build helps: in the grid over all 23 builds (with `-flag` and `-pragma`
  forms) the best scores for 0x2BB4A0 / 0x2BA650 / 0x2BA400 (10 / 18 / 54 bad) and func_001B4B70
  (3 bad) come only from b198/b205/b210; every older build is worse.
- Pragmas apply per **caller** function: a `#pragma` around an `inline` callee does not change how
  its body is optimised once inlined (tested with opt_propagation / opt_strength_reduction /
  optimization_level 2, with and without `-inline deferred` / `-inline bottomup`).
- `#pragma global_optimizer off` changes nothing at `-O4,p`; `#pragma optimization_level N` does
  work per function (levels 0-2 also drop scheduling: `jr ra; nop`).

---

## 1. Loop guard not folded (ObjAction 0x2BB4A0, 0x2BA650, 0x2BA400) — NARROWED

**Shape.** Original: `addiu s0,zero,1; sltu at,s0,v0; beqz at,exit; nop` (start value kept in a
register for the guard) and `sll; addu` recomputing `i*3` / `j*4` each pass, bottom test
`bnez v0,loop; nop`. MWCC: `sltiu at,v0,2; bnez at,exit; addiu s0,zero,1` and an extra IV
`addiu s1,s1,3` in the bottom delay slot.

**Minimal reproduction** (`scratch_research1/p1_*.c`): the second loop of 0x2BB4A0 alone
(`for (i = 1; i < D_0039C740; i++) { if (act_flip(i)) ...; else if (D_0038DDC0[D_0039C71C[i].type].f10 & 0x20) ...; }`)
gives the folded/strength-reduced shape, exactly as the real function.

| tried (one change each, repro unless stated) | effect |
| --- | --- |
| all 68 `opt_*` pragmas on/off, peephole, schedule, global_optimizer, optimize_for_size, optimization_level 0-4 | only `opt_propagation off` unfolds the guard (SR stays); only `opt_strength_reduction off` removes SR (guard stays folded); `opt_rotateloops off` removes the guard copy entirely |
| `opt_propagation off` + `opt_strength_reduction off` | repro loop = original loop exactly (registers aside) |
| same two pragmas on real 0x2BB4A0 / 0x2BA650 | second loop right, but the *other* loop of the same function goes wrong: 0x2BB4A0 loop 1 loses its SR (`s1 += 0x70`) and folded guard (`beqz s0`); 0x2BA650 gets a guard on its `i < 50` loop and hoists the float constants. 10→24 and 18→41 bad |
| full pragma sweep on real 0x2BB4A0 / 0x2BA650 | nothing better than base (0x2BA650: SR off 18→15 bad) |
| `int` i with `(u32)` compare, i as parameter (u32/int), loop in an inline helper (with/without parameter), goto loop, `D > i`, `D_0039C71C + i`, `register`, i used after loop, `i = i + 1`, `unsigned long` / `long long` / `unsigned short` i, address of i taken after the loop, inner-block i, `i = D ? 1 : 1`, `while`, two reaching defs of 1, `do-while` with explicit guard, bound through a pointer, bound through an inline accessor (u32/int) or macro, element via inline accessor, struct field / 1-element array / union counter, C99 / C++ for-scope, explicit `i*3` byte index, init before an if / label between init and loop, `&i` through an inline, `*&i`, dead `if (0) f(&i)` | all fold the guard and strength-reduce (except: `long`/`long long` lose SR but use 64-bit ops; `&i` taken → stack) |
| `i++` in two places (continue / both arms) | SR gone, guard folded, two `addiu` in the output (original has one) |
| `for (;;) { if (i >= D) break; ... }` / `while (1)` | guard unfolded, SR stays, test at top (not the original layout) |
| all 23 builds | no build reproduces it |

**Whole-game scan [V]** (`scan_guard.py`): the "constant start kept in a register for the guard"
shape occurs **only in these three ObjAction functions** in all 5,260 asm functions (the other 6
hits are min/max code or loops with variable bounds, false positives). So this is a one-unit
quirk, not a general pattern; solving it unlocks only these 3 functions.

**Why it is NARROWED, not solved.** In each of the three functions one loop is compiled as with
propagation+SR on and another as with both off, so no per-function or per-file setting explains it
[V], and every C spelling tried is canonicalised to the folded form [V]. The two missing
optimisations come from two independent passes (copy/constant propagation and the induction-variable
pass) [V], so the cause must disable both for one loop: something that makes the loop counter not
a tracked scalar until after both passes ran [I].

**Next hypotheses:** (1) the original loops sit in a `static` (non-inline) helper in another
compilation unit that was compiled with `opt_propagation off` + `opt_strength_reduction off` and
the "function" here is really two functions merged — check the call graph for a missing `jal`
(unlikely); (2) a K&R-defined function or an unprototyped call inside the loop changes the
counter's type handling; (3) leave the three functions parked (cheap: 3 functions).

---

## 2. Switch join with `andi` in the delay slot (ObjAction 0x2BB340, 0x2B9890) — SOLVED

**Shape.** Original end of a u8 switch: default arm `b join; nop`, join
`b next; andi a1,a2,0xFF` (the conversion back to int in the join's own delay slot). MWCC:
default arm `b join+4; andi a1,a2,0xFF` (delay slot filled from the target and retargeted), join
`andi; b next; nop`.

**Minimal reproduction** (`p2.c`):
```c
void f(int i, int a1) {
    if (flag(i)) { u8 k = a1; switch (k) { case 0: k = 1; break; case 2: k = 3; break;
                                            case 1: k = 0; break; case 3: k = 2; break; }
                   a1 = k; }
    else a1 = (u8)a1;
    g(i, a1);
}
```

| tried | effect |
| --- | --- |
| `default: break;`, default first / in the middle, `default: ;`, `default: k = k;`, no last break | same as base (target fill) |
| if/else-if chain, case order 0-1-2-3, assignments of a1 inside the cases, `int k`, u8 k for the whole function, ternary call, `return g()`, negated if, goto join, else-first goto | same or worse |
| `-O4,s`, `-O4`, `-O3,p`, `-O3,s`, `-opt nointrinsics` | same |
| **`default: k = a1; break;`** (re-narrow the *int* into the u8 again) | **original shape** [V] |

**Recipe.** Give the switch an explicit default that re-assigns the u8 from the original int
value — a statement that is redundant in C:
```c
/* before (MWCC: b join+4; andi ... in the default arm) */
u8 k = a1;
switch (k) { case 0: k = 1; break; ... case 3: k = 2; break; }
/* after (original: default `b join; nop`, join `b next; andi a1,a2,0xFF`) */
u8 k = a1;
switch (k) { case 0: k = 1; break; ... case 3: k = 2; break; default: k = a1; break; }
```
In an inline helper: `static inline u8 flip_dir(int a) { u8 kk = a; switch (kk) { ...; default: kk = a; break; } return kk; }`.
Mechanism [I]: the re-narrowing is an `andi` that is only found redundant late, so the default edge
keeps its own (finally empty) block; the join block is then scheduled with its conversion in its
own delay slot first, and the default's `b join` can no longer be filled from the target (a branch
cannot go in a delay slot), so it gets `nop`.

**Recognise it:** an unconditional `b X; nop` whose target `X` is itself `b Y; <insn>`, at the end
of a compare chain on a masked byte. Whole game [V] (`scan_bfill.py`): this "b;nop → b" shape
occurs 49 times in 24 units (vs 3,338 normal target fills), e.g. Weapon (6), StateShop (4),
im_manager (3), tu_0033BE60 (2); the two ObjAction ones are exactly the parked functions. The
others come from other constructs (nested ternaries, `if (c) v = x; return v;`); whether the same
"redundant re-assignment in the empty arm" trick works there is untested [I].

**Second fix needed for 0x2BB340:** the first call `func_002BAF70(i, a1)` had an extra
`andi a1,a1,0xFF` in its delay slot because func_002BAF70 was declared `(int mode, u8 a1)`. The
original passes the int unmasked, so func_002BAF70 takes `int a1` and does `switch ((u8)a1)`;
func_002BAF70 still matches (its entry `andi` comes from the cast) [V]. A K&R definition also
works [V]. func_002BAF70 has no other callers in the game [V].

Matched: func_002BB340 (84.7% → MATCH), func_002B9890 (96.0% → MATCH). Fix files:
`staging/fixes/ObjAction__func_002BB340.c`, `staging/fixes/ObjAction__func_002B9890.c`.

---

## 3. Register colouring only — OPEN

- **func_001B4B70 (Bullet):** q->f1A loaded into a1 (q's own register) in the original, a0 here.
  Full pragma sweep (146 variants): nothing better than 3 bad. All builds: none matches. Tried in
  addition to the earlier list: parameter reuse as int / pointer / u32 (expression and statement
  form, nested), the same with `opt_lifetimes off` / `opt_scalarizeliveranges off`, `&p->f30`
  first, tmp in the inner block, switch on a struct field, `(s8)` compare, `pp = p` late, inline
  predicate. All a0 [V]. [I] a0 would be blocked only if p's copy to s0 came after the load in the
  IR; no C order tried achieves that.
- **func_00245560 (SeManager), func_002B9B40 (ObjAction):** full pragma sweep — no pragma lowers
  the bad count (13 and 20) [V]. 0x2B9B40 local copy of the a0 parameter / `register` parameter:
  no change.

No compiler setting moves the colouring; it is decided by the IR order of the source [I]. Best next
step: none that is cheap; keep them parked. See section 8 for the stack-slot half of 0x2B9B40.

---

## 4. Stack frame 0x90 vs 0x80 (SeManager 0x245190) — NARROWED

**Facts [V].**
- `dsll32/dsra32` before each use of the counter is MWCC's int→long conversion; it is redone at
  every use (never CSE'd across calls) when the int is passed to a `long` parameter
  (func_002EA130) or compared as `(u64)` — reproduced in miniature.
- The increment `dsll32 v0,s0; dsra32 v0,v0; addiu s0,v0,1` is reproduced in miniature by
  `idx = (int)(long)idx + 1` (only that spelling; `idx = (long)idx + 1` gives `daddiu` + re-extend,
  `long idx` with `(int)` uses re-extends after the add). On the real function this spelling makes
  MWCC sign-extend s0 in place (59 bad), so it is not the original either.
- 16 unused bytes of frame: not produced by any of dead local arrays, 16-byte struct locals
  (int / u64 / aligned(16)) copied to globals, `long` locals, address-taken locals inside an inlined
  helper (live or dead), unused volatile arrays (MWCC drops all of these).
- Scan (`scan_frame.py`): only 11 remaining asm functions have more frame than their stack
  accesses need; 4 of the 5 inspected do 64-bit (GS tag) arithmetic with `dsll32`, like 0x245190.

[I] The unused slot is probably a spill/home slot of a 64-bit temporary that ended up in
registers (the int→long value). Next hypothesis: give the long value its own variable that lives
across the whole loop under high register pressure (8 live values), so the allocator spills it
and rematerialises the sign extension at each use.

---

## 5. GS macro OR operand order (RelayCamera 0x343710 / 0x343800) — OPEN

| tried (0x343710) | bad |
| --- | --- |
| all 12 orderings/groupings of the three OR terms (`A|B|C`, `A|(B|C)`) | best 2 (current `y|x|z` = `z|(y|x)`) |
| Sony order with sums / coordinates in locals in 4 statement orders, p[9] first, `u64` temporaries in z-y-x order, `zz | (x|y)` with u64 temporaries, `|=` chains | 33-63 |
| GS_X/GS_Y as `(x+0x700)<<4`, `*16`, `x*16+0x7000`, `x + 2048 - 512/2`, mixed forms, x both macro orders | best 2 |

MWCC rebuilds the expression tree from the final expression only (temporaries are propagated
away); the operand order of `|` and the evaluation/colouring order both follow the source order of
that tree, so "x first in the OR, y chain evaluated first" was not reachable [V]. Next hypothesis:
a form where the y term is *more complex* than the x term in the tree (so it is evaluated first)
while x stays the left operand, e.g. an extra cast or a macro that wraps only the y argument.

---

## 6. 0/1 index from a two-armed if/else (SecretsScene 0x1FA5E0) — SOLVED (per-file pragma)

**Shape.** Original `bne a0,v0,L; nop; b J; daddu a0,zero,zero; L: addiu a0,zero,1; J:`; MWCC
turns every two-armed form into `xor`+`sltu`.

**Minimal reproduction** (`p6.c`): `int r; if (a == b) r = 0; else r = 1; return r;` →
`xor; sltu` by default, branches with the pragma. Same for `==const`, `<`, bit tests, `return 0 /
return 1`, u8 results. A two-armed assignment to a *global* stays branchy either way.

| tried (real function) | bad |
| --- | --- |
| two-armed if/else with int / u8 / short / u32 i, redundant else, `!=` first, goto, blocks, ternary u8, copy of the parameter | 19 |
| `switch (id - X) { case 0: i = 0; break; default: i = 1; }` (also `^`, default first) | 4 (branch layout right, `subu`+`beqz` instead of `bne`) |
| `opt_generateconditionalassignments off`, `opt_collapselogicalselectionintobittest off` | 19 |
| full pragma sweep (146 variants) | only **`opt_rebuildconditionals off` → MATCH** |

**Recipe.**
```c
/* at the top of src/SecretsScene.c, after the #includes */
#pragma opt_rebuildconditionals off
...
int func_001FA5E0(int id)
{
    int i;

    if (id == D_00582DE0.p28->f14E) {
        i = 0;
    } else {
        i = 1;
    }
    return D_00582DE0.step >= 6 || 0.0f < ((SecretScene *)&D_00582DE0)->e[i].f20;
}
```
`#pragma push` / `opt_rebuildconditionals off` / function / `#pragma pop` gives the same unit
result (17/17) [V]; the 16 other SecretsScene functions do not react to the pragma, so file-level
vs function-level cannot be decided from this unit [V].

**It is not a global flag [V]:** `-pragma "opt_rebuildconditionals off"` on all 32 src units breaks
10 functions that match today (HorseModel func_002F39B0, MovieTelop func_001F1540/func_001F16D0,
ObjAction func_002BAFE0, StateDemo func_001C5F10/func_001C6010, StateInitialize func_001611A0,
ev_config func_00216B70/func_002175D0, tu_0027C110 func_00287BF0). Several of them need the
if-conversion of `x ? 1 : 0` (e.g. func_001C5F10, whose comment says `!= 0` gives the wrong
register order), so those files were compiled with the default (on).

**Recognise it:** a single compare-and-branch immediately followed by a two-armed constant 0/1
assignment into a register: `bne/beq ...,L; nop; b J; li rd,A; L: li rd,B; J:`. Under the default
setting MWCC never emits this for a register (it emits `xor/sltu`, `slt`, `sltu zero`) [V]; the
only other ways seen to get branches are inline helpers / `&&`-`||` values / switches [I].
Scan (`scan_rc.py`, chains excluded): 153 such sites in 55 units — PartsSugo6 11, tu_00151020 9,
MiniMap 8, StateShop 8, tu_0019F230 8, tu_0029D080 7, tu_00327170 6, tu_00167600 5, ... These are
the candidate units for `opt_rebuildconditionals off` (to be confirmed per unit: the first function
there that only matches with the pragma, and no matched function that breaks with it).
**Agent rule:** when a two-armed 0/1 (or two-constant) assignment must stay branchy and every
if/else form gives `xor/sltu`, add `#pragma opt_rebuildconditionals off` to the unit, re-run the
whole unit; keep it only if nothing else breaks.

Matched: func_001FA5E0 (75.9% → MATCH). Fix file: `staging/fixes/SecretsScene__func_001FA5E0.c`.

---

## 7. 16-byte copy through an address register + a2 (SecretsScene 0x1FA780) — NARROWED

The data register is fixed: `lq a2,0(src); sq a2,0(dst)` is Sony's libvu0
`sceVu0CopyVector` (inline asm with `$6` hard-coded) [I, from the register choice]. Written as
`__asm__ __volatile__("lq $6,0x0(%1)\n sq $6,0x0(%0)" : : "r"(v0), "r"(v1) : "$6")` in an inline
helper, MWCC now uses a2 [V] but folds `p + 0x10` into the `sq` offset (`sq a2,0x10(s0)`, original
`addiu a1,s0,0x10; sq a2,0(a1)`) and the two `sb` before swap v0/v1: 19 → 17 bad [V]. Tried:
float[4] parameters, two asm statements, register locals, "memory" clobber, `$a2` name,
`volatileasm` / `asm_volatile` / `asm_nonvolatile` pragmas — all 17. MWCC parses inline asm
instructions and optimises their addressing [V]. Next hypothesis: an operand form MWCC cannot fold
(e.g. the pointer used as a plain register operand in another instruction of the same asm block).
VU0/inline asm is out of scope per guide section 7, so this stays parked.

---

## 8. New recurring residual: 4-byte stack slot at the top instead of the bottom of its 16-byte area

func_001FDAA0 (StgTexture, 4 bad: `ret` at 0xDC, original 0xD0) and func_002B9B40 (spilled a0 at
0xBC, original 0xB0) show the same thing: the original puts a 4-byte stack variable at the
**start** of a 16-byte area, MWCC here at the **end** [V]. In the original both look like
allocator spills placed bottom-up after the 16-byte `sq` spills; here the variable gets a top-down
local home. Not changed by: `volatile`, a dead `&ret`, unused volatile arrays before/after,
`u64`/`long` type (8-byte slot at 0xE8, worse), a local copy of the parameter, `register` [V].
Same family as pattern 4 (unused stack in the original) [I]. OPEN; worth one focused look since it
blocks at least 2 functions that are otherwise identical.

---

## 9. MovieTelop func_001F0E30 — OPEN (2 runs)

Chained `cnt[0] = cnt[1] = 0` (both orders): no change; swapping the two zero stores 25 → 23 bad;
`irocseglobaladdresses on/off`: no change; `opt_propagation off`: worse. The "two luis" of the
original suggest D_00582DA0/DA4/DC0/DC1 are separate variables in the original source (each access
gets its own `%hi`), not members of one struct D_00582B90 [I] — next thing to try: separate externs
for those addresses in this unit.

---

## 10. Per-file / per-function build settings in this game

- **Proven per-file (or per-function) difference [V]:** SecretsScene.c func_001FA5E0 only matches
  with `opt_rebuildconditionals off`, while at least 7 other units need it on (10 functions). This is
  the first evidence that Koei changed optimizer pragmas inside the project; `docs/compiler.md`
  section 6 ("no sign of files built with different flags") needs this exception.
- The command-line flags stay as they are: no build and no flag change improved any pattern; the
  pattern-1 shapes are not explained by any per-function setting (two loops in one function
  behave differently).
- Scans for further per-file evidence (`scratch_research1/scan_*.py`, whole game):
  `scan_rc.py` (branchy 0/1 into a register, 153 sites / 55 units: candidate rebuild-off units),
  `scan_bfill.py` (b;nop→b delay-slot shape, 49 / 24 units), `scan_guard.py` (pattern 1: only
  ObjAction), `scan_frame.py` (unused frame space: 11 functions).
- Optimizer pragmas that change code at `-O4,p` (from the sweeps, one switch at a time):
  opt_propagation, opt_strength_reduction, opt_rotateloops, opt_common_subs, opt_rebuildconditionals,
  opt_rebuildlogicals, opt_arithtransformation, opt_repositioncode, opt_returnloopdepthinstatementvalue,
  peephole, schedule, optimize_for_size, optimization_level 0-2. Crash (internal compiler error):
  opt_prelinearize off, opt_generateconditionalassignments on, opt_pointer_analysis on. The rest
  (opt_lifetimes, opt_loop_invariants, opt_dead_code, opt_unroll_loops, opt_vectorize_loops,
  global_optimizer, ...) did not change any of the tested functions.

## 11. Guide changes proposed (docs/decomp_guide.md section 6)

1. Replace "A two-armed if/else producing 0/1 is always if-converted (xor+sltu)" by: "... under the
   default setting; if the original keeps `bne; nop; b J; li 0 / L: li 1`, the unit (or function)
   was built with `#pragma opt_rebuildconditionals off` (SecretsScene.c). Add it, re-run the whole
   unit, keep it only if nothing else breaks."
2. Add under Switch: "Default arm `b join; nop` + join `b next; andi rX,rY,0xFF`: add
   `default: k = a1; break;` re-narrowing the int (ObjAction func_002BB340 / func_002B9890)."
3. Add under Types: "A callee with a `u8` parameter makes every caller mask the argument
   (`andi` in the jal delay slot); if the original call passes the raw int, the parameter is `int`
   and the callee casts (`switch ((u8)a1)`) — or the callee is K&R-defined."
4. Add a note that loops whose guard keeps the start value in a register (`sltu at,s0,v0` after
   `addiu s0,zero,1`) are not reachable with known C (ObjAction only) — do not spend runs on them.
