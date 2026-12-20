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

## Part B: func_002191D0 (MiniMap) and the pair func_001A4F70 / func_001A4E30 (tu_001A1EB0)

**Summary:** 3 functions tried, **2 match** (fix files for `src/tu_001A1EB0.c`), 1 improved:

- `staging/fixes/tu_001A1EB0__func_001A4F70.c` (0x170, 97.8% -> MATCH): the six tail words each
  as its own symbol (three new externs, see the fix file's header).
- `staging/fixes/tu_001A1EB0__func_001A4E30.c` (0x130, 90.4% -> MATCH): the player stores in the
  natural order, player by player, and the nine tail words each as its own symbol.
- `staging/improved/MiniMap__func_002191D0.c` (0x8D0, 96.3% -> 98.8%, not a match): the whole
  parked file with the new version `b294_l` first and its header line (for the real-build lane to
  copy over `nonmatching/MiniMap/func_002191D0.c`).

| address | size | forms (versions) | result | what did it |
| --- | --- | --- | --- | --- |
| 0x1A4F70 | 0x170 | 1 (64) | MATCH | every tail word its own symbol: D_004E2F80[0], D_004E2FAC[0], D_004E2FB0[0], D_004E2FD4[0], D_004E2FD6[0], D_004E2FD9[0] (not GS->f4524 / f4526 / f4529) |
| 0x1A4E30 | 0x130 | 3 (24, 120, 101) | MATCH | the tail words as their own symbols (93.2%), then the stores in the natural order: mode, pl[0] chara / f34 / f38 / f3A / f3E / f42, mine[0].f0, the same for pl[1] and mine[1] |
| 0x2191D0 | 0x8D0 | 3 (9, 12, 16) + pragma sweep | 98.8% [regs] | every fl.b3 term in its own int local with one definition, distinct locals per word |

### What the PCode dumps showed (`tools/dk.sh --study python3 tools/regwhatif.py ... --keep DIR`)

The capture keeps every stage (`000001-codegen_entry`, `000005-before_scheduling`,
`000006-after_scheduling`, ...). Reading them answered each question in one or two calls:

- func_002191D0: at `codegen_entry` the y0 chain (shared by both scissor words) is already a
  list of temps at the top of word 1's statement, before y1. MWCC's IR (1) substitutes a local's
  definition into its use when a later definition of the same local kills it - so batch 290's
  two-definition `e` and this part's first try (y1 / x0 reassigned for the second word) were moved
  into the word's tree - and (2) places each common subexpression as a temp in front of the
  statement that first uses it. A definition that is the last one of its local stays in place.
  So distinct single-definition locals (y1a, x0a, y0, y1b, x0b) keep y1, x0, y0 in the
  original's order, and the whole schedule becomes exact.
- func_001A4F70: the pre-allocation schedule of the tail is the same for the 97.8% version and
  the match (lui1 lui2 sw1 lui3 sw2 ...). The difference is a flag: a store at an offset of the
  D_004DEAB0 block through the GS view has `flags=0x00400024`, a store to its own symbol
  `0x00400004`. With 0x24 stores the scheduler after register allocation keeps the interleave
  (lui a0; sw; lui a0; sw); with 0x04 stores it pairs them as the original does (lui a0; lui v1;
  sw; sw).
- func_001A4E30: the pre-allocation scheduler moves the player stores past each other (sb 0x4382
  two stores down, sh 0x43C6 below the call's argument copy) whatever their spelling: volatile
  stores, byte offsets of D_004DEAB0 and separate symbols all gave the same code. Only the source
  order moved them - the original's scheduled order as source is not its source order.

### Forms tried

- func_002191D0, form 1 (9 versions): y1, x0, y0 int locals in the original's order (three
  declaration orders) x the second word as the macro with y0 / as the full expressions / with y1
  and x0 reassigned: 93.8-96.3% (the reassigned locals are substituted, y0 still first).
- form 2 (12): distinct single-definition locals per word: **98.8%** [regs] in three declaration
  orders, with the second word's x0 as a local, as an expression (97.0%, two nops short) or the
  y0 term inline in both words (98.8%).
- form 3 (16): on top of form 2, the first three terms in an s64 / u64 local f (`f | (u64)y1a <<
  48`; f reused or two locals; `f | g` with g = y1a << 48; f from the macro with a 0 last term):
  95.9% [code], two nops short. Pragma sweep (57 pragmas) on form 2: nothing better.
  Left (regwhatif, "the interference graph differs"): the last `or` of both words takes the
  y1 << 48 term as rs (original: accumulated | y1), and y0's sign extension and its << 32 share
  a3 (original a0 / a3).
- func_001A4F70, form 1 (64 versions): each of the six tail stores as its own symbol, as a byte
  offset of D_004DEAB0 or through GS: the six as symbols MATCH; FAC as a byte offset matches too
  (S_B_S_S_S_S, S_B_S_S_G_S); everything else 2-4 bad.
- func_001A4E30, form 1 (24): the six "single lui v0" player stores as GS members / volatile /
  separate symbols / byte offsets x six tail spellings: the tail as nine symbols 93.2% (8 bad), the
  player-store spelling changed nothing. Form 2 (120): every order of the five stores before
  mine[1].f0: 8 bad at best. Form 3 (101): every single-statement move of up to five places over
  the 15 stores plus three natural orders: the per-player order **MATCH**; the others 6-12 bad.

### New idioms (for `docs/guide/index.md`)

- *[order] the terms of a packet word computed in another order than the original, next to a
  term both words share (the PCode shows the shared chain as temps at the top of the statement)*
  -> every term in its own local with ONE definition, distinct locals per word (y1a / x0a for the
  first, y1b / x0b for the second, the shared y0 once): a local's definition that a later
  definition kills is substituted into its use, a common subexpression goes to the top of the
  statement that uses it first, the last definition of a local stays where it is (func_002191D0,
  96.3 -> 98.8%).
- *[order] a run of stores to game-state words whose `lui`s pair differently (original `lui a0;
  lui v1; sw; sw`, ours `lui a0; sw; lui a0; sw`, or the other way round)* -> each word through its
  own symbol (`D_004E2FD4[0] = 0;`), not as a member or an offset of the D_004DEAB0 block
  (`GS->f4524`): block-offset stores carry another PCode flag and keep their pre-allocation
  interleave after register allocation (func_001A4F70 MATCH, func_001A4E30's tail).
- *[order] stores to struct fields written in the original's final order, some of which MWCC
  still moves* -> write them in the natural order (all fields of one record, then the next) and
  let the scheduler make the original's interleave (func_001A4E30 MATCH: the original's order as
  source 93.2%).
- Volatile stores do not stop MWCC's scheduler from moving stores past each other (func_001A4E30).

### For the real-build lane (applying the fix files and the improved file)

- Each fix file is a `--variants` file against `src/tu_001A1EB0.c` (`//== fix`). Apply with
  `tools/apply_variant.py src/tu_001A1EB0.c staging/fixes/tu_001A1EB0__func_X.c fix`, then delete
  `nonmatching/tu_001A1EB0/func_X.c` and the fix file. func_001A4F70's fix has three new externs
  above the tag (`extern s16 D_004E2FD4[]; extern s16 D_004E2FD6[]; extern u8 D_004E2FD9[];`,
  labels of `asm/data/bss.bss.s`): move them into the unit's "---- data ----" block next to
  D_004E2FCC..FD2. func_001A4E30 needs nothing new (D_004E2F74 / 78 / FCC..FD2 are declared in the
  unit, D_004E2F70 / 7C / 80 in types.h). No data of their own, no switch, linkage unchanged.
- `staging/improved/MiniMap__func_002191D0.c` is copied over `nonmatching/MiniMap/func_002191D0.c`
  (its header carries the new line and "best 98.8%"). `tools/check_parked.sh` cannot check it at
  its staging path ("no unit file None": the unit comes from a `nonmatching/<unit>/` path), so the
  check below used `mwcc_try.py`.

### Check (commands and results)

Against the live `src/tu_001A1EB0.c` (copied to `scratch_b294/final/`) and the live `include/`:

```
tools/dk.sh python3 tools/mwcc_try.py scratch_b294/final/tu_001A1EB0.c --variants staging/fixes/tu_001A1EB0__func_001A4F70.c -f func_001A4F70
  fix MATCH    0 bad  comp  91  100.0%
tools/dk.sh python3 tools/mwcc_try.py scratch_b294/final/tu_001A1EB0.c --variants staging/fixes/tu_001A1EB0__func_001A4E30.c -f func_001A4E30
  fix MATCH    0 bad  comp  73  100.0%
tools/dk.sh python3 tools/mwcc_try.py src/MiniMap.c --variants staging/improved/MiniMap__func_002191D0.c --brief
  b294_l diff 7 bad comp 561 98.8% [regs]; ein_s 96.3%; st_f_a_o6 93.6%
```

Both fixes applied to one copy (`tools/apply_variant.py`, then `--data` on
`scratch_b294/final/all1A.c`): `52/52 match`, no `data DIFF`, no `LABELS:` line; the one
`layout .rodata GAP @...` line is in the live unit as well (50/50 there).

### Header lines

None for `nonmatching/` beyond the improved file: the two tu_001A1EB0 functions match (their
parked files go when the fixes are applied), func_002191D0's line is in its improved file.

### For the next review

- func_001A50E0 (tu_001A1EB0, 86.2%, parked) has the same kind of tail miss (its header: the lui
  pairing of the words D_004E2F70 .. FB0 / FD8 and where `a0 = 0` for the first call goes); the
  two forms of this part (every tail word its own symbol, the player stores in the natural order)
  are a one-run lead for a later item.
- The separate-symbol rule may fit other parked lui-pairing tails (batch 284's scan:
  func_00298390 PartsSugo6 95.2%, "lui / constant scheduling of six stores"; func_00354B20).
- The PCode stages kept by `regwhatif.py --keep` (codegen entry, before / after scheduling) were
  the deciding tool in all three functions; worth a line in the guide's procedure for [order]
  misses.
- `tools/check_parked.sh` cannot check a file under `staging/improved/` (the unit comes from the
  path); a `--unit` option would let a study check its improved files itself.

### Scripts (scratch, described here; not in `tools/`)

The variants were made with `tools/gen_variants.py` templates in `scratch_b294/pb/` (t191*.c,
t4f70.c, t4e30*.c); the 101 orders of func_001A4E30's third form by a 40-line inline Python
script (every move of one statement by up to five places, plus three natural orders, each written
as a `//==` version).

### Budget

Part B: about 90 tool calls; 9 forms over the three functions (3 each), 366 versions, one pragma
sweep, 6 PCode captures, 4 final checks.

## Part C: the "index-first `addu`" form of study 286 on six parked functions with a swapped address sum

**Summary:** 6 functions tried, one run each (one `--variants` sweep of 12-32 versions), **0
match, 3 improved** (committed as `staging/improved/`, the whole parked file with the new version
`b294c` first and its header line), 3 no gain (header lines below):

- `staging/improved/tu_0019D020__func_0019D730.c` (0x320): 96.0% -> **98.0%** [code].
- `staging/improved/StateShop__func_002E18F0.c` (0x2F0): 91.4% -> **92.0%** [order].
- `staging/improved/tu_001E2F60__func_001E5D60.c` (0x2B0): 88.9% -> **89.5%** [order].

The finding: **the front end canonicalises an address sum** - every spelling of one `base +
index` (array index, index-first `off + (s32)base` with an `off` local, base-first byte offset,
an accessor inline, `(u32)`) gives the same code wherever the sum is a plain load address (all
versions of func_00254AB0, func_00202100 identical; func_001A36D0's equal or worse). The form
moved something only where the sum feeds more than a load: a value the original keeps (the
`off` local of func_002E18F0's record pointer, numbered first), a call argument
(func_001E5D60). The scan's "swapped `addu`" rows are mostly not a sum-order question but the
register of the result (the base's or the index's register): a scheduling / numbering miss
elsewhere (func_00254AB0: a lui scheduled between the addu and its load; func_00202100: the
block pointer propagated into `%lo`; func_001A36D0: the 0x4340 folded into a pointer).

| function | unit | size | before | after | versions | what it did |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| func_00254AB0 | tu_00250FD0 | 0x160 | 97.7% | 97.7% | 28 | 7 sum spellings x 4 places of `b = ...`: the spellings identical; b later 85.1-90.8% |
| func_0019D730 | tu_0019D020 | 0x320 | 96.0% | **98.0%** | 32 | `switch ((u32)(u8)b)` (or `(u8)(u32)b`): the `and` result stays in b's register, the switch re-masks late |
| func_002E18F0 | StateShop | 0x2F0 | 91.4% | **92.0%** | 12 | `s32 off; ... off = D.f7B1 * 12; e = (ShopEnt *)(off + (s32)list);`: the head's index + base `addu` exact |
| func_00202100 | tu_001FEBA0 | 0x340 | 89.4% | 89.4% | 15 | msg / b sums in 5 x 3 spellings: all identical code |
| func_001E5D60 | tu_001E2F60 | 0x2B0 | 88.9% | **89.5%** | 12 | the two func_0014FBE0 arguments as `*(E2Mi **)((s32)E2_SET->f00 + p->fC * 4)` |
| func_001A36D0 | tu_001A1EB0 | 0x1B0 | 88.7% | 88.7% | 12 | `pl` / `GS->pl[p]` as byte offsets (index-first, base-first, `off` local): 82.1-88.7% |

func_0019D730's `and` is not an address sum: the form there was the same idea for the `and`
(the operands and the two `(u8)b` uses spelled apart), as the item's "(an `and`)" asked.

### Header lines for the real-build lane (study mode does not commit `nonmatching/`)

- `nonmatching/tu_00250FD0/func_00254AB0.c`: " * Batch 294 Part C (the index-first `addu` form, 1
  run of 28): no gain - b's sum as `*(T250Buf **)(off + (s32)D_005833E0)` (s32 / u32 off), base-first
  `(int)D_005833E0 + SPR * 4`, an accessor inline `&t[j]`: the same code as the plain index (97.7%);
  b assigned after the e loads / after the D_0039C4C0 store / after `s->n = 0`: 85.1-90.8%. The miss
  is the schedule: the original issues the D_004E2F70 `lui v0` between the addu and `lw s0`, so the
  sum lives across it and takes v1."
- `nonmatching/tu_001FEBA0/func_00202100.c`: " * Batch 294 Part C (the index-first `addu` form, 1
  run of 15): no gain - msg as `(u8 *)(off + (s32)d) + 0x70` (s32 off), `((T1FEEnt *)(off +
  (s32)d))->f70`, `(s32)d + k * 0x170 + 0x70`, `k * 0x170 + (s32)d + 0x70`, crossed with b as
  `*(T1FEBuf **)((s32)D_005833E0 + SPR * 4)` / index-first: all the same code (89.4%). The swapped
  sums follow from d being propagated into `%lo(D_004C7970 + ..)` (the lead above stands)."
- `nonmatching/tu_001A1EB0/func_001A36D0.c`: " * Batch 294 Part C (the index-first `addu` form, 1
  run of 12): no gain - `pl` as `(T1APl *)(off + (s32)GS + 0x4340)` with `s32 off = p * 0x48` or
  through `u8 *rb = (u8 *)(off + (s32)GS)`: 88.7% (= best); `(s32)GS + p * 0x48 + 0x4340`, `p *
  0x48 + (s32)GS + 0x4340`, `&((T1APl *)((s32)GS + 0x4340))[p]`: 84.0%; same_len's `GS->pl[p]` as
  the same byte offsets: 82.1-86.8%. The original's `addu a1, v1, a1` (the sum in the index's
  register) with 0x4344 / 0x4340 as load offsets stays out of reach."

