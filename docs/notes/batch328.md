# Batch 328 - study: fast lane, 29 parked functions in 13 units (harness-only)

## Part A

**Summary.** tu_00236970: func_00236970 (0x110) and func_002384D0 (0x2B0) **MATCH** (fix files in `staging/fixes/`);
func_002391A0 (0x2C0) still 97.1%, see below.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_00236970 | 0x236970 | 0x110 | 4 | the list parameter `TuNode *const head`, copied into a local before the test |
| func_002384D0 | 0x2384D0 | 0x2B0 | 1 (27 versions) | fld_cell with its bytes as `(u8)(int)c[0]` in the tests and in the index |

Check: `tools/check_fixes.py staging/fixes/tu_00236970__func_00236970.c staging/fixes/tu_00236970__func_002384D0.c` -> both MATCH.

Parked: func_002391A0, best 97.1% (5 rows, `[regs]`), unchanged after about 900 versions (sweeps included). The old r->cur and its cell are in v0 and
st.e / st.cell in v1 in the original, the other way round in ours. The form with the original's operand order (`cc != st.cell`) is a pure swap;
`tools/regwhatif.py`: the old cell's value must be numbered after st.cell's. The PCode (`--keep`) shows that both are load temps numbered in the
order the statements emit them, and that copies into named locals are propagated away. What was tried and the lead are in the header of
`staging/improved/tu_00236970__func_002391A0.c` (the same C as the parked file, only the header is new).

### Idioms

- `[order]` at the entry: the original tests the parameter register (`bnez a0`) with the copy `daddu s0, a0` in the
  delay slot, ours copies first and tests s0 -> a `const` parameter (`T *const p`) copied into a local before the test:
  MWCC does not propagate copies of a const value. `#pragma opt_propagation off` with the same copy matches too, so where a
  matched function needs that pragma, a const local or parameter is worth a try (func_00236970).
- `[flow]` / `[code]` one `andi rX, rX, 0xFF` missing where a byte loaded in an earlier block (a loop test) is used again
  -> the later read as `(u8)(int)c[0]`; plain `(u8)c[0]`, `& 0xFF`, a u8 local or a u8 inline parameter do not give it
  (func_002384D0).

### Leads for others

- tu_00190780 **func_001909B0 MATCHES** (was 90.5%) when its `fld_cell` is the inline `fld_cell_u8` of
  `staging/fixes/tu_00236970__func_002384D0.c`; func_00190B60 goes from 82.9% to 92.1% (`[regs]`, 6 rows left).
  The cast cannot go into Field.h itself: Field.c's func_0018F0F0 and func_00190220 stop matching, all other users stay.
- Field.c has two functions that need the plain fld_cell and tu_00236970 one that needs the cast; a parked function with a
  loop over cells and one missing `andi` should get the `fld_cell_u8` form first.

### For the next review

- func_002391A0 is the only open function of Part A; a fresh idea is needed, not more spellings of the step.
- `const` on a parameter or local is not in the pragma sweep: a sweep that puts `const` on each pointer parameter / local
  in turn (as `tools/const_tables.py` does for tables) could be worth running over the parked files of class order and regs.

## Part B

**Summary.** tu_00236970: func_002374F0 (0x5A0, was 96.9%) and func_00238A50 (0x430, was 91.4%) **MATCH** (fix files). Nothing
of the part is left.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_002374F0 | 0x2374F0 | 0x5A0 | 18 (about 1600 versions) | `while (ok)` with the mask table read in the body; the parameter dir copied through its address, `start = *(u32 *)&dir;` |
| func_00238A50 | 0x238A50 | 0x430 | 6 (about 1100 versions) | the first push copied as a byte; `head = 0;` apart from `k = tail = 0;`; nd declared at its use in the inner loop |

Check: `tools/check_fixes.py staging/fixes/tu_00236970__func_002374F0.c` -> MATCH; the same with
`tu_00236970__func_00238A50.c` -> MATCH.

### Idioms (Part B)

