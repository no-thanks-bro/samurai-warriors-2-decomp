# Batch 294 - study: four leads the round of batches 265-290 left

## Part A: the tu_002691D0 family (the k * 0x2C temps next to the `off = 0 / 0xC0` test)

**Summary:** all three functions MATCH with one form, found on the first sweep: the record
pointer taken from the symbol itself before the base pointer -
`T26ARec *r = &D_00583100.r[k];` then `T26AHud *const h = &D_00583100;`. Three fix files for
`src/tu_002691D0.c` (study mode: nothing in the build changed):

- `staging/fixes/tu_002691D0__func_00270910.c` (0x2F0, 98.4% -> MATCH)
- `staging/fixes/tu_002691D0__func_0026A520.c` (0x480, 99.0% -> MATCH)
- `staging/fixes/tu_002691D0__func_002691D0.c` (0x4D0, 94.8% -> MATCH)

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x270910 | 0x2F0 | 1 sweep (11 versions) | `r = &D_00583100.r[k]` at its declaration, `h` declared after it (or both as statements in that order, h not const) |
| 0x26A520 | 0x480 | 1 (4 versions) | the same form; the rest is batch 226's version (y assigned twice, declarations i, off, j, x, y) |
| 0x2691D0 | 0x4D0 | 1 (6 versions) | the same form plus the presets in the order `split = 0; ofs = 0;` (ofs first: 99.3%, 2 bad) |

### What the capture showed (why it matched)

- `tools/dk.sh --study python3 tools/regwhatif.py ... --keep scratch_b294/cap_<func>` on all three:
  "no renumbering: the interference graph differs" - in func_0026A520 / func_00270910 the 5k temp
  (r56 / r52) and the lui of D_004E2F70 (r255 / r165) both get v0 in the original but are live
  at the same time in ours. The PCode before register allocation (`000007-before_register_
  allocation.pcode.txt`) shows why: our first block is scheduled `la h, sll 4k, dmove off,
  addu 5k, lui flag, sll 10k, lw flag, ...` - the flag's lui sits inside the k * 0x2C chain. The
  original needs it after 11k.
- Both captures fit one model of the pre-RA scheduler: per cycle it fills two issue slots with
  the ready instructions **in source order** (la, the presets and the flag's lui fill the
  second slot next to the one-per-cycle multiply chain). With `h = &D_00583100` first, the la is
  the first instruction of the block; with `&D_00583100.r[k]` first, the chain is emitted
  before the la (h's la is the same value, CSE'd - the final code has one lui of D_00583100),
  so the flag's lui is pushed behind 11k. A hypothesis that fits, not a proven rule.

### Forms tried (func_00270910, one sweep of 11 versions)

| form | score |
| --- | --- |
| batch 226's version (h first, `r = &h->r[k]`) | 98.4% |
| the test in a static inline (`int o = 0; if (...) o = ...; return o;`) | 98.4% |
| the test in an inline with two returns | 92.6% |
| the test as a switch (`case 0` / `default`), or `off = 0; switch { case 2: }` | 91.1% |
| one ternary for off | 92.6% |
| the flag read through a volatile pointer | 98.4% |
| the flag as a byte offset of D_004DEAB0 (`+ 0x44C0`) | 98.4% |
| `h = &D_00583100; r = &h->r[k];` as statements (h plain) | 98.4% |
| **`T26ARec *r = &D_00583100.r[k]; T26AHud *const h = &D_00583100;`** | **MATCH** |
| **`r = &D_00583100.r[k]; h = &D_00583100;` as statements** | **MATCH** |

The table form was not written (the match came first). On the siblings: h first and
`r = &D_00583100.r[k]` after it stays at 99.0% (func_0026A520) / 93.8% (func_002691D0) - the
order of the two is the whole fix.

### New idiom (for `docs/guide/index.md`, the `[regs]` / `[order]` class)

- A record pointer `&h->r[k]` (a k * 0x2C chain) whose temps get other registers than the
  original next to a flag test in the first block (regwhatif: "the interference graph differs",
  the chain's temp against the flag's lui) -> take the pointer from the symbol itself BEFORE the
  base pointer: `T26ARec *r = &D_00583100.r[k]; T26AHud *const h = &D_00583100;` (h first and r
  after it: no change). The chain is then emitted ahead of the la and the flag's lui is
  scheduled behind it (tu_002691D0: func_00270910, func_0026A520, func_002691D0).

### For the real-build lane (applying the fix files)

- Each fix file is a `--variants` file against `src/tu_002691D0.c` (`//== fix`); its header
  names the check command. Apply with `tools/apply_variant.py src/tu_002691D0.c
  staging/fixes/tu_002691D0__func_X.c fix`, then delete `nonmatching/tu_002691D0/func_X.c` and
  the fix file. func_002691D0 also replaces the `NON-MATCHING` comment above its `INCLUDE_ASM`
  line.
- func_002691D0 needs `void func_001A7AA0(int n, u64 *p);` (tu_001A7980; not declared in
  `src/tu_002691D0.c` or any header today) - the fix file has it above the tag.
- No data of their own, no switch, no linkage change (all three stay global as declared).

### Check (commands and results)

Against the live `src/tu_002691D0.c` (copied to `scratch_b294/final/`) and the live `include/`:

```
tools/dk.sh python3 tools/mwcc_try.py scratch_b294/final/tu_002691D0.c --variants staging/fixes/tu_002691D0__func_00270910.c -f func_00270910
  fix MATCH    0 bad  comp 186  100.0%
tools/dk.sh python3 tools/mwcc_try.py scratch_b294/final/tu_002691D0.c --variants staging/fixes/tu_002691D0__func_0026A520.c -f func_0026A520
  fix MATCH    0 bad  comp 287  100.0%
tools/dk.sh python3 tools/mwcc_try.py scratch_b294/final/tu_002691D0.c --variants staging/fixes/tu_002691D0__func_002691D0.c -f func_002691D0
  fix MATCH    0 bad  comp 307  100.0%
```

All three applied to one copy of the unit (`tools/apply_variant.py`, then
`tools/dk.sh python3 tools/mwcc_try.py scratch_b294/final/all.c --data`): `15/15 match`, no
`data DIFF`, no `LABELS:` line.

### Header lines

None: no function of Part A was left unmatched.

### For the next review

- The same unit has three more parked files that start `T26AHud *const h = &D_00583100;
  T26ARec *r = &h->r[k];`: func_00276CA0 (87.1%, VU0), func_00277330 (85.0%, VU0; it has the
  `D_004E2F70 & 2` test too) and func_00277A00 (48.5%). Their misses are larger than the
  prologue, but one run each with r taken from the symbol before h is cheap - a line for a
  later item.
- Item 257 step 2 lists tu_002691D0 0x2691D0: it is solved by this fix file (apply it instead).

### Budget

Part A: about 30 tool calls; harness runs: 3 baseline, 3 regwhatif captures, 3 sweeps
(21 versions), 4 final checks. Item budget about 20 runs for the family.
