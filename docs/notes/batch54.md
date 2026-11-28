# Batch 54 - SceneTitle.c opened in the real build (first 31 functions)

Unit `SceneTitle` (title screen scene), .text 0x29DAD0-0x2A93A0, 71 functions, 47,312 bytes;
`__FILE__` "SceneTitle.c" (0x38D7B0). Made a C unit in this batch (`config/units.csv` row,
rodata range 0x38D7B0-0x38D7C0). Result: **26 of 31 attempted functions MATCH** (2,800 bytes),
5 parked (1,024 bytes); build OK, `ninja progress` 11.652% -> 11.779% (1,060 -> 1,086 functions).

Scope note: the session cap was 30 functions; 31 were attempted (all functions under 0x100
bytes - one more than the cap, an oversight). One function (func_002A8F10) passed the 8-run
cap by the strict count (9 harness invocations, 3 of them re-scores of an already-scored
version, see the table).

## Unit summary

| size | functions | notes |
| --- | --- | --- |
| < 0x100 | 31 | all attempted here |
| 0x100 - 0x3FF | 27 | none attempted |
| >= 0x400 | 13 | 0x29DE40 0x580, 0x29E680 0x630, 0x29ECB0 0x7C0, 0x29F470 0x690, 0x29FB00 0x670, 0x2A0180 0x630, 0x2A0C60 0x550, 0x2A11B0 0x7C0, 0x2A1970 0x1E30, 0x2A3A10 0xA90, 0x2A6090 0x460, 0x2A7790 0x800, 0x2A7F90 0x800 |

VU0: 7 functions (0x29DE40, 0x29E680, 0x29ECB0, 0x29F470, 0x2A11B0, 0x2A1970, 0x2A7270; all
>= 0x2E0). FPU: 17 functions (the 7 VU0 ones, plus 0x29DD80, 0x29E3C0, 0x29FB00, 0x2A0180,
0x2A07B0, 0x2A0A40, 0x2A6F90, 0x2A7610, 0x2A7670, 0x2A76E0).

## Sibling families (normalised instruction diff, labels / immediates / symbols masked)

| family | ratio | sizes | status |
| --- | --- | --- | --- |
| func_002A8F10 / 9000 / 90F0 / 91E0 (LZ unpackers, window 10 / 11 / 12 / 13 bits) | 1.000 | 4 x 0xF0 | one macro `ST_UNLZ(name, B)`; parked (colouring) |
| func_002A8900 / 8A20 / 8AA0 (byte-list add) | 1.000 (8A20 = 8AA0), 0.906 (8900) | 0x80 | one macro `ST_FLAG_ADD(name, member, n)`, MATCH; 8980 (0xA0, bit 7) written out, MATCH |
| func_002A7610 / func_002A76E0 (cmnparts wrappers, float pos) | 1.000 | 0x60 | MATCH (only the callee and the colour pointer differ) |
| func_002A37A0 / func_002A6900 (byte getters) | 1.000 | 0x10 | MATCH |
| func_002A37B0 / func_002A38E0 | 0.987 | 2 x 0x130 | not attempted - next group |
| **func_002A7790 / func_002A7F90** (large) | 1.000 | 2 x 0x800, 19 calls | not attempted (>= 0x400); one macro will serve both |
| **func_0029E680 / func_0029F470** (large, VU0) | 0.824 | 0x630 / 0x690 | not attempted |
| func_002A07B0 / func_002A0A40 | 0.560 | 0x290 / 0x220 | weak |
| func_002A4E50 / func_002A5D50 | 0.556 | 0x2C0 / 0x2D0 | weak |

The 0-call group 0x2A44A0..0x2A5D50 (11 functions, 0x1E0-0x370) all read the rect table
`D_0038D518` (as func_002A6020 does): interpolator set-ups, probably built from the same
`st_lerp_to` inline.

Callers keeping caller-saved registers across same-unit calls: func_002A9360 keeps the
allocated buffer in v0 across func_002A92D0 -> func_002A8F10.. (none of them writes v0), so
func_002A92D0 and the four unpackers must be `static` C above it (checked with refs.py: only
SceneTitle calls them). No other case among the 31.

## Per-function table

Runs = harness invocations that compiled the function until it matched or was parked; "+2v" =
the two later whole-file runs that re-verified it (r2 after the fixes, r3 after parking).

