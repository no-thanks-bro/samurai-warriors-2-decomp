# Batch 149 (real build): tu_001A1EB0 and tu_002413E0 promoted

Queue item 149.

## Summary

- **Step 1**: `staging/tu_001A1EB0.c` (batch 148) promoted as the C unit
  **tu_001A1EB0 = 0x1A1EB0-0x1A7980** (start kept, as the main session decided; the
  tu_001A1CA0 join was **NOT TAKEN**: no function of either part needed the other above it).
  `config/units.csv` row `tu_001A1EB0,c,0x1A1EB0-0x1A7980,0x377BC0-0x377C00,,` between
  sc_ubase and cmnparts (rodata = the jump table of func_001A3880, `tools/rodata_range.py
  --staging`). Six parked files moved to `nonmatching/tu_001A1EB0/` (their `Check:` lines
  now name `src/`), the placeholders got NON-MATCHING comments.
- **Flags4E18F0** (types.h): `rest : 3` became `f5 : 2; b7 : 1`, then the byte 0x4E18F1 as
  `g0 : 2; grest : 6` and `pad[14]`. `tools/harness_all.py` (78 units, bad 0) and
  `tools/check_parked.sh` (136 OK, every score the same before and after) - so it was
  applied; **func_001A6E30 matches** with its body through the symbol D_004E18F0 (parked
  file deleted).
- **Step 2**: `staging/tu_002413E0.c` (batch 150, 41 / 41) promoted as
  **tu_002413E0 = 0x2413E0-0x243DB0**, row `tu_002413E0,c,0x2413E0-0x243DB0,,,` between
  tu_0023C8C0 and SeManager; func_002425A0 static (as staged). No data, nothing parked.
  Its idioms (batch150.md "New idioms") are in guide section 6 with tu_001A1EB0's.
- **Step 3**: tu_0023C8C0 got the rodata range **0x37C530-0x37C5F8** (set by hand: the three
  jump tables of its asm functions 0x23C9A0, 0x240230, 0x2406E0; `rodata_range.py` skips them
  because the file map's guessed StatePreBattle.c .rodata row 0x37C060-0x389368 runs over them,
  and offers only the four floats 0x389368-0x389378 of 0x2406E0, which stay extern / asm). The
  8 zero bytes D_0037C528 before the first table are the 16-byte alignment after DistantView's
  range (no users). Builds sha1 OK. func_00240230 templated: parked 82.2%.
- Builds: rows alone sha1 OK, 37.757% (2591, unchanged); both units promoted sha1 OK,
  38.506% (2674); with 0x1A6E30 38.521% (2675); with 0x1A6900 **38.552% (2676)**; with the
  tu_0023C8C0 range sha1 OK (same %).

## Step 1 leftovers: tu_001A1EB0's functions of 0x200-0x400 (templates, smallest first)

| function | size | runs | result | what decided it |
|---|---|---|---|---|
| 0x1A3FA0 | 0x2B0 | 8 | parked 95.3% | see below |
| 0x1A6900 | 0x2B0 | 3 | **MATCH** | stage-open macro: bytes through direct GameState members, the first id through `D_00378680[0x1400 + k * 0xE]`, ONE local `c` reused for all seven stages (a block-local c per stage swaps c and the constant 2) |
| 0x1A52A0 | 0x2D0 | 8 | parked 77.5% | see below |
| 0x1A6FD0 | 0x2D0 | 6 | parked 28.0% (65.0% with `optimizecontrolflow off`) | the save copy of the board block; see below |
| 0x1A72A0 | 0x2D0 | 6 | parked 73.3% (`optimizecontrolflow off`, in the file) | the restore, the inverse of 0x1A6FD0, same misses |
| 0x1A63F0 | 0x340 | 8 | parked 71.5% (77.6% `treetransformation off`) | character set-up; see below |

Not reached: 0x1A60E0 (0x310), 0x1A3C40 (0x360), 0x1A4AD0 (0x360), 0x1A4460 (0x3A0).

### Parked details

