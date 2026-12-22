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
