# Batch 192 (harness only): the new units tu_001B5390 and tu_001A9210 from scratch (staging)

## Summary

- **tu_001B5390** (`staging/tu_001B5390.c`): **31 of the 32 functions under 0x400 match**
  plus the template func_001B57F0 (0x40C) - 31 C functions, 2 parked (func_001B6660 93.3%,
  func_001BF3A0 91.0%). The 11 other large functions (0x474-0x1EF0) stay asm placeholders, as
  the queue said (func_001B5E40 0x474, the second template, not started).
- The message / menu window system: five window slots `W.e[0..4]` (T1B5Ent, 0x128: position,
  size, margins, text, state, timer, colour, pad), each with its own GS packets (frames,
  shaded bodies, font quads), slot-specific sub-records (W.s2 / s3 / s4), the option list
  D_004E5BD0, the screen fade D_004E5BCC and the layout flag D_004E5BD8. Per frame:
  func_001B6D10 (input), func_001BF3A0 (option list), func_001BEFC0 (window draws),
  func_001BF630 (fade).
- The unit's `.bss` is 0x4E3090-0x4E5BE0, not the file map's 0x4E3390-0x4FC4B4 (see "Unit
  boundary - tu_001B5390").
- **tu_001A9210** (`staging/tu_001A9210.c`): **all three functions under 0x400 and the
  template func_001AA340 (0x4A0) match** (4 of 6; func_001A9210 0x710 and func_001A9DE0 0x558
  stay asm). The window frame / body / bar pieces that tu_001B5390 draws with.
- Boundary: both rows are units of their own (see the two "Unit boundary" sections).
- Check: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_001B5390.c --data` - 31/31 match;
  `tools/dk.sh python3 tools/mwcc_try.py staging/tu_001A9210.c --data` - 4/4 match; both
  against a copy of include/ (`-I scratch_b192/inc`) and against the live include/.

## Per-function table - tu_001B5390

Runs = compile runs of that function (a run compiles all its variants at once).

| function | size | runs | what made it match |
| --- | --- | --- | --- |
| func_001B5390, 6640, 6810, 68B0, 69A0 | 0x1C-0x3B8 | 1 | first form |
| func_001BEED0, BEF60, BF130, BF220, BF250 | 0x24-0xE8 | 1 | first form |
| func_001BF560, BF830, BF860, BF890 | 0x24-0x48 | 1 | first form |
| func_001B5750, 5780, 57B0 | 0x2C-0x34 | 2 | `T1B5Ent *e = &W.e[i]; e->x = x;` (direct `W.e[i].x` folds 0x2574 into `%lo`: 22%) |
| func_001BF340, BF370 | 0x28 each | 2 | the option list as `extern u8 D_004E5BD0[]` + `(T1B5Msg *)` cast (an `extern T1B5Msg[]` folds the member offsets into `%lo`) |
| func_001B5C00 | 0x190 | 5 | slot 0/1's packet clears through one pointer re-aimed (`a = &W.a[0]; ...; a = &W.a[1]; ...`), the top stores in the original's order, case 3 in field order; `static` |
| func_001BF1E0 | 0x34 | 2 | matched once func_001B5C00 (static, defined above) matched: the loop counter stays in t2 across the call |
| func_001B5D90 | 0xA8 | 2 | `int k;` declared before `u64 t` (t gets the lower s-register) |
| func_001BEFC0 | 0x16C | 2 | `T1B5Ent *e = &W.e[i];` at the loop top (its `addiu` lands in the state test's delay slot) |
| func_001BF590 | 0x98 | 3 | the mode stored as `f[0] = (s8)m` (an unmasked `sb a0`; plain `f[0] = m` stores the `andi` result), `return !busy;` |
| func_001BABD0 | 0x348 | 2 | `w = e->w;` in each of the three height arms (the original loads w three times) |
| func_001BF630 | 0x1FC | 2 | the fade as a struct view `T1B5Fade *f = (T1B5Fade *)D_004E5BCC` (u8 indexing: 92.1%) |
| func_001B6D10 | 0x3A8 | 2 | `int trig = padn_trig(e->pad);` (a u16 local adds an `andi 0xFFFF`) |
| func_001B62C0 | 0x194 | 2 | pointer locals re-aimed: `q = &c->q1[3]; ...; q = &c->q2[3];`, `g = &c->t1; ...; g = &c->t2;` (65.3% with direct members) |
| func_001B6460 | 0x1E0 | 3 | the slot-4 packet as five arrays (a[2], b[2], c[2], e[2], f[3]) so one pointer IV serves both quads of a loop; the font texture as an inline that returns from each arm (`t1b5_ftex`, the extra `b join; nop`); `int k` first |
| func_001B6A40 | 0x2CC | 5 | the trigger read through `t1b5_trigw(int k)` with a `(u32)k` index: the pad index is computed again, not CSE'd with padn_rep's |
| func_001B57F0 (template) | 0x40C | 2 | first form except the right-hand objects of slot 4: their 8th argument is 1 (mirrored), not 0 |

## Per-function table - tu_001A9210

| function | size | runs | what made it match |
| --- | --- | --- | --- |
| func_001A9920 | 0xF8 | 1 | first form: nine packets of texture 0x3EF4, func_001A9210(p[0], ...), send them |
| func_001A9A20 | 0x3B4 | 2 | `h5 = h / 5;` assigned right before its first use and the colour pointer `c = D_00377D10[col]` right before the first colour store (declared at the top with initialisers: 22.3%) |
| func_001AA7E0 | 0x3BC | 1 | `w = (w > 0x120) ? w : 0x120;` (the `bnez; nop; b; nop` shape; every if form 98.7%) |
| func_001AA340 (template) | 0x4A0 | 1 | `int m = w - 0x18;` declared first, then the two y values |

## Parked functions (`staging/nonmatching/tu_001B5390/`)

| function | size | best | class | residual |
| --- | --- | --- | --- | --- |
| func_001B6660 | 0x1A4 | 93.3% | scheduling | slot 3's `e->time = 0`: the original keeps `sb zero, 0x122(s0)` before the flag load with `beq; nop`, ours fills that delay slot with it (one instruction short). Same class as SceneCharaSel 0x2AD970 (unsolved). 7 runs + the pragma sweep. |
| func_001BF3A0 | 0x1BC | 91.0% | scheduling / registers | the not-selected text arm: the original loads `it->a` after the four colour stores, ours before; loading it late in C moves `it` from a1 to t1 for the whole loop (86.5%). 7 runs + the pragma sweep. |

Both headers list what was tried and a next step. Each got one `tools/pragma_variants.py` run
(57 settings, none better).

## New idioms (for the guide)

- *A static struct's member through a base register*: when a member access must keep the
  displacement in the load (`lw a0, 0x0(s2)` after `addiu s2, %lo(D)`), declare the object as
  `extern u8 D[]` and use a typed view `T *m = (T *)D;` (an `extern T D[]` folds every member
  offset into `%lo`). Same rule for a record of an array: `T1B5Ent *e = &W.e[i]; e->x = ...`.
- *Two packets cleared through one pointer*: `a = &W.a[0]; a->...; a = &W.a[1]; a->...` (one
  re-aimed local) gave the original's base registers; two locals or direct members did not
  (func_001B5C00, func_001B62C0).
- *An unmasked byte store of an int parameter compared as u8*: `f[0] = (s8)m;` (or an s8
  view) stores `a0` itself; `f[0] = m` with a `(u8)m == 4` test stores the `andi` result
  (func_001BF590).
- *A min-clamp with `slti; bnez; nop; b; nop` then the constant*: `w = (w > K) ? w : K;`
  (every if / else form gives the short branch; func_001AA7E0).
- *A value loaded three times, once per arm*: assign the local in each arm (`h = ...; w =
  e->w;`) - one `e->w` after the if / else is CSE'd into one load (func_001BABD0).
- *Locals defined with an initialiser are computed at the declaration* when used more than
  once (a division, a table address): assign them right before the first use to get the
  original's order (func_001A9A20: 22% -> MATCH).
- *Two loops over parts of one packet*: if the original walks one pointer IV for `d->q[k]` and
  `d->q[k + 2]`, give the packet separate arrays (`d->a[k]`, `d->b[k]`) (func_001B6460).

## Promotion list

### tu_001B5390

- `config/units.csv`: a new row **between `Bullet` (line 44) and `ModelManager` (line 45)**:
  `tu_001B5390,c,0x1B5390-0x1BF8E0,,,`
  No `.rodata` column yet: the unit's four jump tables (jtbl_00377D50 / 70 / 90 / B0, the row
  0x377D50-0x377DD0) all belong to the asm func_001BBBA0
  (`tools/rodata_range.py --staging`: "its C functions use no .rodata"). When func_001BBBA0
  becomes C the column is `0x377D50-0x377DD0`.
- *Data the C functions use as externs*: D_004E3090 (this unit's work block as one struct,
  `T1B5Work`, macro `W`), D_004E5BCC (fade, `T1B5Fade` view), D_004E5BD0 (option list, u8 +
  `T1B5Msg` view), D_004E5BD8 (layout flag), cmnparts.c's D_004E3070 / D_004E3080, font.h's
  D_0047C0A0 .. D_0047C0B8, the font texture D_00361E70 / 78 / 98 / 9A, types.h's D_0043FA00,
  D_004E2F70, D_0058DBA0, D_0058DE23. No `.data` / `.bss` column (the `.bss` stays extern).
- *Linkage* (`tools/refs.py`): called from other units, stay global: func_001B5390, 5750,
  5780, 57B0, 6640, 6660 (parked), 6810, 68B0, 69A0, BEED0, BEF60, BF220, BF250, BF340, BF590,
  BF830, BF860, BF890. `static` in the file (every caller is a C function of this file):
  func_001B57F0, 5C00 (needed: func_001BF1E0 matches only with it static and above), 5D90,
  62C0, 6460, 6A40, 6D10, BABD0, BEFC0, BF130, BF1E0, BF370, BF560, BF630. func_001BF3A0 is
  parked, so it is declared global (`void func_001BF3A0(void);`) for its caller func_001BF890.
- *Header moves / type conflicts*:
  - types.h declares `extern u8 D_004E3090[]` (with its own E3090 macros for other units);
    this file renames it around `#include "types.h"` (`#define D_004E3090
    t1b5_D_004E3090_u8`, as tu_0024EDC0.c does) and declares `extern T1B5Work D_004E3090`.
    Keep the rename, or move T1B5Work into a header and change types.h's declaration.
  - types.h declares `void func_001BF590(int, int, int)`; the definition returns int (0 / 1,
    "not busy") - renamed around the include the same way. Change types.h to `int` (ten C
    files call it - StateConfig.c, StatePreBattle.c, SceneTitle.c and 7 more; check that none
    of them needs the `void` form).
  - func_001AEAF0 is declared here with `void *o` (cmnparts.h: `CpObj *o`); including
    cmnparts.h needs a `(CpObj *)` cast at the 12 calls of func_001B57F0. cmnparts.c declares
    D_00361E70 as `CpFont` (here `u64 D_00361E70[]`, only its first word is read).
  - func_001A9A20 is declared here as `(T1B5Pk2 *pk, ...)`; tu_001A9210's definition takes
    `u64 *p` - a shared header with `void *` / `u64 *` and a cast at the one call.

### tu_001A9210

- `config/units.csv`: a new row **between `tu_001A1EB0` (line 41) and `tu_001AABA0` (line
  42)**: `tu_001A9210,c,0x1A9210-0x1AABA0,,,`
  No `.rodata` column: the colour table D_00377D10 (the row 0x377D10-0x377D30) is plain data
  read by func_001A9A20, kept `extern const u8 D_00377D10[][8]` (rodata_range: keep it
  extern).
- *Linkage*: all six functions are called from other units (func_001A9210 / 9A20 / 9DE0 /
  AA340 / AA7E0 by tu_001B5390, func_001A9920 by saveload.c, func_001AA340 also by
  tu_00268030), so all stay global; func_001A9210 (asm) is declared at the top.
- *Header*: a `include/tu_001A9210.h` with the six prototypes would serve tu_001B5390 and
  saveload.c; nothing declares them in C yet.

## Unit boundary - tu_001B5390

- **Start (Bullet.c, 0x1B4A30-0x1B5390): a file of its own; tu_001B5390 is not its rest.**
  No call in either direction (tu_001B5390 calls nothing in 0x1B4A30-0x1B5390; Bullet.c calls
  only outside), no shared data (Bullet.c's data: D_0039C4F0 and its `.rodata` row
  0x377D40-0x377D4C; it has no `.bss`), and a different subject (bullets vs. the message
  windows). The `.rodata` rows follow the text order (Bullet 0x377D40, then 0x377D50), which
  fits either reading. No static callee crosses the line.
- **End (tu_001BF8E0, 0x1BF8E0-0x1C3350): the row end stands.** No call in either direction;
  tu_001BF8E0's data is D_004E5BE0 (types.h's unit block `Big4E5BE0`, 20 uses), D_004F2A00,
  D_004F5940 and the D_004E2Fxx game state - none of this unit's.
- **`.bss`: the file map's row 0x4E3390-0x4FC4B4 is wrong at both ends.** This unit's `.bss`
  is **0x4E3090-0x4E5BE0**: `T1B5Work D_004E3090` (0x4E3090-0x4E5BCC: packets of the five
  slots, the slot-2/3/4 records, the five T1B5Ent at 0x4E5604), D_004E5BCC (fade, 4 bytes),
  D_004E5BD0 (option list, 8), D_004E5BD8 (flag, 1, padded). 0x4E3090-0x4E3390 sits in the
  cmnparts.c row, but cmnparts.c's own work block ends at 0x4E3090 (src/cmnparts.c header);
  0x4E5BE0 onwards is used by tu_001BF8E0 (D_004E5BE0, D_004F2A00, D_004F5940), so it is most
  likely tu_001BF8E0's `.bss` - which would also name the owner of `Big4E5BE0`. Only the map /
  docs are affected (the `.bss` stays extern).
- Other users of this unit's `.bss`: D_004E3090 by StateConfig.c, StatePostBattle.c,
  StatePreBattle.c, StateShop.c, saveload.c, tu_0023C8C0.c, tu_0023BAE0_gs; D_004E5BCC by
  SceneChapterTitle.c, StatePreBattle.c, tu_0015FE20, tu_0022AB40; D_004E5BD8 by tu_001FEBA0,
  tu_0023BAE0_gs.

## Unit boundary - tu_001A9210

- **Its own unit; not the front of tu_001AABA0.c.** No call between tu_001A9210 and
  tu_001AABA0 in either direction, no static callee crossing, different callers (tu_001A9210:
  the window system tu_001B5390, saveload.c, tu_00268030; tu_001AABA0: font.c only) and a
  different shape (tu_001AABA0: 13 filler / wrapper pairs of button icons, no data;
  tu_001A9210: window frame, body and bar pieces with their own `.rodata` row, the colour table
  0x377D10-0x377D30, between tu_001A1EB0's and cmnparts.c's rows). Both use the same y
  conversion (640/480 * 448/512) and the `/ SPR 0x154 + 0x8000` form, so they are one family
  of 2D drawing helpers, but nothing ties them into one file.
- **Start (tu_001A8A00, 0x1A8A00-0x1A9210, 2 functions)**: func_001A8A00 is the static callee
  of func_001A9110 (used by SceneCharaSel.c, PartsSugo6.c, SceneStageSel.c); it draws from
  D_004E3070 / D_004E3078 like this unit, but there is no call or data between the two rows.
  The row start 0x1A9210 stands.

## What remains

- tu_001B5390: 11 asm functions (func_001B5E40 0x474 - the second template - func_001B70C0
  0x504, 75D0 0x16E0, 8CB0 0xB0C, 97C0 0xA24, BA1F0 0x9D8, BAF20 0x574, BB4A0 0x6F4, BBBA0
  0x1EF0 (the four jump tables), BDA90 0xA88, BE520 0x9B0) and the 2 parked. Next group: the
  promotion of the 31 C functions; then func_001B5E40, BAF20, BB4A0 (similar to the matched
  func_001BABD0 / 57F0).
- tu_001A9210: func_001A9210 (0x710, the nine-sprite frame) and func_001A9DE0 (0x558).

## For the next review

- Two boundary answers (both rows stand; tu_001B5390's `.bss` is 0x4E3090-0x4E5BE0 and the
  0x4E5BE0 rest probably tu_001BF8E0's) - NEEDS FABLE: boundary.
- Prototype changes at promotion: types.h func_001BF590 `void` -> `int`; D_004E3090's type.
- The two parked functions are both "the original leaves a slot / order that ours fills"
  cases; func_001B6660 is the known unsolved class of SceneCharaSel 0x2AD970.
