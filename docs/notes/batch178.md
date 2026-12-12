# Batch 178 (harness only): tu_00346AD0 and tu_00348540 from scratch (staging)

## Summary

Two new units after tu_00343F40.c, written from scratch in `staging/` with the harness
(`tools/mwcc_try.py`), nothing promoted:

| unit | file | C (match) | parked | untried (asm) |
|---|---|---|---|---|
| tu_00346AD0 (0x346AD0-0x348540, 13 functions) | `staging/tu_00346AD0.c` | 10 | 1 (func_00346AF0 99.6%) | 2 large VU0: func_00346ED0, func_00347600 |
| tu_00348540 (0x348540-0x3498E0, 11 functions) | `staging/tu_00348540.c` | 9 | 1 (func_00348540 93.4%) | 1 large VU0: func_00348A30 |

Both files compile against the live `include/` (checked without `-I`), `--data` shows
nothing to compare (all data stays extern), `tools/rodata_range.py --staging`: no .rodata
for either. `tools/loop_guards.py --unit`: 0 guards for both. `tools/check_parked.sh`: both
parked files OK at their header scores.

What the units are: the second and third effect systems of the stage weather layer of
tu_00342260.c (its stage table D_0036F370 byte 1 / byte 2). tu_00346AD0 = 100 particles per
player falling in eight random directions (snow; kind D_0039C2F8 picks size, speed, area);
tu_00348540 = 120 drops per player in front of the camera (rain), drawn by its own VU1
microprogram as six quads each. Each has start (alloc per side), stop (free), step and draw,
called from tu_00342260.c's func_00343410 / 34B0 / 3530 / 35A0; func_00346AD0 / 6AE0 / 7440
are called from StgAmbient.c.

## tu_00346AD0

| function | size | result | runs | note |
|---|---|---|---|---|
| func_00346AD0 | 0x10 | MATCH | 1 | `return D_0039C2FC;` |
| func_00346AE0 | 0x10 | MATCH | 1 | |
| func_00346AF0 | 0x3E0 | PARKED 99.6% | 8 | particle init, see Parked |
| func_00346ED0 | 0x570 VU0 | untried | 0 | start; analysis below |
| func_00347440 | 0x130 | MATCH | 1 | |
| func_00347570 | 0x90 | MATCH | 1 | stop |
| func_00347600 | 0x530 VU0 | untried | 0 | step; analysis below |
| func_00347B30 | 0x100 | MATCH | 2 | `int i;` declared before the two block pointers |
| func_00347C30 | 0x50 | MATCH | 1 | VU1 microprogram D_0035BCA0 |
| func_00347C80 | 0x110 | MATCH | 1 | |
| func_00347D90 | 0xA0 | MATCH (static) | 2 | `m++` as statements, not in the argument |
| func_00347E30 | 0x220 | MATCH | 8 | see idioms 3 and 4 |
| func_00348050 | 0x4F0 | MATCH | 1 | draw; packet sequence as tu_00342260.c's func_00342A90 |

func_00347D90 must stay `static` (defined before func_00347E30): func_00347E30 keeps t3-t7
and f0 across the call.

## tu_00348540

| function | size | result | runs | note |
|---|---|---|---|---|
| func_00348540 | 0x3A0 | PARKED 93.4% | 7 | drop init, see Parked |
| func_003488E0 | 0xC0 | MATCH | 1 | start (k unused) |
| func_003489A0 | 0x90 | MATCH | 1 | stop |
| func_00348A30 | 0x540 VU0 | untried | 0 | step |
| func_00348F70 | 0xA0 | MATCH | 2 | `int i;` first, then the two pointers |
| func_00349010 | 0x50 | MATCH | 1 | VU1 microprogram D_0035C3A0 (twin of func_00347C30) |
| func_00349060 | 0x130 | MATCH | 2 | `vu0CopyVector(v++, &D_0036FBE0[i])` |
| func_00349190 | 0xD0 | MATCH | 1 | three matrices (twin of func_00347D90) |
| func_00349260 | 0x60 | MATCH (static) | 2 | `vu0CopyVector(q++, v)` |
| func_003492C0 | 0x2D0 | MATCH (static) | 1 | 120 DMA refs; MWCC unrolls 8x by itself; first parameter unused |
| func_00349590 | 0x350 | MATCH | 2 | `T348Mat m;` declared before `QVec d;`; `extern u64 D_00368BA0[]` |

