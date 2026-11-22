# Batch 17 - StateConfig.c, the 12 smallest never-attempted functions (harness only)

File: `staging/StateConfig.c` (copy of `src/StateConfig.c`, which was not touched). Check:
`tools/dk.sh python3 tools/mwcc_try.py staging/StateConfig.c --short --data`. Runs = compile-compare
runs for that function (a `--variants` run counts as one, a re-run only to view a diff too).
[V] = verified with the harness, [I] = inference.

## 1. Result [V]

- Harness: `24/24 match`, exit 0, `--data`: `data OK .rodata size 0x1c @ 0x37afc0`,
  `size 0x3c @ 0x37afe0`, `size 0xe @ 0x37b020`, `size 0x38 @ 0x37b030`.
- **24 of 34 functions, 6,304 of 17,136 bytes (36.8 %)**; before: 13 / 1,568 (9.2 %).
  Gain: **+11 functions, +4,736 bytes**. The 13 batch-8 functions still match.
- 12 in scope (ascending size; 0x1EADA0 taken for the 0x2B0 tie): 11 MATCH, 1 parked.
- Runs: 25 on functions + 6 whole-file / view runs = 31 -> **~153 bytes per run**.
  0x1EA8C0 (parked, 8 runs) took a third; 6 functions matched in 1 run.

| addr | size | status | runs | data owned / notes |
| --- | --- | --- | --- | --- |
| 0x1EA580 | 0xF0 | MATCH | 1 | jump table 0x37AFC0 (0x1C); `u8` result + `u8` return |
| 0x1EA7C0 | 0x100 | MATCH | 1 | `if (!D.b1) return 1;` / `if (D.b1) return 1;` |
| 0x1EDC90 | 0x100 | MATCH | 1 | "StateConfig.c" 0x37B020 (0xE), only user |
| 0x1EC010 | 0x160 | MATCH | 2 | `int` pad words; new `pad1_trig()` (second pad) |
| 0x1EB560 | 0x1A0 | MATCH | 1 | `(x + 2) % 3` cursor |
| 0x1EB0A0 | 0x1B0 | MATCH | 1 | `u8 *const p = D_00582990` at entry |
| 0x1EDAB0 | 0x1E0 | MATCH | 2 | `E3090(k).f120`; `u8 buf[0x100]` (sprintf target) |
| 0x1EA8C0 | 0x1F0 | parked 82.1 % | 8 | residual: store/load scheduling + register colouring (sec. 3) |
| 0x1EBE20 | 0x1F0 | MATCH | 1 | +-0x18 clamps |
| 0x1ED320 | 0x230 | MATCH | 3 | same skeleton as 0x1EDAB0 but `p` assigned late (idiom 3) |
| 0x1EDDC0 | 0x230 | MATCH | 2 | jump table 0x37B030 (0x38); all cases `break` (idiom 4) |
| 0x1EADA0 | 0x2B0 | MATCH | 2 | jump table 0x37AFE0 (0x3C); last two stores swapped (idiom 5) |

Pragmas: none in the matched C. `opt_rebuildconditionals off` only in the parked 0x1EA8C0.

## 2. New idioms

1. **Switch-assigned constants as `daddiu` = `u8` local and `u8` return** (0x1EA580):
   `u8 r = 0; switch (b[0x1551]) { case 1: switch (lv) { case 0: case 1: r = 7; ... } }
   return r;` - `int r` gives `addiu`; `int` return with `u8 r` adds `andi 0xFF` twice.
2. **Pad words in `int` locals**: `int t = pad_trig();` - a `u16 t` re-masks with `andi 0xFFFF`
   before each `t & mask` test (0x1EC010; also 0x1EB560, 0x1EBE20, 0x1EDAB0).
3. **Where a `u8 *` base is set moves its `addiu %lo`**: 0x1EDAB0 matched with
   `u8 *const p = D_00582990;` at the declaration; 0x1ED320 (same code) needed `u8 *p;` and
   `k = 5; p = D_00582990;` right before the first test - the `addiu` lands in that branch's
   delay slot and `li t0, 5` moves before the first store.
4. **A `return 1;` in one jump-table case retargets the next case's branch**: case 0 with
   `return 1` made case 1 `b epilogue; li v0, 1`; the original has `break` in every case
   (`b join; nop`) and the join's `return 1` (0x1EDDC0).
5. **Two independent stores after a switch join come out in reverse source order**: original
   `lui a0, hi(D_00582A35); lui v1, hi(D_00582A00); sw s0, D_00582A00; sb zero, D_00582A35` =
   `D_00582A35[0] = 0; D_00582A00[0] = s;` (the `lui`s follow source order, 0x1EADA0).
6. **Partial (0x1EA8C0)**: `#pragma opt_rebuildconditionals off` +
   `if (w->f20 == 0) on = 0; else on = 1; a = w->f20 == 0; b = w->f21 == 0;` gives the
   original's `bnez; b join; li 0 / li 1` plus both `xor; sltiu` flags at the top; a 1-bit
   field stored from such a flag needs `f->b1 = a != 0;` (`sltu; sll; and; or`), plain `= a`
   gives `andi 1`. [I] The parked 0x1EAAB0 ("both `== 0` flags before the first compare",
   57.8 %) has the same shape - try this pragma there first.
7. Clamps: `v = p->f0 - 1; p->f0 = v < -0x18 ? -0x18 : v;` (one store) and
   `p->f0 = v < 0x18 ? v : 0x18;` (store in both arms) match, as do the if/else spellings;
   `v > 0x17 ? 0x18 : v` does not (0x1EBE20).

## 3. Parked

