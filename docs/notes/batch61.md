# Batch 61: staging/ScenePreBattle.c started (harness only)

Scope: a from-scratch `staging/ScenePreBattle.c` for ScenePreBattle.c (text 0x2CDB80-0x2DB8E0, 51
functions, `config/file_map.csv` line 310), its smallest functions first, "draft all, compile
once". Harness only: no `ninja` / `configure.py`, nothing under `src/`, `include/`, `config/`.
Scratch: `scratch_prebattle/` (git-ignored; `g1..g6.txt` = the asm of the attempted functions,
`callees*.txt` = prologues of the callees (parameter widths), `refs.txt` = outside callers,
`v_*.c` = the variant files, `apply.py` (put one variant into the staging file), `park.py` (move a
function to `staging/nonmatching/ScenePreBattle/` and leave the placeholder), `hdr_*.txt`).

**Result.** 26 of 51 functions MATCH in the harness (12,000 of 56,672 bytes): the 28 functions
under 0x300 bytes were all attempted (26 match, 2 parked) plus func_002CF4C0 (0x3A0, parked early).
`tools/dk.sh python3 tools/mwcc_try.py staging/ScenePreBattle.c --short --data` ->
`26/26 match`, no data items (the object emits none), exit 0. The parked attempts were re-inserted
into a scratch copy once to confirm their stated scores.

The first compile of the 28 drafts matched 7; one pass of rule-based fixes (below) brought 13,
then `--variants` runs. About 40 harness runs in all (7 whole-file runs, the rest variant files).

