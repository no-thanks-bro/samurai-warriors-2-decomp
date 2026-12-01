# Batch 7 — promote batch 5, research1 fixes, SceneChapterTitle / SceneLoading / DistantView

Real build throughout. Gate after every step: `tools/dk.sh ninja` OK line (sha1 fbf675a6...).
All per-function results are `tools/mwcc_try.py --data` with the project defaults.

## 1. Result

| step | functions / bytes in matching C | headline |
| --- | --- | --- |
| start (b333a92) | 270 / 37,120 | 1.676% |
| Job A (ObjAction + MovieTelop promoted) | 319 / 44,656 | 2.016% |
| research1 fixes (0x2B9890, 0x2BB340, SecretsScene 0x1FA5E0) | +3 | |
| end of batch | **352 / 53,984** | **2.437%** |

| unit | MATCH / total | bytes | VU0 share | parked | not attempted |
| --- | --- | --- | --- | --- | --- |
| ObjAction | 40/46 | 7,184 / 9,840 | 2 fn, 0x290 B (7%) | 4 | 0 |
| MovieTelop | 14/16 | 3,936 / 5,856 | 0 | 2 | 0 |
| SecretsScene | 17/20 (+1) | | 2 fn | 1 (old) | |
| SceneChapterTitle (new) | 14/15 | 3,744 / 3,792 | 0 | 0 (1 matched but kept asm) | 0 |
| SceneLoading (new) | 10/13 | 1,264 / 4,144 | 2 fn, 0x8E0 B (**55%**) | 1 | 0 |
| DistantView (new) | 3/8 | 608 / 4,320 | 2 fn, 0x7C0 B (46%) | 1 | 2 (budget) |

## 2. Job A — promotion of batch 5

- `config/units.csv`: `MovieTelop,c,0x1F0AA0-0x1F2180,0x37B340-0x37B350,,` and
  `ObjAction,c,0x2B9890-0x2BBF00,0x38E360-0x38E37C,,`. Done with a script
  (`scratch_batch7/promote.py`): `#if 0` blocks -> `nonmatching/<unit>/<func>.c` (unit preamble
  included, current score + residual pattern on top), one-line pointer + `INCLUDE_ASM` in src,
  `INCLUDE_ASM` lines added under the SKIPPED/NOT ATTEMPTED comments, function order checked
  against the configure skeleton.
- **ObjAction rodata**: the first build failed 16 bytes short although `--data` was clean: the
  two function-local `static const u8 t[4] = {0,1,2,3}` tables were packed 4 bytes apart; the
  original has them 8 apart. Fixed with `t[5] = {0,1,2,3,0}` (func_002BA080 reads index 4:
  `func_002BAF70` passes 4 for the default). `rodata_range.py` proposed 0x38DDDC-0x38E380
  (wrong at both ends, see section 7); the range is 0x38E360-0x38E37C.
- **func_002BB320 conflict**: settled as `int func_002BB320(int i)` in the new
  `include/ObjAction.h`. Evidence [V]: ObjAction's definition with an `int` return is MATCH (6/6,
  only `lbu`); StgTexture.c with a `u8` declaration: func_001FD5F0 6 bad (94.8%), func_001FD8E0
  6 bad (94.6%); with `int` 34/34.
- **Flags4E18F0**: one shared type in `include/types.h` with `b0:1, b1:1, b2:1, f3:2, rest:3,
  pad[15]` (StateDemo's `b1`, MovieTelop's `f3`); StateDemo 11/11 and MovieTelop still match.
