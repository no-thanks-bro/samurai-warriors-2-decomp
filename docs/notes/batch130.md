# Batch 130 - tu_001E2F60 group A (harness only)

Queue item 130: write `staging/tu_001E2F60.c` with group A of tu_001E2F60, the 47 untried
functions under 0x200 bytes, and settle both ends of the unit.

## Summary

- **41 of 47 MATCH** in `staging/tu_001E2F60.c` (0x1C30 bytes of new C); with src's
  func_001E8B70 the file has **42 / 42** C functions matching. Checked against the live
  `include/` without `-I`; `tools/verify.sh staging/tu_001E2F60.c` PASS.
- **6 parked** (variant files in `staging/nonmatching/tu_001E2F60/`): func_001E39D0 99.1%,
  func_001E4730 95.1%, func_001E6640 89.9%, func_001E4150 85.4%, func_001E4370 70.8%, and
  func_001E6A60 (100% while func_001E6640 is C above it, 95.9% with 6640 as asm).
- **Boundary finding (NEEDS FABLE):** the file runs to 0x1EA370 - the three functions of the
  file-map row tu_001EA080 (0x1EA080-0x1EA370) belong to this source file. Corrected rows
  below ("Unit boundary"). The staging file already covers 0x1E2F60-0x1EA370 (placeholders for
  func_001EA080 / EA2D0 / EA320).
