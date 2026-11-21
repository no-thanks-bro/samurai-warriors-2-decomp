# Batch 4 — SeManager.c, ModelManager.c

Date: 2026-11-21. Harness only (`tools/mwcc_try.py`, defaults from `config/compiler.txt`:
`-O4,p -flag no-tailcall -flag no_branch_likely -str readonly -flag divbyzerocheck`), no pragmas.
**[V]** = checked with the harness or a script, **[I]** = inference. Read `pilot1.md` and
`batch2.md` first; only new things are here.

## 1. Result

| unit | matched | bytes matched | harness summary line [V] |
| --- | ---: | ---: | --- |
| SeManager.c 0x243FC0–0x245B50 | 48/50 | 6032/7056 (85%) | `<defaults> 48/48 match`, `data OK @152 .rodata size 0xc @ 0x389880` |
| ModelManager.c 0x1C40D0–0x1C5DE0 | 36/37 | 6000/7440 (81%) | `<defaults> 36/36 match`, `data OK @309 .rodata size 0xf @ 0x377e60` |
| **total** | **84/87** | **12032/14496 (83%)** | exit 0, no `MATCH*` |

With `-DDEFINE_DATA` (full default flags + the define) both still match and the .rodata tables
are byte-identical at their addresses [V]: SeManager `D_00389820/850` (int[11]),
`D_00389890/900` (int[28]); ModelManager `D_00377DF0/E20` (float[3][4]), `D_00377E50` (float[4]).
The big .data tables (SeBank[181] at 0x36A9B0, MdlDesc[64] at 0x3636B0, MdlDesc2[206] at
0x363AB0) are left extern (not defined).

About 100 harness runs; about 60 of 87 functions matched on the first compile.

### Per function

"runs" = harness runs for that function (a run often held 4–12 variants).

| address | size | result | runs | data owned / notes |
| --- | --- | --- | ---: | --- |
| 0x243FC0 | 0xC0 | MATCH | 3 | `a2 + (int)func_00118150()` (int add order) |
| 0x244080 / 0x244110 / 0x244330 / 0x244500 | 0x30 each | MATCH | 1 | four identical `func_00118020(0) == 1` |
| 0x2440B0 | 0x60 | MATCH | 1 | |
| 0x244140 | 0xD0 | MATCH | 1 | |
| 0x244210 | 0x50 | MATCH | 3 | `id > 0x5AA` (see 2.1) |
| 0x244260 | 0x90 | MATCH | 1 | |
| 0x2442F0 | 0x40 | MATCH | 2 | pointer + 0x28000 (see 2.2) |
| 0x244360 / 0x2443C0 / 0x244430 / 0x244490 | 0x60–0x70 | MATCH | 1 | |
| 0x244530 / 0x244580 / 0x2445C0 | 0x20–0x50 | MATCH | 1 | |
| 0x2445E0 | 0xA0 | MATCH | 1 | **emits .rodata 0x389880 "SeManager.c"** |
| 0x244680 / 0x2446A0 / 0x2446F0 | | MATCH | 1 | |
| 0x244740 | 0x80 | MATCH | 1 | .rodata 0x389820, 0x389850 int[11] |
| 0x2447C0 | 0x30 | MATCH | 1 | |
| 0x2447F0 / 0x244840 / 0x244890 / 0x2448E0 | 0x40–0x50 | MATCH | 2 | local `SeBank *b = &tbl[id >> 8]` |
| 0x244920 | 0x90 | MATCH | 1 | |
| 0x2449B0 | 0x120 | MATCH | 3 | statement order + `*const` declared first |
| 0x244AD0 | 0xD0 | MATCH | 1 | block-scoped `SeMgr *const m` |
| 0x244BA0 | 0x2D0 | MATCH | 2 | inline `se_bank_lib(i)` (13-way if chain), decl order |
| 0x244E70 | 0xA0 | MATCH | 1 | |
| 0x244F10 | 0x160 | MATCH | 2 | `SE_BANK(i)` cast macro + block-scoped `*const` |
| 0x245070 / 0x2450C0 / 0x245130 | | MATCH | 1 | |
| 0x245100 / 0x2458E0 | 0x30 / 0x40 | MATCH | 2 | `SeQueue *const q` |
| 0x245190 | 0x250 | **parked 75.9%** | ~10 | see 1.1 |
| 0x2453E0 | 0x180 | MATCH | 2 | .rodata 0x389890, 0x389900 int[28]; statement order |
| 0x245560 | 0x1B0 | **parked 87.7%** | ~9 | see 1.1 |
| 0x245710 | 0x130 | MATCH | 3 | block-scoped `Unit88 *const o` per player |
| 0x245840 | 0xA0 | MATCH | 1 | |
| 0x245920 … 0x245B20 (7) | 0x20–0x90 | MATCH | 1 | switch 0..3 in 0x245A50 |
| 0x1C40D0 | 0x110 | MATCH | 2 | store order |
| 0x1C41E0 / 0x1C4220 | | MATCH | 1 | |
| 0x1C42A0 | 0x90 | MATCH | 3 | both loops indexed, not pointer |
| 0x1C4330 | 0x5A0 | **parked, not attempted** | 0 | VU0 inline asm, structure in the file |
| 0x1C48D0 / 0x1C4970 | 0xA0 / 0x230 | MATCH | 1 | |
| 0x1C4BA0 | 0x30 | MATCH | 1 | |
| 0x1C4BD0 | 0x120 | MATCH | 1 | **emits .rodata 0x377E60 "ModelManager.c"** |
| 0x1C4CF0 | 0x240 | MATCH | 3 | decl order + statement placement of `o = &h[3]`, `o++` |
| 0x1C4F30 | 0x90 | MATCH | 2 | `p++, i++` increment order |
| 0x1C4FC0 | 0x100 | MATCH | 1 | |
| 0x1C50C0 | 0x140 | MATCH | 2 | u32-index inlines (2.4) |
| 0x1C5200 | 0x290 | MATCH | 2 | statement order |
| 0x1C5490 / 0x1C54A0 | | MATCH | 1 | |
| 0x1C5550 | 0xA0 | MATCH | ~7 | u32-index inline (2.4) — found while doing 0x1C50C0 |
| 0x1C55F0 | 0x350 | MATCH | 2 | .rodata 0x377DF0/E20/E50; `for (p = D, i = 0; …)` in loop 1 |
| 0x1C5940 … 0x1C5BC0 (9) | 0x50 each | MATCH | 1 | find-free-slot loops |
| 0x1C5C10 | 0xB0 | MATCH | ~6 | float, see 2.5/2.6 |
| 0x1C5CC0 … 0x1C5DC0 (9) | 0x20 each | MATCH | 1 | table accessors |

