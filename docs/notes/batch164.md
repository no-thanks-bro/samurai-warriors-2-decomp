# Batch 164 (real build): tu_00245B90 promoted; func_00247240 and func_002F5690 MATCH

Queue item 164.

## Summary

- **Step 1**: batch 162's staging file is the new C unit **tu_00245B90**
  (`tu_00245B90,c,0x245B90-0x248460,0x389BE0-0x389C88,,`, between SeManager and sc_sysmsg),
  with `tools/promote.py`; `staging/nonmatching/tu_00245B90/` moved to `nonmatching/`,
  `staging/tu_00245B90.c` deleted. The first build was **16 bytes short**: the `""` of
  func_002481A0 is 4-aligned in our compile and landed at 0x389C1C, right after jtbl_00389BF0;
  the original has it at 0x389C20 (8- or 16-aligned). Fixed with a function-local
  `static const char empty[16] = "";` (16-aligned, 16 zero bytes = splat's D_00389C20) - sha1 OK.
  `--data` does not see this (it compares contents, not spacing).
- **Step 2**: **func_00247240 MATCH** (run 3 of 4): its three early exits are one `||` chain,
  `if (!(g->flags & 1) || (u = g->u[0]) == NULL || !t245_unit_ok(u)) return;` (the guide's
  batch 56 / 127 rule; the `default: return;` then gets the unfilled `b epilogue; nop` by
  itself). func_00247FA0 stays parked at 93.0% (4 runs, 334 versions, nothing moved).
  tu_00245B90 is **24 / 25** in C.
- **Step 3**: **func_002F5690 MATCH** (tu_002F3C20, 0x5B0, VU0; the item 163 leftover) at run 6
  of 12; tu_002F3C20 is now 18 of 21. func_002F4000 (same unit, parked) 22.8% -> **90.0%**
  (7 runs). StgAmbient 0x2210F0: one run, nothing above the parked 96.2%.

Progress after the batch: 42.777% (947,568 / 2,215,120 bytes; 2936 / 4974 functions), sha1 OK.

## Per function

| Function | Unit | Result | Runs | How / what is left |
|---|---|---|---|---|
| func_00247240 | tu_00245B90 | MATCH (95.9% before) | 3 | the `||` early-return chain (runs 1-2: `goto out` / return forms 24 versions, switch case order x default forms 72 versions, no gain) |
| func_00247FA0 | tu_00245B90 | parked 93.0% | 4 | three registers (k / the compare's constant 1); every declaration order of pt / r / u / k, k as a later web of the say result, `k = 1; if (u->f79 == k) k = 0;`, declared temps for the copy and the side, switch / `!=` forms (90.0%); the batch 96 numbering rule did not reach it. See the file's header |
| func_002210F0 | StgAmbient | parked 96.2% (unchanged) | 1 | batch 155's lead (`&&` / `||` / goto-out / duplicate-return forms of the tail): best 86.8% of 51; the parked file stays as it is |
| func_002F5690 | tu_002F3C20 | MATCH | 6 | see below |
| func_002F4000 | tu_002F3C20 | parked 90.0% (14.1 / 22.8% before) | 7 | see below |

### func_002F5690 (0x2F5690, 0x5B0): the fog / effect-slot packet

76.1% (run 1) -> 78.8 (declaration order pv, w, m, t) -> 79.1 (cast view for the record's
float) -> 81.9 (the GS header as an inline) -> 89.6 (a DMA-ref inline for the strip blocks) ->
**MATCH** (run 6). What mattered:

- `t = ((T2F3Rec *)&D_005E0B80)[s->f5C].f28[c];` - the cast view keeps the 0x28 in the `lwc1`.
- The GS header as `t2f3_w4(p, ...)` plus five `p = (u32 *)t2f3_ad((u64 *)p, d, a);` (A+D
  pairs; inline arguments are evaluated before the stores, so the `dsll32` of the GIF tag and the
  ZBUF word come first, as in the original). A separate `u64 *q` for the pairs put the pointer in
  s1 instead of s2 (92.6%).
- `t2f3_ref(p, 0x30000014, (u32)&s->f50[k])` for the DMA ref words: the address before the
  stores.
- The three vector copies into the packet are `vu0CopyVector(v++, a)` with `QVec *v = (QVec *)p`
  (the original's adjacent `lq / sq $a2` is that helper; MWCC's own struct copy took other
  registers and s2 offsets: 97.0%; `vu0CopyVector(p, a); p += 4;` 98.6%).
- `D_00368C00` (TEX0_1, .data u64) is now `extern u64 D_00368C00[];` read as `D_00368C00[0]`
  (`lui / ld %lo`; a scalar u64 extern is gp-relative). Only this function in tu_002F3C20.c uses
  it; the other user is asm (tu_00210B60).

The three packet helpers (`t2f3_w4`, `t2f3_ad`, `t2f3_ref`) are in the unit's helper section.

### func_002F4000 (0x2F4000, 0x2B0): the four 6-vertex strips

The batch 160 note said "a memory-resident local array whose constants are forwarded". It is
**integer copies of scalar float locals**: `f32 x0 = -460, x1 = -270, y = -310, z = -450;` and
every vertex value written as `*(int *)&s->v[n].p[k] = *(int *)&x0;` (the address keeps x0 / x1
at sp 0x5C / 0x58; y / z, never changed, are forwarded constants with the `lui; dsll32; dsra32`
sign extension). The st / p constants after the inner loop as `*(int *)&dst = 0` /
`0x3F800000` (57.6% -> 80.6%), declaration order j before i (-> 90.0%). Left: two hoisted float
constants coloured the other way round (128 and 0.05 in f3 / f4) - not moved by any form of the
alpha expression, inline argument order, int literals or switch layout. func_002F3C20 is parked
on the same kind of thing (128.0 coloured out of place), so one finding would probably fix both.

## Parked (this batch)

- `nonmatching/tu_00245B90/func_00247FA0.c` - 93.0%, three registers (k coalesced with the constant 1).
- `nonmatching/tu_002F3C20/func_002F4000.c` - 90.0%, float constant colouring (128 / 0.05).
- `nonmatching/tu_00245B90/func_00247240.c` - deleted (matches).

## New idioms (guide §6, batch 164 section)

The `static const char x[16] = ""` alignment fix; nested guard ifs as one `||` chain; batch
162's five (arguments in load-order locals, one-exit bool inline, enum bool keeps a compare as a
value, `(int)` before u8 -> float, case order = layout order); packet steps as inlines
(arguments before the stores), `vu0CopyVector(v++, ...)` for the `lq / sq $a2` copies, the cast
view for a member offset in `lwc1`; integer copies of float locals.

## What remains in these units

- tu_00245B90: func_00247FA0 (93.0%).
- tu_002F3C20: func_002F3C20 (81.6%), func_002F4000 (90.0%) - both on float constant colouring;
  func_002F4DD0 matches once both are static C above it.
- StgAmbient: func_002210F0 (96.2%), batch 155's lead tried without a gain.

## For the next review

- func_002F3C20 / func_002F4000: the same left-over (the order MWCC colours hoisted float
  constants: the original numbers 100, 0.025, 128, 0.05, 0.1; ours 100, 0.025, 0.05, 128, 0.1).
  The source order of the expression does not change it, so it is not expression order - one
  focused look (maybe a pragma or the constant's first appearance elsewhere in the unit) could
  free three functions (func_002F4DD0 depends on both).
- `src/tu_002F3C20.c`: `D_00368C00` changed from a scalar to `extern u64 D_00368C00[]`.
- func_00247FA0's class (a variable coalesced with a constant before numbering) has no known fix.
