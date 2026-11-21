# Batch 11 - Stage.c and im_manager.c (harness only)

Files: `staging/Stage.c`, `staging/im_manager.c`. (`staging/vu0_extra.h` was created for
vu0CopyMatrix and removed again at the end: the same helper, identical text, appeared in
`include/vu0.h` during the session ("added in batch 10", proved on 0x335920).)
Check: `tools/dk.sh python3 tools/mwcc_try.py staging/Stage.c --data` (and the same for
`staging/im_manager.c`). Iterations = compile-compare runs for that function (a `--variants`
run counts as one). [V] = verified with the harness, [I] = inference.

## 1. Stage.c (0x191570-0x1961E0, 72 functions, 19,568 bytes)

Summary: stage / field-grid code that lives mostly in the scratchpad. Work area at SPR
0x7E0..0x8A0 and 0xB50..0xC80 (offsets below), a vertex/cell grid (`Cell`, 0x14 bytes, SPR
0x7F0, (w+1) x (h+1) with w/h = SPR 0x840/0x841), block grids of 50 x 50 `Blk` records
(0xC bytes, SPR 0x7F4 + 4*i, origin bytes at SPR 0x842 + 2*i), visibility bitmaps
`D_004CAE20[2][5]` (0x1E90 bytes each, 250 x 250 bits; [SPR 0x88C] = double buffer), region
rectangles {x0, z0, x1, z1} in .rodata (45 5-byte tables), the projection matrices at SPR
0x890 + 0x40*k, the per-zone height table SPR 0xB7C (f32[5], 1000 apart), file buffers SPR
0x880 / 0x884 / 0xB54[5] / 0xB68[5] loaded from LINKDATA BNS 0x43F + stage-5 / 0x4E6 / 0x546.
7 COP2 functions (21.5 % of the bytes). Own data: .rodata 0x3775E8-0x3777D0 (45 rect tables +
"Stage.c"), .sbss 0x39C4EC (`u32 *` LINKDATA block), .bss 0x4CAE20 (the bitmaps).

Result (end of batch): `60/60 match`, `--data` clean (`data OK` for "Stage.c" @0x3777C0 and the
three 5-byte rect tables @0x3775E8/F0/F8), exit 0.
- **60 of 72 functions MATCH, 9,120 of 19,568 bytes (46.6 %)**.
  VU0 (COP2): 4 of 7, 1,760 of 4,208 bytes (0x193990, 0x194760 taken, 0x1954B0, 0x195AC0).
  Non-VU0: 56 of 65, 7,360 of 15,360 bytes (0x193AB0 uses only vu0CopyVector, counted here).
- Caveat: 0x1954B0 matches only because the parked 0x194F50 is compiled (static, untagged) in
  front of it (section 4, idiom 1); in the real build it needs 0x194F50 as C.
- Parked (5): 0x191570 70.6 %, 0x1941E0 88.1 %, 0x194420 92.0 %, 0x194F50 84.7 %, 0x1957B0 86.2 %.
- Not attempted (8): 0x195D40 (0x300, VU0), and the >= 0x350 ones 0x193370, 0x195130 (VU0),
  0x191B40, 0x1920F0, 0x1927F0, 0x192CE0 (region-rectangle functions, siblings of 0x191880).

