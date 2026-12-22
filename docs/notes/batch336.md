# Batch 336 - the functions never tried (harness-only study)

## Part A - tu_0028AFD0: func_0028AFD0

**Summary.** New staging file `staging/tu_0028AFD0.c`; func_0028AFD0 (0x1240, 1166
instructions, the set-up of the board game) **MATCH**, first session, never tried before.
func_0028C210 is a plain `asm` placeholder (Part B).

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_0028AFD0 | 0x28AFD0 | 0x1240 | 7 (two of them variants files, one a set of 12 type spellings) | two assignments of one 0x2E48-byte struct between two extern OBJECTS; the member split read off the asm; the key reset as an inline |

How the score went: 4.6% (both blocks reached through casts of the shared headers' types: one
block copy each) -> 80.1% (typed externs) -> 87.3% (0x2E19 has six bits, the turn bytes as members
of the same object) -> 91.7% ((u32) indices) -> 96.6% (the key loop through a cast, in an
inline) -> MATCH (`u8 f2E1A[2]` instead of two u8).

**What the function shows about the data**

- D_005BE140 (0x314C bytes, cleared as one) starts with a copy of the game state's first 0x2E48
  bytes, the part the save holds. The first word not 0 = a state is held.
- `T28FSave` in the staging file is that part with the split into members the original had:
  26 records of 0xEC from +4, a block of 0x948, and so on. It is a better source for
  `GameState`'s pads (`pad214C`, `pad2648`, `pad2E16` in `include/types.h`) than what is there.

**New idioms**

- *Hundreds of instructions of `lui / lbu / lui / sb`, bit fields put in one at a time, and small
  copy loops between two globals, all in address order*: ONE struct assignment, `A = B;`, both
  declared as externs of the struct type. MWCC copies a struct with bit fields in it member by
  member. Through a cast (`*(T *)&A = *(T *)&B`) it is one block copy.
- *Reading the members off such a copy*: an array is a loop (`lw/lw/sw/sw` for words; for bytes
  `lb/sb` twice a turn when its size is even, once when it is odd), an array of up to 4 bytes is
  all its loads, then its stores; single bytes are `lbu/sb` pairs in turn (`lb` = s8). Two single
  bytes against `u8 x[2]` changes registers and order around them (96.6% -> MATCH).
- *A stride-1 store in a loop is `addu rX, base, i; sb` while the record pointer beside it is
  reduced*: the index with a cast, `a[(u32)i]`.
- *A loop's start address is `base + i * 0x30` from two registers while the same record's other
  stores use the reduced pointer*: that loop goes through a cast of the object
  (`((T *)&A)->pl[j].key[k]`), the other stores are direct (89.5% -> 96.6%).
- *A size byte reloaded in every turn of a loop that stores into the block next to it*: it is a
  member of the same extern object, not an extern of its own.

**Unit boundary.** Row 0x28AFD0-0x28CC60 kept. A sign for one file with tu_00289F90: the inline
`t28f_keys` has the body of func_0028AF20, the function just before this one (there a global one,
its only caller outside is PartsSugo6.c). Not needed for the match, and tu_00289F90.c declares
D_005BE140 as a u8 array, so I left the rows apart.

**Promotion list**

- `config/units.csv`: `tu_0028AFD0,c,0x28AFD0-0x28CC60,,,` right after the row `tu_00289F90`.
- No data ranges. The function stays global (caller: tu_00327170 func_00329290).
- Type conflicts: the file declares D_004DEAB0 (types.h: `GameState`) and D_005BE140
  (sugoroku.h: `u8 []`) with its own types and includes neither header. A header move must
  keep it that way.
- Nothing can be promoted alone: func_0028C210 goes in as an `INCLUDE_ASM` line or after Part B.

**Check:** `tools/verify.sh staging/tu_0028AFD0.c` -> 1/1 match, order OK, VERIFY PASS;
`mwcc_try.py --data`: MATCH, no data item.

**Lead for Part B (func_0028C210, 0xA50).** It starts with the same copy, `D_004DEAB0 =
D_005BE140.save;`, with D_004E0BFC (= D_004DEAB0.f214C, the frame counter) read into a local
before it. The struct types in the staging file are ready for it.