- `[regs]` / `[order]` a parameter kept across a call and a value loaded after it in swapped s-registers (regwhatif: "number the
  parameter after the load") -> copy the parameter through its address, `v = *(u32 *)&param;`, after the load. MWCC folds the
  address away (no stack home) but does not substitute the parameter back in; `v = param` (also const, u32, enum) is
  propagated away. u32, enum, pointer, a one-int struct and `((int *)&param)[0]` all work; plain `*&param` is folded to the copy
  (func_002374F0).
- A loop's hoisted values numbered in the wrong order (a table address, a mask, a widened u16) -> the loop as `while (ok)` with the
  constant table read in the body instead of a local before `if (ok) { while (1) ..`; `#pragma opt_optimizecontrolflow off`
  helping is the sign (func_002374F0).
- `[order]` a loop's pointer `&q[head]` set up before the loop's guard, the original after it (head is a known 0): the address is
  shared with an earlier access to `&q[0]` (here the first push `q[tail++] = s0`, tail known 0) -> write that access in another
  form, `*(u8 *)&q[tail++] = *(u8 *)&s0;` for a one-byte struct (func_00238A50).
- `[regs]` a loop preheader with the hoisted values in other registers -> declare a value computed once per outer pass (`u8 nd = d + 1;`)
  in the inner block that uses it, so MWCC hoists it, instead of a local set before the loop; with the pointers `ne`, `cb` set
  before the loop in that order (func_00238A50).

### Leads for others (Part B)

- func_00238780 (Part C of this item) calls func_00238A50 with `(TuBlk (*)[8], u8 (*)[8])` for blk / out; its parked head declares
  them `u8 *`, which clashes with the fix file.
- A v0 / v1 or s-register swap where named locals are "propagated away" (the parked headers' words): the copy through the address,
  `v = *(u32 *)&x;`, is a form those files have not tried. It does not help func_002391A0 (about 750 versions, header of its
  improved file).

## Part C

**Summary.** tu_00236970: func_00238780 (0x2D0, was 70.1%) **MATCH** (fix file). The unit then has only func_002391A0 open.
tu_00300360: func_0030A990 (0x120, was 98.6%) and func_003037D0 (0x520, was 98.2%) **MATCH** (fix files). Nothing of the part is left.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_00238780 | 0x238780 | 0x2D0 | 6 (about 130 versions) | the real table types (`u8 buf[8][16][8]`, `TuBlk [][16][8]`, a bit-field store) instead of byte arithmetic; the count of the last inner loop read as `((FldInfo **)c)[0]->f1D` |
| func_0030A990 | 0x30A990 | 0x120 | 1 (48 versions) | the mask first in the `&`, the byte read before it through `u8 *const q` |
| func_003037D0 | 0x3037D0 | 0x520 | 2 (108 versions) | the random pick and the player record as two nested inlines, `&t303_chr(t303_pick(lst, cnt))->f40` |

Check: `tools/check_fixes.py staging/fixes/tu_00236970__func_00238780.c staging/fixes/tu_00236970__func_00238A50.c` -> both MATCH, unit 36/36; the same with
`staging/fixes/tu_00300360__func_003037D0.c staging/fixes/tu_00300360__func_0030A990.c` -> both MATCH, unit 199/199.

### Idioms (Part C)

- `[code]` a nibble pass `(d & ~0xF0) | ((v & 0xF) << 4)` written by hand over byte offsets `k * 8 + j` -> the element's
  bit-field struct and a real 3-D array, with one row pointer per table (`s = buf[m][k]; b = blk[..][k]; b[j].w = s[j] - mn[j];`);
  the declaration order of the two row pointers decides their registers (func_00238780).
- A count that the original loads again in a later loop where ours keeps the first load -> read that one through another
  type, `((FldInfo **)c)[0]->f1D`; only the place that is reloaded, not all of them (func_00238780).
- `[order]` one `and` with its operands swapped where the byte is loaded before the mask is built -> the mask first in the
  source and the byte read through a `const` pointer local, `u8 *const q = &bits[k]; m = *q; (1 << s) & m`: a plain (or const)
  u8 local is propagated into the `&` and the load moves behind the mask (func_0030A990).
- `[code]` one `addiu rX, rX, frame offset` more: a local array's element read as `addu; addiu; lw 0(rX)` where the original
  folds the offset, `addu; lw 0xD0(rX)`, and the element indexes a table inside an asm-inline operand -> two nested
  inlines, one that returns the element (`pick(lst, n)`) and one that takes it as a value (`chr(int i)`, returns the
  record). One of the two alone, const locals and casts do not fold it (func_003037D0).

### Leads for others (Part C)

- A parked file that says "the load moves behind ..." or "is propagated": the value read through `T *const q = &x;` first.
- A random or searched index used once inside a vu0 operand: the nested-inline form of func_003037D0.
- func_003037D0 is a static candidate (its only caller, func_003031A0, is C in the unit); not tried.

## Part D

**Summary.** SceneTitle: the LZ unpackers func_002A8F10 and func_002A9000 (0xF0 each, were 56.7%) **MATCH**, and with them their
siblings of Part E func_002A90F0, func_002A91E0 (0xF0) and func_002A9360 (0x40, was 33.3%): five fix files, the unit is all C with
them. **Part E has only func_00211A80 left.** tu_00300360: func_00306150 (0x120, was 94.3%) and func_00301530 (0x230, was 92.0%)
**MATCH** (fix files). Nothing of Part D is left.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_002A8F10 | 0x2A8F10 | 0xF0 | 9 (about 1000 versions) | declaration order: p and the copy length (its own variable) before start and lit; first statements code, lit, f, m, n, start |
| func_002A9000 / 90F0 / 91E0 | 0x2A9000.. | 0xF0 | 1 | the same macro `ST_UNLZ(name, B)` with B = 11 / 12 / 13 |
| func_002A9360 | 0x2A9360 | 0x40 | 6 (about 130 versions) | the unpackers static C above it; StLz.size as u32, the type of func_00102D80's parameter |
| func_00306150 | 0x306150 | 0x120 | 5 (about 300 versions) | the count its own local, declared first; `p = D_005EBD30` before the two zero stores, the division after them |
| func_00301530 | 0x301530 | 0x230 | 10 (about 900 versions) | `push = d - dep` as its own local instead of `d -= dep`; vn, e declared before dep, d, push |

Check: `tools/check_fixes.py staging/fixes/tu_00300360__func_00301530.c staging/fixes/tu_00300360__func_00306150.c` -> both MATCH, unit
clean. `tools/check_fixes.py --unit-file <src/SceneTitle.c with the sed line of the 9360 file> staging/fixes/SceneTitle__func_002A*.c`
-> five MATCH, unit 71/71, data OK; the four unpackers alone against the live unit: MATCH, 70/70.

### Idioms (Part D)

- `[regs]` a loop with more values than registers: `regwhatif.py --passes` shows values that live through the whole loop "stuck"
  (25 neighbours or more, coloured first) where the original has them in the LAST registers (t6, t7) -> values are scanned in
  declaration order, and each one pushed takes a neighbour from all later ones: declare the short-lived locals (a pointer, a
  counter as its own variable instead of a reused one) BEFORE the two that must come unstuck, the ones that stay stuck first of
  all; and set the two as late as possible, since the values of the set-up block count as neighbours too (func_002A8F10).
- `[order]` `daddu s0, a0; lw a1, 4(s0); jal; addiu a0, 0x10`, ours loads through a0 before the copy -> the argument's type is not
  the parameter's (int field, u32 parameter): the conversion makes MWCC evaluate it first. Give the field the parameter's type; a
  cast `(u32)p->f` does not help, `*(u32 *)&p->f` does (func_002A9360).
- `[regs]` f20-f23 (or s-registers) in an order no declaration gives (`regwhatif.py`: "number the asm result first") -> count the
  neighbours: a float value live across calls is "stuck" and coloured first at 32 (20 of them are f0-f19). One variable modified
  in place (`d -= dep`) as a new local (`push = d - dep`) is one neighbour more for all that live across it and frees the
  number of d (func_00301530).
- `[code]` / `[flow]` a `mulhi` division before / after the zero stores at the entry: one `//%%perm` over the stores, the count and the
  output pointer; the parameter divided in place (`size /= 96`) always costs a copy (func_00306150).

### Leads for others (Part D)

- The two colouring limits, 25 neighbours in the integer class and 32 in the float class, with the per-value neighbour list: a copy of
  `tools/regwhatif.py` whose `print_passes` also prints, for each i of `m._act`, `m.number[i]`, `m._deg0[i]` and `m._nbw[i]` (six lines). It
  solved func_002A8F10 and func_00301530, both "whatever the declaration order" before. Worth it for parked files at 85-99%, class regs.
- An asm-inline result (`vu0InnerProduct`) always has a number above every declared local: what must be coloured before it is a stuck
  value, never a renumbered one.
- func_002391A0 (Part A's leftover) has not been read with the neighbour lists.

### For the next review

- `regwhatif.py --passes` should print the neighbour lists itself (an option; real-build lane).
- `staging/fixes/SceneTitle__func_002A9360.c` needs its `sed` line and the four unpackers in the same step.

## Part E (rest)

**Summary.** tu_00210B60: func_00211A80 (0x180, was 84.4%) **MATCH** (fix file; one run, 144 versions). The other three functions of the
part were done in Part D's session.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_00211A80 | 0x211A80 | 0x180 | 1 (144 versions) | the Chara pointer in two locals, `Chara *p = &D_00484350[ch]; Chara *c = p;`: the first call of each branch takes p, the second c |

Check: `tools/check_fixes.py staging/fixes/tu_00210B60__func_00211A80.c` -> MATCH, unit 10/10, data OK.

### Idioms (Part E)

- `[code]` one `daddu a0, s0` too many before the first call of each branch, where the original builds the pointer in a0 and copies
  it to the s-register in a delay slot -> a second local `T *c = p;` and the first call written with p, the later ones with c. The
  copy is not propagated away because p is still used after it (func_00211A80).

## Part F

**Summary.** tu_00210B60: func_00210B60 (0x170, was 21.5%) and func_00210E40 (0x250, was 10.2%) **MATCH** (fix files); with
func_00211A80 of Part E the unit is all C. tu_0020A1F0: func_0020F690 (0x230, was 97.1% with a pragma) and func_00210120 (0x100, was
85.9%) **MATCH** (fix files, no pragma). Nothing of the part is left.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_00210B60 | 0x210B60 | 0x170 | 7 (about 900 versions) | a pointer local per packet part, `q = p + 8;` and `r = q + 4;`, the second set only after the vertex half's own stores; `> 2`; the values read before the stores in locals |
| func_00210E40 | 0x210E40 | 0x250 | 10 (about 2200 versions) | the halves' addresses from an inline that changes its own parameter; func_00210CD0 static; the GS words as arrays; the copies in the order 1C0, 200, 240, 2C0, 280, 300, 340 and the two counters after them |
| func_0020F690 | 0x20F690 | 0x230 | 1 (480 versions) | the position's address read back through its local, `pos = *(QVec **)&pp;`; the first player's record from an inline that steps its own local; side first, the two distances last |
| func_00210120 | 0x210120 | 0x100 | 2 (about 600 versions) | func_0020F9B0's argument is the leader's record, not e; the heading's address from an inline that changes its own parameter |

Check: `tools/check_fixes.py --unit-file <src/tu_00210B60.c with the sed line of the 210E40 file> staging/fixes/tu_00210B60__func_00*.c`
-> three MATCH, unit 12/12, data OK. `tools/check_fixes.py staging/fixes/tu_0020A1F0__func_*.c` -> two MATCH, unit 66/66, data OK.

### Idioms (Part F)

- `[code]` / `[regs]` a packet writer whose pointer steps are a chain `addiu v0, a0, 0x20; addiu v1, v0, 0x10; .. addiu a0, v1, 0x10`
  with all stores still off a0: `p += n` folds the chain into one step, writer inlines number the steps too early -> one pointer
  local per part (`q = p + 8; .. r = q + 4; .. f(r + 4)`). Where `r = q + 4;` stands decides its number and the
  schedule of the whole block: it belongs directly before the part it points to (func_00210B60).
- `[order]` / `[code]` a loop preheader sets the counter, the byte offset, address A, a constant, address B (A and B are used again
  after the loop); ours sets A and B first, or walks pointers (`+= 0x30`) instead of `base + offset` -> the front end hoists or strength-
  reduces the addresses. Make them in the loop body by an inline that changes its own parameter
  (`half(void *t, int o) { t = (u8 *)t + o; return t; }`) into locals declared outside: only the back end hoists them then,
  in body order, and plain `a->v[j]` gives `base + offset` (func_00210E40).
- `[code]` a 0 / 1.0f choice that goes through `dsll32; dsra32` and is stored as a word -> an f32 local set in an if / else and stored as
  `*(int *)&p->t = *(int *)&v;` (func_00210E40).
- `[order]` a block of 8-byte copies between globals: the original's `sd` order is not the source order; put the copies through all orders
  (1380 versions, 10 s) and the plain stores next to them at every place (func_00210E40).
- `[order]` / `[code]` a member's or a global's address that the original keeps in a register (`addiu s1, a1, 0x50; lwc1 4(s1)`,
  `lui; addiu a1; lw 0x10(a1)`) and ours folds into the load -> the address from an inline that changes its own parameter or
  steps a local (`vec(void *c, int o) { c = (u8 *)c + o; return c; }`), or read back through the local's address,
  `pos = *(QVec **)&pp;`. Plain locals, casts, const and accessor inlines are all folded (func_00210120, func_0020F690).
- `[code]` one `daddu a0, s0` too many before a call where the original leaves another pointer in a0 -> the argument is that pointer:
  check what a0 holds at each `jal` before looking for a register reason (func_00210120).

### Leads for others (Part F)

- The inline that changes its own parameter does three things no other plain form did here: it keeps an address out of the load, it stops
  the front end's hoisting, and it stops the pointer walk of a loop. Worth one run on every parked file whose header says
  "folded", "propagated" or "hoisted in the wrong order".
- `#pragma opt_propagation off` in a parked file: func_0020F690 matched without it through `*(T **)&p`.

### For the next review

- `staging/fixes/tu_00210B60__func_00210E40.c` needs its `sed` line first (11 externs as arrays, func_00210CD0 static); the other two of the
  unit need nothing. After the three the unit is all C: D_0037BCF0 and func_00210B60 are static candidates (not tried).

## Part G

**Summary.** tu_0020A1F0: func_0020B750 (0x150, was 78.3%) **MATCH** (fix file, one run); with the two fix files of Part F the unit is all C.
tu_001AD1A0: func_001ADFD0 (0x760, was 90.4%) **MATCH** (fix file); the unit is all C with it. Nothing of the part is left.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_0020B750 | 0x20B750 | 0x150 | 1 (270 versions) | the setting byte read as the member `D_004DEAB0.f2E15`, not as the array `D_004E18C5[0]`; the chance as an inline's argument |
| func_001ADFD0 | 0x1ADFD0 | 0x760 | 5 (183 versions) | bar A's length set before the call, `l += x;` later (parked version s1); its second X word from an inline with a `const` x |

Check: `tools/check_fixes.py staging/fixes/tu_0020A1F0__func_*.c` -> three MATCH, unit 67/67, data OK.
`tools/check_fixes.py staging/fixes/tu_001AD1A0__func_001ADFD0.c` -> MATCH, unit 10/10, data OK.

### Idioms (Part G)

- `[order]` a global byte that the original loads before a scratchpad load, and ours after it (sunk to its use) -> read it as a member of
  the big record it lies in (`D_004DEAB0.f2E15` for `D_004E18C5[0]`), not as an array of its own: the array's load is moved, the member's
  is not. A `*(volatile u8 *)` read gives the same bytes and shows the class at once (func_0020B750).
- `[code]` / `[regs]` an expression the original computes twice and ours keeps in a register (or spills, a larger frame) over a call -> the
  second one through an inline whose parameter is `const` (`xyz(const int x, int y, int z)`): it is no longer shared. All three parameters
  `const`, or none, did not match; a `u32` cast also stops the sharing but turns `dsra32` into `dsrl32` (func_001ADFD0).
- The version with the right kind of misses is the better start, not the one with the higher score: s1 (82.2%) needed one change, "best"
  (90.4%) none that worked (func_001ADFD0).

### Leads for others (Part G)

- The class "a duplicated expression the original does not CSE" (guide section 8, open): try the inline with one `const` parameter.
- `D_004E18C5` and the other bytes next to it (`D_004E18xx`) have members in D_004DEAB0's type (types.h): worth one run in a parked function
  that reads one of them as an array.

### For the next review

- func_001ADFD0 is a static candidate: only func_001AE730 calls it, and the unit is 10/10 with it static too (the prototype above goes then).

## Part H

**Summary.** saveload: func_003205E0 (0x540, was 84.7%) **MATCH** (fix file); the unit is all C with it.
tu_0033A640: func_0033A640 (0x480, the row's only function, was 69.0%) **MATCH**: a staging unit again, `staging/tu_0033A640.c` (the parked
standalone file is deleted). Nothing of the part is left, and with it nothing of the item but func_002391A0 (Part A).

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_003205E0 | 0x3205E0 | 0x540 | about 35 (about 1900 versions) | the clamp as `t = t > MAX ? MAX : t;`, the time divided in place, the text's x set before the colour stores and set again after the draw |
| func_0033A640 | 0x33A640 | 0x480 | 9 (about 230 versions) | the random inline returns `x >> 16` without `& 0xFFFF` |

Check of func_0033A640: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_0033A640.c --data` -> 1/1 MATCH, no data.

Promotion list, tu_0033A640:
- `config/units.csv`, between tu_0033A180 and tu_0033AAC0: `tu_0033A640,c,0x33A640-0x33AAC0,,,` (no data of its own; D_004CA840 stays extern).
- global (tu_0020A1F0.c's func_0020CBF0 calls it). Types and helpers are private copies (t33a6_*, T33A6*) of tu_0020A1F0.c's; no header move
  is needed. Boundary: as the file map has it.

Check: `tools/check_fixes.py staging/fixes/saveload__func_003205E0.c` -> MATCH, unit 42/42, data OK.

### Idioms (Part H)

- `[order]` the four colour stores (or any run of `lui; sw`) come out as `lui; lui; sw; sw` in the original and as `lui; sw; lui; sw` with the
  arguments mixed in in ours, the same macro matching elsewhere in the same function -> **the block has one instruction more at its
  top** before scheduling. The scheduler issues in pairs, so an instruction in front (also a label's alignment, or a copy that register
  allocation removes later) shifts all pairs behind it. Look with `regwhatif.py --keep` at `before_scheduling` of a block that matches (it began
  with `p2alignl`) and of the one that does not. `big = 0;` put in front of the stores is a quick test: the pairs appear. What fits
  then: a call's argument set before the stores in a variable that is set again later (`tx = x + 0x20; COL(6) draw(tx); tx = x + 0x2A;`);
  a variable set only once is substituted into the call and changes nothing (func_003205E0).
- `[order]` a block behind a clamp `if (t > MAX) t = MAX;` one step off in the same way (a constant in v1 for a0, the argument load too early) ->
  `t = t > MAX ? MAX : t;`: the merge leaves a copy at the top of the next block, which disappears in the allocation (func_003205E0).
- `[order]` magic-number divisions of `h : m : s` in the order minutes, hours, seconds where ours has hours, minutes, seconds -> divide in place,
  `hh = t / 216000; t %= 216000; mm = t / 3600; t %= 3600; .. t / 60`; all orders of locals with `t % 216000 / 3600` give one and the same code.
- `[flow]` / `[regs]` a flag and a table pointer in v0 / v1 for half a function, the temporaries from a0 on; ours gives the temporaries v0 and
  the flag v1 -> `regwhatif.py --passes`: one more value (here a pointer with exactly 25 neighbours) is stuck and coloured first. Take one
  neighbour away: look for one instruction too many in its range, here an `andi 0xFFFF` in `rand() & 1`. The branch class hid it (one register
  taken early makes the tails of two arms equal, so they merge). A side step showed it: a flag form that was wrong in four instructions
  scored 89.9%, with all registers right (func_0033A640).
- `[code]` `srl 16; andi 1` for a coin where ours has `andi 0xFFFF` between -> the random inline as `return x >> 16;`.

### Leads for others (Part H)

- The parked files that carry the random inline with `(x >> 16) & 0xFFFF`: one run without the mask, also where the score is low.

- Every parked file whose header says "scheduling only" or "the colour stores D_0047C0A4..B0 pair differently": the one-instruction test above.
- `tools/mwcc_try.py --variants`: from 8 versions on, an inline that returns a typedef of the unit's own (`static inline T33A6Bool f(..)`) in the
  variants file gave "illegal use of 'inline'"; the same inline written into the unit file compiles.

### For the next review

- `staging/tu_0033A640.c` waits for its promotion (list above), like `staging/tu_00353EC0.c`.
- func_002391A0 is the only open function of the item.
