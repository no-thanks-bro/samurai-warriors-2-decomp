# Batch 40 - effect staging copy promoted; sc_ctrl.c +9 (capped session)

Worked in the real build. [V] = verified by a compile / the build, [I] = inference.

| point | effect C | sc_ctrl C | progress headline |
| --- | --- | --- | --- |
| start (50fbc8f) | 119 / 163 | 88 / 130 | 9.967% (220,784 B; 937 / 4,974 functions) |
| after Job A | 136 / 163 | 88 / 130 | 10.291% (227,968 B; 954 functions) |
| end | 136 / 163 | 97 / 130 | 10.445% (231,376 B; 963 functions) |

Every point: `tools/dk.sh ninja` -> `OK   build/SLUS_214.62: sha1
fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches disc/SLUS_214.62 (2739504 bytes)`, and
`mwcc_try.py --data` on all 50 `src/*.c` clean (loop printing failures only: none) [V].

## Job A - staging/effect.c promoted

- `staging/effect.c` -> `src/effect.c` (163 functions: 136 C, 27 INCLUDE_ASM; +17 counted) [V].
  `staging/effect.c` deleted.
- The `#if 0` attempt of 0x1CB770 moved to `nonmatching/effect/func_001CB770.c` (header with
  score and residual, `//@` tag added) - re-scored in the new src/effect.c: 58.2% (67 bad,
  110 / 110) [V], unchanged from batch 38.
- Deleted: `nonmatching/effect/func_001CCD70.c` (matches now), `staging/fixes/effect__func_001CCD70.c`
  (applied). `staging/fixes/` stays: the parallel compiler study has put 7 new fix files there.
- Re-scored parked effect files against the new src/effect.c [V]:
  | file | score | note |
  | --- | --- | --- |
  | func_001C7E30.c | 87.7% (103 bad, 523 / 530) | unchanged |
  | func_001C9D30.c | 35.9% (26 bad, 33 / 39) | unchanged; still blocked by 1C7E30 |
  | func_001CB770.c | 58.2% (67 bad, 110 / 110) | new file |
  | func_001CF3D0.c | 86.8% (9 bad, 66 / 68) | did not compile (`int x` passed to the `Vec *` of 1CD8E0): parameter changed to `Vec *x`, same score |
  | func_001D3110.c | 41.2% (37 bad, 51 / 48) | unchanged |
- Header moves (all units re-verified after them) [V]:
  - `include/effect.h`: `int func_001CE5A0(int id, struct FxMat *m, int c)`, `int
    func_001CE7B0(int p, QVec *pos, QVec *dir, int x)`, `void func_001CF6C0(u8 s)`. effect.c's
    `Mat` got the tag (`typedef struct FxMat { Vec r[4]; } Mat;`) so the header can name it; its
    local forward declaration of 1CE5A0 was dropped.
  - `src/tu_00151020.c`: local `void func_001CE7B0(int, void *, Vec *, int)` removed; the unit
    still matches 59/59 with the `int` return and `QVec *` parameters.
  - `CHR_B118` macro -> `Chara.b118`. Chara + 0x118 is NOT padding (it is the int `f118` "kind",
    27 uses in 5 units), so the field is an anonymous union `union { int f118; u8 b118; };`
    (layout unchanged; MWCC C accepts anonymous unions; no other use changed) [V].
  - `void *func_00169350(Chara *, int)` (tu_00167600, still asm) moved to `include/types.h`:
    effect.c and tu_00151020.c declared it identically; both local copies removed.
  - Left local (no second identical declaration in another unit): `func_0014FBE0`,
    `func_00136D30`, `func_001072F0`, `func_00208F90`.
  - effect.c's own `extern int D_004E2E38[];` dropped (types.h has it since batch 37).
- Guide: the batch 38 "New idioms" copied into section 6 as "effect (batch 38)".
- Carried over unchanged: linkage `static func_001CC4A0` above 0x1CCD70; file in address order.

## Job B - sc_ctrl.c (cap: 10 never-attempted functions)

| addr | size | FPU | result | runs | data owned |
| --- | --- | --- | --- | --- | --- |
| 0x187330 | 0x160 | no | MATCH | 1 | - |
| 0x18BB20 | 0x160 | no | MATCH | 4 | - |
| 0x183550 | 0x170 | yes (word copy) | MATCH | 1 | - |
| 0x189E10 | 0x170 | yes (-1.0f stores) | MATCH | 1 | - |
| 0x18A120 | 0x180 | no | MATCH | 2 | - |
| 0x1884E0 | 0x180 | no | MATCH | 3 | - |
| 0x182550 | 0x190 | no | MATCH | 2 | - |
| 0x1829C0 | 0x190 | yes | MATCH | 2 | - |
| 0x185AC0 | 0x190 | no | MATCH | 2 | - (uses the "sc_ctrl.c" extern D_00377220) |
| 0x182810 | 0x1B0 | yes | parked 98.1% (4 bad) | 6 | - |

