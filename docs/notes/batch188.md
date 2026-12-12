# Batch 188 (harness only): the new unit tu_002C2160 from scratch (staging)

## Summary

- **tu_002C2160** (`staging/tu_002C2160.c`): **35 of the 40 functions under 0x400 match**
  (0x1B40 bytes of 0xBA20), 4 parked (96.1%, 94.6%, 94.6%, 85.1%), 1 not tried
  (func_002C7B50, 0x370). The 19 large functions (0x420-0xD90; the first function
  func_002C2160, 0x6B0, among them) stay asm placeholders, as the queue said.
- The post-battle result pages of StatePostBattle.c: page set-ups (interpolator store blasts
  into the unit's `.bss`, counters of the number roll-ups), the page draws (pack images through
  cmnparts.c, GS sprites, digits), the experience / level bars, the item description box.
- The unit's `.bss` (0x5C4D50-0x5C50F0) is one struct, `T2C2Work D_005C4D50` (macro `W`);
  StatePostBattle.c's `extern int D_005C50E0[] / D_005C50DC[] / D_005C50BC[]` are its members
  `f390` / `f38C` / `f36C`.
- Boundary: the file map's row is right (see "Unit boundary").
- Check: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_002C2160.c --data` - 35/35 match,
  both jump tables `data OK`, against a copy of include/ (`-I scratch_b188/inc`) and against
  the live include/.

## Per-function table

Runs = compile runs of that function (a run compiles all its variants at once).

| function | size | runs | what made it match |
| --- | --- | --- | --- |
| func_002C2810 | 0x290 | 3 | the row index `u32 j`: MWCC then keeps the scaled `j * 12` across the calls (int j: 73.8%) |
| func_002C2E40 | 0x130 | 3 | the digit count as a counter that is not folded: `n = 0; ... n++; ... n++; ... n += func_001A7980(v)` (83.6% with one expression) |
| func_002C2F70 | 0x30 | 1 | first form |
| func_002C33C0 | 0x60 | 1 | first form |
| func_002C3420 | 0x190 | 2 | `int d = (u8)(n / 10)` (a u8 local gives a second `andi`, 93%) |
| func_002C35B0, func_002C35D0 | 0x20, 0x40 | 1 | first form |
| func_002C3A90 | 0x40 | 1 | first form |
| func_002C3AD0, func_002C3CA0 | 0x1D0, 0x1E0 | 1-2 | the game-state view `T2C2_GS->pl[p].chara` (a cast keeps the member offset in the load) |
| func_002C4460 | 0x30 | 1 | first form |
| func_002C4490, func_002C50D0 | 0x30, 0x180 | 2 | made `static`: their callers func_002C52D0 / 5E60 / 6920 / 7290 then use v1 instead of v0 for the temps (61.5% before) |
| func_002C4BC0, func_002C4CB0 | 0xF0 each | 1 | switch cases written in code-block order (8, 9, 0..7): both jump tables `data OK` |
| func_002C5250 | 0x80 | 1 | first form |
| func_002C52D0, 5E60, 6920, 7290 | 0x40 each | 2 | the static callees (above) |
| func_002C5310, 5EA0, 5F30, 6960, 72D0 | 0x80-0x90 | 2 | `v = X / 30 + 1; func_003149C0(&W.cnt, 0, X, v <= 0 ? 1 : v);` (the bgtz form; 90% with if) |
| func_002C5E50 | 0x10 | 1 | first form |
| func_002C68A0 | 0x80 | 1 | first form |
| func_002C7EC0 | 0x330 | 4 | the message index in a block-local `int j = id + 0xD4;` per use (in place `id + 0xD4` folds into `%lo(D_00388EC0 + 0x350)`, 89.7%); in the two branches with a call, j declared in the branch (a function-level j is computed before the call and lives in s1 across it, 97.1%) |
| func_002C81F0 | 0x110 | 3 | the three `W.f2B0[i] = 1.0f` in order 0, 1, 2 (written 0, 2, 1 MWCC stores 1 then 2 and the harness says MATCH* with an inconsistent D_005C4D50) |
| func_002C8300 | 0x110 | 1 | interpolator store blast drafted with `tools/case_stores.py --draft` |
| func_002C9C30 | 0x50 | 1 | first form |
| func_002C9C80 | 0xF0 | 3 | `u8 n` parameter with an int flag (u8 flag + u8 n: 90%) |
| func_002C9D70 | 0x70 | 2 | `W.b1.f4 = W.b1.f6; W.b1.f8 = 1; W.b1.fC = 0;` after the two calls (80.8% in another order) |
| func_002CC810, func_002CC990 | 0x180, 0x20 | 1 | first form |

Pre-check: `tools/loop_guards.py --unit tu_002C2160` - no function with a constant-init loop
guard (so the twins 0x2C44C0 / 0x2C4840 are not loop-guard cases).

## Parked functions (`staging/nonmatching/tu_002C2160/`)

| function | size | best | diff class | what the header says |
| --- | --- | --- | --- | --- |
| func_002C2AA0 | 0x3A0 | 96.1% | registers only (img / ti swap s4 / s5) | ScenePreBattle.c's PB_SLIDE body without the slide; 4 runs + pragma sweep |
| func_002C44C0 | 0x380 | 94.6% | scheduling only (prologue, template copy, call setup) | the .data template as a struct of floats, assigned in front of the loop; `#pragma opt_returnloopdepthinstatementvalue on`; 8 runs + sweep |
| func_002C4840 | 0x380 | 94.6% | the same (twin: D_0036D0A0, y 0x9E) | written from 0x2C44C0 |
| func_002C4DA0 | 0x330 | 85.1% | if/else joins padded here, not in the original (a rebuilt select there) + template copy order | union { struct of 10 floats; int v[10]; } copied as `t.s = D.s`; 6 runs + sweep |

