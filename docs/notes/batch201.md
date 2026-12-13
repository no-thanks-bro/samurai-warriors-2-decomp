# Batch 201 — real build: large functions left in the units of batches 185–199

Queue item 201. Scratch: `scratch_201/` (git-ignored).

## Summary

- **tu_00167600 func_00167AD0 (0x1000)**: PARKED at 71.3% after 12 runs (a gen_variants
  template; `nonmatching/tu_00167600/func_00167AD0.c`, two versions). The whole structure is
  right; what is left is one s-register question (below). The unit's head now has the types and
  prototypes the function needs, so the next attempt starts from the parked file directly.
- **tu_001BF8E0 func_001C1F90 (0x7D4)**: MATCH in 2 runs (template), made static (one caller,
  func_001C32E0). **func_001C2770 (0xAE4)**: PARKED at 99.1% after 12 runs
  (`nonmatching/tu_001BF8E0/func_001C2770.c`: two registers and one branch left).
  **func_001C0930 (0xB34, the jump table)**: MATCH in 8 runs, made static (`make_static.py`;
  called only inside the unit). Its jump table
  jtbl_00377DD0 is now C: `config/units.csv` tu_001BF8E0 rodata `0x377DD0-0x377DF0`
  (`rodata_range.py`: the only item, `ok`); unit 17/17 with `--data`.
- **tu_00329680 func_00330AD0 (0x8EC), func_0032C910 (0xA44), func_0032D360 (0xAE8)**: all three
  MATCH (1, 2 and 4 runs), made static; the unit is 30/30 C now except func_0032B650 (asm) and
  the two parked ones. They are one family (pick a square with the cursor or the computer, the
  camera follows, the piece moves): batch 200's Rule 1 from the start matched func_00330AD0 at
  the first run. (The queue called 0x32C910 / 0x32D360 "VU0 FPU"; they are this family, their
  only VU0 is the distance test of the last step.)
- **tu_002C2160 func_002C69E0 (0x8B0)**: PARKED at 98.7% after 10 runs
  (`nonmatching/tu_002C2160/func_002C69E0.c`): every register exact, the same two scheduling
  residuals as its parked sibling func_002C7350 (99.0%). T2C2D gained `int f58` (0x58).
  This was the session's 8th large function (the cap), so the rest of the item stays open.
