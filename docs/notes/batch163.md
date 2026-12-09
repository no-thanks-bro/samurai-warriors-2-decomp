# Batch 163 (real build): tu_002F3C20 and tu_002F75C0 promoted; HorseModel's tail

## Summary

- Steps 1-3 of queue item 163 done, step 4 half: HorseModel.c's tail joined and decompiled
  (4 of 4 MATCH, all 9 of the unit), tu_002F3C20 (17 C + 4 asm, unchanged) and tu_002F75C0
  promoted; tu_002F75C0's 12 asm functions decompiled in the build: **11 MATCH**, func_002F8690
  parked at 93.9%. tu_002F75C0 is now 20 of 21 in C.
- Progress 41.609% (2870 functions) -> **42.263% (2911)**: +41 functions (17 + 9 promoted,
  11 + 4 new), sha1 OK, `harness_all` 89 units bad 0, `check_parked` 150 OK.
- Not done: tu_002F3C20's func_002F5690 (0x5B0, VU0) - the budget went to the VU0 pair.

## Step 1: HorseModel.c's tail and the .bss split (row change alone)

- `config/units.csv`: `HorseModel,c,0x2F3750-0x2F3C20,0x38F580-0x38F590,,` (was ..0x2F3AD0).
- `config/file_map.csv`: `.text` HorseModel.c 0x2F3750-0x2F3C20 ("joined by hand in batch 163",
  9 funcs), the row tu_002F3AD0 deleted; `.bss` HorseModel.c 0x5D3010-0x5E0B80 (was ..0x5E4B40),
  tu_002F3C20 0x5E0B80-0x5E7100 (was 0x5E4B40..).
- `config/functions.csv`: tu_name of 0x2F3AD0 / 3B40 / 3B80 / 3BC0 = HorseModel.c.
- `src/HorseModel.c`: four `INCLUDE_ASM("asm/nonmatchings/HorseModel", ...)` lines at the end.
- configure + ninja: **sha1 OK, 41.609% (2870), the same number.**
- HorseModel.c's `HorseShared` (D_005E0AE0) was a 0x4060-byte block only because the map gave the
  unit .bss up to 0x5E4B40; it is model.h's 0xA0-byte "model resource object" (0x5E0AE0-0x5E0B80,
  right before tu_002F3C20's D_005E0B80). Type size and comments corrected (code unchanged: an
  extern > 8 bytes either way).

## Step 2: the promotions

- `config/units.csv`: `tu_002F3C20,c,0x2F3C20-0x2F5C40,,,` between HorseModel and tu_002F5C40,
  `tu_002F75C0,c,0x2F75C0-0x2F9D10,,,` after tu_002F5C40 (no data ranges, as batch 160 listed).
- configure, `tools/promote.py` for both (17 C + 4 asm; 9 C + 12 asm), the three parked files
  `staging/nonmatching/tu_002F3C20/` -> `nonmatching/tu_002F3C20/` (check lines now point at
  `src/`), `--data` 17/17 and 9/9, ninja sha1 OK, 41.905% (2896).
- Header: new `include/tu_002F3C20.h` (func_002F4F20, 5020, 50B0 `u32 id`, 5290, 5310, 5340,
  53D0, 5560 `void *b`, 4DD0, 5690). Local copies dropped: effect.c (4DD0, 53D0, 5290, 5560,
  5690), tu_0024EDC0.c (5310, 5340), tu_00300360.c (50B0 `int id`, 5020, 5340), tu_00332E20.c
  (50B0 `int id`). The definition of func_002F5560 now takes `void *b` (passed on to
  func_002F44C0's `T2F3Fog *`; same code). tu_002F3C20.c uses `include/tu_002E9440.h` for
  func_002EAB30. `harness_all`: 89 units, bad 0; `check_parked`: 149 OK, no score moved;
  ninja sha1 OK.
- tu_002F75C0: no header. Its callers' prototypes stay local (tu_0020ABD0.c declares 7A50 /
  7D30 / 8110 / 98A0 / 9C50 on its `T20AE *`; func_00240E20 stays `T240E *` in tu_00240CE0.c,
  `T2F7E *` here - the same record, two views).
- `staging/tu_002F3C20.c`, `staging/tu_002F75C0.c` deleted.

