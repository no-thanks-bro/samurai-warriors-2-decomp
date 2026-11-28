# Batch 64: staging/SceneMugenSel.c from scratch (harness only)

Scope: a from-scratch `staging/SceneMugenSel.c` for SceneMugenSel.c (text 0x323930-0x327170, 31
functions, `config/file_map.csv` line 383), its smallest functions first, "draft all, compile
once". Harness only: no `ninja` / `configure.py`, nothing under `src/`, `include/`, `config/`.
Scratch: `scratch_mugensel/` (git-ignored; `unit.s` = the unit's asm, `g1..g5.txt` = compact asm
of the attempted functions, `callees.txt` = entry code of the callees (parameter widths),
`refs.txt` = callers, `gen_3256e0.py` / `gen_325e50.py` = variant generators (one dictionary of
spellings per part of the function, all combinations of the chosen keys written into one
`--variants` file; run with `tools/dk.sh python3`), `v_*.c` = the variant files).

**Result.** 27 of 31 functions MATCH in the harness (6,160 of 14,400 bytes): all 26 functions
under 0x400 bytes plus func_00325E50 (0x400). Nothing parked. 4 not attempted (all large).
`tools/dk.sh python3 tools/mwcc_try.py staging/SceneMugenSel.c --data` -> `27/27 match`,
`data OK` for the two literals ("%s" at 0x398E28, "SceneMugenSel.c" at 0x398E60);
`tools/verify.sh staging/SceneMugenSel.c` -> VERIFY PASS.

The unit is the shop's "mugen" stage select (StateShop.c calls it): a parts pack, 16
interpolators, a floor-group selector (phase 3) and a stage list (phase 4). Its wrappers are
SceneTitle's (func_002A7550 / func_002A75A0 / func_002A7740 on another pack), its text panels
ScenePreBattle's (font state save / restore) - those shapes matched at once.

The first compile of the 26 small drafts matched 23. About 22 harness runs in all (4 whole-file
runs, 18 `--variants` runs).

