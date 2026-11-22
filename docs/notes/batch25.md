# Batch 25 - effect.c, smallest 24 functions (harness only, staging/effect.c)

Working file: `staging/effect.c` (copy of `src/effect.c`; `src/effect.c` untouched). Verify:
`tools/dk.sh python3 tools/mwcc_try.py staging/effect.c --short --data` -> `24/24 match`, exit 0,
no data items (none of the C emits data).

## Unit summary (`funcasm.py --unit effect`)

163 functions, 52,528 bytes, 0x1C6780-0x1D34B0; 27 use VU0. Before this batch 1 function in C
(0x1CE720, VU0, 0x90).

| size | functions | bytes | VU0 |
| --- | --- | --- | --- |
| <= 0x40 | 18 | 688 | 0 |
| 0x41-0x80 | 18 | 1,776 | 0 |
| 0x81-0x100 | 51 | 10,000 | 4 |
| 0x101-0x200 | 48 | 17,504 | 8 |
| 0x201-0x400 | 23 | 15,056 | 11 |
| > 0x400 | 5 | 7,504 | 4 |

Now: 24 functions in C (23 new), 1,248 bytes (2.4% of the unit; +1,104 bytes this batch).

## Per function (all non-VU0, no helpers, no data owned)

| addr | size | result | runs | notes |
| --- | --- | --- | --- | --- |
| 0x1CF850 | 0x10 | MATCH | 1 | `*done = 1; return 0;` (4 params, called by 0x1CF1F0) |
| 0x1CE460 | 0x20 | MATCH | 1 | `func_001C6870();` (void callee; called from StateBattle) |
| 0x1D1B20 | 0x20 | MATCH | 1 | pool free: `p->used = 0; D_0039C560++;` |
| 0x1D1BF0 | 0x20 | MATCH | 1 | pool free (D_0039C534) |
| 0x1D1CC0 | 0x20 | MATCH | 1 | pool free, `u8 used` at 0x104 (D_0039C554) |
| 0x1D1D90 | 0x20 | MATCH | 1 | pool free (D_0039C54C) |
| 0x1D1E70 | 0x20 | MATCH | 1 | pool free (D_0039C544) |
| 0x1D1F40 | 0x20 | MATCH | 1 | pool free (D_0039C53C) |
| 0x1D30F0 | 0x20 | MATCH | 1 | DMA cnt tag + VIF MSCNT: `p[0]=0x10000000 .. p[3]=0x17000000; return p+4;` |
| 0x1D3210 | 0x20 | MATCH | 1 | same as 0x1D30F0 |
| 0x1D3330 | 0x20 | MATCH | 1 | same as 0x1D30F0 |
| 0x1C6B10 | 0x30 | MATCH | 1 | three void calls |
| 0x1CEF70 | 0x30 | MATCH | 1 | `if (o) func_001CD5A0(id, o, 0, b, c, 1);` (prototype from tu_00151020.c) |
| 0x1D0280 | 0x30 | MATCH | 1 | `SPR(void *, 0x158) = func_001D01A0(SPR(void *, 0x158));` |
| 0x1D30C0 | 0x30 | MATCH | 1 | DMA ref tag (0x30000013) to q, `q[3] = 0x6C128004` first |
| 0x1D31E0 | 0x30 | MATCH | 1 | same with 0x6C128000 |
| 0x1D3300 | 0x30 | MATCH | 1 | same as 0x1D30C0 |
| 0x1D3470 | 0x40 | parked 31.6% | 1 | blocked: needs static callees (below) |
| 0x1C9F90 | 0x50 | MATCH | 1 | list walk `n = l->a; while (n) { f(l, n); n = n->next; }` |
| 0x1CAFF0 | 0x50 | MATCH | 1 | same, list b |
| 0x1CB530 | 0x50 | MATCH | 1 | same, list c (Fx524F30) |
| 0x1CF670 | 0x50 | MATCH | 1 | `while (o->f40 < 2) func_001C75D0(o);` (u32 f40) |
| 0x1D0230 | 0x50 | MATCH | 1 | `p = func_001D3350(SPR158); SPR158 = func_001D2CD0(p, D_00364B60, D_00364B40, D_00364B80);` |
| 0x1D2F10 | 0x50 | MATCH | 2 | VIF unpack word through the Sony macro (new idiom 1) |

Runs: 4 harness runs in all (3 whole-file, 1 `--variants` with 7 versions). Bytes matched per
run: run 1 1,024 (22 functions), run 2 (variants) 80, run 3 0 (the harness counted a `//@` tag
left inside the `#if 0` park block -> `missing`, exit 1), run 4 0 (final check). 1,104 / 4 = 276
bytes per run.

0x1D3470 (parked): `func_001D2970(func_001D2BA0(func_001D2B00(p, b), b), a);` - C is right, but
the original keeps a1/a2 in t1/t0 across the calls of 0x1D2B00 and 0x1D2BA0 (no s-registers,
16-byte frame). Both callees must be `static` leaf functions compiled from C before it. Both
are leaves ("calls 0") and their only `jal` callers are in func_001D3470.s (grep), so `static`
is allowed. Do 0x1D2B00 (0xA0) and 0x1D2BA0 (0xB0) first, then retry.

## New idioms

