# Batch 83: Weapon promoted, large functions of the State / Scene units (real build)

**Summary.**

- **Part 1: Weapon promoted** (`src/Weapon.c`; first commit da8c929 with 22 of 23, then
  **func_0016C7B0 (0xB60) MATCH** at the first compile -> **Weapon complete, 23 of 23**, 11,120
  bytes; 64 C units). As batch 82's promotion list said: `config/units.csv` row
  `Weapon,c,0x16BDA0-0x16E910,0x376F08-0x376F18,,` between tu_00161620 and tu_0016E9E0, configure,
  `promote.py Weapon` (1 placeholder), `--data` 22/22 + "Weapon.c" data OK, ninja OK at the first
  build. `staging/Weapon.c` deleted (no parked files). Header moves (one step, then
  `harness_all.py` 64/64 clean, `check_parked.sh` 84 OK, no score changed, ninja OK):
  `include/Weapon.h` (new), `ModelManager.h`, `model.h`, `vu0.h`.
- **func_0014FBE0 decision** (queue): `u8 k` in effect.c's declaration changes its caller
  func_001CCC00 (MATCH -> 97.8%: the `lbu a1, 0xF8(s3)` leaves the jal delay slot), so by the
  queue's rule **each unit keeps its own local declaration** (Weapon.c `QVec *func_0014FBE0(void *,
  u8)`, effect.c `void *func_0014FBE0(int, int)`); a comment in model.h says why.
- **File map** (batch 82's two errors): Weapon `.rodata` ends 0x376F18 (libpad starts there);
  Weapon `.bss` starts 0x47CFE0 (tu_0016B970 ends there; `refs.py D_0047CFE0`: only
  func_0016D330). Hand edits, marked in the evidence column (configure.py reads only `.text` rows).
- **Part 2 (templates)**: **StatePostBattle func_0022AF30 (0x560) MATCH** (5 runs);
  **PartsSugo6 func_0029B0B0 (0x1A0) MATCH** (2 runs; the `= {0}` retry + func_0028CF00's
  floats-before-the-trailing-int order; the unit's `.sdata` range grew to 0x39C188 as the queue
  said, build OK at once). Parked: **StatePostBattle func_0022BEA0** (0x540, 43.4%, 12 runs),
  **SceneCharaSel func_002AABA0** (0xB00, 97.7%, 12 runs). **StateShop func_002E3720** retry: 3 of
  its 6 runs, no change (88.4% stays; the colouring class of study 84). SceneCharaSel 0x2ADEE0
  (0x1440): not attempted (see the end).

Functions added: 22 (Weapon promotion) + 1 (0x16C7B0) + 1 (0x22AF30) + 1 (0x29B0B0) = **25**;
bytes 8,208 + 2,912 + 1,376 + 416 = **12,912**. Parked: 2 new.

## Per function

| unit | address | size | runs | what made it match / best |
|---|---|---|---|---|
| Weapon | 22 functions | 8,208 | 0 | promoted as staged (batch 82) |
| Weapon | 0x16C7B0 | 0xB60 | 1 | template, first compile: three projections (xy rect + 5 points, zy, xz), `for (i = 0; i < 4; i++) if (func_0016C5B0(&r, &pt[i], &pt[i + 1])) break;` then `if (i < 4 \|\| (box test))`, the box test as the nested `WP_MIN4` / `WP_MAX4` macros of the first FOUR points, the xz test against pos +- h, else `func_0016C420` per segment with `ret = 1; vu0CopyVector(out, &t); break;`. **func_0016C5B0 / func_0016C420 made `static`** (their only caller; it keeps a1 / v1 / t0-t2 / f13 across the calls) |
| StatePostBattle | 0x22AF30 | 0x560 | 5 | template: initialised locals in the order t, u, c, sn (the set-up order), `SPO_MAX(0.0f, SPO_MIN(1000.0f, x))`, `int x3 = (int)...; c->f8C = c->f90 = x3 + ((int)a + (int)b);` (the addu operand order), `c->f80 / f88 / f84` stores in that order |
| PartsSugo6 | 0x29B0B0 | 0x1A0 | 2 | `PsBox e = {0};` (98.0%, the jal delay slot left) + func_0028CF00 reordered to `(.., int b, f32 sx, f32 sy, int c)` (MATCH; func_0028CF00 matches either way, its other caller func_00291D20 is asm) |
| StatePostBattle | 0x22BEA0 | 0x540 | 12 (cap) | PARKED 43.4% (223 bad) - two classes, below |
| SceneCharaSel | 0x2AABA0 | 0xB00 | 12 (cap) | PARKED 97.7% (20 bad) - the message index, below |
| StateShop | 0x2E3720 | 0x320 | 3 of 6 | still 88.4% (27 bad, unchanged) |

## Header / declaration changes (all units and parked files checked: harness_all 64/64, check_parked 85 OK - 0x29B0B0 left, 0x2AABA0 / 0x22BEA0 added - every other score unchanged)

- `include/Weapon.h` (new): `func_0016BEF0`, `func_0016BF20` (MotionManager.c dropped its copies),
  `int func_0016BFF0(int, int)`, `int func_0016C0A0(int, int, int)` (SceneTitle.c dropped its
  `void` copies; it ignores the results). Bullet.c keeps its own `int func_0016C7B0(Five *,
  BulletVec *, int, f32, f32)` - it passes an int where Weapon has `QVec *out` (same code); a
  shared declaration would need Bullet's types.
- `include/ModelManager.h`: `#include "model.h"`, `MDL_NUM_SLOTS`, `extern Model D_00515060[]`,
  `func_001C50C0`, `func_001C5200`, `ModelInst *func_001C5A30(void)`, `ModelInst2
  *func_001C5A80(void)` (ModelManager.c dropped its define, extern and two forward declarations).
  The units that include ModelManager.h without model.h (SceneTitle, StateBattle, effect,
  tu_00151020 + its four standalone parked files) declare no model.h name: no clash.
