# Batch 196 (harness-only): tu_00327170, tu_0016B1C0, tu_001652F0 from scratch

## Summary

Three asm units written from scratch into three staging files (queue item 196). All three
check `--data` clean against the live `include/` (no `-I`), no warnings.

| Unit | Functions | Match | Parked | Left asm (large) | Data |
|---|---|---|---|---|---|
| tu_00327170 | 17 | 11 (all 13 small but 2) | 2 (0x3283A0 93.3%, 0x329370 96.9%) | 4 (0x3271F0, 0x327840, 0x327EA0, 0x328850) | .rodata 0x2C @ 0x398E70 OK |
| tu_0016B1C0 | 7 | 7 | 0 | 0 | none |
| tu_001652F0 | 10 | 5 (of 7 small) | 2 (0x166C40 77.8%, 0x166FC0 72.4%) | 3 (0x165450, 0x165DC0, 0x166280) | none from C |

23 functions matched in all. `tools/loop_guards.py --unit <unit>`: 0 guards in each of the
three units. Every parked function had one `tools/pragma_variants.py` run; one function
(func_00328670) matched only through it (`opt_rebuildconditionals off`, see below).

## Per-function table

Runs = compile runs of `mwcc_try.py` for that function, approximate (a `--variants` file counts
as one).

### tu_00327170 (the board game's main scene)

| Function | Size | Result | Runs | What decided it |
|---|---|---|---|---|
| func_00327170 | 0x60 | MATCH | 1 | |
| func_003271D0 | 0x8 | MATCH | 1 | |
| func_003271E0 | 0x8 | MATCH | 1 | |
| func_003271F0 | 0x5E0 | asm | - | large, for promotion |
| func_003277D0 | 0x70 | MATCH | 2 | the pad loop breaks on `m & padn_trig(i)`, returns u8 |
| func_00327840 | 0x568 | asm | - | large |
| func_00327DB0 | 0xE8 | MATCH | 4 | the player store `GC->pl[D_0039C7D2].f04 = 5;` first (after the two byte stores: 67.2%), and through the cast view GC (the struct-typed global folds 0x2E4C into %lo: 98.3%) |
| func_00327EA0 | 0x4FC | asm | - | large |
| func_003283A0 | 0x2C8 | PARKED 93.3% | 10 + sweep | registers only |
| func_00328670 | 0x1D4 | MATCH (pragma) | 8 + sweep | `int k = G->pl[i].f15;` before the if / else on `G->size == 1`, the home table `T327_HT->h[k].big / .small`, `GC->pl[t327_rand() & 3].f15` in the call; plain C 91.5% (table base / square in t6 / t5 swapped), `#pragma opt_rebuildconditionals off` gives 100% |
| func_00328850 | 0x680 | asm | - | large |
| func_00328ED0 | 0x40 | MATCH | 1 | |
| func_00328F10 | 0x300 | MATCH | 4 | the jump table's case order in source 0..6, 9, 10, 7, 8; in case 7 `int i;` declared before `u32 m = 0;` (m in a0, i in a1) |
| func_00329210 | 0x1C | MATCH | 1 | |
| func_00329230 | 0x54 | MATCH | 1 | |
| func_00329290 | 0xDC | MATCH | 2 | |
| func_00329370 | 0x308 | PARKED 96.9% | 7 + sweep | one alignment nop |

### tu_0016B1C0 (small character helpers)

| Function | Size | Result | What decided it |
|---|---|---|---|
| func_0016B1C0 | 0x50 | MATCH | the movement block as a local view pointer |
| func_0016B210 | 0x20 | MATCH | |
| func_0016B230 | 0x30 | MATCH | the unit record read in the folded form (T16B_B8) |
| func_0016B260 | 0x34 | MATCH | same, `(... & 2) != 0` |
| func_0016B2A0 | 0xCC | MATCH | the two tests as one `\|\|` (two `if`s: 92.2%) |
| func_0016B370 | 0x308 | MATCH | `old` an int read before mx; the integer part its own s16 and the sum before the fraction; `r = r * 16.0f` as its own statement (one expression puts the constant first); `n++` before the mask; the byte at 0x1BC a direct member (union T16BCh) |
| func_0016B680 | 0x44 | MATCH | the call casts to T16BCh * |

