# Batch 170 — the options-screen windows tu_002F9D10 from scratch (harness only)

## Summary

- `staging/tu_002F9D10.c` written from scratch: **24 of 24 small functions MATCH** (0x29A0
  bytes), none parked. `--data` is clean against the live `include/`, and
  `tools/verify.sh staging/tu_002F9D10.c` passes.
- The seven large functions stay asm placeholders, as the queue item says: 0x2F9D10,
  0x2FB0F0, 0x2FBC70, 0x2FD460, 0x2FDD20, 0x2FE570 and 0x2FF940 (0x3CB0 bytes).
- `tools/loop_guards.py --unit tu_002F9D10`: 0 guards.
- What the unit is: the windows of StateConfig.c's options screen. They are drawn from the
  cmnparts image pack through `func_001B1890` / `func_001B18F0` and the interpolators
  `func_001B4EF0` of one work block. That block, `D_005E7100` (`T2F9Work`, 0xAD0), is the
  whole `.bss` row.
- Boundary: the `.text` ends are right. The `.rodata` row is much too wide (it should end
  near 0x38FA30), and the `.sdata` row is 8 bytes too long. See "Unit boundary".

## Per-function table

The run counts of the first 18 functions are approximate, because they were done before a
context summary. Runs count compile runs after the first draft; a variant run counts as one.

