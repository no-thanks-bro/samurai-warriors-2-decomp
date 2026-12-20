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
2. func_001B8CB0 (tu_001B5390, 0xB10) - no `config/` edit (no data of its own):
   `check_fixes.py --apply`: `MATCH 707/707 head +13`, `unit tu_001B5390: 41/41 MATCH, data OK`.
   `tools/static_scan.py tu_001B5390`: two candidates, func_001B8CB0 (new; its only caller is the
   unit's static func_001BEFC0) and func_001BE520 (an old candidate, left as it was).
   `tools/make_static.py src/tu_001B5390.c func_001B8CB0` (definition and the unit's prototype),
   then `mwcc_try.py --data`: 41/41 match - it stays static, as its siblings func_001BABD0 /
   func_001BAF20 / func_001BB4A0. The parked func_001BF3A0.c still `OK 91.0%`. tu_001B5390: 41 of
   44 C.

| address | size | unit | check_fixes | linkage |
| --- | --- | --- | --- | --- |
| 0x2ED2E0 | 0xF70 | tu_002ED2E0 | MATCH 985/985 (data OK, jtbl in the row's range) | global (StateShop.c) |
| 0x1B8CB0 | 0xB10 | tu_001B5390 | MATCH 707/707 | static |

The study's forms (`docs/notes/batch300.md`, "Forms that worked" of Parts A and B) are at the end
of `docs/guide/idioms.md` (4 entries) with one line each in `docs/guide/index.md` - [flow] (the u8
state test), [regs] (the pointer declared after the ints), [code] (the slide-in loop with the
case_stores recipe; the quad pointer assigned after the texture call); `tools/guide_index.py
--check`: `INDEX OK 526 references`.

### Parked

None.

### Timing

Fix file 1 (alone, a data range): about 2 minutes from the row edit to the commit script's start;
the script's `timing:` line `configure 22 s, ninja 48 s, progress + units 41 s, total 111 s`.
Fix file 2: about 3 minutes to the commit script (apply, static scan, guide lines, notes).

### What remains, next

- tu_002ED2E0: only func_002EE2A0 (parked, 91.7%). tu_001B5390: func_001B75D0 (asm, never tried;
  the font callback func_001B8CB0 sets; siblings func_001B70C0 / func_001B97C0 / func_001BA1F0 /
  func_001BDA90; static candidate once C), func_001BBBA0 (asm, never tried), func_001BF3A0
  (parked).
- Left for a header step (not done in passing, as the study's notes say): tu_002ED2E0's local
  TbfBlink / func_0030C190 (tu_0030BFF0.h, whose func_0031B090 view differs) and func_002CDBF0
  (ScenePreBattle.h) copies; tu_001B5390's func_001A9210 / func_001B75D0 prototypes into the
  unit's lists.
- Part B of this item is next (func_002BC070, tu_002BBF00).

### For the next review

- Nothing blocked. Both fix files matched in the build exactly as the study's check said; the
  data range came straight from `rodata_range.py --also`.

## Part B

### Summary

func_002BC070 (tu_002BBF00, 0xA50, 659 instructions) is C and **matches at the first compile**
(`tools/mwcc_try.py src/tu_002BBF00.c --data`: 23/23 match, the function `MATCH 0 bad 659/659`).
Global (tu_0023C8C0.c's func_0023C9A0 / func_0023FD00 call it). Functions tried 1, matched 1.

What the function is: the window set-up of step a (tu_0023C8C0.c): the step counter D_005C4D30
cleared, then a sparse switch (cases 0, 1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 20 - a compare chain
tested from 20 down, the bodies ascending) of interpolator records (the unit's TbLerp externs
D_005C4A80 .. D_005C4CD8; cases 0 / 1 set records 4 / 6 only when the game mode D_004E2DC0 is not
2), the sounds func_002CDBF0(8 / 0x12 / 0x14 / 0x16 / 0x18 / 0x1A) and the cursor blink
func_0030C190(D_005C4D14, 1.0f, 0x40, 0x40, 0, 1) (case 5: once with dir 0, then 1; case 11 also
clears the angle D_005C4D2C).

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2BC070 | 0xA50 | 1 | ScenePreBattle.c func_002CDBF0's form (a closer twin than the card's func_0034D1E0: same TbLerp records, same blink call, the same `D_004E2DC0[0] != 2` block): `case_stores.py --draft` per case, `tb_at` / `tb_to` = `pb_at` / `pb_to`, the cases ascending; the template's one part (the f32 clear as `= 0.0f` / int cast) matched both ways |

The `case_stores.py` call: `tools/case_stores.py 0x2BC070 --reg t9=L:0x5C4A80 --rec
L.r=0,0x14,33 --member L.step=0x2B0 --member L.blink=0x294 --draft --prefix tb` (a dummy `--reg`
names the base; the folded `%lo` stores are found by address).

Unit edits: the two inlines `tb_at` / `tb_to` above the function; `extern TbLerp D_005C4C88`
(new, only this function) and `extern f32 D_005C4D2C[]` moved up to the data section (its later
copy above func_002C04C0 replaced by a pointer comment). `include/tu_002BBF00.h`'s "asm" comment
after the prototype and `docs/guide/headers.md`'s row brought up to date (comment only, no type
change: no check_parked run needed). `tools/static_scan.py tu_002BBF00`: the one candidate is the
old func_002C04C0 (not touched).

### Forms that worked (also at the end of `docs/guide/idioms.md`, one line in `index.md`)

- [code] A set-up switch compiled as a compare chain (sparse cases tested from the highest down)
  storing whole interpolator records: cases ascending, `case_stores.py --draft` per case, the
  twin's at / to inlines - first compile. `tools/guide_index.py --check`: `INDEX OK 527`.

### Parked

None.

### Timing

About 12 minutes from the card to the commit script's start (one compile run of 2 versions,
one `--data`, one static scan). The `timing:` line of `tools/verify.sh` is in the commit
script's output.

### What remains in the unit, next

tu_002BBF00: func_002BE460 (Part C of this item) is the last `INCLUDE_ASM` of the unit.

### For the next review

- The card's twins (func_0034D1E0 0.52, func_002F9D10 0.48) were the right family but the
  nearest form in practice was ScenePreBattle.c func_002CDBF0 (same records, same blink object
  call, same game-mode block), which `tools/twins.py` did not list: a grep of the callee
  (`func_0030C190(`) across `src/` found it. Worth a line for the queue: for a store-blast
  set-up, grep the C callers of its callees for a twin before writing the inlines.

## Part C

### Summary

func_002BE460 (tu_002BBF00, 0x960, 597 instructions) is C and matches: `tools/mwcc_try.py
src/tu_002BBF00.c --data`: 24/24 match, no data item. **tu_002BBF00 is now all C** (`tools/next.py
--unit tu_002BBF00`: 0 functions). Functions tried 1, matched 1, parked 0. Made static
(`tools/static_scan.py` named it; its only caller is func_002BEDC0 of the unit; the unit still
24/24 with it static).

What the function is: player p's character page (x, y, w, h, alpha k; f != 0 = only the window):
the window func_0030DBC0, the name (func_001B0250 of func_0019D220 / 0x19D1E0), the emblem object
(func_001AEA40 / 0x1AF1F0 / 0x1AF930), ten labels (two .data templates of 10 words), the level
and the second value (colour 1 / 6 by func_00311B60), the title, a rule (func_00310390), the
selected item's name (the 0x13-byte GcItem copied by value, `id % 4 >= 3` picks func_0030B750 or
the boxed text), the player's own item (GameState f43D0, as ScenePreBattle.c func_002D6610), the
first kind of the game list l2E12 marked for p (bit 6 for player 1, bit 7 otherwise; tu_0023C8C0.c's
t23_mark as `tb_mark`), then five value bars (two .data templates of 5 words, the loop counter
4..8 indexes `v[i - 4]`) with their numbers from the second bar on.

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2BE460 | 0x960 | 7 | ScenePreBattle.c func_002D6170 / func_002D6610's form (first compile 95.0%); the GcItem declared before the 0x80 buffer (stack order), `lv` read before `e`, the TB_COL(5) before the bars as volatile stores (`TB_COLV`; else MWCC drops the item block's last TB_COL(5)), the early return `if (f != 0) return;` (else a padding nop before the epilogue), `for (i = 0, sel = 0x10; ...)` |

