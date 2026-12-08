# Batch 140 - tu_0027C110 group A in staging (harness only)

Queue item 140: write `staging/tu_0027C110.c` with group A of tu_0027C110 (0x27C110-0x2889A0,
97 functions; func_00287BF0 is C in src since an early batch): the run of accessors
0x2876C0-0x288170 and 12 small functions. Types are this file's own (read from a copy of
`src/tu_0027C110.c`, `include/sugoroku.h`, PartsSugo6.c's / ModelSugo6.c's views).

## Summary

- **71 of 71 MATCH** in `staging/tu_0027C110.c`, plus src's func_00287BF0 rewritten on this
  file's flag struct (MATCH): **72 / 72** checked against the live `include/` without `-I`,
  `--data` OK (one jump table, jtbl_0038C3A0); `tools/verify.sh staging/tu_0027C110.c` PASS.
- 69 matched at the first compile ("draft all, compile once"); the other three with
  `--variants` runs: func_00288110 and func_00285EF0 one each, func_00285C70 four (32 + 16 +
  32 + 16 forms from one `tools/gen_variants.py` template).
- **Nothing parked.** The 25 functions of 0x240-0x1700 stay `/* func_X: asm */` placeholders.
- No boundary change (both ends checked, below). No header was edited. loop_guards: 0 guards.
- About 60 tool calls in all: the 60 accessors are six families (getter / setter of a flag
  bit, by-index dispatchers through `.data` tables) written as two macros.

Check: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_0027C110.c --short --data`

## Functions

Runs = compiles of the whole file plus `--variants` runs for that function.

| address | size | runs | result / what made it |
|---|---|---|---|
| 0x2876C0 .. 0x287960 | 0x20 / 0x30 | 1 | MATCH - 18 accessors of flag set a (bits fa0..fa8): `T27_GET` / `T27_SET` |
| 0x287990 | 0x30 | 1 | MATCH - `return D_0036CA30[k]();` |
| 0x2879C0 | 0x50 | 1 | MATCH - `D_0036CA60[k](on); D_005C127A.f09 = x;` |
| 0x287A10 / 0x287AA0 | 0x90 | 1 | MATCH - `T27Msg *r = D_0038C430[pl[j].f15]; func_00244530(r[k].f2); return D_00396420[r[k].f0];` |
| 0x287B30 .. 0x287D80 | 0x20 / 0x30 | 1 | MATCH - 16 accessors of flag set b (fb0..fb7; 0x287BF0 is src's function) |
| 0x287DB0 .. 0x288000 | 0x20 / 0x30 | 1 | MATCH - 16 accessors of flag set c (fc0..fc7) |
| 0x288030 / 0x288060 / 0x2880A0 / 0x2880D0 | 0x30 / 0x40 | 1 | MATCH - getter / setter dispatchers of sets b and c |
| 0x288110 | 0x60 | 2 | MATCH - `if (p->f2 <= i) return D[p->f0]; return D[p->f0 + i];` (see idioms) |
| 0x288170 | 0x20 | 1 | MATCH - `return D_0038C980[k].f2;` (the original's label D_0038C982 is the folded member) |
| 0x283810 | 0x20 | 1 | MATCH - `return func_00281FD0(sq, j, a2);` |
| 0x286FD0 | 0x20 | 1 | MATCH |
| 0x286FF0 | 0x40 | 1 | MATCH |
| 0x287680 | 0x40 | 1 | MATCH |
| 0x287610 | 0x70 | 1 | MATCH - D_0039C894.cur (the label D_0039C898) |
| 0x285E50 | 0xA0 | 1 | MATCH - `u8` return: `return D_005BE12E[0] == 9 ? 8 : 7;` gets the `andi 0xFF` |
| 0x284ED0 | 0xE0 | 1 | MATCH - switch on D_005BE12C, case 1 `if (!ready_4E5BCE())` (types.h inline) |
| 0x285EF0 | 0x110 | 2 | MATCH - switch of 9 cases (jtbl_0038C3A0); `u8` return; the square in an `int` local (see idioms) |
| 0x286000 | 0x110 | 1 | MATCH - tail `return func_0028ADB0() ? 11 : 1;` |
| 0x2836D0 | 0x140 | 1 | MATCH - `n = D_005BE128[0] > 1 ? 1 : D_005BE128[0]; D_005BE128[0] -= n;` |
| 0x281E80 | 0x150 | 1 | MATCH - `if (pl[j].f00 >= sq[s].f0)` (u32 money against an s16 price: `sltu`), `!SgBits.b1` |
| 0x285C70 | 0x1E0 | 5 | MATCH - two inlines, `int j` (see idioms) |
| 0x287BF0 | (src) | 1 | MATCH - src's body on T27Turn (`T27_SET(func_00287BF0, fb2)`) |

## New idioms

- *Bit-flag accessor families* (0x2876C0-0x288000): `u8 x : 1` bitfields are allocated from
  the low bit of each byte. Getter `return D.f != 0;` = `lbu; andi 1` (bit 0) or
  `dsll32 31-k; dsrl32 31` (bit k), then `sltu v0, zero, v0`; setter `D.f = on ? 1 : 0;` =
  `sltu; sll k; and ~(1 << k); or; sb`. One macro per family, the `//@` tag line above each
  macro use; the struct over 8 bytes keeps the `lui` access.
