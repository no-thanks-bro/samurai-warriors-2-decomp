# Batch 63: ScenePreBattle promoted into the build (real build)

**Summary.** Part 1 of the queue item: `staging/ScenePreBattle.c` (batches 61, 62) is the real C
unit `src/ScenePreBattle.c` now: 33 of 51 functions C, 19,600 bytes, +33 functions, 57 C units.
Built OK at the first `ninja` (no data from C, as the notes said). The listed prototype conflicts
are settled and every declaration that now has a second C user is in a header (below). The
batch 61 + 62 idioms are in guide §6 ("ScenePreBattle (batches 61, 62 ...)"), the header changes
in the guide's table (types.h, cmnparts.h, BriefingCmnParts.h rows, new font.h row).
`staging/ScenePreBattle.c` and `staging/nonmatching/ScenePreBattle/` are gone; the six parked
attempts are in `nonmatching/ScenePreBattle/` with their re-run lines pointing at src (scores
re-measured against src: unchanged).
`tools/verify.sh`: PASS, 16.160% (1,275 functions, 57 C units) - committed as part 1 (f8776e1).
Part 2: **SceneTitle func_002A0180** (0x630) MATCH in 2 runs - SceneTitle 59 of 71; +1 function,
1,584 bytes (final numbers: see the commit line). Nothing parked in this batch.

