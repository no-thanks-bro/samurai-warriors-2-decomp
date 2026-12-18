# Batch 247 (real build): promote the four staging files of batch 248

## Summary

Queue item 247, in the item's order (a commit after each promotion).

- **tu_002105B0** (0x2105B0-0x210B60; the file map's row tu_00210220 split at 0x2105B0 and
  joined with tu_002106E0): 15/15 C, sha1 OK at the first build. `include/tu_002105B0.h` new
  (the definitions' types; tu_00204B00.c keeps its local view).

## Promotion 1: tu_002105B0

- `config/units.csv`: `tu_002105B0,c,0x2105B0-0x210B60,,,` after tu_0020A1F0.
  `config/file_map.csv`: the `.text` row tu_00210220 is 0x210220-0x2105B0 (1 function), the
  row tu_002106E0 became tu_002105B0 0x2105B0-0x210B60 (15 functions); `config/functions.csv`:
  tu_name of the 15 functions is tu_002105B0.
- configure + `tools/promote.py tu_002105B0`: 15/15 C, `--data` 15/15, no `LABELS:`; `ninja`
  sha1 OK at the first build. Statics as the staging file had them (func_002106E0 / 0x210780 /
  0x210890 / 0x210960); `tools/static_scan.py tu_002105B0` (staging file deleted first): no
  further candidate.
- **Prototypes (decision 1)**: first the definitions' widths in the users' local copies:
  `u16 id` for func_00210650 / 0670 / 0690 (StgTexture.c, tu_00300360.c, tu_00212E40.h had
  `int id`) and func_002106B0 (tu_0024EDC0.c, tu_00300360.c, tu_00332E20.c), `u8` return of
  func_002105B0 (tu_00204B00.c, tu_002081B0.c had `int`). One unit changed:
  **tu_00204B00 func_00207F70 98.4%** - it writes `(u8)func_002105B0(id, k)` and the original
  keeps that `andi`, which a `u8` return drops. So tu_00204B00.c keeps its `int` copy (and its
  `T204Mdl *` copies of func_002105D0 / 05F0 / 0610 / 0630) and does not include the header.
- `include/tu_002105B0.h` (new): all 11 global functions with the definitions' types, the
  model record as the incomplete `typedef struct T210Mdl T210Mdl` (the unit defines
  `struct T210Mdl {..}`). StgTexture.c, tu_00300360.c, tu_002081B0.c, tu_0024EDC0.c and
  tu_00196E60.c include it and dropped their copies; `tu_00212E40.h` includes it instead of its
  two lines (tu_00211C00.c / tu_00212E40.c); tu_00196E60.c casts at its call
  `func_00210A30((u8 *)h->p[1], (u32 *)h->p[3])` (it had `(u32, u32)`); tu_00332E20.c keeps its
  own `T33Vec *` view of func_002106B0 (now `u16 id`). `tools/harness_all.py` 165 units bad 0,
  `tools/check_parked.sh` identical to the run before (228 files, two parked files' copies -
  nonmatching/StgTexture/func_001FCB90.c, nonmatching/tu_00204B00/func_00205150.c - took the
  `u16 id` too, scores unchanged); `ninja` sha1 OK.

## Promotion 2: func_00210220 joins tu_0020A1F0.c

- `config/units.csv`: `tu_0020A1F0,c,0x20A1F0-0x2105B0,0x37BC30-0x37BCF0,,` (was -0x210220).
  `config/file_map.csv`: the `.text` row tu_00210220 (0x210220-0x2105B0 after promotion 1)
  joined tu_0020A1F0's row (67 funcs, the evidence column says why); `config/functions.csv`:
  func_00210220's tu_name is tu_0020A1F0.
- **T20AE got the staging file's fields directly** (decision 2's first form): `u16 f8C` /
  `f32 f90` in the old `pad8A` (now `pad8A[2]`, `pad8E[2]`, `pad94[4]`), and the walker as
  an anonymous union at 0x38, `union { T20AXZ f38; T20ANav nav; }` (`T20ANav` = 0x30 bytes,
  tu_00236970.c's TuNav; the old `pad40` is inside it). `--data` with the new struct alone:
  61/61, the same as before; with func_00210220 appended (as the file's last function, its
  `n = &e->f38` written `n = &e->nav`): **62/62**, no `LABELS:`.
- The staging file's helpers: t20a_rand / t20a_stop are the file's own (same text); its
  `inline` t21_min / t21_max became `static inline` t20a_min / t20a_max (effect.c's fx_min
  form) - same code. Prototypes of func_00239890 / 9920 / 9DD0 (tu_00236970.c, on
  `T20ANav *` / `T20AXZ *`; the definitions take TuNav / XY8) in the "other units" list;
  func_00210220 moved to the unit's own list.
- configure: no warning; `ninja` sha1 OK at the first build. `tools/static_scan.py
  tu_0020A1F0` (staging file deleted first): no candidate (func_00210220 has callers in
  tu_00240CE0 / tu_002413E0 / tu_002F5C40, each with its own entry view - their comments now
  name tu_0020A1F0.c). harness_all 165 bad 0, check_parked identical.
