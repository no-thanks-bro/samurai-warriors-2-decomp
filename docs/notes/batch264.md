# Batch 264 (harness only): the event-mode rows 0x339C10-0x33BAB0 and tu_001D34B0's small functions

## Summary

Queue item 264: five file map rows before `src/tu_0033BAB0.c` (0x339C10-0x33BAB0, 15
functions) and the row tu_001D34B0 between `src/effect.c` and the row tu_001D5280 (7 small
functions; the 0x1850-byte func_001D37B0 stays a placeholder, not attempted, as the item says).
22 functions, none in config/units.csv. Six staging files, one per file map row, **19 of 22
MATCH** (`tools/mwcc_try.py --data`, written against a snapshot of include/ and checked again
against the live include/ before the commit; no LABELS lines, no warnings), three parked:

| file | row | functions | MATCH | parked | data from C |
|---|---|---|---|---|---|
| staging/tu_00339C10.c | tu_00339C10 (0x339C10-0x33A180) | 2 | 2 | 0 | none (.bss D_004CA840 extern) |
| staging/tu_0033A180.c | tu_0033A180 (0x33A180-0x33A640) | 4 | 4 | 0 | none |
| staging/tu_0033A640.c | tu_0033A640 (0x33A640-0x33AAC0) | 1 | 0 | 1 (func_0033A640, 69.0%) | none |
| staging/tu_0033AAC0.c | tu_0033AAC0 (0x33AAC0-0x33B5C0) | 6 | 6 | 0 | .rodata jtbl_00399470 (0x399470-0x3994A0), `data OK` |
| staging/tu_0033B5C0.c | tu_0033B5C0 (0x33B5C0-0x33BAB0) | 2 | 1 | 1 (func_0033B6D0, 57.3%) | none |
| staging/tu_001D34B0.c | tu_001D34B0 (0x1D34B0-0x1D5280) | 7 (+ func_001D37B0 not attempted) | 6 | 1 (func_001D34B0, 95.1%) | none |

**staging/tu_0033A640.c and staging/nonmatching/tu_0033A640/ are NOT in this commit** (they
stay untracked in the working tree): the file's only function is parked, so `tools/verify.sh`
runs `tools/mwcc_try.py --data` on a file with no //@ functions (the compile-check-only
path), and that path fails in every fresh `tools/dk.sh` container with `FileExistsError:
/tmp/mwcc_cc/mwcps2-3.0.1b210-060308.7` - `compile_check_only` starts `proto_check` in a
thread next to `compile_one`, both call `cc_exe` on a cold cache, and both copy the compiler
to the same `<cc>.<pid>` directory (the pid is 7 in every container). With the cache warmed
first in the same container (`tools/dk.sh sh -c 'python3 tools/mwcc_try.py
staging/tu_0033AAC0.c >/dev/null; python3 tools/mwcc_try.py staging/tu_0033A640.c --short
--data'`) the file gives `0/0 match`, exit 0. Fix (tools/, not mine to touch): call
`cc_exe(c)` once before the thread pool in `compile_check_only`, or add the thread id to the
temporary name. Then: `tools/commit_batch.sh staging 264 "..." staging/tu_0033A640.c
staging/nonmatching/tu_0033A640`.

`tools/rodata_range.py --staging`: tu_0033AAC0 `0x399470-0x3994A0` (jtbl_00399470, ok, used by
func_0033B430); tu_00339C10, tu_0033A180, tu_0033B5C0, tu_001D34B0 "its C functions use no
.rodata"; tu_0033A640 has no tagged function left (its one function is parked; it uses no
.rodata either). `tools/loop_guards.py --unit` on all six: 0 guards. Each parked function had
one `tools/pragma_variants.py` sweep (`--set all`): no pragma helps. `tools/check_parked.sh`
on the three parked dirs: OK.

The five 0x339C10-0x33BAB0 rows are the battle entries' routines of the six event modes:
tu_0020A1F0.c's func_0020CBF0 switches on D_004E2DC8[0] (0 func_0033B5C0, 1 func_0033B6D0,
2 func_00339CF0, 3 func_0033A5E0(e, 1), 4 func_0033A640, 5 func_0033B430(e, 1)).
**tu_00337D30** (the row before, three functions >= 0x900, not part of this item): my rows do
not belong to it - its functions are called from the sugoroku code (tu_0027C110
func_00281FD0, tu_00329680 func_00329680) and there is no call either way.

Order: the twenty under 0x400 first, then 0x339CF0 and 0x33A640 as templates.

## Per-function table

Runs = compile runs of that function (the first full-file compile included; a variants file
counts once).

### staging/tu_00339C10.c (event mode 2: the side's square field)

