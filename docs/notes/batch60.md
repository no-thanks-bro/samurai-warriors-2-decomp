# Batch 60: StateShop and StateBattle promoted into the build (real build)

**Summary.** Both harness-only staging units are real C units now, with no new decompiling:
`src/StateShop.c` (24 of 43 functions C, 6,080 bytes; batch 57) and `src/StateBattle.c` (30 of
33, 9,568 bytes; batch 59). +54 functions, 56 C units. Both built OK at the first `ninja` (no
data spacing problem); every header move kept every unit matching (`tools/verify.sh` PASS after
each promotion). The three StateBattle type conflicts are decided (below). New tool
`tools/promote.py` (the staging -> src merge, generic). The 14 + 8 staging idioms are in guide §6
("StateShop (batch 57)", "StateBattle (batch 59)"), the header changes in the guide's table.
`staging/StateShop.c`, `staging/StateBattle.c` and their `staging/nonmatching/` folders are gone.
Scratch: `scratch_batch60/` (git-ignored: the edit scripts, the verify logs).

| unit | `config/units.csv` row (position) | C / all | parked (moved to nonmatching/) |
|---|---|---|---|
| StateShop | `StateShop,c,0x2DD390-0x2E6190,0x38ED10-0x38EDE0,,` (after tu_002BBF00, before ModelSugo6) | 24 / 43 | 0x2DF380 69.9%, 0x2E18F0 84.0%, 0x2E3720 88.4% (scores re-measured against src: unchanged) |
| StateBattle | `StateBattle,c,0x1D8470-0x1DB650,0x37AF00-0x37AF20,,` (after effect, before tu_001DDC50) | 30 / 33 | 0x1D9530 96.2% (unchanged) |

Progress after StateShop alone: 14.843% (1,212 functions, 55 units); final line: see the commit.

## Procedure (both units the same, ~1 h in all)

1. units.csv row with the rodata range from the staging notes, `configure.py` (skeleton).
2. `tools/dk.sh python3 tools/promote.py <Unit>`: 43 / 33 functions, order identical to the
   skeleton, placeholders -> `INCLUDE_ASM`, a parked placeholder -> `/* func_X: NON-MATCHING
   (<why>), best attempt in nonmatching/<Unit>/func_X.c */` + `INCLUDE_ASM`.
3. `mv staging/nonmatching/<Unit>/*.c nonmatching/<Unit>/` (already `--variants` files against
   `src/<Unit>.c`; their headers already said so).
4. `mwcc_try.py --data` (24/24, 30/30, all tables `data OK`), `ninja` OK at once. The two `static`
   StateShop functions with only asm callers (0x2E18D0, 0x2E3700) link fine (the asm `jal`s
   resolve to the local symbols in the same object).
5. Header moves, harness on every touched unit, `tools/verify.sh`.

## Header moves (every unit matched after each)

