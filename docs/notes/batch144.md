# Batch 144 - the new unit tu_001DEA00 from scratch (staging, harness only)

Queue item 144: write `staging/tu_001DEA00.c` for the unit 0x1DEA00-0x1E2F60 (80 functions,
no C before): first the functions under 0x200 ("draft all, compile once"), then the larger
ones smallest first. Types are this file's own, read from a scratch copy of
`src/tu_001E2F60.c` (its E2Scr is this unit's script state), `src/tu_001DDC50.c` (the client:
TdcSide = the script state, TdcEv 0x174), `src/ev_config.c`, `src/effect.c`,
`src/MotionManager.c` and `src/tu_00161620.c`.

## Summary

- **77 of 77 C functions MATCH** in `staging/tu_001DEA00.c` (of 80 in the unit), checked
  against the live `include/` without `-I`, `--data` OK (jtbl_0037AF50 and three strings);
  `tools/verify.sh staging/tu_001DEA00.c` PASS. Two commits (the first at 73 / 73).
- Group 1 (the 70 functions under 0x200): 51 matched at the first compile, 18 more with
  `--variants` runs, **func_001DF190 parked** at 88.6% (a v0 / v1 swap in one block).
- Larger functions (0x210-0x3B0), 8 of 10: func_001E0FB0, func_001E2AB0, func_001E09E0
  matched at the first compile, func_001DEB00, func_001DFE60, func_001E05B0 in 2 runs,
  func_001E1CC0 in 3, func_001E0190 in 5.
- Still `/* func_X: asm */`: func_001DF190 (parked) and the two larger ones 0x1DFAB0 and
  0x1E21E0 (not started; see "What remains").
- No boundary change (both ends checked, below). No header was edited.
- The queue's "no VU0" for this unit was wrong: func_001DEA00, func_001DEEA0, func_001DF6F0,
  func_001DF8F0, func_001E05B0 use the vu0.h inlines (vu0UnitMatrix, vu0Micro70, vu0ApplyMatrix,
  vu0AddVector, vu0ScaleVector, vu0CopyVector), and func_001DF190 / func_001DEB00 / func_001E09E0 copy QVecs
  with vu0CopyVector.

