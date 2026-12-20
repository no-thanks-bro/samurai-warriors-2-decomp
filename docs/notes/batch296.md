# Batch 296 - study: named leads of the round of batches 269-294

## Part A: the separate-symbol rule of study 294 Part B on three lui-pairing tails

**Summary:** 3 functions tried, **2 match** (fix files), 1 improved:

- `staging/fixes/PartsSugo6__func_00298390.c` (0x1F8, 95.2% -> MATCH): the six stores at the
  loop's end in the order A4, A8, AC, B0, B8, B4 (one `//%%perm` sweep of 120 orders). Nothing
  outside the function changes.
- `staging/fixes/SceneLoading__func_00354B20.c` (0x260, 94.1% -> MATCH): `#pragma
  opt_serializeassignments on` (push / pop around the function), case 2 and case 4 in the
  original's store order. The function brings its jump table: the unit's `.rodata` range grows
  (see below).
- `staging/improved/tu_001A1EB0__func_001A50E0.c` (0x180, 86.2% -> 88.3%, not a match): the whole
  parked file with the new version `b296_sym` first and its header line (with the lead).

| address | size | forms (versions) | result | what did it |
| --- | --- | --- | --- | --- |
| 0x298390 | 0x1F8 | 1 (120) | MATCH | loop-end stores A4, A8, AC, B0, B8, B4 (the old "certain" order A4, A8, B8, AC, B0, B4 was the original's scheduled order); 6 orders more are MATCH* (inconsistent labels), only this one is clean |
| 0x354B20 | 0x260 | 3 (72, 58-pragma sweep, 25) | MATCH | `opt_serializeassignments on`; case 2: flags, `f18 = f14 = 284`, f8, end, f28; case 4: fC, f14, `f10 = fC`, `f18 = f14`, f1C, end, f28, `last = l` anywhere after the f14 store |
| 0x1A50E0 | 0x180 | 3 (16, 32, 7) | 88.3% [order] | tail words F74 / F78 / FD8 through their own symbols (86.2 -> 88.3%); nothing else moved it |

### What the PCode stages showed (`tools/dk.sh --study python3 tools/regwhatif.py ... --keep DIR`)

- func_00354B20: with case 2 written in the original's store order, `before_scheduling` holds
  exactly the original's final order (lui 284; sw f14; sw f18; lui 255; sw f8; ...); the
  pre-allocation scheduler then hoists each lui one store ahead, the luis get v0 / v1 and the
  post-allocation scheduler pairs them. The original keeps every lui next to its store in one
  register (v0) in cases 2 and 4 - as if the scheduler had not moved them. The pragma sweep on
  that version found the one pragma that does this: `opt_serializeassignments` (90.8 -> 96.1%,
  case 2 exact); then one sweep of case 4's orders matched.
- func_00298390: `before_register_allocation` showed our five stores after the call scheduled
  one lui ahead (lui B8; lui AC; sw B8; lui B0; sw AC; lui B4; sw B0; ...), the original keeps B0
  and B4 as `lui v1; sw` pairs in one register - their luis were not hoisted, so the source order
  around them differs. The perm sweep found the order.
- func_001A50E0: the tail's `before_register_allocation` order is ALREADY the original's final
  order (lui F70; lui F74; sw F70; lui F78; sw F74; ...; dmove a0; sb FD8). Only the colour
  differs: ours v0 / v1, the original v1 / a0. In the matched siblings func_001A4E30 / 4F70 the
  same tail ends the function and `.end gpr:r2` keeps r2 (v0) live across it, so the luis take
  v1 / a0 there. In func_001A50E0 two calls follow the tail, r2 is free, and the luis take v0 /
  v1; then `daddu a0` floats to the top and the luis pair. The original must keep v0 busy across
  the tail - something we have not found (see the lead in the improved file).

### Forms tried

- func_00298390, form 1 (120 versions): every order of the five stores after `D_0047C0A4[0] = 5`
  at the loop's end: `01243` (A8, AC, B0, B8, B4) MATCH; six more MATCH* with inconsistent labels.
- func_00354B20, form 1 (72): case 2's four items (f8, end, the 284 pair, f28) in every order x
  three spellings of the pair (`f14 = f18 = X`, `f18 = f14 = X`, two stores): 94.1% at best (no
  gain; the version names of a nested part inside a perm item collide - item 283 step 5).
  Form 2: the pragma sweep (58 versions) on case 2 in the original's order (`2013`, `f18 = f14 =
  284`): `opt_serializeassignments` 96.1%, every other pragma 90.8%. Form 3 (25): under the
  pragma, case 4's statements in the original's store order with `last = l` at each place and
  four tail orders: six MATCH (last = l anywhere after the f14 store).
- func_001A50E0, form 1 (16): F74 / F78 / FD8 as own symbol or GS member x the two calls or a
  loop: own symbols 88.3%, the loop 47%. Form 2 (32): the nine words in five groups, each through
  its own symbol or a block-struct view of D_004DEAB0 (`B296Tail`, flag 0x24 stores): 88.3% at
  best. Form 3 (7): the calls / argument as an inline, a comma expression, an inline returning 0
  used as the first argument, a local `z` for every 0, `i = 0; f(i); f(i + 1);`, a do-while:
  88.3% (47% for the loop).

### Forms that worked (one line each, for `docs/guide/index.md`)

- *[order] constant stores of a switch case (or any block) where the original keeps each `lui`
  next to its own store in ONE register, while other blocks of the function are scheduled
  normally* -> `#pragma push` / `#pragma opt_serializeassignments on` / the function / `#pragma
  pop`, the stores in the original's order; the PCode `before_scheduling` stage already shows the
  original's order when the source order is right (func_00354B20 MATCH; the pragma sweep finds
  it, 90.8 -> 96.1% in one run).
- *[order] a run of stores to own symbols ("lui / constant scheduling", luis paired or one ahead
  where the original keeps `lui; sw` pairs in one register)* -> one `//%%perm` sweep of the
  stores' source order; the original's final order is not its source order (func_00298390 MATCH:
  A4, A8, AC, B0, B8, B4 against the final A4, A8, B8, AC, B0, B4).
- *[regs] a tail of stores before a call whose luis take v0 / v1 where the original takes v1 / a0
  (and keeps `daddu a0` for the call last)* -> the original keeps r2 (v0) live across the tail;
  in a tail that ends the function the `.end r2` does that by itself (func_001A4E30 / 4F70). Not
  solved for func_001A50E0 (lead).

### For the real-build lane (applying the fix files and the improved file)

- Both fix files are `--variants` files against their unit (`//== fix`):
  `tools/apply_variant.py src/PartsSugo6.c staging/fixes/PartsSugo6__func_00298390.c fix` (or
  `tools/check_fixes.py --apply` once item 283 has it), then delete
  `nonmatching/PartsSugo6/func_00298390.c`, the fix file and the "NON-MATCHING" comment above the
  function. Nothing else.
- `staging/fixes/SceneLoading__func_00354B20.c`: (1) the inline `img_u` above the tag goes into
  `src/SceneLoading.c` above the function (the unit has no copy; the parked file had it); (2) the
  `#pragma push` / `#pragma opt_serializeassignments on` / `#pragma pop` lines come with the
  function; (3) **the function owns its jump table**: the `config/units.csv` row
  `SceneLoading,c,0x354200-0x355230,0x39B5F8-0x39B610,,` becomes
  `SceneLoading,c,0x354200-0x355230,0x39B5E0-0x39B610,,` (the table at 0x39B5E0, 24 bytes, then
  the string at 0x39B5F8), then configure, and the unit's header comment line "(6 entries, stays
  in the asm data)" changes; (4) delete `nonmatching/SceneLoading/func_00354B20.c`, the fix file
  and the "PARKED" comment block above the function. Linkage: it matched as it is declared now
  (global); its only caller is func_00355010 of the same unit (C), so `tools/static_scan.py` will
  name it - keep `static` only if the unit still matches with it. `--data` on the patched copy: `12/12 match`, `.rodata` 0x39B5E0 (0x18)
  and 0x39B5F8 OK, `layout .rodata OK 2 items from 0x39b5e0`. Promote it alone (a data range
  changes), so a sha1 miss names it.
