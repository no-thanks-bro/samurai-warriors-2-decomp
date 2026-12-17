# Batch 228 - the board-game rows after tu_0027C110.c (staging, harness only)

## Summary

Six new staging files for the file map's rows 0x2889A0-0x28AFD0 (the board-game rules
between tu_0027C110.c and tu_0028AFD0): `staging/tu_00289490.c`, `staging/tu_00289F90.c`
(the queue item) and, with the budget left, the four small rows in front of them,
`staging/tu_002889A0.c`, `staging/tu_00288B80.c`, `staging/tu_00288D20.c`,
`staging/tu_002890D0.c` (one file per row: the boundary check does not say "one file").
**36 of 41 functions MATCH** in the harness (0x1F40 of 0x2630 bytes); 5 are parked
(3 at 93.6-94.0%, 2 at 99.0%), each with one pragma_variants run (`--set all`, nothing).

| file | functions | MATCH | parked |
|---|---|---|---|
| tu_002889A0 | 3 | 3 | - |
| tu_00288B80 | 2 | 2 | - |
| tu_00288D20 | 3 | 1 | 0x288DB0, 0x288F40 (99.0%) |
| tu_002890D0 | 4 | 4 | - |
| tu_00289490 | 13 | 13 | - |
| tu_00289F90 | 16 | 13 | 0x28A820 (93.6%), 0x28A960 (94.0%), 0x28ADB0 (93.8%) |

Final check against the live `include/` (no scratch copy): the same counts, the two jump
tables of tu_00289F90 OK (`--data`: .rodata 0x38C9A0 size 0x28, 0x38C9D0 size 0x18), every
parked file reproduces its score. `tools/loop_guards.py`: 0 guards in all six rows.

## Per function

Runs = compile runs of that function (a --variants run counts once).

