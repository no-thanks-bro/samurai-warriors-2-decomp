# Batch 270 (harness only): fifteen small rows from 0x1029F0 to 0x353EC0 (queue item 270)

## Summary

- 15 rows, 44 functions. **40 MATCH** (0xE60 bytes) in thirteen staging files, all committed;
  2 parked, 2 not attempted.
- Committed (every function of the file matches unless named): `staging/tu_001029F0.c` (main),
  `tu_00143B50.c`, `tu_00147B20.c`, `tu_00217CC0.c`, `tu_00223410.c`, `tu_0022AB40.c` (game
  mode 0x10), `tu_00240BA0.c` (mode 0x13), `tu_00240C90.c` (mode 6), `tu_00245B50.c`,
  `tu_00248460.c` (battle message queue), `tu_0028CC60.c`, `tu_002AF810.c` (6 of 7; the
  0xA70 func_002AF950 not attempted, placeholder `/* func_002AF950: asm */`),
  `tu_00323850.c` (stage prices).
- **Held back (on disk, not committed)**: `staging/tu_00353EC0.c` with
  `staging/nonmatching/tu_00353EC0/` (its one function parked at 91.3%) and
  `staging/tu_00217F50.c` with `staging/nonmatching/tu_00217F50/` (func_00217F50 parked at
  15.0%, func_002181C0 not attempted). A staging file without any `//@` function fails
  verify with the mwcc_try compile-check bug (`FileExistsError: /tmp/mwcc_cc/...`, the same as
  batch 268's tu_001A0380), so the commit script refuses it; queue item 253 step 0 fixes the
  bug, then both can be committed as they are.
- `tools/loop_guards.py --unit <row>`: 0 constant-init guards in all fifteen rows.
- `tools/rodata_range.py --staging`: no committed file's C functions use .rodata of their own
  (tu_002AF810's D_0038DB90 and tu_00323850's D_00378680 stay extern, see the lists below).
- No `LABELS:` line in any run.

## Per-function table

Runs = mwcc_try compile runs of that function (a --variants run counts once).

| Function | Size | Result | Runs | Note |
|---|---|---|---|---|
| main (0x1029F0) | 0x60 | MATCH | 2 | `for (;;) { if (f()) break; g(); }`; `while (!f())` rotates the loop (71.4%) |
| func_00143B50 | 0x30 | MATCH | 1 | `return func_001256A8() <= 0;` |
| func_00147B20 | 0x10 | MATCH | 1 | empty |
| func_00217CC0 | 0x40 | MATCH | 1 | twin of tu_002179F0.c's func_00217C60 |
| func_00217D00 | 0x250 | MATCH | 2 | stack order: `QVec v` declared before the vftoi4 result (83.7% the other way) |
| func_00217F50 | 0x270 | parked 15.0% | 4 + sweep | see Parked |
| func_002181C0 | 0x390 | not attempted | 0 | hand-written VU0 matrix loop (`addi`): needs vu0.h's vu0MulMatrix-style asm |
| func_00223410 | 0x20 | MATCH | 1 | |
| func_00223430 | 0x40 | MATCH | 1 | |
| func_0022AB40 | 0xB0 | MATCH | 3 | the tune helper reads D_004E2DC4[0] first (stg_cur() inline: 95.1%) |
| func_0022ABF0 | 0x90 | MATCH | 3 | same helper |
| func_0022AC80 | 0x250 | MATCH | 1 | |
| func_0022AED0 / AEF0 / AF20 | 0x20 / 0x30 / 0x10 | MATCH | 1 | |
| func_00240BA0 | 0xB0 | MATCH | 2 | mode request through `*(volatile int *)&D_0039C894.next` (plain store 47.7%) |
| func_00240C50..C80 | 4 x 0x10 | MATCH | 1 | |
| func_00240C90..CD0 | 5 x 0x10 | MATCH | 1 | |
| func_00245B50 / 5B60 | 0x10 / 0x30 | MATCH | 1 | |
| func_00248460 | 0x40 | MATCH | 2 | must be `static` (global: 68.9%, the caller then reloads a3) |
| func_002484A0 | 0xF0 | MATCH | 2 | a switch with ascending cases (an `\|\|` chain: 84.7%) |
| func_00248590 / 8600 | 0x70 / 0x70 | MATCH | 1 | |
| func_00248670 | 0x50 | MATCH | 2 | pointer walk `m++` (member index: 55.6%) |
| func_0028CC60 | 0x40 | MATCH | 1 | |
| func_0028CCA0 | 0xB0 | MATCH | 2 | entry-table local `CpEnt *e = p->e;` (39.5% without) |
| func_002AF810..AF920 | 6 functions, 0x130 | MATCH | 2 | pointer local to the flash block; vu0CopyVector for every lq / sq pair |
| func_002AF950 | 0xA70 | not attempted | 0 | budget; see What remains |
| func_00323850 / 38C0 | 0x70 / 0x70 | MATCH | 1 | |
| func_00353EC0 | 0x340 | parked 91.3% | 8 + sweep | see Parked |

## Parked

- **func_00353EC0** (tu_00353EC0, 91.3%, 20 bad, orig 207 / ours 205):
  `staging/nonmatching/tu_00353EC0/func_00353EC0.c`. Diff class: the weight loop's pointer
  start (the original keeps i = 0 as a register in `&w + k * 24 + i * 4 + 0x30`, two
  instructions more) and register numbering of the random draw. No pragma helps. The header
  lists every form tried.
- **func_00217F50** (tu_00217F50, 15.0%, 182 bad, orig 153 / ours 149):
  `staging/nonmatching/tu_00217F50/func_00217F50.c`. Every statement and store offset is the
  original's; the schedule differs throughout: the original builds the three GIF pair
  addresses D_0058D850 / 860 / 870 in registers (all our forms fold to %lo stores), makes two
  of the 1.0f words as a sign-extended 64-bit value (dsll32 / dsra32 of a lui made in the
  k clamp's delay slot), and saves s0 (frame 0x20). No pragma helps (markcounterloops is an
  internal compiler error).

## New idioms (for guide §6 at the promotion)

- **No loop rotation for a "call until true" loop**: `for (;;) { if (f()) break; g(); }`
  (main). `while (!f()) g();` is rotated (test at the bottom), the original tests at the top.
- **Two locals in a fixed stack order**: in func_00217D00 the vftoi4 output sits below the
  input vector; the input (`QVec v`) is declared first. One run settles it (the diff is only
  the slot offsets).
- **A row index before a call it does not depend on** (func_00353EC0): a value the original
  loads before a call (`k = !(e->fB8 & 0x200)` before the random draw) must be a local
  assigned before the call; written inside the following loop it is loaded after (-1.4%).
- **`.data` table copy into a local** (`T w = *(T *)D_00370000;` with `extern int
  D_00370000[];`) gives the original's lwc1 / swc1 word copy (func_00353EC0; guide §6
  "template double copy").
