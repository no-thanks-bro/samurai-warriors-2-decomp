# Batch 69: SceneStageSel promoted, the five template-copy fixes applied (real build)

**Summary.**
- Part 1: `staging/SceneStageSel.c` (batch 66) is the real C unit `src/SceneStageSel.c`: 29 of 38
  functions C (5,616 bytes), +29 functions, 59 C units. `tools/verify.sh` after part 1: PASS,
  17.174% (1,339 functions). `staging/SceneStageSel.c` deleted; the parked func_002B5960 moved to
  `nonmatching/SceneStageSel/` (not retried).
- Part 2: the five fix files of batch 68 applied: effect **0x1D3110** / **0x1D3230**, cmnparts
  **0x1B0250** / **0x1B0B10**, tu_00151020 **0x1589F0** all MATCH in the build (+5 functions,
  1,984 bytes). Fix files and the four parked attempts they replaced deleted (`staging/fixes/` is
  gone). `tools/check_parked.sh`: 75 files, 0 broken. `tools/verify.sh`: PASS, 17.263% (1,344
  functions, 59 C units).
- Part 3: tu_001E2F60 **0x1E3580** (0x270) PARKED at 84.4% after 8 runs (the template copies are
  exact; the residual is index colouring). tu_00147B30 **0x14EAC0** not attempted: it is 0x9D0 bytes
  of VU0 / FPU bone maths (see "For the next review").
