# Batch 326 - study: fast lane, 24 parked functions in 11 units (harness-only)

## Part A

**Summary.** The save-copy family of tu_001A1EB0, func_001A6FD0, func_001A72A0 and func_001A7580: all three **MATCH**
(2464 bytes; were 97.8 / 98.3 / 98.4%, open since batch 165). Three fix files, one small type edit outside the functions.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_001A6FD0 | 0x1A6FD0 | 0x2D0 | 12 (about 350 versions, two pragma sweeps, one of them not finished) | the byte arrays are arrays of a 1-byte struct (in the types, not by a cast), the source through an inline |
| func_001A72A0 | 0x1A72A0 | 0x2D0 | 1 | the same, the inline on the left side |
| func_001A7580 | 0x1A7580 | 0x400 | 1 | the same |

### The type edit (once, before the fix files go in)

`T1ABuf.a` and `T1AGs.f25AA` (nothing in the unit uses them but these three functions) become `T1AByte [0x801]`, with
`typedef struct { u8 v; } T1AByte;` above `T1ABuf`. In Git Bash, from the repo root:

```sh
sed -i -e 's|^/\* the save copy at 0x3080|/* a byte that is copied as a record (func_001A6FD0) */\ntypedef struct {\n    u8 v;\n} T1AByte; /* 0x1 */\n\n&|' -e 's|    u8 a\[0x801\];        |    T1AByte a[0x801];   |' -e 's|    u8 f25AA\[0x801\];            |    T1AByte f25AA[0x801];       |' src/tu_001A1EB0.c
```

Without it the fix files do not compile (T1AByte is undefined).
Check: that command on a copy of the live unit (`scratch_b326/uT.c`), then
`tools/check_fixes.py --unit-file scratch_b326/uT.c staging/fixes/tu_001A1EB0__func_001A{6FD0,72A0,7580}.c` ->
`MATCH 180/180`, `MATCH 180/180`, `MATCH 255/255`, `unit tu_001A1EB0: 56/56 MATCH`, data as before.
With --apply the tool needs the edit in `src/` first. All three stay global (nothing about their linkage was looked at).

### How it was found

- The last difference was the numbering in the unrolled loop's one-element remainder: the original numbers the destination's
  address before the byte. Batch 165 saw that a 1-byte struct copy does that, but its main loop then steps a second pointer.
- That second pointer came from the **cast**, not from the struct copy: `((T *)b)->a[i]` and `((S1 *)b->a)[i]` step the destination
  even with a plain `s8` element, `b->a[i]` with the member's own type does not.
- The other half: `GS->f25AA[i]` directly gives `addiu t, i, 0x25AA; addu; lbu 0(t)` in the remainder (93.4%); through an inline
  that returns `&GS->f25AA[i]` (or a local `sp = (S1 *)GS + i`) it is the original's `addu t, GS, i; lbu 0x25AA(t)`.
- On func_001A6FD0: member access `.v` on both sides (a scalar copy) 97.8%; the inline on the destination too 99.4%.

### Idioms

- `[regs]` in the remainder of an unrolled byte loop (`b[i] = a[i]`), the destination's address numbered before the byte ->
  the element is a 1-byte struct, copied as a struct, declared so in the block's own type (closes batch 165's open class).
- `[code]` an unrolled copy loop steps a second pointer for a side the original addresses as `base + i` -> look for a cast on
  that side (`((T *)b)->a[i]`, `((S *)b->a)[i]`): change the member's type in the struct instead.
- `[code]` `addiu t, i, OFF; addu t, BASE, t; lbu 0(t)` for the original's `addu t, BASE, i; lbu OFF(t)`, BASE a global seen
  through a cast macro -> an inline that returns the element's address, `*get(i)`.

### Leads for others

- Any parked copy or compare loop whose residual is an extra stepped pointer: test the member's real type before the cast
  (cheap: a copy of the unit with the type changed, `mwcc_try.py <copy> --variants`).

### For the next review

