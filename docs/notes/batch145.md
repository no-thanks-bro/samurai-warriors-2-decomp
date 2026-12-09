# Batch 145 (real build): tu_00332E20 starts at 0x332310

Queue item 145.

## Summary

- **Step 1 (boundary)**: tu_00332E20 is widened to **0x332310-0x337D30** (65 functions), the
  main session's decision from `docs/notes/batch143.md` "Unit boundary". The merge alone built
  with sha1 OK and the same progress number (37.023%, 2525 functions).
- **Step 1 (C)**: **8 new C functions** of the nine joined ones - func_00332310 (static), 0x332390,
  0x3323D0, 0x3324E0, 0x332BF0, 0x332CF0, 0x332D30, 0x332DE0 (0x420 bytes); 57 of 65 C.
  Progress 37.070% (2533 functions), sha1 OK.
- **Step 1 (templates)**: **0x335FE0** (0x720, the start of the sparks of a breaking object)
  and **0x332500** (0x6F0, the spark update) MATCH; 59 of 65 C.
- **Step 2 (tu_001E2F60)**: 0x1E73A0 (0x6E0) **parked at 96.6%** (12 runs + the pragma sweep):
  batch 141's guard / end loop matched its loop at once; the rest is one clamp's register /
  nop. The unit's `.rodata` 0x37AFA0-0x37AFC0 (jtbl_0037AFA0) is in `config/units.csv` (sha1
  OK); the parked 0x1E7040 stays 84.7% with it (registers only, the jump table lines agree).
- **Step 3 (tu_0027C110)**: 0x280960 (0x400) **parked at 95.3%** (12 runs) and its twin
  0x280520 (0x440) **parked at 95.5%** (4 runs); 0x280FB0 not started (budget). Both have
  the parked 0x285670's two-selection pattern; it is solved here (two inlines, int + u32
  parameters); what is left is where the board-size byte is loaded.
- **0x3372D0** stays parked at 98.1% (one more run, 72 forms, nothing moved; its parked file no
  longer carries its own copy of func_00332310).

## Step 1: the merge

1. `config/units.csv`: `tu_00332E20,c,0x332310-0x337D30,,,` (was 0x332E20-).
2. `config/file_map.csv`: the `.text` rows tu_00332310 (0x332310-0x332390), tu_00332390
   (-0x332500), tu_00332500 (-0x332CF0), tu_00332CF0 (-0x332E20) and tu_00332E20 joined into one
   row `0x00332310,0x00337D30,.text,mwcc,tu_00332E20,medium,"merged by hand in batch 145 ..."`.
   The four map units had no data rows of their own.
3. `config/functions.csv`: tu_name of the nine functions 0x332310-0x332DE0 = tu_00332E20.
4. `src/tu_00332E20.c`: nine `INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_X);` lines above
   func_00332E20 in address order, then `configure.py` (it wrote the nine `.s` files), `ninja`:
   sha1 OK, progress unchanged (37.023%). The src head comment names the new range.

## Step 1: the functions

