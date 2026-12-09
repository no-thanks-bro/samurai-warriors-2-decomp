# Batch 159 — tu_00211C00 and tu_002EC250 from scratch (harness only)

## Summary

- **tu_00211C00** (0x211C00–0x212E40): new staging file `staging/tu_00211C00.c`,
  **8 of 8 functions MATCH** (1158 instructions, 0x1218 bytes), nothing parked.
  It belongs to tu_00212E40's family (batch 156): the **ground-height probes** for a point.
  The probe record is SecretsScene.c's HitObj (0x40, here `T211Hit`): point `f0`, the
  ground height `f10` / `f14`, a 1-bit flag at 0x18, the ground normal `f30`. For every stage
  object (Obj70, SPR 0x1D0) on the cells under the point (func_00194A50, OBJ_SEEN bits) it
  takes the object's box (SPR 0x1D4) or each shape box of its record entries
  (func_00210670 / func_00210690): flat tops (kind 4) and ramps (kinds 0..3, turned by
  `(kind + o->f5B + e->f8) % 4`; func_00211C00 gives the ramp height, func_00211CD0 its normal).
  SecretsScene.c calls func_002121D0 / func_002126F0 / func_00212BE0.
  No .rodata / .bss of its own (`tools/rodata_range.py --staging` → no .rodata).
