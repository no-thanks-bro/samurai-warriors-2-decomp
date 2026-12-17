# Batch 230 - tu_00277F50 + tu_00278980, tu_00352ED0 and the rows before it (staging, harness only)

## Summary

- Four new staging files, all written from scratch, none in `config/units.csv` yet:
  - `staging/tu_00277F50.c`: the rows tu_00277F50 (0x277F50-0x278980, 13 functions) and
    tu_00278980 (0x278980-0x278E50, 3 functions) as one file - **16 / 16 MATCH**.
  - `staging/tu_00352ED0.c`: the row 0x352ED0-0x353EC0 - **11 / 11 MATCH**.
  - `staging/tu_003524F0.c`: the rows tu_003524F0 (0x3524F0-0x352660, 5 functions) and
    tu_00352660 (0x352660-0x352680, 1 function) as one file - **6 / 6 MATCH**, its two
    `.rodata` tables defined in C (data OK).
  - `staging/tu_00352680.c`: the row 0x352680-0x352ED0 - **6 / 6 MATCH** (func_00352740 is
    0x410, the rest under 0x400).
- **39 of 39 functions MATCH in the harness, nothing parked** (no pragma_variants run was
  needed). The queue asked for about 30 small functions; the last file (6 functions) went
  over that because each piece matched within a few runs.
- `tools/loop_guards.py --unit` first: tu_00277F50 0, tu_00278980 0, tu_00352ED0 2 (both in
  func_00353CC0: the enum counter `T352Half`), tu_003524F0 0, tu_00352680 0.
- Final check against the live `include/` (no `-I` scratch copy):
  `tools/dk.sh python3 tools/mwcc_try.py staging/<file>.c --data` = 16/16, 11/11, 6/6, 6/6,
  data OK in each (the scratch copy of `include/` was identical).
- What they are: tu_00277F50 = helpers on a character's battle entry (musou gauge, "troops
  low", voice / action ids, the per-frame pass over the 143 characters) and the battle
  entries' command scripts (set / step / condition commands). tu_00352ED0 = the stage
  objects of the two special stage modes (D_004E2DC8[0] 2 and 4): halves, grid cells,
  random id deals, the hit report. tu_003524F0 = the save block D_005F4200 (layout with one
  of two writer tables, sub-block start, drop). tu_00352680 = a pool of eight screen effects
  flying along a cubic Bezier curve from a character to the player's gauge.

## Per function

Runs count compile runs of that function (the first whole-file compile included; a rerun
of the same variants file only to print a diff is not counted). For the first 14 functions
of tu_00277F50 the counts are approximate (13 of its 16 matched by the second run).

