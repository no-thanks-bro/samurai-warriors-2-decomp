# Batch 125 (real build): tu_0020ABD0's group A merged, tu_0023C8C0's small functions, tu_0020ABD0's group B

Queue item 125.

## Summary

- **Item 1 (merge)**: the 40 matching staging functions of tu_0020ABD0's group A (batch 126) are
  in `src/tu_0020ABD0.c`. sha1 OK at the first build; progress 30.407% -> 30.865%.
  `staging/tu_0020ABD0.c` deleted; the four parked files moved to `nonmatching/tu_0020ABD0/`
  (78.3% / 88.2% / 94.2% / 85.9%, the same as in staging). `tools/check_parked.sh`: 107 files OK,
  0 broken.
- **Item 2 (tu_0023C8C0)**: all 12 small functions match (13 of the unit's 23 functions are C now).
  Nine matched at the first compile of the full draft. 0x23C8C0, 0x23F180 and 0x23F220 needed one
  variants run each. Progress -> 30.998%.
- **Item 3 (tu_0020ABD0's larger functions)**: all four listed functions match (0x20B8A0,
  0x20BF40, 0x20FE90, 0x20CFF0). After the list, the session kept going in the same unit and
  matched three more of group B: 0x20FBB0, 0x20B440 and 0x20D2C0. tu_0020ABD0 now has 49 of 57
  functions in C: 4 parked, 4 untried.
- Final: **31.221%** (2014 / 4974 functions; 1955 at the start, +59). Every unit matches, sha1 OK,
  and the parked check is clean.
- Header moves: `types.h` got `SpbCam` / `D_005F3BB0`, `SpbObj` / `D_005F3C70` and
  `func_0034CC10`, moved from StatePreBattle.c. `SeManager.h` got `func_00244F10`.
  `config/units.csv`: tu_0020ABD0's `.rodata` is now 0x37BC30-0x37BCF0 (0x20CFF0's jump table
  jtbl_0037BCD0 is C now).

## Item 1: the merge

The batch 126 promotion list was followed as written. The staging types (T20AE, T20AU, T20AXZ,
T20ARec, T20ALife, T20A98, T20ABool) and helpers came along. `src/`'s D890 / D930 already matched
on the new types (42 / 42 before item 3). The `.rodata` range 0x37BC30-0x37BCD0 (three C jump
tables) worked at the first `--data` check. The re-run lines of the four parked files now point
at `src/tu_0020ABD0.c`.

