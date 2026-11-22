# Batch 22 - MotionManager.c, 14 next-smallest never-attempted functions (harness only)

Working copy: `staging/MotionManager.c` (`src/MotionManager.c` untouched). [V] = verified with the
harness / asm, [I] = inference.

## 1. Result [V]

`tools/dk.sh python3 tools/mwcc_try.py staging/MotionManager.c --short --data` ->
`35/35 match`, exit 0, every line `MATCH` (no `MATCH*`), no `data` lines (the C emits no data).

Unit: before 23 functions / 5,568 bytes (13.8 %), now **35 / 50 functions, 9,680 of 40,384 bytes
(24.0 %)**; gain 12 functions, **4,112 bytes (0x1010)**. Two parked (0x17A950 blocked by 0x17A530,
0x178240 at 94.4 %).

| address | size | VU0 | result | runs | helpers | notes |
| --- | --- | --- | --- | --- | --- | --- |
| 0x17AB00 | 0xC0 | no | MATCH | 1 | - | frees the record's buffers; `MmSet *b = &r->s60;` local (idiom 1) |
| 0x17A950 | 0xF0 | FPU | parked 37.5 % | 3 | - | needs a static C 0x17A530 (section 3); MATCHES with it |
| 0x172CD0 | 0x100 | no | MATCH | 2 | - | loop over 143 Chara; `int i; Chara *c;`; idiom 2 |
| 0x17ADF0 | 0x100 | no | MATCH | 1 | - | two `func_001026A0` loads ("MotionManager.c" lines 0xC2 / 0xC6) |
| 0x173DA0 | 0x110 | FPU | MATCH | 1 | - | count Chara in a box (like 0x173EB0) |
| 0x179AD0 | 0x110 | no | MATCH | 1 | - | DMA/GIF packet: SCISSOR_1/2 = full screen |
| 0x17ABC0 | 0x120 | no | MATCH | 1 | - | init the 62 records, load the two data blocks |
| 0x1799A0 | 0x130 | no | MATCH | 2 | - | same packet, half-screen scissor; idiom 3 |
| 0x179EC0 | 0x160 | FPU | MATCH | 1 | - | camera defaults (MmCam, 0x240) |
| 0x17AEF0 | 0x1A0 | no | MATCH | 7 | - | load a record's model sets; `rec(i)` accessor (idiom 4) |
| 0x17A020 | 0x1D0 | FPU | MATCH | 1 | - | camera defaults, split-screen variant (k = side) |
| 0x178240 | 0x200 | FPU | parked 94.4 % | 8 | vu0CopyVector | a1/a2 colouring only (section 3) |
| 0x178AA0 | 0x200 | no (lq/sq) | MATCH | 2 | vu0CopyMatrix | GS/VU1 packet with two matrices; idiom 5 |
| 0x177A20 | 0x210 | no | MATCH | 2 | - | unit init: Chara, Eff pool, grids, globals; idiom 6 |

Data owned: none. No jump tables, no float literals in .rodata (all `lui`/`mtc1` immediates), the
file-name string is reached through `extern const char D_00377180[]` ("MotionManager.c", 0x377180,
users 0x17ABC0 and 0x17ADF0 - both C now).

Runs: 34 compile-compare runs after the baseline (13 full-file incl. 1 compile error and the final
check, 19 `--variants`, 2 scratch tests) -> 4,112 bytes / 34 = **121 bytes per run** (batch 21: 190).
7 of the 12 matches came at the first compile; the cost sat in 0x17AEF0 (7) and the parked 0x178240 (8).

## 2. New idioms

1. **Sub-record local pointer: first access folded, the others through the pointer** (0x17AB00):
   `lb 0x6C(s0); beqz; addiu v1,s0,0x60; lw 8(v1)` =
   ```c
   b = &r->s60; if (b->bC_0) { func_00102E90(b->f8); ... }   /* r->s60.f8 folds both */
   ```
2. **`x == 0 || x == 3` on a u8 field** keeps `lbu a0` and compares a0 twice; `!x || x == 3` (or
   nested ifs) re-masks it (`andi a0,v1,0xFF`). `(u32)(k - 0x3D) <= 2` gave `sltiu at`,
   `< 3` gave `sltiu v1` (0x172CD0; guide 6 "spelling of a bound"). A `switch` with `case 3: case 0:`
   also matched (`case 0: case 3:` did not).
