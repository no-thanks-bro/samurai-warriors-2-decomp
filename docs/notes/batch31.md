# Batch 31 - sc_ctrl.c, first 30 functions (real build)

Unit `sc_ctrl` (0x181EC0-0x18BC80): 130 functions, 40,384 bytes, 0 VU0, 20 FPU.
Size histogram: <= 0x40: 22, 0x41-0x80: 22, 0x81-0x100: 40, 0x101-0x200: 32,
0x201-0x400: 6, > 0x400: 8 (largest 0x18B1B0 0x8E0, 0x1851C0 0x8C0, 0x183F40 0x810).
Before: 4 C (compiler-test samples 0x182040, 0x185E20, 0x18AEE0, 0x18B0F0). Now 34 / 130 C,
2,272 bytes. Method: "draft all, compile once" in two groups (20 + 10), all from
`scratch_batch31/drafts.c` regenerated into `src/sc_ctrl.c` by `scratch_batch31/apply.py`.

Result: **30 attempted, 30 MATCH** (2,032 bytes), none parked. 26 of 30 matched on the first
compile of their group (the group-2 first compile failed on a duplicate extern, fixed at once).
About 25 compile-compare runs in all (whole-file + `-f --short` + `--variants`) = ~81 bytes per run.
No data owned: the only literal ("sc_ctrl.c", 0x377220) is shared with the asm 0x183A20 /
0x185AC0 and is passed as `extern char D_00377220[]`; no rodata range set.

## Per-function table