Runs: 7 compiles of variants files (8, 1, 20, 1, 8, 6, 8 versions; two of them `--short` /
`--diff` views of one version).

Unit edits (src/tu_002BBF00.c): includes `cmnparts.h`, `tu_0019D020.h`, `tu_0030B0B0.h`; the type
`TbI5`; the inline `tb_mark`; the macro `TB_COLV`; the externs `D_0036CDB0` / `D_0036CDE0` /
`D_0036CE00` / `D_0036CE30` (.data templates, only this function; they stay extern - the unit row
has no data range) and `D_0037F7F0` (ScenePreBattle.c's copy); local prototypes
`func_00311B60(int, int)` / `func_00310510(u8, u8)` (ScenePreBattle.c's view). No shared header
changed (so no check_parked run was needed).

### Forms that worked (also at the end of `docs/guide/idioms.md`, one line each in `index.md`)

- [code] Four constant font-state stores (TB_COL(5)) the original repeats right before an
  identical set, ours without the first set -> MWCC drops stores that a later identical store
  overwrites with nothing between; the second set as volatile stores (`TB_COLV`) keeps both.
  Volatile on either set gave the same 597 instructions; the second set is the one in the unit.
- [flow] A padding nop before the epilogue after the function-ending loop (body inside
  `if (f == 0) { ... }`) -> the early return `if (f != 0) { return; }`.
- [order] The spilled `sel = 0x10` preset one slot early (ours before the `lw` of `ch`) -> the
  preset in the for-init after the counter, `for (i = 0, sel = 0x10; ...)`; a statement before the
  loop, `sel = 0x10, i = 0`, a declaration initialiser and a separate `i = 0;` gave the early slot.
  `tools/guide_index.py --check`: `INDEX OK 530 references`.

### Parked

None.

### Timing

About 25 minutes from the card to the commit script's start (7 compile runs of 1-2.5 s, one
static scan). The `timing:` line of `tools/verify.sh` is in the commit script's output.

### What remains in the unit, next

tu_002BBF00: nothing (all C). Part D of this item is next (func_0025F040, tu_0025CDA0).

### For the next review

- A `GameChara *` local for the chara block (`gc->f24`, `gc->r[gc->fC4]`) scored 0.2 points
  below the repeated `TB_GS->chara[ch].` form (the address CSE'd either way).
- The early-return / padding-nop pair may be worth a line in the guide's label rule (section
  "Fixed by the flags"): the epilogue label after a loop is padded when the loop closes an
  if-body, not when the function returns early before the loop.

## Part D

### Summary

func_0025F040 (tu_0025CDA0, 0xE70, 921 instructions) - **parked at 99.7%** (3 bad, 921 / 921)
after the item's ten runs; the attempt is `nonmatching/tu_0025CDA0/func_0025F040.c` (two
versions; `tools/check_parked.sh`: `OK 99.7%`). Functions tried 1, matched 0, parked 1. The
build is unchanged (the `INCLUDE_ASM` line stays, with a NON-MATCHING comment above it).

