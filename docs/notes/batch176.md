# Batch 176 - tu_0025CDA0 from scratch (staging, harness only)

## Summary

- Unit tu_0025CDA0 (0x25CDA0-0x260250, 23 functions): the three "secret" scene modes that
  SecretsScene.c's dispatchers start / end / step / draw (mode 0: 0x25DF00 / 0x25E020 /
  0x25E070 / 0x25E580, mode 1: 0x25E710 / 0x25E810 / 0x25E8B0 / 0x25ED60, mode 2: 0x25ED70 /
  0x25EFB0 / 0x25F040 / 0x25FFA0), plus their helpers: a work camera per screen half
  (D_005BDC60[k]), camera keys relative to a character (D_005BDC00 / D_005BDC20[2]), a ray /
  ground test that picks the freest of three keys, and two character moves (turn about the
  partner, push apart).
- `staging/tu_0025CDA0.c`: **14 of 19 small functions match** (0xB80 bytes), 5 parked
  (D030 95.5%, D480 88.3%, FFA0 71.8%, ED70 58.0%, E710 51.6%), the three large ones (D680,
  E070, E8B0) not started, F040 (0xE70) not part of the item.
- Check: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_0025CDA0.c` (14/14) and
  `tools/verify.sh staging/tu_0025CDA0.c` (VERIFY PASS, live include/).
- Boundary: own file, text row unchanged; the .bss row should end at 0x5BE0E0 (see
  "Unit boundary").

## Per-function table

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_0025CDA0 | 0x20 | MATCH | 1 | `static` (its callers keep $a1 / $a3 / $t1 over it) |
| func_0025CDC0 | 0x140 | MATCH | 2 | `QVec inv[4];` declared before `QVec v;` (stack order) |
| func_0025CF00 | 0xE0 | MATCH | 1 | |
| func_0025CFE0 | 0x50 | MATCH | 1 | |
| func_0025D030 | 0x270 | PARKED 95.5% | 8 + sweep | see "Parked" |
| func_0025D2A0 | 0x1E0 | MATCH | 4 | rand without `& 0xFFFF`, `ray.b` stored before `ray.a`, `p` before `d`, `>` mins (idioms 1-3) |
| func_0025D480 | 0x200 | PARKED 88.3% | 7 + sweep | see "Parked" |
| func_0025D680 | 0x6A0 | asm | - | large (VU0), not started |
| func_0025DD20 | 0x170 | MATCH | 3 | declaration order (120-perm sweep) + `((GameState *)&D_004DEAB0)->pl[]` (idiom 4) |
| func_0025DE90 | 0x70 | MATCH | 1 | |
| func_0025DF00 | 0x120 | MATCH | 1 | camera through the cast view `((T25CCam *)D_004C4130)` (idiom 6) |
| func_0025E020 | 0x50 | MATCH | 1 | |
| func_0025E070 | 0x510 | asm | - | large, not started (switch over jtbl_0038BBE0: as C it emits .rodata) |
| func_0025E580 | 0x190 | MATCH | 2 | `extern u64 D_00368C18[]` (idiom 5), `c` declared before `col` |
| func_0025E710 | 0x100 | PARKED 51.6% | 4 + sweep | see "Parked" |
| func_0025E810 | 0xA0 | MATCH | 1 | |
| func_0025E8B0 | 0x4B0 | asm | - | large (VU0), not started |
| func_0025ED60 | 0x10 | MATCH | 1 | empty |
| func_0025ED70 | 0x240 | PARKED 58.0% | 8 + sweep | see "Parked" |
| func_0025EFB0 | 0x90 | MATCH | 1 | |
| func_0025F040 | 0xE70 | asm | - | not part of the item (two jump tables) |
| func_0025FEB0 | 0xF0 | MATCH | 1 | |
| func_0025FFA0 | 0x2B0 | PARKED 71.8% | 6 + sweep | see "Parked" |

## Parked

All in `staging/nonmatching/tu_0025CDA0/` (each file's header says what is exact and what
is open; check with `tools/dk.sh python3 tools/mwcc_try.py staging/tu_0025CDA0.c --variants
<file>`). Every one had one `tools/pragma_variants.py` run.

- **func_0025D030 95.5%** (FPU colouring only): needs `#pragma opt_common_subs off` (the
  sweep's gain, 85.9% -> 92.9%), the early loads in the order pz, px, x, z and the products
  `dx * co + dz * s` (95.5%). Left: x / s and co / dz swap their FPRs.
- **func_0025D480 88.3%** ($v0 / $v1 swapped for a->f114 / &b->f90 / &n): needs a 0x40 hit
  record (SecHit is 0x30), locals d, n, h, the radius through an inline.
- **func_0025FFA0 71.8%**: right instruction count after the `||` inline and the enum flag
  (idioms 7, 8); open: c's argument register over the static callee ($a3 / $t0 in the
  original, $a2 here), the `beqz; b epilogue` return shape, the img constant registers.
