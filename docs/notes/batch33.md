# Batch 33 - sc_ctrl.c, 30 more functions (real build)

Unit `sc_ctrl` (0x181EC0-0x18BC80, 130 functions, 40,384 bytes). Before: 34 C (2,272 bytes).
Now **60 / 130 C, 6,608 bytes**. Method: "draft all, compile once" in groups of 12 / 1 / 8 / 7 / 2,
drafts written straight into `src/sc_ctrl.c`; `--variants` files and two helper scripts in
`scratch_batch33/` (`swap.py` puts a named variant into the unit, `park.py` moves a definition to
`nonmatching/sc_ctrl/` and restores its `INCLUDE_ASM` line).

Result: **30 attempted, 26 MATCH (4,336 bytes), 4 parked**; 0x18ADD0 was drafted with its
callee 0x18AAF0, compiled once and put back to asm with it (blocked, not tuned). 13 of 26 matched
on their group's first compile. 41 harness runs in all (37 without the re-verification runs)
= ~106 bytes per run. No data owned: nothing in the new C emits rodata (no switch tables,
strings or rodata floats); no rodata range set. Build: OK line, `ninja progress` 8.456%
(187,312 B; 790 / 4,974 functions).

## Per-function table

runs = harness runs that served the function (group compile = 1; a `--variants` or `-f` run = 1).

| addr | size | FPU | result | runs | note |
| --- | --- | --- | --- | --- | --- |
| 0x181F00 | 0x90 | | MATCH | 1 | flag word, `% 5 == 4` |
| 0x181F90 | 0xB0 | | MATCH | 2 | `u16 m[4]` (8-byte stack object at 0x18; one u16 sits at 0x1E) |
| 0x182090 | 0xA0 | | 97.4% parked | 6 | register: `lbu a1, 1(s0)` - the original reads p[1] through the s0 copy, ours through a0 |
| 0x182190 | 0xE0 | | MATCH | 2 | `u32 k = p[2];` index local |
| 0x182270 | 0x110 | | MATCH | 6 | `!= 0` loop exit test, plain `c` pointer set after the test, `for (q = D, i = 0; ...)` |
| 0x182380 | 0x180 | | 97.9% parked | 8 | register: `andi v0` for `q->f0 & 2` where the original has v1 |
| 0x186220 | 0x100 | | MATCH | 4 | load block: `m = e[4];` before `e[0] = *src++;`, `u32 j; u32 m;` first |
| 0x186320 | 0x100 | | MATCH | 3 | save block, the mirror of 0x186220 |
| 0x1870F0 | 0xD0 | | MATCH | 1 | |
| 0x1871C0 | 0xD0 | | MATCH | 3 | `MAX(sc_lt16(u->f50, u->f4E), 0)` |
| 0x1899E0 | 0xC0 | | MATCH | 3 | `(u8)p[1]` to the int parameter of func_001DC4C0 |
| 0x189AA0 | 0xC0 | | MATCH | 2 | sibling of 0x1899E0 (func_001DC520 / func_001F5FA0) |
| 0x18AAF0 | 0x1A0 | FPU | ~8% parked | 4 | structure (see below) |
| 0x18ADD0 | 0x60 | | blocked | (1) | needs 0x18AAF0 as static C (keeps t5 / t6 across it); draft in nonmatching/ |
| 0x184EA0 | 0x70 | | MATCH | 1 | 11 calls |
| 0x187670 | 0x70 | | MATCH | 1 | switch 0/1/2 + `default: return;` (batch 31 idiom) |
| 0x18A4D0 | 0x70 | | MATCH | 1 | f1BA8 set / add `(s16)p[1]` |
| 0x185000 | 0x80 | | MATCH | 1 | |
| 0x185EE0 | 0x80 | | MATCH | 1 | loop of func_0018A5A0 over 0x10-byte commands |
| 0x1892F0 | 0x80 | | MATCH | 1 | f1BA8 add / mul |
| 0x189450 | 0x80 | | MATCH | 1 | |
| 0x189D90 | 0x80 | FPU | MATCH | 2 | int locals for both bytes, `*(u64 *)D_004CA8B0 = *(u64 *)&pt;` |
| 0x1833B0 | 0x90 | | MATCH | 1 | UnitInfo / UBaseRec bytes 6, 7, 9 |
| 0x18A340 | 0x90 | | MATCH | 1 | |
| 0x18A400 | 0x90 | | MATCH | 2 | `u16 k = p[3]; int j = p[2] * 2;` locals first |
| 0x185E40 | 0xA0 | | MATCH | 2 | `u8 z = r != 0x184; if (z)` |
| 0x187290 | 0xA0 | | MATCH | 1 | bit set / clear in D_004E186E |
| 0x182770 | 0xA0 | | MATCH | 2 | `v = 0x16;` before the flag store |
| 0x18B130 | 0x80 | | 93.5% parked | 4 | register: `n + 1` in v0, original v1 |
| 0x18A2A0 | 0xA0 | | MATCH | 1 | sibling of 0x1870F0 (func_001DC640 / func_001F6240) |
| 0x189370 | 0xA0 | | MATCH | 3 | scratchpad LCG `sc_rand()`, `if (b <= a)` arm order (1 run was a harness compile error) |

