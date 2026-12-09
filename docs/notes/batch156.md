# Batch 156 — tu_00212E40 from scratch (harness only)

## Summary

- New staging file `staging/tu_00212E40.c`, written from scratch: **39 of 40 functions
  MATCH** in the harness (0x38E0 bytes of code), **1 parked** (func_00213E20, 92.2%,
  `staging/nonmatching/tu_00212E40/func_00213E20.c`).
- The 40 functions are the file map's row tu_00212E40 (0x212E40–0x2166E0, 39 functions) **plus
  the next row tu_002166E0** (0x2166E0–0x2167F0, one function): that row belongs to this file
  (section "Unit boundary"), so its function is in the staging file as the queue item says.
- What the unit is: the **stage-object hit tests of a moving point**. The hit record is
  types.h `SecHit` (0x30; here the typed view `T212Hit`: segment `f0` → `f4`, `f8` the Chara,
  radius `fC`, height `f10`, flags `f18`, hit point `f20`). For every stage object (Obj70,
  SPR 0x1D0) on the cells the test touches (`D_005F2C50[]`, 0x50 each, SPR 0x709 of them,
  seen-bits in OBJ_SEEN) the tests check the segment against the object's box (SPR 0x1D4,
  0x20 each) or against each shape box of its record entries (func_002081F0 / func_002082B0;
  func_00210670 boxes, func_00210690 their kinds): the ramp test func_002130D0, the box tests
  of the rodata tables D_00399520 / D_00399540 (arguments in SPR 0x710..0x71F), the top test
  func_00213790, and the reactions func_00212E40 / func_00213000 (func_00250970).
  SecretsScene.c calls func_002158E0 / func_00215B50; StgTexture.c calls func_002166E0, which
  runs entry k of the .data table D_003693E0 (= func_00215D80 .. func_00216630) per object.
- No .rodata / .bss / .sbss of its own (`tools/rodata_range.py --staging` → "no .rodata");
  the .data table D_003693E0 is extern in the C file (see the promotion list).
- `tools/loop_guards.py --unit tu_00212E40`: no constant-init guards.
- Checks: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_00212E40.c --data` (live
  `include/`) → 39/39 match; `tools/verify.sh staging/tu_00212E40.c` → VERIFY PASS.
  Parked check: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_00212E40.c --variants
  staging/nonmatching/tu_00212E40/func_00213E20.c` → 92.2%.

## Per-function table

Runs = compiles that touched the function (the first "draft all, compile once" run counts).

| function | size | runs | what made it match |
|---|---|---|---|
| func_00212E40 | 0x1C0 | 1 | first try (u16 id, the third func_002081B0 call reloads o->f54) |
| func_00213000 | 0xD0 | 1 | first try |
| func_002130D0 (static) | 0x190 | 5 | read `h->f0` at every use, no `QVec *p` copy (the copy swapped t0 / t1) |
| func_00213260 | 0x190 | 1 | first try (vu0GrowBoxXZ, `t212_in`) |
| func_002133F0 | 0x240 | 3 | `extern int (*const D_00399520[])(T212Hit *)` - the entry load moves above the SPR stores |
| func_00213630 | 0x160 | 3 | `D_00399520[(u32)(i * 2)]` (no pointer IV: `sll` + full address per iteration) |
| func_00213790 (static) | 0x150 | 2 | the margin test as an inline `t212_on(p, &g)` (materialised flags) |
| func_002138E0 | 0x120 | 7 | `if (t212_below(h->f4, t212_top(h, b)))` - two inlines (load order and add order) |
| func_00213A00 | 0x1A0 | 1 | first try |
| func_00213BA0 | 0x160 | 3 | as 0x213630 |
| func_00213D00 | 0x120 | 3 | as 0x213630 |
| func_00213E20 | 0xD0 | 12 | **PARKED** 92.2% (below) |
| func_00213EF0 | 0x1A0 | 4 | `Eff *f; void *a;` in that order; `int func_002BA640` (the store to `f96` has no mask) |
| func_00214090 | 0xF0 | 5 | entry as `T212Ent *`; `u8 k = q[i]; if (k < 4) ... (k + o->f5B + e->f8) % 4` |
| func_00214180 | 0x60 | 2 | static callee above it |
| func_002141E0 | 0x70 | 1 | first try |
| func_00214250 | 0xF0 | 5 | as 0x214090 |
| func_00214340 | 0x70 | 1 | first try |
| func_002143B0 | 0x240 | 1 | first try (u16 id, if-chain) |
| func_002145F0 | 0xE0 | 3 | `int id`; `if (func_002081B0(id, 1) & 0xFF)`; `p = T212_E0(r);` before the `for` |
| func_002146D0 | 0x170 | 4 | as 0x2145F0 + the `u8 k` local |
| func_00214840 | 0x130 | 4 | as 0x2145F0; `int func_00208340` (compared unmasked) |
| func_00214970 | 0x330 | 4 | as 0x214840 |
| func_00214CA0 | 0x120 | 3 | as 0x2145F0 (loop form) |
| func_00214DC0 | 0x310 | 3 | as 0x2145F0 (loop form) |
| func_002150D0 | 0x240 | 5 | as 0x2146D0; `(u8)func_00208310(p, k0) == 2` (masked here) |
| func_00215310 | 0x240 | 5 | as 0x2150D0; `u8 k0; u8 k1;` declared in that order (spill slots 0xC0 / 0xD0 swap) |
| func_00215550 | 0x160 | 4 | `int id` |
| func_002156B0 | 0xD0 | 3 | loop form of 0x2145F0 |
| func_00215780 | 0x160 | 5 | `int func_00208310` (the `!= 2` is unmasked) |
| func_002158E0 | 0x270 | 3 | the cell scan of 0x2166E0 |
| func_00215B50 | 0x230 | 3 | the cell scan of 0x2166E0 |
| func_00215D80 | 0x130 | 1 | first try |
| func_00215EB0 | 0x110 | 1 | first try |
| func_00215FC0 | 0x3A0 | 6 | flag `ok` + one early return (below) |
| func_00216360 | 0x160 | 3 | `if (o->f66 == 0) return; else if (o->f66 == 5) ... else ...` (separate ifs add an `andi`) |
| func_002164C0 | 0xB0 | 1 | first try |
| func_00216570 | 0xC0 | 1 | first try |
| func_00216630 | 0xB0 | 1 | first try |
| func_002166E0 | 0x110 | 7 | `T212Cell *c; ObjNode *n; u8 i;` in that order, `c = D_005F2C50; for (i = 0; ...)`, block-local `u32 id = n->id; u8 *bp = ...; u8 m = ...;` |

