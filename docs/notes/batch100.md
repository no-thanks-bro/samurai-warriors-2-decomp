# Batch 100: staging/tu_00234E40.c (harness only)

**Summary.** New staging file `staging/tu_00234E40.c` for tu_00234E40, text 0x234E40-0x236970
(18 functions). **All 18 functions MATCH, 0x1B30 = 6,960 bytes; nothing parked.** The map's text
range is right at both ends (see "Unit boundary").

The unit is the full-screen flash / fade effect next to effect.c:
- Two effect records D_00598E20[2] (0x160 each), started from the `.data` table D_00369FD0[0x1F]
  (0x40 per row: colour, growth, times, repeat, texture id): alloc, free / repeat, start, step,
  init, start by id (func_00235B70, from tu_00257480 and other units), step all, is id running.
- The draw func_00235C60 (effect.c): an optional screen tint quad with a pulsing alpha
  (func_00235670, mode D_0039C108 set by func_00236940 / func_00236950), then per active record
  a texture set-up (func_00235E60) and eight 64-pixel scissor strips (func_00235530).
- Three packet builders for effect.c's func_001D02B0: func_00235E60 (with the FRAME /
  XYOFFSET blocks func_00234E40 / func_00234EC0), func_00236320, func_00236560.

Checks (live `include/`, no `-I scratch_100/inc`):
- `tools/dk.sh python3 tools/mwcc_try.py staging/tu_00234E40.c --data`: 18/18 match.
- `tools/verify.sh staging/tu_00234E40.c`: VERIFY PASS.
- `tools/dk.sh python3 tools/rodata_range.py --staging staging/tu_00234E40.c`: "its C functions
  use no .rodata".
- `tools/dk.sh python3 tools/loop_guards.py --unit tu_00234E40`: 0 functions with a
  constant-init guard.

Scratch is in `scratch_100/` (git-ignored): templates `t0a0.c`, `t320.c`, `t670.c`, `t9a0.c`,
`tc60.c`, `te60.c`, `t6320.c`, `t6560.c`, the variant files in `v/`, and a header snapshot
`inc/` (the final check above ran without it).

## Functions

All small functions were drafted together and compiled in one run ("runs" counts that shared
run as 1 for each of them).

