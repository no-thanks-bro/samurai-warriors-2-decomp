# Batch 12 - large-function pass, Stage.c and im_manager.c (harness only)

Files: `staging/Stage.c`, `staging/im_manager.c` (no `staging/vu0_extra.h` needed).
Check: `tools/dk.sh python3 tools/mwcc_try.py staging/Stage.c --data` (same for
`staging/im_manager.c`). Runs = compile-compare runs for that function (a `--variants` run
counts as one; re-running only to view a diff also counted). [V] = verified with the harness,
[I] = inference.

## 1. Results [V]

| unit | functions | bytes | harness | gain this batch |
| --- | --- | --- | --- | --- |
| Stage.c | 67 / 72 | 17,600 / 19,568 (89.9 %) | `67/67 match`, exit 0, 60 x `data OK` | +7 functions, +8,480 bytes |
| im_manager.c | 59 / 81 | 12,768 / 30,416 (42.0 %) | `59/59 match`, exit 0, `data OK` "im_manager.c" | +7 functions, +5,376 bytes |

Stage VU0 (COP2) functions: 6 of 7 matched (0x195130, 0x195D40 new; 0x1957B0 parked).

### Stage.c

| addr | size | VU0 | status | runs | notes |
| --- | --- | --- | --- | --- | --- |
| 0x191B40 | 0x5B0 | no | MATCH | 1 | 12 rect tables 0x377600-0x377658 |
| 0x1920F0 | 0x700 | no | MATCH | 2 (+1 no-op) | 19 tables 0x377660-0x3776F0 |
| 0x1927F0 | 0x4F0 | no | MATCH | 1 | 12 tables 0x3776F8-0x377750 |
| 0x192CE0 | 0x580 | no | MATCH | 1 | 13 tables 0x377758-0x3777B8 |
| 0x193370 | 0x380 | no | MATCH | 8 | idioms 1 + 3 |
| 0x195130 | 0x380 | yes | MATCH | 5 | Distance2XZ, ApplyMatrix x3; idiom 2; needs static 0x194F50 |
| 0x195D40 | 0x300 | yes | MATCH | 4 | Normalize; idioms 4 + 5 |
| 0x194F50 | 0x1E0 | no | parked 87.3 % (was 84.7) | 4 | pure colouring x0/oz (t2/t0) |
| 0x1941E0 | 0x110 | no | parked 91.0 % (was 88.1) | 3 | temporaries v0/v1/a0 only |
| 0x194420 | 0x160 | no | parked 92.0 % | 2 | colouring a0/a2 in the mode-2 loop |
| 0x1957B0 | 0x310 | yes | parked 87.3 % (was 86.2) | 5 | FPU colouring (d coloured last) |
| 0x191570 | 0x50 | no | parked 70.6 % | 2 | lui at/ori at return constant |

All 59 5-byte region tables (0x3775E8-0x3777B8) are now emitted and `data OK`.
Caveat: 0x1954B0 and now 0x195130 match only with the parked 0x194F50 compiled `static`
(untagged) in front of them; in the real build 0x194F50 must be C.

### im_manager.c (dependency chain only)

| addr | size | VU0 | status | notes |
| --- | --- | --- | --- | --- |
| 0x226850 | 0x3C0 | no | MATCH (static) | f40 += rate * dt per phase, clamp [0, 1] |
| 0x226C10 | 0x400 | no | MATCH (static) | f20 / f30, clamp >= 0 |
| 0x227010 | 0x3B0 | no | MATCH (static) | f00 / f04 (x, y) |
| 0x2273C0 | 0x3E0 | no | MATCH (static) | f50 angle, wrap to [-pi, pi] |
| 0x2277A0 | 0x430 | no | MATCH (static) | step split at the next phase boundary |
| 0x227BD0 | 0xF0 | no | MATCH (static) | all records; asm fabs helper (idiom 10) |
| 0x229260 | 0x90 | no | MATCH | per-frame update (global, called from im_main.c) |

The chain was deeper than batch 11 recorded: 0x2277A0 keeps a0 / a1 / f12 / f4 across calls of
four leaves (0x226850, 0x226C10, 0x227010, 0x2273C0, each called only from it), so all four
had to be static C defined before it. The group used 17 runs in total (compiled together;
per-function counts are not separable): 0x227010 matched at run 4, 0x2273C0 at 5, 0x227BD0
at 6, 0x226850 / 0x2277A0 at 10, 0x226C10 at 15 (after removing a pragma, see 2), 0x229260
at 17 (first try).

## 2. Large-function method - what actually happened

Throughput (bytes matched per compile-compare run):
- Functions >= 0x350: 12,704 bytes in ~35 runs = **~363 bytes/run** (Stage 7,712 B / 19 runs
  = 406; im_manager chain 4,992 B / 16 runs = 312).