- `include/model.h`: `ModelInst` `u8 f164; u8 f165;` (were `pad164[2]`), `ModelInst2` `int f1E8`
  (inside the old `pad[0x1F8]`), `void func_001499F0(ModelInst2 *, Model *, int)`.
- `include/vu0.h`: `vu0Distance2XY` next to vu0Distance2XZ (batch 82's `wp_Distance2XY`).
- `include/types.h`: `f32 func_00310BC0(int ch, int i)` (tu_00310490, asm; ScenePreBattle.c's copy
  moved; StatePostBattle 0x22AF30 is the second C user).
- `include/SceneCharaSel.h`: `func_002AABA0(s16 *r, u8 a, int c)` (was `int a`): the parked
  definition needs it (the original passes a unmasked to u8 parameters and masks it once for an
  int one); SceneMugenSel's two callers and func_002ABD00 match either way.
- StatePostBattle.c: `SPO_MIN` / `SPO_MAX`, `extern u32 D_004CA8B8[]` (sc_ctrl.c sees the address
  inside its `ScPt8 D_004CA8B0[]`), `func_00310490(int, u8 *)` local.
- SceneCharaSel.c / PartsSugo6.c / StatePostBattle.c / Weapon.c header comments updated.
- check_parked: SceneTitle func_002A9360 shows 33.3% against its header's 92.9% - the same 33.3%
  against HEAD's SceneTitle.c / headers (checked with copies in `scratch_b83/`), so not caused here
  (one of the known stale header lines).

## Parked

- **StatePostBattle func_0022BEA0** (43.4%; `nonmatching/StatePostBattle/func_0022BEA0.c`, the
  header lists the ~150 versions' parts). Exact: the set-up order (`ch`, `b`, `o` declared in that
  order), the init loop, kinds 0..39, the k-loop head, the top-test search loop, the keep-max.
  Left: (1) f5 = 0 / 1 with branches (every spelling if-converted to `sltu`; the pragma breaks the
  keep-max of the same function), (2) the 8x-unrolled shift loop: the original writes through one
  pointer IV (t5 = &W.b[p].e[0]) and reads W-based with one IV; ours either one shared IV
  (`W.b[p].e[m]`) or an IV per unrolled copy (any pointer-based write), (3) the kind-0x28 id wants
  the cast row view (0x1553 in the displacement; found on 0x2AABA0 after the cap).
- **SceneCharaSel func_002AABA0** (97.7%; `nonmatching/SceneCharaSel/func_002AABA0.c`). Only the two
  text blocks differ: the original keeps the u16 index of `D_00388EC0[D_0038D870[id][sel]]` in an
  s-register and, after the first func_001475B0, recomputes &D_00388EC0[k] and reloads the pointer.
  Ours keeps the D_0038D870 entry's address (non-const table), the loaded pointer (const table +
  types.h's `char *const D_00388EC0`), or &D_00388EC0[k] (cast to `char **`; also a non-const
  D_00388EC0 tested through a header copy with `-I scratch_b83/inc`). Tried: k / u16 /
  block-local index, a `char **` to the slot, const / non-const D_0038D870.