| declaration | was | now |
|---|---|---|
| `int func_00244080(void)`, `void func_002445C0(void)` | StateShop local; SeManager.c forward decl | `SeManager.h` |
| `func_002A6910` / `6A80` / `6CD0` / `6D50` / `6E60` / `6F30` (void) | StateShop local | `SceneTitle.h` |
| `func_002A8790`, `func_002A8CB0(int)` | sc_ctrl.c, StateBattle.c local; SceneTitle.c forward decl | `SceneTitle.h` |
| `func_0030C0C0` / `func_0030C100`, `int D_005EC5D8[]`, `u32 D_004E0BF8[]`, `u8 D_004E18C5[]` | StateConfig.c, PartsSugo6.c, sc_ctrl.c, StateShop local | `types.h` |
| `u8 D_00378680[]` | MotionManager.c, StateConfig.c, StateShop local; StateDemo.c `StageTbl` | `types.h`; StateDemo.c casts (`((StageTbl *)D_00378680)->st[st]`, it already used a cast view) - old conflict closed |
| `func_0031DD50` | StateShop local | new `BriefingCmnParts.h` |
| `func_001DABD0` | StateDemo.c local | new `StateBattle.h` |
| `int D_004E2F80[]`, `int D_0039C650`, `int D_0039BF80`, `int D_0039C890[]` | sc_ctrl.c / RelayCamera.c / MotionManager.c / ev_config.c + StateBattle | `types.h` |
| `func_0015FFF0(int)`, `func_00102380(void (*)(void))`, `func_001BF220` (owners asm) | StateDemo.c / SecretsScene.c + effect.c / saveload.c + StateBattle | `types.h` |
| `void *D_0057E1B0[]`, `func_001CF320`, `func_001CF4E0(int)` | effect.c / PartsSugo6.c + StateBattle | `effect.h` |
| `func_00177A20`, `func_00177C30`, `func_00178CC0(int)`, `func_00179AD0` | MotionManager.c forward decls, RelayCamera.c, StateBattle | `MotionManager.h` (RelayCamera.c now includes it) |
| `func_001FCB90` (asm) | RelayCamera.c, StateBattle | new `StgTexture.h` |
| `func_00217750` | ev_config.c forward decl, StateBattle | new `ev_config.h` |
| `func_001FA2B0`, `func_001FA370(float)`, `func_001FA550`, `func_001FA5E0(int)`, `func_001FA660` | StateBattle (SecretsScene.c defines) | `SecretsScene.h` |
| `func_001DE640(int *, float)` / `func_001DE780` (asm) / `func_001DE880(float)` | StateBattle | new `tu_001DDC50.h` |
| pads `Pad68 D_0043FA00[]` + `padn_ok` / `padn_trig` / `padn_rep` (static inline) | StateShop `ShopPad`, StateBattle `BtlPad` (same text) | `types.h` |
| `GsPlayer.f08` / `f0C` (u32) / `f42` (u8) | StateBattle's `BtlGs` / `BtlPl` view | `types.h` GsPlayer; StateBattle's `BGS` is now `((GameState *)&D_004DEAB0)` |

### The three type conflicts (queue item)

1. **`D_004E2FAC`: `int []`.** sc_ctrl.c (`u32 []`) only stores it into a u32 field (`e->f8 =
   D_004E2FAC[0]`, same `lw` / `sw`); StateBattle's `MIN(D_004E2FAC[0] + 1, 0x34BC0)` needs the
   signed `slt`; staging/ScenePreBattle.c also has `int []` (so its harness keeps compiling).
2. **`D_0039C640`: `struct Obj1E8 *`.** types.h declares the tag only (`struct Obj1E8; extern
   struct Obj1E8 *D_0039C640;`); tu_001E2F60.c's typedef is now `typedef struct Obj1E8 {...}
   Obj1E8;` (same code). StateBattle only tests it for NULL.
3. **`D_004C4130` / `D_004C3F50`: one record type each in types.h.** `Rec240` = `{ QVec m[4];
   u8 pad[0x200]; }` (tu_00151020's `{ Mat m; ... }` - its `Mat` is `Vec r[4]` = QVec, same layout
   and 16-byte alignment); `Rec0F0` = MotionManager's `MmRec0F0` (f0 / f4, two bits at 0x3C), which
   replaces tu_00151020's `{ u8 d[0xF0]; }` and StateBattle's `BtlCam` / `BtlRec0F0`. Nothing
   changed in any code: the users only take addresses, `.pad + 0x180`, `.f0` / `.f4`.

### Parked files kept compiling

The types.h additions broke seven standalone `nonmatching/` files that had local copies of the
same names; each now uses the header's type, score unchanged: `nonmatching/tu_00151020/
func_00152B30 / 56AF0 / 589F0 / 59190 / 5EB70` (local Rec240 / Rec0F0 dropped),
`nonmatching/MotionManager/func_00178240.c` (MmRec0F0 -> Rec0F0), `nonmatching/StateConfig/
func_001EA8C0.c` (`typedef Pad68 PadPort;`, its own pointer helper renamed `padp_ok`).
`func_001589F0.c` did not compile even before this batch (`Mat *func_00169350` vs types.h's
`void *`, since batch 40): that line is dropped, 86.3% as its header says. Re-measured: 94.8%,
96.7%, 86.3%, 89.6%, 97.8%, 94.4%, 82.1% (and StateConfig EAAB0 57.8%, EB700 98.6%) - all as
recorded.

## Tool

`tools/promote.py <Unit> [--check]` (usage in its docstring; guide §2 step 3): merges
`staging/<Unit>.c` into configure's skeleton, refuses on an order mismatch, an unknown
placeholder or an `#if 0` block. Batch 63 (ScenePreBattle) can use it as it is: its placeholders
have the same two forms (checked).

