# Batch 184 (real build): promote tu_001AABA0 and tu_0033F050 (batch 183), then tu_001F5F00

## Summary

- **Step 1: tu_001AABA0 (26 of 26) and tu_0033F050 (14 of 14, the staging file
  tu_0033F1B0.c) promoted** as new C units, with the two boundary changes the main session
  decided from batch 183's report. Row changes alone first: sha1 OK, 48.073% (3174) - the same
  number; then the C: sha1 OK, **48.883% (3214 functions, 104 C units)**.
  - New header `include/tu_001AABA0.h` (the 14 wrappers, `u32 w, u32 h` - see below); font.c
    dropped its block of 14 prototypes, tu_002F9D10.c its func_001AB080 line.
  - The twelve fillers of tu_001AABA0 are `static` (`tools/make_static.py`; the unit still 26/26).
  - tu_0033F050: nothing static (the twelve tests are table entries, func_0033F050 /
    func_0033F1B0 are called by tu_00212E40.c); the hit record keeps each unit's own view
    (T33FHit here, T212Hit in tu_00212E40.c, whose comments now say C).
  - vu0.h: `vu0InterVectorXYZ` UNTESTED -> SOLVED.
  - `tools/harness_all.py`: 104 units, bad 0. `tools/check_parked.sh`: 168 OK, no score lower
    than before.
- **Step 2: tu_001F5F00 promoted (10 of 11; func_001F6A10 parked 77.2%)**: func_001F5F00 /
  5FA0 are defined on types.h's `Unit88` (new members f78 / f7F) instead of renaming the
  prototypes away. **49.011% (3224 functions, 105 C units).**
- **Step 3: tu_00167600 promoted (17 of 30 in C, 3 parked, the 10 VU0 / FPU functions asm)**,
  nine same-unit callees static; Chara members f120 / f140 / f144 / f168 / f184 / f18B in
  types.h. **49.133% (3241 functions, 106 C units).**