| address | size | VU0/FPU | status | runs | data |
| --- | --- | --- | --- | --- | --- |
| 0x29DAD0 | 0x60 | - | MATCH (int copy of the u8 count; ternary) | 2 +1v | .bss D_005C1860 +0x18A / +0x18B |
| 0x29DD30 | 0x50 | - | MATCH (store order swapped) | 2 +1v | .bss +0x172 / 0x18A / 0x18B; 16-byte stack buffer |
| 0x29DD80 | 0xC0 | FPU | MATCH | 1 +2v | .bss lerp[3..5] |
| 0x2A0170 | 0x10 | - | MATCH | 1 +2v | .bss +5 |
| 0x2A37A0 | 0x10 | - | MATCH | 1 +2v | .bss +7 |
| 0x2A6020 | 0x70 | - | MATCH (const table pointer in a block + inline value args) | 6 +1v | .bss lerp[5] / lerp[7], +0x171; reads .rodata D_0038D518 (8 B, extern: 11 asm users) |
| 0x2A6900 | 0x10 | - | MATCH | 1 +2v | .bss +4 |
| 0x2A6A80 | 0x10 | - | MATCH | 1 +2v | .bss +0 |
| 0x2A6BF0 | 0xE0 | - | MATCH | 1 +2v | .bss +4, +0x171 |
| 0x2A6CD0 | 0x80 | - | MATCH | 1 +2v | **.rodata 0x38D7B0 "SceneTitle.c" (13 B, emitted by C)**; .bss D_005C1830 |
| 0x2A6D50 | 0x90 | - | MATCH (`i <= 0x31E`) | 2 +1v | .bss D_005C1830 |
| 0x2A6DE0 | 0x80 | - | MATCH | 1 +2v | same literal as 0x2A6CD0; .bss D_005C1830 |
| 0x2A6E60 | 0xD0 | - | MATCH | 1 +2v | .bss D_005C1830 |
| 0x2A6F30 | 0x60 | - | MATCH | 1 +2v | .bss D_005C1830 |
| 0x2A7550 | 0x50 | - | MATCH | 1 +2v | .bss D_005C183C |
| 0x2A75A0 | 0x70 | - | MATCH | 1 +2v | .bss D_005C183C |
| 0x2A7610 | 0x60 | FPU | MATCH | 1 +2v | .bss D_005C183C |
| 0x2A7670 | 0x70 | FPU | MATCH | 1 +2v | .bss D_005C183C |
| 0x2A76E0 | 0x60 | FPU | MATCH | 1 +2v | .bss D_005C183C |
| 0x2A7740 | 0x50 | - | MATCH | 1 +2v | .bss D_005C183C |
| 0x2A8900 | 0x80 | - | MATCH (local struct pointer) | 2 +1v | .bss D_005C19F0 |
| 0x2A8980 | 0xA0 | - | MATCH (same fix) | 2 +1v | .bss D_005C19F0 +0x40 |
| 0x2A8A20 | 0x80 | - | MATCH (macro) | 2 +1v | .bss D_005C19F0 +0x7E |
| 0x2A8AA0 | 0x80 | - | MATCH (macro) | 2 +1v | .bss D_005C19F0 +0x103 |
| 0x2A8ED0 | 0x40 | - | MATCH | 1 +2v | - |
| 0x2A8F10 | 0xF0 | - | parked 56.7% (29 bad), register colouring | 9 (r1, r2, a --diff view, 4 --variants runs of 30 / 20 / 16 / 10 versions, a --short view, the parked-file check) | - |
| 0x2A9000 | 0xF0 | - | parked with 0x2A8F10 (family) | 2 | - |
| 0x2A90F0 | 0xF0 | - | parked with 0x2A8F10 (family) | 2 | - |
| 0x2A91E0 | 0xF0 | - | parked with 0x2A8F10 (family) | 2 | - |
| 0x2A92D0 | 0x90 | - | MATCH (non-static for now) | 1 +2v | - |
| 0x2A9360 | 0x40 | - | parked: blocked by 0x2A8F10 family + 2 bad of its own (param read through the s-register copy) | 4 | - |

Harness invocations for the unit: 21 (3 whole-file + 18 `--variants` / view runs) ->
**2,800 matched bytes / 21 = 133 bytes per run**. 18 of 31 matched on the first whole-file
compile, 26 after one round of fixes.

Parked files: `nonmatching/SceneTitle/func_002A8F10.c` (best version + the family macro text and
what was tried), `nonmatching/SceneTitle/func_002A9360.c`.

## Data of the unit seen

