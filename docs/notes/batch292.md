# Batch 292 — study: `tools/regwhatif.py` over the parked files of the classes "order" and "code"

Harness-only lane, queue item 292. A study: no staging unit file, nothing in the build changes.

## Part A

### Summary

- The register check of batch 277 ("Check 2") run over every parked file of the triage classes
  `order` and `code` (`docs/parked_triage.md`) that scores 95% or more: **49 rows, 45 files**.
  Four rows are stale - their functions match since the triage was written (2026-12-19):
  func_00288DB0 and func_00288F40 (C in `src/tu_00288D20.c`), func_00338910 and func_00339300
  (`staging/tu_00337D30.c` complete since study 284). No parked file exists for them.
- Each file's best version first (`tools/mwcc_try.py --variants --brief`, as `tools/wall.py`
  classifies it), then `tools/regwhatif.py` on exactly that version (`--version NAME`). Every
  score equals the triage's. No crash, no capture failure; in all 32 register classes the model
  was asked about it reproduces the compiler's colouring.
- Result: these two classes are **mostly not a colouring question**. 2 renumber leads, 11 "order
  only" leads (registers already agree; one of them is a `not a colouring question` verdict), 1
  "no single move or swap", 5 files whose registers agree but which have an instruction more or
  less, and **26 files where the interference graph differs** (no declaration-order sweep can
  work for them: what is live has to change). For comparison, batch 277 found 26 renumber leads
  in the 51 `[regs]` files.
- The lead list for Parts B-D is below: **13 renumber / order-only leads**, so Part D as written
  ("the next six") has one; a proposal for the rest of Part D is under "For the next review".

### How it was run

```
cp include/*.h scratch_b292/inc/                       # snapshot: batch 269 runs at the same time
tools/dk.sh --study python3 scratch_b292/run.py scratch_b292/list.txt -j 3
tools/dk.sh python3 scratch_b292/table.py              # the table below from the outputs
```

- `scratch_b292/run.py` (git-ignored; the description is the copy that counts): for each parked
  file of the list, `tools/mwcc_try.py <unit> --variants <file> -f <func> -j 1 --brief -I
  scratch_b292/inc` (a fragment as a one-version `//== try` file, a standalone file as it is),
  then `tools/regwhatif.py <file> -I scratch_b292/inc --version <the best version>`; both outputs
  into `scratch_b292/out/<func>.txt`. Three files at a time. `regwhatif.py` alone takes the
  version named `best`, else the **first** one - not always the one the triage scores; name the
  version when a parked file's best is not called `best` (here one file: func_001AFF60, whose
  first version is `draft` and whose best is `floatmid`; fragments and standalone files need
  no name).
- `scratch_b292/table.py`: one row per output - the score of the `regwhatif` line, the class and
  the detail of `docs/parked_triage.md`, the `=>` verdict, the virtuals it names or the exchanged
  instruction pairs. The detail of the "registers agree" rows was then written by hand from the
  first differing rows of `--brief`.
- `include/` was unchanged at the end (only `.h` files compared: `diff -rq include
  scratch_b292/inc`).

### Table (best first)