- *A u8 local is masked again at every later use* (0x285EF0): `u8 sq = pl[j].f17;` passed to
  nine calls gave `andi a0, a2, 0xFF` before each call; `int sq` (the same `lbu`) did not.
- *Recomputed record address after a branchy block* (0x285C70): the original computes
  `D_005BE140 + j * 0x30` once for the "human player?" bit and the pad index, and again after
  the pad block for the square. With `u8 j` and direct members MWCC kept the pointer (55.6%);
  with `int j` and direct members it re-masked j (94.1%). What matched: `int j = T27_CUR;`, the
  bit and the pad read in an inline with a **`u8 j` parameter** (`t27_trig(u8 j)`), the square
  in an inline with an **`int j` parameter** (`t27_square(int j)`). The two parameter types
  make two different index values, so the second address is not CSE'd with the first, and the
  int one is not masked. Worth a try where an original recomputes an address that our C
  keeps in a register.
- *`slt at` against a materialised `slt v0`* (0x288110): `if (i >= p->f2)` gave `slt v0, a1,
  v0; bnez v0`; the same test written `if (p->f2 <= i)` gave the original's `slt at, a1, v0;
  bnez at` (same block order). Operand order of the source compare decides it here.
- *Source order of a load and an unrelated store* (0x285C70): `D_005BE12B[0] = D_005BE12A[0];
  D_005BE128[0] = 30;` (the original loads 12A first, the 12B store goes into the delay slot);
  the reverse order stores 128 before the load.
- Switch compare chains on a byte test the cases in descending order (`beq 2`, `beq 1`,
  `beqz`), with the case constants reused as call arguments (0x2836D0 `func_00288060(2, 1)`
  takes a0 / a1 from the compare registers) - plain `switch` gave it at the first compile.

## Promotion list

**Merge.** `src/tu_0027C110.c` becomes `staging/tu_0027C110.c`. `tools/promote.py` refuses
the current src (`already has //@ tags`: func_00287BF0 is C there), so either turn src back
into the skeleton first (func_00287BF0 becomes its `INCLUDE_ASM` line again; the staging
file has it) and run `tools/dk.sh python3 tools/promote.py tu_0027C110`, or replace the 25
placeholders by hand (`/* func_X: asm */` -> `INCLUDE_ASM("asm/nonmatchings/tu_0027C110",
func_X);`). There are no PARKED placeholders and no `staging/nonmatching/tu_0027C110/`.
Function order: tags + placeholders = src's 97 entries, compared (identical).

**Rows.** 71 functions become C; with func_00287BF0, 72 of 97.

