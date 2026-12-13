# Batch 197 (real build): promote tu_00315390 and tu_001BF8E0, then their large functions

## Summary

- **Result**: two new C units (tu_00315390 24 of 33, tu_001BF8E0 15 of 20), then 2 of tu_00315390's
  large functions matched (func_00319220 0x4F0, func_00319710 0x630) and 1 parked
  (func_0031AA60 0x5E0, 97.6%, registers). +41 functions in all: **52.764% -> 53.700% (3439
  functions, 118 C units)**, sha1 OK at every step. Step 2's list is done (0x317F30 / 0x318DB0
  were batch 194's; tu_001BF8E0's list was empty by the main session's decision).

- **Step 1a: tu_00315390 promoted** from batch 194's staging file as the file map's row
  (the main session's decision under queue item 197): `config/units.csv`
  `tu_00315390,c,0x315390-0x31D9C0,,,` between tu_00300360 and BriefingCmnParts; no data range
  (the C object owns no data). The row alone first: sha1 OK, progress unchanged (52.764%). Then
  `tools/promote.py tu_00315390`: 24 of 33 C, `--data` 24/24, ninja sha1 OK, **53.345% (3422
  functions)**. No parked files (none existed).
  - `func_0031DC50` with `int alpha` in types.h (the queue's first try): `tools/harness_all.py`
    shows SceneCharaSel.c's func_002AB6A0 97.5% and tu_002BBF00.c's func_002C1E50 72.0% - worse,
    so types.h keeps `u8 alpha` and tu_00315390.c keeps its rename around the include.
  - `tools/static_scan.py tu_00315390` (after the staging file was deleted - it counted as an
    outside user before): func_00315390, func_00316880, func_003171F0, func_0031D430,
    func_0031D750 made static; `--data` 24/24 still.
  - Guide §6: "tu_00315390 ... promoted (batch 197)" with batch 194's idioms.
  - `staging/tu_00315390.c` deleted.

- **Step 1b: tu_001BF8E0 promoted** from batch 198's staging file as the file map's row (both
  ends, the main session's decision): `config/units.csv` `tu_001BF8E0,c,0x1BF8E0-0x1C3350,,,`
  between tu_001B5390 and ModelManager; no data range (the `.rodata` 0x377DD0-0x377DF0 is the
  jump table of the asm func_001C0930). Row alone: sha1 OK, 53.345% unchanged. `promote.py`: 15
  of 20 C, `--data` 15/15, sha1 OK, **53.571% (3437 functions)**.
  - The two parked files moved to `nonmatching/tu_001BF8E0/` (Re-run lines point at `src/`);
    `check_parked.sh`: func_001BFC90 95.4%, func_001C0380 93.1% (as their headers; not retried).
  - `static_scan.py tu_001BF8E0`: func_001BF8E0, func_001BF920, func_001BF960, func_001C0880
    made static; 15/15 and both parked scores unchanged.
  - `config/file_map.csv`: the `.bss` row 0x4E5BE0-0x4FC4B4 renamed `unknown_004E5BE0` ->
    `tu_001BF8E0` (the split to tu_001C3350's row stays at 0x4FC4B4; D_004FC4AC / D_004FC4B0
    undecided). configure reads only the `.text` rows - no build change; the `.bss` stays extern.
  - Prototypes (the queue's rule):
    - **func_001659B0**: the definition in tu_001652F0.c takes `int v` now (it only stores v with
      `sb`; 7/7 still) and the new **`include/tu_001652F0.h`** declares it (tu_001652F0.c and
      tu_001BF8E0.c include it, their local copies are gone); the parked func_001BFC90 dropped its
      renamed `func_001659B0_i` prototype and still scores 95.4%. `harness_all.py` 118 units 0
      bad, `check_parked.sh` 196 OK, every score as its header.
    - **func_001BFC90** (tu_001D5740.c `T57E *(T57Tmpl *, int k)`, here `T1BFE *(T1BFU *, T1BFE
      *src)`) and **func_001C1E70** (tu_001DB650.c `void *` first, here `T1BFW *`, tu_001F2180.c
      `T1F2W *`): kept local. Each unit declares them on its own view of the unit slot / entry /
      unit object (T1BFU vs Unit88 views, T1BFE vs Obj4F5940 views); one shared declaration needs
      one type for those records first (the same reason D_004FC4AC is not shared, guide headers
      table, tu_001D5740.h row). The widths agree (pointer / 0 at every call), so no code depends
      on it.
  - Guide: §6 "tu_001BF8E0 ... promoted (batch 197)" (batch 198's three candidates and two more
    of its idioms) and the headers table row for `include/tu_001652F0.h`.
  - `staging/tu_001BF8E0.c` deleted (and the empty `staging/nonmatching/tu_001BF8E0/`).

- **Step 2 (tu_00315390's large functions), part 1: func_00319220 (0x4F0) and func_00319710
  (0x630) MATCH** - the second and third level-gauge pages, the twins of tu_002C2160.c's
  func_002CAA70 / func_002CAFD0 with one level (no "half" arm) and x / y offsets.
  - The gauge table is one array `T315Gauge D_0036E060[16]` (was `[8]`; rows 0-7 func_00318DB0,
    8-11 func_00319220, 12-15 func_00319710, like D_0036CF10's rows in tu_002C2160); its fourth
    word is `dy` (was `pad`). Thresholds `int D_00398360[]`, `u8 D_00398380[]`, `int
    D_00398390[][2]` (func_00319220), `u8 D_00398338[]` / `D_00398340[]` / `D_00398348[]` /
    `D_00398350[]` (func_00319710) declared extern (tu_00300360's `.rodata` row - see batch 194's
    "Unit boundary"); `func_002D2890` declared as tu_002C2160.c does.
  - func_00319220: the template run gave 97.5% at once; then the last frame x + 0x16 as a reuse of
    `cy` (a later web; a dedicated `cx2` took the higher register) and the last row's y through
    an inline `t315_gy(y, r)` (in place, MWCC put the dy load first in the last `addu`) -> MATCH.
  - func_00319710: 99.0% at the first run (the template's natural form); `int cy2;` declared first
    put the two spilled row y's into the original's slots 0xD0 / 0xE0 -> MATCH.

- **Step 2, part 2: func_0031AA60 (0x5E0) PARKED at 97.6%** (`nonmatching/tu_00315390/
  func_0031AA60.c`, 9 runs): the round number drawn as digit sprites, the digits from double
  arithmetic.
  - `config/symbol_addrs.txt` names MWCC's double helpers: `litodp` 0x1256F8, `dpdiv` 0x125448,
    `dptoul` 0x1258D8, `dptoli` 0x1257B0 (found with `tools/od.sh` on a two-line test: MWCC emits
    exactly those `jal`s for `(u8)(a / pow(10.0, i - 1))` / `a % (int)pow(...)`). The build stays
    OK with the names (the asm's `jal`s are renamed, same bytes). `pow` is the stub
    func_00137068, declared in the unit.
  - Everything is exact but register names: the original gives the digit count n `a2` (ours `a1`)
    and the RGBAQ temporaries `a2 / a3` (ours `a1 / a2`), as if something lived in `a1` from
    n = 1 to the RGBAQ word with no instruction using it. The parked header lists the nine
    spellings tried and the next idea.
  - Prototype settled: `func_0031AA60(int a, int x, int y, int z, u8 alpha, int k)` (entry `sb
    t0`, as SceneMugenSel.c says); its caller func_0031B040 takes `u8 a` now and passes it on
    unmasked (both still MATCH; its callers in ScenePreBattle.c / tu_002BBF00.c pass 0x80).

- **Shared declarations of tu_00315390's functions (step 1's rule)**: `func_0031B090` with the
  definition's types in tu_002C2160.c (`u8 lv` for its `int lv`) -> its func_002C7EC0 89.3%, and
  in tu_002ED2E0.c (`int a` for its `u8 a`) -> func_002EFE30 98.6%: worse, so every unit keeps its
  local copy (reverted). `func_00317C40` / `func_00317F30`: ScenePreBattle.c passes ints in the
  definition's two pointer slots (`CpBuf *`, `u8 *`), tu_002ED2E0.c `void *` - a shared
  declaration needs casts at ScenePreBattle.c's calls; left local (same widths, no code depends
  on it). `func_0031DC50`: see step 1a (types.h keeps `u8 alpha`).

## Per-function table

| function | size | runs | what made it match |
| --- | --- | --- | --- |
| func_00319220 | 0x4F0 | 3 | template from func_00318DB0 / tu_002C2160.c's func_002CAA70; `cy = cx + 0x16` (later web) for the last frame x; the row-11 y as `t315_gy(y, 11)` (inline) |
| func_00319710 | 0x630 | 2 | template from func_002CAFD0 (one level, no half arm); `int cy2;` declared before `i, cx, cy, cy3` (spill slots) |
| func_0031AA60 | 0x5E0 | 9 | parked 97.6% (registers) |

Runs = compile runs of the function (each run compiles all its variants at once).

## Parked

- **func_0031AA60** 97.6% (11 bad), registers: n in a1 instead of a2, the two RGBAQ temporaries
  shifted by one register. Header of `nonmatching/tu_00315390/func_0031AA60.c`.
- tu_001BF8E0's two (func_001BFC90 95.4%, func_001C0380 93.1%) moved from staging, not retried
  (the queue's decision).

## New idioms (in guide §6 under "tu_00315390 ... promoted (batch 197)")

- The row-y sum through an inline with the row index gives the original's `addu` operand order
  where every in-place spelling puts the dy load first.
- A later web (`cy = cx + 0x16`) instead of a dedicated local for the value the original keeps in
  the lower register.
- Spilled locals: declare first the one in the higher stack slot.
- Double arithmetic: MWCC's runtime names `litodp` / `dpdiv` / `dptoul` / `dptoli` (now in
  `config/symbol_addrs.txt`), `pow` = func_00137068.
- `(int)alpha` in SCE_GS_SET_RGBAQ for a u8 that the original sign-extends before the shift.
- Guide headers table: `include/tu_001652F0.h` (new).

## What remains

- **tu_00315390** (26 of 33 C): func_0031AA60 parked 97.6%; asm 0x315430 (0x6C0), 0x315AF0
  (0x720), 0x317500 (0x740, func_00317440's body: the record card, "%d", D_0036E230),
  0x3183B0 (0x7A0, the body of 0x318B50 / 0x318C70), 0x31A050 (0x880, reads D_0036DFE0 like
  func_0031A8D0), 0x31B3D0 (0x1DA0, the level plate's text). Suggested next: 0x317500 with
  func_00316E10 / func_00317C40 as the template, then 0x3183B0 and 0x31A050.
- **tu_001BF8E0** (15 of 20 C): asm func_001C0930 (0xB40, jump table jtbl_00377DD0 -> the unit's
  `.rodata` column 0x377DD0-0x377DF0 when it becomes C), func_001C1F90 (0x7E0, the battle-start
  set-up, called only by func_001C32E0 - static candidate), func_001C2770 (0xAF0); parked
  func_001BFC90 / func_001C0380.

## For the next review

- func_0031AA60: the a1 "phantom" (a register avoided with no visible user) is a new class - one
  more look with a fresh idea, or a study item if it appears elsewhere.
- `config/symbol_addrs.txt` now names four libc double helpers; any C that uses double math
  links against them (tu_00313FD0 calls pow too).
- `config/file_map.csv`: the `.bss` row 0x4E5BE0 is `tu_001BF8E0` now (batch 198's evidence).
- The prototype-sharing rule left all candidates local in this batch (func_0031DC50 types.h
  u8, func_0031B090, func_00317C40 / func_00317F30, func_001BFC90, func_001C1E70): each needs a
  per-unit view type or a caller's width settled first; only func_001659B0 got a header.
