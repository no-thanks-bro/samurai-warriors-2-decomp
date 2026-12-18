# Batch 243 (real build): promote the units of batches 244 and 242

## Summary

Queue item 243. Order as decided: batch 244's two units first, then batch 242's four.

- **tu_00102A50** (0x102A50-0x103060, the allocator): 11 of 13 C, 2 parked
  (func_00102BA0 94.3%, func_00102FF0 86.7%). sha1 OK at the first build.
- **tu_00103060** (0x103060-0x104290, the pads / multitap): 19 of 20 C, 1 parked
  (func_001038F0 87.8%). sha1 OK at the first build.
- **tu_0024A2C0** (0x24A2C0-0x24A750): 7 of 7 C. **tu_0024D360** (0x24D360-0x24DAA0, the rows
  tu_0024D360 + tu_0024D480 joined): 7 of 7 C. **tu_0024DAA0** (0x24DAA0-0x24DFE0): 2 of 3 C,
  func_0024DB00 parked (83.0%). **tu_0024DFE0** (0x24DFE0-0x24E980, the rows tu_0024DFE0 +
  tu_0024E5C0 joined): 7 of 8 C, func_0024E240 parked (99.1%). All four sha1 OK at the first
  build, the joins directly.
- Headers: `include/tu_00103060.h` (types.h's `Pad68` is the pad unit's `T103Pad` now),
  `include/tu_0024A2C0.h`, `effect.h`'s `int func_001CEF70` (was `void`) - every unit and
  parked score unchanged each time.
- Part 3 (what item 241 left): MotionManager **func_00178440 MATCH** (the per-frame driver,
  0x660, 3 runs); **func_00172DD0 parked** at 74.4% (5 runs + the pragma sweep). MotionManager
  40 -> 41 of 43 C.

## Part 1: tu_00102A50 and tu_00103060 (batch 244's staging files)

- `config/units.csv`: `tu_00102A50,c,0x102A50-0x103060,,,` and
  `tu_00103060,c,0x103060-0x104290,,,` after `file`'s row (main's row tu_001029F0 stays an
  asm row between them). The file map's `.text` row keeps its name
  `tu_00103060_pad_multitap`: units.csv's name wins in configure.py, nothing needed it equal.
- `tools/promote.py` on both, the three parked files moved to `nonmatching/<Unit>/` (headers:
  "standalone file", re-run paths without `staging/`), promote.py's doubled-parenthesis
  NON-MATCHING comments rewritten in the usual short form. `--data`: 11/11 and 19/19, no data
  from C, no `LABELS:` line; `ninja` sha1 OK; `tools/static_scan.py`: no further static
  candidates (5 and 11 statics as the staging files had them); `tools/check_parked.sh`: the
  three parked scores as their headers (94.3 / 86.7 / 87.8%).
- **Pad record type (the main session's decision)**: new header `include/tu_00103060.h` with
  `T103Flags`, `T103Pad` (now `struct T103Pad`) and `extern T103Pad D_0043FA00[]`, plus the
  pad unit's global prototypes; `include/types.h` includes it at the top and its `Pad68` is
  `typedef T103Pad Pad68;`. To keep the readers' `pd->f64 & 1` / `pd->f65 & 1` (types.h
  padn_ok) as they are, the two flag bytes are anonymous unions in T103Pad:
  `union { T103Flags fl; u8 f64; };` and `union { struct { u8 ok : 1; u8 pad65 : 7; }; u8 f65; };`
  (MWCC accepts the anonymous struct of bitfields). `tools/harness_all.py` (158 units, bad 0)
  and `tools/check_parked.sh` (223 files, identical output to the run before the change):
  **every unit and parked score the same - that is the declaration now.** The pad unit
  includes only `tu_00103060.h` (and vu0.h), not types.h.
- Prototypes moved into `tu_00103060.h` with the definitions' types (all users agreed):
  `int func_00103810(int on)` (out of types.h), `func_00103FE0` / `func_00104050`
  (tu_00100240.c's local copies dropped), `int func_001040E0(void)` (saveload.c's dropped),
  and the rest of the unit's globals. The parked StateConfig `func_001EA8C0.c` keeps its own
  `func_001036C0(int port, int on)` line (same type).
