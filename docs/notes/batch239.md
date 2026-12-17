# Batch 239 (real build): batch 240's units promoted, then large functions

## Summary

- **Part 1: batch 240's six units promoted** (36 functions, all 36 C, nothing parked) by the
  main session's decision, one unit per character kind: tu_002B6E30 (kind 13, 7 / 7 C),
  tu_002B75C0 (kind 14, 4 / 4), tu_002B79A0 (kind 15, 4 / 4), tu_002B8110 (kind 17, 10 / 10),
  tu_002B8AF0 (kind 16, 7 / 7), tu_002B9230 (kind 12, 4 / 4). No data ranges.
  **sha1 OK at the first build.**
- **Parts 2-5: four PartsSugo6 functions to C, all MATCH** (0x1A90 bytes): func_00295CA0 (0x5F0,
  a rolling-strip panel, 4 runs), func_00291D20 (0x5B0, parked at 99.4% by batch 237 - matched
  once its callee func_0028CF00 took its floats before both trailing ints), func_0029A830 (0x880,
  the pad set-up panel, 13 runs - one over the cap of 12, the 12th run's residual being only the
  order of two pointer assignments), func_00299BF0 (0x470, the board panels slide in / out,
  3 runs). Nothing new parked; PartsSugo6 now 73 functions C, 4 parked files still OK.
- Totals: 40 functions to C (36 promoted + 4), progress 65.542% -> 66.316%.

## Where stopped / what remains

- PartsSugo6 untried: 0x299220 / 0x2916A0 / 0x299650 / 0x2933F0 / 0x293B70 (VU0), 0x2970C0
  (0x750, GS sprite math with float trunc / `* 5 * 0x80 / 0x1E0`-style scaling, looked at, not
  started), 0x29B250 (0x7C0, rodata D_003893xx of another unit), 0x29C7A0 (0x8E0, the panel
  driver: 70 calls, two jump tables jtbl_0038D310 / jtbl_0038D350 outside the unit's rodata
  range - the range would have to grow first), 0x2962F0 (0x940, its only caller is 0x29C7A0),
  0x2952B0 (0x9F0, rodata D_0038C9F0).
- PartsSugo6 parked: func_00298390 (95.2%, lui / constant scheduling of six stores),
  func_00298590 (96.6%, &D_005C1290 materialised in the prologue, `sltu a0` at the end),
  func_0029C020 (72.2%), func_0029A6F0 (39.7%) - all unchanged this batch.
- Other leftovers of items 233 / 235 / 237 not taken: sc_ctrl 0x18B1B0; MotionManager 0x172DD0,
  0x178440, 0x172790, 0x173380 (and parked 0x177CB0); ModelSugo6 0x2E6990; effect 0x1D0F10;
  MiniMap 0x21ABF0 (same unsolved distance block as parked 0x21A820).

## For the next review

- Cap: func_0029A830 took 13 runs against the cap of 12 (recorded in part 4).
- The float-before-ints lead (batch 73's rule, used twice here on PartsSugo6's static helpers
  func_0028D020 / func_0028CF00): a parked function whose residual is one `mov.s f13, f12`
  placed after the loads of a callee's int arguments may only need that callee's prototype
  reordered (floats before the trailing ints) - worth a sweep of the parked files.
- The per-player pad record viewed from 0x2E48 of D_005BE140 (PsPl48 / PsGame48, func_0029A830)
  duplicates views in tu_00327170.c / tu_0027C110.c; it could move into sugoroku.h later.
- PartsSugo6 now has two views of its sub block: PS_SUBT(p) casts and the typed PsSubX pointer
  (func_0029A830 matched only typed); and PsCsW, a view of SceneCharaSel's CsWork interpolators
  (func_00299BF0) - candidates for a shared header once SceneCharaSel's CsLerp and PsLerp are
  known to be the same record.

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

## Part 4: PartsSugo6 func_0029A830 (0x880) - MATCH in 13 runs (one over the cap)