- `staging/improved/tu_001A1EB0__func_001A50E0.c` is copied over
  `nonmatching/tu_001A1EB0/func_001A50E0.c` (its header has "best 88.3%" and the lead). The new
  version needs `extern u8 D_004E2FD8[];` (in the file's head; a label of
  `asm/data/bss.bss.s`, size 1) - when the function ever matches, that extern goes into the
  unit's "---- data ----" block next to D_004E2FD4 .. FD9.

### Check (commands and results)

Against copies of the live units made at the end (`scratch_b296/final/`) and the live `include/`:

```
tools/dk.sh python3 tools/mwcc_try.py scratch_b296/final/PartsSugo6.c --variants staging/fixes/PartsSugo6__func_00298390.c
  fix MATCH    0 bad  comp 126  100.0%
tools/dk.sh python3 tools/mwcc_try.py scratch_b296/final/SceneLoading.c --variants staging/fixes/SceneLoading__func_00354B20.c
  fix MATCH    0 bad  comp 152  100.0%
tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants staging/improved/tu_001A1EB0__func_001A50E0.c
  b296_sym diff 17 bad comp 94 88.3%; b148 diff 20 bad 86.2%
```

Each fix applied to its copy (`tools/apply_variant.py ... fix`), then `--data`:
PartsSugo6 `76/76 match`, no `data DIFF`, no `LABELS:` line, layouts OK; SceneLoading `12/12
match`, the jump table `.rodata size 0x18 @ 0x39b5e0` OK, `layout .rodata OK`.

