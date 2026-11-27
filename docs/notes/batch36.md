# Batch 36 - sc_ctrl.c, 19 more functions (staging copy, harness only)

Unit `sc_ctrl` (0x181EC0-0x18BC80, 130 functions, 40,384 bytes). Before: 60 C (6,608 bytes).
Work file: `staging/sc_ctrl.c` (copy of `src/sc_ctrl.c` at the start; `src/` untouched). It can
replace `src/sc_ctrl.c` unchanged.

Result: **20 attempted, 19 MATCH (3,984 bytes), 1 parked** (0x1894D0). Unit in the staging
file: **79 / 130 C, 10,592 bytes** (sizes from functions.csv, as in batch 33). Final harness run:

```
mwcps2-3.0.1b210-060308 -O4,p ... 79/79 match      (exit 0, --data: no data items, no DIFF, no MATCH*)
```

All 60 functions that were C before still match (same run). 18 harness runs in all (7 whole-file,
11 `--variants`) = ~221 bytes per run. 11 of 19 matched on their group's first compile.
No data owned: the new C emits no rodata (float constants 100.0f / 0.78f / 20.0f / 1.0f are
`lui` immediates, no switch tables, no strings); no rodata range needed.

## Per-function table

runs = harness runs that served the function until MATCH / park (a whole-file run = 1 for every
function in it; one whole-file run was an accidental repeat of the first and is counted).

| addr | size | FPU | result | runs | note |
| --- | --- | --- | --- | --- | --- |
| 0x185D60 | 0xC0 | | MATCH | 6 | `sc_unit_ok()` inline (two-step bool), `id = func_00185E40(id);` |
| 0x185F60 | 0xA0 | | MATCH | 1 | |
| 0x187490 | 0xB0 | | MATCH | 3 | `int buf[6]`; `u32 i; int k; u16 *q; int *d;` (k at function scope) |
| 0x189CE0 | 0xB0 | | MATCH | 4 | block-local `Unit88 *u` keeps `lw 0x80(u)` |
| 0x1832F0 | 0xC0 | | MATCH | 1 | |
| 0x1894D0 | 0xC0 | | 95.7% parked | 8 | register colouring: two values competing for a3 (see below) |
| 0x189810 | 0xC0 | | MATCH | 1 | sibling of 0x18A2A0 |
| 0x188420 | 0xC0 | FPU | MATCH | 1 | `100.0f * (u32)p[0]` |
| 0x186B80 | 0xD0 | | MATCH | 2 | `g = u->f10;` before the `p[0] == 0` test |
| 0x187A60 | 0xD0 | | MATCH | 1 | |
| 0x18B020 | 0xD0 | | MATCH | 1 | switch 0/1/2 + default `v = 0` |
| 0x183130 | 0xD0 | FPU | MATCH | 3 | clamp `v = v > 19 ? 19 : v;` |
| 0x189740 | 0xD0 | FPU | MATCH | 1 | `sc_fmax(sc_fmin(x, 20.0f), 1.0f)` (one-instruction asm) |
| 0x186E20 | 0xE0 | | MATCH | 2 | as 0x186B80 |
| 0x183200 | 0xF0 | | MATCH | 3 | second parameter `k` (see idioms) |
| 0x184750 | 0xF0 | | MATCH | 1 | |
| 0x188340 | 0xE0 | | MATCH | 1 | 64-bit add + unsigned clamp |
| 0x184F10 | 0xF0 | | MATCH | 1 | `ScBlk.f14[5]` |
| 0x186130 | 0xF0 | | MATCH | 1 | `u8 z = e[2] != 0; if (z)` |
| 0x187B30 | 0x100 | | MATCH | 2 | `UnitInfo *inf = u->info;` before the ternary argument |

Data owned: none (all 20).

Bytes matched per run: 3,984 / 18 = ~221.

## Parked

`func_001894D0` (0xC0) 95.7% (2 bad), in a `#if 0` block under its `INCLUDE_ASM` line in the
staging file (no `//@` tag inside). The original keeps `t = p[2] == 1` in t0 and copies it to
a3 for the case-0 call (`daddu a3, t0`) while `k = p[0]` (switch value, clamped `k < 0 || k >= 8`
-> 8, then `1 << k`) lives in a3. With an int 4th parameter of func_001909B0 ours swaps them
(t in a3, k in t0: 12 bad); with a u8 4th parameter k gets a3 but t is passed through
`andi a3, a1, 0xFF` (the 2 bad). Tried: declaration and statement order, u8 / u32 t, `!(p[2] !=
1)`, an `== 1` inline, switch on `p[0]`, an if-chain, ternary / inline clamp. Pattern: register
colouring (coalescing of two values that both feed one argument register). Not the v0/v1 pattern.

## "One value in v0 vs v1" residual (for the planned study)

