# Batch 8 — saveload.c, StateConfig.c (real build)

Real build throughout; gate after every step `tools/dk.sh ninja` OK line (sha1 fbf675a6...).
Per-function results are `tools/mwcc_try.py --data` with the project defaults.

## 1. Result

| step | functions / bytes in matching C | headline |
| --- | --- | --- |
| start (6c52469) | 352 / 53,984 | 2.437% |
| saveload.c (new C unit) | +37 / +14,048 | 3.071% |
| StateConfig.c (new C unit) + SceneChapterTitle 0x3560D0 | +14 / +1,616 | **3.144%** (403 / 4,974; 69,648 B) |

Candidate units (`tools/funcasm.py --unit`):

| unit | functions | bytes | VU0 fn | VU0 bytes (share) | fn < 0x100 |
| --- | --- | --- | --- | --- | --- |
| saveload | 38 | 15,392 | 0 | 0 (0.0%) | 22 |
| StateConfig | 34 | 17,136 | 0 | 0 (0.0%) | 13 |
| Field | 50 | 15,952 | 1 | 1,200 (7.5%) | 26 (2 already C) |
| Stage | 72 | 19,568 | 7 | 4,208 (21.5%) | 52 |
| im_manager | 81 | 30,416 | 7 | 8,688 (28.6%) | 49 |

Worked in that order; saveload finished (37/38), StateConfig started (13/34). Field, Stage,
im_manager not started (so the VU0 helpers of `include/vu0.h` were not tried: neither worked
unit has a VU0 function).

| unit | MATCH / total | bytes | parked | not attempted |
| --- | --- | --- | --- | --- |
| saveload | 37/38 | 14,048 / 15,392 | 1 (0x3205E0) | 0 |
| StateConfig | 13/34 | 1,568 / 17,136 | 1 (0x1EAAB0) | 20 |
| SceneChapterTitle | 15/15 (+1) | 3,792 / 3,792 | 0 | 0 |

## 2. Per function