### Header lines for the real-build lane (study mode does not commit `nonmatching/`)

None: two functions match (their parked files go with the fixes), func_001A50E0's new header is
in its improved file.

### For the next review

- `opt_serializeassignments` is new to the guide (no idiom names it). Other parked files whose
  header says "constant-store scheduling" / "lui kept next to its store" are candidates for one
  pragma-sweep run each (`docs/parked_triage.md`, class `order`).
- func_001A50E0's lead is a colouring question (v0 kept busy across a store tail), not an order
  question; a later study could look for what in MWCC keeps r2 live into a following call.
- `tools/mwcc_try.py` has no `--version NAME` (regwhatif has one): a single version of a large
  variants file needs a new file (gen_variants with one key per part).

### Scripts and scratch (described here; not in `tools/`)

Templates in `scratch_b296/`: `t50e0*.c` (func_001A50E0, three forms), `t8390.c` (the perm of the
loop-end stores), `t4b20.c` (case 2 perm x pair spelling) and `t4b20c4.c` (the pragma + case 4
perm, made from t4b20.c with a short awk / sed); PCode captures in `scratch_b296/k*/capture`.

### Budget

Part A: about 60 tool calls; 9 forms over three functions (3 each), 330 versions, one pragma
sweep, 6 PCode captures, 3 final checks.

## Part B: the rate fold, the MiniMap scissor words and the stick-byte select

**Summary:** 3 functions tried, **2 match** (fix files), 1 improved:

- `staging/fixes/tu_0019D020__func_0019D730.c` (0x320, 98.0% -> MATCH): the base rate declared
  with an **enum type** (`T19DRate rate = 100;`, a new `typedef enum { T19D_RATE_BASE = 100 }
  T19DRate;` that goes next to T19DBool). One form.
- `staging/fixes/MiniMap__func_002191D0.c` (0x8D0, 98.8% -> MATCH): each fl.b3 scissor word as two
  u64 locals, `ga = (u64)y1a << 48;` right after y1a, `fa = x0 | 495 << 16 | y0 << 32;`, then
  `p->f2E0 = fa | ga;` (the same with y1b / fb / gb). Nothing outside the function changes.
- `staging/improved/tu_0034B300__func_0034CC10.c` (0x5D0, 96.0% -> 97.6%, not a match): the whole
  parked file with the new version `b296` first and its header (best 97.6% first, the lead).

| address | size | forms (versions) | result | what did it |
| --- | --- | --- | --- | --- |
| 0x19D730 | 0x320 | 1 (3) | MATCH | `rate` as an enum-typed local: MWCC's front end propagates an int constant held in a local into `(f32)rate` (100.0f, `lui 0x42C8`), not an enum one - `mtc1 s0; cvt.s.w` as the original |
| 0x2191D0 | 0x8D0 | 3 (18, 18, 12) | MATCH | `ga = (u64)y1a << 48;` right after y1a's definition, `fa` = the other three terms, `fa \| ga`; ga assigned after fa or `fa \| ((u64)y1a << 48)`: 95.9%, two nops short |
| 0x34CC10 | 0x5D0 | 3 (20, 25, 10) | 97.6% [code] | the read `((T34BRd *)D_0043FA00[0].rd)[k].rx` (%lo(D_0043FA04), `lbu 4`) and the select `if (padn_ok(k) == 0) r = 0x80; else r = read;` (`bnez`); left: `daddiu` 0x80 and the a0 / a1 swap of the pad pointer and k * 0x68 |

