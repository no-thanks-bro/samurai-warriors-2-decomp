# Batch 183 - the sibling families tu_001AABA0 and tu_0033F1B0 from scratch (staging, harness only)

## Summary

- **tu_001AABA0** (`staging/tu_001AABA0.c`): **26 of 26 match** (0x1AABA0-0x1AD1A0, 0x2600
  bytes) - the file map's row (22 functions) plus the next two rows tu_001ACA90 and
  tu_001ACD60 (2 functions each), which are members of the same family (see "Unit boundary -
  tu_001AABA0"). The button icons of font.c's message text: twelve pairs of a packet
  filler (0x210) and a wrapper (0xC0), then two 0x220 functions that do both in one body.
  One body macro per kind (`T1AA_FILL`, `T1AA_DRAW`, `T1AA_SPRITE`); 2 compile runs.
- **tu_0033F1B0** (`staging/tu_0033F1B0.c`): **14 of 14 match** (0x33F050-0x341060, 0x2010
  bytes) - the file map's row (13 functions) plus the row before it, tu_0033F050 (1
  function, the single-side dispatcher of this unit's table; see "Unit boundary -
  tu_0033F1B0"). The side tests of a moving point against a stage-object box (VU0
  `vu0InterVectorXYZ` + EE `min.s` / `max.s`) and the push-out func_0033F1B0 (0x4D0).
- Total: **40 functions, 0x4610 bytes, nothing parked.**
- Check: `tools/dk.sh python3 tools/mwcc_try.py staging/<Unit>.c --data` (26/26 and 14/14, no
  data items) against a copy of include/ and against the live include/.

(The session was cut by a power loss right after it started; nothing had been written then.
It restarted from the queue item; the scratch copies were re-made.)

## Per-function table - tu_001AABA0

All 26 at the first compile of the family form (run 1: the first pair alone, run 2: all 26).
Each filler is `T1AA_FILL(tex, u0, v0, u1, v1)` (texture word p[3], then the sprite words
p[4..8] as cmnparts.c func_001B0E20 writes them), each wrapper `T1AA_DRAW(filler, tex)`.

| function | size | texture id | texel rectangle | result |
|---|---|---|---|---|
| func_001AABA0 / func_001AADB0 | 0x210 / 0xC0 | 0x3F03 | (200,96)-(220,116) | MATCH / MATCH |
| func_001AAE70 / func_001AB080 | 0x210 / 0xC0 | 0x3F04 | (220,96)-(240,116) | MATCH / MATCH |
| func_001AB140 / func_001AB350 | 0x210 / 0xC0 | 0x3F05 | (240,96)-(260,116) | MATCH / MATCH |
| func_001AB410 / func_001AB620 | 0x210 / 0xC0 | 0x3F06 | (260,96)-(280,116) | MATCH / MATCH |
| func_001AB6E0 / func_001AB8F0 | 0x210 / 0xC0 | 0x3F07 | (280,96)-(300,116) | MATCH / MATCH |
| func_001AB9B0 / func_001ABBC0 | 0x210 / 0xC0 | 0x3F07 | (300,96)-(320,116) | MATCH / MATCH |
| func_001ABC80 / func_001ABE90 | 0x210 / 0xC0 | 0x3F07 | (320,96)-(340,116) | MATCH / MATCH |
| func_001ABF50 / func_001AC160 | 0x210 / 0xC0 | 0x3F08 | (340,96)-(360,116) | MATCH / MATCH |
| func_001AC220 / func_001AC430 | 0x210 / 0xC0 | 0x3F09 | (360,96)-(380,116) | MATCH / MATCH |
| func_001AC4F0 / func_001AC700 | 0x210 / 0xC0 | 0x3EF9 | (0,164)-(20,184) | MATCH / MATCH |
| func_001AC7C0 / func_001AC9D0 | 0x210 / 0xC0 | 0x3EFA | (20,164)-(40,184) | MATCH / MATCH |
| func_001ACA90 / func_001ACCA0 | 0x210 / 0xC0 | 0x3EFB | (40,164)-(80,184) | MATCH / MATCH |
| func_001ACD60 (one body) | 0x220 | 0x3EFC | (80,164)-(120,184) | MATCH |
| func_001ACF80 (one body) | 0x220 | 0x3F43 | (380,96)-(420,116) | MATCH |

