# Batch 29 - batch 26 review (Job A) + Field.c, 8 never-attempted functions (real build)

[V] = verified (harness / build), [I] = inference. Job A (batch 26's leftovers and the header
moves) is written up in `docs/notes/batch26.md` section 3.

## Field.c [V]

8 attempted (the 8 smallest never-attempted, ascending; 0x18D6C0 / 0x18EA70 were already
matched by batch 26), **6 MATCH** (`--data`, no data items: the C still emits no rodata, so no
rodata range), 2 parked. Full build OK after each group and at the end. Field: 32 -> **38 / 50**,
4,848 -> **7,952 / 15,952** bytes. Stopped at 8 (context), before 0x18CF00.

| addr | size | result | runs | data used / notes |
| --- | --- | --- | --- | --- |
| 0x1905D0 | 0x1B0 | MATCH | 2 | timer flag on the stack (`func_00102330(0x75300, func_00191540, &done)`), `tm_ok()` inline; StageHdr f56 / f57 / fA0 / fF0 |
| 0x18D230 | 0x1C0 | **parked 36.0 %** | 6 | register colouring of an 8x-unrolled loop (below) |
| 0x18F0F0 | 0x1D0 | **parked 93.9 %** | 5 | a local read twice (below); `D_003772E0` / `D_00377300` (Field.h) |
| 0x18CCD0 | 0x1D0 | MATCH | 2 | `opt_propagation off` + if/do-while; `D_004E2F7C` (types.h), `func_003525B0` (local decl.), `fld_rec()` u8-index inline |
| 0x18EC20 | 0x1F0 | MATCH | 2 | `D_0039C4E8->f10C[(u32)i]` (the i * 12 recomputed, not the IV); `D_0058DBA0`; calls 0x18F010 (now returns int) and 0x18EA70(r) |
| 0x18EE10 | 0x200 | MATCH | 1 | 0x18EC20 with `!(e->fA & 0x40)` and func_0018F0F0 |
| 0x190350 | 0x250 | MATCH | 3 | `opt_propagation off`; n reused as the counter, byte-offset local; `fb_ok()`, `fld_rand()` (SPR 0x15C LCG) |
| 0x18FCA0 | 0x260 | MATCH | 2 | volatile `abs.s` inline; `D_004E2F70` (types.h), `D_003772E0` / `D_00377300`; calls RelayCamera.c `func_00343BA0` |

Runs: 19 harness compile runs (5 whole-file, 14 `--variants`; plus ~4 re-runs only to print a
diff) for 3,104 matched bytes -> **about 163 B per run** (per function-attributed run, 23 in all:
135 B).

### Parked

- `nonmatching/Field/func_0018F0F0.c` (0x1D0, 93.9 %, 7 bad), **a local read twice**: in
  `fld_cell(h, c)` the original re-reads `c[1]` from the stack (`lbu a0, 0x2D(sp)`) although it is
  still in a1 from the `n[1]` sum, while `c[0]` is reused; ours reuses both. Fixed on the way:
  `opt_rebuildconditionals off` + `if (!(fl & 1)) d = 0; else d = 2;`, `return s ? r : !(r != 0);`.
- `nonmatching/Field/func_0018D230.c` (0x1C0, 36.0 %, 77 bad), **register colouring of an
  8x-unrolled loop**: the second loop and the epilogue match; in the unrolled first loop the
  original has n a0, i a2, n-8 v1, the h-based pointer IV a1 with its increment computed early
  into v0 (`addiu v0, a1, 0x20` ... `daddu a1, v0` in the delay slot); ours n v1, i a1, p a0
  incremented in place. `if (n != 0) for (...)` moves `i = 0` after the guard (the plain `for`
  hoists it to the function entry) but duplicates the guard. 6 runs of forms, listed in the file.

### Types (Field-local unless noted)

- `include/types.h` `StageHdr` (names only, layout unchanged): `f10[0x10][4]` (f55 (record
  index, byte) pairs), `f55`, `f57`, `f5C` (16-byte entries), `fA0[0x50]` (bit array) + `fF0`
  (current bit; tu_00236970 `func_002383B0` / `func_00238780`), `fF9` (count).
- `FldInfo` is the 0x40-byte record of the file part (`FldPart.p`, `size >> 6` records): `f4`
  (u16 cell pair), `f8` (pair slot, 0xFF none), `f10[8]`, `f1E` (u16), `f28[8]` = `FldBits`
  { `k : 6` camera index, `b6 : 1` look from the far cell, `b7 : 1` }.
