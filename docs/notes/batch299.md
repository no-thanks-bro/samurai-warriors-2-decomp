# Batch 299 - three tool fixes, then fresh functions (real build)

## Part A

### Summary

Standing line 3: study 310's two fix files put in, **+2 functions, 2056 bytes**: func_001D34B0 (tu_001D34B0,
0x238, 142 / 142; the unit is complete, 8 / 8) and func_0034CC10 (tu_0034B300, 0x5D0, 372 / 372). Then the three
tool steps of the item. No function was decompiled in this part.

By hand at the apply: the unit's fuller comment on func_001D34B0 replaces the tool's sentence above the tag;
t34b_rx, t34b_ry and T34BPad (no user left) removed; two "asm" remarks at the prototypes (tu_00167600.c, types.h).
`staging/improved/` was empty; no header lines for parked files were waiting. Study 310's three idioms and its
correction of the rebuild entry are in the guide.

### 1. `tools/check_fixes.py --apply`: the comment below the header

The cause was in `tools/apply_variant.py` (`strip_lead_comments`): every comment block at the top went. Now the
first block is the header, and a later one stays when a code line follows it directly, unless it opens with the
function's name or `batch N`, or says PARKED (older headers, run logs).

Tests:
- old against new split over the 160 fix files that were ever deleted from `staging/fixes/` (from git), the two
  of today and all parked files: 27 fix files would have kept a comment that was lost, among them the ones of
  batch 293 Part E and batch 295 Part D. Read through: no old header is kept in a fix file. 17 parked files keep one
  (all but func_001A0380 / func_001A0580's "context of batch 268" line describe the code below them).
- today's apply: `/* the lower of a and b */` below func_001D34B0's header is in the unit.
- second change, needed by the first: an item the unit already has ("dup") takes its own comment with it; a
  comment over a list of externs / macros stays while a line of the list is left. Run on three old fix files
  against today's units: no comment without its code is left.

Not covered: a comment separated from its code by a blank line still counts as header.

### 2. `tools/card.py`, `tools/m2c.py`

- "same unit" also takes a function when the card's function has exactly two callees and both are shared. Test
  func_001B75D0 (batch 304 Part A): func_001B97C0 is named now, and func_001BDA90.
- "nearest parked in the unit": the parked functions of the unit by the edit distance over branches, calls (by
  target) and returns; up to two at 0.50 or more, else the best one's name and value. Test func_0026F750 against
  func_0026EBA0 (batch 295 Part A; matched since, so measured directly): 0.85, opcodes 0.76.
- m2c refused a context with a K&R definition. `tools/m2c.py` rewrites those headers as prototypes in the context
  only. Test: the three definitions there are (func_0017A530, func_001FDAA0, func_0030D170) come out right, and
  the three functions still asm in MotionManager get a draft.

### 3. `tools/regwhatif.py --passes [N=M ...]`

Prints, per class with a differing register, each pass with the stuck and the pushed values and their neighbours
left, then the values in the order of colouring with ours -> the original's register and where they are set. The
trace is checked against the model's own stack before it is printed. `N=M` (float class `fN=fM`) moves value N after M.

Test: func_001A3FA0 (parked, 95.3%) with `--passes 46=48`: 72 of 72 compared values have the original's register
(69 before), the same move the verdict names. func_00280960, func_00285670 and func_001E3290: the trace without moves.
Not repeated on batch 306's own case (func_0027C110 has matched since).

### Models for Parts B-D (the new card lines)

- func_00287030: no same-unit model; nearest parked func_00280960 (0.47).
- func_00281420: same unit func_00283830 (5 shared callees, same caller), func_00284BE0, func_0027F780; nearest
  parked func_00288190 (0.52).
- func_00264A70: none by callees; nearest parked func_00267350 (0.47). Item 297 Part D's models stand.

### For the next review

- Part D's "same unit" line is empty (func_00264A70 shares no callee or caller with a matched function).
- The verdict of regwhatif with "one move works" (func_001A3FA0, func_001A72A0, func_001166C0, func_001E3290) is a list of
  parked functions with a named numbering; seen on a sample of 46 parked files, not on all.

## Part B

### Summary

func_00287030 (tu_0027C110, 0x5E0, 374 insns) **MATCH**, +1 function, 1504 bytes. It enters the board game: back from a
battle (mode 0xD) it shows the pieces and the squares' markers again and goes on with the event state; else it clears
the event bytes and puts the camera on the current player's square. No data range; it stays global (its address is in
data at 0x37461C).