- The others were known: volatile mode-request store (guide §6 "StateBattle (batch 59)"), a
  same-unit callee static above its caller, pointer locals for base-register access,
  ascending switch cases for a descending beq chain.

## Promotion list: staging/tu_001029F0.c

- units.csv: `tu_001029F0,c,0x1029F0-0x102A50,,,`. No data. The function is `main`
  (config/symbol_addrs.txt; `//@ main 0x1029F0`).
- Prototypes: local (func_001181C0 / func_00118200 tu_001181C0 asm, func_00106AE0 /
  6B60 / 6BA0 tu_00106300, func_00100570 tu_00100240) - move to the units' headers when
  those are made.

## Promotion list: staging/tu_00143B50.c

- units.csv: `tu_00143B50,c,0x143B50-0x143B80,,,`. No data. `int func_001256A8(void)` is a
  library function (local prototype). No C caller.

## Promotion list: staging/tu_00147B20.c

- units.csv: `tu_00147B20,c,0x147B20-0x147B30,,,`. No data. tu_00100240.c declares
  `void func_00147B20(void)` as here.

## Promotion list: staging/tu_00217CC0.c

- units.csv: `tu_00217CC0,c,0x217CC0-0x217F50,,,` (or join to tu_002179F0, see its boundary).
  No data.
- Types: T217El / T217Img are tu_0025CDA0.c's T25CEl / T25CImg and tu_002179F0.c's O217 (same
  layout); tu_0025CDA0.c declares `void func_00217CC0(void)` and `void func_00217D00(T25CEl
  *e, T25CImg *img, u64 col, f32 x, f32 y)` - the same, only the types' names differ (move the
  two structs to a header at the promotion). func_00105DD0 is tu_00104290.c's (`u64 *p`).

## Promotion list: staging/tu_00217F50.c (held back, not committed)