### What the PCode stages and the miniatures showed

- func_0019D730: `codegen_entry` already has `lui 0x42C8` (100.0f) - the fold is in the front end
  (IRO), not the back end. Miniatures (`scratch_b296/pb/m730*.c`, `tools/od.sh`): an `int` / `s16` /
  `long` / `register` local, the value through an inline parameter, a pointer inline, a goto, a
  loop, a float local, a copy local - all fold; a local struct member or a one-element array
  stays unfolded but lives on the stack; **an enum-typed local stays in its register and is
  converted at the use** - exactly the original's `addiu s0, 0x64` in the flag test's delay slot,
  then `mtc1 s0, f0; lui 0x4120; cvt.s.w f1, f0`.
- func_002191D0: at `codegen_entry` the y1 << 48 term (sext + dsll32 16) is emitted before x0
  and is the first operand of the word's last `or`. Miniatures (`m191*.c`): MWCC puts the last
  term of any `a | b | c | d` chain first in the root `or` (`or v1, d, acc`), also with plain
  parameters, ints, u64 operands and with the d term written first in the source
  (`(d << 48) | (a | b | c)`); the matched func_00219F60 of the same unit has `or t1, y1, acc` too.
  Only two locals (`fa | ga`, as RelayCamera.c func_00343800) keep the written order. With the
  y1 term first in the macro (form 1, `B`): 99.1%, the colours exact, the or order wrong.
- func_0034CC10: regwhatif (`kcc10b`): "renumber: swap the numbers of r57 and r172" - r57 is
  padn_ok's local pd (types.h), r172 the k * 0x68 temporary; the colour miss is that numbering.
  The `daddiu` miss: a miniature (`mcc10.c`) gives `addiu 0x80` for u8, u64 and s64 locals alike.

### Forms tried

- func_0019D730, form 1 (3 versions): b294c with `rate` as T19DBool, as a new enum (declared first
  or after lv): all MATCH.
- func_002191D0, form 1 (18): nine spellings of the scissor macro (y1 first, y0 first, the
  y0 / y1 terms grouped, right-associated, `(s64)` / `(u64)(s64)` on y1) x y1a int / s64: best
  99.1% [order] (y1 written first: colours exact, but the or chain starts with y1). Form 2 (18):
  y1a and x0a as int / s64 / f32 locals (the f32 ones converted in the word) x two macros: nothing
  above 99.1%. Form 3 (12): the RelayCamera form - `fa` (u64 / s64) for the first three terms, the
  y1 term inline, as `ga` assigned right after y1a or right after fa, x y1a int / s64: `ga` right
  after y1a MATCH in all four type pairs; the two others 95.9% (two nops short).
- func_0034CC10, form 1 (20): four read spellings (T34BPad view, `D_0043FA00[k].rd[4]`,
  `(&D_0043FA00[k])->rd[4]`, `*(rd + 4)`) x five select shapes: 96.0% at best (MWCC folds the
  whole 8 into the load). Form 2 (25): the read through the rd member's address cast to a 0x68
  record from +4 (`((T34BRd *)D_0043FA00[0].rd)[k].rx`, `&...rd`, `(u8 (*)[0x68])`) - the
  original's %lo(D_0043FA04) + `lbu 4` - x five select shapes: `padn_ok(k) == 0` gives `bnez`,
  97.6%. Form 3 (10): padn_ok or a copy without the pd pointer (84.1%) x the select in an inline
  returning u8 / int, u8 locals in the function declared first / last, a ternary: 97.6% at best.

### Forms that worked (one line each, for `docs/guide/index.md`)

- *[code] an int constant held in a local folded into its float conversion (`lui 0x42C8; mtc1`)
  where the original converts the register (`mtc1 s0; cvt.s.w`), the local set at entry* ->
  declare the local with an **enum type** (`typedef enum { X_BASE = 100 } XRate; XRate rate =
  100;`): the front end does not propagate an enum-typed constant (func_0019D730 MATCH).