- Smaller this batch: 1,152 bytes (0x195D40, 0x227BD0, 0x229260) in ~6 runs = ~190 bytes/run.
- For comparison batch 11 (all small/medium): Stage ~76 bytes/run, im_manager ~355 bytes/run.
- Parked retry: 16 runs, 0 matches, 3 functions improved.
So large functions were NOT slower per byte - they were faster - when they are built from
pieces already solved in the unit (rect4 + static callees; the VU0 template of 0x1954B0; the
predicate inlines shared by five functions). Per function the cost was 1-8 runs.

What worked:
1. **Template first.** The four region functions were written straight from 0x191880's matched
   source and the condensed asm (lui/daddu/nop filtered out); 3 of 4 matched on the first
   compile, 5,920 bytes in 5 runs. 0x195130 started from 0x1954B0, 0x195D40 from the callers'
   prototypes.
2. **Find the shared inlines.** im_manager 0x226850-0x2277A0 are ~60 % the same five boolean
   predicates. Writing them once as inlines and fixing them in the smallest function fixed all
   five (2 runs took them from ~48 % to ~96 % at once).
3. **One file-level compile per fix when several functions share the fix** (one run shows all
   of them); `--variants` for one function's open question (declaration orders: 120
   permutations in one run; statement orders; compare forms).
4. Fix the first differing region only, then recompile; `--short` was enough every time.

What did not work / cost runs:
- m2c drafts: useful for plain control flow (0x193370 draft was right), useless when static
  callees keep values in t-registers (0x191B40: M2C_ERROR reads everywhere) and only a hint
  for materialised booleans (0x2277A0: goto soup; the asm pattern showed the inlines). For
  this kind of code the condensed asm listing was the better source.
- Speculative pragmas: wrapping functions in `opt_rebuildconditionals off` did nothing for
  the float ternaries and silently broke 0x226C10 later (4 runs lost). Revert a change that
  does not help immediately.
- python3 is not on the Windows host: edit scripts must run through `tools/dk.sh python3`
  (one no-op run lost).

Typical causes of the last few differing instructions (this batch):
delay-slot filling decided by an explicit `return;` (idiom 1); constant-vs-load order
(embedded assignment, statement order, idiom 2); a parameter modified in place vs a new local
(idiom 6); an argument re-copied from an s-register because it is a copy of the parameter
(idiom 5); float ternary orientation `a > b` vs `b <= a` (idiom 8); materialised booleans
through inline returns (idioms 3, 7); static callee clobber sets (idiom 11).

## 3. Parked-function retry (static callee / pass-through checks)

- (a) static callee: 0x194420 - all five same-file callees (0x1941E0 as C, 0x193E10, 0x194080,
  0x194330, 0x193CF0; each referenced only from Stage.c) made static: **no change** (and no
  other function regressed with them static). 0x194F50, 0x191570 are leaves; 0x1941E0 has
  only an extern callee; 0x1957B0's callee func_00194800 is also used by tu_00341D40 (cannot
  be static). -> did not apply.