Each got one `tools/pragma_variants.py` run (57 settings): none better. The twins 44C0 / 4840
were parked before the union spelling of 4DA0 was found; trying it on them is the first
"Next" step.

## New idioms (for the guide)

- *Table index in its own block-local* (func_002C7EC0): `D[id + 0xD4]` folds the constant
  into `%lo(D + 0x350)`; the original's `addiu; sll; addu` per use is
  `{ int j = id + 0xD4; ... D[j] ... }` - one block-local per use, declared inside the branch,
  so that it is computed after a call in the same statement (SceneMugenSel.c has the one-use
  form).
- *A template read as words but copied with lwc1 / swc1* (func_002C4DA0, 44C0): the local is a
  union of a struct of floats (the element copy) and an int array (the reads `t.v[i]`), copied
  through the struct member only (`t.s = D.s`). A cast `((int *)&t)[i]` keeps `&t` in its own
  saved register (one more s-register, i spilled: 62.4%); copying the whole union: 74.3%.
- *Static callee changes the caller's temps* (func_002C52D0 family): a same-unit callee that is
  `static` and defined above its caller makes MWCC pick v1 instead of v0 for the caller's
  temps in a void function.
- *u32 row index* (func_002C2810), *non-folded counter* (func_002C2E40), `int d = (u8)(n / 10)`
  (func_002C3420), `v <= 0 ? 1 : v` (func_002C5310 family), switch cases in code-block order
  (func_002C4BC0 / 4CB0): see the table.

## Promotion list

- `config/units.csv`: a new row **between `tu_002BBF00` (line 100) and `ScenePreBattle`
  (line 101)**:
  `tu_002C2160,c,0x2C2160-0x2CDB80,0x38E8A0-0x38E900,,`
  (`tools/rodata_range.py --staging staging/tu_002C2160.c`: the two jump tables
  jtbl_0038E8A0 / jtbl_0038E8D0 of func_002C4BC0 / func_002C4CB0, 0x28 each, then the pad to
  0x38E900.) No `.data` and no `.bss` column: the C code defines no data; `.bss` stays the
  extern `T2C2Work D_005C4D50` (0x3A0 = the whole row 0x5C4D50-0x5C50F0).
- *Data the C functions use as externs* (keep extern; owned by the asm / other units):
  D_005C4D50 (this unit's .bss as one struct), D_003983F0 (icon table), D_0036E218 (level digit
  colours), D_00378680 / D_00388EC0 (shared tables), D_0039C298 (.sdata, address only),
  font.h's D_0047C0A4 .. D_0047C0C4. The parked functions add D_0036D070 / D_0036D0A0 /
  D_0036D0D0 (this unit's .data templates), D_0038E730 / 740 / 750 / 790 / 800 (this unit's
  .rodata position tables): when they become C those move into the C object and the `.data` /
  `.rodata` columns grow.
- *Linkage*: called from other units (stay global): func_002C2160, 2810, 2FA0, 5310, 5390,
  5EA0, 5F30, 5FC0, 6960, 69E0, 72D0, 7350, 7B50, 8960, 9C80, CC990, CD5D0
  (StatePostBattle.c), func_002C9D70 (tu_0023C8C0.c), func_002CA5A0 / AA70 / AFD0
  (tu_002BBF00.c). Already `static` in C: func_002C4490, func_002C50D0. Called only inside the
  unit but by asm functions, so they stay global until their callers are C: func_002C7EC0
  (called by func_002C8EA0) and the other C functions of `tools/users.py --unit-funcs
  tu_002C2160`'s unit-only list (2E40, 2F70, 33C0, 3420, 35B0, 35D0, 3A90, 3AD0, 3CA0, 4460,
  4BC0, 4CB0, 52D0, 5E60, 6920, 7290, 8300, CC810).