### 1.1 Parked

| function | best | residual |
| --- | --- | --- |
| 0x245190 (SeManager) | 75.9% (35/145) | Logic complete. Original frame 0x90 (ours 0x80, 16 unexplained bytes); the counter `idx` (0x8F…) is sign-extended (`dsll32/dsra32`) before **every** use including before `addiu idx,1` (ours: no extension there); q/idx/i land in s1/s0/s5 (ours s0/s5/s1). ~40 variants: long/int/u32 idx, (u32)/(u64) compares, long/int callee params, derived IV, indexed arrays, inline helpers, decl orders. |
| 0x245560 (SeManager) | 87.7% (13/106) | Logic complete. Temp registers only: unit counter in a3 and voice bank/search pointer in t0 in the original (ours swapped), list base `addiu t1,sp,0x40` one slot later. ~30 variants. |
| 0x1C4330 (ModelManager) | not attempted | VU0 inline asm (UnitMatrix + vcallms 0x70 rotation + ApplyMatrix, as RelayCamera 0x343BA0) inside an otherwise integer init function. |

## 2. New idioms (relative to pilot1.md and batch2.md)

1. **The spelling of a bound picks the compare register** (`at` vs `v0/v1`). `x >= N` and
   `x > N-1` both give `slti N`, but in different registers (0x244210):
   ```c
   if (id >= 0x5AB) return 0;   /* slti v0,a0,0x5AB; bnez v0 */
   if (id > 0x5AA)  return 0;   /* slti at,a0,0x5AB; bnez at  <- original */
   ```
   Likewise `a < 0x3F` (v1) vs `a <= 0x3E` (at) in 0x245710 and `b > 0x49` in 0x245560. No simple
   rule (plain `lib < 11` gave `at` in 0x244920); when only the compare register differs, try the
   other spelling of the same bound.
2. **Pointer + large constant uses `at`**, int + constant uses a v/a register: `lui at; ori at;
   addu a0,v0,at` is `(u8 *)p + 0x28000` (0x2442F0, SPU buffer pointers). Conversely an int add
   `a2 + f()` keeps source operand order only as int: with a pointer the pointer goes first, so
   0x243FC0 needed `a2 + (int)func_00118150()`.
