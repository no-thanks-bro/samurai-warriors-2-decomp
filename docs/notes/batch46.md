# Batch 46: ModelSugo6.c promoted into the build, 4 more functions

Scope: (A) make the harness-verified `staging/ModelSugo6.c` (batches 41, 43) a real C unit,
with its header moves; (B) at most 5 never-attempted functions of the unit, at most 8
compare runs each. Scratch: `scratch_batch46/` (git-ignored). `staging/ModelSugo6.c` was
not touched (another agent reads its types).

**Result.** Job A: 47 functions counted, build OK, `ninja progress` 11.262% (249,472 bytes;
1,026 / 4,974 functions), exactly as predicted. Job B: 4 of 5 attempted MATCH (1,840 bytes),
1 blocked. Final: unit 51/57 functions, 10,160 / 12,976 bytes; `ninja progress` 11.345%
(251,312 / 2,215,120 bytes; 1,030 / 4,974 functions); all 51 `src/*.c` pass `mwcc_try.py
--data`; build OK line (sha1 fbf675a6...).

## Job A: promotion of a from-scratch staging file (the first one)

Steps, in the order that worked:

1. `config/units.csv` row `ModelSugo6,c,0x2E6190-0x2E9440,0x38F080-0x38F0C0,,` (between
   tu_002BBF00 and FlagModel). The rodata range goes in BEFORE configure: the C emits the
   jump table of 0x2E76F0 (0x30 at 0x38F080) and "ModelSugo6.c" (0xD at 0x38F0B0).
2. `tools/dk.sh python3 configure.py` -> `src/ModelSugo6.c` with 57 `INCLUDE_ASM` lines.
   (configure also prints `WARNING: func_0017A530 lies in MotionManager but src/MotionManager.c
   has neither its INCLUDE_ASM line nor a definition`: pre-existing, MotionManager defines it as
   a static K&R function `static void func_0017A530(v) Vec *v; {`, which the check does not
   recognise; harmless, build OK.)
3. **Not mechanical: the merge needs a script, not hand edits.** `scratch_batch46/promote.py`
   copies the staging file line by line and handles three kinds of placeholder:
   - `/* func_X: asm */` -> `INCLUDE_ASM("asm/nonmatchings/ModelSugo6", func_X);`
   - `/* func_X: asm -- PARKED ... */` + `#if 0 ... #endif` -> a one-line pointer comment +
     `INCLUDE_ASM`; comment and block saved for the nonmatching file;
   - `/* func_X: asm -- BLOCKED ... */` -> comment kept, `INCLUDE_ASM` added after it.
   Then it compares the function order (tags + INCLUDE_ASM) with the skeleton's INCLUDE_ASM
   list: identical (57). Everything above and between the functions (includes, types,
   externs, the inline helpers, the pragmas after each `//@` tag) is carried over unchanged.
   The top comment was rewritten by hand.
4. `mwcc_try.py src/ModelSugo6.c --data`: 47/47, both data items OK. `ninja`: OK at once.
5. **Not mechanical: the nonmatching files.** `scratch_batch46/mk_nonmatching.py` turns each
   saved block into `nonmatching/ModelSugo6/<func>.c`: a header comment (re-run command,
   score in the real unit, one-line residual, the staging notes), the block's own helpers /
   externs ABOVE the `//@` tag (0x2E64B0's `lt_eps`, 0x2E7080's sized `extern SgXZ
   D_0036D7F8[7]`), then `//== best` and the function. The staging comment's leading `/*` has
   to be dropped when it is nested into the new header comment. Scores re-measured in the real
   unit: 0x2E64B0 94.4% (2 bad), 0x2E7080 89.5% (3 bad), 0x2E9140 96.2% (5 bad) - unchanged.
6. Header moves and fields (below), each followed by `mwcc_try.py --data` on all 51 units
   (`scratch_batch46/check_all.sh`, prints only failures: 0 every time) and a full build.

### Header moves and decisions