func_00349260 and func_003492C0 must stay `static` and defined before func_00349590 (it keeps
t5-t7 across their calls).

## Parked

- **func_00346AF0** (`staging/nonmatching/tu_00346AD0/func_00346AF0.c`) 99.6%: only the
  order of `e = p` / `i = 0` before the first loop differs (the original copies e first).
  `for (e = p, i = 0; ...)` gives that order but swaps the second loop's registers. The
  `% 0xFFFF` rolls with `and` + divide check come out right by themselves (idiom 1).
  Pragma sweep: nothing.
- **func_00348540** (`staging/nonmatching/tu_00348540/func_00348540.c`) 93.4%: register
  numbering only (0xF4 divisor / &t swapped, the packet loop's j / counter swapped, the same
  e-before-i copy as func_00346AF0). 120 declaration orders, an inline packet writer, the roll
  in its own statement: nothing. Pragma sweep: nothing.

## Analysis of the untried large functions (for the next agent)

- **func_00346ED0(int k)**: `D_0039C2F8 = k;` dx = (FAA0[k].b - FAA0[k].a) / 65535 and dz
  likewise with D_0036FAB0 (the asm reads them through the labels D_0036FAA4 / D_0036FAB4 =
  `.b`); for i < 8: D_005F3400[i].x = FAA0[D_0039C2F8].a + dx * rnd (madd with a hoisted
  `adda` of 0), .y = 100.0f (stored as an int word 0x42C80000), .z = FAB0[...].a + dz * rnd,
  .w = 0; vu0Normalize in place. If D_0039C2F8 == 1: unit matrix, a Y rotation by
  0.6981317f (40 degrees; `vcallms 0x70` with vf16-19 = the matrix) of a local matrix, the
  first four directions multiplied by it (vmulax / vmadday / vmaddaz / vmaddw), then i = 4..7
  again with 20.0f added and FAA0 / FAB0 read at offset 0 (`%lo(D_0036FAA0)`, kind 1 is not
  folded in - check). Then f20 = kind 0 ? 3000.0f : 1000.0f; n = (D_004E2F70[0] & 2) ? 2 : 1;
  per side: D_0039C800[s] = func_00102D80(0x10, 0x12C0), D_0039C810[s] =
  func_00102D80(0x10, 0xCC0), func_00346AF0(D_0039C800[s], v0, D_0039C2F8, f20); then
  D_0039C7F8[0..1] = 0.
- **func_00347600(f32 t)**: per side with particles: the camera (`D_004E2F70[0] & 0x100000`
  ? `D_0058D380[0]` + s : `&D_004C4130[s]`), v = at + (at - eye), func_00191510(&xz, &v), a
  ray test (T346Ray {&at, &v, 0, 30.0f, 100.0f}, func_001FB4C0) and func_0018C5C0 /
  func_00190910(.., 0x100) set the roof flag D_0039C7F8[s]; the ground height is
  func_001DF460(s)->y under a roof, else func_003433F0(&eye) (returns f32, see Prototypes);
  each particle: b += D_005F3400[i % 8] * (t * f24 * D_0036FA90[kind].a); wrap a.x / a.z /
  b.x / b.z into [c - h, c + h] around eye + range * normalized(d.x, 0, d.z) with
  `if (x < lo) x += range; else if (!(x <= hi)) x -= range;`; a.y = y - 1200; when
  `!(b.y <= 1200.0f + f20)`: respawn (copy a to b, f20 = b.y) and step the fade counter f2C
  (roof: down to -2; split-screen camera flag: up to f28; else = f28).
