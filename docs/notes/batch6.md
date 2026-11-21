# Batch 6 - batch 4 promotion + StgTexture.c (real build)

Date: 2026-11-21. One agent in the real build. **[V]** = checked with the harness, the
build or a script; **[I]** = inference. Idioms below are also merged into
`docs/decomp_guide.md` section 6 (the guide stays the single source).

## 1. Result

| | functions | bytes | check [V] |
| --- | ---: | ---: | --- |
| Job A: SeManager.c promoted | 48/50 | 6,032/7,056 | `--data` clean, rodata range `0x389880-0x389890` (literal only) |
| Job A: ModelManager.c promoted | 36/37 | 6,000/7,440 | `--data` clean, no rodata range (literal via extern `D_00377E60`) |
| Job B: StgTexture.c 0x1FACE0-0x1FEBA0 | 34/51 | 6,448/16,064 | `--data` clean, rodata range `0x37BAF8-0x37BB40` |
| progress after Job A | 236 | 30,672 (1.385%) | `ninja progress` |
| progress at the end | 270 | 37,120 (1.676%) | `ninja progress`, sha1 OK |

StgTexture: 36 non-VU0 functions (7,200 B): 34 MATCH (6,448 B), 2 parked (752 B);
15 VU0 functions (8,864 B) skipped (guide section 7). ~50 harness runs (about a dozen
whole-file runs and ~35 `--variants` runs); about 20 of the 36 matched on the first compile.

### Per function (StgTexture)

"runs" = harness runs that targeted the function (a run often held 4-8 variants).

| address | size | result | runs | data owned / notes |
| --- | --- | --- | ---: | --- |
| 0x1FACE0 | 0x1D0 | skipped (VU0) | 0 | |
| 0x1FAEB0 | 0x20 | MATCH | 1 | |
| 0x1FAED0 | 0x20 | MATCH | 1 | |
| 0x1FAEF0 | 0x190 | skipped (VU0) | 0 | |
| 0x1FB080 | 0x210 | skipped (VU0) | 0 | |
| 0x1FB290 | 0x230 | skipped (VU0) | 0 | |
| 0x1FB4C0 | 0x3C0 | skipped (VU0) | 0 | |
| 0x1FB880 | 0x2D0 | skipped (VU0) | 0 | |
| 0x1FBB50 | 0x2C0 | skipped (VU0) | 0 | |
| 0x1FBE10 | 0x260 | skipped (VU0) | 0 | |
| 0x1FC070 | 0xA0 | MATCH | 1 | `&D_00484350[1]` for the asm's `D_00484980` |
| 0x1FC110 | 0x30 | MATCH | 1 | float arg 45.0f |
| 0x1FC140 | 0x30 | MATCH | 1 | |
| 0x1FC170 | 0x290 | skipped (VU0) | 0 | |
| 0x1FC400 | 0x30 | MATCH | 4 | separate index `k = i - 1` |
| 0x1FC430 | 0xA0 | MATCH | 1 | packet macros `PKTDMA/PKT32/PKT64` |
| 0x1FC4D0 | 0x60 | MATCH | 1 | |
| 0x1FC530 | 0x170 | MATCH | 1 | 64-bit constant `0x1E8B00080360` |
| 0x1FC6A0 | 0x80 | MATCH | 1 | |
| 0x1FC720 | 0x120 | MATCH | 6 | parameter copy, indexed loop, statement order |
| 0x1FC840 | 0x1B0 | MATCH | 4 | **emits .rodata 0x37BAF8 "StgTexture.c"**; inline `stg_cur`, record pointer |
| 0x1FC9F0 | 0x40 | MATCH | 3 | `(a << 1) + b` |
| 0x1FCA30 | 0x30 | MATCH | 3 | |
| 0x1FCA60 | 0x40 | MATCH | 2 | one expression keeps `>> 4 << 4` |
| 0x1FCAA0 | 0x30 | MATCH | 1 | |
| 0x1FCAD0 | 0x30 | MATCH | 1 | |
| 0x1FCB00 | 0x90 | MATCH | 2 | parameter copy before the loop |
| 0x1FCB90 | 0x100 | **parked 92.2%** | 7 | see 1.1 |
| 0x1FCC90 | 0x70 | MATCH | 1 | |
| 0x1FCD00 | 0xA0 | MATCH | 1 | |
| 0x1FCDA0 | 0xB0 | MATCH | 1 | |
| 0x1FCE50 | 0x90 | MATCH | 1 | |
| 0x1FCEE0 | 0xC0 | MATCH | 1 | |
| 0x1FCFA0 | 0x300 | skipped (VU0) | 0 | its .rodata 0x37BB08 float[2] kept via `INCLUDE_RODATA` |
| 0x1FD2A0 | 0x90 | MATCH | 4 | `func_002BB320(r)` takes the value |
| 0x1FD330 | 0x160 | skipped (VU0) | 0 | |
| 0x1FD490 | 0x160 | skipped (VU0) | 0 | |
| 0x1FD5F0 | 0x1D0 | MATCH | 2 | `a != 0` re-mask |
| 0x1FD7C0 | 0x120 | MATCH | 3 | u8 callee params, `r = 0` after the last call |
| 0x1FD8E0 | 0x1C0 | MATCH | 2 | `int r` |
| 0x1FDAA0 | 0x1F0 | **parked 96.7%** | 6 | see 1.1 |
| 0x1FDC90 | 0xD0 | MATCH | 2 | calls `func_001FDAA0()` without its argument (K&R, see 2) |
| 0x1FDD60 | 0x150 | MATCH | 3 | **emits .rodata 0x37BB10 jump table**; empty cases, `u8 dir` |
| 0x1FDEB0 | 0x1C0 | MATCH | 2 | decl order |
| 0x1FE070 | 0x100 | MATCH | 1 | |
| 0x1FE170 | 0x1C0 | skipped (VU0) | 0 | |
| 0x1FE330 | 0x1F0 | skipped (VU0) | 0 | |
| 0x1FE520 | 0x140 | MATCH | 3 | `p = next(p)` in the for increment, `n > j` |
| 0x1FE660 | 0x350 | skipped (VU0) | 0 | |
| 0x1FE9B0 | 0xB0 | MATCH | 1 | |
| 0x1FEA60 | 0x140 | MATCH | 1 | |