| function | size | runs | what made it match |
|---|---|---|---|
| 0x332310 | 0x80 | 1 | `static f32 func_00332310(f32 lo, f32 hi) { return lo + (hi - lo) * (f32)t33_rand() / 65535.0f; }` (t33_rand moved to the top of the file) |
| 0x332390 | 0x40 | 1 | the free-list init of func_00333560 (sparks: T33Spk D_005EFB30[0x80], head D_0039C7EC) |
| 0x3323D0 | 0x110 | 3 (1 + 3 + 16 + 5 forms) | the start of a spark (class D_00398FE0), func_003335A0's form; the kind flag `p->f6` = **an enum local with the negated test first**: `T33Bool f; if (!(d.y < d.z)) f = T33_NO; else f = T33_YES; p->f6 = f;` (`bc1t L1; b J; li 0; L1: li 1`) - a u8 / int local, a ternary, an inline returning 0 / 1 all give the preset `li v0, 1` (92.3%); the enum with the positive test first 96.9% |
| 0x3324E0 | 0x20 | 1 | the free of func_00333620 |
| 0x332BF0 | 0x100 | 1 | the draw: `t = 1.0f - p->fC / p->f8->f14; t = 0.8f * (t * t); if (t != 0.0f)`, vu0Micro60 from the scratchpad matrix by f30.x, vu0Micro70 by f30.y, vu0TransMatrix by f20, func_002065B0 |
| 0x332CF0 | 0x40 | 1 | the free-list init (T33Tm D_005EF930[0x20], head D_0039C7E8) |
| 0x332D30 | 0xB0 | 2 (1 + 5 forms) | the start of class D_00399000: `T33Tm *p` declared before `int i = *a` (i s0, p s1), `int n = k; if (k < 2) n = (u8)(k + 1);` - an int local holding a u8 value gives the original's `andi a2, a3, 0xFF` when it is passed to the u8 parameter of func_0024F2C0 (a u8 local: no andi, 86.0%) |
| 0x332DE0 | 0x40 | 3 (1 + 4 + 7 forms) | the free of class D_00399000: `func_0024F2C0(w->f14, p->f08, *(volatile u8 *)&p->f0D);` - the volatile read of the last argument keeps it in the `jal` delay slot (every plain form loads a0 last, into the slot); an `(int)` first parameter did not move it |

