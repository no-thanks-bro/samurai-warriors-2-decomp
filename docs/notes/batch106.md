# Batch 106 (harness-only): tu_00305AE0 from scratch

## Result

- New file `staging/tu_00305AE0.c`, text 0x305AE0-0x3077F0, 17 functions: **16 MATCH**
  (0x1BF0 of 0x1D10 bytes), func_00306150 (0x120) parked at 94.3%
  in `staging/nonmatching/tu_00305AE0/func_00306150.c`.
- Final check against the live `include/` (no `-I`): 16 / 16 match; `--data` clean;
  `tools/verify.sh staging/tu_00305AE0.c`: VERIFY PASS. Nothing in the build changed.
- **Unit boundary: the unit is part of tu_00302200's source file**, and that file starts at or
  before 0x300360 and runs to about 0x30B0B0 (see "Unit boundary"). The unit cannot be promoted
  as its own C unit: its callers of func_00300360 / func_00302500 only match when those two are
  `static` and defined above them in the same file.
- What the unit is: ObjAction action type 15 (type table D_0038DDC0, row at 0x38E090: f00
  func_00306150, f08 func_00306270, f0C func_00306280, f14 func_003022A0 of tu_00302200, f18
  func_003074B0, f1C func_00307650). A spawner slot
  without an object starts the waiting slots in turn (list D_0039C7AC, count D_0039C7B0); each
  slot owns a work record (D_005E8BB0[4], free list D_0039C7B4) and spawns a flying object in
  one of the stage's areas (D_005EBD30[4], count D_0039C7B8, chosen by size and chance) when no
  player is near; the object flies with the physics of tu_00300B80 (callback table D_003981A0,
  entry 3 = func_00305AE0 steers it along the stage path D_005EBEB0), and when it hits a
  player's hit box (func_00306D20) or the ground (func_003069D0) it breaks into its parts
  (func_00306F50), which fall and bounce (func_00307250) until the slot restarts.

## Per function

Runs = compile runs on that function (a variants run counts as one).