### 1.1 Parked (best attempts in `nonmatching/StgTexture/`, harness re-run there [V])

| function | best | residual |
| --- | --- | --- |
| 0x1FCB90 | 92.2% (5 bad of 64) | register colouring only: the SPR 0x88C index is loaded into `a1` and the 0/1 "full" flag kept in `a0`; this C swaps them. ~35 variants (flag types, inline forms, decl orders). |
| 0x1FDAA0 | 96.7% (4 bad of 121) | stack slot only: the spilled return value lives at `0xD0(sp)` in the original, `0xDC(sp)` here; code, registers and the three `sq` spills match. ~20 variants. |

Job A parked functions (unchanged, now in `nonmatching/SeManager/`, scores re-measured with
the current scoring [V]): 0x245190 77.2% (35 bad of 145), 0x245560 88.7% (13 bad of 106).
ModelManager 0x1C4330 (VU0) stays `INCLUDE_ASM` with its structure note, no attempt file.

## 2. New idioms (all [V] by a MATCH that needed them)

1. **A value left in an argument register across a test is an argument**: `andi a0,v0,0xFF;
   beqz a0; jal func_002BB320` with no `a0` set-up = `func_002BB320(r)` (the callee indexes
   a table with `a0`). With `int r = func_002081B0(...)` (not `u8`) 0x1FD8E0 matched
   completely - the type change moved every s-register.
2. **Call without its argument**: 0x1FDC90 does `jal func_001FD330 (a0 = o); jal
   func_001FDAA0` with no `a0` - in the original the static callee left `a0` alone. With
   0x1FD330 still asm: declare `void *func_001FDAA0();` (no prototype), define it K&R style,
   call `func_001FDAA0()`. MWCC rejects a call that does not match a prototype; a cast to a
   function pointer gives `lui/addiu/jalr`.
