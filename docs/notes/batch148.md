# Batch 148 — tu_001A1EB0 from scratch (harness-only)

## Summary

- New staging unit `staging/tu_001A1EB0.c` (0x1A1EB0–0x1A7980, 64 functions): **42 MATCH**
  (all small ones but six), 7 parked in `staging/nonmatching/tu_001A1EB0/`, the rest `asm`.
  `tools/verify.sh staging/tu_001A1EB0.c`: VERIFY PASS, 42/42 against the live `include/`.
- Of the 48 functions under 0x200: 42 MATCH, 6 parked (0x1A36D0, 0x1A4E30, 0x1A4F70, 0x1A50E0,
  0x1A6730, 0x1A6E30). Of the 11 of 0x200–0x400 only the smallest, 0x1A4250, was tried (3 template
  runs, parked at 68.4%); the other ten were not reached (tool-call budget).
- **Boundary finding**: tu_001A1CA0 (0x1A1CA0–0x1A1EB0, 2 functions) works on the same game-state
  player fields as this unit's first function; this unit probably starts at 0x1A1CA0 (see
  "Unit boundary"). tu_001A7980 after it is a separate digit / number utility.
- One function (0x1A6E30) matches only with a types.h change (Flags4E18F0), written in its parked
  file and below.

## Per-function table (MATCH)

| address | what made it match |
| --- | --- |
| 0x1A1EB0 | no player pointer (`GS->pl[p].x`), the reset as an inline taking `&f34` / `&f38` (the original passes both addresses), `>= 0x2A30U` (sltiu) |
| 0x1A2790 / 0x1A27E0 / 0x1A4F60 / 0x1A7570 | first draft |
| 0x1A3880 | switch on `TBL->st[D_004E2FC4[0]][0x1F]`, cases in the original's body order 9, 6, 4, 8, 5, 11, 7, 10, 0, 1, 12 |
| 0x1A3A70 .. 0x1A3BD0 (7) | first draft |
| 0x1A4800 | the other side's index as an enum (`T1ASide`, keeps the branches), `want` computed once and stored last, the free loop with the mine slots as **direct members** `D_004DEAB0.f43D0[k].f0` (the cast view CSEs differently) |
| 0x1A4910 | the same loop written out (not through the 0x1A4800 inline, whose parameter changes the code) |
| 0x1A4990 | `p == 0 ? 1 : 2`, `want == own` (operand order) |
| 0x1A49F0 / 0x1A5260 / 0x1A5570 / 0x1A5640 | first draft |
| 0x1A4A30 | no player / character pointers (all `GS->pl[p].x`, `GS->chr[c].x`) |
| 0x1A5660 .. 0x1A5C80 (8, character stats) | the bonus `count * rate` operand order: `(u8)(bon & ~0x80) * TBL->kind[k][7]` |
| 0x1A5D60 .. 0x1A6070 (8, officer stats) | `n * TBL->kind[k][7]` (n first) |
| 0x1A6840 | the stat copy as element stores: the first word through the cleared record's pointer `o->st.v[0] = r->v[0]`, the rest a loop `GS->off[i].st.v[k] = r->v[k]` from k = 1 (a struct copy of `T1ASt` is lwc1 / swc1) |
| 0x1A6BB0 | the last two bit sets in the order 0x1A, 0x1F |
| 0x1A6CF0 | no pad pointer (`GS->pad[p].key[i]`) |
| 0x1A6DA0 / 0x1A6F70 | first draft |

## Parked (staging/nonmatching/tu_001A1EB0/)

| function | best (live include) | class |
| --- | --- | --- |
| 0x1A36D0 (0x1B0) | 60.0% (pragma: opt_propagation off 62.9%) | MWCC builds `&GS->pl[p].f04` as a pointer for the store; registers shift from there |
| 0x1A4250 (0x210, template) | 68.4% (pragma: opt_returnloopdepthinstatementvalue 70.5%) | s through `D_004DEAB0`'s own symbol, the flag / result registers, a materialised last-id test |
| 0x1A4E30 (0x130) | 90.4% | lui pairing / order of the player stores (each store its own lui in v0 in the original) |
| 0x1A4F70 (0x170) | 97.8% | one lui early in the tail stores |
| 0x1A50E0 (0x180) | 86.2% | the tail: `daddu a0, zero, zero` hoisted, lui pairing |
| 0x1A6730 (0x110) | 7.6% by the score, shape right | the original rebuilds TBL + (ch << 5) for the row loop |
| 0x1A6E30 (0x140) | 42.5%; **MATCH with the types.h change below** | bitfields must be members of the symbol D_004E18F0 |

