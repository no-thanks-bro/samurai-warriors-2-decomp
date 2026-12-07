# Batch 114 (harness only): tu_00300360 group B, 0x309350-0x30B0B0

Queue item 114. Staging file `staging/tu_00300360.c`, parked attempts in
`staging/nonmatching/tu_00300360/`.

## Summary

- **39 of 42 functions MATCH** in the harness (0x19A0 of the group's 0x1D60 bytes): stage-object
  action types 6 / 7, 9, 10, 22, 26, 27, 28 and 29 of ObjAction.c's type table D_0038DDC0
  (the staging file's header comment lists every function's table slot). Checked with
  `-I scratch_b114/inc` and against the live `include/` (no `-I`): 40 / 40 tags MATCH
  (39 + the static copy of func_00300360); `--data` clean (the group emits no `.rodata` /
  `.data`).
- **Parked (3)**: 0x309C20 99.0%, 0x30A990 98.6%, 0x30AFA0 97.0% (operand / block order,
  details below). Their placeholders in the staging file are `/* func_X: asm -- PARKED ... */`.
- Draft all, compile once: 31 / 43 at the first compile, then `--variants` files.
- `tools/loop_guards.py --unit tu_00300360`: no function of this range has a constant-init
  guard.
- **Prototype facts** found here (they matter for the promotion):
  - effect.c's func_001CEB30 / func_001CECA0 take a **pointer** third argument (the effect's
    direction; tu_00257480.c's record keeps it as `QVec *fF8`). With effect.h's `int b` the
    cast argument `(int)&r->dir` is kept across the call in a saved register (0x309590 63%);
    with a pointer it is recomputed after each call like `&b->pos` (MATCH). The staging file
    does not include `effect.h`; it declares the three effect.c functions itself.
  - func_002F5020 (asm, tu_002F3C20) takes `int mode` (it does `andi a1, 0xFF` itself);
    0x309B30 passes its raw `st`. src declares it `u8 mode`.
- Unit end: tu_0030B0B0 does **not** belong to the file (section "Unit boundary").

## Per-function table

Runs = compile runs for that function (the first whole-file compile counts as 1).

| addr | size | runs | linkage | what made it match |
|---|---|---|---|---|
| 0x309350 | 0xD0 | 1 | global | first draft (type 22 f00) |
| 0x309420 | 0x90 | 3 | static | indexed rows `T309Row *r = &D[i]` and `f32 t = r->t; f32 e = t + r->len;` before `t < s->f4 && s->f4 <= e` |
| 0x3094B0 | 0xE0 | 3 | global | the `s == NULL` arm first in the act_on branch |
| 0x309590 | 0x2A0 | 11 | global | indexed rows; pointer third argument of func_001CECA0 (local prototype) |
| 0x309830 | 0xC0 | 1 | global | first draft |
| 0x3098F0 | 0x70 | 1 | global | first draft (draw table D_0036DFA0 entry 3) |
| 0x309960 | 0x30 | 1 | global | first draft |
| 0x309990 | 0x140 | 1 | global | first draft |
| 0x309AD0 | 0x40 | 1 | global | first draft |
| 0x309B10 | 0x20 | 1 | global | first draft |
| 0x309B30 | 0xC0 | 3 | global | `u32 j = k + i;` local for both calls; func_002F5020 `(u32, int)` |
| 0x309BF0 | 0x30 | 1 | global | first draft |
| 0x309C20 | 0x190 | 12 | global | PARKED 99.0% |
| 0x309DB0 | 0x1A0 | 1 | static | first draft |
| 0x309F50 | 0x150 | 4 | global | pointer copy `int *r = D_0036DF80[p[0]]; ... for (q = r; *q < 0x1E; q++)` |
| 0x30A0A0 | 0x90 | 6 | static | the same pointer copy (`p` checked, `q` walks) |
| 0x30A130 | 0xA0 | 1 | global | first draft |
| 0x30A1D0 | 0x160 | 1 | global | first draft |
| 0x30A330 | 0x30 | 3 | global | `D_0039C788 = D_0039C790; D_0039C788->next = NULL;` |
| 0x30A360 | 0x30 | 1 | static | first draft |
| 0x30A390 | 0x40 | 1 | static | first draft |
| 0x30A3D0 | 0x20 | 1 | static | first draft |
| 0x30A3F0 | 0xD0 | 5 | global | `u8 c = func_002081B0(..); if (c == p[0])`; `int cnt` declared before `o` |
| 0x30A4C0 | 0xA0 | 1 | global | first draft |
| 0x30A560 | 0xA0 | 1 | global | first draft |
| 0x30A600 | 0x1F0 | 1 | global | first draft |
| 0x30A7F0 | 0x30 | 1 | global | first draft |
| 0x30A820 | 0x70 | 1 | global | first draft |
| 0x30A890 | 0x40 | 1 | global | first draft |
| 0x30A8D0 | 0x80 | 1 | global | first draft |
| 0x30A950 | 0x40 | 1 | global | first draft |
| 0x30A990 | 0x120 | 8 | global | PARKED 98.6% |
| 0x30AAB0 | 0x10 | 1 | global | first draft |
| 0x30AAC0 | 0x10 | 1 | global | first draft |
| 0x30AAD0 | 0x30 | 1 | static | first draft |
| 0x30AB00 | 0x40 | 1 | static | first draft |
| 0x30AB40 | 0x50 | 1 | global | first draft |
| 0x30AB90 | 0x40 | 1 | global | first draft |
| 0x30ABD0 | 0x30 | 1 | global | first draft |
| 0x30AC00 | 0x80 | 1 | global | first draft |
| 0x30AC80 | 0x320 | 4 | global | pointer third argument of func_001CEB30; `QVec d;` declared before `QVec v;` |
| 0x30AFA0 | 0x110 | 8 | global | PARKED 97.0% |

## Parked

- **0x309C20** (type 7's f14 iterator) 99.0%, 1 bad, operand order: everything exact (the
  mode index as an enum, see idioms) except `bne v0(table), v1(cell)` - ours `bne v1, v0`.
  Every spelling with the table on the left loads the table byte first (11 bad).
- **0x30A990** (type 28's f14 iterator) 98.6%, 1 bad, operand order: `and v0, v0(mask),
  a0(byte)` - ours `and v0, a0, v0`; the mask-first spellings move the byte load (18 bad).
- **0x30AFA0** (type 29's f1C) 97.0%, 3 bad, block order: the `r != NULL` test is moved above
  the cell's if / else. The group A function func_00303550 has the same shape and matches with
  one `int n` reused for the cell (its comment: with ?: the test moves above it); that spelling
  gives the right length (66) but 11 bad here, not inspected (run cap) - the first lead.

Each parked file has the tried spellings and a re-run line
(`tools/dk.sh python3 tools/mwcc_try.py staging/tu_00300360.c --variants staging/nonmatching/tu_00300360/<func>.c --short`).

## New idioms (for the guide)

- *A list walked from a checked table pointer reloads the element in the body*: `int *r =
  T[k]; if (r == NULL) return ..; for (q = r; *q < 0x1E; q++) { .. *q .. }` - the loop test's
  `lw` and a second `lw` in the body, the walker in a1 (not the parameter's a0). Walking the
  checked pointer itself (`for (; *q < 0x1E; q++)`) reuses the test's load, and an index `q[j]`
  keeps the reload but swaps the registers (0x30A0A0, 0x309F50).
- *Pointer vs int parameter decides whether an address is kept across a call*: an argument
  `(int)&r->dir` (int parameter) is CSE'd over the next call into a saved register (one more
  s-register, frame +0x10); the same address as a pointer argument is recomputed after the call
  (`addiu a2, s1, 0x30`), like the `void *` argument next to it. A mismatch "one extra saved
  register holding a base + offset used by two calls" = the callee's parameter is a pointer
  (0x309590, 0x30AC80). `(int)(void *)&r->dir` also breaks the CSE but evaluates the argument
  in another order.
- *Time window on indexed rows*: `T *r = &D[i]; f32 t = r->t; f32 e = t + r->len; if (t <
  s->f4 && s->f4 <= e)` loads t, len, then s->f4 and puts the `add.s` in the delay slot of the
  first `bc1f`; the inline `r->t + r->len` loads s->f4 first. Index form (`sll i, 6` per row)
  keeps the table setup after the `n == 0` guard; pointer increments put it before (0x309420).
- *`G = &arr[0]; G->next = NULL;`* stores through the register just stored (`sw v1, G; sw
  zero, 4(v1)`); `arr[0].next = NULL` folds to a gp-relative store (0x30A330).
- *A call result compared with a byte the callee could change*: `u8 c = call(); if (c ==
  p[0])` loads p[0] after the call into a temporary; `call() == p[0]` loads it before the
  call into a saved register (0x30A3F0).
- *A sum used by two calls in a loop*: `u32 j = k + i;` gets its own s-register, computed in a
  branch delay slot; `k + i` written twice is recomputed per call (0x309B30).
- *Bit test with `srl` index and the signed `% 8` sequence*: `int k; u8 m = bits[(u32)k >> 3];
  return (m & (1 << (k % 8))) != 0;` (`k >> 3` or a u8 k gives `sra`, a u32 k loses the signed
  `%`); the u8 local keeps the byte load before the mask (0x30A990, parked on the `and` order).
- Confirmed: the enum rule (batch 90 / 97) for a 0 / 1 index with branches (`beqz; nop; b; li
  1; li 0`): `T309Side k = (D_004E2F70[0] & 0x100000) ? T309_P2 : T309_P1;` - every int / u8 /
  inline spelling folds to `sltu` (0x309C20). The register rule of batch 96: `int cnt = 0;`
  declared before `Obj70 *o` swaps their s-registers (0x30A3F0). Two QVec locals swapped on the
  stack: swap their declarations (0x30AC80).

## Unit boundary

tu_0030B0B0 (0x30B0B0-0x30BFF0, 14 functions) is **not** part of this file:
- it is menu / font code: 20 calls to func_00244890, the rest to func_00146630 /
  func_001471D0 / func_00146F10 / func_00120C98 / func_00118E30; its data are the pad block
  D_0043FA00 / D_0043FA4C / D_0043FA4E, D_0047C0A4 ... D_0047C0CF, D_004C9730 and D_004E2FAC;
- it has no data of its own in tu_00300360's ranges and touches none of them;
- no call either way between it and tu_00300360 (no tu_00300360 function calls into
  0x30B0B0-0x30BFF0, and it calls nothing of 0x300360-0x30B0B0), no static callee shared.
So the file ends at 0x30B0B0 as configured; no boundary flag.

## Promotion list (into `src/tu_00300360.c`, item 115)

No `config/` change: the unit row `tu_00300360,c,0x300360-0x30B0B0,,,` and the file map
already cover the range; the data stays extern.

1. **Functions**: replace the 42 `INCLUDE_ASM` lines func_00309350 ... func_0030AFA0 (src lines
   3187-3269) with the staging file's functions, in address order (the staging order), with
   their section comments and the helpers `t309_cell`, `t309_amb`, `t30a_rnd` in front of their
   first user. The three parked ones keep their `INCLUDE_ASM` lines in place of the placeholder
   comments: func_00309C20, func_0030A990, func_0030AFA0. No static is called by a parked
   function.
2. **Drop the copies** (already in src): types ActSlot, T302Rec, T302Grp, T302Hdr; macro
   OBJ_POS; inlines act_on, t302_rand, t302_stage; the static copy func_00300360 (its `//@` tag
   line too); the externs D_0036E760, D_0036DEB0; the ObjAction prototypes (func_002BA7D0,
   func_002BA7F0, func_002BAAA0, func_002BA840, func_002BA880, func_002BA910, func_002BAB70,
   func_002BB490), func_002084D0, func_002F5340 and `int func_00309990(Obj70 *o, int st);`
   (src has all of them; func_00309990 / func_00309B30 lose their "asm" comments).
3. **Changed prototype in src**: `void func_002F5020(u32 k, u8 mode);` becomes `void
   func_002F5020(u32 k, int mode);` (group A's two callers pass constants, no change there).
4. **New types**: T309Fx, T309Row, T309Obj, T30ASlot, T30BRec, T30BPar (no clash with src's
   names; src has T309Par, a different type).
5. **New data externs** (staging block after "0x309350-0x30B0B0"): D_0039C79C, D_005E8200[4],
   D_005E8180[4], D_005E8150[0x30], D_0039C798[2], D_0036DF80[8], D_0058E1A0[] (StgAmbient's),
   D_0039C788, D_0039C790[1], D_005E8110[8][8], D_0039C784, D_005E8010[8][32], D_0039C770,
   D_0039C774, D_0039C778, D_0039C780, D_005E7BD0[16], D_005E7FD0, D_0036DFA0[] (the .data draw
   table, also used by tu_00196E60 / tu_00204B00 - stays extern).
   Data ranges of this group: `.bss` 0x5E7BD0-0x5E8300 (D_005E7BD0 0x400, D_005E7FD0 0x40,
   D_005E8010 0x100, D_005E8110 0x40, D_005E8150 0x30, D_005E8180 0x80, D_005E8200 0x100; group
   A's D_005E8300 follows), `.sbss` 0x39C770-0x39C7A0 (holes at 0x39C77C and 0x39C78C, no
   users), `.data` D_0036DF80 (8 pointers to the `.rodata` int lists 0x3981C0 ... 0x3981F0).
   No `.rodata` emitted (all float constants are immediates).
6. **New prototypes**: func_00194CC0 (Stage.c), func_00220B60 / func_00220C90 / func_00220D10
   (StgAmbient.c), func_0024EC30, func_002504A0, func_002504C0 (asm), and the effect.c block
   `int func_001CEB30(int id, void *a, void *b, int c); int func_001CECA0(int id, void *a,
   void *b, int c); int func_001CE7B0(int p, QVec *pos, QVec *dir, int x);` with its comment.
   src does not include `effect.h`; keep it that way unless effect.h changes (item 8).
7. **Linkage**: static 0x309420, 0x309DB0, 0x30A0A0, 0x30A360, 0x30A390, 0x30A3D0, 0x30AAD0,
   0x30AB00; all others global (type-table slots, the draw-table entry func_003098F0,
   ObjAction's direct calls to func_00309B10 / func_0030A330 / func_0030AB40 / func_0030AAB0 /
   func_0030AAC0 / func_0030AB90, group A's calls to func_00309990 / func_00309B30). Every static
   is defined above its callers.
8. **Header candidates** (real-build agent, optional):
   - `effect.h`: the third parameter of func_001CEB30 / func_001CECA0 as `void *` (or `QVec *`);
     effect.c's definitions store it into `int fF8` fields (`n->fF8 = b`, also func_001CD5A0's
     `l->fF8 = b`) and need a cast; the other callers pass 0. Then this unit can include
     effect.h instead of its local block.
   - `types.h`: Obj70 `u8 pad60;` -> `u8 f60; /* 0x60 grid id for func_00194CC0 */`
     (used here as `o->pad60`).
   - `StgAmbient.h`: D_0058E1A0 and func_00220B60 / C90 / D10 (the slot on / off calls);
     tu_00151020 0x15AEF0 tests the same `k < 10 ? D_0058E1A0[k] : 0` byte.
   - `Stage.h`: func_00194CC0.

## What remains in the unit

After item 115: the three parked functions of group B, the front 0x3003E0-0x301FC0 (23
`INCLUDE_ASM` lines, src lines 535-624) and the parked 0x3037D0 / 0x306150
(`nonmatching/tu_00300360/`). Suggested next group: the untried front 0x3003E0-0x301FC0.

## For the next review

- The effect.h prototype (pointer third argument) is a real fix worth doing in the build: any
  future caller that passes an address there will show the same "extra saved register" miss.
- 0x30AFA0's lead (group A's single-variable spelling at 84.8%, not inspected) is cheap to try
  during the promotion with `tools/apply_variant.py` in the real unit.
- Run accounting: 0x309590 took 11 runs before the effect.h prototype was suspected; the
  "extra s-register for a base + offset used by two calls" idiom above would have found it in 3.

## Scratch scripts (scratch_b114/, not tracked)

- `applyvar.py VARIANTS NAME FUNC` (batch 110's): puts one version of a variants file into the
  staging file.
- `v/mk.py FUNC OUT.c NAME 'old=>new;;old=>new' [NAME ...]`: writes a variants file whose
  versions are the staging function with literal text substitutions (`@N` = newline); about 25
  lines of Python: read the staging file, cut the `//@ FUNC` definition up to the next `\n}\n`,
  apply each `str.replace(old, new, 1)` list (stop with "MISSING" if `old` is absent), write the
  `//@` line plus one `//== NAME` block per version.