| address | size | what | owner |
| --- | --- | --- | --- |
| .rodata 0x38D7B0 | 13 (to 0x38D7C0) | "SceneTitle.c" | func_002A6CD0, func_002A6DE0 (C): the unit's rodata range |
| .rodata 0x38D518 | 8 | s16 rect {x, y, w, h} | func_002A6020 (C, extern) + 0x2A44A0..0x2A5D50 (11 asm) |
| .rodata 0x38D3D0 / 0x38D430 | ? (72 refs each) | tables | 0x29E680, 0x29ECB0, 0x29F470, 0x2A0180, 0x2A07B0, 0x2A0A40, 0x2A1970 (asm) |
| .rodata 0x38D390-0x38D3C2 | 2-byte labels | s16 table(s) | asm |
| .rodata 0x38D478-0x38D6E8 | many labels | floats / rects | asm (not mapped) |
| .rodata jtbl_0038D680 / D700 / D760 | jump tables | | func_0029DB30 / func_0029FB00 / func_002A6680 (asm) |
| .sdata 0x39C190 | ? | | func_002A1970 (asm) |
| .sdata 0x39C198 | ? | | func_002A8B20, func_002A8DC0 (asm) |
| .bss 0x5C1830 | 0x30 | StObj (title object) | the unit; other units take its address (SceneCharaSel 0x2ADEE0, SceneStageSel 0x2B5D10, SceneMugenSel 0x326250, asm) |
| .bss 0x5C1860 | 0x190 | StWork (menu work block) | the unit; saveload.c reads 0x5C19D0 as `extern u8 D_005C19D0[]` |
| .bss 0x5C19F0 | 0x107 | StFlags (four byte lists) | the unit (sc_ctrl.c / ModelSugo6.c through the functions) |

External data the unit's asm uses: D_00382890, D_00398228, D_0039C3C8, D_0047C0A4..D_0047C0C4,
D_004DEAB0 (GameState), D_005F4200 (also tu_003524F0, saveload.c, StateConfig.c).
`config/file_map.csv` puts the unit's .bss at 0x5C1834-0x5C1BF8: the code shows the work area
starts at 0x5C1830 (func_002A6F30 / 0x2A6E60 use D_005C1830 as the base of the object).

## Work block layout (`extern` structs in src/SceneTitle.c)

```
D_005C1830 StObj (0x30)          D_005C1860 StWork (0x190)           D_005C19F0 StFlags (0x107)
 0x00 int state                   0x000 int f0 (func_002A6A80 = 0)    0x000 u8 a[0x40]
 0x04 void *f4 (0x24-byte obj)    0x004 u8 phase (states 0..0x10)     0x040 u8 b[0x3E] (bit 7 flag)
 0x08 void *f8 (LINKDATA 1/4)     0x005 u8 f5, 0x007 u8 f7            0x07E u8 c[0x85]
 0x0C CpBuf *buf (1/5, unpacked)  0x008 StLerp lerp[18] (to 0x170)    0x103 u8 d[4]
 0x10 StLerp lerp                 0x170 u8 f170 (= D_005C19D0)        (0xFF = free slot)
 0x24 u8 f24[4]                   0x171 / 0x172 u8, 0x18A u8 count,
 0x28 8 bytes unknown             0x18B u8 random pick (func_0029DAD0)
```

Certain: every offset the 26 matched functions use, and the 0x14 spacing of the interpolators
(the splat labels repeat the cur[4] / tgt[4] / 4-byte pattern from 0x5C1840 to 0x5C19D0, i.e.
StObj.lerp, 0xC bytes at 0x5C1854, then StWork.lerp[0..17]). Inferred [I]: that 0x5C1854-0x5C1860
belongs to StObj (only 0x24..0x27 are seen, zeroed by func_002A6E60), and that StWork is one
object up to 0x18B (func_0029DAD0 reaches 0x18B from the D_005C1860 base, so 0x5C19D0..19EB are
inside it).

## Types and prototypes

- `StLerp` (0x14) = Bullet.c `BulletLerp` = cmnparts.c `CpLerp` (same layout; still three local
  copies - a candidate for a shared header, not moved: the three names differ).
- `StLz` (LZ header: type 0..3, size, code offset, literal offset, u64 flag words from 0x10):
  certain from 0x2A8F10 / 0x2A92D0 / 0x2A9360.
- cmnparts wrappers (certain from the register flow; all `int`, no masks):
  `func_002A7550(int i, s16 *r, int a, int c, int b)` -> `func_001B1890(buf, i, r[0], r[1], 0,
  r[2], r[3], a, b, c)`; `func_002A75A0(i, r, uv, a, c, b)` -> `func_001B18F0`;
  `func_002A7610(i, s16 *pt, a, c, b, f32 sx, f32 sy)` -> `func_001B1460` with `f32 pos[4] =
  {pt[0], pt[1], 0, 0}`; `func_002A7670(i, j, pt, a, c, b, sx, sy)` -> `func_001B1970`;
  `func_002A76E0(i, pt, u8 *col, c, b, sx, sy)` -> `func_001B15B0`; `func_002A7740(i, a)` ->
  `func_00104F90(CP_IMG(buf, i), 0x1D00, 0x3FFC, a)`. The wrappers take the last two cmnparts
  arguments in the opposite order. cmnparts.h was used as it is (no disagreement).