- Nothing to decide. `docs/guide/idioms.md` (batch 165's entry) calls this class open: it is solved.

## Part B

**Summary.** tu_001A1EB0: func_001A50E0 **MATCH** (static func_001A4990), func_001A3FA0 **MATCH** (the search in the loop body), func_001A36D0
**MATCH** (a shifted view of the game state). 1504 bytes in three functions; fix files for all, no `sed` edit needed. func_001A52A0 was matched by batch 311 before this part started.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_001A50E0 | 0x1A50E0 | 0x180 | 1 | func_001A4990 (its last callee) static: it never writes v0 |
| func_001A4990 | 0x1A4990 | 0x60 | 1 | already C; only `static` (fix file goes in with func_001A50E0's) |
| func_001A3FA0 | 0x1A3FA0 | 0x2B0 | 6 (about 850 versions) | the search's result a real local declared before row; row kept a real local by `q = (u8 *)row` |
| func_001A36D0 | 0x1A36D0 | 0x1B0 | 3 (about 350 versions) | the player through a view struct at base + p * 0x48; the gauge sum a u32 with two definitions |

Check: `tools/check_fixes.py staging/fixes/tu_001A1EB0__func_001A{36D0,3FA0,4990,50E0}.c` -> MATCH 105/105, 172/172, 22/22,
94/94, `unit tu_001A1EB0: 59/59 MATCH, data OK` against the live unit (Part A's three functions and func_001A52A0 in it). func_001A3FA0
brings its jump table (0x377C00) into C: inside the unit's .rodata range, `tools/rodata_range.py` says ok.

### Idioms (Part B)

- `[order]` / `[regs]` a tail of stores **before a call** whose luis avoid v0 (v1 / a0) while the argument is set last -> the
  callees behind the tail are `static` and never write v0, so v0 stays live to the void function's end. Closes the open
  entry "A tail of stores before a call whose luis take v0 / v1".
- `[regs]` a loop-invariant base (`la` hoisted) and a pointer local built from it in each other's registers; regwhatif wants the
  pointer numbered before the base -> the pointer must stay a real local: give it a second name through a **same-type cast**,
  `q = (u8 *)row;`, used later. `q = row;` without the cast is folded (95.3%), an int / other pointer type for row does it too.
- After that the search result has to be numbered before the pointer: an inline's result is numbered after every local of the
  caller -> write the inline out in the caller with a result local declared first (`r = i; goto done;`; the arms' `b; nop` stay).
- `[code]` a store through `addiu t, base, OFF; sw 0(t)` (the member's address formed in a branch's delay slot) or a pointer at
  the array's start, where the original has `lwu / sw OFF(a1)`, `lw OFF-4(a1)` with a1 = GLOBAL + p * size -> a view struct
  `{ u8 pad[OFF0]; Rec r; } *g = (View *)((u8 *)GLOBAL + p * size)`, every access `g->r.f`. The same with an integer base (`(s32)GLOBAL +`): no gain.
- `[order]` in `x->hp + b * rate` the original loads hp before the product -> `u32 n = x->hp; n += b * rate;` (two definitions pin
  the load; `n = x->hp` used once in a sum is folded back). u32 or `n = n + ...` match, an int with `+=` misses by one.

### Leads for others (Part B)

- Any void function whose temps avoid v0 around its last calls: look at those callees' asm; when they never write v0 and only
  their unit calls them, make them static.
- Parked `[regs]` files that say "the local is copy-propagated / folded": a second name through a same-type cast (`q = (T *)p;`).
- Parked files where a global array's member address is formed (`addiu` + `0(t)`): the shifted view struct.

### For the next review (Part B)

- Nothing to decide. D_004E2FD8 (u8) is now declared in three C files (also tu_00289F90.c, tu_00337D30.c): a header move for later.

## Part C

**Summary.** tu_001A1EB0: func_001A63F0, func_001A4250 and func_001A4AD0, all three **MATCH** (2224 bytes; were 71.5 / 68.4 / 62.6%). One fix
file each, no edit outside the functions. Check: `tools/check_fixes.py staging/fixes/tu_001A1EB0__func_001A4AD0.c` -> MATCH 214/214, `unit
tu_001A1EB0: 61/61 MATCH, data OK` against the live unit; the other two gave 205/205 and 132/132 the same way before their own commits.
func_001A4AD0 uses the type T1AGv that came with func_001A36D0's fix (already in `src/`).

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_001A63F0 | 0x1A63F0 | 0x340 | 9 (about 1700 versions) | two pointers to the character record, one by pointer arithmetic from the symbol, one as the member, taken late |
| func_001A4250 | 0x1A4250 | 0x210 | 4 (about 1100 versions) | the view struct at base + s * 4, one result variable with one return, the opening's statement order |
| func_001A4AD0 | 0x1A4AD0 | 0x360 | 6 (about 700 versions) | the player and the counted timer through two shifted views, the level an enum local in if / else |

### Idioms (Part C)

- `[code]` / `[regs]` the original keeps `BASE + i * size` in an s-register over a call for some accesses and builds the same address
  again after the call for others -> two pointer locals in two spellings: `(T *)&GLOBAL + i` before the call, `&GLOBAL.member[i]`
  as a statement of its own where the second address is formed. Both as members, or both as casts, are one value.
- `[order]` a wrong load order in the unrolled copy before it: move that second pointer's statement (and the constant store before it)
  behind the copy's tail (93.7% -> MATCH), the copy itself was right.
- `[code]` a copy of n words where word 0 is stored through the pointer passed to the clear call and words 1.. through the record's
  base -> `u32 *st = (u32 *)g + 1;` for the call and `((u32 *)g)[1 + k] = r->v[k];` over all n (a member array: every store from one base).
- `[regs]` `x = value | (old & 0x80)` with the value loaded first -> `u8 v = value; v |= old & 0x80; x = v;`.
- `[regs]` / `[order]` a `daddu v0, zero, zero` before the first loop of a function that ends without setting v0 on its last path -> one
  result variable `r = 0;` set there and a single `return r;` at the end, every other arm assigns r (early `return` statements put the 0 at the end).
- `[code]` a clamped table lookup with a materialised `slti v1, a0, N; bnez v1` before the default's load -> `c = t[i]; if (c >= N) { c = dflt; }`.
- `[code]` a loop over `REC[p].arr[k]` where the original keeps a separate k * 4 counter besides the stepped pointer (`addu t, k4, base; addiu; lw
  OFF(t)`) -> the player through a view struct at base + p * size, `v->arr[k]` for the reads, and for the counted element
  `&((View *)((u8 *)(k * 4) + (u32)v))->t`: the byte offset first in the sum, OFF inside the view struct. `(u32)v + k * 4` or `k * 4 + (u32)v` as
  integers swap the `addu`'s operands.
- `[code]` two padding nops after the arms of a 2 / 1 select inside a loop (`b; li; nop; li; nop`) that ours lacks -> an **enum** local set in
  if / else; an int local, `?:` or an inline that returns int is rebuilt as a select without the padding (94.4% -> 99.5%).
- `[regs]` `D = (D & ~a) | b` with the `or`'s operands swapped -> two statements, `D &= ~a; D |= b;`.
- `[regs]` `and r, bit, field` against ours `and r, field, bit` -> `if (bit & field)`.

### Leads for others (Part C)

- A parked function that indexes a global by `p` / `s` and reads several members: the shifted view struct (T1AGv here) gave most of the
  gain in three functions of this unit (func_001A36D0, func_001A4250, func_001A4AD0); func_001A1F20 (Part D) has the same accesses.
- Parked files whose header says "the original computes the address again after the call": two pointer locals in two spellings.

### For the next review (Part C)

- Nothing to decide.

## Part D

**Summary.** tu_001A1EB0: func_001A6730 and func_001A1F20, both **MATCH** (2432 bytes; were 7.6 / 30.3%). One fix file each. With them and the fix
files already waiting the unit has no asm function left (`check_fixes.py`: 64/64). func_001A1F20 needs a **data range** in `config/units.csv`.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_001A6730 | 0x1A6730 | 0x110 | 2 (about 170 versions) | no pointer local: every access spelled out from the global; the table bytes as in func_001A63F0 |
| func_001A1F20 | 0x1A1F20 | 0x870 | about 35 (about 6000 versions) | the loops as inlines, the entry through an accessor held in a local inside the loop, five initialised arrays |

Check: `tools/check_fixes.py staging/fixes/tu_001A1EB0__func_001A1F20.c` -> MATCH 540/540, `unit tu_001A1EB0: 64/64 MATCH, data OK; new data
items: .data +5` against the live unit; func_001A6730 -> MATCH 66/66, 62/62.
The first commit of func_001A6730's file lacked the `//== fix` line (NOT APPLIED); the next commit put it in.

### Edits outside func_001A1F20 (also in its header)

- `config/units.csv`, row tu_001A1EB0: data column `0x3635B0-0x363600` (the tables 0x3635B0 / C0 / D0 / E0 / F0, all this function's alone).
  D_00363600 (func_001A2C50) stays extern, so the range ends inside the file map's row (0x3635B0-0x363610). Not built here: promote it alone.
- Tidier, not needed: its two `#include` lines to the unit's head; the second, identical `T1A_RAND` / `t1a_rnd` above t1a_luck goes.

### Idioms (Part D)

- `[regs]` a loop's own pointer, counter and flag in the lowest registers (v0 / v1 / a3) while the constants and the address terms of a hoisted
  `&GLOBAL.e[p]` avoid them, ours the reverse -> that address is computed **inside** the loop (hoisted by the compiler), through an inline accessor
  kept in a pointer local of the loop body: `T *q = get(p); if (.. q->f68 ..)`. `get(p)->f68` without the local hoists `addiu t, base, 0x68` too.
- `[regs]` / `[code]` an s-register (a bigger frame) because a global's base is shared by two loops, the original forms it again -> one loop through
  the cast view (`GS->pl[i]`), the other as a direct member (`D_004DEAB0.f4480[i]`).
- `[order]` element copies of tables from `.data` with `lwc1 / swc1`, also for an int table -> initialised local arrays, `int a[4] = {..}`; explicit
  copies from externs schedule otherwise. Declared in the order of their data; the frame gets them in reverse.
- `[code]` a table's base formed again and added to the **kept** `id * 8` -> one access through the struct view (`TBL->kind[id][5]`), the other
  through the symbol (`D_00378680[0x1B9C + id * 8]`): the product is shared, the address is not.
- `[code]` `addiu t, id, 0xC1; addu t, t, ch; lbu 4(t)` -> the block at the character's f04 and an enum index (study 330 Part B's form); with the
  block's own pointer in hand (`addiu v0, ch, 4; addu; lbu 0`) the byte offset is added first: `*(u8 *)((u32)(id + 0xC1) + (u32)ch)`.
- `[regs]` a loop's counter and flag swapped with the stepped pointers in a block late in the function -> reuse two function-level variables that
  were used before (a later web is coloured first); which of the two is the counter decides their order.
- `[regs]` three registers rotated in a small loop (two loaded bytes, a stored constant) -> the stores first, then the two loads as locals.
- `[regs]` `cvt.s.w f3, f0; ..; mul.s f3, f3, f0` -> `base = (f32)a[i]; base *= b[j];`; `pr` declared before `base` for the f3 / f4 order.
- `sltiu; beqz; li 1` then `sltu v1, zero, t0` -> the flag normalised once more: `big = big != 0;`.
- `[referent]` `lbu 0x14E(v0)` ours folds into `%lo(D + 0x14E)` for one use -> `((Chara *)((u8 *)D_00484350 + s * 0x630))->f14E`.

### Leads for others (Part D)

- Parked large functions with a plain register cascade from the first block: write the first loop as an inline and move the hoisted address into it
  (30% -> 80% here came from the first two loops alone).
- Parked files that copy a `.data` table element by element from externs: initialised arrays (needs the unit's data column).

### For the next review (Part D)

- func_001A1F20's data range is untested in the real build (see above).


## Part E

**Summary.** tu_0030BFF0: func_0031D9C0 and func_00315430, both **MATCH** (2384 bytes; were 84.7 / 80.9%). One fix file each. With them the unit
has no asm function left (111/111). func_00315430 needs one `sed` line and a **wider data range**; func_0031D9C0 needs nothing.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_0031D9C0 | 0x31D9C0 | 0x290 | 1 (720 versions) | the icon's fields in locals, in two pairs: v / u before the RGBAQ word, h / w before the second UV word |
| func_00315430 | 0x315430 | 0x6C0 | 4 (about 55 versions) | the colours D_0039C298 / D_0039C29C defined in the file right behind it; the first two entry checks one `||`; the count byte as `*(c + (u32)side)`; the message index in a local |

Check: `tools/check_fixes.py --unit-file scratch_b326E/uT.c staging/fixes/tu_0030BFF0__func_0031{5430,D9C0}.c` (uT.c = the live unit with the `sed`
line of the header) -> MATCH 429/429, 163/163, `unit tu_0030BFF0: 111/111 MATCH, data OK; new data items: .sdata +2`.

### Edits outside func_00315430 (also in its header; all three in one step, promote it alone)

- `src/tu_0030BFF0.c`: `extern u8 D_0039C298[4];` -> `extern u8 D_0039C298[];` (the `sed` line in the fix file).
- `config/units.csv`, row tu_0030BFF0: the .sdata column `0x39C290-0x39C298` -> `0x39C290-0x39C2A0` (the file map's rows already say so). Not built here.
- The two definitions stand behind the function in the fix file. Both stay global (tu_002C2160, tu_002ED2E0, SceneMugenSel read them through `[]`).

### Idioms (Part E)

- `[order]` a sprite's packet words where the original loads two texel fields around the RGBAQ store and the other two behind the UV store -> the
  fields in locals set in pairs right before the word that first needs each (`v = t[i].v; u = t[i].u; p[4] = ..; p[5] = ..; h = ..; w = ..; p[7] = ..`).
  All four locals together, or only one pair, stay below a match.
- `[referent]` / `[code]` one small `.sdata` object reached with `lui / addiu` in an early function of a file and gp-relative in its later ones -> the
  file declares it `extern T D[];` at the top and **defines** it (`T D[4] = {..};`) between those functions. A later sized `extern` does not do it.
- `[flow]` an entry check that ends `bgtz next; nop; b end; ld ra` where ours has one `blez end` -> two checks are one condition,
  `if ((A && B <= 0) || (C && D <= 0)) return;`.
- `[code]` / `[regs]` `addu t, p, i; lbu 0(t)` with p = record + OFF kept, ours `addu; lbu OFF(t)` -> `p = rec->arr;` and the read as `*(p + (u32)i)`; a
  later plain `p[i]` stays as it is. It also gave the right register to two values that had looked like a colouring question.

### Leads for others (Part E)

- Parked files whose header says "reached with lui / addiu here, gp-relative elsewhere in the unit": the definition behind the function.
- Parked sprite functions with the fields of a texel table read in place: the pairs of locals.

### For the next review (Part E)

- func_00315430's data range is untested in the real build (see above).


## Part F

**Summary.** tu_00151020: func_00156AF0 and func_0015EB70, both **MATCH** (1696 bytes; were 99.6 / 97.8%). One fix file each, no edit outside
the functions. With them the unit has no asm function left (72/72).

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_00156AF0 | 0x156AF0 | 0x3C0 | 2 (3 versions) | the clone's address through the unit's own inline `side_ch(o->f14E, i)` instead of a `base` local; `bq = b->f14;` as a plain statement before its test (no double definition needed) |
| func_0015EB70 | 0x15EB70 | 0x2E0 | 2 (22 versions) | `int k = p->f17E;` before the test of f17F; the first call's side in a `u8` local (the header's func_002EB0E0 takes a u32 now) |

Check: `tools/check_fixes.py staging/fixes/tu_00151020__func_00156AF0.c staging/fixes/tu_00151020__func_0015EB70.c` -> MATCH 240/240, 184/184,
`unit tu_00151020: 72/72 MATCH`.

### Idioms (Part F)

- `[order]` a loop's hoisted base (`addiu a1, v0, 0x89`) one slot early, before the symbol's `%lo` -> not a local of the function: the sum written
  into the parameter of an inline that returns the element (`s = s * 3 + 0x89; return &TAB[i + s];`), called in the loop body (batch 293's form).
- `[code]` a `nop` after `blez x` where the original loads the next tested byte -> that byte in an **int** local before the test; a u8 local adds an
  `andi` at a later u32 argument.

### Leads for others (Part F)

- A standalone parked file is scored against its own old head, not against the unit: inlines and prototypes the unit got later are missing in it.
  func_00156AF0 closed on that alone. Run the parked body in a copy of the live unit first (`--variants`) and look for an inline there that already does the job.
- func_0021F9B0, func_002B9B40 and other 98-99.9% files with a hoisted loop base one slot off: the inline with the base in its own parameter (unchecked).

### For the next review (Part F)

- Nothing to decide.

## Part G

**Summary.** tu_0023BAE0: func_0023C070 (the message window's opening) **MATCH** (2032 bytes; was 89.4%). One fix file, no edit outside the
function. With it the unit has no asm function left (10/10).

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_0023C070 | 0x23C070 | 0x7F0 | 14 (about 9000 versions) | one `id` variable for the voice of all three kinds; the record pointer set after the side's store; kind 3's stores in pairs, the higher member first |

Check: `tools/check_fixes.py staging/fixes/tu_0023BAE0__func_0023C070.c` -> MATCH 508/508, `unit tu_0023BAE0: 10/10 MATCH, data OK`.

### Idioms (Part G)

- `[regs]` a rotation of the s-registers (block pointer, parameter, a case's local) that no declaration order moves, regwhatif: "number the local
  after <inline locals> and before <the hoisted base>" -> the local is **reused**: give it an earlier web in a case that stands before it in the
  text (`if (play) { id = m->f110; f(id); }` in case 0, then `id = m->f110;` in case 2). The assignment inside the `if` matters: before the `if`,
  or only in a case that stands after it, it did not match.
- `[order]` / `[regs]` a record's address computed in other registers next to a store of a value read before it -> the pointer declared first and
  assigned **after** that store (`D[0] = side; u = &tab[m->k];`), not initialised at its declaration.
- `[order]` a run of member copies whose loads come out as 12E, 12C / 13C, 138 / 130, 128 -> the source goes in pairs, the higher member first in each
  pair. Sweep the orders as blocks of pairs (6 blocks, each pair both ways: 5760 versions, about a minute) instead of single statements; the
  best miss then shows which two pairs to exchange.

### Leads for others (Part G)

- Before a sweep of declaration places for an s-register rotation: `tools/regwhatif.py ... --passes N=M` with the local moved behind each group
  of values. The place that gives the original's registers says if the local is a declared one (early) or a later web of a reused variable (late).
- Parked switch functions with a value read again in several cases (a voice, an id): one variable for all cases.

### For the next review (Part G)

- Nothing to decide.

## Part H

**Summary.** tu_00103060: func_001038F0 (the pads' frame update) and StgAmbient: func_0021F9B0 (the ambience's start of a battle), both
**MATCH** (2352 bytes; were 87.8 / 99.6%). One fix file each; no edit outside the functions but three small inlines the first brings along.
With them neither unit has an asm function left.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_001038F0 | 0x1038F0 | 0x4E0 | 3 (20 versions) | the roles of the two pointers exchanged: the walking pointer reads the flags, `D_0043FA00[k]` does the rest; `k / 4`, `k % 4` in each call; `q++, k++` |
| func_0021F9B0 | 0x21F9B0 | 0x450 | 5 (about 50 versions) | the small-data words cleared after the vectors and after D_0039C0DC / D_0039C0E0, D_0039C634 last |

Check: `tools/check_fixes.py staging/fixes/StgAmbient__func_0021F9B0.c staging/fixes/tu_00103060__func_001038F0.c` -> MATCH 273/273, 312/312,
`unit StgAmbient: 23/23 MATCH`, `unit tu_00103060: 20/20 MATCH`, data OK.

### Idioms (Part H)

- `[regs]` two s-registers for the same array in one loop (a walking pointer and the compiler's own `&D[k]`), swapped; regwhatif: "the graph
  differs, rN is one value in ours but two in the original" -> look which register gets the `lui; addiu` and which is its `daddu` copy: the first
  is the declared pointer, the copy is the indexed form. Write each access in the form its register asks for (also inside the inlines: by
  pointer instead of by index).
- `[order]` a constant's `sw` and `mtc1` swapped (or another tie of two instructions after one `lui`) at the end of a long run of stores where
  gp-relative `sw zero` stand between `lui; sw` pairs -> do not copy that interleave into the source: the scheduler after the register allocation
  pulls the gp stores up into the pairs by itself. Write the gp stores as one group after the constants; only the first scheduler sees the
  difference. All four of the last gp stores of the group had to be behind the constants (three were not enough).

### Method (Part H)

- When no form moves a one-slot miss, take parts of the function **out** (the store group, the `if`, one call at a time) and watch the two instructions,
  not the score: the group whose removal or move swaps them is the one that is misplaced. It took two compiles after the sweeps of
  five batches (the 300-version order sweeps move single statements and did not reach a move of four).

### Leads for others (Part H)

- Other parked `[order]` misses in a block with gp-relative stores between `lui; sw` pairs: the gp stores as one group at the end (unchecked).

### For the next review (Part H)

- The note "one form, then park" for the one-slot class (guide, study 292) is too strict: func_0021F9B0 was one of its four functions.

## Part I

**Summary.** tu_0021DBE0: func_0021DBE0 (a stage's pairs placed on free sub-cells) and tu_00327170: func_00329370 (the end of the sugoroku
board's loading scene); ObjAction: func_002B9B40 (a callback on the objects between two blocks). All three **MATCH** (2460 bytes; were 97.6 / 96.9 /
98.8%). One fix file each, no edit outside the functions but the inlines the first two bring along. With them none of the three units has an asm
function left.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_0021DBE0 | 0x21DBE0 | 0x3EC | 1 (39 versions) | the sub-cell's bit test through an inline with **u32** column / row parameters |
| func_00329370 | 0x329370 | 0x310 | 4 (127 versions) | the third table access through an inline whose small-board arm sets its pointer in two steps |
| func_002B9B40 | 0x2B9B40 | 0x2A0 | 3 (142 versions) | the spilled parameter through a copy `g` set twice: `g = a0;` before the loops and again in the innermost body |

Check: `tools/check_fixes.py staging/fixes/tu_00327170__func_00329370.c staging/fixes/tu_0021DBE0__func_0021DBE0.c` -> MATCH 194/194, 251/251,
`unit tu_0021DBE0: 7/7 MATCH`, `unit tu_00327170: 17/17 MATCH`, data OK; `... staging/fixes/ObjAction__func_002B9B40.c` -> MATCH 165/165,
`unit ObjAction: 46/46 MATCH, data OK`.

### Idioms (Part I)

- `[code]` `dsll32; dsra32 16` (or an `andi`) of a value read earlier and kept over a join, ours uses the register as it is -> the earlier reads go
  through an inline whose parameter has **another type** (u32 or long for an s16): the shared value is then the converted one and the later plain
  use converts it back. A cast at the late use that changes the type twice (`(s16)(u32)*p`) gives the same code; `(s16)*p` does nothing.
- `[flow]` one select in a loop whose join has its padding `nop` in the original and none in ours (a rebuilt select), the others right -> **two
  assignments in one arm** (`e = T + i * 14; e += 0x460;`), or an enum-typed temporary. A dead second variable, `if (0)`, goto, other pointer
  types or a ternary do nothing. Only that one select: with two steps in all of them two instructions are too many.
- `[order]` a spilled parameter's home at +0xC of its 16-byte area, the original at +0 (func_00257A50's class), where a copy set in both arms of an early
  if / else makes it worse (the arms store it themselves) -> the copy set once before the loops and **once more inside the loop body**, after its use:
  `g = a0; ... for (n = f(g, x, y); n; ...) { g = a0; ... }`. The second statement costs nothing, but the merged value has two definitions. The
  second place has to be at the start of the innermost body or beside the store in it; the other pairs did not match (111 versions, one run of 2 s).

### Method (Part I)

- A no-op statement (a copy, `g = a0`) whose place is unknown: number the places in the function and try the pairs in one run (here 13 places, the pairs
  with at least one outside the arms and the body), not a few by hand; batches 103 and 309 had tried single places and arm pairs.

### Leads for others (Part I)

- func_00210E40 (tu_00210B60; `dsll32 / dsra32` of a value kept over a join), if still open: the first idiom, the earlier reads through an inline with a
  parameter of another type (unchecked).
- func_00168AD0 (tu_00167600; a padding nop after a branch): a select arm in two steps near that branch (unchecked).

### For the next review (Part I)

- The second `g = a0;` of func_002B9B40 and the two-step arm of func_00329370 are forms that match, not necessarily what the original source said.

## Part J

**Summary.** tu_002DC670: func_002DD150 (a character's stun and timer counted down) and tu_00289F90: func_0028ADB0 (the board game's
end test). Both **MATCH** (704 bytes; were 94.5 / 93.8%), each in its first run. One fix file each, no edit outside the functions but the two
inlines of func_002DD150. With them neither unit has an asm function left. This was the last part of item 326.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_002DD150 | 0x2DD150 | 0x200 | 1 (80 versions) | `s16 clamp(s16, s16)` around `s16 low(int, int)`, x an s16 local |
| func_0028ADB0 | 0x28ADB0 | 0xC0 | 1 (28 versions) | the second loop through a pointer of the block's type at `BASE + k * 0x30`, members through `pl[0]` |

Check: `tools/check_fixes.py staging/fixes/tu_002DC670__func_002DD150.c staging/fixes/tu_00289F90__func_0028ADB0.c` -> MATCH 128/128, 48/48,
`unit tu_00289F90: 16/16 MATCH, data OK`, `unit tu_002DC670: 8/8 MATCH, data OK`.

### Idioms (Part J)

Both are forms the guide already has (`docs/guide/idioms.md` 8047-8051 and 8153-8156), found through the index. What this part adds:

- 8047 (an s16 clamp whose value is kept raw and sign-extended): of 80 versions 12 match - the minimum's **second** parameter's and first
  parameter's types may be int / int, s16 / int or int / s16, but not s16 / s16; its body must be the ternary (`if (a < b) return a; return b;` adds
  extensions); the clamp around it must exist as an inline of its own (written out in the caller: 93.0%), its parameter types do not matter; the
  value passed in must be an s16 local (int: 93.8%).
- 8153 (a loop's record address with the whole member offset in the load): it also stops the base from being shared with an earlier loop over
  the same array. One loop in the view form is enough, either one. The two loops must use the same counter variable (a counter each: 81.2%), and the
  record size must be an int: `k * sizeof(T)` is unsigned and gives 69.2%.

### For the next review (Part J)

- Both functions were parked (batches 228, 254, 255, 259) before the two idioms were in the guide. Parked files older than about batch 300 are worth one run
  of the idioms the index names for their symptom before any sweep.