| addr | size | VU0 | status | iter | helpers / data |
| --- | --- | --- | --- | --- | --- |
| 0x191570 | 0x50 | no | parked 70.6% (constant CSE / at schedule) | 6 | |
| 0x1915C0 | 0x30 | no | MATCH | 1 | |
| 0x1915F0 | 0x50 | no | MATCH | 2 | |
| 0x191640 | 0x80 | no | MATCH (static) | 2 | |
| 0x1916C0 | 0xA0 | no | MATCH (static) | 1 | |
| 0x191760 | 0xA0 | no | MATCH (static) | 1 | |
| 0x191800 | 0x80 | no | MATCH (static) | 1 | |
| 0x191880 | 0x2C0 | no | MATCH | 4 | rect tables D_003775E8/F0/F8 |
| 0x191B40 | 0x5B0 | no | not attempted | | |
| 0x1920F0 | 0x700 | no | not attempted | | |
| 0x1927F0 | 0x4F0 | no | not attempted | | |
| 0x192CE0 | 0x580 | no | not attempted | | |
| 0x193260 | 0x110 | no | MATCH | 6 | |
| 0x193370 | 0x380 | no | not attempted | | |
| 0x1936F0 | 0x80 | no | MATCH | 1 | |
| 0x193770 | 0x10 | no | MATCH | 1 | |
| 0x193780 | 0x20 | no | MATCH | 2 | |
| 0x1937A0 | 0x70 | no | MATCH | 4 | |
| 0x193810 | 0xA0 | no | MATCH | 3 | |
| 0x1938B0 | 0xE0 | no | MATCH | 2 | |
| 0x193990 | 0x120 | yes | MATCH (static) | 2 | CopyMatrix (new), MulMatrix x2 |
| 0x193AB0 | 0x80 | copy | MATCH | 5 | CopyVector (opt_propagation off) |
| 0x193B30 | 0x90 | no | MATCH | 4 | |
| 0x193BC0 | 0x40 | no | MATCH | 1 | |
| 0x193C00 | 0xD0 | no | MATCH | 1 | |
| 0x193CD0 | 0x20 | no | MATCH | 1 | |
| 0x193CF0 | 0x30 | no | MATCH | 1 | |
| 0x193D20 | 0xF0 | no | MATCH | 1 | |
| 0x193E10 | 0x270 | no | MATCH | 3 | "Stage.c" |
| 0x194080 | 0x160 | no | MATCH | 2 | |
| 0x1941E0 | 0x110 | no | parked 88.1% (register colouring a1/a2) | 5 | |
| 0x1942F0 | 0x40 | no | MATCH | 1 | |
| 0x194330 | 0x70 | no | MATCH | 1 | |
| 0x1943A0 | 0x80 | no | MATCH | 1 | |
| 0x194420 | 0x160 | no | parked 92.0% (register colouring a0/a2) | 8 | |
| 0x194580 | 0x30 | no | MATCH | 1 | |
| 0x1945B0 | 0x90 | no | MATCH | 1 | "Stage.c" |
| 0x194640..0x194670 | 0x10-0x20 | no | MATCH (4) | 1 each | |
| 0x194690 | 0x50 | no | MATCH | 1 | |
| 0x1946E0 | 0x80 | no | MATCH | 1 | |
| 0x194760 | 0x40 | yes | MATCH (taken from staging/vu0) | 0 | ClampVector |
| 0x1947A0 | 0x60 | no | MATCH | 1 | |
| 0x194800 | 0x30 | no | MATCH | 1 | |
| 0x194830 | 0xB0 | no | MATCH | 7 | |
| 0x1948E0 | 0x30 | no | MATCH | 2 | |
| 0x194910..0x194940 | 0x10-0x20 | no | MATCH (4) | 1 each | |
| 0x194960 | 0x30 | no | MATCH | 3 | |
| 0x194990 | 0xC0 | no | MATCH | 2 | |
| 0x194A50 | 0x190 | no | MATCH | 1 | |
| 0x194BE0 | 0x80 | no | MATCH | 1 | |
| 0x194C60 | 0x60 | no | MATCH | 1 | |
| 0x194CC0 | 0xB0 | no | MATCH | 1 | |
| 0x194D70 | 0x40 | no | MATCH | 1 | |
| 0x194DB0 | 0x30 | no | MATCH | 1 | |
| 0x194DE0 | 0x170 | no | MATCH | 1 | |
| 0x194F50 | 0x1E0 | no | parked 84.7% (register colouring t0/t2) | 8 | |
| 0x195130 | 0x380 | yes | not attempted | | |
| 0x1954B0 | 0x300 | yes | MATCH (needs static 0x194F50, see 4.1) | 4 | Distance2XZ, ApplyMatrix x3 |
| 0x1957B0 | 0x310 | yes | parked 86.2% (FPU colouring, compare order) | 4 | Distance2XZ, ApplyMatrix |
| 0x195AC0 | 0x280 | yes | MATCH | 7 | ApplyMatrix, Distance2XZ |
| 0x195D40 | 0x300 | yes | not attempted | | Normalize |
| 0x196040 | 0x40 | no | MATCH | 1 | |
| 0x196080 | 0x80 | no | MATCH | 1 | |
| 0x196100 | 0x40 | no | MATCH | 1 | |
| 0x196140 | 0x90 | no | MATCH | 1 | |
| 0x1961D0 | 0x10 | no | MATCH | 1 | |