## Item 2: tu_0023C8C0 (13 of 23 functions C)

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x23C8C0 | 0x30 | 2 | `T23Ptrs *const p = &D_0059AA44[0];` then the two stores (`hist` first) |
| 0x23C8F0 | 0xB0 | 1 | as drafted (k == 0xB block, then the 0xC if / else) |
| 0x23DCA0 | 0x130 | 1 | the mode_req inline (`t23_mode_req`, a copy of StateBattle.c's) |
| 0x23E660 | 0x130 | 1 | `pad_trig()` + an unused `pad_rep()` for p == 0, `pad1_trig()` for p == 1 |
| 0x23E790 | 0x280 | 1 | `padn_trig(k)` / `padn_rep(k)` with k = 0 / 4 |
| 0x23EA10 | 0xF0 | 1 | as drafted |
| 0x23EF90 | 0x100 | 1 | the same pad branch as 0x23E660 |
| 0x23F090 | 0xF0 | 1 | as drafted |
| 0x23F180 | 0xA0 | 2 | `SpbObj *const o` / `SpbCam *const s` at the top, the stores after the call |
| 0x23F220 | 0x1D0 | 2 | switch with `case 1` first; index local `int i = e->m - 1;`; the same const pointers |
| 0x2401F0 | 0x40 | 1 | as drafted |
| 0x240B70 | 0x30 | 1 | as drafted |

Types: `T23Ent` / `T23Ents` is this unit's view of sc_ctrl.c's ScEnts (D_004C7970), and
`T23Hist` / `T23Hists` covers the 0x4C9730 block (tu_0030B0B0, asm). The two block pointers at
0x59AA44 are `T23Ptrs`. The unit has no `.rodata` of its own.

## Item 3: tu_0020ABD0's group B

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x20B8A0 | 0x260 | 3 | two definitions (`u32 k = ...; u32 n = ...;`) in the original's load order |
| 0x20BF40 | 0x260 | 6 | the random block as the inline `t20a_rnd5(r)`; the u8 `f7B` read before it in each arm |
| 0x20FE90 | 0x290 | 2 | `lv > 1` / `lv > 5` (`sltiu at`); `QVec v = {r0, 0, r1, 0}` for the inner product |
| 0x20CFF0 | 0x2D0 | 6 | `{ T20A98 *p = &e->f98; p->f11 = d > SPR(f32, 0x170) ? 1 : 0; }` (see below) |
| 0x20FBB0 | 0x2E0 | 4 | template as 10 floats; locals ordered for the stack; `(int)` casts; `n <= 6` |
| 0x20B440 | 0x310 | 3 | `f34 == NULL ? 0xFFFF : f34->f00`; `>= 0.0f` then-arm; `t20a_rand16() & 1` |
| 0x20D2C0 | 0x340 | 2 | `u32 st = e->f7D;`; `T20ALife *l` with `l->f4 > l->f2` |

0x20CFF0 was stuck at 97.2% for five runs. The original keeps `addiu v1, s1, 0x98` and stores
`sb v0, 0x11(v1)`. Every plain spelling (direct member, local pointer, const pointer, identity
inline, cast, inline setter, `!(d <= x)`, if / else with two stores) folds it into `0xA9(s1)`.
Only the conditional expression `? 1 : 0` with the block-local pointer keeps it.

New in the unit for these: `T20ALife.f4` (0x84; `T20AE`'s pad is now `pad86`), the helper
`t20a_rand16()` (no 0xFFFF mask), the offset types `T20AOff10` / `T20AOff`, and
`extern f32 D_00369160[]`. Field.h (`func_0018FA80`) and tu_0018C480.h (`func_0018C8C0`) are
included now. New local prototypes: `func_001F9970` (tu_001F6F20.c, as the unit's other
tu_001F6F20 functions), `func_001659F0` (tu_00151020.c, declared there with its `Vec` =
QVec), `func_0016BCF0`, `func_00242560`, `func_002F7D30` / `8220` / `8B30` / `99C0`,
`func_0031F7A0` (asm owners).

## Parked

Nothing new. The four group A files are unchanged (`nonmatching/tu_0020ABD0/`).

## New idioms (also in guide §6, block "tu_0020ABD0 group B and tu_0023C8C0's small functions")

- A bool byte stored through a member pointer the original keeps: block-local pointer + `? 1 : 0`.
- A `.data` template read as int pairs: copy it as a struct of floats, index through a cast.
- Stack slots: same-class locals get their slots in reverse declaration order (0x20FBB0).
- u8 to float: `(int)c.x` gives `cvt.s.w`; the bare u8 converts as unsigned.
- Float-to-int casts written at each use instead of `int` locals (other temporaries).
- `n <= 6` for `slti at`.
- `t20a_rand16() & 1` after an earlier `t20a_rand()` (no 0xFFFF kept in a register).
- `ptr == NULL ? 0xFFFF : ptr->id` for the fall-through 0xFFFF arm.
- `u32` local for a state byte compared unsigned.
- tu_0023C8C0: const pointers to the two camera globals; the pad branch with an unused `rep`;
  switch cases in the original's order; an index local for the `-1`.

## What remains

- tu_0020ABD0: 0x20AC50 0x410, 0x20BBB0 0x390, 0x20E140 0xAC0 and 0x20F2E0 0x3B0 are untried.
  Four are parked: 0x20B750 78.3%, 0x20D840 88.2%, 0x20F690 94.2%, 0x210120 85.9%.
- tu_0023C8C0's ten larger functions (0x3F0-0xD00): 0x23C9A0, 0x23D6A0, 0x23DDD0, 0x23E200,
  0x23EB00, 0x23F3F0, 0x23F910, 0x23FD00, 0x240230, 0x2406E0.

## For the next review

- `tools/check_parked.sh` reports `header 75.5%` for `func_0020F690.c` (it scores 94.2%). Its
  header says "75.5% -> 94.2%" and the script reads the first number. This is cosmetic.
- `SpbCam` / `SpbObj` are now in types.h with StatePreBattle.c's member names (StatePreBattle.c
  still 25 / 25).
- Type conflicts left in place (different units' views): `func_0020FBB0` is
  `(T57E *, QVec *)` in tu_001D5740.c and `(T20AE *, QVec *)` here. `func_001FC110` is `void` in
  StgTexture.c and `int` here (it returns func_001FBB50's result). `func_0018C740` is `f32 *` in
  sc_ubase.c and `T20AXZ *` here. The mode_req inline has a fourth copy (`t23_mode_req`).
- tu_0020ABD0 has no header. Its functions that other units call are declared there with their
  own entry views; they could share one header once the entry has a single type.
- `docs/decomp_guide.md` had been saved with CRLF line ends during the batch. It is back to LF;
  the committed diff only holds the new text.
