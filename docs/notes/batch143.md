# Batch 143 (real build): tu_00332E20's group merged, tu_001DEA00 promoted

Queue item 143.

## Summary

- **Step 1 (merge)**: `staging/tu_00332E20.c` (batch 142) is `src/tu_00332E20.c`: **38 new C
  functions (0x1688 bytes)**, 44 of 56 C. sha1 OK at the first build; the staging file is
  deleted, its three parked files moved to `nonmatching/tu_00332E20/`.
- **Step 1 (declaration)**: `func_002081D0` is one shared `int func_002081D0(u16 id)` in types.h
  (tu_00332E20.c, tu_00300360.c and two parked files dropped their copies); every unit and
  parked score unchanged.
- **Step 2 (promotion)**: `staging/tu_001DEA00.c` (batch 144) is the new C unit
  `src/tu_001DEA00.c`: **77 new C functions**, 77 of 80 C. sha1 OK at the first build; the
  staging file is deleted, the parked func_001DF190 moved to `nonmatching/tu_001DEA00/`.
- **Step 2 (declarations)**: the three prototype conflicts each became one shared declaration;
  every unit and parked score unchanged (below).
- Progress after steps 1 + 2: 36.601% (2518 functions, 75 C units), sha1 OK (first commit,
  a32960d).
- **Step 3**: tu_001DEA00's two left functions **0x1DFAB0, 0x1E21E0 MATCH** (79 of 80 C; only
  the parked func_001DF190 is left), tu_00332E20's **0x3340F0 and 0x335A50 MATCH** (46 of 56
  C), **0x3372D0 parked at 98.1%** - and a **unit boundary finding**: tu_00332E20 starts at
  0x332310, not 0x332E20 (section "Unit boundary"; `NEEDS FABLE`). Then beyond the list
  **0x3368A0 (0x4B8), 0x333950 (0x778) and 0x334550 (0x880) MATCH** (49 of 56 C; still asm:
  0x335FE0 (needs the boundary), 0x335830 / 0x335220 / 0x3355B0 / 0x3372D0 / 0x3376F0 /
  0x3379F0 parked).
- Guide: §4 headers table (types.h, tu_00258A10.h rows, the new tu_001E2F60.h row), §6 the two
  blocks "tu_00332E20's functions under 0x400" and "tu_001DEA00, the battle's event scripts"
  (batch 142's and 144's idioms).

## Step 1: the merge of tu_00332E20

1. src (6 C functions from early batches, unchanged since batch 13) moved to the scratch
   directory; `configure.py` wrote a fresh skeleton (56 `INCLUDE_ASM` lines) - the guide §9 way
   to get a bare skeleton when src already has C bodies.
2. `tools/promote.py tu_00332E20`: 56 functions, 44 C, 12 INCLUDE_ASM, order identical.
3. `config/units.csv` unchanged (`tu_00332E20,c,0x332E20-0x337D30,,,`): no `.rodata` range, as
   the promotion list says (every `.rodata` item stays an extern).
4. `mwcc_try.py --data`: 44/44 MATCH; `ninja`: sha1 OK.
5. `staging/nonmatching/tu_00332E20/func_003355B0.c`, `func_003376F0.c`, `func_003379F0.c` ->
   `nonmatching/tu_00332E20/` (their check lines now name src); `staging/tu_00332E20.c` deleted;
   the src head comment says what the file is now.