| address | size | runs | result / what made it match |
|---|---|---|---|
| 0x234E40 | 0x80 | 1 | MATCH. FRAME_1 / XYOFFSET_1 for the 512 x 128 work frame, packet steps `sf_w4` / `sf_ad`. `static` |
| 0x234EC0 | 0xC0 | 2 | MATCH. Back to the screen, y offset by the field D_0039C3F0. The result through the parameter: `p = (u32 *)sf_ad(...)` in both branches, `return p;` (the original's `daddu v0, a0`). `static` |
| 0x234F80 | 0x80 | 2 | MATCH. Record alloc. The search loop runs on the global itself (`for (; D_0039C688 < 2; D_0039C688++)`); a `p = r` pointer IV fills the delay slot wrongly. `static` |
| 0x235000 | 0xA0 | 1 | MATCH. Record free; a repeating effect restarts through func_002350A0. `static` |
| 0x2350A0 | 0x280 | 2 | MATCH. Start from a table row. Members written directly (`r->buf[i].v[j]...`), `u32 j; u32 i;` in that order; TEX0 `(u64)func_00106D10(0x100) << 26 \| 0x11320 \| (u64)func_00106D10(0x80) << 30`. `static` |
| 0x235320 | 0x210 | 3 | MATCH. Step. The alpha fade `r->buf[k].v[j].rgba[3] = (a < 0) ? 0 : a;`: the ternary avoids the pad nop of an if-join in the loop. `static` |
| 0x235530 | 0x140 | 2 | MATCH. Eight scissor strips of a record buffer. The scissor value with its call goes into a local after the tag stores, then `q = sf_adv(q); q = sf_ad(q, v, 0x40);` (effect.c func_001D01A0's form). `static` |
| 0x235670 | 0x330 | 4 | MATCH, see below. `static` |
| 0x2359A0 | 0x1D0 | 2 | MATCH. Init. The two quad loops index the arrays (`SF_Q(D_00598D60[i], ...)`); one pointer variable reused for both loops is a later web and swaps the counter / IV registers (t1 / t2) |
| 0x235B70 | 0x90 | 1 | MATCH. Start by id: `int ok = 0; if (k < 0x1F && !(D_004E2F70[0] & 2)) {...}`. Returns int |
| 0x235C00 | 0x60 | 1 | MATCH. Step all records |
| 0x235C60 | 0x1B0 | 2 | MATCH. Draw. For-init order `r = D_00598E20, i = 0`; the texture id re-read through `((SfTbl *volatile)t)->tex` (batch 97's reload idiom) |
| 0x235E10 | 0x50 | 1 | MATCH. Is effect id running |
| 0x235E60 | 0x4C0 | 3 | MATCH, see below |
| 0x236320 | 0x240 | 4 | MATCH. Black sprite strips. Each block of direct stores ends with its own `p = (u32 *)(q + 6);` (new idiom 2). One of the 4 runs only re-showed the shared compile |
| 0x236560 | 0x3E0 | 8 | MATCH. Work-frame strips back onto the screen, then a scissor by D_004C45A0.b0 / D_0039C568. Block ends as in 0x236320; the first tail branch needs the plain macro (new idiom 3) |
| 0x236940 | 0x10 | 1 | MATCH. Tint mode k |
| 0x236950 | 0x20 | 1 | MATCH. Tint off (mode 3) |

About 25 harness runs for the large functions and the shared draft run; all within the caps.

### 0x235670 (screen tint: alpha towards 48, quad grows with it)

Four runs; the third and fourth were region-wise templates (`tools/join_variants.sh`):
- The angle as two statements: `D_0039C690 += 0.017453292f; D_0039C690 = wrap_h(D_0039C690);`.
  One expression puts the constant / the load in the swapped FPRs.
- `d = 48.0f - *(volatile f32 *)&D_0039C68C;`: the volatile first read makes the second read
  (`x = D_0039C68C + d;` after the clamp) a reload, as in the original.
- The upper bound is `x = (48.0f > x) ? x : 48.0f;`, the guide's suspected game MIN form
  `((a) > (b) ? (b) : (a))` with a = 48. The game macro `MIN(x, 48.0f)` and three other
  spellings give the wrong branch layout.
- The lower bound `D_0039C68C = MAX(0.0f, x);` (macros.h).

### 0x235E60 (texture set-up for the work frame)

Three runs. The draft had everything but one block right (82.8%):
- TEX0 is computed into a local with its two calls after the ALPHA words are stored, then
  `q = sf_adv(q); q = sf_ad(q, v, 6);` (same form as 0x235530).
- The texture's ST / XYZ2 block (PACKED, `0x202B400000008002` / regs 0x42) stores S and T of
  the first vertex from two registers set by `daddu rX, zero, zero`, not from `$zero`, and the
  frame is 0x10 larger than the saves need. Both come from **address-taken f32 locals**:
  `{ f32 s = 0.0f; f32 t = 0.0f; p[0] = *(u32 *)&s; p[1] = *(u32 *)&t; ... }`. A union
  (`s.f = 0.0f; p[0] = s.i;`) gives the same code. Plain `((f32 *)p)[0] = 0.0f` or f32 locals
  stored as floats give `sw $zero`.
- The block ends with `p = (u32 *)(q + 8);`. `p += 16;` folds its add into the next step's add
  (one `addiu 0x48` instead of `0x40` + `0x8`).

## New idioms

1. **A float constant word stored from a GPR copy of zero (`daddu rX, zero, zero; sw rX`), and
   a frame 0x10 larger than the saves need**: address-taken f32 locals,
   `f32 s = 0.0f; p[0] = *(u32 *)&s;` (or a union). The locals keep their (unused) frame slot.
   1.0f stays a plain `((f32 *)p)[2] = 1.0f` (`lui 0x3F80` into a GPR, then `sw`).
2. **A block of direct stores followed by more packet steps keeps its own pointer add only as
   its own statement from the block's base pointer**: `p = (u32 *)(q + n);`. Both `p += n` and
   passing `(u32 *)(q + n)` straight into the next inline fold the two adds into one.
   (0x235E60, 0x236320, 0x236560; the loop end `p = (u32 *)(q + 4)` of 0x235E60 is the same.)
3. **An OR of two terms that each hold a call, where the original calls the right-hand
   function first**: write the plain expression. MWCC evaluates the heavier term first (here
   the one with the signed `/ 2`) and keeps it across the other call, and the `or` keeps source
   order (`or x1, y1`). 0x236560: `SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() / 2 - 1)`.
   Every spelling that computes the shifted y1 term into a temporary first (14 tried: `v`, a
   new u64, a block-local; `|` / `|=` / `+`; either operand order) gives the same code with the
   `or` operands swapped (1 bad). An int temporary passed into the macro converts it only after
   the second call (16 bad).
4. **The game's MIN is `((a) > (b) ? (b) : (a))`** (confirms the guide's guess, float case):
   0x235670's `x = (48.0f > x) ? x : 48.0f`. The macros.h form `((a) < (b) ? (a) : (b))` does not
   match.

## Parked

None.

## Promotion list

- `config/units.csv`: add `tu_00234E40,c,0x234E40-0x236970,,,` between the `StatePreBattle,...`
  row and the `tu_00236970,...` row.
  - No C-emitted data: `rodata_range.py --staging` says "its C functions use no .rodata".
  - All data is extern, so the rodata / data / sdata columns stay empty.
- Data of the unit (file_map.csv rows; refs.py shows every symbol used only by this unit):
  - `.data` 0x369FD0-0x36A7F0: D_00369FD0[0x1F] (0x40 rows, to 0x36A790), D_0036A790 (2 qwords),
    D_0036A7B0 (4 qwords), the last two DMA ref blocks of func_00235C60.
  - `.sdata` 0x39C104-0x39C110: D_0039C104 (free records), D_0039C108 (tint mode).
  - `.sbss` 0x39C688-0x39C698: D_0039C688, D_0039C68C, D_0039C690.
  - `.bss` 0x598CA0-0x5990E0: D_00598CA0[2], D_00598D60[2] (0x60 quads), D_00598E20[2] (0x160
    records).
- Linkage (from refs.py):
  - `static`: func_00234E40, func_00234EC0 (both only from 0x235E60), func_00234F80,
    func_00235000, func_002350A0, func_00235320, func_00235530, func_00235670. All their callers
    are in this unit.
  - Global:
    - func_002359A0 (effect.c func_001C6AB0), func_00235C00 (func_001C6B10), func_00235C60
      (func_001CFA50);
    - func_00235E60 (effect.c func_001D02B0 and this unit's func_00235C60), func_00236320,
      func_00236560 (func_001D02B0);
    - func_00235B70: tu_00259B30 (2), tu_001D5740, tu_0024EDC0, tu_0025A2A0, tu_00257480;
    - func_00235E10: tu_00259B30;
    - func_00236940: tu_0025A2A0; func_00236950: tu_001D5740, tu_0025A2A0.
- Header and prototype notes:
  - func_00235B70 returns int (`ok`). tu_00257480.c line 113 declares `void func_00235B70(int k);`
    (its caller ignores the result). A new `include/tu_00234E40.h` should say `int`.
  - effect.c declares this unit's functions locally (lines 163, 178, 187, 240-242). Line 240 has
    `u32 *func_00235E60(void *p, int a, int b);`; the definition is `(u32 *p, int a, int tex)`.
    Moving these lines into `include/tu_00234E40.h` would unify them.
  - Header candidates used here from other units: D_003689F0 (`u64[]`, TEX0 per texture id, 5
    units), D_0039C568 (`int`, effect.c and 4 more units), func_00106D10 (`int (int n)`,
    tu_00106C10_gs, log2 rounded up; declared nowhere yet), func_00100F80 / func_00100F90
    (declared locally in MiniMap.c and MotionManager.c).
  - D_004C45A0.b0 comes from MotionManager.h (`s8 b0:1`), D_004E2F70 and func_00118BC0 from
    types.h.

## Unit boundary

- Start: StatePreBattle.c (its `__FILE__` unit in file_map.csv) ends at 0x234E40. Its `.bss`
  ends at 0x598CA0, where this unit's `.bss` starts.
- End: 0x236970. Nothing in tu_00236970 uses this unit's data or functions (refs.py), and this
  unit calls nothing there (its callees are func_00100F80 / func_00100F90, func_00106D10 and
  func_00118BC0).

## What remains

Nothing. Next step: promote with the row above. A suggested next harness group is the
neighbour tu_00236970 (0x236970-0x23A040, 37 functions).

## For the next review

- Idioms 1-3 are new and general for packet code; they are worth guide lines (§6 packet steps).
- Idiom 4 settles the guide's open note on the game's MIN form (float case).
- funcasm / refs crashed with FileNotFoundError while batch 99's configure rewrote `asm/` (as
  the brief warns); re-runs worked.
