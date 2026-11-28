# Batch 67: parked-file check, variant tool, header clean-up, ScenePreBattle group (real build)

**Summary.** All four parts done, in two commits (parts 1-3: e57c881; part 4: the second).
- **Part 4: ScenePreBattle +3 functions, 4,352 bytes, all MATCH** (0x2D6610 0x560, 0x2CEF70
  0x550, 0x2D9010 0x650): 36 of 51 functions C, nothing parked. 9 compile runs in all (variant
  files from `tools/gen_variants.py` templates, 8-120 versions per run; plus a few one-version
  `--diff` views).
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
  functions of asm-only units (36).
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

## 4. ScenePreBattle: 0x2D6610, 0x2CEF70, 0x2D9010 (all MATCH)

| addr | size | runs | what made it match |
|---|---|---|---|
| 0x2D6610 | 0x560 | 4 | the func_002DAF80 pattern (item copy, `m = c % 4` with `(u8)m`, PB_COL / PB_CELL, `PbMine *q`, `u8 *e = D_00378680 + n * 12` byte-pointer locals); p5 is a `PbSel *` passed as int: `PbSel *s = (PbSel *)p5;` at the top, `s->id[s->sel[p]]`; the last 7-9 bad were the template copy's `lui` registers, fixed by the declaration order (a `//%%perm` run over five declaration groups: 24 of 120 matched; used `s, it, t, ch, c/m/i`) |
| 0x2CEF70 | 0x550 | 4 | (run 1: 17%, 213 of 337 insns - the shift loop rolled) `for (n = t->f0[kind]; n > j; n--)` with the init in the `for` gives MWCC's 8x unrolled copy loop with its overflow-check block (52%); `&D_004E5BE0.grp[(u32)i]` stops the group pointer IV (87%); then in one run: `int j;` declared before `int n = t->f0[kind];` (s2 / s3), `kk != key && kk > key` (`sltu at`), the value as `v = g->u->f79 == 0 ? 0x15E : 0x28A;` inside the if/else (the original re-reads g->u after the stores), `PGS->f4508[(u32)i]` in the last loop, the flag word read `*(volatile u32 *)D_004E2F70` (reloaded in the loop with the lui hoisted) |
| 0x2D9010 | 0x650 | 1 | 32 versions of 5 parts, 4 matched: `u8 lv`, `D_004E18C5[0] <= 1`, `idx >= 0x239 && idx < 0x23C` (u32 idx = `u->info - (PbUInfo *)D_004C7850[0]`), `MIN(PB_MAX1(k), 8)`; the sprite = PB_CELLSPR's packet with x + 0xC6 / 0xD6 and `y + 0x53 + n * 0x14` / `+ 0x63` (n counts the shown entries: three strength-reduced IVs); the m of the bar as an if / else-if chain (an inline with returns matches too) |

All three global (outside callers: StatePreBattle / tu_0023C8C0 for 0x2CEF70, the C func_002D9B60 /
func_002DA990 for the others). No data from C (`--data` 36/36, no items), no rodata range.

New in `src/ScenePreBattle.c` (types are unit-local views; every other function still matched
after each change):
- `PbTeam` now spelled out: `f0[3]` / `fC[3]` counts, `f18[3][30]`, `f180[3][30]`, `f2E8[3][30]`
  (units of flag 0x400000), `f450` / `f454`, `f460` (count), `f461[3]` (was pad + `f461[4]`; same
  size 0x464).
- `PbUnit.f4` (0x04, `u8 *`: a 32-byte record from `D_004C7950[0]` on - the sort key).
- `PbUInfo` grown to 0x2C (= sc_ubase.h UBaseRec): `f10` (s16), `f1D`, `f22[3]` ids, `f25[3]` levels.
- `PbChara.fC5[0x27]` (0xC5..0xEB, a byte per id; was padding), `PbGs.f4508[3]` (0x4508, per unit
  kind; sc_ctrl.c's GsX has the same field).
- `PbGrpU` (a D_004E5BE0.grp entry: `u` at 0, `f4C`), `PbI2x3`, macro `PB_MAX1`.
- Externs: `D_0036D528`, `D_0036D580`, `D_0036D590` (.data templates of this unit's .data row,
  kept extern), `char *D_0037FAE0[]` (another unit's .rodata string table; StateShop asm uses it
  too), `u8 *D_004C7950[4]` (.bss of tu_001BF8E0, asm; sized so the loop's pointer stores kill
  it - the original reloads it in the outer loop).
- Prototypes (owners asm, widths from the callees): `u16 func_0019D340(int)` / `u16
  func_0019D310(int)` (tu_0019D310: `lhu` of a UBaseRec field), `func_00315300(int, int, int, int,
  int, int, u8 id)` (tu_00315070: `andi t2, 0xFF` at its use), `func_0031B090(..., int id, u8 lv)`
  (tu_00315390: `lw 0xB0(sp)` / `lbu 0xB8(sp)`), `func_001ADF40(int x, int y, int z, int c, int w,
  int v, int k, f32 s)` (tu_001AD7E0). Not in a header: only this unit declares them.
- Guide §6 "ScenePreBattle (batch 67)": 8 idioms (declaration order and a template copy's
  registers, the volatile flag word, the unrolled shift loop's init, `(u32)i` for a group address,
  `kk > key` / `<= 1` spellings, the double-evaluated clamp, the record index, stack spills).

## What remains in ScenePreBattle (15 asm)

- Parked (unchanged, scores re-checked with `tools/check_parked.sh`): 0x2CF4C0 66.8%, 0x2D1A40
  33.9%, 0x2D48F0 49.0% (batch 68's class), 0x2D6CB0 98.7%, 0x2D9EA0 92.3%, 0x2DAAA0 89.4%.
- Never attempted: 0x2D7320 (0x5A0, VU0) / 0x2D78C0 (0x5C0, VU0) - the sibling pair, next;
  0x2D0070 (0x900), 0x2D0970 (0xA70), 0x2D2CF0 (0xB60), 0x2D5580 (0xBF0, VU0), 0x2D3850 (0x10A0,
  VU0), 0x2D7E80 (0x1190), 0x2CDBF0 (0x1290).

## For the next review (part 4)

- The variant tool paid off at once: 0x2D6610's residual was a pure declaration-order problem
  (the natural order 9 bad, one perm run found the match) and 0x2CEF70 / 0x2D9010 went from draft
  to MATCH in 4 / 1 runs with 12-64 versions per run. Worth making "write a template, not one
  draft" the default for every large function in the agent brief.
- The `*(volatile u32 *)D_004E2F70` read is the second unit-local work-around for types.h's
  incomplete `D_004E2F70[]` (sc_ctrl 0x18AAF0 is parked on the same reload). A `GameState`
  member at 0x44C0 would be the reread study's way; not tried (it means growing types.h's
  GameState past 0x43D0).

## Two more small tools (second commit)

- `tools/harness_all.py [files...]`: `mwcc_try.py --data` on all 58 units in parallel, ~5 s (one
  line per unclean unit, `units N, bad M`) - used between the header moves instead of a full
  `tools/verify.sh` (which then ran once per group).
- `tools/local_protos.py src/<Unit>.c`: a unit's local prototypes of other units' functions with
  owner / C or asm / defined-in-C / headers / other src copies - the worklist of part 3 (for the
  backlog's next header clean-up: e.g. `func_001B4EF0` is declared in five C files with five
  interpolator types, the batch 63 notes' known case).
Usage lines in both scripts and guide §2 step 4.