What it took: nothing beyond the known sprite form. The second corner's y is
`T1AA_Y(h) + T1AA_Y(y)` (each scaled 640/480 * 448/512 on its own, h first - cmnparts.c
scales `h + y` as a whole), x is `(w + x) << 4`; z = `0xFFFE - z` for both corners.

## Per-function table - tu_0033F1B0

| function | size | table slot | result | runs | what it took |
|---|---|---|---|---|---|
| func_0033F050 | 0x160 | - | MATCH | 1 | `D_00399520[k * 2](h)` (the axis tests are the even slots); chained `g.a.x = g.b.x = ...` |
| func_0033F1B0 | 0x4D0 | - | MATCH | 4 | template; `m = m * 1.2f;` as its own statement (idiom 2) |
| func_0033F680 | 0x250 | 520[0] +x side | MATCH | 2 | the clamps as `T33F_CLAMP` (both bounds before the value, idiom 3) |
| func_0033F8D0 | 0x260 | 520[4] -x side | MATCH | 1 | |
| func_0033FB30 | 0x260 | 520[6] -z side | MATCH | 2 | |
| func_0033FD90 | 0x250 | 520[2] +z side | MATCH | 1 | |
| func_0033FFE0 | 0x220 | 520[1] diagonal | MATCH | 3 | box reads through the SPR macro (idiom 1), `dz` declared before `dx` |
| func_00340200 | 0x220 | 520[3] diagonal | MATCH | 2 | same |
| func_00340420 | 0x220 | 520[5] diagonal | MATCH | 2 | same |
| func_00340640 | 0x220 | 520[7] diagonal | MATCH | 1 | |
| func_00340860 | 0x200 | 540[0] diagonal, no margin | MATCH | 2 | idiom 1, `dz` before `dx` |
| func_00340A60 | 0x200 | 540[1] | MATCH | 1 | |
| func_00340C60 | 0x200 | 540[2] | MATCH | 1 | |
| func_00340E60 | 0x200 | 540[3] | MATCH | 2 | idiom 1 |

Runs counted per function (a run compiled several of them at once). The axis tests take
the segment start p = h->f0, the distance e from p to the side, t = e / d along the
segment, the crossing point's position s across the side (0..1 of the side length); the
diagonal tests the same along a 45-degree normal with k = the speed towards the side.

## New idioms

1. **Pointer read through the scratchpad macro in each expression, not a local** (all
   twelve tests; 0x33FFE0 / 0x340200 / 0x340860 / 0x340E60 matched only so): with
   `T212Box *g = SPR(T212Box *, 0x71C);` the difference `p->x - g->b.x` gave p->x the higher
   FPR (3 bad); `p->x - SPR(T212Box *, 0x71C)->b.x` (macro `T33F_GROWN->b.x`) loads b.x into
   the higher one, as the original. With the macro form the order of the pointer locals no
   longer matters either (0x33FB30 needed `p, b, g` with locals; with the macro any order).
   Declaration orders of the float locals did not move it (120-permutation run). The reads
   after a store re-read the pointer from the scratchpad (`lw v1, 0x718(v1)` again), which
   is what the macro does anyway.
