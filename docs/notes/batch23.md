# Batch 23 - StateConfig.c promoted, Field.c started (real build)

[V] = verified (harness / build), [I] = inference.

## Job A - staging/StateConfig.c into the build [V]

- `staging/StateConfig.c` replaced `src/StateConfig.c` (13 -> 30 of 34 functions in C);
  `staging/StateConfig.c` deleted. The 4 parked functions stay `INCLUDE_ASM`; their `#if 0`
  attempts moved to `nonmatching/StateConfig/`, each self-contained (the unit's declaration
  block + the attempt; 0x1EC600 also carries a copy of the static `func_001EA430`). Scores
  re-measured with the new headers, all unchanged: 0x1EA8C0 82.1 % (33 bad), 0x1EAAB0 57.8 %
  (23 bad, file rewritten), 0x1EB700 98.6 % (6 bad), 0x1EC600 90.1 % (43 bad).
- Rodata: `config/units.csv` `StateConfig,c,0x1EA370-0x1EE660,0x37AFC0-0x37B110,,`.
  `rodata_range.py StateConfig` lists the 7 items `ok` but proposes 0x37AFC0-0x3890D8: it widens
  to `D_003890C8..D0`, labels inside the extern `D_003890C4` table (the known §5 defect) - dropped.
  The 0x37B0D0 table ends at 0x37B108; ending the range at the 16-byte boundary 0x37B110 builds OK.
