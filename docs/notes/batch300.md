# Batch 300 - harness-only study: fresh functions from the asm, one a part

## Part A

### Summary

func_002ED2E0 (tu_002ED2E0, 0xF70, 985 insns; never tried; the unit's last fresh function
besides the parked func_002EE2A0) written from the asm: **MATCH at the first compile** (all
four versions of the first template). Fix file: `staging/fixes/tu_002ED2E0__func_002ED2E0.c`.

Check (against the live `src/tu_002ED2E0.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py --keep scratch_b300/chk staging/fixes/tu_002ED2E0__func_002ED2E0.c
MATCH        staging/fixes/tu_002ED2E0__func_002ED2E0.c  985/985  head +36
unit tu_002ED2E0: 29/29 MATCH, data OK; new data items: .rodata +1 (the unit's config/units.csv row may need a data range: tools/rodata_range.py tu_002ED2E0)
fix files: 1   MATCH 1
```

`mwcc_try.py --data` on the checked copy: `29/29 match`, `data OK @383 .rodata size 0x5c @
0x38f510` (the 23 words of jtbl_0038F510 equal), no `LABELS:` line, no warning.

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2ED2E0 | 0xF70 | 1 | the twin func_002CDBF0's put / at / to inlines (as `t2ed_*`), every single record at + to, the cases in block order, the row loops as `for (i ...)` with y `i * K + B`, x `B - i * K / 10`, length `i * 2 + 10` |

What the function is: the shop screen's set-up of step k (k < 23, a jump table; 7-10, 18, 19 do
nothing). First W.f1F4 (D_005D3004) = 0. Then per k the slide-in interpolators of the work block
(T2EDWork): the four l174 rows (k 0-3), the list rows row[0..7] (k 3-6, 11-14, 16), l5C / l70 /
l84 (k 0-2), l138 (k 4-6, 11-14), l14C (k 20), l160 (k 21), l1D8 (k 22); the cursor blink of
W.c0 (func_0030C190 1.0f, 0x40, 0x40, 0, 1; k 0, 2, 3) and of W.cur[0] / cur[1] (0x26 / 0x14,
k 22); func_002CDBF0(8) and (10) (k 15), (10) (k 17); W.f1F4 = 1 (k 1).

How it got there (about 20 tool calls): `tools/case_stores.py 0x2ED2E0 --reg k0=W:0x5D2E10
--rec W.l5C=0x5C,0x14,1 ... --rec W.row=0x98,0x14,8 --rec W.l174=0x174,0x14,5 --draft --prefix
t2ed` (a register that no block uses as `--reg` makes the folded `%lo(D_005D2Exx)` stores
records) drafted every single record; the loops (which the tool prints raw) from m2c's draft;
the jump table's words give the case order (20, 21, 0, 1, 2, 3, 4/11, 5, 6/12, 13, 14, 15, 16,
17, 22). One template with two parts (y as `i * K + B` or `B + i * K`; length `i * 2 + 10` or
`10 + i * 2`): all four versions MATCH - neither spelling matters here.

### Forms that worked (one line each, for `docs/guide/index.md`)

- A slide-in loop whose x is `B - (i * K) / 10` (`mult` by 0x66666667, `sra 2`, add the sign
  bit, `subu` from a register holding B; the IV steps by K): write `B - i * K / 10` with the
  folded constant K (e.g. `-0xFA - i * 0x204 / 10`) - MWCC strength-reduces `i * K` itself;
  the length `i * 2 + 10` gives the second IV and the register copy of 10 the stores after the
  loop reuse.

### Notes for the real-build lane (fix-file step)

1. `config/units.csv`: `tu_002ED2E0,c,0x2ED2E0-0x2F3750,0x38F510-0x38F570,,` (the rodata column
   = jtbl_0038F510, 0x5C bytes + one word of padding; `tools/rodata_range.py tu_002ED2E0 --also
   func_002ED2E0` prints exactly this range, its only item `ok`, used only by this function).
   D_0038F570 ("%d") and D_0038F578 stay extern. A file with a data range from C is promoted
   alone (brief section 5).
