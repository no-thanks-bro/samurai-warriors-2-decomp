# Batch 15 - Stage.c promoted into the build, capped large-function pass on tu_00151020

[V] = verified with the harness / build, [I] = inference. Runs = compile-compare runs (a
`--variants` run counts as one; runs that only hit a compile error also count).

## Job A - staging/Stage.c -> src/Stage.c [V]

- Merged with a script (`scratch_batch15/merge_stage.py`, git-ignored): the staging file's
  prelude and functions, `typedef QVec Vec;` instead of its own Vec, `#include "Stage.h"`,
  `func_00193B30(int mode, void *a)` (was `u8 *a`; RelayCamera passes a `Camera *`).
- **65 of 72 functions are C** (64 new + the VU0 0x194760 already there). Harness: `65/65
  match`, exit 0, 59 region tables + "Stage.c" `data OK`. Full build OK at the first try.
- Still `INCLUDE_ASM` (7):
  - the five parked ones, now in `nonmatching/Stage/<func>.c` with their scores (re-run
    reproduces them): 0x191570 70.6 %, 0x1941E0 91.0 %, 0x194420 92.0 %, 0x194F50 87.3 %,
    0x1957B0 87.3 %;
  - 0x195130 and 0x1954B0: they MATCH only with 0x194F50 compiled as a static C function in
    front of them (MWCC then knows the callee's clobbers). `nonmatching/Stage/func_00195130.c`
    and `func_001954B0.c` hold exactly that setup (both MATCH there) and say what they wait for:
    0x194F50 matching as C, then paste markA + static 0x194F50 + mark2 + both functions back.
  - 0x194F50 retry: 4 runs / 49 variants, all 87.3 % or worse (pure x0/oz colouring; the entry
    constant order was already right). Tried list in its file.
- 0x195D40 calls 0x195130 / 0x1954B0 / 0x1957B0 / 0x191570 through prototypes now and still
  matches (global callees defined earlier in the file give no register knowledge, as expected).
- **Rodata range `0x3775E8-0x3777C8`** (`rodata_range.py` printed 0x3777D0 - it stretched the
  "Stage.c" literal over two zero words at 0x3777C8/0x3777CC; cut by hand to the literal's end).
- **Table spacing**: the 59 `static const u8 t[5]` tables came out 8 apart as in the original;
  the full build matched right away, nothing to fix.
- Declarations moved to headers (a second C unit used them):
  - new `include/Stage.h`: `func_00193B30`, `func_00196100` (RelayCamera.c), `func_00194690`,
    `u8 func_00194BE0 / 194C60 / 194D70 / 194DB0` (StgTexture.c). Stage.c's definitions match
    with `u8` returns as well as `int` (checked: 65/65 either way), StgTexture's callers need
    `u8`, so the header and Stage.c use `u8`. The local prototypes in StgTexture.c and
    RelayCamera.c were removed.
  - `include/types.h`: `int D_004E2F7C[]` (was in StateDemo.c), `int D_0039C4A8` (SecretsScene.c),
    `f32 D_0039C648[2]` (StgTexture.c) - local copies removed.
- Every `src/*.c` passes `mwcc_try.py --data`; build OK; staging/Stage.c deleted.
- Progress after Job A: `5.172% (114,576 / 2,215,120 bytes; 568 / 4974 functions)`.

## Job B - tu_00151020, ascending size, stopped after 5 of 8 allowed [V]

| addr | size | VU0 | result | runs |
| --- | --- | --- | --- | --- |
| 0x1589F0 | 0x350 | yes | parked 86.3 % - aggregate initialiser double copy (new, unsolved) | 9 |
| 0x1516C0 | 0x370 | yes | MATCH | 2 |
| 0x157F00 | 0x370 | yes | MATCH | 4 |
| 0x153B50 | 0x380 | yes | MATCH | 11 |
| 0x156AF0 | 0x3C0 | no | parked 96.7 % - delay-slot filling / scheduling only | 6 |
| 0x153770, 0x15C240, 0x151C00 | 0x3E0-0x480 | | not attempted (stopped for context) | - |

Matched 2,656 bytes in 32 runs = **83 bytes/run** overall, 156 bytes/run counting only the
runs of the three matched functions (0x1516C0 was first-try apart from the frame size).
Each match is in the full build (OK line after each) and in `ninja progress`.

Header changes for Job B: types.h Mov `f50` (0x230), `f60` (0x240), `f64` (0x244); Chara
`f128` (0x128, sound handle, -1 = none) and `f196`; `func_002EACD0` now returns `int`;
`void *D_0039C4F0` moved from Bullet.c to types.h; the unit's `Atk` got `u16 f1C`.

Notes per function:
- 0x1516C0 (target search through the four 0xC0 records D_004F5940/5A00/5AC0/5B80 =
  `D_004E5BE0.e[0..3]`): the trace call is compiled out in the original - it fills the hit
  block's f0..f10 and then reads `f18.w & 0x100` without calling func_001FAA80. Frame 0x90 ->
  0xA0 needed a 0x40-byte block (`Hit40`), types.h SecHit is 0x30.
- 0x157F00 (grab release): `MAX(neg0(f), 0)` over an s16 inline gives the double read; the
  record pointer must be the inline's parameter (guide section 6). `MAX` is not defined in this
  unit (no macros.h) - an undefined `MAX(...)` silently compiles as `jal MAX` (1 run lost).
- 0x153B50 (hit reaction): the knock-back block appears twice; as an `inline` function its vu0
  helpers were NOT inlined (`jal vu0Normalize`) - written out twice. Then: `int id = p->f0C;`
  for the Mot20 index (register order), `Mov *cm = &c->m;` inside the block, `rand_raw() % 2`,
  and `u16 h ... h == 0` (guide section 6).
- 0x1589F0: stack order fixed by declaring `Mat m; Vec p; Vec v` in that order (77 -> 85 %).
  The two local vectors are initialised from .data templates (D_00362E50 {0,0,1,0},
  D_00362E60 {120,0,5,1}) with an element-wise copy AND an lq/sq copy of the same template; no C
  form found (list in the file). If it ever matches, the C emits the templates into .data: the
  unit then needs a data range 0x362E50-0x362E70 (both used only here) - build right away.
- 0x156AF0: `Act *b` declared before `Act *a` (with initialisers) fixed the s1/s2 swap; a
  separate `base` local fixed the loop IV; the last 10 bad are two delay-slot fills.

## New idioms (also in decomp_guide.md section 6 / 7)

1. Record pointer as inline parameter keeps the sub-record offset unfolded:
   ```c
   inline void e80_clr(Obj4F5940 *r) { E80 *s = (E80 *)(r->data + 0x80);
       s->f8 = neg0(s->f6) > 0 ? neg0(s->f6) : 0; }
   ```
2. Declaration order decides s-registers only with initialisers (`Act *b = ...; Act *a = ...;`).
3. `u16 h; ... if ((fl & 2) || h == 0)` - mask at the test only; `daddiu` for `h = 1`.
4. rand inline without `& 0xFFFF` for `srl 16; andi 1` (`rand_raw() % 2`).
5. vu0 helpers inside a twice-used `inline` function are not inlined - write the block out.
6. Frame 16 bytes too small with all offsets right = a bigger local struct (Hit40 vs SecHit).
7. Unsolved: aggregate initialiser with element-wise + block copy of the template (0x1589F0).

## Guide / tool changes

- decomp_guide.md section 4: `include/Stage.h` row; types.h row lists the batch-15 additions.
- decomp_guide.md section 6: the idioms above; section 7: nested-inline note and the unsolved
  initialiser pattern.
- No tool changes. Scratch helpers (git-ignored, `scratch_batch15/`): `splice.py` (put a
  `--variants` version into a unit in place of its INCLUDE_ASM line), `mknm.py` (write a
  `nonmatching/tu_00151020/<func>.c` from a variants version plus the unit's prelude).

## What remains

- Stage.c: 7 INCLUDE_ASM (0x191570, 0x1941E0, 0x194420, 0x194F50, 0x195130, 0x1954B0,
  0x1957B0; 3,632 bytes; 15,936 of 19,568 bytes are C). 0x194F50 is the key: two matched functions (1,664 bytes) wait for it.
- tu_00151020: 53 of 72 C. Parked 5: 0x152B30 94.8 %, 0x159190 89.6 %, 0x15EB70 97.8 %,
  0x1589F0 86.3 %, 0x156AF0 96.7 %. Never attempted 14 (smallest first): 0x153770 0x3E0 VU0,
  0x15C240 0x400, 0x151C00 0x480, 0x155830 0x530 VU0, 0x159340 0x600 VU0, 0x152DA0 0x680 VU0,
  0x156450 0x6A0, 0x15DF70 0xA60, 0x15EE50 0xD20 VU0, 0x156EB0 0xD40 VU0, 0x154380 0x1290 VU0,
  0x15AEF0 0x1350, 0x159A80 0x1470 VU0, 0x15C640 0x1930 VU0.
- Next-agent hints: check the frame size and local order first (two of five functions were
  mostly stack layout); look for duplicated blocks (write them out, not as inlines, when they
  contain vu0 helpers); `CH()`, `rand_sp()`, `Obj4F5940` records and the bit-setter inlines
  with an `int v` parameter cover most of the remaining glue.
