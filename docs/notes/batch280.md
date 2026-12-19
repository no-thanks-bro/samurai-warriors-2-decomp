# Batch 280 (harness only): rows of large functions (queue item 280)

## Summary

Four asm rows with ten functions, seven of them 0x400 bytes or more, none in
config/units.csv. They are two source files: `staging/tu_0019E2E0.c` (the rows tu_0019E2E0,
tu_0019F230, tu_001A0380 and tu_001A0B20, 0x19E2E0-0x1A1CA0) and `staging/tu_00337D30.c`
(the row tu_00337D30, 0x337D30-0x339C10).

- 5 functions match: func_001A1B40, func_0019EFC0, func_0019E2E0 (0x4F0), func_00337D30,
  func_00337ED0 (0xA40).
- 3 are parked: func_0019E7D0 95.7%, func_00338910 99.5%, func_00339300 99.5%.
- The two giants func_0019F230 (0x1150) and func_001A0B20 (0x1020) stay placeholders. They
  are each other's twins (character / officer level-up) and neither is in C, so there is no
  twin to start from.
- The row tu_001A0380 (batch 268's staging/tu_001A0380.c, two parked functions) lies in the
  middle of the first file. Its two functions are placeholders here that point to batch 268's
  parked files. I did not touch them.

Every large function was written as a template (tools/gen_variants.py), with at most five
runs each. Each parked one also had the full pragma sweep (tools/pragma_variants.py
`--set all`, 58 versions each, no gain). The loop guard check (`tools/loop_guards.py --unit`)
found no constant-init guard in any of the four rows. Both staging files were checked against
the live include/ (`--data`: 3/3 and 2/2, data OK). The parked files were re-checked the same
way.

## Per-function table

| function | size | runs | result | what decided it |
|---|---|---|---|---|
| func_001A1B40 | 0x160 | 2 | MATCH | no record pointer; the clamp as `u64 e = (u64)exp + n; if (e > 99999) e = 99999;` (`e >= 100000`: 73.3%) |
| func_00337D30 | 0x1A0 | 2 | MATCH | the vibration switch as an enum local set in if / else; the pad flag through `T103Flags *fl = &D_0043FA00[pad].fl`, stored as `fl->b3 = v ? 1 : 0` (`v != 0`: 97.0%) |
| func_0019EFC0 | 0x270 | 1 | MATCH | written from func_0019E2E0's shape |
| func_0019E2E0 | 0x4F0 | 4 | MATCH | no player-record pointer (95.9%); the call result in an `s16 v` local (99.7%); the product in a local first, `u32 m = byte * rate; m += v;` (the addu operand order) |
| func_0019E7D0 | 0x7F0 | 4 + sweep | 95.7% | see Parked |
| func_00339300 | 0x910 | 5 + sweep | 99.5% | see Parked |
| func_00338910 | 0x9F0 | 5 + sweep | 99.5% | see Parked |
| func_00337ED0 | 0xA40 | 2 | MATCH | `0 == bit` for the original's `xor; sltiu`; in step 5 the price stored before the step (the other order: 97.9%); the local table `int tbl[5] = {0, 4, 1, 2, 3}` (.data, copied through lwc1 / swc1) |
| func_0019F230 | 0x1150 | - | placeholder | giant, no twin in C |
| func_001A0B20 | 0x1020 | - | placeholder | giant, no twin in C |

## Parked

- `staging/nonmatching/tu_0019E2E0/func_0019E7D0.c`, 95.7%. This is the officer's twin of
  tu_0019D020.c's func_0019DA50. Inside the branch, the original reads the item byte again and
  recomputes its whole address. Ours keeps the byte or reloads it from the test's address. The
  file lists what was tried.
- `staging/nonmatching/tu_00337D30/func_00339300.c`, 99.5% (4 bad), and
  `staging/nonmatching/tu_00337D30/func_00338910.c`, 99.5% (4 bad). Both have the same miss.
  The source is `m = D_005C1228[0] + money; money = CLAMP(m); D_005C1228[0] = 0;`. Ours
  schedules the `lui` of D_005C1228 at the top of the clamp's join block, before the money
  store. The original stores first, so its delay-slot filler puts the store into the
  then-branch's `b` (`b; sw` against our `b; nop`).
  - The likely cause: in the original, the money store and the `sh` of D_005C1228 are not
    known to be separate, so they keep source order. Ours knows they are separate.
  - Tried: the clamp as an if / else, which gives the right join but puts -99999 in another
    register; D_005C1228 as a scalar or as a member of the board block at 0x30E8 (its address
    is then kept in a register); a volatile store; the money through an int pointer.
  - A lead for a study: find a declaration of D_005C1228 or of the record that makes the two
    stores may-alias without changing the loads.

## New idioms (for guide §6 at the promotion)

- **A call's result into a local before an add with a member** (`add = func(); m = add +
  rec->money;`). Written inline, MWCC computes the record's address before the call (85%
  against 99.5% in func_00339300).
- **The source order of two independent stores still counts.** The original's `sh price; sb
  step` came from price-then-step in the source, and the scheduler interleaved the address
  work (func_00337ED0).
- **A bool into a bitfield:** `fl->b3 = v ? 1 : 0` gives `sltu` in the register the original
  uses, where `= v != 0` does not (func_00337D30). For `!bit` into a bitfield, `0 == bit`
  gives `xor; sltiu` (func_00337ED0).
- **Pad values from padn_trig() go into int locals.** u16 locals add `andi 0xFFFF` before the
  tests. When two cases of a switch use them, block-scoped locals per case take the
  original's registers (func_00338910 case 4: 98.6% with function-scoped locals).
- **Small structs go gp-relative.** A struct extern of 8 bytes or less is addressed through
  $gp. tu_00329680.c's turn block view must stay 0x14 bytes (T337Turn).
- **A u16 money add with `daddu`:** `u64 g = (u16)x; g += D_005C1228[0]; D_005C1228[0] =
  MIN(g, 0xFFFF);`. The same applies to D_004E2FD8 + 1 (`daddiu`).
- **An argument register the original never sets** (func_00280960's second argument in
  step 5 / 8) is the function's own parameter still in a1: pass `k`.

## Promotion list: staging/tu_0019E2E0.c

- units.csv row: `tu_0019E2E0,c,0x19E2E0-0x1A1CA0,,,`, placed after tu_0019D020 (or tu_0019AD10,
  whichever row ends at 0x19E2E0). It replaces the rows tu_0019E2E0, tu_0019F230, tu_001A0380 and
  tu_001A0B20 of the file map, and staging/tu_001A0380.c (batch 268) goes away. Its two parked
  files stay in staging/nonmatching/tu_001A0380/ and move to nonmatching/tu_0019E2E0/ at the
  promotion. The placeholders here already point to them.
- 8 functions: 3 C (func_0019E2E0, func_0019EFC0, func_001A1B40), 3 parked (func_0019E7D0
  here; func_001A0380 and func_001A0580 batch 268's), 2 asm (func_0019F230, func_001A0B20).
- Data: the C functions use only offsets into D_00378680, another unit's table (extern). The
  rodata_range tool proposes 0x37A2BF-0x37A30F, but those labels are those offsets, not data
  of this row, so leave the .rodata column empty. The row's own .data 0x3632A0-0x3635B0
  (func_0019F230: 0x3632A0-0x363320, func_001A0B20: 0x363320-0x3635B0) and .sdata
  0x39BFA8-0x39BFE8 (func_0019F230) are used only by the two giants. They stay asm data until
  those are C. They follow tu_0019AD10's 0x363270-0x3632A0 / 0x39BF90-0x39BFA8 exactly.
- Linkage: all global (callers in StateDemo.c, StatePreBattle.c, StatePostBattle.c,
  tu_001BF8E0.c, ItemModel.c, tu_0017D360, tu_0027C110.c, tu_00329680.c).
- Prototypes:
  - func_0019E2E0 `void (int p)` (types.h); func_0019E7D0 `void (int p, int b)`; func_0019EFC0
    `void (int p)`. StatePreBattle.c's local copies agree.
  - func_001A0B20 `void (int p, u8 lv)` (the entry `andi`; only func_001A1B40 calls it).
  - The officer stat functions func_001A5D60 .. func_001A6070 (`int (int i)`, tu_001A1EB0.c)
    are declared locally. They could move to tu_001A1EB0.h.
- **Callers disagree:**
  - func_001A1B40 is `int (int p, u32 n, int f)` here. StatePostBattle.c has `int n`. The
    u32 is what matched (`(u64)exp + n` must zero-extend), so take u32 at the promotion.
  - func_0019F230 is `void (int c, int n, int x)` in tu_0027C110.c and tu_00329680.c. Batch
    268's staging/tu_001A0380.c has `int (int ch, int lv, int f)`. It is still asm; decide it
    when it is written.

## Promotion list: staging/tu_00337D30.c

- units.csv row: `tu_00337D30,c,0x337D30-0x339C10,0x399400-0x399470,0x36E7C0-0x36E7E0,`,
  placed after tu_00332E20 and before batch 264's event-mode rows (tu_00339C10).
- 4 functions: 2 C (func_00337D30, func_00337ED0), 2 parked (func_00338910, func_00339300).
- Data:
  - .data 0x36E7C0-0x36E7E0 is func_00337ED0's local table: 0x14 bytes, then zeros up to
    tu_0033BE60's 0x36E7E0. It comes from C (`@143`, `--data` OK).
  - .rodata 0x399400-0x399470 holds the three jump tables jtbl_00399400 (C, `@335` OK),
    jtbl_00399420 and jtbl_00399450 (with the parked functions). The rodata_range tool shows
    only 0x399400-0x399420 for now, because only the first table's function is C. Until
    func_00338910 / func_00339300 are C, the column is 0x399400-0x399420 and the other two
    tables stay asm data. 0x399470 is batch 264's jtbl_00399470 (tu_0033AAC0).
- Linkage: func_00337ED0, func_00338910 and func_00339300 are global (tu_00329680.c's
  func_00329680 declares them `int (int j, int k)`, as here). func_00337D30 is called only by
  func_00337ED0 and is global here.
- Prototypes: func_0033E6E0 `int (int j, int k)` (tu_0033BE60.c), func_0028A5F0 `void (int a,
  int k)` and func_0028A7F0 `int (void)` (tu_00289F90.c), func_00297810 / 0x297830 / 0x297890 /
  0x2978F0 / func_00299BF0 (PartsSugo6.c), func_002E87B0 / 0x2E8A80 / 0x2E8010 (ModelSugo6.c),
  func_002879C0 (tu_0027C110.c), func_00280520 / func_00280960 (tu_0027C110, as
  tu_00329680.c). All are declared locally and agree with their units.
- Views: T337Rec / T337Game are tu_00329680.c's T329Pl / T329Game (plus f04, col, f2C and the
  squares). T337Gs adds the game-state players' f43 and f44 (b1 = computer player). The board
  UI mode macro T337_MODE is tu_00327170.c's three statements. These views could move to
  sugoroku.h together.

## Unit boundary: tu_0019E2E0

The four rows are one source file:

- Calls across the rows: func_001A1B40 (row tu_001A0B20) calls func_001A0B20, func_0019E7D0
  and func_0019EFC0 (row tu_0019E2E0). func_001A0580 (row tu_001A0380) calls func_0019E2E0
  and func_0019F230.
- The data runs on without gaps: .data 0x3632A0-0x363320 (func_0019F230 only), then
  0x363320-0x3635B0 (func_001A0B20 only), and .sdata 0x39BFA8-0x39BFE8 (func_0019F230).
- The functions share their views (tu_001A1EB0.c's T1AChr / T1AOff of the characters and
  officers, the bonus block at D_004E5BE0 + 0x98).
- Before: src/tu_0019D020.c (character growth). func_0019E7D0 is the officer's twin of its
  func_0019DA50, written the same way. These rows may even continue that file (a join for the
  main session to weigh; tu_0019D020's data row would have to end where this one starts).
  After: tu_001A1CA0 (batch 268, its own row).

## Unit boundary: tu_00337D30

- One row, one file. The four functions are the board game's battle hand-over:
  func_00337ED0 calls func_00337D30 twice per player, and tu_00329680.c's func_00329680
  calls the three set-ups.
- Before: src/tu_00332E20.c, whose .rodata D_003993F8 (func_00337D00's pointer) ends at
  0x399400. After: batch 264's event-mode rows (tu_00339C10 ...). Batch 264's notes say they
  are not part of this one, and the code agrees: the event modes use their own block, not
  D_005BE133.
- The .data 0x36E7C0-0x36E7E0 ends where tu_0033BE60's row starts.

## What remains

- func_0019F230 and func_001A0B20 (0x1150 / 0x1020) need a study batch. Write one as a
  template from the other, since they share their shape (the character and the officer
  level-up).
- The two 99.5% functions (func_00338910, func_00339300) have one shared miss (see Parked).
- func_0019E7D0 at 95.7%.

## For the next review

- Boundary / join decisions:
  - Accept tu_0019E2E0 as one file over four rows. That supersedes staging/tu_001A0380.c,
    and its parked files keep their paths until the promotion.
  - Is the file a continuation of src/tu_0019D020.c?
- func_001A1B40's `n`: u32 here against `int` in StatePostBattle.c (take u32).
- The shared D_005C1228 clamp miss in func_00338910 / func_00339300 is a candidate for a
  small study. Fixing one should fix both.