| addr | size | result | runs | notes |
|---|---|---|---|---|
| 0x2CDB80 | 0x70 | MATCH | 1 | `u8 i` loop over the 0x2E0A list, `PGS->f43D0[p].f0` |
| 0x2CEE80 | 0xF0 | MATCH | 1 | VU0: ModelSugo6 0x2E6190's screen test (CopyVector, ApplyMatrix cam+0x100, ScaleVector, `fabsf_ee`) |
| 0x2CF4C0 | 0x3A0 | **parked** 66.8% | 4 | s-register colouring (below) |
| 0x2CF860 | 0x100 | MATCH | 2 | `stg_cur()` + `D_004DEAB0.f4310` re-read (StateBattle's stg_f2); sized `D_004E2FC3[16]` (idiom 10) |
| 0x2CFD40 | 0xD0 | MATCH | 1 | count-down free loops over PbFiles |
| 0x2CFE10 | 0x260 | MATCH | 3 | GS sprite, `(int)alpha` (idiom 1) |
| 0x2D17C0 | 0x280 | MATCH | 8 | gradient bar: `long` x locals, `(y << 16) \| x` for two vertices (idiom 5) |
| 0x2D1EF0 | 0x2D0 | MATCH | 8 | `th = ti->h - 1; tw = ti->w - 1;` read before the packet stores (idiom 6) |
| 0x2D2660 / 2890 / 2AC0 | 0x230 x3 | MATCH | 3 | one macro `PB_SPRITE`, `(int)alpha` |
| 0x2D6B70 | 0x140 | MATCH | 4 | byte scan by index (the guide's form), `n > 2` / `n > 1` for `slti at` |
| 0x2D6CB0 | 0x270 | **parked** 98.7% | 8 (cap) | one temp register (below) |
| 0x2D6F20 | 0x230 | MATCH | 2 | `int px = t[0x1DF0]; int py = t[0x1DF1];` for the plain `cvt.s.w` |
| 0x2D7150 | 0x1D0 | MATCH | 7 | stage switch `case 6:` before `case 0xF:`; flags path in an if/else (idiom 8) |
| 0x2D9660 | 0x210 | MATCH | 2 | `u8 f` (portrait) and `int c` (1 / 6) as two locals sharing s6 |
| 0x2D9870 | 0x2F0 | MATCH | 2 | func_0030CD00's sixth parameter is u8 (no `andi` at the call) |
| 0x2D9B60 / 0x2DB390 | 0x240 / 0x280 | MATCH | 3 | volatile counter (idiom 3), `u8 n;` declared before `int ch = ...;` |
| 0x2D9DA0 | 0x100 | MATCH | 2 | `if (skip != 0) return;` (with `if (skip == 0) {...}` the end label got a pad nop) |
| 0x2DA280 / 0x2DA820 | 0x170 x2 | MATCH | 1 | three panels, `d = !f(); W.done = d \|\| W.done;` (idiom 2) |
| 0x2DA3F0 / 0x2DA5F0 | 0x200 / 0x230 | MATCH | 2 / 7 | `W.list[i]` member array (idiom 4); 0x2DA5F0 + `pb_mine` inline (idiom 9) |
| 0x2DA990 | 0x110 | MATCH | 4 | `int k`, `(u8)k` in the else call and index (idiom 7) |
| 0x2DAAA0 | 0x260 | **parked** 89.4% | 8 (cap) | s0 / s1 swap of two locals (below) |
| 0x2DAD00 | 0x280 | MATCH | 4 | `id = st->f4;` read before `W.done = d;` (idiom 11) |
| 0x2DB610 / 0x2DB870 | 0x260 / 0x70 | MATCH | 1 | |

## Types and data decided up front

- **One work block**: `extern PbWork D_005C50F0;` (`#define W D_005C50F0`), the unit's .bss row
  0x5C50F0-0x5C5430: 39 interpolators (`PbLerp` = SceneTitle's StLerp layout, 0x14) as three
  member arrays `lerp[14]` (0x000), `list[11]` (0x118, walked by index in 0x2DA3F0 / 0x2DA5F0) and
  `lerp2[14]` (0x1F4); `PL(k)` picks interpolator k (constant). Then `f30C[0x18]` (D_005C53FC,
  blink object of func_0030C1B0), `volatile u32 cnt` (D_005C5414, frame counter), `int f328`
  (D_005C5418), `u8 f32D` (D_005C541D), `int done` (D_005C5420: all interpolators finished;
  tu_002BBF00.c reads it as `extern int D_005C5420[4]`), `int f334` (D_005C5424). Every splat label
  of the row is a member (offset in the comment). The only outside users of the row are
  tu_002BBF00 (D_005C5420); the 0x5C5000..0x5C50EF labels belong to tu_002C2160 / StatePostBattle.
- **Game state** D_004DEAB0 through the cast view `PGS` (`PbGs`: `chara[0x24]` GameChara, the
  `l2E0A[8]` list (StateShop's ShopGs too), `pl[2]` GsPlayer, `f43D0[2]` {int f0, f4} at 0x43D0).
  `PGS->pl[p].chara` keeps 0x4340 in the load (`D_004DEAB0.pl[p]` folds it into `%lo`).
- **Records passed in by the callers** (asm StatePreBattle): `PbList` (u8 id[8] + n), `PbSel`
  (id[3], n, sel[2]), `PbFiles` (the scene's loaded files: f0[2], f8[2], f10[2], f18[2][4],
  f38[8], f58), `PbSide` (0x180: unit lists f180[6] / f198[6], messages f1B0 / f1B4, counts
  n1B8 / n1B9 - func_002CF4C0 fills it), `PbTeam` (0x18 int f18[3][30], 0x180 unit pointers
  f180[3][30], 0x461 byte list; func_002DA990 / 0x2D0970) - **PbSide and PbTeam may be one
  record** (both have the 0x180 area; not resolved), `PbUnit` / `PbUInfo` (Unit88 / UnitInfo seen
  with f79 and the u16 f0 / f2), `PbInfo` (Info64 with the byte list f3A[8]), `PbGrp`
  (D_004C91F0[2], 0x9C each: count at 0x18, message at 0x1C), `PbBar` (gradient bars D_0036D180..),
  `PbPos` (12-byte position records, D_0036D1B0 / D_0036D1F0 and two stack copies), `PbSt`
  (StateShop's stage record at D_00378680 + 0x1E60, 34 bytes).
- **Rodata**: none from C. "%d" (D_0038EC10) and "%s" (D_0038EC18) are shared with asm functions
  of the unit, the three u8 tables D_0038E990 / 997 / 99E belong to the parked func_002DAAA0:
  all externs. Other units' .rodata pointer words D_00381AA0..AC (`char *const`, lui-addressed as
  scalars, as PartsSugo6.c's), tables D_003819D0 / D_00397810.
- **Linkage**: every function global (no `static` needed by any caller here). Outside callers are
  listed in the staging header; func_002CDB80, 0x2D6B70, 0x2D7150, 0x2D9660, 0x2D9DA0, 0x2DB610
  have only in-unit callers and matched global.

## Promotion list (for the real-build agent)

1. `config/units.csv`, between `tu_002BBF00` (0x2BBF00) and `ModelSugo6` (0x2E6190) - and before
   StateShop's row when that one is promoted (0x2DD390):
   `ScenePreBattle,c,0x2CDB80-0x2DB8E0,,,`
   No rodata / data / sdata / bss from C (the object emits no data; checked with `--data`). Do not
   give the unit a rodata range until "%d" / "%s" / the u8 tables have only C users (the range
   0x38E990-0x38EC20 also holds "ScenePreBattle.c" at 0x38E9B0, used by two asm functions, and
   jtbl_0038EB40 of one asm function).
2. configure, then batch 46's `promote.py` (placeholders `/* func_X: asm */` and
   `/* func_X: asm -- PARKED ..., staging/nonmatching/ScenePreBattle/func_X.c */`; 51 functions in
   address order - checked). Move `staging/nonmatching/ScenePreBattle/*.c` to
   `nonmatching/ScenePreBattle/` (`--variants` form: helpers above the `//@` tag, `//== best`;
   func_002CF4C0.c carries its two macros `PB_ADD` / `PB_UNIT`).
3. `--data` on the new file, then `ninja`. Expected +26 functions / 12,000 bytes.
4. Headers / shared declarations (nothing changed in include/; each line is a second C user of an
   existing local declaration unless marked):
   - **Conflict**: `func_002DA990` is `extern void func_002DA990(void);` in src/tu_002BBF00.c
     (its C caller func_002C0490 passes all six registers through unchanged). Defined here with
     `(int, u8, u8, int, int, PbTeam *)`. Keep the local `(void)` copy there (or make it
     `void func_002DA990();`); a shared prototype would break that caller.
   - `D_005C5420` (tu_002BBF00.c `extern int D_005C5420[4]`) is `W.done` here (another symbol
     for the same word; fine as is).
   - `func_001B4EF0`: this file's `PbLerp *` is the sixth local copy of the interpolator type
     (Bullet.c BulletLerp, cmnparts.c CpLerp, PartsSugo6.c PsLerp, SceneTitle.c StLerp) - one
     header type would let all of them drop their copies.
   - `void func_0031DD70(int, int, int, int, int, int, int, u8)` (BriefingCmnParts.c defines it,
     no header) -> a BriefingCmnParts.h (StateShop wants func_0031DD50 there too).
   - `func_0030F810` (PartsSugo6.c, same type), `func_001475B0` / `func_00146630` /
     `func_00146F10`, `D_0047C0A4` / `A8` / `AC` / `B0` (`int []`) and `D_0047C0C0` / `C4`
     (`f32 []`): same types as PartsSugo6.c / SceneTitle.c -> types.h (MovieTelop.c's int-typed
     pointers are an old conflict).
   - `void func_001AF1F0(CpObj *, int, int)` (SceneTitle.c, same) -> cmnparts.h.
   - `func_00105AE0(u64 *)`, `u64 func_00104FF0(void *, int, int)` (PartsSugo6.c, same).
   - **Conflict (types)**: `func_00105730` returns `u64 *` here, `void *` in im_manager.c /
     PartsSugo6.c; `func_00105890` takes `u64 *` here, `void *` in im_manager.c.
   - **Conflict (types)**: `func_001914B0(void *, void *)` here, `(u8 *, ScPt *)` in sc_ctrl.c.
   - **Conflict**: `D_004E2FAC` is `int []` here (converted with plain `cvt.s.w`) as in
     StateBattle.c; sc_ctrl.c has `u32 []`.
   - **Conflict**: `D_004E2FC3` is `u8 [16]` here (sized so the loop store in func_002CF860
     kills it; idiom 10); sc_ctrl.c has `u8 []`. A shared declaration needs the sized form (sc_ctrl
     would have to be re-checked) or keep both local.
   - `D_004E2FB0` (StateBattle.c), `D_004E2FC4` (StateShop.c), `D_00378680` (`u8 []`) - same types.
   - `D_004E3078` (`extern u64 []`): a word of cmnparts.c's work block (CpTex.h[1]); only a
     header move of that block would share it.
   - types.h candidates: GameState `f43D0[2]` (the PbGs view; StateShop's ShopGs has `l2E0A`
     too), Unit88 `u8 f79`, UnitInfo `u16 f0, f2`, Info64 `u8 f3A[8]`.
   - The GS coordinate macros `PB_SY` / `PB_X` / `PB_Y` are SceneTitle.c's `ST_SY` / `ST_X` /
     `ST_Y` (and PartsSugo6.c's) - a shared macro header is an option.
   - ~45 other prototypes are new (owners asm): the UI parts of tu_00315390 / tu_0030D340 /
     tu_0030C0C0 / tu_00310490 etc. Widths were taken from the callees' entry code (`sb tN` /
     `andi` at entry = u8; the callers' masks follow).

## Parked (staging/nonmatching/ScenePreBattle/)

- **func_002D6CB0** (0x270) 98.7%, 3 bad: one temp register in the second func_0031DC50 call
  (`lw a1, 0x298(sp)` ... `addiu a1, a1, -0x10` in the original, ours `lw a0` then `addiu a1, a0`).
  Everything else exact. 8 runs, ~12 forms (file header lists them).
- **func_002DAAA0** (0x260) 89.4%, 16 bad: s0 / s1 swapped between the stage byte t and the
  level lv, nothing else. Declaration orders, types, inlines, clamp forms: no change. 8 runs.
- **func_002CF4C0** (0x3A0) 66.8%: structure exact (needs `PbGrp *const` bases declared after the
  other locals), the residual is the s-register colouring of 7 variables plus a counter / pointer
  temp swap in three of its four search loops (so the four copies probably differ in the
  original). 4 runs; parked early (outside the batch's scope).

## New idioms (verified here; copy into the guide's §6)

1. **u8 alpha into a GS colour word with `andi; dsll32; dsra32; dsll 24`**: `SCE_GS_SET_RGBAQ(0x80,
   0x80, 0x80, (int)alpha, 0x3F800000)` with a `u8 alpha` parameter (also `(s32)`); the plain u8
   gives only `dsll 24` (MWCC knows it is zero-extended), `(u8)` of an int parameter the same
   (func_002CFE10, the func_002D2660 family). An `int alpha` with `alpha & 0xFF` also matches, but
   the callers pass the u8 unmasked, so the parameter is u8.
2. **`done = !r || done` with the `!` in its own variable**: `int d = !func_001B4EF0(...); W.done
   = d || W.done;` keeps the original's `sltu; xori 1; sltu` (`W.done = !f() || W.done` drops the
   second `sltu`); `W.done = d;` for the first of a run, where the original stores the bool
   directly (func_002DA280 / 0x2DA820 / 0x2D9B60 / 0x2DA3F0 / 0x2DA5F0 / 0x2DB390).
3. **A counter read once, then re-read for its increment** (`lw cnt; ...; if (cnt < 0x12) { lw
   cnt; sw done; addiu; sw cnt }`): a `volatile u32 cnt` member, `c = W.cnt;` for the tests and
   `W.cnt++; W.done = 1;` in that order (the non-volatile done store is scheduled above the
   volatile cnt store; `W.done = 1; W.cnt++;` keeps the store first and the load after it). Where
   the original reuses the first load (`W.cnt = c + 1`, func_002DA3F0) write exactly that.
4. **Loop IV = the block's base address, the member offset added at each use** (`lui/addiu s3,
   %lo(D_005C50F0)` before the loop, `addiu a0, s3, 0x118` per call, `addiu s3, 0x14`): the walked
   records are their own member array at 0x118, `&W.list[i]`; `&W.lerp[14 + i]` in one big array
   gives a 0-based offset IV with the base added per use (func_002DA3F0 / 0x2DA5F0).
5. **x of a GS XYZ word computed before the division's zero-check branch** (`lw x; ...; div;
   addiu 0x7000; dsll32; bnez; dsra32 (delay)`): a `long` (64-bit) local, `{ long x =
   PB_X(b->x); p[4] = SCE_GS_SET_XYZ(x, PB_Y(0), 0xFFFE); }`. An `int` local is forward-
   substituted and the division (more registers) is evaluated first - x lands after the
   `break 7` block; `u32` keeps the order but zero-extends (`dsrl32`). The `or` operand order then
   follows the source: the vertices whose original has `or a1, a1(y), a2(x)` are written
   `((u64)(PB_Y(0)) << 16) | (u64)(x) | ((u64)0xFFFE << 32)` (func_002D17C0: 54% -> 77.8% ->
   98.7% -> MATCH). SceneTitle's matched sprites have the division first: there x is a register.
6. **Two locals read from one record before stores, registers picked by the assignment order**:
   `th = ti->h - 1; tw = ti->w - 1;` (h first) gave the original's in-place `addiu a3, a3, -1` /
   `addiu t0, t0, -1` for w / h; w first 24 bad, `tw--` forms 39 bad, declaration order no effect
   (func_002D1EF0). The reads must be statements before the `p[4]` / `p[5]` stores (the original
   loads both before them; in the UV expression they are re-read after the stores).
7. **One arm recomputes an address CSE'd in the other**: `int k = t->f461[p4];` with the else call
   `func_002D9010(p0, (u8)k, u, t->f18[(u8)k][p2], ...)` (the masked copy in a1 feeds both the
   argument and the recomputed `k*120 + t + p2*4`); a `u8 k` reuses the then-arm address (6
   instructions short). `u32 k` with the same casts matches too (func_002DA990).
8. **Which branch to a shared `return 1` block gets its delay slot filled**: MWCC fills the delay
   slot of the FIRST branch (in layout order) to the `li v0, 1` block with that instruction and
   retargets it to the epilogue; the others stay `b L; nop`. The original's early path
   (`if (u->flags & 0x400000)`) is that first branch: write it as the then-arm of an if/else that
   falls into the final `return 1;` - with its own `return 1;` the first arm of the later if-chain
   gets the fill (2 bad; func_002D7150).
9. **`xor rd, id, word` for `id == word` (u8 load vs int word)**: through an inline with an int
   parameter, `static inline int pb_mine(int id, int pl) { return id == PGS->f43D0[pl].f0; }`;
   written in place MWCC emits `xor rd, word, id` whatever the operand order or casts
   (func_002DA5F0; `i == s->sel[pl]` in func_002DA3F0 keeps source order without help).
10. **A byte global the original re-reads inside a loop with pointer stores** (lui hoisted, `lbu
    %lo` in the loop; ours hoisted the whole load out of the loop): declare it as a sized array
    over 8 bytes, `extern u8 D_004E2FC3[16];` - an incomplete array is never killed by pointer
    stores (the guide's rule), a sized one is (func_002CF860).
11. **A record field loaded before outgoing stack-argument stores**: read it into a local before
    the global store that precedes the call, `d = !f(...); id = st->f4; W.done = d;
    func_001B1890(b, id, ...)` (as an argument expression it is loaded after the `sd` of the stack
    arguments; func_002DAD00).
12. **Declaration order with an initialiser, confirmed for a u8 / int pair**: `u8 n;` declared
    before `int ch = PGS->pl[p].chara;` swaps their s-registers into the original's (func_002D9B60 /
    0x2DB390; the guide's "order counts only for declarations WITH initialisers").
13. **Callee parameter widths from the callee's entry**: a parameter stored with `sb tN, off(sp)`
    or masked with `andi sN, tN, 0xFF` at entry is u8; `sw` = int. A caller passing its own u8
    parameter to such a u8 parameter has no `andi`; to an int parameter it masks (func_0030DBC0's
    alpha: callers mask, callee int; func_0030C330's ninth parameter: `lbu` from the stack = u8).
14. **Unused parameters show as registers never saved**: func_002DA820 never reads a1, func_002D6F20
    never reads t0 / t3, func_002D9660 never reads a2 - declare them anyway (the callers set them).

## What remains (25 functions)

- Parked: func_002CF4C0 (0x3A0), func_002D6CB0 (0x270), func_002DAAA0 (0x260).
- Never attempted (sizes): 0x2CDBF0 (0x1290), 0x2CEF70 (0x550), 0x2CF960 (0x3E0, 16 calls),
  0x2D0070 (0x900), 0x2D0970 (0xA70), 0x2D13E0 (0x3E0), 0x2D1A40 (0x4B0), 0x2D21C0 (0x4A0),
  0x2D2CF0 (0xB60), 0x2D3850 (0x10A0, VU0), 0x2D48F0 (0x3F0), 0x2D4CE0 (0x480), 0x2D5160 (0x420),
  0x2D5580 (0xBF0, VU0), 0x2D6170 (0x4A0), 0x2D6610 (0x560), 0x2D7320 (0x5A0, VU0), 0x2D78C0
  (0x5C0, VU0), 0x2D7E80 (0x1190), 0x2D9010 (0x650), 0x2D9EA0 (0x3E0), 0x2DAF80 (0x410).
- **Suggested next group** (about 8 small-equivalents): the sibling pair func_002D4CE0 (0x480) /
  func_002D5160 (0x420) (same entry `andi v1, a2, 0xFF`, a loop over n PbPos entries with a
  1.0f / 0.45f highlight select - one macro), func_002D9EA0 / 0x2D13E0 / 0x2CF960 / 0x2D48F0 (0x3E0
  each), and func_002DAF80 (0x410, the sibling of the matched 0x2D6610 caller pattern). Retry
  func_002CF4C0 with an inline `pb_add` for loops 2-4 only. Every new function can reuse this
  file's types and the `PL` / `PB_*` macros; the ~45 UI prototypes are already declared.
