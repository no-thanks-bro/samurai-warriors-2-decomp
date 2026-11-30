# Batch 87: MiniMap promoted; ScenePreBattle / StatePreBattle / SceneCharaSel templates (real build)

**Summary (part 1).** `staging/MiniMap.c` -> `src/MiniMap.c` (promote.py, row
`MiniMap,c,0x218550-0x21DBE0,0x37BD78-0x37BD90,,` between tu_002179F0 and im_main): **+18
functions, 0x2150 = 8,528 bytes, OK at the first build** (the boundary 0x218550-0x21DBE0 holds;
the 10-byte "MiniMap.c" literal from C with the rodata range). func_0021A820 parked (97.5%,
`nonmatching/MiniMap/func_0021A820.c`, not retried). Progress after part 1: 22.044% (1487
functions, 65 C units).

## Part 1: the promotion

- `config/units.csv`: the row above; `configure.py` + `tools/promote.py MiniMap` (25 entries, 18 C,
  7 INCLUDE_ASM, order checked), `staging/nonmatching/MiniMap/func_0021A820.c` ->
  `nonmatching/MiniMap/` (re-run line updated to `src/MiniMap.c`), `staging/MiniMap.c` deleted.
  `mwcc_try.py --data`: 18/18 MATCH, data OK; `ninja`: OK.
- **D_004C7844 / D_004E2FA8 (main-session decision applied)**: the next symbols in the data layout
  are 4 bytes away for both (D_004C7848, D_004E2FAC), and a 4-byte sized extern would be
  gp-relative (<= 8 bytes), so the distance gives no usable size: the notes' `[4]` it is.
  types.h now has `Info64 *D_004C7844[4]` and `int D_004E2FA8[4]`. `tools/harness_all.py`: 65
  units, bad 0 before and after; `tools/check_parked.sh`: the 82 lines identical before and after
  (diff empty). So the types.h declarations are the sized ones and MiniMap.c's rename around
  `#include "types.h"` (and its two local sized externs) is gone.
- **func_0021DA50**: new `include/MiniMap.h` with `void func_0021DA50(f32 dt)`; StateBattle.c's
  func_001D9300 now calls `func_0021DA50(dt)` and still MATCHES (32/32), so the header has the
  `f32 dt` prototype. MiniMap.h also has func_00218550 (tu_00196E60.c dropped its extern),
  func_00219AA0, func_0021CB20, func_0021CBC0, func_0021DB60 (StateBattle.c dropped its four local
  copies). MiniMap.c includes it.
- Header moves from the promotion list, point 5 (each: harness_all bad 0, check_parked identical):
  `u64 func_001077D0(void *, int x6)` -> types.h (cmnparts.c, ModelManager.c, MiniMap.c had
  copies); the stage object list tables D_0039B550 / D_0039BE40 / D_0039BE60 / D_0036FF30 /
  D_00370030 -> types.h after `StageHdrEnt` (Field.c, MiniMap.c had copies). Not done (optional
  in the list): naming StageHdrEnt's `pad0[8]` and sharing `MnMap` with the other units' views.
- `config/file_map.csv`: MiniMap .text 0x218550-0x21DBE0 (tu_00218550 and tu_0021DAA0 rows gone),
  tu_0021DBB0 -> `tu_0021DBE0` 0x21DBE0-0x21DFD0; .bss tu_00217F50 ends / MiniMap starts at
  0x58DBA0. The .rodata row 0x37BD6C-0x37BD90 stays (the colour bytes 0x37BD6C.. are the asm
  func_0021B470's, still MiniMap's). `config/functions.csv`: tu_name of 0x218550 / 0x21DAA0 /
  0x21DB60 / 0x21DBB0 -> MiniMap.c, 0x21DBE0 -> tu_0021DBE0 (funcasm `--unit`, refs.py read it).
  configure no longer prints the "not a unit boundary" note; the build is OK with the new map.
- Guide: §6 block "MiniMap (batch 86 ...; promoted in batch 87)" with the 18 idioms; headers table
  (types.h row, new MiniMap.h row).

