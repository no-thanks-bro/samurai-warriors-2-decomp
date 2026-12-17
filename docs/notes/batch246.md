# Batch 246 (harness only): the rows before saveload.c, 0x31D9C0-0x31FC30

## Summary

Queue item 246: the eight asm rows between src/tu_0030BFF0.c and src/saveload.c. Four
staging files, 25 of 29 functions MATCH (`tools/mwcc_try.py --data -I <scratch>/inc`, clean,
no LABELS lines), 2 parked, 2 not attempted:

| file | rows | functions | MATCH | parked | asm (not tried) |
|---|---|---|---|---|---|
| staging/tu_0031D9C0.c | tu_0031D9C0 | 2 | 1 | 1 (84.7%) | - |
| staging/tu_0031DDD0.c | tu_0031DDD0, tu_0031DFC0, tu_0031E250, tu_0031E7F0 | 14 | 14 | - | - |
| staging/tu_0031EF00.c | tu_0031EF00 | 9 | 6 | 1 (77.7%) | 2 |
| staging/tu_0031FBB0.c | tu_0031FBB0 | 4 | 4 | - | - |

The item is partly wrong: **BriefingCmnParts.c is already a C unit** (config/units.csv
`BriefingCmnParts,c,0x31DD00-0x31DDD0,0x398B80-0x398BA0,,`, 3/3 since batch 2), so the
eight rows are seven asm rows plus that C unit, and no staging file was written for it.
Its `__FILE__` literal (0x398B80) and `.bss` word are its own; nothing suggests that it
reaches past 0x31DDD0 or starts before 0x31DD00 (see "Unit boundary").

`tools/loop_guards.py`: 0 constant-init guards in all seven rows.

## Per-function table

### staging/tu_0031D9C0.c (icon sprite of pack D_004E3078)

| function | size | result | note |
|---|---|---|---|
| func_0031D9C0 | 0x290 | parked 84.7% | the sprite words of icon i of table D_00398940 |
| func_0031DC50 | 0xB0 | MATCH | icon 0x3F6D: packet, func_0031D9C0, func_00105A20 |

### staging/tu_0031DDD0.c (battle sound sources and events)

| function | row | result | note |
|---|---|---|---|
| func_0031DDD0 | DDD0 | MATCH | number of sound ids of a map cell (FldInfo + 0x20, 0xFFFF ends, max 2) |
| func_0031DE70 | DDD0 | MATCH | sound id k of a cell |
| func_0031DEE0 | DDD0 | MATCH | StageHdr + 0x68 (number of sources) |
| func_0031DEF0 | DDD0 | MATCH | source k: cell * 500 + 250 to a world point, its id |
| func_0031DF80 | DDD0 | MATCH | BGM volume back (func_0017C2C0(D_004E18F2)), D_004C9528 &= ~0x10 |
| func_0031DFC0 | DFC0 | MATCH | the opening event of player 1 (and 2) |
| func_0031E100 | DFC0 | MATCH | once per battle: the opening event ids (D_004CA838) by D_004E2F80 |
| func_0031E250 | E250 | MATCH | static: a stage's own message set (switch on stg_cur()) |
| func_0031E600 | E250 | MATCH | unit k's event (table D_004CA8AC[0] + 0x42 per person) |
| func_0031E7F0 | E7F0 | MATCH | an event of a person record at a point |
| func_0031E9A0 | E7F0 | MATCH | the stage's event (0x5C + stage) |
| func_0031EAC0 | E7F0 | MATCH | the same without a person |
| func_0031EB40 | E7F0 | MATCH | func_00216DB0 |
| func_0031EB60 | E7F0 | MATCH | marks the battle's event sets (jump table jtbl_00398BA0) |

### staging/tu_0031EF00.c (the special battle objects, records 0x239..0x23B)

| function | size | result | note |
|---|---|---|---|
| func_0031EF00 | 0x198 | MATCH | turn toward an angle, 0.75 degrees a frame |
| func_0031F0A0 | 0x1F0 | asm, not tried | 0x23B object: random point of D_00398BC0, vu0Normalize, func_00303D30 |
| func_0031F290 | 0x70 | MATCH | 0x23A object's step |
| func_0031F300 | 0x2B0 | parked 77.7% | moves the unit toward its goal |
| func_0031F5B0 | 0x88 | MATCH | object-action id 0x21 / 0x22 |
| func_0031F640 | 0x160 | MATCH | 0x239 object's step |
| func_0031F7A0 | 0x190 | asm, not tried | VU0 `vcallms 0x30` (atan), calls func_0031EF00 / func_0031F300 |
| func_0031F930 | 0x1D0 | MATCH | places an object (tu_001BF8E0.c) |
| func_0031FB00 | 0xAC | MATCH | per-frame step, switch on the record |

