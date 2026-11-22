# Batch 24 - Field.c, 16 never-attempted functions (real build) + the 0x152DA0 wrap fix

[V] = verified (harness / build), [I] = inference.

## Field.c [V]

16 attempted (the 16 smallest never-attempted, ascending), **14 MATCH** (`--data`, no data
items: the C still emits no rodata, every table is an extern), 2 parked. Full build OK after
each group and at the end. Field: 16 -> **30 / 50** functions, 912 -> **4,032 / 15,952** bytes.

| addr | size | VU0 | result | runs | data used / notes |
| --- | --- | --- | --- | --- | --- |
| 0x18FA10 | 0x70 | no | MATCH | 1 | `FldQ` on the stack + `func_0018F590`, copy `*from` on 0 |
| 0x18CB40 | 0x80 | no | MATCH | 1 | frees the 5 objects (mode 2) or the current one |
| 0x18D3F0 | 0x90 | no | MATCH | 3 | key hash (now `static`); 64-bit halves idiom |
| 0x18D840 | 0xA0 | no | **parked 86.8 %** | 7 | scheduling only: id increment placed early (below) |
| 0x18DD90 | 0xA0 | no | MATCH | 5 | `opt_propagation off` + outer if/do-while |
| 0x18F050 | 0xA0 | no | MATCH | 3 | `StageHdr *h = D_0039C4E8;` declared first |
| 0x18FAC0 | 0xA0 | no | MATCH | 3 | `D_003775E0[bit]` (extern, shared with tu_00236970) |
| 0x18F2C0 | 0xB0 | no | MATCH | 3 | `int z = !(on != 0); if (z)` |
| 0x18CC10 | 0xC0 | no | MATCH | 1 | splits a `FldPack` (count + offsets) into `FldPart`s |
| 0x18F370 | 0xC0 | no | **parked 83.3 %** | 5 | field read three times (below) |
| 0x18FB90 | 0x110 | no | MATCH | 3 | `stg_dd()` (D_004E2DDC) + `fb_ok()` inline |
| 0x190220 | 0x130 | no | MATCH | 4 | `D_003772E0` / `D_00377300` (Field.h), calls ObjAction 0x2BA170 |
| 0x18E5C0 | 0x140 | no | MATCH | 1 | externs `D_0039BE40/60`, `D_0039B550` (u8), `D_00370030`, `D_0036FF30` (`StageHdrEnt *`) |
| 0x18F430 | 0x140 | no | MATCH | 2 | bound in a local -> 8x unrolled loop |
| 0x18F8A0 | 0x140 | no | MATCH | 3 | `(tbl + ia * f54)[ib] & 0xFFF` |
| 0x18D560 | 0x160 | no | MATCH | 3 | hash lookup + LRU move; needs static 0x18D3F0 / 0x18D480 |

Runs (a whole-file or `--variants` run counted once for every function it served): about 33
compile-compare runs (plus ~9 re-runs only to print a diff) for 3,120 matched bytes -> **about
95 B per run** (74 B per harness call). Group 1 (8 functions, 0x70-0xB0): 7 matched, 1,040 B;
group 2 (8 functions, 0xC0-0x160): 7 matched, 2,080 B - both drafted whole, then one
`--variants` file per differing function per round.

### Parked

- `nonmatching/Field/func_0018D840.c` (0xA0, 86.8 %, 7 bad): node-list reset. `opt_propagation
  off` + `n = 0x40; while (--n > 0)` gives the unfolded count and the rolled loop exactly, `u8
  id, n; FldNode *p;` the colouring; the original increments `id` after the `n` decrement and
  every source order tried schedules it right after the store (scheduling-only).
- `nonmatching/Field/func_0018F370.c` (0xC0, 83.3 %, 8 bad): the original loads `e->f10` for the
  test, again for the `|=`, and a third time through an early `addiu a1, a2, 0x10`; plain C
  CSEs the first two. Volatile casts give the three loads but not the separate pointer
  (field-read-twice pattern).
- Untouched: 0x18D8E0 (VU0, 96.6 %).

### Static callees

`func_0018D3F0` and `func_0018D480` are now `static` (0x18D560 keeps t0-t4 / a2 / a3 live across
both calls). `tools/refs.py`: 0x18D3F0 is called by 0x18D560 and the asm 0x18D6C0 (links against
the local symbol, OK line), 0x18D480 only by 0x18D560. Both still MATCH.

### Types (Field-local unless noted)

