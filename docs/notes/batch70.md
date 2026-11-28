# Batch 70: staging/SceneCharaSel.c from scratch (harness only)

Scope: a from-scratch `staging/SceneCharaSel.c` for SceneCharaSel.c (text 0x2A93A0-0x2AF810, 25
functions, `config/file_map.csv` line 292), all functions under 0x400 bytes smallest first ("draft
all, compile once"), then the smallest large ones as `tools/gen_variants.py` templates up to the
cap. Harness only: no `ninja` / `configure.py`, nothing under `src/`, `include/`, `config/`.
Scratch: `scratch_charasel/` (git-ignored; `unit.s` = a copy of the unit's asm, `rodata_*.s` /
`data_*.s` / `sdata_*.s` = its data files, `g1..g5.txt` = compact asm of all 25 functions,
`refs*.txt` = users, `t_*.c` = the gen_variants templates, `v_*.c` = the variant files,
`stage_with_*.c` = staging copies with a parked function as a tagged definition, for the re-runs).

**Result.** 16 of 25 functions MATCH in the harness (4,608 of 25,712 bytes): 15 of the 16 functions
under 0x400 bytes and func_002ABF20 (0x450). 3 parked (func_002AF680 0x190 97.0%, func_002AD970
0x570 99.4%, func_002AB6A0 0x660 95.8%), 6 large ones not attempted (cap: 16 small + 3 large).
`tools/dk.sh python3 tools/mwcc_try.py staging/SceneCharaSel.c --data` -> `16/16 match`, `data OK`
for the one C literal ("SceneCharaSel.c" at 0x38DB80); `tools/verify.sh staging/SceneCharaSel.c`
-> VERIFY PASS.

The unit is the character select (StateShop.c calls its load / set-up / free / draw; the asm
tu_00278E50 / tu_00327170 / StateShop's func_002DD770 read its cursor and list): a parts pack
(LINKDATA 1/6), 23 interpolators, a character list built from the game state's flag bits, a
phase-0xF choice panel and two name panels. It is SceneStageSel's / SceneMugenSel's sibling: the
cmnparts wrapper, the pack load / free, the set-up, the step and timer functions have the same
shapes (types and helpers reused, renamed `Cs...` / `cs_...`), and SceneTitle's interpolator
commands (`cs_at` / `cs_to`) give the two store blasts.

The first compile of the 16 small drafts matched 13. About 50 harness runs in all (most of them
on the three parked functions: 9 + 12 + 12).

| addr | size | result | runs | notes |
|---|---|---|---|---|
| 0x2A93A0 / 0x2A93F0 | 0x50 / 0x20 | MATCH | 1 | SceneStageSel's func_002B03C0 on W.buf; 0x2A93F0 passes all five arguments on |
| 0x2ABD00 | 0x220 | MATCH | 1 | the two cursor pictures: `id = W.list[W.cur]` (folded) before the dir test, the rest through `w`; `w->list[(u8)((w->cur + w->n - 1) % w->n)]`; `func_002AABA0(r, a, w->f1D9 != 0)` |
| 0x2ABF20 | 0x450 | MATCH | 8 | the choice panel: idioms 1-3 |
| 0x2AC370 / 0x2AC540 | 0x1D0 / 0x1A0 | MATCH | 1 | name frames: `u8 a; int w; int h; s16 r[4]; u8 buf[0x100]; char fmt[0x100]; char name[0x40];` (stack order), `r[0] -= (s16)(w >> 1);`, font colour bytes in natural order |
| 0x2AD520 / 0x2AD730 | 0x210 | MATCH | 4 | step forward / back: idioms 4 / 5 |
| 0x2AD940 / 0x2AD950 / 0x2AD960 | 0x10 | MATCH | 1 | `.sbss` u8 setters (`int` parameter) |
| 0x2AF320 / 0x2AF330 / 0x2AF460 | 0x10 / 0x70 / 0x50 | MATCH | 1 | getter, pack load (C literal "SceneCharaSel.c"), free - SceneStageSel's shapes |
| 0x2AF3A0 | 0xC0 | MATCH | 1 | set-up: stores in natural field order (timer, phase, dir, cur, f1D9, f1DA, f1D8 = D_004E18C5, chara, f1DB) |
| 0x2AF4B0 | 0x1D0 | MATCH | 1 | timer step: an if / else-if chain on the phase (constants reused as arguments, idiom 6), then the f1DB counter |
| 0x2AF680 | 0x190 | PARKED | 9 | 97.0%, one `addu v1, v1, $zero` (below) |
| 0x2AD970 | 0x570 | PARKED | 12 | 99.4%, one load in a delay slot (below) |
| 0x2AB6A0 | 0x660 | PARKED | 12 | 95.8%, one call's argument order (below) |

## Types and data decided up front

- **One work block** `extern CsWork D_005C1B00;` (`#define W`), 0x1F8 bytes: `int f0` (set up),
  `CpBuf *buf` (D_005C1B04), `CsLerp lerp[23]` (0x008; D_005C1BF8 = lerp[12], D_005C1C48 =
  lerp[16], D_005C1CC0 = lerp[22]), bytes `phase` (0x1D4), `timer`, `cur` (0x1D6 = D_005C1CD6),
  `dir` (1 / 2 forward / back, 3 reset), `f1D8` (phase-0xF choice), `f1D9`, `f1DA`, `f1DB`
  (counter), `list[0x1A]` (0x1DC = D_005C1CDC), `n` (0x1F6), `chara` (0x1F7 = D_005C1CF7). Every
  access matched as a member; first reads through `W.` (folded `%lo`), the rest through
  `CsWork *const w = &W;`. **The file map's .bss row (0x5C1BF8-0x5C1D00) starts too late**: the
  block starts at 0x5C1B00, inside the row the map gives SceneTitle.c (0x5C1834-0x5C1BF8).
- **Game state** through cast views: `CGS` (`CsGs`, item records at 0x254A = SceneStageSel.c's
  SsGs; D_004E1003 / 1027 / 1033 = `CGS->f254A[2][1]` / `[11][1]` / `[14][1]`), the flag bits at
  0x2144 (types.h GameState `flags`), the per-character records `CsChara` (0xEC, the parked
  0x2AB6A0).
- **Rodata**: only "SceneCharaSel.c" (D_0038DB80, its only user is func_002AF330) as a C literal.
  Other units' string pointers as `char *const` scalars (D_0038910C / 0x389114 / 0x380EF0 ..
  0x380EFC, like SceneMugenSel's D_00389390). The unit's own strings "%d" / "%s" / "%s(%s)" and its
  6 jump tables belong to asm functions (the parked ones included): externs (`D_0038D8E0` /
  `D_0038D8E8` in the parked 0x2AB6A0).
- **.data / .sdata** (func_002ABF20's templates) stay externs: `extern u8 D_0039C1A0[8];` (sized 8:
  gp-relative) and `extern u8 D_0036CB50[];` (idiom 1).
- **Linkage**: no statics (no C caller in the unit keeps registers across a call); everything
  global.

## Parked (staging/nonmatching/SceneCharaSel/, each header has the re-run command and the tries)

- **func_002AF680** (0x190, the draw dispatcher) 97.0%: the original tests the game mode word as
  `lw v1, D_004E2DC0; addu v1, v1, $zero; sltiu at, v1, 2` (a range test 0..1 keeping a
  "subtract 0"); every spelling tried gives the same without the `addu` (an `addu x, x, $zero`
  occurs nowhere else in all of asm/). Everything else exact.
- **func_002AD970** (0x570, builds the character list) 99.4%: in mode 0 / player 1 the original
  keeps 0x18 in a1 and D_0039C710 in a2 and loads D_0039C710 after `beq t0, a1` (nop in the delay
  slot); reading it into a local before the test gives the registers but MWCC fills the delay slot
  with the load, reading it after the test swaps a1 / a2 (36 bad). The 26-case slot switch, its
  three jump tables and the rest are exact (idiom 7).
- **func_002AB6A0** (0x660, mode-3 character panel) 95.8%: all but the `"%s(%s)"` sprintf, whose
  third argument the original computes first (base registers coalesced with the second
  argument's chain); 12 spellings of locals / inlines / macros / ternaries did not change MWCC's
  order.

## Promotion list (for the real-build agent)

1. `config/units.csv`, between `SceneTitle` (0x29DAD0-0x2A93A0) and `SceneStageSel` (0x2B03C0;
   tu_002AF810 0x2AF810 stays asm in between), with the literal's rodata range in before configure:
   `SceneCharaSel,c,0x2A93A0-0x2AF810,0x38DB80-0x38DB90,,`
   The range is only "SceneCharaSel.c" (0x10 bytes, 16-aligned, NUL included; no folded label inside
   it: refs of 0x38DB80-0x38DB8F list only func_002AF330). The rest of the file map's rodata row
   (0x38D7C0-0x38DB80: tables, three strings and the six jump tables of asm functions) stays in the
   asm data. Not checked in a build (harness only). If the build rejects a range that does not
   start at the unit's first rodata item: no range and `extern char D_0038DB80[];` in func_002AF330
   (same code). No .data / .sdata / .bss from C.
2. configure, then `tools/dk.sh python3 tools/promote.py SceneCharaSel` (9 placeholders: 6
   `/* func_X: asm */` and 3 `/* func_X: asm -- PARKED ... */`; the 25 functions are in address order,
   checked against the unit overview). Then `mv staging/nonmatching/SceneCharaSel/*.c
   nonmatching/SceneCharaSel/` (each header names the src/ re-run command).
3. `--data` on the new file, then `ninja`. Expected +16 functions / 4,608 bytes.
4. **Linkage / outside callers** (all global): see "Callers" below.
5. Headers / shared declarations (nothing changed in include/):
   - **new `include/SceneCharaSel.h`**: `void func_002AF330(void)`, `func_002AF3A0`, `func_002AF460`,
     `func_002AF680` (StateShop.c drops its four local copies, same types); `void
     func_002A93F0(int i, s16 *r, int a, int c, int b)` and `void func_002AABA0(s16 *r, int a, int c)`
     (asm) (SceneMugenSel.c drops its local copies, same types); **`void func_002ABF20(s16 *r, u8 a,
     int sel, int k)`** - CONFLICT: SceneStageSel.c declares `(s16 *r, int a, int b, int c)`; the C
     definition needs `u8 a` (it is passed unmasked to func_002A7790's u8 and masked for
     func_002A7550's int). SceneStageSel's caller 0x2B6D50 passes a u8 local (lbu) - re-check it with
     `--data` after the switch (expected unchanged).
   - **`D_005C1B04`**: batch 69 put `extern struct CpBuf *D_005C1B04[];` into SceneTitle.h as "a
     parts pack pointer in SceneTitle's .bss"; it is SceneCharaSel's `W.buf` (D_005C1B00 + 4,
     loaded by func_002AF330 from LINKDATA 1/6, freed by func_002AF460). Move the declaration to
     SceneCharaSel.h (same type; SceneMugenSel.c / SceneStageSel.c include it instead). SceneCharaSel.c
     itself reads it as `W.buf` (a second symbol for the address is harmless for the code).
   - `D_005C1CD6[]` / `D_005C1CDC[]` (SceneMugenSel.c's local `u8 []` labels for W.cur / W.list):
     still one C user each - leave them local (or export `CsWork` later).
   - font.h: `extern u8 D_0047C0C8[]` .. `D_0047C0CB[]` (MovieTelop.c has the same local copies) and
     `void func_001471D0(void *, int *, int *)` (MovieTelop.c) - second C users now, move them.
     Also `extern u8 D_0047C0CC[]` (the parked 0x2AB6A0, SceneStageSel's asm 0x2B4460).
   - `void func_001A9110(int x, int y, int z, int w, int h, int alpha, int a)` (owner tu_001A8A00 is
     asm; PartsSugo6.c / SceneTitle.c have the same local copies) -> types.h.
   - SceneTitle.h: `void func_002A7790(int x, int y, int z, int w, int h, u8 alpha, int a)` (defined
     in SceneTitle.c by ST_FRAME; same type).
   - types.h `func_0030C130` (batch 69): drop the local copy.
   - Local only (one C user): `char *func_0019D120(char *buf, int id)` (tu_0019D020, asm), `void
     func_002916A0(int, int, int)` (PartsSugo6, asm; the parked 0x2AF680 - 3 arguments, the third
     from the compare's a2), `int func_003271D0(void)` / `int func_003271E0(void)` (tu_00327170, asm
     `lbu` getters; int because the callers use the value unmasked), the rodata pointers above,
     `D_0039C710` / `D_0039C714` (.sbss u8), the templates `D_0039C1A0` / `D_0036CB50`.
   - `CsLerp` is the ninth local copy of the interpolator type (func_001B4EF0's first parameter);
     `CsGs` = SceneStageSel.c `SsGs`.
   - The parked func_002AB6A0's prototypes for `func_0031DC50(..., u8 alpha)` / `func_001ADFA0` /
     `func_0030B380` are inside its parked file (ScenePreBattle.c declares func_0031DC50's last
     parameter `int`; this unit's original passes a u8 unmasked - check the callee's entry before
     sharing it).

### Callers (refs.py)

Callers of the 16 C functions and the 3 parked ones, by unit (no .rodata / .data table holds a
function address of this unit: grep of asm/data):

| function | callers |
|---|---|
| func_002A93A0 | this unit only (0x2A93F0, 0x2A9CB0, 0x2ABD00, 0x2AC370) |
| func_002A93F0 | SceneMugenSel.c 0x323DE0 / 0x324E20 |
| func_002ABD00, 0x2AC370, 0x2AC540 | the parked func_002AF680 only |
| func_002ABF20 | the parked func_002AF680, SceneStageSel.c 0x2B6D50 (C) |
| func_002AD520, 0x2AD730, 0x2AF320 | tu_00278E50 (0x278FD0, 0x27A620), tu_00327170 0x327840, StateShop 0x2DD770 (asm) |
| func_002AD940 / 0x2AD950 / 0x2AD960 | tu_00278E50, tu_0015FFD0 0x160000, StateShop 0x2DD770 (0x2AD940) |
| func_002AF330 / 0x2AF3A0 | tu_00278E50 (0x278E50, 0x27A4B0), tu_00327170 0x329290, tu_0015FFD0 (0x2AF330), StateShop.c 0x2DD390 |
| func_002AF460 | tu_00278E50, StateShop.c 0x2DD4F0 / 0x2E5690, tu_0015FFD0 0x160610, tu_00327170 0x328670 |
| func_002AF4B0 | tu_00278E50, tu_00327170 0x328F10, StateShop 0x2DD770 |
| func_002AF680 (parked) | tu_00278E50 (0x27A450, 0x27B560), tu_00327170 0x329230, StateShop.c 0x2DE4C0 |
| func_002AD970 / 0x2AB6A0 (parked) | this unit only (0x2ADEE0 / 0x2ABD00) |

## New idioms (verified here; copy into the guide's §6)

1. **Initialised local byte arrays copied from a .data / .sdata template** (MWCC's byte-pair loop
   `lb; lb; sb; sb` with a count of size / 2, from `addiu a2, gp, %gp_rel(T)` or `lui/addiu`): a
   struct of the bytes, copied through a **u8 pointer** to the template, `typedef struct { u8 v[8];
   } CsT8; extern u8 D_0039C1A0[8]; ... CsT8 xs = *(CsT8 *)D_0039C1A0;` (8-byte template sized 8 so
   it stays gp-relative; the 16-byte one `extern u8 D_0036CB50[];`). Copied from an extern of the
   struct type MWCC knows the object's alignment and uses `ld/sd` / `lq/sq` (59.8% -> 69.9% at
   once). The bytes are then read once into registers (and spilled with `sq` when short) -
   that came out by itself (func_002ABF20). Batch 68's union idiom is the float-vector form of the
   same class.
2. **A byte argument kept unmasked in its s-register, masked at each use**: an `int sel`
   parameter with `switch ((u8)sel)` and `e.v[(sel & 0xFF) * 2]` gave the original's `andi v1, s1,
   0xFF` / `andi v0, s1, 0xFF`; `u8 sel` (or `(u8)sel` at the index too) made MWCC spill sel to its
   home slot (`sb a2, 0xDF(sp)`) and keep the template bytes instead (70-72%); the two casts are not
   interchangeable for the allocator (func_002ABF20, 27 combinations in one run).
3. **Declaration order of initialised struct copies and ints: generate it.** func_002ABF20's six
   declarations (`xs` copy, `q`, `e` copy, `int four = 0`, `save`, `bw`) as a `//%%perm` part with
   xs < q < e fixed (stack order): 30 of 120 orders MATCH (e.g. `xs; q; bw; save; four = 0; e;`);
   `four = 0;` as a statement never did (the original clears s4 between the two copy loops).
4. **A lone `to` command in a store blast of at+to pairs goes last**: func_002AD520 / 0x2AD730
   (one block of 40 stores: lerp[12]..[15] at + to, lerp[10] only to, the timer) matched with
   `timer; 12; 13; 14; 15; 10` - 1 of 120 generated orders (12 < 13 < 14 fixed); the natural order
   with 10 first had 79 bad. `tools/store_decode.py --base W=0x5C1B00,0x1F8 --rec
   W.lerp=0x5C1B08,0x14,23,lerp` shows lerp[10]'s last store late, which is the hint.
5. **`n = 4` / `n = 3` on separate paths** (`b L; li a1, 4` / `L: li a1, 3`): an if / else with the
   `&&` chain, `if (A >= 2 && B >= 2 && C >= 2) n = 4; else n = 3;`; `n = 3; if (...) n = 4;` (8 instructions worse),
   the ternary and the inverted `||` differ.
6. **A compare constant reused as the call argument, chained** (confirms the guide's rule): in an
   if / else-if chain on the phase, phase 8 calls `func_002ADEE0(7)` with a0 still 7 from the
   `phase == 7` compare, phase 0x12 `func_002ADEE0(0x11)` from the 0x11 compare - written as plain
   constant arguments, MWCC reuses the registers by itself (func_002AF4B0, first compile). The
   parked func_002AF680 shows the same for a missing third argument: `func_002916A0(0x22, 0xAE)`
   in the asm takes a2 = 3 from the `D_004E2DC0 == 3` test - the callee has three parameters.
7. **A switch case that only re-assigns the initial value keeps its own block**: `int s = 0;
   switch (c) { case 0: s = 0; break; ... }` gives the original's `case 0` block `b join; nop` (and
   the jump table entry pointing at it); a bare `case 0: break;` points the entry at the join and
   drops the block (130 bad -> 44 bad). The 26-case map was an inline used three times; MWCC puts
   the three jump tables in the original order (the last switch's table first).
8. **`lbu` getters in asm, used unmasked by the callers**: declare them `int` (func_003271D0 /
   0x3271E0 in func_002AF680: `u8` returns add an `andi` per call).
9. **u8 parameters passed unmasked to u8 parameters, masked for int ones**: `daddu s2, a1` at entry
   (no andi), then `t1 = s2` to func_002A7790 (u8 alpha) and `andi a2, s2, 0xFF` for func_002A7550's
   int - the parameter is u8 (func_002ABF20, func_002AB6A0).

## What remains (9 functions, 21,104 bytes)

- Parked: func_002AF680 (0x190), func_002AD970 (0x570), func_002AB6A0 (0x660).
- Not attempted: func_002A9410 (0x8A0, FPU, 10 calls), func_002A9CB0 (0x7C0, VU0, 38 calls),
  func_002AA470 (0x730, VU0), func_002AABA0 (0xB00, 41 calls: the mode 0-2 character panel, the
  sibling of the parked 0x2AB6A0 - same headers / name lookup / bars plus "%d"), func_002AC6E0
  (0xE40, VU0; uses the 26-case slot switch twice, jtbl_0038D8F0 / 0x38D960), func_002ADEE0
  (0x1440, the phase switch: `sb a0, phase`, jtbl_0038DB20 with 21 cases, a store blast for
  `cs_at` / `cs_to` - `tools/store_decode.py 0x2ADEE0 --base W=0x5C1B00,0x1F8 --rec
  W.lerp=0x5C1B08,0x14,23,lerp`).
- **Suggested next group**: func_002ADEE0 with the store-decode method (it is the callee of most
  matched functions), then func_002AABA0 (reuse the parked 0x2AB6A0's types; it may show what the
  sprintf call needs), func_002A9410; the VU0 three last. Once func_002AABA0 and func_002AB6A0 are
  C, "%d" / "%s" / "%s(%s)" (0x38D8D8-0x38D8F0) can come from C; with func_002AD970 / 0x2AC6E0 /
  0x2ADEE0 C too the range could cover 0x38D8D8-0x38DB90 (jump tables of the remaining asm
  functions migrate).

## For the next review

- **check_parked.py cannot run staging parked files** whose function is a promote.py placeholder in
  the staging file (`/* func_X: asm -- PARKED ... */`): `mwcc_try.py --variants` needs an
  INCLUDE_ASM line or a tagged definition, so all three files here report BROKEN in staging (they
  work after the promotion, against INCLUDE_ASM). I checked each re-run with a scratch copy of the
  staging file holding the function as a tagged definition (97.0 / 99.4 / 95.8%). A small tool
  change: let `substitute()` also accept the placeholder comment as the insertion point.
- **SceneTitle.h's `D_005C1B04` (batch 69) is SceneCharaSel's** (work block D_005C1B00 + 4); the file
  map's .bss boundary between SceneTitle and SceneCharaSel (0x5C1BF8) is wrong by 0xF8 bytes.
- `func_002ABF20`'s prototype conflicts with SceneStageSel.c's (`u8 a` vs `int a`) - decide at the
  promotion (the C definition needs u8).
- The two large parked functions are one detail away each (a delay-slot fill, a call's argument
  evaluation order); both are MWCC scheduling / allocation questions that may be worth a small study
  rather than more per-function runs.
