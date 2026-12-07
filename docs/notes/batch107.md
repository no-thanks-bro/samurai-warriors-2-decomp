# Batch 107 (real build): one C unit tu_00300360 (0x300360-0x30B0B0), tu_00305AE0 promoted

Queue item 107. Written as the batch goes; the summary is updated at each commit.

## Summary

- Part 1 (merge alone): the file map's 24 `.text` units tu_00300360 ... tu_0030AAD0
  (0x300360-0x30B0B0, 201 functions) are one C unit `tu_00300360`. **sha1 OK at the first
  build as one unit** - the wide merge works, no fall-back needed. Progress unchanged
  (26.438%, 1671 functions); C files 71 -> 69 (three old C units became one).
- Part 2: the 16 matched functions of `staging/tu_00305AE0.c` and func_00300360 (C, static) in
  the unit, func_00302500 static; func_00306150 parked (94.3%). 17 functions, 0x1C70 bytes.
- Part 3: tu_00236970 - 17 more functions of 0x236FA0-0x239E80 MATCH (section 3), 0x2384D0
  parked 97.1%. New idiom: an 8-byte struct copied before a call that takes its address is
  `*(u64 *)&t = *(u64 *)e` (guide §6, tu_00236970 block).
- Part 4: tu_00236970 0x236D20 (edge builder) and 0x238E80 (route planner) MATCH (section 4);
  TuPath's wrong pad removed. Item steps 3 / 4 not reached.

## 1. The merge (part 1)

- `config/units.csv`: the rows tu_00300360 (0x300360-0x300B80), tu_00300B80 (0x300B80-0x301FC0)
  and tu_00302200 (0x302200-0x305AE0) became one row `tu_00300360,c,0x300360-0x30B0B0,,,`.
- `config/file_map.csv`:
  - the 24 `.text` rows joined into `0x00300360,0x0030B0B0,.text,mwcc,tu_00300360,medium,...`;
  - `.rodata` 0x398070-0x398410 (were tu_00300360, tu_00302200, tu_00305AE0, tu_00308A80) one row;
  - `.data` 0x36DDE0-0x36DFE0 (were tu_00307DD0, tu_00309BF0) one row;
  - `.sbss`: tu_002F3C20's row 0x39C75C-0x39C7AC ends at 0x39C770 now; 0x39C770-0x39C7CC is
    tu_00300360's (D_0039C770 ... D_0039C780 are tu_0030AAD0's, D_0039C784 tu_0030A950's, ...
    D_0039C7AC-B8 tu_00305AE0's, D_0039C7BC-C8 the old tu_00302200's - the reverse text order);
  - `.bss`: tu_002F9D10's row 0x5E7100-0x5EBF10 ends at 0x5E7BD0 now; 0x5E7BD0-0x5EC590 is
    tu_00300360's (batch 106 "Unit boundary" point 3). configure.py reads only the `.text` rows,
    so the data rows change nothing in the build.
- `config/functions.csv`: tu_name of the 193 functions of 0x300B80-0x30B0B0 set to tu_00300360
  (`funcasm.py --unit tu_00300360`, `refs.py`, `loop_guards.py` see 201 functions).
- `src/tu_00300360.c` built by a script from configure's fresh skeleton (the three old files
  moved away first, guide §9): the old tu_00302200.c types / data / prototypes / helpers at the
  top, then the functions in address order - the old tu_00300360.c and tu_00300B80.c bodies, the
  `INCLUDE_ASM` of func_00301FC0, the old tu_00302200.c body, the skeleton's lines from
  0x305AE0 on; every `INCLUDE_ASM` path is `asm/nonmatchings/tu_00300360`; the function order
  was compared with the skeleton's list (identical, 201 names).
- Clashes settled: both small files had their own `Vec` (same layout as QVec) and `Mat`: one
  `typedef QVec Vec;` and one `Mat`; func_00300590 had two prototypes (`(Mat *, Vec *)` in
  tu_00300B80.c, `(void *m, QVec *v)` in tu_00302200.c): the second stays (same code). The
  small files now see types.h / macros.h / MotionManager.h / ObjAction.h too (no change).