- units.csv when its C part exists: `tu_00217F50,c,0x217F50-0x218550,,0x369490-0x3697E0,`
  only once func_00217F50 is C (its three tables D_00369490 / D_003696C0 / D_00369750 are the
  row's .data, read only there); .bss row 0x58D690-0x58DBA0 is this unit's. Both functions
  are declared `void (void)` in effect.c. D_0039C644 from StgAmbient.h.

## Promotion list: staging/tu_00223410.c

- units.csv: `tu_00223410,c,0x223410-0x223470,,,` (or join to im_main, see its boundary).
  No data. `extern Im D_00597AB0;` (im_main.c uses it by name), `void func_00229370(Im *m)`
  (im_manager.c defines it with `Scr *`, Scr = Im), func_0022AAF0 (im_manager.c).
- Callers: tu_0022AB40 (func_00223410, func_00223430) - local prototypes there.

## Promotion list: staging/tu_0022AB40.c

- units.csv: `tu_0022AB40,c,0x22AB40-0x22AF30,,,`. .text only in C; **its .sbss row
  0x39C67C-0x39C688** (file_map: tu_0022AB40) holds the three words D_0039C67C (u8 fade
  started), D_0039C680 (int frames), D_0039C684 (u8 scene), read only here: they stay
  extern (.sbss from C is not supported, guide "Data").
- Prototypes: im_main.c's func_00223270 / 3340 / 33B0 / 33D0 (local here: `void (int)`,
  `void (void)`, `void (void)`, `int (f32 dt)`), func_0017C2F0 (staging tu_0017C2F0),
  func_00244AD0 / 4920 (SeManager). func_0022AF20 is called by tu_00278E50 (asm).

## Promotion list: staging/tu_00240BA0.c and staging/tu_00240C90.c

- units.csv: `tu_00240BA0,c,0x240BA0-0x240C90,,,` and `tu_00240C90,c,0x240C90-0x240CE0,,,`.
  No data. The functions are reached only through the mode table (.rodata 0x374380..,
  entries of 0x24 bytes: id, start, end, update, draw, after-draw, 0, 0, x), mode 0x13 at
  0x3745AC and mode 6 at 0x3743D8; that table is not theirs.

## Promotion list: staging/tu_00245B50.c

- units.csv: `tu_00245B50,c,0x245B50-0x245B90,,,`. No data. Callers: tu_00100240.c
  (`void func_00245B50(void)`), staging/tu_0015FE20.c (func_00245B60).

## Promotion list: staging/tu_00248460.c

- units.csv: `tu_00248460,c,0x248460-0x2486C0,,,`. No data of its own: the queue is
  sc_ctrl.c's .bss block D_004C7840 + 0x1CF0 (T248Blk here, sc_ctrl.c's ScBlk there).
- **Callers disagree**: sc_ctrl.c declares func_00182550's fourth parameter `u8 d`, the local
  prototype here has `int d` (the call passes an int argument through; either matches here).
  func_002484A0 follows types.h; func_00248590 / 8600 are sc_ctrl.c's `u8 *(u8 *)`.

## Promotion list: staging/tu_0028CC60.c

- units.csv: `tu_0028CC60,c,0x28CC60-0x28CD50,,,` - or join to PartsSugo6 (see its
  boundary); its .bss row 0x5C1294-0x5C12FC (file_map: tu_0028CC60) is the img[26] table of
  PartsSugo6.c's PsWork D_005C1290.
- Type: T28CWork here (`CpBuf *img[26]`), PartsSugo6.c's PsWork has `void *img[26]` (pointer
  type only). `u64 func_00104CE0(void *tim, int cbp, int k)` local.

## Promotion list: staging/tu_002AF810.c