| function | size | runs | result | what decided it |
|---|---|---|---|---|
| 0x305AE0 | 0x470 | 2 | MATCH | nothing in the body: 63.8% -> MATCH when the copies of func_00300360 / func_00302500 became `static` (a1 / a2 / a3 / f2 / f12 kept across func_00300360). No template needed. |
| 0x305F50 | 0x50 | 2 | MATCH | `w = D_005E8BB0; D_0039C7B4 = w; for (i = 0; i < 3; i++) w[i].next = &w[i + 1]; w[3].next = NULL;` - the three explicit stores fold the offsets into `%lo` ("inconsistent"), the loop keeps one base. |
| 0x305FA0 | 0xD0 | 2 | MATCH | `w = &D_005E8BB0[s->fA]; switch (w->st)` (the direct member folds +4 into `%lo`); case 1 falls into case 2. |
| 0x306070 | 0xE0 | 5 | MATCH | `f32 k = 1.0f - s->f4;` before the loop and `f * k` as the argument; `u32 i;` declared before n / e; `for (i = 0, e = h->e; i < n; i++)`. |
| 0x306150 | 0x120 | 8 | parked 94.3% | see "Parked". |
| 0x306270 | 0x10 | 1 | MATCH | first draft. |
| 0x306280 | 0x70 | 1 | MATCH | first draft. |
| 0x3062F0 | 0x250 | 4 | MATCH | `T305Box *b = &h->box` for the size vector; r as a walking pointer (used after the loop for t0 / t1); `x = r->w` for the abs / mul tests but `rem -= r->w` re-reads; init order `i = 0; r = D_005EBD30; rem = 1.0f; for (; i + 1 < D_0039C7B8; i++, r++)`; list walk `for (; k != 0; k--)`. |
| 0x306540 | 0xA0 | 4 | MATCH | `T305Work *w` pointer for the area index; stores lo[0], lo[1], hi[0], hi[1] with `5000.0f + x` for hi; the last 7 bad (float load order) went away with the `static` func_00302500. |
| 0x3065E0 | 0x3B0 | 3 | MATCH | `static` copies (t kept in t1 across func_00306540 / func_00300360); box pointer; the fx record index added inside an inline (`t305_fx`, + 0x10 first, then + i * 0x48, as tu_00151020.c's FXT); `T305Eff *e` declared before `T302Fx *fx`. No template needed. |
| 0x306990 | 0x40 | 1 | MATCH | first draft. |
| 0x3069D0 | 0x350 | 4 | MATCH | box pointer shared by the size vector and `c.box`; declaration order w, e, r, o, pos (all 20 orders in one variants run); tail `if (hit) { ...; return 1; } return 1;` (two return-1 blocks). |
| 0x306D20 | 0x230 | 3 | MATCH | `T304Idx i` for the player loop (loop entered with `b test`, the two per-player addresses recomputed from i - with `int i` MWCC strength-reduced both into extra s-registers); declaration order i, e, hp, found, j; e read through the cast view `((T305Work *)D_005E8BB0)[s->fA].e`. |
| 0x306F50 | 0x300 | 10 | MATCH | `T304Idx i` (`b test`, part address from i); `QVec *op = OBJ_POS(o)` hoisted (s7); the two scale constants as locals `k1 = 1e-8f; k2 = 3.2e-9f;` assigned right before `en = ...` (k2 declared first; f20 / f21); func_0024F8B0 / func_0024F9B0 declared with a `u16 id` (no `andi` before the second call); block declarations n, op, i, en, o (120 orders in one run); e lands in a stack slot as in the original. |
| 0x307250 | 0x260 | 4 | MATCH | `if (!(s->f4 < 1.0f)) func_003062F0(s); else { ... }` (not an early return); i declared first; `for (i = 0, n = h->f4, e = h->e; i < n; i++)`. |
| 0x3074B0 | 0x1A0 | 2 | MATCH | `T305Work *tw = &D_005E8BB0[t->fA]` for the wait compare; the state switch has cases 0..3 and NO default (out-of-range values take the shared `return 0`). |
| 0x307650 | 0x1A0 | 1 | MATCH | first draft. |

## Parked: func_00306150 (0x120) - 94.3%, 8 runs

6 bad, same length. The original divides the size parameter in a1 directly
(`multu v1, a1` ... `srl s2`) and keeps the count in s2, data in s1, the output pointer in s0;
ours copies a1 to s2 first (`daddu s2, a1`) and divides s2. Tried: a separate counter n in
every declaration position, initialised at the declaration / in the for / before a while, an
up-counting index (three addressing forms), the parameter typed `T305Area *`, index stores
instead of p. The details are in the parked file's header.

## New idioms (for the guide)

- **A same-file callee keeps the caller's registers only when it is `static`** (confirmed
  directly): the C copies of func_00300360 / func_00302500 above their callers changed nothing
  while global; made `static`, 0x305AE0 went 63.8% -> MATCH, 0x306540 89.7% -> MATCH and
  0x3065E0 kept t in t1. When an original keeps a1..t1 / f-registers across a call into
  another unit, the callee is static in the same file - and so every caller of it is in that
  file too (used for the boundary below).
- **`T304Idx` (enum) counter = loop entered with `b test` and no strength reduction**: the
  addresses derived from the index are recomputed each pass (0x306D20 player records,
  0x306F50 part records). With `int` / `u32` MWCC rotates the loop and adds pointer IVs.
- **The second for-init expression lands after the counter**: `for (i = 0, e = h->e; ...)`
  puts e's init after `i = 0` / in the guard's delay slot; a separate `e = h->e;` before the
  loop goes first (0x306070); 0x307250 also needed `n = h->f4` inside the for.
- **Loop constants in f20 / f21**: locals assigned once before the loop, at the right
  statement position (0x306F50: before `en = ...`; after it the constant's lui goes to v0
  instead of v1).
- **A `u16` parameter in the prototype avoids a re-extension**: with `int id` MWCC emitted
  `andi a0, s2, 0xFFFF` before the second call although s2 was already zero-extended.
- **A switch without `default`** gives the out-of-range path `b epilogue` with `v0 = 0` in the
  delay slot and lets the case bodies fall into the shared return (0x3074B0). With
  `default: return 0;` the bodies get their own return stubs (+4 insns).
- **Box pointer `T305Box *b = &h->box`** gives `addiu a0, v0, 0x10; addiu v0, a0, 0x10` (one
  base, second address from the first); `&h->box.b` / `&h->box.a` give two addiu from v0.
