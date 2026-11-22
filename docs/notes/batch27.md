# Batch 27 - effect.c, 30 new functions + 0x1D3470 unparked (harness only, staging/effect.c)

Working file: `staging/effect.c` (`src/effect.c` untouched). Verify:
`tools/dk.sh python3 tools/mwcc_try.py staging/effect.c --short --data` -> `55/55 match`, exit 0,
no data items (the C emits no literals, jump tables or other data).

Now: 55 of 163 functions in C, 5,584 of 52,528 bytes (10.6%). Before: 24 functions, 1,248 bytes.
Gain: +31 functions (30 never attempted + 0x1D3470), +4,336 bytes. 108 functions remain in asm.
Scope cap reached (30 never-attempted functions); nothing parked.

## Per function

All MATCH (not MATCH*), `--data` clean. "runs" = harness runs that served the function.
No function owns data.

| addr | size | VU0 | result | runs | helpers / notes |
| --- | --- | --- | --- | --- | --- |
| 0x1D2B00 | 0xA0 | no | MATCH | 1 | `static`; bit search `int z = !(m & (1 << i)); if (!z)` (idiom 5); refs D_00378480 |
| 0x1D2BA0 | 0xB0 | no | MATCH | 1 | `static`; `(f && !D) \|\| (!f && D)`; refs D_003785C0 / D_003785E0 |
| 0x1D3470 | 0x40 | no | MATCH | 1 | unparked: needs both callees above static and before it (was 31.6%) |
| 0x1D1A70 | 0xB0 | no | MATCH | 1 | pool allocator (shape below), `if (D_0039C560 > 5)` |
| 0x1D1B40 | 0xB0 | no | MATCH | 1 | allocator, `> 0` |
| 0x1D1C10 | 0xB0 | no | MATCH | 1 | allocator, u8 used |
| 0x1D1CE0 | 0xB0 | no | MATCH | 1 | allocator, `> 5` |
| 0x1D1DB0 | 0xC0 | no | MATCH | 1 | allocator, `> 20`, 255 records |
| 0x1D1E90 | 0xB0 | no | MATCH | 1 | allocator |
| 0x1D3420 | 0x50 | no | MATCH | 1 | packet words + resets D_0039C0C8/CC/D0/D4; refs D_00378450 |
| 0x1C6AB0 | 0x60 | no | MATCH | 1 | nine void calls |
| 0x1CEFA0 | 0x60 | no | MATCH | 1 | `r = o ? func_001CD5A0(id, o, 0, b, c, 0) : 0; if (!(c & 1)) r = 0;` (if/else form) |
| 0x1CF000 | 0x60 | no | MATCH | 1 | same with `func_001CD5A0(id, NULL, x, b, c, 0)` |
| 0x1D0060 | 0x60 | no | MATCH | 1 | `if (D_0057EA20[0])` + SPR 0xD60 = 4 / 0 around four calls |
| 0x1CFA50 | 0x70 | no | MATCH | 2 | `s != 4 && ((s != 1) & (s != 3))` (idiom 2; 7 other forms in one variants run) |
| 0x1D1F60 | 0x70 | no | MATCH | 1 | Fx5765A0 init: `func_00118BC0(p, 0x120); p->idx = idx;` + 2 packet qwords |
| 0x1D20C0 | 0x70 | no | MATCH | 1 | `t = func_001072C0(tim); func_00106C80((u8 *)t + *(u16 *)((u8 *)t + 0xC), a, 1, 0, 0, 0, b, c)` |
| 0x1D2F60 | 0x70 | no (FPU) | MATCH | 2 | `return pk_mscnt(pk_unp18(p, a, f));` (idioms 1, 4) |
| 0x1C6E70 | 0x80 | no | MATCH | 1 | `SPR(int, 0xD60) = k; func_001C7760();` x6 |
| 0x1C8C70 | 0x80 | no (FPU) | MATCH | 2 | `o->f298 += s->f24 * SPR(f32, 0xD6C)`; bound `(f32)(s->f8 * s->f4 - 1)` (f8 first) |
| 0x1D2C50 | 0x80 | no (lq/sq) | MATCH | 1 | `vu0CopyMatrix(D_00581C10, (void *)0x70000000)`, 2x `vu0CopyVector` |
| 0x1C6DE0 | 0x90 | no | MATCH | 1 | as 0x1C6E70 (7 groups), then func_00258760 |
| 0x1C7180 | 0x90 | no (FPU) | MATCH | 1 | list c walk: `if (n->f0 > 1.0f) func_001CB4A0(l, n); else func_001CB250(l, n);` |
| 0x1CB4A0 | 0x90 | no | MATCH | 1 | unlink from list c + free (idiom 6) |
| 0x1CB6E0 | 0x90 | no | MATCH | 2 | unlink from list d; `int h = n == l->d;` (idiom 3) |
| 0x1D01A0 | 0x90 | no | MATCH | 7 | GIF A+D ZBUF packet; idiom 1 (call value in a local, then inline returns) |
| 0x1CDC70 | 0xA0 | no | MATCH | 1 | releases buffers via func_00102E90 (linkdata.h); `u32 i` loop over D_0057E7C0[4] |
| 0x1D04A0 | 0xA0 | no | MATCH | 1 | group lists h1/h2 through func_001D00C0, packet pointer SPR 0x158 |
| 0x1C7210 | 0xB0 | no (FPU) | MATCH | 1 | list b walk; `FxSub *s = &n->sub;` at loop top, `s8 f2AC_0 : 1` |
| 0x1C7A60 | 0xB0 | no | MATCH | 1 | unlink Fx5743A0 record from group list 3, clear its lists, free it |
| 0x1CF140 | 0xB0 | no | MATCH | 1 | `f34 \|= 0x800` over the three group lists, SPR 0xD60 saved/restored |