Verdicts: **renumber** (a single move or swap of the scan order gives the original's registers);
**registers agree: order** (`no register of a virtual differs`: every register already agrees,
the miss is the order of instructions); **not colouring: order** (with the named instruction pairs
exchanged every register agrees); **registers agree: code** (registers agree, an instruction more
or less); **no single move or swap** (the graph allows it; two moves or coalescing); **graph: ...**
(no renumbering can work): *split web* = one of our values is two in the original; *lower colour
free* = the original's colour is higher than the lowest one nothing live holds, so the original
has another value live there; *two need one colour* = two of our values live together need the
same register; *fixed register* = an argument / return register differs (not colouring).
Offsets are ours (`+0x...` from the function start).

| file | size | score | class | verdict | virtuals / order |
|---|---:|---:|---|---|---|
| `nonmatching/tu_002C2160/func_002CBBD0.c` | 0xc40 | 99.9% | order | registers agree: order | the original loads `lh a1, 0x204(s4)` before `subu v0, s0, s3` (+0xb7c): a load above the index arithmetic |
| `nonmatching/StgAmbient/func_0021F9B0.c` | 0x450 | 99.6% | order | registers agree: order | the original stores `sw v1, D_0039C0DC` (1.0f) before `mtc1 v1, f20` (+0x134) |
| `nonmatching/tu_0027C110/func_00288190.c` | 0x810 | 99.6% | order | registers agree: order | the original: `sw a2, 0(a1)` before `blez t0` and `daddu t3, zero, zero` in its delay slot; ours sets t3 first and puts the store in the slot (+0x120) |
| `nonmatching/StateTreasures/func_001EED10.c` | 0x6c0 | 99.5% | order | graph: split web | r173 is one value in ours but v0 at +0x3a8 and a0 at +0x3a4 in the original |
| `nonmatching/SceneCharaSel/func_002AD970.c` | 0x570 | 99.4% | order | registers agree: order | the original keeps `beq t0, a1; nop` and loads `lbu a2, D_0039C710` after it; ours fills the delay slot with that load (+0x198) - the open class "a pinned load the original keeps after a `beq; nop`" (guide §8) |
| `nonmatching/Field/func_0018D8E0.c` | 0x4b0 | 99.3% | order | registers agree: order | call of func_0018D6C0: the original sets a0, a1, then `dsra32 a2, a2, 0` in the `jal` delay slot; ours `dsra32` before a1 and a1 in the slot (+0x464) - the order of the arguments (a2 is a 64-bit / sign-extended value) |
| `nonmatching/tu_0027C110/func_00283830.c` | 0xd90 | 99.3% | order | registers agree: order | the original: `lui v0; sb a0, 0x1815(v1); lbu t0, 0x1287(v0); sll v1, s1, 1`; ours `sb; lui; sll; lbu` (+0x3e0) |
| `nonmatching/tu_001E2F60/func_001E39D0.c` | 0x1c0 | 99.1% | order | registers agree: order | call of func_001499F0: the original sets a1 (`daddu a1, s3`) before a2 (`addiu a2, s0, 0xE0`); ours a2 first (+0x13c) |
| `nonmatching/tu_0024DFE0/func_0024E240.c` | 0x380 | 99.1% | order | registers agree: order | argument set-up: the original `lbu a3, 0x158(s3); andi a2, v0, 0xFF; lw a1, 0x118(s3)`, ours `lw a1` first (+0x20c). `mwcc_try` warns: func_0015FB70 called without a prototype (this standalone file) - fix that first, a prototype decides the argument order |
| `nonmatching/tu_0023C8C0/func_0023FD00.c` | 0x4f0 | 99.0% | order | graph: lower colour free | r219 needs v1, but v0 comes first and nothing live with r219 can hold it in ours (set at +0x54 `lui v0, 0x0`) |
| `nonmatching/tu_00346AD0/func_00346ED0.c` | 0x570 | 98.8% | code | registers agree: code | 345 / ours 344 insns; ours lacks: nop (a delay slot ours fills, the original leaves empty) |
| `nonmatching/tu_00197AB0/func_00199120.c` | 0x220 | 98.5% | order | graph: split web | r57 is one value in ours but v0 at +0x90 and a0 at +0x8c in the original |
| `nonmatching/tu_0033BE60/func_0033C5A0.c` | 0x320 | 98.5% | order | graph: two need one colour | r90 and r93 both need v1, live together in ours (r90 set at +0x120 `sll a0, v0, 1`; r93 at +0x124 `lui v1, 0x0`) |
| `nonmatching/tu_0033BE60/func_0033C8C0.c` | 0x320 | 98.5% | order | graph: two need one colour | the same as func_0033C5A0 at +0x128 / +0x12c (sibling) |
| `nonmatching/tu_001A1EB0/func_001A72A0.c` | 0x2d0 | 98.3% | order | **renumber** | swap the numbers of r70 and r72 (or r70 after r72 and last; r72 first, before r70). r70 a0 -> v0, set at +0xa8 `lbu a0, 0x8(v0)`; r72 v0 -> a0, set at +0xb4 `addu v0, a3, t0` |
| `nonmatching/ScenePreBattle/func_002D0970.c` | 0xa70 | 98.2% | code | graph: split web | r160 is one value in ours but v1 at +0x7dc and a2 at +0x7c in the original; exchanged +0x124 / +0x12c, +0x124 / +0x134 |
| `nonmatching/tu_00300360/func_003037D0.c` | 0x520 | 98.2% | code | registers agree: code | 325 / ours 326 insns; ours has one `addiu` more |
| `nonmatching/sc_ctrl/func_00182810.c` | 0x1b0 | 98.1% | order | registers agree: order | the original: `lwc1 f0, 0x18(sp); addiu t0, a1, 0x10; lwc1 f1, 0x1C(sp); daddu a3, zero, zero`; ours sets a3 = 0 right after the first `lwc1` (+0xe4) |
| `nonmatching/tu_00204B00/func_00204C50.c` | 0x340 | 98.0% | code | not colouring: order | exchanged +0x144 / +0x14c; besides, the original computes `addiu v0, sp, 0x60` where ours copies `daddu v0, a1, zero` (+0x128: ours reuses an address already in a1) |
| `nonmatching/tu_00250FD0/func_00254940.c` | 0xd0 | 98.0% | order | registers agree: order | the original `daddu s0, zero, zero` before `sw zero, 0(s4)`; ours the store first (+0x30) |
| `nonmatching/tu_0034D1E0/func_0034FF80.c` | 0x7b0 | 98.0% | order | graph: split web | r35 is one value in ours but v1 at +0x5dc and s4 at +0x50 in the original |
| `nonmatching/tu_00332E20/func_003376F0.c` | 0x300 | 97.9% | code | graph: fixed register | ours has a0 at +0x20 where the original has v0; exchanged +0x90 / +0x94 |
| `nonmatching/tu_00151020/func_0015EB70.c` | 0x2e0 | 97.8% | code | registers agree: code | 184 / ours 185 insns; ours has one `nop` more |
| `nonmatching/tu_001A1EB0/func_001A4F70.c` | 0x170 | 97.8% | order | graph: two need one colour | r74 and r75 both need a0, live together in ours (r74 set at +0x124 `lui a0, 0x0`; r75 at +0x128 `lui v1, 0x0`); exchanged +0x128 / +0x13c |
| `nonmatching/tu_00250FD0/func_00254AB0.c` | 0x160 | 97.7% | order | graph: lower colour free | r43 needs v1, but v0 comes first and nothing live with r43 can hold it (set at +0x50 `addu v0, v1, v0`) |
| `nonmatching/SceneCharaSel/func_002AABA0.c` | 0xb00 | 97.7% | code | graph: two need one colour | r424 and r441 both need s2, live together in ours (r424 set at +0x8b4 `sll s5, s2, 2`; r441 at +0xa00 `lhu v1, 0x0(s2)`) |
| `nonmatching/tu_0021DBE0/func_0021DBE0.c` | 0x3f0 | 97.6% | code | graph: split web | r55 is one value in ours but a3 at +0x38c and t9 at +0x208 in the original |
| `nonmatching/cmnparts/func_001AFF60.c` | 0x1f0 | 97.5% | order | graph: fixed register | ours has f13 at +0x6c where the original has f12 (best version `floatmid`) |
| `nonmatching/MiniMap/func_0021A820.c` | 0x3d0 | 97.5% | order | graph: lower colour free | r63 needs f2, but f1 comes first and nothing live with r63 can hold it (set at +0xb8 `lwc1 f2, 0x264(v1)`) |
| `nonmatching/tu_002C2160/func_002C44C0.c` | 0x380 | 97.3% | order | graph: two need one colour | r119 and r120 both need v1, live together in ours (+0x50 `lui v1` / +0x5c `lui v0`); also FPR r36 split (f0 at +0x7c, f1 at +0x64); exchanged +0x6c / +0x70 |
| `nonmatching/tu_002C2160/func_002C4840.c` | 0x380 | 97.3% | order | graph: two need one colour | the same as func_002C44C0 (sibling) |
| `nonmatching/tu_0020A1F0/func_0020F690.c` | 0x230 | 97.1% | order | graph: lower colour free | r53 needs a2, but v1 comes first and nothing live with r53 can hold it (set at +0x4 `lw a2, 0x10(a0)`); exchanged +0x10 / +0x14 |
| `nonmatching/tu_00236970/func_00236970.c` | 0x110 | 96.9% | order | graph: fixed register | ours has a1 at +0x20 where the original has a0 |
| `nonmatching/tu_00236970/func_002374F0.c` | 0x5a0 | 96.9% | order | no single move or swap | 1930 orders tried; s0 / s1 change places for four values: r35 s1 -> s0 (+0x30 `daddu s1, a3, zero`), r84 s0 -> s1 (+0x44 `lhu s0, 0x6(a1)`), r58 s1 -> s0 (+0x98 `andi s1, s0, 0xFFFF`), r96 s0 -> s1 (+0xa0 `addu s0, a0, a1`) - two moves, or coalescing |
| `nonmatching/tu_00327170/func_00329370.c` | 0x310 | 96.9% | code | registers agree: code | 194 / ours 192 insns; ours lacks two `nop` |
| `nonmatching/tu_00329680/func_00331B60.c` | 0x200 | 96.8% | order | **renumber** | swap the numbers of r85 and r87 (or r85 after r87 and last; r87 first, before r85). r87 v0 -> v1, set at +0x16c `addu v0, v0, sp`; r85 v1 -> v0, set at +0x170 `addiu v1, zero, 0x50` |
| `nonmatching/PartsSugo6/func_00298590.c` | 0x690 | 96.6% | code | graph: lower colour free | r338 needs a0, but v1 comes first and nothing live with r338 can hold it (set at +0x60c `andi v1, v1, 0x1`); exchanged +0x4 / +0xc, +0x614 / +0x61c |
| `nonmatching/StateBattle/func_001D9530.c` | 0x350 | 96.2% | code | registers agree: code | 210 / ours 209 insns; ours lacks one `addiu` (9 places differ) |
| `nonmatching/tu_0019D020/func_0019D730.c` | 0x320 | 96.0% | code | graph: split web | r66 is one value in ours but v1 at +0xa0 and a1 at +0x100; also FPR r36 split (f0 at +0xe0, f1 at +0xec) |
| `nonmatching/tu_001E2F60/func_001E4730.c` | 0x1f0 | 95.9% | code | graph: fixed register | ours has a0 at +0xf8 where the original has a2; exchanged +0xc8 / +0xcc |
| `nonmatching/sc_ctrl/func_001894D0.c` | 0xc0 | 95.7% | code | graph: lower colour free | r47 needs t0, but a1 comes first and nothing live with r47 can hold it (set at +0x3c `sltiu a1, a1, 0x1`) |
| `staging/nonmatching/tu_0019E2E0/func_0019E7D0.c` | 0x7f0 | 95.7% | code | graph: split web | r105 is one value in ours but a0 at +0x3c and a1 at +0xd0 in the original |
| `nonmatching/tu_001D5740/func_001D5740.c` | 0x290 | 95.7% | order | graph: lower colour free | r120 needs a2, but a1 comes first and nothing live with r120 can hold it (set at +0x1bc `or a1, a3, a2`); exchanged +0x1b0 / +0x1b4, +0x26c / +0x270 |
| `nonmatching/MiniMap/func_0021CC70.c` | 0xde0 | 95.7% | order | graph: split web | r605 is one value in ours but v1 at +0x4 and a0 at +0x718 (25 GPR virtuals to recolour); exchanged +0x470 / +0x478, +0x740 / +0x748 |
| `nonmatching/PartsSugo6/func_00298390.c` | 0x200 | 95.2% | order | graph: split web | r104 is one value in ours but a1 at +0x1c4 and a2 at +0x190; exchanged +0x19c / +0x1ac |

### Counts per verdict

| verdict | files | of them class order / code |
|---|---:|---|
| renumber (a single move or swap works) | 2 | 2 / 0 |
| registers agree: order (order only) | 10 | 10 / 0 |
| not colouring: order (order only) | 1 | 0 / 1 |
| registers agree: code (an instruction more / less) | 5 | 0 / 5 |
| no single move or swap | 1 | 1 / 0 |
| graph differs: split web | 9 | 5 / 4 |
| graph differs: a lower colour nothing live holds | 7 | 4 / 3 |
| graph differs: two values live together need one colour | 6 | 4 / 2 |
| graph differs: a fixed (argument / return) register | 4 | 2 / 2 |
| **total** | **45** | 28 / 17 |

### The leads for Parts B-D (renumber / order only, best first)

| # | function | score | verdict | the lead in one line |
|---:|---|---:|---|---|
| 1 | func_002CBBD0 | 99.9% | order | `lh a1, 0x204(s4)` above the index `subu`: first-block load order |
| 2 | func_0021F9B0 | 99.6% | order | the store of 1.0f to D_0039C0DC before its `mtc1` to f20 |
| 3 | func_00288190 | 99.6% | order | loop counter `= 0` after the `*a1 = 0x50` store (the counter in the `blez` slot) |
| 4 | func_002AD970 | 99.4% | order | `beq; nop` kept, then the load - an open class (guide §8); try at most a label two paths share |
| 5 | func_0018D8E0 | 99.3% | order | the arguments of func_0018D6C0: a2's sign extension last (in the `jal` slot) |
| 6 | func_00283830 | 99.3% | order | the byte store vs the next statement's `lui` / `sll` |
| 7 | func_001E39D0 | 99.1% | order | the arguments of func_001499F0: a1 before a2 |
| 8 | func_0024E240 | 99.1% | order | the arguments' order; the prototype of func_0015FB70 is missing in the file - first |
| 9 | func_001A72A0 | 98.3% | renumber | swap r70 (`lbu ... 0x8(v0)`) and r72 (`addu v0, a3, t0`) |
| 10 | func_00182810 | 98.1% | order | `a3 = 0` after the two `lwc1` and the `addiu t0` |
| 11 | func_00204C50 | 98.0% | not colouring: order | the pair +0x144 / +0x14c, and `sp + 0x60` computed again (ours copies a1) |
| 12 | func_00254940 | 98.0% | order | the counter `s0 = 0` before the store `*s4 = 0` |
| 13 | func_00331B60 | 96.8% | renumber | swap r85 (`addiu v1, zero, 0x50`) and r87 (`addu v0, v0, sp`) |

Part B = 1-6, Part C = 7-12, Part D = 13 and what the main session decides (below).

### Timing and cost

- The whole run: 99 s for the 45 files, three at a time (per file `mwcc_try` + `regwhatif`:
  median 5.0 s, max 29 s - func_001D9530 while the others ran). The table script ~1 s.
- Tool calls of this part: about 25.

### For the next review

- **Part D has one lead** (item 292 expects six per part; the table has 13). Proposal, best first:
  func_00331B60 (lead 13), func_002374F0 (no single move: the four values that trade s0 / s1 -
  a two-move question; one form may be enough to see whether it is coalescing), then the four best
  "registers agree: code" files: func_00346ED0 (lacks a `nop`), func_003037D0 (one `addiu`
  more), func_0015EB70 (one `nop` more), func_00329370 (lacks two `nop`). Or leave Part D at one
  lead and give its budget to item 294.
- The 26 "graph differs" files (list in the table) should get a header line "no
  declaration-order sweep (regwhatif: graph differs, batch 292)" - a real-build part can write
  them under `nonmatching/` (study mode does not commit that path); one is under
  `staging/nonmatching/` (func_0019E7D0) and Parts B-D could add it there.
- `docs/parked_triage.md` is stale by four rows (the matched functions above); `tools/check_parked.sh
  --triage` in the next real-build part refreshes it.
- `tools/regwhatif.py` on a parked file takes the version `best` or the first one, not the
  best-scoring one (`wall.py` / `check_parked.py` take the best-scoring one). A small tool fix for
  item 283's list: pick the best-scoring version (as `wall.py` does) when no `--version` is given.
- The lesson for the method: the register check pays off for `[regs]` (26 of 51 renumber) but
  not for `order` / `code` (2 of 45). For these classes the order sweeps of study 288 / 290 (first
  block's loads, argument order, the prototype) are the tool; the register check only rules out
  the 26 graph files.

## Part B

### Summary

- Leads 1-6 of Part A's list tried, each with `tools/regwhatif.py` (Part A's run, and for
  func_002AD970 a new run on another form) and at most three source forms (a `--variants` sweep
  with many copies counted as one form). **1 of 6 matched**: func_00283830 (tu_0027C110, 0xD90,
  99.3% -> MATCH) -> `staging/fixes/tu_0027C110__func_00283830.c`. The other five are under
  `nonmatching/` (study mode does not commit that path): their header lines are listed below
  for the real-build lane.
- The match was an **alias** question (a store and a load of two labels in one block), solved by
  study 284's rule. The five that did not match all have one instruction one slot off that **no
  source form moved at all** (every form scored exactly the same, or worse): a compiler-made value
  (a hoisted float constant's `mtc1`, a loop counter's `= 0`, an argument's sign extension, a
  loop's index `subu`) against a plain instruction. Statement order, two-definition locals,
  volatile reads, block-scoped pointers, for-init order and the pragmas do not reach them.

### Per function

| # | function | size | forms | result | what was tried / what made it match |
|---:|---|---:|---:|---|---|
| 1 | func_002CBBD0 | 0xc40 | 3 (348 versions) | 99.9% (2 bad), not matched | the loop's index `n - i` or the digit in the reused `v` at every place among the four r[] stores (240), a volatile / two-definition read of tgt[0] with the r[] stores permuted (96), a block-scoped lerp / tgt / byte pointer and the loop as do-while (12) |
| 2 | func_0021F9B0 | 0x450 | 3 (85 versions) | 99.6% (2 bad), not matched | 1.0f in a two-definition / volatile float local set after DC / E0 / 634 or at the top, DC stored from it or chained, DC as an int store (an extra lui), the loop's store as int bits (15); a read of D_0039C0DC into the loop's local, forwarded (12: same code, the mtc1 still first); the 57-pragma sweep (58) |
| 3 | func_00288190 | 0x810 | 3 (26 versions) | 99.6% (4 bad), not matched | for-init orders (`out[0] = 0x50, k = 0`, x / z in the init), k = 0 and the store as separate statements in both orders, 0x50 through v / c, `*out`, a guard `if (n > 0)`, a while loop (13); a volatile store, a block-local counter (96.7%), a pointer local to out, the minimum kept in a local (7); const views of the cell table for z / x and z / the first loop / every cell read (6) |
| 4 | func_002AD970 | 0x570 | 3 (190 versions) | 99.4% (3 bad), not matched | regwhatif on the "read after the test" form (the load stays after `beq; nop`, 36 bad): **renumber** - the D_0039C710 load (r92) numbered before the test's constant 0x18 (r91), or the two swapped; d as a two-definition local in the block, before c, at function scope, reused for D_0039C714 in one / both / all arms (11: all still 36 bad - the load's temporary keeps its number whatever d is); labels between the load and the test, a goto form (5: the load stays in the delay slot); the pragma sweep over `best`, the "after" form and the goto form (174) |
| 5 | func_0018D8E0 | 0x4b0 | 3 (16 versions) | 99.3% (4 bad), not matched | in a scratch copy of src/Field.c with the static func_0018D6C0 taking `long r` (it still matches) - the call with casts (3); standalone: (int) / (u32) pointer parameters, one of them int, hit through a two-definition long local, a volatile read, a u64 parameter (7); inline wrappers with an int / long / pointer parameter or the parameters reversed, casts on all three arguments, `*&hit` (6) |
| 6 | func_00283830 | 0xd90 | 2 (12 versions) | **MATCH** | the cleared bit of D_005C1287 at the head of steps 3 and 0x18 written as a byte offset of the board block: `((SgBits *)(D_005BE140 + 0x3147))->b1 = 0;` (b3 in step 0x18). Step 3 alone: 99.9% (step 0x18's address `addu` one slot early); both: MATCH. D_005C1289 / D_005C1815 as byte offsets too also match; either of them alone changes nothing |

Checks of the fix file (both MATCH, no `LABELS:` line, no warning):
```
tools/dk.sh python3 tools/mwcc_try.py src/tu_0027C110.c --variants staging/fixes/tu_0027C110__func_00283830.c -f func_00283830 -I scratch_b292/inc
tools/dk.sh python3 tools/mwcc_try.py src/tu_0027C110.c --variants staging/fixes/tu_0027C110__func_00283830.c -f func_00283830 --data
```
`--data` with `--variants` prints no data lines (exit 0). The function is a 26-case switch: the
part that applies the fix runs `--data` on `src/tu_0027C110.c` after `tools/apply_variant.py`
(its jump table then comes from C), then deletes `nonmatching/tu_0027C110/func_00283830.c`.

### The form that worked (for `docs/guide/index.md`)

- [order] a load from a big block (`T27_GAME->pl[j].f00` = D_005BE140 + 0x2E48 + j * 0x30) that
  the original keeps below a **bit-field store** to a label inside the block (D_005C1287 =
  D_005BE140 + 0x3147) -> write the label's bit-field store as a byte offset of the block,
  `((SgBits *)(D_005BE140 + 0x3147))->b1 = 0;` (func_00283830, 99.3% -> MATCH). Study 284's rule
  (idioms.md "A store (or load) of a separate label inside a big block", 7031-7040), now seen for
  a read-modify-write bit-field store; add "bit-field stores too" to that index line.

### Header lines for the real-build lane

One line each, for the parked file's header (under `nonmatching/`, so not written here):

- `nonmatching/tu_002C2160/func_002CBBD0.c`: "batch 292 (regwhatif: registers agree; 3 forms, 348
  versions, all 2 bad): the loop-top `subu` of n - i stays above the first `lh` whatever the
  source order - the index or the digit in the reused v at every place among the r[] stores, a
  volatile / two-definition read of tgt[0], a block-scoped lerp / tgt / byte pointer, the loop as
  do-while. Not statement order: a scheduler priority question."
- `nonmatching/StgAmbient/func_0021F9B0.c`: "batch 292 (regwhatif: registers agree; 3 forms, all
  2 bad): the `mtc1 v1, f20` of the hoisted 1.0f follows its `lui` whatever the source - 1.0f in a
  two-definition float local set after DC / E0 / 634, DC stored from it, a read of D_0039C0DC
  forwarded into the loop (same code), DC as an int store (an extra lui), the 57 pragmas."
