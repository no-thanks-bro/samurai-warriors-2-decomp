# Batch 166 — the battle HUD markers tu_00250FD0 from scratch (harness only)

## Summary

- New staging file `staging/tu_00250FD0.c` (file-map row 0x250FD0-0x254C10, 30 functions,
  0x3C40 bytes of code): **17 of 30 functions MATCH** (0x1660 bytes); 10 parked; the three
  large ones (0x2515F0, 0x251A80, 0x252FC0) not started.
  - Parked tries: `staging/nonmatching/tu_00250FD0/` (one `--variants` file each, header with
    score and diff class). The staging file keeps their prototypes and a PARKED placeholder.
- What the unit is: the floating markers of the battle HUD, drawn into two per-frame GS packet
  buffers (`D_00583100.buf[2]` = `D_005833E0[SPR 0x150]`, layout `T250Buf`, 0x8010 bytes):
  - 61 gauge records (`T250Bar`): an officer's life bar and name over its head
    (func_00254AB0 → func_00254A10 → func_00254440 → func_00253D10 / func_00254090).
  - 10 item records (`T250Item`): the name of a picked-up item over the player for 120 frames
    (ItemModel.c → func_002513E0; func_002525D0 → func_00252440 → func_002520D0 →
    func_002515F0 / func_00251A80).
  - 2 player records (`T250Side`, seven quads): short icon requests e[0..4]
    (StateBattle.c / tu_001FEBA0 set them, func_00253AD0 draws them).
  - The state of all three is `D_005833E8` (`T250St`, 0x68 bytes, used only by this unit).
  - func_00250FD0 / func_00251250 project a character's head / a point through the camera
    `D_0039C4C0` and test it against the screen (ModelSugo6.c's func_002E6190 with 256 / 112).
- First all-file compile: 2 of 27 small functions. Fixes that moved many functions at once:
  - the state and the HUD block through `T250St *const s = &D_005833E8;` /
    `T250Hud *const hud = &D_00583100;` locals (direct members recomputed the address per store)
  - the accessor inline `t250_side(b, i)` (operand order of the addu, 5 functions)
  - `extern T250Buf *D_005833E0[];` without a size (sized 2 it was gp-relative)
- Boundaries: both neighbouring rows stay as they are (see "Unit boundary").
- `tools/loop_guards.py --unit tu_00250FD0`: no constant-init guards.
- Checks:
  - `tools/dk.sh python3 tools/mwcc_try.py staging/tu_00250FD0.c --data` (live `include/`):
    17/17 match, no data in the C file.
  - `tools/verify.sh staging/tu_00250FD0.c`: VERIFY PASS.
  - `tools/rodata_range.py --staging staging/tu_00250FD0.c`: no `.rodata`.

## Per-function table

Runs are compile runs after the first all-file compile. A `--variants` run counts as one.

| function | size | what | runs | what made it match / state |
|---|---|---|---|---|
| func_00250FD0 | 0x280 | head of character c (bone 10) + h to the screen of view k; hidden flags b6 / b7 of byte 0x198 | 0 | first draft (the clip test of ModelSugo6.c) |
| func_00251250 | 0x190 | point to the screen (PartsSugo6.c) | 0 | first draft |
| func_002513E0 | 0x180 | add an item name (ItemModel.c) | 2 | PARKED 61.7% |
| func_00251560 | 0x90 | alpha of an item name | 1 | `a > 0x66` (not `>= 0x67`): `slti at` |
| func_002515F0 | 0x490 | item name glyphs | - | not started (asm) |
| func_00251A80 | 0x650 | item name over the player (VU0) | - | not started (asm) |
| func_002520D0 | 0x1A0 | one item name per frame | 5 | `s->chara[i]` direct (no pointer locals); scissor through `t250_scissor(k)` |
| func_00252270 | 0x1D0 | item list init | 4 | PARKED 86.2% (lifetimes pragma 89.7%) |
| func_00252440 | 0x190 | item slot i | 3 | direct members; `D_00583100.buf[j]` direct in the clear loop |
| func_002525D0 | 0xD0 | item names of the frame | 0 | after the `s` local |
| func_002526A0 | 0x20 | request 0 | 1 | `T250St *const s` |
| func_002526C0 | 0x280 | request 0 icon (100 above the position) | 2 | PARKED 88.7% |
| func_00252940 | 0x170 | request 1 + its picture | 3 | stores per field through `T250Buf *b`, `t250_side` |
| func_00252AB0 | 0x290 | request 1 icon (head, 40 for 0x7A..0x88) | 3 | PARKED 88.9% |
| func_00252D40 | 0x20 | request 2 | 0 | after the `s` local |
| func_00252D60 | 0x260 | request 2 icon (head + 100) | 5 | PARKED 88.0% |
| func_00252FC0 | 0x4D0 | the banner pair (VU0) | - | not started (asm) |
| func_00253490 | 0x30 | request 3 | 0 | after the `s` local |
| func_002534C0 | 0x100 | request 3 banner | 6 | `t250_side` in the hide macro |
| func_002535C0 | 0x30 | request 4 | 0 | after the `s` local |
| func_002535F0 | 0x110 | request 4 banner | 0 | as 2534C0 |
| func_00253700 | 0x3D0 | request init + the icon quads | 3 | `T250Buf *b = hud->buf[j]`, `&b->side[i].q[n]`; `s` declared before `hud` |
| func_00253AD0 | 0x240 | the requests of the frame | 0 | PARKED 77.8% (first draft) |
| func_00253D10 | 0x380 | officer name (func_001AFF60) | 4 | `f32 w = func_0019CEC0(..)`; `k = call; for (i = k; ..)` (8x unrolled); a quad pointer in the body; `p.x` before `p.y` |
| func_00254090 | 0x3B0 | the gauge | 0 | PARKED 79.0% (first draft) |
| func_00254440 | 0x350 | gauge + name of one officer | 0 | PARKED 61.0% (first draft) |
| func_00254790 | 0x1B0 | gauge record init | 2 | sub-record pointers; the font texture through an inline with returns; pointers declared before `j` |
| func_00254940 | 0xD0 | gauge init | 3 | PARKED 91.8% |
| func_00254A10 | 0xA0 | gauges of every officer | 1 | `T250_E((u32)i)` (guide §6 (B): no strength reduction) |
| func_00254AB0 | 0x160 | gauges of the frame | 5 | PARKED 69.2% (common_subs pragma 75.3%) |

## Parked

All ten got one `tools/pragma_variants.py --set core` run (13 versions each); none matched.
Better with a pragma (hints only, not used): func_00252270 `opt_lifetimes off` 89.7%,
func_00254440 `opt_common_subs off` 63.5%, func_00254AB0 `opt_common_subs off` 75.3%.

- func_002526C0 / func_00252AB0 / func_00252D60 (88%, one body): all but the first XYZ word.
  The original loads the FTOI4 result y, z, x (here z, y, x), has &w in t1 and the alpha in
  t2 (here t0 / t1), and materialises 24.0f after the store. The second XYZ word matches.
  Tried on 252D60: `p.z >>= 4` inside the macro call, an inline `t250_xyz(&p)`, other orders
  of w / p0 / p1, al / q declared apart, the 38.4f add before the store. **Fix one, fix three.**
- func_00254940 (91.8%): the loop head; the original stores `cnt[i] = 0`, sets j = 0 and then
  loads `buf[i]`; here the load is first. Tried every order, const / non-const pointers, cast
  view and direct member for the store.
- func_00252270 (86.2%): loop counter registers (orig j s2, a[] counter s3, b[] / c[] counter
  s4). Two counters (k / m) and declaration orders tried.
- func_00254AB0 (69.2%): the original reads the bound `s->cnt[SPR]` once before the loop and
  computes the final `s->cnt[SPR] = s->n` address again after it; MWCC here keeps the address
  across the loop (same expression) or reloads the bound in every pass (SPR(u32) in one of
  them). A local bound unrolls the loop 8x.
- func_002513E0 (61.7%): register webs of the slot search; the original reloads D_004E2F70
  for the split-screen test after the slot stores and has 2 more instructions.
- func_00253AD0, func_00254090, func_00254440: first drafts, not studied (budget).

## New idioms

- **Accessor inline flips the addu**: `&b->side[i]` (index a computed product) gives
  `addu idx, base`; `static inline T250Side *t250_side(T250Buf *b, int i) { return
  &b->side[i]; }` gives the original's `addu base, idx` (func_00252940 4 bad → 0, then
  2534C0 / 2535F0 through the hide macro). Conversely, for `s->chara[i]` with i a plain
  register, a pointer local `u8 *pc = &s->chara[i]` gives `addu s, i` and the direct member
  `s->chara[i]` gives the original's `addu i, s` (func_002520D0, func_00252440).
