# Batch 222 - tu_0034D1E0 from scratch (staging, harness only)

## Summary

New unit tu_0034D1E0 (0x34D1E0-0x3524F0, 25 functions): the page drawing of the treasures
state (StateTreasures.c is the only outside caller). Written as `staging/tu_0034D1E0.c`.
**21 of 25 functions MATCH** in the harness (0x2AA0 of 0x5310 bytes): all 17 functions under
0x400 and the four "smallest large" ones of the queue item (0x350730, 0x351E80, 0x34FAA0,
0x34E960). Nothing is parked. The four big ones stay `asm` as the queue item says (not
started): 0x34D1E0 0xD10, 0x34DEF0 0x780, 0x34FF80 0x7B0, 0x351000 0xC30.

Final check against the live `include/` (no scratch copy): 21/21 MATCH, every data chunk OK
(`.sdata` 0x39C318 size 8, `.rodata` 0x399FF0 "%d", 0x39A190 "?????", 0x39A198 "%s", the two
jump tables 0x39A1A0 / 0x39A200, `.data` 0x36FD00 size 0x3C).

## Per function

| func | size | result | runs | note |
|---|---|---|---|---|
| 0x34D1E0 | 0xD10 | asm | - | not started (queue: too large) |
| 0x34DEF0 | 0x780 | asm | - | not started |
| 0x34E670 | 0xF0 | MATCH | 1 | 9 packets of one texture, func_0034DEF0 |
| 0x34E760 | 0x150 | MATCH | 1 | four images through lerp[5..8] |
| 0x34E8B0 | 0xB0 | MATCH | 2 | `s16 r[4]` before `u8 t[8] = {...}` (stack slots); .sdata template |
| 0x34E960 | 0x500 | MATCH | 4 | page 0, FPU; see idioms 3, 7, 8 |
| 0x34EE60 | 0x260 | MATCH | 2 | font stores: C0 before C4 |
| 0x34F0C0 | 0x230 | MATCH | 2 | same; `"%d"` literal |
| 0x34F2F0 | 0xD0 | MATCH | 1 | |
| 0x34F3C0 | 0x3F0 | MATCH | 4 | two-definition bit local `h = 0; h = ...;` |
| 0x34F7B0 | 0x200 | MATCH | 3 | `for (i = 0, n = 0; i < k; i++)` |
| 0x34F9B0 | 0xC0 | MATCH | 3 | cast view T34D_GS (offset in the displacement) |
| 0x34FA70 | 0x30 | MATCH | 1 | |
| 0x34FAA0 | 0x4E0 | MATCH | 1 | page 4 entry card; idiom 1 again (t34d_row_chr) |
| 0x34FF80 | 0x7B0 | asm | - | not started |
| 0x350730 | 0x400 | MATCH | 1 | idioms 1, 2 |
| 0x350B30 | 0xE0 | MATCH | 8 | idiom 3 (was 76.4% / 92.7% with a pragma) |
| 0x350C10 | 0x3F0 | MATCH | 1 | sprite macros T34D_X / T34D_Y |
| 0x351000 | 0xC30 | asm | - | not started |
| 0x351C30 | 0x1C0 | MATCH | 5 | idiom 4 |
| 0x351DF0 | 0x30 | MATCH | 1 | |
| 0x351E20 | 0x30 | MATCH | 1 | |
| 0x351E50 | 0x30 | MATCH | 1 | |
| 0x351E80 | 0x4A0 | MATCH | 8 | idioms 5, 6; .data template ids[15] |
| 0x352320 | 0x1D0 | MATCH | 3 | `int n = cur < 0xE ? cur : cur + 1;` |

## Parked

None. (func_00350B30 was parked at 92.7% during the batch and unparked when idiom 3 matched
it; its parked file was removed again.)

## New idioms

1. *A switch that maps a value, with an empty case 0 and `a0 = 0` in the delay slot of the
   range test*: an inline with an int result variable set to the default first,
   `static inline u8 t34d_chr(int k) { int m = 0; switch (k) { case 0: m = 0; break; ... }
   return m; }`. Returns in the cases give 77.7% (0x350730; the same form in 0x34FAA0,
   t34d_row_chr).
2. *One value tested before the jump table* (`bne s0, 0x1A` ahead of `sltiu 0x1A`): the caller
   tests it outside the inline, `if (k == 0x1A) n = 0x18; else n = t34d_chr(k);` (the ternary
   97.6%).