- **0x1EA8C0** (82.1 %, 33 bad, best form in `#if 0` under its INCLUDE_ASM line with its
  helper types). The flags part matches (idiom 6). Residual: the original computes `pl*0x12`
  into a2 with the `D_004DEAB0` base in a0 (the dead `pl` register) before the `(a != 0)`
  `sltu`, and interleaves `port*0x68` after the b2 store; we put the base in v0 and compute
  `sltu` first. 25 forms tried: local declaration orders, `f` set at the declaration / before
  / after the flags, byte-pointer and `PadRec *` bases, direct `GSPAD(pl).fl` stores,
  `PadBits *` set before/inside the `if`. Pattern: store/load scheduling + register colouring.

## 4. New struct fields / prototypes [V offsets, I meanings]

- **Work block D_00582950** (all .bss, extern): `CfgOpt` 0x582950 (bytes up to 0x13 used),
  `PadW D_00582964` (0x24; so `CfgOpt` is really 0x14 bytes - the typedef keeps 0x18 because
  func_001EAC80's stack layout matched with it), sound bytes `D_00582988[5]`, list
  `D_00582990` (int ids at +0 indexed by `D_00582A2F`, count byte at +0x68), words
  `D_005829FC` (screen state 0..13, jump table of 0x1EDDC0), `D_00582A00` (state set by
  0x1EADA0), `D_00582A04` (phase 0..3), `D_00582A10`, `D_00582A14` (player 0/1),
  `D_00582A18`, `D_00582A1C` (scroll 0/1/2), `D_00582A38`, `D_00582A3C`; bytes `D_00582A28`,
  `2A` (cursor 0..2), `2B`..`2F`, `30` (= func_001EA580(...)), `32`..`35`.
- **Pad ports**: 0x68-byte records at `D_0043FA00` (port 0 and port 4 used): trig +0x4C, rep
  +0x4E, flag byte +0x64 (bit 0 connected; bit 3 = `PadW.f21 == 0`, vibration [I]), +0x65
  bit 0. `D_0043FA4C` = port 0 + 0x4C, `D_0043FBEC` = port 4 + 0x4C (declared as a second
  `Pad43FA4C` with `pad1_ok()` / `pad1_trig()`). `func_001036C0(int port, int on)`
  (tu_00103060_pad_multitap).
- `GChara28` / `GCHARA(ch)`: byte +0x28 of the 0xEC game-state chara record (`/ 3` = row);
  `D_00378680 + 0x1550`: 0x20-byte chara rows, byte +1 = type 0/1/2 (func_001EA580).
- `Ent128` / `E3090(i)` copied from saveload.c (`f11F` of slots 0/1 picks the player, `f120`
  = 4 tested). `extern char *const D_003890C4[];` (.rodata string pointer, users 0x1ED320,
  0x1ED550, 0x1EDAB0). `extern int D_005EC5D8[];` (word before SaveLoad).
- Prototypes: `u8 func_001EA580(int)`, `int func_001EA7C0(CfgOpt *)`,
  `int func_001EB0A0(void)`, `int func_001EDDC0(void)`, `void func_001EADA0(int)`,
  `void func_00318330(void *)`, `void func_002F9D10(int)`, `void func_001A6730(int)`; the
  asm callees `func_001EB250/EB700/EBB70/EC170/EC600/ECC80/ED550` as `void (void)`.

## 5. What remains (8 not attempted + 2 parked, 10,832 bytes)

Not attempted: 0x1EBB70 (0x2B0), 0x1EB250 (0x310), 0x1EB700 (0x470), 0x1EC170 (0x490),
0x1ED550 (0x560), 0x1EE000 (0x660, jump table 0x37B070), 0x1EC600 (0x680), 0x1ECC80 (0x6A0).
Parked: 0x1EAAB0 (try idiom 6), 0x1EA8C0. 0x1ED550 shares the 0x1ED320/0x1EDAB0 skeleton
(D_003890C4, func_001EB0A0); 0x1EC170 calls func_001EA8C0.

## 6. For promotion

- **No new `static`**; `func_001EA370` stays static (0x1EACF0 relies on it, 0x1EADA0 calls it).
  No new order constraint: all new C calls functions defined earlier or asm prototypes.
  `func_001EDC90` and `func_001EDDC0` have no direct callers (reached through tables).
- **Rodata the C now emits** (all used only by this unit's C; none shared with an asm
  function): 0x37AFC0 jtbl 0x1C (func_001EA580), 0x37AFE0 jtbl 0x3C (func_001EADA0),
  0x37B020 "StateConfig.c" 0xE (func_001EDC90), 0x37B030 jtbl 0x38 (func_001EDDC0). Proposed
  range **0x37AFC0-0x37B070** [I: the 0x37B030 table ends at 0x37B068, the asm func_001EE000's
  table starts at 0x37B070; confirm with `rodata_range.py StateConfig` and `ninja`]. Each item
  ends on the next one's 16-aligned start, so MWCC's per-item alignment should give the
  original spacing [I].
- **Declarations that should move to a shared header** (now in two C files):
  `Ent128` / `Big4E3090` / `E3090()` and the prototypes `func_001B5390`, `func_001B6640`,
  `func_00120820` (saveload.c + StateConfig) -> types.h (owner tu_001B5390 is asm). The pad
  ports (`D_0043FBEC`, `pad1_ok()`, `pad1_trig()`; later `PadPort D_0043FA00[]`) belong next to
  `Pad43FA4C` in types.h. `D_00378680` is declared three ways (StageTbl in StateDemo.c, `u8[]`
  in MotionManager.c and here): keep it local.
- The staging file replaces `src/StateConfig.c` unchanged (INCLUDE_ASM lines kept for the
  other 10); needs the unit's rodata range in `config/units.csv` before `ninja`.