- **func_0025ED70 58.0%**: head and tail exact (tail through store-to-load forwarding,
  idiom 9); open: the second camera save is a 2-trip loop the original unrolls (copy 0 in
  `%lo`, copy 1 through base registers), and MWCC keeps every spelling rolled here - it
  unrolls the loop with 1 or 4 float copies but not with all 8 (idiom 10).
- **func_0025E710 51.6%**: same instructions; only the 8-copy save block is scheduled
  differently (the original keeps $v0 out of it and computes `&c->f40` late). The same save +
  call matches in func_0025DF00, so the cause is likely in the preceding func_00147B70 /
  func_00147D70 calls.

## New idioms

1. **rand without the `& 0xFFFF`** (0x25D2A0): `(rand() & 0x1F) + 1` with an LCG inline that
   returns `SPR >> 16` gives the single `andi 0x1F`; a rand returning `(x >> 16) & 0xFFFF`
   keeps both `andi`s. func_0025DE90's `& 3` matches either way (the guide's "LCG bit
   without the 0xFFFF mask" for a mask other than 1).
2. **min with `c.le.s` + `bc1t`** (0x25D2A0): `m = (h0 > h) ? h : h0;` and `if (m > h) m = h;`
   give the original's compare and branch sense; the `<=` / `!(m <= h)` spellings give
   `c.lt.s` / `bc1f` with the arms swapped, and the last min written inline in the
   subtraction (`h0 - ((m > h) ? h : m)`) gives its `sub.s` from $f0 in both arms.
3. **Store order of two pointer fields of a stack record** (0x25D2A0): `ray.b = b; ray.a = a;`
   (the reverse of the field order) put the `sw $s2` (a) after the rand's `addiu s0` - the
   last 4 bad of 117.