2. Configure, then `tools/dk.sh python3 tools/check_fixes.py --apply
   staging/fixes/tu_002ED2E0__func_002ED2E0.c`. The head (the incomplete TbfBlink typedef,
   func_0030C190's and func_002CDBF0's prototypes, the three inlines) lands above the function;
   no name clashes with the unit (it has `t2ed_mine` only) or its parked func_002EE2A0.c.
3. Comments: the unit's head comment ("Status (batch 173): 28 of 30 ... 0x2ED2E0 and 0x2EE2A0
   are still asm") and `include/tu_002ED2E0.h` line 16 (`/* asm */` after func_002ED2E0's
   prototype) are stale after the fix.
4. Later header step (not in passing): the local `typedef struct TbfBlink TbfBlink;` and
   func_0030C190's prototype are copies of `include/tu_0030BFF0.h` (the unit does not include it:
   its func_0031B090 view takes `u8 a` where the header says int), func_002CDBF0's of
   `include/ScenePreBattle.h`. Linkage: func_002ED2E0 stays global (StateShop.c calls it, through
   `include/tu_002ED2E0.h`, whose `void func_002ED2E0(int k)` equals the definition).

### Unit boundary

Unchanged: tu_002ED2E0 is a C unit since batch 171 (boundary in `docs/notes/batch172.md`); the
function lies at the start of its row and uses only the unit's own .bss block (D_005D2E10) and
its own .rodata jump table.

### What remains in the unit, next

tu_002ED2E0 after the fix: 29 of 30 C; only func_002EE2A0 (parked, 91.7%, nonmatching/) is left.

### For the next review

- Nothing blocked. A second store-blast set-up with a matched twin that matched at the first
  compile (after batch 298's func_002F9D10): the recipe (case_stores `--draft` + the twin's
  inlines + the block order from the jump table) is reliable for this family; loops with a
  computed x go from m2c's draft unchanged.
- `case_stores.py` needs a `--reg` to map folded `%lo(D_X)` stores to records; any unused
  register works (`--reg k0=W:ADDR`) - a `--base W:ADDR` option would say it plainly.

## Part B

### Summary

func_001B8CB0 (tu_001B5390, 0xB10, 707 insns; never tried) written from the asm: **MATCH at the
third compile run**. Fix file: `staging/fixes/tu_001B5390__func_001B8CB0.c`.

Check (against the live `src/tu_001B5390.c` and `include/`):

```
tools/dk.sh python3 tools/check_fixes.py --keep scratch_b300b/chk staging/fixes/tu_001B5390__func_001B8CB0.c
MATCH        staging/fixes/tu_001B5390__func_001B8CB0.c  707/707  head +13
unit tu_001B5390: 41/41 MATCH, data OK
fix files: 1   MATCH 1
```

`mwcc_try.py --data` on the checked copy: `41/41 match`, no `LABELS:` line, no warning, no data
item (the function owns no data; its `switch (i)` is a compare chain, no jump table).

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x1B8CB0 | 0xB10 | 3 | the unit's func_001BABD0 for the packet switch and the font-state save / restore, tu_001A9210.c's T1A9_PX / T1A9_PY sprite words, `t = call; p = &pk->q[k]; p[3] = t`, the range test `(u32)(e->st - 4) < 4`, the locals declared `int w; int h; T1B5Win *pk;` |

