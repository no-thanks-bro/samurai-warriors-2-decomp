# Batch 57: staging/StateShop.c started (harness only)

Scope: a from-scratch `staging/StateShop.c` for StateShop.c (text 0x2DD390-0x2E6190, 43
functions, `config/file_map.csv` line 315), its smallest functions first, "draft all, compile
once". Harness only: no `ninja` / `configure.py`, nothing under `src/`, `include/`, `config/`.
Scratch: `scratch_stateshop/` (git-ignored; variant generators `mkv_*.py`, `apply.py` which
puts one variant into the staging file, `park.py`, `mk_nonmatching.py`).

**Result.** 24 of 43 functions MATCH in the harness (6,080 bytes): all 26 functions under
0x400 bytes were attempted (23 match, 3 parked) plus one large one (func_002DE620, 0x410,
MATCH at the first compile). `tools/dk.sh python3 tools/mwcc_try.py staging/StateShop.c --short
--data` -> `24/24 match`, `data OK` for the three jump tables, exit 0.

The first compile of the 26 drafts matched 16; the rest took `--variants` runs (about 33 runs
in all, counting a whole-file run once).

| addr | size | result | runs | notes |
|---|---|---|---|---|
| 0x2DD390 | 0x160 | MATCH | 1 | state init (state table 0x3743B4) |
| 0x2DD4F0 | 0x220 | MATCH | 6 | statement order of three global stores (idiom 1), struct view for the stage record (2), `(u32)i` index (3) |
| 0x2DD710 / 0x2DD750 / 0x2DE4B0 / 0x2E5BC0 | 0x40 / 0x20 / 0x10 / 0x10 | MATCH | 1 | state-table entries |
| 0x2DE4C0 | 0x60 | MATCH | 1 | switch, C jump table jtbl_0038ED10 |
| 0x2DE520 | 0xA0 | MATCH | 2 | count read into a local before the loop (idiom 9) |
| 0x2DE5C0 | 0x60 | MATCH | 1 | `case 0: ... case 15: break; case 16: ...` gives the 17-word jtbl_0038ED40 |
| 0x2DE620 | 0x410 | MATCH | 1 | 12-way switch (case bodies in block order), jtbl_0038ED90, SceneChapterTitle's mode switch |
| 0x2DEA30 / 0x2E18D0 / 0x2E3700 | 0x30 / 0x20 / 0x20 | MATCH | 1 | member-by-member record copies (not struct assignment) |
| 0x2DF380 | 0x240 | **parked** 69.9% | 5 | loop IV colouring (below) |
| 0x2DFD20 | 0x190 | MATCH | 1 | 19-byte struct copy = MWCC's byte loop |
| 0x2DFEB0 | 0x90 | MATCH | 2 | `if (r->f17 >= r->rec.n) price = 0; else ...` |
| 0x2E03D0 | 0x100 | MATCH | 1 | `u8 k` parameter; 19-byte record copied to the stack and back |
| 0x2E1830 / 0x2E35F0 | 0xA0 / 0x110 | MATCH | 1 / 3 | price lists; 0x2E35F0: bitfields through a cast (idiom 4) |
| 0x2E18F0 | 0x2F0 | **parked** 84.0% | 4 | t-register colouring (below) |
| 0x2E2110 / 0x2E4510 / 0x2E4700 | 0x200 / 0x1F0 / 0x2C0 | MATCH | 3 / 2 / 2 | pad handlers (idioms 5-7) |
| 0x2E3720 | 0x320 | **parked** 88.4% | 8 (cap) | preheader colouring (below) |
| 0x2E5620 / 0x2E5690 / 0x2E60D0 | 0x70 / 0x130 / 0xC0 | MATCH | 1 | 0x2E5690: `switch` with `case 3: case 4:` body first |

## Types and data decided up front