- **Disagreement (not changed)**: `staging/PartsSugo6.c` declares `void func_002A7550(int i,
  s16 *r, u8 a, int b, int c);` - the definition (matched) takes `int a` (its a2 goes to t3 with
  no `andi`); a `u8 a` version was not compiled [I].
- Callees declared locally (as the other units do; no header declares them): func_001013D0(int)
  [I], func_001A5640(u8 *out, u8 *src) [I], `u8 *func_003525B0(int)` (as Field.c / ObjAction.c),
  `int func_001B4EF0(StLerp *, s16 *, u8 *, int, f32)` (Bullet.c), func_00144020 / func_00144060
  (as im_manager.c), func_00244AD0 / func_00244920 (SeManager.c definitions), func_001C4F30,
  func_0017B090, func_001C54A0, func_002EC070 (void).
- Return types: func_002A37A0 / func_002A6900 `u8` (lbu, no mask; int would match too [I]);
  func_002A9360 `void *`; the flag-list functions `int`.

`static`: none in the final source. func_002A92D0 and the LZ unpackers were `static` while in C
(func_002A9360 relies on them not writing v0); with the unpackers back in asm, func_002A92D0 is
non-static (its own code is the same either way) - make all five static again when the family
matches.

## Headers (`include/` changes)

- New `include/SceneTitle.h`: `int func_002A8900(int)`, `int func_002A8980(int, int)`,
  `int func_002A8A20(int)`, `int func_002A8AA0(int)`, `void func_002A6DE0(void)`.
- `include/types.h`: the three `void func_002A8900 / 8980 / 8A20` prototypes (batch 46) removed
  (the functions return 1 / 0 in v0; `void` conflicted with the definitions), a comment points to
  SceneTitle.h.
- `src/sc_ctrl.c` and `src/ModelSugo6.c` include SceneTitle.h; sc_ctrl.c dropped its local
  `void func_002A8AA0(int a);`; `src/StateDemo.c` includes SceneTitle.h and dropped its local
  `extern void func_002A6DE0(void);`.
- Checked: `mwcc_try.py --data` on every `src/*.c` - no failure; a snapshot of
  `staging/PartsSugo6.c` compiled read-only with the old and the new headers gives identical
  output (64/64 match both times) - no effect on the staging file.

## New idioms (also in guide section 6, "SceneTitle (batch 54)")

- Const table through a register base, loads last to first (0x2A6020): `const s16 *const t`
  declared in an inner block after the first stores, values passed to an inline
  (`st_lerp_to(&D.lerp[7], t[0], t[1], t[2], t[3], 0x80, 0x1E)`); 72 store orders of the plain
  form never matched (best 19 bad), the inline 7 bad, the inner block MATCH.
- `int n = w->f18A; w->f18B = n ? st_rand() % n : 0;` for `daddu v1, zero, zero; sb v1` with the
  store duplicated in both arms (0x29DAD0).
- Byte list by index with the member offset in the load: a plain local `StFlags *t = &D;` and
  `t->c[i]` (0x2A8900 family); the global form strength-reduces into pointer IVs.
- `i <= 0x31E` for `slti at` in a constant-bound loop with a call (0x2A6D50).
- The `//@` tag works above a macro invocation that defines the function (ST_FLAG_ADD).

## What remains / next group

45 functions in asm (44,512 bytes). Suggested next group (medium, no VU0):
func_002A8790 (0x170, list init: clear + unrolled 0xFF fills), func_002A8CB0 / func_002A8DC0
(0x110), func_002A8B20 (0x190; uses .sdata D_0039C198 with 0x2A8DC0), the pair
func_002A37B0 / func_002A38E0 (0x130, one macro), func_002A6910 (0x170), func_002A6A90 (0x160),
func_002A64F0 (0x190), func_0029DB30 (0x200, jump table jtbl_0038D680 - would extend the rodata
range only if everything between 0x38D680 and 0x38D7B0 becomes C; keep its table in asm). Then
the 0-call D_0038D518 group 0x2A44A0..0x2A5D50 with `st_lerp_to`. The LZ family is worth one
more look (untried: n / w / len types, the flag word through an index).
