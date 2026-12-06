# Batch 99: tu_00257480 promoted, font's five glyph draws (real build)

**Summary.**
- **tu_00257480 promoted**: batch 98's staging file is now `src/tu_00257480.c`, with 10 C
  functions (0xA70 = 2,672 bytes). func_00257A50 stays parked at 99.4%, with only a parameter
  spill slot wrong; it is still INCLUDE_ASM.
  - New header `include/tu_00257480.h`. effect.c includes it and dropped its own prototypes.
- **font.c: the five glyph draws MATCH**: 0x144340, 0x144830, 0x144C30, 0x145060 and 0x145C30
  (0x1F90 = 8,080 bytes). All 17 functions of font.c are C now.
- In all, 15 functions and 0x2A00 = 10,752 bytes added to the build. 0 newly parked.
- Part 3 of the queue item (StateShop 0x2DD770, SceneCharaSel 0x2AC6E0, ScenePreBattle
  0x2D3850) was **not attempted** because of the budget: the session was compacted once. The
  findings from looking at two of them are under "What remains".

Checks:
- `tools/dk.sh python3 tools/mwcc_try.py src/font.c --data`: 17/17 match.
- `tools/dk.sh python3 tools/mwcc_try.py src/tu_00257480.c --data`: 10/10 match (func_00257A50 is asm).
- `tools/dk.sh python3 tools/mwcc_try.py src/effect.c --data`: unchanged, all match.
- `tools/check_parked.sh`: func_00257A50 OK, 99.4%.
- `tools/dk.sh ninja`: sha1 OK.

Scratch is in `scratch_99/` (git-ignored):
- templates `t830.c`, `tc30.c`, `t340.c`, `t5c30.c`, `t5060.c`;
- asm dumps `a5060.txt` and `a_dd770.txt`;
- m2c drafts `m_dd770.c` and `m_ac6e0.c`.

## 1. Promotion of tu_00257480

Promoted as batch 98's promotion list says.
- `config/units.csv`: added `tu_00257480,c,0x257480-0x258A10,,,` right after the `ItemModel`
  row. It has no data columns: the unit's `.rodata` (0x389D80-0x38AD40), `.data`
  (0x36C6C0-0x36C708), `.sbss` and `.bss` stay in the asm data, as batch 98 planned.
- `tools/promote.py`, then `git rm` of `staging/tu_00257480.c` and
  `staging/nonmatching/tu_00257480/func_00257A50.c`.
- The parked file `nonmatching/tu_00257480/func_00257A50.c` now has the re-run line
  `tools/dk.sh python3 tools/mwcc_try.py src/tu_00257480.c --variants nonmatching/tu_00257480/func_00257A50.c --diff`.
- Header `include/tu_00257480.h` has the five functions effect.c calls: func_00257940,
  func_00258710, func_00258760, func_002588C0 and func_00258940.
  - **func_00258710 takes `u32 k`.** effect.c had `int k`, but the definition tests k with
    `sltiu`. effect.c's caller still matches with the u32 prototype.
  - The guide's headers table has a row for it.
- The static func_00257520 is called only by the parked asm 0x257A50. MWCC still emits it, and
  the asm `jal` links to it: sha1 OK at the first build.
- Batch 98's idioms were copied into guide §6, in the block "tu_00257480".

## 2. font.c glyph draws

All five share:
- the inline `fn_tex(rec, code, n)`, which picks the texture handle;
- the macro `FN_GLYPH_UV(rec, code, u, v)`, which gives the texel corner;
- the screen macros `FN_SY`, `FN_Y` and `FN_X`.

| address | size | runs | what made it match |
|---|---|---|---|
| 0x144830 (mode 0) | 0x400 | 4 | `FN_GLYPH_UV` first, then `n = rec->cols * rec->rows; tex = fn_tex(...)`. Declaration order fs, code, rec, u, v, n, tex, p. p[7] reads through `c->rec` |
| 0x144C30 (mode 1, shadow) | 0x430 | 11 | `n = c->rec->cols * c->rec->rows`: the original computes the product again (expression CSE runs before load CSE). `int i;` before u / v. In the loop x is assigned before y. `(int)c->col[0].a` |
| 0x144340 (mode 2, gouraud) | 0x4F0 | 6 | u32 u / v (`dsrl32`). `code = c->code; rec = c->rec;` again after func_00105C70: the original reloads them, with no s-register. Without the reassignment it used `div` and reloaded per branch. `c->w + *(volatile int *)&c->x` for the register order of the add |
| 0x145060 (mode 3, glow) | 0xBD0 | 1 | Built from 0x144C30 / 0x145C30's lessons. p[4] of the third sprite is stored twice in the original, so it is written twice |
| 0x145C30 (mode 4, outline) | 0x6A0 | 11 | `.data` offsets `D_00361EA0[8]` (`FnOfs {int x, y;}`), loop `for (i = 0, o = D_00361EA0; ...)`. The final sprite's UV is `(int)(((u32)u << 4) \| 8)`, so it is not the loop's hoisted stack copy. `*(volatile int *)&c->w + (c->x + 1)` |

About 33 compile runs in all.
- 0x144C30 and 0x145C30 used 11 runs each. Both are below the large cap of 12, but most of
  those runs went on the register order of single additions.

The idioms are in guide §6, in the block "font glyph draws (batch 99)".

## 3. What remains

- **font.c**: nothing. All 17 functions are C.
- **tu_00257480**: only the parked func_00257A50 (99.4%, the stack slot of parameter pb).
- **StateShop 0x2DD770** (0xD40, 88 `jal`s): only looked at. Findings for the next attempt:
  - Its switch on `D_0039C74C` (cases 0-9) uses `jtbl_0038ECE0`. That address is below
    StateShop's units.csv `.rodata` start, 0x38ED10. file_map has StateShop.c's `.rodata`
    from 0x38EC50, so C needs the range widened (check it with `tools/rodata_range.py`).
  - Every `func_00244890` call sets `t0 = 0x1000`, so SeManager.h's 5-argument prototype fits.
  - It reads many externs that are not declared yet: D_005C1CD5 / D6 / DA / DB / DC / F7,
    D_00398E00, D_004E584C, D_004E0FF9, the string pointers D_00389708-D_00389718, and the
    D_005EC680 members 0x14E / 0x188.
  - Most of its callees are C already: SceneCharaSel's func_002ADEE0, 002AD520 / 730 / 940,
    002AF320, 002AF4B0; SceneMugenSel's func_00325920 / 940 / 980 / A70, 00326E20 / EE0,
    00327010.
  - m2c draft: `scratch_99/m_dd770.c`.
- **SceneCharaSel 0x2AC6E0** (0xE40): only looked at. Besides the macro-mode VU0 matrix
  multiply (`lqc2` x 5, `vmulax` ... `vmaddw`, `sqc2`), it has:
  - a VU0 micro call: `qmtc2.ni $t1, $vf1; vcallms 0x0; qmfc2.i $t1, $vf1`;
  - two `madd.s`;
  - about 20 byte / short stack locals;
  - three stack matrices.

  It needs a `vcallms` form in `include/vu0.h` first; there is none yet.
- **ScenePreBattle 0x2D3850**: not looked at.

## For the next review

- Part 3 of item 99 is still open: 0x2DD770, 0x2AC6E0 and 0x2D3850, deferred again. 0x2AC6E0
  has been deferred since batch 81. Its `vcallms` sequence could be a small harness study first
  (an inline-asm form in vu0.h).
- StateShop's units.csv `.rodata` start (0x38ED10) is above the jump table of 0x2DD770
  (0x38ECE0). Widen the range when that function is attempted.