Scratch: `scratch_b63/` (git-ignored): `decls.py` (lists the file-scope `func_` / `D_`
declarations of a unit that another C file or header also declares), `drop.py` (drop / replace
lines by their start), `rerun.py` (rewrote the parked files' re-run lines).

## Procedure

1. `config/units.csv`: `ScenePreBattle,c,0x2CDB80-0x2DB8E0,,,` between `tu_002BBF00` and
   `StateShop` (no rodata / data from C: the object emits none). `configure.py` (skeleton, 51
   `INCLUDE_ASM`).
2. `tools/dk.sh python3 tools/promote.py ScenePreBattle`: 51 functions, 33 C, 18 INCLUDE_ASM, the
   order equal to the skeleton's. `git mv staging/nonmatching/ScenePreBattle/*.c
   nonmatching/ScenePreBattle/`.
3. `mwcc_try.py src/ScenePreBattle.c --short --data`: 33/33, no data items. `ninja`: OK at once.
4. Header moves (one step, then the harness on all 11 touched units: all MATCH, `--data` clean),
   the parked files of the touched units re-run, `tools/verify.sh`.

## Conflicts settled (queue item)

| declaration | before | now |
|---|---|---|
| `func_00105730` | `u64 *` here, `void *` in im_manager.c / PartsSugo6.c | `u64 *func_00105730(void)` in types.h (every user assigns it to a `u64 *` or a `void *` slot: same code) |
| `func_00105890` | `(u64 *)` here, `(void *)` in im_manager.c | `void func_00105890(void *h)` in types.h (passing a `u64 *` needs no cast) |
| `func_001914B0` | `(void *, void *)` here, `(u8 *, ScPt *)` in sc_ctrl.c | `void func_001914B0(void *out, void *pos)` in types.h (owner tu_00191160 is asm; sc_ctrl's `ScPt` stays local) |
| `D_004E2FAC` | `int []` here and in types.h (batch 60) | local copy dropped |
| `D_004E2FC3` | `u8 [16]` here (batch 61 idiom: sized so the loop's pointer stores kill it), `u8 []` in sc_ctrl.c | `extern u8 D_004E2FC3[16];` in types.h; sc_ctrl.c (one store, `D_004E2FC3[0] = f != 0`) still matches |
| `func_002DA990` | `(int, u8, u8, int, int, PbTeam *)` here, `extern void func_002DA990(void);` in tu_002BBF00.c | unchanged: tu_002BBF00.c keeps its local `(void)` copy (its caller passes the registers through) |

## Other header moves (every unit still matched)

| declaration | was (local copies) | now |
|---|---|---|
| `int D_004E2FB0[]` | StateBattle.c | types.h |
| `int D_004E2FC4[]` | StateShop.c | types.h |
| `func_00105AE0(u64 *)` | PartsSugo6.c, SceneTitle.c | types.h |
| `u64 func_00104FF0(void *, int, int)` | PartsSugo6.c | types.h |
| `int func_00104B00` / `int func_00104E20(void *, int, int)`, `u64 func_00107000(int, int)` | SceneChapterTitle.c, cmnparts.c, PartsSugo6.c | types.h |
| `func_0030F810(7 ints)` | PartsSugo6.c | types.h |
| font.c draw state `D_0047C0A4` / `A8` / `AC` / `B0` / `B4` (`int []`), `D_0047C0C0` / `C4` (`f32 []`), `func_001475B0(void *, void *, int, int *, int *)`, `func_00146630`, `func_00146F10` | PartsSugo6.c, SceneTitle.c, MovieTelop.c (its `func_001475B0` had `int` for the two pointers; its calls pass `0, 0` = null pointers, same code) | new `include/font.h` (font.c is asm); PartsSugo6.c keeps `D_0047C0B8` (only user) |
| `func_001AF1F0` | SceneTitle.c `(CpObj *, int, int)`; the parked `nonmatching/cmnparts/func_001AF1F0.c` defines it `(CpObj *, u16 c, int sel)` | cmnparts.h with **`u16 c`** (the callee's entry has `andi v0, a1, 0xFFFF`; the callers pass u8 values, no mask either way; SceneTitle.c / ScenePreBattle.c still match, the parked file compiles again at its 81.2%) |
| `func_0031DD70(..., u8 h)` | ScenePreBattle only (BriefingCmnParts.c defines it) | BriefingCmnParts.h |

Left local on purpose: `func_001B4EF0` (each of Bullet.c / cmnparts.c / PartsSugo6.c /
SceneTitle.c / ScenePreBattle.c has its own interpolator struct of the same layout - one header
type is the backlog's header clean-up), `D_004E3078` (a word of cmnparts.c's work block), the
~60 prototypes whose owners are asm and that only this unit declares, the GS macros `PB_SY` /
`PB_X` / `PB_Y` (= SceneTitle.c's `ST_*`).

## Parked files re-run

- `nonmatching/ScenePreBattle/*.c` against src: 66.8%, 33.9%, 49.0%, 98.7%, 92.3%, 89.4% (as
  recorded). Header "Re-run" lines now name `src/ScenePreBattle.c` / `nonmatching/ScenePreBattle/`.
- `nonmatching/cmnparts/func_001AF1F0.c`: broke with the first (`int`) cmnparts.h prototype
  ("redeclared"), fixed by the `u16` prototype: 81.2% as recorded.
- `nonmatching/PartsSugo6/func_00298390.c` 95.2%, `func_0029B0B0.c` 66.7% (as recorded).
- **Pre-existing**: `nonmatching/saveload/func_003205E0.c` (standalone) does not compile
  (`Ent128` / `Big4E3090` redeclared, `func_00120C98` conflicting - types.h gained those in
  batches 23 / 37); not caused here, not fixed (it does not use anything moved in this batch
  except same-typed `func_0030F810`).

## For the next review

- The promotion was mechanical again (promote.py as it is). The conflicts named by the staging
  notes were all type-only: none changed code.
- `nonmatching/saveload/func_003205E0.c` has not compiled for a long time (see above) - the batch
  60 suggestion stands: `tools/verify.sh` could compile every parked file and report.

## Part 2: SceneTitle func_002A0180 (0x630)

| addr | size | runs | what made it match |
|---|---|---|---|
| 0x2A0180 | 0x630 | 2 | the batch 58 `ST_V3` / `st_fmax` carried over (moved above the function: it is the first user now); `t = (f32)D_005C1860.f5 / 15.0f` (the original folds f5 into `%lo(D_005C1865)`) with `StWork *const w` for f6 (`lbu 6(a3)`); `k = i;` then `(i + n - 1) % n` / `(i + 1) % n` by f6; the x / y / z differences written out in the test and in every arm (the original reloads them); `m` uninitialised on the third f6 path; run 2: `v = st_fmax(0.0f, v - 1.0f);` as its own statement before `out[1] = v * ST_V3(i)->y;` (in one expression the f170 select was hoisted above the max.s: 25 bad) |

Global (its only caller is the asm VU0 function func_002A1970, as for 0x2A07B0 / 0x2A0A40).
No data, no header change; `--data` 59/59, the 6 data items OK. Idioms in guide §6
"SceneTitle (batch 63)".

## What remains

- ScenePreBattle (18 asm): parked 0x2CF4C0, 0x2D1A40, 0x2D48F0, 0x2D6CB0, 0x2D9EA0, 0x2DAAA0
  (do not retry without a new idea); never attempted 0x2CEF70 (0x550), 0x2D6610 (0x560), 0x2D7320
  / 0x2D78C0 (0x5A0 / 0x5C0, VU0 siblings), 0x2D9010 (0x650), 0x2D0070 (0x900), 0x2D0970 (0xA70),
  0x2D2CF0 (0xB60), 0x2D5580 (0xBF0, VU0), 0x2D3850 (0x10A0, VU0), 0x2D7E80 (0x1190), 0x2CDBF0
  (0x1290). Suggested next group (batch 62's list): 0x2D6610, 0x2CEF70, 0x2D9010, then the VU0
  pair 0x2D7320 / 0x2D78C0 - now real-build work (the unit is in src/).
- SceneTitle (12 asm): the VU0 group 0x29DE40, 0x29E680, 0x29ECB0, 0x29F470, 0x2A11B0, 0x2A1970,
  0x2A7270 (backlog); parked LZ family + 0x2A9360.