Matched 9 functions, 3,408 bytes. 19 tuning runs (4 whole-file, 15 `--variants`) = 179 bytes
per run; plus 3 check runs (2 whole-file `--data`, 1 re-score of the parked file).
No new rodata: `--data` still lists only `jtbl_00377230`; units.csv unchanged [V].

- 0x182550: widths pinned from its own code first - a3 copied unmasked at entry, `andi 0xFF`
  before each compare, `daddiu s4, zero, 6` = `u8 d`. Prototype now `int func_00182550(int a,
  u32 b, int c, u8 d, int e)`; 0x186000 (its caller) still matches [V].
- 0x182810 parked (`nonmatching/sc_ctrl/func_00182810.c`): scheduling only - in the second block
  `lwc1 f1, 0x1C(sp)` and `daddu a3, zero, zero` (best = NULL) are swapped; registers exact.
- Linkage: no callee made `static`; none needed.

Types added [V by the matches]:
- types.h `Unit88`: `f1C` (void *, target unit; 0x18A120 + func_001DC370), `f28[2]` / `f30[2]`
  (f32 point pairs copied with `ld`; 0x189E10), `f7C` / `f7E` (u8; 0x1884E0).
- types.h `GameChara.f28` (u8; 0x1829C0), `GameState.f4318[5]` (int file ids; 0x185AC0).
- types.h `Big4E5BE0`: `padFE20` + `list[6]` (0x168B0 = D_004FC490) + `n` (0x168C8 =
  D_004FC4A8). `e[1]` keeps its declared size (its real count is unknown: 0x6B50 / 0xC0 is not
  integral). sizeof(Big4E5BE0) grew; nothing uses it [V grep].
- sc_ctrl.c `ScMap`: `pt[12]` (ScMapEnt at 0x10) and `f280` (u8) carved from padding (0x182810,
  parked); `ScIdx10` + `extern int D_00363240[]`; prototypes `func_001DC2C0/260/200`,
  `func_001F6760/6660/6560`, `Unit88 *func_001F57C0(Unit88 *)` (returns its argument when
  nothing is found [I]), `func_001DC370(Rec6C *, Unit88 *)`, `func_00183A20(int, u8 *)`.

## New idioms (also in guide section 6, "sc_ctrl (batch 40)")

- *List + count inside a big block are struct members*: the walk reuses the block's base register
  (`lui a0, 1; addu a0, base, a0; lw 0x68B0(a0)`) and the count is re-read with its own `lui`
  after each list store -> `D_004E5BE0.list[k]` / `D_004E5BE0.n` (0x1884E0: 53% with a cast-base
  view, 58% with separate externs, MATCH with members).
- *Walking pointer shares the base register*: `ScEnts *const d = &D; u32 i; ScEnt *e;` (i declared
  before e; 0x18BB20, 150 bad -> MATCH).
- *Call argument already in a0*: `Unit88 *w = &D.unit[j]; t = w; if (!ok(w)) return; if (w->flags
  & 0x30) t = f(w);` (0x18A120).
- *`m > q->f3` for `slt at`* (`q->f3 < m` -> `slt v0`); `for (p = ..., j = 0x3F; i < j; ...)` puts
  `j = 0x3F` in the guard's delay slot (0x182550).
- *u8 parameter from the callee alone*: unmasked copy at entry + `andi` per use + `daddiu`
  constant (0x182550).
- Guide section 6 "Types": anonymous union for a byte view of an int field (Job A).

## What remains

- sc_ctrl: 33 asm (130 - 97). Parked 7: 0x182810 (new), 0x1894D0, 0x1898D0, 0x18AAF0,
  0x18AC90, 0x18ADD0, 0x18B130. Skipped 3: 0x182B70, 0x183090, 0x18B1B0. >= 0x400: 0x182BE0,
  0x183F40, 0x1851C0, 0x186470, 0x188A20, 0x188EC0, 0x18A5A0. Eligible 16, ascending: 0x1A0
  0x189F80 (FPU); 0x1B0 0x184CF0, 0x189590 (FPU); 0x1C0 0x184B30, 0x187F60; 0x1D0 0x1836C0,
  0x183D70, 0x186C50; 0x1F0 0x186F00, 0x187C30; 0x220 0x188120; 0x2D0 0x1868B0 (FPU); 0x2F0
  0x184840; 0x350 0x183A20; 0x380 0x1876E0 (FPU); 0x3C0 0x188660 (FPU).
- effect: 27 asm (unchanged list in docs/notes/batch38.md "What remains").
- The parallel study's 7 files in `staging/fixes/` were written while src/sc_ctrl.c and
  include/types.h changed in this batch (layouts unchanged); re-check them against the final tree.
