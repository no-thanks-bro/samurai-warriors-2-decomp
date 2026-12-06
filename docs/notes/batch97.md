# Batch 97: batch 96's fixes, parked functions with a lead, loop-guard templates (real build)

## Summary

- **Item 1, batch 96's fix files**: the four MATCH files applied (StateShop 0x2E0BD0, Stage
  0x194420, ScenePreBattle 0x2DAAA0, SeManager 0x245560; 4,560 bytes) and their parked files
  deleted; the two NOT A MATCH files (StatePreBattle 0x231C50 96.2%, cmnparts 0x1AF990 83.2%)
  became the `//== best` of their parked files. `staging/fixes/` is empty.
- **Item 2, guide**: the block "Register numbering: declaration order and later webs (batch 96)"
  plus the qualifiers in "Declaration order of locals", batch 84's block and batch 91's block
  (batch 91's note "declaration order of i changed nothing" corrected).
- **Item 3, tools**: `mwcc_try.py --data` on a file with no `//@` function (an all-parked staging
  file) only compiles it, so `tools/verify.sh staging/X.c` no longer fails with "No functions";
  batch 96's `scratch_web/regs.py` / `classify.py` are now `tools/od_regs.py` /
  `tools/scan_regonly.py`, each with a usage docstring.
- **Item 4, parked functions with a lead**: font 0x146370 and 0x1471D0 **MATCH**; MiniMap
  0x21CC70 60.2% -> **95.7%** (same-unit callees made static); StatePostBattle 0x22BEA0 43.4% ->
  46.7% (the branchy 0/1 solved); StatePreBattle 0x231C50 96.2% -> 96.5%; tu_00332E20 0x335220,
  RelayCamera 0x343800, Stage 0x194F50, tu_0021DBE0 0x21DBE0 unchanged.
- **Item 5, loop-guard templates** (smallest first): tu_00196E60 0x197070 **MATCH** (plus its
  two getters 0x1971B0 / 0x1971E0 with the same table type), sc_ctrl 0x187F60 **MATCH**, Field
  0x18CF00 **MATCH**; tu_00304880 0x304AB0 **parked 69.7%** (matches standalone, see below).
- **Gain**: 11 functions, 6,960 bytes (fixes 4,560 + font 816 + item 5 1,584). Parked: 1 new
  (0x304AB0), 6 parked files removed.

## Per function

| function | size | runs | result | what did it |
|---|---|---|---|---|
| StateShop 0x2E0BD0 | 0xC60 | - | MATCH | batch 96 fix (head macros SHOP_RAND / SH_FOUND, ShopDef2 view above the tag) |
| Stage 0x194420 | 0x160 | - | MATCH | batch 96 fix (STG_RELOC macro) |
| ScenePreBattle 0x2DAAA0 | 0x260 | - | MATCH | batch 96 fix |
| SeManager 0x245560 | 0x1B0 | - | MATCH | batch 96 fix |
| font 0x146370 | 0x40 | <= 4 | MATCH | `r = r >= n ? 8 : r;` (the reversed ternary gives the `b` over the empty arm) |
| font 0x1471D0 | 0x2F0 | <= 4 | MATCH | `((FontRec *volatile)rec)->wtab == NULL` for the width-table test |
| MiniMap 0x21CC70 | 0xDE0 | <= 3 | 95.7% | five same-unit callees static (the "v0 gap"); loop head `bits = 0; for (i = 0, it = ...; ...)` |
| StatePostBattle 0x22BEA0 | - | <= 4 | 46.7% | `SpoF5 f_ = (x) == 0 ? SPO_F0 : SPO_F1;` (enum 0/1) |
| StatePreBattle 0x231C50 | - | 1 | 96.5% | the do-while form with `u8 *ps = &gc->fC4` inside the guard |
| tu_0021DBE0 0x21DBE0 | - | 4 | 97.6% | nothing moved (header lists the tries) |
| tu_00332E20 0x335220 | - | <= 4 | unchanged | declaration order / prototypes do not move k / q |
| RelayCamera 0x343800 | - | <= 4 | unchanged | CSE'd sums are compiler values; real sum variables schedule worse |
| Stage 0x194F50 | - | <= 4 | unchanged | later-web forms move registers, declaration order does not |
| tu_00196E60 0x197070 | 0x140 | 1 | MATCH | enum counter + pointer IVs, vu0MulMatrix; the matrix declared second gets the lower slot |
| tu_00196E60 0x1971B0 / 0x1971E0 | 0x30 each | 1 | MATCH | `return D_004DDFC0.b[SPR(int, 0x88C)];` / `.a[...]` |
| tu_00304880 0x304AB0 | 0x130 | 2 | parked 69.7% | see "Unit boundary" |
| sc_ctrl 0x187F60 | 0x1C0 | 3 | MATCH | see "sc_ctrl 0x187F60" |
| Field 0x18CF00 | 0x2D0 | 5 | MATCH | see "Field 0x18CF00" |

## Item 4 details

### MiniMap 0x21CC70: the v0 gap (60.2% -> 95.7%)

The original's short temps avoid v0 all through the function; ours used v0. MiniMap 0x21CC70
calls several functions of its own unit; the rule "v0 is live at the exit of a void function"
(docs/notes/reg_study.md) keeps a temp out of v0 when a path reaches the exit without a call
that clobbers v0, and a static callee defined above that never writes v0 does not clobber it.
`src/MiniMap.c` now defines func_00219CD0, func_00219F60, func_0021A460 (prototype and
definition), func_0021B000 and func_0021B120 as `static`; the unit still matches 20 / 20 and the
build's sha1 is unchanged. What is left (52 bad, in the parked file's header):