- **StateShop func_002E3720** (3 runs, unchanged 88.4%): the 6 declaration orders of id / b / k,
  lv as int / u8 / through a `u8 *`, e2 int / u8, `SGS->l2E0A[k--] = e2` / `D_004E18BA[k] = e2` -
  all the same code. Its residual (a cyclic shift of 5 t-registers in the insertion loop's
  preheader) belongs to study 84's class.

## New idioms

In guide §6 "Batch 83 (real build)" (eight entries) and "Weapon (batch 82; promoted in batch 83)"
(batch 82's eight + the func_0014FBE0 result); §7's distance-helper row (xy). In short: a local
declared last fixed a swapped s-register pair; `u32 *pv = &ch->fXX` keeps a field pointer in an
s-register; a cast row view keeps a table offset in the displacement (`(T + i*k)[off]` folds it);
a single-definition local for a converted operand pins an `addu`'s operand order; initialised
locals give the set-up order; the game's MIN / MAX nest with the constant first; a plain `if
(f()) { ..; break; }` gives MWCC's `sltu; xori; bnez`; `for (;;) { ..; if (!(c)) break; }` is the
top-test search loop.

## What remains

- Weapon: complete. StatePostBattle: 15 of 19 (0x22BD20, 0x22BE00, 0x22BEA0 parked; 0x22DAF0
  0x1AD0 not attempted). SceneCharaSel: 18 of 25 (0x2AABA0, 0x2AD970, 0x2AF680 parked; 0x2A9410,
  0x2A9CB0 VU0, 0x2AC6E0 VU0, 0x2ADEE0 not attempted). PartsSugo6: 66 of 87.
- SceneCharaSel 0x2ADEE0 (0x1440, the phase switch) was not started: it is the last item and
  needs its whole budget (store_decode / case_stores drafting of ~1300 instructions); this session
  had used 4 large-function slots and ~40 compile runs on the templates. Suggested as a batch of
  its own (or the first large item of the next real-build batch). Prepared (no compile run):
  `tools/dk.sh python3 tools/case_stores.py 0x2ADEE0 --reg s0=W:0x5C1B00 --reg a2=O:0x5C1830
  --rec W.lerp=8,0x14,23 --rec O.lerp=0x10,0x14,1 --member W.phase=0x1D4 --member W.timer=0x1D5
  --member W.cur=0x1D6 --member W.dir=0x1D7 --member W.f1D9=0x1D9 --draft --prefix cs` drafts
  every block (only 2 values unresolved; the unit's `cs_at` / `cs_to` exist, a `cs_put` is
  needed). Control flow read from the asm: `u8 old = W.phase; W.phase = k; switch (W.phase)` (21
  cases, jtbl_0038DB20); cases 0 / 7 / 19 / 20 pick lerp[16]'s width by `D_004E2DC0[0] == 3`
  (0xC8, else 0xEC); case 7's put block is skipped when `old` is 6 or 0xF, then (shared with
  nothing else) `f1D9 = 0; timer = 0xF; if (old == 0xF) timer = 1; else { dir = 3;
  func_002AD970(0); }` + `func_001A49F0()` + the to-commands; case 12 the same head with
  `func_002AD970(1)`; cases 2 / 4 end with `func_00244890(6, 0, 0x2CDC, 0x2CDC, 0x1000)`.

## For the next review

- `staging/Weapon.c` is gone; Weapon is the first unit promoted AND completed in one batch.
- The colouring class (StateShop 0x2E3720, the parked 0x22BEA0's register colouring) is what
  study 84 looks at; the 0x2AABA0 "declared last" result may be one of its answers (worth a check
  against the study's list of properties).
- Batch 82's harness numbers were exact: the promotion needed no change at all.
