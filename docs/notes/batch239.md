# Batch 239 (real build): batch 240's units promoted, then large functions

## Summary

- **Part 1: batch 240's six units promoted** (36 functions, all 36 C, nothing parked) by the
  main session's decision, one unit per character kind: tu_002B6E30 (kind 13, 7 / 7 C),
  tu_002B75C0 (kind 14, 4 / 4), tu_002B79A0 (kind 15, 4 / 4), tu_002B8110 (kind 17, 10 / 10),
  tu_002B8AF0 (kind 16, 7 / 7), tu_002B9230 (kind 12, 4 / 4). No data ranges.
  **sha1 OK at the first build.**

## Part 1: the promotion

- `config/file_map.csv`: the `.text` rows joined per kind (tu_002B6E30 + tu_002B7310,
  tu_002B79A0 + tu_002B7E10, tu_002B8110 + tu_002B85C0 + tu_002B8870, tu_002B8AF0 +
  tu_002B8F50, tu_002B9230 + tu_002B9520; tu_002B75C0 stays as it was);
  `config/functions.csv`: tu_name of the joined rows' functions set to the new unit (7 + 4 +
  10 + 7 + 4; done by a small script, `scratch_b239/join.py`, not kept: a one-off edit).
- `tools/rodata_range.py --staging`: no file uses `.rodata` (as batch 240 said).
- `config/units.csv`, between SceneStageSel and ObjAction:
  ```
  tu_002B6E30,c,0x2B6E30-0x2B75C0,,,
  tu_002B75C0,c,0x2B75C0-0x2B79A0,,,
  tu_002B79A0,c,0x2B79A0-0x2B8110,,,
  tu_002B8110,c,0x2B8110-0x2B8AF0,,,
  tu_002B8AF0,c,0x2B8AF0-0x2B9230,,,
  tu_002B9230,c,0x2B9230-0x2B9890,,,
  ```
- configure, `tools/promote.py` for each (7 / 4 / 4 / 10 / 7 / 4 C, 0 INCLUDE_ASM),
  `mwcc_try.py --data` on the six units: every function MATCH. `harness_all` on the six:
  bad 0. `ninja`: **sha1 OK at the first build**. The six staging files are deleted (no
  `staging/nonmatching/` directories existed for them).
- `tools/static_scan.py`: 0 candidates in all six (the staging files already had the
  linkage of batch 240's promotion lists).
- No header moves: each caller unit keeps its own prototype and entry view (batch 240's
  promotion lists: the signatures agree).
- Idioms of batch 240 copied into guide §6 ("The officers' fight routines of kinds 12-17").

## Part 2: PartsSugo6 func_00295CA0 (0x5F0, FPU) - MATCH in 4 runs

A board-game panel drawn by func_0029C7A0 (asm): a scissor (x .. x + 0x108, y + 0x10 .. y +
0x68 on the field's half height: `PS_SY((y + 0x10) / 2)`), four rows of a rolling strip
(image 0x2D frame, image 0xC tile at v = phase * 0x30, the phase `D_005C1290.f75` mod 6,
shifted up by `f76 * 0x30 / 6` while it rolls), the full-screen scissor again, the piece colour
of player k (`if (k >= 4) n = 4; else n = SG_GAME->pl[k].f23;`, image 0x29 frame n + 0x29), two
markers (image 0x28 at v = k * 16) and the roll timer (f76 / f77 / f75). Static (one asm caller).
Written as a template from the first draft (82.5%); what made it:

- *The rect's x updated first*: each row's second half `r[0] += 0x28; r[2] = ...; q[...] = ...`
  - the original issues `lh r[0]` before the phase's `lbu` (the natural order, `r[0] +=` last,
  82.5%; q first 76.7%; any order with `r[0] +=` before the q stores 95.5%).
- *The first scissor through its own pointer*: `a = p + 2; a[0] = SCISSOR(..); a[1] = 0x41;`
  (the original's `addiu a2, v0, 0x10` right after the call; `p[2] =` / a value local: 95.5%).
  The second scissor at the end goes through p (`sd 0x10(s5)`).
- *func_0028D020's int `c` after its floats* (batch 73's rule, guide §6 SceneStageSel): the
  last 2 instructions were `mov.s f13, f12` after `daddu t1`; with the prototype
  `(int i, int j, s16 *r, int a, int b, f32 sx, f32 sy, int c)` MATCH. func_0028D020 has no
  other caller, its own code is the same.
- Declarations `s16 r[4]; s16 q[4];` (r at 0x78, q at 0x70); `q` first: 67.7%.

## Part 3: PartsSugo6 func_00291D20 (0x5B0, FPU) - MATCH (parked at 99.4% by batch 237)

Its residual was the same class: `mov.s f13, f12` before `daddu t0` in two func_0028CF00 calls.
func_0028CF00's prototype is now `(int i, s16 *r, s16 *q, u8 *a, f32 sx, f32 sy, int b, int c)`
(the floats before both trailing ints); the parked version matched with no other change, and
func_0029B0B0 (its other C caller, the call reordered) still matches. The parked file is gone;
the function is in src/ with a short header. Lesson: **when a parked function's only miss is
the place of `mov.s f13, f12` before a call, move the callee's floats before the int arguments
whose loads come after it in the original** - two functions of this unit in one batch.
