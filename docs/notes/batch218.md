# Batch 218 - the rows 0x30BFF0-0x310490 as the front of tu_00310490's file (staging, harness only)

Harness-only (queue item 218). Scratch: `scratch_b218/` (git-ignored: a copy of `include/`, the
31 functions' asm with `--refs`, the variant / template files named below, small edit scripts).

## Summary

- **`staging/tu_0030BFF0.c`** (new): the file map's rows tu_0030BFF0, tu_0030C0C0, tu_0030CAD0,
  tu_0030CDE0, tu_0030D340, tu_0030EAA0, tu_0030F010, tu_0030F810, tu_0030FB80 and tu_00310000
  (0x30BFF0-0x310490, 0x44A0 bytes), written as the front of the source file whose unit is
  tu_00310490 (`src/tu_00310490.c`, 0x310490-0x31D9C0). **All 31 functions match**: the 26
  under 0x400 the queue asked for, the four large ones it listed (0x30E5A0, 0x30C330, 0x30F010,
  0x30DCC0) and also **func_0030D340** (0x880), which the queue had left for the promotion batch
  - it matched at its first compile once the slice helpers existed, so the promotion has no
  function of these rows left to write.
- `--data`: the C emits no data (no jump table, no literal: 1.0f / 30.0f are `lui` immediates).
- Nothing parked. One function needs a pragma: func_0030C330 (`#pragma opt_dead_assignments
  off`, found by the one `tools/pragma_variants.py` run; plain C is 99.2% at best).
- About 45 compile runs in all (most of them variant runs of the frame family, func_0030C330
  and func_0030F010). Final check against the live `include/` (no `-I`): 31/31,
  `tools/verify.sh staging/tu_0030BFF0.c`: PASS.
- `tools/loop_guards.py --unit` per row: tu_0030BFF0 1 guarded loop (func_0030BFF0's search -
  enum counter, below), the other nine rows 0.
- What the code is: a player's pad set-up (the button of an action: its icon through the
  `.data` table of draw functions D_0036E160, its glyph string D_0036E180), three "blink"
  objects in `.bss` (an alpha moving between two bounds, D_005EC590 / 0x5EC5A8 / 0x5EC5C0), a
  character's glyph, and the menus' windows / cursor frames as GS sprite packets of pack images
  0x3F5A .. 0x3F62 and 0x3F77: one sprite, three slices, nine slices, three gouraud quads, each
  mostly drawn once at a fixed alpha and once more with a blink's alpha in additive mode.
- **Boundary** (`NEEDS FABLE: yes - boundary`, report only): tu_0030B0B0 - no evidence either
  way, see "Unit boundary".

## Per-function table

| function | size | runs | result / what it took |
|---|---|---|---|
| func_0030BFF0 | 0x50 | 1 | MATCH; `static` (its caller keeps t-registers across the call only then), enum counter |
| func_0030C040 | 0x50 | 3 | MATCH; `u32 w, u32 h` (with `int`: 52.4%) and the index in a local |
| func_0030C090 | 0x30 | 1 | MATCH; returns `char *` |
| func_0030C0C0 | 0x40 | 1 | MATCH; direct member stores |
| func_0030C100, 0x30C130 | 0x30 | 3 | MATCH; `TbfBlink *const o = &D_005EC590.bl[n]` and the store order a, hi, lo, dir, hold, t (perm sweep, 16 of 720 orders match); direct 18.2% |
| func_0030C160, 0x30C190 | 0x30, 0x20 | 1 | MATCH |
| func_0030C1B0 | 0x130 | 1 | MATCH; `void *p` as types.h declares, a `TbfBlink *` local |
| func_0030C2E0 | 0x50 | 2 | MATCH; `UBaseRec *r = &D_004C7850[0][func_0019A520(id)]` (indexing in the return: 95%) |
| func_0030C330 | 0x410 | 12 + pragma run | MATCH with `opt_dead_assignments off` (below) |
| func_0030C740, 0x30CAD0, 0x30CD00 | 0x390, 0x230, 0xE0 | 1 | MATCH; macro TBF_BAR, `(int)` alpha |
| func_0030CDE0, 0x30EAA0, 0x310000 | 0x390 each | 7 | MATCH; one macro TBF_3H: `h = T315_SY(h)` and the slices through `tbf_sl` |
| func_0030D170 | 0x1D0 | 1 | MATCH; K&R definition (callers pass 7 or 8 arguments) |
| func_0030D340 | 0x880 | 1 | MATCH; nine slices, eight through `tbf_slc`, the top-right one grey through `tbf_sl` |
| func_0030DBC0, 0x30E9A0 | 0x100 | 1 | MATCH |
| func_0030DCC0 | 0x710 | 1 | MATCH; nine slices through `tbf_sl`, bottom row at `sy + h - 8` |
| func_0030E3D0, 0x30EE30 | 0x1D0, 0x1E0 | 1 | MATCH |
| func_0030E5A0 | 0x400 | 2 | MATCH; `tbf_slc` (colour as an argument of `tbf_sl`: 92.2%) |
| func_0030F010 | 0x6F0 | 5 | MATCH; `tbf_g4` given the edges x0, y0, x1, y1 (given x, y, w, h: 99.3%) |
| func_0030F700, 0x30FF00, 0x310390 | 0x110, 0x100, 0x100 | 1 | MATCH |
| func_0030F810 | 0x370 | 2 | MATCH; `y = T315_SY(y); h = T315_SY(h);` in place, `tbf_sl` (locals: 61%) |
| func_0030FB80 | 0x380 | 2 | MATCH; as TBF_3H, stacked vertically (83% before) |

