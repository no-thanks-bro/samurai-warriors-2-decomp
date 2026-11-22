# Batch 32 - effect.c, 26 functions attempted, 23 matched, 3 parked (harness only, staging/effect.c)

Working file: `staging/effect.c` (`src/effect.c` untouched). Verify:
`tools/dk.sh python3 tools/mwcc_try.py staging/effect.c --short --data` -> `90/90 match`, exit 0,
no data items (the C still emits no literals, jump tables or other data).

Now: 90 of 163 functions in C, 14,032 of 52,528 bytes (26.7%; sum of the sizes of the 90 tagged
functions). Before: 67 functions, 8,176 bytes (batch 30 wrote 8,320: that figure included the
parked 0x1C9D30, 0x90). Gain: +23 functions, +5,856 bytes. 73 functions remain in asm (7 of
them parked with C below them: 0x1C7E30, 0x1C9D30, 0x1D3110, 0x1CF3D0, 0x1CCD70 + the untried
siblings 0x1D3230 / 0x1D3350). Stopped at 26 attempted (cap 30) because the context was long.

## Per function

"runs" = harness runs that served the function. No function owns data. VU0 helpers named are
all byte-exact in these functions.

| addr | size | VU0 | result | runs | helpers / notes |
| --- | --- | --- | --- | --- | --- |
| 0x1CDAA0 | 0xC0 | yes | MATCH | 1 | FxHdr init; 2x `vu0UnitMatrix(h->f50[k].m)`; stores in asm order |
| 0x1C7890 | 0xE0 | no | MATCH | 1 | FxN1 unlink from group list 1 (sibling of 1C7A60), free func_001D1B20 |
| 0x1C7970 | 0xF0 | no | MATCH | 1 | FxN2 unlink from list 2; free unless f34 & 0x8000000 (then used/prev/next = 0) |
| 0x1CF060 | 0xE0 | no | MATCH | 1 | sibling of 1CF140: `f38 \|= 8` on the 3 lists + 3x func_001C7760 |
| 0x1D00C0 | 0xE0 | no | MATCH | 3 | `int k = SPR 0x150` read before `p[0] =`; `(u32)s->f27C` cast (load order) |
| 0x1C6780 | 0xF0 | no | MATCH | 3 | int-index getter inlines (idiom 1), `*(u32 *)&e->p = (u32)e->p + base` (idiom 5) |
| 0x1CFCC0 | 0xF0 | no | MATCH | 5 | `int c = 1; if (!A && !B) c = 0; d = F & 0x100000;` then `if (!c && !d && ...)` |
| 0x1D02B0 | 0xF0 | no | MATCH | 2 | group 3: `u32 *p = SPR 0x158;` before `SPR 0xD60 = 3` |
| 0x1D1FD0 | 0xF0 | no | MATCH | 1 | switch, 13 cases in 5 groups, `r = a * b >> n`; chain tests = reverse source order |
| 0x1D2FD0 | 0xF0 | lq/sq | MATCH | 4 | `pk_w2` inline returns + `vu0CopyMatrix(m++, ...)`, `vu0CopyVector(v++, ...)` (idiom 3) |
| 0x1D03A0 | 0x100 | no (FPU) | MATCH | 1 | group 13 copy of 1D0540 (func_001D2FD0 header, flag 0x20000000, func_00258940) |
| 0x1D0E10 | 0x100 | no | MATCH | 1 | 3 group lists -> func_001D0F10(p, n, 0 / n->fF4) |
| 0x1D0D10 | 0x100 | yes | MATCH | 1 | vu0CopyVector x6, vu0Micro80(&r, (void *)0x70000000, v->z), vu0MulMatrix(m, m, &r); `Mat r; Vec t;` |
| 0x1D2E10 | 0x100 | yes | MATCH | 2 | vu0ApplyMatrix, vu0DivVector; `f32 h = cam->f23C;` before the clamp ternary |
| 0x1C6CD0 | 0x110 | no | MATCH | 1 | 13x `SPR 0xD60 = k; func_001C7760();` (sibling of 1C6B40) |
| 0x1CDB60 | 0x110 | no | MATCH | 1 | 3x func_001026A0(..., "effect.c", 4600..4602); clear loop via int-param inline |
| 0x1CE350 | 0x110 | no | MATCH | 3 | `D_005BE140 + (int)i * 0x30` (idiom 1), shift as own statement (idiom 2) |
| 0x1D0C00 | 0x110 | no | MATCH | 1 | camera swap block (same as 1CFCC0) for group 12 |
| 0x1CE480 | 0x120 | no | MATCH | 1 | releases buffers (1CDC70 pattern) + `fx_res_set(i, NULL)` loop |
| 0x1D0AE0 | 0x120 | no | MATCH | 1 | per-group word tests + func_001D02B0 / 1D03A0 |
| 0x1C8CF0 | 0x120 | no (FPU) | MATCH | 2 | product in a local for `madd f0, t, spr` (idiom 4) |
| 0x1CAB10 | 0x110 | yes | MATCH | 1 | vu0Distance2XZ, vu0SubVector, vu0Normalize, vu0ScaleVector, vu0AddVector; local `p` (idiom 6) |
| 0x1C7760 | 0x130 | no | MATCH | 1 | D_0057EA10[k] = any list non-empty; per list `if (!func_001C75D0(n)) free(n)` |
| 0x1D3110 | 0xD0 | lq/sq | parked 41.2% | 1 | local vector copied twice from its .data template |
| 0x1CF3D0 | 0x110 | no | parked 86.8% / 90.9% | 7 | empty default-return block vs v0/v1 colouring (see Parked) |
| 0x1CCD70 | 0x130 | no | parked 87.7% | 4 | register colouring of one temp (v0 vs v1) |

