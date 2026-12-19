# Batch 282 (harness-only) - the row tu_001B2E80, then two functions of tu_0024BF70 / tu_0024C7F0

## Part A: the row tu_001B2E80 (staging)

### Summary

New staging file `staging/tu_001B2E80.c` (row 0x1B2E80-0x1B4A30, 6 functions): **4 MATCH**
(func_001B2E80, func_001B2F90, func_001B3320, func_001B3A30; 0x16C + 0x388 + 0xE4 + 0x54 =
0x5C4 bytes of code, 372 instructions), **func_001B3410 parked at 98.7%** (registers, 6 bad),
the giant func_001B3A90 (0xFA0) left as `/* func_001B3A90: asm */` (no twin: best 0.21,
func_00332500). Check: `tools/verify.sh staging/tu_001B2E80.c` -> `4/4 match`, `VERIFY PASS`;
`tools/check_parked.sh staging/nonmatching/tu_001B2E80/func_001B3410.c` -> `OK 98.7%`.
`tools/loop_guards.py --unit tu_001B2E80`: 0 guards. No `LABELS:` line, no warning.
**The row is the head of src/Bullet.c** (calls both ways, the same object type): see "Unit
boundary: tu_001B2E80" - `NEEDS FABLE: yes - boundary`.

What the row is: the start of a bullet / effect object (the 0xC0 records of MotionManager.h's
pool D_004BD2F0 = Bullet.c's `Bullet`) from its 0x48-byte parameter record (LINKDATA file
0x152 at D_0039C4F0 + 0x10 = Bullet.c's `BulletOwner`, extended here to 0x48 bytes).

### Functions

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| func_001B2E80 | 0x110 | 4 | random XZ direction: `a = a + blt_rnd(lo, hi); a = wrap_h(a); vu0Micro20(a, &v->x, &v->z)`; blt_rnd = `u32 k = rand % 0xFFFF; f32 s = (hi - lo) / 65535.0f; return lo + s * (f32)k;` |
| func_001B2F90 | 0x390 | 5 | nearest character in front: `BLT_WRAP(vu0Micro30(n.x, n.z))` (a macro: the asm runs again in each arm, as the original), n declared before d, the side test `(k = self->f154, c->f154 != k)` with a u8 k |
| func_001B3320 | 0xF0 | 4 | `g = o->f114->f80.z;` before `h = e->f78 + (int)a->f3A;` (regwhatif: number the f114 load first), `vu0CopyVector(&e->f40, &o->f90)` |
| func_001B3410 | 0x620 | 5 + sweep | PARKED 98.7% (below) |
| func_001B3A30 | 0x60 | 1 | first draft |
| func_001B3A90 | 0xFA0 | 0 | placeholder (giant, no twin) |

### Parked

- **func_001B3410** (0x620) best **98.7%**, class `[regs]`, 6 bad: only the two constants of
  `func_001B2E80(&e->f50, -3.1415927f, 3.1415927f, 0.0f)` - ours -pi / pi in v1 / v0, the
  original a0 / v1. `tools/regwhatif.py`: no renumbering, the interference graph differs (in
  ours one constant-temp web reaches from the 180.0f of the f42 block to the pi of the f40
  block; two values in the original). Tried: 16-version template (early return nested /
  combined, f96 if / ternary, k u8 / int, `f40 > 0` / `!= 0`), 8 forms of the ready test, 5
  forms of the call (inline wrappers, locals, `0`), the full pragma sweep (57): none better.
  Lead: the f42 / f41 block in another shape (degree conversions in locals or an inline, the
  axis normalised into another local) to split the web, or a value live across the f40 block.
  File: `staging/nonmatching/tu_001B2E80/func_001B3410.c` (variants file against the staging
  file).

### New idioms (for the guide at the promotion)

- *A whole roll expression repeated in all three arms of an angle wrap* (`[flow]`, 3x the
  divu / cvt code): `wrap_h(a + x)` - MWCC substitutes an inline's unmodified argument
  expression into the body; assign first (`a = a + x; a = wrap_h(a);`).
- *`lo + s * k` random float with the 0xFFFF divisor built before 65535.0f and `madd.s
  s, k`*: an inline `u32 k = rand % 0xFFFF; f32 s = (hi - lo) / 65535.0f; return lo + s *
  (f32)k;` (`(hi - lo) / 65535.0f * (f32)k` gives `madd.s k, s`; the roll inside the
  expression builds 65535.0f first).
- *u8 field -> float as `mtc1; cvt.s.w` without the unsigned `bltz` path*: cast `(int)a->f3A`
  (a plain u8 converts as unsigned) - func_001B3320, func_001B3410.
- *An atan2 (vcallms 0x30) computed again in each arm of the wrap*: `BLT_WRAP(vu0Micro30(x,
  z))` as a macro (tu_00332E20.c's T33_WRAP form) - func_001B2F90.
- *`lbu` of self->f before c->f but `beq c, self`* (`[regs]`, two loads swapped): `(k =
  self->f154, c->f154 != k)` with a u8 local inside the `&&` chain.
- *A bool as `beqz; b; li 1 / daddu 0` from an inline*: int return `x ? 1 : 0` (u8 return or
  `!= 0` give `sltu`) - the staging file's blt_mdl_ready.

### Promotion list: staging/tu_001B2E80.c

Preferred: **merge into src/Bullet.c** (see "Unit boundary"):

- `config/units.csv`: the Bullet row (now `Bullet,c,0x1B4A30-0x1B5390,0x377D40-0x377D4C,,`)
  becomes `Bullet,c,0x1B2E80-0x1B5390,0x377D40-0x377D4C,,` (the rodata column unchanged: this row's
  C uses no .rodata, `tools/rodata_range.py --staging`: "use no .rodata"). Join the
  `config/file_map.csv` .text rows tu_001B2E80 + Bullet.c (0x1B2E80-0x1B5390, Bullet.c) and
  set `config/functions.csv` tu_name of the 6 functions to Bullet.
- src/Bullet.c: this file's body goes at its top, after the includes; add the includes
  `SecretsScene.h`, `tu_002DBD20.h`, `macros.h` (drop Bullet.c's own `#define SPR` above
  func_001B4D70 - same text as macros.h's); replace Bullet.c's `Bullet` / `BulletOwner` by
  this file's (a superset: f00..f60 QVecs, f74 / f7C / f84, fA8; f88 void * -> Chara *, fA4 int
  -> Chara *, f98 / f9C / fB8 int -> void *; BulletOwner 0x48 bytes) and drop the duplicate
  `BulletVec` / `BulletInst` typedefs; Bullet.c's `extern void func_001B3A30(Bullet *);`
  becomes redundant. Placeholders: func_001B3410 PARKED (`INCLUDE_ASM`), func_001B3A90 asm.
  Move `staging/nonmatching/tu_001B2E80/func_001B3410.c` to `nonmatching/Bullet/` and change
  its header's "against staging/tu_001B2E80.c" / re-run line to src/Bullet.c.
- Alternative (own unit): `tu_001B2E80,c,0x1B2E80-0x1B4A30,,,` between the rows cmnparts and
  Bullet.
- Data: no .rodata, .data, .bss of its own. Externs: D_00484350 (types.h), D_00377170
  (types.h, lqc2 up vector), D_00515060 (ModelManager.h; the original addresses `.f8` as
  D_00515068), **D_0036C630** (`extern u8 D_0036C630[];` local; .data inside ItemModel.c's
  .data row 0x36C570-0x36C6C0, its only user is func_001B3410).
- Linkage: all global now. func_001B2E80 (callers func_001B3410 / func_001B3A90) and
  func_001B2F90 (caller func_001B3410) have only same-file callers: static candidates for
  `tools/static_scan.py` after the promotion (both match as global; their callers are asm).
  func_001B3320 / func_001B3410 / func_001B3A30 stay global.
- Local helpers: blt_rand (the SPR 0x15C LCG), blt_rnd, BLT_WRAP, blt_mdl_ready (used by the
  parked func_001B3410 - keep it), blt_abs. wrap_h comes from vu0.h.
- Local prototypes of other units (header worklist):
  - `ModelInst *func_001C5B70(void);` (ModelManager.c, global, not in ModelManager.h);
  - `void func_00257A50(int k, void **a, void **b, void **c, BulletVec *p, BulletVec *d, Chara
    *o);` (tu_00257480, asm; no declaration anywhere before);
  - `void func_00258570(void *a, void *b, void *c);` (tu_00257480.c defines it with `HxFx *,
    HxFx *, HxSlot *`).
- Callers that disagree (types only, no codegen effect):
  - func_001B3410: `(Eff *, void *, QVec *, QVec *, Chara *)` in tu_001D5740.c, tu_00212E40.c,
    tu_0024D360.c, tu_002DC670.c, tu_00300360.c; `(Eff *, void *, Vec *, Vec *, Chara *)` in
    tu_00151020.c; `(Eff *, void *, void *, void *, void *)` in tu_00332E20.c; here
    `(Bullet *, BulletOwner *, BulletVec *, BulletVec *, Chara *)`.
  - func_001B3A30: `(Bullet *)` Bullet.c, `(Eff *)` tu_00151020.c / tu_00300360.c.
  - func_001B3320: tu_00151020.c `(Eff *e, void *a, void *b, Vec *pos, void *c)`.
  - Bullet (Bullet.c) and Eff (MotionManager.h) are the same 0xC0 object: one type for both
    is a later header step (Eff's int f70 is the BulletOwner pointer).

### Unit boundary: tu_001B2E80

- **End (0x1B4A30, Bullet.c): one source file.** Calls go both ways: func_001B3A90 calls
  Bullet.c's func_001B4A30, func_001B4B40 and func_001B4B70; Bullet.c's func_001B4A30 calls
  func_001B3A30. Both work on the same object (Bullet.c's `Bullet` = MotionManager.h's Eff, the
  D_004BD2F0 pool; func_001B4A30 is its release, func_001B3410 its start) and the same record
  type (Bullet.c's BulletOwner = this row's parameter record, LINKDATA 0x152 loaded by
  Bullet.c's func_001B4E90). The row has no data of its own, so no data order speaks against
  it. Proposed: Bullet.c = 0x1B2E80-0x1B5390 (rows tu_001B2E80 + Bullet.c).
- **Start (0x1B2E80, cmnparts.c): a real boundary.** No calls either way between cmnparts.c
  and this row, no shared data; cmnparts.c has its own __FILE__ string, .data and .bss rows.

### What remains, next group

- func_001B3410 (98.7%, lead above), func_001B3A90 (0xFA0 giant, the per-frame step; callees
  func_001B2E80, func_001FAEB0, func_001FA700, func_001B3A30, func_001B4B40, func_001B3410,
  func_001B4B70, func_001B4A30) - after the merge with Bullet.c, Bullet.c's func_001B4B70
  (parked 85.7%) and func_001B3A90 are the unit's open functions.

### For the next review

- Boundary decision: merge into src/Bullet.c (preferred) or own unit - a promotion item.
- The f42 / f41 block lead for func_001B3410 could be one study run (it is 6 instructions from
  a match).
- Tool calls used (Part A): about 65; compile runs 19 (+ 1 pragma sweep, 3 regwhatif).
