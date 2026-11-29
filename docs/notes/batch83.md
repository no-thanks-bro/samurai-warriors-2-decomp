# Batch 83: Weapon promoted, large functions of the State / Scene units (real build)

**Summary.**

- **Part 1: Weapon promoted** (`src/Weapon.c`, 22 of 23 functions C, 8,208 bytes; 64 C units).
  As batch 82's promotion list said: `config/units.csv` row `Weapon,c,0x16BDA0-0x16E910,0x376F08-0x376F18,,`
  between tu_00161620 and tu_0016E9E0, configure, `promote.py Weapon` (1 placeholder), `--data`
  22/22 + "Weapon.c" data OK, ninja OK at the first build. `staging/Weapon.c` deleted (no parked
  files). Header moves (one step, then `harness_all.py` 64/64 clean, `check_parked.sh` 84 OK, no
  score changed, ninja OK): `include/Weapon.h` (new), `ModelManager.h`, `model.h`, `vu0.h`.
- **func_0014FBE0 decision** (queue): `u8 k` in effect.c's declaration changes its caller
  func_001CCC00 (MATCH -> 97.8%: the `lbu a1, 0xF8(s3)` leaves the jal delay slot), so by the
  queue's rule **each unit keeps its own local declaration** (Weapon.c `QVec *func_0014FBE0(void *,
  u8)`, effect.c `void *func_0014FBE0(int, int)`); a comment in model.h says why.
- **File map** (batch 82's two errors): Weapon `.rodata` ends 0x376F18 (libpad starts there);
  Weapon `.bss` starts 0x47CFE0 (tu_0016B970 ends there; `refs.py D_0047CFE0`: only
  func_0016D330). Hand edits, marked in the evidence column (configure.py reads only `.text` rows).

## Part 1 details

- Header moves:
  - `include/Weapon.h` (new): `void func_0016BEF0(void)`, `void func_0016BF20(void)` (MotionManager.c
    dropped its copies), `int func_0016BFF0(int, int)`, `int func_0016C0A0(int, int, int)`
    (SceneTitle.c dropped its `void` copies; it ignores the results - harness clean).
  - `include/ModelManager.h`: `#include "model.h"`, `MDL_NUM_SLOTS`, `extern Model D_00515060[]`,
    `func_001C50C0`, `func_001C5200`, `ModelInst *func_001C5A30(void)`, `ModelInst2
    *func_001C5A80(void)` (ModelManager.c dropped its define, extern and two forward
    declarations). The units that include ModelManager.h without model.h (SceneTitle, StateBattle,
    effect, tu_00151020 + its four standalone parked files) declare no model.h name: no clash.
  - `include/model.h`: `ModelInst` `u8 f164; u8 f165;` (were `pad164[2]`), `ModelInst2` `int f1E8`
    (inside the old `pad[0x1F8]`), `void func_001499F0(ModelInst2 *, Model *, int)`.
  - `include/vu0.h`: `vu0Distance2XY` next to vu0Distance2XZ (batch 82's `wp_Distance2XY`).
  - Weapon.c: the local copies of all of these dropped (`WP_I2_1E8` -> `->f1E8`, `pad164[1]` ->
    `->f165`, `wp_Distance2XY` -> `vu0Distance2XY`).
- check_parked: SceneTitle func_002A9360 shows 33.3% against its header's 92.9% - the same 33.3%
  against HEAD's SceneTitle.c / headers (checked with copies in `scratch_b83/`), so not caused here
  (one of the known stale header lines).
- Guide: §6 block "Weapon (batch 82; promoted in batch 83)" with the eight idioms of batch 82 and
  the func_0014FBE0 result; §7's recognition table row for the distance helpers (xy); §4 headers
  table (model.h row, vu0.h row, new Weapon.h row with the ModelManager.h moves).