| function | size | runs | note |
|---|---|---|---|
| func_00339C10 | 0xE0 | 4 | static; the kind read before the roll (`u8 c = e->f68->f07; u32 r = rand() % 100;`), `c == 9 \|\| c == 7 \|\| c == 15 \|\| c == 16` (a switch compares 7 first) |
| func_00339CF0 | 0x490 | 12 | template; forms in the comments: enum side, `m->cell[side][..]` direct, `m->cur[side]` read and written directly (a pointer local: 99.7%), `cur = row part; cur += ?:`, `i = n = 0;` before the loop, `g = &e->f20` before the distance, `!(d <= 250000)` |

### staging/tu_0033A180.c (event mode 3: hunt the nearest record 0x1FA entry, or the side's player)

| function | size | runs | note |
|---|---|---|---|
| func_0033A180 | 0x60 | 2 | static; `if (c >= 10 && c < 15) return 0; return 1;` |
| func_0033A1E0 | 0x190 | 1 | static; `t_max(t_min(24.0f, 24.0f), 1.0f)` (min.s / max.s) |
| func_0033A370 | 0x270 | 1 | static; nearest-entry loop over D_004F5C40 (= D_004E5BE0.e[4]) |
| func_0033A5E0 | 0x60 | 1 | global |

### staging/tu_0033A640.c (event mode 4: advance row by row)

| function | size | runs | note |
|---|---|---|---|
| func_0033A640 | 0x480 | 5 | **parked 69.0%** (registers; see Parked) |

### staging/tu_0033AAC0.c (event mode 5: the 5 x 5 map of 1000-unit squares)

| function | size | runs | note |
|---|---|---|---|
| func_0033AAC0 | 0x30 | 1 | static |
| func_0033AAF0 | 0xA0 | 1 | static; the twin of func_0033A180 |
| func_0033AB90 | 0x2C0 | 5 | static; `for (i = -1; i <= 1; i++)` (`slti at`), the whole body in if / else, `(int)out[0] * 1000.0f` |
| func_0033AE50 | 0x340 | 2 | static; the same forms |
| func_0033B190 | 0x2A0 | 2 | static; the twin of func_0033A370; the attack arm with its own `return` |
| func_0033B430 | 0x190 | 2 | global; the switch on e->f10->f7F (jtbl_00399470); locals declared x, z, tx, tz |

### staging/tu_0033B5C0.c (event modes 0 and 1)

| function | size | runs | note |
|---|---|---|---|
| func_0033B5C0 | 0x110 | 1 | switch on the kind 8..11 |
| func_0033B6D0 | 0x3E0 | 8 | **parked 57.3%** (registers; see Parked) |

### staging/tu_001D34B0.c (battle helpers of the characters)

| function | size | runs | note |
|---|---|---|---|
| func_001D34B0 | 0x240 | 8 | **parked 95.1%** (registers; see Parked) |
| func_001D36F0 | 0xC0 | 1 | |
| func_001D37B0 | 0x1850 | 0 | placeholder `/* func_001D37B0: asm */`, not attempted (queue) |
| func_001D5000 | 0x150 | 1 | `h ? rand() % h : 0`; b19C_2 / b19C_3 and pad12C as tu_00277F50.c writes them |
| func_001D5150 | 0x80 | 1 | |
| func_001D51D0 | 0x20 | 1 | |
| func_001D51F0 | 0x20 | 1 | |
| func_001D5210 | 0x70 | 1 | the second parameter is unused |

## Parked

- **func_0033A640** (staging/nonmatching/tu_0033A640/func_0033A640.c), 69.0%, the same 287
  instructions: the original keeps the side in v0 (ours a0), which renames the temporaries of
  the whole first half; the switch on `cur % 3` also lays its stores out differently. Control
  flow, constants and calls are the original's. Parked by the large-function rule (under 70%
  after 3 runs; the 4th / 5th run went 67.2 -> 69.0% with the side through an inline that
  returns 0 / 1). Leads in the header (a pointer local for the switch; case 1 reloads *p).
- **func_0033B6D0** (staging/nonmatching/tu_0033B5C0/func_0033B6D0.c), 57.3%: the insertion
  sort of the 5 nearest items and the pick by kind; register allocation of the two loops (the
  level and the item counter swapped), the level byte's `lbu 0x780(base + x*3)` (ours folds
  0x780 into the address, also through the 0x780 cast view that works in tu_001BF8E0.c), and
  `df + 300.0f` scheduled late. Leads in the header (idx / dist as one struct array).
- **func_001D34B0** (staging/nonmatching/tu_001D34B0/func_001D34B0.c), 95.1% (7 bad of 142):
  the drained gauge value - the original uses the s16 copy (v1) in both MIN arms, ours the
  value itself (a1). Everything else is the original's (t declared before e fixed the e / t
  registers, `v = l->f2; v -= ...` the load order).

## New idioms (for guide §6 at the promotion)

