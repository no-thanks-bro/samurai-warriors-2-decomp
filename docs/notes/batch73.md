# Batch 73: promote SceneCharaSel, two tool fixes, SceneStageSel's non-VU0 large functions (real build)

**Summary.** +20 functions in all (1354 -> 1370 -> 1374), 60 C units.
- Part 1 (committed first, 8d14356): `staging/SceneCharaSel.c` promoted to `src/SceneCharaSel.c`
  (+16 functions; the build was OK at the first `ninja`); the three parked attempts moved to
  `nonmatching/SceneCharaSel/`; the header moves of batch 70's promotion list done with the main
  session's decisions (new `include/SceneCharaSel.h`); `tools/mwcc_try.py` accepts promote.py's
  placeholder comments as the insertion point; `tools/gen_variants.py` expands `@{NAME}` in the
  template head.
- Part 2: SceneStageSel 0x2B0730, 0x2B49C0, 0x2B5D10 (the phase switch, 0xDC0) and 0x2B0B50 MATCH
  (+4 functions, 7,264 bytes; 33 of 38 in C), 0x2B4460 parked at 97.1%; the unit's first rodata
  range (0x38DD60-0x38DDA0: "%d" + a jump table from C); new tools `tools/apply_variant.py` and
  `tools/case_stores.py` (per-case store listing with a C draft of the interpolator commands).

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

## Part 2: SceneStageSel's non-VU0 large functions

**Summary.** 4 of 5 MATCH (+4 functions, 7,264 bytes; SceneStageSel 33 of 38), 1 parked; a
rodata range for the unit; two new tools. All as `tools/gen_variants.py` templates
(`scratch_b73/t*.c`, git-ignored).

