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