| step | score |
| --- | --- |
| first draft from the unit's inlines (t27_cellpos for the three positions) | 69.3% |
| x and z of a cell through the same index type, in the loop and in the last position (the middle one keeps int / u32) | 81.6% |
| the first stack vector declared before `rank`, the other after it | 84.0% |
| the last position through a pointer local; the loop bound written first (`count() > i`) | 91.2% |
| the bound under `opt_rebuildconditionals off` (the right branches, but the z select gets the pragma's padding too) | 98.9% |
| no pragma, the bound through an enum-typed local (ModelSugo6.c's sg_sq_count) | MATCH* |
| D_005BE129 stored before D_005BE128 (the `LABELS:` line) | MATCH |

About 11 variants files, one over the item's ten runs. At 98.9% neither 30 spellings of the bound (each with and without the pragma), 19 of the loop body nor
the pragma sweep (57) helped; the stages (`regwhatif.py --keep`) with and without the pragma did: `p2alignl` at the z
select's labels only with it.

### New idioms (in the guide)

Three entries at the end of docs/guide/idioms.md, one index line each: the enum bound instead of the pragma, the shared cell
address, the pointer local for a named vector.

### What changed outside the function

T27Blk now names the pieces' and squares' pointers (T27ObjB, T27ObjC), T27Ps has f1C0; new externs D_005BE12D, D_005BE132 ..
D_005BE134, D_005C1560, D_005C1817, D_005C1818, D_0038D300. The unit's other 89 C functions match, its data is OK, the
five parked files keep their scores.

### What remains in the unit

func_00281420 (Part C) and func_00281FD0, no parked file; parked: func_00280520, func_00280960, func_00284FB0,
func_00285670, func_00288190.

### For the next review

- The store order 126, 125, 129, 128 in the event-byte reset is what gives the original's code; the source may have
  been written otherwise.
- The three new idioms were not tried on the parked functions. The cell-address one is cheap where a parked diff shows
  the cell of x and z computed once in one version and twice in the other.

## Part C

### Summary

func_00281420 (tu_0027C110, 0xA60, 663 insns) **MATCH**, +1 function, 2656 bytes. A player stands on another player's
square: he pays half its price (steps 1 and 2); with money below 0 he sells a square (steps 4 to 7) and is checked
again, or is out of the game when he has none left. It is static now (its only caller is
func_00285EF0 of the same unit).

| step | score |
| --- | --- |
| first draft from func_00280FB0 / func_00283830's forms (t27_trigw, T27_CLAMP, t27_look), 64 versions | 95.5% |
| the player's square read a second time through an enum (or u32) index for the camera | MATCH |

Runs: 2 variants files (64 and 7 versions). What the first file decided:
- the button: t27_trigw (u32 index), not t27_trig (u8: 9 points worse). The item's lead (t27_oktrig) was not needed: the
  asm has the xori / sltiu form of types.h's padn_ok, not the branches of t27_ok;
- the flag b5 of D_005C1815 through a setter inline (`andi v1, zero, 1` stays for a constant 0); on: the flag before the
  timer, off: the timer before the flag;
- half the price in a local before the call that builds the player's name.

### New idioms

None. The camera miss is the known "a record's address made again" entry (index cast to an enum).

### What changed outside the function

- `.rodata` of the unit now starts at 0x38C320 (was 0x38C3A0): the jump table of this function, then func_00281FD0's at
  0x38C340, which comes from its asm.
- func_002E72F0 / func_002E7A60 are declared in ModelSugo6.h (three local copies gone); new header tu_00289490.h
  (func_002898A0). T27_MONEY moved up to T27_CLAMP.
- `tools/harness_all.py`: 238 units, 0 bad; the unit 91 / 91.

### What remains in the unit

func_00281FD0 (no parked file, no item yet); parked: func_00280520, func_00280960, func_00284FB0, func_00285670,
func_00288190.

### For the next review

- func_00281FD0 (called for square kinds 3 and 5) uses the same two messages D_003964A8 / D_003964AC, so its steps
  probably include this function's: take func_00281420 as its model (T27_PAY, t27_b5, the sell steps).
- `tools/check_parked.sh --unit U` without file names runs every parked file against U (163 false BROKEN lines); give
  it the unit's directory instead.

## Part D

### Summary

func_00264A70 (tu_00260250, 0x1160, 1109 insns) **MATCH**, +1 function, 4448 bytes. It draws player k's part of the HUD each
frame, at func_00262770's place: the mount's life bar, the musou and life bars, the quarter disc that fills with the
experience, the item row and the musou stock icons. No data range or shared header changed; it stays global (func_00204790
of tu_001FEBA0 calls it).

The lead of batch 297 (func_00262770's T260_ARC) fits the disc; the rest is the form of the parked func_00267350, the same
draw at the other place - the card does not show it (0.47, below its 0.50 line).

| step | score |
| --- | --- |
| first draft: the parked sibling's bars, T260_ARC without the texture, T260_SY constants from the asm | 88.9% |
| max.s / min.s in one asm block, vu0Micro10, the player's record read before the HUD record's address | 94.2% |
| the two life tests through u8 inlines; `lim` computed after `pos.z`, `pos.w` and `n = 0` | 95.9% |
| declaration order of l, h, q, i, num (one sweep) | 99.1% |
| the full-life test through an int local | 99.2% |
| the experience difference through an inline that returns the entry's address | MATCH |

Runs: 11 variants files (8, 16, 64, 35, 120, 2, 120, 42, 6, 8 and 34 versions), one over the item's ten. The first sweep of the
declaration order was printed without its scores and had to be run again.

### New idioms (in the guide)

Three entries at the end of docs/guide/idioms.md, one index line each: a test in a u8 inline, two table entries through a pointer inline,
the first loaded operand in an int local.

### What changed outside the function

- The types T260Life, T260E, T260GsPl, T260Gs, T260Tbl and the macros T260_GS, T260_Y8, T260_Y8D stand in the unit now; the parked
  func_00267350.c lost its own copies and keeps its 87.6%.
- The stale `asm` mark at func_00264A70's prototype in tu_001FEBA0.c is gone.

### What remains in the unit

func_00267350, parked at 87.6%, not tried here (parked functions are not retried). Its header names the lead.

### For the next review

- func_00267350 (0xCE0) is worth a part: func_00264A70 is its twin and is C now. Item (2) of what its header lists as left
  (`slt v1` against `slt at` in the life tests) is the difference the u8 inlines closed here.
- `tools/card.py`: "nearest parked in the unit" named func_00267350 only as "best 0.47"; a parked sibling that shares most
  callees (6 of 7 here) is a model whatever its branches are.