Parked by family, not compiled: 0x1D3230, 0x1D3350 (same packet shape as 0x1D3110).
Looked at, blocked (not attempted): 0x1C9DC0 (0x110) keeps t5-t8 across `jal` to func_001C9260
(0x520), func_001C87A0 (0x2D0), func_001C8A70 (0x200), func_001C8C70 (C), func_001C8CF0 (C) -> all
five must be `static` C before it (third static chain; 1C8C70 / 1C8CF0 have no callers outside
effect.c). Static chain 2 (0x1CB930...0x1CC4A0) not started.

## Runs

34 harness runs: 9 whole-file, 24 `--variants`, 1 `-f --diff`. Bytes matched per run (in
order): R1 whole 880 (4 of 7: 1CDAA0, 1C7890, 1C7970, 1CF060); R5 var 240 (1C6780); R8 var 224
(1D00C0); R10 var 240 (1CFCC0); R11 whole 1,008 (1D03A0, 1D0E10, 1D0D10, 1D1FD0); R13 var 256
(1D2E10); R14 whole 240 (1D02B0); R16 var 240 (1D2FD0); R18 whole 816 (1C6CD0, 1CDB60, 1D0C00);
R21 var 272 (1CE350); R27 whole 576 (1CE480, 1D0AE0); R28 var 288 (1C8CF0); R29 var 272 (1CAB10);
R30 whole 304 (1C7760); all others 0 (R17 / R34 checks; R25 a compile error of a generated file).
5,856 / 34 = 172 bytes per run. 15 of 26 matched on the first compile; 1CF3D0 + 1CCD70 + 1D3110
took 12 runs for nothing.

## New idioms (only ones not in the guide)

1. *`(int)` index stops the strength reduction of a `u32` loop index* (original: `sll` per use,
   no pointer IVs, frame 0x30 not 0x50): read the tables through int-parameter inlines or cast
   ```c
   static inline void *fx_res(int k) { return D_0057E1C0[k]; }   /* u32 k: still IVs */
   u8 *b = D_005BE140 + (int)i * 0x30;  if (b[0x2E5D] == ...)     /* 0x1C6780, 0x1CE350 */
   ```
2. *Hoisted const load, shift left in the loop* (`lw s3, D` before the loop, `sll a1, s3, 5` in
   it): the shift as its own statement; `D[0] << 5` in the argument is hoisted with the load
   (also `#pragma opt_loop_invariants off` with locals matched; the plain statement is preferred):
   `int v = D_003782B4[0]; v <<= 5; func_001077F0(p->a, v, 0);` (0x1CE350, const extern arrays).
