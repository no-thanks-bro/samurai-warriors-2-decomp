# Batch 189 (real build): promote tu_002C2160, then its large functions

## Summary

- **Step 1: tu_002C2160 promoted** from batch 188's staging file (+35 functions, 0x1B40 bytes):
  the file map's row 0x2C2160-0x2CDB80 as the main session decided, `config/units.csv` row
  `tu_002C2160,c,0x2C2160-0x2CDB80,0x38E8A0-0x38E900,,` between tu_002BBF00 and ScenePreBattle
  (`tools/rodata_range.py --staging` gave the same range: the two jump tables of func_002C4BC0 /
  func_002C4CB0). `tools/promote.py`, `--data` 35/35 with both tables `data OK`, ninja sha1 OK at
  the first build: **50.133% (3303 functions, 110 C units)**. The four parked files moved to
  `nonmatching/tu_002C2160/` (their "Re-run" lines point at `src/` now, scores unchanged).
- Linkage: `tools/static_scan.py tu_002C2160` (after the staging file was deleted - it counted as
  an outside user) listed 19 candidates, all 19 made static with `tools/make_static.py`; unit
  35/35, its four parked files unchanged, sha1 OK. func_002C7EC0 among them: its only caller is
  the asm func_002C8EA0 - batch 188 feared MWCC would drop a static function no C code calls; it
  does not (the build links and matches).
- Prototype conflicts (queue: shared declaration first, keep it only if nothing gets worse):
  - **func_002C2810**: one declaration with the definition's `int c` in the new
    `include/tu_002C2160.h` (StatePostBattle.c had `u8 c`: 16/16 still match with int).
    StatePostBattle.c and tu_0023C8C0.c include the header; it also carries func_002C9D70 and
    func_002CC990 (identical local copies dropped).
  - **func_0031B090** (tu_00315390, asm): `int a` / `int lv` in ScenePreBattle.c and
    tu_002ED2E0.c broke func_002D9010 (77.8%) and func_002EFE30 (98.6%); `u8 lv` here breaks
    func_002C7EC0 (89.3%). Each unit keeps its own local declaration.
  - `tools/harness_all.py`: 110 units, 0 bad; `tools/check_parked.sh`: 175 OK, every score equal
    to its header.
- Guide: §6 "tu_002C2160 promoted" (batch 188's idioms + the two findings above), the headers
  table row of `include/tu_002C2160.h`. Chore: the four empty untracked directories under
  `staging/nonmatching/` removed (tu_00212E40, tu_0025CDA0, tu_002E9440, tu_002F3C20).
- **Step 3 (tool fix)**: `tools/make_static.py` strips `/* */` and `//` comments from the headers
  before its `name\s*\(` header check. Test: a copy of Field.c with func_0018D520 made global
  again - the old script printed `HEADER: types.h` (the comment `func_0018D520 (batch 23)` in
  types.h), the new one prints no header; func_002C2810 / func_002C9D70 / func_002CC990 still
  print `HEADER: tu_002C2160.h` (real declarations).
- Step 2: see below.

## Step 2: the large functions

Each one as a `tools/gen_variants.py` template (in a git-ignored scratch folder), after a twin
search in `src/` (none of these four had a twin; ScenePreBattle.c's PB_SPRITE gave the
signature of func_002D2660 / func_002D2AC0, tu_002ED2E0.c the one of func_003126C0).

| function | size | runs | result |
|---|---|---|---|
| func_002C7B50 | 0x370 | 8 + pragma sweep | parked 97.3% (two if-join padding nops) |
| func_002C3610 | 0x480 | 5 | MATCH |
| func_002C2FA0 | 0x420 | 2 | MATCH |
| func_002CD120 | 0x4B0 | 2 | MATCH |
| func_002CA5A0 | 0x4D0 | 2 | MATCH |

- **func_002C7B50** (the item page): taken first as the queue said; parked at 97.3% in
  `nonmatching/tu_002C2160/func_002C7B50.c` (its header lists every spelling tried). The only
  difference is `sel = (i == row) && (g == 3)`: the original's value form (xor / sltiu / beqz /
  xori / sltiu) comes out only as `sel = i == row; if (sel) sel = g == 3;`, and MWCC pads that
  if's join label (+ the next label). The pragma sweep (232 versions) moves nothing.
- **func_002C3610** (one item record: frame, name, count, icon, the eight slots): the u64 local
  that is passed on is loaded with `ld` only when the callee's parameter is `u64` (func_00313350 /
  func_00313740 / the unit's func_002C33C0 / 0x2C35D0 changed to `u64 pk`); `id` as an int local
  used in one arm only (the other arm reads `it->id` again: no re-mask); the second slot loop
  counts with its own `u8 j`. Now static (only the asm func_002C7B50 calls it).
- **func_002C2FA0** (the result pages' background, FPU): `x = 0.1f * e; x = 512.0f - (x -
  512.0f * (int)(x / 512.0f));` gives the original's div / trunc / adda / msub; `u64 h` declared
  after `t[6]` and `i` gets s3 (two of six orders match). e converted signed (`int e`), while
  StatePostBattle.c's prototype says `u32 e` - left as it is (its caller matches).
- **func_002CD120** (the result line: three conditions from limit tables, then sprintf of
  messages 0x20A-0x20D with "%s%s\n" / "%s%s"): a switch of three cases; `if (a >= T[i]) f = 1;
  break;` (the exit block outside the loop re-reads T[i] by index, as the original does); the
  message loaded into a local before the `?:` of the format puts its lw first. Mode 2 compares a
  with D_0038E570, not D_0038E550 - the original does. Now static (only the asm func_002CD5D0).
- **func_002CA5A0** (the counters of a result page, tu_002BBF00.c's caller): first try 95.7%,
  then the declaration order alone: `u8 v` first, yo1 before xo1, yo2 before xo2 (registers fp /
  s6 and the stack slots of the spilled v / xo2 / yo2). func_0030C040 takes nine ints (t3 and the
  stack word both 0x14).

## For the next review

- (filled at the end)
