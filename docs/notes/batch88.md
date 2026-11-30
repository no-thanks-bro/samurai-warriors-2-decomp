# Batch 88: staging/StgAmbient.c from scratch (harness only)

**Summary.** New staging file `staging/StgAmbient.c` for the unit StgAmbient.c, 0x21E350-0x221AA0,
23 functions (the file map's row is right at both ends, see "Unit boundary"). **18 of 23 functions
MATCH** in the harness (`mwcc_try.py staging/StgAmbient.c --data`: 18/18, data OK for the jump
table 0x37BD90 and the "StgAmbient.c" literal 0x37BE08; `tools/verify.sh staging/StgAmbient.c`:
PASS) - **0x1BE0 = 7,136 bytes** of the unit's 0x3750: all 16 small functions but two
(func_00220860 parked 97.9%, func_002210F0 parked 96.2%) and the two large ones func_0021E410
(0x720, first run) and func_002213B0 (0x4B0). func_0021F9B0 (0x450) parked at 99.6%. Not
attempted (cap reached: 16 small + 3 large ~ 28 small-function equivalents): func_0021FE00 (0x9E0)
and func_0021EB30 (0xA20, the queue's matrix-template trap). The batch was cut off once by a usage
limit and resumed from the files on disk; everything after the resume was compiled against the
live `include/` (batch 87's sized `D_004C7844` / `D_004E2FA8` included), and every function was
re-checked there at the end. Files: `staging/StgAmbient.c`, `staging/nonmatching/StgAmbient/`
(3 parked files), this note. Scratch: `scratch_amb/` (`allrefs.py`: users of every function and
data symbol of a unit in one run, `tools/dk.sh python3 scratch_amb/allrefs.py StgAmbient`).

The unit: the stage ambience. A LINKDATA file `D_0039C640` (`struct Obj1E8`, 0x240: light
direction `dir`, `f10`, an offset vector `off`, a default parameter set `def` and two sets
`set[2]` of six vectors (`AmbSet`, 0x70, with a `mode` word), three sub-sets `sub[3]` of four
vectors (`AmbSub`)); one file per stage (BNS 0x6DB + the stage texture set, 0x6FB / 0x6DB in game
modes 2 / other), six files in game mode 3 (D_0058E100[6], picked by the stage word).
30 parameter slots i, each with six vectors: `D_0058EF30[k][i]` (current), `D_0058FA70[k][i]`
(step towards a target: (target - current) * rate), `D_0058E3F0[k][i]` (the published copy the
other units read through func_002210F0), rate `D_0058E260[i]`, progress `D_0058E2E0[i]`, busy
`D_00590630[i]`, dirty `D_005905B0[i]`, colour `D_0058F4D0[i]` (floats) and `D_0058E370[i]`
(bytes = 128 * float; func_002211D0 returns them, tu_00221AA0 makes the GS FOGCOL from them).
Per player: effect records `D_0058E1B0[2]` (`AmbFx *w[11]`), `D_0058E210[2]`, positions
`D_0058E240[2]` / `D_0058E180[2]`; per camera `D_0039C660[2]` (the sub-set in use, 3 = none).

## Per-function table

Runs = harness compiles that included the function (the first compile included all 16 drafts).

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x21E350 | 0xC0 | 3 | the ObjAction trio `opt_strength_reduction` / `opt_loop_invariants` / `opt_propagation off` (the loop keeps `slti at, i(=0), 30`, recomputes `&D_005905B0[i]` and its `lui` per iteration); the set pointer as a block local `AmbSet *s` (s0 / s1 otherwise swapped); the index is the global just stored (`o->set[D_0039C668]`: gives the original's `dsll32; dsra32`) |
| 0x21E410 | 0x720 | 1 | (large, template) `switch (i)` with the case bodies in the jump table's block order 0, 1-4, 9, 5-8, 10-14 / 20-24, 15-19 / 25-29; the six-vector copy in the order 0, 1, 2, 4, 5, 3 as a `#define` (`AMB_COPY6`); `D_005905B0[i] = 0` after the colour bytes (before them: 93.4%); `static` |
| 0x21F550 | 0x1B0 | 2 | `switch (s) { case 4: case 5: ...; default: ... }` for "stage 4 or 5" (an `if` with `==` / `||` becomes `addiu -4; sltiu 2`); `u32 i` |
| 0x21F700 | 0x220 | 3 | stage-info read through `Info64 *r` (one `lhu 2(r)`, the value in a local `t`); the file loop `u32 i` (`sltiu`) with `id + (int)i` (with a u32 sum MWCC strength-reduces `id + i` into the id register) |
| 0x21F920 | 0x90 | 1 | first draft (pointer IV `f`, `u32 i`) |
| 0x2207E0 | 0x80 | 1 | first draft (`int k = 2;` + if / else-if chain) |
| 0x220AA0 | 0xC0 | 1 | first draft |
| 0x220B60 | 0x130 | 2 | `&D_0039C640->off` written in every call (a local file pointer swaps a2 / a3 and loads the file early) |
| 0x220C90 | 0x80 | 2 | stores in the order E2E0, E260, 0630, E1A0 (store perm) |
| 0x220D10 | 0xB0 | 1 | first draft (`AmbFxSet *e` IV) |
| 0x220DC0 | 0x1B0 | 2 | slot set-up stores in the order progress E2E0, rate E260, busy 0630 (perm; the same order in 0x220F70 and the parked 0x220860); the scale factor as the literal `1.0f / 18.0f` (the original reuses the constant's FPR, not the stored rate) |
| 0x220F70 | 0x180 | 2 | as 0x220DC0 |
| 0x2211D0 | 0xC0 | 4 | the camera slot map as an inline with an early `return b` for camera 2 (`amb_map`): gives the original's `bne c, 2; b join` (if / else-if, switch, goto, ternary, `opt_rebuildconditionals off` all give `beq`) |
| 0x221290 | 0x70 | 2 | unchanged draft; matched once func_0021E410 is a `static` C function above it (a1 / v1 instead of v0 temps: the brief's static-callee rule) |
| 0x221300 | 0x30 | 1 | `QVec *const c = D_0058F4D0;` (base register + offsets) |
| 0x221330 | 0x80 | 2 | `D_0058E370[0][k] = (int)(128.0f * x);` (a plain float -> u8 store takes the unsigned conversion path, 95 insns) |
| 0x2213B0 | 0x4B0 | 10 | (large, template) see "The store target computed before the call" below; declaration order `p, m, cam, cam2` (perm); the reread mode as `D_004DEAB0.f4310`; the w[7] address with the member offset folded into the symbol (`AMB_W7`); the camera tail written out in both else arms (macro `AMB_CAM`); `if (cam2->f238 >= 1.0f) 0 else 1.0f` |
| 0x221860 | 0x240 | 8 | `opt_strength_reduction off` (D_00369930[j] recomputed, the explicit pointers f / w are the IVs); the call result through a block local (`QVec *q = func_001DF460(c); p = q;` - p gets s6, not fp); `f`, `w`, `pos` all set in the for-init (initialised block locals give other s-registers); `if ((*w = (AmbFx *)func_001CEB30(...)) != NULL)` |

## Parked

- **func_00220860** (0x240): best **97.9%** (3 bad), 9 runs,
  `staging/nonmatching/StgAmbient/func_00220860.c`. Needs SR off + propagation off (like the trio
  of 0x21E350 without loop invariants; with it 30%) and the slot store order. Left: the set's
  address `addu a0, v1(k*0x70), a1(file)` after loading the file pointer before `sw k,
  D_0039C668` - ours loads first but adds file + index into v1, or adds index + file but stores
  first. Tried: store / set order, `o->set + k`, `&k[o->set]`, byte casts, a volatile file read.
- **func_002210F0** (0xE0): best **96.2%** (2 bad), 8 runs. Only the delay slot of the camera-2
  branch: the original copies the join's first instruction (`sll v1, a0, 4`) into it and branches
  to join + 4, ours leaves a nop. The sibling func_002211D0 (same source, its join starts with a
  `lui`) has the nop in the original too and matches. A new mismatch class (delay-slot fill of an
  unconditional branch); see "For the next review".
- **func_0021F9B0** (0x450): best **99.6%** (2 bad = one instruction's place), 11 runs. The
  original stores 1.0f to D_0039C0DC with `sw v1` and THEN `mtc1 v1, f20` (the 1.0f the loop
  stores to D_0058E180[s].w); ours has the mtc1 first. Exact otherwise; keys: the final loop with
  its own block-local counter and the D_0058E150 store first, the file pointer through a local
  for the vu0AddVector operands. Tried for the mtc1: every order of the blast's tail, a volatile
  store, an f32[2] view of DC / E0, a float local, other spellings of the constant, four pragmas.

## New idioms (for guide §6 at promotion)

1. **The store target computed before the call** (0x2213B0): `sw v0, 0(s4)` in the delay slot
   of the `beqz` after the call, s4 = the slot address computed BEFORE the call in the argument
   set-up (in m's register), while the loop after it reads through another pointer to the same
   word (s1). MWCC CSEs the two addresses (one register) or, with two different symbols for the
   word (splat's label `D_0058E1CC` vs `D_0058E1B0 + 0x1C`), recomputes the store address after
   the call; `T **const q`, inline wrappers and pre-declared locals all get propagated to the use.
   What works: **`#pragma opt_propagation off` + `AmbFx **const q = &AMB_W7(c);` declared before
   the call + the other pointer through the other symbol**. Under propagation off a constant-count
   `for (n = 0; n < 2; n++)` keeps its init guard (`sltiu at, n, 2; beqz`): write `n = 0; do {...}
   while (++n < 2);`.
2. **Two equality tests on adjacent constants stay two compares only as a switch**:
   `case 4: case 5:` (an `if (s == 5 || s == 4)` becomes `addiu -4; sltiu 2`) (0x21F550). The
   reverse also holds: the original's `addiu -2; sltiu 2` came from `x == 2 || x == 3`.
3. **float -> u8 store**: `(int)(128.0f * x)`; without the cast MWCC uses the unsigned path
   (`c.le.s 2^31`, `sub.s`, `or 0x80000000`, 3x the code) (0x221330, 0x21E410).
4. **`bne c, K; b join`** (fall-through into an unconditional branch to the join) = an inline with
   an early `return b;` for c == K (0x2211D0); plain if / else forms give `beq c, K, join`.
5. **A u32 loop counter in an int sum**: `f(id + (int)i)` keeps `addu a1, s0, s2` per call; `id +
   i` with u32 i is strength-reduced into an incremented id register (0x21F700).
6. **The loop shapes of study 90 in this unit, matched with per-function pragmas**: 0x21E350 (a
   loop with a call: init guard, no IV, `lui` in the loop = the trio), 0x221860 (SR off only: a
   table index recomputed while explicit pointers are the IVs), 0x220860 (SR + propagation off;
   parked for another reason). The rest of the unit matched without pragmas.
7. **Register choice through definitions** (both from perms, the brief's colouring rule in action):
   a call result through its own block local before the join (`QVec *q = f(c); p = q;`, 0x221860);
   pointer IVs assigned in the for-init rather than as initialised block locals (0x221860); a
   second loop of a function gets its own counter (0x21F9B0); the declaration order of plain
   locals mattered in 0x2213B0 (`p, m, cam, cam2` first).
8. **Slot set-up store order** progress / rate / busy (E2E0, E260, 0630): the source order decides
   the register of each base (0x220DC0, 0x220F70, 0x220860).

## Promotion list

1. `config/units.csv`: `StgAmbient,c,0x21E350-0x221AA0,0x37BD90-0x37BE18,,` between the rows
   `MiniMap,c,0x218550-0x21DBE0,...` and `im_main,c,0x223270-0x223410,...`. The rodata range is
   `tools/rodata_range.py --staging staging/StgAmbient.c`'s: jump table 0x37BD90 (func_0021E410,
   C) and "StgAmbient.c" 0x37BE08 (func_0021F700, C), both `ok`; it ends at the next 16-byte
   boundary after the 13-byte literal and touches im_main's 0x37BE18. No `INCLUDE_RODATA`.
2. `tools/promote.py StgAmbient`, then `mv staging/nonmatching/StgAmbient/*.c nonmatching/StgAmbient/`
   (three `--variants` files; their re-run lines say `staging/...`: change to `src/StgAmbient.c`).
3. Data stays extern (the unit keeps asm functions; .bss / .sbss from C is unsolved): `.data`
   0x369920-0x369BA0, `.sdata` 0x39C0DC-0x39C0EC, `.sbss` 0x39C628-0x39C670, `.bss`
   0x58E0C0-0x5906B0. Users outside the unit (refs): D_00369B80 / D_0058E120 / D_0058E150
   (tu_002AF810), D_0058E1A0 (tu_00151020, tu_00204B00, tu_002E9440, tu_00309BF0), D_0039C640
   (StateBattle.c, tu_001E2F60.c + asm), D_0039C644 (DistantView.c, tu_00217F50), D_0039C648 /
   D_0039C650 (types.h), D_0039C0E8 (ModelManager.c), D_004E2FB4 (asm units only).
4. Linkage: `static void func_0021E410` (callers func_0021E350 / func_00221290 only; the forward
   declaration stays above func_0021E350). Everything else global (StateBattle.c, tu_001D5740,
   tu_001DEA00, tu_001DDC50, tu_00309BF0, sc_ctrl.c, Stage.c, RelayCamera.c ... call them).
   Pragmas: push / pop around func_0021E350 (trio), func_002213B0 (propagation off),
   func_00221860 (strength reduction off).
5. Header moves (none needed for the build; do them as one verified step each if wanted):
   - `extern int D_0039C644;` is declared in DistantView.c and StgAmbient.c (same type) and
     `extern float D_0039C0E8;` in ModelManager.c and StgAmbient.c: a new `include/StgAmbient.h`
     with both, `u8 *func_002211D0(int, int);` (RelayCamera.c has the same local copy) and
     StateBattle.c's four `void` prototypes (0x21F700 / 0x21F920 / 0x21F9B0 / 0x21FE00).
   - **Type conflict**: Stage.c declares `void *func_002210F0(int a, int i);`, the parked C returns
     `QVec *` (no conflict while it is asm; if it becomes C, the header takes `QVec *` - Stage.c
     passes the result to vu0CopyVector's `void *`, same code).
   - **Type conflict**: effect.c defines `void func_001CF670(FxObj *o)`; StgAmbient.c declares it
     locally with its own `AmbFx *` view (only a problem if effect.h gains it: then cast).
   - `struct Obj1E8`: StgAmbient.c defines the full 0x240 layout; tu_001E2F60.c has its own
     one-member definition (`{ u8 pad[0x10]; Vec f10; }`) - separate files, no clash. A later
     clean-up can move the full one into `StgAmbient.h` and drop tu_001E2F60.c's (f10 is at 0x10
     in both).
6. Names that a header might clash with: the unit-private ones are all `Amb*` / `AMB_*` / `amb_*`
   (grep of include/ clean).

## Unit boundary

The file map's row 0x21E350-0x221AA0 holds. Start: tu_0021DFD0 (0x21DFD0-0x21E350, 6 functions)
uses only its own `.sbss` 0x39C618-0x39C626 and D_0039C4E8, none of this unit's data; StgAmbient's
first function 0x21E350 uses the unit's `.sbss` / `.bss`. End: 0x221860 uses the unit's data;
func_00221AA0 (tu_00221AA0) uses no StgAmbient data, only calls func_002211D0 (which has callers
in 8 units) and is called from StateBattle.c - no evidence that it belongs here. The unit's
`.rodata` (jump table + literal) is exactly the file map's row.

## What remains

- func_0021FE00 (0x9E0): the per-frame update (state words D_0039C628 .. D_0039C638, D_0039C0DC /
  E0, the D_0058E0C0 .. F0 vectors, D_00369920 / D_00369B80, func_0021EB30); calls func_0021EB30.
  Next large target; its data types are already in the file (f32 / int from its loads).
- func_0021EB30 (0xA20): copies a 4 x 4 matrix from a `.data` template (the queue's trap):
  park on sight if that copy is the miss.
- The three parked ones (above). Suggested next group: func_0021FE00 as a template, then
  func_0021EB30 only if the matrix copy turns out not to be the three-copy shape.

## For the next review

- **Study 90 has three more members here**: 0x21E350 matched with the trio, 0x221860 with SR off,
  0x220860 needs SR + propagation off (parked on a different detail). Since a whole unit compiled
  normally except these loops, the "loop shape" is per function in the original too - consistent
  with per-function pragmas (or whatever source construct they stand for).
- **A new mismatch class**: an unconditional branch whose delay slot the original fills from the
  target (`b join+4; sll`), ours `b join; nop` (func_002210F0; the same source matches the sibling
  whose join starts with a `lui`). Worth a line in the guide; no fix known.
- **func_0021F9B0 at 99.6%**: one `mtc1` (a float constant reused from the GPR of a preceding
  integer store) scheduled before the store instead of after. If another parked function shows
  the same `lui; sw; mtc1` vs `lui; mtc1; sw`, a small study could pin it.
- Tooling: in this environment a bash heredoc drops `\` + newline even when quoted (macros
  written from a heredoc became one line); write files with `\` continuations with the file tool
  (the brief already says so for escapes).
