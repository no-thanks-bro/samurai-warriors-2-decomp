# Loop-label alignment follow-up: which labels MWCC pads, and the switch that turns it off

Scope: harness only (no `src/` edits). Targets: effect 0x1C7E30 (parked 87.7%, "one extra nop per
rolled loop"), its dependants 0x1C9D30 / 0x1C9FE0, and sc_ctrl 0x182B70 ("padding nops").

**Result: all four MATCH.**

| function | before | after | harness line | fix file |
|---|---|---|---|---|
| effect 0x1C7E30 | 87.7% (103 bad, comp 530) | **MATCH** | `src/effect.c --variants staging/fixes/effect__func_001C7E30.c`: `rlds_on MATCH 0 bad comp 523 100.0%` | `staging/fixes/effect__func_001C7E30.c` |
| effect 0x1C9D30 | 35.9% (needs 1C7E30 in C) | **MATCH** | unit copy with 1C7E30 applied: `parked MATCH 0 bad comp 33 100.0%`; `--data -q` 149/149, exit 0 | `staging/fixes/effect__func_001C9D30.c` |
| effect 0x1C9FE0 | never attempted | **MATCH** (3 runs) | unit copy with 1C7E30 + 1C9D30 + type edits: `first MATCH 0 bad comp 358 100.0%`; `--data -q` 150/150, exit 0 | `staging/fixes/effect__func_001C9FE0.c` |
| sc_ctrl 0x182B70 | never attempted | **MATCH** | `src/sc_ctrl.c --variants staging/fixes/sc_ctrl__func_00182B70.c`: `tern_const_first MATCH 0 bad comp 27 100.0%`; unit copy `--data -q` 98/98, exit 0 (enum form; the ternary form is the same code) | `staging/fixes/sc_ctrl__func_00182B70.c` |

[V] = verified here by a compile or an ELF scan; [I] = inference.

## 1. The rule

**MWCC pads with nops so that a branch-target label is 8-aligned exactly when the code right
before the label (the block that falls into it, or whose branch delay slot precedes it) belongs
to a loop.** Labels after code outside every loop are never padded; `#pragma
opt_returnloopdepthinstatementvalue on` (state at the function's closing brace) turns the padding
off for the whole function and changes nothing else in 0x1C7E30.

Consequences [V, synthetic m-series below + ELF scan]:
- loop head entered from the pre-header: **not** aligned (the pre-header is outside the loop);
  an inner loop head (preceded by outer-loop code): aligned;
- join label of an if / if-else inside a loop body: aligned;
- label right after a loop's back edge (the latch's delay slot is in the loop), e.g. the guard's
  skip target or the next `if` test: aligned; a fall-through after the back edge that is not a
  branch target gets nothing (only labels are aligned);
- the continuation after an arm that leaves the loop (`return`, `break` arm ending in `b out`):
  **not** aligned (that arm is not in the natural loop);
- straight-line code: never.

Exceptions seen in matched C code (labels after in-loop code that are still unaligned) [V scan]:
labels created by late expansions - the divide-by-zero check (`bnez; divu; break 7; L:`) and signed
`/ 2^n` (`bgez; sra; addiu; sra; L:`) - and the labels of selects / conditional assignments MWCC
rebuilt into conditional expressions (`docs/notes/select_study.md`: a rebuilt select is never
aligned).

### ELF check of the rule [V] (`scratch_align/scan_rule2.py`, real CFG + natural loops)

| | functions with loops | labels after in-loop code | of which unaligned | padded labels after code outside loops |
|---|---|---|---|---|
| C-matched | 275 | 692 | 71 (5 `break 7`, 7 `/2^n`, 59 rebuilt-select / conditional-assignment shapes) | **0** |
| asm | 1201 | 7335 | 1257 | 2 |

So padding never appears after out-of-loop code (0 / 2 in thousands); the unaligned in-loop
cases are the known exceptions, plus functions compiled without alignment like 0x1C7E30.

## 2. Characterisation from matched code [V]

`scratch_align/scan_kinds.py` (labels by kind, C-matched functions): loop heads 227 unaligned /
12 padded (the padded ones are inner heads: e.g. sc_ctrl 0x186220 `1862E0`, preceded by the
outer test block); in-body forward targets 185 padded / 72 unaligned (the unaligned ones follow a
`return` / `break` arm or are rebuilt selects - e.g. SceneTitle 0x2A8900 `2A8924`, StgTexture
0x1FCB00 `1FCB64`, both after `b <return>`); entry-test labels of `b test` loops 11 padded /
2 unaligned (sc_ubase 0x19A780, labels after a return arm); exits right after a back edge 13 / 13
aligned. Matched examples with both kinds: effect 0x1CDC70 (head `1CDCAC` unaligned, if-join
`1CDCC8` padded), 0x1CB580 (heads unaligned, exit `1CB630` padded after the latch).

0x1C7E30's original: 35 labels, 22 at addresses ending in 4 / C, **no** padding nop anywhere -
including the `b test` labels and the labels after each loop, which every other function pads.

## 3. Levers

### 3a. On 0x1C7E30 itself (one `--variants` run, 16 bodies; target: 0 pads, 523 insns)

Pads = non-delay nops right before a branch-target label in our output (`scratch_align/countpads.py`).

| lever (fx_rndn helper / around the function) | pads | comp | score |
|---|---|---|---|
| base: `for (i = 0; i < n; i++)` in the inline, u32 | 7 | 530 | 87.7% |
| goto loop, test at the bottom (`goto t; b: ...; t: if (i < n) goto b;`) | 7 | 530 | 87.7% |
| goto loop, test at the top | 6 | 530 | 37.5% |
| `while` | 7 | 530 | 87.7% |
| `if (n) do {} while (++i < n)` | 6 | 514 | 63.9% |
| `int` counter / bound | 7 | 530 | 95.1% (other registers) |
| pointer IV (`for (; p < e; p++, r++)`) | 7 | 532 | 33.1% |
| `#pragma optimize_for_size on` | **0** | 517 | 47.6% (no pads, but other code) |
| `opt_loop_invariants off` | 12 | 542 | 57.7% |
| `opt_strength_reduction off`, `opt_propagation off`, `opt_unroll_loops off`, `opt_rebuildconditionals off` | 7 | 530 | 87.7% (no effect) |
| `opt_returnloopdepthinstatementvalue on` around the inline helper only | 7 | 530 | 87.7% (caller's state wins) |
| `opt_returnloopdepthinstatementvalue off` (explicit) | 7 | 530 | 87.7% (= default) |
| **`opt_returnloopdepthinstatementvalue on` around the function** | **0** | **523** | **MATCH** |

### 3b. Synthetic functions (`scratch_align/vsyn.c`, each in two versions shifted by one instruction)

| construct | label | shift A | shift B | aligned? |
|---|---|---|---|---|
| `for { if (a[i] > 5) a[i] = 0; s += ...; }` | if-join | `20` a | `28` **P** | yes |
| same | loop head | `0C` u | `10` a | no |
| same | after the latch (guard target) | `38` a | `40` a | yes |
| `for { if (..) return i; a[i] = 1; }` | continuation after the return arm | `24` u | `28` a | no |
| same | `return -1` after the latch | `38` a | `40` **P** | yes |
| `for { if (..) { a[0] = 2; break; } a[i] = 1; }` | continuation after the break arm | `2C` u | `30` a | no |
| same | exit after the latch | `40` a | `48` **P** | yes |
| nested `for { for {} }` | inner head | `60` **P** | `68` **P** | yes |
| same | outer head | `18` a | `1C` u | no |
| straight-line if / else | both labels | `18` a, `20` a | `1C` u, `24` u | no |
| first row under `opt_returnloopdepthinstatementvalue on` | if-join, exit | `20` a, `38` a | `24` u, `3C` u | no |

(u = address ends in 4 / C, P = 8-aligned with a padding nop, a = 8-aligned without one.)

## 4. Per target

- **0x1C7E30: MATCH** with the parked body unchanged, wrapped in `#pragma push` /
  `#pragma opt_returnloopdepthinstatementvalue on` / ... / `#pragma pop`, still `static`.
  No source form found for the original's missing alignment (all loop forms keep the pads;
  `optimize_for_size on` drops them but changes the code elsewhere). Why the original has none
  is unknown [I]: perhaps a different build setting for that function; the pragma reproduces it
  byte for byte, so use it.
- **0x1C9D30: MATCH**, parked body unchanged, once 0x1C7E30 is static C before it.
- **0x1C9FE0: MATCH** (first decompilation, 3 runs: 79.9% -> 93.6% -> MATCH). Needs type edits in
  `src/effect.c` (FxTbl f14 / f18 / f1C tables, FxNodeB f4..f10 / f24, FxAnim f0, FxBfeObj f0 /
  f14 / f18 - listed in the fix file). Spelling points: the random value as `h = 0.5f * r` in a
  local then `(f32)h - (f32)(r / 65535.0f * k)`; the f270 word as a local stored in both arms
  (kept in v0 across the three static calls); FxLists.f60 row 3 through a typed element view;
  vu0CopyMatrix / vu0CopyVector for the m320 copy.
- **0x182B70: MATCH**: an in-loop select with the constant arm first
  (`s += i >= D_004E2F84[0] ? 0 : w[i];`, or the if/else into an int or enum local). Its three
  padding nops are just the default rule (labels after in-loop code); nothing special was needed.
  `i < n ? w[i] : 0` gives `sltu at; beqz` (6 bad). Fields at 0x44D8 / 0x4508 of D_004DEAB0 lie
  past `GameState`'s declared end: the fix uses a local view struct.

## 5. Where else the switch may apply [I: heuristic]

asm functions with loops, no in-loop padding at all and >= 2 unaligned fall-through labels after
in-loop code (`scan_rule2.py` candidates): tu_002ED2E0 0x2F1470, tu_002C2160 0x2C4840 / 0x2C44C0,
sc_ctrl 0x1851C0, tu_002BBF00 0x2C1570 / 0x2BD0F0 / 0x2BCC40, tu_001F5F00 0x1F6A10 (+ weaker ones
with 2 labels). The heuristic also flags two C functions that matched without the pragma
(PartsSugo6 0x2948C0, sc_ubase 0x19A780: rebuilt selects), so check each by hand: the sign is
"labels after in-loop code at addresses ending in 4 / C, and no `nop` before any label".

## 6. For the guide (§6)

Worth one idiom line: *"No padding nop before any label in a function with loops (if-joins /
loop-exit labels at addresses ending in 4 / C) = `#pragma push` / `#pragma
opt_returnloopdepthinstatementvalue on` / ... / `#pragma pop` around that function (effect
0x1C7E30). Default rule: MWCC 8-aligns every label whose preceding code is in a loop (not loop
heads entered from outside, not the code after a return / break arm, not rebuilt selects,
not `break 7` / `/2^n` labels)."* This also refines the §6 line "MWCC pads short loops ... and
leaves nops before labels by itself".

## Runs and files

Compile runs: 25 (some were verification repeats): 1C7E30 4, 1C9D30 1, unit `--data` 5, lever
sweep 2 (16 bodies, plus its `--diff`), synthetic 1, 182B70 3, 1C9FE0 3 + unit 1, fix-file
re-checks 4. ELF scans (no compile): `scan_loops.py`, `scan_kinds.py`, `scan_rule.py` (region
version, superseded), `scan_rule2.py`.
Scratch (git-ignored) `scratch_align/`: unit copies `effect.c` (1C7E30 + 1C9D30 in C),
`effect9.c` (+ 1C9FE0 + type edits), `effect9b.c` (type edits, 1C9FE0 asm), `sc_ctrl.c` (182B70),
`effect0.c` / `sc_ctrl0.c` (plain copies), variant files `v1.c`, `vlev.c`, `vsyn.c`, `v2b70*.c`,
`v9fe0*.c`, analysers `countpads.py`, `labels.py`, `scan_*.py`.
