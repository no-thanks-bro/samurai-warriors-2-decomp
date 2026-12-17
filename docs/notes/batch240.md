# Batch 240 — harness-only: the small rows before ObjAction.c, 0x2B6E30-0x2B9890 (staging)

## Summary

- Queue item 240: the file-map rows 0x2B6E30-0x2B9890 between SceneStageSel.c and
  ObjAction.c (36 functions, all < 0x400, none in config/units.csv, no data rows). The item
  says "thirteen rows"; the file map has **twelve** (tu_002B6E30, 7310, 75C0, 79A0, 7E10,
  8110, 85C0, 8870, 8AF0, 8F50, 9230, 9520).
- They are the officers' fight routines of **character kinds 12-17**, one block per kind
  (routines, the dispatcher on the distance class e->f7C, then the kind's target search).
  Written from scratch as **six staging files, one per kind** (boundary below):
  staging/tu_002B6E30.c (kind 13), tu_002B75C0.c (14), tu_002B79A0.c (15, with the 14 / 15
  target search), tu_002B8110.c (17), tu_002B8AF0.c (16), tu_002B9230.c (12).
- Result: **36 of 36 MATCH** in the harness, nothing parked. `tools/verify.sh
  staging/<each file>.c` passes (7/7, 4/4, 4/4, 10/10, 7/7, 4/4); every file also checked
  against the live include/ (`--data`).
- loop_guards.py: 0 constant-init guards in all twelve rows. rodata_range.py --staging: no
  file uses .rodata (rodata column empty); no .data / .sbss / .bss of their own either (they
  use D_004E5BE0 / its label D_004F5C40, D_004DEAB0, D_005A2450 and the scratchpad).
- Boundary: **NEEDS FABLE: yes — boundary** (rows joined per kind; see "Unit boundary").

## Per function

| address | size | file | runs | result / what made it match |
|---|---|---|---|---|
| 0x2B6E30 | 0x80 | tu_002B6E30 | 2 | MATCH: the side index as an **enum local set in if / else** (`T2B6Bool k; if (e->fB8 & 0x20) k = T2B6_FALSE; else k = T2B6_TRUE;`, tu_0020ABD0.c's func_0020CFF0 form); an `int` gives sltu / xori |
| 0x2B6EB0 | 0x40 | tu_002B6E30 | 1 | MATCH |
| 0x2B6EF0 | 0x120 | tu_002B6E30 | 1 | MATCH: chance chain on p[0..3] |
| 0x2B7010 | 0x160 | tu_002B6E30 | 1 | MATCH: `T2B6Bool on = 0 < e->fA4;`, life formula `1.0f + 0.01f * (50.0f - 100.0f * (cur / max))` (fused adda / msub / madd) |
| 0x2B7170 | 0x120 | tu_002B6E30 | 1 | MATCH |
| 0x2B7290 | 0x80 | tu_002B6E30 | 1 | MATCH: dispatcher switch (0 / 1 / 2,3) |
| 0x2B7310 | 0x2B0 | tu_002B6E30 | 4 | MATCH: the position copies as `vu0CopyVector` (a struct copy loses the 0xB0 frame's slot and the `addiu; lq a2; sq a2` form), the side an `int` (u8 adds andi), the index `o = T2B6_E(k + 4); if (k < 117) k++; else k = 0;` |
| 0x2B75C0 | 0xA0 | tu_002B75C0 | 1 | MATCH |
| 0x2B7660 | 0x80 | tu_002B75C0 | 1 | MATCH |
| 0x2B76E0 | 0x240 | tu_002B75C0 | 4 | MATCH: twin of tu_00240CE0.c's func_00240F30; `if ((m & 0x800) \|\| (m & 0x2000)) return;` (one return block), `g = (50.0f - (f32)(100.0f * (cur / max))) / 50.0f` (the cast stops adda / msub) in `if (l->f2 <= l->f0 / 2) ... else g = 0.0f;` |
| 0x2B7920 | 0x80 | tu_002B75C0 | 1 | MATCH |
| 0x2B79A0 | 0x2E0 | tu_002B79A0 | 8 | MATCH: life tests stored in an enum local (`low = l->f2 < MIN(l->f0 / 4, 50); if (low)`: `slt v1; beqz v1`), `l = &o->f80;` taken again before the second; the second as `if (low) {...} else return 0;`; the timer loop `T2B79_GS->pl[k].f20[(int)i] != 0` (index conversion: no pointer IV; `!= 0`: beqz instead of sltu / xori); the half chance through a block local `u32 n = p[9]; chance(n >> 1)` |
| 0x2B7C80 | 0x100 | tu_002B79A0 | 1 | MATCH |
| 0x2B7D80 | 0x90 | tu_002B79A0 | 1 | MATCH |
| 0x2B7E10 | 0x300 | tu_002B79A0 | 2 | MATCH: locals declared `i, o, e0, e1` (s4 / s3 / s2 / s1), the tail as `if (e0) { if (!e1 \|\| !(e0->fB8 & 0x200) \|\| !t2b79_has(e0->f08) \|\| !(e0->f08->fB8 & 0xC)) target(e0); else target(e1); return 1; } return 0;` |
| 0x2B8110 | 0x1C0 | tu_002B8110 | 3 | MATCH: the roll before the formula: `n = p[9]; f = ...; if (!(t2b81_rand() % 100 < (int)(f * n))) return 0;` (the chance inline evaluates n first), n its own u32 local (reusing i swapped the loop registers), `u32 i;` declared before the item pointer |
| 0x2B82D0 | 0x140 | tu_002B8110 | 3 | MATCH: `Chara *c = e->f14; Chara *t = e->f08->f14; vu0Distance2(&c->f40, &t->f40) <= 90000.0f` (the direct form swaps v0 / v1) |
| 0x2B8410 | 0x40 | tu_002B8110 | 1 | MATCH |
| 0x2B8450 | 0x170 | tu_002B8110 | 2 | MATCH: the entry chosen, not its character (`if (has) o = e->f08; else o = T2B81_E(s);` then `&o->f14->f40`: the f14 load in each branch, the E(s) address not folded) |
| 0x2B85C0 / 0x2B8600 | 0x40 each | tu_002B8110 | 1 | MATCH |
| 0x2B8640 | 0xF0 | tu_002B8110 | 1 | MATCH |
| 0x2B8730 | 0xC0 | tu_002B8110 | 1 | MATCH |
| 0x2B87F0 | 0x80 | tu_002B8110 | 1 | MATCH |
| 0x2B8870 | 0x280 | tu_002B8110 | 1 | MATCH: the lowest-life search (`int best = 1000`), as 0x2B7310 / 0x2B7E10 |
| 0x2B8AF0 | 0xB0 | tu_002B8AF0 | 2 | MATCH: `n = (n > 50) ? 50 : n;` (the game's MIN; an if gives one branch less); `static`, above its caller (func_002B8CD0 keeps p in a3 across the call) |
| 0x2B8BA0 / 0x2B8C40 | 0xA0 / 0x90 | tu_002B8AF0 | 1 | MATCH (0x2B8C40: `if (k) m = 0x1000001; else if (rand % 100 < 50) m = 1; else m = 2;` reuses the state's 2) |
| 0x2B8CD0 | 0x120 | tu_002B8AF0 | 1 | MATCH |
| 0x2B8DF0 / 0x2B8ED0 | 0xE0 / 0x80 | tu_002B8AF0 | 1 | MATCH |
| 0x2B8F50 | 0x2E0 | tu_002B8AF0 | 1 | MATCH: nearest to itself, `best = SPR(f32, 0x170)`, copies ep / tp / op declared in that order |
| 0x2B9230 | 0x150 | tu_002B9230 | 2 | MATCH: stored life test (`low = ...; if (!low) return 0;`), coin `(t2b92_roll() & 1) == 0 ? 8 : 9` |
| 0x2B9380 / 0x2B94A0 | 0x120 / 0x80 | tu_002B9230 | 1 | MATCH |
| 0x2B9520 | 0x370 | tu_002B9230 | 1 | MATCH: 0x2B7E10's top-2 with 0x2B8F50's distance to itself, `d1 = SPR(f32, 0x170); d0 = d1;` |

## Parked

None.

## New idioms (for the guide, if the review agrees)

- **A branchy 0 / 1 side index** (`beqz; b; daddu rX, zero` / `li rX, 1`) matches as an
  **enum-typed local set in an if / else** (`T k; if (e->fB8 & 0x20) k = T_FALSE; else k =
  T_TRUE;`), used here five times (0x2B6E30, 0x2B79A0, 0x2B8110, 0x2B8450, 0x2B9230) - the
  form of tu_0020ABD0.c's func_0020CFF0. Batch 236 notes say only `#pragma
  opt_rebuildconditionals off` keeps the branches; this form needs no pragma (worth a retry
  of the parked func_0020A1F0).
- **A stored compare** (`slt v1, a, b; beqz v1`, not `slt at`) = the test assigned to an
  enum local first (`low = a < MIN(...); if (low)`); when the original takes the address
  again for a second test (`addiu a1, s0, 0x80` twice), write `l = &o->f80;` again.
- **`if (u32_array[i])` in a loop with an early return** gave `sltu; xori; bnez`;
  `!= 0` written out gave the original's `beqz` (0x2B79A0).
- **A half chance in its own registers** (`lbu a3; srl v1, a3, 1`): `u32 n = p[9];
  chance(n >> 1)` (or an inline `chance_half(p[9])` with `n / 2` inside); `(u32)p[9] >> 1`
  as the argument keeps one register.
- **The roll before the chance's n** (the LCG `mult` before the float formula): write the
  compare without the chance inline, `if (!(rand() % 100 < (int)(f * n)))`.
- **An else-target chosen by the last test** (tests branch to the first call, the last test
  `bnez` to the second): `if (!a || !b || !c || !d) X; else Y;`.
- **Which of two loaded pointers gets v0 / v1** before a VU0 helper: pointer locals in
  declaration order (`Chara *c = e->f14; Chara *t = e->f08->f14;`, 0x2B82D0).
- **Choose the entry, then load its member** when the original loads `lw 0x14` in both
  branches and does not fold the entry address with 0x14 (0x2B8450).

## Promotion lists

All six go into config/units.csv between `SceneStageSel` (line 119) and `ObjAction`
(line 120), in this order. Rodata column empty, no data rows (none of the rows has one; the
ObjAction .rodata / .sbss / .bss rows 0x38DDAF-0x38E380, 0x39C71C-0x39C748, 0x5C1F20-
0x5C4A80 are not used by these functions). No header moves: every caller declares its own
prototype with its own entry view (tu_0020ABD0.c `T20AE *`, tu_002413E0.c `T241E *`,
tu_00241190.c `T2411E *`, tu_00243DB0.c `T243DE *`); the signatures agree (same argument
and return types), no shared header, so no conflict. The staging files keep D_004F5C40 as
`extern <view> D_004F5C40[];` (tu_002413E0.c does the same) and D_005A2450 as a local
ImItem view (ItemModel.c's own extern is in its .c).

### staging/tu_002B6E30.c (kind 13)

- config/units.csv: `tu_002B6E30,c,0x2B6E30-0x2B75C0,,,` (rows tu_002B6E30 + tu_002B7310).
- Linkage: global func_002B6EB0 (tu_002413E0.c's func_002413E0), func_002B7290 /
  func_002B7310 (tu_0020ABD0.c); static func_002B6E30 / 6EF0 / 7010 / 7170 (callers here).

### staging/tu_002B75C0.c (kind 14)

- config/units.csv: `tu_002B75C0,c,0x2B75C0-0x2B79A0,,,` (row tu_002B75C0).
- Linkage: global func_002B7920 (tu_0020ABD0.c); static func_002B75C0 / 7660 / 76E0.

### staging/tu_002B79A0.c (kind 15)

- config/units.csv: `tu_002B79A0,c,0x2B79A0-0x2B8110,,,` (rows tu_002B79A0 + tu_002B7E10).
- Linkage: global func_002B7D80 / func_002B7E10 (tu_0020ABD0.c; 0x2B7E10 for kinds 14 and
  15); static func_002B79A0 / 7C80.

### staging/tu_002B8110.c (kind 17)

- config/units.csv: `tu_002B8110,c,0x2B8110-0x2B8AF0,,,` (rows tu_002B8110 + tu_002B85C0 +
  tu_002B8870).
- Linkage: global func_002B82D0 / 8410 / 8730 (tu_00241190.c), func_002B8450
  (tu_0020ABD0.c, tu_00241190.c), func_002B87F0 / 8870 (tu_0020ABD0.c); static
  func_002B8110 / 85C0 / 8600 / 8640.

### staging/tu_002B8AF0.c (kind 16)

- config/units.csv: `tu_002B8AF0,c,0x2B8AF0-0x2B9230,,,` (rows tu_002B8AF0 + tu_002B8F50).
- Linkage: global func_002B8BA0 / 8DF0 (tu_00243DB0.c), func_002B8C40 (tu_0020ABD0.c,
  tu_00243DB0.c), func_002B8ED0 / 8F50 (tu_0020ABD0.c); static func_002B8AF0 (the match
  needs it, above func_002B8CD0) and func_002B8CD0.

### staging/tu_002B9230.c (kind 12)

- config/units.csv: `tu_002B9230,c,0x2B9230-0x2B9890,,,` (rows tu_002B9230 + tu_002B9520),
  directly before `ObjAction`.
- Linkage: global func_002B94A0 / 9520 (tu_0020ABD0.c); static func_002B9230 / 9380.

## Unit boundary

Evidence used (tools/users.py over all twelve rows): every caller of a function here is
either in the same kind block or outside the range (tu_0020ABD0, tu_002413E0, tu_00241190,
tu_00243DB0); no function of one kind calls another kind's. Two calls cross a file-map row
border, both inside one kind: func_002B6E30 -> func_002B7310 (kind 13) and func_002B8640 ->
func_002B82D0 / 0x2B8410 / 0x2B8450 (kind 17). The rest is a repeated shape: each kind is
"routines, dispatcher, target search" in address order, so the one-function rows after a
dispatcher (tu_002B7310, tu_002B7E10, tu_002B8870, tu_002B8F50, tu_002B9520) were joined to
the block before them. That shape is a hint, not evidence (as item 236 says); the decision
per file:

### staging/tu_002B6E30.c

- Rows tu_002B6E30 + tu_002B7310: **evidence** (the cross-row call 0x2B6E30 -> 0x2B7310).

### staging/tu_002B75C0.c

- Row tu_002B75C0 alone (kind 14's routines and dispatcher; its target search is kind 15's
  func_002B7E10). Alternative: one file with tu_002B79A0.c (kinds 14 + 15 share the target
  search) - no call between the two blocks, so kept apart.

### staging/tu_002B79A0.c

- Rows tu_002B79A0 + tu_002B7E10: **hint only** (the kind's routines + its target search;
  no call between the rows - the search is called by tu_0020ABD0 only).

### staging/tu_002B8110.c

- Rows tu_002B8110 + tu_002B85C0: **evidence** (0x2B8640 calls 0x2B82D0 / 8410 / 8450);
  + tu_002B8870: **hint only** (the kind-17 target search, called by tu_0020ABD0 only).

### staging/tu_002B8AF0.c

- Rows tu_002B8AF0 + tu_002B8F50: **hint only** (the kind-16 target search).

### staging/tu_002B9230.c

- Rows tu_002B9230 + tu_002B9520: **hint only** (the kind-12 target search). The file
  ends at ObjAction.c's first function (0x2B9890).

Alternatives for the review:

- **Per row** (the file map as it is): splitting the files at the row borders needs no
  linkage change (every function called across a row border is already global) and no data
  move (there is none); only the helper types / inlines would be copied.
- **One file for kinds 12-17**, as tu_002F5C40.c holds kinds 8-11 and tu_002413E0.c kinds
  0 / 3 / 5 / 6; against it: the address order of the blocks is 13, 14, 15, 17, 16, 12, and
  kinds 1 / 4 / 7 are separate units (tu_00240CE0, tu_00243DB0, tu_00241190).
- Kinds 14 + 15 as one file (the shared target search).

## What remains

Nothing in this item: all 36 functions match in staging. Promotion is the next step once
the boundary is decided (six rows above, or per row / one file).

## For the next review

- Decide the boundary (NEEDS FABLE: yes — boundary).
- The enum if / else side index (first idiom above) contradicts batch 236's note that only
  `opt_rebuildconditionals off` keeps a branchy 0 / 1; the parked func_0020A1F0
  (staging/nonmatching/tu_0020A1F0) may match with it.
- The run caps held: the only function at the cap was 0x2B79A0 (matched on its 8th run).