What the function is: the draw of slots 0 / 1's window (func_001BEFC0 calls it; the packet by i
as in func_001BABD0, slots 0 / 1 use T1B5Win): w / h from the record - st 1 times (1 - time)
(the full size when f126 == 1), st 8 times time - at least 0x20 x 0x10, the nine-sprite frame
func_001A9210 (alpha 0x80) centred on the record's box, the packet sent (0x370); in st 2 and
4..7 the text through func_00146630 with the font callback func_001B75D0 (asm), colour e->col,
mode 5, and `&i` as the fifth argument (i lives on the stack); for i == 1 in st 5 / 6 two arrow
sprites in quads 9 / 10 below the box (textures 0x3F3A / 0x3F39, swapped in st 6; x = e->x + w / 2
-0x4C..-4 and +4..+0x4C, y = SY(e->y + h - 0x28) .. + 0x20).

How it got there (about 25 tool calls): card.py (twin func_002A9410 of SceneCharaSel gave only
the sprite-word macros; the unit's own func_001BABD0 is the real sibling) -> one template, four
versions (RNG `(u32)(st - 4) < 4` / `st >= 4 && st <= 7`; QH call result in `t` first / straight
into `p[3]`): best 91.7% `[regs]`, pk / w / h in s3 / s2 / s1 where the original has s1 / s3 / s2
(the `>= 4 && <= 7` form 91.0% `[flow]`: one more branch; the `p[3] = call` form 43%: p is live
across the call). `regwhatif.py` said "number r33 (pk) anywhere after r35 (h)": the declaration
order as a `//%%perm` part (6 versions), `w, h, pk` = MATCH.

### Forms that worked (one line each, for `docs/guide/index.md`)

- Sprite stores at `s1 + 0x2E8 .. 0x308` folded into the offsets but the two XYZ words through a
  register `addiu v0, s1, 0x2D0` made after the texture call: `t = func_00107040(..); p = (u64
  *)&pk->q[k]; p[3] = t; ...` - the pointer is assigned after the call (copy propagation folds it
  in its own block, the later blocks after the divisions use the register); `p[3] =
  func_00107040(..)` with p set first keeps p across the call (43%).
- A u8 state test `beq st, 2; addiu v1, st, -4; sltiu at, v1, 4; beqz` = `st == 2 || (u32)(st -
  4) < 4`; `st >= 4 && st <= 7` gives one more branch.
- A pointer local set in a switch at the top that the original numbers after the two int locals
  first set later (regwhatif "number r33 after r35"): declare the ints first (`int w; int h; T1B5Win
  *pk;`, `pk = NULL;` as a statement).

### Notes for the real-build lane (fix-file step)

1. No `config/` edit: the function owns no data; the unit's row stays `tu_001B5390,c,0x1B5390-0x1BF8E0,,,`.
2. `tools/dk.sh python3 tools/check_fixes.py --apply staging/fixes/tu_001B5390__func_001B8CB0.c`
   (the fix file only; it can go into an apply group with other plain fix files). The head (13
   code lines: func_001A9210's and func_001B75D0's prototypes, T1B5_PX / T1B5_PY / T1B5_QUAD)
   lands above the function; no name clash with the unit or its parked func_001BF3A0.c.
3. Later (not in passing): the two prototypes belong in the unit's lists ("functions of other
   units": func_001A9210 beside func_001A9A20; "this unit": func_001B75D0 beside func_001B70C0).
   Linkage: func_001B8CB0's only caller is func_001BEFC0 (static, same unit; `tools/refs.py`: 1
   function in 1 unit) - a static candidate for `tools/static_scan.py` after the apply, like its
   siblings func_001BABD0 / func_001BAF20 / func_001BB4A0 (the fix keeps the unit's global
   prototype; the code is the same either way). func_001B75D0 (asm) has this function as its
   only user (`tools/refs.py`), so it is a static candidate too once it is C.
4. The unit's head comment says nothing about the asm functions; after the fix tu_001B5390 has
   41 of 44 functions in C (asm: func_001B75D0, func_001BBBA0, func_001BF3A0 - parked).

### Unit boundary