| addr | size | runs | result | what made it match |
|---|---|---|---|---|
| 0x2B0730 | 0x420 | 1 | MATCH | the background panels; first compile (12 versions, 8 match): `ss_at0()` (moved above its first user), `(u32)(w->phase - 3) < 3` or the `==` chain, `0x37 / 0x38` either way |
| 0x2B49C0 | 0x470 | 3 | MATCH | stage record panel: an inline `ss_hms(t, &ms, &s, &m)` with NULL tests (idiom 4), `u8 a; int m; int s; int ms; s16 r[4]; SsRect q; s16 uv[4]; u8 buf[0x80];` (stack order), the rect copied element by element (idiom 3; the struct copy reloaded r) |
| 0x2B4460 | 0x560 | 12 | PARKED 97.1% | stage list panel; 11 bad left in the scroll test (v0 / v1 swapped) - `nonmatching/SceneStageSel/func_002B4460.c` |
| 0x2B5D10 | 0xDC0 | 3 | MATCH | the phase switch (9 cases, jump table from C): `tools/case_stores.py --draft` gave the commands; run 1 91.0% (only case 1's to-block off), run 3 MATCH with that block in the order of the last NONZERO store (idiom 1) |
| 0x2B0B50 | 0x600 | 3 | MATCH | the foreground: run 1 4 bad (the func_002B0480 call's delay slot), MATCH with func_002B0480's floats moved before its trailing ints (idiom 2) |

Unit changes (src/SceneStageSel.c, all 33 C functions MATCH, `--data` OK):
- `typedef StLerp SsLerp;` (SceneTitle.h's type) instead of the unit's own copy: func_002B5D10 sets
  the title object's interpolator `D_005C1830.lerp` too (as SceneMugenSel.c does).
- SsSt: `int f4` (a count), `u8 f9` (rank row). `ss_put` next to `ss_at` / `ss_to`; `ss_at0` moved
  above func_002B0730 (an inline used before its definition compiles as a call).
- **func_002B04E0 / func_002B0480 parameters reordered** to `(..., f32 sx, f32 sy, int c, int b)`:
  both definitions still match (same registers), and their callers need that evaluation order.
  Their only callers are this unit's (func_002B4460 parked, func_002B0B50, the asm VU0 ones).
- `func_002B5960` (parked, asm) declared `u8 func_002B5960(int k)` - the type its parked attempt
  defines (a `void` prototype broke that file).
- `#include "font.h"`.
- **Rodata range** `SceneStageSel,c,0x2B03C0-0x2B6E30,0x38DD60-0x38DDA0,,`: "%d" (func_002B49C0, now a
  C literal; was `extern char D_0038DD60[]`) + func_002B5D10's jump table (0x24 bytes, padded to
  0x38DDA0); `rodata_range.py` gave exactly this range, `--data` OK for both, `tools/verify.sh`
  PASS at the first build. "SceneStageSel.c" (0x38DDA0) stays an extern (ObjAction's folded label).

Header moves (harness_all 60 units clean, check_parked 80 files, 0 broken after two repairs):
- `types.h`: `func_0030B380(void *s, int x, int y, int a, int b, f32 sc)` (SceneTitle.c dropped its
  copy; the standalone parked `nonmatching/saveload/func_003205E0.c` dropped its `u8 *str` copy,
  still 84.7%); `ShopBits` + `extern ShopBits D_004E18C8[]` (moved from StateShop.c, which still
  matches; the typedef keeps StateShop's name - renaming it would touch StateShop.c's code text);
  `Info64.f08` (u8; `pad7[0x64 - 7]` -> `pad7; f08; pad9[0x64 - 9]`, no user of pad7).
- `font.h`: `extern u8 D_0047C0CC[]` (the parked SceneCharaSel 0x2AB6A0 keeps its identical local copy).
- `SceneTitle.h`: `func_002A7F90` (ST_FRAME, image 0x4C).
- Local only: `extern char *const D_00398210` (time format), `extern u8 *const D_00389110`
  (message pointer for func_001B5390's `u8 *`).

### Parked func_002B4460 (97.1%)

Everything but the first scroll test / loop: the original loads W.top first (v1) and W.cur (v0),
`subu v1, v0, v1; bgez`, the loop keeps d / top in v1 and the hoisted cur in v0; ours the same code
with v0 / v1 swapped. 12 runs, ~25 spellings of the scroll (while / for / if + do-while, one or two
variables, `-(top - cur)`, `-top + cur`, a `(t, c)` inline, `top` read into a local first, `cur <
top`, d declared at three places, `w->top = w->top - 1`) - the header lists them. What the runs
found (kept in the parked file): the float-first prototype of func_002B04E0 (now in src), the rect
orders `q[2]; q[0]; q[3]; q[1]` / `q[0]; q[2]; q[3]; q[1]` (1 of 24 each), `MIN(w->n, 3) > i`,
`n >= i`, `int j = i + 0x1DC;`, `((u8 *)w + 0x1DF)[w->cur]`.

### New tools

- `tools/apply_variant.py src/<Unit>.c v.c NAME`: writes a matched version into the unit (the same
  text mwcc_try compiled; the `//@` tag directly above the definition, helpers above it).
- `tools/case_stores.py 0xADDR --reg R=NAME:ADDR --rec NAME.f=OFF,SIZE,COUNT --member NAME.f=OFF
  --draft [--nonzero]`: batch 71's scratch `cases.py` / `order.py` made general (per label block
  the stores as names / values, jump-table cases named from asm/data, last-store and last-nonzero
  orders, a C draft of the interpolator commands with the calls at their place). For 0x2B5D10 only
  the case structure (the ifs, the `ss_done` test, the volatile switch) was written by hand.
  Command used:
  `tools/dk.sh python3 tools/case_stores.py 0x2B5D10 --reg s1=W:0x5C1D30 --reg s0=O:0x5C1830 --rec
  W.lerp=8,0x14,22 --rec O.lerp=0x10,0x14,1 --member W.phase=0x1C0 --member W.prev=0x1C1 --member
  W.timer=0x1C2 --member W.dir=0x1C3 --member W.grp=0x1C4 --member W.cur=0x1C5 --member
  W.f1C6=0x1C6 --member W.old=0x1C7 --draft --nonzero`

## New idioms (also in guide §6, "SceneStageSel (batch 73)")

1. Store blast with a call in the middle: the `$zero` stores sink to the call, so order the
   commands by each record's last NONZERO store (0x2B5D10 case 1: 105 bad -> MATCH).
2. A float parameter's position decides the jal delay slot: `mov.s f13, f12` before the last int
   and that int in the delay slot = the prototype has the floats before the trailing ints (same
   callee code; 0x2B0B50, 0x2B4460).
3. A rect copied element by element when its values are also the next call's arguments (a struct
   copy reloads the source; 0x2B49C0).
4. An inline with pointer outputs called with `&local` keeps its `!= NULL` tests as `beqz` on the
   stack address (0x2B49C0).
5. `MIN(n, 3) > i` gives `slt at` where `i < MIN(n, 3)` gives `slt v0` (0x2B4460).
6. `((u8 *)w + off)[i]` adds base + index, `w->list[i]` index + base (0x2B4460).
7. One rodata range for a C literal and a later function's C jump table (0x38DD60-0x38DDA0).

## What remains in SceneStageSel (5 functions)

- Parked: func_002B5960 (0x1D0, 63.8%, batch 66), func_002B4460 (0x560, 97.1%).
- Not attempted: the VU0 functions func_002B1360 (0x9A0), func_002B1D00 (0x1290), func_002B2F90
  (0x14D0). func_002B1D00 / 0x2B2F90 call func_002B0480 (now `(i, pt, a, sx, sy, c, b)`).
- Suggested next: func_002B1360 as this unit's VU0 pilot (the smallest; check vu0.h first), then
  the other two.

## For the next review

- **Agent brief**: its two "until batch 73 has fixed it" lines (template-head placeholders, the
  placeholder-comment insertion point / tagged stub) can go - both tools are fixed. A line for the
  two new tools (`apply_variant.py`, `case_stores.py`) and for idiom 1 (nonzero order) would help
  the next phase-switch batches (SceneCharaSel 0x2ADEE0 is one).
- **The float-first prototype rule (idiom 2) may apply elsewhere**: any parked function whose only
  miss is `mov.s f13` vs the last int in a jal delay slot, calling a C wrapper with floats last
  (SceneTitle / SceneMugenSel / cmnparts wrappers taking f32). A scan of `nonmatching/` for that
  diff would be cheap.
- **func_002AF680 (SceneCharaSel, parked) measures 95.0%, its header says 97.0%** - in staging
  before this batch too, so a header change between batches 70 and 72 moved one call's argument
  loads. Not investigated; the header's re-run line says so.
- **func_002AB6A0's func_0031DC50 prototype** (`u8 alpha` needed, types.h has `int alpha` since
  batch 71): the parked file calls a renamed u8 prototype (harness only). Whoever makes that
  function match has to settle the prototype (the callee's entry has `daddu s0, t1`, no `andi`:
  the guide's rule says int, the attempt says u8).
- `ShopBits` lives in types.h under StateShop's name; a neutral name would need a rename in
  StateShop.c - cosmetic, left.
- The file map's .bss boundary SceneTitle / SceneCharaSel (0x5C1BF8 should be 0x5C1B00) is still
  as it was (no unit defines .bss from C yet).
