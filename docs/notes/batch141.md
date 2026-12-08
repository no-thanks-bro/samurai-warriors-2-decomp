# Batch 141 — cheap leads, tu_001E2F60's leads and group B (real build)

## Summary

10 functions matched in the real build: tu_0023C8C0 0x23F3F0, tu_001E2F60 0x1E8020,
0x1E8290, 0x1E7D00, 0x1E6640, 0x1E6A60 (it only needed 0x1E6640 in C), 0x1E67B0, 0x1E3C20,
0x1E6080, 0x1E4920. tu_001E2F60 is 59 of 73 functions in C now,
tu_0023C8C0 18 of 23. Two parked functions improved (0x14DBB0 78.6% -> 81.2%), 0x23FD00
stays at 99.0%, and two new ones are parked (0x1E3290 94.7%, 0x1E7040 84.7%). Three parked
files are gone (0x1E8020, 0x1E6640, 0x1E6A60). Every parked function got its
`tools/pragma_variants.py` run; none was helped by a pragma.

- **Step 1 (a), tu_00147B30 0x14DBB0:** the b1 lead fixes the sign extension (the bones
  choice read twice: 78.6% -> 81.2%, 112 of 112 instructions) but not the rest (registers
  w / cnt / type / j and `sltu t3` for the upper bound) - still parked. 0x147B90 was not
  tried (the queue's condition: only if 0x14DBB0 matches).
- **Step 1 (b), tu_0023C8C0 0x23FD00:** the declarations moved (see "Header moves"); no unit
  or parked score moved, so the move stays. The function itself stays at 99.0% after 2 runs
  and the pragma sweep - parked, now a bare `--variants` file against the unit.
- **Step 1 (c), tu_0023C8C0 0x23F3F0 (0x520): MATCH** (3 runs).
- **Step 2 (a), tu_001E2F60 0x1E6640: MATCH** with 0x1E6A60 (batch 133's single early return
  fixed the branch shape; the k / n register pair needed the 0x1E8020 rule below).
- **Step 2 (b), tu_001E2F60 0x1E8020 (0x270): MATCH** (1 run): the loop's guard and end test
  are two spellings (an explicit guard + do-while). The same loop matched 0x1E8290 and
  0x1E7D00 at once.
- **Step 2 (c), group B:** 0x1E67B0, 0x1E8290, 0x1E3C20, 0x1E6080, 0x1E7D00, 0x1E4920 MATCH;
  0x1E3290 and 0x1E7040 parked.

## Per function

| address | size | runs | result | what made it match / where it stands |
|---|---|---|---|---|
| 0x14DBB0 | 0x1C0 | 3 + sweep | parked 81.2% | the bones choice inline called twice gives the second `dsll32 24; dsra32 24` |
| 0x23FD00 | 0x4F0 | 2 + sweep | parked 99.0% | unchanged: the marks loop preheader's `lui` / `addiu 1` order |
| 0x23F3F0 | 0x520 | 3 | MATCH | template; the page-open / close stores in StateShop's order `594 = 596; 598 = x; 59C = y` (a 36-version permutation run found it), `u8 cnt[2]` (index 1 = sc_ctrl's count stored first), the tail as `else { if (AA7B == 1) ... else if (AA7B == 0) ... }` |
| 0x1E8020 | 0x270 | 1 | MATCH | `i = 0; if (i < e2_tblr(k)->n) do { ... i++; } while (i < E2_TBL(k)->n);` |
| 0x1E8290 | 0x2B0 | 1 | MATCH | 0x1E8020's loop (guard / end spellings); the draw call pair as plain if / else |
| 0x1E7D00 | 0x320 | 2 | MATCH | 0x1E8020's loop; the ModelInst branch through a `ModelInst *` local (`m->f164 = c`), the resource-5 block in its own scope with the model loaded before the test |
| 0x1E6640 | 0x170 | 8 + sweep | MATCH | flag / valid tests through the macro (`e2_flag2m`), the count through the e2_tbl inline, the rest macros (`e2_hasn`) - the same operand-order rule as 0x1E8020; **static** (its callers keep temporaries across the call) |
| 0x1E6A60 | 0x130 | 0 | MATCH | batch 130's parked form, now that 0x1E6640 is C above it |
| 0x1E67B0 | 0x2B0 | 2 | MATCH | needs 0x1E6640 static C above (45.9% with it asm: t3 / t4 live across the calls); the list index through a `u32` copy (`u32 xx = x;`) in each branch - the plain u16 gave r / x swapped; the 0xD0 records at 0x4C45F4 as one struct `E2Rd0` (offsets fold into %lo) |
| 0x1E3C20 | 0x2C0 | 1 | MATCH | every per-model array through E2_SET in the original's store order; the two E2Tbl entries `.p` before `.n` |
| 0x1E6080 | 0x310 | 6 | MATCH | the model pointer as `(MdlObj20 *)E2_SET->f04 + k` (pointer arithmetic re-masks the u16 index: `andi`; `f04 + k * 0x20` does not), the same form in the linked models' inline, and the link loop reusing `i` (a new counter swapped registers with the offset IV) |
| 0x1E3290 | 0x2F0 | 4 + sweep | parked 94.7% | VU0 helpers only; the model index in a `u16 k` block local (20 -> 10 bad); left: &t / i*16 swap a3 / a2 in the loop |
| 0x1E4920 | 0x2F0 | 4 | MATCH | the three vector copies are `vu0CopyVector` (`lq / sq $a2`, not a struct copy: that was a word copy); `t = 0.0f > s ? 0.0f : s` and `h.x = h.x > 255.0f ? 255.0f : h.x` (the result register holds the false value, the true branch moves - `<=` spellings were 28 bad); the time factor into `t` first, then `t * p->f24` as the argument (the one-expression product gave `mul f0, f1` swapped) |
| 0x1E7040 | 0x360 | 7 + sweep | parked 84.7% | key-stream evaluation into bones (tu_00147B30's func_00147D80 cubic) + a jump table (jtbl_0037AFA0); registers only: nb / i, the valid test's k / base, type / j, two FP registers of the cubic |

## Parked functions

- `nonmatching/tu_00147B30/func_0014DBB0.c` 81.2% (was 78.6%).
- `nonmatching/tu_0023C8C0/func_0023FD00.c` 99.0% (unchanged; now a bare variants file).
- `nonmatching/tu_001E2F60/func_001E3290.c` 94.7% (new).
- `nonmatching/tu_001E2F60/func_001E7040.c` 84.7% (new). A match needs the unit's rodata
  range 0x37AFA0-0x37AFC0 (the jump table; file_map.csv already gives it to tu_001E2F60) in
  `config/units.csv`.
- `nonmatching/tu_001E2F60/func_001E3580.c` repaired: it declared its own
  `func_0014FBE0(int, int)`, which clashed with the unit's new `(E2Mi *, int)` prototype; its
  record view's `f0` is `E2Mi **` now, same 84.4%.

## Header moves

- `include/types.h` (moved from StatePreBattle.c, decision of the queue item): `SpbF2`,
  `SpbF12`, `D_00399EA0`, `D_00399B00`, `D_00399710`, `D_00399DA0`, `func_0034BED0`,
  `func_0034BE10`, `func_0034BB30`; from StateShop.c: `D_004E18C2`, `D_005EC594` / `596` /
  `598` / `59C` (tu_0023C8C0.c 0x23F3F0 needs them). Same types everywhere; every unit
  (`tools/harness_all.py` 74 units, bad 0) and every parked score (119 files) unchanged.
- `include/tu_002BBF00.h` (new; tu_002BBF00.c and tu_0023C8C0.c include it):
  `extern int D_005C4D40[4]` (moved from tu_002BBF00.c), `void func_002BC070(int a)` (asm;
  its entry compares a0 as an int).
- No other header changed. tu_001E2F60.c got local prototypes: `func_0014F880`,
  `func_0014FE20`, `func_0014FBE0(E2Mi *, int)`, `func_0016F6D0`, `QVec *func_002210F0(int,
  u8)` (the caller masks the index; Stage.c declares `(int, int)`, StgAmbient's parked C too),
  `QVec *func_002AF810(int)`, `func_001434E8` / `func_001435A8` (as tu_00147B30.c and
  tu_00196E60.c); new types `E2Rd0` (D_004C45F4) and `E2Pk` (a ModelInst2 frame block).

## New idioms (also in guide §6, "tu_001E2F60 (batch 141)")

- A loop whose guard and end test need two spellings: `i = 0; if (i < A) do { ... } while (i
  < B);` with A and B the same value read two ways (inline with a record local / macro).
- Reading a narrow bit-field twice (a CSE'd load is re-narrowed: a second `dsll32 24; dsra32
  24`).
- `(T *)base + k` re-masks a u16 index (`andi`), `base + k * sizeof(T)` does not.
- A later loop's counter: reusing the earlier loop's variable vs a new one swaps registers
  (0x1E6080 needed the reuse, 0x1E7040 a new one).
- `u32 xx = x;` copy of a u16 local before a compare / multiply fixes a swapped pair.
- `lq / sq $a2` pairs are `vu0CopyVector`, also for a copy from a global or a function
  result (a C struct copy of a QVec global is four `lwc1 / swc1`).
- Float clamps: the original's `c.le.s; bc1t` to a `mov.s` of the TRUE value into the
  register that already holds the false value is `x > c ? c : x` (MIN / `x <= c ? x : c`
  give `bc1f` and the opposite move).
- A product passed as an argument: computing part of it into a local first fixes a
  `mul.s` operand order.

## What remains

- tu_001E2F60: 14 functions in asm. Parked: 0x1E3290 94.7%, 0x1E3580 84.4%, 0x1E39D0,
  0x1E4150, 0x1E4370, 0x1E44D0, 0x1E4730, 0x1E5D60, 0x1E7040 84.7%. Not tried in this batch
  (larger than the item's list): 0x1E73A0 and the rest of group B above 0x360.
- tu_0023C8C0: 0x23FD00 99.0% parked; the other asm functions of the unit.
- tu_00147B30: 0x14DBB0 81.2%, 0x147B90 45.1% (not tried).

## For the next review

- 0x1E73A0 is likely the fourth function of batch 133's "one answer fixes all four" (with
  0x1E8020 / 0x1E8290 / 0x1E7D00): try the guard / end two-spelling loop first.
- `func_0016F6D0` (tu_0016E9E0's own Mat type) is a header candidate; tu_001E2F60.c has a
  local prototype.
- `func_002210F0`: Stage.c's `(int, int)` and tu_001E2F60.c's `(int, u8)` are different code
  at the call site; a shared declaration has to wait until StgAmbient's own C settles it.
- 0x1E7040 needs only registers; worth one study of MWCC's register order for two loop
  counters (nb / i) - the same swap class as 0x14DBB0.