- *Header moves*: none needed. The staging file uses its own types (`T2C2C` = StatePostBattle's
  SpoC, `T2C2D` = SpoD, `T2C2E` = SpoE, `T2C2Get` = SpoGet, `T2C2Pos` = ScenePreBattle's
  PbPos); a shared header is optional. It includes font.h (new for func_002C7EC0).
- *Prototype conflicts to settle at promotion*:
  - StatePostBattle.c declares `void func_002C2810(void *a, int page, u8 c, int d);` - the
    definition here is `(CpBuf *pk, int page, int c, int k)` (int c; if the declaration is
    changed, check that StatePostBattle's callers still match).
  - func_002C8EA0's `u8 v` (last parameter; the caller loads it last).
  - func_0031B090: ScenePreBattle.c `u8 lv`, tu_002ED2E0.c `u8 a`, here `int lv` (passed on
    unmasked in func_002C7EC0) - local prototypes, as now.
  - func_002CA5A0 / AA70 / AFD0: tu_002BBF00.c `(int a, u8 r0, u8 r1, int p)` (still asm here).

## Unit boundary

Checked both ends (agent_brief §5): the row 0x2C2160-0x2CDB80 is right, no change to
`config/file_map.csv` or `config/units.csv` beyond the new row above.

- No function of tu_002BBF00 (src/tu_002BBF00.c and asm/nonmatchings/tu_002BBF00) or of
  ScenePreBattle (src/ScenePreBattle.c and asm/nonmatchings/ScenePreBattle) reads this unit's
  `.data` 0x36CE90-0x36D100, `.rodata` 0x38E520-0x38E990 or `.bss` 0x5C4D50-0x5C50F0 (every
  `D_` symbol of those files checked against the three ranges).
- This unit's asm reads none of the neighbours' rows (tu_002BBF00: `.data` up to 0x36CE90,
  `.rodata` up to 0x38E520, `.bss` 0x5C4A80-0x5C4D50; ScenePreBattle from 0x36D100 /
  0x5C50F0).
- The last function before the row, tu_002BBF00's func_002C1FA0, uses its own D_0036CCF0 and
  D_005C4AE4 .. D_005C4D40; the first after it, ScenePreBattle's 0x2CDB80, only D_004DEAB0.
  This unit's first function func_002C2160 writes only its own `.bss` (D_005C4D50 ..
  D_005C50DC) and calls its own functions; its last, func_002CD5D0, uses its own `.data`
  D_0036CE90, `.rodata` D_0038E520.. and `.bss` D_005C50B0 .. D_005C50DC.

## What remains

- **func_002C7B50** (0x370, FPU; not tried): two interpolator steps `func_001B4EF0(&W.lerp[x],
  &tmp, &flag, 0)` (1.0f in f12), `func_00316E10`, `func_002C3610` four times in a loop (y 0x4E
  + 0x42 i), func_002C2AA0 with D_0036D010; a u8 difference kept in a 128-bit register
  (`paddub`, `sq` to the stack). StatePostBattle.c's prototype: `void func_002C7B50(void *a,
  void *b, void *c, u8 d, u8 e, u8 f, int g, SpoA *h, SpoPl *i, u8 j);`.
- The 19 large functions, func_002C2160 among them (the promotion batch or a later from-scratch
  batch); the smallest as templates: func_002C2FA0 0x420, func_002C3610 0x480,
  func_002CD120 0x4B0.
- The four parked ones (their headers' "Next").
- Suggested next group: func_002C7B50 with its callees func_002C3610 (0x480) and
  func_002C2AA0 (parked); then func_002CA5A0 / AA70 / AFD0 (a family of three, called from
  tu_002BBF00.c); then the bar pages 44C0 / 4840 / 4DA0 together (all three use a .data
  template of the same kind).

## For the next review

- func_002C81F0 was MATCH* (same instructions, two stores swapped) until the stores were
  written in address order; the harness flags MATCH* as not a match - good.
- func_002C7EC0 is defined global, not static: its only caller is asm (func_002C8EA0), and
  MWCC may drop a static function that no C code calls.
- The select question of func_002C4DA0 (the original leaves an if/else join inside a loop
  unpadded, ours pads it) is the opposite direction of docs/notes/select_study.md's recipe;
  worth one look by someone who knows that study.
- Scratch: `scratch_b188/` (inc/ copy of include/, v/ variant files and templates).