What the function is: mode 2's step (the two-character duel of SecretsScene.c; a = s->p28, b =
s->p2C). While s->step < 5 both work cameras come from the camera keys (`s->f04` = 0 / 1 stored
and read back - the store-to-load forwarding of the parked func_0025ED70); b's key comes from
a new part of the scene file, `T25CFile.mkeys` (0x10: two keys per motion type, the type
mapped 0x1A..0x23 -> 0..9, 0x26 -> 10, 0x2A -> 11) when b is no player (f14E >= 2). Then two
8-case switches written as func_0025E070's (twin): s->step drives a (jtbl_0038BC20; case 4 waits
for b's s->f20 == 4, pushes the pair apart with func_0025D480 and picks the camera with
func_0025D680; case 6 restores camera 0 and plays the finishing effects), s->f20 drives b
(jtbl_0038BC00; its case 2 / 6 effects only for a player). The tail runs both characters
(func_0015EE50), b's pad func_001769A0, and the three companion objects
D_00484350[0x89 + side * 3 + i] of the one with motion type 4.

| address | size | runs | result |
| --- | --- | --- | --- |
| 0x25F040 | 0xE70 | 10 | PARKED 99.7%: first draft 86.4%; `int side` for the fl tests and D_004C3F50[side], `int k`, `&D_004C42F0` for camera 0's eye, the key in a local before the first func_0025CF00 -> 94.3%; the motion map as a u8 inline, `e` read before `s->f45 = 1` -> 96.5%; `int i;` before `Chara *c;` -> 97.5%; `int cb = pl[b->f14E].chara;` as a statement -> 99.1%; the comma condition -> 99.7% |

