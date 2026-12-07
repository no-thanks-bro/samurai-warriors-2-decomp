# Batch 109 — the matrix study applied, the matrix twins (real build)

## Summary

- ScenePreBattle: batch 108's fix file for **0x2D48F0** applied (MATCH); **0x2D3850** (0x10A0)
  written as a template, **MATCH** in 11 runs. 5 functions of the unit are still asm
  (0x2CF4C0, 0x2D0970, 0x2D1A40, 0x2D5580, 0x2D9EA0).
- tu_00236970: **0x2391A0** (0x2C0) written from scratch, **parked at 97.1%** (register colour).
- Field: **0x18DE30** (0x5E0, Dijkstra with a binary heap) **MATCH** in 4 runs (template).
- tu_002BBF00 0x2C04C0 is **not a twin** of 0x2D3850 (queue item step 2 was wrong), and 0x2391A0
  is **not a stamp** of 0x238E80 — see "For the next review".
- Guide §6: new blocks "Matrix template copy" (batch 108's forms) and "ScenePreBattle 0x2D3850"
  (escaped locals, asm macros inside an inline, `||` return, u8 `!= 0` inline, pointer-parameter
  inline); §6 "Template double copy", §7 and §8 corrected (the matrix is no longer "park on sight").

| function | size | runs | result |
| --- | --- | --- | --- |
| ScenePreBattle 0x2D48F0 | 0x3F0 | 1 check | MATCH (fix file applied) |
| ScenePreBattle 0x2D3850 | 0x10A0 | 11 | MATCH |
| tu_00236970 0x2391A0 | 0x2C0 | 8 | parked, 97.1%, 5 bad |
| Field 0x18DE30 | 0x5E0 | 4 | MATCH |

## Item 1: batch 108's fix file

- `extern int D_0036D450[];` deleted from `src/ScenePreBattle.c`; `staging/fixes/ScenePreBattle__func_002D48F0.c`
  checked (`mwcc_try.py src/ScenePreBattle.c --variants ...` -> best MATCH 0 bad comp 249 100.0%),
  applied with `tools/apply_variant.py`; `PbRow` / `PbV4u` / `PbMU` moved to the unit's type list,
  `extern PbMU D_0036D450;` to its data list; the parked file and the fix file deleted. `--data`
  45/45, `ninja` OK (no symbol_addrs entry needed).
- Guide: new §6 block "Matrix template copy" (the rule table, shapes A and B, row stores, the vector
  shape, outside templates, the grouped vector copy still open) after "Template double copy"; §7's
  "Park on sight only the three-copy 4 x 4 matrix" sentence and §8's open-class line corrected.

## ScenePreBattle 0x2D3850 (0x10A0): MATCH in 11 runs

The map markers: every unit of `f2E8` (unless hidden) as the template matrix `D_0036D410` moved to
its cell and turned by its direction (marker 8 + kind); unless one of two hide flags is set, every
unit of `f180` that has a cell (marker 11 / kind / 3 + kind); in mode 15 the two flag objects
(marker 6). Unit-local types added: `PbVec` / `PbMB` (batch 108's shape B), `PbFlMdl`, `PbFlag`;
`PbUnit` got `f10`, `f14`, `f20`; `PbGrpU` got `f68`; externs `D_0036D410` (PbMB), `D_004FC4AC`,
`D_004FC4B0`. No shared header changed.

What it needed, in the order found:
1. Shape B for all four copies (`PbMB m = D_0036D410;`, then `m2 = m;` per marker plus four
   scalar row-3 stores). Runs 1-3 at 80-90% with other shapes.
2. The rotation `pb_rot` (translate by -pos, `vcallms 0x70` rotation, translate back) as a
   **static inline whose asm is written as macros** (`PB_TRANS`, `VU0_MICRO_ROT_ASM`): with
   `vu0TransMatrix` inside the inline it became a real `jal` (depth 1 in a large function).
3. **The escape.** In the flag blocks the original passes the *unturned* `m2` to func_00205BD0
   (`func_00205BD0(6, (PbMat *)&m2)`), not `d`. That real call makes `m2` an escaped local in the
   whole function, so the stores into it keep every later pointer load behind them: the four
   copies' strictly serial `lwc1; swc1` and FPR numbers came right everywhere at once (run 9).
   Without it the loads were hoisted into the copies (95%). Checked in a miniature (the same
   function with and without an extra `h(&m2);`).
4. The two hide flags as `if (pb_hide(&D_0058DE23) || pb_hide(&D_0058E0B3)) return;` with a
   0 / 1 inline: the second operand's return block stays a `b` with `ld ra` in its delay slot.
5. The e-record test as a u8 inline `return x != 0;` (keeps its `sltu`), and the group flag as a
   pointer-parameter inline `pb_gflag((PbGrpU *)&D_004E5BE0.grp[k])` (keeps the `ori at, 0xCE20`
   base unfolded).

Tried and rejected: the two matrices as one array / struct of locals (a member at offset 0x40 is
word-copied, not `lq/sq`, even with `aligned(16)`), `m2` through a pointer local, the row-3 copy in
an inline, a row pointer.

## tu_00236970 0x2391A0 (0x2C0): parked at 97.1% (8 runs)

`nonmatching/tu_00236970/func_002391A0.c` (a `--variants` file; its header has the description and
the forms tried). The route step: from the current entry toward `r->pos`; a free line
(func_0018D8E0, radius 500) or the same region ends the route; without a goal it plans one
(func_00237A90 / func_00237EE0); with one it checks that both sides lead to the same region
(func_0018F590 / func_0018F8A0); then it advances (func_002394F0, static, already C) and drops the
goal when the cell changes or the goal is reached.

Not a stamp of 0x238E80: different locals (a 0xC60 frame with a TuPath, a TuRay, two FldQ), a
different flow. Written from scratch; stack layout and flow exact from the second run.

Left (diff class: register colour, 5 lines): in the advance step the original loads the old
`r->cur` / its cell into v0 and `st.e` / `st.cell` into v1; ours the other way round. About 40
forms tried (cc's type and scope, cc declared first at function scope, reuse of `c`, the old entry
as a local, `st.e` / `st.cell` through locals declared before or after, `st` through a pointer, a
comma expression for the store, the `||` as a goto, a volatile cell load). All 97.1% or worse.
The guide's numbering rule ("lower register = numbered later") did not move it — the two values
are a load pair around a store to the same object, possibly the open class "the value that
should come first feeds the block's own branch".

`src/tu_00236970.c` keeps its `INCLUDE_ASM` line; a forward declaration of the static
func_002394F0 was added above it (the parked file needs it; harmless).

## Field 0x18DE30 (0x5E0): MATCH in 4 runs

Template `scratch_109/tde30.c` (git-ignored), 6 / 96 / 64 / 45 versions per run. Dijkstra from
record `rec` over table j: fills its FLD_TBL row with route length and first step (FldDist
`{ u16 d : 12; u16 k : 4; }`, the type of the parked 0x18E410) using a binary heap of record
indices and a slot array (`pos`, 0xFF = not queued); neighbours 1-10 of `D_0037C410` (a direction
0-7: cost `D_003775D0[dir]` when the side has the mask bit of j, + 0x100 with bit 0 only) or of
the test table `D_0037C460` (cost 2). Unit-local additions: `FldDist`, `FldFn` (= tu_00236970's
TuFn), externs `D_003775D0`, `D_0037C410`, `D_0037C460`. Run 1: 80.7% (structure right, 374 =
374 instructions). What closed it:
- the sift-down child index `c` as an **int** set from `(u8)(i * 2 + 1)` (the original: `addiu
  t2, zero, 1` at the start, `andi t2, a3, 0xFF` at the bottom); the child test `c < cnt - 1`;
- `c2[0] = c2[0] + D_003772E0[dir]` (`+=` narrowed the table loads to `lbu`);
- the test table entry through a pointer set **before** the cell store (`t = &D_0037C460[kk];
  *(u16 *)c3 = cur->f0->f4; t->fn(h, c3, c3, t->arg)` - the `sh` lands in the `jalr` delay slot);
- `p = pos[ni]` read before the row store; `row` computed before `mask`; at the loop top the
  entry before the record pointer and `cnt--` last;
- **the FldJ counter written `kk <= 10`** (new, guide §6 "Loop pragmas as plain C"): `kk < 11`
  gave the same guard but a bottom test `slti v0`; the original's bottom test is `slti at`.
  `#pragma opt_propagation off` instead of the enum: 190 bad.

## What remains

- Item 109's last entries not reached (tool budget): tu_00236970 0x238A50, 0x237EE0, 0x237A90.
- Field.c: 42/50 C. Asm: 0x18E700 (0x370), 0x18F590 (0x310, uses D_0037C460 like 0x18DE30 -
  a good next one), 0x18FF00 (0x320) and the five parked ones.
- ScenePreBattle: 0x2CF4C0, 0x2D0970, 0x2D1A40, 0x2D5580, 0x2D9EA0.

## For the next review

- **Queue item 109 step 2 was wrong:** tu_002BBF00 0x2C04C0 (0x10B0) is not a twin of 0x2D3850.
  It starts with the same shape B template copy and also places markers (func_001914B0,
  func_00205BD0, 2 calls each), but most of it is a different UI routine: 5 calls each of
  func_00146630 / func_001475B0 / func_00314CC0, 3 of func_002CEE80, heavy use of the
  `D_0047C0A4`-`D_0047C0CC` block. It needs its own from-scratch item (large function, template
  from the first draft). Not attempted here.
- **Step 3 was wrong too:** 0x2391A0 is not a stamp of 0x238E80 (see above).
- The register-colour miss of 0x2391A0 (load pair around a store to the same object, both values
  feed the following compare) might be worth a small study together with the other parked
  "swapped pair" functions.