3. *Post-incremented `Mat *` / `Vec *` as the VU0 helper destination*: the next pointer goes into
   a new register before each block (`addiu t3, t2, 0x40`); `p += 16` after the block, a comma
   macro or an inline return reuse the register (0x1D2FD0). A copy helper called inside a
   `static inline` that is used twice is not inlined either (`jal vu0CopyMatrix`).
   ```c
   m = (Mat *)p; vu0CopyMatrix(m++, (u8 *)D_0039C4C0 + 0x100); vu0CopyMatrix(m++, ...);
   v = (Vec *)m; vu0CopyVector(v++, a); ... p = (u32 *)v;
   ```
4. *`madd.s fd, t, c` for `x += a * b * c`*: the product in a block local,
   `{ f32 t = s->f280 * s->f288; s->f290 += t * SPR(f32, 0xD6C); }` (inline gives `madd c, t`;
   casts and `x = x + ...` do not help; 0x1C8CF0) - extends batch 30 idiom 4.
5. *Relocate-in-place with the re-read*: `*(u32 *)&e->p = (u32)e->p + (u32)D_0039C588;` loads the
   field first and the global second (`+=` loads the global first) and the later `e->p` is
   re-read (0x1C6780; `e->p = (int *)((u32)e->p + ...)` also matched).
6. *Same address in two registers*: `Vec *p = &s->v2B0;` (a2, in the first delay slot) plus a
   literal `&s->v2B0` for the first VU0 block (`addiu v1, a0, 0x2B0`); without p everything
   shares one register (0x1CAB10).
7. The `(u32)` no-op cast on `func_001D3470`'s a1 argument fixed the load order again
   (0x1D00C0: a1 first; in 0x1D0540 it gave a2 first) - try it both ways.

Seen again (guide idioms): a local read before a branch lands in its delay slot (1CFCC0
`d = F & 0x100000`, 1D2E10 `h = cam->f23C`); `SPR 0x158` read into the declaration before the
`SPR 0xD60` store (1D02B0); `FxGrp *const g = &D_0057EA50[3 / 13]` (asm D_0057F440 / D_00581560).

## Parked

- **0x1D3110** (best 41.2%, `#if 0` under it): the original `lq`s D_00368D70 into sp, then
  stores its four floats element-wise into the same slot twice, then `vu0CopyVector` to the
  packet. A by-value `Vec` inline parameter gives two element copies into two slots, a local
  init gives none. = guide 7 "local vector initialised from its .data template" (unsolved).
  0x1D3230 / 0x1D3350 parked with it untried. The surrounding packet code (four `pk_w2`, vector,
  `{0x10000000, 0, 0, 0x14000000}`) is the 0x1D2FD0 shape, which matched.
- **0x1CF3D0** (`#if 0`, 7 runs): if/else-if chain 0, 5, 1, 4, 2, 3 of `return func_001CD8E0(x,
  D_0039Cxxx...)` after `if (k >= 6) return 1;`. With the final `return 1` registers are exact
  (v0 for slti and the 5 / 1 constants - MWCC reuses the `li v0, 1` of the k == 1 test as the
  return value) but an empty block leaves `b +1; nop` after the k == 3 arm (86.8%); without it
  (fall off the end, or `goto` to the first return) the layout is exact but the three constants
  go to v1 (90.9%). Pattern: *empty default-return block / register colouring*. Tried 14 forms.