4. **Cast view of D_004DEAB0** (0x25DD20): `((GameState *)&D_004DEAB0)->pl[k].chara` keeps
   0x4340 in the `lw` (`lui/addiu D_004DEAB0; ...; lw 0x4340(v0)`); `D_004DEAB0.pl[k].chara`
   folds it into `%lo` (tu_001D5740's T57_GS, confirmed). Its locals: `T25CCam cam; u32 best,
   bv, i; Chara *c; int base;` (c in $s2, i in $s3); 60 of 120 orders had them swapped.
5. **An 8-byte .data value read with `lui` / `ld`** (0x25E580): declare it as an array
   (`extern u64 D_00368C18[]`, read `D_00368C18[0]`); a `u64` scalar extern is read through
   `$gp`.
6. **Camera fields through `((T25CCam *)D_004C4130)`** (0x25DF00 / 0x25E810 / 0x25EFB0): the
   cast of the Rec240 array gives the per-access folded `%lo(D_004C42F0)` loads of the
   original (D_004C4130 + 0x1C0 ...).
7. **A `||` flag materialised in a register** (0x25FFA0, `addiu a1, 1; beq; beq; daddu a1,
   zero, zero; beqz a1`): an inline `return s->f20 == 5 || s->f20 == 6;` used in an `if`;
   the plain `if (s->f20 == 5 || s->f20 == 6) return;` gives two direct branches.
8. **0 / 1 call arguments with branches** (0x25FFA0): an enum local `T25K k = (a->f14E == 0)
   ? T25K_0 : T25K_1;` (guide "enum flag keeps if / else arms", confirmed for an argument);
   `int` / inline / ternary spellings are if-converted to `sltu`, and `opt_rebuildconditionals
   off` gives the same result as the enum.
9. **Index read back from a field just stored** (0x25ED70): `s->f04 = 0; f(&s->e[0],
   &D_0036C750[s->f04], D_0036C790[s->f04]); s->f04 = 1; f(&s->e[1], ...)` gives the
   original's `daddu v1, zero, zero; sll a0, v1, 4` for 0 and `daddiu a1, zero, 0x10; addu`
   / `daddiu v1, zero, 4; addu` for 1 (extends the guide's 0x1E37F0 `daddiu` rule: a
   forwarded 0 stays an unfolded register).
10. **Open: MWCC's unroll limit** (0x25ED70): `for (i = 0; i < 2; i++)` over a block-local
    key / camera pointer pair unrolls with 4 float copies in the body (copy 0 `%lo`, copy 1
    base registers - the 0x1E3230 shape) but stays rolled with 8 (int / u32 / u8 / s16
    counters, for / do, direct indexing, an inline or written out, the pragma sweep). The
    original has the 8-copy loop unrolled.
11. **`opt_common_subs off` moved FPR colouring** (0x25D030: 85.9% -> 95.5% together with the
    load order and operand order); declaration orders did not.

## Promotion list

- `config/units.csv` row, between `tu_00258A10` and `tu_0027C110`:
  `tu_0025CDA0,c,0x25CDA0-0x260250,,,`
- Data ranges: none. `tools/rodata_range.py --staging` says "its C functions use no .rodata -
  leave the rodata column empty". The .data tables D_0036C750 / D_0036C790 / D_0036C7A0 (the
  unit's .data row 0x36C750-0x36C7E0) and the .bss D_005BDC00 / D_005BDC20 / D_005BDC60 are
  externs (the asm functions keep using them). Also extern: D_00368C18 (an array, idiom 5)
  and D_00378040, which sit in effect.c's .data / .rodata rows but are used only here (file
  map point, below).
- A new header `include/tu_0025CDA0.h` is only needed for the parked / asm functions' types;
  the C units that call this unit (SecretsScene.c) declare the handlers themselves.
- Linkage: func_0025CDA0 must stay `static` (callers keep argument registers over it; the
  asm functions of the unit `jal` it - a local symbol is fine, guide "A static function in C
  may be called by INCLUDE_ASM functions"). The others match as global; CDC0, CF00, CFE0,
  D030, D2A0, D480, DD20, DE90 and FEB0 have no caller outside the unit (asm/ and src/
  searched), so they could be static, but nothing needs it.
- Type / prototype conflicts to settle:
  - SecretsScene.c declares the twelve handlers as `extern void func_X(SecretScene *)` with
    its local 0xD0 SecretScene; here they take `T25CScene *` (0x310: SecretScene plus the
    two 0x120 effect records D_00582EB0 / D_00582FD0 that follow it). Keep SecretsScene.c's
    externs (do not include a header with the other type there), or move T25CScene into
    SecretsScene.h.
  - Declared locally here, not in a header: func_0014FBE0 (`QVec *(void *, u8)`),
    func_001FA780 (`void *`), func_001FB4C0 (`T25CRay *`), func_00217AE0 / B20 / B70 / C60
    / CC0 / D00 (their element type T25CEl equals tu_002179F0.c's O217), func_0034B2C0,
    func_0015EE50, func_00150660, func_001CFDB0, func_00148320 / 340.
  - `t25c_rand` returns `SPR >> 16` without a mask (idiom 1).
- Parked: the five files in `staging/nonmatching/tu_0025CDA0/` (their bodies stay asm);
  func_0025D030 has a prototype in the staging file's prototype block (the parked D480 file
  calls it).

## Unit boundary

- **Start 0x25CDA0** stays: tu_00258A10 (aura effects, merged by hand in batch 127) ends with
  func_0025CCE0 / func_0025CD50 and their own .sbss D_0039C6F0; nothing of this unit calls
  them, and this unit's functions are called only by SecretsScene's four dispatchers and
  each other. One call goes the other way: func_0025E070 (asm) calls tu_00258A10's
  func_0025C020 (declared global in tu_00258A10.h) - an ordinary cross-file call, not a
  sign of one file.
- **End 0x260250** stays: tu_00260250 (16 functions) follows and calls nothing here.
- **.bss row**: the file map gives 0x5BDC00-0x5BE120 to this unit, but its own data end at
  0x5BE0E0 (D_005BDC00 key 0x20, D_005BDC20[2] keys 0x40, D_005BDC60[2] cameras 0x480).
  D_005BE0E0 and D_005BE100 are used by tu_00260250 (func_00260760, func_00261270) and
  tu_00352680 (func_00352740), not here: the row should be 0x5BDC00-0x5BE0E0 and
  0x5BE0E0-0x5BE120 belongs to the next unit. (configure reads only the .text rows, so this
  does not block the promotion.)
- **.rodata row 0x38BBE0-0x38BC40** = three jump tables: func_0025E070's jtbl_0038BBE0 and
  func_0025F040's jtbl_0038BC00 / jtbl_0038BC20. Needed in units.csv only once E070 / F040
  are C.
- File-map points (data rows, no effect now): D_00368C18 (.data, in effect.c's row
  0x364B20-0x368D90) and D_00377F90 / D_00378000 / D_00378020 / D_00378040 (.rodata, in
  effect.c's row 0x377EF0-0x378600) are used only by this unit.
- So: **text rows unchanged**, the .bss row end should move to 0x5BE0E0 (`NEEDS FABLE: yes -
  boundary`, as the queue item asks for the report).

## What remains

- asm: func_0025D680 (0x6A0, VU0), func_0025E070 (0x510; a six-case switch on s->step over
  jtbl_0038BBE0, case 3 = the camera restore of func_0025E810, the key getter of
  func_0025DD20 with $s2 = 0x40 / 0x80 by p28->f14E, returns 1), func_0025E8B0 (0x4B0, VU0),
  func_0025F040 (0xE70, two jump tables).
- parked: D030, D480, E710, ED70, FFA0 (above).
- `scratch_176/` holds the helper copies (asm dumps, variant templates); they are not tools.

## For the next review

- Boundary: text rows stay; the .bss row of tu_0025CDA0 should end at 0x5BE0E0.
- Idioms 1-3 and 5 are small but new; idiom 9 extends the guide's store-to-load `daddiu`
  rule; idiom 10 (8 float copies stay rolled) is an open question that also blocks a cheap
  ED70.
- Next for this unit: func_0025E070 (its switch structure is known; the template is half
  read), then the two VU0 functions.
