# Batch 250 (harness only): the DMA packet library - tu_00104290 (0x104290-0x106300)

## Summary

- Queue item 250: the four file-map rows after the pad unit, tu_00104290 (5 functions),
  tu_00104560 (14), tu_00104F90 (3) and tu_00105100 (35). **They are one source file**
  (section "Unit boundary" below), written as one staging file `staging/tu_00104290.c`.
- **57/57 match** in the harness, against the live `include/` as well as a scratch copy:
  `tools/dk.sh python3 tools/mwcc_try.py staging/tu_00104290.c --data`. Nothing parked, no
  `staging/nonmatching/tu_00104290/`, no `LABELS:` lines.
- `tools/loop_guards.py --unit` on the four rows: no constant-init guards.
- `tools/rodata_range.py --staging staging/tu_00104290.c`: no .rodata. No .data / .sdata.
  The `.bss` D_0043FC10 / D_0046FC10 stay extern (see the promotion list).
- About 35 harness runs in all. The first full compile gave 25/57; the 32 misses came
  from a few shared spellings (the alloc inline, the layer clamp, the DMA tag, register
  order of two-call wrappers, `switch` order), so most fixes lifted many functions at once.

What the file is: the game's DMA packet library. A double packet buffer D_0043FC10
(2 x 0x18000 bytes; SPR 0x150 picks the half being filled, D_0046FC10.used counts its
bytes), an ordering table of ten layers (D_0046FC14; a node {next, addr, qwc} is linked
at the end of layer k + 1, clamped to 9; func_00106300 in the next file sends the
table), an immediate path through the write pointer SPR 0x158 (a REF tag, FLUSHA,
DIRECT), the context-2 set-up / default packets, TIM2 texture and CLUT uploads (sent
through the table or at once), and the GIF tag / primitive headers for 2D drawing.

## Per-function table

All 57 MATCH. Size in instructions; S = static.

| function | insns | | what |
|---|---|---|---|
| func_00104290 | 35 | | take size bytes (rounded to 16) from the packet buffer |
| func_00104320 | 23 | | context-2 defaults (TEXA) packet; only caller func_00106300 |
| func_00104380 | 51 | | context-2 set-up packet; only caller func_00106300 |
| func_00104450 | 23 | S | same code as func_00104320 |
| func_001044B0 | 41 | S | TEXFLUSH, TEXA, TEX1_2, ALPHA_2 packet |
| func_00104560 | 15 | | an upload packet's fixed words |
| func_001045A0 | 38 | S | allocate + init an upload packet (0x90) |
| func_00104640 | 56 | | fill an upload (BITBLTBUF, TRXPOS, TRXREG, TRXDIR, IMAGE) |
| func_00104720 | 93 | | link an upload into layer k (header, image REF, flush) |
| func_001048A0 | 42 | | send an upload at once |
| func_00104950 | 83 | S | TIM2 image to dbp; returns TEX0 |
| func_00104AA0 | 23 | S | the same at 0, 0 with the picture's width |
| func_00104B00 | 25 | | TIM2 image through the table; TEX0 (u64) |
| func_00104B70 | 21 | | the same at once; TEX0 (u64) |
| func_00104BD0 | 66 | S | CLUT i to cbp; TEX0 CLUT part |
| func_00104CE0 / func_00104D50 / func_00104DB0 | 26 / 22 / 25 | | CLUT through the table / at once / CLUT i at once |
| func_00104E20 | 92 | | every CLUT through the table |
| func_00104F90 / func_00104FF0 | 24 / 19 | | image + CLUT, merged by func_00107000 |
| func_00105040 | 46 | | link size bytes into layer k |
| func_00105100 | 34 | S | send size bytes at once between the set-up and defaults |
| func_00105190 .. func_001062E0 | 7-52 | 00106100 S | GIF tags and primitive headers (A+D, sprite, strip, fan, textured UV / ST), each with an alloc wrapper, a "link into layer k" and a "send at once" form |

## Spellings that mattered (for guide §6 at the promotion)

1. **Alloc inline: read the half before the store.** The original's success path loads
   SPR 0x150 before `sw end, used`. `D_0046FC10.used = end; return &buf[SPR][used];`
   stores first (and moves the registers); this matches:
   `p = &D_0043FC10[SPR(int, 0x150)][used]; D_0046FC10.used = end; return p;`
   Rounding as a statement on the parameter (`size = (size + 15) & ~15;`) is what makes
   func_00104290 (which rounds once more itself) keep both `and`s in place.