- **An array member read and written directly vs through a pointer local** (func_00339CF0):
  `cur = m->cur[side]; ... m->cur[side] = cur;` gives the original's `sll v1, side, 2; addu
  a1, v1, s0` (index first) and the compiler keeps the address spilled (`sq v1, 0xA0(sp)`)
  by itself; `u32 *p = &m->cur[side]` gives `addu a1, s0, v1` (base first). The 2-D byte
  array `m->cell[side][i]` gives the index-first `addu` either way.
- **`i = n = 0;` then `for (; i < 8; i++)`** (func_00339CF0): i's zero comes first and the
  strength-reduced pointer starts as `addu s3, s1, s5` (not folded); `n = 0; for (i = 0; ...)`
  gives `daddu s3, s1, zero` after n's zero.
- **A ?: operand is evaluated first** (func_00339CF0): `x = A + (c ? B : C)` emits the branch
  before A; the original's A-before-branch came from `x = A; x += (c ? B : C);`.
- **A pointer local for the second address of an inline asm call** (func_00339CF0): `g =
  &e->f20;` before `vu0Distance2XZ(&e->f14->f40, g)` puts `addiu v1, e, 0x20` before the
  character's load.
- **`if (!(d <= K)) A(); else B();`** gives `c.le.s; bc1t B` with A falling through.
- **The test value read first** (func_00339C10): `u8 c = e->f68->f07; u32 r = rand() % 100;`
  puts the kind's loads above the divu; the `==` chain `c == 9 || c == 7 || c == 15 ||
  c == 16` gives the compares 9, 7 and one range test for 15..16 (`addiu -15; sltiu 2`).
- **Declaration order picks the saved registers** (func_001D34B0): `T *t;` declared before
  `T *e = ...` gave e = s1, t = s2 as in the original (the other way round: e = s2).
- **`v = a; v -= b;`** (func_001D34B0): b's loads come first, as in the original (`v = a - b`
  loads a first).
- From the earlier part of this batch (tu_0033A180 / tu_0033AAC0): `if (c >= 10 && c < 15)
  return 0; return 1;` for the branch sense of a range test; `for (i = -1; i <= 1; i++)` for
  `slti at` (`< 2` gives `slti v0`); `(int)u8 * 1000.0f` avoids the unsigned conversion; the
  first declared local gets the highest stack slot (func_0033B430: x, z, tx, tz); an arm with
  its own `return` keeps the last store out of the jump's delay slot (func_0033B190).

## Promotion list: staging/tu_00339C10.c

- `config/units.csv`: `tu_00339C10,c,0x339C10-0x33A180,,,` after tu_00337D30 (0x337D30-
  0x339C10). No data (D_004CA840 is .bss of the sc_ctrl.c row 0x4C7848-0x4CA8D0, extern).
- Linkage: func_00339C10 static (only caller func_00339CF0); func_00339CF0 global
  (tu_0020A1F0.c `void func_00339CF0(T20AE *e);`, same shape).
- The view T339Map of D_004CA840 is also tu_0033A640's T33A6Map: a shared header (or the
  owner of the .bss, tu_00343F40) could hold one definition.

## Promotion list: staging/tu_0033A180.c

- `config/units.csv`: `tu_0033A180,c,0x33A180-0x33A640,,,`. No data.
- Linkage: func_0033A180 / 1E0 / 370 static (only caller func_0033A5E0); func_0033A5E0 global
  (tu_0020A1F0.c `(T20AE *, int)`, tu_002413E0.c `(T241E *, int)` - two views of one entry).

## Promotion list: staging/tu_0033A640.c

- `config/units.csv`: `tu_0033A640,c,0x33A640-0x33AAC0,,,`. No data.
- func_0033A640 parked: INCLUDE_ASM at the promotion (global; tu_0020A1F0.c declares it).

## Promotion list: staging/tu_0033AAC0.c

- `config/units.csv`: `tu_0033AAC0,c,0x33AAC0-0x33B5C0,0x399470-0x3994A0,,` (the file map's
  .rodata row for jtbl_00399470).
- Linkage: func_0033AAC0 / AAF0 / AB90 / AE50 / B190 static (only caller func_0033B430);
  func_0033B430 global (tu_0020A1F0.c `(T20AE *, int)`, tu_00241190.c `(T2411E *, int)`).
- Includes tu_0024A2C0.h (func_0024A700).

## Promotion list: staging/tu_0033B5C0.c

- `config/units.csv`: `tu_0033B5C0,c,0x33B5C0-0x33BAB0,,,` before tu_0033BAB0. No data
  (D_005A2450 is ItemModel.c's .bss, D_0038C9F0 ModelSugo6.c's .rodata, both extern).
- Linkage: both global (tu_0020A1F0.c). func_0033B6D0 parked: INCLUDE_ASM.

## Promotion list: staging/tu_001D34B0.c

- `config/units.csv`: `tu_001D34B0,c,0x1D34B0-0x1D5280,,,` after effect (0x1C6780-0x1D34B0).
  No data of its own (the giant func_001D37B0 reads .sbss D_0039C4A8 and other units' data;
  check its .rodata when it is written).
- Linkage: all global. func_001D34B0 parked and func_001D37B0 asm: INCLUDE_ASM.
- **Type conflicts**: func_001D37B0 is `void (Chara *, Chara *, void *, void *, void *, int x5)`
  in tu_00151020.c (and four nonmatching/tu_00151020 copies) but `int (Chara *, Chara *,
  T167Mot *, QVec *, QVec *, int x5)` in tu_00167600.c; func_001D36F0 is `(Chara *)` in
  tu_00151020.c / tu_00277F50.c and `(T1F2Chr *)` in tu_001F2180.c; func_001D34B0's 4th
  parameter (tu_00167600.c's `QVec *pos`) and func_001D5210's 2nd (`Chara *p`) are unused;
  func_0020E140 (tu_0020A1F0, asm) has no C prototype anywhere - here `int (T1D3E *t, T1D3E *e,
  T1D3Mot *m, int, int, int, int, int *out)`.

## Unit boundary: tu_00339C10

- One row = one file (0x339C10-0x33A180): func_00339C10 is reached only from func_00339CF0,
  which only tu_0020A1F0's mode switch calls. It shares the D_004CA840 square fields with
  tu_0033A640 (mode 4) - the only link; no calls between the rows, and tu_0033A180 (mode 3)
  lies between them. Not part of tu_00337D30 (see the summary).

## Unit boundary: tu_0033A180

- One row = one file (0x33A180-0x33A640): three statics reached only through func_0033A5E0.
  Its func_0033A180 and func_0033A370 have twins in tu_0033AAC0: func_0033AAF0 makes the
  same side test (x / z / 1000, 10..14) and also returns the square, func_0033B190 is
  func_0033A370 with the record 0x1FC for 0x1FA. One file would share one static, so the
  twins are evidence that the mode rows are **separate files**.

## Unit boundary: tu_0033A640

- One row = one function (0x33A640-0x33AAC0), mode 4; see tu_00339C10 for the shared data.

## Unit boundary: tu_0033AAC0

- One row = one file (0x33AAC0-0x33B5C0): five statics reached only through func_0033B430;
  it owns the .rodata row jtbl_00399470.

## Unit boundary: tu_0033B5C0

- One row = one file (0x33B5C0-0x33BAB0): modes 0 and 1, both reached only from
  func_0020CBF0. It ends where src/tu_0033BAB0.c begins (that file's func_0033BDC0 is the kind
  routine of tu_0020A1F0, with its own helpers); no calls between them, so kept apart as the
  file map has them.

## Unit boundary: tu_001D34B0

- One row = one file (0x1D34B0-0x1D5280). **Not effect.c's tail** by evidence: effect.c ends
  with GS packet writers (func_001D3350 / 3420 / 3470) and never touches the battle entries,
  while every function here takes a character and works on its entry D_004E5BE0.e[o->f178],
  like tu_001D5740.c's "battle helpers of the characters"; the calls into effect.c
  (func_001CE920, 14 times with the giant) are made the same way tu_001D5740 calls effect.c.
  The row tu_001D5280 (func_001D5280 0x90, func_001D5310 0x430; called from tu_001652F0 and
  tu_001D5740) lies between it and tu_001D5740: the three rows may be one battle-helper file,
  but no call links tu_001D34B0 to them (func_001D37B0 calls only func_001D36F0 here), so kept
  apart as the file map has them.

## What remains

- func_0033A640 (69.0%), func_0033B6D0 (57.3%), func_001D34B0 (95.1%), leads in their headers.
- func_001D37B0 (0x1850, the damage of a hit: 13 calls of func_001CE920, func_0020E140,
  func_0016B680 x5, ...) - not attempted.

## For the next review

- **Tool bug**: tools/mwcc_try.py's compile-check-only path races on a cold compiler cache
  (see the summary); staging/tu_0033A640.c (all parked) waits for the fix, untracked.
- **Boundary decisions** (`NEEDS FABLE: yes — boundary`): each of the six rows kept as its own
  file. The twins (func_0033A180 = func_0033AAF0, func_0033A370 = func_0033B190) argue against
  joining the mode rows; tu_00339C10 and tu_0033A640 share only the D_004CA840 view;
  tu_001D34B0 is battle-helper code, not effect.c's tail (maybe one file with tu_001D5280 /
  tu_001D5740, no evidence).
- Type conflicts to settle at the promotion: func_001D37B0 void vs int, func_001D36F0's
  parameter type name, the unused parameters of func_001D34B0 / func_001D5210.
- One definition for the D_004CA840 square fields (T339Map / T33A6Map) at the promotion.