## Part 2: ScenePreBattle func_002D7E80 (0x1190) MATCH

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2D7E80 | 0x1190 | 10 | template (`scratch_b87/`, not kept); first compile 83.2% (318 bad). Run 2: the in-rect stage test through types.h `stg_cur()` (the sibling's `pb_stage` reads the f4318 member, this one D_004E2DC8) and `func_002D2CF0(u, q); pp = q;` (262 bad). Run 3 (144 versions): block locals u / v per sprite in the original's load order (VU, UV, VU, VU) and the icon table declared first (115 bad). Run 5: sprite 4 with a block-local j (8 bad). Run 6: `in = pb_inrect_s(p); fl = D_004E2FC3[0]; if (in && fl)` (2 bad). Run 10: sprite 4's texture written out in both func_00107040 calls (no tex local) - MATCH |

- Shape: kind window + centred name (`w = 16.0f * D_00361E88[0][id + 0x297] / 20.0f`, the
  cmnparts func_001B0D90 form), scroll bar `func_001A8860` (new local prototype, 10 ints, widths
  from its entry code) when the kind has more than 11 units, up to 11 name rows, the map marker
  of unit p2 (sibling 0x2D7320's code with a real `jal func_002CEE80`), then four icons from the
  .data table D_0036D550 (`PbPos4`, 4 x {u, v, texture - 0x3F53}) chosen by the .sdata byte rows
  D_0039C1B8 / D_0039C1C0 [p3][0..1] (`PbB6`, MWCC's byte-pair copy loop through `*(PbB6 *)`).
- Header move: `extern u8 *D_00361E88[]` (the glyph width table) cmnparts.c -> cmnparts.h
  (ScenePreBattle.c needs it too). harness_all bad 0, check_parked unchanged, ninja OK.
- New externs local to ScenePreBattle.c: D_0037E520 (.rodata char * table, another unit's),
  D_0038EBC8 (.rodata format string, this unit's but outside its C range 0x38EB40-0x38EBA0),
  D_004E2FBE (.bss u8[]), D_0039C1B8 / D_0039C1C0 (`u8 [6]`, gp-relative), D_0036D550 (int []).
  The prototype of func_002D7E80 stays `(..., int p3, int g)`: the caller stores the int p3
  unmasked; the callee's `lbu` comes from `(u8)p3` / `(u8)g`.

## Part 3: StatePreBattle func_002345D0 (0x7E0) MATCH

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2345D0 | 0x7E0 | 11 | template; first compile 96.0% (30 bad; one run lost to a dropped `break`). The prototypes of the ScenePreBattle draws: `void *p2` / `u8 *p5` for func_002D9B60 and `void *` for func_002DA820's second parameter (the `(int)` casts were evaluated first), `u8 p3` for func_002DA990 (two byte arguments to int parameters both loaded first; the original loads only p4's first) - 4 bad; page 9's compare `int m = *(volatile int *)&SPGS->f43D0[p].f0; if (D_00598C50[D_00598C74[0]] == m)` - MATCH (runs 4-11 on that one `bne` operand order; list in guide §6 "Batch 87") |

- Shape: header panel (func_002D1EF0) and three GS packets; outside game mode 2 func_0034CB00 /
  func_0034C1E0 (`D_00598C84[0] = func_0034C1E0() || D_00598C84[0];`), func_00196040, the map
  (func_002D48F0 / func_002D3850 between func_00205D80 / 0x205DC0, their two arguments as locals
  initialised at the top: the original computes them first into s1 / s2); the page panel
  (switch 1, 11 cases), func_002D13E0, the help line (switch 2, `func_001AD6D0(D_00388EC0[0x11C ..
  0x137], 0x80, 1)` as SPB_MSG; page 8 uses func_00232580's SPB_CNT / SPB_CNTV / spb_on / SPB_HAS
  with `spb_on(..) == 1` - the original compares with the a2 = 1 of the call). `int c =
  SPGS->pl[p].chara` first (loaded before the C88 test).
- units.csv: StatePreBattle rodata 0x37C0A0-0x37C0F0 -> **0x37C0A0-0x37C150** (jtbl_0037C0F0 and
  jtbl_0037C120 from C; `--data` 4 items OK; `tools/rodata_range.py StatePreBattle` printed
  0x37C0A0-0x389358 because the message table's folded labels D_00389338.. count as "ok" - the
  known batch 81 problem, worth a fix: it should stop at the first SHARED item).
- Headers: ScenePreBattle.h gets the 15 draws (incomplete tags; PbSel got the tag `struct PbSel`);
  their definitions in ScenePreBattle.c changed types without a code change: func_002D9B60(..,
  void *p2, .., u8 *p5) (casts at its func_002D6610 call), func_002DA820(.., void *unused, ..),
  func_002DA990(.., u8 p3, ..) and so func_002D7E80(.., u8 p3, ..) (with an int p3 in 0x2D7E80,
  func_002DA990 got an `andi`). tu_002BBF00.c's func_002C0490 (declared func_002DA990 as `void
  (void)`, a conflict with the header) is now `(int p0, u8 p1, u8 p2, u8 p3, int p4, struct PbTeam
  *t) { func_002DA990(p0, .., t); ... }` - MATCH (int parameters add masks). types.h:
  func_00205D80 / func_00205DC0 (from ScenePreBattle.c's list); Stage.h: func_00196040.
  StatePreBattle.c's own list: func_0034CB00 / func_0034C1E0 (asm), externs D_00598ADC,
  D_00598AFC, D_00598C6C. harness_all bad 0, check_parked unchanged, ninja OK.
