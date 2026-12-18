# Batch 256 (harness only): three single rows tu_00143B80, tu_0029D080, tu_0014FF00

## Summary

Queue item 256: three file map rows, 44 functions, none in config/units.csv. One staging file
per row, **43 of 44 MATCH** (`tools/mwcc_try.py --data`, written against a snapshot of
HEAD's include/ and checked again against the live include/ before the commit; no LABELS
lines, no warnings), one parked:

| file | file map row | functions | MATCH | parked | data from C |
|---|---|---|---|---|---|
| staging/tu_00143B80.c | tu_00143B80 (0x143B80-0x144340) | 14 | 14 | 0 | none (.bss extern) |
| staging/tu_0029D080.c | tu_0029D080 (0x29D080-0x29DAD0) | 13 | 13 | 0 | none |
| staging/tu_0014FF00.c | tu_0014FF00 (0x14FF00-0x151020) | 17 | 16 | 1 (func_00150080, 91.5%) | none |

`tools/rodata_range.py --staging` on all three: "its C functions use no .rodata".
`tools/loop_guards.py --unit` on all three rows: 0 guards. The parked function had one
`tools/pragma_variants.py` sweep (`--set all`, 58 versions): no pragma helps.

**The queue item is partly wrong about tu_0029D080**: it is not board-game code and uses no
include/sugoroku.h type; it is thirteen special-move tests on the characters (types.h
Chara / Mov / Act / Atk and D_004E5BE0's battle entries).

## Per-function table

Runs = compile runs of that function (first full-file compile included).

### staging/tu_00143B80.c (the IPU picture player)

| function | size | runs | note |
|---|---|---|---|
| func_00143B80 | 0x70 | 3 | FDEC flag byte: `u32 v = (REG >> 24) & 0xFF; return v;` (a u8 return matches here but breaks func_00143CC0's srl) |
| func_00143BF0 | 0x60 | 1 | fromIPU DMA start (D4), D_ENABLEW suspend bit 0x10000 |
| func_00143C50 | 0x70 | 1 | toIPU DMA start (D3) |
| func_00143CC0 | 0xA0 | 1 | IPU reset, the two DMAs, IDEC command `((v >> 2) & 1) << 24 | 0x10010000 | bp` |
| func_00143D60 | 0x90 | 4 | DMA end handler: the decoder state as ONE struct with volatile members (see idioms); `sync` / `ei` asm at the end |
| func_00143DF0 | 0xB0 | 4 | queue: `int i = cur + cnt + 1; q[i] = o;` |
| func_00143EA0 | 0x30 | 2 | `while (D_0047C080.cur != -1) {}` (MWCC's short-loop nops) |
| func_00143ED0 | 0xB0 | 3 | `T143Ent *e = (T143Ent *)((u32)h + 0x10) + k;` |
| func_00143F80 | 0xA0 | 2 | same table form |
| func_00144020 | 0x40 | 1 | |
| func_00144060 | 0x1B0 | 2 | u16 member `/ 16` (srl) |
| func_00144210 | 0x60 | 1 | |
| func_00144270 | 0x40 | 1 | |
| func_001442B0 | 0x90 | 1 | |

### staging/tu_0029D080.c (special-move tests)

| function | size | runs | note |
|---|---|---|---|
| func_0029D080 | 0xB0 | 3 | ids 3 / 0x10 |
| func_0029D130 | 0x70 | 2 | ids 4 / 0x16 |
| func_0029D1A0 | 0x100 | 2 | `a = c->m.f34;` before `m = &c->m;` (a0 reused) |
| func_0029D2A0 | 0xA0 | 3 | `if (!(v & A) \|\| !(v & B)) return 0; return 1;` |
| func_0029D340 | 0xC0 | 3 | `!=` chain with `&&` (an `==` chain with `\|\|` became a range check) |
| func_0029D400 | 0xD0 | 3 | `!(a->f14 ? a->f14->f28 & 1 : 0)` |
| func_0029D4D0 | 0xF0 | 3 | `if (t->f05 > n \|\| t->f06 + 1 < n) return 0;` (bound first: slt at) |
| func_0029D5C0 | 0x110 | 3 | same |
| func_0029D6D0 | 0x90 | 2 | `return !(x & M)` (sltu / xori) |
| func_0029D760 | 0x100 | 3 | |
| func_0029D860 | 0x160 | 4 | the stored compare after MIN: enum local `low = s->f2 < MIN(s->f0 / 4, 50); if (low)` |
| func_0029D9C0 | 0xA0 | 2 | |
| func_0029DA60 | 0x70 | 2 | |

### staging/tu_0014FF00.c (model packets, then character direction / movement helpers)

| function | size | runs | note |
|---|---|---|---|
| func_0014FF00 | 0x110 | 2 | the two 0x40 blocks declared in stack order (a before b) |
| func_00150010 | 0x60 | 1 | |
| func_00150070 | 0x10 | 1 | model.h's ModelInst.f160 |
| func_00150080 | 0x150 | 12 | **parked**, 91.5% (scheduling, below) |
| func_001501D0 | 0xB0 | 2 | ref tag `(((u32)(e - s) + 15) >> 4) \| 0x30000000`: the pointer difference first (the end address is loaded first); `(u32)e - (u32)s` loads the start first |
| func_00150280 | 0xB0 | 2 | same |
| func_00150330 | 0x180 | 2 | same |
| func_001504B0 | 0xE0 | 1 | A+D packet as src/MotionManager.c func_00178AA0; `(u64)func_00100FB0() \| 0x3A000000` |
| func_00150590 | 0xD0 | 1 | |
| func_00150660 | 0x320 | 6 | constants on the left of every compare; the unfolded second zero (see idioms) |
| func_00150980 | 0x340 | 3 | same body; the facing read after the mask store |
| func_00150CC0 | 0x20 | 1 | |
| func_00150CE0 | 0x20 | 1 | |
| func_00150D00 | 0xE0 | 1 | the slots at Chara + 0x290 / + 0x300 through a cast macro |
| func_00150DE0 | 0x110 | 2 | `int i;` declared between the two pointers (i gets s3, the block s2) |
| func_00150EF0 | 0x90 | 1 | |
| func_00150F80 | 0xA0 | 1 | |

## Parked

- **func_00150080** (staging/nonmatching/tu_0014FF00/func_00150080.c): best 91.5% (11 bad
  of 82). Diff class: instruction scheduling only. The original sinks `mul.s` below the
  second DMA tag's first store and the `swc1` of D_0047C0D0.w below all three of that tag's
  stores (the write-pointer updates included); with the store written before the tag (the
  parked form) MWCC keeps it above; with the load before and the store after the tag that
  half becomes exact (82.9%) but the first tag's registers are scheduled differently.
  Tried: the store at each of the 7 places, float locals (load or product, block-scoped
  too), an inline DMA-tag helper, D_0047C0D0 as f32[4] (extern and static) or static QVec,
  the operand order of the product, the pragma sweep. Untried: one local `u32 *` for the
  whole packet; the chain address through a struct / u128 array.

## New idioms (for guide §6 at the promotion)

- **An empty `while` gives MWCC's short-loop padding** (func_00143EA0): `while (x.cur != -1) {}`
  gives `lw; nop x4; bne` - the four nops are the compiler's R5900 short-loop fix, not
  inline asm (explicit asm nops gave a top-test loop, 50%).
- **DMAC handler end** (func_00143D60): `__asm__ __volatile__("sync"); __asm__
  __volatile__("ei"); return ch;` (as src/tu_00100DE0.c).
- **A .bss state read in an interrupt handler: one struct with volatile members**
  (func_00143D60 / func_00143DF0): `typedef struct { T *q[4]; volatile int cur; volatile int
  cnt; int id; int bp; } T143Dec;` - six forms of separate volatile / plain externs gave the
  wrong load order (77.8%) or moved a reload above a queue store; the struct form matched
  both. The queue index through a local (`int i = cur + cnt + 1; q[i] = o;`), else the +1
  folds into %lo + 4.
- `(u32)addr & 0x0FFFFFFF` gives `dsll32 4 / dsrl32 4`; a u16 member `/ 16` gives `srl`
  (`>> 4` on the promoted int gives `sra`).
- **A table after a header not folded into the displacements**: `T *e = (T *)((u32)h + 0x10)
  + k;` (`&h->tbl[k]` folds 0x10 into each lw, 86%).
- **A return value masked once** (func_00143B80): `u32 v = (REG >> 24) & 0xFF; return v;`.
- `return !(x & M)` gives `sltu / xori`; `(x & M) == 0` gives `xor / sltiu`.
- `if (!(v & A) || !(v & B)) return 0; return 1;` gives the original `beqz A; bnez B` order
  (the `&&` / return-1 form inverts it).
- An `==` chain joined by `||` became a range check (`addiu -0x10; sltiu 3`); a `!=` chain
  joined by `&&` with `return 0` keeps the compares.
- `t->f05 > n` (the bound first) gives `slt at; bnez at` (`n < t->f05` gives `slt v0`).
- **Float compares in MWCC by operator** (func_00150660 / func_00150980; confirmed on all 14
  range tests): `x < y` = `c.lt.s x, y; bc1f`, `x <= y` = `c.le.s x, y; bc1f`, `x > y` =
  `c.le.s x, y; bc1t`, `x >= y` = `c.lt.s x, y; bc1t` - the operands are never swapped, so
  the asm shows which side the constant was written on (here always the left:
  `-2.7576203f < a && -1.9896754f >= a`).
- **An unfolded zero** (func_00150660 / func_00150980): a second accumulator that stays 0
  (`daddu v1, zero, zero` at the top, `or a3, v1, a3` at the end) - `u32 z = 0;` alone is
  folded away (198 instead of 200 instructions); MATCH with a second definition `} else { z
  = 0; }` on the other branch of the if (two definitions: no constant propagation).
- Declaration order picks the saved registers (func_00150DE0): `int i;` between the two
  pointer locals gave the original s2 / s3.

## Promotion list: staging/tu_00143B80.c

- `config/units.csv`: `tu_00143B80,c,0x143B80-0x144340,,,` before `font` (0x144340); the
  row tu_00143B50 (0x143B50-0x143B80, one function) stays its own row (see boundary).
  No .rodata / .data.
- .bss: D_0047C080 (0x47C080-0x47C0A0, the file map's tu_00143B80 .bss row) is the decoder
  state `T143Dec` (splat's D_0047C090 .. D_0047C09C are its members) - extern in staging;
  at the promotion the unit can own it (the row ends where font.c's D_0047C0A0 starts).
- Linkage: static candidates (unit-internal callers only) func_00143B80, func_00143BF0,
  func_00143C50, func_00143CC0, func_00143D60 (passed as handler), func_00143DF0,
  func_001442B0. Global: func_00143EA0 (staging/tu_00106300.c func_00106BD0), func_00143ED0
  (PartsSugo6.c), func_00143F80 (SceneTitle.c, im_manager.c), func_00144020 /
  func_00144060 (PartsSugo6.c, SceneTitle.c, im_manager.c), func_00144210 / func_00144270
  (staging/tu_00106300.c, tu_0017B170_gs_dma).
- Header: a new include/tu_00143B80.h with the player type (T143Anim = PartsSugo6.c's
  PsAnim / im_manager.c's ImAnim, T143Hdr = their file headers) and the seven global
  prototypes would replace the local copies in PartsSugo6.c, SceneTitle.c, im_manager.c and
  staging/tu_00106300.c. Type conflicts: `func_00143F80(.., u32 frame)` in SceneTitle.c /
  im_manager.c against `int k` here - **u32 also matches** (checked: 14/14 with `u32 k`), so
  the header can take u32; the callers pass `void *` / their own struct views.
- Callees declared locally with guessed SDK names in comments (libipu / libkernl, gcc):
  func_00127918 (sceIpuSync?), func_001279F8 (sceIpuInit?), func_00127D70
  (AddDmacHandler), func_00128C78 / func_00128C10 (Enable / DisableDmac), RemoveDmacHandler;
  batch 250's packet functions func_00104560 / func_00104640 / func_00104720 / func_001048A0
  as `void *p` (staging/tu_00104290.c defines them on `T104Up *`).

## Promotion list: staging/tu_0029D080.c

- `config/units.csv`: `tu_0029D080,c,0x29D080-0x29DAD0,,,` between `PartsSugo6`
  (0x28CD50-0x29D080) and `SceneTitle` (0x29DAD0). No data of its own.
- Linkage: all 13 global (callers: tu_0024A750 func_0024AAE0, tu_00151020, tu_00167600,
  MotionManager.c 0x173380, tu_0020A1F0 0x20E140 - all asm callers, no C declaration yet,
  so no prototype to move and no type conflict).
- Types: types.h Chara / Mov / Act / Atk and D_004E5BE0; local views T29DEnt (the 0xC0
  battle entry: f80 / f82 / f86 / f88, the id at 0xB2), T29DMov (Mov.f3C, Mov.f5C - types.h
  has pad5C), T29DGauge (= ItemModel.c's ImE80). Includes macros.h for MIN.

## Promotion list: staging/tu_0014FF00.c

- `config/units.csv`: `tu_0014FF00,c,0x14FF00-0x151020,,,` between `tu_00147B30`
  (0x147B30-0x14FF00) and `tu_00151020` (0x151020). No .rodata; the .data row
  0x362D80-0x362DC0 (D_00362D80, the DMA chain) is used only by the parked func_00150080,
  so it stays asm data (column empty while that function is INCLUDE_ASM).
- .bss: D_0047C0D0 (0x47C0D0-0x47C0E0, the file map's .bss row; a QVec) - only the parked
  function uses it; extern.
- Externs from other units: the vu_microcode_2 labels (D_00370F00 .. D_00374210),
  D_004C45F8 / D_004C4608 (MotionManager.c's D_004C45D0[] records, members s20.f8 /
  s30.f8 - here a stride-0xD0 view T14FSet), D_004BD2F0 (MotionManager.h).
- Linkage: all global (every function has callers in other units; func_00150DE0 is also
  called by func_00150F80).
- Prototypes / header: include/model.h already declares func_0014FF00 and func_00150070 with
  the types used here (the file includes model.h). Local copies to replace with a header at
  the promotion: MotionManager.c / tu_0025CDA0.c (`func_00150080(void *cam)`,
  `func_001501D0(void)`, `func_001504B0(int n)`), nonmatching/tu_001E2F60/func_001E9A80.c
  (also 0x150280 / 0x150330 / 0x150590), ItemModel.c (`func_00150010(void *c)`),
  tu_0020A1F0.c (0x150660 / 0x150980 / 0x150CC0 / 0x150CE0 on Chara - agree), tu_001652F0.c
  and tu_00167600.c (0x150DE0 / 0x150EF0 / 0x150F80 on Chara - agree; tu_001652F0.c's
  comments call the unit "tu_00150DE0"). Type conflict: `func_001504B0(int n)` in the
  callers against `u8 aref` here - **`int aref` with `(u64)(u8)aref << 4` also matches**
  (checked), so a header can keep int. func_00150080 / func_00150330 take `T14FCam *`
  here (the callers pass `void *` / their camera record E2Cam).
- Local types: T14FCam (types.h's Rec240 camera, members at 0x80 / 0xC0 / 0x100 / 0x1C0 /
  0x210), T14FMov (Mov with f54 / f78 / f94 / f95 / f98 - types.h has pads there), T14FMot
  (tu_00151020.c's MotSet: f08, f1C), T14FAct (Act's f08 / f0A animation ids - pads in
  types.h), T14FSlot (the 0x70 animation slots at Chara + 0x290 / + 0x300).

## Unit boundary: tu_00143B80

- One row = one file (0x143B80-0x144340). The row before, tu_00143B50 (one function,
  func_00143B50: calls func_001256A8, used by tu_0034B300), has nothing in common with the
  IPU player (no shared data, no calls either way) and starts at the compiler switch
  gcc -> mwcc; font.c (0x144340, `__FILE__` font.c) follows. The .bss row 0x47C080-0x47C0A0
  ends where font.c's D_0047C0A0 starts, which fits a separate object before font.c.
  Inside the row everything belongs to one subject (the decoder state is used by 8 of the
  14 functions). Not joined to anything.

## Unit boundary: tu_0029D080

- One row = one file (0x29D080-0x29DAD0), between PartsSugo6.c (board-game parts, its
  `__FILE__`) and SceneTitle.c. Nothing ties it to either: no data, it calls nothing, its
  callers are the battle action code (tu_00151020, tu_00167600, tu_0020A1F0, tu_0024A750,
  MotionManager.c) and neither neighbour calls it. The thirteen functions are one family
  (same shape, pairs of character ids). The position between two board-game / menu units
  is odd for battle code, but the file map's borders are the only evidence; kept.

## Unit boundary: tu_0014FF00

- Written as the file map's row (0x14FF00-0x151020), but the row reads as **two halves**:
  0x14FF00-0x150660 is model-module code (scratchpad VIF / GIF packets: the lights built by
  the same libvu0 functions as tu_00147B30's func_00149960, the camera block, the VU1
  microprogram uploads, GS test / alpha / zbuf, ModelInst.f160 - include/model.h already
  groups "tu_00147B30 / tu_0014FF00" as one module); 0x150660-0x151020 is character code
  (Chara direction bits in f13C, the animation slots, the Mov clear) like tu_00151020's.
- No hard evidence either way: no static functions, no register test possible (the halves
  do not call each other; tu_00147B30 calls none of the first half, the second half calls
  only func_0016AF20 / func_0016B030 / func_001D59D0 / func_001B4A30 / func_00118950
  outside), and the data does not separate them: the .data row 0x362D80 (first half) lies
  directly after tu_00147B30's 0x362D30-0x362D80 and before tu_00151020's 0x362DC0; the
  .bss row 0x47C0D0 has no tu_00147B30 row near it; the second half has no data.
- Kept as one file (fallback = the file map). If Fable splits it: 0x14FF00-0x150660 to the
  end of tu_00147B30.c (with the .data / .bss rows), 0x150660-0x151020 to the head of
  tu_00151020.c - the halves share no statics, data or inlines (the fabs helper is used only
  by the second half), so a split needs no code change (not compiled split here).

## What remains

- func_00150080 (parked, 91.5%; untried forms in its header).
- Nothing else in the item: 43 of 44 MATCH.

## For the next review

- **Item partly wrong**: tu_0029D080 is character special-move tests, not board-game code
  (no sugoroku.h types; types.h Chara / Mov / Act / Atk / D_004E5BE0).
- **Boundary decision** (`NEEDS FABLE: yes — boundary`): tu_0014FF00 reads as a model tail
  (0x14FF00-0x150660) plus a character head (0x150660-0x151020); kept as one file because
  nothing proves a split. tu_00143B80 and tu_0029D080: one row = one file, no doubts.
- Header candidates for the promotion: include/tu_00143B80.h (player type + 7 prototypes,
  `u32 frame` for func_00143F80 matches), prototypes of tu_0014FF00 (func_001504B0 can keep
  `int`).
- New idioms worth the guide: the float-compare table, the unfolded second zero, the
  volatile-member state struct, the empty-while short-loop padding.
