# Batch 253 (real build): promote the units of batches 258 and 260

## Summary

Queue item 253, in the order of the main session's decisions (a commit after each part).

- **Part 0: the `tools/mwcc_try.py` cache race** (batch 264's report). `cc_exe` copied the
  compiler into `/tmp/mwcc_cc/<cc>.<pid>`; in `compile_check_only` (a file whose functions are
  all parked) `proto_check` runs in a thread next to `compile_one`, both found a cold cache in a
  fresh container and copied into the same directory (`FileExistsError`). Fixed twice over:
  the temporary name carries the thread id too (`<cc>.<pid>.<tid>`), and `compile_check_only`
  calls `cc_exe(c)` once before its thread pool. Checked in fresh containers:
  `tools/dk.sh python3 tools/mwcc_try.py staging/tu_0033A640.c --short --data` and the same for
  `staging/tu_001A0380.c` - both `0/0 match (no //@ functions: compile check only)`, exit 0;
  `tools/verify.sh staging/tu_0033A640.c staging/tu_001A0380.c` - VERIFY PASS. The four paths
  batches 264 and 268 held back (`staging/tu_0033A640.c`, `staging/nonmatching/tu_0033A640`,
  `staging/tu_001A0380.c`, `staging/nonmatching/tu_001A0380`) are committed with the fix.

## Promotion 1: tu_0023A040 (the memory-card layer, 28 / 28)

- `config/units.csv`: `tu_0023A040,c,0x23A040-0x23AA00,0x37C4C0-0x37C518,,` between tu_00236970 and
  DistantView (the `.rodata` range from C, as decided: the handler table D_0037C4C0, the jump
  table jtbl_0037C4F0, the `""` D_0037C510). `.bss` 0x5990E0-0x599380 stays extern.
  `config/file_map.csv` (the `.text` and `.bss` rows) and `config/functions.csv` (28 tu_names):
  `tu_0023A040_memcard` -> `tu_0023A040` (tools/static_scan.py finds a unit's functions by the
  tu_name).
- configure + `tools/promote.py tu_0023A040`: 28 / 28, `--data` clean, no `LABELS:`. **The first
  `ninja` failed** (26 bytes, first at func_0023A710 + 0x28: `addiu %lo` 0x37C50C where the
  original has 0x37C510): MWCC put the 1-byte `""` 4-aligned right after the jump table (ends
  0x37C50C); the original's `""` is 8-aligned (D_0037C510, 8 bytes up to the row end 0x37C518).
  `static const char s[8] = "";` in func_0023A710 (`return (char *)s;`, guide §6 batch 164's short
  literal) gives the original layout: `--data` `s$234 .rodata size 0x8 @ 0x37c510`, sha1 OK.
  The staging file's `--data` OK could not show this (the harness compares each item at its own
  address, not the spacing).
- Linkage: func_0023A0C0 static (was already). `tools/static_scan.py tu_0023A040` (staging file
  deleted first) listed only func_0023A400 / func_0023A4B0; the eight handlers showed as `TBL`
  (the table) - the table is this unit's own C `.rodata` now, so all ten candidates of the
  promotion list were made static with `tools/make_static.py`: 28 / 28, sha1 OK.
- Header (step 2; baseline `tools/harness_all.py` 179 units bad 0, `tools/check_parked.sh` 236 OK /
  MATCH 2 - identical after): new `include/tu_0023A040.h` with the 17 global prototypes (the
  definitions' types, which agreed with the callers already). The unit includes it (its own copies
  dropped), saveload.c dropped 16 local copies, tu_00106300.c one (func_0023A9C0).

## Promotion 2: tu_0023BAE0 (the message window, 9 / 10)

- `config/units.csv`: `tu_0023BAE0,c,0x23BAE0-0x23C8C0,,,` between DistantView and tu_0023C8C0, no
  data. `config/file_map.csv` / `config/functions.csv` (10 tu_names): `tu_0023BAE0_gs` ->
  `tu_0023BAE0`.