- (b) pass-through / constant-argument: none of the five forwards parameters. -> did not apply.
- Improvements came from new statement-level idioms instead: 0x194F50 84.7 -> 87.3 (read
  `ox = r[0]` after x0's conversion: constant order fixed), 0x1941E0 88.1 -> 91.0 (`int m =
  D_004E2DC0[0];` declared first: a1/a2 fixed), 0x1957B0 86.2 -> 87.3 (`ymax *= 1.1025f` in
  place + embedded `(z = r[1])`). All five stay parked with updated notes in the file.

## 4. New idioms (not in decomp_guide.md / batch11.md)

1. **Explicit `return;` ending an if-arm keeps the last store out of the `b` delay slot**
   (`sb; b exit; ld ra` / `sb; b exit; nop` in the original, ours `b exit; sb`), 0x193370:
   `if (mode == 2) { B98[k] = 1; if (...) B98[k] |= 0x80; return; } else if (...) {...; return;}`
2. **Embedded assignment changes evaluation order / registers**: `p.z = 500.0f * (z = r[1]);`
   loads the 500.0f constant before the byte (lui a2 early); `z = r[1]; p.z = 500.0f * z;`
   loads it late into a1 (0x195130; also helped 0x1957B0).
3. **Materialised float compare `li 1; bc1f; li 0` + bnez/beqz** = an inline
   `static inline int ge1(f32 x) { return x >= 1.0f; }` tested as `ge1(v) == 0` / `!= 0`;
   `!ge1(v)` folds the negation and branches directly (0x193370).
4. **Fields copied to a stack Vec before a VU0 helper but used raw afterwards**: 0x195D40
   normalises `v` (`vu0Normalize(&v, &v)`) yet the following math uses `c->v1E0.x`, not `v.x`
   (reading v.x reloads it from the stack; the original keeps the field in an FPR).
5. **An argument re-copied from its s-register = a copy of the parameter is passed**:
   `func_00208D40(mode, (u8 *)c)` with `Cam *c = (Cam *)a;` gives `daddu a1, s2` before the
   call; passing `a` re-uses a1 (0x195D40).
6. **Parameter scaled in place**: `ymax *= 1.10249984f;` (original multiplies the copy of f13
   in place) vs a new local `ym` - different FPR colouring (0x1957B0).
7. **`&&` predicates as if-return inlines**: `if (r->fA0 & 0x80) return 0; return m->f20 <
   r->f60;` gives `beqz; nop; b end; li v1,0` (no sltu/xori); `return !(r->fA0 & 0x80) && ...`
   materialises the left side. Nested inline predicates (`rec_wait`, `rec_ended`, `rec_in`,
   `rec_out`, `rec_mid` in im_manager.c) reproduce MWCC's sltu/xori chains exactly.
8. **Float ternary orientation**: `(0.0f > x) ? 0.0f : x` -> `c.le.s 0,x; bc1t L; nop; b end;
   L: mov.s` (result preloaded with 0); likewise `(1.0f > v) ? v : 1.0f`, `(dt > t) ? t : dt`.
   `(0.0f <= x) ? x : 0.0f`, `(x < 0.0f) ? 0.0f : x` and `!(...)` forms give `bc1f` layouts.
   For if-conditions `x > PI` compiles to `c.le.s x,PI; bc1t skip`, `PI < x` to
   `c.lt.s PI,x; bc1f skip` (0x2273C0).
9. `opt_rebuildconditionals off` has no effect on these float ternaries but changes their FPR
   colouring (broke 0x226C10): do not add it without evidence.
10. **fabs with fixed $t1/$t2** (`mfc1 $t2,fX; lui $t1,0x7FFF; ori $t1,$t1,0xFFFF; and $t2,$t2,$t1;
    mtc1 $t2,fX`) is an asm helper (`fabs_bits` in im_manager.c, clobbers t1/t2); a union C
    version spills to the stack (frame 0x20). The same 5 instructions occur in 4 more
    functions (e.g. DistantView 0x23B310 inside func_0023B120, nonmatching).
11. **Static leaf callees must have the exact clobber set**: 0x2277A0 keeps a0/a1/f12/f4 across
    4 calls, so all 4 leaves had to be static C before it (not just "the callee"). Region
    functions: a static callee that leaves v0 alone lets MWCC reuse v0's last stored constant
    after the call (`sb v0, 0x1C(sp)` after `jal`) - plain `rect4(a, 0x50, ...)` in C.

## 5. Types / prototypes other units need

- Rec (im_manager, 0xC8): f00/f04 x/y with phase rates f08/f0C (in), f10/f14 (mid), f18/f1C
  (out); f20 rates f24/f28/f2C and f30 rates f34/f38/f3C (both clamped >= 0); f40 in [0,1]
  rates f44/f48/f4C; f50 angle rates f54/f58/f5C (wrapped to [-pi, pi]). Timeline: f60 start
  (vs Im.f20 time), fA8 local time, f64 end of phase "in", f68 start of phase "out", f6C its
  length; fA0 bit 0 used, bit 1 whole-step mode (func_00227BD0), bit 7 started [V offsets,
  meanings I].
- `void func_00229260(Im *m, f32 dt)` (global, im_main.c caller); `void func_00227CC0(Im *m,
  f32 dt)` (not done, extern); `int func_00244110(void)` and `extern int D_0039C678` (SeManager).
- Stage: `void func_00195D40(int mode, u8 *cam)`, `f32 func_00208D40(int mode, u8 *cam)`
  (0x193B30 now passes (mode, a), still MATCH), `u8 *func_00191570(int i, int x0, int z0,
  int x1, int z1)` (int parameters - the caller does not mask), `void func_00195130(Cam *c,
  u8 *r, u32 *bits, f32 ymax)`, `void func_001957B0(Cam *c, u8 *r, u32 *bits, f32 y, f32
  ymax)`, `extern f32 D_0039C648[2]` (per-buffer value tested >= 1.0f).
- Name suggestions (medium): func_00229260 `ImUpdate(m, dt)`, func_00227BD0
  `ImUpdateRecords`, func_002277A0 `ImRecAdvance`, func_00195D40 `StageUpdateVisibility`,
  func_00193370 `StageUpdateZoneMask`; the four rect functions `StageRegions2..5`.

## 6. What remains

- Stage.c: 5 parked functions (1,968 bytes): 0x191570 70.6 %, 0x1941E0 91.0 %, 0x194420 92.0 %,
  0x194F50 87.3 % (must be C for 0x1954B0 / 0x195130), 0x1957B0 87.3 %. All residuals are
  colouring / scheduling; the two checks did not apply.
- im_manager.c: 22 functions not attempted (17,648 bytes): 0x223540, 0x223760 (VU0),
  0x223EB0, 0x2241A0 (VU0), 0x2246A0, 0x224840, 0x224AC0 (VU0), 0x2254F0 (VU0), 0x225BF0 (VU0),
  0x226480, 0x226660, 0x227CC0, 0x227E80, 0x228310, 0x228730 (jump table 0x37BE30), 0x228A50,
  0x228D40, 0x2293A0, 0x2298E0, 0x229AD0, 0x229D30, 0x22A530.
- Real build: the seven im_manager chain functions are static; promote them together.