Parked functions (best attempt under `#if 0` in the staging file, residual in its comment):
0x191570 (the return value's `lui at/ori at` constant is CSE'd with a store's lui in ours),
0x1941E0 (a1/a2 swap), 0x194420 (a0/a2 swap in the mode-2 loop), 0x194F50 (t0/t2 swap +
constant order; kept compiled but untagged, see 4.1), 0x1957B0 (FPU colouring of 4 long-lived
floats + order of the last compare).

## 2. im_manager.c (0x223470-0x22AB40, 81 functions, 30,416 bytes)

Summary: one manager object `Im` (0x104 bytes, layout in section 5) that runs small byte-code
scripts (current command at f08: word 0 = offset of the next command, [4]/[5] opcodes, [6]
argument count; argument streams f18/f1C decoded by func_001DE8F0 into typed values) and owns a
table of 0xC8-byte records `Rec` (f88, count f8C) that look like 2D sprites (x/y, rectangle,
angles, RGB 0x80, flags fA0, id fAC). Command handlers D_00369F60[27] (.data, opcode [5]) and
D_0039C100[1] (.sdata, opcode [4]); a sound-id queue (f38 count, f3C[16], current f7C, 0x5AA =
none); GS packets through func_00105270 / SPR 0x158. 7 COP2 functions (28.6 % of the bytes),
two taken from the VU0 study. Own data: .rodata 0x37BE30 jump table (func_00228730, not done),
0x37BE90 "im_manager.c"; .data 0x369F60 handler table; .sdata 0x39C0F0 u8[8], 0x39C0F8 int[2],
0x39C100 handler; .bss 0x597BC0 u64 *[9], 0x597BF0 void *[9]. All kept extern.

Result (end of batch): `52/52 match`, `--data` clean (`data OK @839 .rodata size 0xd @ 0x37be90`
= "im_manager.c"), exit 0.
- **52 of 81 functions MATCH, 7,392 of 30,416 bytes (24.3 %)**.
  VU0: 2 of 7 (the two taken), 288 of 8,688 bytes. Non-VU0: 50 of 74, 7,104 of 21,728 bytes.
- Parked: none. Not attempted: 29 (0x130 bytes or more, plus 0x227BD0 / 0x229260, blocked).
- 41 of the 50 written functions matched on the first compile; the rest needed 2-3 runs.

| addr | size | VU0 | status | iter | notes |
| --- | --- | --- | --- | --- | --- |
| 0x223470 | 0x40 | no | MATCH | 1 | next power of two (u16 arg) |
| 0x2234B0 | 0x90 | no | MATCH | 1 | shuffle, LCG SPR 0x15C |
| 0x223540 | 0x180 | no | not attempted | | |
| 0x2236C0 | 0xA0 | yes | MATCH (taken) | 0 | Micro10, Micro00 |
| 0x223760 | 0x350 | yes | not attempted | | |
| 0x223AB0 | 0x50 | no | MATCH (static) | 2 | find record by id |
| 0x223B00 | 0x50 | no | MATCH | 2 | first free record |
| 0x223B50 | 0x40 | no | MATCH | 1 | record init |
| 0x223B90 | 0x90 | no | MATCH | 1 | |
| 0x223C20 | 0x40 | no | MATCH | 1 | |
| 0x223C60 | 0x70 | no | MATCH | 2 | |
| 0x223CD0 | 0x80 | no | MATCH | 1 | |
| 0x223D50 | 0x90 | no | MATCH | 1 | |
| 0x223DE0 | 0xD0 | no | MATCH | 1 | |
| 0x223EB0 | 0x2F0 | no | not attempted | | |
| 0x2241A0 | 0x500 | yes | not attempted | | |
| 0x2246A0 | 0x1A0 | no | not attempted | | |
| 0x224840 | 0x280 | no | not attempted | | |
| 0x224AC0 | 0x9C0 | yes | not attempted | | |
| 0x225480 | 0x70 | no | MATCH | 1 | |
| 0x2254F0 | 0x700 | yes | not attempted | | |
| 0x225BF0 | 0x7C0 | yes | not attempted | | |
| 0x2263B0 | 0xD0 | no | MATCH | 1 | GS packet |
| 0x226480..0x227E80 | | no | not attempted (10) | | 0x226480 0x1E0, 0x226660 0x1F0, 0x226850 0x3C0, 0x226C10 0x400, 0x227010 0x3B0, 0x2273C0 0x3E0, 0x2277A0 0x430, 0x227BD0 0xF0 (*), 0x227CC0 0x1C0, 0x227E80 0x2C0 |
| 0x228140 | 0x70 | no | MATCH | 1 | |
| 0x2281B0 | 0xE0 | no | MATCH | 1 | |
| 0x228290 | 0x80 | yes | MATCH (taken, now takes Im *) | 0 | Micro00 |
| 0x228310 | 0x220 | no | not attempted | | |
| 0x228530 | 0x100 | no | MATCH | 1 | GS packet |
| 0x228630 | 0x100 | no | MATCH | 1 | GS packet |
| 0x228730 | 0x320 | no | not attempted | | owns jtbl 0x37BE30 |
| 0x228A50 | 0x2F0 | no | not attempted | | |
| 0x228D40 | 0x330 | no | not attempted | | |
| 0x229070 | 0xB0 | no | MATCH | 1 | "im_manager.c" |
| 0x229120 | 0xA0 | no | MATCH | 1 | "im_manager.c" |
| 0x2291C0 | 0x70 | no | MATCH | 1 | |
| 0x229230 | 0x30 | no | MATCH | 1 | |
| 0x229260 | 0x90 | no | not attempted (*) | | |
| 0x2292F0 | 0x80 | no | MATCH | 1 | |
| 0x229370 | 0x30 | no | MATCH | 1 | |
| 0x2293A0 | 0x170 | no | not attempted | | |
| 0x229510 | 0xB0 | no | MATCH | 1 | |
| 0x2295C0 | 0xD0 | no | MATCH | 1 | |
| 0x229690 | 0xE0 | no | MATCH | 2 | |
| 0x229770 | 0xC0 | no | MATCH | 1 | |
| 0x229830 | 0xB0 | no | MATCH | 1 | |
| 0x2298E0 | 0x160 | no | not attempted | | |
| 0x229A40 | 0x40 | no | MATCH | 1 | |
| 0x229A80 | 0x50 | no | MATCH | 2 | |
| 0x229AD0 | 0x1B0 | no | not attempted | | |
| 0x229C80 | 0xB0 | no | MATCH | 1 | |
| 0x229D30 | 0x130 | no | not attempted | | |
| 0x229E60 | 0xF0 | no | MATCH | 1 | |
| 0x229F50 | 0xA0 | no | MATCH | 1 | |
| 0x229FF0 | 0xA0 | no | MATCH | 1 | |
| 0x22A090 | 0x90 | no | MATCH | 1 | |
| 0x22A120 | 0xF0 | no | MATCH | 1 | |
| 0x22A210 | 0xA0 | no | MATCH | 1 | |
| 0x22A2B0 | 0x10 | no | MATCH | 1 | |
| 0x22A2C0 | 0x60 | no | MATCH | 1 | |
| 0x22A320 | 0x50 | no | MATCH | 2 | |
| 0x22A370 | 0x70 | no | MATCH | 1 | |
| 0x22A3E0 | 0x50 | no | MATCH | 2 | |
| 0x22A430 | 0x100 | no | MATCH | 1 | |
| 0x22A530 | 0x230 | no | not attempted | | |
| 0x22A760 | 0x80 | no | MATCH | 1 | |
| 0x22A7E0 | 0x50 | no | MATCH | 1 | handler table D_00369F60 |
| 0x22A830 | 0x50 | no | MATCH | 1 | handler D_0039C100 |
| 0x22A880 | 0x100 | no | MATCH | 2 | script runner |
| 0x22A980 | 0x50 | no | MATCH | 3 | |
| 0x22A9D0 | 0x120 | no | MATCH | 2 | script runner |
| 0x22AAF0 | 0x50 | no | MATCH | 1 | |

(*) blocked, not only big: 0x229260 calls func_00227BD0 and relies on it keeping a0 (no a0
reload before func_00227CC0, which uses a0) -> 0x227BD0 must be static C; 0x227BD0 keeps
a0/a3/t0 across calls of func_002277A0 (0x430) -> that one must be static C too. Do 0x2277A0
first.

## 3. VU0

- Every COP2 block met was a known helper except one: **`vu0CopyMatrix`** (found here
  independently; meanwhile added to `include/vu0.h` by batch 10 with identical text, so the
  staging file now uses that one): `lq $a2/$a3/$t0/$t1, 0x0..0x30(s); sq ... (d)`, Sony's
  sceVu0CopyMatrix, proved on Stage 0x193990 (MATCH). The source register is computed before
  the block (`addiu v1, a1, 0x40`), never folded. A plain C copy of a 64-byte aligned struct
  does NOT give it (scheduled with other code, 37 bad) [V].
- Helpers in matched functions: ApplyMatrix 2 functions (4 sites), Distance2XZ 2, MulMatrix 1
  (2 sites), CopyMatrix 1 (new), CopyVector 1, ClampVector 1 (taken), Micro00/Micro10 (taken).
  All byte-exact as written.
- The "memory" clobber does not make MWCC reload fields across a block: `c->f200` and
  `c->v1E0.x` stay in FPRs across ApplyMatrix / Normalize, in the original and in ours [V].
- VU0 itself cost nothing; the iterations in VU0 functions (0x195AC0 7, 0x1954B0 4, 0x1957B0 4)
  went to statement order, FP register colouring and the static-callee effect.

## 4. New idioms (not in decomp_guide.md section 6)

1. **Static callee register knowledge also shapes the caller's allocation**, not only reloads:
   0x1954B0 (0x300) went from 54.5 % to MATCH only by making func_00194F50 (called once, at its
   end) a `static` function defined before it: the original's temporaries start at v1 / t4
   because MWCC knows the callee's register use. Same in 0x193B30: a float call result stays in
   f0 across `jal func_00193990` and is copied to f20 in that jal's delay slot only when
   func_00193990 is static and defined first. Symptom: ours one register lower everywhere (v0
   used, original never), or a `mov.s fS, f0` before the next call's argument set-up instead of
   in its delay slot -> make a same-file callee static (define it first).
2. **Pass-through parameters explain "the original uses a higher argument register"**:
   0x193260's `lw a3, D_004E2FA8` (ours a0) = three parameters passed unchanged to its callees
   (`r |= func_00191880(k, m, pt);`); a0-a2 stay live. Check callers (refs.py) first.
3. **`#pragma opt_propagation off` around a function gives an unfolded loop guard**
   (`daddu s0,zero,zero; slti at,s0,10; beqz at` before `for (i = 0; i < 10; ...)`), 0x193AB0.
   Probably also the fix for ObjAction's parked 0x2BB4A0 ("unfolded loop guard").
4. **`#pragma opt_rebuildconditionals off` also gives `bnez rX, L; nop; b exit; li v0,0; L:`**
   for `if (!p) return 0; return p->f;` (0x194960, 0x194990, 0x194CC0, 0x194A50, 0x1936F0).
5. **`bnez exit; nop; b exit; li v0,0` with nothing between = the return of an inline**:
   `static inline Blk *blk_used(Blk *b) { if (!b->b07_0) return 0; return b; }` and
   `return blk_used(&tbl[i][k]);` (0x194830, under opt_rebuildconditionals off).
6. **`bnez cont; nop; b exit; nop` inside a loop = `return i;`, not `break;`** (0x1937A0). The
   materialised float compare (`li 1; bc1t; li 0; xori 1`) came from an inline `return !(t < x);`.
7. **A separate local for a call result**: `int n = f(); for (i = n; i > 0; i--)` gives
   `blez v0; daddu s0,v0`; `for (i = f(); ...)` tests s0 after the copy (0x193810, 0x1938B0).
8. **`if (ptr != 0)`** stopped a pointer call result being materialised (`sltu; xori; bnez`)
   inside a down-counting loop (0x193810).
9. **Constant pointer + index vs integer address**: `((f32 *)0x70000B7C)[i]` gives `lui 0x7000;
   addu; lwc1 0xB7C(v0)`; `SPR(f32, 0xB7C + i*4)` gives `lui; ori; addu; lwc1 0`. Pointer + int
   `(u8 *)0x70000842 + i * 2` gives `lui at; ori at; addu`. 2-D: `((int (*)[2])0x700007E0)[a][b]`.
10. **`(u32)(w - 5) + 0x43F` keeps two addiu**; `w - 5 + 0x43F`, an inline returning `w - 5` or
    a local all fold to `+ 0x43A` (0x193E10).
11. **`x + 0.0f` kept (`mtc1 zero; add.s`) = the i = 0 copy of a compiler-unrolled loop**:
    `for (i = 0; i < 5; i++) { t[i] = (int)*p; t[i] += i * 1000.0f; t[i] *= -1.0f; }` (0x194080).
    Likewise `0.0f + 512.0f + step * x` stays `adda.s zero,512; madd.s` (0x22A120).
12. **Byte-pointer local for a bit test**: `u8 *p = bits + (n >> 3); return !(*p & (u8)(1 << (n & 7)));`
    gives the original's sra-before-andi order (0x1915F0); `bits[n >> 3]` swaps them.
13. **Two andi 0xFF on bytes loaded with lbu** = those values passed to `u8` parameters of an
    inline (0x194F50 `markA(bits, x0, z0, x1, z1, ox, oz)`).
14. **The next value loaded (`lbu`) in both arms of a MAX ternary** = that local assigned after
    the ternary (`x0 = MAX(x0, ox); oz = r[1];`).
15. **Load order of two stack values stored to a record**: copies `f32 b = y; f32 a = x;
    r->f00 = a; r->f04 = b;` gave "load y, load x, store x, store y" (0x229690).
16. **Inline parameters steer registers**: `scr_wait(int op, u8 *c)` called as
    `scr_wait(s->f08[4], s->f08)` gave a0 = command / a1 = opcode; a one-parameter inline
    swapped them (0x22A880, 0x22A9D0).
17. Float constants one ulp low again: 0x3B03126E (0.00199999986f; = 0.0002f * 10 in float),
    0x3951B716 (0.0001999999804f), 0x3F8D1EB7 (1.10249984f): write the literal.
18. **Region tables as `static const u8 t[5]`** (4 values + 0) come out 8 apart like the
    original's .rodata (45 tables in Stage.c; equal contents are not merged in the original, so
    they are arrays, not string literals) [V content via --data; spacing I].