- *[regs] / [order] a GS packet word whose last `or` takes the last term as rs (`or v1, y1, acc`)
  where the original has `or v1, acc, y1`* -> two locals: the last term `g = (u64)y1 << 48;`
  right after y1's own definition, `f` = the other terms, `word = f | g;` - MWCC puts the last
  term of any one-expression chain first (func_002191D0 MATCH; RelayCamera.c func_00343800).
- *[referent] a record byte read as `%lo(D_X + 4) + k * size`, `lbu 4` (the member's offset in
  the symbol, the index in the load) where ours folds both into the load* -> index a record view
  from the member's address: `((T34BRd *)D_0043FA00[0].rd)[k].rx` (T34BRd = the record seen from
  the member; func_0034CC10 96.0 -> 97.6%).
- *[flow] a select `bnez ok -> load; b; li 0x80` where ours has `beqz ok -> 0x80`* -> `if (ok(k)
  == 0) { r = 0x80; } else { r = <load>; }`; `!ok(k)`, a ternary, an early return and the plain
  `if (ok(k))` all give `beqz` (func_0034CC10).

### For the real-build lane (applying the fix files and the improved file)

- `tools/dk.sh python3 tools/check_fixes.py --apply staging/fixes/tu_0019D020__func_0019D730.c
  staging/fixes/MiniMap__func_002191D0.c` puts both in and deletes the fix and parked files
  (`nonmatching/tu_0019D020/func_0019D730.c`, `nonmatching/MiniMap/func_002191D0.c`).
  tu_0019D020: the head line `typedef enum { T19D_RATE_BASE = 100 } T19DRate;` stays above the
  function ("head +1"); move it next to T19DBool (src/tu_0019D020.c line 27). Linkage unchanged
  (func_0019D730 is global, called from sc_ctrl.c / ItemModel.c - they declare it void, the code is
  the same). MiniMap: nothing else. Neither has a switch over data of its own; `--data` clean.
- `staging/improved/tu_0034B300__func_0034CC10.c` is copied over
  `nonmatching/tu_0034B300/func_0034CC10.c` (header "best 97.6%"); the unit's comment above the
  INCLUDE_ASM line ("94.9%, table / pad addressing") becomes 97.6% (daddiu 0x80, a0 / a1). When it
  ever matches, its head (`T34BRd`, `t34b_sx` / `t34b_sy`) goes into the unit; t34b_rx / t34b_ry
  have no other user then.

### Check (commands and results)

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/MiniMap__func_002191D0.c staging/fixes/tu_0019D020__func_0019D730.c
  MATCH        staging/fixes/MiniMap__func_002191D0.c      561/561  marker -1 line
  MATCH        staging/fixes/tu_0019D020__func_0019D730.c  200/200  marker -1 line, head +1
  unit MiniMap: 21/21 MATCH, data OK
  unit tu_0019D020: 15/15 MATCH, data OK
  fix files: 2   MATCH 2
tools/check_parked.sh --unit tu_0034B300 staging/improved/tu_0034B300__func_0034CC10.c
  OK     97.6%  staging/improved/tu_0034B300__func_0034CC10.c  [variants vs src/tu_0034B300.c]  header 97.6%
```

### Header lines for the real-build lane (study mode does not commit `nonmatching/`)

None: two functions match (their parked files go with the fixes), func_0034CC10's new header is
in its improved file.

### For the next review

- The enum rule is new and general: other parked files whose header says "a constant folded"
  (a literal where the original converts or uses a register set at entry) are one-run candidates.
- MWCC's root-`or` order (the last term of a one-expression chain first) explains every
  "the last or keeps X as rs" note; the `f | g` two-local form (g right after its input) should
  go into the guide next to the GS-word idioms.
- func_0034CC10: two leads left - the `daddiu 0x80` (not the local's type; maybe the shape of the
  original's helper - MotionManager func_001769A0 (asm) has the same select with `lbu 6` and could
  show it) and the pd / k * 0x68 numbering (padn_ok's pd must be numbered after the k * 0x68
  temporary). The pragma sweep on b296 is not run yet (the item's three forms were spent).

### Scripts and scratch (described here; not in `tools/`)

`scratch_b296/pb/`: the copies (units, include/, parked files), the miniatures `m730*.c`,
`m191*.c`, `mcc10.c` (`tools/od.sh`), the templates `t191.c` / `t191b.c` (gen_variants, the
second with per-version `#define`s in the head for linked parts) and the variants files
`v730_1.c`, `v191_1..3.c`, `vcc10_1..3.c` (written by short inline Python scripts that build one
version per combination, each with its own inline names); PCode captures `k730`, `k191`,
`kcc10`, `kcc10b`.