- `nonmatching/tu_00302200/` -> `nonmatching/tu_00300360/` (func_003037D0.c, standalone, still
  98.2% in `tools/check_parked.sh`). `src/tu_00300B80.c` and `src/tu_00302200.c` deleted.
- Harness: 69 / 69 MATCH, `--data` clean; `ninja`: sha1 OK.

## 2. tu_00305AE0 promoted into the unit (part 2)

`staging/tu_00305AE0.c` (batch 106) merged into `src/tu_00300360.c` by a script (the staging
file's types / data / prototypes / functions into the unit's lists, the copies dropped):
**16 functions** of 0x305AE0-0x3077F0 (0x1BF0 bytes) plus **func_00300360 (0x80) from C**, all
MATCH without a code change; func_00306150 stays `INCLUDE_ASM` (parked 94.3%, moved to
`nonmatching/tu_00300360/func_00306150.c`, still standalone, still 94.3%). Harness 86 / 86 MATCH,
`--data` clean, `ninja` sha1 OK at the first build.

- **func_00300360** (the first function of the file): `static f32 func_00300360(f32 lo, f32 hi)
  { return lo + (hi - lo) * (f32)t302_rand() / 65535.0f; }` - batch 106's copy, MATCH. Its
  `INCLUDE_ASM` callers (0x3037D0, 0x307DD0's group, 0x30AAD0's group) link to the static.
  `t302_rand` moved up from the middle of the file into the helpers (an inline used before its
  definition becomes a real call), the old global prototype of func_00300360 dropped.
- **func_00302500** `static` (callers 0x3031A0 and the staging 0x306540 only).
- Linkage of the staging functions as batch 106 listed: static 0x306070, 0x3062F0, 0x306540,
  0x3065E0, 0x306990, 0x3069D0, 0x306D20, 0x306F50, 0x307250; global 0x305AE0 (its address is in
  the asm `.rodata` table D_003981A0 - stays global while that table is asm), 0x305F50, 0x305FA0,
  0x306270, 0x306280, 0x3074B0, 0x307650.
