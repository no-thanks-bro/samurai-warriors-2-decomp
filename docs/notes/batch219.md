# Batch 219 (real build): the rows 0x30BFF0-0x310490 join tu_00310490's unit (now tu_0030BFF0)

## Summary

Queue item 219. (in progress - steps 1, 2 and 5(a) committed)

## Step 1: the merge alone

- `config/units.csv`: `tu_0030BFF0,c,0x30BFF0-0x31D9C0,0x398410-0x3986B0,,0x39C294-0x39C298` in
  place of `tu_00310490,c,0x310490-0x31D9C0,...` (same place: after tu_00300360).
- `config/file_map.csv`: the ten `.text` rows tu_0030BFF0 .. tu_00310000 (0x30BFF0-0x310490) and
  tu_00310490 (0x310490-0x31D9C0) joined into one row tu_0030BFF0 0x30BFF0-0x31D9C0 (109 funcs);
  the data rows renamed tu_0030BFF0: `.data` 0x36DFE0-0x36E280, `.rodata` 0x398410-0x398940,
  `.sdata` 0x39C290-0x39C294 (was tu_0030D340) and 0x39C294-0x39C2A0, `.bss` 0x5EC590-0x5EC5DC
  (was tu_0030C0C0). tu_0030B0B0 stays a row of its own (batch 218, "Unit boundary").
- `config/functions.csv`: tu_name of the 109 functions 0x30BFF0-0x31D9C0 set to tu_0030BFF0.
- `git mv`: `src/tu_00310490.c` -> `src/tu_0030BFF0.c` (INCLUDE_ASM paths renamed, 31
  `INCLUDE_ASM("asm/nonmatchings/tu_0030BFF0", ...)` lines in front of func_00310490),
  `nonmatching/tu_00310490/` -> `nonmatching/tu_0030BFF0/` (func_00315430.c, its re-run line),
  `include/tu_00310490.h` -> `include/tu_0030BFF0.h` (guard renamed; StatePostBattle.c,
  StatePreBattle.c, StateShop.c and the unit include the new name). `config/symbol_addrs.txt`:
  one comment.
- configure + ninja: **sha1 OK at the first build**, progress unchanged (59.772%, 3607
  functions). `tools/check_parked.sh nonmatching/tu_0030BFF0`: func_00315430 80.9% as before.

## Step 2: the promotion of staging/tu_0030BFF0.c

Done with a script (`scratch_b219/step2.py`, a one-off text merge, not kept):

- Head: the staging types `TbfPad` / `TbfGsPad` + `TBF_PAD`, `TbfIdx`, `TbfBlink`, `TbfBss`,
  `TbfIcon` in front of the unit's types; the externs `D_003983F0` (`TbfIcon[]`), `D_005EC590`
  (`TbfBss`) in front of the unit's externs. `T315_PX` / `T315_PY` / `T315_SY`: the unit's copy
  only (the same text).
- Dropped from the unit's prototype list (the definitions now come first): func_0030FF00 (same
  type), `void func_0030D170();` (the definition is K&R: func_00315AF0 / 0x316210 still call it
  with seven / eight arguments - compiles, MATCH), and the two that contradicted the definitions
  - `void func_0030C040(int slot, int kind, ... int e)` (definition: `..., int pri, u32 w, u32 h`;
  the ten calls pass `0x14, 0x14` - no change) and `int func_0030C090(int o, int n)` (definition:
  `char *`; no C caller; the parked func_00315430 passes it to sprintf - its score unchanged).