### Budget

Part B: about 55 tool calls; 7 forms over three functions (1 + 3 + 3), 141 versions, 4 PCode
captures, 6 miniature compiles, 2 final checks.

## Part C: the nearest `order` files, read through their PCode stages

**Summary:** 3 functions tried, **2 match** (fix files), 1 without gain:

- `staging/fixes/tu_002C2160__func_002CBBD0.c` (0xC40, 99.9% -> MATCH): in the W.f364 == 2 arm
  the four `r[j] = tgt[j]` stores of a lerp's target written as ONE 8-byte struct copy,
  `*(T2C2Rect *)r = *(T2C2Rect *)T2C2_LP(23, i)->tgt;` (`typedef struct { s16 v[4]; } T2C2Rect;`
  - 2-byte aligned, so MWCC copies it with the same four lh / sh pairs); the lerp[21] read before
  the loop the same way. Head lines: T2C2Rect, and the parked version's T2C2_LS / T2C2Dig /
  T2C2_LP (check_fixes: "head +8").
- `staging/fixes/StateTreasures__func_001EED10.c` (0x6C0, 99.5% -> MATCH): after the
  func_0034FA70 call, `u8 c = W.f122;` first, then the list position in a two-definition local,
  `int p = W.f124; int k3; p = l->id[p]; TR_CAT(k3, p)`. Nothing outside the function.
- func_0023FD00 (tu_0023C8C0, 99.0%): three forms, no gain - a header line below.

| address | size | forms (versions) | result | what did it |
| --- | --- | --- | --- | --- |
| 0x2CBBD0 | 0xC40 | 2 (58-pragma sweep; 3) | MATCH | the r[] copy as one T2C2Rect struct assignment (loop alone: MATCH; lerp[21] alone: 99.9%; both: MATCH, taken) |
| 0x1EED10 | 0x6C0 | 1 (4) | MATCH | c read first, then the index pinned AFTER it (`p = W.f124; p = l->id[p];`); a volatile u8 read of W.f124 or a volatile int read of `l->id[W.f124]` after c match too |
| 0x23FD00 | 0x4F0 | 3 (3; 116-pragma sweep; 4) | 99.0% [regs]/[order] | nothing: p read in the loop, the pragma sweep over it, goto / do-while loops (98.1-99.0%) |

### What the PCode stages and the miniatures showed

The deciding tool this time was a **miniature compiled under the capture**:
`tools/dk.sh --study python3 tools/regwhatif.py <miniature.c> <func> --keep DIR` works on any file
with a `//@ <func> 0x<an address of the image>` tag (the comparison is junk, the PCode stages are
real). With `tools/od.sh` for the final code it shows which pass made an order.

- func_002CBBD0: the loop body's `after_register_allocation` stage is ALREADY the original's final
  order (`lh a1, 0x204(s4); subu v0, s0, s3; addu; lh v1; lbu; ...`). The capture stops there; the
  **post-allocation scheduler** (not captured) then put the `subu` above the `lh` in ours. In the
  allocated code the `lh a1` / `addiu a1, v0, 0x84` and `lbu v0` / `lh v0, 0x20A` register reuse
  adds WAR edges that make the digit chain the longer path. A miniature (`scratch_b296/pc/m2.c`,
  built by `gen_m.py`) reproduced the miss; of eight forms (volatile, const, reversed stores,
  pointer locals, u16, a base pointer set long before the loop, ...) only the struct copy
  (`m_scopy`) gave the original's order - the copy's loads / stores are scheduled with other
  priorities. A form "r[3] = 0; r[2] = 0" (no WAR on a1) also put the `lh` first, which is how the
  WAR edges were found.
