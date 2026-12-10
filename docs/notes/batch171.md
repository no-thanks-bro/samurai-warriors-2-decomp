# Batch 171 (real build): tu_002ED2E0 promoted, large functions of the round-1 units

## Summary

tu_002ED2E0 promoted as a C unit (26 of 30 C at the end: + 0x2F0FC0 and 0x2F1920 in step 3);
the leftovers of the round-1 units: 0x2515F0, 0x252FC0, 0x251A80 MATCH (tu_00250FD0 25 of
30), 0x205150 parked at 96.2%, 0x2FF940 parked at 83.1%; 0x2F9D10 not tried (budget). Seven
large functions tried, five matched. ninja sha1 OK.

## Step 1: the promotion of tu_002ED2E0

- `config/units.csv`: `tu_002ED2E0,c,0x2ED2E0-0x2F3750,,,` between tu_002EC250 and HorseModel
  (the main session's decision: no data ranges; the rows stay as batch 172 found).
- configure, `tools/promote.py tu_002ED2E0`: 24 C + 6 INCLUDE_ASM (0x2F0FC0 parked);
  `staging/nonmatching/tu_002ED2E0/func_002F0FC0.c` moved to `nonmatching/tu_002ED2E0/` (its
  check line now on `src/`; still 98.7%). `--data` 24/24, ninja sha1 OK at the first build;
  progress 44.714% (3024) -> 45.365% (3048). `staging/tu_002ED2E0.c` deleted.
- Shared declarations (`tools/harness_all.py`: 94 files, 0 bad; `tools/check_parked.sh`: 153
  OK, nothing moved): `include/tu_002ED2E0.h` (the unit's 13 functions; the three record
  types are opaque `struct T2EDItem / T2EDEnt / T2EDRec`, so StateShop.c casts its arrays at
  the four calls); `include/font.h` `D_0047C0B8[]` (PartsSugo6.c, tu_002BBF00.c,
  tu_002ED2E0.c dropped their copies); `include/types.h` `func_0019D340 / func_0019D310` and
  the six helpers of 0x30B0B0-0x30F810 (`func_0030B420`, `0030C1B0`, `0030C330`, `0030CD00`,
  `0030EE30`, `0030F700`) with the type every local copy had.
- Kept local on purpose: `func_0031B090` (u8 here, int in ScenePreBattle.c),
  `func_00317C40 / 00317F30` (pointers here, ints in ScenePreBattle.c), `func_001B4EF0` (each
  unit has its own Lerp struct type).

## Step 2

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_002515F0 | 0x490 | MATCH | 4 | the u16 texel words converted through `(f32)(int)r[0]` (a plain `(f32)` of the u16 gives the unsigned-conversion branch: 29%); `g` and `q` assigned in that order in each loop (`g` the glyph, s1; `q` the quad, s0); `int kind` / `int lv` (a u8 lv is masked again before the `< 6`); the address always written out `&b->item[i].c[j]` (an `it = &b->item[i]` local folds 0x57B0 into the base: 74.8%); the else branch's zero loop through `q = &b->item[i].c[j]` too (with `b->item[i].c[j].xyz0` the else path recomputes b + i * 0x390 and b / i * 0x390 are kept and spilled: 78.0%) |
| func_00252FC0 | 0x4D0 | MATCH | 14 | 45% first draft; `vu0CopyVector(&v, &w)` per quad; in cases 2 / 3 `h` first (70.8 -> 78.0%); the y of the first XYZ word of quads 0 / 1 / 2 through `*(volatile int *)&p.y` (the original loads y, z, x there; the last word plain: 78 -> 89.8%); `x0 = x0 + 64.0f * sc;` after the second `vu0FTOI4Vector` (before it, the two `64 * sc` are CSE'd into mul + add where the original has two madd: 94.8%); the head `f32 hy = c->f114->f80.y; f32 base = 0.3f * hy;` AFTER `b` (the original loads the height into $f1 before the 0.3 in $f0: 97.0%); case t < 20 in the order k, r, h, al, sc (the 1.0 used twice interferes with the 30.0 only when h is computed before `sc = 1.0f + r`: MATCH) |
| func_00251A80 | 0x650 | MATCH | 4 | `func_00251560` made `static` (its only caller; the original keeps x, y and five constants in $f0-$f12 across both calls: 29 -> 48%); a T250IVec pair per loop (p0..p5, frame 0xE0); `(f32)(int)r[2]` (72%); `q` before `g` in each loop (81%); the rgbaq written in each loop, not a `col` local (a hoisted invariant is numbered after the counter); `f32 y0 = c->f114->f80.y; f32 h = 0.3f * y0;` (the same height/0.3 swap as 0x252FC0: MATCH). The second kind chain has `y = -30.0f;` in its first arm (an empty arm gives another branch shape) |
| func_00205150 | 0x7E0 | PARKED 96.2% | 8 | twin: ItemModel.c func_002558C0's shadow packet, as a macro `T204_SHADOW(nrm)` for both branches (88.7% at the first draft); `fp, i, j, op` declared in that order (op gets s1); the colour in three steps `col = t.z - cam.y; col = col * cam.x; col = 255 - clamp(col, 0, lim)` (one expression gives the swapped mul.s); `tp = &t;` for the camera ApplyMatrix (with `&t` the matrix pointer and &t swap a0 / v1). Left: d / 0.5 / 0.0 in $f28 / $f29 / $f27 where the original has $f27 / $f28 / $f29 (`nonmatching/tu_00204B00/func_00205150.c` lists what did not move it) |
| func_002FF940 | 0xA20 | PARKED 83.1% | 7 | no twin (func_002FF2A0, the sibling page, matched in batch 169 and gave the frame); the window and the three volume rows exact from the first draft (64%); the button packets' fields read into locals before the first store (`int h = e.h; int v = e.v; int x = e.x; int y = e.y;`, y scaled at the XYZ words) for the chosen button: 83.1%, b / s then in s4 / s3 as in the original. Left: the loop over the other three buttons reads v, a, h, y before the RGBAQ store, x after the first UV store and h again for the last XYZ word; no form tried gives that order (`nonmatching/tu_002F9D10/func_002FF940.c` lists them) |
| func_002F9D10 | 0xEB0 | not tried | 0 | the budget went to step 3; it needs the .rodata range of its jump table jtbl_0038F960 |

- func_00252FC0 went to 14 runs, two over the cap of 12 for a large function: run 12 was at
  97.0% with one register pair left, and the two runs after it gave the MATCH.

## Step 3 (tu_002ED2E0)

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_002F0FC0 | 0x4B0 | MATCH (was 98.7%) | 2 of 3 | the bar limit `lim = j + 5; lim = (lim > 9) ? 9 : lim;` (`slti at, lim, 10; bnez at` over `lim = 9`); `(lim < 10) ? lim : 9` gives `beqz` / `b`, every if form swaps two registers (85.6%), `(j + 5 >= 10) ? 9 : j + 5` puts the compare in $v0 (99.3%); `(j + 5 > 9) ? 9 : j + 5` matches too. The parked file is deleted |
| func_002F1920 | 0x4D0 | MATCH | 3 | the frame of func_002F1470 / func_002F2240 (the tab icons as func_002F1470's loop: `128.0f * ((i == (u8)sel) ? 1.0f : 0.45f)`, a `QVec pos = {0}` block); `W.busy = 0;` first; the empty-list branch `i = 0; sl = i == c && m >= 5;` (as func_002F2240); the row flag in two steps, `sl = (i == c); sl = sl ? m >= 5 : sl;` (`&&` gives `bne` / `b`: 97.7%; `sl = i == c; if (sl) sl = m >= 5;` the right code with a nop in another place: 98.7%) |

Not tried (budget): 0x2F2AC0 (0x520), 0x2EF6A0 (0x670), 0x2EE2A0 (0x790), 0x2ED2E0.

## Idioms (also in docs/decomp_guide.md §6, "batch 171")

- `(f32)(int)u16` for a plain `cvt.s.w`; a float local for a loaded value before a constant
  multiply (the $f0 / $f1 swap); a static callee keeps float registers across the call; the
  rgbaq written in each loop; `*(volatile int *)&p.y` for the y-z-x XYZ load order; an update
  after the FTOI4 against CSE; `tp = &t` for ApplyMatrix; a product in steps; packet fields
  read into locals before the first store.
- A 0/1 flag `a && b` whose original is `xor; sltiu; beqz; slti; xori`: in a loop write it in
  two steps (`sl = (i == c); sl = sl ? m >= 5 : sl;`); outside the loop (`i = 0`) the plain
  `&&` gives it.
- `min(x, 9)` as `x = (x > 9) ? 9 : x` (the compare into $at, `bnez` over the store).

## What remains

- tu_00250FD0: 0x252270, 0x254090, 0x254440, 0x254940, 0x254AB0 (parked earlier).
- tu_00204B00: 0x204C50 (98.0%), 0x205150 (96.2%).
- tu_002F9D10: 0x2F9D10 (asm), 0x2FF940 (83.1%).
- tu_002ED2E0: 0x2ED2E0, 0x2EE2A0, 0x2EF6A0, 0x2F2AC0 (asm).

## For the next review

- The three declarations kept local in step 1 (`func_0031B090`, `func_00317C40 / 7F30`,
  `func_001B4EF0`) differ in type between units; merging them needs a cast at each call.
- 0x205150: the three float registers d / 0.5 / 0.0 are numbered in another order; the forms
  that did not move it are in its parked file.
- 0x2FF940: the loop's packet reads look like another macro (the store order of T2F9_SPR with
  the field reads inside it) or an inline function; worth a fresh look with that in mind.
- func_00252FC0 went two runs over its cap (see step 2).
