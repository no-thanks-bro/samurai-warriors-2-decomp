# Batch 217 (real build): the untried small functions of the old open units

## Summary

- Queue item 217. This file is updated per unit (one commit per unit).
- **Step 1 - the tool `tools/untried.py`**: for every C unit of `config/units.csv`, the
  `class = mwcc` functions still `INCLUDE_ASM` in `src/<unit>.c` that have no
  `nonmatching/<unit>/<func>.c`. Summary per unit (untried count, bytes, how many under 0x400 /
  0x900, and the parked count / bytes), `--list [--max 0x400] [--unit U ...]` by size with the
  VU0 / FPU flags, `--parked` lists the parked ones instead. A line in guide §2. At the start of
  this batch: **163 untried functions (305,296 bytes), 72 under 0x400, 118 under 0x900; 195
  parked (190,512 bytes)** (the checkpoint's throwaway count said 176 / 319,840 - it probably
  counted non-mwcc functions too).
- **tu_0018C480: complete, 10 / 10** (9 functions, 0x4A0 bytes; the unit had only
  func_0018C890). 8 MATCH at the first compile, two fixes in one more run.
- **tu_002179F0: complete, 5 / 5** (4 functions, 0x270 bytes; the unit had only
  func_00217B20). 3 MATCH at the first compile, func_00217AE0's copy is `vu0CopyVector` (run 2).
- **tu_0017BFE0: complete, 14 / 14** (13 functions, 0x300 bytes: the BGM front end; the unit
  had only func_0017C2E0). 12 MATCH at the first compile, 2 more in 2 runs. **Header change**:
  `include/tu_0017BFE0.h` `int func_0017C0E0(int fade)` (was `void`; the definition returns the
  id that played, its callers SceneChapterTitle.c / StatePreBattle.c ignore it - same code).
  `tools/harness_all.py` 124 units bad 0, `tools/check_parked.sh` 195 OK, 0 broken.
- **tu_0016E9E0: 6 of 7** (5 functions, 0x950 bytes, MATCH; the unit had only func_0016F6D0):
  the weapon blade trail points (func_0016F120, func_0016F330, func_0016F540) and the blade
  glow quads (func_0016E9E0, func_0016F0D0). func_0016ED30 (0x3A0, the textured twin of
  func_0016E9E0) parked at best 88.9% after 8 runs (loop-body stores, register allocation).
- **StgTexture: all 10 untried functions MATCH** (0x1A90 bytes; the unit is complete but for
  the parked func_001FCB90). Part 5: func_001FB080 0x210, func_001FB290 0x230, func_001FB880
  0x2D0, func_001FBB50 0x2C0, func_001FBE10 0x260, func_001FC170 0x290, func_001FE170 0x1C0
  (0x1270 bytes); part 6: func_001FB4C0 0x3C0, func_001FCFA0 0x300, func_001FE660 0x350
  (0x820 bytes). The unit's header said 0x1FB080 / 0x1FE170 had "a
  VU0 block with C inside" (class D, batch 10) - wrong: both are vu0.h helpers back to back
  (vu0TransMatrix + vu0MulMatrix; vu0MinMaxVector + a box-grow block, new local helper
  `st_BoxAddPoint`). **Header change**: `include/types.h` Rec2081F0 gets `u16 f2` at 0x2 (was
  padding; the layout is unchanged). func_001FBE10 is `void` in StgTexture.c now (its prototype
  said `int`; it returns nothing, its two callers ignore the value).

## Per-function table