Each parked file says what was tried; every one had one `tools/pragma_variants.py` run.

## New idioms (for the guide)

- *A max-keeping helper that reads the stored field back* (`q->f08 = v; if (q->f0C < q->f08)
  q->f0C = q->f08;`): keeps the original's `daddu v1, zero, zero; lw f0C; sltu at, v0, v1` and the
  stray `nop` when v is a constant 0; with `< v` MWCC folds the whole test away (0x1A4F70).
- *An unrolled k-loop `f1C &= ~(1 << k)` that stores `t1 & ~mask` from ONE reload* is the plain
  loop (MWCC's own load forwarding); nothing special to write (0x1A4F70 / 0x1A50E0 loops match).
- *lw / sw groups of 3 for an 8-word copy* = an element loop; a struct copy of `struct { u32
  v[8]; }` (or of 8 u32 scalars) gives lwc1 / swc1. A first store through an earlier pointer
  register (`sw a1, 0(s2)` where s2 went to the memset) = that word written through the pointer,
  the loop from k = 1 (0x1A6840).
- *Bitfield stores with a lui per access that never share an address register* = members of the
  symbol (`D_004E18F0.b0 = 0`); through a cast view (`GS->snd.b0`) MWCC keeps one address in a
  register (0x1A6E30). The store order picks the schedule: b0, b1, b2, f3, f5, then the next
  byte's g0 (other orders 45–51%).
- *`slti at, x, 7; bnez; li 6`* = MIN written `a > 6 ? 6 : a`; macros.h's MIN gives `slti 6`.
- *A loop with two exits to different places* (`b found; lbu row[6]` from inside, `i = -1` arm
  after it) = an inline search returning i / -1 (0x1A4250).

## Promotion list

- `config/units.csv` row: tu_001A1EB0, text 0x1A1EB0–0x1A7980 (or 0x1A1CA0–0x1A7980 if the
  boundary finding is taken), between the rows of tu_001A1CA0 and tu_001A7980; rodata column as
  `tools/rodata_range.py --staging` gives it now: **0x377BC0–0x377C00** (the jump table of
  0x1A3880; the tables of 0x1A3FA0 / 0x1A60E0 at 0x377C00–0x377D10 come with their C).
  file_map ranges of the unit: .data 0x3635B0–0x363610, .sdata 0x39BFE8–0x39C080, .bss
  0x4E02AA–0x4E2FE0 (all game state, extern; nothing to define).
- Linkage: everything global for now. Called only from inside the unit (static candidates, no
  further evidence): 0x1A1EB0, 0x1A2790, 0x1A27E0, 0x1A3C40, 0x1A3FA0, 0x1A4250, 0x1A4990,
  0x1A4A30, 0x1A6840, 0x1A6900, 0x1A6BB0, 0x1A6DA0, 0x1A6E30, 0x1A6F70. No users at all:
  0x1A5260, 0x1A5570 (keep global).
- New view `T1AGs` (`GS`, a cast of &D_004DEAB0) and `T1ATbl` (`TBL`, a cast of D_00378680);
  nothing new is declared in the .bss range (only the existing types.h symbols are used).
- **Type conflicts with types.h** (to settle when promoting):
  - `GameState.chara[0x24]` (0xEC records from +0) runs over the officers: there are 0x1A
    characters, then 0x36 officers of 0x2C at 0x17FC (`T1AOff`). This unit's `T1AChr` starts at
    +4 (GameChara's f04 = st); with GameChara (from +0) the offsets are the same.
  - `GsPlayer.f04` is `s16` in types.h; this unit reads / writes it as u32 (`lwu`, 64-bit sum).
    GsPlayer lacks f10, f1C, f20[5], f34, f38, f3A, f3C, f3E, f44 (T1APl has them).
  - GameState lacks 0x2150 (0x54 records of 0xC, f8), 0x254A (records of 4, `GameState.f2548[][4]`
    is the same bytes shifted by 2), 0x2DBE bits, 0x2E1C pads, 0x2E40 sound block, 0x44C4 ..
    0x4529 words (types.h has some as separate symbols: D_004E2F70 / F7C / F80 / FA8 / FAC / FB0 /
    FC4 / FC8).
  - **`Flags4E18F0` (0x4E18F0)**: needs `u8 f5 : 2; u8 b7 : 1;` instead of `rest : 3`, then the
    byte 0x4E18F1 as `u8 g0 : 2; u8 grest : 6;` and `pad[14]` — with that, 0x1A6E30 MATCHES
    (body in its parked file). This unit's T1ASnd (bits of 0x4E18F0 / F1, bytes F2..F7) is the
    same block.
  - New prototypes here: `u8 func_0019D550(int i, int k)`, `s16 func_0019D650(int c, int k)`,
    `void func_00270420(void)`, `void func_00100F60(int *a, int *b)`.
  - Prototypes of this unit's functions elsewhere: types.h `int func_001A4460(void)`,
    `void func_001A4910(int)`; ScenePreBattle.c `void func_001A5660(int)` / `5740` (they return
    the stat here: int); SceneTitle.c `void func_001A5640(u8 *, u8 *)`; StateConfig.c
    `void func_001A6730(int)` / `void func_001A6CF0(int)`; StateShop.c
    `void func_001A2830(ShopRec19 *)`.
  - `D_004E5BE0.e[]` is `Obj4F5940 { u8 data[0xC0]; }`; this unit points at `data + 0x80` (a
    gauge block max / value / peak, `T1AEnt`).

## Unit boundary

- **Start (tu_001A1CA0, 0x1A1CA0–0x1A1EB0, func_001A1CA0 / func_001A1E00)**: both read
  D_004E2F70, D_004E5BE0, D_004C7850 and the player fields `GS->pl[p].f34 / f38 / f3A`
  (0x4374 / 0x4378 / 0x437A) — exactly the counter that this unit's first function 0x1A1EB0 resets
  (`f34 = -1; f38 = 0; f3A = 0`). Callers: func_001D37B0 (tu_001D34B0) calls 0x1A1CA0, 0x1A1E00
  and this unit's 0x1A1F20. file_map marks both edges "no bonding evidence". **Finding: this unit
  most likely starts at 0x1A1CA0** (tu_001A1CA0 joins it); not applied (harness-only).
- **End (tu_001A7980, 0x1A7980–0x1A7B50, 3 functions)**: integer digit counting / position math
  (/10, %10, %5), no game-state data, callers in tu_00313FD0, tu_001A7B50, tu_002C2160,
  tu_0026A1B0. No sign it belongs here; the end at 0x1A7980 stands.

## What remains in the unit

- Parked: the seven above (0x1A4F70 at 97.8% and 0x1A4E30 at 90.4% are the nearest; 0x1A6E30 is a
  types.h change away).
- Not started: 0x200–0x400 — 3FA0 (0x2B0), 6900 (0x2B0), 52A0 (0x2D0), 6FD0 (0x2D0), 72A0
  (0x2D0), 60E0 (0x310), 63F0 (0x340), 3C40 (0x360), 4AD0 (0x360), 4460 (0x3A0); large — 7580,
  32C0, 2830, 2C50, 1F20.
- Suggested next group: the ten medium functions as templates, smallest first, with the lessons
  below; then the tu_001A1CA0 join if Fable takes the boundary finding.

## For the next review

- Boundary: tu_001A1CA0 probably belongs to this unit (start 0x1A1CA0) — a decision for Fable.
- This unit's original writes **`GS->arr[i].x` with no local record pointer** almost everywhere
  (0x1A1EB0, 4A30, 6CF0, 4F70, 50E0, 6730, 6840 all missed with a pointer); brief the next agent.
- The tail-of-function store scheduling misses (0x1A4E30 / 4F70 / 50E0: lui pairing, an argument
  set early) are one class: where the original has a lui per word and no shared register, the
  stores are probably to distinct symbols / direct members. Worth a small study with a header
  that has the game-state words as members.
- 0x1A6E30 needs the Flags4E18F0 change (real-build side).
- The batch used its header copy `scratch_b148/inc` with test extensions (GsPlayer f34..f3E,
  GameState f44C0..f451C, Flags4E18F0); the committed staging file compiles against the live
  include only.