### tu_001652F0 (character set-up and motion)

| Function | Size | Result | What decided it |
|---|---|---|---|
| func_001652F0 | 0x15C | MATCH | the instance's first two stores through an inline (two stores through o->f11C re-read it: 95.5%) |
| func_00165450 | 0x558 | asm | large |
| func_001659B0 | 0x38 | MATCH | |
| func_001659F0 | 0x98 | MATCH | tu_00151020.c's pos_sync tail (vu0AddVector / vu0CopyVector) |
| func_00165A90 | 0x330 | MATCH | `i` declared before `e`; `&o->c == e->f88`; the record loop with its own pointer and the original's counter 2..12 (`r` set first) |
| func_00165DC0 | 0x4BC | asm | large |
| func_00166280 | 0x9B8 | asm | large |
| func_00166C40 | 0x374 | PARKED 77.8% | 13 runs + sweep |
| func_00166FC0 | 0x3CC | PARKED 72.4% | 12 runs + sweep |
| func_00167390 | 0x268 | MATCH | the size test `(u32)f1BA <= 3` (sltiu; `< 4`, `< 4u` give slti) |

(Run counts for tu_0016B1C0 / tu_001652F0's matches were 1-6 each; not kept per function.)

## Parked

All four files start with the best score, the diff class and the re-run command.

- `staging/nonmatching/tu_00327170/func_003283A0.c`: 93.3% against the committed file
  (94.4% while D_005BE140 was a `u8 []` with a cast view - the struct-typed global that
  func_00328670 / func_00327DB0 need costs 2 instructions here). Diff class: registers only
  (the constants 1 / 2 / 3 in a3 / a2 / a1, ours t0).
- `staging/nonmatching/tu_00327170/func_00329370.c`: 96.9%, 192 of 194 instructions. Diff
  class: one alignment nop - the join of the third table access (second loop) is 8-aligned in
  the original. `opt_rebuildconditionals off` pads it but breaks other code (90.3%).
  What lifted it: the square table address as ModelSugo6.c writes it (`D_0038C9F0 + i * 14`,
  `+ 0x460` in the else arm, through an inline: 36.6% -> 92.8%) and the last double loop with
  the names swapped (outer j < 4, inner i < 3, `func_00289490(j, i)`: 96.9%).
- `staging/nonmatching/tu_001652F0/func_00166C40.c`: 77.8% with
  `opt_optimizecontrolflow off`, 75.1% plain. Diff class: the loop tail's block layout (the
  original tests `n >= 3` with sltiu after the switch and keeps a nop in the default `b`
  delay slot) and the curve's FPU registers.
- `staging/nonmatching/tu_001652F0/func_00166FC0.c`: 72.4%, 243 of 243 instructions. Diff
  class: register allocation only (lookup, key loop, curve, bones).

## New idioms

- *Square table records of the board game*: `D_0038C9F0 + i * 14` (and `+ 0x460` for the
  small board) through a small inline returning a record pointer - the same spelling as
  ModelSugo6.c; a typed array view (`&((T *)D_0038C9F0)[i]`) is 37%.
- *One struct-typed global, two views per function*: with `extern T327Game D_005BE140;`
  `G->pl[i].f04` folds the member offset into %lo (`lui; sb 0x2E4C+lo`); where the original
  keeps `addiu base; sb 0x2E4C(base)` the cast view `((T327Game *)&D_005BE140)->...` does it.
  Both in one file (`G` and `GC` macros).
- *The turn bytes D_005C127A are D_005BE140 + 0x313A* (the same game block: `ord[4]`, turn,
  size). Declaring them as members of the block (not a separate extern) stops the compiler
  hoisting their loads above stores into the block (func_003283A0).
- *A random index in a call argument*: `GC->pl[t327_rand() & 3].f15` (cast view) where the
  struct view loads the base too early.
- *Declaration order inside a case*: `int i;` before `u32 m = 0;` gives m the lower register.
- *Swapped loop names in a nested loop* (func_00329370): the outer counter in s1 / inner in s0
  needs the outer loop's variable declared later (batch 96's rule, here by reusing `j`/`i`).
- *`r = r * 16.0f` as its own statement* keeps the operand order of `mul.s` (in one expression
  MWCC puts the constant first).