- **A call in a for-init does not unroll**: `for (i = call(..); i < 2; i++)` stays rolled like
  a for without init; `k = call(..); for (i = k; i < 2; i++)` is the original's 8x body with
  the overflow guards (func_00253D10).
- **`f32 w = call()`** puts the `cvt.s.w` right after the call (int `w` converts at the use).
- **`a > 0x66`** compiles to `slti at, a, 0x67; bnez at`; `a >= 0x67` uses a GPR (0x251560).
- **Prologue order of two pointer locals** to globals follows the declaration order
  (func_00253700: `s` before `hud`; func_00254790: pointer locals before `int j`).
- **Inline with early returns = two `b join`**: a value chosen as `if (t == -1) t = X; else if
  (n) t = X;` falls through; the original's second `b` (and the padding nop) came from an
  inline returning in each branch (`t250_font_tex`, func_00254790; cmnparts' func_001B0B10
  writes the if / else-if).
- **Unsigned compares of a u8 parameter**: `f = (u32)ch >= 0x7A && (u32)ch < 0x89;` is the
  original's sltiu pair with the shared constant 1 (func_00252AB0).
- An extern pointer array **without a size** avoids gp-relative addressing.

## Unit boundary

- Start: func_00250FD0 is called only from inside the unit (252AB0, 252D60, 252FC0, 254440);
  tu_0024EDC0's code ends at 0x250FD0 and its `.data` row at 0x36C3B0.