3. *A constant-bound loop guarded twice* (`slti at, i, 0x36; beqz` before and after the
   init of the second IV): the guide's `i = 0; if (n > 0) { for (; i < n; ...` form also works
   with a constant bound when the counter is the enum of rule (A):
   `T34DIdx i; i = 0; cbp = 0x2540; if (i < 0x36) { for (; i < 0x36; i++) ...` (0x350B30;
   the plain for 76.4%, `cbp = 0x2540` inside the if 92.7%, an int counter 40-44%). The hoisted
   `b + 0x10` there came with ScenePreBattle.c's u32-index inline,
   `t34d_img(b, (CpEnt *)((u8 *)b + 0x10), i)`. 0x34E960 has the same double guard with a
   variable bound (`i = 0; if (cnt > 0) { for (; i < cnt; i++)`).
4. *A u8 parameter masked again at a call* (`andi t2, s0, 0xFF` for an argument after the
   argument moves): an int copy after the first call, `n = cur;`, the bit test on n, and
   `(u8)n` as the argument (0x351C30; the plain `cur` 97.3%; with a `u8 id` prototype also
   MATCH, but the definition in tu_002ED2E0.c has `int id`).
5. *A u8 parameter and a later value in swapped s7 / fp*: an int copy declared FIRST and
   assigned right after the later value, `int al; ... tex = func_00107000(...); al = alpha;`
   (0x351E80: alpha s7, tex fp as in the original; the copy declared last, a `u8` copy, the
   copy assigned before tex, an `int alpha` parameter: 93.5-98.0%).
6. *A grid of IVs written out*: `py = y; for (i = 0, base = 0; i < 5; i++) { px = x; for (j =
   0; j < 3; j++) { ... px += 0x48; } base += 3; py += 0x36; }`, the second loop advancing
   the parameter itself (`y += 0x36; base += 3;` in that order) and reading `ids[base + j]`
   (0x351E80: 85.1% with `i * 3 + j` / `y + i * 0x36` expressions).
7. *Float clamp with the trunc in both arms* (`c.le.s 18, fx; bc1t; b; trunc` /
   `mov.s; trunc`): `fx = 18.0f > fx ? fx : 18.0f; x = fx;` (0x34E960; `MIN(fx, 18.0f)`
   99.4% with c.lt / bc1f, the other ternaries 98.7%, `if` forms 97.2%).
8. *`srl` / `sltiu` on a counter and the unsigned int-to-float path of `W.f344 - i * 2`*: the
   .bss field is `u32` (0x34E960). A `u16` field (TexInfo w) converts to float through the
   unsigned path by itself; `-ti->w` is signed.
9. *The four zero bytes before a jump table* (splat shows `.asciz ""` after "%s") are the
   16-byte alignment of the jump table, not a literal of the function.
10. *The text buffer of func_00120820 / func_001471D0*: `u8 buf[0x108]` (char needs casts);
    `int tw; int th;` in that order gives the original's 0x19C / 0x198 slots (the other order
    96.8%).

## Unit boundary

Report only (`NEEDS FABLE: yes - boundary`).

- **Before**: tu_0034CB00 (2 functions; called by StatePreBattle.c and tu_0023C8C0),
  tu_0034B300 (8; StatePreBattle.c, tu_0023C8C0, internal), tu_0034A6A0 (6; effect.c,
  tu_0025CDA0, internal). None of them calls into tu_0034D1E0 or is called by it, and no data
  of theirs is used here (tu_0034CB00's .bss ends at 0x5F3EB0, where this unit's work block
  starts; only this unit uses 0x5F3EB0-0x5F4204). Separate units (pre-battle and effect code),
  not part of this file.
- **After**: tu_003524F0 (5; saveload.c, Field.c, Stage.c, SceneTitle.c and more),
  tu_00352660 (1; StateConfig.c, StatePostBattle.c, tu_0015FFD0), tu_00352680 (6; effect.c,
  ItemModel.c, tu_00167600, tu_001D5740, tu_0024DAA0). No link to this unit. Separate.
- **The .rodata row is too long**: the file map gives tu_0034D1E0 0x399F50-0x39B568, but its
  last own item is jtbl_0039A200 (to 0x39A268, padded to 0x39A270). D_0039A270 / D_0039A2A0
  are used by tu_003524F0 (func_003525E0 / func_00352620), so tu_003524F0's .rodata starts at
  0x39A270; D_0039A2D0 .. D_0039B330 have no users found, D_0039B550 is used by Field.c /
  MiniMap.c, D_0039B568 by tu_00352ED0.