| 0x335FE0 | 0x720 | 4 | the spark start of class D_00398FE0 (one spark per entry of the model's hit list): `T33A50 a = {(T33Prm *)b};` with `b` the spark parameters (Blk = T33SpkPrm); **a hoisted pointer local** `pp = (T33Vec *)o + 3;` before the loop gives the loop-invariant register (fp) - as a plain expression in the loop MWCC rebuilds it; `func_002081B0(id, 7)` with `u16 id` **unmasked** - needs a u16 prototype (see the header note below) |
| 0x332500 | 0x6F0 | 9 | the spark update (returns 1 when its time is out): two pointer pairs `pa` / `pb` by the kind `p->f6` (two switches), func_001FAED0's hit record and func_001FA780's ground probe on the stack; the impact strength **split in two locals** `e = p->f10 * (k * k); c = 1.0f - p->fC / m->f14; ... e * c` (one expression: 93.5%, `e *= c`: 97.3%); `top` computed **before** `g.f0 = &p->f20` (after: 97.5%); y0 read before the gravity add; the f32 locals declared `top, h, y0`; **the two angle wraps as a ternary macro** `T33_WRAP(a)` (vu0.h's inline wrap_h: 98.9% - its argument is loaded before the compare's constant, so the constant of the second wrap gets another register; every inline spelling, a volatile, a pointer local stayed at 98.9%) |

Types: T33Tm got its real layout (next, f04 time, f08 the entry, f0C / f0D the old / new part
number; 0x10); T33Spk moved to the top with its head (next, f4 id, f6 kind, f7, f8 the spark's
parameters T33SpkPrm (f10 / f14), fC time, f10 / f14 / f18); new T33SpkPrm and the enum T33Bool.
func_0024F2C0 (tu_0024EDC0, asm; batch 146 drafts it) is declared `void func_0024F2C0(O33 *o, int
i, u8 k)` here.
T33SpkPrm got its head (f0 gravity, f4 the spin's damping, f8 the bounce, fC the friction) and
replaces the old `Blk` (`typedef T33SpkPrm Blk;`); T33Hit moved up to 0x332500 and got its result
half (f18 flags as `union { u32 w; u8 b; }`, f20 the point and f30 the normal as `f32[4]`, so its
alignment stays 4 and the parked 0x3376F0's frame is unchanged); new T33Gnd (func_001FA780's
ground probe: f0 the point, f4 the kind, f10, f14 the height, f30 the normal); t33_fabs moved to
the top of the file.

**Header change (`include/types.h`)**: func_002081B0's declaration `u8 func_002081B0(int id, int
k);` is now inside `#ifndef T_2081B0_U16`. 0x335FE0 passes its `u16 id` parameter without a mask
(an int prototype adds `andi a0, a0, 0xFFFF`), StgTexture.c passes an int without a mask (a u16
prototype adds the mask there). tu_00332E20 defines `T_2081B0_U16` before its includes and
declares `u8 func_002081B0(u16 id, int k);` itself. harness_all: no unit changed; check_parked
unchanged.

## Step 2: tu_001E2F60

- `config/units.csv`: `tu_001E2F60,c,0x1E2F60-0x1EA370,0x37AFA0-0x37AFC0,,` (the jump table of
  0x1E7040; `tools/rodata_range.py` says "use no .rodata" because 0x1E7040 is still asm - the
  range is for its C version). configure + ninja: sha1 OK. 0x1E7040's one run with it: 84.7%,
  the same 36 lines (registers only; no jump-table line differs).
- 0x1E73A0: the model's animation step (two clamps of `time + t` to 0..length - 1, then the
  same step for every animated ModelInst2 part in the guard / end loop). What moved it:
  the clamp as **one asm statement holding both `max.s` and `min.s`** (two one-instruction
  inlines put the max.s before the bound's u32 -> f32 conversion: 88.9% -> 93.2%), and the
  first valid test written out with the model local `(k < E2_SET->n ? m != NULL : 0)` (the
  inline / macro forms swap m and the blend object between s4 and s3: 93.2% -> 96.6%). The
  residual at 93.2% was the second clamp: the original has `mtc1 $zero, $f1` right before
  the max.s **with no nop** and the bound in f0; ours puts a nop there (a zero by its own
  `mtc1 zero` asm too). The obvious next try - the zero inside the one clamp asm - was never
  compiled: three runs failed with "illegal operand" from my own string syntax (see idioms).
  E2Mi got the bit-fields b3 / b4 (0x20C bits 3 / 4; layout unchanged).

### Parked

| function | best | diff class | file |
|---|---|---|---|
| 0x1E73A0 (0x6E0) | 96.6% (18 bad) | the second clamp's nop / FPRs (shifts the loop's aligned labels) | `nonmatching/tu_001E2F60/func_001E73A0.c` |
| 0x3372D0 (0x414) | 98.1% (5 bad) | FPR colouring of the first length test (length f1 / fabs f2 in the original, ours f2 / f1); unchanged by the static callee | `nonmatching/tu_00332E20/func_003372D0.c` |
| 0x280960 (0x400) | 95.3% (17 bad) | the board-size byte: loaded once in the original, twice here (or once, but then the flag store moves into a delay slot) | `nonmatching/tu_0027C110/func_00280960.c` |
| 0x280520 (0x440) | 95.5% (17 bad) | the same as 0x280960 (its twin) | `nonmatching/tu_0027C110/func_00280520.c` |

Every newly parked function got its `tools/pragma_variants.py` run; none was helped.
`tools/check_parked.sh`: 126 parked files OK (MATCH 2, as before), BROKEN 0.

## Step 3: tu_0027C110

0x280960 and 0x280520 are twins: a state machine on D_005BE12C that picks the first marked
square of the list at D_005BE140 + 0x30EA, clears its mark, points the camera target
D_005C1550 at it (x / z of the board table D_0038C9F0 * 330.0f) and changes its price
(* 0.8f / * 1.2f, u32 both ways). What moved them:

- the two square selections (`size == 1` ? big board : small board, for x and then z, k * 14
  computed again in all four arms - the pattern that parked 0x285670 in batch 139): **two
  inlines whose parameter types differ but need no mask** - `int` for x, `u32` for z (k is
  an int from a byte load: a `u8` parameter adds an `andi`; int + int merges the arms, 241
  instead of 253 instructions). This should also be the answer for 0x285670 (there `sq` is
  an int too);
