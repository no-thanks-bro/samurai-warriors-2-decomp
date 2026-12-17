# Batch 242 — harness-only: the nine rows after tu_002488C0.c, 0x24A2C0-0x24E980 (staging)

## Summary

Queue item 242: 31 functions of the item (0x24AAE0, 0x1490, is not part of it and stays asm).
Four staging files written, 23 functions MATCH (all four files `VERIFY PASS`, `--data` clean,
no `LABELS:` line), 3 parked (one run of `tools/pragma_variants.py --set core` each), 5 not
attempted (budget: 0x24BF70, 0x24C240, 0x24C7F0, 0x24CA70, 0x24D1D0).

| file | rows | functions | MATCH | parked |
|---|---|---|---|---|
| staging/tu_0024A2C0.c | tu_0024A2C0 | 7 | 7 | - |
| staging/tu_0024D360.c | tu_0024D360 + tu_0024D480 | 7 | 7 | - |
| staging/tu_0024DAA0.c | tu_0024DAA0 | 3 | 2 | func_0024DB00 83.0% |
| staging/tu_0024DFE0.c | tu_0024DFE0 + tu_0024E5C0 | 8 | 7 | func_0024E240 99.1% |
| (none yet) | tu_0024A750 | 1 (+0x24AAE0) | 0 | func_0024A750 44.3% |
| (none yet) | tu_0024BF70, tu_0024C7F0 | 5 | - | - |

`tools/loop_guards.py --unit` was run on every row first (no guard-shaped loops). All files
use no .rodata (`tools/rodata_range.py --staging`: "leave the rodata column empty"); the
.sbss / .data the C reads stays `extern` under its label.

Scratch helper (git-ignored, not a tool): `scratch_b242/ins.py STAGING FUNCS` replaces each
`/* func_X: asm */` placeholder (or an existing `//@`-tagged definition) of STAGING with the
`//@`-tagged functions of FUNCS - a quick way to drop a draft file of several functions into a
staging file. Worth a real tool if others want it.

## Per function

| function | size | result | runs | notes |
|---|---|---|---|---|
| func_0024A2C0 | 0xB0 | MATCH | 1 | .sbss D_0039C6A4 (only user) |
| func_0024A370 | 0xD0 | MATCH | 1 | |
| func_0024A440 | 0xC0 | MATCH | 1 | effect func_001CEF70 used for its v0 (see conflicts) |
| func_0024A500 | 0x80 | MATCH | 3 | `if (m->f30->f18 & 0x400000) return 1; return 0;` |
| func_0024A580 | 0x110 | MATCH | 3 | a 0x40 hit block (SecHit + 0x10) for the frame; `f00 < 3U` |
| func_0024A690 | 0x70 | MATCH | 3 | the tests nested in one `if`, the Mov view from a cast |
| func_0024A700 | 0x50 | MATCH | 3 | the early return first, then the view |
| func_0024D360 | 0x120 | MATCH | 1 | |
| func_0024D480 | 0x350 | MATCH | 5 | stack order = declarations reversed; record pointer through an inline `&t[k]`; x, z, then `y = 0; w = 0; y -= 400.0f` |
| func_0024D7D0 | 0x1D0 | MATCH | 4 | same idioms |
| func_0024D9A0 | 0x60 | MATCH | 1 | `(u16)c->f15E % 16 == 0` |
| func_0024DA00 / DA10 | 0x10 | MATCH | 1 | |
| func_0024DA20 | 0x80 | MATCH | 1 | |
| func_0024DAA0 / DAD0 | 0x30 | MATCH | 1 | |
| func_0024DB00 | 0x4E0 | parked 83.0% | 12 | see Parked |
| func_0024DFE0 | 0x120 | MATCH | 2 | static; if-chains with range tests (switches give jump-free compare trees of another shape) |
| func_0024E100 | 0x140 | MATCH | 2 | static; `p = l;` assigned after the declarations |
| func_0024E240 | 0x380 | parked 99.1% | 8 | see Parked |
| func_0024E5C0 | 0x200 | MATCH | 4 | e / f / g as `u32` locals declared after the other locals |
| func_0024E7C0 | 0x60 | MATCH | 1 | |
| func_0024E820 | 0x120 | MATCH | 2 | two enum booleans (`T24EBool`) keep the materialised ORs |
| func_0024E940 / E970 | 0x30 / 0x10 | MATCH | 1 | |
| func_0024A750 | 0x390 | parked 44.3% | 3 | see Parked |

## Parked

- **func_0024E240** (staging/nonmatching/tu_0024DFE0/func_0024E240.c) best 99.1%, 4 bad,
  scheduling only: the original loads `o->f118` (a1) after the masked id of `t24e_id(o)` (a2).
  That score needs `func_00165450(Chara *, int, u8, u8, u8, u8, u8, int)`; with the real u32
  prototype (which staging/tu_0024DFE0.c keeps for func_0024E5C0) the best was 96.4%. Untried:
  e / f / g as `u32` locals at the top after the other locals - the form that matched
  func_0024E5C0 with the u32 prototype. That is the first thing to try.