- **Linked-list init as a loop**: three `w[k].next = &w[k + 1]` statements fold each offset
  into `%lo(D + k * size)`; the loop form keeps one base register (0x305F50).

## Unit boundary

The queue asked to check both ends. Both ends are inside one larger source file.

1. **Registers kept across calls into other units** (batch 97's evidence):
   - func_003065E0 keeps t1 (the slot returned by func_002BA7D0) across `jal func_00306540`,
     whose callee func_00302500 is in tu_00302200, and across `jal func_00300360`
     (tu_00300360).
   - func_00305AE0 keeps a1 / a2 / a3 / f2 / f12 across three calls of func_00300360.
   - Both match only with func_00300360 and func_00302500 `static` and defined above them
     (tested, see "New idioms"). So tu_00300360 (and everything between, tu_00300B80 /
     tu_00301FC0 / tu_00302200) is in the same file.
2. **Every caller of the static func_00300360 is in that file**: its callers are tu_00302200
   (func_003037D0), tu_00305AE0, tu_00307DD0 and tu_0030AAD0. So the file runs at least to
   tu_0030AAD0's end (0x30B0B0) and takes in tu_003077F0 and everything up to there.
   func_00302500's callers are tu_00302200 (func_003031A0) and tu_00305AE0 only.
3. **Data order**: from tu_00302200 through tu_0030AAD0 (0x302200-0x30B0B0) the units' .bss
   and .sbss lie in REVERSE text order, the signature of one file (MWCC emits a file's
   .bss / .sbss in reverse declaration order); the neighbours on both sides (tu_002F9D10,
   tu_002F3C20, saveload, tu_0030C0C0) are in forward order.
   - .sbss: tu_0030AAD0 at 0x39C770 ... tu_003077F0 ... 0x39C7AC, tu_00305AE0 0x39C7AC-0x39C7BC,
     tu_00302200 0x39C7BC-0x39C7CC.
   - .bss: tu_0030AAD0 0x5E7BD0 ... tu_003077F0 ... 0x5E8BB0, tu_00305AE0 0x5E8BB0-0x5EBF10,
     tu_00302200 0x5EBF10-0x5EC590.
4. **A rodata table mixing units**: D_003981A0 (0x3981A0-0x3981B0) = {func_00301E50,
   func_00301EA0, func_00301F00, func_00305AE0} - three tu_00300B80 functions and ours, among
   tu_00300B80's rodata (D_003981B0 = {func_00301AA0, func_00301B30, ...}).
5. func_00301FC0 (the only function of tu_00301FC0) has one caller, our func_00307250 - a
   static helper of the same file.

**Consequence for the promotion** (Fable's decision): func_00300360 can only be `static` when
all four calling units are in the same object, so tu_00305AE0 can be promoted only by merging
0x300360-0x30B0B0 (tu_00300360 ... tu_0030AAD0, the asm parts as INCLUDE_ASM) into one C unit,
or in one go with the units in between. A merge of only tu_00302200 + tu_00305AE0 is not
enough (func_00300360 would stay global, our 0x305AE0 / 0x3065E0 / 0x306540 would not match).

## Promotion list (for the real-build batch)

- **Unit rows**: the merged unit replaces the units.csv / file_map rows tu_00300360,
  tu_00300B80, tu_00301FC0, tu_00302200, tu_00305AE0, tu_003077F0 ... tu_0030AAD0
  (0x300360-0x30B0B0); its start may be earlier (0x300360 is the lowest proven address).
- **Data of this unit** (in the merged file; declare in reverse address order per section):
  - .bss 0x5E8BB0-0x5EBF10: D_005E8BB0 (T305Work[4], 0x3180), D_005EBD30 (T305Area[4],
    0x180), D_005EBEB0 (T305Path, 0x60; D_005EBEBC = .n). Today this range sits inside
    tu_002F9D10's file_map row 0x5E7100-0x5EBF10 - that row is wrong from 0x5E7BD0 on (the
    merged file owns 0x5E7BD0-0x5EC590).
  - .sbss 0x39C7AC-0x39C7BC: D_0039C7AC (T305Node *), D_0039C7B0 (u32), D_0039C7B4
    (T305Work *), D_0039C7B8 (u32). D_0039C7BC belongs to tu_00302200 (func_003050A0).
  - .rodata 0x3981A0-0x3981B0: D_003981A0 (4 function pointers, see above); extern in the
    staging file. No .rodata constants (`rodata_range.py --staging`: none).
- **Linkage**:
  - static: 0x306070, 0x3062F0, 0x306540, 0x3065E0, 0x306990, 0x3069D0, 0x306D20, 0x306F50,
    0x307250; 0x305AE0 too once D_003981A0 is defined in the same file (the table is its only
    user; global in staging because the table is extern).
  - global: 0x305F50 (ObjAction func_002BB640), 0x305FA0 (.data draw table D_0036DFA0 at
    0x36DFDC, used by tu_00196E60 / tu_00204B00 / tu_00309960), 0x306150 / 0x306270 /
    0x306280 / 0x3074B0 / 0x307650 (ObjAction type table row 15 at 0x38E090).
  - func_00300360 and func_00302500: `static` in the merged file (src/tu_00302200.c has
    0x302500 global today; tu_00300360.c has 0x300360 as INCLUDE_ASM).
- **A bonus**: the C copy of func_00300360 (`return lo + (hi - lo) * (f32)t305_rand() /
  65535.0f;`) matches 0x300360 (checked in a scratch file with the copy tagged); the copy of
  func_00302500 matches 0x302500 as well.
- **Copies to drop** at the merge: T304Idx / T304Cam / ActSlot / T302Hdr / T302Fx (in
  src/tu_00302200.c), T305ORec = src's T302ORec (same layout; our code takes `&h->box` as a
  `T305Box *` - add the box member or cast `&h->a`), T305XZ = T302XZ, the func_00300360 /
  func_00302500 copies, t305_rand / t305_max / t305_stage / t305_abs = the t302_* helpers,
  t305_fx = the FXT-style inline.