## Promotion list

- **units.csv**: `tu_0034D1E0` code 0x34D1E0-0x3524F0. Data the C file emits itself: .sdata
  0x39C318-0x39C320 (func_0034E8B0's `u8 t[8]` template), .data 0x36FD00-0x36FD40
  (func_00351E80's `int ids[15]` template, 0x3C + pad), .rodata D_00399FF0 ("%d"),
  D_0039A190 / D_0039A198 (strings of func_0034FAA0) and jtbl_0039A1A0 / jtbl_0039A200.
  `tools/rodata_range.py --staging` gives only 0x399FF0-0x39A000, because the shared table
  D_0039A000 (StateTreasures.c reads it, func_001EED10) and D_0039A0B0 / D_0039A140 /
  D_0039A14C stand between those items (the last two are used only by the asm func_0034FF80).
  So the .rodata column needs a decision: a split row, or D_0039A000 .. D_0039A14C defined in
  this C file (then StateTreasures.c keeps its extern), or the asm functions first.
  Before 0x399FF0 the row holds the asm functions' data (jtbl_00399F50 of 0x34D1E0,
  D_00399FC0 .. D_00399FD4 of 0x34DEF0).
- **.bss**: one struct `T34DWork D_005F3EB0` (0x354 bytes, extern in the file); StateTreasures.c
  reads its busy flag as `D_005F41F8`.
- **Header for StateTreasures.c** (it declares the 13 functions it calls locally): the
  prototypes in the staging file; differences: StateTreasures.c passes `TrList *` where the
  unit has `int *l` (0x34F3C0, 0x350730, 0x351DF0, 0x351E20, 0x351E50) and `void *` where it
  has `CpBuf *`.
- **static candidates** (called only inside the unit): 0x34DEF0, 0x34E670, 0x34EE60,
  0x34F0C0, 0x34F2F0, 0x34F7B0, 0x34F9B0, 0x34FAA0, 0x34FF80, 0x350C10, 0x351000, 0x351E80.
  Left non-static in the staging file.
- **include/ candidates**: `func_0030C740(int x, int y, int w, int h, int z, int a)` is now
  declared locally in three units (tu_002BBF00.c, tu_002F9D10.c, this one) - types.h.
  `func_00315300` is declared `(int b, ...)` in ScenePreBattle.c and defined `(void *b, ...)` in
  tu_00310490.c; this file uses the definition's form. `extern u8 D_004E187F[]` (another
  bit array of the game state) is new.

## What remains

- 0x34D1E0 (0xD10): the page change set-up, a switch over 0x1C pages (jtbl_00399F50), sets
  all 18 interpolators, W.f344 = 0, W.busy = 1, the blink object (func_0030C190) and
  func_002F9D10(k).
- 0x34DEF0 (0x780): fills the 9 packets of func_0034E670 from the records D_00399FC0
  (0x18 stride, indexed by k).
- 0x34FF80 (0x7B0): page 4's card; texture of image 0x2F (the same load as 0x351E80),
  D_0039A000 / D_0039A140 / D_0039A14C, func_0034E670 and func_0034F7B0.
- 0x351000 (0xC30): page 5's grid; func_00350C10 sprites, the work block's textures.

## For the next review

- Boundary: the .rodata row ends at 0x39A270 (see above); the neighbours are separate units.
- The .rodata column decision of the promotion list.
- Idiom 3 may fix other parked loops with a doubled constant guard (enum counter plus
  `if (i < N) { for (; i < N; ...`).

## Commands

```
tools/dk.sh python3 tools/loop_guards.py --unit tu_0034D1E0
tools/dk.sh python3 tools/users.py --unit-funcs tu_0034D1E0
tools/dk.sh python3 tools/mwcc_try.py staging/tu_0034D1E0.c --data
tools/dk.sh python3 tools/gen_variants.py scratch_222/t_X.c NAME='*' -o scratch_222/v_X.c
tools/dk.sh python3 tools/mwcc_try.py staging/tu_0034D1E0.c --variants scratch_222/v_X.c
tools/dk.sh python3 tools/pragma_variants.py scratch_222/v_X.c -o scratch_222/p_X.c --set core
tools/dk.sh python3 tools/rodata_range.py --staging staging/tu_0034D1E0.c
tools/dk.sh python3 tools/users.py D_0039A270 D_0039A2A0 D_0039B550
```