Check: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_001DEA00.c --short --data`

## Functions

Runs = compiles of the whole file plus `--variants` runs for that function. All functions of
group 1 not named here matched at the first compile (1 run).

| address | size | runs | result / what made it |
|---|---|---|---|
| 0x1DF190 | 0x160 | 8 | PARKED 88.6% - v0 for v1 in the key block (see the parked file) |
| 0x1DF410 | 0x50 | 2 | MATCH - `D_0039C4C0 = D_0039C5B0;` before `D_0039C0E4 = 1000.0f;` |
| 0x1DF4D0 / 0x1DF590 | 0x40 / 0x60 | 2 | MATCH - the in-loop search form (idioms) |
| 0x1DF510 | 0x80 | 2 | MATCH - the same form in the second loop, `r` set before the static call |
| 0x1DF5F0 | 0x50 | 2 | MATCH - `u16 id` parameter (no andi, kept in a3) |
| 0x1DF6F0 | 0x110 | 4 | MATCH - vu0CopyVector for the follow copy; the second step through a block-local `QVec *q = D_00582310;` (idioms) |
| 0x1DF800 | 0xF0 | 2 | MATCH - `key = id + (k * 10 + 1000);` before the SPR 0xD60 store |
| 0x1DF8F0 | 0x1C0 | 2 | MATCH - `t = t ? 0 : 1;` (`sltu; xori 1`; `t == 0` gives `sltiu`) |
| 0x1E0190 | 0x260 | 5 | MATCH - six u16 arguments, `if (m == NULL \|\| p == NULL) return;` (idioms), the else branch passes func_0014FBE0's result |
| 0x1E0FB0 | 0x210 | 1 | MATCH - A+D packet as im_manager.c's func_002263B0, two sprites with SCE_GS_SET_RGBAQ / SCE_GS_SET_XYZ |
| 0x1DEB00 | 0x260 | 2 | MATCH - func_001E2880's search loop; the event's second camera through `tde_cam2()` (idioms) |
| 0x1E1350 | 0x60 | 2 | MATCH - func_001DF2F0 takes the script (unused): the caller keeps `s` in a0 |
| 0x1E13B0 | 0xE0 | 4 | MATCH - `f32 d = *dt;` before the if / else (idioms) |
| 0x1E1600 | 0x40 | 2 | MATCH - `u8 *q = c + c[6]; ... q[7]` (idioms; the same in tde_cmd) |
| 0x1E18F0 | 0x140 | 3 | MATCH - case bodies in ascending order (0, 1, 2, 0x3E8, 0x3E9), `u16 neg` parameter |
| 0x1E1A30 / 0x1E1B70 | 0x140 | 3 | MATCH - with func_001E18F0's `u16 neg` (argument load order, idioms) |
| 0x1E2590 | 0x70 | 2 | MATCH - tde_cmd with the q local |
| 0x1E2600 | 0xE0 | 3 | MATCH - `while (s->f08[4] != 0xFF) { if (tde_wait(s->f08) && ...` (no pointer local) |
| 0x1E26E0 | 0x1A0 | 4 | MATCH - the sub-record test through an `int` offset inline, the argument through a `u16` one (idioms) |
| 0x1E2AB0 | 0x250 | 1 | MATCH - four sprintf forms of the title line (func_00120820), the strings 0x37AF70-0x37AFA0 |
| 0x1E2D50 | 0x1E0 | 4 | MATCH - `int w; int h;` (w at sp+0x13C), the first y as one expression in the call, `int a = top ? 4 : 0;` then `a + y` |
| 0x1E09E0 | 0x290 | 1 | MATCH - func_001E0190's sibling: the slot keeps the bone matrix (f10) and copies its position (vu0CopyVector) |
| 0x1DFE60 | 0x330 | 2 | MATCH - effect.c's D_0057E1B0[0..3] by side; `TdeCam *c = TDE_CAM;` declared before `u32 fl = 0x80024;` |
| 0x1E1CC0 | 0x340 | 3 | MATCH - switch of 7 (jtbl_0037AF50); the random value through `tde_randn(n)` (idioms); TdeEv's f00[8] / f20 through a block-local `TdeEv *e` |
| 0x1E05B0 | 0x3B0 | 2 | MATCH - `u16 id; u16 fx; u16 k; QVec m[4];` (id at sp+0x8E, read last), `QVec *q = D_00582310;` in the if, func_001DEA00's turn and move on q |

## New idioms

- *Search loop that returns the slot or NULL* (0x1DF4D0, 0x1DF510, 0x1DF590): the original
  sets the result before the test and clears it in the latch
  (`beqz ...; daddu v0, a0, zero` / `daddu v0, zero, zero` before the `slti`). The form is
  `int i; T *p = base; T *r; for (i = 0; i < 16; i++, p++) { r = p; if (found) break; r = NULL; } return r;`
  with `int i` declared first (batch 96's register rule); `return p; ... return NULL;` is
  38-55%.
- *Static evidence from kept registers*: func_001DF510 keeps a0 (the slot) and a1 (the
  constant 3) across `jal func_001DF4B0`, and func_001DF5F0 keeps a3 across func_001DF590 /
  func_001DF510: a same-file static callee above the caller. With no outside callers and no
  table entries, func_001DF4B0 / 4D0 / 510 / 590 are `static`.
- *Switch layout*: the compare chain runs in descending case order whatever the source order;
  the case bodies come in source order. func_001E18F0's bodies are laid out 0, 1, 2, 0x3E8,
  0x3E9, so the source lists the cases ascending.
- *Argument load order through the prototype* (func_001E1A30 / 0x1E1B70, the guide's batch 87
  rule once more): a u16 local passed to an `int` parameter is loaded first (it needs a
  conversion); with the callee's parameter `u16 neg` the loads come in argument order. The
  callee tests `!neg` without an `andi`.
- *A pointer read once before an if / else* (func_001E13B0): `f32 d = *dt;` above
  `if (s->f40 < 0.0f) s->f40 = 0.0f; else s->f40 += d;` puts the load in the bc1f delay slot
  in its own FPR (f2); `s->f40 += *dt` in the else loads into f0 after the branch.
- *Operand order of a nested index* (func_001E1600, tde_cmd): `c[c[6] + 7]` gives
  `addu v0, index, base`; `u8 *q = c + c[6]; q[7]` gives the original's `addu v0, base, index`.
- *`andi` or not on a u16 offset* (func_001E26E0): the test `off ? q + off : NULL` with
  `int off = *(u16 *)(q + 2)` adds the `lhu` result directly; the call argument with a `u16 off`
  local masks it (`andi`). The original has one of each: two inlines, tde_subi / tde_sub.
- *An expression kept in the call* (func_001E2D50): the first text line's y matched only as
  one expression inside the func_001BEED0 call (a `y` local moved the scheduling, 88%); the
  second line's `(top ? 4 : 0) + y` wants the ternary in a block-local `int a` first.
- *Statement order around an SPR store* (func_001DF800): `key = ...` before
  `SPR(int, 0xD60) = 11;`, then the LCG step - 3 of 6 orders give 63-79%.
- *Addresses off a hoisted base* (func_001DF6F0): in the loop the original addresses
  D_00582310 + 0x10 once as `lui/addiu` (label D_00582320) and the second step's +0x20 / +0x10
  as `addiu` from the base register. That is a block-local `QVec *q = D_00582310;` used by the
  second step only (`&q[2]`, `&q[1]`); the global's own `&D_00582310[k]` everywhere gives three
  `lui` pairs (45%).
- *A constant offset that stays a separate addiu* (func_001DEB00): `lw; addiu 0x240; addiu
  0x1C0` is `&tde_cam2()->eye` with an inline returning `D_0058D380[0] + 1` (also
  `(TdeCam *)((u8 *)D_0058D380[0] + 0x240)`); `&D_0058D380[0][1].eye` folds to 0x400.
- *`return` for one of two null tests* (func_001E0190): `beqz s1, end; bnez s0, body;
  b end+4 (ld ra)` is `if (m == NULL || p == NULL) return;`; two separate tests or nested ifs
  give `beqz s0` (97.4%, the pragma sweep moved nothing).
- *A modulo that keeps its divisor in a register* (func_001E1CC0): the scratchpad LCG inline
  with the divisor as its argument, `tde_randn(n)` = `... return ((SPR >> 16) & 0xFFFF) % n;`.
  With `tde_rand() % v` the divisor (an address-taken local) is reloaded after the SPR store
  (90.4%).
- *Stack slots by declaration order* (func_001E05B0): the reads go to 0x8C, 0x8A, 0x8E - the
  variable read last (id) is declared first; `QVec m[4]` may come before or after the u16s.
- *Struct size from the frame* (func_001DF190): the event record passed to func_00147D80 is
  tu_00147B30's T147Anm (0x20) - with a 4-byte record the frame was 0x60 instead of 0x70.

## Parked

| function | size | best | diff class | file |
|---|---|---|---|---|
| func_001DF190 | 0x160 | 88.6% (10 bad) | regswap: v0 for v1 in the block after the func_00147D80 call | `staging/nonmatching/tu_001DEA00/func_001DF190.c` |

The pragma sweep (`tools/pragma_variants.py`, 58 forms) was run on it and on func_001E13B0 /
func_001E0190 before their matches; nothing moved.

## Unit boundary

- **Start (0x1DEA00)**: the four functions before it, tu_001DE8B0's 0x1DE8B0 (0x40),
  0x1DE8F0 (0xA0), 0x1DE990 (0x40), 0x1DE9D0 (0x30), stay their own unit. They touch no
  `.data` / `.bss` / `.sbss` of this unit (their only data is jtbl_0037AF20, 0x37AF20-0x37AF50,
  tu_001DE8B0's own row). They are shared helpers: func_001DE8F0 (the argument reader) is
  called from im_manager.c, tu_001E2F60, tu_0027B5C0 and this unit; func_001DE8B0 only from
  StateBattle; func_001DE990 from im_manager.c and func_001E2600; func_001DE9D0 from
  func_001E1CC0 and tu_001E2F60's func_001E8BE0. No caller in this unit keeps registers across
  a call to them (no static evidence). No change to the rows.
- **End (0x1E2F60)**: confirmed by the queue; func_001E2F30 allocates this unit's `.sbss`
  D_0039C5C4 and func_001E2F50 clears D_0058D68D.

## Promotion list

- `config/units.csv`, between the tu_001DDC50 and tu_001E2F60 rows:
  `tu_001DEA00,c,0x1DEA00-0x1E2F60,0x37AF50-0x37AFA0,,` (`tools/rodata_range.py --staging`:
  jtbl_0037AF50 of func_001E1CC0 and the three strings of func_001E2AB0, all from C).
- Linkage: func_001DF4B0, func_001DF4D0, func_001DF510, func_001DF590 `static`; all others
  global (the command handlers sit in the `.data` tables D_00368EA0 / D_00368FA0 / D_00368FD0 /
  D_00369000 / D_00369018 / D_00369028 / D_00369040; func_001E11C0 .. func_001E1490 are called
  from tu_001DDC50; func_001DF190 is called from func_001DEB00 and func_001E13B0).
- Data of the unit (all `extern` in the C file): `.data` 0x368EA0-0x369060 (seven handler
  tables, the u16 effect ids D_00368EC0, the u32 flags D_00368F60), `.sbss` 0x39C5B0-0x39C5C8,
  `.bss` 0x581E60-0x582630. `.rodata` 0x37AF50-0x37AFA0 comes from the C (above).
- Prototype conflicts to settle at promotion:
  - func_0025CB60 returns a pointer here (func_001DF800 stores it in slot f18); tu_00258A10.h
    / .c have `void` and an `int` first parameter - the file does not include tu_00258A10.h.
  - func_001E9210 takes the script here (`func_001E9210(s)` in func_001E1350; a0 = s is live
    anyway); tu_001E2F60.c has `void(void)`.
  - func_001DE990 is `f32 (u8 *cmd)` here (func_001E2600 passes s->f08, which is in a0
    anyway); im_manager.c has `f32 (void)`.
  - func_0014FBE0 takes `u8 k` here (the caller's `lbu` of a u16 local); Weapon.c has u8,
    tu_001E2F60 `int`.
  - func_001DF2F0 takes the script (unused) - its only caller is func_001E1350.
- New local names (grep found none in `include/`): the types Tde*, the inlines tde_*, the
  macros TDE_CAM / TDE_EV / TDE_END / TDE_DISPATCH / TDE_NAME / EV_NUM, and the packet macros
  PKT_SP / PKT32 / PKTDMA (the same file-local macros as im_manager.c and tu_001E2F60).
- New prototypes here: func_001DE9D0 `int (int n)` (tu_001DE8B0, asm), func_001E89A0
  `void *(u16)` (tu_001E2F60's E2Mi *), func_00105270 `u64 *(void)` (as im_manager.c).

## What remains

- 0x1DFAB0 (0x3B0): not started.
- 0x1E21E0 (0x3B0): read, not drafted. The script start (called by func_001E11C0 with the
  event record): func_00118BC0(e, 0x174) clears the record, a loop fills the 16 words at
  e + 0x24 with 0x5AA through the count at e + 0x64 (the original's loop is unrolled by 8 with
  odd store reuse - a likely hard spot), clears f20 / f64, sets s->f4C = 0x5AA; with flag 1 it
  runs the block's class 0 / 5 / 8 commands and the class 3 / 4 ones that pass their opcode
  tests (func_001E2020), recording s->f4C changes in e->f24[e->f64++], then func_001E2180,
  func_001E2590(s, the old block), flag 0x10, f20 = f64 = 0. TdeEv then is `u32 f00[8]; int f20;
  u32 f24[16]; int f64; ...`.
- func_001DF190 (parked): the v0 / v1 swap only.

## For the next review

- The unit is a good promotion candidate: 77 of 80 functions in C, no open type question
  beyond the prototype conflicts above; the three left (one parked, two not started) can stay
  INCLUDE_ASM in the promoted file.