**func_002081D0** (the main session's decision): `int func_002081D0(u16 id);` in types.h, next
to func_002081F0 (owner tu_002081B0 is asm). Dropped: src/tu_00332E20.c's `u16` copy,
src/tu_00300360.c's `int` copy, and the `int` copies of the standalone parked files
`nonmatching/tu_00300360/func_00306150.c` and `nonmatching/tu_00332E20/func_00335220.c`.
`tools/harness_all.py`: 74 units, 0 bad; `tools/check_parked.sh`: identical to the run before
the change (121 OK, 2 MATCH). So the shared u16 declaration stays.

func_002065B0 (u16 id here, int in tu_00300360.c) was not part of the decision and stays local
in each unit.

## Step 2: the promotion of tu_001DEA00

1. `config/units.csv` between tu_001DDC50 and tu_001E2F60:
   `tu_001DEA00,c,0x1DEA00-0x1E2F60,0x37AF50-0x37AFA0,,` (the promotion list's row); configure.
2. `tools/promote.py tu_001DEA00`: 80 functions, 77 C, 3 INCLUDE_ASM (func_001DF190 parked,
   0x1DFAB0, 0x1E21E0), order identical.
3. `mwcc_try.py --data`: 77/77 MATCH, the jump table and the three strings `data OK`; `ninja`:
   sha1 OK. No boundary change (batch 144's "Unit boundary").
4. `staging/nonmatching/tu_001DEA00/func_001DF190.c` -> `nonmatching/tu_001DEA00/`;
   `staging/tu_001DEA00.c` deleted.

**Prototype conflicts** (the main session's decision: one shared declaration if no unit or
parked score moves). All three moved; `harness_all.py` 75 units, 0 bad; `check_parked.sh`
identical to the run before (122 OK, 2 MATCH):

| function | shared declaration | what changed |
|---|---|---|
| func_0025CB60 | tu_00258A10.h: `void *func_0025CB60(void *x, u8 v, u8 k)` | the definition (tu_00258A10.c) returns the effect record (`return f;` - v0 held it already, same code) and passes `(int)x` to func_001CF000; tu_001DEA00.c includes tu_00258A10.h and dropped its copy |
| func_001E9210 | new `include/tu_001E2F60.h`: `void func_001E9210(void *s)` | the definition (tu_001E2F60.c) had `(void)`; s is unused there, but func_001E1350 sets a0 = s before the `jal` (the original's callee took it). `void *` because the script state has two local types (E2Scr / TdeScr) |
| func_001DE990 | types.h: `f32 func_001DE990(u8 *cmd)` (owner tu_001DE8B0, asm) | im_manager.c had `(void)`: its two calls now pass `s->f08`, which a0 held already (same code) |

func_0014FBE0 stays a local declaration per unit (batch 83's decision).

## Step 3: the item's list

| function | size | runs | what made it match |
|---|---|---|---|
| tu_001DEA00 0x1DFAB0 | 0x3B0 | 1 (9 forms) | func_001E05B0's form: `u16 fx; u16 k; u16 id;` then `QVec pos; QVec rot; QVec m[4];` (stack 0x9E / 0x9C / 0x9A, 0x80, 0x70, 0x30); degrees to radians as `3.1415927f * x / 180.0f`; vu0UnitMatrix, vu0Micro40(m, &rot), vu0TransMatrix by pos, vu0Micro70 by s->f2C, vu0TransMatrix by s->f30, then `SPR(int, 0xD60) = 11;` before `if (p != NULL)` |
| tu_001DEA00 0x1E21E0 | 0x3B0 | 2 (12 + 12 forms) | the fill loop with the count through a pointer local, `TdeEv *r = TDE_EV; int *n = &r->f64; for (i = 0; i < 16; i++) r->f24[(*n)++] = 0x5AA;` (the original's `t0 = &f64` register and MWCC's odd unrolled reuse come out by themselves); the resets through a block-local `TdeEv *r` (offsets in the displacement); the set-up test as three nested inlines (below) |
| tu_00332E20 0x3340F0 | 0x418 | 2 (3 + 9 forms) | func_00334DF0's sibling (new record type T33Swing, 0xE0, class D_00399040): `O33 *o = w->f14;` before `p = w->f10`, `T33A50 a = {0};` declared after the initialised pointer locals (the clear loop comes after their loads), `c.f124 = 0.0f;` before `c.f120 = a.f0->f0;` with no `T33Prm *` local |
| tu_00332E20 0x335A50 | 0x434 | 2 (+1 check) | `func_003358B0` made `static` (the original keeps a1 / v1 across its `jal`; global: 62.9%), the two early `return 0`s as nested `if (!(x < y)) { ... }` with the returns at the end (`bc1t` straight to them; early returns gave `bc1f; b`) |

TdeEv got its fields `u32 f24[16]` / `int f64` (0x24 / 0x64; batch 144's notes).

After the item's list (budget left, batch 139's precedent), tu_00332E20's next two:

| function | size | runs | what made it match |
|---|---|---|---|
| tu_00332E20 0x3368A0 | 0x4B8 | 4 (12 + 25 + 16 + 2 forms) | sparks of class D_00398FE0 (new record type T33Spk): `D_00399324` as an array (a plain `extern f32` is gp-relative: 85.4% -> 98.7%), the copy of the scratchpad vector 0x700000C0 as `vu0CopyVector(&v, ...)` (it stores through a1 = `&v`), the two axis pointers as `f32 *p[2]` (on the stack), the random value as the inline `t33_sgn()` = `2 * ((rand % 361) / 360) - 1`; t33_rand moved above it (no code change) |
| tu_00332E20 0x333950 | 0x778 | 5 (2 + 16 + 5 + 5 + 4 forms, 95.4% at the first) | the start of class D_00399040 (T33Swing; T33A40 / T33Swing / T33BoxP moved above it, T33Swing.f40 named): loads `tgt` before `pos`, loop locals `u16 *e; int cnt; u32 i;`, `u16 k;` at function scope with `T33A50 a = {0};` in an inner block (id s0 / k s1), and `func_00301D80(&d, &r)` - the callee (tu_00300360's point-to-box distance) takes the point too, which made the ApplyMatrix before it use a1 |
| tu_00332E20 0x334550 | 0x880 | 2 (2 + 2 forms, 99.8% at the first) | the start of class D_00399070 (T33Gate, moved above it; argument T33A70 = func_00336DB0's int[2]), 0x333950's form: vu0InversMatrix of the object, the axis by `!(|l.x| < |l.z|)` with nested `!(l.x <= 0.0f)` tests, the body's T33Prm read from `.rodata` D_00399090.. (`extern const`); the last 2 bad were the `lwc1` of the second `abs.s` operand scheduled above the first - a `__volatile__` abs.s inline (t33_fabs) keeps it after |

### Parked

| function | best | diff class | file |
|---|---|---|---|
| tu_00332E20 0x3372D0 (0x414) | 98.1% (5 bad) | FPR colouring of the first length test (length f1 / fabs f2 in the original, ours f2 / f1) - the class of the parked 0x3355B0; and it needs func_00332310 as static C in this file (boundary) | `nonmatching/tu_00332E20/func_003372D0.c` |

0x3372D0: 4 runs (6 + 144 + 16 forms) + the pragma sweep (58 forms, nothing moved). With
func_00332310 as an extern it is 49.6%; with it as a `static` C function above it 95.4% at the
first compile, 98.1% after the declaration order (m, q, a) and the for increment
`e = func_002082B0(e), i++`.

## Unit boundary (tu_00332E20) - for the main session

**tu_00332E20.c starts at 0x332310, not at 0x332E20.** Evidence:

1. func_003372D0 keeps `r` in a1 and a length in f2 across `jal func_00332310` (both are
   caller-saved). MWCC does that only for a callee it compiled above in the same file (batch
   80's rule, again in func_00335A50 / func_003358B0 above). The parked file compiles to 49.6%
   with func_00332310 extern and 95.4% (then 98.1%) with it `static` above.
2. func_00332310 (0x332310, 0x80: a random float lo..hi from the scratchpad LCG; map unit
   tu_00332310) is called only by tu_00332E20's func_00335FE0 and func_003372D0.
3. The class tables in tu_00332E20's own `.rodata` row (0x398FD0-0x399400) hold the functions
   between: D_00398FE0 = func_003323D0 / 0x3324E0 / 0x332500 / 0x332BF0 (map units tu_00332390,
   tu_00332500), D_00399000 = func_00332D30 / 0x332DE0 (tu_00332CF0) **and** func_00332E20 /
   0x3334C0 (tu_00332E20) in one table. func_00332390 and func_00332CF0 (the class starters) are
   called from tu_0024EDC0, like this unit's T33_START family.
4. The `.rodata` before 0x398FD0 (jtbl_00398F40, ending at 0x398FD0) belongs to tu_00329680,
   whose `.text` ends at 0x332310 - so 0x332310 is the start, not earlier.

Corrected rows (not applied - a boundary change waits for the main session):
- `config/units.csv`: `tu_00332E20,c,0x332310-0x337D30,,,` (or a new name for the start
  address; 65 functions: func_00332310, 0x332390, 0x3323D0, 0x3324E0, 0x332500, 0x332BF0,
  0x332CF0, 0x332D30, 0x332DE0 as INCLUDE_ASM lines above func_00332E20, in address order).
- `config/file_map.csv`: the `.text` rows tu_00332310 (0x332310-0x332390), tu_00332390
  (-0x332500), tu_00332500 (-0x332CF0), tu_00332CF0 (-0x332E20) joined into the tu_00332E20 row
  (0x332310-0x337D30); `config/functions.csv`'s tu_name of those nine functions.
- After it: func_00332310 as a `static` C function at the top (the form is in the parked file
  of 0x3372D0), then 0x3372D0 (98.1%) and func_00335FE0 (0x71C, its other caller) can be worked.
