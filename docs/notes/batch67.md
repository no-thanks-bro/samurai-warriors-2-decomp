# Batch 67: parked-file check, variant tool, header clean-up, ScenePreBattle group (real build)

**Summary (first commit: parts 1-3; part 4 follows in a second commit of this batch).**
- New `tools/check_parked.sh` (+ `tools/check_parked.py`): every parked attempt compiled and
  scored in ~7 s. It found 6 broken files; 5 repaired by declaration fixes, 1 left (batch 68's).
- New `tools/gen_variants.py`: base function + spellings per part (+ permutation parts) -> one
  `--variants` file. Re-matched SceneMugenSel 0x3256E0 from a template as its test.
- Header clean-up: StateBattle.c's 56 local prototypes of functions of other C units moved to the
  owners' headers (5 new headers); the camera-pointer conflict closed with an incomplete `MmCam`
  in MotionManager.h plus casts. Every unit still matches (`tools/verify.sh` PASS after each of
  the two groups of moves); no code changed.
- No functions added in parts 1-3 (progress 16.724%, 1307 functions, 58 C units).

## 1. tools/check_parked.sh

`tools/check_parked.sh [paths...]` -> `tools/dk.sh python3 tools/check_parked.py` (one container,
files compiled in parallel). The mode comes from the file's form, not from its re-run line (the
lines are not uniform: some name `staging/...` paths from before a promotion, some
`scratch_x/v.c`, two have none):

| form | how it is compiled | files |
|---|---|---|
| `//==` lines | `mwcc_try.py src/<Unit>.c --variants FILE -f <name>`, best version | 29 |
| `#include "common.h"`, no `//==` | `mwcc_try.py FILE`, the score of the named function | 39 |
| neither (bare function + prototypes) | one-version variants file against `src/<Unit>.c` | 10 (sc_ctrl 7, effect 3) |

Output line: `OK <score> <file> [mode] header <first "best N%" / "N%" of the file>` or `BROKEN
<file> [mode] <first error>`. Usage in the script, guide §2 step 4. Not in `tools/verify.sh`.

### What it found (first run: 72 OK, 6 BROKEN)

| file | cause | repair | score after |
|---|---|---|---|
| `nonmatching/saveload/func_003205E0.c` (known) | local copies of `Ent128` / `Big4E3090` / `D_004E3090` / `E3090` (types.h since batch 23) and `func_00120C98(u8 *, char *)` (types.h `(void *, const void *)`, batch 37) | dropped the copies | 84.7% (as recorded) |
| `nonmatching/SceneLoading/func_00354B20.c` | `u64 func_00105C70(u64, int)` / `void func_00105D10(u64, int)` vs types.h `u64 *` / `(u64 *, int)`; the function does not call them | dropped the two lines | 94.1% (as recorded) |
| `nonmatching/DistantView/func_0023B120.c` | `extern f32 D_0039C648;` vs types.h `f32 D_0039C648[2]` | dropped; the one read became `D_0039C648[0]` (same gp-relative load) | 42.6% (as recorded) |
| `nonmatching/sc_ctrl/func_0018B130.c` | defined with `int a3`, src/sc_ctrl.c declares `u8 *s` | parameter type `u8 *a3` | 93.5% (as recorded) |
| `nonmatching/MovieTelop/func_001F0E30.c` | a header comment left open in batch 42 (two lines lost) - the whole function was commented out ("missing from the object") | the two lines restored from batch 7's version (git history) | 96.2% (as batch 42 recorded) |
| `nonmatching/cmnparts/func_001B0B10.c` | body reads `D_00361E70[0]`; `D_00361E70` is the `CpFont` struct since batch 52 (`.tex`) | **not repaired**: it is a body change and batch 68 studies this file (queue: declarations only) | - |

Second run: 77 OK (MATCH 2), 1 BROKEN. The two `OK MATCH` are Stage 0x195130 / 0x1954B0: they
match only with the static C callee func_00194F50 in the same file (their headers say so) - not
promotable.

Scores that differ from the file's header comment (not investigated; most headers list an older
or a different number first): ObjAction 0x2BB4A0 96.7 (header 91.2 first), RelayCamera 0x343800
92.1 (96.6), SceneTitle 0x2A9360 33.3 (92.9 - its re-run needs the LZ family static C first), SeManager
0x245190 77.2 (75.9) / 0x245560 88.7 (87.7), sc_ctrl 0x18AAF0 8.2 (14) / 0x18ADD0 15.4 (36.4),
tu_00332E20 0x335220 94.0 (91.7), MovieTelop 0x1F0E30 96.2 (90.6 = the batch 7 number in the
older comment), im_manager 0x223EB0 90.4 (no number in the header).

