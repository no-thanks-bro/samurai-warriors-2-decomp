# Batch 182 (harness only): tu_002081B0, tu_002ECBE0 and tu_001F5F00 from scratch (staging)

## Summary

Three units written from scratch in `staging/` with the harness (`tools/mwcc_try.py`),
nothing promoted. The two of the queue item are complete; the third (the item's "if budget
is left") has 10 of 11 matching and one parked:

| unit | file | C (match) | parked | asm left |
|---|---|---|---|---|
| tu_002081B0 (0x2081B0-0x208760, 11 functions, 0x5B0 bytes) | `staging/tu_002081B0.c` | 11 | 0 | 0 |
| tu_002ECBE0 (0x2ECBE0-0x2ED2E0, 6 functions, 0x700 bytes) | `staging/tu_002ECBE0.c` | 6 | 0 | 0 |
| tu_001F5F00 (0x1F5F00-0x1F6F20, 11 functions, 0x1020 bytes) | `staging/tu_001F5F00.c` | 10 | 1 (func_001F6A10, 77.2%) | 0 |

Checks: `tools/dk.sh python3 tools/mwcc_try.py staging/<Unit>.c --data` against the live
`include/` (11/11, 6/6 and 10/10, no data items), `tools/rodata_range.py --staging`: no
.rodata for any of the three, `tools/loop_guards.py --unit`: 0 guards for all three.
The first two were committed on their own (7517d37); tu_001F5F00 follows in a second commit.

The batch was cut by a power loss half-way through tu_002ECBE0 (nothing was lost: the staging
file was intact, func_002ECDB0's matching version was still in the scratch variants file).

What the units are:

- **tu_002081B0**: the stage objects' id tables and part records. SPR 0x1C0 points to a table
  of 16-byte records per object id (func_002081B0 = byte k, func_002081D0 = the u16 key at
  0xE), SPR 0x1C4 to the object records (func_002081F0): part count at 0x4, parts from 0x30,
  each 0x10 bytes (kinds 1 / 3) or 0x20 (kinds 0 / 2, with a translation at 0x10);
  func_002082B0 = next part. func_00208390 builds a part's matrix from the base matrix at
  SPR 0x0 (kind 3 copy, 1 Y-turn by the angle at 0x4 through `vcallms 0x70`, 2 translate,
  0 both); func_002084D0 draws every part of an object (tu_00204B00.c's func_002065B0, the
  part matrix times the object's matrix) and then the object's lights (tu_002F3C20.c's
  func_002F50B0, mode 1 or 2 by flag 0x20 of `f69`). func_00208210 / 8260 test byte 10 of an
  id (0x1C / 0x23 / 0x40, and 0x36); func_002082E0 / 8310 / 8340 map a part's box kind
  through tu_00210220's func_002105B0.
- **tu_002ECBE0**: a pool of 48 trails (D_005CFB10, 0x110 each; .sbss D_0039C754 = free
  count, D_0039C758 = lowest free index). A trail is a ring of the last n (1..16) positions
  of a moving matrix (its translation row at 0x30). func_002ECBE0 clears the pool (effect.c
  start-up), func_002ECC40 takes a trail, func_002ECD50 frees it, func_002ECDB0 adds the
  current position when the matrix moved at least 1.0 (else the ring shrinks by one),
  func_002ECEE0 / func_002ED0E0 write one VU1 packet per segment (twins: K = 3 or 16 and
  effect.c's two kick pairs func_001D30C0 / 30F0, func_001D3300 / 3330). Users: effect.c,
  tu_00257480.c.

- **tu_001F5F00**: more setters of the battle-map units (types.h Unit88, D_004E5BE0.unit;
  the view T1F5U like tu_001F2180.c's T1F2U), called by sc_ctrl.c's script commands and
  tu_001DB650.c's group loops: the kind (func_001F5F00: f78, the object's u16 at 0x8,
  func_001F8190 of it into f7F), the side (func_001F5FA0: f79, the side counters
  D_004FC4C0 [max 0..2, current 3..5 = D_004FC4CC], the fought group's five slots cleared;
  func_001F61B0 moves every unit of one side), the move kind with its goal point and cells
  (func_001F6240), the map-cell mark (func_001F63F0), restart / stop (func_001F6470 /
  func_001F64D0), and percentage changes: defence f56 / attack f54 (func_001F6560 / 6660,
  1..1000), troops (func_001F6760: f4C 0..1000 with f4E <= f4C, f50 0..10000 with
  f52 <= f50), and func_001F6A10 (the troops again, of the unit or, with flag 0x20000, of
  its officer entry D_004E5BE0.e[f14] and that entry's list - parked).

## tu_002081B0

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_002081B0 | 0x20 | MATCH | 2 | `int id` and a `(u16)id` index (the andi is the callee's; this unit's callers pass an int unmasked) |
| func_002081D0 | 0x20 | MATCH | 2 | the key read through the byte array, `*(u16 *)&rec[id].b[0xE]` (idiom 4) |
| func_002081F0 | 0x20 | MATCH | 1 | |
| func_00208210 | 0x50 | MATCH | 2 | (missed only through func_002081B0's prototype) |
| func_00208260 | 0x50 | MATCH | 2 | (same) |
| func_002082B0 | 0x30 | MATCH | 1 | |
| func_002082E0 | 0x30 | MATCH | 2 | result local preset with v (idiom 3) |
| func_00208310 | 0x30 | MATCH | 2 | same |
| func_00208340 | 0x50 | MATCH | 2 | same; the first call's result is dropped (`r = ...; r = ...;`) |
| func_00208390 | 0x140 VU0 | MATCH | 2 | an if / else-if chain on the kind (a switch gives another beq order); vu0CopyMatrix / vu0Micro70 / vu0TransMatrix with `(void *)0x70000000` |
| func_002084D0 | 0x290 VU0 | MATCH | 6 | see below |

func_002084D0: func_00208390's body written out without its kind 3 arm (kind 3 draws with the
object's own matrix), then `vu0MulMatrix(&m, o, &m)` (the daddu copy of the shared operand
comes by itself, vu0.h). What made it match: declaration order `r, n, e, i, id` (a 120-perm
sweep: s1 / s0 / s4 / s3 / s2), the light part's index `b` a `u32` (a u8 adds an andi to
`b + i`) and its own variables `b`, `k` (reusing `n` / `id` gave other registers), a `while`
loop with `i++;` written before the next-part call (idiom 6), and the light part's two tests
as two separate early returns (an if block or one `||` give another restore order in the
epilogue: guide §6, func_0021BF60).

## tu_002ECBE0

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_002ECBE0 | 0x60 | MATCH | 2 | `D_005CFB10[i]` indexed (a pointer local gives the registers swapped) |
| func_002ECC40 | 0x110 | MATCH | 2 | one exit with `r = 0x30` preset; the clamp `(k <= 0 ? 1 : k) < 0x10 ? (k <= 0 ? 1 : k) : 0x10` (idiom 5); the search for the next free slot is `for (; D_0039C758 < 0x30; D_0039C758++)` |
| func_002ECD50 | 0x60 | MATCH | 1 | |
| func_002ECDB0 | 0x130 VU0 | MATCH | 4 | vu0Distance; the copy's source `(void *)((u32)m + 0x30)` (idiom 1); `n > fill + 1 ? fill + 1 : n` (MIN swaps the registers) |
| func_002ECEE0 | 0x200 VU0 | MATCH | 2 | declaration order `i, a, b` (s4 / s3 / s2); `f / (int)t->n` (idiom 2); `c.w`, `c.x`, `c.y` in that order (c.z is never written); packet words through a `pk_w2` inline (effect.c's) and a post-incremented QVec pointer |
| func_002ED0E0 | 0x200 VU0 | MATCH | 0 | stamped from func_002ECEE0 with the macro `T2EC_DRAW` (matched at the first compile) |

## tu_001F5F00

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_001F5F00 | 0xA0 | MATCH | 3 | the unit parameter typed as the view (`T1F5U *u`, idiom 7); the value masked at each use: `(a & 0xFF) != u->f78`, `(u16)a & 0xFF` for the halfword store, `(u8)a` for the call |
| func_001F5FA0 | 0x210 | MATCH | 6 | same parameter; `(s8)a` for the byte store at +0x16; the fought group's slots through `Rec6C *r = &D_004E5BE0.grp[u->f10]`; the side counter as `D_004FC4C0[(a & 0xFF) + 3]` (idiom 8) |
| func_001F61B0 | 0x90 | MATCH | 1 | |
| func_001F6240 | 0x1B0 | MATCH | 5 | two switches with `case 3: case 4:` (idiom 9); `UnitCell c, b` in that order; the cells copied as `.w` (lhu) |
| func_001F63F0 | 0x80 | MATCH | 1 | |
| func_001F6470 | 0x60 | MATCH | 1 | |
| func_001F64D0 | 0x90 | MATCH | 1 | |
| func_001F6560 | 0x100 | MATCH | 1 | `s16 v = MAX(MIN(1000, x), 1); u->f56 = MAX(MIN(1000, v), 1);` |
| func_001F6660 | 0x100 | MATCH | 1 | the same on f54 |
| func_001F6760 | 0x2B0 | MATCH | 2 | the new value in an `int n` and `(s16)n` at each use (idiom 10) |
| func_001F6A10 | 0x510 | PARKED 77.2% | 12 + sweep | see "What remains" |

## New idioms

1. **An address the original computes twice** (`addiu v1, a1, 0x30` again before the second
   use, while the base stays alive in a1): MWCC merges `(u8 *)m + 0x30`, `(QVec *)m + 3` and
   `&((QVec *)m)[3]` into one value kept in a register; spelling one of the two uses through
   an integer, `(void *)((u32)m + 0x30)`, keeps them apart (func_002ECDB0, 16-form sweep: every
   pointer / integer mix matched the original's shape, every pure-pointer pair did not).
2. **u8 to float with a plain `cvt.s.w`**: MWCC converts a `u8` member as unsigned (the
   srl / andi / or / add.s fix-up); `(int)t->n` gives the original's signed conversion
   (func_002ECEE0).
3. **"Return v unless ..." with v kept in v0**: `u8 r = v; if (v == 3) r = f(...); return r;`
   puts the masked parameter straight into v0; assigning the parameter itself
   (`v = f(...); return v;`) or `return f(...)` gives v1 / a1 and a final move
   (func_002082E0 / 8310 / 8340).
4. **A u16 at the end of a byte record**: `*(u16 *)&tab[id].b[0xE]` gives `addu v0, base, off`
   as the original; a `u16 key` member at 0xE gives `addu v0, off, base` (func_002081D0).
5. **A clamp whose low test branches to the value**: `bgtz k, take_k` with 1 as the
   fall-through is `(k <= 0 ? 1 : k)` (also `k < 1 ? 1 : k`); macros.h `MAX(k, 1)` gives
   another branch shape (func_002ECC40).
6. **A loop counter increment in the delay slot of the body's last call** (`jal next; addiu
   s3, s3, 1`): write the increment before the call as a statement (`i++; e = next(e);` in a
   `while` loop); `for (...; i++)` puts the argument move in the slot (func_002084D0).
7. **A setter declared with the shared type but defined on a unit's view**: `void f(Unit88
   *arg, int a) { T1F5U *u = (T1F5U *)arg; ...}` swapped the registers of the unit and the
   value in func_001F5F00 / 5FA0 (69% / 63%); a parameter of the view type (`T1F5U *u`)
   matched. The other eight setters of the unit match either way. The types.h prototypes are
   renamed away around the include (`#define func_001F5F00 t1f5_types_func_001F5F00` ...
   `#undef`), as tu_0024EDC0.c does.
8. **Two arrays the original treats as one** (a store of the new count stays before the load
   of the maximum, i.e. MWCC assumed they may alias, but the two bases are built apart with
   their own lui / addiu): one array with an offset index, `D_004FC4C0[(a & 0xFF) + 3]` next to
   `D_004FC4C0[a & 0xFF]`. Two separate externs move the store into the delay slot (95.4%); a
   struct `{max[3]; cnt[3];}` or a 2-D array builds one base (87.7%); `(u8)a + 3` keeps the
   masked value in a saved register for the whole function (67.7%). `(D_004FC4C0 + 3)[(u8)a]`
   and `*(D_004FC4CC + (u8)a - 3)` match too (func_001F5FA0).
9. **`x == 4 || x == 3` as two beq** (the original tests 4, then 3, with `b` to the other arm):
   an if becomes MWCC's range test (`addiu -3; sltiu 2`); a switch gives the beq chain, in
   reverse source order - write `case 3: case 4:` (guide: "switch compare chains run in reverse
   source order") (func_001F6240).
10. **A clamped s16 used twice, with the sign extension redone at the second use**:
   `int n = MAX(MIN(1000, x), 0); u->f4C = MAX(MIN(1000, (s16)n), 0); u->f4E =
   MAX(MIN(u->f4C, (s16)n), 0);` - an `s16 v` local is extended once and kept (87.7%). The
   first clamp of a value that is not a constant bound wants its input on a line of its own
   (`n = cur + max * a / 100; v = MAX(MIN(max, n), 1);`), else an extra sign extension of max
   appears in the recompute arm (func_001F6760; func_001F6A10's officer part).

## Prototypes (do not edit include/ here; item 181 / the promotion settles them)

Definitions vs the declarations in `include/` and the C callers:

- func_002081B0: defined `u8 (int id, int k)` = types.h's default. tu_00332E20.c's guarded
  view `u8 func_002081B0(u16 id, int k)` (T_2081B0_U16) stays a caller-side view; the
  definition masks the id itself, so both call forms are right.
- func_002081D0: `int (u16 id)` = types.h; tu_0024EDC0.c's local `int func_002081D0(int id)`
  differs in the parameter (its callers need it).
- func_002081F0: `void *(u16 id)` = types.h; tu_0024EDC0.c's local `void *(int id)` differs.
- func_00208210: `int (int id)` = tu_00196E60.c. func_00208260: `int (int id)` = StgTexture.c.
- func_002082B0: `u16 *(u16 *e)` = types.h.
- func_002082E0 / 8310 / 8340: `u8 (u16 *e, u8 v)` = StgTexture.c (and tu_00212E40.c's
  local func_002082E0 with `T212Ent *e`). **include/tu_00212E40.h declares func_00208310 /
  func_00208340 as `int (T212Ent *e, u8 v)`** (its callers compare the result unmasked). The
  callee's code cannot tell a u8 from an int return; the two only clash if a file ever sees
  both declarations - leave the header as it is.
- func_00208390: `void (void *m, u16 *e)` = tu_00204B00.c / tu_00300360.c; StgTexture.c has
  `StMat *m`.
- func_002084D0: `void (Obj70 *o, f32 f)` = tu_0024EDC0.c, tu_00300360.c, tu_00332E20.c.
- func_002ECBE0 `void (void)` = effect.c; func_002ECC40 `int (u8 k, void *m)` =
  tu_00257480.c.
- func_002ECD50: defined `void (u32 idx)` (its test is `sltiu`); effect.c and tu_00257480.c
  declare `int idx` - harmless for the callers.
- func_002ECDB0: `void (u32 idx, void *m)` = tu_00257480.c; effect.c has `(int idx, Fx50 *v)`.
- func_002ECEE0 / func_002ED0E0: `u32 *(u32 *p, void *v, u32 idx, f32 f)`; effect.c has
  `FxView *v, int idx`, tu_00257480.c `void *v, int idx` (only func_002ECEE0).
- tu_001F5F00: func_001F5F00 / func_001F5FA0 are defined `void (T1F5U *u, int a)`; types.h
  declares `void (Unit88 *u, int a)` (renamed away in the file, idiom 7); the C callers
  (sc_ctrl.c, tu_001DB650.c) pass Unit88 * - same ABI. The other eight setters are defined
  with types.h's `Unit88 *` and cast to the view inside. func_001F63F0 is defined
  `void (T1F5U *u)`; tu_001F2180.c declares it `void (T1F2U *u)` (its own view of the same
  slot). func_001F61B0 `void (u8 side, int a)`: no C caller yet (sc_ctrl.c's asm). Callees
  declared locally: func_001C02B0 / func_001C1470 `void (T1F5U *)` (tu_001BF8E0, asm),
  func_001F8190 `int (int)`, func_001F9EC0 / 9FC0 `void (T1F5U *)` (tu_001F6F20.c, which
  types its own view T1F6U). D_004FC4C0 is a new extern (`int []`, six ints, see idiom 8).
- Callees declared locally: func_002105B0 `int (u16 id, int k)` = tu_00204B00.c;
  func_002105D0 `void *(u16 id)` (tu_00204B00.c: `T204Mdl *`); func_001D30C0 / 30F0 / 3300 /
  3330 as effect.c defines them (global there).

## Promotion list: tu_002081B0

- `config/units.csv` row right after `tu_00204B00`: `tu_002081B0,c,0x2081B0-0x208760,,,`
  (no .rodata, no data).
- `staging/tu_002081B0.c` -> `src/tu_002081B0.c` (`tools/promote.py tu_002081B0`); no parked
  files, no placeholders.
- Linkage: every function has callers in other units - none static.
- It includes types.h (func_002081B0 / 81D0 / 81F0 / 82B0 prototypes are used as they are),
  tu_00204B00.h, tu_002F3C20.h, macros.h, vu0.h.
- Local types T208Id, T208Ent, T208Rec, T208Mat. T208Ent is the same record as
  tu_00212E40.h's T212Ent and tu_00300360.c's T305Ent, T208Rec as types.h's Rec2081F0 (with
  the light count at 0x2); a shared type could come later, nothing needs it now.

## Promotion list: tu_002ECBE0

- `config/units.csv` row between `tu_002EC250` and `tu_002ED2E0`:
  `tu_002ECBE0,c,0x2ECBE0-0x2ED2E0,,,` (no .rodata; .sbss 0x39C754-0x39C75C and .bss
  0x5CFB10-0x5D2E10 stay extern).
- `staging/tu_002ECBE0.c` -> `src/tu_002ECBE0.c`; no parked files, no placeholders.
- Linkage: all six are called from effect.c / tu_00257480.c - none static.
- func_002ECEE0 / func_002ED0E0 are one macro `T2EC_DRAW` with the `//@` tag above each
  invocation (the harness and promote.py take it as it is; check that promote.py keeps it).
- After the promotion effect.c / tu_00257480.c could take the prototypes from a small header
  (types as listed above); not needed for the match.

## Promotion list: tu_001F5F00

- `config/units.csv` row between `tu_001F2180` and `tu_001F6F20`:
  `tu_001F5F00,c,0x1F5F00-0x1F6F20,,,` (no .rodata, no data of its own; D_004FC4C0 /
  D_004FC4CC are shared .bss).
- `staging/tu_001F5F00.c` -> `src/tu_001F5F00.c`; one parked file
  `staging/nonmatching/tu_001F5F00/func_001F6A10.c` -> `nonmatching/tu_001F5F00/` with the
  placeholder `/* func_001F6A10: asm -- PARKED 77.2%, ... */` (it carries its own types
  T1F5Tr / T1F5E, which the C file needs once it matches).
- Linkage: func_001F63F0 is called from tu_001F2180 and tu_001BF8E0 too, func_001F5FA0 from
  sc_ctrl.c / tu_001DB650 - none static.
- It includes common.h, macros.h, types.h (two prototypes renamed away), tu_001F2180.h,
  tu_0021DBE0.h.

## Unit boundary: tu_002081B0

- **Start 0x2081B0 (after tu_00204B00.c)**: tu_00204B00.c calls func_002081B0 / 81F0 / 82B0 /
  8390, and this unit calls its func_002065B0 - but every one of these has callers in other
  units too (`tools/users.py --unit-funcs tu_002081B0`: 12 units call func_002081B0), so none
  could be static in a joint file. tu_00204B00's data (.rodata 0x37BB80-0x37BBE0, .bss
  0x583570-0x584410) is not used here; this unit has no data. Batch 168 found nothing joining
  them either. -> the start stays.
- **End 0x208760 (the queue's question: what follows?)**: tu_00208760 (0x208760-0x208B40,
  6 functions, asm): an insertion sort of part pointers by id (func_00208760, used only by
  the next two), a VU0 pass over a character's parts with three 0x20 wrappers that have no
  direct callers (func_002087E0, 8AE0 / 8B00 / 8B20; probably a table), and a sorted part
  draw (func_00208970, called from tu_00196E60). It uses func_002081F0 / 82B0 / func_002065B0
  like many other units and the shared character array D_00484350 (34 units); this unit
  calls none of its functions and shares no data with it (neither has data of its own).
  Same topic (object parts), but no evidence for one file (no static callee across, no data,
  16-byte function alignment gives no padding clue). -> the end stays; low confidence remains.

## Unit boundary: tu_002ECBE0

- Batch 172 found it a file of its own; confirmed: D_005CFB10 / D_0039C754 / D_0039C758 are
  used only by these six functions (`tools/refs.py`), the six are called only from effect.c
  and tu_00257480.c, and they call only func_00118BC0 and effect.c's four packet functions -
  nothing in tu_002EC250.c or tu_002ED2E0.c. The .bss row is exactly the pool (48 x 0x110 =
  0x3300). -> both ends stay.

## Unit boundary: tu_001F5F00

- **Start 0x1F5F00 (after tu_001F2180.c)**: tu_001F2180.c calls func_001F6240 (3 functions)
  and func_001F63F0 (3), but both have callers in sc_ctrl.c / tu_001DB650 / StateDemo.c /
  tu_001BF8E0 as well, so a joint file would not make them static; this unit calls only
  func_001F4880 of tu_001F2180. D_004FC4CC is used by both, but also by D_004FC4C0's other
  users (tu_001C3350, tu_0019BA20, tu_001BF8E0) - shared .bss. func_001F5DC0 (tu_001F2180's
  last) ends with the usual padding to 16 bytes, as every function inside this unit does. No
  evidence either way -> the start stays.
- **End 0x1F6F20 (before tu_001F6F20.c)**: this unit calls func_001F8190 / 9EC0 / 9FC0 there,
  each also called from other units; tu_001F6F20.c calls nothing here; its .data / .rodata
  rows are its own. -> the end stays; low confidence remains on both ends.

## What remains

- tu_002081B0 / tu_002ECBE0: nothing.
- tu_001F5F00: func_001F6A10 (0x510) parked at 77.2% (12 runs and the pragma sweep, nothing
  better). The officer part (flag 0x20000) is exact; the misses are the registers of the else
  branch on the unit's own troops (the original keeps 0x51EB851F in a3, the old f4E in t1 and
  a copy of f4C in v1; leads in the parked file).

## For the next review

- tu_002081B0 and tu_002ECBE0 can be promoted as they are (no parked files, no rodata, no
  data); tu_001F5F00 with its one parked file.
- Idioms 1-10 are candidates for guide §6 (1, 2, 8 and 10 look general: an integer spelling
  against MWCC's merging of equal addresses, `(int)` of a u8 before a float conversion, one
  array with an offset index when the original orders a store before a load, and an int
  local with `(s16)` at each use).
- No boundary change proposed.