- *A byte past the types.h members as a union member* (`union { Chara c; struct { u8
  pad[0x1BC]; u8 f1BC; } x; }`): a cast or a view pointer keeps the address in a register.
- *`(u32)x <= 3`* for sltiu where `< 4` gives slti.

## Promotion list

### tu_00327170

- `config/units.csv` row between `SceneMugenSel` (line 120) and `tu_00329680` (line 121):
  `tu_00327170,c,0x327170-0x329680,0x398E70-0x398EA0,,`
  (`tools/rodata_range.py --staging`: 0x398E70-0x398EA0, jtbl_00398E70 used by func_00328F10).
- Small data stays extern with D_ names: .sdata D_0039C2A8 (file map row 656, read by the
  asm part only), .sbss D_0039C7D0..D_0039C7D5 (row 709).
- Linkage: every function stays global (users.py: func_003271D0 / func_003271E0 called by
  PartsSugo6.c and SceneCharaSel.c; the rest by func_00328F10 or the scene table; no static
  candidates found).
- Header: the file declares `extern T327Game D_005BE140;` - sugoroku.h declares D_005BE140
  with another type, so the file does not include sugoroku.h (it uses PartsSugo6.h,
  SceneCharaSel.h etc.). At the promotion either keep sugoroku.h out or give the block one
  type in a header. sugoroku.h's SgPl starts at 0x2E50; this unit needs the record from 0x2E48
  (same as tu_0027C110.c's T27Pl).
- func_00328670 carries `#pragma push / opt_rebuildconditionals off / pop` with a comment
  line (ModelSugo6.c's func_002E72F0 reads the same home table under the same pragma).

### tu_0016B1C0

- `config/units.csv` row after `tu_00167600` (line 28), before `Weapon` (line 29):
  `tu_0016B1C0,c,0x16B1C0-0x16B6D0,,,` (no .rodata: `rodata_range.py` says leave it empty).
- Declarations in the build (all consistent with the definitions except func_0016B370's):
  - func_0016B230: `include/types.h:1029` `int func_0016B230(Chara *o);` (the definition
    returns int; users effect.c, tu_00151020.c, tu_00167600.c, tu_001D5740.c, tu_002488C0.c,
    tu_00258A10.c). Comment says "asm" - drop that at the promotion.
  - func_0016B260: local `int func_0016B260(Chara *c);` in src/ItemModel.c:147,
    src/StateBattle.c:125, src/tu_00161620.c:156 (and staging/tu_001652F0.c) - the
    definition is `int func_0016B260(Chara *o)`. A types.h line would replace them.
  - func_0016B370: local `void func_0016B370(Chara *o, f32 f);` in src/tu_00151020.c:96,
    src/tu_00167600.c:173, src/tu_001D5740.c:177; the definition returns int (1 = gauge
    full; func_0016B680 returns it) and takes the union view T16BCh. With the types.h member
    `u8 f1BC` (see below) it can be `int func_0016B370(Chara *o, f32 f)` - checked with a
    header copy: same code. The void callers ignore the result, so their code does not
    change.
  - func_0016B1C0: src/Bullet.c:48 `extern void func_0016B1C0(void *, Bullet *);` - the
    definition is `void func_0016B1C0(Chara *o, T16BBul *b)` (T16BBul a view of Bullet with
    f94).
  - func_0016B210 (tu_00151020's func_0015EE50), func_0016B2A0 (tu_0024A750's
    func_0024AAE0), func_0016B680 (tu_001652F0's func_00165DC0, tu_001D34B0's func_001D37B0):
    asm callers only - no declarations in C.
- Header: types.h Chara has 0x1BC in a pad; the promotion can add `u8 f1BC;` (musou
  fraction in sixteenths).

### tu_001652F0

- `config/units.csv` row before `tu_00167600` (line 28):
  `tu_001652F0,c,0x1652F0-0x167600,,,` (its C functions use no .rodata. The file map's
  .rodata row 0x376ED0-0x376F08 holds two jump tables: jtbl_00376ED0 of the asm
  func_00166280 (read at 0x1662E4) and jtbl_00376EF0 of the parked func_00166FC0 (read at
  0x1670D0) - they stay with the INCLUDE_ASM files. The .data row 0x362F10-0x363010 is read
  only by the asm func_00165450.)
- Linkage: all global (users: func_001659B0 tu_001BF8E0; func_001659F0 sc_ctrl.c,
  tu_00151020, tu_00181970, tu_001BF8E0, tu_001C3350, tu_0020ABD0; func_00165A90 eight units;
  func_00167390 / func_00166C40 / func_00166FC0 MotionManager.c; func_00166C40 also
  tu_00167600).
- Types: T165Bone / T165Inst2 are views of tu_00147B30.c's T147Bone / T147Inst2 (model.h
  ModelInst2); T165Mot20 / struct MotSet / T165Anm / T165AnmSet of tu_00151020.c's Mot20 /
  MotSet / Anm20 / AnmSet; t165_held = tu_00167600.c's t167_held. No conflicts with the build.

## Unit boundary

### tu_00327170

- Start (0x327170, after SceneMugenSel.c 0x323930-0x327170): a file of its own.
  SceneMugenSel.c is the survival mode's stage select (`__FILE__` "SceneMugenSel.c" in
  func_00326E30, 31 functions, its own .bss 0x5EC684-0x5EC810, no .sdata / .sbss); this unit
  is the board game's main scene (the PartsSugo6.c / ModelSugo6.c blocks, the game block
  D_005BE140). No call in either direction (SceneMugenSel.c names only its own
  func_00327010 / func_003270C0), no shared data; this unit has its own .sdata (0x39C2A8) and
  .sbss (0x39C7D0-0x39C7D8). Its five scene functions (func_00328F10, func_00329210,
  func_00329230, func_00329290, func_00329370) have no callers - a scene table of their own,
  separate from SceneMugenSel's. The .rodata order (SceneMugenSel 0x398E28-0x398E70, then
  0x398E70) fits either. So: not SceneMugenSel.c's tail.