- **0x1CCD70** (`#if 0`, 4 runs): three group walks `f38 &= ~0x11; func_001CC4A0(n); ...`. The
  original loads the old f38 into a1 and the masked value into v1. Passing the old flags as a
  second argument (unprototyped callee; func_001CC4A0's asm never reads a1) fixes a1; the mask
  temp stays v0 in every form (inline returning the flags, shared `u32 fl`, int return). Pattern:
  *register colouring of one temp*.

## Types and layouts (staging/effect.c)

- `FxN1` = the Fx579BA0 record (certain: 0x1C7890 frees it through func_001D1B20): f24 id, f28,
  f34 / f38 flags, prev 0xF0 / next 0xF4 (group list 1), used 0xF8, idx 0xFC, `u32 f100` (resource,
  released by func_002F5290 unless >= 0xFF), f104, `u32 f108` (slot < 5 in D_00524CC0, cleared if
  it holds the node).
- `FxN2` = the Fx5765A0 record (certain: 0x1C7970 frees it through func_001D1BF0): f18 `FxSub *`,
  f24 id (passed to func_00236560, 0x1D02B0), f2C, f34 (0x8000000 = not pooled: only used / prev /
  next cleared; 0x20000000 = skip), f38, fF4 (3rd argument of func_001D0F10), used 0xFC, idx 0x100,
  f110 / f114 (released by func_00258710 unless 0x40), prev 0x118 / next 0x11C.
- `FxHdr` (new): the header FxN1 / FxN2 / FxLists share (certain from 0x1CDAA0 + 0x1D00C0, which
  gets all three): lists a..dtail 0x0-0x1C, f20 = D_0057E1C0[f24], f24 id, f28 = 0, f2C = 1.0f,
  f38 flags (1 at init, 8 set by 1CF060, 0x11 cleared by 1CCD70, 0xC = skip draw), f3C = 0,
  f40 = 1, f48, f4C, `FxDma f50[2]` at 0x50 (tag qword + matrix, one per view; sent by a DMA ref
  tag `0x30000005`; FxLists.f60[k] of 0x1C70B0 is f50[k].m). FxLists gained f24 / f38.
- `FxGrp`: t1 0x340 / t2 0x344 / t3 0x348 tails (certain); the heads sit where a node's next
  would be (0xF4, 0x22C, 0x33C), so the first node's prev points into the group.
- D_0057EA10[15]: per-group "has nodes" word written by func_001C7760 (certain; the D_0057EA1x /
  3x / 4x externs are its elements).
- `FxAnim` f30 / f34 (speed steps, 0x1C8CF0). `FxCam` (the 0x240 block D_0039C4C0 points at):
  f220 int, f224 f32 (set to 0.2617994f = pi/12), f23C f32 (2nd argument of func_001C5C10).
- `FxRel` {int *p; u32 f4} entries from D_0039C588 + 4 (0x17E, relocated in place, magic
  0x424645 "EFB"); `FxTexPair` D_00524CA0[4].
- Prototypes pinned: `void func_001CDAA0(int id, FxHdr *h, int m)`, `void func_001C7890(FxN1 *)`,
  `void func_001C7970(FxN2 *)`, `u32 *func_001D00C0(u32 *p, FxHdr *h)` (was void *; 1D04A0 casts),
  `void func_001CFCC0(int)`, `int func_001D1FD0(int k, int a, int b)`, `u32 *func_001D2FD0(u32 *,
  void *, void *, void *)`, `void func_001D0D10(Mat *, Vec *)`, `int func_001D2E10(u32 f, Vec *v)`,
  `void func_001D0C00(int)`, `void func_001D0AE0(int)`, `void func_001C8CF0(FxSub *, FxAnim *)`,
  `void func_001CAB10(FxSub *, int f)`, `int func_001C75D0(void *)` (was void; 0 = finished),
  asm callees: `u32 *func_001D0F10(u32 *, void *node, int)`, `int func_001CD8E0(int, int, f32,
  f32)`, `u32 *func_00235E60(void *, int, int)`, `u32 *func_00236320(u32 *)`, `u32
  *func_00236560(u32 *, int)`, `u32 *func_002ECEE0(u32 *, FxView *, int, f32)`, `u32
  *func_00258940(u32 *)`, `void func_002F5560(int, void *)`, `void func_002F5690(int, void *,
  void *, void *)`, `void func_0017A1F0(void *)`, `void func_002F5290(u32)`, `void
  func_00258710(int)`, `void func_001CF4E0(int)`.

## What remains

73 functions in asm, 38,496 bytes (incl. parked 0x1C7E30, 0x1C9D30, 0x1D3110, 0x1D3230, 0x1D3350,
0x1CF3D0, 0x1CCD70). Next, ascending: 0x130 0x1CF1F0; 0x140 0x1C72C0, 0x1C8660 (VU0), 0x1CFB80,
0x1D22F0 (shares D_003782B4.. with 0x1CE350), 0x1D2CD0; 0x150 0x1CE200; 0x160 0x1CB580, 0x1CCEA0,
0x1CD380, 0x1CEE10; then 0x170+. Static chains: (2) 0x1CB930, 1CBB90, 1CBF50, 1CC1C0, 1CC290 ->
0x1CC370 -> 0x1CC4A0 (not started); (3) 0x1C9260 (0x520), 1C87A0, 1C8A70 + C 1C8C70 / 1C8CF0 made
static -> 0x1C9DC0. Leave: >= 0x500, 0x1C9FE0, 0x1C7E30 / 0x1C9D30.

## For promotion (whole unit so far)

- `static` + order (callers grep-verified in asm/ and src/): func_001D2B00, func_001D2BA0 before
  func_001D3470 (batch 27); func_001C7B10, func_001C7D40 static (batch 30; callers 1C9D30 parked,
  1C9FE0 asm); func_001C7E30 must become static when it matches (0x1C9D30 needs all three static
  and before it). New: func_001C8C70, func_001C8CF0 (no callers outside effect.c) must become
  static together with 0x1C9260 / 0x1C87A0 / 0x1C8A70 before 0x1C9DC0 can match - not done yet
  (no caller in C needs it now). Chain 2 as listed above.
- `include/effect.h` (new): `void func_001CEF70(int id, Chara *o, int b, int c);`,
  `void func_001CF140(int k);`, `void func_001D1F60(Fx5765A0 *p, u32 idx);`, and from this batch
  (called by other units): `void func_001CF060(int k);` (tu_001DDC50, tu_001DEA00),
  `void func_001CFCC0(int a);` (tu_0025CDA0), `int func_001D2E10(u32 f, Vec *v);` (tu_00221B50,
  tu_00257480, tu_002F3C20), `void func_001CDB60(void);` (tu_00100240), `void func_001CE350(void);`
  (StateBattle), `void func_001CE480(void);` (StateBattle, tu_001D5740); the pool record types,
  FxHdr / FxN1 / FxN2 / FxLists / FxGrp if other units need them.
- `include/macros.h`: `SCE_VIF1_SET_UNPACK` (Sony form) and `SPR(T, ofs)`.
- `include/vu0.h`: vu0Micro40 BLOCK (batch 30). No new helper (the statement macros tried for
  0x1D2FD0 are not needed). More SOLVED sites: vu0UnitMatrix 0x1CDAA0; vu0Micro80 + vu0MulMatrix
  0x1D0D10; vu0ApplyMatrix + vu0DivVector 0x1D2E10; vu0Distance2XZ + vu0SubVector + vu0Normalize +
  vu0ScaleVector + vu0AddVector 0x1CAB10; vu0CopyMatrix 0x1D2FD0.
- `include/ModelManager.h` already declares `func_001C5C10`; effect.c re-declares it locally
  (same type) - include the header instead when promoting.
- Local, keep in effect.c for now: packet inlines `pk_unp18`, `pk_mscnt`, `pk_ad`, `pk_adv`,
  `pk_w2` (new); `RAND_SP()`, `fx_rnd`, `fx_rndc`, `fx_rndn`, `VF()`; `fx_res_set`, `fx_res`,
  `fx_alias`, `fx_slot_clr` (new, bounds-checked table inlines); types FxHdr, FxDma, FxCam,
  FxRel, FxTexPair (new).
- Rodata: the C emits none (float constants are `lui`/`ori` immediates). Extern rodata: D_00378450
  (0x30), D_00378480 (0x140), D_003785C0 / D_003785E0 (0x20 each) as before; new D_00377F80
  "effect.c" (__FILE__, 0x10 incl. padding; also used by 0x1CDD10, asm), D_003782B4 / B8 / BC / C0
  (4 words; also used by 0x1D22F0, asm), all in rodata_00377EF0. New .data / .sdata externs:
  D_003683F0 (0x17E pointers), D_0039C080..C4 (6 x {int, f32, f32}, gp-relative words, parked
  0x1CF3D0 only), D_00368D70 (parked 0x1D3110 only); vu1 blocks D_0035BFD0, D_0035C9F0. New .bss
  externs: D_00524CC0, D_0057E1C0, D_0057E0B0, D_00524CA0, D_00524CE0 (0x240), D_00524F20,
  D_005BE140, D_004849C0 / D_00484390 (Vec), D_0057EA10/14/1C/2C/34/44.
- effect.c includes common.h, types.h, vu0.h, linkdata.h; the staging file replaces
  `src/effect.c` unchanged (file name kept).