## Parked

None.

## New idioms

- **Scale a parameter in place.** `h = T315_SY(h);` keeps the scaled height in the parameter's
  s-register; a local `int sh = T315_SY(h)` rotates the parameters' registers (the frame family
  80.9% -> 99.6%; func_0030F810 61% -> MATCH with `y` and `h` both scaled in place).
- **A run of sprites through a `static inline` helper.** Written out, the last slice's position
  word had its `or` operands swapped (`or v1, t0, v1` for `or v1, v1, t0`; 99.6%, and no
  spelling of the expression fixed it). The same stores in `static inline void tbf_sl(u64 *p,
  u64 t, u64 c, u64 uv0, u64 uv1, int x, int y, int w, int h, int z)` with `T315_PX(w + x)` /
  `T315_PY(h + y)` in its body: MATCH for all six frame functions and func_0030DCC0 (nine
  slices, first compile). What the helper is given matters: the gouraud quad `tbf_g4` given x,
  y, w, h swapped the top-right vertex's `or` (99.3%); given the edges x0, y0, x1, y1 it
  matches.
- **A colour read through a pointer belongs in the helper's body** (`tbf_slc`): the original
  reloads `col[0..2]` for each slice after the texture word's store; given as an argument the
  RGBAQ is computed once before the first store (92.2%).
- **`(int)` on a u8 alpha** in `SCE_GS_SET_RGBAQ`: the original sign-extends it
  (`dsll32 / dsra32` before the `dsll 24`); a bare `u8` gives one `dsll`.
- **`T *const o = &global.member`** keeps one address register for the stores; the store order
  then comes from a `//%%perm` sweep of the six stores.