runs = harness runs (a `--variants` run counts once). Data: "jt" = jump table emitted by
the C (inside the unit's rodata range), "lit" = literal emitted by the C.

saveload.c (units.csv rodata 0x398D20-0x398E00):

| addr | size | result | runs | data / note |
| --- | --- | --- | --- | --- |
| 0x31FC30 | 0x60 | MATCH | 1 | |
| 0x31FC90 | 0x60 | MATCH | 4 | `#pragma opt_unroll_loops off` |
| 0x31FCF0 | 0x20 | MATCH | 1 | |
| 0x31FD10 | 0xE0 | MATCH | 1 | |
| 0x31FDF0 | 0x70 | MATCH | 1 | |
| 0x31FE60 | 0x10 | MATCH | 1 | |
| 0x31FE70 | 0x70 | MATCH | 3 | declaration-order permutation |
| 0x31FEE0 | 0x90 | MATCH | 1 | |
| 0x31FF70 | 0x40 | MATCH | 2 | callee takes the compared value |
| 0x31FFB0 | 0xA0 | MATCH | 3 | cast base for the 0x4E3090 record |
| 0x320050 | 0x70 | MATCH | 1 | |
| 0x3200C0 | 0x270 | MATCH | 2 | `pad_rep()` added to types.h |
| 0x320330 | 0x2B0 | MATCH | 1 | |
| 0x3205E0 | 0x540 | parked 84.7% | 9 | scheduling only (see 3) |
| 0x320B20 | 0x1A0 | MATCH | 1 | jt 0x398D20 |
| 0x320CC0 | 0x60 | MATCH | 1 | |
| 0x320D20 | 0xA0 | MATCH | 1 | |
| 0x320DC0 | 0x2E0 | MATCH | 2 | callback called with `s` |
| 0x3210A0 | 0x70 | MATCH | 2 | 2nd parameter = default return value |
| 0x321110 | 0x100 | MATCH | 1 | |
| 0x321210 | 0x100 | MATCH | 1 | |
| 0x321310 | 0x80 | MATCH | 1 | |
| 0x321390 | 0xB0 | MATCH | 2 | |
| 0x321440 | 0x300 | MATCH | 2 | lit "" 0x398D38, store-order permutation |
| 0x321740 | 0xC0 | MATCH | 2 | lit "%s\n%s\n%s" 0x398D40 |
| 0x321800 | 0xC0 | MATCH | 2 | |
| 0x3218C0 | 0xA0 | MATCH | 2 | lit "%s\n%s" 0x398D50 |
| 0x321960 | 0xB0 | MATCH | 2 | |
| 0x321A10 | 0x700 | MATCH | 2 | `!(x == 0)` |
| 0x322110 | 0x1F0 | MATCH | 1 | |
| 0x322300 | 0x230 | MATCH | 5 | `int r = 0;` at the declaration, inline `bad_card()` |
| 0x322530 | 0x50 | MATCH | 4 | `func_003205E0(s, 5)` (was parked as a register swap) |
| 0x322580 | 0x5D0 | MATCH | 2 | jt 0x398D60 |
| 0x322B50 | 0x380 | MATCH | 2 | jt 0x398DB0, cases in block order |
| 0x322ED0 | 0x230 | MATCH | 2 | |
| 0x323100 | 0x50 | MATCH | 1 | same code as 0x322530 |
| 0x323150 | 0x130 | MATCH | 2 | checksum, `SaveImage` |
| 0x323280 | 0x5D0 | MATCH | 2 | if-chains, not a switch |

StateConfig.c (no rodata range yet):

| addr | size | result | runs | note |
| --- | --- | --- | --- | --- |
| 0x1EA370 | 0xC0 | MATCH | 2 | `static` (0x1EACF0 relies on it); volatile D_004E18F5/F6 |
| 0x1EA430 | 0x110 | MATCH | 3 | `*(u8 *)(tbl[k] + (u32)key)` operand order |
| 0x1EA540 | 0x40 | MATCH | 1 | |
| 0x1EA670 | 0x150 | MATCH | 2 | |
| 0x1EAAB0 | 0xC0 | parked 57.8% | 5 | scheduling of the two flag computations |
| 0x1EAB70 | 0x90 | MATCH | 1 | |
| 0x1EAC00 | 0x80 | MATCH | 1 | |
| 0x1EAC80 | 0x70 | MATCH | 1 | `PadW w[2]` (two locals give another stack order) |
| 0x1EACF0 | 0x30 | MATCH | 2 | pointer kept in v0 across the static callee |
| 0x1EAD20 | 0x30 | MATCH | 2 | `CfgOpt *const p` |
| 0x1EAD50 | 0x50 | MATCH | 1 | |
| 0x1EB050 | 0x50 | MATCH | 2 | lui-addressed bss words: incomplete arrays |
| 0x1EDD90 | 0x30 | MATCH | 2 | |
| 0x1EDFF0 | 0x10 | MATCH | 1 | |
| other 20 | | not attempted | | 0x1EA580 (jt 0x37AFC0) ... 0x1EE000 |

SceneChapterTitle 0x3560D0 (0x30): moved from comment to C after the configure.py pad fix.

Throughput: 51 new MATCH functions (+1 promoted) in roughly 110 harness runs (estimate);
44 of 51 matched within 2 runs. Most iterations went to 0x3205E0 (9, parked), 0x322300 (5) and the
StateConfig bitfield/flag functions.

## 3. Parked

- saveload 0x3205E0 (84.7%, 66 bad): scheduling only — the four D_0047C0A4..B0 colour-word
  stores (original pairs two `lui`s per two stores, value in `a0`), the eight message-table
  loads hoisted before the loop (original alternates `v1`/`a0` as `lui` registers) and the
  order of the three magic-number divisions of the time string. Needs the `const` table.
- StateConfig 0x1EAAB0 (57.8%, 23 bad): the original loads `w->f20`, `w->f21` and computes
  both `== 0` flags before the first compare; all 30 forms tried compute the second late.

Solved-pattern use: (a) opt_rebuildconditionals: 0 times; (b) switch-join `default: k = a;`:
0 times; (c) unmasked byte argument -> `int` parameter: 0 times (no shape seen in these
units). Related but new: argument registers set before a call revealed extra parameters
(`func_003210A0(s, r)`, `func_003200C0(s, mode)`, `func_003205E0(s, a)`).

## 4. New idioms (also in guide §6)

- Constant in an argument register used for a compare right before a call = that call's
  argument: `if (s->f90 == 5) func_003205E0(s, 5);` (0x322530 looked like a register swap).
- Static callee keeps `v0` too: `CfgOpt *const p = &D; func_001EA370(p); f(&p->f8, &p->fC);`
  keeps `p` in `v0` across the call (StateConfig 0x1EACF0).
- Rolled constant-count loop: `#pragma push / opt_unroll_loops off / pop` (0x31FC90).
- Selections as call arguments: an if/return inline `msg(i)` keeps left-to-right evaluation;
  a ternary macro is evaluated right to left.
- Loop-invariant loads hoisted (spilled to 16-byte slots) only from a `const` table.
- A byte read twice with nothing in between = `volatile` global.
- `xor x, x, $zero; sltiu 1` = `(x == 0)`; `+ xori 1` = `!(x == 0)`.
- Case bodies in the order of their blocks; duplicated store tails are written twice;
  `int r = 0;` at the declaration can change the first stores' schedule.

## 5. Types and prototypes other units will need

- `SaveLoad` (0x98, D_005EC5E0), `SaveImage` (0x23000 buffer layout: GameState copy 0x2E48,
  sum, D_005F4200 copy 0x20028, sum, total), `IconSys` (0x3C4 icon.sys at 0x36E280) — saveload.c.
- Message table `char *const D_00388EC0[]`: 0x2E messages, a second copy at +0x2E chosen by
  `D_0039C7CC` (= `func_001040E0()`); used by 9 units (StatePreBattle's rodata). Inline `msg(i)`
  in saveload.c: `if (i >= 0x2E) return t[i]; if (sel) { int j = i + 0x2E; return t[j]; }
  return t[i];` (the separate `j` keeps a variable index unfolded and still lets constant
  indices be hoisted). Move it to a header when a second C unit needs it.
- `func_00120820(u8 *buf, char *fmt, ...)` = sprintf [I]; `func_0011EEF0(dst, src, n)` = memcpy
  [I]; `func_001475B0`, `func_00146630`, `func_0030B380(.., float scale)` text helpers.
- Record array at D_004E3090 + 0x2574, 0x128 bytes per slot (f0..f10 ints, f11F/f120/f126
  bytes): `Big4E3090` / `E3090(i)` in saveload.c (tu_001B5390 owns it, 20 users).
- `D_0047C0A0` text state (f4..f10 colour words, set to 5/6) — 70 functions in 17 units.
- StateConfig: `CfgOpt` (0x18), `PadW` (0x24), `PadRec`/`PadFlags` (0x12 records at
  D_004DEAB0 + 0x2E1C, `GSPAD(pl)`), `Bits4E18F1` (2-bit language field), `D_003690F0[8]` key
  offset table.
- Moved to headers: `func_00103810` (types.h), `D_004E18F3` (types.h, from SeManager.c),
  `Pad43FA4C.rep` + inline `pad_rep()` (types.h), `func_002446F0(u8)` / `func_00245070(u8)` /
  `func_00245A50(int)` (SeManager.h), `func_0017C270(u8, int)` / `func_0017C2C0(u8)`
  (tu_0017BFE0.h). All `src/*.c` re-verified with `--data` after each header change.

Name suggestions (confidence): func_00120820 = sprintf (high: "%s", "%2d:%02d:%02d" formats,
buffer first); func_0011EEF0 = memcpy (high); func_00323150 = save-image checksum (high);
func_0031FC90 = fill save buffer with random nibbles (high); D_00388EC0 = save/load message
table (medium); func_00323280 / func_00322ED0 / func_00322300 = per-frame save-load state
machines (load-side 0x322300, save-side 0x322ED0, boot check 0x323280; medium).

## 6. Tool / guide changes and defects

- `tools/m2c.py`: copies the function's jump tables from the asm data files into m2c's input
  (m2c refused functions with a jump table outside the unit's rodata range).
- `configure.py`: after the splat split, `. = ALIGN(0x20);` before the first
  `main_TEXT_END = .;` of the linker script; SceneChapterTitle 0x3560D0 now builds from C with
  the OK line. No other configure.py change.
- Defect (described, not fixed): mwccgap's `INCLUDE_RODATA` rejects splat string items (the
  `/* hex */` comment line), and an asm item after a C literal lands at its own `.align 2`
  instead of the original 8-aligned address (guide §5).
- Defect (known, confirmed): `rodata_range.py` treats labels inside an extern table (the
  folded `D_00388F0C`... message-table labels) as items of the C and proposes 0x388F0C-0x398D38;
  the real range was set by hand.
- Heredocs in this environment turn `\\` into `\` (Git Bash through the tool layer): write
  generator scripts with a file-write tool, not `cat <<EOF`, when they contain backslashes.