Data: none owned. New externs (all `.bss`, declared as incomplete arrays / structs in
sc_ctrl.c): `D_004CA8B0` (ScPt8, 8 bytes), `D_004CA8C0` / `D_004CA8C4` (int), `D_004CA8CB` (u8),
`D_004E186E` (bit array), `D_004E2FAC` (u32), `D_0058DE30` (ScMap, 0x290).

## Parked (nonmatching/sc_ctrl/)

- `func_00182090` 97.4%, `func_00182380` 97.9%, `func_0018B130` 93.5%: one register each,
  every check of the park list done (static callee, pass-through, missing argument); attempts
  listed in each file.
- `func_0018AAF0` ~8%, structure: rolled 8-iteration loop (a0 is the IV), `not; sltu; beqz` test,
  D_004E2F70 re-read every iteration, the -1.0f constant stored through `sw a1` for map 0 but
  `swc1 f0` for map 1, and the 0x9EE0 / 0x9EF0 record bases as two registers. Ours hoists the
  flag and unswitches the loop, or (volatile flag) splits the large offsets as base + 0x10000.
  The exact shape of the 0x9EE0 record access is the open question. `func_0018ADD0` waits for it.

## Static functions

None new (0x182090 static was tried, no effect). `func_0018AEA0` (static since batch 31) is what
lets 0x18B130 keep t0 / a1-a3 across the call - confirmed again by that function's 29 equal
instructions.

## Types (src/sc_ctrl.c unless noted)

[V] = proven by matched code, [I] = inferred.

- `ScReq` (was `ScCol`, fields renamed f0..f3): the 64-entry *request queue* D_004C9428, not
  colours [V 0x182270 / 0x182700: first entry with f3 == 1 is run via func_00182150, the rest
  shifted down with memcpy 4]. f0 = flags (1 active, 2 kind, 0x40 / 8 / 0x20 / 0x38 tested) [V],
  f2 = index into D_004C7954's tables [V 0x182190]. D_004C9528 / D_004C952C = the current
  request of two channels [V].
- `Sc4C7954`: `f4` = entry count [V 0x186220], `f10` / `f14` are now `u8 **` pointer tables
  indexed by the entry index [V 0x182190 / 0x182090]; f10[k] -> `Sc12` records (0x12 bytes, `f1`
  saved / loaded) whose count is byte 4 of the entry; f14[k] -> 0x10-byte u16 command records
  for func_0018A5A0 [V 0x185EE0 / 0x182090].
- `Sc4C794C.f4` = pointer to 0x20-byte records with a u16 at +0x14 [V 0x185E40].
- `ScEnt.f4` (u32 = D_004E2FAC at set-up) and `fE` (u8) [V 0x18B130 draft, 29 of 31 equal; I].
- `ScEnts.f1704[8]` (u32 map entry indices, -1 = none) [I, 0x18AAF0 asm]; f1724 = record index
  set by 0x18ADD0 [I].
- `ScMap` (0x290; D_0058DBA0 = map 0 via `SC_MAP0`, D_0058DE30 = map 1), `ScMapEnt` (0x1C at
  +0x160), `ScMapBuf` / `ScMapRec` / `ScMapSub` [I, all from the 0x18AAF0 asm; unused by
  matched code]. This also explains types.h's "bit arrays at +0x278 / +0x508": one per map.