| declaration | to | other unit's copy | decision |
|---|---|---|---|
| `int func_001CE720(int, QVec *, QVec *, int)` | effect.h | effect.c defines it with `Vec` = QVec | same type; ModelSugo6 includes effect.h |
| `void func_0014FD40(ModelInst *)` | model.h | Bullet.c: `extern void func_0014FD40(BulletInst *)` | **ModelInst**: the callee reads 0x160, 0x164, 0x165 and copies the matrix at 0x120 with `lq` - a ModelInst. Bullet.c's `BulletInst` (0x170, `s8 used : 1` at 0x168) has the same layout, so Bullet.c now includes model.h and says `typedef ModelInst BulletInst;` (its code is unchanged: Bullet.c still matches, build OK) |
| `void func_00149960(ModelInst2 *, 3 light tables)` | model.h | ModelManager.c local, identical | dropped there |
| `void func_00148780(Model *)` | model.h | ModelManager.c local, identical | dropped there |
| `void func_0014FF00(3 light tables)` | model.h | none | new |
| `void func_00105490(u64 *)` | types.h | RelayCamera.c local, identical | dropped there |
| `void func_00107790(void *, int, int, int *, int *)` | types.h (owner tu_00106E30, asm) | StgTexture.c local, identical | dropped there |
| `void func_002A8900(int)`, `func_002A8980(int, int)`, `func_002A8A20(int)` | types.h (owner SceneTitle, asm) | sc_ctrl.c locals, identical | dropped there |
| `void func_0017AD60(void)` | MotionManager.h | MotionManager.c forward declaration (it defines it) | dropped there |
| `extern QVec D_00484300` | types.h | Bullet.c `extern BulletVec D_00484300` (`typedef QVec BulletVec`) | same type; dropped there |
| `void func_001C4970(void)` | already in ModelManager.h | - | ModelSugo6 includes ModelManager.h, local copy dropped |
| Job B: `u64 func_00107830(void *, int, int)` | types.h | StgTexture.c local, identical | dropped there |
| Job B: `int func_00102090(void)` (random) | types.h | im_manager.c `extern int func_00102090(void)` | dropped there |