**.rodata.** units.csv `tu_0027C110,c,0x27C110-0x2889A0,,,` ->
`tu_0027C110,c,0x27C110-0x2889A0,0x38C3A0-0x38C3D0,,` - only jtbl_0038C3A0 (func_00285EF0;
the C emits 0x24 bytes, the next item is 16-aligned at 0x38C3D0).
`tools/dk.sh python3 tools/rodata_range.py --staging staging/tu_0027C110.c` prints
0x38C3A0-0x38C9A0 because it runs on over D_0038C430 / D_0038C980, which the C declares
extern (it says so itself: "keep it an extern, not in the range") - end the range at
0x38C3D0. (0x38C3A0-0x38C430 would also be valid: jtbl_0038C3D0 / jtbl_0038C3F0 belong to
the asm functions 0x286110 / 0x286D40 alone and would move into their INCLUDE_ASM files.)
Externs in `.rodata`: D_0038C430 (`T27Msg [26][13]`, 0x548 bytes + 8 pad), D_0038C980
(`T27Msg [8]`), D_00396420 (message pointers, outside the unit's file-map row; only this unit
reads it).

**.data.** None needed. Option for later: the six function tables D_0036CA30 .. D_0036CAF0
(0x36CA30-0x36CB10: `T27Get [9]` + pad, `T27Set [9]` + pad, then four `[8]`) are now read
only by C functions; the first two items of the row (D_0036C9B0 / D_0036C9F0, 0x36C9B0-0x36CA30)
are read by the asm 0x27C110 / 0x27DF30. Defining a `.data` sub-range from C is the unsolved
case of guide §5, so they stay extern.

**.bss.** All extern: D_005BE120 .. D_005BE131 as incomplete `u8` arrays (lui-addressed);
D_005C127A as `T27Turn`; D_005C1570 as `int []`; D_005C5C30 as `T27Blk`.

**Linkage.** All global. Addresses in tables: the accessors (`.data` 0x36CA30-0x36CB10) and
the sugoroku mode entry in `.rodata` 0x374618 (mode 0x16: 0x287030, 0x287610, 0x286D40,
0x286FD0, 0x286FF0, 0, 0, 0x287680; splat shows them as floats). Callers in other units:
0x2879C0, 0x288060 (and asm 0x27CBB0 / 0x280520 / 0x280960 / 0x280D60 / 0x27FCE0 / 0x27C110).
Only same-unit callers (all matched as global; static candidates once their asm callers are
C): 0x281E80, 0x2836D0, 0x283810 (0x285EF0), 0x284ED0, 0x285C70, 0x285E50, 0x285EF0, 0x286000
(asm 0x286D40), 0x287990 / 0x287A10 / 0x287AA0 (asm 0x284800 / 0x286110 / 0x287030),
0x288030 / 0x2880A0 / 0x2880D0 / 0x288110 / 0x288170 (asm 0x284BE0).

**Headers.** Nothing moves. Includes: common.h, types.h, sugoroku.h, saveload.h, SeManager.h,
tu_0017BFE0.h, ModelSugo6.h, PartsSugo6.h. src's `Bits_5c1280` / `extern D_005C1280` go
(func_00287BF0 uses T27Turn now). Header candidates (local prototypes here, same types as
the definitions): `int func_00244530(int)` / `void func_00244580(int)` (SeManager.c; not in
SeManager.h), `void func_001D8860(void)` (StateBattle.c; not in StateBattle.h),
`void func_0028C210(void)` (asm; StateBattle.c has the same local copy), `void
func_0029C750(void)` / `func_0029C7A0` (PartsSugo6.c; not in PartsSugo6.h), `int
func_002E6F10(int)` / `void func_002E8770(void)` / `void func_002E9350(void)` (ModelSugo6.c; not
in ModelSugo6.h). The unit's own asm functions are declared at the top of the file
(`func_0027CBB0`, `func_0027EBA0`, `func_0027F780`, `func_00280520(int, int, void *, int)`,
`func_00280D60`, `func_00280FB0`, `func_00281420`, `func_00281FD0`, `func_00283830`,
`func_002845C0`, all int parameters per their entry code).

