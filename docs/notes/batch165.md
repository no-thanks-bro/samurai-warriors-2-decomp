# Batch 165 (real build): leads in the units of the last sitting

Queue item 165.

## Summary

- **Step 1 (tu_002F3C20)**: func_002F3C20 (81.6%), func_002F4000 (90.0%) and func_002F4DD0
  **MATCH** - tu_002F3C20 is **21 / 21** in C. 2 runs of the 10-run cap. The fix: the random
  part of the colour / alpha in a **two-definition local** `r`
  (`r = 0.125f - (f32)(int)(T2F3_RAND() % 25) / 100.0f; c = (int)(128.0f * (0.75f + r));`, three
  times / once per switch arm). func_002F4DD0 then matches as it was parked (both callees static
  C above it). The unit gets its `.rodata` range 0x38F8E0-0x38F900 (func_002F3C20's jump table
  jtbl_0038F8E0, `tools/rodata_range.py tu_002F3C20`); sha1 OK.
- **Step 2 (tu_001A1EB0 remainder swap, 0x1A6FD0 / 0x1A72A0 / 0x1A7580)**: not solved, 10
  miniature runs (the cap; the per-function runs not spent, no form to try). The mechanism is
  found: MWCC numbers a scalar assignment's right side (the byte load) before the left side's
  address; the original has the destination address first. A 1-byte struct / union copy does
  that and gives the remainder exactly, but changes the unrolled main loop (see below). Open.
