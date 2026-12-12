# Batch 182 (harness only): tu_002081B0 and tu_002ECBE0 from scratch (staging)

## Summary

Two small units written from scratch in `staging/` with the harness (`tools/mwcc_try.py`),
nothing promoted; both are complete (every function matches, nothing parked):

| unit | file | C (match) | parked | asm left |
|---|---|---|---|---|
| tu_002081B0 (0x2081B0-0x208760, 11 functions, 0x5B0 bytes) | `staging/tu_002081B0.c` | 11 | 0 | 0 |
| tu_002ECBE0 (0x2ECBE0-0x2ED2E0, 6 functions, 0x700 bytes) | `staging/tu_002ECBE0.c` | 6 | 0 | 0 |

Checks: `tools/dk.sh python3 tools/mwcc_try.py staging/<Unit>.c --data` against the live
`include/` (11/11 and 6/6, no data items), `tools/rodata_range.py --staging`: no .rodata for
either, `tools/loop_guards.py --unit`: 0 guards for both.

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

## What remains

Nothing in either unit.

## For the next review

- Both units can be promoted as they are (no parked files, no rodata, no data).
- Idioms 1-6 are candidates for guide §6 (1 and 2 look general: an integer spelling against
  MWCC's merging of equal addresses, and `(int)` of a u8 before a float conversion).
- No boundary change proposed.
