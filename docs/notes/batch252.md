# Batch 252 (harness only): the rows 0x106300-0x107928 and tu_0030B0B0

## Summary

Queue item 252: two groups, 46 functions, none in config/units.csv. Three staging files,
**46 of 46 MATCH** (`tools/mwcc_try.py --data`, checked against a snapshot of HEAD's
include/ and again against the live include/ after batch 243's commit 4a52877; no LABELS
lines, data OK), nothing parked:

| file | file map rows | functions | MATCH | data from C |
|---|---|---|---|---|
| staging/tu_00106300.c | tu_00106300_cdvd_dma + the first two of tu_00106C10_gs | 13 | 13 | .rodata 0x3747B0-0x3747F0, .data 0x35D6B0-0x35D6F8 |
| staging/tu_00106C80.c | rest of tu_00106C10_gs, tu_00106E30, tu_00107830 | 19 | 19 | none |
| staging/tu_0030B0B0.c | tu_0030B0B0 | 14 | 14 | none |

The row tu_00106C10_gs is **split** between the two files (0x106C10 / 0x106C40 are frame
hooks that go with func_00106BD0; 0x106C80 / 0x106D10 / 0x106D50 are the image upload helpers
of the TIM2 code) - main session to confirm (see the boundary sections).

`tools/loop_guards.py --unit` on all five rows: 0 guards. No function was parked, so no
`tools/pragma_variants.py` run was needed.

## Per-function table

Runs = compile runs of that function (first full-file compile included).

### staging/tu_00106300.c (start-up, ordering table, frame hooks)

| function | size | runs | note |
|---|---|---|---|
| func_00106300 | 0x230 | 3 | OT flush: REF tags (`qwc \| 0x30000000`, addr) or a CNT tag for unaligned, then `qwc \| 0x51000000`; `n->addr` loaded once into a local |
| func_00106530 | 0x140 | 6 | OT init (inline t106_ot_init: 10 heads from t106_alloc(0x50)) - see idioms |
| func_00106670 | 0x140 | 1 | the same inline |
| func_001067B0 | 0x70 | 1 | sceGsResetPath, sceDmaReset, VIF1 chcr.TTE = 1, GIF chcr.TTE = 0 |
| func_00106820 | 0x1A0 | 4 | IOP modules from MODULES.BIN: local initializer table (9 x {off, size}) |
| func_001069C0 | 0xD0 | 1 | sceSifRebootIop("cdrom0:\\MODULES\\IOPRP300.IMG;1") loop |
| func_00106A90 | 0x50 | 1 | IOP start-up + thread priority |
| func_00106AE0 | 0x80 | 1 | engine init called by main; seed SPR 0x15C = 0x3039 |
| func_00106B60 | 0x40 | 1 | engine exit |
| func_00106BA0 | 0x30 | 1 | func_001014A0(0) / (1) |
| func_00106BD0 | 0x40 | 1 | frame start hook (calls func_00106300) |
| func_00106C10 | 0x30 | 1 | func_001151E0, vsync wait |
| func_00106C40 | 0x40 | 1 | seed step (LCG x 0x41C64E6D + 0x3039), func_001038F0 |

### staging/tu_00106C80.c (TIM2 textures, a variant of Sony's tim2.c sample)