1. both MN_ARROW heads, about 21 bad each: an index / base schedule; 8 spellings tried
   (`mk_tcc70.py` forms: order of `am` / `r`, `MN + K`, a buffer pointer, a cast address) gave
   no change;
2. the last pt / ent loops, about 10 bad: they call func_0021A820 / func_0021ABF0, which are
   still asm. Both were checked to never write v0 and to make no calls, so they need to be static
   C above 0x21CC70 before those temps can match.

### StatePostBattle 0x22BEA0 (43.4% -> 46.7%)

The branchy 0/1 (class 1 of the header) is solved with an enum value (batch 90's rule: an enum
is never constant-propagated): `typedef enum { SPO_F0, SPO_F1 } SpoF5; #define SPO_F5(dst, x) {
SpoF5 f_ = (x) == 0 ? SPO_F0 : SPO_F1; (dst) = f_; }` gives the original's `bnez` arms in their
order. Class 2 (the 8x-unrolled shift loop's IVs) remains.

### The temps study candidates (0x335220, 0x343800, 0x194F50)

Batch 96's numbering rule reaches real variables only. In all three the differing registers
belong to compiler values (CSE'd sums, an `andi` result that interferes with `id`, temps of a
later web), so declaration order did not move them; later-web forms move some registers but not
to the original's. They need a separate study of how MWCC numbers temps / CSE values.

### StatePreBattle 0x231C50 (one run)

The do-while form with the pointer declared inside the guard (`if (i < n) { u8 *ps = &gc->fC4;
do { ... } while (++i < n); }`) is 96.5% (10 bad). The next idea is in the parked file: ps as a
later web (`u8 *ps = &gc->fC4; u8 sel = *ps;` at the top and `ps = &gc->fC4;` again before the
loop).

## Item 5 details

### tu_00196E60 0x197070 (MATCH, first run)

Two matrix tables `D_004DDFC0.a[k][10]` / `.b[k][10]` (`T196Mats`: 0x30 pad, then two [2][10]
arrays of 0x40 matrices - the index math `k * 0x280` plus 0x30 / 0x530). The loop `for (i = 0; i
< 10; i++, a++, b++)` with an enum `i` keeps the constant-init guard and the pointer IVs; the body
is two func_002210F0 calls, func_001434E8 / func_001435A8 (libvu0, gcc) with the scratchpad
vector 0x700000C0 and `vu0MulMatrix(a, &m, &v)`. The getters 0x1971B0 / 0x1971E0 return `&b[k]` /
`&a[k]` for k = the scratchpad word 0x88C. The unit now includes types.h, vu0.h and macros.h.

### Unit boundary: tu_00304880 0x304AB0 (parked 69.7%)

The body is right at the first run (enum counter, `vu0Distance`, the camera flag bit as a
1-bit field). The only difference: the original keeps the parameter p in **a1 across `jal
func_003024E0`** (`daddu a1, a0` before, `daddu a0, a1` after). MWCC does that only for a callee
defined earlier in the same file whose code never writes a1. func_003024E0 is at 0x3024E0 in
**tu_00302200** (an asm unit, `asm/tu_00302200.s`), a 0x20-byte leaf (`return D_005EC090 + (u8)id
* 32;`). With that leaf pasted in front as `static u8 *func_003024E0(u8 id)`, 0x304AB0 matches
75 / 75, the nop after `bc1t` included. So tu_00302200 and tu_00304880 look like one source file
that our split cuts in two. Parked in `nonmatching/tu_00304880/func_00304AB0.c` (the header has
the static line).

### sc_ctrl 0x187F60 (MATCH, 3 runs)

The loop-guard scanner's hit here is not a loop guard: `k = 15` on one path before `if (k <
0x1A4 && p[5] == 0)`. Plain C, with four details (first draft 80.0%):

- s set after the loop (`s = (ScMsgW *)&D_004C90A0;`); a `const s` at the top is set in the
  prologue;
- the 1 of `s->f14C = 1` reused for f118 (`one = 1; s->f14C = one; ... if (p[2] == 0) one = 0;
  s->f118 = one;`) - 87.3%;
- the cast view `((UBaseRec *)D_004C7850[0])[k].f06` (the plain index loads the table pointer
  before the index math) - 99.1%;
- the loop `for (u = D_004E5BE0.unit, j = 0; j < 0x184; j++, u++)` - the pointer initialised
  first (`j = 0, u = ...` and `&D.unit[j]` were 2 bad: the `daddu t2, zero, zero` position).

`ScMsgW` is a word view of D_004C90A0's message block (Sc4C90A0.f8 holds the words 0x110..0x124),
`sc_live` the `(fl & 1) && !(fl & 0xC40002)` inline (as ScenePreBattle's pb_live).

### Field 0x18CF00 (MATCH, 5 runs)

The stage-file loader (calls func_0018CC10, the three leaf copies, func_0018CCD0, then builds
h->f8's two u16 tables, the three 16-byte entries at h + 0x70, the 32 x 32 grid h->f4 and the
entry floats). First draft 83.3%; then:

- func_0018CEA0 / 0x18CEC0 / 0x18CEE0 made **static** (the original keeps a0 = h across them;
  their only caller is 0x18CF00) and the table write through a member view `((FldHdrT
  *)h)->tbl[j]` (FLD_TBL's cast swaps the `addu` operands) - 87.6%, the extra nop after the
  first loop appeared too;
- the cell pairs copied as `u32 a; *(u16 *)&a = info->f4;` and read as `((u8 *)&a)[0]` / `[1]`
  (the original's slots are 4 bytes apart at 0x58 / 0x54 / 0x50, below parts at 0x5C; u16 locals
  are packed 2 apart above the others; block scope changed nothing) - 94.9%;
- in the entry loop `k`, `a`, `b` loaded before `e = &...e[k]` - MATCH.

`void func_0018CF00(StageHdr *h, ...)` in Field.c's prototype (was `void *a`); the entries and
fF8 are a local view `FldHdrE` (StageHdr has padding there).

## Tools

- `tools/mwcc_try.py`: `compile_check_only()` - with `--data` and no `//@` functions it prints
  `0/0 match (no //@ functions: compile check only)` and exits 0, or `COMPILE ERROR` and exits 1
  (checked through `tools/verify.sh` with an empty and a broken scratch file).