- **tu_002EC250** (0x2EC250–0x2ECBE0): new staging file `staging/tu_002EC250.c`,
  **14 of 16 functions MATCH** (192 instructions, 0x300 bytes), **2 parked**:
  func_002EC2D0 (0x280) at 93.0% and func_002EC600 (0x3A0) at 83.2%
  (`staging/nonmatching/tu_002EC250/`). The unit is a **posed character figure**
  (`T2ecObj`, 0x270; ModelSugo6.c's SgObjB starts with it): a ModelInst2 of model resource
  f70 (ModelManager.c's D_0051F8A0[]), up to four weapons (Weapon.c's Wp, from weapon set
  f74), a matrix from scale f40 / rotation f50 / position f60, a motion (f8C at frame f88)
  from motion set f78 (D_004C45E8[], 0xD0 each), and for a horse (f70 == 0x3C) the object at
  f250 (tu_002F3AD0). The eleven small functions at the end are its accessors (ModelSugo6.c's
  func_002E7D30 uses them).
- The queue's part 3 (tu_001F5F00) was **not started** (budget; see "What remains").
- `tools/loop_guards.py --unit`: no constant-init guards in either unit.
- Checks (live `include/`):
  - `tools/verify.sh staging/tu_00211C00.c` → 8/8, VERIFY PASS
  - `tools/verify.sh staging/tu_002EC250.c` → 14/14, VERIFY PASS
  - `tools/dk.sh python3 tools/mwcc_try.py staging/tu_002EC250.c --variants staging/nonmatching/tu_002EC250/func_002EC2D0.c` → 93.0%
  - `... --variants staging/nonmatching/tu_002EC250/func_002EC600.c` → 83.2%
  - `tools/pragma_variants.py --set all` on each parked function: no setting changes the score.

## Per-function table

Runs = compiles that touched the function (the first "draft all, compile once" run counts).

### tu_00211C00

| function | size | runs | what made it match |
|---|---|---|---|
| func_00211C00 (static) | 0xD0 | 2 | a `d` local for the denominator, assigned before `t = num / d` (the FPRs were swapped); must be static and defined above its callers |
| func_00211CD0 (static) | 0x1F0 | 3 | every branch in the order d, t, n.x, n.y, n.z, n.w (n.y is `a.x - b.x`, x in the original too) |
| func_00211EC0 (static) | 0x310 | 5 | `(u8)m == 0` (the andi copy), declarations n, m, j, e (perm run), `q = func_00210690(e->id); k = q[j];` |
| func_002121D0 | 0x2D0 | 2 | block-local `QVec *p = h->f0;` declared before `T211Box *b` (b / p were swapped) |
| func_002124A0 (static) | 0x250 | 1 | first try |
| func_002126F0 | 0x260 | 2 | `t211_top` as an if / return inline (a ternary materialised the flag differently) |
| func_00212950 (static) | 0x290 | 2 | declare `mask` before `b` (the SPR lui was scheduled first) |
| func_00212BE0 | 0x260 | 2 | as func_002126F0 |

Linkage: func_00211C00 must be static (global, its callers drop to 53.3% / 59.1%: they keep
a3 / v1 live across the call only for a static callee defined above). The other static ones
match static or global; they are static because only this file calls them.

### tu_002EC250

| function | size | runs | what made it match |
|---|---|---|---|
| func_002EC250 | 0x80 | 1 | first try (`t2ec_rest` inline: scale 1,1,1,0 / rotation 0 / position 0,0,0,1) |
| func_002EC2D0 | 0x280 | ~16 | **PARKED 93.0%** (below) |
| func_002EC550 | 0xB0 | 1 | first try |
| func_002EC600 | 0x3A0 | ~18 | **PARKED 83.2%** (below) |
| func_002EC9A0 | 0xC0 | 1 | first try |
| func_002ECA60 / 2ECAB0 / 2ECB00 | 0x40 each | 1 | first try: `&D_004C45E8[o->f78].f00 / f20 / f10 [k]` |
| func_002ECAA0 / 2ECAF0 / 2ECB40 | 0x10 each | 1 | first try (f88, w[0].f64, w[1].f64) |
| func_002ECB50 / 2ECBC0 / 2ECBD0 | 0x10 each | 1 | first try (set motion + frame of the figure, weapon 0, weapon 1) |
| func_002ECB60 / 2ECB90 | 0x30 each | 1 | first try: `T2ecWp *w = &o->w[0]; return w->big && w->mdl;` |

Both parked functions went over the run cap: they moved a lot late (0x2EC2D0 40% → 93%,
0x2EC600 53% → 83%), so I kept going while each run still gained something.

## Parked

- **func_002EC2D0** (0x280) 93.0%, 11 bad, 157 / 157: register colouring only. The original
  keeps the weapon-entry pointer (r + 3, step 2) in s3 and the compiler's weapon IV
  (o + i * 0x70) in s4; here they are swapped. An explicit `w = o->w; w++` pointer gets the
  colours right (96.8%) but has its own IV base (o + 0x90). The parked file lists what was tried.
- **func_002EC600** (0x3A0) 83.2%, 42 bad, 232 / 230: everything outside the key loop is exact,
  and so are the loop's long-lived registers. The original extracts the type `(w >> 8) & 0x1F`
  inside the bone block. Here it is extracted at the top, which costs 2 more instructions and
  swaps the temporaries' colours. Moving it into the block flips the whole colouring back to
  54% (o in s0, h a1, constant 1 in v0), so this is a colouring-order effect. The parked file
  has the details.
- While func_002EC600 is asm, its jump table (jtbl_0038F4F0, .rodata 0x38F4F0–0x38F510) goes
  with the asm. The C file has no .rodata of its own.

## New idioms

These are for the guide at the next promotion.

- *A ternary inside an inline is not the same as if / return*: `t211_on(p, b) ? b->a.y : 0.0f`
  materialised the flag differently; `if (t211_on(p, b)) return b->a.y; return 0.0f;` matched
  (0x2126F0 / 0x212BE0).
- *`(u8)m == 0` on a u8 that was built with `|=`* gives the original's `andi s0` copy
  (0x211EC0).
- *`q = f(x); k = q[j];` versus `k = f(x)[j];`*: the two spellings put the operands of the
  `addu` in opposite orders (0x211EC0).
- *Inlines nested more than two deep turn into calls*: a box-loop inline that called
  `t211_flat` inside a scan made `t211_flat` a real `jal` (30%); write the loop in place.
- *A static callee defined above its callers lets them keep a3 / v1 live across the call*
  (func_00211C00). As a global it breaks both callers.
- *`x > 0x1A` versus `x >= 0x1B` for a u8 in an `if`*: `>` gives the original's
  `slti at; bnez at`, and `>=` gives `slti v0; bnez v0` (0x2EC600).
- *`t - prev` with t == 0*: as a literal, `0.0f - prev` folds to `neg.s`. Passing t as an
  inline parameter (the call gives 0.0f) keeps the original's `sub.s f, f7, prev` and the shared
  `mtc1 zero, f7`.
- *An address computed again instead of reused*: `D_0051F8A0[ch].o10` after
  `Model *md = &D_0051F8A0[ch].m[0]` is CSE'd onto md's index. The original computes
  `ch * 0x150` again, which a one-line inline `t2ec_o10(ch)` returning the address gives
  (0x2EC2D0).
- *For-increment order*: `for (i = 0, e = r->e[0]; i < 4; e++, i++)` puts `addiu i` before the
  `slti` and the pointer step in the delay slot. `i++, e++` reverses them.
- *A copied decoder in the style of its model*: writing 0x2EC600's key loop like
  tu_00147B30's func_00147D80 (all locals declared at the top of the inline, u32 counter)
  moved the loop's colouring from 54% to 83%. The order of those declarations made no
  difference (120 permutations).
- `T *const a = (T *)D_u8array;` as a block-local (guide's `T *const r = &global`) also works
  for a u8[] extern used through a cast: it gives the `lui / addiu / lw 0` of the original.

## Promotion list

### staging/tu_00211C00.c → src/tu_00211C00.c

- `config/units.csv` row: `tu_00211C00,c,0x211C00-0x212E40,,,`, between tu_00211A80's row and
  tu_00212E40's. No data ranges.
- Global: func_002121D0, func_002126F0, func_00212BE0. SecretsScene.c declares them as
  `extern void func_002121D0(HitObj *); extern float func_002126F0(void *);
  extern float func_00212BE0(void *);`. Static: the other five.
- Prototypes:
  - func_00194A50 is `void *(Vec *, int)` in Stage.c; here it is a local
    `void *(QVec *, int)` (not shared).
  - func_00208310 / func_00208340 take `(T211Ent *, u8)` here.
  - func_00210670 / func_00210690 are local prototypes too (asm units).
- Types: `T211Hit` is SecretsScene.c's HitObj (0x40), `T211Box` the SPR 0x1D4 box (two
  QVecs), `T211Ent` a record entry (u16 id, f8 turn). When both units are promoted, a shared
  header with tu_00212E40's T212 types could replace both views.

### staging/tu_002EC250.c → src/tu_002EC250.c

- `config/units.csv` row: `tu_002EC250,c,0x2EC250-0x2ECBE0,,,` while func_002EC600 is asm.
  When func_002EC600 matches, the row gets `.rodata 0x38F4F0-0x38F510` (its jump table, 6
  words padded to 0x20).
- Parked: func_002EC2D0 and func_002EC600 → `INCLUDE_ASM`. Their files move to
  `nonmatching/tu_002EC250/`.
- All 14 C functions are global (ModelSugo6.c calls them).
- ModelSugo6.c declares them with `SgObjB *`, and `T2ecObj` is SgObjB's first 0x270 bytes.
  The views: `T2ecWp` = Weapon.c's Wp, `T2ecWm` / `T2ecWe` = Weapon.c's WpMdl, `T2ecMi` =
  model.h's ModelInst2, `T2ecBone` / `T2ecMdl` / `T2ecKeys` / `T2ecAnm` = tu_00147B30.c's
  T147Bone / T147Mdl / T147KeyHdr / T147Anm, `T2ecRes` = ModelManager.c's MdlRes,
  `T2ecMset` = tu_00151020.c's AnmSet.
- Externs:
  - `D_0051F8A0` (ModelManager.c MdlRes[64])
  - `D_004C45E8` (tu_00151020.c's AnmSet)
  - `D_004C45B0` as `u8[]`, as in MotionManager.c (the parked func_002EC600 needs the u8[]
    form)
- Callee prototypes that differ from their homes:
  - func_002F3990 is `u8` in HorseModel.c; here it is `int`, like tu_001E2F60.c.
  - func_0016BFA0 returns WpMdl * in Weapon.c; here it returns T2ecWm *.
  - func_001C5940 / func_001C5990 return ModelInst2 *; here they return T2ecMi *.
  - func_001499F0 comes from model.h, with a `(ModelInst2 *)` cast.

## Unit boundary

- **tu_00211C00, start**: the row before, tu_00211A80, is unrelated: a Chara part-matrix VU0
  function that uses D_00484350, the D_0037BCF0 / F1 rodata and func_00169350, and is called
  from tu_00167600.
- **tu_00211C00 / tu_00212E40 (one file?)**: there is **no hard evidence**. Nothing calls
  across the two rows, and they share no private data. They use the same helpers
  (func_002081B0 / func_002081F0 / func_00210670 / func_00210690, OBJ_SEEN cell scans) and
  sibling record types, which is soft evidence only. Keep both rows.
- **tu_002EC250, start**: the row before is FlagModel.c, which is a different object.
- **tu_002EC250, end**: 0x2ECBE0 is right. tu_002ECBE0 is a different object: a D_005CFB10
  pool of 0x110 records with its own .sbss counters D_0039C754 / D_0039C758, and other callers.
- The eleven accessors 0x2ECA60–0x2ECBD0 belong to tu_002EC250: they use the same 0x270
  object, and ModelSugo6.c's func_002E7D30 is their only caller.
- No row changes.

## What remains

- func_002EC2D0 (93.0%) and func_002EC600 (83.2%) are parked; the parked files list the leads.
- Queue part 3, **tu_001F5F00** (0x1F5F00–0x1F6F20, 11 functions), was not started. Its types
  are in `src/tu_001F2180.c` / `include/tu_001F2180.h`. 0x1F6A10 (0x510) is a candidate for
  the loop-alignment pragma.

## For the next review

- Neither unit needs a boundary change.
- func_002EC600's key loop has two stable colourings, switched by where the type extraction
  sits. This might be worth a small study, since the same decoder shape (func_00147D80) may
  appear again in other model units.
- Both parked functions went over the per-function run cap, because they kept gaining (see
  the table).