- Part 4 (StateShop 0x2E49C0 / 0x2E4DE0): see the end of this file.
- Guide: the batch 66 idioms and the union idiom are in §6 ("Template double copy", "SceneStageSel
  (batch 66 ...)"), §7's "Unsolved (park on sight, batch 15)" entry now names only the three-copy
  matrix shape, the headers table has the new / changed headers.

Scratch: `scratch_b69/` (git-ignored): `t3580.c` = the `tools/gen_variants.py` template of 0x1E3580
(parts LD / FIRST / R / TAIL), `v0670.c` = the three spellings of 0x2B0670 below.

## Part 1: the promotion

1. `config/units.csv`: `SceneStageSel,c,0x2B03C0-0x2B6E30,,,` between `SceneTitle` and `ObjAction`
   (no data ranges, as the batch 66 list said). configure (38 `INCLUDE_ASM`), `tools/promote.py
   SceneStageSel` (38 functions, 29 C, 9 INCLUDE_ASM, parked func_002B5960, order equal),
   `mwcc_try.py --data` 29/29, `ninja` OK at once.
2. Header moves (each a local copy in another C file; harness_all 59 units clean after them):

| declaration | was | now |
|---|---|---|
| `void func_002B6C40(void)` | StateShop.c local | new `include/SceneStageSel.h` (SceneStageSel.c and StateShop.c include it) |
| `void func_0030C130(void)` | saveload.c, SceneStageSel.c locals | `types.h` next to func_0030C0C0 / func_0030C100 (owner asm) |
| `extern CpBuf *D_005C1B04[]` | SceneMugenSel.c, SceneStageSel.c locals | `SceneTitle.h` as `extern struct CpBuf *D_005C1B04[];` (the address is in SceneTitle's .bss 0x5C1834-0x5C1BF8 per file_map; SceneTitle.h stays self-contained: `cmnparts.h` gave `CpBuf` the tag `struct CpBuf`, same type) |
| Info64 byte 4 | `u8 pad4[2]` | `u8 f04; u8 pad5;` (types.h); SceneStageSel.c's `SsInfo` view is gone |

   Left as they were: `func_002ABF20` (SceneCharaSel, asm; batch 70 writes that unit - only
   SceneStageSel.c declares it), `SsLerp` (the eighth local interpolator type), the overlap of
   types.h `GameState.flags[0x40]` with the 0x2150 stage records (a cast view only).
3. **Correction of batch 66 idiom 4**: with Info64's byte 4 a scalar `f04`, the plain
   `D_004C7844[0][st].f04` still gives the other register chain (6 bad). What matters is the form:
   a record pointer `Info64 *r = &D_004C7844[0][st]; return r->f04;` or a cast
   `((Info64 *)D_004C7844[0])[st].f04` (same type!) MATCH; a table-pointer local `Info64 *t =
   D_004C7844[0]; t[st].f04` does not (`scratch_b69/v0670.c`, one run). func_002B0670 now uses the
   record pointer. Guide §6 says so.

## Part 2: the template-copy fixes

Applied exactly as `docs/notes/batch68.md` "How to apply" said, each at its INCLUDE_ASM line with
the `//@` tag directly above the definition (typedefs / externs / inlines above the tag):
- effect.c: `FxV4u` / `FxVU` and both externs once above func_001D3110, `extern u8 D_0035CD00[];`
  next to D_0035BFD0. 152/152.
- cmnparts.c: `CpV4u` / `CpVU` typedefs, `extern CpVU D_00363610;` / `D_00363660;` (were QVec).
  32/32. The broken parked `nonmatching/cmnparts/func_001B0B10.c` is gone with it.
- tu_00151020.c: `TuV4u` / `TuVU3`, the two externs, the inlines `cid` / `cid_2C` / `cid_2D`.
  60/60 (the old `variable 'r' is not initialized` warning at line 1516 is pre-existing).
No `config/symbol_addrs.txt` entries were needed: the template labels link as splat dlabels.

| addr | size | unit | result |
|---|---|---|---|
| 0x1D3110 | 0xD0 | effect | MATCH (build) |
| 0x1D3230 | 0xD0 | effect | MATCH (build) |
| 0x1B0250 | 0x170 | cmnparts | MATCH (build) |
| 0x1B0B10 | 0x160 | cmnparts | MATCH (build) |
| 0x1589F0 | 0x350 | tu_00151020 | MATCH (build) |

## Part 3: the union idiom on two more functions

### tu_001E2F60 func_001E3580 (0x270, VU0) - PARKED 84.4%

`nonmatching/tu_001E2F60/func_001E3580.c` (re-run line and what was tried in its header). Three
local vectors, each `lq/sq` + two `lwc1/swc1` copies of its template (D_00369060 / 70 / 80):
`E2VU` (= FxVU) gives them, and the copies came out **exact** once `E2Link *l = o->f28;` was the
FIRST declaration (with its initialiser); with l anywhere after the vectors (or assigned as a
statement) the copies' `lui` temporaries take a1 / a2 and the copies are scheduled differently (94
bad). Other findings:
- a single `void *m` for both matrix calls kept the second result in an s-register (frame 0x80 vs
  0x70); passing the second call straight into `vu0ApplyMatrix(o->f10, func_0014FBE0(..), p)` gave
  the original frame;
- `((E2Rec38 *)D_00582670)[i].f18` keeps the 0x18 in the load (guide's cast-base rule);
- the first call's argument in a block local `int k = ...;` (40 -> 34 bad).
Residual (34 bad): the original loads `o->f28` and `D_0039C5C0` late (after the b copy / c's `sq`),
ours at the top; and in all three table reads the record index (`i * 0x38`) and the u16 index
(`l->fC * 4`) take swapped registers. Runs: 8 (cap), about 230 versions in all.

Unit-local types written for it (only in the parked file): `E2Obj` (o: `f10` Vec *, `f1C` count,
`f28` link), `E2Link` (`f0` owner, `f8` part with u16 `f14`, u16 `fC`), `E2Rec38` (the 0x38-byte
records of tu_001E2F60's own .bss table D_00582670: `int *f0`, `u16 *f18`), `extern int D_0039C5C0;`
(ev_config.c has the same `int` declaration - a second C user would move it to types.h), and
`void *func_0014FBE0(int a, int k);` (effect.c's copy; owner tu_00147B30 -> `model.h` once a second
C user exists).

### tu_00147B30 func_0014EAC0 (0x9D0, VU0 + FPU) - not attempted

Its template copy (D_00362D70 at sp+0x170, `lq/sq` then doubled element stores) is only the first
few lines: the function is 630 instructions of bone-chain maths - two nested walks over 0x70-byte
records with 16 VU0 matrix-multiply blocks, `vsqrt` / `vdiv` normalise sequences with `vnop`s, three
`vcallms 0x20` blocks with two outputs, a float angle wrap (`div.s` / `trunc.w.s` / `msub.s` around
2 pi) and a 5-way switch on a signed byte. Not a "cheap follow-up": a large-function batch of its
own (and the unit has only 2 C functions, no types for these records yet).