2. **A constant multiply keeps its operand order only as its own statement** (0x33F1B0):
   `m = x / y * 1.2f * h->fC` and `1.2f * m` both gave `mul.s f0, f0(1.2), f2(m)`; the
   original's `mul.s f0, f2(m), f0(1.2)` came from `m = x / y; m = m * 1.2f; m = min(m *
   h->fC, h->fC);` (and `m *= 1.2f; m *= h->fC;`). `(f32)1.2` changed nothing; `1.2` (double)
   calls dpmul.
3. **Clamp with both bounds first**: `lo = min(a, b); hi = max(a, b); v = min(max(v, lo), hi);`
   (a block macro or two locals) - nesting the calls (`min(max(v, min(a, b)), max(a, b))`)
   or an inline function evaluates them in another order (8 bad).
4. **`vu0InterVectorXYZ` is proven** (vu0.h marks it UNTESTED; it is exact in all twelve
   tests: `lqc2 vf4, (a); lqc2 vf5, (b); ...; vmove.w vf9, vf4; ...; sqc2 vf9`). Its comment
   in vu0.h can say SOLVED 0x33F680 at the promotion.
5. Float compares in these tests follow the guide's forms: `X > Y` -> `c.le.s X, Y; bc1t`,
   `X >= Y` -> `c.lt.s X, Y; bc1t`, `X < Y` / `X <= Y` direct with `bc1f`; the original
   writes the constant first (`0.0f <= d`, `0.1f < e`, `-0.1f > e`).

## Promotion list - tu_001AABA0

- `config/units.csv` row, between `tu_001A1EB0` and `cmnparts`:
  `tu_001AABA0,c,0x1AABA0-0x1AD1A0,,,`
  (the text range covers the file map's rows tu_001AABA0, tu_001ACA90 and tu_001ACD60;
  join them in `config/file_map.csv` and set `config/functions.csv`'s tu_name of
  func_001ACA90 / func_001ACCA0 / func_001ACD60 / func_001ACF80 to tu_001AABA0, as batch 156
  did for tu_002166E0).
- Data: none of its own; no .rodata from C (`--data` lists no item). D_004E3070 is an extern
  `u64 []` (MiniMap.c's declaration; it is cmnparts.c's `D_004E2FE0.tex.h[0]`). A shared
  `extern u64 D_004E3070[];` could go to cmnparts.h when a second C unit wants it.
- Linkage: the twelve fillers (func_001AABA0, AAE70, AB140, AB410, AB6E0, AB9B0, ABC80,
  ABF50, AC220, AC4F0, AC7C0, ACA90) are called only by their own wrapper - static
  candidates (matched global; their wrappers save every argument in s-registers, so static
  should change nothing; try with tools/make_static.py). The wrappers and the two one-body
  functions are called by font.c (func_001463B0); func_001AB080 also by tu_002F9D10.c and two
  asm functions of PartsSugo6.c: global.
- Prototypes: font.c and tu_002F9D10.c declare the wrappers `void (int x, int y, int z, int
  a, int pri, u32 w, u32 h)`. Here `w` / `h` are `int`: the fillers and the one-body
  functions divide `h * 640` signed (`mult` by 0x88888889, `sra`, `srl 31`), so `int` is the
  definition's type. For the wrappers the type makes no code difference. At the promotion a
  header `include/tu_001AABA0.h` with the 14 wrapper prototypes (int w, h) can replace
  font.c's local block (font.c lines 93-107; its comment calls func_001ACCA0 "tu_001ACD60") and
  tu_002F9D10.c's line 171.
- Nothing parked.

## Unit boundary - tu_001AABA0

- **Start 0x1AABA0 stays.** tu_001A9210 (6 functions, before it) is other code: its callers
  are tu_001B5390, saveload.c and tu_00268030, it has its own .rodata (D_00377D10) and none of
  its functions calls the family or is called by it (both read the common D_004E3070, as 23
  units do).
- **End: 0x1AD1A0, not 0x1ACA90.** The rows tu_001ACA90 (func_001ACA90 0x210 /
  func_001ACCA0 0xC0) and tu_001ACD60 (func_001ACD60 / func_001ACF80, 0x220 each) are members
  of the same family: func_001ACA90 / func_001ACCA0 differ from the first pair only in the
  texture id (0x3EFB, the next after 0x3EF9 / 0x3EFA) and the texel rectangle; the two
  0x220 functions are the filler's and the wrapper's code in one body (ids 0x3EFC, 0x3F43);
  all four are called only by font.c's func_001463B0, like the other 22, and none of the
  three rows has data of its own. tu_001AD1A0 (3 functions) after them is a different kind
  of code (a general sprite helper, func_001AD6D0 has 15 callers in 12 units): the end is
  0x1AD1A0.
- So: **one unit tu_001AABA0 = 0x1AABA0-0x1AD1A0** (26 functions); the file map's rows
  tu_001ACA90 and tu_001ACD60 go into it (`NEEDS FABLE: yes - boundary`).

## Promotion list - tu_0033F1B0

- `config/units.csv` row, between `tu_00332E20` (or `tu_0033BE60` once item 181 has promoted
  it) and `tu_00342260`: **`tu_0033F050,c,0x33F050-0x341060,,,`** - the unit starts with
  func_0033F050, so by the naming rule it becomes tu_0033F050 (rename the staging file to
  `staging/tu_0033F050.c` at the promotion; the commit of this batch keeps the queue's name
  `staging/tu_0033F1B0.c`). Join the file map's rows tu_0033F050 and tu_0033F1B0 and set
  func_0033F050's tu_name to the new name (or keep tu_0033F1B0 as the name with the range
  0x33F050-0x341060 - the main session's choice).
- Data: no .rodata / .data from C (`--data` lists none). The eight normals D_003994A0 ..
  D_00399510 (0x3994A0-0x399520, used only by this unit) and the two tables D_00399520 /
  D_00399540 (0x399520-0x399550, holding this unit's twelve tests; read by tu_00212E40.c,
  tu_00341980 and func_0033F050) stay externs in the shared asm .rodata. (Defining them in C
  later would need the range 0x3994A0-0x399550 with all ten items in C, in address order.)
  The file map's .rodata row 0x3994A0-0x399560 is too wide: D_00399550 is tu_00341D40's.
- Linkage: all global. The twelve tests have no direct caller (only the tables), func_0033F050
  and func_0033F1B0 are called by tu_00212E40.c.
- Prototypes: tu_00212E40.c's `void func_0033F050(T212Hit *h, T212Box *b, int k)`, `void
  func_0033F1B0(T212Hit *h)` and `int (*const D_00399520[])(T212Hit *h)` agree. The hit record
  is the same as tu_00212E40.c's T212Hit (0x30) and types.h SecHit (0x30), but these tests
  also write a normal at 0x30 (T33FHit, 0x40). Either keep each unit's own view, or move one
  type with the 0x30 normal into tu_00212E40.h at the promotion.
- `#include "SecretsScene.h"` for func_001FA700 (float, called by func_0033F1B0).
- vu0.h: `vu0InterVectorXYZ` -> SOLVED (idiom 4).
- Nothing parked.