3. **`x != 0` on a `u8` local re-masks** (`andi v0,s1,0xFF; bnez`); `if (x)` / `x ||` test the
   register directly (0x1FDAA0, 0x1FD5F0).
4. **u8 callee parameters avoid the caller's mask**: `func_002082E0(e, func_002081B0(id, 1))`
   passes `v0` unmasked only when `func_002082E0`'s parameter is `u8` (it masks itself).
5. **`u8 r = 0;` placed after the last call** goes into the delay slot of the early-return
   test (`u8 e = f(id, 4); u8 r = 0; if (e == 2) return r;`); before the call it takes an
   s-register (0x1FD7C0).
6. **Empty cases make the jump table**: cases 5/6/7/9 only gave a compare chain; adding
   `case 0..4, 8: break;` gives the original's 10-entry table (0x1FDD60). A switched-on `u8`
   parameter is masked at the switch and constants assigned to it use `daddiu` (int: `addiu`).
7. **Indexed loops, compiler IVs**: `for (i…) { dst = SPR(TexRegs *, 0x760)[i].d; e = t->ofs[i]
   + (u32)t; }` - MWCC creates the `i*16` / `t+4i` registers after the loop guard; hand
   pointer IVs are set before it. Statement order picks their registers (0x1FC720).
8. **Copy the parameter before testing it** to get `beqz a0; daddu s0,a0` (0x1FCB00
   `Node *n = list; while (n)`, 0x1FC720 `if (tbl) t = tbl; else …`).
9. **addu operand order**: `a * 2 + b` -> `addu a0,a1,v1` (swapped), `(a << 1) + b` keeps it;
   pointer + offset: `ofs + (u32)t` gives `addu ofs,t`, every pointer form gives `addu t,ofs`.
10. **Constant offsets fold**: `t->e[i - 1]` with `e` at +2 becomes `lbu 1(t+i)`; the original
    `addiu -1; addu; lbu 2` needs `k = i - 1; t->e[k]`.
11. **`>> 4 << 4` survives only in one expression** (0x1FCA60); split into statements it is
    folded into `& -16` (which 0x1FEA60 does want).
12. **Materialised booleans**: `sltu; xori 1; beqz` = `int a = !((0xC >> mode) & 1); if (a)`;
    an inline `int r = 1; if (x < 1.0f) r = 0; return r;` + `int b = !inline(); if (b)` gives
    `li 1; c.lt.s; bc1f; li 0; sltu; xori; beqz` (0x1FCB90, registers still swapped).
13. **Record pointer**: `Info64 *r = &D_004C7844[0][k]; idx = r->f2;` matched where
    `D_004C7844[0][k].f2` had the k*100 in other registers (0x1FC840).
14. **Scratchpad and packets**: `#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))` for words,
    `(void *)(0x70000000 + ofs)` for an address (`lui; ori`). Packet macros at SPR 0x158 (in
    `src/StgTexture.c`): `PKT32(v)` = `*PKT_SP++ = v` (32-bit stores make MWCC reload the
    pointer), `PKTDMA(w0, w1)`, `PKT64(a, b)` (64-bit stores do not force a reload).
15. **Duplicated tests of one global = an inlined helper** [I]: 0x1FC840 tests
    `D_004E2DC0 == 2` again inside the `!= 2` branch (dead code kept); written as inline
    `stg_cur()` plus the 0x54/0x55 override, as in StateDemo 0x1C6010.

## 3. Types, prototypes, headers

Headers changed/created (Job A + B) - all units re-checked with `mwcc_try.py --data` [V]:

- `include/types.h`: + `Chara` (0x630; SecretsScene + SeManager copies merged; + `f90`
  vector, `f11C` from StgTexture) and `D_00484350[143]`; `UnitInfo`/`Unit88`/`Obj4F5940`/
  `Big4E5BE0 D_004E5BE0` (StateDemo had `u8 D_004E5BE0[]`, now `&D_004E5BE0`); `GameChara`/
  `GsPlayer`/`GameState D_004DEAB0` (StateDemo's chara[]/flags[] + SeManager's pl[2] at
  0x4340 merged - no overlap); `Info64 *D_004C7844[]` (StateDemo's 100-byte record, + `u16 f2`);
  `D_004E2DC0`, `D_004E2DC8`, `D_004E2DDC`, `D_004E2FA8`.
- `include/model.h`: `Model` gets `int f8` (0x08); + `ModelInst2` (0x220); +
  `func_001480D0(void *obj)` / `func_001480E0(void *file, void *obj, int, int)` (HorseModel
  passed a 0x4060-byte `HorseShared`, ModelManager `MdlObjA0 *` - the object is ~0xA0 bytes
  [I, from the stores of 0x1480E0], no shared type yet, so `void *`).
- `include/linkdata.h`: + `int func_00102FD0(int mode)` - **returns** the old mode (FlagModel
  and ModelManager declared it `void`; StgTexture uses the result) [V asm].
- New: `include/SeManager.h` (`func_00244210`, `func_00244890`), `include/tu_0017BFE0.h`,
  `include/HorseModel.h` (`func_002F38A0`, `func_002F3920`), `include/ModelManager.h`
  (`D_0039C500`, `D_0039C508`), `include/SecretsScene.h` (`Chara *func_001FA680(void)`).
- Layout disagreement check: ModelManager's own `ModelInst` (0x170, `used` bit 0x168) equals
  `model.h`'s [V: field by field]; its `Model` only adds `f8`. ModelManager's `MdlRes.tex`
  (+0xA0) lies inside the 0xA0-byte object at +0x10 that 0x1480E0 fills [I] - offsets only,
  codegen unaffected.

StgTexture types other units will need (offsets [V], meanings [I]):

- `Obj70` (0x70, array at SPR 0x1D0, count `func_00196F70()`): `+0x54 u16 id` (key for
  `func_002081B0(id, field)`), `+0x58 u16` (0xFFFF none), `+0x5A u8`, `+0x5B u8`, `+0x5C u32`
  bit per record entry, `+0x61..0x63 u8`, `+0x64 u8 flags (FD7C0)`, `+0x65 u8 flags (FD5F0)`,
  `+0x66 u8 state 0..5`, `+0x68 u8 (>= 0xC)`, `+0x69 u8 low 3 bits`, `+0x6B u8 (0x8F/0x90)`.
- `u8 func_002081B0(u16 id, int field)`: byte `field` of the 16-byte entry `id` of the table at
  SPR 0x1C0. `Rec2081F0 *func_002081F0(int id)`: `+4 u16` entry count, entries from +0x30,
  `u16 *func_002082B0(u16 *e)` = next entry; `u8 func_002082E0/08310/08340(u16 *e, u8 v)`.
- `int func_002BB320(int i)` (ObjAction.c, being decompiled in staging): byte `D_0039C71C[3*i]`
  - declared locally in StgTexture.c; **moves to ObjAction's header when ObjAction is promoted.**
  **Return type conflict:** `staging/ObjAction.c` (batch 5) defines `u8 func_002BB320(int i)`;
  with a `u8` return StgTexture 0x1FD5F0 and 0x1FD8E0 stop matching (32/34, the callers
  then mask the result) [V] - the callee code is the same for `int`, so the shared
  prototype should be `int func_002BB320(int)` unless ObjAction's own callers need `u8`.
- SPR words: 0x158 packet pointer, 0x1C0 table, 0x1D0-0x1DC object buffers, 0x760 `TexRegs[]`
  (TEX0, TEX1 per stage texture) / 0x764 count / 0x768, 0x888 mode, 0x88C index, 0xB50 table.
- TIM2 helpers (tu_00106E30): `int func_001071B0(void *)` checks "TIM2" + version 4,
  `func_00107790(tim2, vram, cbp, int *pvram, int *pcbp)`, `u64 func_00107830(tim2, vram, cbp)`.
- Direction tables `D_003772E0` / `D_00377300` (int[8], Field.c rodata).

## 4. Name suggestions (not applied)

| address | suggestion | confidence | why |
| --- | --- | --- | --- |
| 0x1FC840 | `StgTexture_Load` | high | loads LINKDATA BNS 0x58D + stage tex set, `"StgTexture.c"` |
| 0x1FC4D0 | `StgTexture_Free` | high | frees the SPR 0x760 regs and the resident file |
| 0x1FC720 / 0x1FC530 | `StgTexture_UploadAll` / `StgTexture_Upload` | medium | per entry: TIM2 upload, TEX0/TEX1 |
| 0x1FC430 | `StgTexture_SetTex` | high | A+D packet TEX1_1 / TEX0_1 |
| 0x1FEA60 / 0x1FE9B0 | `StgObj_Alloc` / `StgObj_Free` | medium | SPR 0x1D0..0x1DC buffers + bit array |
| 0x1FC9F0 / 0x1FCA30 / 0x1FCA60 | `StgBit_Set` / `StgBit_Test` / `StgBit_Clear` | high | 2 bits per object |
| 0x1FCAA0 / 0x1FCAD0 | `StgGrid_Get` / `StgGrid_Set` | medium | 25-int rows of node-list heads |
| 0x1071B0 | `Tim2_IsValid` | high | "TIM2" magic, version 4 |
| 0x102FD0 | `File_SetMode` | low | sets D_0043F4D8 if < 2, returns old |

## 5. Guide / tool defects found (and what was done)

1. **`rodata_range.py` counted extern-declared tables as emitted by C** (SeManager's int tables,
   ModelManager's float tables) and so proposed the whole unit range. Fixed: items the C file
   declares `extern` are listed as "keep it an extern" and do not decide the range.
2. **`rodata_range.py` said any data of one asm function is migrated** ("ok"); splat migrates
   only jump tables - StgTexture's float pair got its own `D_0037BB08.s` and the link failed
   (`undefined reference`). Fixed: non-jump-table data of an asm function is `INCLUDE`.
3. **Guide: `INCLUDE_RODATA` "not tried"** - it works (StgTexture). Guide section 5 updated.
4. **`func_00102FD0` prototype was wrong** (`void`, returns int) - fixed in `linkdata.h`.
5. Pitfall for agents: in this Bash tool, backslash escapes inside inline heredoc Python got
   unescaped once (a `\\b` became a literal backspace in `rodata_range.py`, fixed). Write
   scripts that contain backslashes with the Write tool.
6. Wanted: a `tools/check_all.sh` (run `mwcc_try.py --data` on every `src/*.c` in one
   container, print failures only) - I used `scratch_batch6/allcheck.sh` (~1 min for 30 units).
7. Still missing: a permuter for register-colouring residuals (both StgTexture parks), and a
   stack-slot explainer (0x1FDAA0, SeManager 0x245190).

## 6. Files

- New: `src/SeManager.c`, `src/ModelManager.c`, `src/StgTexture.c`,
  `nonmatching/SeManager/func_00245190.c`, `nonmatching/SeManager/func_00245560.c`,
  `nonmatching/StgTexture/func_001FCB90.c`, `nonmatching/StgTexture/func_001FDAA0.c`,
  `include/SeManager.h`, `include/tu_0017BFE0.h`, `include/HorseModel.h`,
  `include/ModelManager.h`, `include/SecretsScene.h`, this file.
- Changed: `config/units.csv` (3 rows), `include/types.h`, `include/model.h`,
  `include/linkdata.h`, `src/StateDemo.c`, `src/SecretsScene.c`, `src/HorseModel.c`,
  `src/FlagModel.c`, `src/im_main.c`, `src/StateInitialize.c`, `src/tu_0017BFE0.c`
  (declarations only), `tools/rodata_range.py`, `docs/decomp_guide.md`.
- Deleted: `staging/SeManager.c`, `staging/ModelManager.c`.
- Scratch (git-ignored): `scratch_batch6/` - `gen.py` assembles `src/StgTexture.c` from
  `head.c` + `fn/*.c` (+ `fn/*.asm.txt` comments) + `skel.c`; `park/`, `v*.c` variants,
  `allcheck.sh`, `order.py`, `promote_se.py`, `promote_mm.py`, `mknm.py`.