| function | size | what | runs | what made it match |
|---|---|---|---|---|
| func_002FABC0 | 0x150 | four lerped images 0x45 / 0x46 / 0x43 / 0x44 (a[4..7]) | ~1 | first draft |
| func_002FAD10 | 0xC0 | image k + 0x6A and k + 0x50 (also called by tu_0034D1E0) | ~1 | first draft |
| func_002FADD0 | 0x320 | page title image D_0036DA80[mode] + 0x39, plus the icon of D_003983F0 for modes 9 and 10 | 2 | ScenePreBattle.c func_002D13E0's icon block verbatim (the four reads in locals before the first store); the sprite macros must be defined above the function (see the idioms) |
| func_002FB870 | 0x2E0 | 3-part bar (PartsSugo6.c's caller) | ~4 | `T2F9_BAR3`; `PY(h + sy)` in the first sprite and `sy + h` in the others (addu order) |
| func_002FBB50 | 0x120 | makes and sends 3 packets of image i | ~2 | twin of PartsSugo6.c func_00291C20; `CP_IMG(b, (u8)i)` |
| func_002FC300 | 0x110 | the same for image 0x4D, 9 packets, func_002FBC70 | ~2 | the CP_IMG index is 0x4D (offset 0x10 + 8*i = 0x278; a first try with 0x53 loaded 0x2A8) |
| func_002FC410 | 0x2E0 | 3-part bar, columns 0x208 / 0x4E8 / 0x6E8 | 1 | `T2F9_BAR3` |
| func_002FC6F0 | 0x110 | 3 packets of image 0x4C, func_002FC410 | ~2 | as 2FC300 |
| func_002FC800 | 0x2E0 | 3-part bar, columns 0x88 / 0x108 / 0x188 | 1 | `T2F9_BAR3` |
| func_002FCAE0 | 0x120 | 3 packets of image i + j, func_002FC800 | ~1 | `u8 j` parameter |
| func_002FCC00 | 0x220 | one key row: bar, optional cursor glow, icon, string | ~3 | the font state stores in source order A4, A8, AC, B0 (a perm variant run) |
| func_002FCE20 | 0x110 | a split gauge | ~1 | first draft |
| func_002FCF30 | 0x70 | list window of D_0036DAC0, box D_0039C228 | ~2 | `u8 sel` in func_002FB0F0's prototype (else an `andi`) |
| func_002FCFA0 | 0x200 | eight stat rows of character ch | 2 | `int c; int n;` at the top, and the clamp written as `n = n > 9 ? 9 : n;` (`if (n >= 10) n = 9;` misses) |
| func_002FD1A0 | 0x2C0 | level, exp, bar and name of ch, plus three labels | 1 | ScenePreBattle.c func_002D6170's shape |
| func_002FD9E0 | 0x2C0 | the character page (StateConfig.c) | 1 | first draft; `D_0038D800[ch][0/1]` (SceneCharaSel.c's) |
| func_002FDCA0 | 0x80 | character list and func_002DA280 | ~1 | first draft |
| func_002FE450 | 0x90 | list window of D_0036DB80 (3 items) | ~4 | extern reads `r.y, r.h`, list copy, `r.w, r.x`; x and w as `u16` (lhu) |
| func_002FE4E0 | 0x90 | the same for D_0036DBE0 (2 items) | 1 | as 2FE450 |
| func_002FEE90 | 0x230 | help page: a rule between two ends (func_00313BB0), window, five images | 3 | the int / u8 template read member by member through **array** externs (see the idioms) |
| func_002FF0C0 | 0x1E0 | the two pads' labels | ~5 | `pl[2]` and `plk[2]` as separate members (else a separate IV); `int i;` before `int ret = 0;`; `ret = !func_001B4EF0(..)` |
| func_002FF2A0 | 0x3A0 | the pad page | 2 | `q.x, q.w, q.y, q.h`, then the list copy (1 of 120 perms); x and w as `s16` (lh) here |
| func_002FF640 | 0x150 | the key-choice window (twin of PartsSugo6.c func_0029B0B0) | ~3 | `s16 ry, rw, rh` locals, then `e = {0}`; C89: `int i;` before the statements |
| func_002FF790 | 0x1B0 | the key page | ~1 | `i == sel` as the argument |

## Parked

None.

## New idioms

- **An undefined macro compiles as an implicit function call.** MWCC takes `T2F9_PY(x)`
  used above its `#define` as a call to an undeclared function, without an error. The
  miss then looks like a register-allocation diff: more saved registers and a smaller
  function. The tell is a `jal` to the macro's name in the `--diff` output (here
  `<26 T2F9_PY>`). Put shared macros above their first user.
- **MWCC initialiser templates read through splat labels:**
  - Word tables: `T t = *(T *)D_X;`.
    - Up to 14 words give one `lwc1` / `swc1` pair per word.
    - 0x60 bytes give a 12-pass `lw/lw/sw/sw` loop.
  - An 8-byte `.sdata` box: `extern T2F9Box D_X; r = D_X;` gives `ld` / `sd`.
  - A box template whose y and h the original overwrites: read only the surviving members.
    - Their order: 2FE450 needs `r.y, r.h`, list, `r.w, r.x`; 2FF2A0 needs `x, w, y, h`, list.
    - Their width: 2FE450's x / w are `lhu` (u16) and 2FF2A0's are `lh` (s16).
  - A template with int and u8 members (2FEE90, `{int x, y, z; u8 c[4];}`, loaded with
    `lw` / `lbu`): read member by member from separate labels declared as **arrays**
    (`extern int D_0036DCA0[]; e0.x = D_0036DCA0[0];`).
    - Scalar externs go gp-relative and miss.
    - A whole-struct copy gives `lwc1` and misses.
- **`extern const char fmt[]` passed to a `char *` parameter is a compile error** in MWCC
  ("illegal implicit conversion"). Declare format strings without `const`.
- **One macro for three bar fillers:** `T2F9_BAR3(xl, wsub, u1, u2, u3, v1)` writes
  2FB870, 2FC410 and 2FC800 (three sprites, PartsSugo6.c's PF_SPRITE layout).
- **The upper clamp** of guide §6 again: `n = n > 9 ? 9 : n;` (2FCFA0).

## Unit boundary

**Text: both ends are right.**
- 0x2F9D10 is called from StateConfig.c and StateTreasures.c (`func_002F9D10(int)`), and
  tu_002F75C0 ends there.
- 0x300360 is the start of the C unit tu_00300360 (merged in batch 107; docs/notes/batch106.md).
- tu_00300360 (src/tu_00300360.c and its asm files) calls no function of this unit.

**`.bss` 0x5E7100–0x5E7BD0 is right.** It is exactly `T2F9Work` (0xAD0). D_005E7BD0 starts
tu_00300360's row.

**`.data` 0x36D9E0–0x36DDE0 is right.** Every label in it is used by this unit:

| label | used by |
|---|---|
| D_0036D9E0 | 2FDD20 |
| D_0036DA60 (icon draws) | 2FCC00 |
| D_0036DA80 | 2FADD0 |
| D_0036DAC0 | 2FCF30 |
| D_0036DB20 | 2FCFA0 |
| D_0036DB40 / DB50 | 2FD1A0 |
| D_0036DB80 | 2FE450 |
| D_0036DBE0 | 2FE4E0 |
| D_0036DCA0–DCBF | 2FEE90 |
| D_0036DCC0–DCEC | 2FF2A0 |
| D_0036DCF0 | 2FF940; StateConfig.c func_001ECC80 reads it too |
| D_0036DD90 | 2FF940 |

At 0x36DDE0 tu_00300360's `.data` begins.

**`.sdata`: the row is 0x39C228–0x39C290, but this unit's data ends at 0x39C288.** It is
entirely MWCC box templates, in function order:

| address | function |
|---|---|
| 228 | 2FCF30 |
| 230 / 238 | 2FE450 |
| 240 / 248 | 2FE4E0 |
| 250 / 258 | 2FE570 |
| 260 | 2FF0C0 (the pads {0, 4}) |
| 268 / 270 | 2FF2A0 |
| 278 | 2FF640 |
| 280–286 | 2FF940 |

D_0039C288 belongs to tu_00300360, as the queue item says, so the row's end should move to
0x39C288.

**`.rodata`: the row 0x38F940–0x398070 is far too wide.** This unit uses only
0x38F940–0x38FA2C:

| label | used by |
|---|---|
| D_0038F940 / 947 / 94E | 2FDD20 |
| jtbl_0038F960 | 2F9D10's jump table |
| D_0038F9E0–9EC | 2FF940's table |
| D_0038FA20 "%d" | 2FCFA0, 2FD1A0 |
| D_0038FA28 "%d:" | 2FF940 |

The rest of the row is strings and tables of other units:
- D_0038FA30 and D_0038FA70 are pointed to from 0x396420.
- D_00397810 belongs to another unit.
- D_00397FE0 is read by tu_002F75C0.c and tu_0020ABD0.c (the queue item says so).

The real end of this unit's `.rodata` is probably 0x38FA30. Fable decides; it does not
block the promotion, because the C provides no `.rodata`.

**Data of other rows that this unit uses:**
- D_00382020 (string table; also used by 2F9D10).
- D_00380E20 and D_00380EC0 (only this unit uses them: asm functions).
- D_003983F0–F8 (the shared icon table, in tu_00300360's row; ScenePreBattle.c and
  tu_002BBF00.c use it too).
- D_003986B0–B2 (shared with tu_00315390).
- D_0038D800 / 802 (SceneCharaSel.c's).

## Promotion list

- `config/units.csv`: add `tu_002F9D10,c,0x2F9D10-0x300360,,,` between the `tu_002F75C0` and
  `tu_00300360` rows.
  - No `rodata` / `data` / `sdata` range: the C object emits no data. All floats are
    `lui` constants, and every table, template and string is an extern of a splat label.
  - Once func_002F9D10 is C, its jump table jtbl_0038F960 will need a `.rodata` range
    (fix the row first).
- Move `staging/tu_002F9D10.c` to `src/tu_002F9D10.c`. The seven `/* func_X: asm */`
  placeholders become INCLUDE_ASM lines.
- **Linkage:** every function stays global.
  - Called from outside the unit: 2F9D10, 2FABC0, 2FAD10 (tu_0034D1E0), 2FADD0,
    2FB870 / 2FBB50 / 2FCC00 (PartsSugo6), 2FCF30, 2FD460 (tu_0034D1E0), 2FD9E0, 2FDCA0,
    2FDD20, 2FE450, 2FE4E0, 2FE570, 2FEE90, 2FF0C0, 2FF2A0, 2FF790 and 2FF940.
  - Only called inside the unit: 2FB0F0, 2FBC70, 2FC300, 2FC410, 2FC6F0, 2FC800, 2FCAE0,
    2FCE20, 2FCFA0, 2FD1A0 and 2FF640.
- **Types (no header made):**
  - `T2F9Pad` = StateConfig.c's `PadW`, the same layout.
  - `T2F9Lerp` = SceneTitle.h's `StLerp`.
  - `T2F9Ico` = ScenePreBattle.c's `PbPos`.
- **Type conflicts with StateConfig.c's prototypes** (only matters if a shared header is
  made):
  - func_002FDCA0: here it returns `int` 0 and takes `int *l`; StateConfig.c has `void`
    and `u8 *`.
  - func_002FD9E0: `int *l` here, `u8 *` there.
  - func_002FADD0: the 8th parameter is `u8 a` here (its address is taken), `int` there.
  - func_002FF2A0 / func_002FF790: `T2F9Pad *` here, `PadW *` there.
  - PartsSugo6.c's func_002FB870 prototype agrees.
- **Shared-header candidates:**
  - `func_00311B60`, `func_00310510`, `func_0030B420` and `func_0019D370` are declared
    the same way in ScenePreBattle.c.
  - `func_00310630` and `func_00310F40` (tu_00310490, asm) are new here.
  - `func_00313BB0` (tu_00312BE0, asm: a line between two `T2F9Vtx` ends) is new here.

## What remains

The seven large functions, 0x3CB0 bytes. Suggested next group:
- func_002FB0F0 (0x780): the item-list window that four matched functions call; its
  prototype is fixed here.
- func_002FBC70 (0x690): the 9-sprite frame. It is probably `T2F9_BAR3`'s pattern three
  times.
- func_002FD460 (0x580): the character list.

After them: func_002FDD20 (0x730), func_002FE570 (0x920), func_002FF940 (0xA20), and
func_002F9D10 (0xEB0, a switch: UI sounds and window set-up).

## For the next review

- The boundary: the `.rodata` row end (about 0x38FA30, not 0x398070) and the `.sdata` row
  end (0x39C288, not 0x39C290). Neither blocks the promotion.
- A tool idea: the harness could warn on implicit function declarations. MWCC compiles
  an unknown macro name as a call without an error, and this cost one variant run here.