| function | size | result | runs | what decided it |
|---|---|---|---|---|
| func_00277F50 | 0x20 | MATCH | 1-2 | `return func_00277FD0(o) > 0;` |
| func_00277F70 | 0x60 | MATCH | 1-2 | the life block's address taken before the player test |
| func_00277FD0 | 0x90 | MATCH | 2 | the divisor an `int` local (an `s16` one is re-extended) |
| func_00278060 | 0x60 | MATCH | 1-2 | the `s16` gauge read into a local before the call |
| func_002780C0 / func_002780E0 | 0x20 | MATCH | 1 | table reads |
| func_00278100 | 0x90 | MATCH | 2 | `e->fB0 > 1` (compare in `$at`), then `low = l->f2 < MIN(l->f0 / 4, 50)` through the enum boolean `T277Bool` (materialised `slt; beqz`) |
| func_00278190 | 0x100 | MATCH | 2 | the call's result and the kind as `int` locals read first |
| func_00278290 | 0x80 | MATCH | 2 | the bit read once into an `int` local |
| func_00278310 | 0x50 | MATCH | 1-2 | plain |
| func_00278360 | 0x250 | MATCH | 2-3 | `else if (k != NULL) {...} else return 1;` |
| func_002785B0 | 0x1A0 | MATCH | 3 | the entry pointer before the action; `for (i = 0, c = D_00484350; ...)` (i first) |
| func_00278750 | 0x230 | MATCH | 1-2 | 39-case switch -> jump table from C (data OK) |
| func_00278980 | 0xB0 | MATCH, static | 2 | static: its caller keeps e in a0 across the call; the NULL test through `T277Bool` |
| func_00278A30 | 0x180 | MATCH | 4 | 0x80005: `r = func_00278980(...); if (r == 0) { ...; return dot < 0.0f; } return r;` |
| func_00278BB0 | 0x2A0 | MATCH | 5 | `switch (e->f70) { case 0x1E: case 0x1F: return 0; }` (an `||` gives a range test); that block and the 0x80005 call as if / else-if before one `return 1`; `int id = c->m.f30->f00; if (e->f74 == id)` (operand registers) |
| func_00352ED0 | 0x80 | MATCH, static | 3 | one result variable over an if / else-if chain of `20000.0f > p->x` tests (separate returns materialise the last test with `xori`) |
| func_00352F50 | 0xE0 | MATCH, static | 2 | `x > 53000.0f + b` for `c.le.s x, b; bc1t` |
| func_00353030 / func_003530B0 | 0x80 | MATCH, static | 1 | `(u32)(100.0f + z - 52000.0f) / 2000` |
| func_00353130 | 0x240 | MATCH | 2 | `T352Bool f = !(x & 7); if (f) n++;` (`sltu; xori; beqz`); 0x60..0x62 as an `||` chain (range test); mode 4 a 3-case switch (compare chain ending in `beq`) |
| func_00353370 | 0x1B0 | MATCH, static | 5 | the table through the macro `T352_T6(k)` at each use (a pointer local swaps n / t); `int j = ++c[r];` first; `u32 i;` declared before `Obj70 *o;` |
| func_00353520 | 0x70 | MATCH, static | 4 | `l[i]` index loop and the macro `T352_T3(k)` (a pointer local changes the k * 3 order) |
| func_00353590 | 0x240 | MATCH, static | 2 | index loops `l[i]`, the third loop with its own counter |
| func_003537D0 | 0x1C0 | MATCH, static | 8 | the 0x48-byte permutation table copied through a cast (`*(T352Perm *)D_0036FF90` with `extern int D_0036FF90[]`) = the original's 9 x `lw/lw/sw/sw` loop; one `int i` against `6u` for both loops (the second stays rolled); `ic != 0`; table through the macro |
| func_00353990 | 0x330 | MATCH, static | 2 | batch 68's union template copies; `100.0f > vu0Distance2(...)` |
| func_00353CC0 | 0x200 | MATCH | 2 | enum counter for the two `h < 2` loops; a second pointer for the last loop; `int j = cnt[r]++;` |
| func_003524F0 | 0x90 | MATCH | 2 | the writer read into a local before the offset store (its `lw` ahead of the `beqz`) |
| func_00352580 / 0x3525B0 / 0x3525E0 / 0x352620 / 0x352660 | 0x20-0x40 | MATCH | 1 | plain; the save block a struct (`off[k]` folds to the `D_005F4204` label) |
| func_00352680 | 0x80 | MATCH, static | 2 | the search indexes the pool by the global itself (`D_00614230[D_0039C844].f00`), no pointer |
| func_00352700 | 0x40 | MATCH, static | 3 | `D_0039C844 >= e->f1E` (value compare in v1; `<=` gives `sltu at`) |
| func_00352740 | 0x410 | MATCH, static | 3 | vu0CopyVector for the control points, vu0CopyMatrix(&m2, &m) before vu0ApplyMatrix; locals declared v, w, m, m2 (stack layout) |
| func_00352B50 / func_00352E70 | 0x60 | MATCH | 3 | index loops over the pool |
| func_00352BB0 | 0x2C0 | MATCH | 6 | the two tests as nested if-blocks (early returns change the epilogue's `lwc1` / `lq` interleave); locals at the top in the order j, base, id, pos, m1, i; `for (i = 0, m1 = D_004C4470; ...)` for the original's LICM'd matrix address in s3 |

## New idioms (for the guide)

1. *A struct copy that the original does as a `lw/lw/sw/sw` loop* (8 bytes a turn, count in a3,
   `bgtz`): copy through a cast of an `extern int D[]` - `T pm = *(T *)D;`. The same copy
   from an extern of the struct type uses `lq/sq` (the global is 16-aligned) and unrolls
   (func_003537D0, 0x48 bytes, 9 turns).
2. *A table view macro at each use instead of a pointer local*: `#define T6(k) ((Row6
   *)D_006145B0[k])` used in every access gave the original's registers / `k * 3` order where
   `Row6 *t = ...` did not (func_00353370, 0x353520, 0x3537D0).
3. *A counter post / pre increment used as an index*: `int j = ++c[r]; T6(k)[r][j] = o;` and
   `int j = cnt[r]++; lst[r][j] = o;` compute the counter's address before the row's
   (`t[r][++c[r]]` computes the row first).
4. *The original keeps a constant address in a saved register over a loop (LICM) and the
   compile does not*: a pointer local set in the for-init, `for (i = 0, m1 = D_004C4470; ...)`
   (`m1 = ...;` before the loop puts the `lui / addiu` together; for-init `m1, i` order 97.1%,
   `i, m1` MATCH) - func_00352BB0.
5. *Registers of locals that reuse the registers of earlier ones* (a second phase of the
   function): declare all of them at the top and permute (func_00352BB0: 24 orders, one
   matched the s2..s5 reuse; block-scope `id` / `pos` gave the reverse order).
6. *Stack layout*: locals declared later get the lower addresses (func_00352740: v, w, m, m2
   -> m2 at sp+0xB0, m 0xF0, w 0x130, v 0x140).
7. *Float stripes with one result variable*: `if (20000.0f > x) r = 0; else if (40000.0f > x)
   r = 1; ... return r;` - separate returns turn the last test into `xori` (func_00352ED0).
8. *`!(x & 7)` stored in an enum boolean* gives `sltu v, zero, x; xori v, 1; beqz v`
   (func_00353130).
9. *A u16 local tested `!= 0`* gives the `andi 0xFFFF` before the `bnez` that `if (ic)` drops.
10. *Two values compared, the one loaded first is the local*: `int id = c->m.f30->f00; if
    (e->f74 == id)` for `lw v1, 0x210(s0); lw v0, 0x74(s2); bne v0, v1` (func_00278BB0).
11. *`x == 0x1E || x == 0x1F` that must stay two `beq`*: `switch (x) { case 0x1E: case 0x1F:
    return 0; }` (func_00278BB0); `return dot < 0.0f;` inside `if (r == 0)` gives the
    original's `bnez v0` straight to the end (func_00278A30).

## Promotion lists

### staging/tu_00277F50.c (16 functions)

- All 16 MATCH; static: func_00278980 (needed: func_00278A30's match depends on it).
  func_00278A30 has one caller (func_00278BB0) but is kept global (static not tried).
- `config/units.csv`: `tu_00277F50,c,0x277F50-0x278E50,0x38C0B0-0x38C150,,,` (text over both
  rows; `.rodata` from C = the jump table of func_00278750 0x38C0B0-0x38C14C plus padding,
  `tools/rodata_range.py --staging` gives 0x38C0B0-0x38C150).
- Stays extern: the 39 command scripts 0x38BCF8-0x38C0B0 (u32 words, used only by
  func_00278750), `.data` 0x36C7E0-0x36C820 (D_0036C7E0 / D_0036C7F0 / D_0036C800).
- `config/file_map.csv`: tu_00278980's `.text` row joins tu_00277F50.
- Prototypes: `int func_00277F70(Chara *o)` is in `include/types.h` (same). The callers in C
  (`src/ItemModel.c`, `src/tu_00151020.c`, `src/tu_0016B1C0.c`, `src/tu_00258A10.c`,
  `src/tu_0020ABD0.c`, `src/tu_002413E0.c`, `src/tu_002F5C40.c`) keep their own declarations;
  check them against the file's prototype list at promotion.

### staging/tu_00352ED0.c (11 functions)

- All 11 MATCH; static: all but func_00353130 (tu_0024EDC0's func_00250520) and func_00353CC0
  (Stage.c's func_001943A0).
- `config/units.csv`: `tu_00352ED0,c,0x352ED0-0x353EC0,0x39B5A0-0x39B5C0,,,` (`.rodata` from
  C = the jump table of func_00353130 0x39B5A0-0x39B5B8 plus padding).
- Stays extern: `.rodata` D_0039B568 / D_0039B570 / D_0039B598 (0x39B568-0x39B5A0), `.data`
  0x36FF90-0x370000 (D_0036FF90 / D_0036FFE0 / D_0036FFF0), `.sbss` D_0039C848..84C, `.bss`
  D_006145B0. All used only by this file (`tools/refs.py`).

### staging/tu_003524F0.c (6 functions)

- All 6 MATCH, all global (func_003524F0 has callers only here; static untested).
- `config/units.csv`: `tu_003524F0,c,0x3524F0-0x352680,0x39A270-0x39A2D0,,,` (text over both
  rows; `.rodata` from C = the writer tables D_0039A270 / D_0039A2A0, data OK).
- Prototype conflict (known, not settled here): `src/Stage.c` declares `int
  func_003525B0(int);`, `src/Field.c` / `src/ItemModel.c` / `src/ObjAction.c` /
  `src/SceneTitle.c` `u8 *`; the file defines `u8 *func_003525B0(int k)`. Also: the table
  entry func_00193CD0 is `void func_00193CD0(void)` in `src/Stage.c` but is a pass-through
  writer `u8 *(u8 *)` (it returns func_00197690's result); the file declares it as a writer.
- `D_005F4200` is a struct here (`T3524Save`, 0x20028 bytes); elsewhere `int[]`
  (`src/SceneTitle.c`, `src/StateConfig.c`) and `u8[]` (`src/saveload.c`).

### staging/tu_00352680.c (6 functions)

- All 6 MATCH; static: func_00352680, func_00352700, func_00352740 (one caller each, here).
- `config/units.csv`: `tu_00352680,c,0x352680-0x352ED0,,,,` (no `.rodata`: the float
  constants are `lui` immediates).
- Stays extern: `.data` D_0036FD40..D_0036FEF0, `.sdata` D_0039C320 / D_0039C328, `.sbss`
  D_0039C844, `.bss` D_00614230; other units' D_005BE100 / D_005BE0E0 / D_004C4230 /
  D_004C4470 (no declaration in `include/`; the file declares them).

## Unit boundary: tu_00277F50

- **The two rows tu_00277F50 and tu_00278980 are one file** (NEEDS FABLE: boundary).
  func_00278750 (first row) sets a battle entry's command script from the row's `.rodata`
  scripts and runs it at once through func_00278BB0 (second row); func_00278BB0 calls
  func_00278A30, which calls func_00278980 (callers only inside the two rows); the second row
  has no data of its own; all 16 functions work on the battle entries (D_004E5BE0.e[]).
- Start 0x277F50 and end 0x278E50 stand (`src/tu_00278E50.c` begins at the end).

## Unit boundary: tu_00352ED0

- The row stands as in the file map (0x352ED0-0x353EC0). Its data (`.data` 0x36FF90-0x370000,
  `.rodata` 0x39B568-0x39B5C0, `.sbss` 0x39C848, `.bss` 0x6145B0) is used only by its
  functions; no call to or from tu_00352680 before it; tu_00353EC0 after it (func_00353EC0,
  battle entries, called from tu_0020ABD0) has its own data from 0x370000 / jtbl_0039B5C0.

## Unit boundary: tu_003524F0 / tu_00352660 / tu_00352680

- **tu_003524F0 and tu_00352660 are one file** (NEEDS FABLE: boundary): func_00352660 clears
  the state word and flag byte that func_003525E0 / func_00352620 set (D_005F4200.f0,
  D_005C19D0[0]); all six work on the save block.
- tu_00352680 is a unit of its own (the effect pool): no calls or data shared with the save
  block functions or with tu_00352ED0.
- File-map rows to correct at promotion:
  - `.bss`: the save block is 0x5F4200-0x614228 (padded to 0x614230); its first word
    0x5F4200-0x5F4204 sits in tu_0034D1E0's row 0x5F3EB0-0x5F4204 (the row split at the
    `D_005F4204` label that `off[k]` produces). tu_0034D1E0's row should end at 0x5F4200.
  - `.data` of tu_00352680 is 0x36FD40-0x36FF30: D_0036FF30 (0x36FF30-0x36FF90) is used only
    by `src/Field.c` (func_0018E5C0) and `src/MiniMap.c` (func_0021BF60); its owner is open.

## What remains

- Nothing of item 230 is left: all three parts done (the third part covers both files).

## For the next review

- NEEDS FABLE: boundary - merge tu_00278980 into tu_00277F50 and tu_00352660 into
  tu_003524F0 (file map and units.csv rows above); the `.bss` / `.data` row corrections in
  the last boundary section.
- The four files are ready for a real-build promotion (one unit each, rows above); the
  func_003525B0 / func_00193CD0 prototype conflicts need a decision then.
- Idioms 1-11 above for the guide (1, 2, 4, 5, 6 look new).