- `nonmatching/tu_0027C110/func_00288190.c`: "batch 292 (regwhatif: registers agree; 3 forms, 26
  versions): k = 0 stays above the out[0] = 0x50 store - for-init orders, separate statements in
  both orders, 0x50 through a local, a while loop, a volatile store, a pointer to out, const views
  of the cell table: all 4 bad, a block-local counter 96.7%."
- `nonmatching/SceneCharaSel/func_002AD970.c`: "batch 292: regwhatif on the read-after-the-test
  form (load after `beq; nop`, 36 bad) says renumber: the D_0039C710 load (r92) before the test's
  constant 0x18 (r91, reused for cs_slot's case 0x18), or swap them; d as a two-definition local
  (block / function scope, reused for D_0039C714) leaves the load's number as it is; labels or a
  goto keep the load in the delay slot; pragmas over three forms: no change."
- `nonmatching/Field/func_0018D8E0.c`: "batch 292 (3 forms, all 4 bad): hit's sign extension for
  the long parameter is set up before a1 (a converted argument is evaluated before the plain
  ones; the original evaluates it last) - in the unit with the static func_0018D6C0 taking
  `long r` (it still matches with long), (int) / (u32) pointer parameters, a two-definition long
  local, inline wrappers (int / long / pointer, reversed parameters), casts on all arguments."

### What remains, and for the next review

- Part C (leads 7-12) as planned. Lesson for it: first look whether the two swapped instructions
  are **a store and a load of two labels in one block** (the alias rules: byte offset of the
  block, const table, a named local) - that kind was solvable here. A swap between a
  compiler-made value (a hoisted constant, a counter's `= 0`, an argument's conversion, a loop
  index) and a plain instruction did not move under any form in five functions; lead 12
  (func_00254940: `s0 = 0` against `*s4 = 0`) is that kind - one form at most, or skip it.
  Leads 7, 8 (argument order) should start with the callee's prototype (`index.md` [order]).
- `src/Field.c`: func_0018D6C0 still matches with its third parameter `long r` (as func_0018D8E0's
  sign extension of hit asks); worth setting when func_0018D8E0 is worked again.
- Tool: `tools/regwhatif.py` on a variants file outside `nonmatching/<Unit>/` compiles it
  standalone (no unit context: "';' expected" at the unit's own types) - pass the unit and the
  file: `regwhatif.py src/<Unit>.c func_X --variants FILE --version NAME`. A usage line in the
  docstring would save the next agent a run.
- Tool calls of this part: about 55.

## Part C

### Summary

- Leads 7-11 and 13 of Part A's list (the main session's decision: lead 12, func_00254940, left
  out), each with Part A's `tools/regwhatif.py` verdict, the alias check first, and at most three
  source forms (a `--variants` sweep counted as one form). **4 of 6 matched**, all with the
  first or second form:
  - func_001E39D0 (tu_001E2F60, 0x1C0, 99.1% -> MATCH) -> `staging/fixes/tu_001E2F60__func_001E39D0.c`
  - func_0024E240 (tu_0024DFE0, 0x380, 99.1% -> MATCH) -> `staging/fixes/tu_0024DFE0__func_0024E240.c`
  - func_00182810 (sc_ctrl, 0x1B0, 98.1% -> MATCH) -> `staging/fixes/sc_ctrl__func_00182810.c`
  - func_00331B60 (tu_00329680, 0x200, 96.8% -> MATCH) -> `staging/fixes/tu_00329680__func_00331B60.c`
- Two need an edit outside their fix file (written at the top of each fix file): func_001E39D0
  needs `include/model.h`'s func_001499F0 with a pointer third parameter and the matching edit of
  one call in `src/tu_00164810.c`; func_0024E240 needs `int kind` in `src/tu_0024DFE0.c`'s own
  declaration of func_00165450. func_00182810 brings two prototypes the unit lacks above it.
- Not matched (header lines below): func_001A72A0 (batch 165's open class "a scalar assignment
  numbers the right side first") and func_00204C50 (the caller reuses a1 after the static call).
- The two argument-order leads were **prototype** questions, as `index.md` [order] says ("a
  converted argument is evaluated before the plain ones"): the fix was in the callee's declaration,
  not in the caller's spelling. The two others were a declared local / statement order.

### Per function

| # | function | size | forms | result | what was tried / what made it match |
|---:|---|---:|---:|---|---|
| 7 | func_001E39D0 | 0x1c0 | 1 (3 versions) | **MATCH** | func_001499F0's third parameter as `Model *m2` (was `int a`; its definition in src/tu_00147B30.c takes a pointer): `&r->m[1]` is then a plain argument and a1 (m0) loads before a2, as the original. `r->m + 1` and `&D_0051F8A0[i].m[1]` match too |
| 8 | func_0024E240 | 0x380 | 2 (31 versions) | **MATCH** | the callee's view `func_00165450(Chara *c, int kind, u32 chara, u32 d, u32 e, u32 f, u32 g, u32 h)` and e / f / g as u32 block locals: the two converted u8 arguments (d, chara) load first, the plain int o->f118 last - the original's `lbu a3; andi a2; lw a1`. Form 1 (the unit's all-u32 view, 24 spellings of the locals / casts): 96.4% at best - u32 kind is itself a conversion and loads first. `int chara` or int e / f / g match too; u8 e / f / g add three andi |
| 9 | func_001A72A0 | 0x2d0 | 2 (19 versions) | 98.3% (4 bad), not matched | regwhatif: renumber - the remainder's byte (r70) after its destination GS + i (r72). The byte in a declared local (u8 / u32 / int, before / after p, read before / after p is set: 12, all 4 bad - substituted); p with two definitions (`p = GS; p += i`, also outside the loop), a copy q = p, the index through k (7): the two-definition forms break the unrolled main loop (57-75%), the others 4 bad. Batch 165's open class (idioms.md 4568-4574) |
| 10 | func_00182810 | 0x1b0 | 1 (120 versions) | **MATCH** | block 2's head as plain assignments (declarations without initialisers) in the order `e = map->pt; fy = y; best = NULL; m = 0xF0; fx = x;` - one `//%%perm` sweep over the 120 orders of the five statements; six match (03124 03142 03412 30124 30142 30412) |
| 11 | func_00204C50 | 0x340 | 1 (3 versions) | 98.0% (6 bad), not matched | not an alias question: the caller copies a1 (`daddu v0, a1`, &y still in a1 after the static call) where the original recomputes `addiu v0, sp, 0x60`. An empty asm statement with a `"$5"` clobber in the static callee func_00204B00 (at its end, in its early return, both): the callee still matches, the caller unchanged - MWCC's knowledge of what a static callee keeps does not come from asm clobbers. Our callee writes neither a1 nor a3 in its code, yet the original keeps a3 and not a1 across the call |
| 13 | func_00331B60 | 0x200 | 1 (10 versions) | **MATCH** | `s = list[r]; T329_GAME->pl[k].last = 0x50; T329_GAME->pl[k].sq = s;` with `int s` declared (after r, before r or as u8: all match) - the read in a declared local numbers list[r]'s address before the constant 0x50 (regwhatif: r85 after r87). Not: a pointer e = &list[r] (96.8%), the store as a byte offset of D_005BE140 (76.7%), sq stored first (97.6%) |

Functions tried: 6; matched: 4 (0x1c0 + 0x380 + 0x1b0 + 0x200 = 0xBC0 bytes).

### Checks of the fix files

Run against copies of the live files (batch 269 was running: no `mwcc_try` on `src/`), each with
the one edit its header names; all four `fix MATCH 0 bad`, no `LABELS:` line, no warning:

```
mkdir -p scratch_b292/final/inc && cp include/*.h scratch_b292/final/inc/
sed -i 's/Model \*m, int a);/Model *m, Model *m2);/' scratch_b292/final/inc/model.h
cp src/tu_001E2F60.c src/tu_0024DFE0.c src/sc_ctrl.c src/tu_00329680.c scratch_b292/final/
sed -i 's/func_00165450(Chara \*c, u32 kind,/func_00165450(Chara *c, int kind,/' scratch_b292/final/tu_0024DFE0.c
tools/dk.sh python3 tools/mwcc_try.py scratch_b292/final/tu_001E2F60.c --variants staging/fixes/tu_001E2F60__func_001E39D0.c -f func_001E39D0 -I scratch_b292/final/inc
tools/dk.sh python3 tools/mwcc_try.py scratch_b292/final/tu_0024DFE0.c --variants staging/fixes/tu_0024DFE0__func_0024E240.c -f func_0024E240
tools/dk.sh python3 tools/mwcc_try.py scratch_b292/final/sc_ctrl.c --variants staging/fixes/sc_ctrl__func_00182810.c -f func_00182810
tools/dk.sh python3 tools/mwcc_try.py scratch_b292/final/tu_00329680.c --variants staging/fixes/tu_00329680__func_00331B60.c -f func_00331B60
```

Whole units with the fix applied (`tools/apply_variant.py <copy> <fix file> fix`, then
`mwcc_try.py <copy> --data`): tu_001E2F60 63/63 (with the pointer prototype), tu_0024DFE0 8/8
(with `int kind`: func_0024E5C0 stays matched), sc_ctrl 119/119 (rodata OK), tu_00329680 33/33
(rodata layout OK). The other callers of func_001499F0 with the pointer prototype:
src/tu_00164810.c 8/8 (its call written `&res->fE0` instead of `(int)&res->fE0`),
src/tu_002EC250.c 15/15, src/Weapon.c 23/23 (they pass 0). func_001499F0's definition
(src/tu_00147B30.c) has its own types and does not include `model.h`'s prototype.

For the real-build part that applies them: func_001E39D0 = `include/model.h` line
`void func_001499F0(ModelInst2 *p, Model *m, Model *m2);` + src/tu_00164810.c func_00164F30's call
`&res->fE0` + the fix (then `tools/check_parked.sh`: a parked file that calls func_001499F0 with an
int would break); func_0024E240 = src/tu_0024DFE0.c line 75 `int kind` + the fix; func_00182810 =
the fix (its two prototypes go above func_00182810 - sc_ctrl.c declares func_00219AA0 only at
line ~2436 and func_001F8580 not at all; an identical second declaration compiles); func_00331B60
= the fix alone. Then delete the four parked files (`nonmatching/tu_001E2F60/func_001E39D0.c`,
`nonmatching/tu_0024DFE0/func_0024E240.c`, `nonmatching/sc_ctrl/func_00182810.c`,
`nonmatching/tu_00329680/func_00331B60.c`).

### The forms that worked (for `docs/guide/index.md`)

- [order] Argument loads in the wrong order where one argument is passed through a cast
  (`(int)&r->m[1]`) -> give the callee's parameter the argument's real type (a pointer): the
  converted argument was evaluated first (func_001E39D0; the prototype rule of batch 87, idioms.md
  6665-6669, again).
- [order] A plain int argument the original loads LAST behind u8 values -> the caller's view of
  the callee with `int` for that parameter and u32 for the u8 ones: the converted u8 arguments go
  first (right to left), the plain one after them (func_0024E240: `(Chara *, int kind, u32 chara,
  u32 d, ...)`; an all-u32 view loads the int first, an all-u8 view loads it first too).
- [order] `best = NULL` (a preset 0) one slot early among loads of a block head -> declare the
  locals without initialisers and sweep the order of the head's plain assignments
  (`//%%perm`, 120 orders of five statements in one compile; func_00182810).
- [regs] A constant store and an indexed stack-array load swapped (regwhatif: the constant after
  the address) -> read the array element into a declared local before the constant's store, then
  store the local (func_00331B60; a pointer local to the element does not do it).

### Header lines for the real-build lane

- `nonmatching/tu_001A1EB0/func_001A72A0.c`: "batch 292 (regwhatif: renumber - the remainder's byte
  after GS + i; 2 forms, 19 versions): the byte in a declared local (u8 / u32 / int, either
  declaration and statement order) is substituted (4 bad); p with two definitions or a copy breaks
  the unrolled main loop (57-75%). Batch 165's open class; no new lead."
- `nonmatching/tu_00204B00/func_00204C50.c`: "batch 292 (1 form): an empty asm statement with a
  "$5" clobber in func_00204B00 (end / early return / both) keeps the callee matched and changes
  nothing in the caller - MWCC does not take a static callee's kept registers from asm clobbers.
  Our callee writes neither a1 nor a3, yet the original keeps only a3: look for what the original
  callee did with b (a1) - a reassigned parameter, another helper - not for clobbers."

### What remains, and for the next review

- Item 292 is complete with this part (Part D dropped by the decision). Over Parts B and C: 12
  leads, **5 matched** (func_00283830, func_001E39D0, func_0024E240, func_00182810, func_00331B60).
  What separated them: the matches were a declaration question (an alias view, the callee's
  prototype, a declared local, plain assignments in a swept order); every miss had a compiler-made
  value one slot off. The rule "alias / prototype / declared local first, one form for a
  compiler-made value" held in both parts.
- The four fix files need a real-build part to apply them (list above); two of them change a
  declaration other units share (`include/model.h`: run `tools/check_parked.sh`).
- `nonmatching/sc_ctrl/func_00182810.c` (superseded by the fix) declares func_00219AA0 as
  `(int a, int b)`, which no longer compiles as a variant against sc_ctrl.c (a redeclaration:
  the unit's spelling `(int k, int on)` is below the function) - moot once the fix is applied.
- func_0018D8E0 (Part B, lead 5): the converted argument (hit's sign extension for a `long`
  parameter) is the one the original sets last; today's two matches confirm that converted
  arguments are evaluated first, so its fix is probably a view in which the other arguments are
  converted too or hit's parameter is not - worth one form when it is worked again.
- Tool calls of this part: about 45.