## Not done / left as it was (for a header clean-up batch)

- **StateBattle.c still declares ~43 functions locally that other C units DEFINE** (the batch 59
  notes listed only those with a second declaration somewhere). Per owner: MotionManager
  0x178CA0 / 0x1798F0 / 0x1799A0; sc_ctrl 0x181F90 / 0x1832F0 / 0x184EA0 / 0x184F10 / 0x185000 /
  0x185A80 / 0x185AC0; Field 0x18CB40 / 0x18CBC0; Stage 0x193BC0 / 0x193C00 / 0x1942F0 / 0x1943A0
  / 0x196080; ModelManager 0x1C55F0; StateDemo 0x1C5F10 / 0x1C5F90 / 0x1C5FC0; effect 0x1CE200 /
  0x1CE460 / 0x1CFAC0; StgTexture 0x1FCC90; ev_config 0x2176E0; DistantView 0x23AC90 / 0x23BA50;
  SeManager 0x245970 / 0x2459C0 / 0x245AD0; PartsSugo6 0x292EA0 / 0x293B20 / 0x29C000;
  SceneTitle 0x2A8DC0 / 0x2A8ED0; ModelSugo6 0x2E8A90 / 0x2E8CA0 / 0x2E9140 (ModelSugo6.c also has
  a forward decl); RelayCamera 0x343B20 / 0x343CA0 / 0x343D60 / 0x343F20. All `void (void)` or the
  same widths as far as seen; moving them means new headers for sc_ctrl, StateDemo, DistantView,
  PartsSugo6, ModelSugo6 - a mechanical batch of its own (StateShop has none of these).
- **Camera functions, old conflict**: func_0017A020 / 0x17A1F0 / 0x179EC0 are defined in
  MotionManager.c on `MmCam *`, declared `Camera *` (RelayCamera.c) and `void *` (PartsSugo6.c,
  effect.c, StateBattle.c). Not touched; one `MmCam` in MotionManager.h + casts would close it.
- `D_004E2FB0` (`int []`): StateBattle.c local; staging/ScenePreBattle.c has the same - move it to
  types.h at the ScenePreBattle promotion (batch 63).
- StateBattle's `mode_req()` / `mode_step()` / `stg_f2()` stay unit-local inlines (the notes call
  sharing them optional; SceneChapterTitle.c and others have the same text).

## What remains in the two units

- StateShop (19 asm): parked 0x2DF380, 0x2E18F0, 0x2E3720; never attempted (all >= 0x400) 0x2DD770,
  0x2DEA60, 0x2DF5C0, 0x2DFF40, 0x2E04D0, 0x2E0BD0, 0x2E1BE0, 0x2E2310, 0x2E2980, 0x2E3A40,
  0x2E3ED0, 0x2E49C0, 0x2E4DE0, 0x2E5200, 0x2E57C0, 0x2E5BD0. Next group as queue item 65 says
  (0x2E5200 first: it owns "StateShop.c" at 0x38EF28).
- StateBattle (3 asm): parked 0x1D9530; 0x1D9880 (0x560), 0x1D8B50 (0x3D0, VU0) - queue item 65.

## For the next review

- Queue item 60 was right as written; both promotions were mechanical. The batch 59 notes'
  header list was incomplete (see "Not done"); a header clean-up batch would settle StateBattle's
  ~43 local prototypes and the camera-pointer conflict in one go.
- New harness-agent rule worth adding to the agent brief: a staging file must not define a helper
  or type under a name that may later go into a shared header without checking `include/` first
  (here `padn_ok` / `Rec0F0`) - the promotion has to rename it otherwise. Cheap to avoid.
- Pre-existing: `nonmatching/tu_00151020/func_001589F0.c` had not compiled since batch 40; nothing
  checks the parked files. `tools/verify.sh` could compile every `nonmatching/**/*.c` (standalone
  ones directly, `--variants` ones against their unit) and report - not added here (scope).