- `FldCell`: `f4` (`h->f5C + f0->f1E * 16`), `f14[3]` (cleared), `f17`.
- Prototypes now: `int func_0018F010(u8 *)`, `int func_0018F0F0(u8 *)`, `int func_0018FF00(u8
  *c, int j, u8 kind)`, `void func_0018FCA0(u8 *c, int j)` (0x18FCA0 compares a1 with 4 as int),
  `int func_0018FB90(u8 *, int, u8)` (still MATCH), `void func_00190220(...)` forward-declared.
- Local in Field.c: `SPR()` (not moved: waits for effect.c's promotion), `fld_rand()`,
  `fld_fabs()`, `tm_ok()`, `fld_rec()`, the timer prototypes `func_00102330` / `func_00102310`,
  `func_00191540` (tu_00191540.c's own C function: only Field.c needs it), `func_00238780`,
  `func_002383B0`, `u8 *func_003525B0(int)` (ObjAction.c declares it the same, Stage.c as `int`:
  unify before moving).

### Header changes in Job B (every `src/*.c` and, read-only, `staging/effect.c` re-run with `--data`: no failure)

- New `include/RelayCamera.h`: `Vec4s` (moved out of RelayCamera.c) + `func_00343BA0`
  (RelayCamera.c 11/11 MATCH, data OK).
- `include/Field.h`: `void func_00190350(u8 kind)` (ObjAction.c dropped its extern and includes
  Field.h; 42/42 MATCH, data OK).

## New idioms (also in guide section 6, "Field (batch 29)")

- Same s-register for an allocation size and a later counter = one variable reused:
  `n = h->fF9; cells = alloc(n * 2); dirs = alloc(n); n = 0; ... dirs[n] = j; n++;`
- Under `opt_propagation off` a record-offset IV set with `daddu sN, zero, zero` = an explicit
  byte-offset local declared before the write pointer:
  `u32 off; u16 *w; ... off = 0; do { r = (FldCell *)((u8 *)h->f50 + off); ... off += 0x80; } while (...);`
- `sltu; xori 1` as a loop condition: `while (tm_ok(&done))`,
  `static inline int tm_ok(int *f) { int z = !(*f != 0); return z; }`.
- `opt_rebuildconditionals off` also for arms loading 0 / 2: `if (!(fl & 1)) d = 0; else d = 2;`.
- `abs.s` right after its `sub.s` = `__asm__ __volatile__("abs.s %0, %1" ...)`.
- A caller using `v0` after a `void` C function: make it return its callees' results (same bytes).
- A pointer field loaded right after the first field: initialise the local at its declaration.

## What remains in Field (12 functions, 8,000 bytes)

- Parked (7): 0x18D8E0 (VU0, 96.6 %), 0x18F0F0 (93.9 %), 0x18D840 (86.8 %), 0x18C9A0 (85.4 %),
  0x18F370 (83.3 %), 0x18E410 (73.6 %), 0x18D230 (36.0 %).
- Never attempted (5), ascending: 0x18CF00 0x2D0, 0x18F590 0x310, 0x18FF00 0x320, 0x18E700 0x370,
  0x18DE30 0x5E0.
- 0x18CF00 read but not drafted [I from the asm]: `func_0018CF00(StageHdr *h, void *buf, u32
  size)`: `h->f0 = buf`, `func_0018CC10(&parts, buf, size)` between two `func_00102FD0` calls,
  part setters `func_0018CEA0` / `CEE0` / `CEC0` (parts + 8 / + 0x18 / + 0x10), `func_0018CCD0(h,
  parts)`, then `n = f54 * f54`: `h->f8 = alloc(n * 4)` and `FLD_TBL(h, k) = FLD_TBL(h, 0) + n * k`
  for k = 1 (unfolded `slti 2` guard: `opt_propagation off`), `h->fF4 = alloc(0x14000)`, a
  3-entry table of 16-byte records at h + 0x70 {int used; s8 x, z; u8 idx; f32 x * 5000, z * 5000}
  filled from the records' f4 / f6 cell pairs, `h->f4 = alloc(0x1000)` = the 32 x 32 grid,
  `h->fF8 = count`, then func_0018DD90 / func_00238470 / func_0021DBE0.
- Field `.rodata` 0x377320-0x3775E8 still not owned (no C literal or jump table yet).