- `fld_cell(h, c)`: the 32 x 32 grid `h->f4` of pointers into the `h->f50` records; c = (u8 x,
  u8 z); the exact form is in guide section 6 (Field block). Used by 6 C functions now.
- `FldCell` (0x80, the `h->f54` records at `h->f50`): `f0` -> `FldInfo` (`f0` default flags,
  `f6` u16 cell pair, `f9` u8), `f10` flags (0x40, 0x1000000, 0x2000000), `f18[]` bit bytes.
- `FldNode` (0x20, 0x40 of them at `h->f100`): a hash table (`h->f104`: 0x57 chain heads, `fC`
  chain link) with an LRU list (`fD` next, `f4` = the byte holding this node's index, `h->f109`
  tail, `h->f108` head [I]); `f8` hash, `fE` bits 0-2 (used / key flag / result), `f10` / `f18`
  the two 64-bit key words (`Key18D480` points at them).
- `FldPack` { u32 n; u32 ofs[]; } / `FldPart` { u8 *p; u32 size; } (0x18CC10).
- `FLD_TBL(h, i)` = `((u16 **)&h->f8)[i]`: `StageHdr.f8` is the first of an array of u16 tables
  (0x18F8A0) - kept as a cast because 0x18D1D0 frees `h->f8` as a plain pointer.

### Header changes (every `src/*.c` and, read-only, `staging/MotionManager.c` re-run with `--data` after each: no failure)

- `types.h` `StageHdr`: `f54` (u8), `f108`, `f109` (u8) named in the padding; comments on `f4`,
  `f50`, `f100`. No layout change.
- `ObjAction.h`: `func_002B9E70(u8 *)`, `func_002B9FC0(void)`, `func_002BA170(int, u8 *, u8 *,
  QVec *, f32 *)`; now includes `types.h`. `src/ObjAction.c`: `typedef QVec OaVec;` (was an
  identical anonymous struct, so the header prototype and the definition agree) - ObjAction.c
  still all MATCH with data OK.
- `Field.h`: `extern const int D_003772E0[8]`, `D_00377300[8]` (moved out of StgTexture.c, which
  now includes Field.h; StgTexture still all MATCH).
- `staging/MotionManager.c`: not affected by the Field header changes (35/35, later 38/38 as the
  other agent progressed).

### What remains in Field (20 functions, 11,920 bytes)

- Parked: 0x18D8E0 (VU0, 96.6 %), 0x18D840 (86.8 %), 0x18F370 (83.3 %).
- Never attempted (17), ascending: 0x18D6C0 0x180 (hash insert? uses static 0x18D3F0),
  0x18C9A0 0x1A0, 0x18E410 / 0x18EA70 / 0x1905D0 0x1B0, 0x18D230 0x1C0, 0x18CCD0 / 0x18F0F0
  0x1D0, 0x18EC20 0x1F0, 0x18EE10 0x200, 0x190350 0x250, 0x18FCA0 0x260 (FPU), 0x18CF00 0x2D0
  (FPU), 0x18F590 0x310, 0x18FF00 0x320, 0x18E700 0x370, 0x18DE30 0x5E0.
- Field `.rodata` 0x377320-0x3775E8 still not owned (no C literal / jump table yet).

## tu_00151020 0x152DA0 wrap fix (coordinator request) [V]

- `staging/fixes/tu_00151020__func_00152DA0.c` applied in place of the `INCLUDE_ASM` line:
  `mwcc_try.py src/tu_00151020.c --data` 59/59, `.rodata size 0x38` data OK; full build OK.
  Deleted `nonmatching/tu_00151020/func_00152DA0.c`, the fix file and `staging/fixes/`.
- `wrap_h` NOT moved to `include/vu0.h`: with it there, `staging/MotionManager.c` (which defines
  its own `wrap_h`) fails to compile ("object 'wrap_h(float)' redefined"). tu_00151020.c itself
  still matched with the vu0.h copy. Reverted vu0.h; the unit keeps its local copy with a note.
  Move it when MotionManager's copy goes.
- Guide section 6: the angle-wrap entry split into `wrap_h` (straight-line) / `wrap_pi` (in-loop)
  with the spelling rule and the full-ternary fallback.

## Guide changes

- Section 6: new "Field (batch 24)" block (10 idioms), angle-wrap entry rewritten.
- Section 4 headers table: ObjAction.h / Field.h / StageHdr batch-24 entries.
- No guide defect found in the procedure itself.