None this batch: no function was parked on it.

## New idioms (2-4 line examples)

- *Bool built in two steps* (`andi 1; beqz L; li r,0 / and; sltu; xori 1; beqz L; nop; li r,1;
  L: bnez r`): an inline with the result declared first and the second test as a double negation:
  ```c
  static inline int sc_unit_ok(Unit88 *u) { int r = 0;
      if (u->flags & 1) { int z = !((u->flags & 0xC40002) != 0); if (z) r = 1; } return r; }
  ```
  (`&&` in the inline, `u8 z = !(...)`, an `int r` in the caller all if-convert; 0x185D60, 0x189CE0).
- *Parameter reused for a call result*: `id = func_00185E40(id);` copies the other parameter in
  the jal delay slot and gives the result the higher s-register; `u32 i = func_00185E40(id);`
  (any type, any declaration order) swapped s0/s1 (0x185D60).
- *Field load in the delay slot of the `p[0] == 0` test* (`bnez v0; lw v1, 0x10(a0)`): read it
  into a local first, `g = u->f10; if (p[0] == 0 && g < 0x70)` (0x186B80, 0x186E20; the matched
  0x1870F0 has the unfilled `bnez; nop` form of the same test).
- *Upper clamp `slti at, v, 20; bnez skip; nop; li 19`* (and as the last block `bnez end; nop;
  b end; li 19`) = `v = v > 19 ? 19 : v;`. `if (v > 19) v = 19;` gave the wrong block layout,
  `MIN(v, 19)` / `v < 20 ? v : 19` test `slti 19` / reorder (0x183130, 0x183200).
- *A local read on a path where it is never set, in a1*: the original's k (`if (s == 2) k = 0x54;
  else if (s == 3) k = 0x55;` then used) sits in a1 = a second parameter: `void func_00183200(int
  m, int k)` - every local form gave a1/a2 swapped. The one caller (asm 0x1851C0) sets only a0
  [the parameter is inferred; identical code].
- *A call argument loaded before a ternary argument* (`lw a0, 8(u)` in the ternary's first
  delay slot): read it into a local first, `UnitInfo *inf = u->info; func_0031E9A0(inf, (f & X)
  ? (u8 *)u + 0x30 : (u8 *)u + 0x28, p[0] + 1);` - inline, the ternary is evaluated first (0x187B30).
- *Callee parameter width moves an argument load*: `func_00190B60(u8 *, u8 *, u8 c, int)` put the
  `lbu a2` of `(u8)p[1]` above the clamp (int parameter: below it; parked 0x1894D0).
- *64-bit counter add with unsigned clamp* (`dsll32/dsra32` or `dsrl32` of v, `daddu`, `sltu`):
  `u64 s = (u64)v + D_004E2FC8[0];` (int global, v first) / `u64 s = D_004E0BF8[0] + (u64)(u32)v;`
  (u32 global, `lwu`), then `if (s > 9999999) s = 9999999; D = s;` (0x188340).
- *Unit pointer passed straight to an inline folds the member offset*: `sc_unit_ok(&D.unit[i])`
  gave `addiu %lo(D+0x80); lw 0`; a block-local `Unit88 *u = &D.unit[i];` keeps `lw 0x80(u)`
  (0x189CE0; also `&((Unit88 *)&D)[i]` worked).

## Types and prototypes (staging/sc_ctrl.c)

[V] = proven by matched code, [I] = inferred.

- `ScBlk.f14[5]` (`void *`, 0x4C7854..0x4C7864, i.e. the five words D_004C7854..64 that
  func_00185D00 zeroes) [V 0x184F10: freed in a loop through the 0x4C7840 base]. The scalar
  externs `D_004C7854[]`.. stay for the functions that reach them by their own label.
- `ScEnt.f8` (u32 at 0x08, was `pad08`) = D_004E2FAC when f3 is set [V 0x18B020].
- `Unit88 + 0x24` f32 clamped to 1..20 [V 0x189740] - `#define UNIT_F24(u)` cast macro (types.h
  is not writable here). `Unit88 + 0x28` / `+ 0x30`: two sub-objects passed to func_0031E9A0,
  chosen by flags bit 0x20000 [I].
- `Info64 + 6` (u8) [V 0x183200] - `#define INFO_F06(r)`.
- `GsPlayer + 0x14` (int, = record index 0x24E + i) and `+ 0x40` (u16, = UBaseRec.f06) [V
  0x184750] - `#define GSPL_F14(q)` / `GSPL_F40(q)`.
- Globals (`.bss`, lui-addressed, declared as incomplete arrays): `int D_004E2F94[]` (set by
  0x183200, read by 0x183130), `int D_004E2F98[]`, `u8 D_004E18C5[]`, `int D_004E2FC8[]`,
  `u32 D_004E0BF8[]` (two counters capped at 9,999,999).
