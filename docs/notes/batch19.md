# Batch 19 - StateConfig.c, the last 10 functions (harness only)

File: `staging/StateConfig.c` (`src/StateConfig.c` untouched). Check:
`tools/dk.sh python3 tools/mwcc_try.py staging/StateConfig.c --short --data`.
Runs = compile-compare runs for that function (a `--variants` run counts as one).
[V] = verified with the harness, [I] = inference.

## 1. Result [V]

- Harness: `30/30 match`, exit 0, `--data`: 7 items `data OK` (0x37AFC0 0x1C, 0x37AFE0 0x3C,
  0x37B020 0xE, 0x37B030 0x38, 0x37B070 0x18, 0x37B090 0x38, 0x37B0D0 0x38).
- **30 of 34 functions, 13,648 of 17,136 bytes (79.6 %)**; before: 24 / 6,304 (36.8 %).
  Gain: **+6 functions, +7,344 bytes**. The 24 earlier functions still match (whole file re-run
  after every shared change: `static func_001EA430`, new prototypes, moved declarations).
- Runs: 31 on functions + 2 whole-file + ~3 views = ~36 -> **~204 bytes per run**.
  Four functions matched in 1-2 runs (0x1EBB70, 0x1EB250, 0x1ED550, 0x1ECC80).

| addr | size | status | runs | data owned / notes |
| --- | --- | --- | --- | --- |
| 0x1EAAB0 | 0xC0 | parked 57.8 % (unchanged) | 3 | flag scheduling + loop IV colouring; pragma idiom does not apply (sec. 3) |
| 0x1EA8C0 | 0x1F0 | parked 82.1 % (not retried) | 0 | nothing learned on 0x1EAAB0 applied |
| 0x1EBB70 | 0x2B0 | MATCH | 1 | save/load sub-states via saveload.c calls |
| 0x1EB250 | 0x310 | MATCH | 1 | 0x1EDAB0 skeleton; `D_003890C4[1..3]` |
| 0x1EB700 | 0x470 | parked 98.6 % | 9 | register colouring: lui v0/v1 of two volatile stores (sec. 3) |
| 0x1EC170 | 0x490 | MATCH | 3 | needed `static func_001EA430` (idiom 1); new `pad1_rep()` |
| 0x1ED550 | 0x560 | MATCH | 2 | 0x1ED320 idiom 3 (`p = D_00582990;` after `k = 5;`) |
| 0x1EE000 | 0x660 | MATCH | 4 | jump tables 0x37B070 (0x18), 0x37B090 (0x38), 0x37B0D0 (0x38); u8 callee params (idiom 2) |
| 0x1EC600 | 0x680 | parked 90.1 % | 7 | missing reload of a global (two places, sec. 3) |
| 0x1ECC80 | 0x6A0 | MATCH | 1 | sound screen; BGM bit test |

Pragmas in the matched C: none.

## 2. New idioms

1. **Registers avoided before a call to a same-file function = make that callee `static`**, even
   when nothing is live across the call. 0x1EC170: after `if (func_001EAAB0(...))` both arms and
   the join used a0/v1 instead of v1/v0, up to `func_001EA430(...)`; `static void
   func_001EA430(...)` (it never touches v0) fixed all 13 bad lines. Check `tools/refs.py`
   first (only StateConfig calls it; the asm func_001EC600 still `jal`s it).
2. **`u8` globals passed as arguments: the callee's parameter type decides the evaluation
   order.** With `int` parameters the u8 arguments are loaded first and the handle last
   (`lw a0` in the `jal` delay slot vs `lbu a1` first, and lui registers swapped); prototypes
   with `u8` parameters gave the original left-to-right order at once (0x1EE000: 57 -> 0 bad):
   ```c
   int func_002FCF30(void *, u8);   /* D_00582A38[0] = func_002FCF30(D_00582A20[0], D_00582A29[0]); */
   ```
3. **`b +4; ld ra` goes to the FIRST unconditional jump to the epilogue in source order.** An
   arm that the original ends with it needs an explicit `return;` (0x1EB700, 0x1EC170: `if
   (D_00582A3C[0]) { ...; return; }` instead of `if/else if`), and a switch whose `default`
   has it needs `default: return;` written before the cases (0x1EC600).