- Copies dropped: T304Idx, T304Cam, ActSlot, T302Hdr, T302Fx (the unit's own), T305XZ ->
  T302XZ, t305_max -> t302_max, t305_abs -> fabsf_ee, t305_rand -> t302_rand, t305_stage ->
  t302_stage, the func_00300360 / func_00302500 copies, the second OBJ_POS, the local prototypes
  of func_00301A30 / func_00300B40 (C in this file: the three calls cast to `PQ301 *` / `Mat *`).
  **T305ORec -> T302ORec**: T302ORec is now `{ u8 pad[0x10]; T305Box box; }` (the box type kept
  its staging name), the two old users read `r->box.b.y - r->box.a.y` (same code). Kept as unit
  helpers: SPR_C0, t305_fx (the FXT-style index inline; the unit had none).
- `#include "SecretsScene.h"` (func_001FA700, same type as the old local prototype, which is
  dropped). The other new prototypes stay local, with the conflicts batch 106 named:
  func_001B4BD0 (here `int (Eff *, T305Hit *, QVec *, QVec *)`, Bullet.c defines `void (Bullet *,
  Hit *, BulletVec *, int)`), func_001FCE50 (here `int (int)`, StgTexture.c defines `int (void)`;
  this caller sets a0 = 0), func_0024F8B0 / func_0024F9B0 `(u16, QVec *)` (asm owner).
- `staging/tu_00305AE0.c` deleted (and its `staging/nonmatching/` directory).
- Guide: §6 block "tu_00300360 = 0x300360-0x30B0B0, action type 15" (batch 106's idioms: static
  same-file callee, reverse .bss order = one file, T304Idx `b test`, for-init order, f20 / f21
  loop constants, u16 prototype, switch without default, box pointer, list-init loop); §9 the
  wide merge recipe; the batch 101 line names the new file.

## 3. tu_00236970: the small functions from 0x236D20 on (part 3)

Drafts of all small functions first (scratch), one compile of the unit, then variant files for
the ones that missed. 25 C functions of the unit match (17 new in this batch).

| function | size | result | runs | what decided it |
|---|---|---|---|---|
| 0x236FA0 static | 0x160 | MATCH | 5 | both XY8 copies as `*(u64 *)&t = *(u64 *)na->e` (86.4 -> 94.3 -> 100%) |
| 0x237100 static | 0xC8 | MATCH | 3 | the XY8 copy as u64 (98.0% as a struct copy) |
| 0x2371D0 / 0x2372A0 / 0x237420 static | | MATCH | 1 | path setup for 1 / 2 / unknown goal cells |
| 0x238320 static | | MATCH | 1 | |
| 0x238340 global | | MATCH | 2 | `(v & 1) != 0`; must stay global (0x2384D0 keeps h in s0 across it) |
| 0x2383B0 global | | MATCH | 2 | `u32 k`, `(u32)bits[i] >> (n & 7)`, `(v & 1) != 0` |
| 0x238470 global | | MATCH | 1 | |
| 0x2384D0 global | 0x2B0 | PARKED 97.1% | 5 | hi clamp `> 0x1F ? 0x1F :`; left: one `andi` in the fld_cell inline |
| 0x2394F0 static | | MATCH | 3 | `u8 cell[4]; u8 pos[4];`, `u32 r = (u8)(...)`, the table pointer before the pos copy |
| 0x239710 / 0x239720 / 0x239770 global | | MATCH | 1 | neighbour tests 0, 1-8, 9-10 (Field.h `FldInfo.fA[2]`) |
| 0x239830 / 0x239860 static | | MATCH | 1 | wrappers on D_0039C4E8 |
| 0x239890 global | | MATCH | 1 | |
| 0x239DD0 global | | MATCH | 3 | cell size 5000 (magic 0x68DB8BAD, sra 11), nested if/else for the shared returns |

- Still INCLUDE_ASM: 0x236D20, 0x237A90, 0x237EE0, 0x238A50, 0x238E80, 0x2391A0, 0x239920 and
  the parked 0x236970 / 0x236C40 / 0x2374F0 / 0x238780 / 0x2384D0.
- Types added to the unit: TuEdge, the full TuPath (0xBD0), TuEnt, TuBlk, TuSel, TuRoute (0x20),
  TuNav, TuStep, TuRay, TuFn (+ `extern TuFn D_0037C460[11]`). The parked 0x238780 file's head
  no longer declares TuFn / D_0037C460 (they are in the unit now).
- `include/Field.h`: `FldInfo.fA[2]` (0x0A, record index of neighbour tests 9 / 10, 0xFF = none;
  was part of padA).
- For the review: Field.c keeps its own prototypes of func_002383B0 / func_00238470 /
  func_002384D0 (lines ~83 / ~215); a header for them is still to do.

## 4. tu_00236970: 0x236D20 and 0x238E80 (part 4)

| function | size | result | runs | what decided it |
|---|---|---|---|---|
| 0x236D20 global | 0x280 | MATCH | 7 | `TuNode *na` at function level, `f32 nd = nb->d` before the inner loop (69.4 -> 86.6%); head assignment order `k, an, ca, bn, cb, nb` from a 120-version permutation (-> 97.5%); edge stores `l, c, a, b` (-> MATCH) |
| 0x238E80 global | 0x320 | MATCH | 4 | the goal cell as `u16 tc = *(u16 *)ct` (kept in s0 across the calls: 57.0 -> 98.5%); the result slot `u16 res[2]` (4-byte slot at 0xC60) |

- **TuPath fix**: `s[6]` (0x90 each) at 0x70 ends at 0x3D0, so `e[128]` follows at once; the
  `pad3A0` member of part 3 was wrong (it put e at 0x400; size is 0xBD0).
- Still INCLUDE_ASM: 0x237A90, 0x237EE0, 0x238A50, 0x2391A0, 0x239920 and the parked 0x236970 /
  0x236C40 / 0x2374F0 / 0x238780 / 0x2384D0. 0x2391A0 (0x2C0) is the twin of 0x238E80 (TuPath
  on the stack) - the next small one; draft it from 0x238E80.
- Steps 3 (Field 0x18DE30) and 4 (ScenePreBattle 0x2D0970) of the item were not reached.
- check_parked: 90 files OK; nonmatching/Stage/func_00195130.c and func_001954B0.c report MATCH
  standalone (header 87.3%; not touched here - for the review).
- The header for func_002383B0 / func_00238470 / func_002384D0 (Field.c keeps its own
  prototypes) is still to do.