Unchanged: tu_001B5390 is a C unit since batch 192 (boundary in `docs/notes/batch192.md`); the
function lies inside its row and uses only the unit's .bss block D_004E3090 and font.c's /
cmnparts.c's shared state (D_0047C0A0..B8, D_004E3070).

### What remains in the unit, next

tu_001B5390 after the fix: 41 of 44 in C. Left: func_001B75D0 (0x16E0, the font callback this
function sets - never tried; the unit's func_001B70C0 / func_001B97C0 / func_001BA1F0 /
func_001BDA90 are its matched siblings), func_001BBBA0 (asm, never tried; global, 0x1EF0) and the
parked func_001BF3A0 (nonmatching/).

### For the next review

- Nothing blocked. Third fresh function of this item matched; this one by a register-numbering
  fix that `regwhatif.py` named exactly (the declaration-order perm of three locals, 6 versions).
- `tools/card.py` ranks twins by opcode similarity across the whole build: the unit's own
  sibling (func_001BABD0, same switch, same font save / restore, same caller) was a better
  starting point than the named twin func_002A9410 (0.45). A "same unit, same caller" line in
  the card's twin list would point at it.

## Part C

### Summary

func_0027C110 (tu_0027C110, 0xAA0, 677 insns; never tried) written from the asm: **not matched
at the run cap** (10 runs): best 66.8% (293 bad) with the original's instruction count (677 / 677),
class [order] / [regs]. Saved as `staging/improved/tu_0027C110__func_0027C110.c` (variants file
against the unit, version `best`, the lead in its header). No fix file.

Check (against the live `src/tu_0027C110.c` and `include/`):

```
tools/check_parked.sh --unit tu_0027C110 staging/improved/tu_0027C110__func_0027C110.c
OK     66.8%  staging/improved/tu_0027C110__func_0027C110.c  [variants vs src/tu_0027C110.c]  header 66.8%
parked files: 1   OK 1 (MATCH 0)   BROKEN 0
```

| address | size | runs | result |
| --- | --- | --- | --- |
| 0x27C110 | 0xAA0 | 10 | PARKED 66.8% [order]/[regs], 677/677 insns: the callee-saved registers of five values and one load pair in the trig arm |

What the function is (the header has it in full): the board-game square cursor of the current
player - trig 0x10 / rep 8 / rep 4 set the cursor slot D_005BE129 and the square D_005C1570, the
eight neighbours from func_00288190, the arrows (func_0029A280) when a0 and the cursor is on the
player's square, a direction press moves the cursor by the .data pair table D_0036C9B0 (a local
`int tbl[8][2]` initializer: its template is this function's), the camera target D_005C1550
follows the cursor square.