runs = compile-compare runs that served the function until MATCH (the group's first compile = 1).

| addr | size | FPU | result | runs | note |
| --- | --- | --- | --- | --- | --- |
| 0x181EC0 | 0x40 | | MATCH | 3 | `D_004E2F70[0] \|= 0x4000000;` before `D_004E2F80[0] = 3;` (stores come out F80 first) |
| 0x182130 | 0x20 | | MATCH | 1 | colour copy, 3 bytes + 0; made `static` (see below) |
| 0x182150 | 0x40 | | MATCH | 5 | ternary argument; needed the callee static (copy in v1) |
| 0x1826E0 | 0x10 | | MATCH | 1 | |
| 0x1826F0 | 0x10 | | MATCH | 1 | |
| 0x182B50 | 0x20 | | MATCH | 1 | |
| 0x185A80 | 0x40 | | MATCH | 1 | |
| 0x185C50 | 0x20 | | MATCH | 1 | free `D_004C7840.buf` |
| 0x185CD0 | 0x30 | | MATCH | 1 | |
| 0x186880 | 0x30 | | MATCH | 1 | `opt_rebuildconditionals off` (bne + li 0 / li 1 arms) |
| 0x189410 | 0x40 | | MATCH | 1 | two cast bases (offsets in the access) |
| 0x189B60 | 0x40 | | MATCH | 3 | byte-pointer sum keeps `addu buf, off` |
| 0x189CB0 | 0x30 | | MATCH | 1 | `u8 b[2]` stack pair |
| 0x18A3D0 | 0x30 | | MATCH | 1 | |
| 0x18A490 | 0x40 | | MATCH | 1 | `(u8)p[1]` argument gives `lbu 2(a0)` |
| 0x18AEA0 | 0x40 | | MATCH | 2 | `ScEnts *const d = &D_004C7970;`; made `static` |
| 0x18AF20 | 0x90 | FPU | MATCH | 2 | `(int)b[0]` for the plain `cvt.s.w` |
| 0x18BA90 | 0x40 | | MATCH | 1 | load block (memcpy 0x1730) |
| 0x18BAD0 | 0x40 | | MATCH | 1 | save block |
| 0x18BB10 | 0x10 | | MATCH | 1 | empty |
| 0x182500 | 0x50 | | MATCH | 4 | `if (a && (x == 1 \|\| x == 2)) return;` (`sltiu at`) |
| 0x182700 | 0x70 | | MATCH | 1 | 64-entry clear, unrolled 8x by itself |
| 0x183890 | 0x60 | | MATCH | 1 | `for (i = 4, u = &D_004E5BE0.unit[4]; ...)` (label D_004E5E00) |
| 0x185C70 | 0x60 | | MATCH | 2 | loads LINKDATA 0x28 = the stage info table (`D_004C7844`, count `D_004C7848`) |
| 0x185D00 | 0x60 | | MATCH | 2 | |
| 0x186420 | 0x50 | | MATCH | 2 | `Sc4C7954 *const s` |
| 0x188E60 | 0x60 | | MATCH | 6 | callees take `p`; `default: return;` |
| 0x18A540 | 0x60 | | MATCH | 2 | switch 0/1/2 in source order, record pointer |
| 0x18AE30 | 0x70 | | MATCH | 4 | declaration order of two locals swapped a1/a2 |
| 0x18AFB0 | 0x70 | | MATCH | 2 | cast base `((Big4E5BE0 *)&D_004E5BE0)->unit[i].f84` |

## Static functions

- `func_00182130` - [V] with it non-static 0x182150 copies its parameter into `v0` instead of the
  original's `v1` (2 bad, 5 forms tried); static fixed it. Callers: 0x182150 (C), 0x182190 (asm).
- `func_0018AEA0` - [V from the asm] 0x18AF20 keeps `a2` and 0x18AFB0 keeps `a1` live across
  the call. Callers: 0x18AF20, 0x18AFB0 (C), 0x18B130 (asm). No other unit calls either one
  (refs.py).

## Types (all in src/sc_ctrl.c unless noted)

[V] = proven by matched code, [I] = inferred.

- **The work area at 0x4C7840** (`ScBlk`, .bss): word 0 = the loaded LINKDATA file 0x28 [V
  0x185C70 / 0x185C50]; arrays inside it are addressed as `lui/addiu %lo(D_004C7840)` + index +
  the member offset in the access (0x1AE8, 0x1BA8) [V] -> `((ScBlk *)&D_004C7840)->f1AE8[i]`.
  Scalars at 0x4C7844 / 48 / 54..64 are reached by their own labels. [I] The original probably
  addressed the file's static data from the section start (0x4C7840), which also holds the
  sc_ubase / sc_sysmsg objects D_004C784C / D_004C7850 / D_004C7868 - so these "sc_" files may
  share one .bss block; nothing depends on it yet.
  - `ScFlag f1AE8[24]` (8 bytes: `int a, b`) [V 0x18A540], `int f1BA8[0x10]` [V 0x189410; 16 =
    up to D_004C9428, I].
- `D_004C7844` is types.h's `Info64 *` stage table: 0x185C70 sets it to file + 4, `D_004C7848`
  to the count word [V]. Comment added in types.h.
- `Sc4C7954` (0x4C7954, 0x1C): `u8 *buf` (offset table at buf + 0xC), `f8` base index, `f10` /
  `f14` buffers [V 0x189B60 / 0x186420]. D_004C794C (`Sc4C794C`, word 0 = `int *`) kept from the
  sample [V 0x185E20]; it is declared 0x20 bytes and overlaps D_004C7954 (harmless).
- `ScEnts` (0x4C7970, 0x1730 = 16 x `ScEnt` 0x170 + words 0x1700 / 0x1724 / 0x1728) [V size:
  0x18BA90 / 0x18BAD0]. `ScEnt`: `id` 0x01, `f3` 0x03 (0 = free, 0x18AE30), `n` 0x0C / `pt[8]`
  (`f32 x, y`) 0x10 [V 0x18AF20], `m` 0x0D / `int f50[8]` 0x50 [V 0x18AFB0], `f70` [V 0x18B0F0].
  `f1700` is the current index in 0x18AEA0 but the record count in 0x18AE30 [V both; meaning I].
  0x18ADD0 / 0x18AE30 take a pointer to a block of this layout.
- `ScCol` (4 bytes `r, g, b, a`): `D_004C9428[64]` [V 0x182700]; `D_004C9528` / `D_004C952C`
  are two more colours, kept as `u8[]` [V].
- Script handlers take a `u16 *` argument array (0x189410, 0x189B60, 0x189CB0, 0x18A3D0, 0x18A490,
  0x18A540, 0x188E60 `p[5]`) [V].
- Shared types used: `GameState` (types.h; new field `GsPlayer.f04` s16 [V 0x189410]), `Big4E5BE0`
  / `Unit88` (new field `f84` u32 [V 0x18AFB0]; `info` / `flags` [V 0x183890]), `Info64`, `UnitInfo`.

## Header changes

- `include/types.h`: `GsPlayer.f04` (s16 at 0x04, was padding), `Unit88.f84` (u32 at 0x84, was
  padding), comment on `D_004C7844`.
- `include/sc_ubase.h`: `func_0019A710(void)`, `func_0019A730(void)`.
- `include/sc_sysmsg.h` (new): `func_002486C0(void)`, `func_002486E0(void)`; sc_sysmsg.c includes it.
- `include/ObjAction.h`: `func_002BB340(int i, int a1)` (moved from ObjAction.c's local list).
- All `src/*.c` pass `--data` after the changes; `staging/effect.c` gives identical results with
  HEAD's types.h and the new one (A/B copies in scratch_batch31/effA, effB).

## New idioms (also in docs/decomp_guide.md section 6)

- *Static callee picks the copy register*: `daddu v1, a0` ... `jal f; daddu a1, v1` (a parameter
  saved across its own overwrite, consumed in the delay slot) came out `v0` with an extern
  callee; making the same-file callee `static` gave `v1` (0x182150 -> 0x182130).
- *`default: return;`* in a switch whose cases end in `break`: the original's default
  `b L_ld; nop` and the case-0 call's `b L_jr; ld ra` (the plain switch fills the other branch);
  every case order and fall-through form gave 4 bad (0x188E60).
- *Two plain locals in a1/a2 swapped*: `u32 c = d->f1724; u32 n = d->f1700;` (declared in the
  opposite order of their loads) - declaration order decides argument-register temporaries too
  (0x18AE30).

## What remains / next group

96 functions are still asm (38,112 bytes). Suggested next group (small, no new kind of problem):
- the colour family around 0x182130: 0x182190 (0xE0), 0x182270 (0x110), 0x182380 (0x180);
- D_004E2F80 users: 0x181F00 (0x90), 0x181F90 (0xB0), 0x182090 (0xA0);
- likely siblings by size / call count [I, not read]: 0x186220 / 0x186320 (0x100, no calls),
  0x1899E0 / 0x189AA0 (0xC0, 4 calls), 0x1870F0 / 0x1871C0 (0xD0);
- 0x18ADD0 (0x60) needs `func_0018AAF0` (0x1A0, FPU) as static C first: it keeps t5 / t6 live
  across the call; 0x18AC90 (0x140) is its other callee;
- 0x182B70 (0x70): sum over 3 entries of D_004DEAB0 + 0x44D8 / 0x4508 with three padding `nop`s
  in the loop - read before drafting.
Field.c 0x18CF00 / 0x18F590 (optional in this batch) were not attempted.