Looked at, not attempted (blocked, not counted): 0x1C9D30 (0x90) keeps t7/t8/t9 live across
`jal func_001C7B10 / func_001C7D40 / func_001C7E30` -> those three must be `static` C before it
(0x230 / 0xF0 / 0x830, all asm); 0x1CC4A0 (0xB0) keeps t9 across `jal func_001CC370` (0x130,
asm) -> same. Both read like plain C otherwise.

## Runs

15 harness runs: 7 whole-file, 8 `--variants` (two of them reruns only to print a diff).
Bytes matched per run: R1 (whole file) 1,472 (9 functions); R2 (whole) 688 (7 of 8);
R3 (variants 0x1CFA50) 112; R4 (whole) 688 (5 of 9); R5 (variants 0x1D2F60) 112;
R6-R10 (variants 0x1D01A0) 0; R11 (variants 0x1D01A0) 144; R12 (whole) 256 (0x1C8C70,
0x1CB6E0 fixed in place); R13 (whole) 848 (5 of 5); R14, R15 (final checks) 0.
4,336 / 15 = 289 bytes per run. 26 of 31 functions matched on the first compile.

## New idioms (only ones not in the guide)

1. *Packet pointer that is advanced twice without folding* (`addiu v0,a0,0x20; addiu
   v0,v0,0x10` as the return value): the pointer passes through inline-function RETURNS;
   a plain `p += 8; ...; p += 4;` (or `q + 2` passed as an argument) folds into one `addiu`:
   ```c
   static inline u32 *pk_mscnt(u32 *p) { p[0] = 0x10000000; ...; return p + 4; }
   return pk_mscnt(pk_unp18(p, a, f));                 /* 0x1D2F60 */
   ```
   With a call in between, an inline return is kept across the call (s0 = q + 2); the original
   kept q, so the call's value goes into a local first (0x1D01A0, 6 forms failed):
   `z = (u64)func_00100FB0() | 0x3A000000; q = pk_adv(q); return pk_ad(q, z, 0x4E);`
2. *Two `!=` tests ANDed as values* (`xori; xori; sltu; sltu; and; beqz`): bitwise `&` of the
   comparisons: `if (s != 4 && ((s != 1) & (s != 3)))` (0x1CFA50; `&&`, inline helpers, a
   materialised local all gave branches).