- The 31 `INCLUDE_ASM` lines replaced by the staging file's functions as they were, with the
  helpers tbf_sl / tbf_slc / tbf_g4 and the macros TBF_BAR / TBF_3H at their places (one copy).
  func_0030C330 keeps its `#pragma push` / `opt_dead_assignments off` / `pop` (its comment says
  it is the pragma sweep's form).
- Harness: **107 / 107 MATCH** with `--data` at the first run, every data item OK.
- `staging/tu_0030BFF0.c` deleted (`git rm`), nothing in `staging/nonmatching/` for it.

### Data from C

- `tools/rodata_range.py tu_0030BFF0`: 0x398410-0x3986B0, the column as it was (the front's
  functions use no `.rodata` of the unit's row; the glyph strings D_003983B0 .. D_003983E8 and
  the shared icon table D_003983F0 lie in tu_00300360's row before it and stay asm data:
  D_003983F0 has six users in other units, so the stretch 0x3983B0-0x398410 cannot be C).
- **`.data` 0x36E160-0x36E1A0** (new column): `tools/users.py`: D_0036E160 only func_0030C040,
  D_0036E180 only func_0030C090. Defined in address order: `void (*D_0036E160[8])(...) =
  {func_001AC430, ...}` (the eight tu_001AABA0 icon draws; the unit includes `tu_001AABA0.h`
  now) and `char *D_0036E180[8] = {D_003983B0, ...}` (externs of the eight string labels). The
  rest of the `.data` row (0x36DFE0-0x36E160, 0x36E1A0-0x36E280) stays asm data (func_0031B3D0 /
  func_00315430 are asm and read some of it).
- **`.sdata` 0x39C290-0x39C298** (was 0x39C294-0x39C298): `u8 D_0039C290[4] = {0x80, 0x80, 0x80,
  0x00};` at the head (users: func_0030DBC0 / 0x30E9A0 only), then func_003126C0's template.
- `config/units.csv`: `tu_0030BFF0,c,0x30BFF0-0x31D9C0,0x398410-0x3986B0,0x36E160-0x36E1A0,0x39C290-0x39C298`.
- configure + ninja: **sha1 OK at the first build**; progress 59.772% -> 60.565% (3607 -> 3638
  functions).

### Linkage

- `tools/static_scan.py tu_0030BFF0` (after deleting the staging file): 2 candidates.
  func_0030FF00 made static (`tools/make_static.py`; its only caller is func_00316210 since the
  merge); func_00312030 stays global (batch 212: static gives func_00312670 84.2%). The ten
  static functions of batch 218 came in static.
- `tools/harness_all.py`: 124 units, 0 bad. `tools/check_parked.sh`: 196 OK, 0 BROKEN, every
  score = its header (MATCH 2 = Stage's two known ones); func_00315430 80.9% as before.

## Step 5(a): one shared declaration (include/tu_0030BFF0.h)

Script `scratch_b219/hdr.py` (one-off). The header now declares, with the definitions' types,
the unit's functions that other C units declared locally (the queue's list and the front's):

- Incomplete types, layouts in the unit (the T310Pl pattern; the unit's `typedef struct {...}
  X;` became `struct X {...};`): `T310Val` (the ten values), `TbfBlink` (a blink object),
  `T310Vtx` (a line end); `struct CpBuf;` for func_003132F0. The header includes `types.h`
  (TexInfo).
- func_0030C040 / **`char *func_0030C090`** (tu_002C2160.c had `(int slot, int kind, ... int
  e)` and an `int` return: its 30 calls pass `0x14, 0x14` and the string goes to sprintf - same
  code), func_0030C160 / 0x30C190 (`TbfBlink *`; ScenePreBattle.c casts `(TbfBlink *)W.f30C` at 9
  calls, tu_002C2160.c `(TbfBlink *)&W.b1` at 2), func_0030C2E0, func_0030C740 (tu_002F9D10.c,
  tu_002BBF00.c - item 223's tu_0034D1E0 can use it), func_0030E3D0, func_00310490 / 0x310830
  (`T310Val *`; StatePostBattle.c casts its `u8 f4C[0x28]` / `u8 f24[0x28]`, tu_002C2160.c its
  `T2C2Lv` at 4 calls), func_00311E40 (as before), func_003132F0 (`TexInfo *`, `struct CpBuf *`)
  / 0x313350 / 0x313740 (`TexInfo *t`; tu_002C2160.c had `void *`), func_00313BB0 (`T310Vtx *`;
  tu_002F9D10.c casts its T2F9Vtx), func_0031B090.
- Includes it now: tu_002C2160.c, ScenePreBattle.c, tu_002F9D10.c, tu_002BBF00.c (and as before
  StatePostBattle.c, StatePreBattle.c, StateShop.c); their local copies are gone.
- **tu_002ED2E0.c keeps its local copies** (func_0031B090 with `u8 a`, func_0030E3D0) and does
  not include the header: with the definition's `int a` its func_002EFE30 falls to 98.6% (3 bad)
  - the declaration's note says so.
- `tools/harness_all.py`: 124 units, 0 bad; `tools/check_parked.sh`: 196 OK, 0 BROKEN, every
  score = its header. Guide: the header table row of `include/tu_0030BFF0.h`.
- Not touched: the many other local copies of the unit's 0x310490+ functions in tu_002C2160.c /
  tu_002ED2E0.c / tu_002F9D10.c (func_003126C0, func_00312670, func_00313010, func_003150C0,
  func_00316E10, ...: other view types, not in the queue's list); types.h's func_0030C0C0 ..
  func_00310390 / func_00310BC0 / func_00311EE0 / 0x311F70 (same types as the definitions).