4. `++x > 0xF` (u8 global) -> `lbu; addiu 1; sb; andi 0xFF; slti at, 0x10; bnez at`;
   `x <= 8` / `x <= 0x1D` / `p[1] <= 0xE` -> `slti at, C+1; beqz at`; `x >= 10` -> `slti v1,
   0xA; bnez v1`; `p[0] > 0` (u8) -> `blez` (0x1EB700, 0x1ED550, 0x1ECC80).
5. Switch on `D_00582A2B[0] + 0xD` / `D_00582A35[0] + 0x17` (item ids = cursor + base): the code
   keeps `addiu a1, v1, 0xD` and compares against the ids; an empty `case 0x10: break;` is
   needed when the original tests that id (0x1EB700, 0x1EC600 `case 1: break;`). A 2-test
   `if (x == 0) ... else if (x + 0x13 == 0x14)` gives the original's `bnez v1` + later
   `addiu a0, v1, 0x13` (0x1EC170).

## 3. Parked

- **0x1EB700** (98.6 %, 6 bad). Everything matches except the two luis of
  `D_004E18F6[0] = p->fC; D_004E18F5[0] = p->f8;` after `func_001EACF0()`: ours F6 -> v1,
  F5 -> v0; original F6 -> v0, F5 -> v1 (as in func_001EA670) with the same instruction order.
  Writing F5 first gives the original registers but the wrong store order. Tried 22 forms: temps
  in all orders, block/function-scope declarations, non-volatile casts, pointer locals, inline
  helpers, comma forms, static func_001EACF0 / EA7C0 / EA670. Pattern: register colouring.
- **0x1EC600** (90.1 %, 43 bad). (a) The original reloads `D_00582A14` for `func_001A6CF0()` in
  the `t & 0x800` path; ours reuses the value of the top test (no store or call in between), so
  a0 stays live and all pad-code registers shift by one. (b) After the key search loop the
  original reloads `D_00582A2D` / `D_00582A35` after the store `w->key[i] = ...`; ours reuses
  them. (b) is reproduced only when the key array and the two bytes are reached from one base
  symbol (`D_00582950 + off`), which the harness rejects (relocations must name the original
  symbols) [V]; [I] in the original source the 0x582950 work block is probably one struct. Tried
  local `pl`, non-const / `int *` bases, inline out-parameter pad selection, temp pointer /
  inline store, opt_common_subs / propagation / loop_invariants / lifetimes / global_optimizer
  off. Pattern: a global the original reads twice (missing CSE).
- **0x1EAAB0** (57.8 %). The 0x1EA8C0 pragma idiom does not transfer: with no if/else on `f20`
  nothing anchors the loads; 18 forms (pragma, flag orders, `||`, inline compare, record pointer,
  ternary, opt_* pragmas) all 53-57.8 %. Pattern: scheduling of the flag loads + loop IV
  colouring. 0x1EA8C0 not retried.

## 4. New struct fields / prototypes [V offsets, I meanings]

- .bss: `D_00582A0C` int (key-config edit mode 0/1), `D_00582A31` u8 (tens digit kept while
  `D_00582A33` = 0xFF), `D_00582A35` also the sound-screen cursor (0..5, ids 0x17..0x1C) and the
  key-config value; `D_00582988[0..4]` = sound work copy (vol0..3, BGM index 0..0x25).
  `D_004E1889[]` BGM unlocked bits, `D_0036DCF0[]` (.data) BGM id per index,
  `extern int D_005F4200[]` (saveload.c has `u8[]` and reads `*(int *)`).
- .rodata string pointers (extern, not ours): `D_003890C4[0..3]`, `D_00389334`, `D_003893A4`,
  `A8`, `AC`, `B4`, `B8`, `BC`, `C0`, `D_00389450`, `54`, `58`, `5C`.