| func | size | result | runs | what matched |
|---|---|---|---|---|
| 0x2889A0 | 0xD0 | MATCH | 3 | the cell inline (`t288_cell`, as tu_00289F90's); the board size from a struct of 0x16 bytes (a struct of 8 bytes or less is gp-addressed; the incomplete array D_005C127F[] is hoisted out of the loop, the original reloads it) |
| 0x288A70 | 0xC0 | MATCH | 2 | recursive; `path[(u32)(depth + r)] = next[i]; r++; r += f(j, next[i], depth + r);` - (B) |
| 0x288B30 | 0x50 | MATCH | 1 | |
| 0x288B80 | 0x110 | MATCH | 4 | `path[(u32)i] = 0x50` - guide (B): the unrolled copies add i + k, no pointer IV |
| 0x288C90 | 0x90 | MATCH | 2 | `lv >= 6U` (sltiu), `0.4f * (u32)price` |
| 0x288D20 | 0x90 | MATCH | 1 | `lv == 1`, `0.2f * (u32)price` |
| 0x288DB0 | 0x190 | parked 99.0% | 5 | see Parked |
| 0x288F40 | 0x190 | parked 99.0% | 4 | see Parked |
| 0x2890D0 | 0x1A0 | MATCH | 1 | tu_00329680.c's t329_used / t329_set inlines as they are |
| 0x289270 | 0x60 | MATCH | 1 | `u32 n = f(j); if (icons < n) icons = n;` (sltu) |
| 0x2892D0 | 0x80 | MATCH | 1 | GameState cast view, `lv < 3` / `lv < 5` returns |
| 0x289350 | 0x140 | MATCH | 1 | colour inline `if (j >= 4) return 4; return colour;`, the else arm `func_002E7AF0(sq, 4)` |
| 0x289490 | 0x1A0 | MATCH | 3 | the side byte as `&((u8 *)&pl[j])[k + 0x19]` (`pl[j].side + k` 92.1%: the 0x19 must stay in the index) |
| 0x289630 | 0x70 | MATCH | 2 | the board count `t289_count() > i` (enum inline; `i < t289_count()` 66.7%) |
| 0x2896A0 | 0x60 | MATCH | 1 | `((GameState *)&D_004DEAB0)->chara[kind].f28` |
| 0x289700 | 0x80 | MATCH | 1 | |
| 0x289780 | 0x40 | MATCH | 1 | `func_00289700(j) * 4 / 10` |
| 0x2897C0 | 0xE0 | MATCH | 3 | home square through an enum-local inline (t289_home) |
| 0x2898A0 | 0xD0 | MATCH | 3 | same |
| 0x289970 | 0x180 | MATCH | 4 | rank sort: swap m[] first, each pair `t = x[b]; x[b] = x[i]; x[i] = t;`; `int v; int b;` in that order (b first: 92.7%) |
| 0x289AF0 | 0xF0 | MATCH | 2 | `if (sq != NULL) sq[n] = i; n++;` (reduced to a cursor) |
| 0x289BE0 | 0xB0 | MATCH | 1 | |
| 0x289C90 | 0xC0 | MATCH | 1 | |
| 0x289D50 | 0xD0 | MATCH | 1 | |
| 0x289E20 | 0x170 | MATCH | 3 | `T289Node *nd = &D_005F2B30.n[i];` then `nd->dist` (direct `D_005F2B30.n[i].dist` 82.6%) |
| 0x289F90 | 0xD0 | MATCH | 1 | |
| 0x28A060 | 0x190 | MATCH | 7 | the home inline with a **u32** player index (guide (B)): the original computes k * 0x30 in each arm (57.6% with int) |
| 0x28A1F0 | 0xE0 | MATCH | 1 | |
| 0x28A2D0 | 0x100 | MATCH | 2 | `price * 2 <= (u32)money` (`money >= price * 2`: 92.1%); the flag is f4.b2 |
| 0x28A3D0 | 0xC0 | MATCH | 1 | |
| 0x28A490 | 0x160 | MATCH | 3 | side select as an enum local `if (k == 0) s = S0; else s = S1;` (`k ? 1 : 0` 50%); GameState pl[k] direct, no pointer |
| 0x28A5F0 | 0x200 | MATCH | 4 | `int t = 0; if (k < 4) t = 1; if (t) { chain; return; } switch ...` - see idioms |
| 0x28A7F0 | 0x30 | MATCH | 1 | |
| 0x28A820 | 0x140 | parked 93.6% | 3 | see Parked |
| 0x28A960 | 0x150 | parked 94.0% | 3 | see Parked |
| 0x28AAB0 | 0x150 | MATCH | 2 | the 0 / 1 result as an enum local (T28ABool r) |
| 0x28AC00 | 0x150 | MATCH | 2 | same |
| 0x28AD50 | 0x60 | MATCH | 1 | switch 0..3 (compare chain 3, 2, 1, 0) |
| 0x28ADB0 | 0xC0 | parked 93.8% | 6 | see Parked |
| 0x28AE70 | 0xB0 | MATCH | 2 | `for (;;) { t = turn; if (pl[ord[t]].f1C != 1) break; turn = (t + 1) % 4; }` (while (cond) 45%) |
| 0x28AF20 | 0xB0 | MATCH | 2 | `T28A_GAME->pl[j].key[i]` each time (a pointer local 39%) |

The family 0x28A960 / 0x28AAB0 / 0x28AC00 is not a stamp: bits 4 / 5 / 6 of the turn
block's flags, rank tests `!= 0` / `!= 3` / none, and three different money tests.

## Parked

| func | best | class | file |
|---|---|---|---|
| 0x288DB0 | 99.0% | scheduling: the `lui` of the board size before the price's `sh` | staging/nonmatching/tu_00288D20/func_00288DB0.c |
| 0x288F40 | 99.0% | the same (twin) | staging/nonmatching/tu_00288D20/func_00288F40.c |
| 0x28A820 | 93.6% | registers: ord[1] / the player's money in a1 / a0 swapped | staging/nonmatching/tu_00289F90/func_0028A820.c |
| 0x28A960 | 94.0% | scheduling: ord[1] loaded later (same expression as 0x28A820) | staging/nonmatching/tu_00289F90/func_0028A960.c |
| 0x28ADB0 | 93.8% | the second loop's base: the original builds it again, ours keeps the first loop's (best form walks a pointer, 77.1% in index form) | staging/nonmatching/tu_00289F90/func_0028ADB0.c |

The headers of the parked files list what was tried and the leads.

## New idioms

1. **Guide section 6 (B) in three more shapes** (an index with a signedness conversion is
   not strength-reduced): `path[(u32)i]` in an 8x-unrolled init loop (0x288B80: each copy
   computes `base + (i + k)`), `path[(u32)(depth + r)]` in a recursive loop (0x288A70: no
   hoisted `base + depth`), and an inline whose parameter is u32 (`t28a_home(u32 k)`,
   0x28A060: k * 0x30 computed in each arm of the board-size select, two base copies).
   The same inline with u32 breaks tu_00289490's func_00289E20 (43.9%), so the
   parameter type is per call site's need, not a house style.
2. **A chain whose branches join at a `b` to the epilogue before the else arm**: the arm
   ends with `return;` - `if (t) { if .. else if .. else ..; return; } switch (..) {..}`
   (0x28A5F0; the if / else form threads each branch straight to the epilogue, 94.4%).
3. **A materialized `t = (k < 4)` with the 0 in the delay slot** (`slti at; beqz at, L; daddu
   v1, zero; addiu v1, 1; L: beqz v1`): `int t = 0; if (k < 4) t = 1; if (t)` (an enum
   if / else gives the branches in the other order).
4. **The load order of a compare chain's operands**: `else if (D_004E2DF4 > D_004E2E3C)`
   loads E3C first (and `<=` for the next test); written `E3C < DF4` it loads DF4 first.
5. **A struct for the turn block must be over 8 bytes** (0x16 here) or MWCC addresses it
   through gp (`lbu 0x5($gp)`), and an incomplete-array view of one byte of it
   (`D_005C127F[]`) is hoisted out of a loop where the original reloads it each time
   (0x2889A0).
6. **A value read before a call**: `v = price; price = v + f(sq);` loads `lh s4` before the
   `jal` (as the original); `price += f(sq)` and `price = price + f(sq)` load after it.

## Unit boundary

Report only (`NEEDS FABLE: yes - boundary`). The evidence does not decide; the staging files
follow the file map's rows.

- **tu_00289490 and tu_00289F90: one file?** For: tu_00289F90 calls func_00289970 four
  times, both use the same blocks (D_005BE140, the turn block, D_0038C9F0) and the same
  inlines (board count, cell, home square, LCG). Against (weak): the home-square inline
  needs an `int` index in tu_00289490 (func_00289E20 43.9% with u32) and a `u32` one in
  tu_00289F90 (func_0028A060 57.6% with int) - one file would need two such inlines. Both
  orders compile; no data links them (tu_00289490 has no data of its own).
- **The four small rows (0x2889A0-0x289490): tu_0027C110.c's tail or this group's front?**
  Calls between rows: only 0x288DB0 -> func_00288C90 (tu_00288B80) and 0x288A70 /
  0x288B30 -> func_002889A0 (same row). tu_0027C110.c calls func_00288B30, func_00288B80,
  func_00288DB0, func_00288F40, func_002890D0 (asm callers), func_00289270, func_002892D0,
  func_00289350; so do tu_00329680.c / tu_0033BE60.c. None of them has data of its own;
  tu_0027C110.c's own .bss (0x5BE120-0x5BE13F) and flag bytes 0x5C1284-86 are not used by
  them (batch 140). Nothing ties them to tu_0027C110.c more than to tu_00289490.
- **tu_0028AFD0 (0x28AFD0 0x1240, 0x28C210 0xA50)**: calls only func_001036C0,
  func_001A63F0, func_00118BC0 - nothing of these rows, and none of these rows calls it;
  it owns the .bss block 0x5BE144-0x5C1294 and is the likely owner of D_0038C9F0 (the
  square tables start right after tu_00289F90's jump tables, at 0x38C9F0; the file map's
  .rodata row 0x38C9A0-0x38C9FE gives tu_00289F90 14 bytes of it, the next row 0x38C9FE
  is labelled PartsSugo6.c, whose units.csv range is 0x38D290-0x38D2C8). Callers:
  func_0028AFD0 <- tu_00327170 (func_00329290); func_0028C210 <- StateBattle.c
  (func_001DA950), tu_0027C110 (func_00286110, func_00287680), tu_00327170 (func_00329370).
  A separate unit as far as can be seen.

## Promotion list

Rows for `config/units.csv`, in this order right after `tu_0027C110` (before
`PartsSugo6`); every one has no .data / .bss of its own:

```
tu_002889A0,c,0x2889A0-0x288B80,,,
tu_00288B80,c,0x288B80-0x288D20,,,
tu_00288D20,c,0x288D20-0x2890D0,,,
tu_002890D0,c,0x2890D0-0x289490,,,
tu_00289490,c,0x289490-0x289F90,,,
tu_00289F90,c,0x289F90-0x28AFD0,0x38C9A0-0x38C9F0,,
```

- **Data**: only tu_00289F90 emits data: jtbl_0038C9A0 (func_0028A490, 10 cases) and
  jtbl_0038C9D0 (func_0028A5F0, 6 cases), `tools/rodata_range.py --staging` =
  0x38C9A0-0x38C9F0; D_0038C9F0 stays an extern (types.h). The other five: no .rodata
  (the floats 0.4f / 0.2f are lui / ori).
- **Parked functions** stay asm at promotion (the placeholders name their files):
  tu_00288D20's 0x288DB0 / 0x288F40, tu_00289F90's 0x28A820 / 0x28A960 / 0x28ADB0.
- **Linkage**: func_00289E20 is `static` in the staging file (only func_00289490 calls it).
  Static candidates left global: func_002889A0 (only func_00288A70), func_00288A70 (itself
  and func_00288B30), func_00288D20 (only func_00288F40).
- **Type conflicts**: func_002890D0 returns int (1 = the side piece was taken); tu_00329680.c
  and tu_0033BE60.c declare it `void func_002890D0(int sq, int j, int a)` ("puts player j on
  square sq" - it takes player j's side piece standing on sq). func_0028AD50 is `u32` in
  sugoroku.h; tu_00289F90's callers cast it `(int)` for the signed `/ 2`. func_0028A5F0's
  first parameter is unused (tu_00337D30, asm, passes two).
- **Header moves** (all declared locally today): func_00288B30, func_00288B80,
  func_00288C90, func_002890D0, func_00289270, func_00289350, func_00289700, func_00289BE0,
  func_00289C90, func_00289D50, func_0028A1F0, func_0028A3D0, func_0028ADB0, func_0028AE70
  (tu_0027C110.c, tu_00329680.c, tu_0033BE60.c) - sugoroku.h candidates.
  func_0028A490 is declared in StateBattle.c, func_0028A7F0 / func_0028AF20 / func_00289630
  are called only from asm (PartsSugo6.c's asm functions, tu_00337D30).
- **Types**: every file has its own views of the game block (T288 / T28B / T28D / T289D /
  T289 / T28A), as tu_0027C110.c, tu_00329680.c and tu_0033BE60.c do; one shared set in
  sugoroku.h would need the u32 / int index of each home inline kept per call site.

## What remains

Nothing of the item; the 5 parked functions above. tu_0028AFD0 (2 big functions) was not
started.

## For the next review

- The boundary questions above (one file or six; tu_0028AFD0 separate; D_0038C9F0's owner).
- Idiom 1 ((B) with u32 inline parameters and index casts) may help other parked loops
  whose original recomputes `i * stride` (it fixed 0x28A060 at once, after 6 runs).
- The two 99.0% twins (lui after the sh) and the a0 / a1 swap of 0x28A820 / 0x28A960 look
  like scheduler questions, not C shape.

## Commands

```
tools/dk.sh python3 tools/mwcc_try.py staging/tu_00289F90.c --data
tools/dk.sh python3 tools/mwcc_try.py staging/tu_00288D20.c --variants staging/nonmatching/tu_00288D20/func_00288DB0.c
tools/dk.sh python3 tools/pragma_variants.py V.c NAME --set all -o P.c   (then --variants P.c --timeout 60)
tools/dk.sh python3 tools/rodata_range.py --staging staging/tu_00289F90.c
```