- the flag byte through `SgBits *f = &((T27SqF *)&T27_GAME->sq[k])->f4;` (the address + 0x2F0C
  in one register, as the original);
- the test after the loop bound-first: `if (n <= i)` (`sltu at`; `i >= n`, `!(i < n)`, an
  if / else or `if (i < n) break;` all give `sltu v0`);
- 0x280520: `if (!(r = func_00288B30(j, sq)))` (a separate statement tests s1 after the move).

Residual (both): the original loads the size byte once, after the flag byte's store, into
a2 - the same register as the bit-field value, so the store cannot move - and the second
selection reuses it. Our forms: both selections through the same lvalue (struct member or
the label D_005C127F) share the load but the bit-field value gets a1 and the store moves into
the `bne` delay slot (93.7%); the first through `1 == D_005C127A.size` and the second through
`1 == D_005C127F[0]` keep the store but load twice (95.3%).

## New idioms (also in guide §6, after "tu_00332E20's functions under 0x400")

- An enum local with the negated test first keeps a float compare's 0 / 1 branches (0x3323D0).
- An int local holding a u8 value gives the caller's `andi` before a u8 parameter (0x332D30).
- A volatile read of the last argument keeps its load in the `jal` delay slot (0x332DE0).
- A pointer local set before the loop gives a loop-invariant address its s-register (0x335FE0).
- A u16 parameter passed on unmasked to a callee that types.h declares `int`: the
  `#ifndef T_2081B0_U16` guard and a unit-local u16 prototype (0x335FE0).
- vu0.h's wrap_h as a ternary macro when the compare constant is built before the angle load
  (0x332500); a product argument split into two locals.
- `max.s` + `min.s` back to back: one asm statement with both instructions (0x1E73A0).
  MWCC asm strings: one literal per instruction ending in `
`; a `
` inside a literal gives
  "illegal operand"; the zero register is `zero`.
- A model pointer kept in the higher s-register: the valid test written out with the local
  (0x1E73A0).
- Two board-square selections in one expression chain: two inlines with int + u32
  parameters (0x280960); the test after a loop bound-first `n <= i` for `sltu at`.

## What remains

- tu_00332E20 (59 of 65 C): 0x335220 94.0%, 0x3355B0 96.9%, 0x335830 80.0%, 0x3372D0 98.1%,
  0x3376F0 97.9%, 0x3379F0 97.9% (all parked).
- tu_001E2F60 (59 of 73 C): 0x1E73A0 96.6% (new), 0x1E7040 84.7%, and the older parked ones.
- tu_0027C110 (80 of 97 C): 0x280960 95.3%, 0x280520 95.5% (new), 0x285670 76.9%; not tried:
  0x280FB0 (0x470) and the other large asm functions.

## For the next review

- **func_002081B0's two views**: types.h's `int id` declaration is now behind
  `#ifndef T_2081B0_U16`; tu_00332E20 declares `u8 func_002081B0(u16 id, int k)` itself
  (0x335FE0 passes a u16 parameter unmasked, StgTexture.c an int). When tu_002081B0 becomes C,
  its definition settles which view is "real"; the guard is the pattern for other shared
  prototypes whose callers disagree.
- **0x1E73A0's next run** (it is at its 12-run cap): the zero inside the one clamp asm,
  `"mtc1 zero, %1
" "max.s %0, %2, %1
" "min.s %0, %0, %3"` with an `"=f"` scratch output -
  three runs meant to test it failed only on my string syntax (see the parked file).
- **0x285670** (parked 76.9% in batch 139) should take 0x280960's answer to the two
  selections: int + u32 inline parameters (not u8 + int).
- The size-byte residual of 0x280960 / 0x280520 is one problem; a fix there fixes both.
- My commit script once ran detached (`&` inside a background shell): it still worked, but
  its harness temp files sat in `src/` while it ran - never run `mwcc_try.py` on a `src/` file
  while `tools/commit_batch.sh` is running (its `git add` takes all of `src/`).
