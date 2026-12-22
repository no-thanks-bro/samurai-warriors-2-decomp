# Batch 330 (harness-only study): fast lane, 25 parked functions in 12 units

## Part A - StateShop: func_002E18F0, func_002E3720 (both MATCH)

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_002E18F0 | 0x2F0 | MATCH (was 92.0%) | the big table D_00378680 read as a member of a `const` struct object; a plain `for`; the level in a local |
| func_002E3720 | 0x320 | MATCH (was 88.4%) | the same object and `for`; the list's id in the variable that held the price before, assigned a second time on one path |

Fix files: `staging/fixes/StateShop__func_002E18F0.c`, `staging/fixes/StateShop__func_002E3720.c`. **Both need one line in
`config/symbol_addrs.txt`**: `// ld: D_00378680_CT = 0x378680;` (until it is there `check_fixes.py` warns about the undefined symbol; the compared
code masks the address, so the build is the check of that line). Both stay global. No data range.

Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/StateShop__func_002E3720.c staging/fixes/StateShop__func_002E18F0.c`
-> 2 MATCH, unit 41/41, only that warning.

### Idioms

- `[regs]` / `[order]` a loop's preheader loads a table value once (`lbu a3`), yet the same byte is read again through a hoisted address inside the
  loop (`lbu 0(t0)`); ours has the preheader in another order -> the table is a `const` struct **object**: `extern const Tbl T;` and `T.r[id].f0` written
  in the loop. A cast of an array (`((const Tbl *)D_X)->r[id]`) gives the order but another numbering; a `const u8 D_X[]` read through a cast gives nothing.
- `[regs]` a value kept across a loop in another t-register -> `(int)id > e2` with the cast although `id` is an int (func_002E18F0: 87.7% without it).
- `[regs]` two bytes compared twice (`<`, then `==`) in swapped registers -> the left one in a local set just before the first compare.
- `[regs]` a loop-local loaded value (`e2 = a[k - 1]`) takes a high t-register between the counter and the pointer IVs, ours a low one; `regwhatif.py`
  says "number rN anywhere after rA and before rB" with A = the last IV and B = the counter -> two conditions together: (1) the variable has an earlier
  use before the counter's first one (reuse the price's variable), (2) it is assigned twice in the loop, once on one path only (`v = a[k - 1];` again at
  the end of the inner `if`; the two loads are merged). A variable with one definition is always replaced by the load's own register: types, `const`,
  casts, dead assignments, 13 loop forms and 57 pragmas changed nothing (88.9%).
  A test whether this is the cause: a second definition under a real test (`if (k < 0) v = 0;`) - all registers right, only the test's instructions extra.

### Leads for others

- The table D_00378680 is const in the game. `extern const u8 D_00378680[]` in types.h with `const u8 *` for the pointers set from it: all 22 units
  that use it compile with the same result (checked in scratch copies). Not needed for the fix files.
- Parked functions that read this table through a cast and have a loop should be tried with the const struct object: StateShop func_002DF380
  (Part B), SceneCharaSel func_002AABA0, SceneStageSel func_002B5960, StatePostBattle func_0022BEA0, StatePreBattle func_00231C50, tu_001A1EB0
  func_001A3FA0 / func_001A63F0. `const u8 []` alone leaves the scores of all seven the same. The same goes for any other `.rodata` table read through a cast.

### For the next review

- `config/symbol_addrs.txt` needs the line above before `check_fixes.py --apply` of the two files.

## Part B - StateShop: func_002DF380, func_002DF5C0 (both MATCH; the unit is all C with them)

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_002DF380 | 0x240 | MATCH (was 69.9%) | the slot written out as `D.item[p][j][i]` at every use, the table through T8 / T32, the level read before the kind |
| func_002DF5C0 | 0x760 | MATCH (was 76.4%) | func_002DF380 static; the cursor and the id (an enum) in locals; the count byte through the status block at f04 |

Fix files: `staging/fixes/StateShop__func_002DF380.c` (in the build's hands already), `staging/fixes/StateShop__func_002DF5C0.c` (its head
holds `static void func_002DF380(int p);`: that function must be static; tidier with its own prototype and definition static).
No data range. func_002DF5C0 stays global.
Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/StateShop__func_002DF5C0.c` -> MATCH, unit 43/43, data OK.

