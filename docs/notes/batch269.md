# Batch 269 (real-build lane): promote the files of batches 278 and 280

## Part A

### Summary

The two staging files of batch 278 promoted, each alone (the decision: one carries a join and
two symbol lines), with the types.h tests and the `.bss` label fix:

- **tu_0034A6A0** (0x34A6A0-0x34B300, its own row; `staging/tu_0034A6A0.c`, complete since study
  290 Part A): 6 of 6 C, nothing parked, data columns empty. func_0034A960 static (as staged),
  func_0034A6A0 static (`tools/static_scan.py`'s one candidate; the unit stays 6/6). The stale
  comment `tu_0034B2C0 (asm)` at src/tu_0025CDA0.c's prototype of func_0034B2C0 now names
  tu_0034A6A0. Prototypes: effect.c's three agree with the definitions (no change).
  Commit 31c7c0f.
- **tu_0034B300** (0x34B300-0x34D1E0: the file-map rows tu_0034B300 and tu_0034CB00 joined, as
  staged): 8 of 10 C, func_0034C1E0 (59.9%) and func_0034CC10 (now 96.0%) `INCLUDE_ASM`, their
  parked files in `nonmatching/tu_0034B300/`. Data columns empty. func_0034B300 / func_0034B680
  stay `static` as staged (`tools/static_scan.py`: 6 global, 2 static, 0 candidates; their only
  caller is the asm func_0034C1E0 of the same unit - guide §9: a static C function may be called
  by an `INCLUDE_ASM` function of its unit; the commit's build is the check).
- `config/symbol_addrs.txt`: `fptodp = 0x124CC8; // type:func` (renames func_00124CC8 in the asm
  libc_00124B80; nothing in C named it) and `// ld: _dpfle = 0x143B50;` - **a linker-only second
  name**, not a splat name: 0x143B50 is tu_00143B50.c's C function func_00143B50, and a splat
  name there would rename the asm callers' `jal func_00143B50` to a symbol no object defines.
  configure writes `_dpfle = 0x143B50;` into build/undefined_syms_auto.txt.
- **types.h, both tests held** (`tools/harness_all.py` "units 234, bad 0" and
  `tools/check_parked.sh` "224 OK, BROKEN 0", every score as before each step):
  1. `int func_0034CB00(void);` / `int func_0034C1E0(void);` moved into types.h (next to
     func_0034BB30) from StatePreBattle.c and tu_0023C8C0.c; func_0011BAB0 stays local.
  2. `extern QVec D_00399710[];` / `extern QVec D_00399860[];` (were `u8 [][16]`); the users now
     pass `&D_00399710[k]` / `&D_00399860[k]`: StatePreBattle.c (5), tu_0023C8C0.c (3),
     tu_0034B300.c's func_0034BED0 (1), nonmatching/tu_0023C8C0/func_0023FD00.c (2).
     func_0034CC10's parked file now reads `D_00399710[t34b_dd()].y` directly: 94.9% -> 96.0%
     (19 bad, [flow] - only the stick-byte select is left).
- `config/file_map.csv`: the two `.text` rows joined into one (evidence names batch 278's
  boundary section); the `.rodata` row 0x399714-0x399F50 and the `.bss` row 0x5F3C58-0x5F3EB0
  renamed tu_0034CB00 -> tu_0034B300; **the `.bss` border 0x5F3BB4 -> 0x5F3BB0** (tu_0034A6A0's
  row ends, tu_0034B300's starts at SpbCam's first word) - a label fix, configure reads only the
  `.text` rows; the sha1 line of the commit is the check. `config/functions.csv`: tu_name of
  func_0034CB00 / func_0034CC10 = tu_0034B300.
- types.h comments: func_0034CC10's owner tu_0034B300 (was tu_0034CB00), the two block
  comments say tu_0034B300 is C since batch 269.
- The idioms of batch 278's notes (seven) and the QVec-table one of this part are at the end of
  `docs/guide/idioms.md` (lines 7123-7153), one line each in `docs/guide/index.md` under their
  class (`tools/guide_index.py --check`: INDEX OK 434 references); `docs/guide/headers.md`'s
  types.h description has the batch 269 entry.

No function was written or retried (promotion only). `staging/fixes/` is empty (nothing for
standing line 3 in this part; the header lines of study 290 are Part C).

### Parked (unchanged, not retried)

| function | unit | best | class | lead |
|---|---|---|---|---|
| func_0034CC10 | tu_0034B300 | 96.0% (was 94.9%) | [flow] | the stick bytes: `%lo(D_0043FA04) + k * 0x68`, `lbu 4 / 5`, `bnez ok -> load; b; daddiu 0x80` |
| func_0034C1E0 | tu_0034B300 | 59.9% | draft | the at point's copy of SpbCam f10 is a two-pass element copy in the original |

### Timing

| group | files | seconds (first edit -> `RESULT:`) | verify `timing:` |
|---|---|---|---|
| 1 | tu_0034A6A0 | ~205 (04:45:46 -> 04:49:11) | configure 32 s, ninja 15 s, progress + units 53 s, total 100 s |
| 2 | tu_0034B300 (+ symbol lines, types.h tests, map fix, guide) | see the commit | (in the commit log) |

### For the next review

- The `// ld:` linker-only form is the way to give a C function's address a runtime name
  (here `_dpfle`); worth a line in `docs/guide/procedure.md` step 4 next to `fptodp`.
- func_0034CC10 is one class away (the stick-byte select); a study candidate with the pad-stick
  helper lead.

## Part B

### Summary

The two staging files of batch 280, each alone (the decision: one joins four rows with a
fallback, the other takes `.rodata` and `.data` from C):

- **tu_0019E2E0** (0x19E2E0-0x1A1CA0: the file-map rows tu_0019E2E0, tu_0019F230, tu_001A0380
  and tu_001A0B20 joined, as staged): 3 of 8 C (func_0019E2E0, func_0019EFC0, func_001A1B40),
  data columns empty. `INCLUDE_ASM`: func_0019E7D0 (95.7%), batch 268's func_001A0380 (62.2%) and
  func_001A0580 (71.1%), the giants func_0019F230 / func_001A0B20. `staging/tu_001A0380.c`
  deleted (superseded); the three parked files are in `nonmatching/tu_0019E2E0/`.
  `tools/static_scan.py`: 3 global, 0 candidates (all have callers outside the unit).
  - Batch 268's two parked files were written against `staging/tu_001A0380.c` and came out
    BROKEN against the joined unit (`undefined identifier 'T1A0Pl'`): that file's context (its
    "other units" prototypes, the T1A0 views, t1a0_on / t1a0_raise, `#include "tu_00250FD0.h"`)
    now stands above each file's `//@` tag. `tools/check_parked.sh nonmatching/tu_0019E2E0`:
    3 OK at their header scores (95.7%, 62.2%, 71.1%). The headers' re-run lines name
    `src/tu_0019E2E0.c`.
  - `config/file_map.csv`: the four `.text` rows as one row (evidence: batch 280's "Unit
    boundary: tu_0019E2E0"); the `.data` rows 0x3632A0-0x363320 / 0x363320-0x3635B0 and the
    `.sdata` row 0x39BFA8-0x39BFE8 renamed tu_0019F230 / tu_001A0B20 -> tu_0019E2E0 (labels;
    the data stays asm data with the giants). `config/functions.csv`: tu_name of the five
    functions of the three joined rows = tu_0019E2E0.
  - Prototypes (step 2): StatePostBattle.c's `func_001A1B40(int p, int n, int f)` -> `u32 n`
    (the definition's type): `tools/harness_all.py` "units 235, bad 0", `tools/check_parked.sh`
    "227 OK, BROKEN 0" (the two MATCH lines are nonmatching/Stage's old 100% standalone files,
    not this step). Stale owner comments: func_001A0580 in ItemModel.c / tu_0017D360.c
    (tu_001A0380 -> tu_0019E2E0), func_0019E2E0 in types.h (now C). func_0019F230's two views
    (`void (int, int, int)` in tu_0027C110.c / tu_00329680.c, `int (int, int, int)` in batch 268's
    parked file) stay as they are until it is written.
  - The idioms of batch 280's notes (seven) plus func_0019E2E0's product-into-a-local form are at
    the end of `docs/guide/idioms.md` (lines 7154-7181), one line each in `docs/guide/index.md`
    (`tools/guide_index.py --check`: INDEX OK 442 references). Batch 284's byte-offset rule was
    already in (idioms.md 7031-7040).
