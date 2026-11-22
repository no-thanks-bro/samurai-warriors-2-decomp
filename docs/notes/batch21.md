# Batch 21 - MotionManager.c, 12 smallest never-attempted functions (harness only)

Working copy: `staging/MotionManager.c` (copied once from `src/MotionManager.c`, which is
unchanged). [V] = verified with the harness / asm, [I] = inference.

## 1. Result [V]

`tools/dk.sh python3 tools/mwcc_try.py staging/MotionManager.c --short --data` ->
`23/23 match`, exit 0, every line `MATCH` (no `MATCH*`), no `data` lines (the unit's C emits no
data objects: nothing to compare, nothing owned).

Unit: before 12 functions / 4,048 bytes (10.0 %), now **23 / 50 functions, 5,568 of 40,384 bytes
(13.8 %)**; gain 11 functions, 1,520 bytes (0x5F0). One parked (0x17A840, blocked by 0x17A530).

| address | size | VU0 | result | runs | notes |
| --- | --- | --- | --- | --- | --- |
| 0x17B140 | 0x30 | no | MATCH | 1 | `return func_001C5E00(i) != 0xFFFF;` (callee declared `u16`) |
| 0x17A7F0 | 0x50 | no | MATCH | 1 | clears `MmObj50` (f0, f4, four Vecs) field by field |
| 0x17A840 | 0x50 | no | parked 22.7 % | 2 | static-callee clobber set - see section 3 |
| 0x177C30 | 0x80 | no | MATCH | 1 | 6 calls, `D_0039C4C0 = 0`, two bitfield clears |
| 0x179BE0 | 0x80 | no | MATCH | 3 | loop over 143 Chara; declaration order `Chara *c; int i;` |
| 0x17ACE0 | 0x80 | no | MATCH | 1 | `void **const r = D_004C7830;` for `r[0]`, `r[2]` |
| 0x177990 | 0x90 | no | MATCH | 1 | same tail as 0x177C30 |
| 0x17AD60 | 0x90 | no | MATCH | 1 | 62 records of 0xD0, `for (i = 0, r = D; ...)` |
| 0x1776A0 | 0xB0 | no | MATCH | 1 | effect-pool slot search, returns `Eff *` |
| 0x1798F0 | 0xB0 | no | MATCH | 2 | `u32 i;` declared before `int k = f();` |
| 0x17B090 | 0xB0 | no | MATCH | 3 | two pointer IVs on one array (variants) |
| 0x17AA40 | 0xC0 | no | MATCH | 3 | parameter reused as walking pointer; `MdlObj20 *m; u32 i;` |

Helpers used: none from `vu0.h` (none of the 12 uses COP2). No new helpers. No data owned (no
float literals, no jump tables, no strings).

Runs: 8 compile-compare runs after the baseline (4 full-file, 3 `--variants`, 1 scratch test) ->
1,520 bytes / 8 = **190 bytes per run**. 7 of the 11 matched at the first compile.

Not attempted (scope cap): everything else, next by size 0x17AB00 (0xC0), 0x179AD0 (0x110),
0x173DA0 (0x110), 0x172CD0 (0x100), 0x17ADF0 (0x100), 0x17A950 (0xF0), 0x1799A0 (0x130).

## 2. New idioms

1. **`if (n) for (i = 0; i < n; i++)` gives the doubled `beqz`** (test, then the loop guard on the
   same register, `daddu s1,zero,zero` in the second delay slot) - plain C, no pragma (0x1798F0):
   ```c
   if (D_0039C4B8) { for (i = 0; i < D_0039C4B8; i++) { Chara *c = D_00484310[i]; ... } }
   ```
2. **Two registers walking one array, increments `addiu s1; bnez; addiu s0` (delay slot)**: either
   two pointer IVs or pointer + index with the increments swapped matched (0x17B090); `i++, r++`
   with the index form for the body gave the second increment before the `bnez`:
   ```c
   for (i = 0, r = D, q = D; i < 0x3E; i++, r++, q++) if (!f(i) && !r->b50_0 && r->f0) { free(q->f0); q->f0 = 0; ... }
   /* also MATCH: for (i = 0, r = D; i < 0x3E; r++, i++) { ... D[i].f0 ... } */
   ```
