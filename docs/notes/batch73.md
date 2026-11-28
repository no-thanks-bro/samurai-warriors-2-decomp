# Batch 73: promote SceneCharaSel, two tool fixes, SceneStageSel's non-VU0 large functions (real build)

**Summary (part 1, committed first).** `staging/SceneCharaSel.c` promoted to `src/SceneCharaSel.c`
(+16 functions, 60 C units; the build was OK at the first `ninja`); the three parked attempts moved
to `nonmatching/SceneCharaSel/`; the header moves of batch 70's promotion list done with the main
session's decisions (new `include/SceneCharaSel.h`); `tools/mwcc_try.py` accepts promote.py's
placeholder comments as the insertion point; `tools/gen_variants.py` expands `@{NAME}` in the
template head. Part 2 (SceneStageSel's large functions) follows below.

## Part 1: SceneCharaSel promotion

- `config/units.csv`: `SceneCharaSel,c,0x2A93A0-0x2AF810,0x38DB80-0x38DB90,,` between SceneTitle and
  SceneStageSel (the range = only "SceneCharaSel.c"; the build accepted a range that does not start
  at the unit's first rodata item 0x38D7C0). configure, `tools/promote.py SceneCharaSel` (25
  functions, 16 C, 9 INCLUDE_ASM, parked func_002AB6A0 / func_002AD970 / func_002AF680), `git mv`
  of the three parked files, `mwcc_try.py --data` 16/16 MATCH + `data OK` for the literal, `ninja`
  OK at once. `staging/SceneCharaSel.c` deleted.
- Header moves (each user re-checked with `tools/harness_all.py`: 60 units, 0 bad; then the full
  `tools/verify.sh`: PASS, 18.176%, 1370 functions):
  - **new `include/SceneCharaSel.h`**: `func_002AF330` / `2AF3A0` / `2AF460` / `2AF680` (StateShop.c
    dropped its four copies), `func_002A93F0` / `func_002AABA0` (SceneMugenSel.c dropped its
    copies), `void func_002ABF20(s16 *r, u8 a, int sel, int k)` and `extern struct CpBuf
    *D_005C1B04[]`.
  - **`D_005C1B04`** (decision: SceneCharaSel's): removed from `SceneTitle.h` (its `struct CpBuf;`
    tag stays there for StObj), declared in `SceneCharaSel.h` with the same type
    (`struct CpBuf *[]` = CsWork's `CpBuf *buf`; an incomplete array since it is lui-addressed).
    SceneMugenSel.c and SceneStageSel.c include `SceneCharaSel.h`; both still match. No user needed
    a local declaration or cast.
  - **`func_002ABF20`** (decision: the defining unit wins): `u8 a` in `SceneCharaSel.h`;
    SceneStageSel.c's caller func_002B6D50 (C, passes a u8 local) still matches - its local `int a`
    copy is gone, no local declaration needed.
  - `font.h`: `D_0047C0C8` .. `D_0047C0CB` (u8 []) and `void func_001471D0(void *, int *, int *)`
    (MovieTelop.c dropped its copies).
  - `types.h`: `void func_001A9110(int x, int y, int z, int w, int h, int alpha, int a)`
    (PartsSugo6.c / SceneTitle.c dropped their copies).
  - `SceneTitle.h`: `void func_002A7790(int x, int y, int z, int w, int h, u8 alpha, int a)`
    (ST_FRAME in SceneTitle.c; same type).
  - SceneCharaSel.c dropped its local `func_0030C130` (types.h), `func_002AABA0` (now in its own
    header) and the four moved declarations. `D_005C1CD6` / `D_005C1CDC` stay SceneMugenSel.c's
    local labels (one C user each); `D_0047C0CC` stays in the parked file.
- `tools/check_parked.sh` (all 79 files) after the moves: one BROKEN, `nonmatching/SceneCharaSel/
  func_002AB6A0.c` - broken before this batch already (staging run at the start): types.h got
  `func_0031DC50(..., int alpha)` in batch 71, the parked file declared `u8 alpha`. Repaired: the
  file now declares the u8 prototype under another name (`func_0031DC50_u8` + `#define`), back to
  its 95.8% (int alpha gives 93.3%, an inline u8 wrapper 93.3%, a function-pointer cast 89.9%); the
  header says it is harness only. func_002AF680 measures **95.0%**, not its header's 97.0%, in staging
  before the promotion too: the func_002ABF20 call now loads a2 (the f1D8 byte) before a0 - some
  header change between batches 70 and 72 moved it; not investigated (re-run line updated). The
  three files' re-run lines now name `src/SceneCharaSel.c`.
- Guide: §6 "SceneCharaSel (batch 70 ...; promoted in batch 73)" (idioms 1-9 of batch 70, idiom 7
  pointed at the existing switch rule), headers table (new SceneCharaSel.h row, SceneTitle.h,
  font.h, types.h).

## Part 1: tool fixes

- `tools/mwcc_try.py` `substitute()`: besides an `INCLUDE_ASM` line or a `//@`-tagged definition the
  insertion point may be the placeholder comment `/* func_X: asm */` or `/* func_X: asm -- PARKED
  ... */` (may run over several lines). So `--variants` works on a staging file's asm function and
  `tools/check_parked.sh staging/nonmatching/<Unit>` works without a scratch stub.
  Check: `tools/check_parked.sh staging/nonmatching/StatePreBattle` -> `OK 92.7% .../func_00231C50.c`,
  `OK 96.2% .../func_00232CF0.c` (were BROKEN). Usage text and guide §2 / §3 updated.
- `tools/gen_variants.py`: a head (text before the first `//%%`) containing `@{NAME}` is expanded per
  version and written before the version's BASE (the `//@` tag line stays shared); an unknown
  `@{NAME}` in the head stops the tool naming the line. Tested with a scratch template (4 versions,
  head prototypes expanded). Docstring and guide §2 updated. (The agent brief's "until batch 73
  has fixed it" lines can go.)