- units.csv: `tu_002AF810,c,0x2AF810-0x2B03C0,,,` while func_002AF950 is asm (its .data row
  0x36CB60-0x36CBC0 and .rodata row 0x38DB90-0x38DC10 stay with the asm data;
  D_0038DB90 is extern here). .bss D_005C1D00 (0x30, this unit's row 0x5C1D00-0x5C1D30)
  extern.
- **Callers disagree**: tu_00151020.c declares `void func_002AF8A0(void *pos, ...)`, here
  `QVec *pos` (pointer type only). tu_001E2F60.c's `QVec *func_002AF810(int k)` as here.

## Promotion list: staging/tu_00323850.c

- units.csv: `tu_00323850,c,0x323850-0x323930,,,`. D_00378680 is in tu_001D5740's .rodata row
  and used by other units: extern. Prototypes as types.h.

## Promotion list: staging/tu_00353EC0.c (held back, not committed)

- units.csv once matched: `tu_00353EC0,c,0x353EC0-0x354200,0x39B5C0-0x39B5E0,0x370000-0x370080,`
  (the jump table jtbl_0039B5C0, 6 entries, and the two weight rows at 0x370000, 0x30 of the
  0x80 row). Caller tu_0020A1F0.c's func_0020C8D0; the four helpers are tu_0020A1F0.c's
  inlines copied (t353_* here).

## Unit boundary: tu_001029F0

Own file: main alone between file.c and tu_00102A50.c (the start-up code next to it has no
link to it). Keep.

## Unit boundary: tu_00143B50

Own small row before tu_00143B80.c; one library call. Could be the tail of the unit before
(not opened). Keep.

## Unit boundary: tu_00147B20

An empty hook between font.c and tu_00147B30.c, called with tu_00245B50's empty hook from
tu_00100240.c's start-up: each is probably the stub of a module (debug) compiled out. Keep.

## Unit boundary: tu_00217CC0

**Likely the tail of tu_002179F0** (src/tu_002179F0.c, 0x2179F0-0x217CC0, C): func_00217CC0
is the twin of its last function func_00217C60 (same packet, 0x5000D instead of 0x3000D),
func_00217D00 draws its O217 elements, and tu_0025CDA0.c calls both rows' functions together.
The joined unit would be 0x2179F0-0x217F50. Not joined (another unit's file).

## Unit boundary: tu_00217F50

Own unit: its own .data (0x369490-0x3697E0) and .bss (0x58D690-0x58DBA0) rows, VU1 pass code
like tu_00208EC0.c; MiniMap.c (`__FILE__`) starts right after. Keep.

## Unit boundary: tu_00223410

**Likely the tail of im_main.c** (0x223270-0x223410): both functions work on im_main's
object D_00597AB0 / sounds, and im_manager.c (0x223470) starts with its own data. Joined:
im_main 0x223270-0x223470. Not joined.

## Unit boundary: tu_0022AB40

Own state file (mode 0x10, its own .sbss row), between im_manager.c and StatePostBattle.c.
Keep.

## Unit boundary: tu_00240BA0

Own state file (mode 0x13), after tu_0023C8C0.c (mode 0xF). Keep.

## Unit boundary: tu_00240C90

Own state file (mode 6), before tu_00240CE0.c. Keep (could be one file with tu_00240BA0 -
both are stubs - but each mode has its own file elsewhere).

## Unit boundary: tu_00245B50

Two tiny functions after SeManager.c; func_00245B60 is pure SeManager calls, so it may be
SeManager.c's tail. Keep for now.

## Unit boundary: tu_00248460

Own: the message queue in sc_ctrl.c's block, but sc_ctrl.c is far (0x181EC0-0x18BC80). Keep.

## Unit boundary: tu_0028CC60

**Likely the head of PartsSugo6.c** (0x28CD50-): it works on PartsSugo6.c's work block (its
.bss row is PsWork.img[]), and PartsSugo6.c's own comment calls it "probably this unit's
first function". Joined: PartsSugo6 0x28CC60-0x29D080. Not joined.

## Unit boundary: tu_002AF810

Own (the light flash and func_002AF950), between SceneCharaSel.c and SceneStageSel.c, with
its own .data / .rodata / .bss rows. Keep.

## Unit boundary: tu_00323850

Own (stage prices) between saveload.c and SceneMugenSel.c. Keep.

## Unit boundary: tu_00353EC0

Own (one AI step with its own .data and .rodata rows), between tu_00352ED0.c and
SceneLoading.c. Keep.

## What remains

- Commit the two held-back files after queue item 253 step 0 (`staging/tu_00353EC0.c`,
  `staging/tu_00217F50.c` and their `staging/nonmatching/` directories; no change needed).
- func_00353EC0 at 91.3% (lead in its header), func_00217F50 at 15.0%.
- func_002181C0 (0x390): VU0 code with hand-written `addi` (vu0MulMatrix-like loop) plus a
  GS packet; worth one try with vu0.h's helpers.
- func_002AF950 (0xA70): the per-character light set-up; the queue's template candidate
  (tools/gen_variants.py). Its only C user is tu_00167600's func_00168AD0 (parked).

## For the next review

- Three likely joins (Fable's decision): tu_00217CC0 -> tu_002179F0's tail, tu_00223410 ->
  im_main's tail, tu_0028CC60 -> PartsSugo6's head. tu_00245B50 / tu_00143B50 are possible
  tails of SeManager.c / the unit before.
- Callers disagree: func_00182550 (`u8 d` in sc_ctrl.c, int here), func_002AF8A0 (`void *` in
  tu_00151020.c, `QVec *` here), PsWork.img (`void *` vs `CpBuf *`).
- The mwcc_try compile-check bug now holds back three staging files (tu_001A0380 of batch
  268 and the two above).
