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

## Part B: func_0024C240 (row tu_0024BF70) and func_0024CA70 (row tu_0024C7F0)

### Summary

Both large functions batch 254 left **match** (templates, 3 compile runs each to the match):

- **func_0024CA70** (0x760, 472 insns, row tu_0024C7F0): **MATCH**, and it does **not** need
  func_0024C7F0 as C - it matches with func_0024C7F0 as an extern (= an `INCLUDE_ASM` function of
  the same file) and with the parked copy as the static C function above it.
  File: `staging/nonmatching/tu_0024C7F0/func_0024CA70.c` (standalone, header "best 100%").
- **func_0024C240** (0x5B0, 361 insns, row tu_0024BF70): **MATCH, but only with func_0024BF70 as
  the static C function above it** (it keeps the func_001C5E80 result in t9 across the eight
  calls; with func_0024BF70 as an extern: 97.8%, one more saved register and a 0xA0 frame).
  func_0024BF70 itself stays 90.4%, so func_0024C240 waits for it - the same situation as
  func_0024D1D0 / func_0024C7F0. File: `staging/nonmatching/tu_0024BF70/func_0024C240.c`.
- `staging/nonmatching/tu_0024BF70/func_0024BF70.c`: def and the return are u16 now (what its
  caller needs; still 90.4%), one header line.
- Checks (against the live include/, no `-I scratch`):
  `tools/dk.sh python3 tools/mwcc_try.py staging/nonmatching/tu_0024C7F0/func_0024CA70.c --data` ->
  `func_0024CA70 MATCH 0 bad orig 472 comp 472 100.0%`;
  `tools/dk.sh python3 tools/mwcc_try.py staging/nonmatching/tu_0024BF70/func_0024C240.c --data` ->
  `func_0024C240 MATCH 0 bad orig 361 comp 361 100.0%`;
  `tools/check_parked.sh staging/nonmatching/tu_0024BF70 staging/nonmatching/tu_0024C7F0` ->
  `parked files: 5 OK 5 (MATCH 3) BROKEN 0` (func_0024BF70 90.4%, func_0024C7F0 61.6%, the three
  others MATCH). No `LABELS:` line, no warning. `tools/loop_guards.py --unit tu_0024BF70` / `--unit
  tu_0024C7F0`: 0 guards each. No switch has a jump table (both are compare chains).
- Committed in study mode (no staging unit file in this part; the paths are the two
  `staging/nonmatching/` directories).

### Functions

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| func_0024C240 | 0x5B0 | 3 (+3 checks) | u16 return (int 38-50%); func_0024BF70's def u16 (an int def: `andi a1` before each of the 8 calls, 87.3%); no `default:` in the switch (95.8%); `Mov *mv = &c->m; Act *a = mv->f30;` first (regwhatif: number mv after id, before a; a = c->m.f30 first left a / t / mv in s2 / s1 / s0) |
| func_0024CA70 | 0x760 | 3 (+1 check) | `(u32)(id - 0xA) < 4` in an inline bool; vu0CopyVector for the lq / sq a2 copy; `if (a->f18 & 0x40020) return id; return id = 0x1C;`; u16 return |

Run log: func_0024C240 run 1 = 8-version template (return u16 / int, 0x6E re-pick if-else /
early return, the 0x5D test re-read / local) 87.3%; run 2 (def u16, no default) 95.8%
`[regs]`, regwhatif; run 3 = 72-version sweep (4 declaration orders x 3 assignment orders):
every "mv first" version MATCH. Checks: the initialiser form, the helper's return u16 / int,
the helper as an extern (97.8%). func_0024CA70 run 1 = 36 versions (inline bool form x return
form x loop form x `>= 2` form) 97.0%; run 2 range / copy forms 96.6% (the range fixed, the copy
left); run 3 with vu0CopyVector: 8 of 12 MATCH (the `ret` and `tern` forms of the 0x1C return;
the loop and the `>= 2` spellings make no difference). Check: func_0024C7F0 as an extern: MATCH.

### Parked