The three improved files carry their own new header lines (the real-build lane copies each over
its `nonmatching/<unit>/func_X.c`, standing line 3).

### New idioms (for `docs/guide/index.md`)

- *[code] `and aN, aN, vM; andi vM, aN, 0xFF` ... later `andi aN, aN, 0xFF` (a masked value
  narrowed twice, ours narrows once and shares it)* -> the second use as `(u32)(u8)b` (or
  `(u8)(u32)b`): the front end does not CSE the two narrowings, the cleared value stays in b's own
  register (func_0019D730, 96.0 -> 98.0%).
- *A swapped `base + index` `addu` that is a plain load address* -> no spelling moves it (array
  index, index-first `off + (s32)base`, base-first byte offset, an accessor inline all give one
  code): look for the schedule / the register of the result instead (study 294 Part C, three
  functions). The index-first form works where the sum's index is a value kept in a local the
  original numbers first (func_002E18F0's record pointer: 91.4 -> 92.0%).

### For the real-build lane (applying the improved files)

Copy each `staging/improved/<Unit>__func_X.c` over `nonmatching/<Unit>/func_X.c` (the version
`b294c` first, "best N%" its header's first score), then delete the staging copy;
`tools/check_parked.sh nonmatching/<Unit>/func_X.c` must say `OK 98.0` / `OK 92.0` / `OK 89.5`.
Nothing in `src/` or `include/` changes.

### Check (commands and results)

Against copies of the live `src/` units (`scratch_b294/final/`) and the live `include/`:

```
tools/dk.sh python3 tools/mwcc_try.py scratch_b294/final/tu_0019D020.c --variants staging/improved/tu_0019D020__func_0019D730.c --brief
  b294c diff 7 bad comp 200 98.0% [code]; best 96.0%
tools/dk.sh python3 tools/mwcc_try.py scratch_b294/final/StateShop.c --variants staging/improved/StateShop__func_002E18F0.c --brief
  b294c diff 22 bad comp 187 92.0% [order]; best 91.4%
tools/dk.sh python3 tools/mwcc_try.py scratch_b294/final/tu_001E2F60.c --variants staging/improved/tu_001E2F60__func_001E5D60.c --brief
  b294c diff 21 bad comp 171 89.5% [order]; best 88.9%
```

### For the next review

- The "index-first `addu`" form is used up on the scan's list: the address sum itself is
  canonicalised by the front end, so the remaining entries of batch 290's list (func_001E4150,
  func_003205E0, func_001E3580, func_001AF990, func_002FF940, func_001EA8C0, all 82-85%) are not
  worth a run with it. A swapped `addu` row in the scan is a symptom, not a class.
- func_0019D730 (98.0%) has one concrete miss left: the rate = 100 constant folded into 100.0f
  (the original converts it from s0) - one run for a later study (rate set in both branches of the
  flag test, or through an inline / a volatile).

### Scripts (scratch, described here; not in `tools/`)

`scratch_b294/c/`: `gsv.py` (batch 290's variants-by-text-edit helper, copied), one generator per
function (`g_254ab0.py`, `g_19d730.py`, `g_2e18f0.py`, `g_202100.py`, `g_1e5d60.py`,
`g_1a36d0.py`: each a product of spellings written as `//==` versions), `mk_improved.py` (puts a
version first into a parked file, updates the first score and appends a header paragraph -> the
`staging/improved/` file).

### Budget

Part C: about 30 tool calls; 6 runs (one sweep each, 111 versions), 3 final checks.

## Part D: the sc_ctrl chain (func_0018AAF0, func_0018AC90, func_0018ADD0, func_0018B130)

**Summary:** all four functions MATCH (0x3C0 bytes; 0x1A0 + 0x140 + 0x60 + 0x80) as four fix files
for `src/sc_ctrl.c` (study mode: nothing in the build changed). With them in a copy of the unit
the whole unit checks 123/123 (live 119/119), `--data` and `.rodata` layout OK. They need **one
header line** (the GameState member f44C0 in `include/types.h`) and two prototypes made `static`:

- `staging/fixes/sc_ctrl__func_0018AAF0.c` (0x1A0, parked 8.2% -> MATCH), static
- `staging/fixes/sc_ctrl__func_0018AC90.c` (0x140, parked 61.2% -> MATCH), static
- `staging/fixes/sc_ctrl__func_0018ADD0.c` (0x60, parked 15.4% -> MATCH), static
- `staging/fixes/sc_ctrl__func_0018B130.c` (0x80, parked 93.5% -> MATCH), global as now (batch 33's
  text unchanged: it matches once func_0018ADD0 is static C above it, study 290 Part D)

The key to the chain was batch 42's finding for func_0018AC90, now applied to func_0018AAF0 too:
the flag word D_004E2F70 is read as a **member of the GameState block** (`D_004DEAB0.f44C0`), so
the stores through pointers kill it and it is re-read every pass (the incomplete array is
hoisted and the loop unswitched - batch 33's "159 insns"). Each function is written from the asm
again (`tools/card.py` first; the parked files were old drafts).

| function | size | runs | what made it match |
| --- | ---: | ---: | --- |
| func_0018AAF0 | 0x1A0 | 8 | flag as `D_004DEAB0.f44C0`; map pointers m0 / m1 as locals assigned inside the `if` (m0 before the first clear, m1 after it); `u8 ok = ~k != 0; if (ok)` (`not; sltu; beqz`); k re-read into a local before the flag test (fills its delay slot); the xyz0 / xyz1 clears through two `u64 *` stepped by 10 (two bases `+0x9EE0` / `+0x9EF0`) |
| func_0018AC90 | 0x140 | 6 | `i = 0;` before the early return, `for (; i < n; i++)`; m1 / m0 assigned after the return; map 0's walk from `(ScMapEnt *)(D_0058DBA0 + 0x160)`; map 0's search with its own `q2` / `j2` declared after k, q, j, m |
| func_0018ADD0 | 0x60 | 2 | `u8 ok = d->f1724 < 16; if (ok)` (sltiu v1, not at); static, defined after func_0018AAF0 so it keeps t5 / t6 across the call |
| func_0018B130 | 0x80 | 1 | nothing new: batch 33's text with func_0018ADD0 static C above |

### For the real-build lane (item 285): how to put them in

In this order, one group (one unit, one header):

1. `include/types.h`, GameState: after `GsGet f4480[8];` add
   `u32 f44C0;                      /* 0x44C0 = D_004E2F70 (sc_ctrl.c func_0018AAF0 / func_0018AC90 read it as a member) */`
   and update the closing comment ("at least 0x44C0" -> 0x44C4). Layout-neutral: nothing uses
   `sizeof(GameState)` (grep), the other views of the block (tu_001A1EB0's own type, sc_ctrl's
   Sc1851Gs) are separate types. `docs/guide/headers.md` row of types.h: one line.
2. `src/sc_ctrl.c` prototypes: `void func_0018AC90(ScEnts *d, ScEnt *e);` (line 171) and
   `void func_0018ADD0(ScEnts *d, u32 n);` (line 191) become `static void ...`. func_0018AAF0
   needs no prototype (defined above its only C caller; the asm func_0018B1B0 calls it too - a
   static C function may be called by INCLUDE_ASM functions of its unit, guide section 9).
3. `tools/dk.sh python3 tools/apply_variant.py src/sc_ctrl.c staging/fixes/sc_ctrl__func_0018<X>.c fix`
   for X = AAF0, AC90, ADD0, B130 in this order (the first one brings the inline `sc_map_clr`
   above its tag). apply_variant copies each file's header comment into the unit: cut it to a
   line or two.
4. Delete `nonmatching/sc_ctrl/func_0018AAF0.c`, `func_0018AC90.c`, `func_0018ADD0.c`,
   `func_0018B130.c` and the four fix files. `tools/refs.py`: all four are used only inside
   sc_ctrl (func_0018AAF0 <- 0018ADD0, 0018B1B0; func_0018AC90 <- 0018ADD0; func_0018ADD0 <-
   0018B130, 0018B1B0; func_0018B130 <- 00187C30, 00187E20).

Nothing of Part D needs a header line for a parked file (all four parked files go away).

### Check (commands and results)

A fresh copy of the live `src/sc_ctrl.c` and `include/` in `scratch_b294/final_d/`, step 1 and 2
above applied to the copies, then the four `apply_variant.py ... fix` calls of step 3:

```
tools/dk.sh python3 tools/mwcc_try.py scratch_b294/final_d/sc_ctrl.c --data -I scratch_b294/final_d/inc
  ... 123/123 match; func_0018AAF0 MATCH 102/102, func_0018AC90 MATCH 80/80,
  func_0018ADD0 MATCH 22/22, func_0018B130 MATCH 31/31; data OK x2, layout .rodata OK
tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c --data        (live unit, unchanged)
  119/119 match
tools/dk.sh python3 tools/mwcc_try.py scratch_b294/final_d/sc_ctrl_pre.c --variants staging/fixes/sc_ctrl__func_0018AAF0.c -f func_0018AAF0 -I scratch_b294/final_d/inc --brief
  fix MATCH 0 bad comp 102 100.0%     (sc_ctrl_pre.c = live unit + step 2 only)
tools/dk.sh python3 tools/mwcc_try.py scratch_b294/final_d/sc_ctrl.c --variants staging/fixes/sc_ctrl__func_0018<X>.c -f func_0018<X> -I scratch_b294/final_d/inc --brief
  AC90 / ADD0 / B130: fix MATCH (each with the earlier fixes in place)
```

No `LABELS:` line on any of the four.

### Forms that worked (one line each, for `docs/guide/index.md`)

- *[code] a flag word re-read every pass in the original, hoisted (and the loop unswitched) in
  ours, next to stores through pointers* -> read it as a member of the block it lives in
  (`D_004DEAB0.f44C0` for D_004E2F70), not through the incomplete-array symbol: a pointer store
  kills a member load, never an `extern T X[]` load (batch 42, now two functions).
- *Two maps of one type cleared by one inline: ours folds each map's address into `%lo` of
  every access (three `lui` per map), the original keeps one base register per map* -> the map
  pointers as locals assigned in the block before each call (`m0 = SC_MAP0; clr(m0, k); m1 =
  &D_0058DE30;`), not inline parameters given the address and not locals initialised at the
  top (that gives the second map the register of a later constant).
- *`not; sltu; beqz` (a materialised `~k != 0` before its branch; ours `not; beqz` or `beq k,
  -1`)* and *`sltiu v1, v1, K; beqz v1` (ours `sltiu at`)* -> the compare stored in a `u8` local
  first: `u8 ok = ~k != 0; if (ok)`, `u8 ok = x < 16; if (ok)` (an enum local works too, but
  cost two nops in func_0018AAF0; an int local or inline is folded into the branch).
- *A load in the delay slot of a flag test in the original, ours `nop` there and the load after
  it* -> the load is written before the test in the source (`k = d->f1704[j]; if (flag & 2)
  clr(m1, k);`): MWCC fills a delay slot only from the block before the branch.
- *Two words of each record of an unrolled 3-step loop: the original keeps two bases (`ori at,
  0x9EE0; addu` / `0x9EF0`, offsets 0 / 0x50 / 0xA0), ours one base (+0, +0x10, ...) or six
  bases (`lui 1` + negative offsets)* -> two `u64 *` pointers to the two words, each stepped by
  the record size in the loop (`pa += 10; pb += 10;`).
- *A constant address the original computes separately (`lui; addiu` of `sym + 0x160`, an asm
  label of its own) where ours derives it from a base register (`addiu t5, a2, 0x160`) or
  numbers it first* -> the byte-offset cast of the array symbol `(T *)(D_0058DBA0 + 0x160)`,
  not `((T *)D_0058DBA0)->member` (numbered before the loop variables: every t register one
  off) and not `m0->member` (no lui).
- *`daddu iN, zero, zero` in the delay slot of an early-return `beqz` in the original (ours after
  the loop guard), and an empty block after a `b` that ours drops* -> `i = 0;` before the early
  return and the loop as `for (; i < n; i++)`.
- *regwhatif "number j after q, before m" in the second of two search loops that reuse q / j / m*
  -> the second loop with its own pointer and counter (`q2`, `j2`, declared after the first
  loop's k, q, j, m; m and k reused): a reused variable's web is numbered by its first web.

### Scripts and scratch (described here; not in `tools/`)

`scratch_b294/d/`: `t_aaf0*.c`, `t_ac90*.c` (gen_variants templates), `v*.c` (the sweeps), small
inline Python generators for the fresh-variable perm sweep (v_ac90h.c: 40 versions, 5 subsets
of fresh q / k / j / m x their declaration orders), `aaf0_final.c` / `ac90_final.c` (the matching
versions); `scratch_b294/final_d/` the final check (patched copies of `src/sc_ctrl.c` and
`include/`). Note: `tools/apply_variant.py` does not take `-I` (with it, it silently wrote
nothing) - it does not need the headers.

### For the next review

- The chain is done in the harness: item 285 puts it in (four functions, 0x3C0 bytes, one
  header line). sc_ctrl then has func_0018B1B0 (asm, large; calls func_0018AAF0 and
  func_0018ADD0) as the next neighbour - now its static callees are C, a fresh try is cheaper.
- Two of the forms are general and new: the stored `u8` compare for a materialised `sltu` /
  `sltiu v1` (twice here), and the load written before a test so it fills the delay slot.
- A power cut stopped this session in the middle (nothing lost: the scratch files survived; the
  last check was re-run before the fix files were written).

### Budget

Part D: about 75 tool calls (with the restart); runs: func_0018AAF0 8 (sweeps of 4-20
versions), func_0018AC90 6 (one sweep regenerated after a renaming slip: it did not compile),
func_0018ADD0 2, func_0018B130 1; final checks 7.