- **Type / prototype conflicts**:
  - func_001B4BD0: `int (Eff *, T305Hit *, QVec *, QVec *)` here (0x306D20 tests v0); Bullet.c
    declares it void.
  - func_001FCE50: `int (int)` here (0x307650 sets a0 = 0); StgTexture.c has `(void)`.
  - func_0024F8B0 / func_0024F9B0 (asm, tu_0024EDC0): `(u16 id, QVec *pos)` (both pass id on
    to func_002081B0); 0x306F50 needs the u16.
  - Eff overlay T305Eff (f20 QVec, f78, f80, f84, bit-fields at 0x8C) over MotionManager.h's Eff.
  - T305Chara (hit records at 0x290, 0x70 each, flag bit 1 of the byte at 0x4C, segment
    pointer at 0x50) over Chara D_00484350 (0x630 bytes).
- **Same-file callees still asm** (func_003013E0 / 0x301510 / 0x301530 in tu_00300B80,
  func_00301FC0): our functions match with them as clobber-all calls. When they become
  `static` C above our code, re-check 0x3069D0 and 0x307250 (MWCC may then keep registers
  across them).

## What remains in the unit

- func_00306150 (parked, 94.3%).

## Scratch tools (git-ignored, scratch_s106/)

- `scratch_s106/bssmap.py LO HI`: lists the map symbols in an address range with their size
  and the units / functions that reference them (uses `tools/progress.map_symbols` and
  `tools/rodata_range.refs_by_function`). One call shows a unit's data range and which units
  use each object - quicker than `refs.py` per symbol (which timed out on 10 symbols). Run as
  `tools/dk.sh python3 scratch_s106/bssmap.py 0x5E7100 0x5EC590`. Worth a place in tools/.
- `scratch_s106/apply.py SRC VARIANTS NAME`: puts one version of a variants file in place of
  its `//@`-tagged definition in SRC (the definition ends at the first line that is `}`).

## For the next review

- NEEDS FABLE: the boundary decision above (merge 0x300360-0x30B0B0 into one unit, or another
  plan). tu_003077F0 (next in the queue's lane, presumably) is inside the same file.
- The guide could take the "static callee" confirmation and the T304Idx `b test` rule.
- Cost: about 160 tool calls; about 60 compile runs for 17 functions. Declaration-order
  permutations in one variants run (`-j 8`, 20 or 120 versions) settled 0x3069D0 / 0x306F50
  in one run each.