## Parked

- **func_00213E20** (0xD0) 92.2%, 4 bad, register colouring only. The turn sum
  `(kind + o->f5B + e->f8) % 4`: the original loads e->f8 into v1 first, then the kind (a0)
  and f5B (v0), `addu v0, a0, v0; addu v0, v1, v0`; MWCC gives the same four instructions with
  v0 / v1 swapped for f5B / e8. About 60 versions tried (operand orders and groupings, locals
  of every type, statement orders, inline forms) and the pragma sweep (every setting 92.2%).
  The same sum matches in 0x214090 / 0x214250 / 0x2146D0 / 0x2150D0 where the kind is also
  tested (`k < 4`). Over the 8-run cap by four runs (the sum looked one step away twice).

## New idioms (for the guide)

- *Byte at a fixed offset of a `u16 *` loop invariant gets a hoisted `addiu sN, sN, 8`*
  (`((u8 *)e)[8]` or a cast to a struct pointer): make the parameter itself a struct pointer
  (`T212Ent *e`, `e->f8`) - the load stays `lbu 8(s0)` in the loop (0x214090).
- *`addu` operand order of `q[i] + o->f5B + e->f8` where q[i] was tested before*: a `u8 k =
  q[i];` local (0x214090 / 0x2150D0); no operand order of the plain expression does it.
- *Masked truth test of a u8 result* (`andi v1, v0, 0xFF; beqz v1` after func_002081B0):
  `if (func_002081B0(id, 1) & 0xFF)`; `(u8)` / a u8 local are folded. With it `int id =
  o->f54;` (a u16 copy adds `andi 0xFFFF` before the call).
- *Unmasked compare / store of an asm callee's byte result*: declare the callee `int`
  (func_00208310 / func_00208340 / func_002BA640 here); where the same unit masks it, cast at
  that call (`(u8)func_00208310(p, k0) == 2`).
- *A function-pointer table entry loaded above the scratchpad stores* = a `const` table
  (`extern int (*const D_00399520[])(T212Hit *h);`).
- *`D[i * 2]` in a 4-iteration call loop*: `D[(u32)(i * 2)]` keeps `sll` + `lui/addiu/addu`
  per iteration with a +2 counter (a separate `k += 2` int index strength-reduces to +8).
- *Cell scan (OBJ_SEEN bits)*: declaration order `T212Cell *c; ObjNode *n; u8 i;` (the
  order of uninitialised locals did matter here: i / n swap s1 / s2), the block-local
  `u32 id = n->id; u8 *bp = OBJ_SEEN + (id >> 3); u8 m = 1 << (id & 7);` (id loaded once
  and passed on), `c = D_005F2C50;` after the clear call.
- *`bne; nop; b <epilogue + 4>; ld ra` for one return among direct `beq <epilogue>`
  returns* = that test is the last term of an `||` chain that returns:
  `if (!ok || (o->f69 & 1) || o->f66 == 4 || o->f66 == 0) return;` (0x215FC0). As a
  separate `if (o->f66 == 0) return;` inside the block it is a `beqz` to the epilogue.