3. **Parameter reused as the walking pointer**: `daddu s3,a0` then `addiu s3,s3,4` and the loop's
   `addiu s3,s3,4` = the parameter itself is incremented (`s->f4 = *d++; ... for (...; d++)`);
   a separate `e = d + 1` local takes another s-register (0x17AA40).
4. **Loop IV declaration order matters without initialisers too**: `Chara *c; int i;` (pointer
   declared first -> s1) fixed a swapped s0/s1 pair in 0x179BE0 and `MdlObj20 *m; u32 i;` in
   0x17AA40 (guide 6: "declared first = higher s-register"; the "only with initialisers" note
   from 0x156AF0 does not hold for loop variables). `for (c = D, i = 0; ...)` did not change it.
5. **`andi tX, $zero, 1` + `or` in a bitfield store is just `b = 0` on an `s8 : 1` field** - plain
   `D_004C4360.b0 = 0; D_004C45A0.b0 = 0;` gives it, one shared `t0` for both stores (0x177C30 /
   0x177990); not a sign of an inline helper with a parameter.
6. **`andi 0xFFFF; xori 0xFFFF; sltu v0,zero,v0` after a call** = `return f(i) != 0xFFFF;` with
   `u16 f(int)` (the callee ends in `lhu`, no mask; the caller re-masks the u16 result, 0x17B140).

## 3. Parked

- **0x17A840** (`#if 0` under its `INCLUDE_ASM` line in the staging file): 22.7 %, 18 bad, but the
  instruction stream is identical except `s0` vs `t1` (plus the `sq s0` save / bigger frame): the
  original keeps `p` in **t1** across both `func_0017A530` calls = it knew the clobber set of a
  **static C** `func_0017A530`. Pattern: register colouring from a static callee that is still
  asm. Proven in `scratch_batch21/mm_test.c`: with the parked 98.3 % C of 0x17A530 (from
  `nonmatching/MotionManager/func_0017A530.c`) pasted in as `static void func_0017A530(v) Vec *v;`
  before it, 0x17A840 MATCHES unchanged and 0x17A890 still matches (24/25, only 0x17A530's
  3 `b join` lines differ). Unpark both together once 0x17A530 is solved.

## 4. New struct fields / prototypes [V offsets, I meanings]

- `Eff` (0xC0, pool `D_004BD2F0`, b8C_0 / b8C_2 bits): copied from tu_00151020.c (same layout);
  `Eff *func_001776A0(void)` = take the next free pool slot (b8C_2 = busy; b8C_0 set -> release
  with `func_001B4A30(Eff *)` first; Bullet.c defines that one with `Bullet *`).
  `extern u32 D_0039C4BC;` (.sbss) = pool cursor 0..0x3F.
- `MmFlags { s8 b0 : 1; s8 b1 : 1; u8 pad[15]; }` for `D_004C4360` and `D_004C45A0` (= SecretsScene.c
  `Flags4C4360`, plus `b0`).
- `MmObj50` (0x50): `int f0, f4; pad 8; Vec v10, v20, v30, v40;` - f0 = f4 = arg, v10 / v30 random
  directions (0x17A840), all cleared by 0x17A7F0. [I] 0x17A890's `MmVec` arguments may be its members.
- `MmSet` (0x10): `u8 *f0` data block (u32 n, u32 ofs[n]), `u32 f4` n, `MdlObj20 *f8` (n x 0x20 from
  `func_00102D00(n * 32)`), `s8 bC_0 : 1` ready. `int func_0017AA40(u32 *d, MmSet *s)` returns 1;
  each entry: `func_00147B70(m); func_00147B90(s->f0 + (ofs & ~3), m);`. `MdlObj20` copied from
  ModelManager.c.