3. **One 64-bit value stored twice = the expression written twice** (CSE'd): `q[2] =
   SCE_GS_SET_SCISSOR(0, w - 1, k, h - 1); ... q[4] = SCE_GS_SET_SCISSOR(...same...);` - a `u64 sc`
   local (5 declaration / statement positions, block-scoped too) kept other temp registers, best
   18 bad (0x1799A0).
4. **Record pointer through an inline accessor swaps parameter / pointer s-registers** (0x17AEF0):
   `MmRec *r = &D_004C45D0[i];` gave i = s1, r = s2/s3 in all 24 declaration orders; with
   ```c
   static inline MmRec *rec(int i) { return &D_004C45D0[i]; }   ...   MmRec *r = rec(i);
   ```
   r = s1, i = s2 like the original. (The matching text also has `u32 k;` declared first and a
   loop-local `u8 *b`, which had taken it from 29 to 25 bad; not re-checked without them.)
5. **`m++` inside helper arguments** (0x178AA0): `addiu a0,a1,0x40` before the first copy block and
   `addiu t2,a0,0x40` before the second, then the next packet words at `0(t2)`:
   ```c
   m = SPR(MmMat *, 0x158); vu0CopyMatrix(m++, a); vu0CopyMatrix(m++, b); SPR(MmMat *, 0x158) = m;
   ```
   (`m + 1` / `m + 2`, a second pointer `n = m + 1`, or `m++;` statements did not.)
6. **Independent global stores: group them as the source did, not in the asm's order** (0x177A20,
   24 permutations): `D_004C4360.b0 = 0; D_004C3F50[0].f0 = 0; D_004C3F50[0].f4 = 0; D_004C45A0.b0 = 0;
   D_004C3F50[1].f0 = 0; ...` (per player) matched; the order of the stores in the asm did not.
7. **A field re-read in an inline after stores keeps the field ADDRESS in a register**
   (`addiu v1,s0,0xE0` ... `lwc1 f2,0(v1)`) when the inline uses the same lvalue expression as the
   caller; a different spelling for the same field (`((MmGnd *)o->pad0D0)->f10` in the inline, the
   member path `GND(o)->f10` in the caller) gives the original's folded `lwc1 f2,0xE0(s0)` (0x178240).
8. Small ones: `s8 : 1` field `= 1` on bit 2 is `daddiu a1,zero,4; and -5; or` (`= 0` is `andi zero,1;
   sll`); `SCE_GS_SET_ZBUF(func_00100FB0(), 0x3A, 1)` with a `u32` callee gives the
   `dsll32/dsrl32` zero-extension and the `li 1; dsll32; lui 0x3A00; or` constant; the GIF tag
   `0x1000000000008002` shares the `lui 0x1000` of `0x10000003` by itself; an `= 0xFFFF` store to a
   u16 gives `ori 0xFFFF` (`-1` to s16 gives `addiu -1`).

## 3. Parked

- **0x17A950** (`#if 0` under its `INCLUDE_ASM` line): 37.5 % in the staging file (40 bad), the
  instruction stream is the original's except colouring: the original keeps `p` in **t2** and the
  clamp result in **f13** across both `func_0017A890` calls = it knew the clobber set of a static
  `func_0017A890` (made `static` this batch) AND of the static C `func_0017A530` that it calls.
  Proven [V]: `scratch_batch22/mm_test.c` (= final staging file + the parked 98.3 % C of 0x17A530 as
  `static`, 0x17A840 and 0x17A950 unparked) -> 37/38, only 0x17A530's 3 `b join` lines differ.
  Pattern: register colouring from a static callee that is still asm/parked. **0x17A530 now gates
  0x400 bytes (0x17A530 + 0x17A840 + 0x17A950).**
- **0x178240** (`#if 0`): 94.4 %, 7 bad, only a1/a2: the original holds the Act pointer
  (`o->m.f30`) in a1 and the inline's `Mov *mv = &o->m` in a2 (four `sh 0x98(a2)`); ours the
  reverse. Tried (8 runs): declaration order in the inline, parameter order, passing mv or f as
  parameters, ternary vs if/else stores, `< 2` vs `<= 1`. Pattern: register colouring surviving the
  declaration-order / parameter checks. Steps that did help are in the comment above the block.

## 4. New struct fields / prototypes [V offsets, I meanings]

- `MmRec` (0xD0 x 62 at D_004C45D0) re-laid: `void *f0, *f4` data blocks (u32 n, u32 ofs[n]);
  `MmSet s10, s20, s30` (0x10, 0x20, 0x30); `u8 f40[0x10]`; `s8 b50_0`; `MmSet s60`;
  `MdlObj20 m70[3]`. The former `b1C_0` is `s10.bC_0`, `f18` is `s10.f8`: the four blocks are the
  `MmSet` of 0x17AA40 (f8 = MdlObj20 array, bC_0 = loaded). 0x17AEF0 fills s10 from f0's entry 1,
  s20 / s30 (if `func_001C5E20` / `func_001C5E40`), f40 via `func_0015FD50(p, r->f40, (u8)i)`, s60 and
  m70[0..2] from f4.
- `MmCam` (0x240, the D_0039C4C0 camera = RelayCamera.c `Camera`): `f32 f1F0..f1FC`,
  `s8 b230_0..b230_2` (b230_2 picks far clip 4500 / 10000 into f23C), `f32 f238, f23C`.
- `Eff` (0xC0): `int f70, f88, f90; s16 f94 (pool index), f96; int f98, f9C, fA0, fA4, fAC;
  u64 fB0; int fB8` (cleared by 0x177A20).
- `MmRec0F0` (D_004C3F50, two 0xF0 records = tu_00151020.c `Rec0F0`): `int f0, f4`, `s8 b3C_1`.
- Overlays (types.h lacks the fields): `MmGnd` / `GND(o)` for Chara + 0xD0 (`void *f00` vector
  pointer for `func_001FA780`, `f32 f10` = 0xE0 ground height; tu_00151020.c `Gnd`), `MV98(mv)` u16 at
  Mov + 0x98, `MmBits` / `B198(c)` for Chara 0x198 bits 2..4.
- Globals: `f32 D_0039BF7C` (.sdata, 1.0f), `int D_0039BF84` (.sdata, 15), `int D_0039C4A4` (.sbss),
  `u8 D_003592F0[]` (VU1 microprogram, DMA call target), `u8 D_00363120[]` (.data, DMA ref).
- Prototypes: `void func_00172790(Chara *)`, `u16 func_001C5DE0(int)`, `int func_0017ADF0(int i, int
  b, int wait)`, `int func_0017AEF0(int)`, `int func_0017B140(int)`, `int func_001C5E20(int)`,
  `int func_001C5E40(int)`, `void func_0015FD50(void *, void *, u8)`, `void func_00147D70(void *,
  MdlObj20 *)`, `int func_00100F80(void)` / `int func_00100F90(void)` (screen width / height),
  `f32 func_00100FA0(void)`, `u32 func_00100FB0(void)` (z buffer base), `void func_00164B20(Chara *)`,
  `void func_00164850(Chara *, u8)`, `void func_0017CEA0(void *grid)`, `void func_001FA780(void *)`
  (SecretsScene.c: `HitObj *`).

## 5. What remains

15 functions in asm, 30,704 bytes: parked 0x17A530 (0x2C0) + 0x17A840 (0x50) + 0x17A950 (0xF0) -
all three fall once 0x17A530's `b join` is solved; parked 0x178240 (0x200, 94.4 %); never attempted
0x177750 (0x240), 0x172790 (0x540, VU0), 0x177CB0 (0x590), 0x172DD0 (0x5B0), 0x178440 (0x660),
0x173380 (0x890, VU0), 0x178CC0 (0xC30, VU0), 0x1769A0 (0xD00, VU0), 0x174150 (0xD80, VU0),
0x1718D0 (0xEC0, VU0), 0x174ED0 (0x1AD0, VU0).

## 6. For promotion (whole unit)

- The staging file can replace `src/MotionManager.c` as is (same INCLUDE_ASM paths, every C function
  tagged `//@ func_X 0xaddr`).
- `static` functions and order: 0x179C60, 0x179CE0, 0x179D50 (before 0x17A1F0, batch 13);
  **0x17A890 (new; before 0x17A950)** - its only caller is 0x17A950 of this unit (`refs.py`), which is
  still asm (the asm `jal` resolves to the local symbol, guide 6 / batch 18). When 0x17A530 is matched:
  make it `static` (K&R definition, before 0x17A840, 0x17A890, 0x17A950) and unpark 0x17A840 and
  0x17A950 from their `#if 0` blocks (both proven, section 3).
- Inline helpers that must stay before their users: `rec()` (before 0x17AEF0), `act_busy`,
  `fabsf_ee`; the packet macros (`SPR`, `PKT_SP`, `PKT32`, `PKTDMA`, `SCE_GS_SET_SCISSOR`,
  `SCE_GS_SET_ZBUF`) sit before 0x178AA0.
- Shared-header candidates (from batch 21, still open): `Eff` + `extern Eff D_004BD2F0[]` (now the
  full layout; duplicated in tu_00151020.c), the `D_004C4360` / `D_004C45A0` bitfield type
  (SecretsScene.c `Flags4C4360`), `MdlObj20` (ModelManager.c), `D_0039C4C8` (tu_00151020.c),
  `func_001FA4E0`, the corrected `func_00118950(void *p, u32 n, int c)` prototype. New: Chara 0x198
  bits 2..4 (B198), the Chara + 0xD0 ground block with `f00` (tu_00151020.c `Gnd`), u16 at Mov + 0x98,
  `Rec0F0` fields (f0, f4, b3C_1; tu_00151020.c), `MmCam` = RelayCamera.c `Camera`, the packet
  macros (copies of src/StgTexture.c) and `SCE_GS_SET_SCISSOR` (copy of src/RelayCamera.c), and the
  `include/linkdata.h` declarations repeated locally (`func_001026A0`, `func_00102D00`,
  `func_00102E90`) once linkdata.h is included.
- Rodata: the C emits none. `D_00377180` ("MotionManager.c") stays an extern; all its users are C now,
  so it could also become a literal with a rodata range (0x377180-0x377190), not needed.
