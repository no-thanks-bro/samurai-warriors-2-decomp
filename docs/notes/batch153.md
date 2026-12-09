# Batch 153 (real build): large functions of tu_001A1EB0, tu_0023C8C0, tu_0027C110

Queue item 153. The run was cut by the usage limit once and resumed; nothing was committed
before the resume.

## Summary

| function | size | result | runs |
|---|---|---|---|
| func_001A32C0 | 0x410 | **MATCH** | 2 |
| func_001A2830 | 0x420 | **MATCH** | 5 |
| func_001A7580 | 0x400 | parked 96.1% (new file) | ~30 (family study, see below) |
| func_001A6FD0 | 0x2D0 | parked 28.0% / 65.0% -> **92.9%** (file rewritten) | (same study) |
| func_001A72A0 | 0x2D0 | parked 73.3% -> **95.1%** (file rewritten, no pragma) | (same study) |
| func_001A2C50 | 0x670 | parked 92.2% (new file) | ~16 |
| func_001A1F20 | 0x870 | not started (m2c read only, see "What remains") | 0 |
| tu_0023C8C0 0x2406E0 / 0x23C9A0, tu_0027C110 0x287030 | | not started (budget) | 0 |

Two functions added (0x830 bytes). Over the run cap on 0x1A7580 (about 30 runs against 12) on
purpose: the lever found there serves three functions, and two of them gained 20-60 points.

New in src/tu_001A1EB0.c (unit-local views only; **no types.h change**, no prototype changed):
`T1ASnap` (0xA64) + `T1AGs.sn2` at 0x38AC; `T1AGs.f44E4` (u8, = D_004E2F94) and `f44E8` (int, =
D_004E2F98); the table view `T1ATbl.st[0x38][0x22]` (was `[1]`) + `itm[0x1A]` (`T1AItm`, 0x13: id,
f1, n, k[8], v[8]) at 0x25D0; `T1AIt` (GcItem seen as id, f1, k[8], v[8], n) and `T1AKey`; the
prototype `void func_001A2830(GcItem *)` moved into the unit's list. The .rodata range stays
0x377BC0-0x377CD0 (no new C uses a table at 0x377CD0..0x377D10: both new switches are compare
chains). check_parked: 14 files OK, 0 broken.

## tu_001A1EB0

No function of 0x200-0x400 was left without a parked file, so the item starts with the five
large ones, smallest first.

### func_001A7580 (0x400) - parked 96.1%, and the save-copy family

The third member of the save-copy family (func_001A6FD0 save / func_001A72A0 restore, both parked
in batch 149): it fills the SECOND board snapshot at GS + 0x38AC (D_004E235C). New in the unit:
`T1ASnap { u32 f0; T1ABd bd; }` (0xA64) and `T1AGs.sn2` at 0x38AC (it fills the gap to `mode` at
0x4310 exactly; GS + 0x2E48 = f2E48 + bd is the first one).

What the template runs found (all three functions):

| lever | effect |
|---|---|
| destination a member of the cast view, `T1ASnap *s = &GS->sn2;` | strict load / store alternation in the byte loops (an extern `D_004E235C` lets MWCC batch three loads): 49% -> 70% |
| loop 3 (GS + 0x2DCF) as a DIRECT member `D_004DEAB0.pad2648[0x2DCF - 0x2648 + i]` | through the cast view its base was CSE'd with loop 1's, whose IV became a `daddu` copy: 70% -> 95.3% |
| loop 2 (0x2DBE) direct | its remainder folds `%lo(D_004E186E)` as in the original |
| one counter `i` for every loop, the player loop too | a separate k got the highest register |
| (0x1A6FD0 / 72A0) the ch / of base a pointer local `d = &GS->bd` assigned right before the player loop | the original's `D_004E18FC + k` every pass; d set at the top shifts every register |
| (0x1A7580) the 8 stat words copied again after the struct copy: `for (j < 8)` | fully unrolled, ch[] reloaded per word as the original |

Results: func_001A7580 96.1% (14 bad), func_001A6FD0 28.0% / 65.0% (pragma) -> **92.9%**,
func_001A72A0 73.3% (pragma) -> **95.1%** (no pragma needed any more).

