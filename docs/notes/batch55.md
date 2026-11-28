# Batch 55: PartsSugo6.c promoted into the build; ModelSugo6 func_002E9140 applied

Scope: (A) make the harness-verified `staging/PartsSugo6.c` (65 / 87 functions, batches 45, 47,
51, 53 and the select study) a real C unit; (B) apply the select study's fix file for
ModelSugo6 func_002E9140. No new decompiling. Scratch: `scratch_batch55/` (git-ignored).

**Result.** `ninja`: OK line (sha1 fbf675a6...). `progress.py`: 13.278% (294,128 / 2,215,120
bytes; 1,152 / 4,974 functions; 54 C units), up from 11.779% (260,912 bytes, 1,086 functions,
53 units): +65 functions / 32,688 bytes (PartsSugo6) and +1 / 528 bytes (0x2E9140). All 54
`src/*.c` pass `mwcc_try.py --data` (`scratch_batch55/check_all.sh`, 0 failing).
`staging/PartsSugo6.c`, `staging/fixes/ModelSugo6__func_002E9140.c` and
`nonmatching/ModelSugo6/func_002E9140.c` are deleted.

## Job A: the promotion

1. `config/units.csv`: `PartsSugo6,c,0x28CD50-0x29D080,0x38D290-0x38D2C8,0x36CB10-0x36CB20,0x39C148-0x39C175`
   (after tu_0027C110). All three data ranges went in BEFORE configure. Every item in them is
   used only by C functions of the unit (`refs.py`): "PartsSugo6.c" (4 users), "%5d"
   (0x294590), "%02d" (0x2948C0), jtbl_0038D2B0 (0x296C30), the five 8-byte .sdata templates
   (0x2948C0), the 5-byte template 0x39C170 (0x296F50), the .data template 0x36CB10 (0x2948C0).
   The neighbours stay asm data: "%4d" 0x38D2C8 (0x297CC0 asm + 0x2981D0 C, extern), .sdata
   0x39C140 (0x2916A0 / 0x2962F0) and 0x39C178.. (0x29B0B0 / 0x29B250), .data 0x36CAF0
   (tu_0027C110) and 0x36CB20 (0x29B250). The gap chunk after the .sdata range starts at
   0x39C175 with `.align 0` and carries the 3 padding bytes itself.
2. configure -> skeleton with 87 `INCLUDE_ASM` lines (saved as `scratch_batch55/skeleton.c`).
3. `scratch_batch55/promote.py` (batch 46's script; the placeholders here read
   `/* func_X: asm */` and `/* func_X: asm. PARKED ...*/` + `#if 0` block): 87 functions,
   65 tagged, 22 `INCLUDE_ASM`, order identical to the skeleton. Harness 65/65, --data 11 OK.
4. **`ninja` OK at the first try with all data owned by C** (rodata, data and sdata ranges):
   1,151 functions, 13.254%. The "%5d" ordering problem of batches 51 / 53 is gone because
   0x294590 matched (select study).