- func_001EED10: after the call, the block's codegen order is c's lui / lbu, `k3 = 0` (TR_CAT's
  `t = 0`, a dmove), the index's lui / lbu / sll / addu / lw, the switch's range branch. The
  pre-allocation scheduler fills the slot after c's lui with the NEXT ready instruction in code
  order: the dmove (ours: `lui c; dmove; lbu c; lui idx; lbu idx`), so the two luis never overlap,
  both get v0, and the post-allocation scheduler cannot move the index chain up (WAR on v0). With
  the dmove AFTER the index load in code order (the switch operand pinned in a two-definition
  local before TR_CAT), the slot is filled by the index's lui (`lui c; lui idx; lbu c; lbu idx`),
  the two luis interfere (idx's lui, numbered later at macro expansion, is coloured first: v0; c's
  lui v1), and the post-allocation scheduler moves the index chain first - the original exactly.
  Batch 78's pinned forms read the index BEFORE c: its lui then has the lower number and v1 (the
  "registers swapped" of its header). Miniatures `scratch_b296/pc/e2.c` (`gen_e.py` + `e1..e6.py`):
  the default-case form (no `k3 = 0`) pairs the luis too but puts c's load into the branch's delay
  slot; separate gp symbols showed that the post-allocation scheduler hoists the index load when
  the registers allow it.
- func_0023FD00: after LICM the hoisted invariants (0x10, `lui %hi(D_0059AA72)`, 1) sit in a NEW
  preheader block after the block that loads p (`lui %hi(D_0059AA60); lw p`); the pre-allocation
  scheduler works on each block alone, so in the allocator's order p's lui dies before AA72's lui
  is born - both v0. The original's p lui is v1: AA72's lui must be live across p's lui / lw, i.e.
  p's load was in the LICM preheader AFTER the invariants (hoisted by the back end, not the front
  end). Every form tried has p's load in the block before (the front end hoists `D_0059AA60[0]`
  out of the loop even when it is read in the loop, codegen_entry shows it there).

### Forms tried

- func_002CBBD0, form 1: the 58-pragma sweep on `best`: nothing below 2 bad. Form 2 (3 versions):
  the struct copy in the loop / before the loop / both: loop and both MATCH.
- func_001EED10, form 1 (4 versions): c first, then the index pinned - `p = W.f124; p =
  l->id[p];` (k3 declared before or after p), a volatile u8 read of W.f124, a volatile int read of
  the id: all four MATCH; `pin2` (the plain two-definition form) taken.