- **func_0024C240**: best 100% here, parked only because its callee func_0024BF70 is 90.4%
  (register allocation; its file's header has the leads). Once func_0024BF70 matches, copy both.
- No new parked function; no pragma sweep was needed (nothing parked below 100%).

### New idioms (for the guide at the promotion)

- *`addiu s3, zero, C; daddu v0, s3` and a jump of its own to the epilogue (not the shared
  `daddu v0, s3` return block), the other arm `b; daddu v0, s3`*: a u16 local assigned in a
  return, `if (x) return id; return id = 0x1C;` (`if (!x) id = 0x1C; return id;` 96.2%) -
  func_0024CA70. The assignment expression gets `addiu`, a plain `id = C;` statement `daddiu`.
- *Case constants in v0 (`daddiu v0, C`) where the original assigns the local (`daddiu s3, C`)
  and returns through one `daddu v0, s3`*: drop the switch's `default: return id;` - the default
  path must reach the final `return id` too, so the local's web stays one register
  (func_0024C240, 87% -> 95.8%).
- *A u16 id passed on unmasked (`daddu a1, s3`) to a static helper*: the helper's parameter is
  u16 (an int parameter: `andi a1, s3, 0xFFFF` before every call) - func_0024C240 /
  func_0024BF70, as batch 254 found for func_0024D1D0 / func_0024C7F0.
- *`addiu v0, a0, -0xA; sltiu at, v0, 4` after a `beq` of 0x15*: `id == 0x15 || (u32)(id - 0xA)
  < 4` in an inline returning 1 / 0 (`id >= 0xA && id <= 0xD` gives `slti; bnez; slti`, the `==`
  chain 0xA..0xD loses two addiu) - func_0024CA70.
- *An `addiu v1, s2, 0x20; addiu v0, s4, 0x70; lq a2, 0(v0); sq a2, 0(v1)` copy*: vu0CopyVector
  (vu0.h; a struct assignment or an inline `*d = *s` folds the offsets into the lq / sq) -
  func_0024CA70.
- *a / t / mv in rotated s-registers when mv = &c->m and a = c->m.f30 are both locals*: define
  mv first and read a through it (`Mov *mv = &c->m; Act *a = mv->f30;`) - func_0024C240.

### What a later promotion of the two rows needs

Neither row has a staging file; the rows are one source file each (batch 254's "Unit
boundary" sections, unchanged: tu_0024BF70 = func_0024BF70 + func_0024C240, tu_0024C7F0 =
func_0024C7F0 + func_0024CA70 + func_0024D1D0 with .rodata 0x389CA0-0x389CB0).

- **tu_0024C7F0 can be promoted now with one C function**: row
  `tu_0024C7F0,c,0x24C7F0-0x24D360,,,` (in `config/units.csv` between `tu_0024A2C0,c,...`
  and `tu_0024D360,c,0x24D360-0x24DAA0,,,`; tu_0024A750 and tu_0024BF70 have no row yet). The rodata column stays **empty**: `tools/rodata_range.py
  --staging staging/nonmatching/tu_0024C7F0/func_0024CA70.c` -> "its C functions use no
  .rodata - leave the rodata column empty"; D_00389CA0 (u16[3], only user func_0024CA70) stays
  an extern. Body: `INCLUDE_ASM` func_0024C7F0, this file's func_0024CA70 (with its head:
  rand_sp, T24C_F40, T24C_NODIR, t24c_lr, the prototype of func_0024C7F0 as
  `int func_0024C7F0(Chara *c, u16 def, int kind);`), `INCLUDE_ASM` func_0024D1D0. Both parked
  files move to `nonmatching/tu_0024C7F0/`; func_0024D1D0 matches as soon as func_0024C7F0 does
  (then func_0024C7F0 becomes `static`, defined above func_0024CA70).
- **tu_0024BF70 waits** for func_0024BF70 (90.4%): func_0024C240 matches only with it as static
  C above it. Row then: `tu_0024BF70,c,0x24BF70-0x24C7F0,,,` (no data; right above the
  tu_0024C7F0 row), func_0024BF70 `static
  u16 func_0024BF70(Chara *c, u16 def, int kind)`.
- Linkage: func_0024BF70 and func_0024C7F0 are static (only same-file callers);
  func_0024C240, func_0024CA70, func_0024D1D0 stay global (callers in tu_00151020.c).
- Local prototypes of other units (no header declares them; header worklist):
  `int func_001C5E80(int i);` (tu_001C5DE0.c), `void func_00151C00(Chara *o);` (tu_00151020.c),
  `int func_00278060(Chara *c);` and `u16 func_00278190(Chara *c);` (tu_00277F50.c),
  `extern u32 D_005BD9C0[];` (declared locally in four C files already). func_0024A500 /
  func_0024A690 come from tu_0024A2C0.h, func_0025C020 from tu_00258A10.h (types agree).
- Callers that disagree (types only): tu_00151020.c declares `int func_0024C240(Chara *o, int
  *f, int m);` and `int func_0024CA70(Chara *o, Atk *t);` - the definitions return **u16**
  (func_0024C240 needs it: an int return 38-50%; func_0024CA70 matched with u16, int not
  tried). tu_00151020.c also has its four declarations of func_0024C240 / func_0024AAE0 /
  func_0024CA70 / func_0024D1D0 written **twice** (two identical blocks above `act_pick`) - a
  clean-up for the real-build lane.
- Type views used (file-local; a later header step could name them): T24BMs gains `u8 f1C`
  at 0x1C (the argument of func_001C5E80); Mov + 0x40 read as an int (`T24C_F40`, types.h's
  Mov has `pad40[4]` there).

### Unit boundary

- tu_0024BF70 / tu_0024C7F0: unchanged from batch 254 (each row one file; func_0024C240 is
  func_0024BF70's only caller, func_0024CA70 and func_0024D1D0 are func_0024C7F0's only
  callers). No new evidence for joining the two rows: no calls between them, the only data is
  tu_0024C7F0's .rodata.

### What remains, next group

- func_0024BF70 (90.4%) and func_0024C7F0 (61.6%), the two twins of the level-pick helper
  (register allocation): when one of them matches, the other two functions of its row follow
  at once (func_0024C240 / func_0024D1D0 copy-paste). A study of the pair is the next step.

### For the next review

- tu_0024C7F0 is promotable now with func_0024CA70 as its one C function (the list above) -
  a small real-build item. tu_0024BF70 is not (it waits for func_0024BF70).
- tu_00151020.c's doubled declaration block (lines 2217-2225) - a real-build clean-up.
- Tool calls used (Part B): about 50; compile runs 6 to the two matches (+4 checks).