**For the next review:** nothing to decide for Part A.

## Part B - tu_0028AFD0: func_0028C210

**Summary.** func_0028C210 (0xA50, 660 instructions, the way back from the board game: the held
state goes back into the game state, the frame counter runs on, the pads get their vibration
set-up again) **MATCH**, first session, never tried before. The unit is complete: 2/2.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_0028C210 | 0x28C210 | 0xA50 | 3 (two of them variants files, 16 + 12 versions) | Part A's struct assignment; on / off as an enum; the pads through the array, no pointer; `f0000 = 0` before the counter goes back |

Scores: 85.2% (first draft, `? 0 : 1` and types.h's padn_ok form) -> 98.0% (enum on / off, the pad
tests as `D_0043FA00[k].fl.open` / `.ok`) -> 99.7% (the second pad set-up by index in an inline)
-> MATCH (the two single stores after the copy swapped).

**Types.** `f2E1C[0x24]` of `T28FSave` is now `T28FPad pad[2]` (17 key bytes and the flag byte
D_004E18DD / D_004E18EF, StateConfig.c's PadRec); the copy is the same code, func_0028AFD0
still matches.

**New idioms**

- *One pad's flag byte is `lui a2; addiu a2; lbu 0(a2)` ... `sb 0(a2)` but the byte after it has
  its own `lui`, and for index 0 everything is direct*: no pointer in the C. Each access is
  `D_0043FA00[k].fl.x` through an inline with a constant k; MWCC shares the address by itself. A
  `pd = &D_0043FA00[k]` or `fl = &...` local lost 4 to 11%.
- *A flag's address in a saved register over calls (`s0`), though only two reads use it*: both
  reads as inlines with the index as parameter, on the extern object itself (98.0% -> 99.7%); a
  pointer local for that element, or a cast view for that element alone, gives the same code. A
  cast view for BOTH elements costs two instructions (95.3%).
- *Two constants / registers off in the middle of a long block copy*: they came from the code
  after the copy (what is live in s0), not from the copy. Fix the tail first.

**Promotion list** (replaces Part A's "nothing can be promoted alone")

- The whole unit goes in: `tu_0028AFD0,c,0x28AFD0-0x28CC60,,,` right after the row `tu_00289F90`; no
  data ranges.
- Both functions stay global: func_0028C210's callers are in StateBattle, tu_0027C110 and
  tu_00327170.
- The file includes `tu_00103060.h` (the pads), still not types.h or sugoroku.h (Part A).

**Check:** `tools/verify.sh staging/tu_0028AFD0.c` -> 2/2 match, order OK, VERIFY PASS.

**For the next review:** tu_0028AFD0 is ready for the real-build agent. It is a staging file, not a
fix file, so the "take every fix file" rule of item 313 does not find it.

## Part D - tu_00217F50: func_00217F50, func_002181C0

**Summary.** New staging file `staging/tu_00217F50.c`; both functions of the row **MATCH**, so the
unit is complete. The parked file `staging/nonmatching/tu_00217F50/func_00217F50.c` (15.0%) is deleted.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_00217F50 | 0x217F50 | 0x270 | 5 (two variants files) | the tag words through one pointer assigned three times; the 1.0f words read back from float locals; a counter of its own for the second loop |
| func_002181C0 | 0x2181C0 | 0x390 | 5 (one variants file) | packet steps through inline returns, vu0.h helpers; the mode test as an if / return inline used in one `||` |

func_00217F50: 15.0% (parked) -> 43.1% (first two points) -> 39.9% (two float locals instead of
one: the frame slots right, the registers rotated) -> MATCH (counter `j`). func_002181C0: 89.9% (first
draft) -> 98.2% (order of the locals, `w4` for the strip's DMA tag) -> MATCH.
Models: tu_0034A6A0.c (func_0034A9B0, func_0034AB30) and effect.c (func_001D2CD0).

**New idioms**

- *A float constant's bits made before everything else (`lui` in a delay slot), then
  `dsll32; dsra32` before the loop that stores them, beside a plain `lui` of the same value*:
  float locals with an initializer, stored through the read-back, `f32 s = 1.0f; ...
  w[0] = *(u32 *)&s;`. The plain `lui` is the constant written as a word (0x3F800000). The frame
  slots of the other locals show how many such locals there are (func_00217F50).
- *All registers of a function with two loops rotated by one, `regwhatif` says one value of ours is
  two in the original*: a second counter for the second loop; the declaration order did not matter
  (39.9% -> MATCH; all 24 orders tried match). Explicit pointers in place of `[j]` do not (55.6% at best).
- *`if (x == 2 || x == 3) return;` where the original tests both values apart and keeps the second as
  `bne; nop; b epilogue+4; ld ra`*: written out it becomes one range test, as two ifs the second
  merges into a `beq`. Matches with the compare in an inline that ends in `return 1; } return 0;`
  (`return x == k;` gives the range test again), or with an assignment in the second operand.

**Unit boundary.** Row 0x217F50-0x218550 kept (own .data and .bss rows, as batch 270 says).

**Promotion list**

- `config/units.csv`: `tu_00217F50,c,0x217F50-0x218550,,,` right after the row `tu_00217CC0`. No data
  range: the tables D_00369490 / D_003696C0 / D_00369750 (.data 0x369490-0x3697E0, read only here)
  stay extern. The range in batch 270's row is only for a version that defines them.
- Linkage: both stay global (effect.c calls them and declares both `void (void)`).
- `void func_00342260(int side, QVec *out);` is a local prototype here and in tu_00342260.c, which
  defines it: move it to `tu_00342260.h` (already included). effect.c's packet inline `pk_w2`, tu_0034A6A0.c's
  `t34a_w2` and `t217_w2` here are the same body: a candidate for one shared inline.

**Leads for others.** None checked. A parked function with an unexplained `dsll32; dsra32` of a constant, or
with a second early-return test kept, is worth one run with the idioms above.

**For the next review:** nothing.

**Check:** `tools/verify.sh staging/tu_00217F50.c`, run by the commit script; `mwcc_try.py --data`
against the live `include/`: 2/2 MATCH, no data item.

## Part C - tu_0024A750: func_0024AAE0

**Summary.** func_0024AAE0 (0x1490, 1316 instructions, the next action id of a character from its buttons and its
current action) **MATCH**, first session, never tried before. `staging/tu_0024A750.c` is complete: 2/2.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_0024AAE0 | 0x24AAE0 | 0x1490 | 5 (one a variants file of 7) | written from the asm with the twin's types (func_0024C240) and one inline per 0 / 1 test; then the points below |

Scores: 94.8% (first draft) -> 98.2% -> 99.2% -> 99.8% (volatile abs.s) -> MATCH (the angle difference inside the inline).

**What closed the misses** (new idioms, symptom first)

- *A call with no `a0` set although the callee takes the character (`jal X` with the last result's `andi` in the delay
  slot)*: the source calls it without an argument, `int func_0029D340();` and `func_0029D340()`.
- *`sub.s f1, f1, f2` where ours has the two loads' registers swapped, the result clamped by an angle-wrap inline*: the
  subtraction belongs inside the inline (`t24a_angle(a, b) { a -= b; ... }`); a local for the second operand also matches.
  `wrap(a - b)`, a local for the result or for both operands do not.
- *`slti at, v0, 6; bnez at` where ours has `slti v0, v0, 6; bnez v0`*: `x > 5`, not `x >= 6`.
- *`daddiu v0, zero, 0x3E` for the default of a u8 inline, ours `addiu`*: `if (p) { return p->x; } return 0x3E;`, not `?:`.
- *`lw rX, 0x30(mv)` in the delay slot of a later test, ours loads it at the top of the inline*: the local is declared
  inside the first `if`, not at the top of the function.
- *`andi v1, id; ... sll v1, v1, 5; addu v0, v0, v1; lw 0x14(v0)` where ours takes other registers*: the record's address
  in a local first (`Act *n = &t[id]; Atk *t = n->f14;`).
- *`abs.s` before the constant's `lui`* (known): the volatile form; func_0024A750 matches with it too.

**Corrected:** the file's header said "kinds >= 0x3C". By tu_00151020.c's act_pick both units are for kinds < 0x3C:
func_0024C240 when the current action has flag 0x8000000, func_0024AAE0 when it has not.

**Promotion list** (replaces Part L's in `docs/notes/batch334.md`)

- The whole unit goes in: `tu_0024A750,c,0x24A750-0x24BF70,,,` between the rows tu_0024A2C0 and tu_0024BF70.
- Data columns empty: D_00389C98 (`.rodata`, 8 bytes, only func_0024AAE0) stays in asm, `extern const u16 []` (without a
  size: with one it would be reached gp-relative).
- func_0024A750 is `static` in the file now (only caller: func_0024AAE0; it matches both ways). func_0024AAE0 stays global
  (caller: tu_00151020 func_0015C240).
- Prototypes: tu_00151020.c declares `int func_0024AAE0(Chara *, int *, int)`, the definition returns `u16`. Not
  tried there (`src/`): keep the local view if the callers change.
- No header move needed. New includes in the file: vu0.h, macros.h, effect.h, tu_0024A2C0.h.

**Check:** `tools/verify.sh staging/tu_0024A750.c` -> 2/2 match, VERIFY PASS; `mwcc_try.py --data`: no data item.

**For the next review:** tu_0024A750 is ready for the real-build agent (a staging file, not a fix file, like
tu_0028AFD0).

## Part E - tu_00236970: func_002391A0

**Summary.** func_002391A0 (0x2C0, one step along a route, was 97.1%) **MATCH** (fix file), with `#pragma opt_dead_assignments off`.
With it tu_00236970 has no asm function left.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_002391A0 | 0x2391A0 | 0x2C0 | 16 variants runs (about 61,000 versions, 42,000 of them random) | one variable for st.cell and then for the new r->cur, kept real by a dead test after the join, the pragma, st.e read first |

Check: `tools/check_fixes.py staging/fixes/tu_00236970__func_002391A0.c` -> MATCH 173/173, unit 37/37, data OK.

**How far to trust the source.** The bytes match, the meaning is the original's, but `if (v) { v = 0; }` does nothing and
is there only for the registers. The original source may have had something else that the compiler dropped late. No form
without the pragma matched: twelve spellings of the last statements were run plain and with each single pragma of the
sweep, and only `opt_dead_assignments off` matched (five of the twelve). The fix file's comment says so.

**Why the earlier forms could not work** (PCode stages, `regwhatif.py --keep`). The old cell is loaded before the store of
r->cur and st.cell after it, so their load temporaries are always numbered in that order, and the later one takes v0.
Types, casts, `const`, `__restrict__`, inlines, blocks, loops and gotos change nothing: inside one block the copy into a named
local is always propagated away. The original's registers need st.cell in a variable that stays real.

### Idioms (Part E)

- `[regs]` two load temporaries of one block in v0 / v1, the original the other way round, `regwhatif.py`: "number A after B",
  every named local propagated away -> make B a variable with **two definitions that reach a common later use**: assign it again
  in the next test (`a != v || (v = (u32)p->x, v == (u32)p->y)`) and put a dead test of it behind the join
  (`if (v) { v = 0; }`), with `#pragma opt_dead_assignments off`. The load then goes straight into the variable, which is
  numbered below all temporaries; the back end drops the empty branch only after the registers are given out. The second
  value must be one the original has in the same register (func_002391A0).
- The same with only one definition: the dead test keeps the value alive through the block between, and it takes a0 (98.8%).
- `opt_dead_assignments off` also keeps a named local's place: `ne = st.e;` before the other load decides which of the two is
  numbered first (without the pragma it is folded into the store).
- Method: 6000 random versions a run (dead statements at random places, pragmas) take about 20 s; what the best ones had in
  common named the mechanism. Look at the diff before trusting a score: some 98.8% versions had lost a load.

### Leads for others (Part E)

- Parked functions at 97% and up with a two-register swap inside one block and a "renumber" verdict: this form (not tried on
  any other function).

### For the next review

- The leads list of the queue was not gone through line by line: the match came from the `opt_dead_assignments` lead first.