- **`u32` stack parameters** (func_0030C040's w, h as tu_001AABA0.h types the icon draws): with
  `int` the stack argument is loaded before the table entry.
- **The pragma sweep as the last try** matched func_0030C330 with `#pragma opt_dead_assignments
  off` (plain: 88.3% with `SCE_GS_SET_UV(u, v)`, 99.2% with the UV halves written
  `(u64)v << 16 | (u64)u` - right schedule and registers, only the two `or`s reversed). Eleven
  shapes of the u / v reads and UV words did not reach it without the pragma.

## Promotion list - staging/tu_0030BFF0.c

The promotion puts this file **in front of `src/tu_00310490.c`** (text order 0x30BFF0 <
0x310490); the unit becomes 0x30BFF0-0x31D9C0.

- **`config/units.csv`**: `tu_00310490,c,0x30BFF0-0x31D9C0,0x398410-0x3986B0,,0x39C294-0x39C298`
  (only the `.text` range changes; whether the unit keeps its name is Fable's call).
  `config/file_map.csv`: join the ten `.text` rows 0x30BFF0-0x310490 to tu_00310490's row; the
  `.bss` row 0x5EC590-0x5EC5DC (named tu_0030C0C0) and the `.sdata` row 0x39C290-0x39C294
  (named tu_0030D340) can be renamed to the unit (they stay asm data). `config/functions.csv`:
  tu_name of the 31 functions.
- **Data**: none from C. D_005EC590 (`TbfBss`, the three blinks), D_0036E160 / D_0036E180
  (`.data`, in tu_00310490's `.data` run), D_0039C290 (`.sdata` colour), D_003983F0 (`.rodata`
  icon table, another unit's) stay extern. No column changes.
- **Head merge**: the includes (`common.h`, `types.h`, `macros.h`, `sc_ubase.h`) are all in
  tu_00310490.c already. `T315_PX` / `T315_PY` / `T315_SY` are the same text as tu_00310490.c's
  lines 167-169 (keep one copy). All other names are new and free in `src/` and `include/`:
  `TbfPad`, `TbfGsPad`, `TBF_PAD`, `TbfIdx`, `TbfBlink`, `TbfBss`, `TbfIcon`, `tbf_sl`,
  `tbf_slc`, `tbf_g4`, `TBF_BAR`, `TBF_3H`.
- **Prototypes of tu_00310490.c (the queue's list)**: func_0030FF00 (line 350), func_0030DBC0,
  0x30E9A0, 0x30EE30, 0x30F700 (types.h) agree; func_0030D170 (line 354, `void
  func_0030D170();`) agrees with the K&R definition. **Contradicted by the definitions** (drop
  the lines; the definitions come first in the merged file, and a conflicting redeclaration is
  an error):
  - func_0030C040 (line 355): `(int slot, int kind, int x, int y, int a, int b, int c, int d,
    int e)` - the definition is `(int pl, int k, int x, int y, int z, int a, int pri, u32 w,
    u32 h)`. tu_00310490.c's ten calls pass `0x14, 0x14` for w, h: re-check them after the
    merge (no change expected).
  - func_0030C090 (line 362): `int (int o, int n)` - the definition is `char *(int pl, int k)`
    (the glyph string). No C caller in tu_00310490.c (func_00315430 is parked).
  - tu_002C2160.c (lines 355 / 358) declares both the same wrong way; its callers are asm today.
- **Other prototypes** (nothing to change): types.h's func_0030C0C0 / 0x30C100 / 0x30C130,
  `int func_0030C1B0(void *)` (kept: the definition takes `void *p`), func_0030C330,
  func_0030CD00, func_0030F700 (`void *col`), func_0030F810, func_00310390 agree;
  ScenePreBattle.c / tu_002C2160.c `func_0030C160(void *o)` / `func_0030C190(void *o, f32, u8,
  u8, u8, int)` - here `TbfBlink *o` (a shared header would take `void *`); tu_002F9D10.c
  `u8 func_0030C2E0(int)`, tu_002BBF00.c / tu_002F9D10.c func_0030C740, tu_002C2160.c /
  tu_002ED2E0.c func_0030E3D0 agree.
- **Linkage**: static (their only callers are in this file; `tools/users.py`): func_0030BFF0
  (required), func_0030CAD0, 0x30CDE0, 0x30D340, 0x30DCC0, 0x30E5A0, 0x30EAA0, 0x30F010,
  0x30FB80, 0x310000 (these match global too - drop `static` if an asm caller turns up).
- **Pragma**: func_0030C330's `#pragma push` / `#pragma opt_dead_assignments off` /
  `#pragma pop` stays with the function.

## Unit boundary

The queue asked: tu_0030B0B0 (0x30B0B0-0x30BFF0, 14 functions, font / text wrappers) - report
only. **No evidence either way; leave it a row of its own** (as batch 212 found):

- It has no `.data`, `.rodata`, `.sdata` or `.bss` of its own. Its references are shared
  globals only: font.c's `.bss` D_0047C0A4 .. D_0047C0CF (read by about 20 units), D_0043FA00 /
  0x43FA4C / 0x43FA4E (tu_00103060_pad_multitap's), D_004C9730 (sc_ctrl), D_004E2FAC (the game
  state).
- Its functions are called from many units (`jal` counts over `asm/`: func_0030B610 28,
  0x30B420 17, 0x30B750 13, 0x30B500 9, 0x30B0B0 8, ...; ScenePreBattle, PartsSugo6,
  SceneMugenSel, SceneTitle, StateShop, tu_00310490, ...); none of them calls these rows and
  these rows call none of them.
- The start of this file at 0x30BFF0 stands on batch 212's evidence (D_0036E160 / D_0036E180,
  used only by func_0030C040 / 0x30C090, lie inside tu_00310490's `.data` run); this batch adds
  that the `.bss` 0x5EC590-0x5EC5D8 is used only by functions of these rows (one struct of
  three blinks).

## What remains

- In these rows: nothing (31 of 31 C).
- For the promotion (the file's merge): the list above; the sha1 gate decides.

## For the next review

- The inline-helper lesson generalises: when an unrolled run of GS stores matches except for
  swapped `or` operands, put one element's stores into a `static inline` helper; and choose
  the helper's parameters (edges or sizes) by what the stores compute.
- func_0030D340 was done here although the queue left it for the promotion batch (one compile:
  same helpers as func_0030DCC0).
- func_0030C330 matched only with a pragma; a plain-C form was not found in the run cap.
