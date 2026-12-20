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