- End (0x329680): batch 190's finding stands (tu_00329680 a file of its own; the "%s" at
  0x398EA0 is tu_00329680's, the row ends at 0x398EA0). The jtbl ends at 0x398E9C, padded to
  0x398EA0. Two nops pad the text to 0x329680.

### tu_0016B1C0

- Start (0x16B1C0, after tu_00167600 0x167600-0x16B1C0): same subject (character helpers
  next to the motion helpers), no shared data; tu_00167600.c calls func_0016B230 /
  func_0016B370. A merge with tu_00167600 is possible but nothing forces it.
- End (0x16B6D0): three nops pad to 0x16B6D0; the next row tu_0016B6D0 (func_0016B6D0 the
  musou spend, func_0016B830 its only caller, called by tu_001652F0's func_00165DC0) has the
  same subject (musou gauge) - a weak hint that tu_0016B6D0 is this file's tail. No data in
  either.

### tu_001652F0

- Start (0x1652F0, after tu_00164C10 0x164C10-0x1652F0, 4 functions): no calls between the
  two (tu_00164C10 calls its own three and 0x16BFA0 / 0x16D330 / 0x16D940; this unit calls
  func_00164B50 of tu_00164810, not tu_00164C10). Data chain in order: .rodata tu_00164C10
  0x376EB0-0x376ED0 then this unit 0x376ED0-0x376F08; .data tu_00161620 0x362EE0-0x362F10
  then this unit 0x362F10-0x363010. Nothing for or against a merge; keep the map's row.
- End (0x167600): two nops pad to 0x167600; tu_00167600.c follows (the shared t167_held
  inline and the T167E form are header-level, not a file signal).

## What remains

- tu_00327170: 4 large (0x3271F0 0x5E0, 0x327840 0x568, 0x327EA0 0x4FC, 0x328850 0x680) and
  2 parked.
- tu_001652F0: 3 large (0x165450 0x558, 0x165DC0 0x4BC, 0x166280 0x9B8) and 2 parked.
- tu_0016B1C0: complete.

## For the next review

- Three promotion rows ready (above); tu_0016B1C0 is a full C file.
- func_00328670 matched only with `opt_rebuildconditionals off` (same table, same pragma as
  ModelSugo6.c's func_002E72F0) - main-session decision whether that is acceptable as is.
- D_005BE140's type: sugoroku.h vs this unit's struct-typed declaration (header work at the
  promotion).
- tu_0016B6D0 as tu_0016B1C0's tail (weak hint, same subject).