- End: func_00254AB0 (0x254AB0, 0x160) ends at 0x254C10, ItemModel.c's first function.
- `.data` 0x36C3B0-0x36C568 (D_0036C3B0, D_0036C460, D_0036C480, D_0036C550) is read only by
  this unit; ItemModel.c's `.data` starts at 0x36C570.
- `.bss` D_005833E8 (`T250St`) is used only by this unit but lies inside StgTexture.c's
  `.bss` row (0x5830F0-0x583498), with D_00583100 / D_005833E0 (shared with tu_001FEBA0).
  It stays extern; no row changes.
- **No boundary change.**

## Promotion list

### staging/tu_00250FD0.c → src/tu_00250FD0.c

- `config/units.csv` row: `tu_00250FD0,c,0x250FD0-0x254C10,,,` between tu_0024EDC0's row
  and ItemModel's. No `.rodata` (rodata_range: none); `.data` / `.bss` all extern.
- Not matching → `INCLUDE_ASM`: the ten PARKED placeholders (files move to
  `nonmatching/tu_00250FD0/`) and the three `asm` placeholders (0x2515F0, 0x251A80,
  0x252FC0). The staging file keeps all prototypes; matched callers call them as globals.
- Linkage: every function is global in the staging file.
  - Called from outside: 251250 (PartsSugo6.c), 2513E0 (ItemModel.c), 2526A0 / 252940 /
    252D40 (StateBattle.c), 252270, 2525D0, 253490, 2535C0, 253700, 253AD0, 254940, 254AB0
    (tu_001FEBA0, asm). The C callers' prototypes agree with the staging file, except that
    PartsSugo6.c declares `int func_00251250(QVec *out, void *pos)` (here `QVec *pos`).
  - The other 17 are called only inside the unit; left global (no matched caller needed a
    static callee).
- Local views of other units' types (typedefs in the file):
  - `T250E` = Obj4F5940 (`D_004E5BE0.e[]`, 0xC0) through `T250_E(i)`; `T250Off` = its +0x68
  - `T250Bits` = Chara byte 0x198 (types.h names b198_0 / b198_1 only)
  - `T250Font` = cmnparts.c's CpFont (`D_00361E70`)
  - `T250Hud` = the 0x2E0 bytes before `D_005833E0` of the HUD block `D_00583100`
- Local prototypes (no header has them): func_00105190, func_001056F0, func_00105910,
  `void *func_0014FBE0(int, int)` (as effect.c), func_0019CEC0 (as SceneTitle.c),
  func_001AFF60 (as cmnparts.h). Local externs: D_004E3070, D_00361E70 / 78 / 98 / 9A,
  D_0036C3B0 / C460 / C480 / C550, D_00377CD0, D_00583100, D_005833E0 (no size), D_005833E8.
- `D_00484350[0].f178` / `[1].f178` stand for the asm's D_004844C8 / D_00484AF8 (same
  addresses); the harness accepts them.

## What remains

- The three large functions, in this order: func_002515F0 (0x490, glyph quads; a
  `gen_variants.py` template), func_00252FC0 (0x4D0, VU0), func_00251A80 (0x650, VU0, last).
  The drafts of their bodies are in this batch's analysis (item record layout `T250Item`,
  side quads q[3..6]); none was compiled.
- The XYZ issue of the three icon functions (one fix should move all three).
- func_00253AD0 / func_00254090 / func_00254440: only first drafts.

## For the next review

- 17 / 30 from scratch; the families matched by shared helpers (`t250_side`,
  `t250_scissor`, the hide macros), as in batch 162.
- Watch-out: an `awk` insert keyed on a function's name also hit its prototype and put a
  file-scope `T250St *const s = ...;` into the file — it compiled silently (a new global
  object). Key edits on the definition line (`... {`).
- Cost: about 230 tool calls in two context windows, about 70 compile runs (plus the pragma
  sweeps, 130 versions).
