# Batch 254 (harness only): the rows before StateShop.c (0x2DB8E0-0x2DD390) and the two rows batch 242 left (0x24BF70-0x24D360)

## Summary

- Four staging files, one per file-map row before StateShop.c: **staging/tu_002DB8E0.c**
  (6/6), **staging/tu_002DBD20.c** (4/4), **staging/tu_002DC210.c** (2/2),
  **staging/tu_002DC670.c** (6/8; func_002DCC40 99.1% and func_002DD150 94.5% parked).
  18 of 20 functions match; one large function (func_002DC6A0, 0x580) matched in 9 runs.
- The batch-242 rows: no staging file yet (like tu_0024A750): func_0024BF70 (90.4%) and
  func_0024C7F0 (61.6%) parked, func_0024D1D0 **matches** but only with func_0024C7F0 as the
  static C function above it (parked with it). The two large functions func_0024C240
  (0x5B0) and func_0024CA70 (0x760) were **not attempted** (budget).
- Parked: staging/nonmatching/tu_002DC670/ (func_002DCC40, func_002DD150),
  staging/nonmatching/tu_0024BF70/ (func_0024BF70), staging/nonmatching/tu_0024C7F0/
  (func_0024C7F0, func_0024D1D0). Every parked function had one pragma_variants run (none
  matched).
- None of the four 0x2DB8E0 rows is the head of StateShop.c (section "Unit boundary").
- All checks were repeated against the live include/ (no -I scratch) before the commit.
  loop_guards: no constant-init guard in any of the six units.

## Per-function table