The lead "D_00378680 as a const struct object" was wrong for func_002DF380: the object gives two more instructions
(the member offset folded into a second `lui` / `addiu` pair); the plain cast of the non-const array is right.

### Idioms (Part B)

- `[regs]` / `[order]` nested loops over `item[p][j][i]` whose original keeps base, outer offset and inner pointer in three registers -> no `it`
  pointer and no row pointer: the element written out at every use.
- `[regs]` two loaded bytes of a loop body, ours with the second one far away in an s-register -> swap the two declarations (regwhatif names the place).
- `[order]` a block of index math starts with one global's load (`lui; lui; lbu` of the cursor) although another load feeds the longer chain ->
  that global in an int local, first in the block (76% -> 87% here); a volatile read gives the same.
- `[order]` / `[code]` `addiu id, 0xC1; addu; lbu 4(..)` (a byte array inside a block that starts at +4 of a record) -> the block through the
  address of the member at +4 (`((Stat *)&chara[c].f04)->cnt[id]`), and the index in a local of an **enum** type. The same index as int
  schedules the whole block otherwise, as u32 shifts it by a few places, and a `(u8 *)&chara[c] + 4` base gets an `addiu 4` of its own.
- `[regs]` a parameter kept in t1 against t0 and temps in v1 against v0 over a whole function -> the last callee on the path (a leaf without v0)
  is static C; it had to match first.
- `[regs]` `addu s0, a0, a3` with the operands swapped in base + p * 4 + j -> two steps, the second an s32 sum:
  `row = base + p * 4; pn = (u8 *)((s32)row + j);`.

### Leads for others (Part B)

- tu_001A1EB0 func_001A1F20 and sc_ctrl func_00183F40 have the same `addiu id, 0xC1`: try the enum index and the f04 address.
- An item id in the game's code is an enum (0 .. 0x28): where an `int` / `u8` id gives a wrong schedule, try the enum local.

## Part C - PartsSugo6: func_00298590 (MATCH)

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_00298590 | 0x690 | MATCH (was 96.6%) | the unit's `PsWork *w = &D_005C1290;` for the pack; the font bit saved as `b1 ? 1 : 0` and restored as `save ? 1 : 0` (45 versions, one run) |

Fix file: `staging/fixes/PartsSugo6__func_00298590.c`, no edit outside the function, no data range. It stays global as in the unit's
prototype; its only caller is func_00298C20 of the same unit (a static candidate, not tried).
Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/PartsSugo6__func_00298590.c` -> MATCH.
Four comments of `src/PartsSugo6.c` call this function asm / parked (the file header, twice; "this unit (func_00298590 still asm)"; the one
above D_0038D2D0): stale once the fix is in.

### Idioms (Part C)

- `[order]` / `[code]` a saved flag bit put back: the original has `sltu a0, zero, saved; sll 1` and stores constants from a2 with two alternating
  `lui` registers, ours `andi saved, 1` -> `D.b1 = save ? 1 : 0;` (`= save` and `= save != 0` give the `andi`): 96.6% -> 99.0%.
- `[code]` `lui; addiu; lw 0(v1)` for the first member of a global struct used once, ours folds `%lo` into the `lw` -> a pointer local
  `T *w = &D;` declared **before** the flag's `save = b1 ? 1 : 0`. With `save = b1 != 0` the same pointer local folds: the ternary at the save is what
  keeps the address (so an earlier "a pointer local folds" result must be tried again once the other form is right).

### Leads for others (Part C)

- Any function that saves and restores the font bit D_0047C0CF.b1: use tu_0030B0B0's form, `? 1 : 0` at both ends.

## Part D - PartsSugo6: func_0029C020 (MATCH; the unit is all C with it and Part C's file)

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_0029C020 | 0x730 | MATCH (was 72.2%) | the square's address through an int and a u32 inline; the side pieces' bits, squares and objects through inlines with u32 indices |

Fix file: `staging/fixes/PartsSugo6__func_0029C020.c`, no edit outside the function, no data range (D_0038D300 stays `INCLUDE_RODATA`). It stays
global (callers in tu_0027C110 and tu_00327170). About 460 versions in 7 runs: 72.2% -> 75.1% (int / u32 pair everywhere) -> 87.4% (int twice for
the pieces) -> 90.9% (operand pointers) -> MATCH (u32 inlines).
Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/PartsSugo6__func_0029C020.c staging/fixes/PartsSugo6__func_00298590.c` -> 2 MATCH,
unit 87/87, data OK.
Stale once the fix is in: in `src/PartsSugo6.c` the header's "Parked" list, "its only caller func_0029C020, still asm", in tu_0027C110.c and
tu_00327170.c the "PartsSugo6.c, asm" beside the prototype.