- `ScPt8` (`f32 x, y`, aligned 8) [V 0x189D90].
- `include/types.h`: `Unit88.f10` (u32, < 0x70 = index into `Big4E5BE0.grp`) [V 0x1899E0 ...],
  `f4E` / `f50` / `f52` (s16) and `f74` (u8) [V 0x1871C0]; `Rec6C grp[0x70]` at 0xCE20 replaces
  `padCE20` (0x70 x 0x6C = 0x2F40, exactly up to 0xFD60) [V]; `UnitInfo.f06` / `f07` / `f09` /
  `f20` (u16) [V 0x1833B0].
- `include/sc_ubase.h`: `UBaseRec.f07` / `f09` [V 0x1833B0]. [I] UnitInfo looks like the same
  0x2C record type (same bytes read, f20 indexes the UBaseRec table); kept separate.
- Prototypes (sc_ctrl.c): `int func_00185E40(u32)`, `u32 func_00185D60(u32, int)`,
  `void func_0018A5A0(u16 *, int, int)` (its a1 is unused in the first 0x80 bytes),
  `func_001DC460/4C0/520/640(Rec6C *, ...)`, `func_001F5DC0/5F00/5FA0/6240(Unit88 *, ...)`
  (the F5F00 / F5FA0 second parameter is u8 - the callees mask it), `func_002484A0(u16 *, int,
  int)`. `include/Field.h`: `int func_0018FB90(u8 *, int, u8)`, `int func_0018FF00(u8 *, int,
  u8)` (moved from Field.c's local list).

## Header changes and checks

- `include/types.h`, `include/sc_ubase.h`, `include/Field.h` as above; `src/Field.c` lost its
  local `func_0018FF00` prototype (now from Field.h).
- All 50 `src/*.c` pass `mwcc_try.py --data` after the changes (scratch_batch33/checkall.sh).
- `staging/effect.c` (read-only copy): identical harness output with the old and the new
  headers (104/105 both; the one diff is its in-progress function) - scratch_batch33/effA/effB.

## New idioms (also in docs/decomp_guide.md section 6, "sc_ctrl (batch 33)")

- `if ((c[0] & 8) != 0) return;` as the first test of a `for (;;)`: the plain `if (x & 8)` is
  turned into a materialised loop condition (`sltu; xori 1; beqz`).
- Address in an s-register but set after an early return: plain `u8 *c;` assigned after the test.
- `u32 k = p[2];` index local fixed the t-register order of `buf + ofs[k]` / `tbl[k]`.
- `u8 z = r != 0x184; if (z)` keeps the materialised `xori; sltu; beqz`.
- `MAX(sc_lt16(a, b), 0)` for a double-evaluated s16 min (sign-extension after each copy).
- `*(u64 *)D = *(u64 *)&pt;` + int locals read first for an `ld; sd` copy of a float pair.
- `if (b <= a) {...} else {...}` for `slt at, a, b; bnez` to the other arm.
- Byte-copy loops: `m = e[4];` before `e[0] = *src++;`, loop locals declared first.
- Guide defect fixed (section 3): a helper between the `//@` tag and the function breaks
  `--variants` ("object redefined").

## Noticed while scanning

- Caller-saved registers kept across a same-file call: 0x18ADD0 (t5 / t6 across 0x18AAF0) and
  0x18B130 (t0, a1-a3 across the static 0x18AEA0, already C). No others in the functions read.
- 0x183090 (0xA0) reads `D_00378680` (+0x1400 rows of 14 bytes), which MotionManager.c declares
  `extern u8 D_00378680[]` and StateDemo.c as a table type: it needs that extern moved to a
  header and the two declarations reconciled first - skipped for that reason.

## What remains / next group

70 functions still asm (33,776 bytes). Suggested next group (small, known patterns):
- 0x185F60 (0xA0), 0x187490 / 0x189CE0 (0xB0), 0x1832F0 / 0x185D60 / 0x1894D0 / 0x189810
  (0xC0), 0x188420 (0xC0 FPU) - read 0x185D60 first: 0x18A340 / 0x18A2A0 call it;
- 0x183090 after moving `D_00378680` to a header (see above);
- the 0xD0-0x110 tier: 0x183130 / 0x189740 (FPU), 0x186B80 / 0x186E20 (called by the matched
  0x187670), 0x187A60, 0x18B020, 0x188340, 0x183200, 0x184750, 0x184F10, 0x186130, 0x187B30;
- 0x18AAF0 + 0x18ADD0 only with a fresh idea for the 0x9EE0 record access (see its file);
- still skipped: 0x182B70 (padding nops) and the eight functions >= 0x400.