- **Step 4: two old parked functions up**: StateShop func_002DEA60 92.8% -> **99.8%** (1 bad),
  tu_001E2F60 func_001E8BE0 75.9% -> **93.9%** (the unit's extern D_00582340 typed `E2Ev []`).
- Staging is empty (only empty, untracked folders are left). Each step was committed and pushed on its own.

## Step 1 in detail

1. Map rows (the queue item's decisions; evidence `docs/notes/batch183.md` "Unit boundary"):
   - `config/file_map.csv` `.text`: `tu_001AABA0` **0x1AABA0-0x1AD1A0** (26 funcs, "joined by
     hand in batch 184"), the rows `tu_001ACA90` / `tu_001ACD60` deleted; `tu_0033F050`
     **0x33F050-0x341060** (14 funcs), the row `tu_0033F1B0` deleted.
   - `.rodata`: `0x3994A0-0x399550` = tu_0033F050 (was 0x3994A0-0x399560 under tu_0033F1B0), new
     row `0x399550-0x399560` = tu_00341D40 (D_00399550). configure reads only the `.text` rows.
   - `config/functions.csv`: tu_name of func_001ACA90 / ACCA0 / ACD60 / ACF80 = tu_001AABA0, of the
     13 functions 0x33F1B0-0x340E60 = tu_0033F050 (func_0033F050 had it already).
   - `git mv staging/tu_0033F1B0.c staging/tu_0033F050.c`; configure + ninja: **sha1 OK, 48.073%
     (3174), the same number.**
2. `config/units.csv`: `tu_001AABA0,c,0x1AABA0-0x1AD1A0,,,` between tu_001A1EB0 and cmnparts;
   `tu_0033F050,c,0x33F050-0x341060,,,` between tu_0033BE60 and tu_00342260 (no data ranges:
   neither unit emits data; the normals and the tables D_00399520 / D_00399540 stay asm
   `.rodata`, extern). configure (skeletons of 26 and 14 `INCLUDE_ASM` lines),
   `tools/promote.py` for both (26 C / 14 C, no placeholders), `--data` 26/26 and 14/14, ninja
   **sha1 OK, 48.883% (3214)**. The staging files are deleted; the file heads now say
   "promoted in batch 184".
3. Header `include/tu_001AABA0.h`. The notes of batch 183 proposed `int w, int h` (the type the
   fillers divide with). With it font.c's func_001463B0 fell to **46.5%**: its calls pass the int
   members `c->w` / `c->h`, and with an `int` parameter MWCC loads them last (t1 / t2 after
   a0 / a1 / t0); font.c's old local prototypes had `u32 w, u32 h`, which loads them first as
   the original. A u32 `FontCtx.w / h` instead (int header) breaks three other font.c functions
   (func_00145060 81.1%, func_00145C30 83.9%, func_00146630 96.1%). So the header has
   **`u32 w, u32 h`**; the twelve wrappers are defined with u32 too (they only pass the values
   to their static fillers, which keep `int w, int h`), and the two one-body draws
   func_001ACD60 / func_001ACF80 take `u32 uw, u32 uh` and copy them into `int w = uw; int h =
   uh;` at the top (MATCH; the plain u32 parameters gave 80.7% - unsigned divisions - and an
   int copy of h alone 99.3%). tu_002F9D10.c (constant arguments) matches either way.
4. `tools/static_scan.py -v tu_001AABA0 tu_0033F050`: no candidate by the tool - it lists the
   twelve fillers as TBL because their names appear as macro arguments in the unit itself
   (`T1AA_DRAW(func_001AABA0, ...)` - in fact a direct call). They have no other user, so
   `tools/make_static.py` made them static: unit 26/26, harness_all bad 0, check_parked
   unchanged.

## Step 2: tu_001F5F00 (10 of 11, one parked)

1. `config/units.csv`: `tu_001F5F00,c,0x1F5F00-0x1F6F20,,,` between tu_001F2180 and tu_001F6F20
   (the file map's row as it stands; no data ranges - D_004FC4C0 / D_004FC4CC are shared .bss).
   configure, `tools/promote.py tu_001F5F00` (10 C, the placeholder of func_001F6A10 became
   its NON-MATCHING comment + `INCLUDE_ASM`), `git mv` of the parked file to
   `nonmatching/tu_001F5F00/func_001F6A10.c` (its check line now names the src file;
   check_parked: 77.2% = its header). `--data` 10/10, ninja **sha1 OK, 49.011% (3224 functions,
   105 C units)**. The staging file is deleted.
2. The types.h prototypes of func_001F5F00 / 5FA0 (the queue's "try the definition's types in
   types.h"). The staging file renamed them away (`#define func_001F5F00 t1f5_types_...`)
   because the definitions take the view `T1F5U *`. Tried, each one compile:
   - definitions on `Unit88 *arg` reading the slot through `#define u ((T1F5U *)arg)`:
     **48.8% / 65.9%** - MWCC makes `&u->f78` a value of its own (an extra s-register), the same
     effect as the local copy batch 182 saw;
   - **definitions on `Unit88 *u` with Unit88's own members: MATCH / MATCH.** Unit88 had no
     member at 0x78 / 0x7F, so types.h got `u8 f78` (pad75[3] before it) and `u8 f7F` (was
     pad7F); the f04 object is reached as `((T1F5W *)u->f04)->f08` / `->f16` (types.h's f04 is
     the incomplete `struct Unit88F04 *`), the calls of the T1F5U-typed callees cast
     `(T1F5U *)u` (same code), func_001F61B0 passes `&D_004E5BE0.unit[i]` without a cast.
   So the file has no renaming any more and includes types.h plainly. `tools/harness_all.py`:
   105 units, bad 0; `tools/check_parked.sh`: 169 OK, every score unchanged.
3. `tools/static_scan.py tu_001F5F00`: no candidate (all ten have callers in sc_ctrl /
   tu_001DB650 / StateDemo / tu_001BF8E0 / tu_001F2180).
4. Guide: batch 182's ten idioms (none were in §6 yet) as one block in §6, Unit88's new members
   in the headers table (types.h row).

## Step 3: tu_00167600 (17 of 30 in C, 3 parked, 10 asm)

1. `config/units.csv`: `tu_00167600,c,0x167600-0x16B1C0,,,` between tu_00161620 and Weapon (the
   file map's row as it stands; its `.data` row 0x363010-0x363040 stays asm - only the asm
   func_00168AD0 reads D_00363010). configure, `tools/promote.py tu_00167600`: 30 functions, 17
   C, 13 `INCLUDE_ASM` (3 of them with the NON-MATCHING comment of a parked file). The three
   parked files moved to `nonmatching/tu_00167600/` (check lines point at `src/`). `--data`
   17/17, ninja **sha1 OK, 49.133% (3241 functions, 106 C units)**. The staging file is deleted.
2. Linkage: `tools/static_scan.py tu_00167600` (after the staging file was gone - while it
   existed, its own calls counted as uses in another file) found 9 candidates; all 9 static
   with `tools/make_static.py`: func_00167600, func_00167930, func_001679C0, func_001693F0,
   func_001694F0, func_001698B0, func_001699F0, func_0016B040, func_0016B100 (the last two are
   called by the asm func_00167AD0 of the same unit - the `jal` links to the local symbol).
   The unit stays 17/17, the three parked scores unchanged (95.5 / 97.3 / 64.9%).
3. Headers: the local prototypes of func_002513E0 and func_001D5740 replaced by
   `#include "tu_00250FD0.h"` / `"tu_001D5740.h"` (same types). func_0016AF20 keeps
   tu_00151020.c's local `int` prototype (queue); func_0014FBE0 stays local (model.h says why).
4. Chara members (the queue: only where nothing moves): types.h got `u64 f120`, `int f140`,
   `struct Chara *f144`, `f32 f168`, `u8 f183` / `f184`, `u8 f18A` / `f18B` (+ `pad18C[4]`) in
   place of the pad arrays; the unit's `CH_F120` / `F140` / `F144` / `F168` / `F184` / `F18B`
   macros are gone (direct members, the same code as the pad-array form). `f194` stays `s16` in
   types.h (the unit keeps its u16 view `CH_F194`, as the queue says); the parked
   func_00169A70 keeps its `CH_AT` cast form (batch 183: the pad form gives the same there).
   `tools/harness_all.py`: 106 units, bad 0; `tools/check_parked.sh`: 172 OK, every score
   unchanged.

## Step 4: what items 179 / 181 did not reach (at most 3 runs each)

Batch 183's two complete units have nothing left (step 1). `docs/notes/batch181.md` "What
remains" named two parked functions whose callees got the original's linkage in batch 179:

| function | size | before | after | runs | what moved it |
| --- | --- | --- | --- | --- | --- |
| StateShop func_002DEA60 | 0x920 | 92.8% | **99.8%** (1 bad) | 3 (22 versions) | if / else for the full row; n as a reuse of `sum` |
| tu_001E2F60 func_001E8BE0 | 0x5E0 | 75.9% | **93.9%** (27 bad) | 3 (12 versions) | the event record read directly; the last loop's counter reused |

func_002DEA60 (template `gen_variants.py`, parts KB = the full-row branch, EB = the else branch):
- `if (cnt[row] >= 5) { k = roll % 6; ...; k = 4; } else { k = cnt[row]; }` gives the
  original's `b .L; addiu t4, zero, 4` (a branch to the next instruction): 92.8% -> 93.0%.
- The else branch's running index: the original has n in a1, k in a3, j in t0 (n lowest); a
  fresh `u8 n` came out highest (t4). n as the reused u8 `sum` (dead after `shop_roll(sum)`)
  with `for (j = 0, sum = 0; ...)`: **99.8%** (`sum = 0;` before the loop 99.5%; block-local
  counters jj / kk 91.1%; n declared first 93.0%).
- Left: `bne v1, a1` (f8, then the count + 1) where ours is `bne a1, v1`; operand order and a
  `!= {} else if` form change nothing. Parked file rewritten with the new best.

func_001E8BE0 (needs the unit change below):
- The second loop's store `E2_EV->fF0 |= m` went through the cast view, so MWCC reloaded the
  side index D_0039C5C0 at the loop heads; the original keeps it in t0. **`src/tu_001E2F60.c`:
  `extern E2Ev D_00582340[];`** (was `u8 []`; the unit is 61/61 and its 12 parked scores are the
  same with it) and in the parked file `#define E2_EVD (&D_00582340[D_0039C5C0])` for every
  E2_EV access but the first (`func_001DE9D0(E2_EV->fF0)` keeps 0xF0 in the displacement as a
  cast view): 91.2%. E2_SET read directly too: worse (73.9% / 84.1%).
- The last loop's inner counter `j` (a reuse) instead of a fresh `i`: **93.9%**. A fresh u16
  counter for the last loop: 92.3%.
- Left: the first loop's record address (registers; the original overwrites the side in t0)
  and the last loop's u / v registers (v numbered too early). Parked file rewritten.

`tools/harness_all.py`: 106 units, bad 0; `tools/check_parked.sh`: 172 OK, only these two scores
changed (both up). Guide §6: the three findings as one block.

## Functions of this batch

| unit / function | in C | parked (score) | asm |
| --- | --- | --- | --- |
| tu_001AABA0 (new C unit) | 26 of 26 | - | - |
| tu_0033F050 (new C unit) | 14 of 14 | - | - |
| tu_001F5F00 (new C unit) | 10 of 11 | func_001F6A10 77.2% | - |
| tu_00167600 (new C unit) | 17 of 30 | func_001676C0 95.5%, func_00169A70 97.3%, func_0016A420 64.9% | 10 (VU0 / FPU) |
| StateShop func_002DEA60 | - | 92.8% -> 99.8% | - |
| tu_001E2F60 func_001E8BE0 | - | 75.9% -> 93.9% | - |

After the last step one extra run on func_001676C0 (the last loop's counter / blade shared
with the earlier blocks, i / p / j / q in other combinations, q before j): 92.3% - 94.9%, the
best stays 95.5%; nothing changed in its file.

## What remains

- tu_00167600: the 10 VU0 / FPU functions (INCLUDE_ASM) and the three parked ones; its row
  (0x167600-0x16B1C0) is taken as it was - the boundary was not checked in this batch.
- The rows after tu_0033F050 (tu_00341060 ... tu_00341D40) may belong to the same unit (batch
  183's evidence covered only up to 0x341060); `.rodata` 0x399550 went to tu_00341D40 as decided.
- func_002DEA60's last bad instruction (`bne v1, a1` operand order) and func_001E8BE0's two
  register differences: see their headers for the leads.

## For the next review

- `include/tu_001AABA0.h` declares the wrappers' last two parameters `u32 w, u32 h` (not int):
  with int, font.c's func_001463B0 fell to 46.5% (its callers load the int -> u32 converted
  arguments first); typing font.c's FontCtx.w / h u32 broke three other font.c functions. The
  two one-body functions copy them into int locals (`int w = uw;`).
- src/tu_001E2F60.c now declares `extern E2Ev D_00582340[];` (was `u8 []`); every function but
  the parked func_001E8BE0 still reads it through the cast macro E2_EV. tu_001DDC50.c and
  tu_001DEA00.c keep their own views.
- The owner of `.bss` 0x5F2C50-0x5F3150 (`unknown_005F2C50`; the cells D_005F2C50 that tu_00212E40, tu_00341980 and tu_00341D40 share) is still open - it goes with the question above whether 0x33F050-0x342260 is one file (docs/notes/batch183.md).