- No header was edited. No .rodata is needed by the C (`rodata_range.py --staging`: "its C
  functions use no .rodata").

Check: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_001E2F60.c --short`

## Functions

Run counts were not kept for the first drafts ("-": matched in the draft-all compile or its
first variant rounds, before the count was tracked per function).

| address | size | runs | result / what made it |
|---|---|---|---|
| 0x1E2F60 | 0x50 | - | MATCH |
| 0x1E2FB0 | 0x60 | - | MATCH - `static` (its callers keep a2 alive across the call) |
| 0x1E3010 | 0x80 | - | MATCH - `static` |
| 0x1E3090 | 0x70 | - | MATCH |
| 0x1E3100 | 0x40 | - | MATCH - `(u16 id, u16 type)` |
| 0x1E3140 / 3170 / 31A0 | 0x30 / 0x30 / 0x40 | - | MATCH |
| 0x1E31E0 | 0x50 | 1+ | MATCH - `int i; E2Link *p; for (i = 0, p = D_00582630; ...)` |
| 0x1E3230 | 0x60 | 1+ | MATCH - element pointer in the loop body (see idioms) |
| 0x1E37F0 | 0x80 | 5+ | MATCH - first allocation `func_00217780(o->f1C << 4)` after `o->f1C = 0x1C` (daddiu) |
| 0x1E3870 / 3900 / 3970 | 0x90 / 0x70 / 0x60 | - | MATCH - `int i;` declared before `E2Link *p;` |
| 0x1E39D0 | 0x1C0 | 4 | PARKED 99.1% - argument order of func_001499F0 |
| 0x1E3B90 | 0x90 | - | MATCH |
| 0x1E4150 | 0x150 | 2 | PARKED 85.4% - registers / an unmasked ternary return |
| 0x1E42A0 | 0x70 | 3 | MATCH - `int r = id;` + if / else-if assignments, int return |
| 0x1E4310 | 0x60 | 1+ | MATCH - `UBaseRec *r = &D_004C7850[0][k]; return r->f06;` |
| 0x1E4370 | 0x160 | 1 | PARKED 70.8% - drafted only |
| 0x1E4730 | 0x1F0 | 4 | PARKED 95.1% - scheduling of the k-derived values |
| 0x1E5160 | 0xD0 | - | MATCH |
| 0x1E5460 | 0x1D0 | - | MATCH - `e2_bit(k, bit, on)` inline (set / clear) |
| 0x1E5630 | 0x110 | - | MATCH - `if (e2_valid(k) ? E2_SET->f18[k] == 0x3C : 0)`, `u16 type` |
| 0x1E5740 / 5AB0 / 5B90 / 5C90 / 6010 | | - | MATCH |
| 0x1E6390 | 0x170 | - | MATCH - event-record path first, `u32 *m = &e->f6C; u32 bit = 1 << k;` |
| 0x1E6500 | 0x140 | - | MATCH |
| 0x1E6640 | 0x170 | ~9 | PARKED 89.9% - registers / end of the e2_has test |
| 0x1E6A60 | 0x130 | - | PARKED - MATCH only with 0x1E6640 in C above it |
| 0x1E6B90 | 0xB0 | - | MATCH |
| 0x1E6C40 | 0x1B0 | - | MATCH - event-record path (`if (on)` set bit k of f68, return) first, then `e2_flag2` with set / clear |
| 0x1E6DF0 | 0x110 | - | MATCH - `u16 on; E2_SET->f00[k]->b2 = on;` |
| 0x1E6F00 | 0x140 | 2+ | MATCH - `e2_valid2` and an `E2Set *r = E2_SET;` block local |
| 0x1E8540 | 0x100 | 2+ | MATCH - `int t = func_002F3990(p->type);` with an int prototype |
| 0x1E8640 | 0xB0 | - | MATCH - `(u16 k, E2Mi *m, void *b, u8 c)`, u8 parameters in the callees |
| 0x1E86F0 | 0x150 | 2+ | MATCH - function-level locals, v's init before the id / m loads |
| 0x1E8840 | 0x160 | - | MATCH - `u8 c = 0x30; f32 t = 0.0f;`, f24 bit 2 set around the two calls |
| 0x1E89A0 | 0x80 | - | MATCH |
| 0x1E8A20 | 0xA0 | - | MATCH - `if (e2_valid(k) ? (E2_SET->f24[k] & 2) : 0) return ...;` |
| 0x1E8AC0 / 8AF0 / 8B30 | 0x30 / 0x40 / 0x40 | - | MATCH - cast views E2_SET / E2_EV |
| 0x1E91C0 | 0x50 | - | MATCH |

(+ = earlier runs before the count was kept.)

## Parked

All in `staging/nonmatching/tu_001E2F60/`, each with its leads in the header. Re-run:
`tools/dk.sh python3 tools/mwcc_try.py staging/tu_001E2F60.c --variants staging/nonmatching/tu_001E2F60/<func>.c --short`

- func_001E39D0 - 99.1%, 2 bad, same length. Class: argument scheduling - the original sets
  a1 (m0) before a2 (`addiu a2, s0, 0xE0`) in `func_001499F0(m, m0, (int)&r->m[1])`.
- func_001E4730 - 95.1%, 9 bad, same length. Class: scheduling of the hoisted k-derived values
  (k, k * 4, k * 8) and one register (the f1C byte in t0, ours v1).
- func_001E6640 - 89.9%, 11 bad, same length. Class: k / n register swap (t1 / t2) and the end
  of the part test (`bnez; b exit` vs `beqz exit`).
- func_001E6A60 - 100% with func_001E6640's C above it, 95.9% (3 bad) without. Class: blocked
  by its callee (MWCC uses the register usage of a C function defined above the caller). The
  two are promoted together.
- func_001E4150 - 85.4%, 13 bad, same length. Class: registers (masked id v1 vs a1) and the
  1000 ternary returned without a mask in the original.
- func_001E4370 - 70.8%, 31 bad, 89 vs 88. Class: address order (the record index before the
  table load; see 0x1E4310's fix) and the entry pointer. Drafted only (1 run).

## New idioms (for the guide)

- *`daddiu` for a call argument through store-to-load forwarding* (0x1E37F0): `o->f1C = 0x1C;
  o->f10 = func_00217780(o->f1C << 4);` gives `daddiu a0, zero, 0x1C0`; a literal 0x1C0,
  `0x1C * sizeof(QVec)`, (u16) / (u8) / (u64) / L / LL casts, u8 / u16 / u64 locals and inline
  parameters all give `addiu`. Look for a field written just before when one constant argument
  is `daddiu`.
- *Range test* (0x1E39D0, 0x1E4730): `addiu v, x, -0x3D; sltiu at, v, 3` is
  `(u32)(id - 0x3D) < 3`; `id >= 0x3D && id < 0x40` gives `slti; bnez; slti`.
- *`int i = id;` for a u16 parameter used everywhere* (0x1E39D0): the original masks the
  parameter once into an s-register and never keeps the raw value; the u16 parameter used
  directly keeps the raw value in s0 and re-masks it at each use (9 -> 2 bad).
- *A result variable with if / else-if arms* (0x1E42A0: each arm `b end` with an `addiu`
  constant in the delay slot, the masked id as the default in v0): `int r = id; if (id ==
  1000) { if (D == 0) r = 0x41; else r = 0x42; } else if ... return r;` with an `int` return.
  Direct returns give a ternary shape; `u16` id assignments give `daddiu`.
- *Record pointer local for the index-first order* (0x1E4310: `sll / addu / sll` of k * 0x2C
  before `lw D_004C7850`): `UBaseRec *r = &D_004C7850[0][k]; return r->f06;`. The direct
  `D_004C7850[0][k].f06` and `(D_004C7850[0] + k)->f06` load the table first.
- *No `andi 0xFF` on a u8 function's result* (0x1E8540): the caller masks a u8 return even when
  it goes to a u8 parameter; the original passes v0 as it is - declare the callee `int` in this
  file (HorseModel.c's `u8 func_002F3990`) and read it into an int local before the call
  (inline in the argument list: 1 bad).
- *A constant loop unrolled with record 0 through `%lo` and records 1 / 2 through base
  registers* (0x1E3230, interleaved stores): the element pointer as a block local, `for (i = 0;
  i < 3; i++) { E2Link *p = &D_00582630[i]; p->f8 = 0; ... }` (also `((E2Link
  *)&D_00582630[i])->f8`). `D_00582630[i].f8` folds every record into `%lo`; `p[i]` with an
  outer pointer and the pointer-increment loop stay rolled.
- *`(t = r->f00, t[k] != NULL)`* in the "model k exists" test (0x1E6F00): the original's
  operand order (f00 loaded into the lower register, `addu v1, a0, v1`); `r->f00[k]`,
  `*(r->f00 + k)`, `NULL != ...`, `? 1 : 0` and an int k give the swapped pair.
- *Statement order inside a loop with a local vector* (0x1E86F0): the stores of v's init come
  before the f00 load in the original - `v.x = ... v.w = 1.0f;` first, then `id = ...; m =
  ...;`; together with function-level locals in the order `QVec v; E2Gnd g; E2Mi *m; u16 id;
  int i;` (block locals: 79%; the original's i s0, id s1, m s2, k s3).
- *A static C callee above the caller is a prerequisite* (0x1E6A60 / 0x1E6640): when the callee
  must be parked, park the caller too - it matched only with the callee's C body above it.

## Unit boundary

**The source file is 0x1E2F60-0x1EA370**; the file-map row tu_001EA080 (0x1EA080-0x1EA370,
3 functions) is its end:
- func_001EA080 reads this file's .bss D_00582670 (the per-side model sets) and calls
  func_001E3090;
- func_001EA2D0 / func_001EA320 dispatch (`lbu 5(lw 8(a0))`, bounds 0xD / 0x8, `jalr` if not
  NULL) through the .data tables D_00369090 / D_003690D0 (refs.py: each read by that function
  only), and those tables hold 21 functions of this file that nothing else calls (the script
  command handlers of this file).
- StateConfig (0x1EA370) after it is its own file.

Corrected rows (handled as in batch 107: the rows first, then the code):
- config/file_map.csv .text: one row `0x001E2F60,0x001EA370,.text,mwcc,tu_001E2F60,...`
  (rows 179 and 180 merged; 73 functions).
- config/file_map.csv .data: `0x00369060,0x003690F0,.data,mwcc,tu_001E2F60,...` (row 443 and
  the first 0x60 bytes of row 444: D_00369090 0x40 bytes, D_003690D0 0x20 bytes).
  **Check:** 0x3690F0-0x369110 (D_003690F0) is not this file's - refs.py: read by StateConfig.c
  (func_001EA430 / EA8C0 / EAAB0) and PartsSugo6.c (func_0029A5C0 / 29A6F0); it most likely
  opens StateConfig's .data. Today it sits in row 444 (tu_001EA080).
- config/units.csv line 48: `tu_001E2F60,c,0x1E2F60-0x1EA080,,,` ->
  `tu_001E2F60,c,0x1E2F60-0x1EA370,,,`.
- The .rodata (0x37AFA0-0x37AFC0, jtbl_0037AFA0 of group B's func_001E7040), .sbss
  (0x39C5C8-0x39C5E0) and .bss (0x582630-0x582950) rows stay as they are.

## Promotion list (for the merge)

**Merge.** `src/tu_001E2F60.c` becomes `staging/tu_001E2F60.c`. `tools/promote.py` refuses the
current src (func_001E8B70 is C there), so as in batch 126: turn src back into the skeleton
first (func_001E8B70's body -> its INCLUDE_ASM line; the staging file has the same body) and
run `tools/dk.sh python3 tools/promote.py tu_001E2F60`, or replace the placeholders by hand:
- 21 group B lines `/* func_X: asm */` and the 3 of 0x1EA080-0x1EA370 ->
  `INCLUDE_ASM("asm/nonmatchings/tu_001E2F60", func_X);` (after the boundary change the
  three tu_001EA080 asm files must be under asm/nonmatchings/tu_001E2F60/ - configure.py);
- 7 PARKED lines -> a NON-MATCHING comment + INCLUDE_ASM: func_001E3580 (batch 69, already in
  `nonmatching/tu_001E2F60/`) and the six of this batch, then
  `mv staging/nonmatching/tu_001E2F60/*.c nonmatching/tu_001E2F60/` (their re-run lines say
  `staging/...`; adjust them to `src/...`).

**Rows.** 41 functions become C (0x1C30 bytes); with func_001E8B70, 42 of 73.

**.rodata.** None (the rodata column stays empty).

**.data / .bss.** The C reads only .bss / .sbss through externs (D_00582630, D_00582660,
D_00582670 as `u8[]` with the E2_SET cast view, D_0039C5C8 / D0 / D8, D_00582340 of
tu_001DDC50, D_0051F8A0, D_0058D678 / 683 / 685 / 688); nothing to INCLUDE.

**Linkage.** func_001E2FB0 and func_001E3010 are `static` (needed: the callers' register
choice); the asm group B callers reach them inside the same object. Everything else global.
func_001E6640 is declared `void func_001E6640(u16 k, int a, u16 j);` (asm for now).

**Headers.** Nothing moves; the unit's types (E2Scr, E2Mi, E2Set, E2Ev, E2Slot, E2Obj, E2Link,
E2Wp, E2Res, E2Gnd, ...) stay in the file. The file includes common.h, types.h, model.h,
sc_ubase.h, vu0.h, ev_config.h.

**Type conflicts (separate TUs, nothing breaks):**
- func_002F3990: HorseModel.c defines `u8 func_002F3990(int i)`; declared here
  `int func_002F3990(int i);` (0x1E8540 needs the unmasked result).
- func_001E42A0 returns `int` (the asm func_001E8BE0 is its only caller).
- D_00582340 is `TdcEv[2]` in tu_001DDC50.c, `u8[]` here (E2_EV cast view, 0x174 records).
- func_0016BFA0 (Weapon.c, returns WpMdl *) is declared here returning `E2Wp *`.
- func_00217780 (`u8 *(u32 size)`) and func_00216B70 (`u16 (int i)`) of ev_config.c are not in
  ev_config.h: local prototypes.
- Parked only: func_001C5940 / 5990 / 59E0 / 5BC0 return ModelInst2 * (cast to E2Mi *);
  func_001499F0's int third parameter is passed a Model * (model.h).
- func_002F3AD0 / func_002F3B40 are asm; their prototypes are chosen here.

## What remains

- Group B (21 functions, 0x200 and larger): 0x1E3290, 3C20, 3EE0, 44D0, 4920, 4C10, 5230,
  5850, 5D60, 6080, 67B0, 7040 (jtbl_0037AFA0), 73A0, 7A80, 7D00, 8020, 8290, 8BE0, 9210,
  9420, 9A80; func_001E3580 stays parked (batch 69).
- The three functions of the old tu_001EA080 row: func_001EA2D0 / EA320 (0x50 each: table
  dispatch through extern D_00369090 / D_003690D0) are easy; func_001EA080 (0x250).
- The six parked functions of this batch (39D0 is the closest; 6A60 follows 6640).

## For the next review

- NEEDS FABLE: the boundary rows above (units.csv end 0x1EA370, file-map .text and .data rows
  merged, D_003690F0's owner).
- The scratch include copy (`scratch_b130/inc`) was only a guard against the parallel batch;
  the final check ran against the live `include/`.
