# Batch 62: staging/ScenePreBattle.c, next group (harness only)

**Summary.** `staging/ScenePreBattle.c` (ScenePreBattle.c, text 0x2CDB80-0x2DB8E0, 51 functions)
went from 26 to **33 of 51 functions MATCH** in the harness (12,000 -> 19,600 of 56,672 bytes):
+7 functions, +7,600 bytes - func_002D4CE0, func_002D5160 (the sibling pair, one macro
`PB_SLIDE`), func_002D13E0, func_002CF960, func_002DAF80, func_002D6170, func_002D21C0. Three more
parked: func_002D9EA0 (92.3%, 8 runs), func_002D48F0 (on sight, 49.0%: the .data template double
copy), func_002D1A40 (33.9%, 4 runs). The queue item's list was done in order (0x2D4CE0 / 0x2D5160,
0x2D9EA0, 0x2D13E0, 0x2CF960, 0x2D48F0, 0x2DAF80), then the next smallest of "what remains"
(0x2D6170, 0x2D21C0, 0x2D1A40) up to the cap (~28 small-equivalents). Harness only: no `ninja` /
`configure.py`, nothing under `src/`, `include/`, `config/`.

`tools/dk.sh python3 tools/mwcc_try.py staging/ScenePreBattle.c --short --data` -> `33/33 match`,
no data items (the object still emits no data), exit 0. Re-checked after batch 60's header moves
(types.h now has `D_004E2FAC` / `D_00378680` with the same types as the local copies here).

Scratch: `scratch_pb62/` (git-ignored): `f_*.txt` asm listings, `gen_*.py` variant generators
(each writes one `--variants` file from the staging function plus text replacements), `v_*.c`
variant files, `hdr_*.txt` parked headers. batch 61's `scratch_prebattle/apply.py` (put variant
NAME into the staging file) and `park.py` (move a tagged function to
`staging/nonmatching/ScenePreBattle/` with a header, leave the placeholder) were reused unchanged
(run them through `tools/dk.sh python3`).