- `MmRec` (0xD0) x 62 at `D_004C45D0`: `void *f0, *f4` buffers (freed with `func_00102E90`), `s8 b1C_0`,
  `u8 f40[0x10]` (`func_0015FD30(r->f40)`), `s8 b50_0`. `D_004C7830` (= D_004C45D0 + 62 * 0xD0) is
  read as `void *[]`, `[0]` and `[2]` freed; `D_004C45B0` passed to `func_00147D30`. [I] 45A0 / 45B0
  / 45D0 / 7830 are probably one big object; kept as separate symbols like the asm.
- Globals: `Chara *D_00484310[]` (.bss, 16 pointers right before D_00484350), `u32 D_0039C4B8`
  (.sbss, their count), `int D_0039C4C8` (.sbss, also in tu_00151020.c), `int D_0039BF80` (.sdata).
- Prototypes: `u16 func_001C5E00(int)`, `int func_001C5E60(int)`, `void func_0017AB00(int)`,
  `void func_001652F0(Chara *)`, `void func_002F3B80(Chara *)`, `void func_00168AD0(Chara *, int)`,
  `void func_00150080(void *cam)`, `void func_001501D0(void)`, `void func_001504B0(int)`,
  `void func_00147D30(void *)`, `void func_0015FD30(void *)`, `int func_001FA4E0(void)` (SecretsScene.c).
- **Header defect [V from the asm of 0x118950]**: types.h declares `void func_00118950(void *p, int c,
  u32 n)` "fill memory", but a1 is the byte COUNT (`sltiu a1, 0x10`, loop `sltu a3, a1`) and a2 the
  fill BYTE (`sb a2`): the prototype should be `void func_00118950(void *p, u32 n, int c)`. 0x17AD60
  calls it as `func_00118950(r, 0xD0, 0)` (clear the record); the code is the same either way.

## 5. What remains

27 functions in asm: 0x17A530 + 0x17A840 parked (unpark together), 25 never attempted, the
biggest VU0 ones (0x174ED0 0x1AD0, 0x1718D0 0xEC0, 0x174150 0xD80, 0x1769A0 0xD00, 0x178CC0
0xC30, 0x173380 0x890, 0x172790 0x540) and mid-size non-VU0 ones (0x172DD0 0x5B0, 0x177CB0
0x590, 0x178440 0x660, 0x177750 0x240, 0x177A20 0x210, 0x178240 / 0x178AA0 0x200, 0x17A020
0x1D0, 0x17AEF0 0x1A0, 0x179EC0 0x160, 0x1799A0 0x130, 0x17ABC0 0x120, 0x179AD0 / 0x173DA0
0x110, 0x172CD0 / 0x17ADF0 0x100, 0x17A950 0xF0, 0x17AB00 0xC0).

## 6. For promotion

- The staging file can replace `src/MotionManager.c` as is (same INCLUDE_ASM paths, every new
  function tagged `//@ func_X 0xaddr`). No function became `static` in this batch; no order
  constraints added. Existing ones unchanged (0x179C60 / 0x179CE0 / 0x179D50 static before
  0x17A1F0).
- When 0x17A530 is matched: make it `static` (K&R definition, keep it before 0x17A840 and
  0x17A890) and unpark 0x17A840 from its `#if 0` block (proven to match then).
- Shared-header candidates: `Eff` + `extern Eff D_004BD2F0[]` (duplicated in tu_00151020.c), the
  bitfield type of `D_004C4360` / `D_004C45A0` (SecretsScene.c has `Flags4C4360`), `MdlObj20`
  (ModelManager.c), `D_0039C4C8` (tu_00151020.c), `func_001FA4E0`, and the corrected
  `func_00118950` prototype. Local declarations that repeat `include/linkdata.h`
  (`func_00102D00`, `func_00102E90`) can go once linkdata.h is included.
- Rodata: the C emits none; nothing is shared with functions still in asm.
