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