How it got there (63.2% / 649 insns at run 1 -> 66.8% / 677 at run 8; runs 9-10 changed nothing
in the right form):
- runs 1-5: the three pad values (D_0043FA4C trig, 4E rep, 48 btn) recompute the player record
  from `j` in each block only when each inline's player parameter has its own type: `int j =
  T27_CUR;` + t27_trig (u8) + an int one + an enum one (T27E); the fourth record (the human test
  before func_00299650) as `SG_GAME->pl[(u32)j]`. Same type twice: the record address is kept;
  u16 / T27_CUR again: `andi`; s16 / s64: `dsll32 / dsra32`.
- run 3: `k = list[i]; if (k < 0x50) D_005C1570[0] = k;` folds the 0x110 into the `lw`.
- runs 6-8: the trig arm reads the square again after the store to D_005C1570 with turn, ord
  and the record all reloaded - only when the turn byte is read through an incomplete array
  (the label `D_005C127E[]`, or the board block view T27_GX, equal); `D_005C127A.turn` (struct)
  is kept across the store; the ord through T27_GX folds 0x313A into the load (wrong).
- run 9: the declaration order of trig / rep / btn / ps (24 perms, ps assigned as a statement,
  tbl in an inner block): all 24 identical (293 bad).
- run 10: `D_005C1310.f260` read directly (no pointer): 74.6% but no s3 base at all (a 0x120
  frame, lui + lw at every read) - wrong form despite the score; the size as a local before /
  after k, k through the SG view: no gain.

### Parked

func_0027C110: best 66.8%, [order] / [regs]. Residual: (1) registers - original param s2, ps
(`&D_005C1310`) s3, trig s4, rep s1, btn s0; ours param s3, ps s0, rep s2, btn s1 (ps is the
compiler's temporary r260, numbered in code order, so the declaration order does not move it);
(2) in the trig arm after the store the original loads ord[turn] before the size byte with one
register less. regwhatif stops at "the interference graph differs" (caused by (2)). Lead: (2)
first (a form of the size / k reads that keeps the ord load ahead: keep the stages with
`regwhatif.py --keep` and compare `before_scheduling` - ours has the size load as the CSE
variable r132 after k), then regwhatif for (1); for (1) the pointer must be a value MWCC numbers
before param / rep / btn and does not propagate.

### New idioms (for the guide, one line each)

- Three pad reads of one player (trig / rep / held) each recompute the player record in the
  original (`sll; addu; sll 4; addu` from the same index register): give each inline's player
  parameter another type over one `int j` - u8, int, an enum - and a fourth use `(u32)j`; one
  type twice shares the address, u16 adds `andi 0xFFFF`, s16 / s64 a `dsll32 / dsra32` pair.
- A struct global's byte (D_005C127A.turn) read after a store to an incomplete array
  (D_005C1570[0]) is kept in its register; the original reloads it: read it through an
  incomplete label (`extern u8 D_005C127E[]`) or through the board block view - both give the
  same relocation.
- A pointer to a global struct kept in an s-register (`lui s3; addiu s3`; reads `lw 0x260(s3)`)
  with the stores to the member's own label (`sw %lo(D_005C1570)`): `T *ps = &D_005C1310;` for
  the reads, the label for the stores; a direct `D_005C1310.f260` gives lui + lw at every read.
- A local `int tbl[8][2] = {...}` gives the original's `lw / lw / sw / sw` 8-byte copy loop of a
  .data template (D_0036C9B0, 0x40 bytes) - as in idioms.md "A local array initializer".

### Notes for the real-build lane

Nothing to apply (no fix file). When the function matches: the unit's row needs the .data column
`0x36C9B0-0x36C9F0` (the template of tbl, 0x40 bytes; func_0027EBA0's D_0036C9F0 follows it
directly - if Part D matches too, `0x36C9B0-0x36CA30`), the head of the improved file (T27Ps +
`extern T27Ps D_005C1310`, `extern u8 D_005BE129[]`, `extern u8 D_005C127E[]`, the prototypes of
func_00299650 / func_00288190 / func_0029A280, `typedef enum T27E`, the inlines t27_repx /
t27_padbtn / t27_btn) above the function. func_0027C110 stays global (its prototype is in the
unit's list and in tu_00329680.c).

### Unit boundary

Unchanged: tu_0027C110 is a C unit; the function starts its row and uses the unit's .bss bytes
(D_005BE129), the turn block, the board block, PartsSugo6.c's camera block and its own .data
template D_0036C9B0.

### What remains in the unit, next

tu_0027C110: 85 of 97 in C (asm: func_0027C110 (improved here), func_0027CBB0, func_0027DF30,
func_0027EBA0 (Part D), func_00280520 / func_00280960 / func_00285670 / func_00288190 (parked),
func_00281420, func_00281FD0, func_00284FB0, func_00287030). Part D (func_0027EBA0) has the same
pair table (D_0036C9F0) and probably the same pad / cursor head: reuse this file's head and
forms; func_0027DF30 also reads D_0043FA48 (the held buttons).

### For the next review

- The 10-run cap ended this part with the instruction count equal and the rest registers + one
  pair: a register-numbering study (regwhatif `--keep`, the ps pointer's numbering) is the next
  step, not more forms of the same.
- The best score (66.8%) understates how close it is: 677 / 677 instructions, the same
  mnemonics in place; 293 "bad" are nearly all the five s-registers.

## Part D

### Summary

func_0027EBA0 (tu_0027C110, 0xBE0, 759 insns; never tried) written from the asm: **not matched
at the run cap** (10 runs, the last one the pragma sweep): best 93.5% (63 bad) with the
original's instruction count (759 / 759), class [order]. Saved as
`staging/improved/tu_0027C110__func_0027EBA0.c` (variants file against the unit, version `best`,
what it is, what made it and the lead in its header). No fix file.

Check (against the live `src/tu_0027C110.c` and `include/`):

```
tools/check_parked.sh --unit tu_0027C110 staging/improved/tu_0027C110__func_0027EBA0.c staging/improved/tu_0027C110__func_0027C110.c
OK     66.8%  staging/improved/tu_0027C110__func_0027C110.c  [variants vs src/tu_0027C110.c]  header 66.8%
OK     93.5%  staging/improved/tu_0027C110__func_0027EBA0.c  [variants vs src/tu_0027C110.c]  header 93.5%
parked files: 2   OK 2 (MATCH 0)   BROKEN 0
```

| address | size | runs | result |
| --- | --- | --- | --- |
| 0x27EBA0 | 0xBE0 | 10 | PARKED 93.5% [order], 759/759 insns: two scheduling blocks (the pop's path store) and s0 / s1 swapped |

What the function is: the "go back" box of the board game (func_00285E50 calls it with
T27_CUR): step 0 waits for func_0027DF30(j); step 1 is a yes / no box on player j's pad (0x40 /
0x10 take back the last square of the walked path SgPl.pad16 = T27Pl + 0x1E: cursor, camera
target, die 0 put beside it; 0x40 on "no" goes to step 2); step 2 clears the last path square,
makes it the player's square, takes its side piece (func_002890D0) and may call
func_002879C0(3, 1, j). The twin func_0032D360 (0.40) gave only the arm shapes; the unit's
func_0027F780 is the closer sibling (the same 0x8000 / 0x2000 / 0x40 / 0x10 box).

How it got there (runs, best of each): 1: 81.3% (a T27Pl pointer local); 2-3: 77-83% (index
types of the two pad reads, the pop through a pointer-returning inline); 4: 83.5% (the game block
offset by the player); 5: 90.5% / 759 insns (`u8 *gb` + the pop's getter written like its
store); 6: 92.4% (step 2's reads through a u32-index inline); 7: 93.4% (the clear through one
too); 8: 93.5% (`int v = 0x50`); 9: declaration order of i / k, u8 * stores: no change; 10: the
pragma sweep (57 settings x 2 versions): nothing better.

### Parked

func_0027EBA0: best 93.5%, [order]. Residual: (1) the pop store of both arms (0x27EDFC,
0x27F118): the original issues n + 0x1E, the reload of D_005BE12A, 0x50, the record address,
then the ++ and its store, then the path store; ours puts the base `la` and the ++ store before
the record address is complete (before_scheduling: ours has inc, Y, P, 0x50, n + 0x1E, addr, sb).
(2) step 2's "no" branch: the original loads the board size after the two stores to the player
record; ours hoists it above them (MWCC knows gb points into D_005BE140; the label D_005C127F[0]
and a u8 * store change nothing). (3) gb s0 / k s1 against s1 / s0. regwhatif: "the interference
graph differs" because of (1). Lead: (1) first with `regwhatif.py --keep` (compare the pop block
of `before_scheduling`: the original's order suggests the 0x50 and the record pointer are
evaluated before the ++ - a form that computes the pointer first without making it a folded
local), then (2) a store form MWCC cannot place (a pointer it does not track), then regwhatif
for (3).

### New idioms (for the guide, one line each)

- A player record base computed ONCE into an s-register before a second test and read at
  0x2E4C / 0x2E5F / 0x2E60 off it (base + j * 0x30, the record offset in the displacement): a
  pointer to the game block offset by the player, `u8 *gb = D_005BE140 + (u32)j * 0x30;` read as
  `((T27Game *)gb)->pl[0].f`; a `T27Pl *` local gives base + j * 0x30 + 0x2E48 with 0x4 / 0x17
  displacements, another index type computes the record inside the test.
- An unused pad read still shows in the original (padn_ok's branches, then `beqz; nop; b; nop`
  to the same label): write the read (`int rep = t27_repg(...)`, never used) - dropping it loses
  ~20 instructions.
- A shared bit test (`lbu; dsll32; dsrl32`) followed by `andi 0xFF` and reused by a second human
  test: the first inline has an int player index and the second one's test uses the same index.
- `addiu a0, n, 0x1E; ... addiu P, Y, 0x2E48; addu; lbu/sb 0(...)` (an array member of a record
  at 0x2E48 + 0x30 * j, the member offset added to the index): read and write it through an
  inline that RETURNS the record pointer (`t27_walke(j)->path[n]`); a pointer parameter, a pointer
  local or a direct `T27_WG->pl[j].path[n]` fold the offsets into the displacement.
- A count-down loop over a record's byte array where ours walks a pointer IV (`addiu a2, Y, 0xB`
  and two decrements) and the original adds base + i each pass: read (and clear) the element
  through an inline with a u32 index parameter (t27_pathd(int j, u32 i)) - as idioms.md's
  `(u32)k` pad loops.

### Notes for the real-build lane

Nothing to apply (no fix file). When it matches: no data range (the function owns no data; the
.data table D_0036C9F0 that Part C's notes gave it is func_0027DF30's), global linkage (in the
unit's prototype list; func_00285E50 calls it), the head above the tag in the improved file
(T27Walk / T27WGame / T27_WG, `typedef enum { T27_E0 } T27E;` - the same line as Part C's file,
the prototype `int func_0027DF30(int j);`) and the inlines t27_trigi / t27_repg / t27_pathd /
t27_pathclr / t27_walke above the function.

### Unit boundary

Unchanged: tu_0027C110 is a C unit; the function uses the unit's .bss bytes (D_005BE128 /
D_005BE12A / D_005BE12C), the board block D_005BE140, the turn block, PartsSugo6.c's work block
(D_005C1570, D_005C1815, D_005C1550) and ModelSugo6.c's dice block D_005C5C30.

### What remains in the unit, next

tu_0027C110: 85 of 97 in C (asm: func_0027C110 (improved, 66.8%), func_0027EBA0 (improved,
93.5%), func_0027CBB0, func_0027DF30, func_00280520 / func_00280960 / func_00285670 /
func_00288190 (parked), func_00281420, func_00281FD0, func_00284FB0, func_00287030).
func_0027DF30 (0xC70, the caller of the walked path's push: it reads the same path with the
same `addiu 0x1E; addiu 0x2E48` shape and the pair table D_0036C9F0) is the natural next one:
this file's head (t27_walke, T27Walk) and Part C's tbl / pad forms both apply.

### For the next review

- Fresh large function, never tried: 93.5% at the cap with the instruction count equal - the
  three residuals are one scheduling block twice, one hoisted load and one register pair; a
  study part with `regwhatif --keep` on the pop block is the next step, not more forms.
- The forms that moved it most were about WHERE MWCC computes an address (a game-block pointer
  offset by the player; a pointer returned by an inline): worth a line in the guide's index under
  "[code] / [regs]: the record address computed in another place".
- Helpers of this part (scratch, not kept): a two-column view of a `--diff` output by index
  (orig | ours, no alignment) - `--opdiff` covers most of it.