## 2. tools/gen_variants.py

The generic form of batch 64's `scratch_mugensel/gen_*.py` (they hard-coded the dictionaries in
Python). Template = one C file: text before the first `//%%` line is the shared head; `//%% BASE`
= the function with `@{NAME}` placeholders; `//%% NAME key` = one spelling (first key = default);
`//%%perm NAME` = items (one per line, or blocks split by `//--`) whose orders are the keys
(`0123`, `'*'` = all). Selections `NAME=k1,k2` / `NAME='*'`; every combination is written,
version names join the keys. Multi-line values are re-indented to the placeholder's column;
values may contain other placeholders. `--list`; `--max 200`.

Test: `scratch_b67/t3256e0.c` (SceneMugenSel 0x3256E0 with parts P / O / G and a perm part over
four stores), `P='*' O='*' G=g0,g4 R1=0123,1023` -> 16 versions; the two natural ones MATCH, the
others 83-97% (as expected). Error paths checked (unknown key, over --max, `//--` blocks).

## 3. Header clean-up

All of StateBattle.c's local prototypes of functions owned by C units went to the owners' headers;
each new header is also included by its owner, so the definition is checked against it. Two groups,
`tools/verify.sh` PASS after each (harness on all 58 units, the staging file SceneStageSel.c and
`tools/check_parked.sh` also re-run after each: nothing new broke).

- **Group A (existing headers, 35 prototypes):** Field.h (3, one asm), Stage.h (6, one asm),
  ModelManager.h (1), effect.h (4, one asm), StgTexture.h (1), ev_config.h (1), SeManager.h (3),
  SceneTitle.h (2), RelayCamera.h (4), tu_00161620.h (1, asm), MotionManager.h (6 + the 3 camera
  functions). StateBattle.c now also includes Field.h, ModelManager.h, RelayCamera.h,
  tu_00161620.h (no conflicts).
- **Group B (new headers, 21 prototypes):** `sc_ctrl.h` (7), `StateDemo.h` (3), `DistantView.h`
  (5, three asm), `PartsSugo6.h` (3), `ModelSugo6.h` (3; ModelSugo6.c's own forward declaration of
  func_002E9140 dropped).
- Beyond the 43 of the batch 60 list: the 10 functions that are still `INCLUDE_ASM` inside a C unit
  (MotionManager 0x1769A0 / 0x177CB0 / 0x178440, Field 0x18C9A0, Stage 0x194420, effect 0x1CDD10,
  DistantView 0x23ADC0 / 0x23B120 / 0x23B820, tu_00161620 0x161FA0) moved too (MotionManager.h
  already held asm prototypes of its unit, e.g. func_00178CC0). Left in StateBattle.c: only
  functions of asm-only units (~40).
- **Camera conflict:** MotionManager.h has `typedef struct MmCam MmCam;` (incomplete) and the
  three prototypes on `MmCam *`; MotionManager.c's `typedef struct {...} MmCam;` became `struct
  MmCam {...};`. Casts at the users (same code, every unit matched): RelayCamera.c `(MmCam
  *)&D_005F31A0` / `(MmCam *)D_005F33E0.cam` (its two `Camera *` externs dropped), PartsSugo6.c
  `(MmCam *)s` (PsSub; it now includes MotionManager.h), effect.c `(MmCam *)D_00524CE0` (u8[];
  includes MotionManager.h; the `void *` D_0039C530 needs no cast), StateBattle.c `(MmCam
  *)&D_004C4130[k]` (Rec240). The full layout was not moved: it needs MotionManager's MmMat / Vec,
  and nobody else reads the fields.
- Parked standalone RelayCamera files (0x343710 / 0x343800) keep their own `Camera *` externs:
  they include only common.h, so no conflict.
- Guide: headers table (new row + MotionManager.h row).

## For the next review

- `nonmatching/cmnparts/func_001B0B10.c` is the one broken parked file: `t = D_00361E70[0];` ->
  `t = D_00361E70.tex;` (CpFont since batch 52). Left for batch 68 / the batch that applies its
  result.
- The header-score mismatches above could be cleaned by re-writing each parked file's first
  score line from `tools/check_parked.sh` - cheap, but not asked.
