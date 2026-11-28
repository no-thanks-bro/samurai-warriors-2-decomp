# Batch 66: staging/SceneStageSel.c from scratch (harness only)

Scope: a from-scratch `staging/SceneStageSel.c` for SceneStageSel.c (text 0x2B03C0-0x2B6E30, 38
functions, `config/file_map.csv` line 294), its ~30 smallest functions, "draft all, compile once".
Harness only: no `ninja` / `configure.py`, nothing under `src/`, `include/`, `config/`.
Scratch: `scratch_stagesel/` (git-ignored; `unit.s` = a copy of the unit's asm, `g1..g3.txt` = compact
asm of the attempted functions, `refs.txt` / `refs2.txt` = users of the functions and data labels,
`gen_*.py` = variant generators (a base function with `@PART@` markers plus one dictionary of
spellings per part, `itertools.product` over the chosen keys, one `--variants` file; run with
`tools/dk.sh python3 scratch_stagesel/gen_X.py out.c`), `v_*.c` = the variant files).

**Result.** 29 of 38 functions MATCH in the harness (5,616 of 27,248 bytes): 29 of the 30 functions
under 0x400 bytes; 1 parked (func_002B5960, 0x1D0, 63.8%); the 8 large ones not attempted (the cap:
30 small functions). `tools/dk.sh python3 tools/mwcc_try.py staging/SceneStageSel.c --data` ->
`29/29 match`, no data items (every table and the file-name string stay externs);
`tools/verify.sh staging/SceneStageSel.c` -> VERIFY PASS.

The unit is the stage select reached from tu_00278E50 (the scene driver): a parts pack (LINKDATA
1/7), 22 interpolators, a group list (phase 3) and a stage list (phase 2 / 4), a choice in phase 5.
It is SceneMugenSel's sibling: the cmnparts wrappers, the pack load / free and the step functions
have the same shapes, and SceneTitle's interpolator commands (`st_lerp_at` / `st_lerp_to`, here
`ss_at` / `ss_to`) matched both store blasts at the first compile.

The first compile of the 30 drafts matched 25. About 16 harness runs in all (2 whole-file runs, 12
`--variants` runs, 6 of them on the parked function, plus the `--data` / verify / park checks).

