# Batch 287 - real build, fresh large functions, one a part

## Part A

### Summary

func_001B1B30 (cmnparts, 0xAD0, 691 instructions) is C and matches: cmnparts is 35/35 in C
(`tools/mwcc_try.py src/cmnparts.c --data`: 35/35 MATCH, no data item). Standing line 3: nothing
waited in `staging/fixes/` or `staging/improved/` at the start (the untracked
`staging/fixes/tu_001B5390__func_001B8CB0.c` that appeared during the part belongs to the running
study 300 and was left alone).

The function: the flash of SceneTitle.c's logo (its only C caller, func_0029DE40; PartsSugo6's
asm func_002933F0 is the other caller). An ALPHA packet (0x48 / 0x43), then the texel rect uv of
`tex` drawn at the screen rect r as two quads split at `w = uv[2] * clamp(t, 0, 1)`,
`t = (k % n) / (n / 3) - 1`, black on the outer edges and grey a at the split (a = 255 inside
0..1, falling off on both sides through `min.s` / `max.s` and `adda.s` / `madd.s` / `msub.s`),
then a second ALPHA packet (0x44 | 0x80 << 32). The twin func_002A9410 (SceneCharaSel.c) gave the
quad layout (the same store order), the cmnparts macros `CP_YS` / `CP_YD` the y coordinates.

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x1B1B30 | 0xAD0 | 8 | first draft 94.8%; `0.0f > t` / `1.0f < t` for the two range tests; `p[4] = c0;` before `c1 = SCE_GS_SET_RGBAQ(a, a, a, a, ...)` and `w = fw;` after `p[7] = c1;` (49 bad -> 1); the last UV word written v-term first |

Runs: 8 compiles of variants files (8, 1, 8, 8, 1, 12, 16, 6 versions) and one
`tools/regwhatif.py --keep` capture (the PCode stages showed that the colour block's order was
already different before register allocation: a scheduling question, not a numbering one).

Header: the prototype `func_001B1B30(s16 *r, s16 *uv, int z, int b, u64 tex, int k, int n)` is
now in `include/cmnparts.h`; SceneTitle.c's local copy (with its "(asm)" comment) was dropped.
`tools/harness_all.py`: 238 units, 0 bad; `tools/check_parked.sh`: 208 OK, 0 BROKEN (the two
MATCH files are the Stage ones that were MATCH before). `tools/static_scan.py cmnparts`: the
function stays global (SceneTitle.c calls it); its one old candidate func_001B2820 was left as it
was.

### Forms that worked (one line each, also at the end of `docs/guide/idioms.md`)

- [code] One s-register too many (`sq s7`) in a store blast that builds a computed colour next
  to a constant one, the colour's shifts in another order (the original materialises the
  constant first) -> the constant's store before the statement that computes the other colour
  (`p[4] = c0; c1 = ...; p[7] = c1;`) and the float-to-int `w = fw` after the second store: the
  prepass scheduler follows the statement order and the colouring follows the schedule (a
  parameter went from s1 to s7). Every order with `c1 = ...` first scored the same 95.1%.
- [flow] `c.le.s 0, t; bc1t` then `c.lt.s 1, t; bc1f` -> `if (0.0f > t) ... else if (1.0f < t)`;
  `t < 0.0f` / `t > 1.0f` give the other compare and branch.
- [regs] `or a1, a2, a1` (the `<< 16` term first) for a UV word whose u and v are both sums of
  two loads -> `((u64)CP_UV(uv[3] + uv[1]) << 16) | (u64)CP_UV(uv[2] + uv[0])`; the other UV
  words (one operand lighter) take SCE_GS_SET_UV as it is.
- min.s / max.s through the one-instruction inline asm helpers (cp_min / cp_max, as effect.c's
  fx_min / fx_max): `cp_max(0.0f, cp_min(1.0f, t))` and `cp_max(0.0f, cp_min(255.0f, 255.0f +
  2.0f * (255.0f * t)))` gave the original's `min.s`, `max.s`, `adda.s` / `madd.s` at the first
  compile.

### Parked

None.

### Timing

One function, no promotion: about 25 minutes from the card to the commit script (8 compile runs
of 1-1.5 s each; the rest reading and writing). The `timing:` line of `tools/verify.sh` is in the
commit script's output.

### What remains in the unit, next

cmnparts: func_001AF1F0, func_001AF990, func_001AFF60, func_001B0150, func_001B04F0 are still
`INCLUDE_ASM` (`tools/next.py --unit cmnparts` lists them with their state). Part B of this item is next
(func_002BC070, tu_002BBF00).

### For the next review

- The `--keep` stages answered the question in one call: `000005-before_scheduling` against
  `000007-before_register_allocation` showed that our colour block was already in another order
  before the colouring, so the s7 was not a numbering question (regwhatif's "interference graph
  differs" line named the colour constant, which was a mapping artefact of the reordered block).
  Worth a line in the guide's regwhatif paragraph: when the `[code]` miss is one extra s-register
  and the block around it is reordered, read the stages before any numbering move.
- `tools/mwcc_try.py --version NAME` (item 289's tool step 2) would have saved two
  one-version variants files here.

## Part E

### Summary

Standing line 3 only: the two fix files of study 300 (`docs/notes/batch300.md`, Parts A / B) put
into the build with `tools/check_fixes.py --apply`, each in a commit of its own.

1. func_002ED2E0 (tu_002ED2E0, 0xF70) - alone, as the item says: `config/units.csv` row
   `tu_002ED2E0,c,0x2ED2E0-0x2F3750,0x38F510-0x38F570,,` (jtbl_0038F510; `tools/rodata_range.py
   tu_002ED2E0 --also func_002ED2E0` printed exactly this range, its one item `ok`), configure,
   then `check_fixes.py --apply`: `MATCH 985/985 head +36`, `unit tu_002ED2E0: 29/29 MATCH, data
   OK`; `mwcc_try.py --data`: `data OK @383 .rodata size 0x5c @ 0x38f510`. The unit's head
   comment (status, data) and `include/tu_002ED2E0.h`'s "asm" comment after the prototype were
   brought up to date (`docs/guide/headers.md` says so). The parked func_002EE2A0.c still
   `OK 91.7%` (`tools/check_parked.sh`). tu_002ED2E0: 29 of 30 C.