5. Header switches, one harness run each, then a full build (below).
6. Parked blocks -> `nonmatching/PartsSugo6/func_{00298390,0029A6F0,0029B0B0,0029C020}.c`
   (`scratch_batch55/mk_nonmatching.py`; helpers above the `//@` tag: 0x29B0B0's `PsBox` /
   `ps_clr`, 0x29C020's `SG_SQ` / `ps_sqpos`). Scores re-measured in the real unit, unchanged:
   95.2%, 34.6%, 66.7%, 72.2%.
7. Top comment rewritten; `staging/PartsSugo6.c` deleted (copy in `scratch_batch55/`).

### Prototype conflicts and how they were resolved

| declaration | staging | now | effect |
|---|---|---|---|
| CpEnt / CpBuf / CP_IMG | local copies | `include/cmnparts.h` | identical; dropped |
| func_001B1890 8th | `u8 a` | header `int a` | wrapper func_0028CD90 `u8 a` -> `int a` (with `u8 a` 7 bad: `andi` at entry + a different register set-up); then func_00291B50 fell to 2 bad (`andi a2, s1, 0xFF` before both calls of 0x28CD90): its `a` is `int` now - the original has no `andi` at entry, its only caller 0x2916A0 is asm. MATCH |
| func_001B0E20 12th | `int a` | header `u8 *col` | func_0028CF00 passes its `u8 *a` directly (the `(int)` cast dropped). Same code |
| func_001B15B0 4th | `int a` | header `u8 *col` | func_0028D090's `a` is `u8 *a` now (only caller 0x29B250, asm). Same code |
| func_001B1460 / 18F0 / 1970 | local | header | identical |
| func_002A7550 3rd | `u8 a` (local) | `int a`, **moved to `include/SceneTitle.h`** (SceneTitle.c defines it and dropped its forward declaration) | callers 0x291B50 (now `int a`) and 0x29A060 (passes a `u8` local) MATCH |
| SgBits / SgPl / SgGame, `extern u8 D_005BE140[]`, SG_GAME | PartsSugo6 + ModelSugo6 local | **new `include/sugoroku.h`** (PartsSugo6's superset: ModelSugo6's SgPl lacked fE / fF / f11 / f15 and wrote f24 as an anonymous bitfield struct; SgGame gains `ord[4]` at 0x313A) | both units unchanged, MATCH |
| `D_005C127A` | PartsSugo6 `SgTurn` struct | kept unit-local | ModelSugo6 keeps `u8 D_005C127A[] / D_005C127E[] / D_005C127F[]` (its matches rely on the incomplete-array form) |
| `D_005C5C30` | PartsSugo6 `PsSgBlk` view | kept unit-local | ModelSugo6's `SgBlk` has the real object types; unify when `include/ModelSugo6.h` is made |

No prototype had to stay local because of a codegen loss.

### Other changes

- `configure.py` `check_c_units`: a `//@ func_X` tag now counts as a definition. The check
  printed false WARNINGs for macro-made definitions (PartsSugo6's six `PS_FRAME` functions,
  SceneTitle's three `ST_FLAG_ADD`) and MotionManager's static K&R func_0017A530; configure now
  prints none.
- `docs/decomp_guide.md`: headers table (sugoroku.h new; cmnparts.h and SceneTitle.h rows), §2
  step 3 (deleting the staging file), the ModelSugo6 0x2E9140 idiom line.

### Not done (left as it was)

- **tu_0028CC60 not merged.** Its two asm functions (0x28CC60 0x40, 0x28CCA0 0xB0) read
  PsWork.img and are called only by this unit (0x2948C0, 0x2962F0), so it is very probably the
  start of PartsSugo6.c. A merge (text 0x28CC60-0x29D080) works in configure.py, but
  `functions.csv` still names their unit tu_0028CC60 (funcasm `--unit`, progress per unit), so
  it is not free; do it when one of the two is decompiled.
- Declarations PartsSugo6.c still has locally that other C files also declare (header
  candidates): func_00107000 (SceneChapterTitle.c, cmnparts.c), func_001475B0 / func_00146630 /
  D_0047C0C0 / D_0047C0B4 (MovieTelop.c; **func_001475B0 has int parameters there**),
  D_003690F0 / func_001AD6D0 / func_0030C0C0 (StateConfig.c), func_0017A1F0 (effect.c,
  RelayCamera.c), func_00179EC0 (RelayCamera.c, `Camera *`), func_00105730 / func_001057D0 /
  func_00107080 / func_00144020 / func_00144060 (im_manager.c; the last two also SceneTitle.c),
  func_001B4EF0 (SceneTitle.c, cmnparts.c; defined in Bullet.c), D_0038C9F0 (ModelSugo6.c),
  `PsLerp` = Bullet.c's BulletLerp, `ps_rand` = tu_00151020's `rand_sp`. effect.c's
  `extern u8 D_005BE140[]` could include sugoroku.h.

## Job B: ModelSugo6 func_002E9140

The fix file's `typedef enum { SG_SQ_LARGE = 0x39, SG_SQ_SMALL = 0x50 } SgSqCount;` and
`static inline int sg_sq_count(void)` are placed above the `//@` tag, the function replaces the
`INCLUDE_ASM` line. Harness 52/52 MATCH, --data OK; build OK. The parked file and the fix file
are deleted; ModelSugo6's top comment updated (parked now 0x2E64B0, 0x2E7080).

## What remains in PartsSugo6 (22 functions, 33,664 bytes)

- Parked, with a `nonmatching/PartsSugo6/` file (4, 3,088 bytes): 0x298390 (0x200, 95.2%),
  0x29A6F0 (0x140, 34.6%), 0x29B0B0 (0x1A0, 66.7%; when it matches, widen the .sdata range to
  its templates 0x39C178 / 0x39C180), 0x29C020 (0x730, 72.2%).
- Never attempted (18, 30,576 bytes, all >= 0x400): 0x290F20 (0x410), 0x2916A0 (0x4B0, VU0),
  0x291D20 (0x5B0), 0x2922D0 (0x4B0), 0x2933F0 (0x6C0, VU0), 0x293B70 (0xA20, VU0), 0x2952B0
  (0x9F0), 0x295CA0 (0x5F0), 0x2962F0 (0x940), 0x2970C0 (0x750), 0x297CC0 (0x510), 0x298590
  (0x690), 0x299220 (0x430, VU0), 0x299650 (0x5A0, VU0), 0x299BF0 (0x470), 0x29A830 (0x880),
  0x29B250 (0x7C0), 0x29C7A0 (0x8E0).
- Data to take over as these become C: .sdata 0x39C120..0x39C140 (0x299220, 0x2916A0 /
  0x2962F0), 0x39C178 / 180 (0x29B0B0), 0x39C188 (0x29B250); .data 0x36CB20.. (0x29B250);
  "%4d" 0x38D2C8 (once 0x297CC0 is C).

## Lessons for future promotions

- Put every data range (rodata, data, sdata) in before the first configure when each item in
  it has only C users; the build then matches at once - the harness's `data OK` plus
  `refs.py` on each item and its neighbours was enough to predict the spacing here.
- A header switch that widens a callee parameter (u8 -> int) moves the mask to the next caller
  up: fix the wrapper's parameter, then re-check every caller of the wrapper (0x291B50).