### Idioms (Part D)

- `[code]` a table address of a selection (`T + n * 14`, `+ 0x460`) computed again for the second field, ours reuses it -> two inlines, one with an
  `int`, one with a `u32` index (tu_0027C110's t27_cells / t27_cellsu); where the original reuses it (`daddu v1, a2, zero`), the int one twice. One
  function can hold both.
- `[flow]` / `[code]` an inner loop over `T[j].x[k]`: the original keeps `base + j * 0x30` in one register before the loop and computes another
  table's row (`j * 12`) inside the `if`, ours hoists both rows and keeps `j * 0x30` apart from the base -> every read indexed by the outer counter
  through inlines with `u32` parameters (90.9% -> MATCH). All of them are needed: with an int row in the byte read 97.0%, in the object read or the
  flag test 90.9% and below. A plain `[j][k]`, a row pointer and int inlines are all the same value to the compiler.
- `[order]` operands of a VU0 inline loaded in the other order -> pointer locals for them in the order the original sets them up, the last operand
  first.

### Leads for others (Part D)

- Parked functions with a loop over the board players (`SG_GAME->pl[j]`) or any `T[j].x[k]` in an inner loop, whose rows ours hoists and the
  original does not: try u32-index inlines for every read of the row, crossed with int ones (`gen_variants.py`, one run).

## Part E - Field: func_0018D8E0, func_0018C9A0, func_0018D840, func_0018D230 (all MATCH; the unit is all C with them)

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_0018D8E0 | 0x4B0 | MATCH (was 99.3%) | func_0018D6C0 static with the unit's `int r`; the offsets as `((FldHdrE *)h)->e[i].f8` (array at +0x70), no pragma |
| func_0018C9A0 | 0x1A0 | MATCH (was 85.4%) | `cur = *(StageHdr **)&D_0039C4E8;` after the store; the record through `Info64 *r = &D_004C7844[0][k]` |
| func_0018D840 | 0xA0 | MATCH (was 86.8%) | `id++` between the loop's two stores; a plain `while (--n > 0)` without the old pragma (310 versions, one run) |
| func_0018D230 | 0x1C0 | MATCH (was 36.0%) | the pair through a pointer local set in the loop, `u8 *e = h->f10[i];`, and the record through the inline `fld_rec` (u8 index) |

Fix files: `staging/fixes/Field__func_0018D8E0.c` (needs three includes at the head, named in its header), `staging/fixes/Field__func_0018C9A0.c`
(no edit outside). Both stay global, no data range. Stale once they are in: "asm" beside func_0018C9A0 in `include/Field.h`, beside func_0018D8E0 in
`src/tu_00236970.c`, the parked list in the head of `src/Field.c`.
Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/Field__func_0018C9A0.c staging/fixes/Field__func_0018D8E0.c` -> 2 MATCH, unit 48/48,
data OK.
Later: `staging/fixes/Field__func_0018D840.c`, `staging/fixes/Field__func_0018D230.c`: no edit outside, no data range, both stay global
(func_0018D840 has callers only in Field.c: a static candidate, not tried; func_0018D230 is in the table D_0039A270 of tu_003524F0). Check:
`tools/dk.sh python3 tools/check_fixes.py staging/fixes/Field__func_0018D230.c staging/fixes/Field__func_0018D840.c` -> 2 MATCH, unit 50/50, data OK.
Stale once they are in: "asm" beside func_0018D230 in `src/tu_003524F0.c`.

### Idioms (Part E)

- `[code]` / `[order]` `dsll32 rX, rY, 0; dsra32 rX, rX, 0` of an int or a pointer that was stored just before (a global, or a local whose address is
  taken) -> it is the read-back of that memory, forwarded from the register, not a conversion and not a `long` parameter. A local whose address is taken: pass
  it as a plain int. A global: read it through a cast, `p = *(T **)&D_X;` (the plain `p = D_X;` is propagated away).
- `[regs]` `addu a1, s5, a1` against ours `a1, a1, s5` for `base + i * 16`, only right with `opt_treetransformation off` -> the array starts at another
  member: the struct's real layout (`e[i].f8` of an array at +0x70), not a view whose array starts at the field read (+0x78).
- `[regs]` / `[flow]` an 8x-unrolled loop over two fields of `T[i]`, the pointer IV's next value computed early in another register (`addiu v0, a1, 0x20`
  ... `daddu a1, v0, zero` in the branch's slot), ours increments in place at the end -> the element's address in a local inside the loop
  (`e = T[i];`, then `e[0]`, `e[1]`), not `T[i][0]` / `T[i][1]` and not a pointer stepped by the loop. The record the first field selects through its u8 inline: with
  a plain `rec[e[0]]` the two loads are swapped (48.6%).
- `[order]` a counter's `addiu; andi` at the end of a small loop, ours right after the store that uses it -> move the `id++` **up**, between the stores, not down:
  the scheduler's result runs against the source order here. Try every legal order of the loop's statements in one run before parking.

### Leads for others (Part E)

- Parked functions whose residue is a `dsll32; dsra32` pair of an int or pointer, or a `long` parameter / local put in to get one: look for a store of that value
  just before, and read it back (first idiom). Files that hold `dsra32` in their header or body: SeManager func_00245190, tu_00210B60 func_00210E40, tu_0021DBE0
  func_0021DBE0, tu_002AF810 func_002AF950, tu_0030BFF0 func_0031D9C0, tu_00217F50 func_00217F50 (unchecked).

## Part F - tu_0025CDA0: func_0025D030, func_0025ED70, func_0025FFA0 (all MATCH; the unit is all C with them)

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_0025D030 | 0x270 | MATCH (was 96.2%) | the old `opt_common_subs off` dropped; the wraps as call arguments, the cosine as the left factor (`co * dx + s * dz`) (150 versions, one run) |
| func_0025ED70 | 0x240 | MATCH (was 58.0%) | the second camera save is no loop: two inline calls with an int index, camera 0 through `save(&K[i], &C[i])`, camera 1 through an inline with two pointer locals |
| func_0025FFA0 | 0x2B0 | MATCH (was 71.8%) | the image local `volatile`, its address in a pointer local used by one arm of each half; `c` loaded first, `a = c`; the hidden test as `switch (hidden(s)) { case 0: break; default: return; }` |

Fix file: `staging/fixes/tu_0025CDA0__func_0025D030.c`: no edit outside, no data range, stays global (callers only in its unit: a static candidate, not tried).
`staging/fixes/tu_0025CDA0__func_0025ED70.c`: its two inlines go in with it, no edit outside, no data range, stays global (called by func_001FA210).
`staging/fixes/tu_0025CDA0__func_0025FFA0.c`: two inlines and an enum go in with it, no edit outside, no data range, stays global (called by func_001FA470).
Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0025CDA0__func_0025FFA0.c` -> MATCH, unit 23/23, data OK (the other two are in the build).

### Idioms (Part F)

- `[regs]` a rotation (`mula.s` / `madd.s` / `msub.s`) in other FPRs in a function that "needs" `opt_common_subs off` -> sweep the forms again **without** the
  pragma: with it the FPR colouring cannot come right, without it the plain form matches.
- `[flow]` / `[code]` a block written out twice, copy 0 folded into `%lo(sym)`, copy 1 through base registers, ours rolled as a loop (or its addresses CSE'd over
  the calls into s-registers when written straight) -> not a loop: an inline that takes the **index** as an int parameter, called with 0 and with 1. Arguments
  spelled `&T[i]` in the inline fold into `%lo`; `T *p = &T[i];` locals (or accessor inlines) keep a base register. Try every mix per call. The same block with
  literal indices (`&T[0]`) is CSE'd with an earlier use before the calls, the index parameter is not.
- `[flow]` `beqz flag, go; nop; b epilogue+4; ld ra` for `if (flag) return;`, ours `bnez flag, end` (an open class of the guide, section 8) -> a switch on the
  flag: `switch (flag) { case 0: break; default: return; }`. `case 1: return;` does not do it; nor do goto, an empty else, `do while (0)`, `if (0)`, any pragma.
- `[order]` constant stores to a stack struct in strict source order in the original, ours pairs the two stores of one constant, and an independent global store
  comes out just before the last of them -> the local is `volatile` (`volatile T img;`); a volatile cast at the store is dropped by the compiler. The source order
  of the stores does nothing here (800 random orders).
- `[regs]` a value one argument register higher than ours, `addiu a2, sp, N` in the delay slot of the branch and again in one arm -> the stack address is a
  pointer local set before the branch (`im = &img;`): the arm without another branch passes `im`, the other `&img`. It keeps a2 taken over the block before.
  In the second half it had to be set before the stores (stores through it).

### Leads for others (Part F)

- Parked functions with a pragma in the file: run the plain spellings once more without it (func_0025D030 matched in the first run).
- Parked functions whose residue is an unconditional `b` with the epilogue's `ld ra` in its slot: the switch form above, one run.
- Parked functions called "kept rolled" / "MWCC does not unroll": try the block as calls of an index inline, not as a loop (func_0025ED70).

## Part G - tu_002C2160: func_002C4DA0, func_002C7B50 (the unit is all C with them); Stage: func_001941E0 (all MATCH)

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_002C4DA0 | 0x330 | MATCH (was 85.1%) | the flag as a select of two **enum constants**, `f = ok() ? T2C2_ON : T2C2_OFF;`; the template by an initialiser through a cast (as its siblings) |
| func_002C7B50 | 0x370 | MATCH (was 97.3%) | `sel = i == row && g == 3;` with `sel` of an **enum type** |
| func_001941E0 | 0x110 | MATCH (was 91.0%) | the base first, the mode in a `const int` local passed to an inline with an `int` parameter, the record through a pointer (about 1750 versions in 2 runs) |

Fix files: `staging/fixes/tu_002C2160__func_002C4DA0.c`, `staging/fixes/tu_002C2160__func_002C7B50.c`: no edit outside (types, externs and the enum
go in with them), no data range, both stay global (func_002C4DA0 has callers only in its unit: a static candidate, not tried). About 155 versions in 4 runs.
Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_002C2160__func_002C4DA0.c staging/fixes/tu_002C2160__func_002C7B50.c` -> 2 MATCH,
unit 59/59, data OK.
Stale once they are in: "func_002C7B50 still asm" in `src/StatePostBattle.c`.
Later: `staging/fixes/Stage__func_001941E0.c`: its inline goes in with it, no edit outside, no data range, stays global (its only caller is
func_00194420 of the unit: a static candidate, not tried). Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/Stage__func_001941E0.c`
-> MATCH, unit 70/70, data OK. Stale once it is in: its name in the parked list at the head of `src/Stage.c`.

### Idioms (Part G)

- `[flow]` `beqz v0, L; nop; b J; li s4, 1; L: move s4, zero; J:` in a loop, L and J **not** padded (a rebuilt select with 1 / 0 arms), ours makes a
  `sltu` of `f() ? 1 : 0` and pads the joins of an if / else -> enum constants as the arms, `f = ok() ? T_ON : T_OFF;`. The target may be an int or the
  enum; literals of any type, casts, const locals and pick inlines all give the `sltu`, an if / else into an enum local keeps the pads.
- `[flow]` `xor; sltiu s2; beqz s2; nop; lw; xori; sltiu s2` (`a == b && c == d` kept as a value, join not padded), ours branches with 1 / 0 arms ->
  the plain `sel = a == b && c == d;` into a local of an **enum type** (int 88.6%, u8 about 90%). It replaces the "first operand must be a variable" rule
  and the `if (sel) sel = ...;` form for this case.
- `[order]` a union local (`struct of floats` + `int v[]`) for a template that is read as words is not needed: a struct with one int array and
  `T t = *(T *)&D;` gives the same `lwc1` / `swc1` copy. `((int *)&t)[i]` on a struct of ten floats does not (69.8%).
- `[regs]` two values swapped (a1 / a2), `regwhatif.py` says "number B before A" although A is loaded first, and B is a value tested again in a
  sub-block -> B passed to an inline for that sub-block, the local and the parameter of **different types** (`const int`, `u32` or enum into `int`; `int` into
  enum). With equal types the parameter is propagated away and nothing changes. A record pointer in the same block has to stay a pointer local.

### Leads for others (Part G)

- Every parked function whose residue is a `nop` too many / too few before a label, or a 1 / 0 flag: the two enum forms above in one run. By
  their triage rows (unchecked): func_001DBC10, func_00329370, func_00114840, func_001957B0, func_001ADFD0, func_0024DB00, func_00168AD0.
- "A preset 0 / 1 flag" and "a constant assignment in a switch block" (open classes of guide section 8) are worth a run with enum constants (unchecked).
- Two registers swapped and a mode / kind tested in several places: the inline with a parameter of another type.

## Part H - Stage: func_00191570, func_001957B0 (both MATCH; the unit is all C with them and Part G's func_001941E0)

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_00191570 | 0x50 | MATCH (was 70.6%) | the returned row indexed with a `u32` cast, the four stores with the plain int (1 run, 220 versions) |
| func_001957B0 | 0x310 | MATCH (was 87.3%) | the `abs.s` helper as `__volatile__` asm; the parked body is unchanged (1 run, 54 versions, and the checks below) |

Fix files: `staging/fixes/Stage__func_00191570.c`, `staging/fixes/Stage__func_001957B0.c`: no edit outside, no data range, both stay global
(only caller func_00195D40 of the unit: static candidates, not tried).
Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/Stage__func_00191570.c staging/fixes/Stage__func_001941E0.c
staging/fixes/Stage__func_001957B0.c` -> 3 MATCH, unit 72/72, data OK.
Once they are in: the head comment of `src/Stage.c` ("Still INCLUDE_ASM: the three parked functions") is stale.

func_001957B0, how sure the cause is: 48 of the 54 versions matched, also the unchanged body, because the file defined a volatile `abs.s` inline in front
of all of them; the same body without that definition is 87.3%. Defining it is enough, calling it is not needed (the known effect in
`docs/guide/idioms.md`, "Identical inline asm text is not independent"). So the bytes do not tell which calls used a volatile helper. The likely source is
one volatile helper for the whole unit: `fabsf_ee` made `__volatile__` in a copy of the unit gives 70/70 with data OK, without a new inline.

### Idioms (Part H)

- `[order]` `lui at; ori at; addu v0, a0, at` for a returned element address while the stores to the same element have `lui` + offset each -> the
  index of the returned address of another type than the stores' (`tbl[(u32)i]`, an enum, or a `const` / `volatile` element); an equal type shares the address.
- `[code]` / `[regs]` long-lived floats in rotated f-registers, two `nop`s too many before an `abs.s` compare -> the unit's `abs.s` inline must be `__volatile__`.

### Leads for others (Part H)

- Units whose `abs.s` inline is plain `__asm__`: `src/MotionManager.c` (one of three), `src/tu_00151020.c` (one of two), `src/tu_0015FB70.c`.
  A parked function there is worth one run with it volatile (unchecked).
- A variants file whose head defines an inline with asm can score 100% through the definition alone: repeat the best version with `tools/check_fixes.py`.

### Part H, continued - effect: func_001CB770 (MATCH)

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_001CB770 | 0x1C0 | MATCH (was 61.8% with a pragma) | one counter for both loops, pointers per loop, the place of three assignments, declaration order apart from assignment order (about 680 versions in 5 runs; no pragma) |

Fix file: `staging/fixes/effect__func_001CB770.c`: the prototypes of its three static callees and one macro go in with it, no data range, stays global
(callers func_001C99C0 / func_001C9FE0 in the unit: a static candidate, not tried).
Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/effect__func_001CB770.c` -> MATCH, unit 162/162, data OK.

Idioms:

- `[regs]` / `[order]` two short loops with pointers stepped by hand -> the same counter variable for both (a second one costs about 11 points here), but
  pointers of their own per loop, not the first loop's reused.
- `[order]` `i = 1` of a loop is scheduled into the prologue and the pointers late (the original the other way round) -> the loop's constant source set
  after the first group of stores, its target and `i` only in the `for`; sweep the *place* of each assignment (180 versions: 70.9% to 91.8%).
- `[regs]` the last misses are three pointers of a loop in rotated registers while their `addiu`s are in the right order -> declare them without an
  initialiser and permute the declarations, keep the assignments (declaration = register, assignment = place).

### Part H, continued - effect: func_001C6870 (MATCH; the unit is all C with it and func_001CB770)

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_001C6870 | 0x240 | MATCH (was 42.3%) | the loop unrolled by five in the source, an enum counter, the group's reset in an inline with a `u32` parameter, a do-while (about 720 versions in 4 runs) |

Fix file: `staging/fixes/effect__func_001C6870.c`: a type, an enum and an inline go in with it, no edit outside, no data range, stays global (callers
func_001CE200 / func_001CE350 / func_001CE460 in the unit: a static candidate, not tried).
Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/effect__func_001C6870.c staging/fixes/effect__func_001CB770.c` -> 2 MATCH, unit
163/163, data OK (the first one alone: MATCH, 162/162).
Stale once it is in: "func_001C6870, parked; its draft in nonmatching/effect/" in the comment above `D_00364B80` in `src/effect.c`.

Idioms:

- `[code]` an unrolled constant loop in which every copy computes its own index (`addiu v1, i, k; mult v1, size; sll v1, 2`), ours one `mult` with the
  copies folded to `+size` -> not the compiler's unrolling: a loop stepping by the factor with the body written once per copy
  (`init(i); init(i + 1); ...; i += 5;`), the counter of an **enum type** and the body an inline with a **u32** parameter. An int counter gives the
  same length, but the first copy becomes a stepped pointer (43.0%); an int or enum parameter folds the index (31.0%).
- `[flow]` such an enum loop without its start test (`sltiu at; beqz at` extra in ours) -> `i = 0; do { } while (i < 15u);`.

### Leads for others (Part H, effect)

- A parked function whose original has one `mult` / `sll` per unrolled copy and ours one per pass: the form above (guide rule (B) gives the
  one-`mult` form, so it does not replace this).

### For the next review (Part H)

- Part H took 11 variant runs (about 1700 versions) for four functions; every one closed on a type (index, counter, asm qualifier) or on the place of an
  assignment, none on a pragma. The two effect functions had been given up at 61.8% and 42.3% with the structure called right / wrong by the score:
  the length and the missing mnemonics (`--brief`) were the better guide than the score.

## Part I - tu_0024DAA0: func_0024DB00; tu_001145F0: func_00114840 (both MATCH; both units are all C with them)

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_0024DB00 | 0x4E0 | MATCH (was 83.0% with a pragma) | the buff's time in a `const int` local computed before the flag is written; in case 3 the value, then the flag word's address, then the player's pointer (about 150 versions in 9 runs; no pragma) |
| func_00114840 | 0x400 | MATCH (was 93.7%) | the sum of squares in a local of its own before the root; `n = o->f20` assigned inside the `\|\|` condition; declaration order d, n, g, r (185 versions in 11 runs) |

Fix file: `staging/fixes/tu_0024DAA0__func_0024DB00.c`: two macros go in with it, no edit outside, no data range, stays global (caller func_0015AEF0
of tu_00151020).
Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0024DAA0__func_0024DB00.c` -> MATCH, unit 3/3, data OK.
Fix file: `staging/fixes/tu_001145F0__func_00114840.c`: no edit outside, no data range, stays global (caller func_002E9C40 of tu_002E9440).
Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001145F0__func_00114840.c` -> MATCH, unit 7/7, data OK.
Not known: whether the original has the gain as an inline; as an inline (six parameter lists, two return forms) it was 93.3% at best, tried before
the two changes that closed the function.

### Idioms (Part I)

- `[code]` / `[order]` a table load and a float computation done before a store in the original, ours forward-substitutes them past it (61%; the pragma
  `opt_propagation off` fixed only part of the function) -> the computed value in a `const int` local (92.9% at once). The `const` belongs on the final
  value: on the table's element alone it changes nothing (61.2%).
- `[regs]` / `[code]` a record's address and a member's address both kept in s-registers, `addiu s0, a0, OFF; addiu s1, a0, OFF + m` from one common base
  -> the member's address written from the array first (`f = &G->pl[i].f1C;`), then `p = &G->pl[i];`, and the first block through `p` too.
  `f = &p->f1C` gives the right length with the registers swapped (96.5%), the first block through the array one `nop` too many (96.8%).
- `[order]` `mtc1 zero` of a compare `h == 0.0f` scheduled above the loads and the root in ours, after the root asm in the original -> the root's argument
  in a local of its own (`q = x * x + z * z; h = root(q);`). Writing the compare or the root's inline in another way (13 forms) does not move it.
- `[flow]` / `[regs]` a member loaded only after the first half of an `||` (`bc1t; nop; lwc1`) and kept for the rest: a local set before the test loses the
  `nop`, no local at all leaves a temporary with the wrong number -> the local assigned in the condition (`r <= 0.0f || d < (n = o->f20)`), then a
  permutation of the declarations (5 of 120 orders match, all with n before g before r).
- `[calls]` an inline called with its result thrown away, whose argument is another inline call: the inner one stays a `jal` -> assign the result to
  a local, also when nothing reads it (`d0 = root(dot(&t, &t));`; 79.6% without, MATCH with it).

### Leads for others (Part I)

- A parked function with `#pragma opt_propagation off` or a volatile pin in its file: the pinned value as a `const` local, on the last computed value
  and not on the load (unchecked elsewhere).
- Two float registers swapped where one value is a member read in an `||` / `&&`: the assignment inside the condition (unchecked elsewhere).

## Part J - tu_00245B90: func_00247FA0; tu_00147B30: func_0014F880 (both MATCH; both units are all C with them)

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_00247FA0 | 0x200 | MATCH (was 93.0%) | the line number as a select of the unit's two enum constants, `k = u->f79 == 1 ? T245_FALSE : T245_TRUE;` (first run, 169 versions; about 370 versions of batches 162 / 164 had if / else and 0 / 1 only) |
| func_0014F880 | 0x360 | MATCH (was 82.2%) | both DMA ref tags of the head inline through a helper that ORs in the tag id itself, `t147_ref(count, address)`; `addr = 0x14;` right after the alpha store (64 versions in 2 runs) |

Fix file: `staging/fixes/tu_00245B90__func_00247FA0.c`: no edit outside, no data range. Stale once it is in: the "Status" sentence
in the head comment of `src/tu_00245B90.c`.
Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00245B90__func_00247FA0.c` -> MATCH, unit 25/25, data OK.

Fix file: `staging/fixes/tu_00147B30__func_0014F880.c`: **one edit outside first, the `sed` command in its header** (it changes the
unit's `t147_head` and adds `t147_ref` above it). func_0014F4B0 uses the same inline and still matches, so nothing is copied. Without the
edit the file scores 81.2% and `check_fixes.py` says diff. No data range, stays global (callers in tu_001E2F60).
Check: with the edit made in a copy of the live unit, `tools/dk.sh python3 tools/check_fixes.py --unit-file <copy>
staging/fixes/tu_00147B30__func_0014F880.c` -> MATCH, unit 65/65, data OK. The full build was not run (study).
Stale once it is in: "(asm, parked)" at the prototype in `src/tu_001E2F60.c`.

### Idioms (Part J)

- `[regs]` / `[order]` `li v0, 1; bne v1, v0, L; (delay slot); move v0, zero; L:` where the value shares the compare's constant 1, ours has the
  value in another register -> a select of two enum constants, `s == 1 ? T_FALSE : T_TRUE`. The target's type does not matter; an if / else gives
  other registers, literals 0 / 1 gave no match in any of the forms tried.
- `[regs]` packet tags built by an inline: two registers swapped between the tag word and the packet pointer, `regwhatif.py` says "swap the
  numbers" of the two -> the `| 0x30000000` belongs inside the helper, after its pointer is loaded: `ref(cnt, addr)`, not
  `dma(cnt | 0x30000000, addr)`. The tag with a constant count goes through a helper as well, not the macro (82.2 -> 92.5% alone).

### Leads for others (Part J)

- Parked functions that write DMA ref tags (`0x30000000 | n`) with register misses only: the helper with the tag id inside (unchecked elsewhere).
- The parked note blamed the alpha byte's register, where the first difference shows; the cause was in the tags further down. The full list of
  `regwhatif.py` showed that most values to recolour were there.
