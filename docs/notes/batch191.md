# Batch 191 (real build): promote tu_00329680, tu_001B5390 and tu_001A9210, then large functions

## Summary

- **Step 1: tu_00329680 promoted** from batch 190's staging file (+16 functions, 0x2390 bytes).
  - File map first, alone (main session's decision): `.rodata` rows tu_00327170
    0x398E70-0x398EA0 and tu_00329680 0x398EA0-0x398FD0 (the string "%s" at 0x398EA0 goes
    with func_00329C00) - configure + ninja: sha1 OK, 50.661% unchanged.
  - `config/units.csv` row `tu_00329680,c,0x329680-0x332310,0x398EA0-0x398FD0,,` between
    SceneMugenSel and tu_00332E20; `tools/rodata_range.py --staging` gave the same range (every
    item `ok`: the C literal, the C jump table of func_00331D60 and the jump tables of the asm
    func_0032B650 / 0x32C910 / 0x32D360 / 0x32F1C0). `tools/promote.py`, `--data` 16/16 with
    both data items OK, ninja sha1 OK at the first build: **51.072% (3328 functions, 111 C
    units)**.
  - The five parked files moved to `nonmatching/tu_00329680/` (Re-run lines point at `src/`),
    `tools/check_parked.sh`: all five at their header scores.
  - Linkage: `tools/static_scan.py tu_00329680` listed all 16 C functions; all made static with
    `tools/make_static.py` - 16/16 still match, the parked scores unchanged.
  - No header moves (batch 190's prototypes of other units' functions conflict with nothing).
  - Guide §6: "tu_00329680 promoted" (batch 190's idioms).
- Also done in the file map before step 2 (alone, sha1 OK, 50.661% unchanged): the `.bss` rows
  cmnparts.c 0x4E2FE0-0x4E3090, tu_001B5390 0x4E3090-0x4E5BE0 and a new row
  `unknown_004E5BE0` 0x4E5BE0-0x4FC4B4 (owner open, probably tu_001BF8E0).
- **Step 2: tu_001B5390 and tu_001A9210 promoted** from batch 192's staging files (+35
  functions: 31 + 4).
  - The main session's decisions: both are units of their own with the file map's text rows;
    the `.bss` rows changed alone first (above).
  - `config/units.csv`: `tu_001A9210,c,0x1A9210-0x1AABA0,,,` between tu_001A1EB0 and
    tu_001AABA0, `tu_001B5390,c,0x1B5390-0x1BF8E0,,,` between Bullet and ModelManager - no
    `.rodata` column for either (`tools/rodata_range.py --staging`: "its C functions use no
    .rodata"; tu_001B5390's four jump tables belong to the asm func_001BBBA0, tu_001A9210's
    colour table D_00377D10 stays an extern).
  - `tools/promote.py` for both, `--data` 31/31 and 4/4, ninja sha1 OK at the first build:
    **51.623% (3363 functions, 113 C units)**. The two parked files moved to
    `nonmatching/tu_001B5390/` (93.3% / 91.0%, unchanged).
  - `tools/static_scan.py tu_001B5390 tu_001A9210`: no candidates (the 14 static ones of the
    staging file are static already; every other function has a caller in another unit).
  - Shared declarations (the queue: shared first, kept only if nothing gets worse):
    - types.h `func_001BF590` `void` -> **`int`** (the definition returns 1 = not busy).
    - types.h `extern u8 D_004E3090[]` -> **`struct T1B5Work; extern struct T1B5Work
      D_004E3090;`** (incomplete struct; tu_001B5390.c completes it as `typedef struct T1B5Work
      {...} T1B5Work;`), `E3090(i)` casts `&D_004E3090`. The other units use the block only
      through E3090 (StateConfig.c, StatePreBattle.c, StateShop.c, saveload.c, tu_001E2F60.c,
      tu_0023C8C0.c).
    - tu_001B5390.c's two renames around `#include "types.h"` are gone.
    - `tools/harness_all.py`: 113 units, 0 bad; `tools/check_parked.sh`: 183 OK, every score
      equal to its header (im_manager func_00223EB0 prints no header score - its comment writes
      "90.4 %" with a space; 90.4% as before); ninja sha1 OK, the same progress number.
  - Not done (optional in batch 192's notes): an `include/tu_001A9210.h`. Only one C caller in
    another unit uses a tu_001A9210 function (tu_001B5390's func_001A9A20 with `T1B5Pk2 *`,
    the definition takes `u64 *`) - separate files, no conflict; the parked saveload
    func_003205E0 declares func_001A9920 itself. func_001AEAF0 (`void *o` here, `CpObj *` in
    cmnparts.h) and D_00361E70 (u64 [] here, CpFont in cmnparts.c) are local declarations in
    files that do not include each other - no conflict.
  - Guide §6: "tu_001B5390 ... and tu_001A9210 ... promoted" (batch 192's idioms); the headers
    table's types.h row.
- **Step 3: the dispatcher lead of batch 190 (idiom 4), 2 runs**: `grep` of the parked headers
  for a `b` that fills its delay slot from the target found three: tu_00197AB0 func_00197C10
  (97.5%, the loop exit `b; ld ra`), StgAmbient func_002210F0 (96.2%, `b join+4; sll`) and
  tu_00346AD0 func_00346ED0 (loop-entry `b`s, a different shape - not tried). One run each:
  - func_00197C10 (6 forms): case 1 as `r = f(); break;` (94.9%), the loop hit as `goto done`
    to a label before `return r` (97.5%), an if chain (84.8%), the hit returning r with case 1
    as break (83.8%), `goto` + case-1 break (94.9%), `if ((r = f()) != 0) break;` (97.5%).
  - func_002210F0 (6 forms): the amb_map inline with `goto out` / a result local in a switch /
    a return per arm, a result pointer `r = D_0058EF30[0]; ... return r;`, the map written in
    the function with `goto set` to the shared return, a switch on the camera (83-87%: these
    lose the original's `bne; nop; b` shape, 51 instructions instead of 53).
  - Result: the form does not carry over to these two; both stay parked as they were. The
    dispatcher form looks specific to a switch whose cases all end in a call result.

## Step 4: the large functions

| function | size | runs | result |
|---|---|---|---|
| func_0032B210 | 0x440 | 12 (incl. the pragma sweep) | parked 97.0% (the order of two loads) |
| func_0032ED80 | 0x440 | - (twin) | parked 97.0%, the same source with four constants |
| func_0032F7F0 | 0x470 | 3 | **MATCH** (static) |
| func_00330620 | 0x4B0 | 11 (incl. the pragma sweep) | parked 96.7% (one load above two stores) |

- **func_0032B210** (event 8: the next square's price +20%, the camera moves there) and its
  twin **func_0032ED80** (event 20: -20%): no twin in `src/`. New in the unit's types:
  T329Cell.kind / link[3] (0x6 / 0x7) and the square record `T329Sq` at 0x2F08 (price,
  owner, flags SgBits f4) in T329Game; prototype `void func_00288B80(void)` (tu_0033BE60.c's).
  What made 81% -> 97%: **the two cell reads as two inlines with an `int` and a `u32` index**
  (tu_0027C110's trick of batch 147 / guide "an `int` inline and a `u8` inline make the
  caller compute the record address twice") - the original computes the cell address twice
  for x and z while it reads the index once; the price read through `sq[(u32)k]` and stored
  through `sq[k]` (address computed twice); `kind < 3U` (sltiu).
  Left (8 bad): after the loop the original loads k (a0) and then the size (a1); ours either
  loads them in that order with the registers swapped (k defined first) or with the right
  registers and the size first (size defined first; k then lands in the `bne` delay slot).
  Tried: block locals in both declaration and assignment orders, reuse of n / i / sq for k,
  volatile reads of either, the size through the label D_005C127F, the size as a local inside
  the cell inline, a function-level size local shared with the loop, the pragma sweep.
- **The same residual now blocks the three parked event 24-26 siblings** (0x32FC60 /
  0x32FFA0 / 0x3302E0, 96.7%): with the int / u32 inlines and the index read once their
  "one extra load" is gone and the registers are right (94.7%), and the only miss is the
  same load order (headers updated, best versions unchanged). Five functions of the unit
  wait for one answer - a study candidate ("value defined first but loaded second").
- **func_0032F7F0** (event 23: player j pays a tenth of his money to the first player from the
  last place up who is still in the money events; messages 62 / 63 / 83) - MATCH in 3 runs
  (81.6% -> 97.5% -> 100%). What it took: the arrays declared `buf, out, name, ord` (the
  original's stack order 0x1A0 / 0xA0 / 0x60 / 0x50 is the reverse); j's money read into a
  local before the print call (`m = pl[j].money; func_00120820(out, buf, m / 10, ...)`, s0 kept
  across the calls); and the ranking slot read first with the pointer kept (`int t; t = ord[k];
  m = pl[j].money; t = pl[t].kind;` - `ord[k]` inside the call argument loads it after the
  money: 97.5%); `m + m / -10` for j's new money (`m - m / 10`: `mult 0x66666667; subu`, 93.6%).
  New prototype `char *func_0019D0B0(void *buf, int n)` (SceneTitle.c's declaration).
- **func_00330620** (event 22: player j goes back to his home square; the camera follows) -
  parked at 96.7%. The three home lookups of j (the T27Home table of tu_0027C110.c, copied as
  T329Home / T329_HT) need three inlines with three index types: `u32` for the first, `int`
  for the second (shares &pl[j] with the stores before it), an **enum** for the third - two
  lookups of one type share the address (77-89%), `long` adds `dsll32 / dsra32`. Left: the
  board size load of the second lookup is scheduled above the stores `last = 0x50; sq = h;`
  (the original keeps it after them, with a nop in the `bne` slot). Tried: stores through
  SG_GAME / a byte pointer / a pointer local / a `T329Game *g` local, the size through a
  `T329Turn *` local or a volatile read, the pragma sweep. New in the unit: T329Home /
  T329_HT, `extern u8 D_005BE12E[]`, `u8 func_00280D60(int sq, int j)` (tu_0027C110.c's).