- **func_00348A30(f32 t)**: the drops' step (reads D_0039C820 / D_0039C828, D_004C4130,
  D_0058D380, D_004E2F70); not analysed.

## New idioms

1. **`% 0xFFFF` after `& 0xFFFF` in a loop gives `and` with a register + the divide check**
   (`bnez rM; divu; break 7`, the only two functions of the game with it: 0x346AF0,
   0x348540): the inline rand `(seed >> 16) & 0xFFFF` then `% 0xFFFF`; in a loop MWCC keeps
   0xFFFF in one register for both and no longer knows the divisor is non-zero. Single rolls
   in small test functions gave `andi` and no check (also with `static const` / local
   divisors), so it needs the full loop; `% 0xF4` stays a plain `divu`.
2. **Pointer increment in a vu0 copy argument vs as a statement**: `vu0CopyVector(v++, src)`
   = the original's "old pointer copied to another register, pointer stepped, then lq / sq"
   (func_00349060, func_00349260); an `addiu` of the pointer after the copy = `m++;` as its
   own statement (func_00347D90, against MotionManager.c's in-argument form).
3. **A block-local pointer for a loop's table entry** (`QVec *o = &D_0039C818[i];
   vu0ScaleVector(&t, o, f);`) fixed which of a0 / a1 hold the stack addresses and the loop
   registers in func_00347E30 (81.5% -> 89.6% by declaration order, -> MATCH by this).
4. **An inline function's arguments are computed before its body**: the DMA-tag inline
   `t346_dma(w0, w1)` / `t348_dma` puts the address computation (with its SPR 0x150 read)
   before the SPR 0x158 read (func_00347E30, func_003492C0); the PKTDMA macro reads 0x158
   first.
5. **A field of a fixed global record read in a loop**: `((T *)D_004C4130)->eye.y` hoists
   the whole address (lui + addiu, 57%); the original hoists only the `lui` and loads
   `%lo(D_004C42F4)` - written as the asm's own label `extern f32 D_004C42F4[]` (defined in
   `asm/data/bss.bss.s`; tu_0025CDA0's asm uses it too). Used only in the parked
   func_00348540.
6. **A 0x30-stride packet array is not strength-reduced as `q->e[i]`** (sll / addu per
   store, 83.6%); a `T348Ent *` stepped per iteration gives the original's IV.
7. **Float constants of a roll**: `(r / 65535.0f) * (rand() % 0xFFFF) - 0.5f * r` written
   inline (func_00346AF0: div.s hoisted) and with constants `(1000.0f / 65535.0f) * ... -
   500.0f` (func_00348540: folded to 0x3C7A00FA) are the same source shape.

## Prototypes

The callers' declarations (src/tu_00342260.c lines 58-66, src/StgAmbient.c lines 128-130)
all agree with the definitions: func_003488E0(int k) (k unused), func_003489A0(void),
func_00348A30(f32 t), func_00349590(int), func_00346ED0(int k), func_00347570(void),
func_00347600(f32 t), func_00348050(int), int func_00346AD0(void), func_00346AE0(int),
func_00347440(void). src/tu_00343F40.c declares none of these units' functions (only its own
func_00346020-00346750).

One difference outside these units: **func_003433F0** (tu_00342260.c, C) is declared and
defined there as `void func_003433F0(void *p) { func_001FA700(p); }`, but func_00347600 uses
its $f0 after the call - it returns func_001FA700's float. `staging/tu_00346AD0.c` declares
`f32 func_003433F0(void *p);` (used only by the untried func_00347600). At promotion: make
tu_00342260.c's definition `f32 ... { return func_001FA700(p); }` if that keeps its code
(`tools/harness_all.py`), else a local declaration in tu_00346AD0.c.

## Promotion list: tu_00346AD0

- `config/units.csv` row after tu_00343F40: `tu_00346AD0,c,0x346AD0-0x348540,,,`
  (no .rodata; .data / .sdata / .sbss / .bss stay extern in the C file).
- `staging/tu_00346AD0.c` -> `src/tu_00346AD0.c`; the parked file
  `staging/nonmatching/tu_00346AD0/func_00346AF0.c` -> `nonmatching/tu_00346AD0/`.
- func_00347D90 is `static` (needed, see above).
- `extern T346Rng D_0036FA90[2]` with its size (the parked func_00346AF0 needs it; the
  matched functions do not care).
- Types: T346Pt (0x30), T346Pkt (0x660), T346Mat, T346Cam (= tu_001DEA00.c's TdeCam layout
  at 0xC0 / 0x100 / 0x140 / 0x1C0 / 0x1D0), T346Rng, T346Ray (= tu_00161620.c's T161Ray).
  T346Cam / T346Ray could move to a shared header later; nothing needs it now.

## Promotion list: tu_00348540

- `config/units.csv` row after the one above: `tu_00348540,c,0x348540-0x3498E0,,,`.
- `staging/tu_00348540.c` -> `src/tu_00348540.c`; the parked file
  `staging/nonmatching/tu_00348540/func_00348540.c` -> `nonmatching/tu_00348540/`.
- func_00349260 and func_003492C0 are `static` (needed).
- `extern u64 D_00368BA0[]` (an array: a scalar u64 is read gp-relative); it lies in
  effect.c's .data row (0x364B20-0x368D90), no C file names it yet.
- `extern f32 D_004C42F4[]` (asm label, see idiom 5) is only for the parked function.

## Unit boundary: tu_00346AD0

- **Start 0x346AD0 (after tu_00343F40.c)**: no call either way (`tools/users.py`: the 13
  functions are called only from tu_00342260.c, StgAmbient.c and this unit; this unit calls
  nothing in tu_00343F40). tu_00343F40 has no .sdata / .sbss / .bss rows; its .data
  0x36F610-0x36FA90 is followed by this unit's 0x36FA90-0x36FBE0 (text order); no symbol of
  either range is used by the other (grep of `asm/` and `src/`: this unit's data symbols
  appear only in `asm/data/*` and this unit's asm). No static callee across, no reverse
  order. -> separate units, the start stays.
- **End 0x348540 (before tu_00348540)**: no call either way; every section has its own row
  in text order (.data FA90 / FBE0, .sbss 7F8 / 820; .sdata and .bss only this unit); no
  shared symbol. The two units are twins in structure (start / stop / step / draw, the same
  rand inline, the same packet shapes), which suggests one author, not one file. -> separate
  units, the boundary stays.
- Note: this unit's .sbss holds an 8-byte slot no code references (0x39C808, inside the
  splitter's 0x10-byte D_0039C800).

## Unit boundary: tu_00348540

- **Start 0x348540**: as above.
- **End 0x3498E0 (before tu_003498E0, asm, 3 functions)**: no call either way
  (tu_003498E0's functions are called from tu_001E2F60); tu_003498E0 uses its .rodata
  0x3996B0-0x399714, D_0039C4C0 and D_00377170 only, none of this unit's data; this unit has
  no .rodata. -> the end stays (the file map's low-confidence text row is consistent).
- **The file map's .sbss row is one item too long**: 0x39C820-0x39C844 includes D_0039C840,
  which tu_0034B300 (asm) and StatePreBattle.c use (`extern void *D_0039C840; /* .sbss
  (tu_0034B300) */`) and this unit never does. This unit's .sbss is 0x39C820-0x39C838 plus an
  unreferenced 8-byte slot 0x39C838-0x39C840 (the same pattern as tu_00346AD0's 0x39C808).
  It matters only if the .sbss is ever defined in C; with the data extern the row can stay.

## What remains

- func_00346ED0, func_00347600, func_00348A30 (large VU0, untried; analysis above).
- func_00346AF0 (99.6%) and func_00348540 (93.4%) parked: register order only.

## For the next review

- Boundary: no change proposed for the text rows; one file-map correction suggested for the
  .sbss row of tu_00348540 (end 0x39C840 instead of 0x39C844).
- func_003433F0's return type in tu_00342260.c (see Prototypes).
- Idioms 1, 2, 5 and 6 are candidates for guide §6.
