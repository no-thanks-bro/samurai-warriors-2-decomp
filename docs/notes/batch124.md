# Batch 124 - tu_001F6F20 from scratch (harness only)

Queue item 124: write `staging/tu_001F6F20.c` with the 44 functions of tu_001F6F20
(0x1F6F20-0x1FA130) that are still asm (func_001F90B0 is C in src since batch 10).

## Summary

- **39 of 44 MATCH** in `staging/tu_001F6F20.c` (0x1FE0 bytes of new C), checked against the
  live `include/` without `-I`, `--data` OK (5 jump tables).
- **2 parked** (variant files in `staging/nonmatching/tu_001F6F20/`): func_001F6F20 99.0%
  (one addu operand order), func_001F8580 95.2% (CSE of the test load).
- **3 not tried** (tool-call budget): func_001F7160 (0x440), func_001F75A0 (0x5A0),
  func_001F8220 (0x360). They stay `/* func_X: asm */` placeholders.
- No boundary change. No header was edited.

Check: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_001F6F20.c --short --data`

## Functions

| address | size | runs | result / what made it |
|---|---|---|---|
| 0x1F6F20 | 0x190 | 8 | PARKED 99.0% - switch for lim, vu0CopyVector copies through one reassigned entry pointer |
| 0x1F70B0 | 0xB0 | 1 | MATCH - `return func_0018FA80(...) < 4;` |
| 0x1F7160 | 0x440 | 0 | not tried |
| 0x1F75A0 | 0x5A0 | 0 | not tried |
| 0x1F7B40 | 0xF0 | - | MATCH - T1F6Bool `has`, `c.w = t->f40.w` (lhu) |
| 0x1F7C30 | 0x140 | ~6 | MATCH - `T1F6XZ *p = &u->f38;` in the block (see idioms) |
| 0x1F7D70 | 0x370 | 5 | MATCH - result variable r = 0x17, nested if / else around the switch, shared `u32 v, i` |
| 0x1F80E0 | 0xB0 | - | MATCH - switch (jtbl_0037B480) |
| 0x1F8190 | 0x90 | - | MATCH - switch (jtbl_0037B540) |
| 0x1F8220 | 0x360 | 0 | not tried |
| 0x1F8580 | 0x2F0 | 9 | PARKED 95.2% - stage word through `t1f6_stg_a` (tests != 2 first) |
| 0x1F8870 | 0x100 | - | MATCH |
| 0x1F8970 | 0x80 | - | MATCH |
| 0x1F89F0 | 0x2F0 | 8 | MATCH - VU0 helpers, .data template copied as a struct (see idioms) |
| 0x1F8CE0 | 0xC0 | - | MATCH |
| 0x1F8DA0 / 8E60 / 8F10 | 0xC0 / 0xB0 / 0xC0 | - | MATCH - `if (!!func(id))` for the `sltu; xori; bnez` |
| 0x1F8FD0 / 9030 | 0x60 / 0x80 | - | MATCH |
| 0x1F9120 | 0x70 | - | MATCH |
| 0x1F9190 | 0xA0 | 2 | MATCH - switch with plain returns per case (variant b) |
| 0x1F9230 / 92D0 / 9330 / 9390 | | - | MATCH (9230: jtbl_0037B730, 9390: jtbl_0037B750) |
| 0x1F9410 | 0x170 | 4 | MATCH - enum-typed 0 / 1 index keeps its branches; `T1F6Bool low` |
| 0x1F9580 / 9680 | | - | MATCH |
| 0x1F96F0 | 0xD0 | 3 | MATCH - `int b = e->f7B;` read first (u8 local re-masks it) |
| 0x1F97C0 / 97F0 / 9850 / 98B0 / 9910 | | - | MATCH - T1F6_TBL cast view |
| 0x1F9970 | 0x130 | 2 | MATCH - `u8 *cz = c + 1;` hoisted pointer local, `out->w = t.w` |
| 0x1F9AA0 / 9BB0 / 9CC0 / 9D80 / 9E20 / 9EC0 / 9FC0 / FA0C0 | | - | MATCH |

(- = matched in the first drafts before the run count was kept per function.)

## Parked

- `staging/nonmatching/tu_001F6F20/func_001F6F20.c` - 99.0%, 1 bad, same length. Class:
  operand order of the second entry address's addu (`addu v0, t0, v0` vs `addu v0, v0, t0`).
- `staging/nonmatching/tu_001F6F20/func_001F8580.c` - 95.2%, 10 bad, 188 vs 185 insns.
  Class: the original reloads x and z after the `> 0` tests; MWCC here keeps the test's x
  (and the test inline materialises its 0 / 1). The tries are listed in both files.

Re-run: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_001F6F20.c --variants staging/nonmatching/tu_001F6F20/<func>.c --short`

## New idioms (for the guide)

