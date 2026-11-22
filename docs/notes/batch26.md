# Batch 26 — MotionManager swap-in, Field 30 -> 32 (reconstructed in batch 29)

Batch 26 was stopped before it reported. This record is rebuilt from its one commit
(`git show be60ceb`, against `be60ceb^`) and from the checks batch 29 ran on it.
[V] = verified by running the tools in batch 29; [I] = read from the diff / file comments.

## 1. What landed

- **MotionManager swapped in** [V]: `staging/MotionManager.c` (38 tagged C functions) replaced
  `src/MotionManager.c` (12 before); the staging file is deleted. `funcasm.py --unit
  MotionManager`: 50 functions, 38 in C; the 12 left are asm (0x178240 and 11 large ones,
  0x240-0x1AD0 bytes, most VU0/FPU). `func_0017A530` is a static K&R C function using `wrap_h`, and the static chain
  0x17A530 -> 0x17A840 / 0x17A890 -> 0x17A950 is C, as `docs/notes/batch22.md` §6 asked;
  `nonmatching/MotionManager/func_0017A530.c` deleted.
- **Parked** [V]: `nonmatching/MotionManager/func_00178240.c` (moved out of the unit's `#if 0`
  block): 94.4%, 7 bad, register colouring (a1/a2 swapped: Act pointer vs `Mov *mv`).
- **New header** `include/MotionManager.h` [V]: `Eff` (0xC0) + `extern Eff D_004BD2F0[]` +
  `Eff *func_001776A0(void)` (tu_00151020.c dropped its copy), `Flags4C4360 D_004C4360` /
  `D_004C45A0` (SecretsScene.c dropped its copy).
- **Other header moves** [V]: `MdlObj20` + `func_00147B70` / `func_00147B90` -> `model.h`
  (ModelManager.c, MotionManager.c); `int func_001FA4E0(void)` -> `SecretsScene.h`;
  `extern int D_0039C4C8` -> `types.h`; `func_00118950(void *p, u32 n, int c)` corrected in
  `types.h` (the callee tests a1 against 0x10 and stores a2 bytes: a1 = count, a2 = fill byte;
  all four C callers compile identically either way); `wrap_h` -> `vu0.h` (below).
- **types.h struct changes** [I]: GameState `f432C[5]` (one id per Field object, Field 0x18C9A0);
  a cell/object struct gained `f8`/`f9`/`fA` (cell x / z / flags, Field 0x18EA70).
- **Field 30 -> 32** [V]: `func_0018D6C0` (0x180) and `func_0018EA70` (0x1B0) MATCH; the
  `stg_dd()` inline moved up to sit before its first user.
- **Field parked** [V, scores re-run]:
  | address | size | score | pattern |
  | --- | --- | --- | --- |
  | 0x18C9A0 | 0x1A0 | 85.4% (16 bad) | sign-extending copy: the original copies the object pointer with `dsll32; dsra32` (a 64-bit -> pointer conversion) in the else branch |
  | 0x18E410 | 0x1B0 | 73.6% (37 bad) | register colouring (route-table relaxation; frame 0x60 vs ours 0x50) |
  Both files start with the score and a `Residual (<pattern>)` line, carry their `//@` tag
  outside any `#if 0`, and their `INCLUDE_ASM` lines are in `src/Field.c`.
- **Guide** [V]: §4 table rows for `model.h`, `MotionManager.h`, `SecretsScene.h`, `types.h`,
  `vu0.h`; §6 angle-wrap entry updated (`wrap_h` lives in `vu0.h`). The edits read correctly;
  nothing half-finished was found.

## 2. `wrap_h` outcome [V]

One definition, in `include/vu0.h` right after `fabs_bits`. `src/MotionManager.c` and
`src/tu_00151020.c` keep only a comment pointing there; both units still match under
`mwcc_try.py --data`. `staging/effect.c` has no `wrap_h` at the time of batch 29's check
(it includes `vu0.h`, so a local copy there would be an "object redefined" error: the header
wins). `wrap_pi` stays local to ModelManager.c.

## 3. Finished in batch 29 (the rest of the promotion list)

Every unit's declarations were scanned for names declared at file scope in two or more
`src/*.c` files (`scratch_batch29/dups.py`). Identical ones were moved; full build OK and all
50 units pass `--data` after the move:

- `types.h`: `extern f32 D_0039BF7C` (MotionManager.c, Stage.c, tu_00151020.c),
  `extern QVec D_00377170` (MotionManager.c, tu_00151020.c, tu_001E2F60.c), `#define MODE_NONE
  0x1C` (StateDemo.c, SceneChapterTitle.c), `u64 *func_00105510(void)` (RelayCamera.c,
  SceneLoading.c), `void func_00191550(int)` (RelayCamera.c, Stage.c).
- `macros.h`: `SCE_GS_SET_SCISSOR` (RelayCamera.c, MotionManager.c).
- `ModelManager.h`: `void func_001C4970(void)` (MotionManager.c; ModelManager.c's forward
  declaration dropped).
- New `include/StateConfig.h`: `void func_001EAC80(void)` (StateConfig.c, StateInitialize.c).
- New `include/tu_00161620.h`: `void func_001616B0(QVec *, void *)` (tu_00161620.c,
  tu_00151020.c). tu_00161620.c and tu_001E2F60.c now include `types.h` and use
  `typedef QVec Vec;` instead of their own identical struct.
- The stale `extern void func_00118950(void *p, int c, u32 n);` copies in four parked
  `nonmatching/ObjAction/*.c` files were deleted (they conflicted with types.h).

Still declared in two units, NOT identical (the types must be unified first; left as is):
`D_00363120` (MdlDirTbl / u8[]), `D_00378680` (u8[] x2 / StageTbl), `D_004C3F50` (MmRec0F0 /
Rec0F0), `D_0051F8A0` (two MdlRes views), `D_005F4200` (int[] / u8[]), `func_00120C98`,
`func_001B3A30` / `func_001B4B40` (Bullet * / Eff *: probably one type), `func_001FC720`,
`func_003525B0`, the `GND` macro (two different Chara + 0xD0 views). Waiting for effect.c's own
promotion (not to be moved now): `SPR`, `PKT_SP` / `PKT32` / `PKTDMA` (built on `SPR`). `Vec`
(`typedef QVec Vec;` per unit) is the convention, not a duplicate.