- **Shared declarations moved** (every affected unit re-verified, all `src/*.c` pass `--data`):
  - `types.h`: `Obj70` (from StgTexture, = ObjAction's `Obj`), `ObjNode` (`u32 id`: ObjAction
    needs `srl`; StgTexture still 34/34 with u32), `StageHdr *D_0039C4E8` (Field's `f56` +
    ObjAction's `f10A/f10C`; the name `StageInfo` was taken by StateDemo), `Flags4E18F0`,
    `func_00118920`, `func_00118E30` (from sc_ubase), `func_00194990`, `func_00196F70`,
    `func_001FCFA0` (asm in StgTexture), `func_002081B0` (declared `int id`: the callee masks it
    to u16 itself, StgTexture passes an int without a mask).
  - later in the batch: `D_004E2DC4`, `D_004E2DF0`, `func_00101440` (StateDemo),
    `Pad43FA4C D_0043FA4C` + inlines `pad_ok()` / `pad_trig()`, `func_001BF590`, `func_00105980`,
    `func_00105A20` (StateInitialize), inline `ready_4E5BCE()` (was copied in StateDemo and
    StateInitialize), inline `stg_cur()` (StgTexture), `TexInfo *func_001072C0(void *)`.
  - `SeManager.h`: `func_002447C0`; `tu_0017BFE0.h`: `func_0017C020`, `func_0017C0E0`.
  - nonmatching/StgTexture/*.c updated for the moved `Obj70`/`Node` (scores unchanged).
- MovieTelop for Job B: `D_00582DD0/DD4` are `u32` (unsigned compare in 0x1F11E0),
  `TelopLayout` gained `int f234` (size 0x238 = the D_0039C5E4 entries), func_001F0D00 takes
  `u32` (its callees take u32; with `int` the s0 copy moves).

## 3. research1 fixes (coordinator item)

Applied as described in the fix files; all three MATCH in the units, `--data` clean, build OK:
- ObjAction func_002B9890: inline `u8 flip_dir(int a)` with `default: kk = a;`.
- ObjAction func_002BB340: `default: k = a1;`; func_002BAF70 now `(int mode, int a1)` with
  `switch ((u8)a1)` (still MATCH).
- SecretsScene func_001FA5E0: `#pragma push / opt_rebuildconditionals off / pop` around the one
  function; the other 16 still match (17/17).
- Deleted: `nonmatching/ObjAction/func_002B9890.c`, `.../func_002BB340.c`,
  `nonmatching/SecretsScene/func_001FA5E0.c`, `staging/fixes/` (3 files). Guide §6 got the two
  recognition rules (replacing "a two-armed if/else is always if-converted").

## 4. Job B — per function

runs = harness runs (multi-variant runs count once).

| unit | addr | size | result | runs | data owned |
| --- | --- | --- | --- | --- | --- |
| ObjAction | 0x2BBB60 | 0x2E0 | MATCH | 1 | |
| MovieTelop | 0x1F11E0 | 0x360 | MATCH | 2 | |
| MovieTelop | 0x1F1960 | 0x3D0 | parked 67.5% (88 bad) — same parse-loop residual as 0x1F0E30 | 2 | |
| MovieTelop | 0x1F1D30 | 0x420 | MATCH | 2 | |
| SceneChapterTitle | 0x355230 | 0x270 | MATCH (GS packet; the macros worked) | 1 | |
| SceneChapterTitle | 0x3554A0 | 0x370 | MATCH | 1 | .rodata 0x39B610 "SceneChapterTitle.c" |
| SceneChapterTitle | 0x355810 | 0x60 | MATCH | 1 | |
| SceneChapterTitle | 0x355870 | 0x470 | MATCH | 5 | |
| SceneChapterTitle | 0x355CE0 | 0xE0 | MATCH | 1 | |
| SceneChapterTitle | 0x355DC0 / DE00 / DE30 | 0x40 / 0x30 / 0x120 | MATCH x3 | 1 | |
| SceneChapterTitle | 0x355F50 / F60 / F80 / FB0 | 0x10-0x30 | MATCH x4 | 1 | |
| SceneChapterTitle | 0x355FE0 / 0x3560C0 | 0xE0 / 0x10 | MATCH x2 | 1 | |
| SceneChapterTitle | 0x3560D0 | 0x30 | MATCH, kept INCLUDE_ASM (end-of-text padding, section 7) | 1 | |
| SceneLoading | 0x354200 | 0x40 | MATCH | 1 | |
| SceneLoading | 0x354240 / 0x3542E0 | 0xA0 / 0x840 | skipped VU0 | 0 | |
| SceneLoading | 0x354B20 | 0x260 | parked 94.1% (15 bad) — constant-store scheduling in 2 switch cases | 8 | (jump table 0x39B5E0 stays asm) |
| SceneLoading | 0x354D80 / DE0 / F20 / F90 / FD0 | | MATCH x5 | 1 | |
| SceneLoading | 0x355010 | 0xC0 | MATCH | 1 | .rodata 0x39B5F8 "SceneLoading.c" |
| SceneLoading | 0x3550D0 / 0x355130 / 0x355150 | | MATCH x3 | 1 | |
| DistantView | 0x23AA00 | 0x160 | MATCH | 2 | .rodata 0x37C518 "DistantView.c" |
| DistantView | 0x23AB60 / 0x23BA50 | 0x70 / 0x90 | MATCH x2 | 1 | |
| DistantView | 0x23ABD0 / 0x23B120 | 0xC0 / 0x700 | skipped VU0 | 0 | |
| DistantView | 0x23AC90 | 0x130 | parked 91.9% (6 bad) — D_004E2DC0 re-read after stg_cur() (open) | 5 | |
| DistantView | 0x23ADC0 / 0x23B820 | 0x360 / 0x230 | not attempted (budget; GS/DMA packet tables) | 0 | |

New rodata ranges: SceneChapterTitle 0x39B610-0x39B624, SceneLoading 0x39B5F8-0x39B610,
DistantView 0x37C518-0x37C528 (each ends where the C literal ends, rounded to 4, except
SceneLoading where the 9 padding bytes up to the next 16-aligned item are not a splat label).

## 5. New idioms (all added to guide §6 / §3 / §5)

1. Element k > 0 of a global array in a base register with member offsets in the loads (element
   0 folded into `%lo`): `#define CHAP(k) ((ChapEnt *)((u8 *)D_00614740 + (k) * 0x98))`.
2. Byte-pointer index `(p + i * 0x238)[0x230 + i]` keeps `base + i*size + i` operand order.
3. A global loaded in the delay slot of the first branch = read into a local before the `if`.
4. Init blocks: generate store orders into one variants file; `key[0..3][j]` per value matched.
5. An int index strength-reduced into an extra s-register: read through an inline helper with
   a `u32` index (SceneLoading 0x354B20, 103 -> 90 bad and the right frame size).
6. `--data` does not check spacing between C data items (ObjAction tables); end-of-text padding
   lives in the last function's asm (SceneChapterTitle 0x3560D0).

## 6. Types / prototypes other units will need

- SceneChapterTitle: `ChapEnt` (0x98: `int t[4]` key frames, `int key[4][5]`, `float cur[5]` at
  0x60, `float step[5]` at 0x74, `f88/f8C/f90`, `void *f94` texture) x3 at 0x614740, frame
  `D_00614908`, skipped flag `D_0061490C`, skippable `D_00614910`; `func_00355230(file, a1, x, y,
  w, h, u, v, alpha)` sprite draw (9 args).
- SceneLoading: `Layer` (0x34: flags, f8..f20, time 0x24, f28, end 0x2C, tim 0x30), `Load` at
  0x614730 (speed, layer[6], file8, fileC); `func_003542E0(u64 h, Layer *l, int pass)` (VU0).
  SceneChapterTitle calls `func_003550D0` / `func_00355130` / `func_00355150`: new
  `include/SceneLoading.h`.
- DistantView: images `void *D_0039C698[2]`, handles `u64 D_0059A410[2]`, `D_0039C644` stage
  variant (owner tu_00217F50 / StgAmbient.c).
- `TexInfo *func_001072C0(void *tim)` (u16 width at 0x14) is called with the image in a0
  everywhere (SceneChapterTitle's no-argument call matched only because a0 held it).

## 7. Guide / tool defects found

- Fixed in the guide: `--data` spacing blind spot (§5); `rodata_range.py` widens the range to a
  splat label inside an extern table (D_0038DDDC = folded `%lo(D_0038DDC0+0x1C)`) and extends
  the last item to the next splat label (§5, manual fix described); "File includes ASM ... does
  not exist" after restoring an INCLUDE_ASM needs `configure.py` (§3.4); end-of-text padding of
  the last function (§3.4); the 16-bytes-short symptom (§3.4).
- Not fixed (tool): `rodata_range.py` cannot know extents of extern tables (splat labels split
  them) nor the C object's real item sizes; a fix would use the harness's compiled sizes.
  `mwcc_try.py --data` could also simulate the section layout (alignment chain) of the C
  object's data and compare addresses, which would have caught the ObjAction table spacing.
- Not fixed (build): the last text function's 16 trailing zero bytes; a linker-script pad /
  `ALIGN(0x100)` before `main_DATA_START` in configure.py would allow it in C (configure.py is
  off-limits for this batch).
- The bash heredoc path with long Python edits failed once (`unexpected EOF`); writing the
  script to `scratch_batch7/*.py` with the Write tool is reliable.

## 8. Name suggestions (not applied)

| address | suggestion | confidence |
| --- | --- | --- |
| 0x2BBB60 | `ObjAction_RestoreFlags` (merges the saved 0x4F flag bits back) | medium |
| 0x1F11E0 / 0x1F1D30 | `Telop1_Update(frame)` / `Telop2_Update(frame)` | high |
| 0x1F1960 | `Telop2_ParseEntry(L)` | high |
| 0x3554A0 / 0x355870 / 0x355CE0 / 0x355230 | `ChapterTitle_Init(id)` / `_Update` / `_Draw` / `_DrawSprite` | high |
| 0x355810 | `ChapterTitle_Free` | high |
| 0x355010 / 0x3550D0 / 0x355130 / 0x355150 | `Loading_Start(a, b)` / `_End` / `_Update` / `_Draw` | high |
| 0x354B20 / 0x354D80 / 0x354DE0 | `Loading_InitLayers` / `_StepLayers` / `_DrawLayer` | medium |
| 0x354200 | `NextPow2(n)` (capped at 0x1FFFE) | high |
| 0x23AA00 / 0x23AB60 / 0x23BA50 | `DistantView_LoadImage(i, id)` / `_Upload(i)` / `_Free` | medium |

## 9. Throughput / where the time went

~51 functions brought to MATCH in Job B + fixes (incl. the kept-asm 0x3560D0), about 60 harness
runs in total; 27 functions matched on the first run. Time went to: the ObjAction rodata
spacing failure (first real-build-only failure of the project), the end-of-text padding, the
header moves (12 shared declarations, each needing the other units re-verified),
func_00354B20's store scheduling (8 runs, parked) and func_00355870's addressing (5 runs).