- *A float read twice, once in a test and once in a conversion* (0x1F7C30: `lwc1 x` reloaded
  after `c.eq.s`, both loads before the two conversions): `T1F6Bool go = u->f38.x != 0.0f;
  if (go) { T1F6XZ *p = &u->f38; c.x = (s32)p->x / 1000; ... }`. The local pointer to the
  member breaks the CSE with the test's load; `q = p` (a copy of a parameter), `&p[0]`,
  `&p->x` locals, an inline taking the pointer, a by-value struct inline (ld / sd) do not.
- *A 16-byte copy as `lq $a2 / sq $a2` before a call* is vu0CopyVector (vu0.h), not a struct
  copy or a by-value argument (0x1F6F20). One reassigned entry pointer (`e = T1F6_E(a->f14);
  vu0CopyVector(&pa, &e->f14->f90); e = T1F6_E(b->f14); ...`) keeps `ori at, 0xFD60; addu;
  lw 0x14` unfolded; the member written directly folds 0xFD60 + 0x14 into `lw -0x28C`.
- *Five `lwc1 / swc1` pairs from consecutive .data labels into a local array* (0x1F89F0,
  D_00369110..D_00369120): `typedef struct { f32 a, b, c, d, e; } T1F6D5; T1F6D5 d = *(T1F6D5
  *)D_00369110;` with `extern f32 D_00369110[];`, read as `((f32 *)&d)[i >> 1]`. Five separate
  externs give the same instructions in another schedule (98.4%); the harness resolves
  `D_00369110 + 4` to the label D_00369114.
- *VU0 locals' stack order*: the first declared local gets the highest stack address; the
  original's layout (d 0x60, side 0x80, b 0x90, dir 0xA0, a 0xB0, p 0xC0, xz 0xD0, c2 0xD8, c1
  0xDC) came from declaring c1, c2, xz, p, a, dir, b, side, d in that order (0x1F89F0).
- *`(i & 1) == 0 ? 500.0f : 1000.0f`* gives `bnez` with 500 on the fall-through; `(i & 1) ?
  1000 : 500`, `!(i & 1) ? 500 : 1000` and `i % 2 ? ...` give `beqz` (0x1F89F0).
- *An enum-typed 0 / 1 index keeps the branches* (guide rule (A), confirmed on 0x1F9410):
  `T1F6Bool k; if (e->fB8 & 0x20) k = T1F6_FALSE; else k = T1F6_TRUE;` - an int k (if / else
  or ternary) is if-converted to `sltu; xori`.
- *`slt v0; beqz v0` after a MIN* (0x1F9410): the compare stored in an enum local first
  (`T1F6Bool low = o->f2 < MIN(o->f0 / 4, 50); if (low && ...)`).
- *A u8 field read before a select and used as an index without a mask* (0x1F96F0): `int b =
  e->f7B;` declared after `T1F6Bool has = e->f0C != NULL;`; a `u8 b` adds `andi 0xFF`, the
  field in the index expression is loaded after the select.
- *A loop-invariant `c + 1` in an s-register* (0x1F9970: `addiu s0, s4, 1` before the loop):
  `u8 *cz = c + 1;` after the other locals, `*cz` in the loop; `c[1]` folds into `lbu 1(s3)`.
- *Two `if (x) return v;` delay-slot forms around a single epilogue* (0x1F7D70): a result
  variable `int r = 0x17;` returned once at the end, the `flags & 8` block and the switch in
  if / else (not early returns); the two table loops share function-level `u32 v, i` (block
  locals swap the pointer / counter registers of the second loop).
- *A two-value select through a switch* (0x1F6F20: `beq 4; beq 3; b; andi s6, v0, 0xFFFF;
  daddiu s6, 1`): `switch (a->f7B) { case 3: case 4: lim = 1; break; default: lim = 3; }`
  with `u16 lim`; `== 4 || == 3` is range-folded to `addiu -3; sltiu 2`.