- func_0023FD00, form 1 (3): p read in the loop through t23_mark, a block-local p in the loop, the
  test written out as a ternary: 99.0% (front end hoists the load anyway). Form 2 (116): the
  57-pragma sweep over the two in-loop versions: 99.0% at best. Form 3 (4): goto loops with p in /
  out of the loop and a do-while: 98.1% (the mark test's branch inverted), do-while 99.0%.

### Forms that worked (one line each, for `docs/guide/index.md`)

- *[order] a loop body's first `lh` of a copied record field one slot after an independent
  `subu` (the post-allocation scheduler; the pre-allocation order is already the original's)* ->
  copy the record's four s16 fields as ONE struct assignment of a 2-byte-aligned 8-byte struct
  (`*(Rect *)r = *(Rect *)p->tgt;` - the same lh / sh pairs): func_002CBBD0 MATCH.
- *[regs] / [order] two luis of one block `lui v0 (B); lui v1 (A); lbu v0, B; lbu a0, A` where
  ours has `lui v0; lbu a0, A; lui v0; lbu v0, B`, with a `k = 0` (or another cheap ALU op) between
  the two reads in code order* -> keep A's read first and pin B's read in a two-definition local
  BEFORE the `k = 0` (`p = W.f124; p = l->id[p];`): the scheduler then pairs the two luis, they
  interfere and B's (numbered later) takes v0 (func_001EED10 MATCH). Pinning B before A swaps the
  two lui registers.
- *Method:* the PCode stages of a miniature (`regwhatif.py <miniature.c> <func> --keep DIR` with a
  `//@ <func> 0x<any image address>` tag) - when `after_register_allocation` already has the
  original's order, the miss is made by the post-allocation scheduler: look at the WAR edges the
  allocated registers add, not at the source order.

### For the real-build lane (applying the fix files)

- `tools/dk.sh python3 tools/check_fixes.py --apply staging/fixes/tu_002C2160__func_002CBBD0.c
  staging/fixes/StateTreasures__func_001EED10.c` puts both in and deletes the fix and parked files
  (`nonmatching/tu_002C2160/func_002CBBD0.c`, `nonmatching/StateTreasures/func_001EED10.c`).
- tu_002C2160: the head lines (T2C2Rect, T2C2_LS, T2C2Dig, T2C2_LP) stay above the function
  ("head +8"); linkage unchanged (func_002CBBD0 is declared at line 366, its only caller
  func_002C5FC0 is asm). No data of its own.
- StateTreasures: nothing outside the function. Its three jump tables (jtbl_0037B170 / 0037B1E0 /
  0037B250) then come from C: check_fixes prints "new data items: .rodata +3 ... may need a data
  range", but `tools/rodata_range.py StateTreasures` shows the unit's row already has
  0x37B110-0x37B340 with every user C after the fix - `--data` says data OK. The sha1 gate decides.

### Check (commands and results)

```
tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_002C2160__func_002CBBD0.c staging/fixes/StateTreasures__func_001EED10.c
  MATCH        staging/fixes/tu_002C2160__func_002CBBD0.c     783/783  marker -1 line, head +8
  MATCH        staging/fixes/StateTreasures__func_001EED10.c  431/431  marker -1 line
  unit StateTreasures: 17/17 MATCH, data OK; new data items: .rodata +3 (the unit's config/units.csv row may need a data range: tools/rodata_range.py StateTreasures)
  unit tu_002C2160: 55/55 MATCH, data OK
  fix files: 2   MATCH 2
```
Both fix files also give `fix MATCH 0 bad` with no `LABELS:` line under `tools/mwcc_try.py
--variants`.

### Header lines for the real-build lane (study mode does not commit `nonmatching/`)

- `nonmatching/tu_0023C8C0/func_0023FD00.c`: "batch 296 Part C (PCode stages; 3 forms, 123
  versions, 99.0% at best): LICM puts the hoisted 0x10 / lui AA72 / 1 into a new preheader block
  AFTER the block with p's `lui AA60; lw` and each block is scheduled alone, so p's lui dies before
  AA72's lui and both take v0; the original's v1 needs p's load in the preheader after the
  invariants (hoisted by the back end). The front end hoists p's read out of the loop whatever
  the form (codegen_entry): p read in the loop, block-local p, a ternary test, the pragma sweep
  over them, goto loops (98.1%), do-while. Lead: a read the front end cannot hoist but the back
  end can."

### For the next review

- Two of three `order` files matched once the PCode stages were read on a miniature; both misses
  were made by a scheduler step with a register / slot reason (WAR edges after allocation; the
  slot after a lui filled by the next instruction in code order), not by the source order.
  Batch 292's "one instruction one slot off that the compiler makes itself" line (idioms.md
  7191-7196) should say: capture the stages first; when `after_register_allocation` already has
  the original's order, the post-allocation scheduler did it.
- Other parked files whose header says "two luis" / "lui registers swapped" after a pin are
  one-run candidates for the func_001EED10 form (pin the second read after the first, not before).
- The applying part: these two fix files wait in `staging/fixes/` (257 Part A applied the earlier
  ones already).

### Scripts and scratch (described here; not in `tools/`)

`scratch_b296/pc/`: the copies (units, include/, parked files), PCode captures `kcbbd0`,
`keed10`, `k3fd00`, `k3fd00_il` and of the miniatures `ke_*`; `gen_m.py` (+ `b1..b3.py`: one
miniature function per body over the loop of func_002CBBD0) and `gen_e.py` (+ `e1..e6.py`: the
same for func_001EED10's block), `tagfile.py IN OUT FUNC` (moves the `//@` tag onto one function so
the capture takes it), `blk.py CAPDIR REGEX [stages]` (prints the PCode block holding a matching
line at each stage), `luimove.py CAPDIR` (which luis the pre-allocation scheduler moved); the
variants writers `mk_cbbd0.py`, `mk_eed10.py`, `mk_3fd00.py`, `mk_3fd00b.py` and the fix writers
`mk_fix_*.py`.

### Budget

Part C: about 100 tool calls; 6 forms over three functions (2 + 1 + 3), 188 versions, 4 PCode
captures of the real functions and 6 of miniatures, 9 miniature compiles, 2 final checks.