| function | size | runs | note |
|---|---|---|---|
| func_00106C80 | 0x90 | 3 | sceGsSetDefLoadImage / FlushCache / sceGsExecLoadImage / sceGsSyncPath with D_0039C3AC 0 / 1 around: params **int**, the callee prototype short (the dsll32/dsra32 16 pairs are the call's conversions) |
| func_00106D10 | 0x40 | 1 | log2 rounded up, max 10 |
| func_00106D50 | 0xE0 | 1 | buffer width: round to 64 (psm 0/1/2) or 128 (0x13/0x14), / 64 |
| func_00106E30 | 0x1D0 | 1 | size rounded to the GS block / page, returns blocks |
| func_00107000 | 0x40 | 1 | TEX0 = tex & 0x1FFFFFFFFF \| clut & ~that |
| func_00107040 | 0x40 | 3 | CBP insert: u64 bitfield struct (sceGsTex0 layout) |
| func_00107080 | 0x130 | 1 | TEX0 from tbp / psm / cbp / cpsm / w / h |
| func_001071B0 | 0x90 | 1 | "TIM2" header, version 4, format 0, one picture |
| func_00107240 | 0x80 | 1 | ImageType -> psm (switch) |
| func_001072C0 | 0x10 | 1 | picture header = file + 0x10 |
| func_001072D0 | 0x20 | 1 | ImageWidth |
| func_001072F0 | 0x20 | 1 | ImageHeight |
| func_00107310 | 0x1E0 | 3 | CLUT upload loop: declaration order + `p = src` just before the loop |
| func_001074F0 | 0x160 | 2 | image upload (matched once func_00106C80's params were int) |
| func_00107650 | 0x140 | 2 | the image pointer computed inside `if (tbp < 0x4000)` before the MipMapTextures test |
| func_00107790 | 0x40 | 1 | wrapper |
| func_001077D0 | 0x20 | 1 | wrapper |
| func_001077F0 | 0x40 | 1 | wrapper |
| func_00107830 | 0xF8 | 1 | TEX0 of a picture already in VRAM (MWCC, not GCC) |

### staging/tu_0030B0B0.c (message log, text helpers, list cursor)

| function | size | runs | note |
|---|---|---|---|
| func_0030B0B0 | 0x90 | 4 | add a message (time D_004E2FAC, point, string); `log = (T30BLog *)D_004C9730.msg` |
| func_0030B140 | 0x40 | 1 | load the log from the save data (memcpy 0x1108) |
| func_0030B180 | 0x40 | 1 | save it |
| func_0030B1C0 | 0x10 | 1 | empty |
| func_0030B1D0 | 0x50 | 3 | clear: count / next 0, 16 times -1 |
| func_0030B220 | 0xA0 | 2 | right-aligned text at size sc |
| func_0030B2C0 | 0xC0 | 4 | text 20 wide, flag b1 on, size saved / restored (`f32 h, w;` order) |
| func_0030B380 | 0xA0 | 4 | the same at height sc, size back to 16 |
| func_0030B420 | 0xE0 | 3 | the same with colour c (A4..B0), back to 5 |
| func_0030B500 | 0x110 | 3 | 0x30B2C0 right-aligned |
| func_0030B610 | 0x140 | 3 | 0x30B420 right-aligned |
| func_0030B750 | 0xC0 | 2 | boxed text (func_00146F10), mode 0x16, colour 0x17, align 3 |
| func_0030B810 | 0x3F0 | 4 | list cursor, down (0x4000) = next, up (0x1000) = previous |
| func_0030BC00 | 0x3F0 | 4 | its twin with the buttons swapped (one macro T30B_CURSOR) |

## Parked

None.

## New idioms (for guide §6 at the promotion)

- **A .bss word that must be re-read after pointer stores, lui-addressed**: declare the
  words as members of one struct (`T106Fill D_0046FC10 {fill; ot; pad[8]}`), not as
  incomplete arrays (never reloaded after a store through a pointer: the head pointer was
  hoisted, 29.9%) and not as 4-byte scalars (gp-relative, 7.8%) - func_00106530 90.9%.
- **`(u8 *)(o + (u32)b)` for the original's `addu v0, offset, base`**: `b + o` puts the
  pointer first (98.7% -> MATCH, t106_alloc); computing the base before the fill store also
  mattered.
- A function's local array initializer (`T106Mod mods[9] = {...}`) gives the original's
  anonymous .data template copied with the lw/lw/sw/sw loop; a struct copy of an extern gave
  lq/sq (78.8%). The template is the unit's .data (units.csv data column). `u32 i;`
  declared before `u32 max;` fixed the last register swap.
- **Sign extensions of arguments right before a call** (`dsll32 / dsra32 16` of a1..t3)
  belong to the callee's prototype (`short` params of sceGsSetDefLoadImage); the function's
  own params are int: with short params of its own MWCC dropped all 14 (60.0% -> MATCH).
- **Inserting a field into a u64 (`and` with a 64-bit mask built by lui/ori/dsll, then `or`)
  without the `pcpyld`**: write it as a u64 bitfield store (`((T106Tex0 *)&tex)->CBP = cbp;`);
  every `&` / `|` form of the mask gave an extra `pcpyld v0, zero, v0` (93.3%).
- **A flag bit saved / restored with `sltu x, zero, bit` on both sides**: `int old =
  F[0].b1 ? 1 : 0; F[0].b1 = 1; ... F[0].b1 = old ? 1 : 0;` (u8 bitfield, read as
  `dsll32 30 / dsrl32 31`); `!= 0` and plain assignment left one sltu out. The statement
  order old / bit / colours / size was the only one of 12 that matched (func_0030B380,
  0x30B420 - the byte store stays where the source has it).
- Two saved floats (`lwc1 f20, C0; lwc1 f21, C4`): declare `f32 h, w;` (w second) and assign
  w first; `f32 w = ..., h = ...;` swapped f20 / f21.
- **A global struct kept in s0 across a call** (`lui s0; addiu s0, %lo(D_004C9730)`, every
  member through s0): `T30BLog *log = (T30BLog *)D_004C9730.msg;` - with `&D_004C9730`
  (scalar or incomplete array) MWCC folds the loads into `%lo(D_004C9730 + 0x1104)` and
  keeps s0 only for the stores (80.6%).
- **`if (n <= m)` vs `if (m >= n)`**: the original's `slt at, m, n; bnez at` came only from
  `n <= m`; `m >= n` and `!(m < n)` gave `slt v0 / bnez v0` (98.4%).
- An if / else-if chain over trig / rep masks (each block returning 1, the fall-through
  `return 0` shared) instead of separate ifs with their own `return 0` (92.5% -> 98.4%);
  pad words read with types.h's padn_trig / padn_rep into **int** locals (u16 locals were
  masked again: one `andi 0xFFFF` each).
- func_00107310: declaration order `int psm, step, n, qwc; int i; int cpsm; int w; int h;
  int c; u8 *p;` and a local `p = src` set right before the loop gave the original's s0..s5
  (the original copies a0 to s0 late) - 72.3% -> MATCH.

## Promotion list: staging/tu_00106300.c

- `config/units.csv`: `tu_00106300,c,0x106300-0x106C80,0x3747B0-0x3747F0,0x35D6B0-0x35D6F8,`
  after batch 250's `tu_00104290` (0x104290-0x106300) and before `tu_00106C80`. The text
  end 0x106C80 is **not** a file map row end (the row tu_00106C10_gs is split, see
  boundary); `tools/rodata_range.py --staging staging/tu_00106300.c` -> `rodata
  0x3747B0-0x3747F0` (the two path literals; 0x3747C8 / 0x3747CC are padding, no users).
  The .data column ends at 0x35D6F8, not at the file map's 0x35D6FC: D_0035D6F8 is used by
  gcclib_00107928 / gcclib_0010B320. `--data`: `.data size 0x48 @0x35d6b0 OK`,
  `.rodata 0x17 @0x3747b0 OK`, `.rodata 0x1f @0x3747d0 OK`.
- .bss: D_0046FC20 (0x46FC20-0x46FC30, the file map's tu_00106300_cdvd_dma .bss row) stays
  extern here (harness); the packet buffer / fill / heads (0x43FC10-0x46FC18,
  unknown_0043FC10) are extern - owner open (batches 244 / 250).
- Linkage: static candidates func_00106300 (only func_00106BD0), func_00106670 and
  func_00106A90 (only func_00106AE0), func_001067B0 / func_00106820 / func_001069C0 (only
  func_00106A90). Global: func_00106530 (tu_0017B170 func_0017BD10), func_00106AE0 /
  func_00106B60 / func_00106BA0 (main), func_00106BD0 / func_00106C40 (tu_00100240),
  func_00106C10 (tu_00100240, tu_0017B170, tu_00343F40).
- Prototypes: agree with tu_00100240.c (`void func_00106BD0(f32 dt); void
  func_00106C10(void); void func_00106C40(f32 dt);`) and tu_00343F40.c. The file declares
  `u32 *func_00104320(u32 *); u32 *func_00104380(u32 *);` itself - the same types as batch
  250's definitions in staging/tu_00104290.c. SDK callees (gcc library) are declared with
  their SDK names in comments; includes tu_00100DE0.h, tu_00100840.h (sceCdlFILE),
  linkdata.h. `T106Chcr` / `T106DmaChan` copy tu_00100DE0.c's channel layout, and
  T106Ot / T106Pk / T106Fill are the same records as batch 250's (a shared header is the
  clean way, batch 250's notes say the same).

## Promotion list: staging/tu_00106C80.c

- `config/units.csv`: `tu_00106C80,c,0x106C80-0x107928,,,` right after `tu_00106300`
  (`tools/rodata_range.py --staging`: no .rodata; `--data`: no data). It ends at the GCC
  library island gcclib_00107928.
- Includes only common.h on purpose: **types.h disagrees** - `u64 func_00107000(int a, int
  b);` (the definition takes two u64: `and` of the full 64-bit registers), `TexInfo
  *func_001072C0(void *tim);` (here `T106Pic *` - TexInfo is the same header seen from 0x14),
  `void func_00107790(void *tim2, ...)` / `u64 func_001077D0(void *tim, ...)` /
  `u64 func_001077F0(void *tex, ...)` / `u64 func_00107830(void *tim2, ...)` (here `u8 *`).
  Including types.h needs these lines changed (u64 params for 0x107000; `void *` or the
  T106Pic type for the others). Other callers: effect.c `int func_001072D0(void *t)`,
  `u64 func_001072F0(void *t)` (here int: the value is a lhu), im_manager.c / PartsSugo6.c /
  SceneTitle.c `u64 func_00107080(void *tex, int a, ...)` (first param here `int tbp`),
  StgTexture.c `int func_001071B0(void *tim2)` (agrees), effect.c `func_00106C80(void *p,
  int ...)` (agrees), tu_00100DE0.c `func_00106D10(int)` / `func_00106D50(int, int)`
  (agree). None changes their code (all are 64-bit register values).
- Linkage: static candidates func_00106E30 (only func_00107080 / func_001074F0),
  func_00107310 / func_001074F0 (only func_00107650), func_00107650 (only the three
  wrappers). All others have callers in other units.
- Data: extern D_0039C3AC (tu_00100DE0's .sbss, volatile as there).

## Promotion list: staging/tu_0030B0B0.c

- `config/units.csv`: `tu_0030B0B0,c,0x30B0B0-0x30BFF0,,,` between `tu_00300360`
  (ends 0x30B0B0) and `tu_0030BFF0` (starts 0x30BFF0) - the rows touch on both sides.
  No .rodata (the float constants are `lui` immediates), no data.
- Includes types.h (padn_trig / padn_rep, D_004E2FAC, func_00120C98, func_00118E30 and the
  prototypes of func_0030B380 / 0x30B420 / 0x30B500 / 0x30B610 / 0x30B810, which the
  definitions follow), font.h, SeManager.h (func_00244890).
- Prototype disagreements (none changes the callers' code): sc_ctrl.c `void
  func_0030B0B0(ScPt8 *p, u8 *s)` and tu_00245B90.c `(T245XZ *p, ...)` (here `f32 *pt,
  char *s`); SceneTitle.c `func_0030B220(..., int b, f32 sc)` (here `int *b`, font.h's
  type); tu_0023C8C0.c `int func_0030BC00(int k, u8 *pos, u8 *cur, int m, int n)` (here
  `u8 m, u8 n` like types.h's func_0030B810: the definition masks both itself);
  ScenePreBattle.c / tu_002C2160.c / tu_0030BFF0.c `func_0030B750(char *s, ...)` (here
  `void *s`). At the promotion types.h could take func_0030B0B0 .. func_0030BC00 with the
  definitions' types.
- Linkage: all global (every function has callers elsewhere; func_0030B1C0 is called by
  sc_ctrl.c).
- Data: D_004C9730 (the log, 0x1108) extern with the local type T30BLog; tu_0023C8C0.c reads
  the same block as `T23Hists`. D_0047C0CF (font.c's FontState flag byte) extern as
  `T30BFlags D_0047C0CF[]` - font.h could take it (it has the labels up to D_0047C0CC).

## Unit boundary: tu_00106300

- Written as 0x106300-0x106C80: the file map's tu_00106300_cdvd_dma (0x106300-0x106C10)
  plus func_00106C10 and func_00106C40 from tu_00106C10_gs. Evidence: func_00100480
  (tu_00100240) calls func_00106BD0, func_00106C10 and func_00106C40 one after the other
  as the three frame hooks; func_00106C40 steps the seed that func_00106AE0 sets (SPR 0x15C,
  0x3039); neither has data or callees in common with the TIM2 code after it.
- **The start 0x106300 against batch 250's file (asked by the main session)**: the register
  test does not decide it either way, so **the border 0x106300 stands** (file map row
  border, batch 250's end). func_00106300 keeps **no** register across its calls of
  func_00104380 (first statement: only the SPR word is loaded before it, the result comes
  back in v0) and func_00104320 (after it everything is loaded again: `lui a0, 0x7000`,
  `lui v1, %hi(D_0046FC10)`, ...); there is no value that a static callee could let it
  keep. Test: scratch copy of staging/tu_00106300.c with batch 250's func_00104320 /
  func_00104380 (and its t104_w4 / t104_ad inlines) defined **static** above func_00106300
  (`tools/dk.sh python3 tools/mwcc_try.py <scratch file>`): 15/15 MATCH, func_00106300
  identical to the external-call version (13/13 in the staging file). So the code fits
  both; what remains is the shared data (the packet buffer D_0043FC10 / D_0046FC10 /
  D_0046FC14, used by both files and tu_0017B170) and the alloc inline (also in
  tu_0017B170, so probably a header inline), which do not need one file. The `.bss` order
  (0x43FC10 .. 0x46FC18, then this unit's D_0046FC20 at 0x46FC20) fits either reading.
- The .rodata (0x3747B0) and .data (0x35D6B0) of func_00106820 / func_001069C0 follow
  `file`'s rows (0x3746F0-0x3747B0, 0x35D6A0-0x35D6B0) directly; batch 250's file has no
  .rodata / .data of its own, so the data order does not separate the two files either.

## Unit boundary: tu_00106C80

- Written as 0x106C80-0x107928: the rest of tu_00106C10_gs (0x106C80 / 0x106D10 / 0x106D50),
  tu_00106E30 and tu_00107830 joined. Evidence: func_00106C80 / func_00106D10 /
  func_00106D50 are called by tu_00106E30's func_00107080 / func_00107310 / func_001074F0
  (the TIM2 sample's helpers, same naming as Sony's tim2.c); func_00107830 calls only
  func_001071B0 / func_00107240 / func_00107080 of tu_00106E30 and reads the same picture
  header. The end 0x107928 is the compiler switch to GCC (gcclib_00107928). None of the
  rows has data. 19/19 MATCH as one file shows nothing forbids the join.
- Fallback = the file map's rows (0x106C80-0x106E30 would then join tu_00106300 or be the
  rest of tu_00106C10_gs).

## Unit boundary: tu_0030B0B0

- One row = one file (0x30B0B0-0x30BFF0), between two C units. Not joined: tu_00300360.c
  (rigid bodies / its scenes) calls none of these; tu_0030BFF0.c calls func_0030B420 and
  func_0030B750 but so do eight other units, and its first function (func_0030BFF0, static
  in tu_0030BFF0.c) starts its own subject. Inside the row the functions are three groups
  (log, text helpers, cursor) with no common data - weak evidence that it is one file.
- D_004C9730 (the log) lies in sc_ctrl.c's .bss row (0x4C7848-0x4CA8D0) of the file map
  although only this row (and tu_0023C8C0 through a pointer) uses it - either sc_ctrl.c
  defines it or the .bss row is wrong there. Left extern.

## What remains

Nothing in the item: 46/46 MATCH, no asm left in the three files.

## For the next review

- **Boundary decisions needed** (`NEEDS FABLE: yes — boundary`): (1) the split of
  tu_00106C10_gs at 0x106C80 (frame hooks to tu_00106300, image helpers to tu_00106C80);
  (2) tu_00106E30 + tu_00107830 joined into tu_00106C80; (3) the start 0x106300 against
  batch 250's file: the register test is neutral (above), so it stays a border unless other
  evidence turns up.
- types.h's `func_00107000(int, int)` is wrong (two u64); see the promotion list of
  tu_00106C80 for the other header lines that a promotion with types.h must change.
- `tools/rodata_range.py` failed once with "No such file ... asm/matchings/..." while
  batch 243's configure rewrote asm/; it worked a minute later (batches 244 / 246 saw the
  same).