- **0x1A3FA0** (95.3%): matched with the enum counter `T1AStg`, the inline `t1a_open_r`
  (`int r = 0; switch ... r = 1; return r;`), direct members `D_004DEAB0.f2548[k][3]`,
  `t1a_find3(u8 *row, int c, u8 last)` called `(row, c, c)`, and an **int** return (`return ok;`:
  the flag stays in v0; it was declared void). Left: the TBL base and the row registers (t1 / t2)
  are swapped. Tried: a T1ATbl local, other row expressions, an inline body, declaration orders,
  the pragma sweep.
- **0x1A52A0** (77.5%): one local record `T1ASave2 { T1APads pads; T1ASndB b; }` (bits at 0x84
  as the original; two locals put them at 0x8C), the pads through `*(T1APads
  *)&D_004DEAB0.pad2E16[6]`, the externs D_004E18F2 / F4 u8 and F5 / F6 s8, the save order b0, b1,
  b2, g0, f3, f5; the restore half matches. Left: in the save half the original issues each
  global load after the previous store into the record (strict memory order); ours batches them.
- **0x1A6FD0** (28.0%, 65.0% with `optimizecontrolflow off`): new types `T1ABuf` (0x82C, the save
  buffer at GS + 0x3080 = D_004E1B30) and `T1ABd` (0xA60 at GS + 0x2E4C = D_004E18FC) in T1AGs.
  The byte loops' bodies are exact once the buffer pointer is `&GS->bd.buf` (GS-based: strict
  load / store alternation). Left: the loop remainders (the original adds GS + i and keeps 0x25AA
  in the displacement; D_004E186E folded into %lo for the second), the order of the five bytes
  D_004E1889..188D (89, 8A, 8C, 8D, 8B), the player loop's k kept as a counter (ours a pointer
  IV; k as u32 / enum did not stop it). `D_004E18F8` must be an array extern (a scalar u32 is
  put in .sdata, gp-relative).
- **0x1A72A0** (73.3% with the pragma): same causes as 0x1A6FD0, plus the head's nop delay slot.
- **0x1A63F0** (71.5%): the prologue (six saved registers) is exact once the bonus loop reads
  `D_00378680[0x1554 + c * 0x20 + k]` as bytes (TBL->crow[c] is CSE'd with the stats row: 16.6%).
  Left: the stats / exp / lv stores go through the register saved over the clear call
  (GS + c * 0xEC) in the original, ours recomputes it; the item copies' base (the original rebuilds
  GS + c * 0xEC and adds 0x2C; the direct member `D_004DEAB0.chara[c].r[k]` folds 0x2C into %lo,
  the cast view is CSE'd with the stats stores: 30%).

## Step 3: tu_0023C8C0

| function | size | runs | result |
|---|---|---|---|
| 0x240230 | 0x490 | 9 | parked 82.2% (pragma sweep: nothing better) |
| 0x2406E0 | 0x490 | 0 | not started: it is the menu's **draw** (GS packets via func_001051D0 / 105490, two switches on the same page word D_0059AA50, the floats D_00389368..74), not a sibling of 0x240230 (the update) to stamp |

0x240230: exact after `int p = 5;` as the first declaration (the `li a0, 5` in the first delay
slot is shared with `func_00322ED0(5)`), the 1-or-8 tests as an inline `if (..) return 1; return
0;` and types.h `ready_4E5BCE()`. Left: the save-request switch's default (`b; li v0, 1` joining
the case-0 return; ours copies a CSE'd 1 and adds a branch block; ifs instead: 80.1%) and the
registers of the player-1 block (s in v1, the constant 1 in a1).

## For the next review

- 0x1A3FA0's last miss is a pure register-numbering pair (TBL base vs row) - a candidate for
  a permuter-style declaration sweep, or leave it.
- 0x1A52A0 / 0x1A6FD0 / 0x1A72A0 share one class: the original keeps strict memory order (or
  GS-relative addressing) where ours schedules freely. A fresh look at how the source pointer is
  spelled may move all three at once.
- Next for tu_001A1EB0 (queue 152 step 2 or later): 0x1A60E0 (0x310, with the tables at
  0x377C00-0x377D10 - the unit's rodata range must be widened with its C), 0x1A3C40, 0x1A4AD0,
  0x1A4460.
- tu_0023C8C0: with the jump-table range in place, 0x23C9A0 (the big one, jtbl_0037C530) and
  0x2406E0 can be templated; 0x2406E0's floats D_00389368..74 stay externs.