- `include/linkdata.h`: the allocator's four lines are tu_00102A50.c's definitions now (the
  comment said "still asm"). `func_00102B50` / `func_00103030` have no C caller outside the
  unit (only the asm tu_00106300_cdvd_dma): no header line.
- **File map `.bss` row** (decision): `tu_00103060_pad_multitap` 0x43F500-0x46FC20 now ends at
  0x43FC10, and 0x43FC10-0x46FC20 is a row of its own, `unknown_0043FC10` (owner open: the
  0x30000-byte buffer D_0043FC10 and D_0046FC10 / D_0046FC14, used by tu_00104290 ..
  tu_00105100, tu_00106300_cdvd_dma, tu_0017B170_gs_dma). `ninja` sha1 OK after it.
- Guide: §6 block "The allocator and the pads" (batch 244's idioms + the shared-record header);
  §4 headers table row `include/tu_00103060.h`.

## Part 2: tu_0024A2C0, tu_0024D360, tu_0024DAA0, tu_0024DFE0 (batch 242's staging files)

- `config/units.csv`, between `tu_002488C0` and `tu_0024EDC0`: `tu_0024A2C0,c,0x24A2C0-0x24A750,,,`,
  `tu_0024D360,c,0x24D360-0x24DAA0,,,`, `tu_0024DAA0,c,0x24DAA0-0x24DFE0,,,`,
  `tu_0024DFE0,c,0x24DFE0-0x24E980,,,` - data columns empty. The rows tu_0024A750, tu_0024BF70
  and tu_0024C7F0 stay asm rows between them. configure + `tools/promote.py` x4, the two parked
  files to `nonmatching/tu_0024DAA0/` and `nonmatching/tu_0024DFE0/` (headers: standalone,
  re-run paths fixed). `--data`: 7/7, 7/7, 2/2, 7/7, no `LABELS:`; **`ninja` sha1 OK at the
  first build with both joins** - so the empty data columns keep the rows' asm data
  (D_0039C6A4 .sbss, D_0036C370 .data) in place, as batch 240 found.
- The joins in the map: the `.text` rows tu_0024D360 + tu_0024D480 and tu_0024DFE0 +
  tu_0024E5C0 are one row each in `config/file_map.csv` (evidence column says "a hint"), and
  `config/functions.csv`'s tu_name of the eleven functions moved to tu_0024D360 / tu_0024DFE0
  (users.py / static_scan.py read it; the batch 107 procedure).
- `tools/static_scan.py` (after the staging files were deleted - the tool also scans
  `staging/*.c`, so a promoted staging file still on disk makes its own unit's callers look
  external): **func_0024D480 / func_0024D7D0 static** (`tools/make_static.py`), 7/7 still.
  tu_0024DFE0's func_0024DFE0 / func_0024E100 were static already (their only other caller is
  the asm func_0024E240: links). Nothing else is a candidate.
- **func_001CEF70 (decision)**: effect.c's definition can return the effect -
  `int func_001CEF70(..) { if (o != NULL) { return func_001CD5A0(..); } }` (falling off the
  end otherwise) is the same 11 instructions as the `void` form (an `int r` local form too).
  effect.h now says `int`; tu_0024A2C0.c includes effect.h, dropped its local `void *` copy and
  casts `(void *)` at its one use. `tools/harness_all.py` 162 units bad 0 and
  `tools/check_parked.sh` 225 files identical to the run before: kept.
- Prototypes: StateBattle.c (func_0024A580) and tu_00258A10.c (func_0024A690) declared the new
  unit's functions locally with the definitions' types - moved into the new
  `include/tu_0024A2C0.h` (all seven globals), both include it; every unit and parked score
  unchanged. The other new units' globals have only asm callers (tu_00151020's dispatch
  table etc.): no header.