| addr | size | result | runs | notes |
|---|---|---|---|---|
| 0x2B03C0 / 0x2B0410 | 0x50 / 0x70 | MATCH | 1 | SceneTitle's func_002A7550 / func_002A75A0 on W.buf |
| 0x2B0480 / 0x2B04E0 / 0x2B0550 / 0x2B05B0 | 0x60-0x70 | MATCH | 1 | SceneTitle's func_002A7610 / 7670 / 76E0 shapes; 0x2B05B0 = the func_001B1710 one `(i, j, pt, col, c, b, sx, sy)` |
| 0x2B0620 | 0x50 | MATCH | 1 | SceneMugenSel's func_00323A30 (pack D_005C1B04[0], image D_004E2DF0[0]) |
| 0x2B0670 | 0x60 | MATCH | 2 | stage info byte 4; a SCALAR member at 4 (`SsInfo` view, idiom 4) |
| 0x2B06D0 | 0x60 | MATCH | 1 | stage info byte 0 (`D_004C7844[0][st].f0`); 0x54 / 0x55 in modes 2 / 3, else the parameter |
| 0x2B1150 | 0x210 | MATCH | 1 | switch of 6 sparse cases -> compare chain (cases in source order 1, 7, 0xD, 0x10, 0x11, 0x14); `(u32)(c - 0x11) < 3` literally, `c == 0xC \|\| c == 0xD` merges into `sltiu 2` |
| 0x2B4E30 | 0x180 | MATCH | 3 | idioms 1-3 |
| 0x2B4FB0 / 0x2B4FC0 | 0x10 | MATCH | 1 | `D_0039C718 = g;` / `= 0;` (.sbss u8) |
| 0x2B4FD0 | 0xC0 | MATCH | 1 | if / else-if chain falling into the final `return 1;` (the first arm's `b` takes the delay-slot fill, guide 0x2D7150) |
| 0x2B5090 / 0x2B5100 | 0x70 / 0x20 | MATCH | 1 | u8 getters; `return func_002B06D0(k);` from an int callee gives the `andi` |
| 0x2B5120 | 0x70 | MATCH | 1 | inline `ss_at0()` (`return W.cur == 0;` -> `xor; sltiu`), the bool kept |
| 0x2B5190 / 0x2B5330 | 0x1A0 / 0x1D0 | MATCH | 1 | store blasts: `ss_at` then `ss_to` per record in natural record order (13, 15, 11, 12); idiom 5 |
| 0x2B5500 / 0x2B5730 | 0x230 | MATCH | 1 | step forward / back: `u8 p = W.phase; W.prev = p; W.dir = 1;` (folded), the rest through `w`; inline `ss_done(k)` (two early `return 0;`, `return 1;`) materialises the bool |
| 0x2B5B30 / 0x2B5C50 | 0x120 / 0xC0 | MATCH | 2 | the list builders; the clamp with the game's MIN (idiom 2); static 0x2B5B30 / 0x2B06D0 (idiom 6) |
| 0x2B6AD0 / 0x2B6AE0 / 0x2B6C40 | 0x10 / 0x70 / 0x50 | MATCH | 1 | getter, pack load (`D_0038DDA0` extern for "SceneStageSel.c"), free (SceneMugenSel's shapes) |
| 0x2B6B50 | 0xF0 | MATCH | 1 | set-up: stores in natural order, `w->f1C6 = w->f1C6 > 3 ? 3 : w->f1C6;` |
| 0x2B6C90 / 0x2B6D50 | 0xC0 / 0xE0 | MATCH | 1 | timer step (if / else-if chains), draw dispatcher (`u8 a; s16 r[4];`) |
| 0x2B5960 | 0x1D0 | PARKED | 8 | 63.8%, see below |

## Types and data decided up front

- **One work block** `extern SsWork D_005C1D30;` (`#define W`), 0x1F0 bytes = the file map's .bss
  row 0x5C1D30-0x5C1F20: `int f0` (set up), `CpBuf *buf` (D_005C1D34), `SsLerp lerp[22]` (0x008;
  lerp 2 / 11 / 12 / 13 / 15 / 17 / 20 used here), bytes `phase` (0x1C0, D_005C1EF0), `prev`,
  `timer`, `dir` (0x1C3: 1 / 2 = forward / back, 3 = reset, 4 = back out), `grp` (0x1C4, cursor in
  glist), `cur` (0x1C5, cursor in list), `f1C6` (phase-5 choice), `old` (0x1C7), `glist[0x16]`
  (0x1C8), `gn` (0x1DE), `list[0xC]` (0x1DF), `n` (0x1EB), `top` (0x1EC). Every access matched as
  a member; first reads through `W.` (folded `%lo`), the rest through `SsWork *const w = &W;`
  (the guide's "folded before the branch, base after").
- **Game state** through the cast view `SGS` (`SsGs`): 12-byte stage records at 0x2150 (`f0` word,
  `f8` byte) and 4-byte item records at 0x254A (`[k][1]` = count; the bytes SceneMugenSel.c's MsGs
  calls `f2548[k][3]`). D_004E1003 / D_004E1027 / D_004E1033 (the original's labels) are
  `SGS->f254A[2][1]` / `[11][1]` / `[14][1]` (same code; the harness compares symbol + addend).
- **Stage info** `D_004C7844[0][st]` (types.h Info64); byte 4 through the view `SsInfo` (idiom 4).
- **Rodata**: no C data at all. The position tables D_0038DC50 (`s16 [][2]`) .. D_0038DCE4, the
  stage-id table D_0038DCF0 (also read by the asm func_002B4460) and "SceneStageSel.c" D_0038DDA0
  are externs. A C literal for the file name would need the range 0x38DDA0-0x38DDB0, but its NUL
  byte is the folded label D_0038DDAF that ObjAction.c links against (guide §5) - keep the extern.
- **Linkage**: func_002B0670, func_002B06D0, func_002B5B30 `static` (no callers outside the unit;
  each C caller keeps registers across the call: 0x2B5330 a1 across 0x2B0670, 0x2B5B30 a1-a3 / t0
  across 0x2B06D0, 0x2B5C50 t1 / t2 across 0x2B5B30); everything else global.

## Parked

- **func_002B5960** (0x1D0, the stage list of a story; `staging/nonmatching/SceneStageSel/
  func_002B5960.c`, re-run line in its header): best 63.8% (56 bad, 116 / 116 insns). The search,
  the bonus-stage test and the tail are exact (idioms 7, 8); the residual is the colouring of the
  entry and the first loop (every register one step off: the 0x54 constant, the flag sharing the
  constant 1 of `W.n = 1`, the stage, the list-address temp). Ideas left in the file's header.

## Promotion list (for the real-build agent)

1. `config/units.csv`, in address order between `SceneTitle` (0x29DAD0) and `ObjAction` (0x2B9890)
   (SceneCharaSel 0x2A93A0, batch 70, goes between SceneTitle and this one later), no data ranges:
   `SceneStageSel,c,0x2B03C0-0x2B6E30,,,`
   No .rodata / .data / .sdata from C (`--data` lists no items), so nothing else in the row.
2. configure, then `tools/dk.sh python3 tools/promote.py SceneStageSel` (9 placeholders: 8 `/*
   func_X: asm */` and 1 `/* func_002B5960: asm -- PARKED ... */`; the 38 functions are in address
   order, checked against the unit overview). Then `mv staging/nonmatching/SceneStageSel/*.c
   nonmatching/SceneStageSel/` (its header already names the src/ re-run command).
3. `--data` on the new file, then `ninja`. Expected +29 functions / 5,616 bytes.
4. **Linkage**: the three statics have asm callers in the unit (0x2B0B50; 0x2B0730 / 0x2B1360 /
   0x2B2F90; 0x2B5D10) - fine (guide: their `jal` relocates against the local symbol). Each also
   has a C caller, so MWCC keeps it. Outside callers of the globals: StateShop.c (C:
   func_002B6C40 from func_002DD390 / func_002E5690), and the asm tu_00278E50 (0x2B4FB0, 0x2B4FD0,
   0x2B5090, 0x2B5100, 0x2B5120, 0x2B5500, 0x2B5730, 0x2B6AD0, 0x2B6AE0, 0x2B6B50, 0x2B6C40,
   0x2B6C90, 0x2B6D50) and tu_0015FFD0 (0x2B4FC0, 0x2B6C40). No .rodata / .data table holds a
   function address of this unit (refs.py lists only `jal` users).
5. Headers / shared declarations (nothing changed in include/; no type conflicts found):
   - new `include/SceneStageSel.h`: `void func_002B6C40(void);` (StateShop.c drops its local copy,
     same type).
   - `void func_0030C130(void);` -> types.h next to func_0030C0C0 / func_0030C100 (saveload.c has
     the same local copy).
   - `extern CpBuf *D_005C1B04[];` (SceneMugenSel.c has the same local copy) -> types.h (owner
     unknown) unless batch 65 already moved it.
   - `void func_002ABF20(s16 *r, int a, int b, int c);` (SceneCharaSel, asm; its entry copies the
     four arguments unmasked) - batch 70 writes SceneCharaSel: use or correct this type there.
   - Info64 (types.h): byte 4 is `pad4[0]`; making it a scalar `u8 f04;` would let func_002B0670
     drop its `SsInfo` view (the view proves a scalar member at 4 gives the original's registers;
     check with `--data` after the change).
   - New unit-local externs: `u8 D_0039C718` (.sbss), `u8 D_004E5723[]` (.bss; StateShop.c /
     StateConfig.c reach it only from asm), the rodata tables above.
   - `SsLerp` is the eighth local copy of the interpolator type (func_001B4EF0's first parameter).
   - Overlap to know about: types.h GameState declares `u8 flags[0x40]` at 0x2144 (to 0x2184), but
     this unit reads 12-byte stage records from 0x2150 to 0x2540 - flags is probably shorter (it is
     only a cast view here, nothing to change for the promotion).

## New idioms (verified here; copy into the guide's §6)

1. **A global read before a nested call argument**: `f(D_004E2DC4[0], g(), &x, &y)` evaluates the
   call `g()` first and loads the global after it; the original's `lw s3, D(delay slot of jal g)` =
   the global read into a block local first, `{ int c = D_004E2DC4[0]; f(c, g(), &x, &y); }`
   (func_002B4E30; frame 0x60 with s3 only then).
2. **The game's MIN / MAX spellings** (macros.h has the other compare): MIN `((a) > (b) ? (b) :
   (a))` for `slt at, n-1(v1), cur(v0); beqz; b J; sb v1 / daddu v1, v0; sb v1` (func_002B5B30 /
   func_002B5C50: `w->cur = SS_MIN(w->cur, w->n - 1)`; `n - 1 < cur ? n - 1 : cur` and macros.h MIN
   swap v0 / v1; a local `m = w->gn - 1; w->grp = m < w->grp ? m : w->grp` also matches); MAX `((a)
   < (b) ? (b) : (a))` for the in-place `slt at, px, m; beqz at, skip; daddu px, m` (func_002B4E30;
   macros.h MAX gives `slt at, m, px` and a `b`). The constant clamp `MIN(px, 0x78)` of the same
   function matched with macros.h MIN.
3. **s16 locals declared in the reverse order of their s-registers**: `s16 y; s16 x;` gave x = s1, y
   = s2 (the declaration-order rule; func_002B4E30). The `(s16)(...)` inner casts on
   `x += (s16)(0x78 - MIN(px, 0x78));` give the original's double `dsll32 / dsra32` per step.
4. **A byte of a record as a scalar member, not an array element**: `D_004C7844[0][st].pad4[0]`
   (Info64's `u8 pad4[2]`) gave another register chain for the `st * 0x64` (`addu v1, v1, a0` ...),
   a view with `u8 f4;` at the same offset (`((SsInfo *)D_004C7844[0])[st].f4`), a byte cast
   `((u8 *)&D_004C7844[0][st])[4]` or a record pointer `Info64 *r = &...; r->pad4[0]` all MATCH
   (func_002B0670; its sibling with `.f0` matched as it was).
5. **Store blasts of 2-4 records with constant values match with the commands in natural order**:
   func_002B5190 (48 stores in one block, interleaved across four records) and func_002B5330 (two
   blocks) matched at the first compile with `ss_at(l, x, y, w, h, a); ss_to(l, x, y, w, h, a, n);`
   per record in record order 13, 15, 11, 12 (the source's order of the four set-ups, not sorted by
   last store). func_002B4E30's single `ss_to` matched in its body order too (4 other orders gave
   the same schedule, 3 did not).
6. **Static callee keeps registers, transitively** (confirms the guide's rule): func_002B5C50 keeps
   t1 / t2 across the static func_002B5B30, which keeps a1-a3 / t0 across the static func_002B06D0
   (a leaf that writes only v0 / v1 / a0).
7. **`andi v1, t0, 0xFF; bne v1, t0` after a search loop = a compare of the byte the int came
   from**: the stage id `s = t[6]` (int) is searched in t[0..5]; the not-found exit of the
   original tests `(u8)s == s`. Written as an inline with an `int id` and a final
   `if ((u8)id == t[6]) return j; return -1;` - `t[6]` is CSE'd with the earlier load and its u8
   type adds the mask; a `u8 id` parameter puts the `andi` above the loop instead, a plain
   `t[6] == id` is folded away (func_002B5960, block exact).
8. **One shared else block for two failing tests plus a value loaded before an inline**: `if (A &&
   (p = e[0], ss_posc(t, s) <= p)) X; else Y;` - the `&&` gives the original's single `Y` block
   (nested ifs duplicate it), the comma operator loads `e[0]` before the inlined loop (hoisted, as
   the original; `e[0] < ss_posc(...)` loads it in each return path) (func_002B5960).

## What remains (9 functions, 21,632 bytes)

- Parked: func_002B5960 (0x1D0, colouring).
- Not attempted (all >= 0x400): func_002B0730 (0x420, 28 calls: a panel draw through the wrappers
  and the lerps), func_002B49C0 (0x470, 15 calls; the "%d" strings at 0x38DD60), func_002B4460
  (0x560, 12 calls; reads D_0038DCF0 and W.top), func_002B0B50 (0x600, 32 calls), func_002B5D10
  (0xDC0, 19 calls: the phase switch with jtbl_0038DD70 - a store blast for `ss_at` / `ss_to`, use
  `tools/store_decode.py` with `--base W=0x5C1D30,0x1F0 --rec W.lerp=0x5C1D38,0x14,22,lerp`), and
  the three VU0 ones func_002B1360 (0x9A0), func_002B1D00 (0x1290), func_002B2F90 (0x14D0).
- **Suggested next group**: func_002B0730, func_002B49C0, func_002B4460 (the non-VU0 draws, small
  end first), then func_002B5D10 with the store-decode method, func_002B0B50; the VU0 ones last.
  Once func_002B49C0 is C its "%d" / "" strings could come from C with a rodata range (the tables
  before them stay externs: they are data, not code).

## For the next review

- batch 65 ran `configure.py` while this batch read asm: for a minute or two `asm/` was being
  rewritten and `funcasm.py` / `refs.py` said "not found under asm/" or listed 0 users (refs2.txt
  had to be re-run). Harness agents should copy their unit's `asm/<Unit>.s` into their scratch
  folder at the start (done here) and re-run a lookup that returns nothing. Worth a line in the
  agent brief.
- The unit's small half is done; what is left is 8 large functions (3 VU0) plus one parked. A
  later SceneStageSel batch would be large-function work (cap 8).
- Variant generators again found the multi-part fixes in 1-2 runs each (func_002B4E30: 12 + 9
  variants); batch 67's `tools/gen_variants.py` would replace the per-function scripts.