### staging/tu_0031FBB0.c (saveload.c's callbacks)

func_0031FBB0, func_0031FBE0, func_0031FC10, func_0031FC20: MATCH (4/4). The four are the
`f94` callbacks of saveload.c's SaveLoad object (src/saveload.c lines 454, 644, 1404, 1420).

## Parked

- func_0031D9C0 (staging/nonmatching/tu_0031D9C0/func_0031D9C0.c, 84.7%): the RGBAQ / UV
  words of the packet - the original stores p[4] before p[5] but loads the icon's v before
  that store; one order gives the loads, the other the stores. 11 runs and the full
  pragma sweep; the header lists the forms tried and two untried leads.
- func_0031F300 (staging/nonmatching/tu_0031EF00/func_0031F300.c, 77.7%): registers only
  in the faithful version (`local_c`, 49.7% because every register differs): the original
  keeps `c = e->f14` in a1 with a copy in a0 from the top. 8 runs and the pragma sweep.

## New idioms (for guide §6 at the promotion)

- **ev_config.c's state as one struct, not its splat labels**: after
  `D_0058D360.f323[D_0058D360.f325] = v;` the original reads f325 again (the store may
  alias it); with separate `extern u8 D_0058D683[], D_0058D685[];` MWCC keeps f325 in a
  register. A view of EvConfig (`TddEv`) fixed func_0031DFC0 / func_0031E600 /
  func_0031E7F0 / func_0031E9A0. The harness accepts `%lo(D_0058D360 + 0x325)` against the
  original's label D_0058D685.
- `vu0CopyVector(&slot, pos)` for the `lq a2 / sq a2` copy of a QVec (guide's rule seen
  again): the plain struct assignment gave `lq v0 / sq v0` and other registers.