| function | size | result | runs | notes |
|---|---|---|---|---|
| func_002DB8E0 | 0x160 | MATCH | 3 | static; spring on a vector (stiffness, damping, rest length) |
| func_002DBA40 | 0x70 | MATCH | 3 | static; the same on a float |
| func_002DBAB0 | 0x180 | MATCH | 3 | static; the same on an angle (inline wrap, wrap_h on the result) |
| func_002DBC30 | 0x50 | MATCH | 4 | wrapper (k 4, d 0.25, len 0, dt / time scale); 61% while func_002DB8E0 was global |
| func_002DBC80 | 0x50 | MATCH | 1 | wrapper of func_002DBA40 |
| func_002DBCD0 | 0x50 | MATCH | 1 | wrapper of func_002DBAB0 |
| func_002DBD20 | 0xC0 | MATCH | 1 | decay of x / y / z towards 0 (tu_00161620's t161_decay) |
| func_002DBDE0 | 0x30 | MATCH | 1 | ground height: k ? func_001FA700 : func_001FA740 |
| func_002DBE10 | 0x150 | MATCH | 2 | rotation matrix about an axis (vu0Micro10 / 00) |
| func_002DBF60 | 0x2B0 | MATCH | 2 | the eye turned about the at point by the stick, ground / wall checks |
| func_002DC210 | 0x2F0 | MATCH | 2 | event camera start: 3 key lists x 5 start times, ray + ground test |
| func_002DC500 | 0x170 | MATCH | 6 | event camera: frame on the ground, turned round on 0x4000 |
| func_002DC670 | 0x10 | MATCH | 1 | r->f28 = NULL |
| func_002DC680 | 0x20 | MATCH | 1 | r->f2C = o; D_0039C4A8 = 0; func_0025CD50() |
| func_002DC6A0 | 0x580 | MATCH | 9 | two-point view (near: 4 directions; far: eye +- 100 in x) |
| func_002DCC20 | 0x20 | MATCH | 1 | func_0017A840(&r->shake, a) |
| func_002DCC40 | 0x380 | 99.1% parked | 5 + pragmas | reaction kind / level 0x17E / 0x17F |
| func_002DCFC0 | 0x190 | MATCH | 3 | the reaction applied to the one hit (switch with a jump table) |
| func_002DD150 | 0x200 | 94.5% parked | 6 + pragmas | stun 0x15C / timer 0x172 count-down |
| func_002DD350 | 0x40 | MATCH | 1 | (f174 - f172 < 10) ? 1.0f : 0.0f |
| func_0024BF70 | 0x2D0 | 90.4% parked | 5 + pragmas | static helper of func_0024C240 |
| func_0024C240 | 0x5B0 | not attempted | 0 | needs func_0024BF70 as static C above it |
| func_0024C7F0 | 0x280 | 61.6% parked | 3 + pragmas | static helper of func_0024CA70 / func_0024D1D0 |
| func_0024CA70 | 0x760 | not attempted | 0 | uses .rodata D_00389CA0 (u16[3]), D_005BD9C0, the LCG |
| func_0024D1D0 | 0x190 | 100% with C7F0 as C, parked | 2 | returns u16 |

## Spellings that mattered (for guide §6 at the promotion)

1. **A static callee changes the caller's registers** (func_002DBC30: 61.1% -> MATCH with no
   other change when func_002DB8E0 became `static`; the original used t1 / v1 / t0 for the
   arguments as if it knew the callee's register use). The wrappers' own callees of the same
   file: try `static` before register spellings.
2. **The LCG result into a u32 local before the expression** (func_002DC6A0):
   `n = rand_sp() % 0xFFFF; p.y = (50.0f + d.y) - (100.0f / 65535.0f) * n;` loads the
   constant k before the seed store and fuses `msub`; the inline call inside the expression
   (or the RAND_SP comma macro, or an inline taking k) leaves k loaded late (77-81%).
3. **A statement placed after the expression it is scheduled into** (func_002DC6A0 far
   case): `n = rand; p.y = d.y + k * n; p.x += 100.0f; clamp` gives the original's order
   (p.x updated after the conversion); `p.x += 100` first: 92%.
4. **The loop step in the for header** (func_002DC6A0): `for (i = 0; i < 4; i++, ang +=
   0.7853982f)` - the body version left two padding nops (97.7%).
5. `if (h - 50.0f < p.y) p.y = h - 50.0f;` = `c.lt.s; bc1f` with the store in the delay
   slot; `p.y > h - 50.0f` gives c.le.s / bc1t (func_002DC6A0). In func_002DBF60 the other
   way round: `h = func(..); if (p.y > h - 60.0f)` matched, `h = func(..) - 60.0f` did not.
6. **The range test with the width as a parameter** (func_002DC500):
   `inline int in(f32 t, f32 lo, f32 d) { if (t >= lo && lo + d > t) return 1; return 0; }`
   called as `in((u32)p[j], r->f30, dt)` - computing `t1 = t0 + dt` outside left FP registers
   swapped (89%).
7. **A jump table needs every case listed** (func_002DCFC0): cases 1 and 3 do work, the table
   has 6 entries -> `case 0: case 2: case 4: case 5: break;`; with `case 5:` alone MWCC made
   a compare chain. `lv = kind = 1;` for "addiu v1, 1; daddu a1, v1". The 0x48-byte records
   through tu_00151020.c's `fx(FXT, i)` inline shape (two addiu).
8. **u16 types fix andi's**: func_0024D1D0 returns u16 (int adds an andi at the end) and
   func_0024C7F0's def parameter is u16 (int adds an andi before every call); the
   0..4 guard kinds are a `switch` with `break` (an if-chain becomes sltiu).
9. Spring idioms (func_002DB8E0 / DBA40 / DBAB0): one expression `k * (len - dist) + d *
   (...)` (and `0.0f + ...` for the vector one); `return a + ...` directly; dv declared
   before v (stack order); the two angle wraps as an inline (t2db_wrap), the result through
   wrap_h.
10. func_002DBE10: `(1.0f - c) * (...)` written out each time (a local `t = 1.0f - c` 49%).
11. Stack order: the first declared local gets the highest address (func_002DC6A0: d, p,
    ray, m). Locals' permutation sweeps fixed func_002DC210 (`hit` before `i`, `j`).
12. func_002DCC40: `l = &e->f98;` before `def = e->fB4;` (s1 / s0 order) and
    `c->f17E = (def != 0) ? def : 4;` (the andi'd value stored).
13. The 0x24 pickers: the game state through a cast view `((GameState *)&D_004DEAB0)` (one
    base register for pl[side].chara and chara[..].f28), `u32 side = c->f14E` (sltiu),
    `lv = (lv < 6) ? lv : 6`, i declared before r.

## Promotion list: staging/tu_002DB8E0.c

- `config/units.csv`: a row after ScenePreBattle (line 147) and before StateShop:
  `tu_002DB8E0,c,0x2DB8E0-0x2DBD20,,,`
- `config/file_map.csv`: the row tu_002DB8E0 (0x2DB8E0-0x2DBD20) as it is.
- Data: none. Linkage: func_002DB8E0 / func_002DBA40 / func_002DBAB0 **static** (needed:
  see idiom 1); the three wrappers global.
- Includes common.h, types.h (QVec), vu0.h. tu_00161620.c's prototypes of the wrappers
  (`QVec *` arguments, f32 returns) agree.

## Promotion list: staging/tu_002DBD20.c

- `config/units.csv`: `tu_002DBD20,c,0x2DBD20-0x2DC210,,,` after tu_002DB8E0.
- Data: none (D_00377170 stays types.h's extern; rodata_range: used by other units).
- All four global. Includes SecretsScene.h (func_001FA700); local prototypes:
  `f32 func_001FA740(void *)`, `void func_001FA780(T2DBGnd *)` (SecretsScene.c, which has
  `void func_001FA780(HitObj *p)` - the types differ, a shared view at the promotion),
  `void func_001FB4C0(T2DBRay *)` (StgTexture, asm).
- **Prototype disagreement**: StateBattle.c declares `void func_002DBF60(int a, QVec *v)`,
  the definition takes the camera `T2DBCam *` (StateBattle passes `D_004C3F50[i].f0`, a
  word). Same code; align at the promotion (e.g. `void *`).

## Promotion list: staging/tu_002DC210.c

- `config/units.csv`: `tu_002DC210,c,0x2DC210-0x2DC670,,,` - or with the data column
  `0x36D620-0x36D730` if D_0036D620 (`u16 [27][5]`, only this unit uses it) is defined in C
  (the file map's .data row tu_002DC210 is exactly it); the harness does not check it.
- Both global. Local types: T2DCRec (= tu_00161620.c's T161Rec), T2DCMot (MotionManager.c's
  MmRec, `extern T2DCMot D_004C45D0[62]` - MotionManager.c has `MmRec D_004C45D0[62]`),
  T2DCKey (T161Key), T2DCRay (T161Ray). tu_00151020.c declares
  `void func_002DC210(Rec0F0 *p, int chara)`; the definition indexes with `(u8)k`.
- `void func_00147D80(T2DCEv *e, T2DCKey *k, f32 t)` (tu_00147B30): tu_00161620.c has the
  same with its T161 types.

## Promotion list: staging/tu_002DC670.c

- `config/units.csv`: `tu_002DC670,c,0x2DC670-0x2DD390,0x38EC30-0x38EC50,,` (rodata_range:
  the jump table 0x38EC30 of func_002DCFC0; D_0038EC20 is extern in the file). If
  `const QVec D_0038EC20 = { 0.0f, 0.0f, 1.0f, 0.0f };` is defined in C instead, the range is
  the whole row 0x38EC20-0x38EC50 (the file map's row; only func_002DC6A0 uses it).
- Parked: func_002DCC40, func_002DD150 (the file keeps their placeholders).
- All global. Includes types.h, macros.h (SPR), vu0.h, MotionManager.h (Eff,
  func_001776A0), tu_00258A10.h, tu_002E9440.h. Its own `inline u32 rand_sp(void)` (as
  tu_00151020.c's).
- **Prototype disagreements**: MotionManager.c declares
  `void func_002DCFC0(Chara *p, Chara *q, int k, int m)` - the third argument is the attack
  record (`T2DEAtk *`, f1C / f19); same code. `void func_001B3410(Eff *, T2DE48 *, QVec *,
  QVec *, Chara *)` here, tu_00151020.c has `(Eff *e, void *a, Vec *b, Vec *c, Chara *o)`.
  `void func_0017A840(T2DEShake *p, int a)` here, MotionManager.c defines it on its MmObj50.
- Chara bytes types.h does not name: 0x1BF (u8, a forced reaction kind; func_002DCC40) and
  0x170 (s16, the stun step; func_002DCFC0 / DD150) - macros T2DE_1BF / T2DE_170 in the file.

## Unit boundary: tu_002DB8E0

The row 0x2DB8E0-0x2DBD20 (6 functions): the three springs are called only by the three
wrappers of the row, which tu_00161620.c (the battle camera) calls; func_002DBC30 matches only
when func_002DB8E0 is a static function of the same file - **evidence that the springs and
the wrappers are one file**. Nothing in the row calls or is called by the next row. Start:
ScenePreBattle.c ends at 0x2DB8E0 (bonded unit). Kept as one unit.

## Unit boundary: tu_002DBD20

The row 0x2DBD20-0x2DC210 (4 functions): camera helpers. func_002DBF60 calls func_002DBE10
and func_002DBDE0 of the same row, but no caller keeps a temporary register across those
calls, so there is no static proof; func_002DBDE0 / func_002DBE10 have callers in other
units (tu_00161620, tu_001B2E80, tu_0034B300), so they are global anyway. func_002DBDE0 is
also called by tu_002DC210 and tu_002DC670 - the four rows could be one camera file, but no
code evidence joins them. Kept as the file map's row.

## Unit boundary: tu_002DC210

The row 0x2DC210-0x2DC670 (2 functions) and its own .data row D_0036D620 (0x36D620-0x36D730,
used only by these two): the event camera's start and step. No register evidence to the
neighbours. Kept as the row.

## Unit boundary: tu_002DC670

The row 0x2DC670-0x2DD390 (8 functions) and its .rodata row (0x38EC20-0x38EC50: D_0038EC20
for func_002DC6A0, the jump table for func_002DCFC0 - consistent with one file). Two subjects:
the camera record (func_002DC670..func_002DCC20; func_002DC6A0 calls func_002DC670 without
any kept register) and the hit reaction of a character (func_002DCC40..func_002DD350). No
evidence splits them; kept as the row. **None of the four rows is the head of StateShop.c**:
none calls or is called by StateShop.c, none shares its data (StateShop's .rodata starts at
0x38ECE0), and their callers are tu_00161620.c, tu_00151020.c, MotionManager.c,
StateBattle.c, tu_001D34B0, tu_001652F0, tu_00300360 - battle code, not the shop.

## Unit boundary: tu_0024BF70

The row 0x24BF70-0x24C7F0: func_0024C240 keeps t9 across its calls of func_0024BF70 (static
callee of the same file, defined above it) - one file, as batch 242 said. func_0024BF70's
only caller is func_0024C240.

## Unit boundary: tu_0024C7F0

The row 0x24C7F0-0x24D360 and its .rodata row 0x389CA0-0x389CB0 (D_00389CA0, func_0024CA70):
func_0024D1D0 keeps t9 / t8 across its four calls of func_0024C7F0 - **confirmed in the
harness**: func_0024D1D0 matches exactly when func_0024C7F0 is the static C function above
it. func_0024C7F0's callers are func_0024CA70 and func_0024D1D0 only. One file.

## What remains

- func_002DCC40 (99.1%, one andi), func_002DD150 (94.5%, one register): the parked headers
  list what is untried.
- func_0024BF70 (90.4%) and func_0024C7F0 (61.6%): register allocation; then the large
  func_0024C240 and func_0024CA70 (templates: the parked helpers' views, t24b_lv, the cast
  view of the game state; func_0024CA70 also D_00389CA0 and an LCG). func_0024D1D0 is done
  once func_0024C7F0 matches (copy it from its parked file).

## For the next review

- Promote the four 0x2DB8E0 staging files with the rows above (StateShop.c stays as it is;
  none is its head). Three prototype disagreements to align (func_002DBF60 in StateBattle.c,
  func_002DCFC0 in MotionManager.c, func_0024D1D0's u16 return in tu_00151020.c).
- The 0x24 group has no staging file; its parked files are standalone.