| addr | size | result | runs | notes |
|---|---|---|---|---|
| 0x323930 | 0x40 | MATCH | 1 | func_001B1460 wrapper, `(int i, f32 *pos, int a, int c, f32 sx, f32 sy)` |
| 0x323970 / 0x3239C0 | 0x50 / 0x70 | MATCH | 1 | SceneTitle's func_002A7550 / func_002A75A0 on W.buf |
| 0x323A30 | 0x50 | MATCH | 1 | func_001B1890 on another pack `D_005C1B04[0]`, image `D_004E2DF0[0]` |
| 0x323A80 | 0x50 | MATCH | 1 | SceneTitle's func_002A7740 (`u64`, CP_IMG) |
| 0x323AD0 / 0x323B20 | 0x50 x2 | MATCH | 1 | `u8 a; s16 r[4];` (a declared first = higher slot); `f32 pos[4]` zeroed |
| 0x323B70 | 0x270 | MATCH | 1 | panel draw; `MsWork *const w` with the first reads through `W.` (guide: folded before the branch, base after) |
| 0x324E20 | 0x160 | MATCH | 1 | four panels; `r[2] = 0x40; r[3] = 0x40; r[0] -= 3; r[1] -= 0x10;` in that order |
| 0x3253A0 | 0xB0 | MATCH | 4 | idiom 1 (`int y = ...` first in the body), `i <= 5` for `slti at` |
| 0x325450 / 0x3255E0 | 0x190 / 0x100 | MATCH | 1 | text panels; `D_004E0BF8[0] < func_00323850(...)` (u32 left operand loaded first) |
| 0x3256E0 | 0x240 | MATCH | 7 | the list; idioms 2-5 |
| 0x325920 / 0x325940 | 0x20 / 0x40 | MATCH | 1 | `u8` getters; 0x325940 `if (W.n == W.cur) return 0x38; return w->list[w->cur];` |
| 0x325980 / 0x325A70 | 0xF0 / 0xE0 | MATCH | 1 / 2 | step back / forward; `int k = w->n + 1;` first (idiom 6), `m = m > 0x32 ? 0x32 : m` |
| 0x325B50 | 0xD0 | MATCH | 1 | 100 random swaps; inline `ms_roll(n)`: `if (n != 0) return ms_rand() % n; return 0;` |
| 0x325C20 / 0x325CB0 | 0x90 / 0x1A0 | MATCH | 1 | stage tests on `MST(st)` (StateShop's struct view), the signed bit test of the guide |
| 0x325E50 | 0x400 | MATCH | 9 | builds the list; idioms 7 / 8 |
| 0x326E20 | 0x10 | MATCH | 1 | `u8` getter |
| 0x326E30 / 0x326FC0 | 0xB0 / 0x50 | MATCH | 1 | load / free the pack; store written in both arms |
| 0x326EE0 | 0xE0 | MATCH | 1 | set-up: stores in the original's source order, `func_00326250(1)` reusing the compare's a0 |
| 0x327010 | 0xB0 | MATCH | 1 | `w->timer--; if (w->timer == 0)` gives the `sb; lbu` re-read by itself; if / else-if chain |
| 0x3270C0 | 0xB0 | MATCH | 1 | the draw dispatcher |

## Types and data decided up front

- **One work block**: `extern MsWork D_005EC680;` (`#define W D_005EC680`), 0x190 bytes =
  0x5EC680-0x5EC810: `int f0` (set-up flag, D_005EC680), `CpBuf *buf` (D_005EC684, LINKDATA 1/0x33
  or 1/0x34), `MsLerp lerp[16]` (0x008, SceneTitle's StLerp layout; splat labels D_005EC688 ..
  D_005EC7B4), bytes `mode` (0x148, D_005EC7C8), `phase` (0x149), `prev`, `timer` (0x14B),
  `f14C`, `sel` (0x14D, floor group), `cur` (0x14E), `old`, `list[0x38]` (0x150), `n` (0x188),
  `top` (0x189). The file map's .bss row starts at 0x5EC684, but D_005EC680 is used only by this
  unit and StateShop's asm func_002DD770. Every access matched as a member.
- **Stage records** `MST(i)` = `&((MsTblSt *)D_00378680)->st[i]` (StateShop's struct view, 34
  bytes at +0x1E60): f4 (name index into D_00381E00), f14[2] (required game-state bits), f16 /
  f17 / f18 (level == / >= / <=), f19[2] (excluded D_004E2DF0 values), f1B (group, 0xFF = not
  offered), f1C[2] (stages that must not be in the list), f1E (item whose count must be >= 2).
- **Game state** through the cast view `MGS` (`MsGs`: bit array at 0x2542, 4-byte item records at
  0x2548 with the count at +3 = 0x254B, the bytes SceneTitle 0x29DB30 reads), `D_004E0FF0`
  (`s16 []`, = D_004DEAB0 + 0x2540, the highest floor).
- **Rodata**: "%s" and "SceneMugenSel.c" as C literals (all their users are C now), the other
  units' string pointers as `char *const` scalars (D_00389390 / 94 / 98 / D_00389740, as
  ScenePreBattle's D_00381AA0) and `char *D_00381E00[]`.
- **Linkage**: func_00325B50, func_00325C20, func_00325CB0 are `static` (defined above their only
  caller func_00325E50, which keeps a0 / a1 / t2-t8 across them); everything else global.

## Promotion list (for the real-build agent)

1. `config/units.csv`, between `saveload` (0x31FC30) and `tu_00332E20` (0x332E20), rodata range in
   before configure:
   `SceneMugenSel,c,0x323930-0x327170,0x398E28-0x398E70,,`
   The range = the file map's whole .rodata row: "%s" D_00398E28 (users func_00325450 /
   func_003255E0, both C; the C object pools them into one literal, 3 bytes, 4-aligned),
   jtbl_00398E30 (0x30 with 3 pad words; its only user is the asm func_00326250, so it migrates
   into that function's INCLUDE_ASM file), "SceneMugenSel.c" D_00398E60 (user func_00326E30, C).
   MWCC emits per function in source order, so the C literal / asm jump table / C literal order is
   the original's (as SceneTitle's range in batch 58). Not checked in a build (harness only). If
   the build fails on it: no range and `extern char D_00398E28[]` / `D_00398E60[]` in the two
   places instead (same code). No .data / .sdata / .bss from C.
2. configure, then `tools/promote.py SceneMugenSel` (placeholders `/* func_X: asm */`, 4 of them,
   nothing parked; the 31 functions are in address order - checked against functions.csv).