2. **Layer clamp `j = (k + 1 > 9) ? 9 : k + 1;`** gives `slti $at, 10` + `addiu v1, 9`.
   `k++; if (k >= 10) k = 9;` puts the slti into v1 (82.6%); `if (k + 1 < 10) ... else`
   adds a `b` + copy (93.6%).
3. **k + 1 kept for two links (func_00104720).** The original computes k + 1 once after
   the first node's stores and clamps it twice (first into a copy, then in place). Two
   calls of the same inline, or the same macro twice, recompute k + 1 (47%); a caller
   `k1 = k + 1` before the first call hoists it (71%). Match: the first link written out
   with `k1 = k + 1;` after the node stores, the second an inline taking k1
   (`t104_link1(p->addr | 1, k1, p->qwc)`: its arguments are read before its body, as
   in the original).
4. **The DMA tag as an inline, not a macro**: `t104_dma(w0, w1) { u32 *p = SP; p[0] = w0;
   p[1] = w1; SP = p + 2; }` - the arguments (`p->qwc | 0x30000000`, `p->addr`) are read
   before the stores, as in func_001048A0 (the macro of src/tu_00100DE0.c reads them in
   between: 76%).
5. **Two-call wrappers: declare the result first.** `u64 r; T104Up *p; p = f(); r = g(p, ..);`
   gives the original's s1 / s0; `T104Up *p = f(); u64 r = g(..);` swaps them (76%). Same
   in the five TIM2 wrappers.
6. **`switch` with case 4 before case 5** for the TIM2 type (func_00104950 /
   func_00104BD0 / func_00104E20): the blocks come out 4, 5, default although the tests
   run 5 then 4; an if-chain or case 5 first gives the wrong block order.
7. **Declaration order picks s-registers** (func_00104BD0: `int size, w, h;`;
   func_00104E20: `int i, h, size, c, w; u8 *clut;` with clut assigned as a statement).
   For func_00104E20 a 120-way `//%%perm` of five declarations (tools/gen_variants.py)
   got 93.5%; moving `i` first and `clut` after the ints did the rest.
8. **A local for an inner pointer** (func_00104560): `p += 12; f(p); p[2] = 0;` folds
   0x60 into the stores; `t = p->tag2; f(t); t[2] = 0;` keeps the `addiu` like the original.
9. **`u64 prim, regs;`** (not `regs, prim`) in the three textured headers - again the
   register order.
10. **Static vs global, from the callers' registers**: MWCC keeps a value in a temp
    register ($a3, $t1) across a call only when the callee is static and compiled earlier
    in the same file. func_00104450 / func_001044B0 are static (their callers keep $a3);
    func_00105BE0 / func_00105EE0 must be global (their callers func_00105C70 /
    func_00105F20 save across them in $s0; static gives 12.8% / 73.7%).
11. **64-bit constants with bit 63 set** (`0x8400000000008001`) as plain u64 literals:
    MWCC builds them with `pcpyld x, zero, x` as the original does.

## Promotion list: staging/tu_00104290.c

- `config/units.csv`: one row after the pad unit's (tu_00103060) and before tu_00106300's:
  `tu_00104290,c,0x104290-0x106300,,,`
- `config/file_map.csv`: merge the four `.text` rows tu_00104290 (0x104290-0x104560),
  tu_00104560, tu_00104F90 and tu_00105100 (to 0x106300) into one row tu_00104290.
- Data: **no .rodata / .data / .sdata** (leave those columns empty). The `.bss` stays
  extern in this file. The `.bss` row `unknown_0043FC10` (0x43FC10-0x46FC20) sits between
  the pad unit's `.bss` and tu_00106300's (0x46FC20), which is where this object's
  `.bss` falls in link order, and its size is D_0043FC10 (0x30000) + D_0046FC10 (0x10:
  used, ot, 8 bytes unused) - so **this unit is the likely owner**. Defining them in C
  (`u8 D_0043FC10[2][0x18000]; T104Fill D_0046FC10;`) is a promotion-time choice; the
  harness does not check `.bss`.
- Linkage: **static** (8): func_00104450, func_001044B0, func_001045A0, func_00104950,
  func_00104AA0, func_00104BD0, func_00105100, func_00106100 (only own-file callers).
  All others global, including func_00105BE0 / func_00105EE0 (only own-file callers, but
  global - see idiom 10) and func_00104320 / func_00104380 (only caller func_00106300).