3. *`xor` operand order follows the source*: `xor a2, a1(n), a2(head)` needs
   `int h = n == l->d;` (`l->d == n` swaps the operands; 0x1CB6E0).
4. *A float parameter's bits stored as a word through the stack* (`swc1 f12,0xC(sp)` ...
   `lw a3,0xC(sp)`): `p[5] = *(u32 *)&f;` (0x1D2F60).
5. *Search loop with `sltu; xori 1; bnez` on the bit test*: a materialised negation tested
   negated: `for (i = 0; i < 10; i++) { int z = !(m & (1 << i)); if (!z) { k = i; break; } }`
   with `u32 i` (`sltiu`) and `u32 k = 10` declared before i (0x1D2B00).
6. *Unlink: reload or not shows the lvalue*: `l->c = n->next; if (n->next) n->next->prev = 0;`
   reloads n->next after the store (aliasing), while `l->ctail = n->prev; l->ctail->next = 0;`
   reuses the stored register (store forwarding) - write each the way the loads show
   (0x1CB4A0, 0x1CB6E0).

Pool allocator shape (6 functions, first compile; `> K` gives the `sltiu at` test, `> 0`
gives `beqz`):
```c
if (D_0039C560 > 5) {
    p = &D_00579BA0[D_0039C55C];
    while (p->used) { if (p->idx >= 63) p = D_00579BA0; else p++; }
    p->used = 1;
    D_0039C55C = (p->idx >= 63) ? 0 : p->idx + 1;
    D_0039C560--;
    return p;
}
return NULL;
```

## Types and layouts (staging/effect.c)

- Pools - all record sizes now pinned from the allocators' index scaling, and the six pools
  are contiguous in .bss (each base + count x size = the next base):

  | type | pool | count | size | used | idx | free count | start index |
  | --- | --- | --- | --- | --- | --- | --- | --- |
  | Fx524F30 | D_00524F30 | 128 | 0x30 | int 0x20 | u32 0x24 | D_0039C53C | D_0039C538 |
  | Fx526730 | D_00526730 | 255 (not 254) | 0x390 | int 0x1C | u32 0x20 | D_0039C544 | D_0039C540 |
  | Fx55F3A0 | D_0055F3A0 | 96 | 0x380 | int 0x18 | u32 0x1C | D_0039C54C | D_0039C548 |
  | Fx5743A0 = FxLists | D_005743A0 | 32 | 0x110 | u8 0x104 | u32 0x100 | D_0039C554 | D_0039C550 |
  | Fx5765A0 | D_005765A0 | 48 | 0x120 | int 0xFC | u32 0x100 | D_0039C534 | D_0039C558 |
  | Fx579BA0 | D_00579BA0 | 64 | 0x110 | int 0xF8 | u32 0xFC | D_0039C560 | D_0039C55C |

  The allocators refuse below a minimum free count: Fx579BA0 6, Fx5765A0 1, Fx5743A0 1,
  Fx55F3A0 6, Fx526730 21, Fx524F30 1. `idx` is the record's own slot
  index; SecretsScene.c inits two static 0x120 records with func_001D1F60(obj, 0x30) - idx 48 =
  "not in the pool" (inference).
- `Fx5765A0`: certain f50[4] / fA0[4] packet words {0, 0, 0x11000000, 0x6C040013} (func_001D1F60).
- `Fx524F30`: certain f0 (f32, tested > 1.0f), prev 0x18, next 0x1C.
- `FxLists` is the Fx5743A0 record (certain: func_001C7A60 unlinks it and frees it through
  func_001D1CC0): list head/tail pairs a 0x0, b 0x8, c 0x10/ctail 0x14, d 0x18/dtail 0x1C;
  f34 flags (0x800 set by func_001CF140); fF0 owner with a u8 at 0x14E (typed `Chara *` -
  Chara.f14E = side; inference); fFC int; prev 0x108 / next 0x10C (group list 3).