3. **Block-scoped `T *const p = &global;`** places the address computation at the block start
   (0x244AD0, 0x244F10, 0x245710); a function-scope const pointer is materialised at function
   entry. Two consecutive blocks with their own `Unit88 *const o = &D.unit[2]` / `[3]` kept
   `lui/addiu` + offsets for both players (0x245710); a reassigned plain pointer folded the first
   access into `%lo(sym+0x80)`.
4. **An inline helper with a `u32` index parameter stops MWCC from sharing the index scaling**
   with the caller's `int`-indexed `&D[i]` (`(u32)i*16` and `i*16` are different expressions).
   The original recomputes `sll` after the calls and keeps plain `i` in an s-register
   (0x1C50C0, 0x1C5550). The helper must also return `u8` to get the materialised
   `sltu v1,zero,v1; beqz` (int/bool forms were folded into `beqz x`):
   ```c
   static inline u8 mdl_ready(u32 i) { return D_00515060[i].f8 != 0; }
   if (slot_ready(i) || mdl_ready(i)) return 1;
   ```
   In 0x1C5200 the same test *is* shared with the later `&D_00515060[i]` — there an `int`
   parameter matches. So the parameter type of these helpers varied in the original [I].
5. **Float `a - b*c` is fused into `adda.s/msub.s`** even across statements; the original has
   `mul.s` + `sub.s`. Splitting with a compound assignment blocks it (0x1C5C10):
   ```c
   t = 128.0f * D_0039C0E8 / (b - D_0039C0E4);
   t *= x;  r = 255.0f - t;  r *= 1.1f;     /* a cast (float)(t*x) also blocks it but swaps mul operands */
   ```
6. **Float clamps: `X > Y ? A : B` gives `c.le.s X,Y; bc1t → B`** (result register preset to A).
   `MAX(0.0f, a)` from macros.h and `(255.0f > r) ? r : 255.0f` matched; macros.h `MIN(r, 255.0f)`
   gives `c.lt.s r,255; bc1f` and does not. The original MIN was probably `((a) > (b) ? (b) : (a))` [I].
7. **Fully unrolled-by-N init loops come out by themselves** (`for (i = 0; i < 0xCE; i++) {…}`
   → 8× body + 6× remainder in 0x1C40D0; ×5 in 0x245560; ×6 in 0x1C4220). Store order inside the
   body follows source order (`f0, f8, f4, fC` needed that order).
8. **Chained assignment `a = b = c = 0` stores right-to-left** (0x2458E0 `f00 = f08 = f10 = f18 = 0`
   stores 0x18 first; 0x2453E0 pairs `f4C = f50 = 0xFF`).
9. **`for (p = D, i = 0; …)` vs `for (i = 0, p = D; …)`** swaps the s0/s1 colouring of that loop
   (0x1C55F0 loop 1); MWCC colours every loop's live ranges separately even when the same `i`/`p`
   variables are reused across nine loops (0x1C4970 and 0x1C55F0 matched with one `i, p, q`).
10. **`lbu` followed by `bltz`** is a u8 passed to an `int`-parameter inline doing
    `if (c < 0 || c >= 0x2B)` — MWCC does not drop the impossible test (0x245710, 0x245560).
11. **Index vs pointer per loop**: in 0x1C42A0 the second search loop needed `D[i].id` (index)
    while a pointer IV in the same loop gave swapped a0/a1; 0x1C4F30 needed `p` for the test
    and `D[i]` for the free (two s-registers walking the same array).

Re-confirmed: pilot 12 (cast on the base keeps the member offset: `SE_BANK(i)` =
`((SeBank *)D_0036A9B0)[i]`), batch2 3 (`*const`), batch2 8 (statement order: 0x2449B0, 0x2453E0,
0x1C5200, 0x1C4CF0), pilot 1 (switch case order from the compare chain, 0x245190 / 0x245A50).

## 3. Types and prototypes other units will need

**SeManager** (offsets [V] from code; meanings [I]):
- `SeBank` 0x24, table `D_0036A9B0[181]` (.data): `+0x00 u32 spu` (SPU2 address), `+0x04 int`
  (2nd part SPU address), `+0x0C int` (sector base of part 2, +0x42), `+0x10 int` (sectors of part
  2), `+0x14 int` (sector offset in BNS 0xF5), `+0x18 u32 size`, `+0x1C int lib` (group 0..10),
  `+0x20 int slot` (15 = not loaded). Sound id = `bank << 8 | sound`.