- *The stage word with the != 2 path first* (0x1F8580, `beq 2; lw D_004E2DDC` fall-through):
  `if (D_004E2DC0[0] != 2) return D_004E2DDC[0]; return D_004E2DDC[D_004E2FA8[0] % 5];` in an
  inline (types.h stg_cur's order gives `bne`).

## Unit boundary

No change. The start (0x1F6F20) and the end (0x1FA130) of the units.csv row stay:
tu_001F5F00 before it has no data of its own and calls into this unit only through global
functions; SecretsScene after it is its own `__FILE__`. The new .data user (D_00369110,
data_0035D6B0) and all .rodata items are used by this unit only (refs.py).

## Promotion list (for batch 123)

**Merge.** `src/tu_001F6F20.c` becomes `staging/tu_001F6F20.c` with:
1. every `/* func_X: asm ... */` placeholder replaced by
   `INCLUDE_ASM("asm/nonmatchings/tu_001F6F20", func_X);` - five of them: func_001F6F20,
   func_001F7160, func_001F75A0, func_001F8220, func_001F8580;
2. src's own `//@ func_001F90B0 0x1f90b0` body (src lines 44-55, unchanged) inserted between
   func_001F9030 and func_001F9120 (the staging file only declares `int func_001F90B0(int x);`
   near the top; keep it - the asm func_001F75A0 is the caller, the C does not need it);
3. the INCLUDE_RODATA lines below. The 39 C functions come over unchanged (all global).

**Rows.** 39 functions become C (0x1FE0 bytes); with func_001F90B0, 40 of 45 are C.

**.rodata.** units.csv `tu_001F6F20,c,0x1F6F20-0x1FA130,0x37B710-0x37B750,,` -> rodata
`0x37B480-0x37B7B0` (`tools/dk.sh python3 tools/rodata_range.py --staging
staging/tu_001F6F20.c`; check again with `rodata_range.py tu_001F6F20` after the merge). The
C object emits jtbl_0037B480 (80E0), jtbl_0037B540 (8190), jtbl_0037B710 (90B0, already),
jtbl_0037B730 (9230), jtbl_0037B750 (9390), jtbl_0037B780 (9410). Inside the range there are
also tables the C does not define:
- D_0037B5B8, D_0037B5C0, D_0037B5D0, D_0037B5E0, D_0037B600, D_0037B620, D_0037B650,
  D_0037B660, D_0037B670, D_0037B680 - used by asm func_001F8220 only (tool: INCLUDE):
  `INCLUDE_RODATA("asm/nonmatchings/tu_001F6F20", D_...);` lines just above
  `INCLUDE_ASM(..., func_001F8220);`, in address order.
- D_0037B690 (func_001F8DA0), D_0037B6E0 (func_001F8E60), D_0037B700 (func_001F8F10) - used by
  C functions only, declared `extern` in the C (game data stays out of tracked files): one
  INCLUDE_RODATA line each, just above the function that uses it (keeps the address order
  between jtbl_0037B540 and jtbl_0037B710). The tool lists them as "ok" (it assumes the C
  defines them) - if configure.py does not write `D_0037B690.s` etc. into
  asm/nonmatchings/tu_001F6F20/, this is the point to look at (NEEDS FABLE then).
- Outside the range and kept as externs: D_0037B400 / 420 / 440 / 460 (func_001F7D70, below
  0x37B480), D_0037B7B0 / 888 / 8A0 / 8F0, D_00378680, D_0038AEF0, D_00397B30.

**.data.** D_00369110 (data_0035D6B0, five labels to 0x369124) stays in the data asm; the C
reads it through `extern f32 D_00369110[];`.

**Linkage.** All global. Only called inside the unit (static candidates, not needed):
func_001F6F20, 70B0, 8DA0, 8E60, 8F10, 9190, 9580, 98B0, 9910, 9AA0, FA0C0.

**Headers.** Nothing moves. The file includes common.h, types.h, macros.h, sc_ubase.h,
Field.h, tu_0018C480.h, vu0.h. Its own views stay in the file (T1F6U = types.h Unit88,
T1F6E = Obj4F5940, T1F6Cell = Field.h FldCell, T1F6Tbl = StateShop.c's ShopDef view,
T1F6Mm = MotionManager.c MmRec, T1F6W = the record at Unit88.f04).

**Type conflicts (other files, separate TUs, nothing breaks):**
- tu_001D5740.c declares `void func_001F96F0(T57E *e)`; it returns `u8 *` (a row of
  D_00397B30 / D_0038AEF0).
- StgTexture.c defines `void func_001FC110(void *a, void *b)`; this unit tests its result
  (`int`, func_001FBB50's value passes through).
- func_0016C170 (Weapon.c) is not in Weapon.h; declared here `u8 func_0016C170(int k);`.
- types.h Unit88 would need: f28 / f30 / f38 as x / z pairs, f46 (UnitCell), f70, f74, f7D,
  f04 as a pointer to a record with u16 f0A; Obj4F5940: f10 = Unit88 *; FldCell f08[4] / f0C[4];
  UnitInfo f1F. Only if another unit needs them.

## What remains

- func_001F7160 (0x440) and func_001F75A0 (0x5A0): XZ -> cell conversions (/5000 and /1000)
  from a pointer chosen by `flags & 0x20000` (&f30 : &f28), by-value ld / sd copies of f38,
  calls into func_00190890, func_0018FA80, func_001F70B0, func_001F6F20, func_001F9580,
  func_001F9CC0, func_001F9190, func_0018C8C0, func_001F90B0. Template-run candidates.
- func_001F8220 (0x360): a stage switch (stage word as in 0x1F8580, != 2 first) choosing two
  .rodata tables (D_0037B5B8.. pairs) and a count, then a loop of four-byte cell entries /5
  compared with func_0018FA80 < 4 and func_0018C8C0 < 6, copying 8-byte records into the
  output, the rest zeroed; returns `n != 0`.
- The two parked functions.

## For the next review

- Run count per function was not tracked for the first drafts (before compaction); the
  later ones are in the table.
- The INCLUDE_RODATA for the C-only tables D_0037B690 / 6E0 / 700 is the one merge step not
  tried in a build.