- **Do not include types.h** in this file. It includes only `common.h` and `macros.h`
  and defines its own types (T104Tim, T104Up, T104Node, T104Ot, T104Fill, T104TagB),
  because the definitions disagree with types.h (below). The packet structs match
  staging/tu_00106300.c's T106Ot / T106Pk / T106Fill - a shared header is the clean way
  once both are promoted.
- Callee prototypes in the file (other units, asm): `void *func_001072C0(void *)`,
  `int func_00107240(T104Tim *)`, `int func_00106D50(int, int)`,
  `u64 func_00107080(int dbp, int psm, int a, int b, int w, int h)`,
  `u64 func_00107000(u64, u64)`.

### Prototypes whose callers disagree with the definitions

| function | elsewhere | definition |
|---|---|---|
| func_00104B00, func_00104E20 | include/types.h: `int ...` | `u64` (TEX0 words; `int` gives 51/57: these two and their callers miss) |
| func_00104B70, func_00104D50 | src/PartsSugo6.c: `int ...` | `u64` |
| func_00104DB0 | src/ModelSugo6.c: `void func_00104DB0(void *p, int c, int n)` | `u64 func_00104DB0(void *tim, int i, int cbp)` |
| func_00104640 | nonmatching/cmnparts/func_001AF1F0.c: `int size` | `u32 size` (`srl` for `size >> 4`) |
| func_00104560 | src/cmnparts.c: `void *p` | `T104Up *p` (pointer, harmless) |
| func_00105F20 | src/im_manager.c: `void *` | `u64 *` (pointer, harmless) |
| func_00105890 | types.h `void *h`; ScenePreBattle.c passes a `u64 *` | `void *p` |
| func_00107000 (tu_00106E30, asm) | include/types.h: `u64 func_00107000(int a, int b)` | used here as `(u64, u64)`: it merges two 64-bit TEX0 words |
| func_00107080 (tu_00106E30, asm) | other units: first parameter `void *tex` | used here with an `int dbp` |
| func_001072C0 (tu_00106E30, asm) | include/types.h: `TexInfo *` | TexInfo lacks the fields used here (0x08 isize, 0x0C hdr, 0x0E ncol, 0x13 type) |

## Unit boundary: tu_00104290

- **The four rows are one file.** func_00105100, func_00105670, func_00105890,
  func_00105AE0, func_00105DD0 and func_00106080 (last row) keep `$a3` (func_00105100
  also `$t1`) live across `jal func_001044B0` (first row). MWCC does that only for a
  static callee compiled earlier in the same file (idiom 10, checked in this batch with
  func_00105BE0 / func_00105EE0). One object's `.text` is contiguous, so 0x1044B0-0x106080
  is one file and the two middle rows are inside it. Calls also cross the rows both
  ways (tu_00104560 -> tu_00105100, tu_00104F90 -> tu_00104560, tu_00105100 ->
  tu_00104290), and all four rows use the same alloc inline over D_0046FC10 / D_0043FC10.
- **Start 0x104290 stands**: batch 244 found the pad functions use only pad data.
- **End 0x106300 - open, weakly.** func_00104320 / func_00104380 (global; func_00104320 is
  the same code as func_00104450, func_00104380 is func_001044B0's packet plus CLAMP_2 /
  TEST_2) are called only by func_00106300, which hints
  that 0x106300 could belong here too. But func_00106300 keeps no temp register across
  those calls (consistent with them being global, so no proof either way), and batch 252
  treats 0x106300-0x106C80 as its own file (staging/tu_00106300.c). The alloc inline also
  appears in tu_00106300 and tu_0017B170 (asm), so it was probably a header inline, which
  explains the shared code without one file. Keeping the end at 0x106300 is consistent
  with every match here; Fable to decide with batch 252's evidence.
- The `.bss` 0x43FC10-0x46FC20 fits this unit (promotion list).

## What remains

- Nothing parked. Open: the end at 0x106300 (above) and the `.bss` owner.
- func_00104950's default case is `size = w * h * -4;` (the asm has `negu; sll 2`); it
  matches, but the intended source is probably a 32-bit image size written some other
  way.

## For the next review

- Promote with the one units.csv row and the file-map merge above; keep types.h out of
  the file; decide whether this unit defines the `.bss` 0x43FC10-0x46FC20.
- Check batch 252's boundary at 0x106300 against "Unit boundary" here before promoting
  either file.
- The prototype table lists types.h / PartsSugo6.c / ModelSugo6.c lines that disagree with
  the definitions; fixing them is a follow-up for the units that include them.