- `SeMgr` at 0x59AA90 (0x28, unit-private): `+0 base, +4 used` (BNS 0xF4 buffer, +0x21000
  steps), `+8 SeFileTbl *tbl` (BNS 0xF6), `+0xC int bank[2]` (player voice banks), `+0x14 u32
  spuBase` (0x110000), `+0x18 u32 spuUsed` (limit 0x1FE0BF), `+0x1C u8 *buf[2]`, `+0x24 int cur`.
- `SeQueue` at 0x59AAB8 (shared with tu_002E9440): `+0x00..0x20 u64 ×5`, `+0x28 int`,
  `+0x2C..0x38 int bank[4]` (0xB5 = none), `+0x3C SeEnt16 *`, `+0x40 int *ids`, `+0x44 u8 *kinds`,
  `+0x48 u32 count (≤100)`, `+0x4C..0x68 int ×8`.
- `D_004E5BE0` (big, 253 functions / 65 units): `Unit88 unit[0x184]` (0x88 each: `+0x08 info*`
  with `info->+0x05 u8 chara`, `+0x80 u32 flags` bit0 active, bit 0x400), units 2/3 are the
  players; an array of 0xC0-byte objects at `+0xFD60` (0x4F5940) indexed by `Chara.f178`.
- `Chara` 0x630 ×143 at 0x484350: `+0x118 int kind`, `+0x178 s16`, `+0x198 s8 bitfield bit1`.
- Game state 0x4DEAB0: `+0x4340` player[2] of 0x48 (`+0 int chara`, `+0x18 int active`);
  `D_004E2F70` flags (bits 4, 8), `D_004E2DC8`, `D_004CA8C4`, `D_004CA8AC` (ptr, `+2 u16`),
  `D_004E18F3` (u8 volume 0..15).
- Library: `func_00118070(SeFile *, ch, sector, 0, spu, 0)`, `func_00118150()` returns the SPU
  stream buffer (`u8 *`), `func_00117EB0(lib, SeBank *)` → slot, `func_00117610/6F0/7A0(lib, slot,
  sound, …)` play variants, `func_00117880(lib, vol, 0)`, `func_001179B0/118000(vol)`.
- LINKDATA flags: `buf | 0x80000001` (SPU stream target), `| 2`, `| 3` (SPU bank upload) [I].

**ModelManager** (offsets [V]):
- `ModelInst2` 0x220 (`+0x1F8 int` set-up, `+0x202 s8` index, `+0x20C s8 used:1`) — a second
  instance type next to pilot's `ModelInst` 0x170 (`+0x166` index byte, `+0x168 used:1`).
- `Model` 0x30: `+0x08 int` nonzero = set up. Functions: `func_00148500` init,
  `func_001486C0(file, Model *, u64 tex)`, `func_00148740` / `func_00148780` release,
  `func_001487C0(Model *, a, b, 0, 0, 0, 0)`, `func_001487F0(Model *, MdlParam *)`.
- `MdlDesc` .data 0x3636B0 ×64 (`u16 f0` file, `u16 f2` alt file, `int f4, f8`, `u16 fC`
  enabled, `u8 fE, fF` feature flags); `MdlDesc2` .data 0x363AB0 ×206 (`int tex file, int model
  file, int, u8 fC, u8, u16 fE` enabled).
- `MdlRes` 0x150 ×64 at 0x51F8A0: `+0 void *buf, +4 int ready, +0x10 obj (func_001480E0 /
  func_001480D0), +0xA0 u64 tex, +0xB0 Model[2], +0x110 obj (func_00147B90/B70), +0x130 obj[2]
  (func_00147F80/F60)`.
- `MdlSlot` 0x10 ×206 at 0x4FC630 (`tex buf, tex id, model buf, model id`), `MdlTex` 0x10 ×18 at
  0x4FC500 (`id`, `u64 handle` at +8), `VramState` 0x10 at 0x4FC620 (`int vram[2], clut; s16 fC,
  fE`; areas at GS 0x2AA000 / 0x2C2000, CLUT 0x2CA000).