1. A VIF UNPACK word built from a variable address with the FLG bit: `ori t0,t0,0x8000;
   lui a3,0x6C12; or a3,t0,a3` needs Sony's macro shape. Every hand-written form - `(x | 0x8000)
   | 0x6C120000`, constant first, a local for the address, `| (0x12 << 16) | (0x6C << 24)` -
   folded 0x8000 into the constant (`lui 0x6C12; ori 0x8000; or`), 7 bad:
   ```c
   #define SCE_VIF1_SET_UNPACK(vuaddr, num, cmd, irq) \
       ((u32)(vuaddr) | ((u32)(num) << 16) | ((u32)(0x60 | (cmd)) << 24) | ((u32)(irq) << 31))
   q[3] = SCE_VIF1_SET_UNPACK(SPR(u32, 0xD64) * 18 | 0x8000, 0x12, 0x0C, 0);  /* 0x1D2F10 */
   ```
2. Harness: a parked attempt in `#if 0` must not carry its `//@` tag (the harness reads tags
   textually and reports the function `missing`, exit 1). Put the tag back when un-parking.

(Everything else matched first time with plain C: pool frees, packet-tag writers, list walks
with the copy-the-parameter-before-the-loop shape from guide section 6.)

## Types and layouts (all in staging/effect.c)

- The unit now includes `types.h`; its `Vec` became `typedef QVec Vec;` (same layout,
  0x1CE720 still matches). Needed for `Chara` in `func_001CEF70(int id, Chara *o, int b, int c)`
  - the prototype tu_00151020.c already declares.
- Six effect record pools, each with an allocator (0x1D1A70 / 1D1B40 / 1D1C10 / 1D1CE0 / 1D1DB0
  / 1D1E90: first free slot from a rotating index, then count down the free counter) and a free
  function (matched). Certain: the used word and the index word; record sizes from the
  allocators' index scaling (only 0x110 and 0x30 read in full):

  | type | pool | count | used | idx | size | free counter |
  | --- | --- | --- | --- | --- | --- | --- |
  | Fx579BA0 | D_00579BA0 | 64 | int 0xF8 | u32 0xFC | 0x110 | D_0039C560 |
  | Fx5765A0 | D_005765A0 | 48 | int 0xFC | u32 0x100 | not pinned | D_0039C534 |
  | Fx5743A0 | D_005743A0 | 32 | u8 0x104 | u32 0x100 | 0x110 | D_0039C554 |
  | Fx55F3A0 | D_0055F3A0 | 96 | int 0x18 | u32 0x1C | not pinned | D_0039C54C |
  | Fx526730 | D_00526730 | 254 | int 0x1C | u32 0x20 | not pinned | D_0039C544 |
  | Fx524F30 | D_00524F30 | 128 | int 0x20 | u32 0x24 | 0x30, `next` at 0x1C | D_0039C53C |

  The counters are `u32` (allocators test `sltiu`). D_0039C534 is also used by 10 other units
  (tu_0025A2A0 and others) - whether it means the same there was not checked.
- `FxLists` (first argument of 0x1C9F90 / 1CAFF0 / 1CB530, all three called by 0x1C7890,
  0x1C7970, 0x1C7A60): list heads at 0x0 (next at node+0x14), 0x8 (node+0x18), 0x10 (Fx524F30,
  node+0x1C; 0x1CB4A0 frees such nodes through 0x1D1F40). Words 0x4/0xC unknown.
- `FxObj`: only `u32 f40` (state, stepped by func_001C75D0 until 2; callers in StgAmbient.c and
  tu_002F3C20).
- Same object as `Eff` (0xC0, D_004BD2F0) or `Bullet`? Not seen: none of these records is 0xC0,
  and the pools are effect.c's own .bss arrays. Unknown for the larger effect functions.
- Prototypes the C pins (callees still asm): `void func_001C6870(void)`, `void func_0034B080 /
  func_00223080 / func_00235C00(void)`, `func_001CD5A0(int, Chara *, int, int, int, int)`,
  `void *func_001D01A0(void *)`, `void *func_001D3350(void *)`, `void *func_001D2CD0(void *, void *,
  void *, void *)`; `.data` D_00364B40 / D_00364B60 / D_00364B80 as `u8 []` (sizes unknown).

## What remains

139 functions in asm. Next by size: 0x1D3420 (0x50), then 0x60: 0x1C6AB0, 0x1CEFA0, 0x1CF000,
0x1D0060; 0x70: 0x1CFA50, 0x1D1F60, 0x1D20C0, 0x1D2F60 (FPU)... Bring 0x1D2B00 / 0x1D2BA0 forward
(static) to unblock 0x1D3470. The pool allocators (0xB0-0xC0, six near-identical) are a good
next group: one helper shape, types already pinned here.

## For promotion

- No function became `static`; no order constraints. (Later: 0x1D2B00 and 0x1D2BA0 static,
  defined before 0x1D3470.)
- Shared header: `void func_001CEF70(int id, Chara *o, int b, int c);` is now defined in
  effect.c and declared in tu_00151020.c -> `include/effect.h`, included by both.
- `SCE_VIF1_SET_UNPACK` -> `include/macros.h` (next to the SCE_GS macros). `SPR(T, ofs)` is now
  defined locally in 6 C files (Bullet, SecretsScene, Stage, StgTexture, im_manager, effect)
  -> candidate for a shared header.
- Rodata: the C emits none; no literals or jump tables owned. No rodata range needed for the
  unit yet.
- The staging file replaces `src/effect.c` unchanged (file name kept; includes `types.h` now).