**Views (separate TUs, nothing breaks):**
- D_005C127A: ModelSugo6.c `u8 []` labels (7A / 7E / 7F), PartsSugo6.c `SgTurn` (0x16,
  `SgBits f0D` at 0x5C1287), here `T27Turn` (0x16; the same layout, with the flag bitfields
  fa0..fc7 at 0x0A..0x0D and fd1..fd7 = SgTurn's f0D.b1..b7). One struct in sugoroku.h is
  possible: SgTurn with T27Turn's bitfields in place of `pad06` / `f0D`.
- D_005C5C30: ModelSugo6.c `SgBlk`, PartsSugo6.c `PsSgBlk`, here `T27Blk` (only `a[2]`, each
  `T27ObjA *` with f1D4 = SgObjA.f1D4).
- The player record from 0x2E48: PartsSugo6.c `SgKey` has `int f0`; here `u32 f00` -
  0x281E80 compares it unsigned (`sltu`) with the square price (`lh`). sugoroku.h's SgPl
  (from 0x2E50) is used where it matched (func_00285C70's inlines).
- D_005C1570: PartsSugo6.c reaches it as D_005C1290.s.f260; here `extern int D_005C1570[]`.

## Unit boundary

Checked both ends (file map: low confidence):
- Before: tu_0027C0C0 (1 function, 0x27C0C0, no callers) dispatches through D_0036C990, a
  `.data` table of tu_0027B5C0's functions (0x27B910 ...): it goes with tu_0027B5C0, not here.
- After: tu_002889A0 (3 functions) reads only the shared sugoroku data (D_005BE140,
  D_0038C9F0, D_005C127F); its func_00288B30 is called by this unit and by tu_00289F90 /
  tu_0033BE60. Nothing of this unit's own data (`.bss` 0x5BE120-0x5BE13F, `.data`
  0x36C9B0-0x36CB10, `.rodata` 0x38C320-0x38C9A0) is used outside it except by the far
  units tu_00329680 / tu_00337D30 / tu_0033BE60 (globals D_005BE122 / 128 / 12A / 12C / 12E /
  130 / 131 / 134, func_0027C110 etc.).
- The rows stay as they are. File-map notes (no effect while `.bss` is extern): the `.bss`
  row tu_0027C110 0x5BE120-0x5BE144 should end at 0x5BE140 (0x5BE140 is the sugoroku block
  D_005BE140; D_005BE138 / 13C have no users); the flag bytes 0x5C1284-0x5C1286 inside
  tu_0028AFD0's row 0x5BE144-0x5C1294 are used only by this unit's accessors (the turn block
  0x5C127A-0x5C1290 is shared by PartsSugo6, tu_00289F90, tu_0028AFD0 and this unit).

## What remains

The 25 functions of 0x240-0x1700, all asm placeholders: 0x2845C0 0x240, 0x280D60 0x250,
0x286890 0x250, 0x286AE0 0x260, 0x286D40 0x290 (the event state machine, owns
jtbl_0038C3F0), 0x285670 0x2D0, 0x284BE0 0x2F0, 0x285940 0x330, 0x284800 0x3E0 (large from
here:) 0x280960 0x400, 0x280520 0x440, 0x280FB0 0x470, 0x27F780 0x560, 0x287030 0x5E0 (VU0,
mode init), 0x284FB0 0x6C0, 0x286110 0x780 (owns jtbl_0038C3D0), 0x288190 0x810, 0x27FCE0
0x840, 0x281420 0xA60 (owns jtbl_0038C320), 0x27C110 0xAA0, 0x27EBA0 0xBE0, 0x27DF30 0xC70,
0x283830 0xD90, 0x27CBB0 0x1380 (VU0), 0x281FD0 0x1700 (owns jtbl_0038C340).

Suggested next group: the nine under 0x400 (item 139 step 3 has five of them); 0x284BE0 calls
the matched dispatchers 0x288030 .. 0x288170, 0x286D40 calls the matched steps. Most of the
event functions share the shape of 0x281E80 / 0x2836D0 (a switch on D_005BE130, `>= 3` ->
8 / 7), so their drafts should go quickly.

## For the next review

- The unit can be merged now (72 of 97 C); the merge needs the skeleton step above since
  promote.py refuses a src with a C body, and the `.rodata` range must end at 0x38C3D0, not
  where rodata_range.py's first line says (tool chore: it should stop the range before an
  item the C declares extern - it reports them as such but still extends over them).
- Group A cost about 60 tool calls (69 of 72 at the first compile). A harness item for this
  unit could have held the nine functions under 0x400 as well; item 139 step 3 takes five
  of them in the real build.
- The u8 / int inline-parameter trick of 0x285C70 is new; it may help parked functions
  whose only miss is an address the original computes twice (a scan of parked headers for
  "recompute" / "CSE" would find candidates).