- `tools/od_regs.py` (from scratch_web/regs.py) and `tools/scan_regonly.py` (from
  scratch_web/classify.py), usage in their docstrings; guide §2 mentions both.

## Guide

- §6 "Register numbering: declaration order and later webs (batch 96)" and the qualifiers (item
  2).
- §6 the 0x22BEA0 "Not solved" line rewritten (solved with the enum; class 2 open).
- §6 "Loop pragmas as plain C": the item 5 results.
- §6 new block "Batch 97": the reversed ternary, the volatile pointer cast, all same-unit callees
  static for the v0 gap, the argument register kept across another unit's function (unit
  boundary), the reused constant 1, pointer / counter init order, the cast view of a loaded
  table pointer, the late `s = &G`, u16 copies into u32 stack slots, the enum counter with
  pointer IVs, and that batch 96's numbering does not reach temps.

## Checks

- `tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c --data` for every changed unit: all match
  (sc_ctrl 99 / 99, Field 41 / 41, tu_00196E60 4 / 4, MiniMap 20 / 20, font 12 / 12).
- Full configure + ninja after items 1-4: sha1 OK.
- `tools/check_parked.sh`: 86 files, OK 86 (MATCH 2 = Stage 0x195130 / 0x1954B0, standalone
  only as before), BROKEN 0 (StateShop 0x2E18F0 had duplicate ShopDef2 / ShopTbl2 / T2 lines
  after item 1; removed).

## What remains / next

- Item 5's larger candidates: tu_00236970 0x238780 (0x2D0), 0x2374F0 (0x5A0), Field 0x18DE30
  (0x5E0); StgAmbient 0x21FE00 is C already.
- MiniMap 0x21CC70: func_0021A820 / func_0021ABF0 as static C first.

## For the next review

- **Unit boundary tu_00302200 / tu_00304880**: 0x304AB0 proves the two are one source file
  (a1 kept across a call into tu_00302200). Merging them (or at least giving func_003024E0 a C
  definition in front of 0x304AB0 in one object) is a config decision for the review.
- **MiniMap 0x21CC70** (95.7%) waits for func_0021A820 / func_0021ABF0 as static C (both never
  write v0 and make no calls).
- **MiniMap.c static change**: five functions became static; worth a look when another unit
  wants to call them (none does now).
- **Temps study candidate**: tu_00332E20 0x335220, RelayCamera 0x343800, Stage 0x194F50 differ
  only in compiler values that batch 96's numbering rule does not reach.
- StatePreBattle 0x231C50: the later-web idea for ps is written in its parked file.
- tu_0021DBE0 0x21DBE0 (97.6%): still open (the extension at `found` looks like an int -> s16
  conversion of the CSE'd t9; nothing tried reproduces it).
- The guide qualifiers of item 2 are done.