Runs: 10 compiles of variants files (16, 48, 48, 8, 30, 9, 5, 4, 10 versions and the pragma
sweep, 348 versions) plus single-version views and three `tools/regwhatif.py` calls (the
second one named the cb fix: "number the product after buf + keys").

### Parked

- func_0025F040, best 99.7%, class [code]: one constant, `daddiu v0, zero, 0x3E` (the
  motion-type fallback of b in the step < 5 block) is `addiu` in ours, and the best version's
  comma condition `if (e = D_00378000[ch], s->f45 = 1, e)` costs a 16-byte stack temp (frame
  0xD0 against 0xC0); written as statements (99.1%) the frame is right but the D_00378000
  address / the 1 swap v0 and v1 (regwhatif: the interference graph differs). Tried for the
  daddiu: the fallback as a u8 / u16 / u32 / u64 / s64 / int local, the t25c_mot inline, a
  ternary, `m = t25c_mk(m)`, `n = m` with the chain on n, an int-parameter inline, a preset
  (flow differs), the pragma sweep. **Lead**: the daddiu came only when the constant's C
  variable is also the chain's variable (the chain written on m directly: daddiu, but the
  subtraction then reads the unmasked m, 94.3%) - one variable with a masking redefinition
  between, `m = m & 0xFF;` / `m = (u8)m;`, then the chain on m. All of it is in the parked
  file's header.

### Unit edits (src/tu_0025CDA0.c, no code change)

- `T25CFile` gets `int mkeys; /* 0x10 */` (the motion-type key sets; only func_0025F040 reads it).
- The prototype `int func_0025D480(Chara *a, Chara *b);` (asm, parked; the parked file's
  definition has the same type) in the unit's "this unit (asm here)" list.
- A comment above func_0025F040's `INCLUDE_ASM` line (what it is, the NON-MATCHING pointer).
- `tools/mwcc_try.py src/tu_0025CDA0.c --data`: every C function MATCH, `data OK` (.rodata
  0x38BBE0, 0x18). `tools/check_parked.sh`: 209 OK, 0 BROKEN (the two MATCH files are the old
  Stage ones). No shared header changed.

### Forms that worked (also at the end of `docs/guide/idioms.md`, one line each in `index.md`)

- [regs] A key address `buf + keys + chara * 0x140 + k * 0x20` whose product the original
  numbers after the sum -> the indexed chara load as its own statement (`int cb = ...chara;`),
  the product in the key expression.
- [regs] A trailing loop's pointer and counter in swapped s-registers -> `int i;` declared before
  `Chara *c;`.
- [regs] A u8 copied with `andi v1, v0, 0xFF` before a compare chain that works on the copy ->
  the chain as an inline with a `u8` parameter.
- [regs] `&T25C_CAM[0].eye` CSE'd into s0 across a call where the original rematerialises the
  mid-struct label -> `extern QVec D_004C42F0;`, `&D_004C42F0`.
- [regs] Two constant locals in s7 / fp in a second switch, immediates in the first: plain int
  locals assigned once (MWCC's own behaviour); the order follows declarations and assignments.
- [regs] A comma condition's value is a stack temp (+0x10 frame); open.
  `tools/guide_index.py --check`: `INDEX OK 536 references`.

### Timing

About 45 minutes from the card to the commit script's start (10 compile runs of 1-10 s each,
the pragma sweep 5 s for 348 versions, three regwhatif calls of ~7 s). The `timing:` line of
`tools/verify.sh` is in the commit script's output.

### What remains in the unit, next

tu_0025CDA0: 18 of 23 functions C; asm: func_0025D030 (parked 95.5%), func_0025D480 (parked
88.3%), func_0025ED70 (parked 58.0%), func_0025F040 (parked 99.7%, this part), func_0025FFA0
(parked 71.8%). When func_0025F040 matches, its unit row needs the .rodata range
0x38BBE0-0x38BC40 (`tools/rodata_range.py tu_0025CDA0 --also func_0025F040` prints it; both
jump tables `ok`). Item 287 is done with this part; 289 is next in the real-build lane.

### For the next review

- func_0025F040 is one constant from a match: worth one study run on the lead above (the
  masking redefinition `m = m & 0xFF;` before the chain) and on a form for the f45 block that
  keeps the original's registers without the comma's stack temp. A good small study item.
- The item's ten-run cap stopped this one with an untested lead; for a function at 99%+ the
  pragma sweep took the tenth run (the brief's "one or two differences left" step).