| addr | size | result | runs | what made it match |
|---|---|---|---|---|
| 0x2D4CE0 | 0x480 | MATCH | 1 (with 0x2D5160's form) | `PB_SLIDE` with the sel[0] / sel[1] select (flag 2) |
| 0x2D5160 | 0x420 | MATCH | 9 | `PB_SLIDE`: loop inside `if (n > 0)` with `int i = 0` (idiom 2), row pointer `PbPos *q = &t[i]` (idiom 3), pack entry table `PB_ENT(b)` cast (idiom 1) |
| 0x2D13E0 | 0x3E0 | MATCH | 3 | `if (D_004E2DC0[0] != 2) {..} else {..}`; a texture-id local of its own (idiom 8); the packet inputs read into block locals in the original's load order (idiom 9) |
| 0x2CF960 | 0x3E0 | MATCH | 4 | inline `pb_img(b, e, u32 i)` (idiom 4); `e = PB_ENT(a);` assigned after the two loads and `e = PB_ENT(b);` before the last loop (idiom 5); `ch * 4 + 0x81 + j`; stg_cur() + `D_004DEAB0.f4310` re-read (batch 61's func_002CF860 form) |
| 0x2DAF80 | 0x410 | MATCH | 2 | `int m = c % 4;` with `(u8)m` at both uses (idiom 6); `func_0019D260(buf, q->f0)` (idiom 16) |
| 0x2D6170 | 0x4A0 | MATCH | 1 | five .data int templates `PbI7 lb = *(PbI7 *)D_0036D490;` .. in stack order (idiom 13) |
| 0x2D21C0 | 0x4A0 | MATCH | 4 | `x + w * i` / `(i) * w + w + x` (two IVs, idiom 10), `h + y`; the second loop `for (i = n; i < 8; i++)` without an `if` (idiom 11); first loop's packet in a block-local `u64 *q`, second loop's in the function's `p` (idiom 12) |
| 0x2D9EA0 | 0x3E0 | **parked** 92.3% | 8 (cap) | tail register colouring (below) |
| 0x2D48F0 | 0x3F0 | **parked** 49.0% | 1 | on sight: .data template double copy (below) |
| 0x2D1A40 | 0x4B0 | **parked** 33.9% | 4 | tile-block schedule (below) |

## Types and declarations added (all in the staging file)

- `PbItem` (0x13 bytes, `u8 id` first; copied by value = MWCC's `lb`/`sb` byte loop) and the
  GameChara view `PbChara` (`int f24` at 0x24, `u8 f28` level, `PbItem f2C[8]` at 0x2C, `u8 fC4`
  the selected record at 0xC4); `PbGs.chara[]` is now `PbChara` (types.h GameChara has `u8 f2C`).
- `PbMine` (the 0x43D0 per-player {f0, f4}; was an anonymous struct in PbGs), `PbInfo.f4` (stage
  image of LINKDATA file 0x31), `PbTile` (.data D_0036D230[12], 0x28 bytes), `PbMat` (4 QVec),
  `PbI5` / `PbI7` (template copies).
- `PB_ENT(b)` + `static inline void *pb_img(CpBuf *b, CpEnt *e, u32 i)` next to the GS macros.
- **Retyped (same code, all still MATCH):** the first parameter of func_002D9870 / 0x2D9B60 /
  0x2DAD00 / 0x2DB390 is `CpBuf *pk` (was `int x`: it is the image pack func_002D4CE0 / 0x2D5160
  index); the prototypes of func_002D6170 / 0x2D6610 / 0x2DAF80 take `CpBuf *pk` first (unused in
  0x2D6170 / 0x2DAF80). func_002DAF80's parameters are `(pk, a, b, x, y, k, p)`.
- New externs: `D_0038E9B0` ("ScenePreBattle.c", this unit; its only user is func_002CF960),
  `PbPos D_003983F0[]` (another unit's .rodata icon table {u, v, texture}, 6 users in 6 units, the
  others asm), `char *D_0037F7F0[]` (another unit's .rodata, tu_00315390 too), .data templates
  `D_0036D230` / `D_0036D450` / `D_0036D490` / `4B0` / `4D0` / `4F0` / `510` / `D_0036D5D8` (all in
  this unit's .data row 0x36D100-0x36D620, kept extern).
- New prototypes (owners asm, widths from the callees' entry): func_00104B00 / func_00104E20 /
  func_00107000 (same as SceneChapterTitle.c / cmnparts.c / PartsSugo6.c), func_00313070 (`u8` 8th
  parameter: `andi s7` at entry), func_0031B040, func_0030B750, func_0030B420, func_0019D260 (two
  parameters), func_0019D370, func_001A5660 / 5740 / 5820 / 5900, func_003165C0 / func_00316A80
  (`CpBuf *`, `void **` tables first; used by the parked 0x2D9EA0 only), func_002D2CF0 (this unit,
  asm), func_00205BD0 / func_00205D80 / func_00205DC0 (parked 0x2D48F0 only).

## Parked (staging/nonmatching/ScenePreBattle/)

- **func_002D9EA0** (0x3E0) 92.3%, 22 bad: everything up to the PL(24) call is exact; the tail
  (`d || W.done`, the cursor record copy, func_00316A80) has the bool in a0 / pl->chara in a2 /
  cur in v1 where the original has v1 / a0 / a3, so cur is clobbered by the copy loop counter and
  re-read (2 extra instructions). The head needed `int ch = pl->chara;` for sel and loop 1 and the
  record address as `*(PbItem *)(n * 0x13 + (u32)&PGS->chara[ch] + 0x2C)` (idiom 14). 8 runs,
  ~60 forms (file header).
- **func_002D48F0** (0x3F0) on sight, 49.0%: the 4 x 4 template D_0036D450 is copied to the stack
  three times (4 x lq/sq plus a second sq of row 0, lwc1/swc1 of rows 1-3, lwc1/swc1 of all 16) -
  the guide's unsolved double-copy class (section 7). The rest of the draft is believed right.
- **func_002D1A40** (0x4B0) 33.9%: structure exact (the 12 packets, the `bnez flip` to a mirrored
  copy drawn from x + w with width -w, the hoisted constants); the two tile blocks are scheduled
  differently - the original loads the record fields vh, v, uw, y, u, h, w, x, computes y * 640
  early and needs s0-s2 as temporaries (frame 0x70), ours loads uw, u, v, vh, ... (frame 0x60).
  Inline, macro, block locals, precomputed corners, record-pointer inline, modified parameters:
  no change. 4 runs.
- Still parked from batch 61 (not retried): func_002CF4C0, func_002D6CB0, func_002DAAA0.

## New idioms (verified here; copy into the guide's section 6)

1. **cmnparts pack entry table hoisted** (`addiu v0, b, 0x10` once - before the loop, spilled or in
   an s-register - then `addu v0, e, idx*8; lw 0(v0)`): write the table as a cast,
   `#define PB_ENT(b) ((CpEnt *)((u8 *)(b) + 0x10))` and `(u8 *)b + b->size * PB_ENT(b)[i].idx`.
   `CP_IMG` (`b->e[i].idx`) folds the 0x10 into every load; a body-local `CpEnt *e = b->e;` is
   hoisted as a statement into a guarded block of its own (an extra guard and a spill). Shared by
   several images of one pack (func_002CF960): a function-scope `CpEnt *e;` assigned after the
   loads, `e = PB_ENT(a);`, reassigned `e = PB_ENT(b);` right before the loop that uses the other
   pack (the original recomputes it into the same register there).
2. **A loop guarded twice** (`blez n; sq n` then `blez n; nop`, the IV set-up after the second):
   `int i = 0; if (n > 0) { for (; i < n; i++) {...} }` (i = 0 lands at entry as in the original;
   `i = 0` inside the `if` lands in the second guard's delay slot).
3. **Row pointer + a second IV in the original's s-registers**: a body-local `PbPos *q = &t[i];`
   (strength-reduced into the row IV); `t[i].f` directly swaps the row IV with the `i * 2` IV;
   `t++` pointer IVs are worse (func_002D5160).
4. **`i + C` kept as an add before the scaling** (`addiu v0, ch, 0x67; sll 3; addu e`, not
   `lw 0x338(...)`): pass the index to an inline with a **u32** parameter,
   `static inline void *pb_img(CpBuf *b, CpEnt *e, u32 i)`; an int parameter, an int block local
   and the plain expression all fold C * 8 into the load offset (func_002CF960, 3 variants).
5. **Base computed before a loop and used after it** (before the guard): a function-scope local
   assigned before the loop (idiom 1), not an expression inside it (LICM puts that after the guard,
   unavailable after the loop).
6. **A u8 value kept unmasked, masked at each use** (`andi v0, s0, 0xFF` before both uses): `int m
   = c % 4;` with `(u8)m` in each use (`a[(u8)m]`, `if ((u8)m >= 3)`); a `u8 m` is masked once into
   the s-register (5 bad). Writing `(u8)(c % 4)` at each use matches too.
7. **Signed `% 4` of a loaded byte** (`lbu; bgez; andi 3; beqz; addiu -4`): `int c = it.id; c % 4`
   (the impossible negative path stays).
8. **One variable per role**: reusing the round-title `id` for the texture id (`id = T.f8 +
   0x3F53`) moved parameter k from s0 to s3 and rotated four s-registers; a block-local `int t`
   for the texture id matched at once (func_002D13E0).
9. **Packet inputs read before the first packet store** (r[1], two table words, r[0] all loaded
   before `sd p[4]`): block locals in the original's load order, `int y = r[1]; int v = T.f4; int u
   = T.f0; int x = r[0];` (as batch 61 idiom 6; written in the store expressions they are loaded
   after the stores).
10. **Two IVs with the same value `i * w`** (two s-registers both `+= w`, one spilled value more,
    frame 16 bytes bigger): two different multiply expressions, `x + w * i` and `(i) * w + w + x`;
    `x + i * w` with `(i + 1) * w + x` gives one IV (CSE), any spelling with `i * w` twice too.
11. **A second loop starting where the first stopped** (IV in the first loop's bound register,
    `slti at, s0, 8` once): `for (i = n; i < 8; i++)` after `for (i = 0; i < n; i++)`; an
    `if (n < 8)` around it adds a second test.
12. **Packet variable identity colours a loop**: the first loop's packet in a block-local `u64 *q`,
    the second loop's in the function-scope `p` (already used for the ALPHA packet); the same
    variable in both loops rotated three s-registers of the second loop (func_002D21C0).
13. **Element-wise template copies** of 5- and 7-word int arrays (`lwc1/swc1` per word, each word
    its own `lui`): `typedef struct { int v[7]; } PbI7;` and `PbI7 lb = *(PbI7 *)D_0036D490;`
    (the guide's ScIdx11 recipe); five of them declared in stack order (first = highest address)
    matched at once with the copies scheduled into the first call's set-up (func_002D6170).
14. **Record address as an integer sum** (func_002D9EA0's head; `addu v1, off, base` with the
    offset first, and the post-loop count taken from the loop's masked index copy, `daddu t2, v0`
    in the bnez delay slot): `*(PbItem *)(n * 0x13 + (u32)&PGS->chara[ch] + 0x2C)`; `c->f2C[n]`
    / `PGS->chara[ch].f2C[n]` put the base first and re-mask the count after the loop.
15. **`beq v0, 2` to the second arm** = `if (D_004E2DC0[0] != 2) { A } else { B }` (with `== 2` the
    arms are laid out the other way round).
16. **A register argument left by the code before a call** (`lw a1, 0(s0)` for a table index, then
    `jal func_0019D260` with only a0 set) = the callee's second parameter:
    `func_0019D260(buf, q->f0)` (batch 36's "value kept in an argument register").

## Promotion list (whole unit; batch 63 promotes from this)

1. `config/units.csv`: `ScenePreBattle,c,0x2CDB80-0x2DB8E0,,,` between `tu_002BBF00` (0x2BBF00)
   and `StateShop` (0x2DD390, promoted in batch 60). No rodata / data / sdata / bss from C: the
   object emits no data (`--data` lists no items). Do not give the unit a rodata range while
   "%d" / "%s" and the u8 tables D_0038E990 / 997 / 99E have asm users (the range also holds
   jtbl_0038EB40 of an asm function). Optional: "ScenePreBattle.c" (D_0038E9B0) now has only C
   users (func_002CF960, twice) - it stays an extern here; owning it would need a range around it.
2. configure, then `tools/promote.py` (batch 60) / batch 46's procedure: 51 functions in address
   order, 33 C, 18 placeholders (`/* func_X: asm */` and `/* func_X: asm -- PARKED ...,
   staging/nonmatching/ScenePreBattle/func_X.c */`). Move all six
   `staging/nonmatching/ScenePreBattle/*.c` to `nonmatching/ScenePreBattle/` (`--variants` form:
   helpers above the `//@` tag, `//== best`; func_002CF4C0.c carries `PB_ADD` / `PB_UNIT`,
   func_002D1A40.c carries its `pb_tile` inline - the staging file no longer defines it).
3. `--data` on the new file, then `ninja`. Expected +33 functions / 19,600 bytes.
4. Every function global (no `static`): outside callers are StatePreBattle (asm; func_002CF960,
   func_002D13E0 and most others), tu_002BBF00 (C func_002C0490 -> func_002DA990; asm for
   0x2CEE80 / 2CFE10 / 2D17C0 / 2D6F20 / 2DA280 / 2DA820), tu_0023C8C0, tu_002C2160, tu_00315390,
   StateShop, tu_002F9D10. The new functions' callers: 0x2D4CE0 <- 0x2D9870, 0x2D5160 <- 0x2D9B60 /
   0x2DAD00 / 0x2DB390, 0x2D6170 <- 0x2D9B60 / 0x2DB390, 0x2DAF80 <- 0x2DB390, 0x2D21C0 <- 0x2D9010
   (asm) - all matched global.
5. Headers / shared declarations (each line: a second C user of an existing declaration):
   - **Already in headers since batch 60 (drop the local copies here):** `extern int D_004E2FAC[];`
     and `extern u8 D_00378680[];` (types.h, same types), `func_00120820` / `func_00120C98` /
     `D_004E2FA8` (types.h; this file never declared them).
   - **Conflict** (batch 61, unchanged): `func_002DA990` is `extern void func_002DA990(void);` in
     src/tu_002BBF00.c; keep that local copy (a shared prototype breaks func_002C0490).
   - **Conflicts (types)**, batch 61, unchanged: `func_00105730` returns `u64 *` here (`void *` in
     im_manager.c / PartsSugo6.c); `func_00105890(u64 *)` here (`void *` in im_manager.c);
     `func_001914B0(void *, void *)` here (`(u8 *, ScPt *)` in sc_ctrl.c); `D_004E2FC3` is
     `u8 [16]` here (sized on purpose, batch 61 idiom 10), `u8 []` in sc_ctrl.c.
   - Same types elsewhere (header candidates): `func_00104B00` / `func_00104E20` / `func_00107000`
     (SceneChapterTitle.c, cmnparts.c, PartsSugo6.c), `func_00104FF0` / `func_00105AE0`
     (PartsSugo6.c, SceneTitle.c), `func_001475B0` / `func_00146630` / `func_00146F10`,
     `D_0047C0A4..B0` (`int []`) / `D_0047C0C0` / `C4` (`f32 []`; MovieTelop.c has `float`),
     `D_004E2FB0` (StateBattle.c), `D_004E2FC4` (StateShop.c), `func_0031DD70` (BriefingCmnParts.c
     defines it; `include/BriefingCmnParts.h` exists since batch 60 with func_0031DD50 only).
   - `func_001B4EF0`: this file's `PbLerp` is the fifth copy of the interpolator type (Bullet.c
     BulletLerp, cmnparts.c CpLerp, PartsSugo6.c PsLerp, SceneTitle.c StLerp) - a header type would
     let all of them drop their copies.
   - types.h candidates: GameState `f43D0[2]` (PbMine), GameChara `f24` / `f2C[8]` records /
     `fC4` (this file's PbChara; types.h has `u8 f2C`, which StateDemo.c stores to - keep PbChara
     local unless StateDemo is re-checked), Unit88 `u8 f79`, UnitInfo `u16 f0, f2`, Info64 `u8 f4`
     / `u8 f3A[8]`.
   - The GS macros `PB_SY` / `PB_X` / `PB_Y` = SceneTitle.c's `ST_*` (and PartsSugo6.c's).
   - ~60 other prototypes are new (owners asm: tu_00315390, tu_0030D340, tu_0030C0C0, tu_00310490,
     tu_00312BE0, tu_0030B0B0, tu_0019D020, tu_001A5xxx, tu_00204B00, ...).

## What remains (18 functions)

- Parked: func_002CF4C0 (0x3A0), func_002D1A40 (0x4B0), func_002D48F0 (0x3F0), func_002D6CB0
  (0x270), func_002D9EA0 (0x3E0), func_002DAAA0 (0x260).
- Never attempted: 0x2CEF70 (0x550), 0x2D6610 (0x560), 0x2D7320 (0x5A0, VU0), 0x2D78C0 (0x5C0,
  VU0), 0x2D9010 (0x650), 0x2D0070 (0x900), 0x2D0970 (0xA70), 0x2D2CF0 (0xB60), 0x2D5580 (0xBF0,
  VU0), 0x2D3850 (0x10A0, VU0), 0x2D7E80 (0x1190), 0x2CDBF0 (0x1290).
- **Suggested next group**: 0x2D6610 (0x560; the f18 / f38 image panel of func_002D9B60, same
  pattern as the matched 0x2DAF80 / 0x2D6170: externs, PbItem records, font state), 0x2CEF70
  (0x550), 0x2D9010 (0x650; calls 0x2D21C0), then the VU0 pair 0x2D7320 / 0x2D78C0 (siblings,
  0x5A0 / 0x5C0: check the VU0 blocks against vu0.h first) and 0x2D0070 / 0x2D0970.

## For the next review

- The **.data template double copy** showed up again (func_002D48F0: three copies of one 4 x 4
  template into one stack slot). With 0x1589F0 / 0x1B0B10 / 0x1B0250 that is the fourth known
  function of the class - the backlog's study candidate gains weight.
- func_002D1A40 is a new kind of residual: an inline (or macro) sprite block whose loads and
  temporaries are scheduled differently (original: more values live, s0-s2 used as temps). A
  small study of how MWCC evaluates / schedules inline arguments (batch 54 saw "value arguments
  loaded last to first", here the inline's arguments were propagated into the body instead)
  might unlock it and similar sprite helpers.
- `PB_ENT` (idiom 1) probably applies to other units that index a cmnparts pack in a loop
  (CP_IMG folds the 0x10); worth a grep when a loop over pack images does not match.
- No tool problems. The queue item was right; the two "after the list" functions came from the
  remains list, smallest first, as written.