- **func_0024DB00** (staging/nonmatching/tu_0024DAA0/func_0024DB00.c) best 83.0%: cases 0 / 1
  / 2 match exactly under `#pragma opt_propagation off` with the table value read into a
  local first; case 3 (all three buffs) keeps 60.0f in $f20 over the calls (frame 0x60, one
  swc1) where the original reloads it per block and keeps `p = &pl[side]` / `&p->f1C` in
  s0 / s1. Without the pragma the best was 65.7%. Template: the parked file is the base; the
  variants were spelled with `tools/gen_variants.py` parts DECL / VT / ORD / TB / MAC / C3.
- **func_0024A750** (staging/nonmatching/tu_0024A750/func_0024A750.c) best 44.3%: control flow
  and constants right, registers wrong; ours hoists c + 0xE0 and c + 0x220 (cast views) out of
  the loop, which the original reads as lwc1 0xE0(a0) / lw 0x40(t9). Also `daddiu a1, zero,
  0xAE` (ours addiu). Untried: `Mov *m = &c->m` with f40 through a Mov view, a QVec view for
  0xE0, an s64 def.

## New idioms (for the guide, if the review agrees)

- *Arguments passed to `u32` parameters from byte fields loaded before a call*
  (func_0024E5C0): `u8` locals give an `andi 0xFF` per argument, `u32` locals declared first
  give the wrong registers; `u32` locals declared AFTER all the other locals (assigned at the
  top in the original's order) matched (s1 / s6 / s7 as the original).
- *A buff block whose table load the original schedules first, then the player word*
  (func_0024DB00 cases 0-2): no statement order or inline changed the schedule (forward
  substitution); a volatile pin moved the chain but broke the address folding; `#pragma
  opt_propagation off` around the function with `int s = tbl[lv][j]; v = 60.0f * s / 60.0f;
  tm = &..; flag |= ..;` matched those cases exactly. A pragma sweep result worth reading
  before more spellings.
- *A u8 kind test against a list plus a range*: `id == 0x1C || ... || (u32)(id - 0x36) < 4`
  (func_0024DFE0; the `switch` and the `>= && <=` forms gave other compare trees).
- *Materialised booleans set in two steps* (`int on1 = 1; ... if (!a && !b) on1 = 0;`):
  enum-typed locals (func_0024E820), as the guide's enum-boolean rule.
- *Saved u8 / f32 locals of a save / restore pair*: their load order follows the assignment
  order; s15A before s15B fixed func_0024E240's f160 load (one of 24 orders).

## Promotion lists

All four go into config/units.csv between `tu_002488C0` (line 108) and `tu_0024EDC0`
(line 109), in address order, with the asm rows tu_0024A750 (0x24A750-0x24BF70),
tu_0024BF70 and tu_0024C7F0 (0x24BF70-0x24D360) left as they are between them. Text ranges
below; rodata / data / sbss columns empty: the C keeps D_0039C6A4 (.sbss, 0x24A2C0's only)
and D_0036C370 (.data, func_0024DB00's table, still asm) `extern` - the review should check
that an empty data column keeps the row's asm data in the build (batch 240 did the same).

### staging/tu_0024A2C0.c

- config/units.csv: `tu_0024A2C0,c,0x24A2C0-0x24A750,,,`.
- Linkage: all seven global (tu_00151020 func_0015AEF0 / func_0015C240 table, tu_00164C10,
  StateBattle func_001D8F20, tu_002413E0, tu_00258A10, tu_002F5C40, tu_0033AAC0, tu_0033BAB0,
  and the asm 0x24AAE0 / 0x24C240 / 0x24CA70).
- Conflict: func_001CEF70 is `void` in effect.h, but func_0024A440 uses its v0; the staging
  file declares it locally as `void *func_001CEF70(int id, Chara *o, int b, int c)` and does
  not include effect.h. At promotion: either change effect.h's prototype to return the
  effect (check effect.c's definition and its callers) or keep the local prototype.

### staging/tu_0024D360.c

- config/units.csv: `tu_0024D360,c,0x24D360-0x24DAA0,,,` (rows tu_0024D360 + tu_0024D480).
- Linkage: global func_0024D360 / DA00 / DA10 (func_0015AEF0), func_0024D9A0 / DA20
  (func_0015EE50); func_0024D480 / D7D0 have no caller outside (D9A0, DA20) - matched global;
  run tools/static_scan.py at promotion.

### staging/tu_0024DAA0.c

- config/units.csv: `tu_0024DAA0,c,0x24DAA0-0x24DFE0,,,` (only once func_0024DB00 is C or
  stays as its parked asm; .data 0x36C370-0x36C390 is func_0024DB00's).
- Linkage: all three global (func_0015AEF0).

### staging/tu_0024DFE0.c

- config/units.csv: `tu_0024DFE0,c,0x24DFE0-0x24E980,,,` (rows tu_0024DFE0 + tu_0024E5C0).
- Linkage: static func_0024DFE0 / func_0024E100 (only callers func_0024E100 / func_0024E240,
  which keep a0..t4 / a3, t0 across the calls - evidence); func_0024E240 stays asm (parked)
  and calls the two statics: the guide's "static C function whose only caller is asm" case
  (the asm `jal` links to the local symbol). Global: func_0024E240, E5C0, E7C0, E820, E940,
  E970.
- func_00165450 is declared with the u32 parameters of its definition (tu_001652F0.c).

## Unit boundary

Evidence used: tools/users.py on every function, the register use around same-file calls,
and the data each function reads.

- **Static evidence**: func_0024C240 keeps t9 (func_001C5E80's result) across its calls of
  func_0024BF70 -> 0x24BF70 is a static function of the same file (BF70 row);
  func_0024E100 keeps a0..t4 across `jal func_0024DFE0` and func_0024E240 keeps a3 / t0
  across its calls of func_0024E100 -> both callees static, same file (DFE0 row).
- **Calls across rows**: only func_0024D9A0 / DA20 -> D480 / D7D0 (inside tu_0024D480) and
  func_0024E240 -> E100 -> DFE0 (inside tu_0024DFE0); 0x24AAE0 calls func_0024A500 /
  A580 / E5C0 and 0x24C240 / 0x24CA70 call A500 / A690 (other rows), which says nothing
  about files (globals).
- **Data**: each row's data is used only inside it (D_0039C6A4 by 0x24A2C0, D_00389C98 by
  0x24AAE0, D_00389CA0 by 0x24CA70, D_0036C370.. by 0x24DB00); all functions are 16-aligned;
  the .rodata / .data orders are consistent with any grouping, so they do not decide.
- **Table order**: func_0015AEF0 dispatches D360, DB00, DAA0, DAD0, E240, func_001D80B0,
  E940, E820, E970, DA00, DA10 - not address order, no evidence.

### staging/tu_0024A2C0.c

One row, kept alone: seven small global tests of the current action used by several units;
no call to or from the rows after it except as globals. Alternative (hint only): one
"action select" file 0x24A2C0-0x24D360 with the three twin helpers 0x24A750 / 0x24BF70 /
0x24C7F0 and their pickers (they share an inline "record fits the level" with stray nops).

### staging/tu_0024D360.c

Rows tu_0024D360 + tu_0024D480 joined - a hint, not evidence: func_0024D360 sets the
status (f183, b19D_6, f15E) that func_0024D9A0 tests every 16 frames to spawn the effects
of D480 / D7D0. Alternative: the two rows as two files.

### staging/tu_0024DAA0.c

One row (its own .data). Alternative (hint): one "item effects" file 0x24D360-0x24E980
(all are started from func_0015AEF0 with the item record and share the `f15E = 600` timers).

### staging/tu_0024DFE0.c

Rows tu_0024DFE0 + tu_0024E5C0 joined - a hint: the transform pair (func_0024E240 sets
b19E_2, func_0024E5C0 clears it) with the same save / restore of f15A / f15B / f160 / f164
and the same three-escort loop; the static evidence covers only the DFE0 row itself.

### tu_0024A750, tu_0024BF70, tu_0024C7F0 (no staging file yet)

Planned as one file per row: each is a static helper (0x24A750 / 0x24BF70 / 0x24C7F0) above
its picker(s) (0x24AAE0 / 0x24C240 / 0x24CA70 + 0x24D1D0); the BF70 helper is proven static
(above). The parked func_0024A750 holds the motion-set views for all three.

## What remains

- func_0024E240: one run with u32 e / f / g declared at the top (Parked).
- func_0024BF70, func_0024C7F0, func_0024D1D0 (small) and func_0024C240 (0x5B0),
  func_0024CA70 (0x760, uses D_00389CA0) - not attempted; write staging/tu_0024BF70.c and
  staging/tu_0024C7F0.c with the static helper above its pickers.
- func_0024A750 (44.3%) and func_0024DB00 (83.0%): the untried items in their headers.
- func_0024AAE0 (0x1490) is outside this item.

## For the next review

- Is `#pragma opt_propagation off` acceptable as the final form of func_0024DB00 if its
  case 3 is solved? Cases 0-2 match only with it.
- The effect.h / func_001CEF70 return type (promotion list of tu_0024A2C0.c).
- Empty data columns for C units whose row has .data / .sbss (tu_0024A2C0's D_0039C6A4,
  tu_0024DAA0's D_0036C370): confirm the build keeps the asm data.
- The boundary joins D360 + D480 and DFE0 + E5C0 rest on hints only.