- **One work block**: `extern ShopWork D_005C5430;` (0x800 bytes, 0x5C5430-0x5C5C30; every splat
  label 0x5C5434 .. 0x5C5C28 of the 72 the unit uses is a member, named by its offset with the
  label in the comment; `#define D D_005C5430`). Arrays: `item[2][4][5]` (ShopItem 0x10),
  `e280[8]` / `e2E0[32]` (ShopEnt 0xC: u32 price, u8 id, int f8), `rec[2][8]` (ShopRec 0x1C =
  price + a copy of the chara's 19-byte record + count), the two lists `a620[8]`/`n628` and
  `a62C[3]`/`n62F`/`f630`/`f631` (the layouts func_00311EE0 / func_00311F70 initialise: 8 x 0x36
  + count, 3 x 0x10 + count + two index bytes = 3), `pl[2]` (0x9A, count at 0x98). The file
  map's .bss row says 0x5C5430-0x5C5C48; ModelSugo6's block starts at 0x5C5C30 (batch 46).
- **.sbss**: `int D_0039C748`, `u8 D_0039C74C` (sub-state of 0x2DE4C0's switch), `u8 D_0039C74D`.
- **GameState D_004DEAB0** through cast views: `GS` = types.h `GameState` (`pl[p].chara`,
  `f4318[]`, `f432C[]`, offsets kept in the loads), `SGS` = a local view `ShopGs` (GameChara's
  8 19-byte records at +0x2C, `f2548[c][2]`, the lists at 0x2E0A / 0x2E12, 0x2E15, 0x44F8,
  0x4514). The bit arrays D_004E189E / D_004E18A5 and the list labels D_004E18BA / D_004E18C2 are
  used through their own labels where the original folds them.
- **Linkage**: everything global except func_002E18D0 / func_002E3700 (`static`, defined above
  their callers: the callers keep a0 / a3 / t-registers across the call). Outside users: two
  state tables in another unit's .rodata (0x3743B8: 0x2DD390, 0x2DD4F0, 0x2DD770, 0x2DE4B0,
  0x2DE4C0, 0x2DD710, 0x2DD750; 0x374668: 0x2E5620, 0x2E57C0, 0x2E5BC0, 0x2E5BD0, ..., 0x2E5690)
  and func_002E60D0 (StatePostBattle, tu_00278E50). All other functions are called only from
  the unit.

## Promotion list (for the real-build agent)

1. `config/units.csv`, between `tu_002BBF00` and `ModelSugo6`, rodata range in before configure:
   `StateShop,c,0x2DD390-0x2E6190,0x38ED10-0x38EDE0,,`
   The C object emits exactly jtbl_0038ED10 (0x28 + 8 pad), jtbl_0038ED40 (0x44 + 0xC pad),
   jtbl_0038ED90 (0x44 + 0xC pad) = 0xD0 bytes; each table has one user (0x2DE4C0, 0x2DE5C0,
   0x2DE620; checked in the asm: no other unit names them). No .data / .sdata / .bss from C.
   Outside the range and kept as asm data: D_0038EC50 / 70 / A0 (func_002DD4F0's tables,
   reached through externs), jtbl_0038ECE0 (0x2DD770, asm). Do not extend the range past
   0x38EF28 ("StateShop.c", used only by func_002E5200) until func_002E5200 is C.
2. configure, then batch 46's `promote.py` (placeholders: `/* func_X: asm */` and
   `/* func_X: asm -- PARKED ..., staging/nonmatching/StateShop/func_X.c */`, no `#if 0`
   blocks); compare the order with the skeleton (43 functions; the staging file is in address
   order and complete - checked). Move `staging/nonmatching/StateShop/*.c` to
   `nonmatching/StateShop/` (they are already in `--variants` form: helpers above the `//@`
   tag, `//== best`).