19. Statement order of stack-vector initialisers matters even across a loop: 0x195AC0 needed
    `p.y = 0; p.z = ...; p.w = 1.0f;` (y, z, w), 0x1954B0 `p.z` before `p.w`; permute them.

Solved patterns applied: opt_rebuildconditionals off 6 functions (0x1936F0, 0x194830 via its inline,
0x194960, 0x194990, 0x194A50, 0x194CC0); opt_propagation off 1 (0x193AB0); static callee 7
(0x191640, 0x1916C0, 0x191760, 0x191800, 0x193990, 0x194F50, 0x223AB0, and the allocation effect
in 0x193B30 / 0x1954B0 / 0x22A120); "constant / value in an argument register = argument" 1
(0x229770 `func_00244260(v)`); `int` parameters for unmasked bytes throughout; opt_unroll_loops
off 0 (all rolled loops here contain calls). Switch-default and GS-macro patterns did not occur.

## 5. Types other units will need

- **Stage scratchpad map** (offsets [V], meanings [I]): 0x768 int; 0x7E0 void *[2][2] file
  buffers ([0x88C][SPR 0x150]); 0x7F0 Cell *; 0x7F4 Blk *[n]; 0x808..0x81C words (getters
  0x194910..0x194660; 0x818 + 0x50 = func_00194670); 0x830 Vec clamp bound; 0x840/0x841 u8 grid
  w/h; 0x842 u8[2n] block origins; 0x84C int zone count; 0x870 f32 time += 0x878, 0x874 = 60 dt,
  0x878 = 1 / 0x874; 0x87C int zone count (func_00193770); 0x880/0x884 file buffers; 0x888 int
  mode, 0x88C int (0x18 >> mode) & 1 buffer index (tu_00191540 func_00191550 sets both); 0x890 +
  0x40k Mat projection (z row 1.0202 / -6060.6), 0x910 + 0x40k, 0x990 + 0x40k; 0xA10 Vec[2][10];
  0xB50 u16 * heights; 0xB54 / 0xB68 void *[5] (mode 2 files); 0xB7C f32[5] zone heights; 0xB90
  u8[n][4] rects (func_00191570); 0xB98 u8[2] zone masks; 0xBA0 + 0x60k, 0xC80 + 0x70k bitmaps.