- *Materialised `ok` flag* (`daddu a1, 0; beqz andi; sltu/xori/beqz; li a1, 1; beqz a1`):
  `ok = 0; if ((o->f65 & 0x10) && t212_vis(o)) ok = 1;` with `static inline int
  t212_vis(Obj70 *o) { int t = !(o->f69 & 2); return t; }` (`return !(...)` folds).
- *Float compare `p->y <= b->b.y + h->f10` with the original's load and add order*: two
  inlines, `t212_below(h->f4, t212_top(h, b))` (0x2138E0; 0x213790 matched with a plain
  `f32 y = b->b.y + h->f10;` that is used twice).
- *Spill-slot order of two u8 locals* (`sb 0xC0` / `0xD0`) follows the declaration order of
  the uninitialised locals (0x2150D0 `u8 k1; u8 k0;`, 0x215310 `u8 k0; u8 k1;`); same for the
  s-registers of `Eff *f; void *a;` in 0x213EF0.

## Unit boundary

- **tu_002166E0 (0x2166E0–0x2167F0, func_002166E0) belongs to this file.** Its only data is
  the .data table D_003693E0 (row tu_002166E0 0x3693E0–0x369450), whose 7 words are exactly
  this file's last 7 functions (0x215D80 .. 0x216630; they have no other callers), and it
  runs the same cell / OBJ_SEEN scan as 0x2158E0 / 0x215B50 (same D_005F2C50 cells).
  func_002166E0 matches inside `staging/tu_00212E40.c` (last function). Proposed rows:
  .text 0x212E40–0x2167F0 (40 functions), .data 0x3693E0–0x369450 for this unit.
  The table itself is only 0x3693E0–0x369400 (7 pointers + a zero); 0x369400–0x369450 is
  unlabelled u16 data with no reference found - it stays with the row as the map has it.
- **tu_00211C00 (0x211C00–0x212E40, before) stays separate** (soft evidence only): the same
  family (SecretsScene.c calls its 0x2121D0 / 0x2126F0 / 0x212BE0; it uses func_002081F0 /
  81B0 / 210670 / 210690 / 208310 / 2082B0, OBJ_SEEN, SPR 0x1D0 / 0x1D4), but no call in
  either direction, no shared private data, no table mixing rows.
- Static callees: func_002130D0 (callers 0x213260 / 0x2133F0 keep a1 / t4 across the call)
  and func_00213790 (0x214180 / 0x215780 keep v0 / t2) - both inside this file, defined
  above their callers. Everything else is global (the table entries must be).

## Promotion list

- If the boundary change is accepted (file map: merge rows tu_00212E40 and tu_002166E0 into
  `0x212E40-0x2167F0`), `config/units.csv` row, between `tu_0020ABD0,c,0x20ABD0-0x210220,...`
  and `ev_config,c,0x2167F0-0x2179F0,...`:
  `tu_00212E40,c,0x212E40-0x2167F0,,,`
  (rodata / data / sdata empty: D_003693E0 stays asm data, extern in the C file; it could
  become C data later as `void (*D_003693E0[])(T212Hit *, u32) = { func_00215D80, ... , 0 };`
  plus the unlabelled 0x369400–0x369450).
- If not: cut func_002166E0 (the last function; no static callee, no shared static) out and
  use `tu_00212E40,c,0x212E40-0x2166E0,,,`.
- Parked: func_00213E20 stays asm (`staging/nonmatching/tu_00212E40/func_00213E20.c` →
  `nonmatching/tu_00212E40/`); the staging file declares its prototype under "this unit".
- Static: func_002130D0, func_00213790. Global: the other 37 C functions.
- Headers: none needed. SecretsScene.c declares func_002158E0 / func_00215B50 with
  `SecHit *`, StgTexture.c declares `func_002166E0(SecHit *, int)` - local copies, fine
  (this file's `T212Hit` is the same 0x30 layout with typed members).
- Prototype differences with other units (all local prototypes, no header conflict):
  func_002082E0 / 08310 / 08340 take `T212Ent *` here (`u16 *` in StgTexture.c), and
  func_00208310 / 08340 return `int` here (`u8` in StgTexture.c); func_002BA640 is `int`
  here (ObjAction.c defines it `u8`); func_001C5EE0 takes `u8` here (`int` in StateBattle.c).
- New local types: `T212Box`, `T212Hit`, `T212Cell`, `T212Ent`; helpers `t212_*` /
  `T212_*` - all unit-prefixed.

## What remains

- func_00213E20 (parked, 92.2%, register colouring of one sum).

## For the next review

- Boundary: tu_002166E0 joins this unit (above); the file map needs the merge before
  promotion (or the fallback row without func_002166E0).
- Several asm callees are typed `int` here where other units have `u8`
  (func_00208310 / 08340, func_002BA640): the original's prototypes probably returned int and
  the callers masked where they stored to u8.