Kept local in ModelSugo6.c: `func_00104DB0`, the next unit's `func_002EC250` / `2D0` / `550` /
`600` / `9A0` and the new `func_002ECA60` ... `func_002ECBD0` (+ `SgMot` / `SgMotHdr`), the
unit's own prototypes, `extern u8 D_0038C9F0[]` (another unit's rodata, only this unit in C).
The sugoroku types stay in `src/ModelSugo6.c` (no shared header yet; every caller of this
unit's functions in other units is still asm - `include/ModelSugo6.h` is needed once one is C).

### The cast-macro fields (`include/model.h`, `ModelInst`)

- `MI_M120(p)` -> `f32 m120[4][4];` at 0x120 (the old `u8 pad[0x160]` split into `pad[0x120]`
  + the matrix). **Not `QVec m120[4]`**: QVec is `aligned(16)`, which would raise ModelInst's
  alignment from 4 to 16 and could move ModelInst members of other structs; `f32[4][4]` keeps
  the layout and the alignment. Uses: `vu0MulMatrix(p->m.m120, SPR_MAT, m)`.
- `MI_B166(p)` -> `u8 f166` (was `s8 f166`): its only other user, ModelManager.c 0x1C4970, stores
  it (`q->f166 = i;`, `sb`), which does not depend on signedness - no union needed;
  ModelManager.c still matches.
- `MI_B167(p)` -> `u8 f167` (was `u8 pad167`).
- 42 macro uses rewritten by `scratch_batch46/fields.py`; 47/47 still match, data OK.

### Bss

The unit's work block is `extern SgBlk D_005C5C30;` (0x1F0 bytes); the C defines no bss, so
nothing changed in the build (build OK). `config/file_map.csv` lists the unit's .bss as
0x5C5C48-0x5C5E20, while the block starts at 0x5C5C30 (17 functions use `D_005C5C30`); the
file map was not edited.

### staging/PartsSugo6.c (the sibling agent's file) vs the header changes

Compiled read-only against the old headers (a copy of `include/` from before the changes,
placed next to a copy of the file so it shadows `include/`; checked to take effect) and the
new ones, three times during the session: 30/30, 35/38 and 41/42 match - identical output
with old and new headers each time. No "redefined" error (PartsSugo6.c declares none of the
moved prototypes).

## Job B: per-function table

"runs" = compile-compare runs that served the function up to its match (a whole-file run
counts for every function in it); the final confirmation run is not counted.

| addr | size | VU0/FPU | result | runs | data / notes |
|---|---|---|---|---|---|
| 0x2E88B0 | 0x180 | VU0+FPU | MATCH | 2 | none; Micro50, Micro00, MulMatrix into `m120`; `(u32)func_00102090() % 90` |
| 0x2E8B20 | 0x180 | VU0 | MATCH | 2 | none (reads extern D_0038EFF0, normalises D_0036D730); `int i;` declared before `int vram;` |
| 0x2E7D30 | 0x1A0 | FPU | MATCH | 2 | none; `r = f(p); r += t;` |
| 0x2E67E0 | 0x1B0 | FPU | **blocked by 0x2E6690**, draft 77.3% (26 bad) | 1 | keeps its argument in a1 across `jal func_002E6540` / `jal func_002E6690`: both must be static C above it; draft in `nonmatching/ModelSugo6/func_002E67E0.c` |
| 0x2E72F0 | 0x290 | - | MATCH | 3 | none (extern D_0038C9F0, another unit's); `opt_rebuildconditionals off` |

8 compare runs in total (2 whole-file, 6 `--variants`) for 1,840 matched bytes: 230 bytes per
run. 0x2E72F0 stays a global (called by tu_00288D20, tu_002890D0, tu_0027C110, tu_00329680, all
from asm); the others have only same-unit callers, kept global as in the staging file (no
caller needed `static`).

New fields / types: `SgPl.f14` (0x2E64 + 0x30 * j, compared with 1: 10 vs 9 as the second
model type of 0x2E72F0's result); `SgMot` / `SgMotHdr` (the next unit's motion record, f8 =
frame count). 0x2E72F0's square record: `D_005BE140 + 0x2F08 + 6 * i`, s16 value at +0
(compared unsigned against 200 / 300 / 400 and 400 / 800 / 1200), owner byte at +2.

## New idioms (verified in this batch)

- **Call result plus a parameter, result first**: the original `add.s f12, f0, f20` (f0 = the
  call's result) came from `r = func_002ECAA0(p); r += t;` (also `r = r + t`, `r = t + r`);
  `r = func_002ECAA0(p) + t` and `t + func_002ECAA0(p)` both give `add.s f12, f20, f0` (0x2E7D30).
- **A constant store beside a computed value's stores: write it after the arithmetic.**
  ```c
  m[2].z = m[0].x = 0.6f - 0.1f * vu0Micro00(6.2831855f * t - 3.1415927f);
  m[1].y = 1.0f;          /* before the arithmetic: the sw is scheduled above the VU0 block */
  ```
  (0x2E88B0; every order with `m[1].y` after the `0.6f - ..` expression matched, the two with it
  before did not.)
- **Select of two u8 table loads compared with an int**: casts on both arms drop the `andi
  0xFF` after the join: `if (i == (f == 1 ? (int)T[a * 3 + 0x77E] : (int)T[a * 3 + 0x77F]))`.
- **The order of initialisers picks a `lui` temp**: `int found = 0; int f = D_005C127F[0];`
  gave the original's `lui a3, %hi(D_005C127F)` + `lbu t0`; with `f` initialised before
  `found` (or `f = ..; found = 0;` as statements) the `lui` takes v1 (4 bad).
- **`addiu` vs `daddiu` for a local's constants**: in 0x2E72F0 the `int` locals got `addiu`, the
  `u8` local `daddiu` (plus `andi 0xFF` where it is copied into an int) - our first draft had
  the types the other way round and showed exactly that swap.
- **Pragma, shape detail**: under `opt_rebuildconditionals off`, 0x2E72F0's select inside the
  loop condition got the original's padding nops, while its if/else constant assignments
  (`b = 10` / `b = 9`), the if-else-if chains and the pointer select (`e = f == 1 ? .. : ..` as
  if/else) came out exactly like the original - no conflict there (unlike 0x2E9140, whose
  `if (k >= 4) c = 4; else c = tbl[k];` got nops). Without the pragma: 95 bad vs 67.
- **Cast-base member vs u8-index form** (batch 43 found the u8 form right in 0x2E9140): here
  `SG_GAME->pl[k].f14` keeps `lbu 0x2E64(a3)` with its own `lui/addiu` (as the original),
  `(D_005BE140 + k * 0x30)[0x2E64]` folded 0x2E64 into `%lo` (1 more bad). Try both forms.

## What remains in the unit (6 functions, 2,816 bytes)

- Never attempted: 0x2E6990 (0x510; calls 0x2E64B0 and 0x2E67E0).
- Parked: 0x2E64B0 (94.4%, constant-temp colouring), 0x2E7080 (89.5%, FPU colouring / load
  order), 0x2E9140 (96.2%, pragma conflict; idea from this batch: its colour select as an
  if/else whose arms are not `const` / `load` - in 0x2E72F0 constant-only arms got no nops).
- Blocked chain: 0x2E64B0 (parked) -> 0x2E6690 (needs 0x2E64B0 static C) -> 0x2E67E0 (needs
  0x2E6540 and 0x2E6690 static C; 0x2E6540 has no other caller, so it can become static).

## Guide changes

- §2: new step 3, promoting a harness-only staging file.
- §4 headers table: effect.h, model.h (fields + 4 prototypes), MotionManager.h, types.h
  (batch 46 moves).
- §6: new block "ModelSugo6 (batches 41, 43, 46)" with the idioms of batch 41 and 43 (copied,
  shortened) and this batch's.

## Files

Created: `src/ModelSugo6.c`, `nonmatching/ModelSugo6/func_002E64B0.c`, `func_002E7080.c`,
`func_002E9140.c`, `func_002E67E0.c`, this file. Changed: `config/units.csv`,
`include/effect.h`, `include/model.h`, `include/types.h`, `include/MotionManager.h`,
`src/Bullet.c`, `src/ModelManager.c`, `src/MotionManager.c`, `src/RelayCamera.c`,
`src/StgTexture.c`, `src/sc_ctrl.c`, `src/im_manager.c`, `docs/decomp_guide.md`.