- **Cell** (0x14, SPR 0x7F0, (w+1) x (h+1)): f00 object list, f04 s16 height, f06 u8 (& 0x7F),
  f0B u8 flags, f0C u8 (& 0x7F), f0D bits 2-4, f0E bits 0-2 / 5 / 6, f13 u8 flags [V].
- **Blk** (0xC, 50 x 50 per zone): f00 ObjNode *, f06 u8 (& 0x7F), f07 bits 0-1 used, 2-4 value,
  f0B u8 flags [V].
- **Cam** (D_0039C4C0, types.h `void *`): 0x100 Mat view, 0x1C0 Vec position, 0x1E0 Vec, 0x1F8
  f32, 0x200 f32 [V offsets].
- Stage prototypes [V]: `ObjNode *func_00194990(int zone, int x, int y)` (types.h, confirmed),
  `Cell *func_00194800(int x, int z)`, `Blk *func_00194830(int zone, int x, int z)`,
  `int func_00194690(int x, int z)`, `u8 func_00193260(int k, int m, u8 *pt)` and the five
  `u8 func_00191880/191B40/1920F0/1927F0/192CE0(int k, int m, u8 *pt)`.
- **Im** (0x104, all offsets [V]): f00 flags (2 pushed, 4 done, 8, 0x10 data loaded), f04 script
  start, f08 command, f0C/f10 saved f04/f08, f14 value stream, f18/f1C argument streams, f20 f32
  time, f24 saved f20, f28 f32, f2C f32, f30 int, f34 f32 (16.0), f38 int, f3C int[16], f7C int,
  f80 u32 * script file, f84 f32, f88 Rec *, f8C int, f90/f94/f98/f9C/fA0 buffers.