## Unit boundary - tu_0033F1B0

- **Start: 0x33F050, not 0x33F1B0.** The row tu_0033F050 (one function, before it) has no data
  of its own; func_0033F050 sets up exactly the scratchpad arguments this unit's tests read
  (0x710 / 0x714 side lengths, 0x718 / 0x71C box pointers, a stack box) and calls
  `D_00399520[k * 2]`, the table of this unit's functions that sits in this unit's .rodata
  row. Batch 180 called the row unrelated to tu_0033BE60 (right) and did not take it; before
  it, tu_0033BE60 (the board-game AI) has nothing in common with it. tu_00212E40.c is a
  separate file that also runs the tables, so the table alone would not prove it; the
  adjacency plus the shared scratchpad protocol and no data of its own do (brief §5).
- **End 0x341060: stays, with a doubt.** tu_00341060 (one function: the ground height under a
  point, called by SecretsScene.c's func_001FA700 / func_001FA740, which func_0033F1B0 calls)
  uses only the global D_004E2DC0. The rows after it - tu_003412E0 (3), tu_00341980 (2),
  tu_00341D40 (3) - belong to the same hit system: tu_00341980's func_00341980 /
  func_00341AD0 run D_00399520 / D_00399540 too, tu_00341D40 and tu_00341980 share the .bss
  D_005F2C50 (with tu_00212E40.c), and their .rodata items follow this unit's directly but in
  **reverse** text order: D_00399550 (tu_00341D40), D_00399560 (tu_00341980), D_00399570
  (tu_003412E0). That order fits neither three separate files in link order nor one file in
  a simple way, so the rows are left as they are. A later from-scratch batch of those rows
  should decide whether 0x33F050-0x342260 is one file.
- So: **one unit 0x33F050-0x341060** (14 functions); the file map's row tu_0033F050 goes into
  it (`NEEDS FABLE: yes - boundary`).

## What remains

- tu_001AABA0 and tu_0033F1B0: nothing - both families are complete; they can be promoted as
  they are once the boundary rows are decided.
- The "if budget is left" unit tu_00167600: see its section below (if present).

## For the next review

- Two boundary changes: tu_001AABA0 takes the rows tu_001ACA90 and tu_001ACD60 (end
  0x1AD1A0); tu_0033F1B0 takes the row tu_0033F050 (start 0x33F050, name tu_0033F050 by the
  naming rule). The rows tu_00341060 .. tu_00341D40 after it may be the same file (their
  .rodata in reverse text order) - worth one from-scratch batch that decides it.
- Idiom 1 (a pointer read through the SPR macro in every expression instead of a local) is
  new and cheap to try on parked functions with an FPR / GPR swap where the original keeps
  scratchpad pointers (tu_00212E40.c uses the same scratchpad words).
- vu0.h's `vu0InterVectorXYZ` comment can move from UNTESTED to SOLVED.