- Two forms of the same inline in one file: the side setter with `if (pos != NULL)` (a
  Chara position; the original tests it) and without (a position on the stack: the
  original has no test, MWCC does not fold a local's address to non-null).
- **An entry address kept as `lui/addiu` base with small offsets** (`addiu v0, 0x5940;
  lw 0x68(v0); lw 0x14(v0)`): `TddE *const e = &D_004F5940[k];` inside an inline taking
  the index k; the non-const pointer folds entry 0 into `%lo(sym+0x68)` (entry 1 stays a
  base). The same `int *const ev = D_004CA838;` gave the original's s0 base in
  func_0031DFC0; in func_0031E100 it had to be **declared in a block** that starts where
  the original's `lui s0` sits (after the a / b loads), else it came first and took s2.
- The game-mode word read twice in one function: stg_cur() reads `D_004E2DC0[0]` and the
  cases of func_0031E250 read it again with `D_004DEAB0.f4310` (types.h already says so);
  with `D_004E2DC0[0]` in the cases MWCC reused stg_cur's load (t0) - 84.2% -> MATCH.
  func_0031F300 (parked) has the same second read.
- **Switch layout**: MWCC's compare chain tests the cases in reverse source order and lays
  the bodies out in source order. func_0031E250's chain 0x35, 0x4A, 0x48, 0x4F, 0x19, 0xC,
  0xB, 5, ... with bodies 0x3E-group first = source order `case 8 ... 0x3E`, `case 0 ...
  0x4D`, 5, 0xB, 0xC, 0x19 / 0x4F, 0x48, 0x4A, 0x35 (25.6% -> 84.2%). The same rule gave
  func_0031E600 (`case 1, 2, 3, 0, default`), func_0031F930 (`case 0x239, 0x23B`) and
  func_0031FB00 (`case 0x239, 0x23A, 0x23B`) at once.
- A table lookup whose pointer load comes before an unrelated byte store: an inline
  `tdd_kind(u32 p) { u8 *t = D_004CA8AC[0]; u32 n = p; if (p >= 0x1D) n = 0x1C; return
  t[n + 0x42]; }` (func_0031E600); the same lines written in the function, with or without
  a local t in any order, stayed at 94.3% (registers of the two loads swapped).
- Two halfwords copied through locals (`x = r->f00; y = r->f02; D.f31C = x; D.f31E = y;`)
  give the original's two loads before the two stores (func_0031E7F0); direct member
  copies load the second after the first store; a 4-byte struct copy is worse.
- A u16 array in a sub-struct reached through a pointer member: `TddFI *f = (TddFI
  *)r->f0; return f->ids[k];` is the original's `sll k, 1; addu k2, f; lhu 0x20`; the same
  expression without the local (or a cast of `pad20`) swaps the addu operands (2 bad).
  In the loop of func_0031DDD0 the view struct (not a cast of FldInfo's pad20) gave the
  `lhu 0x20(a1)` with the pointer stepping by 2.
- Declaring `int id;` before `Chara *c = e->f14;` gave the original's s0 / s1 pair in
  func_0031F930.
- `if (a) { if (b) return 0x21; return 0x22; } return 0x21;` (or any return form) is the
  original's `b join; li` in func_0031F5B0; one result variable merged the arms.
- Chara's flag byte 0x198 bit 5 (types.h names bits 0..3 and an unnamed 4-bit field): a
  view `TefBits` through `(u8 *)c + 0x198` matched (func_0031F640, func_0031F930).
- First angle wrap of func_0031EF00 `if (d > pi) d -= 2pi; else if (d < -pi) d += 2pi;`
  (= `c.le.s d, pi; bc1t`), the second one is vu0.h's wrap_h; `abs.s` through a volatile
  asm inline keeps the following `lui` after it.

## Promotion list: staging/tu_0031D9C0.c

- If it stays its own unit: `tu_0031D9C0,c,0x31D9C0-0x31DD00,,,` (rodata column empty while
  func_0031D9C0 is asm - `tools/rodata_range.py --staging`: no .rodata from C). When
  func_0031D9C0 matches, its table D_00398940 (0x398940-0x398B80, 36 records of 16 bytes)
  is the unit's .rodata. Most likely it is the tail of tu_0030BFF0.c instead (boundary
  below): then the row joins tu_0030BFF0 (`0x30BFF0-0x31DD00`).
- Linkage: func_0031DC50 global (seven C / asm callers). func_0031D9C0 global while asm;
  static once C (func_0031DC50 is its only caller).
- Prototypes: **disagreement** - types.h line 933 declares
  `void func_0031DC50(int i, int x, int y, int z, int k, u8 alpha);`, src/tu_0030BFF0.c
  renames it to `int alpha` (its func_00316210 passes an unmasked int), the staging file
  (no types.h) uses `int a`; the definition's own code has no `andi` at the entry, so
  `int` is right for the definition. A promotion that includes types.h must drop or
  change types.h's line (or keep tu_0030BFF0.c's #define trick).
- Data: extern `D_004E3078` (the pack), `D_00398940` (const table).

## Promotion list: staging/tu_0031DDD0.c

- `config/units.csv`: one row `tu_0031DDD0,c,0x31DDD0-0x31EF00,0x398BA0-0x398BC0,,` (the
  .rodata is the jump table of func_0031EB60's switch: `--data` reports
  `.rodata size 0x20 @ 0x398ba0 OK`; `tools/rodata_range.py --staging` says "no .rodata"
  because it counts only named data - the jump table is the compiler's). If the main
  session keeps the file map's rows instead, the file splits at the marked row borders
  (`======== row ... ========`) with the jump table in tu_0031E7F0's row.
- Linkage: func_0031E250 **static** (only func_0031E600 calls it, defined above it). All
  others global: callers in tu_002E9440 (DDD0, DE70), SeManager.c (DEE0, DEF0), tu_001DE8B0
  (DF80), StateBattle.c (DFC0, EAC0), sc_ctrl.c (E100, E9A0, EB40, EB60), tu_00343F40
  (E100), tu_00245B90 (E600, E7F0).
- Prototypes (definitions here): `u32 func_0031DDD0(u8 *c); u16 func_0031DE70(u8 *c, int
  k); int func_0031DEE0(void); void func_0031DEF0(int k, void *out, int *id); void
  func_0031DF80(void); void func_0031DFC0(int on); void func_0031E100(void); int
  func_0031E600(int which, int k); int func_0031E7F0(int which, TddRec *r, void *xz, int a,
  int b); void func_0031E9A0(TddRec *r, void *xz, u32 sub); void func_0031EAC0(void); void
  func_0031EB40(void); void func_0031EB60(u32 mode, int st);`
- Disagreements with C callers (none changes their code): SeManager.c
  `extern u32 func_0031DEE0(void); extern void func_0031DEF0(u32, SeEnt16 *, int *);`;
  sc_ctrl.c `void func_0031EB60(int a, int b);` (the definition compares `mode < 2`
  unsigned - u32 matched) and `void func_0031E9A0(UnitInfo *info, u8 *a, int b);` (UnitInfo
  and TddRec agree on byte 6, the person).
- The ev_config.c prototypes at the top are copied from its definitions (no header has
  them; include/ev_config.h could take them at the promotion).
- Data: all extern. ev_config.c's state is used through a local view `TddEv` of its
  EvConfig (`extern TddEv D_0058D360;`) - a unit that includes ev_config.c's own type must
  not see both declarations. sc_ctrl.c's `.bss` D_004CA838 (two ints, used only here),
  D_004CA8AC, D_004CA8C9, D_004C9528; D_004F5940 (= D_004E5BE0.e).

## Promotion list: staging/tu_0031EF00.c

- `config/units.csv`: `tu_0031EF00,c,0x31EF00-0x31FBB0,,,` while func_0031F0A0 is asm (its
  .rodata D_00398BC0, 0x398BC0-0x398C10, 10 float pairs, is the row's only data and stays
  in the asm data file; with func_0031F0A0 in C the column is `0x398BC0-0x398C10`).
- Linkage: func_0031F0A0, func_0031F290, func_0031F640 have func_0031FB00 as only caller,
  func_0031F300 only func_0031F7A0 - all could be static once their callers are C; kept
  global here (two are asm). Global for other units: func_0031F7A0, func_0031FB00
  (tu_0020A1F0.c), func_0031F930 (tu_001BF8E0.c).
- Prototypes: tu_0020A1F0.c `void func_0031F7A0(T20AE *e); void func_0031FB00(T20AE
  *e);`, tu_001BF8E0.c `void func_0031F930(T1BFE *e, QVec *pos, f32 dir);` agree (local
  views of the same entry). The file declares `func_0020D9B0 / D9E0 / DA00 / DA90` with
  its own TefE view (tu_0020A1F0.c: T20AE).
- Includes: types.h, macros.h, sc_ubase.h, vu0.h (vu0CopyVector, wrap_h), ObjAction.h
  (func_002BB340).

## Promotion list: staging/tu_0031FBB0.c

- Recommended: **join saveload.c** - put the four functions at the top of src/saveload.c
  and change its row to `saveload,c,0x31FBB0-0x323850,0x398D20-0x398E00,,`. Their only
  references are saveload.c's own `f94` assignments, and the row ends where saveload.c's
  first function (func_0031FC30) starts.
- Prototypes: saveload.c declares `void func_0031FBB0(); void func_0031FBE0(); void
  func_0031FC10(void); void func_0031FC20(void);` (lines 138-141) - the definitions take
  the SaveLoad object (`f94` is called with it): func_0031FBB0 / FBE0 store
  `s->f88`, func_0031FC20 stores `s->f70`, func_0031FC10 ignores it. At the join the
  `(void)` lines must become `(SaveLoad *s)` (the staging file uses a view `T31FBSl` of the
  same 0x98 layout). As its own unit: `tu_0031FBB0,c,0x31FBB0-0x31FC30,,,`.
- Data: extern D_004E18C5; callee func_001A60E0 (include/tu_001A1EB0.h has it).

## Unit boundary: tu_0031D9C0

- One file of its own here (0x31D9C0-0x31DD00), but **most likely the end of
  tu_0030BFF0.c**: func_0031DC50 draws icon 0x3F6D of the same pack D_004E3078 that
  tu_0030BFF0.c uses (ids 0x3F5A..0x3F77), with the same sprite form (tu_0030BFF0.c's
  T315_PX / PY / SY macros are this file's T31D_*); tu_0030BFF0.c already calls it (and
  renames its prototype to `int alpha`, see above); its table D_00398940 sits in the asm
  data file rodata_003986B0 right after tu_0030BFF0's .rodata row (which ends 0x3986B0;
  0x3986B0-0x398940 are used by tu_0030BFF0's own asm function func_003183B0 and by
  tu_002F9D10). Batch 194 noted the same. Not tested by joining (harness only).
- The end at 0x31DD00 is BriefingCmnParts.c's start (a C unit with its own literal).

## Unit boundary: BriefingCmnParts (already C)

- 0x31DD00-0x31DDD0 stands: its "BriefingCmnParts.c" literal (0x398B80) and .bss word are
  its own, and nothing after 0x31DDD0 uses them; func_0031DDD0 starts a different subject
  (map-cell sound sources) and none of the following functions reference its data.

## Unit boundary: tu_0031DDD0

- Written as **one file for four rows** (0x31DDD0-0x31EF00, 14 functions). Evidence
  (soft, from the code): the ev_config "side slot" request (person into f323[side],
  position into pos[side] at side index f325) is in rows DFC0, E250 and E7F0 (three
  rows); the BGM volume goes to 3/4 (`func_0017C2C0(D_004E18F2 * 3 / 4)`) in rows E250 and
  E7F0, and func_0031DF80 (row DDD0) is the one that restores it; D_004CA838 is used by
  row DFC0 only, the static func_0031E250 by row E250 only. None of the rows has data of
  its own except the jump table (row E7F0). The weakest link is func_0031DDD0..DEF0 (map
  sound sources for tu_002E9440 / SeManager) - they could be the end of another file;
  fallback = the file map's rows (the file is marked for that split).
- 14/14 MATCH as one file proves only that nothing in the code forbids the join (no
  static / order constraint crosses a row border except func_0031E250 -> func_0031E600,
  both in row E250).

## Unit boundary: tu_0031EF00

- One file = one row (0x31EF00-0x31FBB0): all nine functions work on the 0x239..0x23B
  battle objects through the same entry layout and call each other (FB00 -> 0A0 / 290 /
  640; 7A0 -> EF00 / 300; 300 -> EF00; 640 / 930 -> 5B0), and its .rodata D_00398BC0 is
  used only by func_0031F0A0. It does not join tu_0031DDD0 (no shared callee or data) or
  saveload.c.

## Unit boundary: tu_0031FBB0

- Joins saveload.c (see its promotion list): four tiny callbacks referenced only by
  saveload.c, directly before its first function. The four use no .rodata; saveload.c's
  own data begins with its "saveload.c" literal D_00398C10, right after tu_0031EF00's
  D_00398BC0 (its .rodata column starts at 0x398D20 only because 0x398C10-0x398D00 is still
  used by its parked asm, src/saveload.c line 13).

## What remains

- Parked: func_0031D9C0 84.7%, func_0031F300 77.7% (headers list tried / untried forms).
- Not attempted (session cap): func_0031F0A0 (0x1F0: LCG random at SPR 0x15C, D_00398BC0,
  vu0Normalize, func_00303D30 on D_0039C4F0 + 0xB50, func_002EB0E0 sound) and
  func_0031F7A0 (0x190: func_0020F9B0, switch on the record, VU0 `vcallms 0x30` atan).
  Both are `/* func_X: asm */` lines in staging/tu_0031EF00.c with prototypes above.

## For the next review

- **Boundary decisions needed**: (1) tu_0031D9C0 as the tail of tu_0030BFF0.c or a unit of
  its own; (2) tu_0031DDD0 as one unit of four rows or the file map's rows; (3)
  tu_0031FBB0 joined to saveload.c (recommended) or its own unit.
- The queue item's "none in config/units.csv" was wrong for BriefingCmnParts (C since
  batch 2).
- types.h's `u8 alpha` for func_0031DC50 against the definition's int (promotion list).
- `tools/rodata_range.py --staging` says "no .rodata" for tu_0031DDD0 although its switch
  emits the jump table 0x398BA0 (mwcc_try `--data` checks it): the tool ignores jump
  tables - worth a line in the tool or the guide.
- rodata_range.py failed once with "asm/ has no code for func_0031DC50" while another
  agent's configure rewrote asm/; it worked a minute later (as batch 244 saw).