- `FxSub` (inference that both are one type): body embedded at +0x20 in list-a nodes and +0x30
  in list-b nodes; prev 0x260 / next 0x264 (list d, func_001CB6E0), `s8 f2AC_0 : 1` (0x1C7210).
  `FxNodeB`: f0 f32, next 0x18, sub at 0x30.
- `FxGrp` = D_0057EA50[SPR 0xD60] (0x350 each): h1 0xF4 (FxN1, next 0xF4), h2 0x22C (FxN2,
  next 0x11C), h3 0x33C / t3 0x348 (FxLists). FxN1 / FxN2 have flags at 0x34; that they are
  the Fx579BA0 / Fx5765A0 records (next just before used / inside the tail pad) is a guess.
- `FxBig` (f298, func_001C8C70) and `FxAnim` (f4, f8 ints, f24 f32) - local minimal types.
- Prototypes the C pins: `int func_001CD5A0(int id, Chara *o, int a2, int b, int c, int f)`
  (now returns int); `void func_001CB250(FxLists *, Fx524F30 *)`, `void func_001CAC20(FxLists *,
  FxNodeB *)`, `void func_00249E00(int side, FxLists *)`, `void *func_001D00C0(void *pk, void
  *node)`, `u32 func_00100FB0(void)` (zero-extended: ZBUF base), `void func_00106C80(void *, int
  x7)`, `void func_001C7760(void)` and 14 other void(void) callees; the new functions'
  own prototypes are in the file.

## What remains

108 functions, 46,944 bytes. Smallest next: 0x1CD830 (0xB0, FPU), 0x1CF320 (0xB0), then 0xC0:
0x1C6C10, 0x1C9ED0 and 0x1CAF30 (list-a/b unlink + free, siblings of 0x1CB4A0 - good next
pair), 0x1CD4E0, 0x1CDAA0 (VU0), 0x1CFAC0; 0xD0: 0x1C6B40, 0x1C70B0, 0x1CC1C0, 0x1D0540,
0x1D3110, 0x1D3230, 0x1D3350; 0xE0: 0x1C7890, 0x1CC290, 0x1CF060, 0x1D00C0.
Blocked on static callees: 0x1C9D30 (needs 0x1C7B10, 0x1C7D40, 0x1C7E30 in C), 0x1CC4A0
(needs 0x1CC370).

## For promotion (whole unit so far)

- `static` + order: func_001D2B00 and func_001D2BA0 are `static`, defined before
  func_001D3470 (their only caller; confirmed by grep of asm/ - no other unit calls them).
  When the staging file replaces src/effect.c, both lose their global symbol.
- `include/effect.h` (new), included by effect.c and the C callers:
  `void func_001CEF70(int id, Chara *o, int b, int c);` (tu_00151020.c declares it),
  `void func_001CF140(int k);` (tu_00151020.c line 116 declares `func_001CF140(int)`),
  `void func_001D1F60(Fx5765A0 *p, u32 idx);` (SecretsScene.c declares
  `extern void func_001D1F60(void *, int);` - same registers), the pool record types, FxLists,
  FxGrp if other units need them.
- `include/macros.h`: `SCE_VIF1_SET_UNPACK` (Sony form) and `SPR(T, ofs)` (now local in 6+ C
  files).
- Local inlines that could be shared later (packet builders): `pk_unp18`, `pk_mscnt` (same words
  as func_001D30F0), `pk_ad`, `pk_adv`. Keep them local while only effect.c uses them.
- effect.c now includes `linkdata.h` (for func_00102E90 / func_00102FD0) besides common.h,
  types.h, vu0.h.
- Rodata: the C emits none (no literals, no jump tables). Rodata referenced as externs (not
  owned by the C yet; all used only by effect functions): D_00378450 (0x30, func_001D3420),
  D_00378480 (0x140, func_001D2B00), D_003785C0 / D_003785E0 (0x20 each, func_001D2BA0). They
  sit in rodata_00377EF0 and will need to move with the unit when its rodata is split.
- The staging file replaces `src/effect.c` unchanged (file name kept).