## Step 3: tu_002F75C0's 12 remaining functions

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_002F8970 | 0x1C0 | MATCH | ~3 | the officer dispatcher (cases 0 / 1 -> 8690 / 8920) |
| func_002F9270 | 0x1C0 | MATCH | ~2 | as 8970 for flag 0x80 |
| func_002F99C0 | 0x1C0 | MATCH | ~6 | the angle wrap as one in-place ternary (`x = (pi < x) ? x - 2pi : ((-pi >= x) ? 2pi + x : x)`); wrap_h gave an x / ax register swap |
| func_002F7800 | 0x250 | MATCH | ~2 | |
| func_002F75C0 | 0x240 | MATCH | ~5 | `QVec d` declared before `p` (stack slots), pointer locals cp / v / tp, `vu0Distance` into a local before `vu0ScaleVector` (nested it is a real `jal`), the goal copied with `{ QVec *g = &t->f20; vu0CopyVector(&p, g); }` |
| func_002F7B20 | 0x210 | MATCH | ~2 | static f32 |
| func_002F7E80 | 0x290 | MATCH | 3 | 75C0's shape; the percent limit in a `u32 n = row[1];` local before the roll, the table const (below) |
| func_002F8690 | 0x290 | **parked 93.9%** | 8 | see "Parked" |
| func_002F8FC0 | 0x2B0 | MATCH | 6 | `u32 fl = e->fBC` reused in the else arm; the table **const** (97.1% with every index spelling before) |
| func_002F9430 | 0x390 | MATCH | 3 | one shared tail: `e` reused as the list walker and set to `t` after the loop; QVec order p, d, s |
| func_002F8220 | 0x470 | MATCH | 4 | a copy of tu_0020ABD0.c's turn code (twin found by its clamp constant); entry pointer local for the leader (`ori at, 0xFD60` unfolded), 0.034906585f, the twin's clamp spelling |
| func_002F8B30 | 0x490 | MATCH | 1 | 8220 with `(k >= 1 && k <= 4) \|\| (k >= 6 && k <= 9)` and `((k % 5 + 1) / 2) * 40` |

(Runs marked ~ were counted before a context reset of this batch: approximate.)

`extern const u8 D_00397FE0[][7];` in tu_002F75C0.c (tu_0020ABD0.c declares it `u8`): the
const view lets MWCC load the table row above the rand's seed store, as the original does.
Not moved into types.h because of that difference.

## Step 4 (part): HorseModel.c's tail

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_002F3AD0 | 0x70 | MATCH | 3 | indexed loop `if (m[i]) { func_00150070(m[i], 0); m[i]->used = 0; }` |
| func_002F3B40 | 0x40 | MATCH | 1 | `func_00148440(o, k); func_00148440(&D_005E0AE0, k);` |
| func_002F3B80 | 0x40 | MATCH | 2 | func_002F3990 returns **int** (u8 made the caller `andi` the result) |
| func_002F3BC0 | 0x60 | MATCH | 3 | indexed loop (a stepped `m++` or a pointer copy swaps s0 / s1) |

- `include/HorseModel.h`: + func_002F3990 (int) / 39B0 / 3AD0 / 3B40 / 3B80 / 3BC0, includes
  types.h / model.h; MotionManager.c, tu_001E2F60.c, tu_002EC250.c use it (local copies gone).
- `include/types.h` Chara: `pad12C[0x10]` split into `pad12C[4]`, `void *f130` (the model
  resource object func_002F3B80 passes on), `pad134[8]` (tu_001D5740.c's `pad12C[0] / [2]`
  writes stay inside).

## Parked

- **func_002F8690** (0x290) 93.9% (13 bad), `nonmatching/tu_002F75C0/func_002F8690.c` (best
  version q and the natural version a, 93.3%). Everything from the target test on is exact;
  left is the schedule of the row / record-index block (the original computes `k * 7` before
  the magic division of `e->f68 - D_004C7850[0]` and keeps e->f68 in t0). The header lists
  what was tried.

## New idioms (also in docs/decomp_guide.md section 6, "batch 163")

- A const table lets a load move above an unrelated store (0x2F8FC0, 0x2F7E80).
- The percent limit in a local before the roll (0x2F7E80).
- One tail for two arms on different entries: reuse the parameter as the walker, `e = t` after
  the loop (0x2F9430).
- Look for a twin first: the VU0 pair was tu_0020ABD0.c's turn code (both matched in 5 runs).
- Indexed loop over a `T **` parameter for the counter / pointer register order (HorseModel).

## What remains

- tu_002F75C0: func_002F8690 (parked, 93.9%).
- tu_002F3C20: func_002F5690 (0x5B0, VU0; plan in docs/notes/batch160.md), func_002F3C20
  (parked 81.6%), func_002F4000 (parked), func_002F4DD0 (MATCH once the other two are static C
  above it).

## For the next review

- tu_002F75C0 is nearly done; func_002F5690 is the natural next item of this lane, then
  tu_002F3C20's two parked callers (which would bring func_002F4DD0 with them).
- The twin search paid off again: before decompiling a large VU0 / FPU function, grep a
  distinctive constant (here 0.5235988f) in src/.
- D_00397FE0 has two views (const here, u8 in tu_0020ABD0.c); if a shared declaration is wanted,
  check whether tu_0020ABD0.c also matches with const.