| unit | function | size | runs | what made it match |
|---|---|---|---|---|
| tu_0018C480 | func_0018C480 / func_0018C4F0 | 0x70 each | 1 | load / save the 16 script argument words (sc_ctrl's D_004C7840 + 0x1BA8) with memcpy, `u32 i` |
| tu_0018C480 | func_0018C560 | 0x10 | 1 | empty |
| tu_0018C480 | func_0018C570 | 0x50 | 2 | the clear loop reaches the words through their own label `D_004C93E8` (not `D_004C7840.f1BA8`: the offset sits in the `lui / addiu`, not in the `sw`) |
| tu_0018C480 | func_0018C5C0 / func_0018C740 | 0x80 each | 1 | position / 5000 (map cell) or / 1000 (sub-cell) into `u8 c[2]`, then func_00190780 / func_0018C640 |
| tu_0018C480 | func_0018C640 | 0x100 | 2 | Field.h's `fld_cell()` on a local `StageHdr *h = D_0039C4E8;` (the direct global gave the register colouring of the magic constant / h / mfhi in another order), and `(... & bit) == 0` (`xor; sltiu`; `!(...)` gives `sltu; xori`) |
| tu_0018C480 | func_0018C7C0 | 0xD0 | 1 | the direction code as nested if / else-if returns |
| tu_0018C480 | func_0018C8C0 | 0x70 | 1 | `if (dz < dx) return dx; dx = dz; return dx;` |
| tu_002179F0 | func_002179F0 | 0xF0 | 1 | GS packet (DMA / DIRECT tags, TEST_1, a sprite) through `u32 *p` / `u64 *q` that hop over each other (`q = (u64 *)(p + 4); p = (u32 *)(q + 4); ...; return p + 12;` gives the original's chain of `addiu v0` for the return value) |
| tu_002179F0 | func_00217AE0 | 0x40 | 2 | `vu0CopyVector(&o->a, v)` (a struct copy has no `nop` and uses v1) |
| tu_002179F0 | func_00217B70 | 0xF0 | 1 | the camera's screen offset: `o->a.y + (2048.0f - 0.25f * func_00100FA0())` (`adda.s zero, 2048; msub.s`) |
| tu_002179F0 | func_00217C60 | 0x60 | 1 | `SPR(u32 *, 0x158) = func_002179F0(SPR(u32 *, 0x158));` between the two halves of a func_001051D0 packet |
| tu_0017BFE0 | 0x17BFE0 / 0x17C000 / 0x17C0C0 / 0x17C0D0 / 0x17C150 / 0x17C250 / 0x17C260 / 0x17C2C0 | 0x10-0x20 | 1 | one-liners (`return f() != 0;`, byte getters / setters) |
| tu_0017BFE0 | func_0017C020 | 0x40 | 1 | the materialised `\|\|`: `int r = func_0017C000() != 0; if (!r) r = func_0017BFE0() != 0; return r;` |
| tu_0017BFE0 | func_0017C060 | 0x60 | 1 | nested if / else-if |
| tu_0017BFE0 | func_0017C0E0 | 0x70 | 2 | `int r = D_0039C4D4;` (a `u8` local adds three `andi`), `if (!a \|\| b) { if (r != 0x28) r = 0x28; } else stop(fade);` |
| tu_0017BFE0 | func_0017C170 | 0xE0 | 2 | the call's plain arguments as locals assigned before the ternary argument: `lsn = D_0043F460.lsn[0]; loop = -(D_00377190[id] == 1); func_001156E0(lsn, buf ? table[id].sector : 0, loop);` (written inline, MWCC evaluates the ternary first) |
| tu_0017BFE0 | func_0017C270 | 0x50 | 1 | `func_00115810(vol * 0x1F72 / 15, a1)` (u8 vol) |
| tu_0016E9E0 | func_0016E9E0 | 0x350 | 3 | the GS header through hopping inline helpers `p = t16e_w2(p, a, b); p = t16e_w2(...); p = t16e_d2(p, giftag, regs); p = t16e_w4(p, r, g, bl, al);` (plain `p[0..11]` stores: 88.5%); `Vec *e = &cam->eye;` in a block for the eye / target subtraction (the address registers come in the original's order) |
| tu_0016E9E0 | func_0016F0D0 | 0x50 | 1 | lit / unlit alpha to func_0014F4B0 or func_0014FD40 by `b4C_2` |
| tu_0016E9E0 | func_0016F120 | 0x210 | 2 | the second `vu0ApplyMatrix + vu0DivVector` written in both arms of `if (c)` (the original has the block twice, 131 insns); `Vec t;` declared before `Vec a;` |
| tu_0016E9E0 | func_0016F330 | 0x210 | 2 | three blade points as a GS line strip; locals declared `a, b, c` (stack 0x30 / 0x20 / 0x10) |
| tu_0016E9E0 | func_0016F540 | 0x190 | 1 | the trail pairs old -> cur |
| StgTexture | func_001FE170 | 0x1C0 | 4 | the object's effect points: `vu0TransMatrix(&m, SPR 0, v++); vu0MulMatrix(&m, o, &m);` then func_002F4F20 per (position, direction) pair; the entry walk as `for (i = 0; i < r->f4; i++, e = func_002082B0(e));` (the `i++` in the call's delay slot), a separate `QVec *v = (QVec *)e` for the pairs, `int k` declared first (s3, not s2) |
| StgTexture | func_001FB080 | 0x210 | 2 | the quad's bounding box (`vu0MinMaxVector` + two `st_BoxAddPoint`) as the SecHit segment at SPR 0x720, then its four edges; loop bound `i <= 3` (`slti at`; `i < 4` gives `slti v0`) |
| StgTexture | func_001FB290 | 0x230 | 2 | the 5000-unit map cell of p or one of its 4 neighbours (func_00190890), the cell rectangle grown by r (`vu0GrowBoxXZ`), `return b[1].x > p->x && b[1].z > p->z && p->x > b[0].x && p->z > b[0].z;` (`>` is `c.le.s; bc1t`, `<` would be `c.lt.s; bc1f`), `(int)c[0]` before the float multiply (the bare u8 goes through the unsigned conversion) |
| StgTexture | func_001FBE10 | 0x260 | 7 | the segment walked in steps of 1250 (`n = (int)(0.0008f * len) + 1`, `vu0InterVector`); `vu0CopyVector` for the lq/sq copies; the loop's subtraction as `{ void *d = (void *)0x700006E0; void *t4 = h->f4; void *t0 = h->f0; vu0SubVector(d, t4, t0); }` (with the call written directly d / f4 / f0 got a0 / v1 / a1, the original a1 / a0 / v1) |
| StgTexture | func_001FCFA0 | 0x300 | 2 | an object's two shape boxes into the SPR 0x1D4 box array (turned by `vu0Micro70` + `vu0MulMatrix(&m, &m, &r)` for the flagged case); locals declared `StVec *v; u16 *e; u32 i;` (perm 201 of 6: the others swap s0 / s1 / s2); `extern const u8 D_0037BB08[];` next to its INCLUDE_RODATA, read as `((const f32 *)D_0037BB08)[i]`; StBox / func_00196DB0 moved up above it |
| StgTexture | func_001FE660 | 0x350 | 3 | a new stage object: matrix (`vu0Micro70` + `vu0TransMatrix`), `vu0CopyMatrix` into the slot (or a cleared stack Obj70), fields, then the cell loops (`x <= o->f6E`, the `/ 10` grid); `int k` with `if ((u8)k != 0) p.y += func_00193780((u8)k);` (a `u8 k` tests s4 directly, a bare `(u8)k` test masks twice); declarations `r1, z, x, r2` (perm 0231) |
| StgTexture | func_001FB4C0 | 0x3C0 | 3 | the ray test (T161Ray, here `StRay` 0x40): the short-ray case as the if arm and the walk as the else arm (an early `return` gives a second epilogue); `{ void *a4 = o->f4; void *a0 = o->f0; vu0InterVector(&q, a4, a0, t); }` for the original's load order |
| StgTexture | func_001FC170 / func_001FBB50 / func_001FB880 | 0x290 / 0x2C0 / 0x2D0 | 1 / 2 / 1 | the same walk with an early `return 1` for a short segment and `return i == n;`; func_001FBB50's step factor is 0x3A83126E (`0.00099999993f`; `0.001f` rounds to ...6F) |

## Skipped (with reasons)

## Parked

- `nonmatching/tu_0016E9E0/func_0016ED30.c` - best 88.9% (30 bad, orig 232 / comp 234),
  loop-body stores. Everything before the corner loop matches. The original stores the 12 words
  of a corner at p+0x0..0x2C and adds 0x30 once, which is what plain `p[0..11]; p += 12;` gives
  in the loop - but that body changes the register colouring of the whole function (61.6%).
  The parked version writes the three quadwords with the `t16e_w4` hop helper (the colouring
  of the rest stays right, the loop chains p). Tried in its 8 runs: see the file's header.

## New idioms

- **`== 0` against `!`** (func_0018C640): `return (x & m) == 0;` is `xor v0, v0, zero; sltiu
  v0, v0, 1`; `return !(x & m);` is `sltu v0, zero, v0; xori v0, v0, 1`.
- **A ternary argument is evaluated before the plain ones** (func_0017C170): in `f(a, c ? x :
  0, b)` MWCC issues the branch first and loads `a` / `b` after the join. The original loaded
  `a` and `b` first: plain locals assigned in statements before the call (`lsn = ...; loop =
  ...; f(lsn, c ? x : 0, loop);`) keep them there - they are not folded into the call. (A
  volatile read, an inline for the ternary, an if / else local all stayed at 67.9%.)
- **GS packet headers through hopping inline helpers** (func_0016E9E0): a header written as
  `p[0] = ...; p[1] = ...; ((u64 *)p)[2] = ...;` stores everything off one base; the original's
  `addiu a3, a0, 8` / `addiu a3, a3, 8` / `addiu a0, a3, 0x10` chain comes from
  `static inline u32 *w2(u32 *p, u32 a, u32 b) { p[0] = a; p[1] = b; return p + 2; }` (and a
  u64 pair / four-word twin) called as `p = w2(p, ...);`. Same family as func_002179F0's
  `u32 *p` / `u64 *q` hops.
- **A local address variable fixes an asm operand's register** (func_001FBE10, and the same
  block in its three twins): `{ void *d = (void *)0x700006E0; void *t4 = h->f4; void *t0 =
  h->f0; vu0SubVector(d, t4, t0); }` - d declared first gave d / a / b the original's a1 / a0 /
  v1; the call written directly (or with only the two loads in locals) gave other registers.
- **A float `>` compare is `c.le.s a, b; bc1t`** (and `<` is `c.lt.s; bc1f`): to get the
  original's `c.le.s` with the branch on true, write `>` (func_001FB290), not `!(a <= b)`.
- **The harness does not see an INCLUDE_RODATA type clash** (func_001FCFA0): `extern const f32
  D_0037BB08[2];` matched 50/50 in `mwcc_try.py` but the real build stopped (mwccgap turns the
  INCLUDE_RODATA line into `const unsigned char D_0037BB08[8]`, "identifier redeclared"); the
  guide's rule (§ INCLUDE_RODATA for a table the C reads: `extern const u8 X[]` + a cast) holds -
  run `tools/dk.sh ninja` once before the commit when a C function starts reading such a label.

## What remains per unit

- tu_0018C480, tu_002179F0, tu_0017BFE0: complete.
- tu_0016E9E0: func_0016ED30 parked (above), nothing untried.
- StgTexture: complete except the parked func_001FCB90 (batch 6).
- Not reached (budget): Field (0x18F590 0x310, 0x18FF00 0x320, 0x18E700 0x370; no note gives a
  reason to skip them), effect (6), sc_ctrl (16), SceneTitle (4), MotionManager (1), and the
  step-3 templates.

## For the next review
