# Batch 268 (harness only): thirteen small rows nobody opened (queue item 268)

## Summary

- Rows: tu_001961E0, tu_00196C20, tu_00196D40 (between src/Stage.c and src/tu_00196E60.c);
  tu_001A0380, tu_001A1CA0 (before src/tu_001A1EB0.c); tu_001A7980, tu_001A7B50, tu_001A7EA0,
  tu_001A8A00 (between src/tu_001A1EB0.c and src/tu_001A9210.c); tu_001C5DE0 (between
  src/ModelManager.c and src/StateDemo.c); tu_001D5280 (after the staged tu_001D34B0);
  tu_001DD9B0 (after src/tu_001DB650.c); tu_001DE8B0 (between src/tu_001DDC50.c and
  src/tu_001DEA00.c). 41 functions.
- **35 of 41 MATCH**, 3 parked, 3 large ones not attempted (0x196450 0x640, 0x1D5310 0x430,
  0x1A7EA0 0x9C0).
- Twelve staging files committed; **staging/tu_001A0380.c is held back** (not committed, left
  in the working tree with staging/nonmatching/tu_001A0380/): both its functions are parked,
  and a staging file with no `//@` function hits the mwcc_try compile-check bug of batch 264
  (`FileExistsError: /tmp/mwcc_cc/...`, every time, not only on a cold cache), so
  tools/verify.sh would refuse it. Its two parked files are fine through `--variants`
  (tools/check_parked.sh: OK 62.2% / 71.1%). Commit it once queue item 253 step 0 has fixed
  mwcc_try (or once one of its functions matches).
- loop_guards: 0 constant-init guards in all thirteen rows. rodata: only tu_001DE8B0 has any
  (its jump table, below). No LABELS lines, no warnings; every committed file checked against
  the live include/ (no local header copies).
- Biggest win: func_001A8A00 (0x710) is tu_001A9210.c's func_001A9210 with another texture and
  its UVs - the twin search of the queue item found it (MATCH at the first compile, 452 insns),
  and func_001A9110 is func_001A9920's twin.