- Shared header: **types.h `Atk` gained `u16 f12`** (0x12, the parts a hit touches, a bit each -
  the bits of Chara.f148; tu_00151020.c's Rng14 has the same member). Only a pad split;
  `tools/harness_all.py` 118 units clean, `tools/check_parked.sh` 193 OK, no score changed.

## Per function

| function | unit | size | runs | result |
|---|---|---|---|---|
| func_00167AD0 | tu_00167600 | 0x1000 | 12 | PARKED 71.3% (m_twice) / 69.7% (m_once) — registers |
| func_001C1F90 | tu_001BF8E0 | 0x7D4 | 2 | the per-side words as a cast view past Big4E5BE0 (`T1BF_SIDE->t / mx / n`, 0x168D4..) and sc_ctrl's GsX view (`T1BF_GS->f4508 / f44D8`); the timer test as a materialised `T1BFBool due = --t[i] <= 0;`; the timer value as product then sum in two statements (`r = 6.0f * (r * r);` then `t[i] = r + base;`: one expression fuses to adda / madd); the limit computed in each arm of `i == 0` (the original duplicates it, with the 0x168E0 offset spilled in each); spill slots by declaration order (first declared = highest slot: flag 0xF0, kind 0xE0, n 0xD0); g declared before u (s4 / s3) |
| func_001C2770 | tu_001BF8E0 | 0xAE4 | 12 | PARKED 99.1% — see below |
| func_00330AD0 | tu_00329680 | 0x8EC | 1 | Rule 1 for both camera moves (`int k = D_005C1570[0];`, the size as the cell inlines' argument); `int trig = t329_trig(T329_CUR);` (as func_0032A530); the computer's pick `trig \|= 0x40;` before the call; three QVec locals (v, w, d) after `buf`; case 4 copied from func_00330620 |
| func_0032C910 | tu_00329680 | 0xA44 | 2 | as func_00330AD0, plus the kind / owner test `(u32)(t329_cell(D_005C1570[0])->kind - 1) < 2 && T329_GAME->sq[D_005C1570[0]].owner == 4`; the second camera move's square **through an enum index** `int k = T329_GAME->pl[(T329E)j].sq;` (the original computes the record address again; an int / u32 index reuses the one kept in s0 for the stores just before) |
| func_0032D360 | tu_00329680 | 0xAE8 | 4 | as func_0032C910 with `owner != 4 && j != owner && !t329_ishome(D_005C127A.size, D_005C1570[0])` - the home loop `for (i = 0; i < 4; i++) if (sq == t329_homese(s, (T329E)i)) return 1;` (an int index makes a pointer IV `t0 += 0x30`; the enum index keeps the address computed in each arm) and the function under `#pragma opt_rebuildconditionals off` (the `nop` after each arm's `lbu`, as func_00280D60); the size read inside t329_cell, not passed (k / size registers) |
| func_001C0930 | tu_001BF8E0 | 0xB34 | 8 | the rate at +0x58 through a block pointer (`T1BFMv *p = &e->f38;` in a block, both arms store `p->f20`: the original keeps `addiu v1, s3, 0x38` and stores `0x20(v1)`; an inline taking `&e->f38` folds it to `0x58(s3)`); `case 1: e->fB8 \|= 0x1000;` falling into `default: e->f7A = 0;` (the chain's last `b join; sb` is the default's delay-slot copy); the table row and the GameState level through cast views (`T1BF_SQ->r[i][0]` with T1BFSq = 0x780 pad + 3-byte rows, `((GameState *)&D_004DEAB0)->chara[i].f28`: the offsets stay in the load displacement; the direct forms fold them into `%lo`); `side`, `it`, `t`, `c` int (u8 locals are re-masked at each use); the cell to float through `(int)` (a u8 operand gives the unsigned conversion); the group value as one nested ternary (the if / else form threads the inner join); **q enum-typed** (`T1BFBool q = (e->fB8 & 4) ? T1BF_FALSE : T1BF_TRUE;`: int 0 / 1 is if-converted to `sltu; xori`, guide "A 0 / 1 index with branches"); `u32 n = func_00190F40(); func_00190F10(&pos, n + (q - 2));` (every one-expression form puts the call result second in the addu) |
| func_002C69E0 | tu_002C2160 | 0x8B0 | 10 | PARKED 98.7% — from func_002C7350's parked file; **`case 0: break;`** in the final switch (the original's jump table; without it a compare chain and every register shifts: 76.1% -> 96.4%); the third icon loop with its own counter j; step 4 `W.f385 = 0;` before `W.f344++;`. Left: `t2 = 0x80` before `addiu a2, x, -2` in the three icon loops and `lui D_0038E630` before the `sd zero, 0(sp)` in the four number calls (both also in func_002C7350) |

## func_00167AD0: what is exact, what is left

The parked file's header has the full list. In short:

- Exact: every loop has an enum counter (`T167Idx`; all six loops are entered with `b test`
  and recompute `o->w[i]` from i; the weapon pointer w is stepped beside i); the weapon kind
  tests (0x30..0x37, 0x14..0x1B) are beq chains = an inline `if (k == 0x30 || ... || k ==
  0x37) return 1; return 0;` (a `return a || b ...` value merges the chain into one range test
  `addiu -0x30; sltiu at, 8`, a `u8` parameter too; a switch gives a beq tree); the model
  instance's two link stores through an inline `t167_link(p, h, b)` (written in place, the
  second store reloads `o->f11C` and the bone byte is loaded after the first store);
  `D_0039C4C8` read into a local before the `% 2` of the side byte; `o->f181 > 1` and
  `o->f1BA <= 3u` for the `slti at` / `sltiu at` compares; the `f214 > 0` test and act_in
  (tu_00151020.c's) as `if (...) return 1; return 0;`; `D_00363010[i]` read into an int local
  before the vector copy (else MWCC loads the low byte with `lbu`); `m->f3C <= (int)atk->f06`
  (a u8 compared with a float without the cast gives the u32 -> float sequence).
- Left: (1) the s-registers. Original: o s0, atk s1, m (`&o->m`) s2, on1 / e / on s3, w s4,
  i s5, mi s6, on0 s7. Ours: m s7 and the five loop locals one lower. The five follow their
  declaration order as usual, but **m is coloured last whatever its declaration place or form**
  (initialiser, an inline returning `&o->m`, a cast, defined in each arm of the first if,
  before atk, through an inner block; on0 / on1 as if / ternary / `!= 0`). Defined twice
  (again before the trail block) its first web gets s2 and the whole top block matches, but the
  weapon loop then has s2 free (s7 unused, frame 0xF0). (2) `func_0014D760((void *)o->f11C,
  o->f155)`: the original loads a1 first and a0 in the jal delay slot (try an `int` first
  parameter - the batch 87 rule; not tried). (3) temps of the three blade-bit loops and a few
  padding nops.

## func_001C2770: what is exact, what is left

- Exact: the w->f0C switch written `case 0: f |= 0x200; case 1: case 2: case 3: f |= 0x400;
  case 4: f |= 0x800; break; default: f |= 0x1000;` (MWCC tests 4, 3, 2, 1, 0); both
  `w->f17 != 0` tests as a materialised T1BFBool; **D_004E2F70 and D_004C7850 through sized
  views** `(*(u32 (*)[1])D_004E2F70)[0]` / `(*(UBaseRec *(*)[1])D_004C7850)[0]` - the original
  reloads both after the stores through u, the incomplete arrays are CSE'd across them (guide
  "What forces a reload": 152 -> 13 bad at once); `int kind` (passed to func_001F8190 without
  the u16 mask); the angle wrap as an inline with returns, `return 6.2831855f + a;` (the add's
  operand order: `a += 2pi` and `a = 2pi + a` written in place both give `add.s a, a, c`);
  `s16 t = func_001F46B0(u, 0); v = hp + t * n;` (the mult's operand order); the cells through
  `.w` (lhu; the union copy gives lh); switches for `== 3 || == 4` and for the record index
  0xD / 0x1A / 0x1B (written in reverse: MWCC tests the last case first).
- Left: side and n swap s-registers in the version with the original's n block (an
  `int e = 0x184;` in both arms of the `& 8` test, stored after the if - this is what gives the
  original's unthreaded inner join `b L; addiu v0, 0x184`); the version with the one-if n block
  has the registers right. And the `b .+1` before the `2pi + a` add. The header lists the forms
  tried.

## Other changes in tu_001BF8E0

- T1BFRec f09 / f20, T1BFW f0C / f14 / f0E / f10, T1BFU f42..f4A and f58..f70 (as tu_001F2180's
  T1F2U); the views T1BF_SIDE (0x168D4 per-side words) and T1BF_GS (sc_ctrl.c's GsX), the macro
  T1BF_POS; externs D_004E2F84, D_004CA8AC, D_004C7950, D_004E5C68, D_003772B0, D_004E2FBB;
  prototypes of the callees of func_001C1F90 / func_001C2770.

- For func_001C0930: T1BFRec f06 / f07 / f1C / f1D, T1BFE f38 (new T1BFMv block: f0A, f20) and
  f6C / f74 / f78 / f7A / f7B / f7C / f7E / f7F (the pads are gone), the view T1BF_SQ of
  D_0038C9F0; externs D_004E2FBE, D_004E2FD6, D_004FC4AC (`T1BFE *[]`, ScenePreBattle.c says
  `PbFlag *[]`); prototypes func_00190F10 / 0x190F40 / 0x164F30 / 0x165450 / 0x1F80E0 /
  0x1F97F0 / 0x1F9850 / 0x20FE90 / 0x25C870 (the tu_001F6F20 / tu_0020ABD0 ones with this
  unit's T1BFE * for their entry types).

## Other changes in tu_00329680

- Prototypes func_0033E150, func_002E8770, func_0027C110, func_00289F90 (`int *`, the call
  passes NULL), func_0028A060, func_0033D680, func_0033DA40; the helper t329_ishome; the three
  functions static (`make_static.py`); the head comment.

## Other changes in tu_002C2160

- T2C2D: `u8 pad58[4]` became `int f58` (0x58, the third number of func_002C69E0's page).
  Unit-local; check_parked on the unit: 7 OK, scores unchanged.

## What remains of item 201

- tu_002C2160 func_002C5FC0 (0x8E0) and func_002CBBD0 (0xC40): not started.
- tu_001652F0 func_00166280 (0x9C0, VU0); tu_001B5390 func_001BE520 (0x9B0) and func_001BA1F0
  (0x9E0): not started.
- tu_00329680 func_0032B650 is still asm (not in this item's list).

## Other changes in tu_00167600

- `T167Wpn` (Weapon.c's Wp) completed: f44 model instance, f49 bone, the 0x4C bits (b4C_0 set
  up, b4C_1 lit, b4C_2 big, b4C_3 two blades, b4C_4 no blades, b4C_5 / b4C_6), b4D_0 trail, f60
  animation, f64 its time, size 0x70. `T167Fx` (0x30): f00 / f10 points, b24_0, f28 trail.
  New: `T167ChW` view (Chara + 0x290 four T167Wpn, + 0x450 ten T167Fx; macros `T167W(o)` /
  `T167FX(o)`), `T167Inst` (ModelInst2 as func_00167AD0 sets it: m1A0, f1FC, f201, b20C_4,
  f214), the prototypes of func_00167AD0's ten callees and `D_00363010[12]`, forward
  declarations of func_00169350 / static func_0016B040 / func_0016B100; `t167_held` moved up.
- func_00167600 / func_001676C0: the first parameter is the side byte (`int side`, Chara.f14E;
  func_00167AD0 passes `o->f14E`, func_0016E910 hands it to func_00211110's u8), not a Chara *.
  Same code.
- The parked func_00168AD0.c: its own T167Slot / T167ChW typedefs gave way to the unit's
  (`typedef T167Wpn T167Slot;`); score unchanged 84.8%.

## For the next review

- func_00167AD0 is one question away: how a `Mov *m = &o->m` local gets a register below
  every loop local with one web. A miniature study (od.sh) of "a pointer local equal to
  param + const, live across calls, against five real locals" could answer it.
- tu_002C2160: func_002C69E0 (98.7%) and func_002C7350 (99.0%) share their two residuals (`t2 =
  0x80` before the `-2` of the icon loops; `lui` of the number table before `sd zero, 0(sp)`).
  One study of func_002C2F70's call (its `u8 a` last argument) and of func_00314810's stack
  argument should fix both - and func_002C5FC0, the next on the list, has the same loops.
  Start func_002C5FC0 from `nonmatching/tu_002C2160/func_002C69E0.c` and keep `case 0: break;`
  if it ends with the same switch.
