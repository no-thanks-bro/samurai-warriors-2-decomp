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