**The one class left in all three: loop 1's remainder** (0x801 bytes at GS + 0x25AA, unrolled 8x
+ 1). The original computes `addu v1, GS, i; lbu 0x25AA(v1)` with a fresh `lui / addiu` of GS
(the same register then is loop 2's IV). Every constant-base spelling gives `addiu a0, i, 0x25AA;
addu a0, GS, a0; lbu 0(a0)`: `GS->f25AA[i]`, `*(GS->f25AA + i)`, `((u8 *)GS)[i + 0x25AA]`,
`((u8 *)GS + i)[0x25AA]`, `(&((u8 *)GS)[i])[0x25AA]`, row pointers `((u8 (*)[1])GS)[i][0x25AA]`,
1-byte struct arrays, nested structs `((T *)&D_004DEAB0)->s.a[i]`, a `[1][0x801]` member, an
inline returning GS, a u32 index (sltiu: wrong anyway). The direct element
`(&D_004DEAB0.chara[0].pad0[i])[0x25AA]` folds `%lo(D + 0x25AA)`; a struct-pointer cast of `(u8
*)GS + i` kills the unrolled IV (66.7%). Only a pointer VARIABLE `g = GS` gives `(i + g) +
0x25AA`, but g then stays in a register (no fresh lui, IV `addu a2, g, i`): 96.1%. MWCC's front
end seems to put the array offset into the index whenever the base is an address constant. One
fix would match three functions (0x400 + 0x2D0 + 0x2D0): worth a minimal study (`tools/od.sh`).

### func_001A32C0 (0x410) - MATCH in 2 runs

The stage's item for player p (ItemModel.c calls it): the stage index st from the stage id (two
sparse switches: D_004E2FC4 when bit 2 of D_004E2F70 is set and the player is chara 6 / 12,
otherwise `stg_cur()` with 24 cases), a GcItem from `TBL->itm[st]` (kinds >= 10 become 10 / 0) in
a local T1ADrop, `func_001A2830(&d.it)`, then into the first drop slot with owner 2. As
func_001A3C40: the cases written in body order (MWCC's compare chain runs in reverse). The one
miss of the first compile (77.5%): skip / st swapped registers. **`int st; int skip; ... skip =
0; st = 0;`** (declared without initialisers, set as statements, st first) matched; every order
with initialisers was 2 bad.

### func_001A2830 (0x420) - MATCH in 5 runs

Sorts a GcItem's eight (kind, value) pairs by the key `(10 - kind) * 100 + value` (insertion sort,
largest first) and writes them back (`10 - key / 100`, `key % 100`). Levers, in order:
- **the item seen as two arrays** (`T1AIt`: `k[8]` at 2, `v[8]` at 0xA): with GcItem's own
  `v[i]` / `v[8 + i]` MWCC builds other code entirely (15-17%); two arrays: 98.1%;
- the key array of **one-int structs** (`T1AKey key[]`, copied whole in the shift `key[j + 1] =
  key[j]`): the original's `lwc1 / swc1` move; an int array gives `lw / sw` (92.3%);
- the held key a **`long`** (`dsll32 / dsra32` before the store): 99.2%;
- the array **one longer than used** (`key[9]`): the 0x150 frame (0x140 with `[8]`; an extra
  local does not do it).

### func_001A2C50 (0x670) - parked 92.2%

A random item into the first free drop slot (see the file's header for the whole logic). What
moved it (34% -> 92%):
- the LCG as an expression **macro** with `n ? rand % n : 0` (the explicit zero test of the one
  draw with a variable modulus); the luck term **an inline function** `t1a_luck(be, chara)`: its
  loads go before the seed update as in the original (34% -> 76%); as a macro or written out
  the seed is computed first;
- D_004E2F94 is a byte here: the new member `GS->f44E4` (lbu, re-masked at each use);
- D_004E2F98 read into a block local through a sized view `(*(int (*)[4])D_004E2F98)[0]`:
  types.h's incomplete `int D_004E2F98[]` is hoisted out of the fill loop, `GS->f44E8` keeps the
  offset in an `addiu` base; volatile gives the same as the sized view (76% -> 88%);
- `pl = &GS->pl[p]` from the id store on; loop 2 counts with j, loop 3 with m (-> 91%);
- `v[i - 1 < 0 ? 0 : i - 1]` (MAX() gives `blez; b`) (-> 92.2%).
Left: the side select (`bnez a0` with k = 0 falling through; every if / else, ?:, inline and
u8 / u32 form became `sltu`, the switch forms put the default first), the registers of the last
two loops (no name or declaration order changes them), one addu operand order.

## Common causes (for the guide)

- *Inline vs macro decides the order around the scratchpad seed*: a value that is an inline
  call's result is computed before the macro's seed store; the same expression as a macro or
  written out after the seed (func_001A2C50; effect.c's RAND_SP note says the same for the
  operands).
- *An incomplete extern array read in a loop with pointer stores*: hoisted out of the loop. If
  the original reloads it each pass with `lui` hoisted and `lw %lo(D)`, read it through a sized
  view `(*(int (*)[4])D)[0]` (or `*(volatile int *)D`) - no types.h change needed.

## What remains

- tu_001A1EB0: func_001A1F20 (0x870) not started. m2c shows: a test of both players' 0x4374 slot
  against the battle entry (`(f68 - D_004C7850) / 44`), a 3-entry candidate list (8-byte records
  on the stack) from the entry's item bytes 0x22 / 0x25, a random pick, three rule branches on
  TBL->kind[k][5] (== 3) and kind 0x21, then 19 floats copied from .data 0x3635B0..0x3635FC into
  five local arrays, a probability from them (madd.s, min.s, an f32 -> u32 conversion), the
  drop slot write and func_002513E0. Parked in the unit, unchanged: 0x1A36D0, 0x1A3FA0, 0x1A4250,
  0x1A4AD0, 0x1A4E30, 0x1A4F70, 0x1A50E0, 0x1A52A0, 0x1A63F0, 0x1A6730; now also 0x1A2C50 and
  0x1A7580; 0x1A6FD0 / 0x1A72A0 improved.
- tu_0023C8C0 0x2406E0 / 0x23C9A0 and tu_0027C110 0x287030: not started.

## For the next review

- The loop-1 remainder class (above) is the single fix for three parked functions at 92.9-96.1%.
- func_001A2C50's side select: a branchy `bnez` 0 / 1 select that no if / switch form produced;
  maybe a guide entry exists under another name.
- Units' own views: T1AGs got sn2 / f44E4 / f44E8; T1ATbl got st[0x38] / itm. No shared header
  touched.