- **Rec** (0xC8): f00/f04 f32 x/y, f40..f4C f32, f50..f5C f32 angles (deg -> rad), f60 f32
  (-1 unset), f64/f68/f6C f32, f70/f74/f88/f8C f32 rectangle, fA0 u32 flags (bit 0 used, 0x200),
  fA4 int, fA8 f32, fAC int id, fB0 int, fBC/fC0/fC4 int (RGB 0x80) [V].
- im_manager prototypes: `u8 *func_001DE8F0(void *dst, u8 *p, int a, int b)`, `f32
  func_001DE990(void)`, `u64 *func_00105270(void)`, `void func_001053D0(u64 *p, int k)`,
  `int func_00244260(int id)` (SeManager, asm), `void func_00228310(int, int, int, int, int, int)`.

## 6. Name suggestions

- func_00194990 `StageGetObjList(zone, x, z)` - high; func_00194800 `StageGetCell`,
  func_00194830 `StageGetBlock` - high; func_00194690 `StageInGrid` - high.
- func_001941E0 `StageWorkInit`, func_00193E10 `StageLoadFiles`, func_00193D20 / func_00196140
  `StageFreeFiles`, func_00193C00 `StageSetFrameTime(dt)` - medium.
- func_00223470 `NextPow2(u16)` - high; func_002234B0 `ShuffleInts(int *, n)` - high.
- func_00223AB0 `ImFindRecord(m, id)`, func_00223B00 `ImGetFreeRecord(m)`, func_00223B50
  `ImRecordInit` - high; func_0022A980 `ImScriptSet`, func_0022A880 / func_0022A9D0 script run /
  skip - medium.

## 7. What slowed us down / lessons

- Two "pure register colouring" residuals were something else: 0x193260 (pass-through
  parameters) and 0x1954B0 / 0x193B30 (static callee). Before parking a colouring residual,
  check (a) the callers' argument set-up, (b) whether a same-file callee could be static.
- The five parked Stage functions used ~31 runs; im_manager (regular script/record code) went
  41 of 50 first-try. Total about 140 compile-compare runs (Stage ~120, im_manager ~20).
- The big Stage functions 0x191B40 / 0x1920F0 / 0x1927F0 / 0x192CE0 are siblings of 0x191880
  (region rectangles per map, rect4 + func_00191640/800/760 + the 5-byte tables); 0x191880 is
  the template and func_00191800 is already static - they should go quickly.