- Guide: §6 block "The character helpers and item effects after tu_002488C0" (batch 242's
  idioms + the `void` definition whose v0 a caller uses); §4 headers row `include/tu_0024A2C0.h`
  (with effect.h's change).
- Not retried (the decision): func_0024DB00, func_0024E240, func_0024A750 (stays in
  `staging/nonmatching/tu_0024A750/`: the row is not promoted; item 254 reads it there).

## Part 3: what item 241 left (MotionManager)

- **func_00178440 (0x660) MATCH in 3 runs** - the per-frame driver: the two cameras
  (func_0017A1F0, then func_00193B30 by the two camera flags and D_004E2F70 0x800000 /
  func_001FA550), func_00174ED0(0x8F or 2) and the D_0039BF80 count-down, the motion passes
  over the 143 characters (func_00166FC0 / func_00166280 / func_00166C40 backwards,
  func_001718D0, func_00172CD0), the ground pass (func_00178240's body for every character
  when a player record is busy, else every second frame for the far ones - `mm_due`), the
  second motion pass (func_00167AD0 / func_00167390) and the copy of f90 / f40 into fB0 / fA0.
  - Run 1: the ground pass as a call to func_00178240 - not inlined (268 of 407, 53.6%).
  - Run 2: a `static inline` copy of func_00178240 - inlined, but its own inline `mm_land`
    stayed a `jal` (73.5%).
  - Run 3: the copy as a macro `MM_GROUND(o)` (mm_land one inline level down) and
    `vu0CopyVector` for the two qword copies: MATCH (the struct assignment form 96.3%).
  - The pairs of dead `lw` from `lui 0x1000` between the phases are reads of the EE timer 0
    count: `MM_T0()` = `((void)*(volatile u32 *)0x10000000)`, two per phase boundary, one at
    the end.
  - The reverse loops: `for (i = 142, c = &D_00484350[142]; i >= 0; i--, c--)` in both (the
    index form `c = &D_00484350[i]` 67-72%).
  - New in src/MotionManager.c above it: local prototypes of func_00193B30 (Stage.h has the
    same line; not included), func_001718D0, func_00174ED0, func_00166FC0 / 166280 / 166C40 /
    167390 / 167AD0 (asm in other units; tu_00161620.c has two of them locally too), the
    `MmR0F0` view of Rec0F0 (camera pointer, word 0x28), `mm_due`. MotionManager.h's line
    for func_00178440 no longer says asm.
- **func_00172DD0 (0x5B0) parked at 74.4%** in `nonmatching/MotionManager/func_00172DD0.c`
  (the hit pass; header: what it does, what is exact, the diff class, what was tried, what is
  untried). For its stack slots two things moved in src/MotionManager.c (unit 40/40 after
  each): the ChList typedef / `D_004C2120` / func_0017D2C0's prototype now sit above
  func_00172DD0's INCLUDE_ASM, and the local prototype of func_00169C30 returns `int` (its
  result is tested). Diff class: LICM of the inner loop's start (c + 0x450) out of the list
  loop + spill, and three registers (a / o / k). Pragma sweep (58): `opt_loop_invariants off`
  removes the hoist but not the registers (72.3%).
- Checks: MotionManager `--data` 41/41, `tools/check_parked.sh nonmatching/MotionManager` 2 OK
  at their headers (74.4 / 69.6%), `ninja` sha1 OK.

## What remains (item 241's list)

- tu_002BBF00 0x2BEE40 (0x880), tu_0027C110 0x27FCE0 (0x840), PartsSugo6 0x29B250 (its data
  lies past the unit's ranges, see batch241.md) - untried, no budget left in this batch.
- MotionManager: func_00172DD0 (parked 74.4%), func_00177CB0 (parked 69.6%).

## For the next review

- `tools/commit_batch.sh` / `verify.sh` take about 10-12 minutes now while other agents run;
  a `timeout 590` around the commit script killed verify once (nothing was committed - run it
  without a timeout).
- `tools/static_scan.py` also scans `staging/*.c`: delete a promoted staging file (and update
  functions.csv's tu_name for joined rows) before the static scan.
- `tools/promote.py` writes NON-MATCHING comments with doubled parentheses and the staging
  path; they were rewritten by hand in the short form each time.
- A matched function's body inside a later function: a macro copy, not a `static inline`
  (one inline level only) - guide §6, "MotionManager's per-frame driver and hit pass".