- **Step 3 (tu_002EC250)**: func_002EC2D0 (93.0%) **MATCH** in 3 runs (a later web: the
  pointer variable reused); func_002EC600 83.2% -> **88.8%** in 4 runs (every FPR right now,
  only the type extraction's place is left), parked again. tu_002EC250 is 15 / 16; its
  `.rodata` waits for func_002EC600.
- **Step 4 (tu_002F75C0)**: func_002F8690 (93.9%) **MATCH** in 1 run: `UBaseRec *u = e->f68;`
  as the block's first local. tu_002F75C0 is 21 / 21 in C.
- **Step 5 (chore)**: `tools/check_parked.sh`: 146 files, all OK; 2 MATCH (Stage 0x195130 /
  0x1954B0, see below); 12 files whose header score differed from today's compile got a first
  line "Score (batch 165, tools/check_parked.sh): best N% today ..." that says why (most are
  "needs a callee static" or "the pragma sweep's number"); a re-run of those 12 shows header =
  score.

Functions added: 5, 3312 bytes (0x2F3C20 0x3E0, 0x2F4000 0x2B0, 0x2F4DD0 0x150, 0x2EC2D0 0x280,
0x2F8690 0x290); parked: 1 (0x2EC600, again, at 88.8%); 0x1A6FD0 / 72A0 / 7580 stay parked.

## Per function

| Function | Unit | Result | Runs | How / what is left |
|---|---|---|---|---|
| func_002F4000 | tu_002F3C20 | MATCH (90.0% before) | 1 | two-definition local `r` for `0.025 - rand % 5 / 100`, one assignment per switch arm (6 forms: the block-local `r`, an inline returning it, an inline for the whole alpha, `r = 0.05 + (...)` all stay at 90.0%) |
| func_002F3C20 | tu_002F3C20 | MATCH (81.6% before) | 1 | the same: `r` assigned three times; its declaration place and the height's form do not matter (24 versions, 6 MATCH) |
| func_002F4DD0 | tu_002F3C20 | MATCH (parked as "MATCH with C callees") | 0 | the parked file's body, unchanged |
| func_001A6FD0 / 72A0 / 7580 | tu_001A1EB0 | parked (97.8 / 98.3 / 98.4%) | 10 miniature | the remainder's numbering order, open (below) |
| func_002EC2D0 | tu_002EC250 | MATCH (93.0% before) | 3 | `e` reused for the Model pointer before the weapon loop (`e = (T2ecWe *)&D_0051F8A0[ch].m[0]`, passed as `(Model *)e`), the loop `for (i = 0, e = r->e[0]; i < 4; i++, e++)` |
| func_002EC600 | tu_002EC250 | parked 88.8% (83.2% before) | 4 | run 3: `d = s[0] - prev; u = (t - prev) / d;` and the powers without a u2 local: every FPR right; left: the type extraction |
| func_002F8690 | tu_002F75C0 | MATCH (93.9% before) | 1 | `UBaseRec *u = e->f68;` first in the row block (3 of 8 block forms match: the declaration order of row / n and statement form do not matter) |

### Why the two-definition local works (the constant block)

The hoisted constants of `128 * (b + (a - x / 100))` are numbered in the order MWCC evaluates
the tree (Sethi-Ullman: the bigger subtree first), so the folded expression gives 100, a, b,
128 - and the later-numbered value takes the lower FPR. The original numbers 128 before b:
the random part was a real variable, so `128 * (b + r)` has two equal-need operands and the
left one (128) is evaluated first. A local assigned once is folded into its use (brief §5),
so `r` must have two definitions - one per switch arm, or three in a row. An inline returning
the value or a block-local `f32 r = ...` per arm is folded and changes nothing.

### The tu_001A1EB0 remainder (step 2, open)

Loop 1 of the three functions copies bytes (`b[i] = GS[i]`), unrolled by 4 with a remainder
loop. In the remainder the original numbers the destination before the source byte: 0x1A6FD0 /
0x1A7580 have `b + i` in the higher register, 0x1A72A0 computes `GS + i` before the byte. MWCC
numbers the right side of a scalar assignment first, whatever the spelling. Miniatures
(scratch, `tools/od.sh`):
- 1-byte struct or union copy (`*(S1 *)&b[i] = *(S1 *)&GS[i]`, `((U1 *)b)[i] = ...`): the
  remainder exactly as the original (operand orders and colours) - but in the unrolled main
  loop the destination becomes the strength-reduced IV: 81-87 instructions, the original's
  67-instruction shape is lost.
- A loop-carried `p++` (destination pointer): the original's main loop, but p is reused in the
  remainder (66, one short).
- The test in the loop condition, or `p++` in the for-increment: the loop is not unrolled.
- A whole-struct copy: a counted lb / sb loop.
- No effect at all: cast-view or member destinations, comma expressions, pointer locals,
  inlines (their arguments are substituted / reassociated), b as a parameter or a loaded
  pointer, p reused in loop 2, i as a later web, u32 counter, s8 destination, chained
  assignment, stores through `S1.v`, memcpy, `(u32)` index casts with struct copies.

A lead for later: a form whose main loop keeps the plain index IV while the remainder sees a
struct copy - e.g. two loops in the source (the unrolled part written by hand, the remainder a
struct copy) - not tried, it changes the loop structure (the original's tests would have to
match a hand-unrolled loop).

### func_002EC600 (step 3)

Run 1 / 2 (36 versions): the type `(w >> 8) & 0x1F` at the top, in the bone block, before the
store, as the switch expression, as a block-local declaration: every place but the top gives the
54-58% colouring where the whole function's numbering moves (o in s0 for s1, the constant 1 in
v0, the jump table in t1). Run 3 (27 versions on the polynomial): `d` first and no `u2` local
-> 88.8%, the FPRs exact. Run 4 (16 versions: the type in the block with four k / n / q / cnt
orders) - all 58% at the right length (230). So the original's in-block extraction goes with a
numbering of the function's outer values that our block form does not give; the lead is there
(o / the constant 1 / the jump-table hoist), not in the key loop.

### Stage 0x195130 / 0x1954B0

`tools/check_parked.sh` reports both as MATCH standalone; their headers say why that is not a
match in the unit (they compile their callee func_00194F50 as static C; with it as asm they are
75.9% / 54.5%). Not touched.

## For the next review

- tu_002EC250 0x2EC600 at 88.8%: one class left (the type extraction's place and the outer
  numbering it drags along); then the unit gets `.rodata` 0x38F4F0-0x38F510.
- The tu_001A1EB0 remainder class is open after 10 miniature runs; do not retry without a new
  idea (the hand-unrolled lead above is the only one not tried).
- The 12 header lines written by the chore say "needs a callee static" for 5 files
  (SceneTitle 0x2A9360, StateShop 0x2DEA60 / 0x2DF5C0, sc_ctrl 0x18ADD0, tu_00147B30 0x14F880):
  their check line compiles against src as it is, so check_parked can not see their best.

