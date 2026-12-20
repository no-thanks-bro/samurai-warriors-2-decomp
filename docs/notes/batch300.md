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