- configure + `tools/promote.py tu_0023BAE0`: 9 / 9 C + func_0023C070 `INCLUDE_ASM`, `--data` clean,
  no `LABELS:`; `staging/nonmatching/tu_0023BAE0/` moved to `nonmatching/tu_0023BAE0/`
  (check_parked 89.4%, as before); `ninja` sha1 OK at the first build.
- Linkage: all global (decision); `tools/static_scan.py tu_0023BAE0`: no candidate.
- **func_0023C070's lead (at most three runs): no match, stays parked at 89.4%.** Run 1: m as the
  global itself through a `#define` (MWCC does not hoist the address then: every access gets its
  own `%lo`, 531 insns, 74%), id block-local in case 2 with m as the const pointer (89.0%), m a
  plain non-const pointer (87.5%). Run 2 / 3: id and u at function scope declared before m, u
  first, m first, m declared after skip / slot, `play` copied into a local declared last - all
  89.4% with the same rotation (run 2 lost two of its four versions to a C89 declaration-order
  slip, run 3 repeated them correctly). The parked file's header says so.
- Header (step 2): new `include/tu_0023BAE0.h` with nine prototypes - **not func_0023BC70**: its
  first parameter is the message block, which the unit sees as `T23BMsg *` and tu_00245B90.c as
  `T245Msg *` (12 calls); one shared type for D_004C90A0 is not part of this item, so both keep
  their own prototype. The unit includes the header; sc_ctrl.c dropped eight copies,
  tu_00343F40.c two (func_0023BE00, func_0023C070), tu_00245B90.c one (func_0023BAE0).
  `tools/harness_all.py` 180 units bad 0, `tools/check_parked.sh` identical to the baseline apart
  from the new parked file (237, OK 237 / MATCH 2).

## Promotion 3: tu_0017C2F0 (the stage-clear tune, 1 / 1)

- `config/units.csv`: `tu_0017C2F0,c,0x17C2F0-0x17CEA0,0x3771C0-0x377220,,` after tu_0017BFE0 (the
  jump table jtbl_003771C0 from C, as decided).