3. `--data` on the new file, then `ninja`. Expected +27 functions / 6,160 bytes.
4. **Linkage**: the three statics above have no asm caller left (func_00325E50 is C). Outside
   callers of the global ones: StateShop.c (C: 0x326250, 0x326E30, 0x326EE0, 0x326FC0, 0x3270C0)
   and StateShop's asm func_002DD770 (0x325920, 0x325940, 0x325980, 0x325A70, 0x326250, 0x326E20,
   0x326EE0, 0x327010). No .rodata / .data table holds a function address of this unit (grep of
   asm/data).
5. Headers / shared declarations (nothing changed in include/; each is a second C user of an
   existing local declaration unless marked; no type conflicts found):
   - new `include/SceneMugenSel.h`: `void func_00326250(int)`, `void func_00326E30(void)`,
     `func_00326EE0`, `func_00326FC0`, `func_003270C0` (StateShop.c drops its five local copies).
   - `extern u8 D_005EC7C8[]` (StateShop.c) is `W.mode` here - a second symbol for the same byte;
     keep StateShop's label (or export `MsWork` and write `D_005EC680.mode`, then re-check StateShop
     with `--data`).
   - SceneTitle.h: `void func_002A6F90(void)` (also a local copy in StateConfig.c) and
     `void func_002A75A0(int i, s16 *r, s16 *uv, int a, int c, int b)`.
   - `void func_001AD6D0(char *, int, int)` (PartsSugo6.c, StateConfig.c), `void func_001013D0(int)`
     (SceneTitle.c) -> types.h.
   - `func_0030DBC0` / `func_0030E9A0` and `int func_00323850(int, u8)`: same types as
     ScenePreBattle.c. New: `func_0030EE30` (same shape), `void func_0030F700(int x, int y, int z,
     int w, int h, void *col, int a, int b, int c)` (tu_0030F010; 9th argument on the stack).
   - `func_001B4EF0`: `MsLerp` is the seventh local copy of the interpolator type.
   - `MsSt` = StateShop.c `ShopSt` = ScenePreBattle.c `PbSt` (now with the fields above) - one
     shared stage-record type would serve all three.
   - New externs (only this file): `D_004E0FF0` (types.h GameState member candidate), `D_005C1B04`
     (`CpBuf *[]`), `D_005C1CD6` / `D_005C1CDC` (`u8 []`, SceneCharaSel's block), `D_0039C29C`
     (.sdata, address only, `u8 []`), D_00381E00 / D_00389390.. (rodata pointers),
     `func_002AABA0(s16 *r, int a, int c)` / `func_002A93F0(int i, s16 *r, int a, int c, int b)`
     (SceneCharaSel, asm).
   - font.h is included (batch 63); no local font declarations left.

## New idioms (verified here; copy into the guide's §6)

1. **Which strength-reduced IV gets the higher s-register follows the order of the expressions in
   the loop body**: in `for (i...) { if (n < i * 10) break; f(i * 10 + 1, ..., i * 0x22 + 0x97); }`
   the 10i IV took s4 and the 0x22i one s3 (the original the other way round); `int y = i * 0x22 +
   0x97;` as the FIRST statement of the body (before the break test) swapped them (MATCH). Argument
   order, operand order, explicit IV locals (20 bad) and `u32` / `u8` counters did not
   (func_003253A0). `i <= 5` gave the original's `slti at` (`i < 6` gave `slti v1`).
2. **A plain (non-const) pointer to the work block for "reads folded, loops on a base register"**:
   `MsWork *w = &W; int old = W.top;` then `while (w->cur < w->top) w->top--; ...`: the guard's two
   reads are folded `%lo` loads (the top load CSE'd with `old`, copied into a0 for the next guard)
   and the loops use the hoisted base `off(s1)`, as the original. `MsWork *const w` puts the guard
   reads in s1 too (55%), plain `W.x` gives a `lui` per access inside the loops (25%); mixed
   global / pointer guards 47-85% (func_003256E0).
3. **A call argument `a && b` whose `b` operand was loaded before the branch** (`beqz at, L0;
   lbu a0, list(delay)`, then `xor; b J; sltiu` / `daddu a1, zero`): a local for the shared operand
   and a ternary, `int k = w->list[i + w->top]; f(k, w->cur < w->n ? w->list[w->cur] == k : 0,
   ...)` - the plain `&&` gives `bne; li 1` branches (func_003256E0).
4. **Bound-first spellings for `slt at`** (the ModelSugo6 rule, two more cases): a select bound
   `(w->n > 6 ? 6 : w->n) > i` (the select itself as `n > 6 ? 6 : n` gave the original `slti at, n,
   7; beqz`), and `if (w->n > w->top + 6)` (also loads top before n, as the original);
   `w->list[i + w->top]` for `addu a1, s1, i; addu a0, a1, top` (`[w->top + i]` adds the other way).
5. **Two increments of a `for`**: `y += 0x20, i++` emits y's `addiu` first; the init `y = 0x8E, i =
   0` likewise (func_003256E0).
6. **`int k = w->n + 1;` before the modulo step** (`w->old = w->cur; w->cur = (w->cur + 1) % k;`)
   gave the original cur -> a0 / n -> a1 in both step functions; with `% (w->n + 1)` in place the
   two registers swap (func_00325980 / 0x325A70).
7. **Chained zero init of an inner loop keeps the IV set-up unfolded**: `for (i = m = 0; i < cnt;
   i++) ... cand[i] ...` gives the original `sll v1, t0, 2; addu v1, v1, sp; addiu t2, v1, 0x100`
   (the pointer IV computed from the zero counter after the guard); `m = 0; for (i = 0; ...)`
   folds it to `addiu t2, sp, 0x100` (6 instructions short). Same for `for (i = ct = 0; ...)`
   (`&g4[i]`). The order matters: `i = m = 0` (counter first) matched, `m = i = 0` was 14 bad
   worse at the same stage (func_00325E50).
8. **One counter variable for every loop of a function**: func_00325E50's eight loops all use `i`;
   with separate `j` / `k` counters the t-register colouring of three loops differed (12-34 bad,
   every loop form and pointer spelling tried), with `i` everywhere MATCH.
9. **Static leaf callees keep argument registers too** (confirms the guide's rule): func_00325E50
   passes `grp` / `m` in a0 / a1 to the static func_00325B50 and uses a0 (as the next loop's
   pointer) and a1 (the count) right after the call, and keeps t2-t8 across func_00325CB0 /
   func_00325C20 - all three `static` and defined above.
10. **The scratchpad LCG roll as an inline with the zero arm last** (`if (n != 0) return ms_rand()
    % n; return 0;`, effect's form) matched the shuffle's two rolls at the first compile
    (func_00325B50); `u32 % 100 < 30 ? 2 : 3` gives the `divu` + `sltiu` of func_00325E50.

## What remains (4 functions, 8,240 bytes)

- func_00324F80 (0x420, 13 calls): the floor-group button drawn by func_003253A0 as
  `(int floor, int sel, int x, int y, int alpha)` - magic-number divisions (0x88888889,
  0x66666667) on `y * 5 * 0x80` at entry; a3 / t0 kept in s3 / s5.
- func_003246D0 (0x750, 29 calls) / func_00323DE0 (0x8F0, 22 calls): the phase-4 / phase-3 panels
  (interpolators, text, func_00325940 / func_00323A80).
- func_00326250 (0xBD0, 2 calls): the phase switch (`sb a0, phase`, jtbl_00398E30, 9 cases) that
  sets up the 16 interpolators - a store blast: use `tools/store_decode.py` with `--base
  W=0x5EC680,0x190 --rec W.lerp=0x5EC688,0x14,16,lerp` and SceneTitle's command inlines.
- **Suggested next group**: func_00324F80 (smallest, self-contained), then func_00326250 with the
  store-decode method; the two panels last.

## For the next review

- The queue item asked for "~30 smallest"; the unit has only 26 under 0x400, so the batch took one
  large function (func_00325E50, the only caller of the three statics) to reach the cap and left
  the four larger ones.
- The rodata range of the promotion list is reasoned, not built (step 1 gives the fallback).
- Variant generators with one dictionary per part of the function (`scratch_mugensel/gen_*.py`)
  found both multi-part matches in 6-9 runs; a generic version (parts as files) would be a useful
  `tools/` script for the real-build agent.