- `u64 func_001077D0(buf, 0, 0, w, h, vram/256, clut/256)` (texture upload, 7 args), texture
  header at file+0x10 with `u16 w` at +0x14, `h` at +0x16 (= FlagModel's TexHeader 0x24/0x26).

## 4. Name suggestions (not applied)

| address | suggestion | confidence | why |
| --- | --- | --- | --- |
| 0x2445E0 / 0x244680 | `Se_LoadStream(id, buf, wait)` / `Se_LoadStreamWait(id, wait)` | medium | reads LINKDATA.ANS #40 entry into the SPU stream buffer |
| 0x243FC0 | `Se_PlayStream(id, ch, ofs)` | medium | |
| 0x2449B0 / 0x244AD0 | `SeBank_Upload(bank, wait)` / `SeBank_Load(bank, wait)` | high | SPU2 bank upload / slot alloc + upload |
| 0x244BA0 | `SeManager_Init` | high | loads BNS 0xF4, resident banks 0..3 |
| 0x2447F0 / 0x244840 / 0x244890 / 0x2448E0 | `Se_Play…` / `Se_Stop…` / `Se_Play3D…` / `SeBank_StopAll` | low | wrappers of the sound library by `id >> 8` bank |
| 0x245710 / 0x245840 | `Se_LoadPlayerVoices` / `Se_LoadPlayerBanks` | medium | per-player bank `chara + 0x23` / `chara + 9` |
| 0x245560 | `Se_LoadUnitVoices` | medium | distinct voice banks of active units 4..0x183 (≤15) |
| 0x2453E0 / 0x245190 | `Se_LoadStageSe` / `Se_BuildSeList` | low | |
| 0x2446F0 / 0x245070 | `Se_SetVolume(u8)` / `Bgm_SetVolume(u8)` | low | `v * 0x2CDC / 15`, `v * 0x3FFF / 15` |
| 0x1C4330 / 0x1C48D0 | `ModelManager_Init` / `ModelManager_Exit` | high | |
| 0x1C4BD0 / 0x1C4CF0 / 0x1C4FC0 | `MdlRes_Load(i, alt, wait)` / `MdlRes_Setup(i)` / `MdlRes_Release(i)` | high | |
| 0x1C50C0 / 0x1C5200 / 0x1C5550 | `MdlSlot_Load(i, wait)` / `MdlSlot_Setup(i, fmt, area)` / `MdlSlot_Release(i)` | high | |
| 0x1C42A0 / 0x1C41E0 | `MdlTex_Find(id)` / `MdlSlot_FindTex(id)` | high | |
| 0x1C5940 … 0x1C5BC0 | `ModelManager_AllocInst*` | high | first free instance of each pool |
| 0x1C5C10 | `CalcFogAlpha(dist, far)` | low | clamped 0..255 |

## 5. Compiler questions — new evidence

| question | answer | evidence |
| --- | --- | --- |
| `-O3,p` vs `-O4,p` | more evidence for **-O4,p** | all 84 match under -O4,p; under -O3,p 0x1C5200 fails (42 bad), the other 83 are identical [V] |
| FP contraction | **on** (adda/msub fusion) | 0x1C5C10 needed statement splitting to avoid it (2.5) [V] |

## 6. What slowed me down

1. **Register-colouring residuals** again took most runs: 0x245190 (~10 runs, not solved),
   0x245560 (~9, not solved), 0x1C5550 (~6 before the u32 trick). A permuter is still the
   biggest missing tool; batching 6–12 variants per run (generated by a short Python script
   from a template) kept each run cheap.
2. **The other agent changed `include/linkdata.h` mid-batch** (new `func_00102D80(u32, u32)`
   prototype) and my staging file stopped compiling until I removed a conflicting extern. The
   harness could warn when a staging file re-declares something a shared header declares.
3. **No function-boundary view in `b2dis.py` range mode** (one 0x1B90-byte "function"); I had to
   pass every address. A `--unit NAME` option would help.
4. **Harness grep pattern**: names shorter than the column width get two spaces (`g1  diff`),
   which hid results once. A `--summary` mode printing `name status bad%` would avoid it.

Tool changes that would have helped most: (a) decomp-permuter on MWCC; (b) `mwcc_try.py
--variants TEMPLATE` that expands `{a|b|c}` alternatives into tagged copies; (c) a frame-size /
stack-slot explainer (0x245190's extra 16 bytes).

## 7. Files

- `staging/SeManager.c`, `staging/ModelManager.c` (tables under `DEFINE_DATA`).
- Scratch (git-ignored, `scratch_batch4/`): `se_all.txt`, `mm_all.txt` (per-function disassembly),
  `fn.sh`, variant files `se_v*.c`, `mm_v*.c`.