- New prototypes: `int func_00183090(int)`, `int func_0019A520(u32)` (sc_ubase.c),
  `void func_0019DA50(int, int)`, `void func_002BA080(int, u8)` (ObjAction.c),
  `void func_0031E9A0(UnitInfo *, u8 *, int)`, `void func_0018BDE0(int, int *)`,
  `void func_001914B0(u8 *, ScPt *)`, `void func_00255E90(int, u8 *)`,
  `func_001DC040(Rec6C *, int)`, `func_001DC0C0(Rec6C *, int, int, int)`, `func_001DC1B0(Rec6C *,
  f32)`, `func_001DC3B0(Rec6C *)`, `func_001DBC10 / 001F5A90 / 001F5C10 / 001F6470 / 001F64D0
  (Unit88 *)`, `func_001F6A10(Unit88 *, int, int, int)`, `func_00346750(int)`, `func_0018C2C0`,
  `func_00186000`, `func_0018B1B0`, `func_00182500(int)` (C, earlier in the file),
  `void func_0018AFB0(int)` (C, later in the file). Widths [V] where an argument is passed:
  func_0018BDE0 gets `p[0]` (lhu) and `buf`; func_00186880 is called with the u8 parameter of
  0x187490 / 0x189CE0 / 0x187B30 (no `andi` in either side).
- Removed: the forward prototype `u32 func_00185D60(u32 id, int a);` (its definition now comes
  before both C callers; tu_00197AB0 (asm) also calls it, so it stays non-static).
- Removed the local `#define SPR` (include/macros.h now defines the same text under `#ifndef SPR`).
- New helpers: `sc_unit_ok(Unit88 *)` (above 0x185D60), `sc_fmin` / `sc_fmax` (one-instruction
  `min.s` / `max.s` asm, as SecretsScene.c's `fminf_ee`), the cast macros above.

## For promotion (staging -> src)

- Static functions: none new; order constraints unchanged (0x182130 before 0x182150, 0x18AEA0
  before its callers).
- Declarations to move to a shared header:
  - `int func_0019A520(u32 i)` -> `include/sc_ubase.h` (defined in sc_ubase.c).
  - `void func_002BA080(int mode, u8 a1)` -> `include/ObjAction.h` (defined in ObjAction.c).
  - `void func_0019DA50(int, int)` -> `types.h` (owner still asm): StateDemo.c has its own
    `extern void func_0019DA50(int, int);` - two copies now.
  - `func_00255E90`: Bullet.c declares `extern void func_00255E90(int, BulletVec *);`, sc_ctrl.c
    `(int, u8 *)` for a 0x18-byte stack buffer filled by func_001914B0 - reconcile the pointer
    type and move it to a header (types.h).
  - types.h fields: `Unit88.f24` (f32), `Info64.f06` (u8), `GsPlayer.f14` (int) / `f40` (u16);
    then replace the `UNIT_F24` / `INFO_F06` / `GSPL_F14` / `GSPL_F40` macros (same code expected).
- `func_00183200` has two parameters now: when its caller 0x1851C0 is decompiled, it needs a
  prototype-less call (`void func_00183200();` + K&R definition, guide section 6 "a call without
  its argument") or a dummy second argument that does not change 0x1851C0's code.
- Rodata: none emitted by the new C. The "sc_ctrl.c" literal (0x377220) is still an extern shared
  with the asm 0x183A20 / 0x185AC0.
- Header dependency: the file now relies on `SPR` from include/macros.h (added by the other agent).

## Noticed while scanning

- No function read here keeps caller-saved registers live across a same-file call. 0x186B80 /
  0x187A60 pass `u` in a0 to their else-call without a set-up instruction, but a0 is set before
  the branch, not kept across a call (plain C does it).
- 0x186000 (0x130) calls 0x185F60 like 0x186130 does - likely a sibling of 0x186130.

## What remains / next group

51 functions still asm in the staging file (29,792 bytes), of which 6 are parked (0x182090,
0x182380, 0x18AAF0, 0x18ADD0, 0x18B130, 0x1894D0), 3 skipped on purpose (0x182B70, 0x183090,
0x18B1B0) and 8 are >= 0x400.
Suggested next group (0x110-0x140, known shapes first):
- 0x186000 (0x130, sibling of 0x186130), 0x1838F0 (0x130, 12 calls), 0x187540 (0x130, no
  calls), 0x1898D0 (0x110), 0x185080 (0x140), 0x187E20 (0x140), 0x18AC90 (0x140, no calls; callee
  of the parked 0x18ADD0);
- FPU: 0x183440 (0x110), 0x189BA0 (0x110);
- then the 0x160-0x1D0 tier (0x187330, 0x18BB20, 0x183550, 0x189E10, 0x18A120, 0x1884E0 ...).