- The static `func_001EA430` called from the asm `func_001EC600` links (local symbol) - OK line.
- Header moves (every `src/*.c` re-run with `--data`: no failure; `staging/MotionManager.c` also
  clean, read-only):
  - `types.h`: `D_0043FBEC` + `pad1_ok()` / `pad1_trig()` / `pad1_rep()` (after `pad_rep`);
    `Ent128` / `Big4E3090` / `D_004E3090` / `E3090(i)`; `func_001B5390`, `func_001B6640`,
    `func_00120820`; `func_00106170` / `func_00106210` / `func_001062E0` (removed from
    saveload.c, StateConfig.c, RelayCamera.c).
  - new `include/saveload.h`: `func_0031FD10`, `func_0031FDF0`, `int func_00322300`,
    `func_00322530`, `int func_00322ED0`, `func_00323100` (included by saveload.c,
    StateInitialize.c, StateConfig.c; StateInitialize's three externs removed).
  - `tu_0017BFE0.h`: `int func_0017C250(void)`.
  - Kept unit-local on purpose: the 0x2FCF30-family draw prototypes with `u8` parameters
    (only StateConfig uses them), `D_005F4200`, `D_00378680`.
  - Not moved (not in the list): StateInitialize.c's own `extern void func_001EAC80(void);`
    duplicates StateConfig.c's prototype (same type, harmless) - a `StateConfig.h` would fix it.
- Build after Job A: OK line; `ninja progress` **7.436 % (164,720 B; 671 / 4,974 functions)**,
  as expected.

## Job B - Field.c, 14 smallest never-attempted functions [V]

All 14 MATCH (`--data`, no data items: the C emits no rodata), full build OK.
Compile-compare runs: 2 (one `--data --short` over the whole file with all 14 drafted, one
`--variants` run of 5 forms for 0x18F9E0) -> **864 bytes / 2 runs = 432 B per run**.

| addr | size | VU0 | result | runs | data owned / notes |
| --- | --- | --- | --- | --- | --- |
| 0x1905B0 | 0x20 | no | MATCH | 1 | `func_001905D0(0x75300)` |
| 0x18CEC0 | 0x20 | no | MATCH | 1 | twin of 0x18CEA0 (`>> 4`, 0x60/0x64) |
| 0x18CEE0 | 0x20 | no | MATCH | 1 | twin (`>> 3`, 0x68/0x6C) |
| 0x18F570 | 0x20 | no | MATCH | 1 | `func_0018D840(D_0039C4E8)` |
| 0x18F9E0 | 0x30 | no | MATCH | 2 | `return 0xFFF;` for `addiu` (new idiom) |
| 0x18FB60 | 0x30 | no | MATCH | 1 | forwards to `func_0018FAC0(D_0039C4E8, ...)` |
| 0x18D4E0 | 0x40 | no | MATCH | 1 | allocs f100 (0x800) / f104 (0x57) |
| 0x18D520 | 0x40 | no | MATCH | 1 | frees f100 / f104 |
| 0x18F010 | 0x40 | no | MATCH | 1 | `p[0xA] & 0x40` selects func_0018F050 / 0F0 |
| 0x18FA80 | 0x40 | no | MATCH | 1 | builds a `FldQ` on the stack (sc_ubase.c calls it) |
| 0x18CBC0 | 0x50 | no | MATCH | 1 | `D_0039C4E8 = &D_004CA8D0[D_004E2FA8[0] % 5]` |
| 0x18D1D0 | 0x60 | no | MATCH | 1 | frees f8, fF4, f4, f50, f0 |
| 0x18D480 | 0x60 | no | MATCH | 1 | key compare; `((a ^ b) & 1) == 0` |
| 0x18C930 | 0x70 | no | MATCH | 1 | LINKDATA load, `extern char D_003775C0[]` ("Field.c") |

Field after the batch: 16 / 50 functions, 912 / 15,952 bytes.

### New idiom (also in guide §6)

- `addiu v0, zero, 0xFFF` for a clamped `u16` local = return the constant:
  ```c
  u16 r = func_0018F8A0(h, q);
  if (r > 0x100) return 0xFFF;      /* r = 0xFFF; -> daddiu; int r -> extra andi 0xFFFF */
  return r;
  ```

### Types / prototypes other units need

- `StageHdr` (types.h) is the 0x110-byte Field object (5 in `.bss` `D_004CA8D0`, current one in
  `D_0039C4E8`): added `void *f0, f4, f8, f50, fF4, f100, f104` (offsets [V], meanings [I]);
  `f54` (u8, read by func_0018F8A0) still inside `pad054`. ObjAction and every other unit still
  match.
- New `include/Field.h`: `u16 func_0018FA80(s8 *from, s8 *to, int flag)` (moved from sc_ubase.c).
- Field-local: `FldQ { int f0; u16 a; u16 b; }` (query block: f0 + two (s8 x, s8 z) cells copied
  as u16), prototypes `int func_0018F8A0(StageHdr *, FldQ *)` (returns `lhu & 0xFFF`, int),
  `int func_0018F590(StageHdr *, FldQ *, s8 *, int)`, `int func_0018FAC0(StageHdr *, s8 *, int,
  int)`, `func_0018CF00(void *, void *buf, u32 size)`.

### What remains in Field (34 functions, 15,040 bytes)

- Parked: 0x18D8E0 (0x4B0, VU0, 96.6 %, untouched).
- Never attempted (33), ascending: 0x18FA10 (0x70, drafted in analysis: `FldQ` + `func_0018F590`,
  then `*to = *from` copy on 0), 0x18CB40 0x80, 0x18D3F0 0x90, 0x18D840 / 0x18DD90 / 0x18F050 /
  0x18FAC0 0xA0, 0x18F2C0 0xB0, 0x18CC10 / 0x18F370 0xC0, 0x18FB90 0x110, 0x190220 0x130,
  0x18E5C0 / 0x18F430 / 0x18F8A0 0x140, 0x18D560 0x160, 0x18D6C0 0x180, 0x18C9A0 0x1A0,
  0x18E410 / 0x18EA70 / 0x1905D0 0x1B0, 0x18D230 0x1C0, 0x18CCD0 / 0x18F0F0 0x1D0, 0x18EC20
  0x1F0, 0x18EE10 0x200, 0x190350 0x250, 0x18FCA0 0x260 (FPU), 0x18CF00 0x2D0 (FPU), 0x18F590
  0x310, 0x18FF00 0x320, 0x18E700 0x370, 0x18DE30 0x5E0.
- Field `.rodata` 0x377320-0x3775E8 (file_map: 4 unit-private items) is not owned yet; set a range
  when the first function with a jump table / literal is written.

## Guide changes

- §4 headers table: `saveload.h`, `Field.h`, `tu_0017BFE0.h` `func_0017C250`, the batch-23 types.h
  items (pad1 helpers, Ent128/E3090, sprintf / save prototypes, GS packet buffer, StageHdr fields).
- §6: the `return 0xFFF;` clamp idiom.
- No guide defect found beyond the known `rodata_range.py` widening (§5), which applied again.