The pad set-up panel of player j (global: tu_00327170's func_00327DB0 calls it): the player's
pad buttons (trig / rep, 0 for a computer player), `busy` = lerp[3] still running, then a
switch on `D_005C1290.f591` (new member of PsWork): 0 loads the player's set-up
(func_0029A5C0) and falls into 1; 1 = the option rows f509 (0 / 1 toggle w->f20 / f21 with
left / right, 2 = the key list, 3 = OK: func_0029A6F0 and return 1; cancel: reload, return 1);
2 = the key rows f512 (two option rows and six key rows, up / down wrap, left / right
between the columns; 0x800 resets to the defaults through func_0028AF20); 3 = the key f513 for
row f512 (OK swaps it with the row that had it). Sound func_00244890(k, 0, 0x2CDC, 0x2CDC,
0x1000) on every move. Draft 59.5%, then (runs in order):

| run | change | score |
|---|---|---|
| 2 | the player record seen from 0x2E48 (PsPl48 / PS_G48: one record address for the b1 test and the pad byte) | 63.5% |
| 3 | `int trig, rep` (u16 locals add an `andi` before every test) | 70.2% |
| 4-6 | inline forms: an int-returning inline taking `PsPl48 *` with `b1 == 0` (no `andi 0xFF` on the bit, `t3 = 0` in the delay slot); s / w after trig / rep | 77.7% |
| 7-8 | s / w as compiler-made addresses (worse: 68-72%) | - |
| 9 | **s typed as the full view** `PsSubX *s = (PsSubX *)&D_005C1290.s;` instead of `PS_SUBT(s)->` casts: s0 / s1 right, `0x509(s0)` stores | 90.6% |
| 10-11 | **no `default: return 0;`** in the state switch | 98.0% |
| 12 | the busy test written out (`D_005C1290.s.lerp[3].len == 0` first, then `s->lerp[3].time == s->lerp[3].len`), `f512 > 1` (`slti at`) | 99.3% |
| 13 | `s = ...;` before `w = ...;` (the scheduling of their `lui` / `addiu`) | **MATCH** |

The 13th run is one over the cap of 12: the 12th run's whole residual was the order of the two
assignments (6 instructions of one block), so the fix was known; recorded here so the review
can see it.

New in src/PartsSugo6.c: PsWork.f591 (0x591, was in pad58A), the types PsPl48 / PsGame48 /
PS_G48 and PsSubX, the inlines ps_ptrig / ps_prep, prototypes of func_00244890 (as
SeManager.h), func_0028AF20, func_0029A6F0. tu_00327170.c's prototype comment updated.
static_scan: 0 candidates; check_parked: the four PartsSugo6 files at their scores.

## Part 5: PartsSugo6 func_00299BF0 (0x470) - MATCH in 3 runs

The board panels slide in / out (global: tu_00327170 calls it nine times, tu_0027C110 / tu_00337D30
too): a u8 mode k, a switch (compare chain 0xE, 4, 3, 2, 1, 0): 0 / 0xE move SceneCharaSel's six
bars (CsWork D_005C1B00 lerp[2..7], a local view PsCsW) and both PsSub boxes; 1 = box lerp[1]
out, 2 = box lerp[0] in, 3 / 4 = both (two identical blocks). Drafted with
`tools/case_stores.py 0x299BF0 --reg a0=C:0x5C1B00 --reg v1=P:0x5C1310 --rec C.lerp=8,0x14,23
--rec P.lerp=0x288,0x14,6 --draft` (the `ps_at` / `ps_to` inlines are SceneStageSel.c's ss_at /
ss_to on PsLerp): cases 0-4 matched at the first compile (71.5% overall). What was missing in
case 0xE was a test the tool does not draft: `if (PS_SUBT(p)->f508 != 0xF)` around the two
boxes (`lbu a0, 0x508(v1); beq a0, t2`) - through p (the PsWork.f588 member gives a `%lo` load,
98.6%). PsSubT gained `f508` (its pad shortened by one).