3. **Static functions with only asm callers**: func_002E18D0 / func_002E3700 stay `static` (as
   PartsSugo6's func_0029BA10, batch 55); the harness shows them emitted. If the build drops
   them (undefined reference from the asm callers), make them global - their own code is the
   same either way, only the parked callers need them static.
4. Headers (none changed here; each is a second C user of an existing local declaration):
   - `int func_00244080(void)`, `void func_002445C0(void)` (SeManager.c defines) -> SeManager.h
   - `void func_002A6A80 / 6CD0 / 6D50 / 6E60 / 6F30(void)` (SceneTitle.c defines) and
     `void func_002A6910(void)` (SceneTitle, asm) -> SceneTitle.h
   - `void func_0030C0C0(void)` / `void func_0030C100(void)` (owner asm; StateConfig.c, PartsSugo6.c
     have the same local copies) -> types.h
   - `extern int D_005EC5D8[]` (StateConfig.c has it) -> types.h (or saveload.h)
   - `extern u32 D_004E0BF8[]` (money) and `extern u8 D_004E18C5[]` (sc_ctrl.c local copies)
     -> types.h
   - `void func_0031DD50(void)` (BriefingCmnParts.c defines; no header yet) - keep local or
     make `BriefingCmnParts.h`
   - `extern u8 D_00378680[]`: same as MotionManager.c / StateConfig.c; **conflict (old)**:
     StateDemo.c declares it `StageTbl`. A shared declaration would be `u8[]` with StateDemo
     casting (as it already does: `((StageTbl *)&D_00378680)->st[st]`).
   - Unit-local and new: `ShopPad D_0043FA00[]` (pads of 0x68 bytes; [0] / [4] are types.h's
     `Pad43FA4C D_0043FA4C` / `D_0043FBEC` seen from 0x43FA00), all Shop* types, the other
     D_004E18xx / D_005EC59x / D_005D3004 / D_005EC7C8 / D_004E2FC4 externs (only this C file).
   No prototype conflicts with different types were found (grep of `src/` and `include/` for
   every symbol declared).
5. `--data` on the new file, then `ninja`. Expected +24 functions / 6,080 bytes.

## Parked (staging/nonmatching/StateShop/)

- **func_002DF380** (0x240) 69.9%: loop IVs. The original keeps the grid base in t7, the outer
  offset i*16 in s1 and the inner pointer s0 = t7 + s1 (+0x50); our forms either keep the index
  `i + 5j` and shift per access (best), put the base in an s-register (`&D.item[p][j][i]`), or
  merge base and offset into one pointer IV and give the loop variables t-registers (pointer
  `it += 5`). 5 runs; a study candidate ("2-D loop over a column: base + outer offset IV").
- **func_002E18F0** (0x2F0) 84.0%, **func_002E3720** (0x320) 88.4%: the two "buy" functions
  (pay, set the bought bit, remove the entry, insert the item into a sorted game list). All
  structure matches; the residual is t-register colouring around the insertion loop. In
  0x2E3720 the original never shares one `lui` between the list base (0x5C5430) and the count
  n628, and our struct does - the unit's .bss is probably several static objects in the
  original. 0x2E18F0 uses a stand-in `extern ShopGs D_004DEAB0x;` (GameState with the shop's
  members) - for the build, add `l2E0A[8]` / `l2E12[3]` at 0x2E0A / 0x2E12 to types.h GameState.

## New idioms (verified here; copy into the guide's §6)

1. **Three global stores whose schedule is reversed**: the original loads two .sbss words, then
   stores 18C5, FA8, FC4; it came from `D_004E2FA8[0] = D_0039C748; D_004E2FC4[0] = D_0039C74D;
   D_004E18C5[0] = 1;` (the constant store written last is scheduled first). 1 of 12
   permutations (statement order x locals) matched; locals for the two loads did not (0x2DD4F0).
2. **Record address with the base offset after the index**: `addu v1, base, i*34; addiu t4, v1,
   0x1E60` = a struct view of the table, `&((ShopTblSt *)D_00378680)->st[i]` (`ShopTblSt` = pad
   0x1E60 + `ShopSt st[]`); `(ShopSt *)(D_00378680 + 0x1E60) + i` folds 0x1E60 into `%lo`.
3. **`(u32)i` on a cast-view index** (`GS->f4318[(u32)i]`) stopped an `i*4` pointer IV (`addiu
   t4, 4` in the loop's delay slot) where the original recomputes `sll; addu` per use; a `u32 i`
   loop counter did not (0x2DD4F0; same mechanism as the guide's `m->f80[(u32)i + 2]`).
4. **Two hoisted `lbu`s of one flag byte, no `andi 0xFF`**: read the bitfields through a cast,
   `((ShopBits *)D_004E18C9)->b4` / `->b5` (even to the same type; `extern ShopBits
   D_004E18C9[]`); `D_004E18C9[0].b4` and `D_004E18C9->b4` load the byte once and add `andi 0xFF`
   per bit (0x2E35F0).
5. **Uninitialised pad words on the "neither player" path**: `int trig, rep` (not `u16`); u16
   locals add an `andi 0xFFFF` at the merge and move both to other registers (0x2E4510, 0x2E2110,
   0x2E4700; the uninitialised path coalesces them with a0 / a1).
6. **Indexed pad test through one base**: `ShopPad *pd = &D_0043FA00[k]; if (pd->f64 & 1) return
   (pd->f65 & 1) == 1; return 0;` keeps `lbu 0x64(a2)` / `lbu 0x65(a2)`; `trig` / `rep` read as
   `D_0043FA00[k].trig` (folded, `%lo(+0x4C)`), as the original.
7. **`slti at` for a count test**: `else if (D.n62F > 1)` (`>= 2`, `!(< 2)`, `2 <=` give `slti v1`;
   0x2E2110). In the insertion loops, every compare written bound-first (`lv > x`, `me.f1 > c.f1`,
   `id > e2`) gave `slt at` instead of `slt v0`.
8. **Fall-through zero store**: `slt v1, a, b; bnez v1, Lcompute; ...; b join; sw zero` = `if (a
   >= b) p = 0; else p = ...;` (`!(a < b)` the same; `a < b` first or a ternary differ; 0x2DFEB0).
9. **A loop bound read once before a loop with pointer stores** = a local (`lim = SGS->..;
   for (...; n <= lim; ...)`); the expression in the condition reloads it every iteration
   (0x2DE520).
10. **Set a bit once** (`and; bnez; or; sb` with the mask `andi` after the address): an inline on
    the byte pointer and a `u8` mask, `shop_bset(&f[n >> 3], 1 << (n % 8))`, `static inline void
    shop_bset(u8 *p, u8 m) { if (!(*p & m)) *p |= m; }` (0x2E3720; forms computing the mask in
    the helper put the `andi` before the address and swap registers).
11. **First compare from a register, later ones reloaded through hoisted addresses** (the sorted
    insertion loops): a block-local copy inside the loop guard, `k = n; if (k > 0) { int lv =
    T12->r[id].f0; do { ... if (lv > T12->r[e2].f0) break; if (T12->r[id].f0 == T12->r[e2].f0)
    ... } while (k > 0); }`, the table as a struct cast view (`ShopTbl12` = pad 0x1890 +
    `{u8 f0, f1, pad[10]} r[]`). The same expression in all compares is CSE'd; a local before the
    `for` is loaded before the guard.
12. **`u32` for a long-lived id** (with `(int)id` where the original compares or divides signed)
    gave the original's register for it (a3 vs a2) in 0x2E3720.
13. **Member copies, not struct assignment**: `lbu/sb 4, lw/sw 0, lw/sw 8` (12-byte record) =
    `a->id = b->id; a->price = b->price; a->f8 = b->f8;` in that order; a 19-byte align-1 struct
    assignment is MWCC's `lb/sb` count loop (0x2DFD20, 0x2E03D0).
14. **A 17-word jump table with only the last case doing something**: `switch (m) { case 0: ...
    case 15: break; case 16: X; break; }` keeps the table (0x2DE5C0).

## What remains (19 functions)

- Parked: 0x2DF380 (0x240), 0x2E18F0 (0x2F0), 0x2E3720 (0x320).
- Never attempted, all >= 0x400: 0x2DD770 (0xD40), 0x2DEA60 (0x920), 0x2DF5C0 (0x760),
  0x2DFF40 (0x490, FPU), 0x2E04D0 (0x700), 0x2E0BD0 (0xC60), 0x2E1BE0 (0x530), 0x2E2310 (0x670),
  0x2E2980 (0xC70), 0x2E3A40 (0x490), 0x2E3ED0 (0x640), 0x2E49C0 (0x420), 0x2E4DE0 (0x420),
  0x2E5200 (0x420), 0x2E57C0 (0x400), 0x2E5BD0 (0x500).
- **Suggested next group**: func_002E5200 (0x420, the only user of "StateShop.c" at 0x38EF28) +
  func_002E57C0 (0x400, the state update: a 4-way switch on D.f778 and a 17-case jump table
  jtbl_0038EF40 calling eleven unit functions; already read, straightforward) + func_002E5BD0
  (0x500, jtbl_0038EF90 / jtbl_0038EFC0). With those three in C the rodata range can grow to
  0x38ED10-0x38EFF0 (the asm tables in between - EDE0 / EE50 of 0x2DFF40, EEC0 of 0x2E2980 - have
  one owner each and migrate). Then 0x2E49C0 / 0x2E4DE0 (0x420; 0x2E4DE0 returns int, used by
  0x2E57C0).