## Per-function table

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_001C5DE0 .. func_001C5EE0 (9) | 9 x 0x20 | MATCH | 1 | T1C5Mot record accessors (u16 f0 / f2, int of the bytes f4..fA) |
| func_001DD9B0 | 0x120 | MATCH | 3 | `for (i = 0; i < 0x70; src += 0x6C, i++)` - the increment order |
| func_001DDAD0 | 0x140 | MATCH | 2 | the same loop, pointer -> index (`d->u[j] - D_004E5BE0.unit`, -1 = none) |
| func_001DDC10 / func_001DDC20 | 0x10 / 0x30 | MATCH | 1 | empty; `func_00118BC0(D_004E5BE0.grp, sizeof(D_004E5BE0.grp))` |
| func_001DE8B0 | 0x40 | MATCH | 1 | |
| func_001DE8F0 | 0xA0 | MATCH | 2 | case 0 copies a u8 (lbu); jump table 0..8 |
| func_001DE990 | 0x40 | MATCH | 9 | only with func_001DE8F0's kind / size params as **u8** (53.3% with int, all forms + the pragma sweep) |
| func_001DE9D0 | 0x30 | MATCH | 1 | |
| func_001961E0 | 0x70 | MATCH | 3 | `func_00118E30(p++, SPR 0x770, 0x70)` - the `p++` in the argument puts the increment in the delay slot |
| func_00196250 | 0x140 | MATCH | 3 | `u32 i; for (i = k + 1; (int)i < 5; i++)` keeps the loop rolled (int i: 196 insns, unrolled) |
| func_00196390 | 0xC0 | MATCH | 2 | switch cases written ascending give the original's descending compare chain |
| func_00196A90 / func_00196AA0 | 0x10 / 0x180 | MATCH | 1 / 2 | |
| func_00196C20 | 0x120 | MATCH | 2 | Stage.c's prototype (u32 a, b, c) |
| func_00196D40 | 0x70 | MATCH | 1 | VU0 inline asm (class vu0_macro_noframe, in C as tu_001E2F60's) |
| func_00196DB0 | 0xB0 | MATCH | 2 | the asm operand list order (d, m, c, d + 0x10) decides the register colouring (83.3% in the natural order) |
| func_001A7980 / func_001A79D0 / func_001A7AA0 | 0x50 / 0xD0 / 0xB0 | MATCH | 1 | digit count, the big / small digit's UVs |
| func_001A7B50 | 0x210 | MATCH | 2 | PartsSugo6.c's PF_X / PF_Y / PS_SY; the lower corner `PS_SY(h) + PS_SY(y)` written inline (a `sy` local swaps one addu) |
| func_001A7D60 | 0x140 | MATCH | 3 | a separate `px` local, declared after `i` (`int nd; u64 *p; int i; int px;`); x itself reassigned or `x + (k - 1 - i) * w` lose |
| func_001A8860 | 0x1A0 | MATCH | 1 | the fourth texture handle (0x3F28) is fetched and not used |
| func_001A8A00 | 0x710 | MATCH | 1 | tu_001A9210.c func_001A9210's text with D_004E3078 / 0x3F5D and the UVs A88/B88/C08/D08 x 488/508/588/608 |
| func_001A9110 | 0x100 | MATCH | 1 | = tu_001A9210.c func_001A9920 |
| func_001A1E00 | 0xB0 | MATCH | 2 | `T1A1_GS->pl[pl].f3A += (u16)n` |
| func_001A1CA0 | 0x160 | parked 92.0% | 7 + sweep | see Parked |
| func_001D5280 | 0x90 | MATCH | 1 | the scratchpad LCG inline of Field.c / PartsSugo6.c, `% 1000`, four thresholds |
| func_001A0380 | 0x200 | parked 62.2% | 7 + sweep | see Parked |
| func_001A0580 | 0x5A0 | parked 71.1% | 3 + sweep | see Parked |
| func_00196450, func_001D5310, func_001A7EA0 | 0x640 / 0x430 / 0x9C0 | not attempted | - | budget; no twin in src/ for 0x1A7EA0 (textures 0x3F25..0x3F28 appear nowhere else) |

## Parked

- **func_001A1CA0** (staging/nonmatching/tu_001A1CA0/func_001A1CA0.c), 92.0%, 87 insns both:
  two temporaries of the loop's bonus-byte address swapped (base + kind / chara * 0xEC). It
  took the strength block through a pointer to e + 0x80 (`h`), the bound first
  (`h->max * 80 / 100 > h->cur`), int locals kind / need loaded in that order and
  `((u8 (*)[0xEC])((u8 *)&D_004DEAB0 + kind))[c][0xC5]`.
- **func_001A0380** (held back with its file), 62.2%: the flag word GsPlayer +0x1C is kept as
  an address register from the GameState base in the original; everything else matches.
- **func_001A0580** (held back with its file), 71.1% with `#pragma opt_arithtransformation off`
  (66.9% without): the level copy spilled to the stack in the original (frame 0xB0 vs 0xA0),
  the item byte read fresh four times (no CSE), `p ? 1 : 0` branchy.

## New idioms (for guide §6 at the promotion)

- *A callee's narrow parameter types fix the caller's argument loads*: func_001DE990 calls
  func_001DE8F0(&t, c + q[7] + 7, c[7], q[7]); the original's load order / registers came only
  once func_001DE8F0 took `u8 a, u8 b` (with int: 53.3% whatever the caller looked like).
- *`p++` as a call argument* puts the pointer increment into the jal delay slot
  (func_001961E0: `func_00118E30(p++, ...)` with a 0x70-byte record type).
- *`(int)i < 5` on an u32 i keeps a short loop rolled* where int i unrolls it (func_00196250).
- *VU0 inline asm: the operand list order is the register order* - func_00196DB0 matched with
  `"r"(d), "r"(m), "r"(c), "r"((u8 *)d + 0x10)`.
- *A twin with other constants*: func_001A8A00 = tu_001A9210.c func_001A9210 except the texture
  (pack, id) and the UV rows / columns; look for a same-size function that calls the same
  helpers before drafting a large GS-packet writer.
- *Two stores of one expression*: func_001A7B50's second XYZ needs `PS_SY(h) + PS_SY(y)` written
  out again, not a `sy` local (the local swaps the addu operands).

## Promotion list: staging/tu_001961E0.c

- Row 0x1961E0-0x196C20, 6 functions; 5 C, func_00196450 (0x640) asm. No .rodata / data.
- Prototypes: Stage.c declares func_00196A90 / 6250 / 6450 / 6AA0 as here. func_001961E0 is
  `void func_001961E0(T196R70 *p, u32 n)` (only this row calls it).

## Promotion list: staging/tu_00196C20.c

- Row 0x196C20-0x196D40, 1 function, C. No data. Stage.c's `void func_00196C20(u32 a, u32 b,
  u32 c)` is the one used.

## Promotion list: staging/tu_00196D40.c

- Row 0x196D40-0x196E60, 2 functions, C. No data.
- **Callers disagree**: StgTexture.c declares `void func_00196DB0(StBox *d, Obj70 *o, void *s)`,
  the file has `void *` for all three (pointer types only; take StgTexture's at the promotion).

## Promotion list: staging/tu_001A1CA0.c

- Row 0x1A1CA0-0x1A1EB0, 2 functions: func_001A1E00 C, func_001A1CA0 parked (asm). No data.
- Callers: only tu_001D34B0's func_001D37B0 (asm in staging/tu_001D34B0.c) - no C prototype yet.

## Promotion list: staging/tu_001A7980.c

- Row 0x1A7980-0x1A7B50, 3 functions, C. No data. tu_002C2160.c / tu_0030BFF0.c declare
  `int func_001A7980(int v)` and `void func_001A7AA0(int d, u64 *p)` as here.

## Promotion list: staging/tu_001A7B50.c

- Row 0x1A7B50-0x1A7EA0, 2 functions, C. No data. PartsSugo6.c's func_001A7D60 prototype
  (9 ints) as here; func_001A7B50 is `void (u64 *p, int d, int x, int y, int z, int w, int h,
  int alpha)` (only func_001A7D60 calls it).

## Promotion list: staging/tu_001A7EA0.c

- Row 0x1A7EA0-0x1A8A00, 2 functions: func_001A8860 C, func_001A7EA0 (0x9C0) asm. No data.
  types.h's func_001A8860 prototype as here (the last parameter named a, there k).

## Promotion list: staging/tu_001A8A00.c

- Row 0x1A8A00-0x1A9210, 2 functions, both C. No data. types.h's func_001A9110 as here.

## Promotion list: staging/tu_001C5DE0.c

- Row 0x1C5DE0-0x1C5F00, 9 functions, C. .data 0x364790-0x364A80 (D_00364790, the file
  map's row) stays as it is in the build (extern in C: it is game data).
- MotionManager.c declares 5DE0 / 5E00 as u16 and 5E20 / 5E40 / 5E60 as int - as here.

## Promotion list: staging/tu_001D5280.c

- Row 0x1D5280-0x1D5740, 2 functions: func_001D5280 C (static candidate: only func_001D5310
  calls it), func_001D5310 (0x430) asm. No data.

## Promotion list: staging/tu_001DD9B0.c

- Row 0x1DD9B0-0x1DDC50, 4 functions, C. No data. tu_001BF8E0.c's four declarations as here.

## Promotion list: staging/tu_001DE8B0.c

- Row 0x1DE8B0-0x1DEA00, 4 functions, C. **.rodata 0x37AF20-0x37AF50** (jtbl_0037AF20,
  func_001DE8F0's switch; rodata_range: units.csv column 0x37AF20-0x37AF50).
- **Callers disagree**: im_manager.c:118, tu_001DEA00.c:180, tu_001E2F60.c:248 and
  tu_0027B5C0.c:100 declare `u8 *func_001DE8F0(void *dst, u8 *p, int a, int b)`; it must be
  `u8 a, u8 b` (func_001DE990 matches only so). The callers' code with u8 parameters needs the
  real build's check (they pass bytes, so it should not change). types.h:788
  `f32 func_001DE990(u8 *cmd)`, tu_001DEA00.c:191 `int func_001DE9D0(int n)` and StateBattle.c
  `void func_001DE8B0(void)` as here.

## Promotion list: staging/tu_001A0380.c (held back, not committed)

- Row 0x1A0380-0x1A0B20, 2 functions, both parked. Data: D_0037A34F, D_0037A2B7 (.rodata bytes
  of another unit, as ItemModel.c) and the level table at D_00378680 + 0x1D28 (a T1A0Tbl view)
  extern. ItemModel.c / StatePostBattle.c's `int func_001A0580(int p, int n, int f)` as here.

## Unit boundary: tu_001961E0

- **Stage.c's tail** (probably): only Stage.c calls func_00196250 / 6450 / 6A90 / 6AA0, with
  the prototypes it declares, and the functions work on Stage.c's scratchpad stage area
  (0x770 .. 0x870: the 0x100 header at 0x770, the block pointers 0x7F0 .. 0x82C, the buffers
  0x7E0). Kept as its own staging file (the row) - joining it to Stage.c is the real-build
  lane's decision.

## Unit boundary: tu_00196C20

- **Stage.c's tail** too: only Stage.c's func_00194420 calls it, and it fills the scratchpad
  words 0x814 / 0x818 / 0x81C that Stage.c's func_00194640 / 0x194650 / 0x194660 return. With
  tu_001961E0 it is probably one block at Stage.c's end.

## Unit boundary: tu_00196D40

- Own file or the head of src/tu_00196E60.c: func_00196DB0 is called by StgTexture.c only
  (func_00196D40 only by func_00196DB0), not by Stage.c; tu_00196E60.c also includes vu0.h.
  No call links it to Stage.c's tail, so kept apart.

## Unit boundary: tu_001A1CA0

- Own file (the row): its only caller is tu_001D34B0's func_001D37B0 (far away); it works on
  GameState pl[].f34 / f38 / f3A and the battle entries D_004E5BE0.e[k]. The row before it,
  tu_001A0B20, was not part of this item; src/tu_001A1EB0.c after it is the game-state reset
  file and does not call it.

## Unit boundary: tu_001A7980

- Probably **one file with tu_001A7B50** (and maybe tu_001A7EA0 / tu_001A8A00): func_001A7D60
  (tu_001A7B50) calls func_001A7980, func_001A7B50 calls func_001A7AA0; all four rows are 2D
  parts on the common texture pack D_004E3070 / 3078. Kept as the file map's rows.

## Unit boundary: tu_001A7B50

- See tu_001A7980: number drawing that uses tu_001A7980's digit helpers.

## Unit boundary: tu_001A7EA0

- Own row (the scroll bar, called from ScenePreBattle.c, tu_002BBF00, tu_002C2160,
  tu_002ED2E0); same packet scheme as tu_001A8A00 (n packets, the first one handed to a filler).

## Unit boundary: tu_001A8A00

- Probably **the head of src/tu_001A9210.c** (the window frames): func_001A8A00 / func_001A9110
  are line-for-line twins of that file's func_001A9210 / func_001A9920 (same size 0x710 /
  0x100), and they sit right before it. Kept as its own staging file; the join is the
  real-build lane's decision.

## Unit boundary: tu_001C5DE0

- **ModelManager.c's tail** (probably): the same accessor shape as ModelManager.c's last
  functions (accessors of D_003636B0 / D_00363AB0), and its .data row 0x364790-0x364A80 comes
  right after ModelManager's .data (0x3636B0-0x364790). Callers are MotionManager.c (most),
  StateBattle.c, tu_0024A750, tu_0024BF70, tu_0016BB80, tu_00167600, tu_00212E40.

## Unit boundary: tu_001D5280

- Own row, as batch 264 decided for its neighbour tu_001D34B0: func_001D5310 is called from
  tu_001652F0.c and tu_001D5740.c (func_001D8280), func_001D5280 only from func_001D5310. It may
  belong with tu_001D5740's battle helpers, but nothing links it to tu_001D34B0.

## Unit boundary: tu_001DD9B0

- **tu_001DB650.c's tail** (probably): the group pool D_004E5BE0.grp (Rec6C = tu_001DB650.c's
  TdbGrp) saved / loaded / cleared for tu_001BF8E0.c, the same shape as staging/tu_00180FF0.c
  after tu_0017DAE0. Kept as its own staging file.

## Unit boundary: tu_001DE8B0

- Split: func_001DE8B0 (event end: BGM volume back, the event bit of D_004E2F70 cleared) fits
  tu_001DDC50.c's event side records; the other three are tu_001DEA00.c's argument readers
  (the event script; tu_001DEA00.c declares them). Most likely the head of src/tu_001DEA00.c
  with func_001DE8B0 as tu_001DDC50.c's last function, but one row of four (as the file map
  has it) is also possible - the real-build lane decides. The row's .rodata is the jump
  table 0x37AF20-0x37AF50 (func_001DE8F0's).

## Unit boundary: tu_001A0380 (held back)

- Probably one file with the rows before it (tu_0019E2E0, tu_0019F230): func_001A0580 calls
  func_0019E2E0, func_0019F230 and func_0019DA50 (tu_0019D020.h). The character growth: the
  experience pool, the level-up and its rewards.

## What remains

- staging/tu_001A0380.c (held back, 2 parked) - commit after the mwcc_try fix.
- Not attempted: func_00196450 (0x640, staging/tu_001961E0.c), func_001D5310 (0x430,
  staging/tu_001D5280.c), func_001A7EA0 (0x9C0, staging/tu_001A7EA0.c).
- Parked: func_001A1CA0 92.0% (the closest), func_001A0380 62.2%, func_001A0580 71.1%.

## For the next review

- Boundaries above (Stage.c tail x2, ModelManager.c tail, tu_001DB650.c tail, the
  tu_001A9210.c head, the tu_001DE8B0 split).
- The func_001DE8F0 prototype (int -> u8) in four C units.
- The mwcc_try compile-check bug blocks a staging file whose functions are all parked
  (staging/tu_001A0380.c here, staging/tu_0033A640.c in batch 264).