- `config/file_map.csv`: the row tu_0017C2F0 ends at 0x17CEA0 now, and the rows 0x17CEA0-0x17CF00
  (its old tail), tu_0017CF00 and tu_0017D0C0 are **one row tu_0017CEA0 0x17CEA0-0x17D360**
  (promotion 4's unit; until then an asm unit of that name). `config/functions.csv`: the tu_name
  of func_0017CEA0 / 0x17CF00 / 0x17CFA0 / 0x17D0C0 / 0x17D2C0 is tu_0017CEA0.
- configure + `tools/promote.py tu_0017C2F0`: 1 / 1 (0xBA8, 746 insns), `data OK` for the table, no
  `LABELS:`; `ninja` sha1 OK at the first build. `tools/static_scan.py`: no candidate (global:
  StatePostBattle.c's prototype agrees with the definition; tu_0022AB40's asm calls it too).

## Promotion 4: tu_0017CEA0 (the characters' search grid, 4 / 5)

- `config/units.csv`: `tu_0017CEA0,c,0x17CEA0-0x17D360,,,` after tu_0017C2F0, no data (the file map
  row of promotion 3).
- configure + `tools/promote.py tu_0017CEA0`: 4 / 4 C + func_0017CFA0 `INCLUDE_ASM`, `--data` clean,
  no `LABELS:`; `staging/nonmatching/tu_0017CEA0/` moved to `nonmatching/tu_0017CEA0/` (66.7%);
  `ninja` sha1 OK at the first build.
- Linkage: `tools/static_scan.py tu_0017CEA0` listed func_0017CF00 and func_0017D0C0; both static
  with `tools/make_static.py`: 4 / 4 and **sha1 OK - so func_0017CF00 is static although its only
  caller func_0017CFA0 is still `INCLUDE_ASM`** (the assembled function is in the same object
  and its `jal` resolves to the local symbol). func_0017CEA0 / func_0017D2C0 stay global
  (MotionManager.c).
- Header (step 2; the test held): new `include/tu_0017CEA0.h` with T17Node / T17Grid / T17List
  (moved from the unit) and the three global prototypes `func_0017CEA0(T17Grid *)`, `u32
  func_0017D2C0(T17Grid *, T17List *, f32 *box)` and **`int func_0017CFA0(T17Grid *g, QVec *p,
  void *item, f32 s, int big)`** - the float before the int: MotionManager.c's parked
  func_00177CB0 found that order (its caller's delay slot), and the parked definition scores
  66.7% with either order (checked on a scratch copy of the staging file first), so the parked
  `nonmatching/tu_0017CEA0/func_0017CFA0.c` takes it too. MotionManager.c includes the header,
  dropped its three copies (`void func_0017CEA0(void *)` twice, `void func_0017D2C0(void *,
  ChList *, f32 *)`) and casts at the seven calls (`(T17Grid *)D_004C2120`, `(T17List *)&l`);
  its parked func_00172DD0.c / func_00177CB0.c the same (func_00177CB0.c's local func_0017CFA0
  prototype dropped). `tools/harness_all.py` 182 units bad 0, `tools/check_parked.sh` identical
  apart from the new parked file (238, OK 238 / MATCH 2; func_00172DD0 74.4%, func_00177CB0 as
  before).

## Promotion 5: tu_0017D360 (kills and the fall of a unit, 1 / 1)

- `config/units.csv`: `tu_0017D360,c,0x17D360-0x17DAE0,,,` after tu_0017CEA0, no data, global.
  configure + `tools/promote.py tu_0017D360`: 1 / 1 (0x774), `--data` clean, no `LABELS:`; `ninja`
  sha1 OK at the first build; `tools/static_scan.py`: no candidate (tu_001F2180.c calls it).
- As decided: types.h's `GsPlayer.f04` stays `s16`; the unit keeps its view T17DGs (the word at
  0x4344) and its local callee prototypes. tu_001F2180.c's prototype (`T1F2U *`, the same shape as
  the unit's `T17DU *`) stays local; only its comment says the function is C now.

## Promotion 6: tu_00180FF0 (the unit pool: load, save, end, start, 4 / 4)

- `config/units.csv`: `tu_00180FF0,c,0x180FF0-0x181470,,,` after tu_0017D360 (tu_0017DAE0 between
  them stays asm), no data, all four global (tu_001BF8E0.c's save / load chain; its prototypes
  agree). configure + `tools/promote.py tu_00180FF0`: 4 / 4, `--data` clean, no `LABELS:`; `ninja`
  sha1 OK at the first build; `tools/static_scan.py`: no candidate. Whether the row is
  tu_0017DAE0's tail stays open (decided when that row is opened).

## Promotion 7: tu_00181470 (the entries' per-frame pass, 1 / 2)

- `config/units.csv`: `tu_00181470,c,0x181470-0x181970,,,` after tu_00180FF0, data columns empty (the
  `.sbss` D_0039C4E0 stays extern). configure + `tools/promote.py tu_00181470`: func_001818A0 C,
  func_00181470 `INCLUDE_ASM` (89.6%, stays global as decided); `--data` clean, no `LABELS:`;
  `staging/nonmatching/tu_00181470/` moved to `nonmatching/tu_00181470/` (89.6%); `ninja` sha1 OK
  at the first build; `tools/static_scan.py`: no candidate (func_001818A0: tu_001BF8E0).
- `config/file_map.csv`: **the `.sbss` row 0x39C4E0-0x39C4EC split at 0x39C4E8** (a label fix):
  0x39C4E0-0x39C4E8 tu_00181470 (D_0039C4E0, two ints by side), 0x39C4E8-0x39C4EC Field.c
  (D_0039C4E8, the stage header pointer Field.c reads and writes). Both still extern; configure
  reads only the `.text` rows of the file map, so the build is unchanged (the commit's verify
  re-ran configure and ninja with it: sha1 OK).
