# Batch 92: staging/ItemModel.c from scratch (harness only)

**Summary.** New staging file `staging/ItemModel.c` for the unit ItemModel.c, 0x254C10-0x257480,
19 functions (the file map's rows hold at both ends, see "Unit boundary"). **All 19 functions
MATCH** in the harness, **0x2870 = 10,352 bytes**, nothing parked:
- `mwcc_try.py staging/ItemModel.c --data` (live `include/`, no `-I`): 19/19, data OK for the
  "ItemModel.c" literal 0x389D10 and the jump table 0x389D20.
- `tools/verify.sh staging/ItemModel.c`: VERIFY PASS.

The two large functions were written as templates: func_00255420 (0x4A0) took 4 variant runs,
func_002561A0 (0x10E0) took 5, out of 12 each. Files: `staging/ItemModel.c` and this note.
Scratch: `scratch_b92/` (variant files and templates only, no new tool).

**The unit: the items that lie on the battlefield** (food, musou items, power-ups).
- 16 item slots `D_005A2450[16]` (`ImItem`, 0x1A0). Each holds:
  - a ModelInst whose matrix row 3 is the position (y bobs);
  - the spawn point and the ground normal for the shadow;
  - a timer that starts at 3600 frames, the kind (0x17 = none) and the alpha.
- Item models `D_005A3E50[]` (LINKDATA 1/0x392, texture 1/0x393).
- One glow effect per slot `D_005A42A0[16]` (effect.c records).
- The per-frame turn `D_005A2210` (a 2-degree rotation from vu0Micro70).
- Save records `D_005A2250[16]` (`ImSave`, 0x20). func_00257370 writes them through the save
  table in `.rodata` 0x39A27C / 0x39A2AC; func_00254E80 reads them back through func_00257410.

The functions:
- func_002550A0: pick-up test against the two players, the bob, and the fade over the last
  900 frames.
- func_00255420: draw, with view-volume clip, near hide and far fade.
- func_002558C0: the shadow quad.
- func_002561A0 (23-case jump table): applies item kind k to the character that picked it up:
  - 0..4: life;
  - 5..7: musou;
  - 8..12: timed buffs;
  - 13..16: item drops;
  - 17..19: func_001A0580;
  - 20 / 22: func_001A2C50 / func_001A32C0;
  - 21: a byte counter.

  The amounts are scaled by the character's item-count bytes `GameChara.fC5[0x1E / 0x22 / 0x26]`.

## Per-function table

Runs = `--variants` runs for the function. Every function was also in the first compile
(all drafts) and in a few `--short` compiles.

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x254C10 | 0x1E0 | 1 | the model loop's pointer IVs `e` / `m` set before the count store `D_0039C6C8 = D_0039C6CC[0]`; the source address as a block local `void *src`; slot loop `for (i = 0, p = ...)` |
| 0x254DF0 | 0x90 | 1 | the second loop's for-init `m = D_005A3E50, i = 0` (pointer first), the first loop `i = 0, p = ...` |
| 0x254E80 | 0x40 | 0 | first draft |
| 0x254EC0 | 0x110 | 1 | for-init `p = D_005A2450, i = 0` (pointer first) |
| 0x254FD0 | 0x60 | 0 | first draft, but **global** (see idiom 1) |
| 0x255030 | 0x70 | 0 | first draft (matched once 0x254FD0 was global) |
| 0x2550A0 | 0x380 | 1 | declaration order `int i; int j; ImItem *p; Chara *c;` (s-register colouring); both for-inits index first |
| 0x255420 | 0x4A0 | 4 | (template) a block-local `ImCam *c = IM_CAM;` around each vu0ApplyMatrix (idiom 7); the fade as a new `f32 a`; the alpha test as `(u8)(128.0f * a) > p->alpha ? p->alpha : (u8)(128.0f * a)` (idiom 8) |
| 0x2558C0 | 0x3D0 | 2 | `c = p->inst.f164;` converted early into its own f32, divided after the colour (idiom 4); `n = q + 16` before vu0CopyMatrix (idiom 5) |
| 0x255C90 | 0x200 | 0 | first draft (`static`) |
| 0x255E90 | 0x90 | 0 | first draft |
| 0x255F20 | 0xF0 | 1 | E80 idiom with the inline `im_set82` (idiom 6) |
| 0x256010 | 0xD0 | 1 | E80 idiom with `im_set88`; the sum first into `s16 n`, then the inline |
| 0x2560E0 | 0xC0 | 0 | first draft (`static`) |
| 0x2561A0 | 0x10E0 | 5 | (template, see below) |
| 0x257280 | 0x80 | 0 | first draft (`static`) |
| 0x257300 | 0x70 | 1 | `for (i = 0, s = D_005A2250; ...)` |
| 0x257370 | 0xA0 | 1 | for-init `p, s, i = 0` (pointers first) |
| 0x257410 | 0x70 | 1 | a copy `ImSave *q = s;` as the loop pointer (the parameter itself as IV swaps registers) |

**func_002561A0, what was needed (all at once; variant runs 1a0a..1a0e):**
- **Side setup.** `if (fg & 4) { pl = 0; ch = IM_GS->pl[pl].chara; } else if (fg & 8) ... else
  { pl = 2; ch = 0x1A; }` with `pl` an **enum** (`enum ImSide`, idiom 10), read through the cast
  view `IM_GS` (`((ImGs *)&D_004DEAB0)`).
- **Item-count bytes** read as `((GameState *)&D_004DEAB0)->chara[ch].fC5[n]` (idiom 11).
  `im_on(x)` is an inline returning `x == 0 ? 0 : (x & 0x80) == 0`.
- **Locals.** Declared in the order `fh, fl, ft` ("hlt"). `f32 v` is declared at function scope,
  and each product goes into `v` (`v = 20.0f * fh`), not `fh = 20.0f * fh` (idiom 9).
- **Case 4** has its own block `f32 t = 200.0f * fh;`.
- **Case 5 / 6 (musou):** the product first, then `old = s->f8`.
- **Cases 7 and 8..12** are written out. The repeated cases are the macros `IM_HEAL`,
  `IM_MUSOU`, `IM_TIMER` and `IM_ITEMS`; macros beat inlines in run 1a0a.
- **Pointers.** The buff timers go through a `u32 *tm`. The non-player buffs use `ImE98 *b` and
  `*(u32 *)(r->data + 0xBC) |= ...`.

## Parked

None.

## New idioms (for guide §6 at promotion)

1. **Static callee defined above its caller, inverse case.** With func_00254FD0 `static` and
   defined above 0x255030 / 0x2550A0, MWCC uses the callee's register use: the caller keeps
   values in caller-saved registers across the call. The original keeps them in s-registers, so
   **func_00254FD0 is global** although no other unit calls it. Batch 88's 0x221290 is the
   other direction: there a `static` callee was needed.
2. **for-init order decides the order of the IV set-up** (`daddu sN, zero, zero` and the
   `lui` / `addiu` of the array): `for (p = D_005A2450, i = 0; ...)` and
   `for (i = 0, p = D_005A2450; ...)` both occur in this unit. Try both whenever the two
   set-up instructions are swapped.
3. **Declaration order of the locals colours the s-registers** when several IVs are live
   (0x2550A0: `i, j, p, c`; seven orders tried, one matched).
4. **An early int -> float conversion into its own f32 variable** keeps it in an FPR until it
   is used much later (0x2558C0: `c = p->inst.f164;` at the top, `a = c / 128.0f` after the
   colour; converting at the use moves the `cvt.s.w` down).
5. **An end pointer computed before an inline-asm copy** (`n = q + 16; vu0CopyMatrix(q, m);
   PKT_SP = n;`) gives the original's `addiu` before the `lqc2` / `sqc2` block.
6. **The E80 clamp** (gauges at +0x80 of a `D_004E5BE0.e[]` record; tu_00151020.c's `E80`):
   - The pointer `s = r->data + 0x80` is taken before the flag test.
   - The sum is MIN'd into an `s16 n`.
   - The clamp and the store go in an inline that takes the **record** (`im_set82(r, n)`) and
     forms +0x80 itself. Its first read is folded into `0x80(rec)`; the other accesses go
     through a second `rec + 0x80` register.
7. **vu0ApplyMatrix with the camera global**: a block-local `ImCam *c = IM_CAM;` per call
   gives the original's register order (camera load in a0, destination in a1). With the
   global written in the call, the two argument registers are filled the other way round.
8. **`x > a ? a : x` is not `MIN(a, x)` for u8**: with the ternary written this way the
   original's `andi 0xFF` lands on the alpha; `MIN(p->alpha, x)` leaves it unmasked.
9. **f32 operand order**: a self-update `fh = 20.0f * fh` is canonicalised to `mul.s fh, const`.
   A new variable `v = 20.0f * fh` keeps `mul.s const, fh`. A new f32 variable instead of
   reusing one also swaps the f-register order.
10. **Enum-typed side variable** (batch 90's enum idiom in a new use): with `enum ImSide pl`, the
    constants 0 / 1 / 2 set in the if-chain are not propagated into `IM_GS->pl[pl]`, so the
    index is computed at run time in each branch, as in the original. With `int pl` MWCC folds
    the constant offset.
11. **A cast view keeps the field offset in the load**:
    `((GameState *)&D_004DEAB0)->chara[ch].fC5[0x1E]` gives `lbu x, 0xE3(base)`. The direct
    `D_004DEAB0.chara[ch].fC5[0x1E]` folds the offset into the `%lo` of the base address.
12. **Equality chains become range tests**: `k == 5 || k == 6` becomes `addiu -5; sltiu 2`, and
    `k == 8 || ... || k == 12` one range test. In `k == 0 || k == 1 || k == 2 || k == 3 ||
    k == 5 || k == 6` the 0..3 part stays four compares and 5 / 6 becomes the range test,
    exactly as in the original.
13. **Byte externs that the original addresses with `lui` / `%lo` must be arrays**
    (`extern u8 D_0037A30F[];`): a scalar `extern u8` is small data and goes `%gp_rel`.
14. `(f32)(u32)(u8 * u8)` gives the original's unsigned int -> float sequence. Without the `u32`
    cast the signed `cvt.s.w` is emitted.

## Promotion list

1. **`config/units.csv`**: add `ItemModel,c,0x254C10-0x257480,0x389D10-0x389D80,,` after
   `sc_sysmsg,c,0x2486C0-0x2488C0,...` and before `tu_0027C110,c,0x27C110-0x2889A0,,,` (or
   wherever address order puts it if rows were added meanwhile).
   - The rodata range comes from `tools/dk.sh python3 tools/rodata_range.py --staging
     staging/ItemModel.c`. It holds "ItemModel.c" at 0x389D10 (func_00254C10) and
     `jtbl_00389D20` (func_002561A0, 23 words), both `ok`. It ends at the file map's row end
     0x389D80, where tu_00257480's rodata starts.
   - No `INCLUDE_RODATA`.
   - rodata_range lists four externs that must stay outside the range:
     - D_00377170 (used by other units);
     - D_0037A30F / D_0037A32F / D_0037A34F (another unit's `.rodata`).
2. Then `tools/dk.sh python3 tools/promote.py ItemModel`. Every function is C, so there are no
   nonmatching files to move.
3. **Data stays extern** (`.bss` / `.sbss` from C is unsolved):
   - `.data` 0x36C570-0x36C6C0, `.sbss` 0x39C6C0-0x39C6D4, `.bss` 0x5A2210-0x5A42E0.
   - D_005A2450 is also read by tu_002B8110 and tu_0033B5C0 (both asm). No other unit uses this
     unit's data, but see "For the next review" about D_0036C630.
4. **Linkage**:
   - `static`: func_00255C90, 00255F20, 00256010, 002560E0, 00257280, 00257300, 00257410.
   - Global, with callers in other units:
     - func_00254C10, 002550A0, 00255420, 002558C0: MotionManager asm (func_00177750,
       func_00177CB0, func_00178CC0);
     - func_00254DF0, 00254EC0: MotionManager.c;
     - func_00254E80: StateBattle.c;
     - func_00255030: StateBattle.c, tu_00343F40;
     - func_00255E90: Bullet.c, sc_ctrl.c, tu_001D5280, tu_0024EDC0, tu_00343F40;
     - func_002561A0: tu_0020A1F0, tu_002413E0, tu_002B6E30, tu_002B9230, tu_002F5C40.
   - func_00257370 is global because the save table `.rodata` 0x39A27C / 0x39A2AC points to it.
   - func_00254FD0 is global on register evidence (idiom 1).
   - No pragmas.
5. **Header moves** (none needed for the build):
   - `GsPlayer` (types.h) has pads at 0x1C..0x3F. This unit's `ImPl` names them:
     - f1C: buff flags;
     - f24 / f28 / f2C / f30: buff frames;
     - f3C: s16 musou gain.

     Adding them to types.h is possible. Keep the cast view, though: `IM_GS->pl[pl]` and
     `((GameState *)&D_004DEAB0)->chara[ch]` are what matched (idiom 11). A switch to
     `D_004DEAB0.pl[pl]` must be re-checked with one compile.
   - `ImE80` has the same layout as tu_00151020.c's `E80`: a shared header type is possible
     later.
6. **Type conflicts** (each needs one verified step if a header gains the prototype):
   - **func_002EB0E0**: tu_00151020.c declares `(u8 side, int id)`. Here the first parameter
     is `int` (`r - D_004F5940`, `o->f14E`; the callee does `sltiu a0, 0x107` at entry, so it
     takes a full int). A shared prototype should be `int` with `(u8)` casts where
     tu_00151020.c needs the `andi`.
   - **func_003525B0**: `u8 *` here (as ObjAction.c, Field.c, SceneTitle.c), `int` in Stage.c
     (known conflict).
   - **func_001FA780**: `void *` here (as MotionManager.c); SecretsScene.c defines it with
     `HitObj *`.
   - **D_004F5940** (= `D_004E5BE0.e`, a second symbol): `Obj4F5940[]` here, `RecC0` in
     tu_00151020.c.
   - func_0019D730 `(int, int)` and func_001A0580 `int (int, int, int)` agree with sc_ctrl.c
     and StatePostBattle.c.
7. **Unit-private names**: all `Im*` / `IM_*` / `im_*` (grep of `include/` and `src/` clean;
   im_manager.h's `Im` / `ImRec` / `ImKey` do not clash). `PKT_SP` / `PKT32` are the same local
   macros as in Bullet.c / im_manager.c.

## Unit boundary

The file map's rows hold.
- **Start.** tu_00250FD0 (0x250FD0-0x254C10) uses only its own `.data` D_0036C550, none of this
  unit's data. ItemModel's first function 0x254C10 holds the `__FILE__` literal "ItemModel.c"
  (lines 0x5D / 0x67) and uses the unit's `.sbss` / `.bss`.
- **End.** func_00257410 uses the save records. tu_00257480's code uses only its own data
  (0x36C6C0.., 0x389D80.., 0x39C6D4.., 0x5A42E0..), none of ItemModel's.
- **Data rows.** The `.rodata` / `.sbss` / `.bss` rows match what the 19 functions use exactly.

## What remains

Nothing in the text: the unit is complete in C and ready for promotion (list above).

## For the next review

- **`.data` row vs. use.** The file map gives ItemModel `.data` 0x36C570-0x36C6C0, but this
  unit's C uses only 0x36C570-0x36C630 (D_0036C570 .. D_0036C620). The last item **D_0036C630**
  (0x90 bytes, a byte table 00 01 78 79 7A 7B 06 07 ...) is read only by **tu_001B2E80**
  (0x1B38E8). Either the row should end at 0x36C630, or ItemModel.c defines a table it never
  reads. This has no effect while `.data` stays extern; it matters once `.data` moves into C
  objects.
- **func_002EB0E0's first parameter type** (above): worth fixing when a header gains it.
- **Tool pitfall.** `rodata_range.py` reads `asm/*.s`. One run happened while the real-build
  agent's configure / split was rewriting `asm/`, and it printed "its C functions use no
  .rodata - leave the rodata column empty". A minute later it gave the range above again.
  A harness agent that gets an empty or odd result there should re-run it before trusting it.
- **Idiom 1 and batch 88's static rule** are two sides of one effect. A guide line could say:
  "a function that only this unit calls is not automatically `static`: if the callers' temps
  are in s-registers across the call, it is global".