- New helper `pad1_rep()` (= pad_rep on the second pad, `D_0043FBEC.rep`).
- Prototypes: saveload.c `func_0031FD10/0031FDF0(void)`, `int func_00322300/00322ED0(void)`,
  `func_00322530/00323100(void)`; `int func_001EAAB0(int, PadW *)`, `func_001EAC80(void)`,
  `func_00352660(void)`, `func_001A6CF0(int)`, `int func_0017C250(void)`, `func_002A6F90`,
  `u64 *func_00106170(void)`, `func_00106210(u64 *, int)`, `func_001062E0(u64 *)`,
  `func_002FABC0(void *)`, `func_002FADD0(void *, int x8)`, the draw callees with `u8`
  parameters (`func_002FCF30/2FE450/2FE4E0(void *, u8)`, `func_002FD9E0(void *, void *, u8 *,
  int, u8, u8)`, `func_002FDD20(void *, u8 *, int, u8, u8)`, `func_002FDCA0(void *, u8 *, int,
  u8, u8, u8)`, `func_002FE570(void *, CfgOpt *, u8)`, `func_002FF2A0(void *, PadW *, u8)`,
  `func_002FF790(void *, PadW *, u8, u8, int)`, `func_002FF940(void *, u8 *, u8)`,
  `int func_002FEE90/2FF0C0(void *)`), `func_001AD6D0(char *, int, int)`.

## 5. What remains (4 parked, 3,488 bytes)

0x1EAAB0 (0xC0, 57.8 %), 0x1EA8C0 (0x1F0, 82.1 %), 0x1EB700 (0x470, 98.6 %), 0x1EC600
(0x680, 90.1 %). Best next tries [I]: 0x1EC600 with the work block as one struct once the
symbol layout allows it (would also need every other function's accesses to stay matching);
0x1EB700 is one register swap.

## 6. For promotion (whole unit)

- **`static` functions**: `func_001EA370` (0x1EACF0 relies on it, 0x1EADA0 calls it) and, new,
  **`func_001EA430`** (0x1EC170 relies on it; also called by 0x1EAC80, 0x1EADA0 and the asm
  0x1EC600 - same unit, the `jal` resolves to the local symbol [I: confirm with `ninja`]).
  Both are defined at the top of the file, before every caller - keep that order.
  `func_001EDC90`, `func_001EDDC0` have no direct callers (tables). No other order constraint:
  the new C calls functions defined earlier or prototyped asm.
- **Rodata the C emits** (all owned by this unit's C, none shared with an asm function - the 4
  parked functions use compare chains only):
  | address | size | owner |
  | --- | --- | --- |
  | 0x37AFC0 | 0x1C | jtbl func_001EA580 |
  | 0x37AFE0 | 0x3C | jtbl func_001EADA0 |
  | 0x37B020 | 0xE | "StateConfig.c" func_001EDC90 |
  | 0x37B030 | 0x38 | jtbl func_001EDDC0 |
  | 0x37B070 | 0x18 | jtbl func_001EE000 (switch on D_00582A35 + 0x17) |
  | 0x37B090 | 0x38 | jtbl func_001EE000 (second switch on D_005829FC) |
  | 0x37B0D0 | 0x38 | jtbl func_001EE000 (first switch on D_005829FC) |
  Resulting range **0x37AFC0-0x37B110** for `config/units.csv` (the 0x37B0D0 table ends at
  0x37B108; 0x37B110 is the next unit's jtbl) [I: confirm with `rodata_range.py StateConfig` and
  `ninja`]. In the game the three func_001EE000 tables sit in reverse switch order; the harness
  finds each of ours at the right address [V], [I] that MWCC also emits them in that order.
- **Declarations that should move to a shared header**: from batch 17 `Ent128` / `Big4E3090` /
  `E3090()`, `func_001B5390`, `func_001B6640`, `func_00120820` (saveload.c + here -> types.h),
  `D_0043FBEC`, `pad1_ok()`, `pad1_trig()` and now **`pad1_rep()`** (next to `Pad43FA4C` in
  types.h). New: the saveload.c functions `func_0031FD10`, `func_0031FDF0`, `func_00322300`,
  `func_00322ED0`, `func_00322530`, `func_00323100` (declared in saveload.c, StateInitialize.c
  and here); `func_00106170/00106210/001062E0` (also in RelayCamera.c); `func_0017C250` ->
  tu_0017BFE0.h. Keep the `u8` parameter types of the draw callees (idiom 2) in any shared
  prototype - `int` breaks 0x1EE000. `D_005F4200` stays local (type differs from saveload.c).
- The staging file replaces `src/StateConfig.c` unchanged (INCLUDE_ASM lines kept for the 4
  parked functions); needs the rodata range in `config/units.csv` before `ninja`.
