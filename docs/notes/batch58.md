# Batch 58 - real build: tools/store_decode.py, SceneTitle 46 -> 58

Result: **+12 functions** (1,176 -> 1,188), progress 13.904% -> **14.569%** (308,000 -> 322,720
bytes), 54 C units, sha1 OK. All in SceneTitle (58 of 71 now C). Nothing parked at the end
(0x2A6680 was parked for a while, then matched once its callees were C). No header changed.
`config/units.csv`: SceneTitle rodata range 0x38D7B0-0x38D7C0 -> **0x38D680-0x38D7C0**.

The session was cut off once by a usage limit (during the 0x29FB00 attempts); the state was
re-checked on resume (configure + ninja OK, `--data` 55/55) and the work continued.

## 1. Tool: tools/store_decode.py

Replaces batch 56's git-ignored `build/b56/decode.py`, `decode2.py`, `compl.py`, `cmp.sh`. One
file, usage in its docstring, for any function of any unit:

```sh
tools/dk.sh python3 tools/store_decode.py 0x2A3A10                       # original: stores in order,
                                                                       # records by LAST / first store
tools/dk.sh python3 tools/store_decode.py 0x2A3A10 --src src/SceneTitle.c   # ours side by side (| = differs)
tools/dk.sh python3 tools/store_decode.py 0x2A3A10 --src src/SceneTitle.c --variants v.c [--side NAME]
```

- It decodes the words itself (the original from the disc ELF; ours from the compiled object with
  its relocations applied - symbol addresses from the `D_` name, the linked
  `build/SLUS_214.62.elf`, or the address the original implies), following lui / addiu / ori
  constants, `$gp`, register copies, stack spills (a spilled address comes back on reload: 0x2A3A10
  spills 40 of them) and loads; a call clears the caller-saved registers. `$sp` stores are left
  out (`--stack` shows them), `--no-calls` drops the call lines.
- Names: nearest symbol of the last link (`D_0038D528[2]` for a load in elements of its width);
  work blocks with `--base W=0x5C1860,0x190` and `--rec W.lerp=0x5C1868,0x14,18,lerp` (field preset
  `lerp` = StLerp, or `0:x/4:y`). SceneTitle's StObj / StWork / StFlags names are applied by
  themselves for its functions.
- `--variants`: one line per variant, `status bad score | stores 228/228 set ok  same-place N
  in-order M` (same stores in any order; equal at the same index; longest common subsequence). It
  catches what the harness cannot: a `MATCH*` with `same-place 204` = two records swapped.
- Checked: its decode of 0x2A44A0 equals batch 56's `fam_dec.txt`; on the final source every
  decoded function is `same-place = all`.
- Guide: §1 (one line) and §6 "SceneTitle (batch 56)" (how to use).

## 2. Per-function table

Runs = harness invocations (whole-file runs not counted; `store_decode.py --variants` counts as a
run). Sizes in bytes.

| address | size | runs | what made it match |
| --- | --- | --- | --- |
| 0x2A6090 | 0x460 | 1 | 11 x `ST_GO0(k)` (`n <= -1` put at D_0038D478 alpha 0, else `len = n; a1 = 0`), `n = D.f5` first then `n = w->f5` per record; `static` |
| 0x2A3A10 | 0xA90 | 1 | 19 commands (`st_lerp_put` for the title object with the four D_0038D480 elements, `ST_PUT` for W.lerp) in natural order with 5 and 6 last; `static`. Last-store and first-store orders: `MATCH*` (two records swapped) |
| 0x2A0C60 | 0x550 | 2 | two sprites of image 0x32 + two ALPHA packets; `ST_SY(h) + ST_SY(r[1])` in the first sprite (the other order swaps an addu); `func_002A7740` now returns `u64` (still MATCH) |
| 0x2A07B0 | 0x290 | 2 | `if (n >= i)` (`i <= n` gives `slt at`); `st_fmax` (max.s asm), `ST_V3(i)` table select |
| 0x2A0A40 | 0x220 | 1 | `x0 * (1.0f - t) + t * ST_V3(i)->x` |
| 0x2A7790 / 0x2A7F90 | 0x800 x 2 | 1 | `ST_FRAME(name, id)`, PartsSugo6's PS_FRAME shape (3 x 3 sprites, corners 0x10 x 8, `u8 alpha`), image 0x4B / 0x4C |
| 0x2A6F90 | 0x2E0 | 1 | animated title texture step (`(f24[3] + 1) % t->f0C`, u32 divu) + one sprite, XYZ stored first |
| 0x29E3C0 | 0x2C0 | 1 | `ST_DRAW(l, i)` x 12; lerp 7..10 through the global, the rest through `w`; `phase >= 3` |
| 0x29FB00 | 0x670 | 7 | save summary panel; `st_time` inline with `if (p != NULL)` tests (a bare `if (p)` is folded - runs 2-5 tried an array, `opt_propagation off`, a macro, non-static inline); font globals stored in natural order (`[2],[0],[1],[3]` gave `MATCH*`); `u8 buf[0x100]` (sprintf takes `u8 *`) |
| 0x29DB30 | 0x200 | 2 | 24-entry loop over the GameState bytes 0x254B + 4i (`u8 *p` IV, offset kept in the load), the item switch (case constants hoisted into 20 registers by MWCC); `int i; int k; u8 *p;` (k before p swapped s3/s4); `static`, and func_0029DAD0 `static` |
| 0x2A6680 | 0x280 | 3 + 1 check | the phase switch; parked at 3 bad (case 0's v1) until 0x29DB30 / 0x2A3A10 were static C, then MATCH with no change |

Bytes: 14,720 in 23 runs (+ the resume / gate runs) = 640 bytes per run.

### 0x2A6680: why it needed three other functions

Case 0 (`if (D_005F4200[0]) { f7 = 6; func_0029DD30(); } else { f7 = 0; func_0029DB30(); }
func_002A3A10(); return;`) loads D_005F4200 into v1. In a void function v0 counts as live at the
exit, so a temp avoids v0 only when no call on some path from it to the exit writes v0 as far as
MWCC knows: func_0029DB30 and func_002A3A10 (and func_0029DAD0 under 0x29DB30) must be static C
above it. Verified before decompiling them: with the two calls replaced by the static leaves
func_002A44A0 / func_002A46E0 the function was `MATCH*`. The other temps (`f5 = 0xF` before each
set-up call) needed the 14 set-ups and 0x2A6090 static as well (`--data` stayed 47/47 with them
static while 0x2A6680 was still asm: unreferenced static functions are still emitted, and the asm
caller's `jal` links to the local symbols).

### The rodata range

0x29DB30's jump table (0x38D680) was blocked by the two strings of the asm 0x29FB00 ("%3d" at
0x38D6E0, "%02d'%02d\"%02d" at 0x38D6E8). A scratch compile showed MWCC's order: per function in
source order, its literals in order of first use, then its jump table - the original layout. With
0x29FB00 in C the range 0x38D680-0x38D7C0 built OK at once while 0x29DB30 and 0x2A6680 were still
asm (their jump tables migrate into the INCLUDE_ASM files), and again with both in C.

## 3. Types and declarations added (src/SceneTitle.c only)

- `StV3` + `extern const StV3 D_0038D3D0[], D_0038D430[]` (the menu entry positions, 8 x 12
  bytes; also read by the VU0 functions), macro `ST_V3(i)`, inline `st_fmax`.
- `StSave` (12 bytes, filled by func_001A5640: time in frames, s16 f4, mode, f7 (item), f8, fA,
  fB), inline `st_time`.
- `StAnimHdr` / `StAnim` (the title's animated texture; same layout as im_manager.c `ImAnim` and
  PartsSugo6.c `PsAnim` - three local copies now).
- Rect tables `D_0038D4A0`, `4C0`, `4D0`, `4E0`, `500`, `520`, `548`, `5B8`, `5D0` (`[4]`).
- Externs as the other units declare them: `D_0047C0A4[]` (int, font state), `D_0047C0C0[]`
  (f32), `char *D_00382890[]`, `char *D_00398228[]` (rodata pointers: incomplete arrays, a sized
  4-byte extern would be gp-relative).
- Local prototypes of asm callees (each also declared locally in PartsSugo6.c / im_manager.c /
  MovieTelop.c; candidates for a shared header later): func_001A9110, func_00146630,
  func_00146F10, func_0019D0B0 (`char *` here, `void` in PartsSugo6.c - it is used as a sprintf
  argument here), func_0019D410 / func_0019D4B0 (`char *`), func_0030B380 / func_0030B220
  (`..., int, int, f32`), func_0019D220 / func_0019D1E0 (`u16`, [I]: the caller masks),
  func_0019CEC0, func_001AF1F0, func_00143F80, func_00107080, func_00105AE0, func_002A7270
  (VU0, `(int y, int a, int b)` [I]).
- Prototype changes inside the unit: `void func_0029FB00(int x, int y, u8 alpha)` (the body masks
  the alpha lazily), `u64 func_002A7740(int i, int a)` (returns the texture handle; still MATCH).
- Macros: `ST_GO0`, `ST_SY` / `ST_X` / `ST_Y` (PartsSugo6's PS_SY / PF_X / PF_Y), `ST_SPRITE`,
  `ST_FRAME`, `ST_DRAW`.
- `static` now: func_0029DAD0, func_0029DB30, func_002A3A10, the set-ups func_002A44A0 ..
  func_002A64F0, func_002A6090 (all called only by SceneTitle functions; refs.py).

`--data` on SceneTitle: 58/58 MATCH, no `MATCH*`, 6 data items OK (the 3 jump tables, 2 literals,
"SceneTitle.c"), exit 0. No header changed, so no other unit was re-checked.

## 4. New idioms (guide §6 "SceneTitle (batch 58)")

- `MATCH*` in a store blast = two stores swapped; use store_decode; put the natural order in
  every variants run (0x2A3A10).
- v1 temp in a void function = every same-unit callee on its paths to the exit static and not
  writing v0, transitively; test with static leaves first (0x2A6680).
- A byte re-read right after its store: `switch (*(volatile u8 *)&D.phase)`.
- `w->f7 < 3U` for `sltiu` on a u8.
- `if (p != NULL)` keeps an inline's test of `&local` (a bare `if (p)` is folded).
- rodata order: literals of a function in first-use order, then its jump table.
- (bound spelling, existing rule) `n >= i` for `slt v1`, `i <= n` gives `slt at` (0x2A07B0).

## 5. What remains in SceneTitle (13 functions, 19,712 bytes) / next group

- Parked (batch 54): the LZ family 0x2A8F10 / 9000 / 90F0 / 91E0 (0xF0 each, colouring) and
  0x2A9360 (0x40, blocked by them).
- **0x2A0180** (0x630, FPU, 0 calls; not in this batch's list): reads D_0038D3D0 / D_0038D430 like
  0x2A07B0 / 0x2A0A40 - the `ST_V3` macro and `st_fmax` should carry over. Good next target.
- VU0 (7): 0x29DE40 (0x580), 0x29E680 (0x630), 0x29ECB0 (0x7C0), 0x29F470 (0x690), 0x2A11B0
  (0x7C0), 0x2A1970 (0x1E30), 0x2A7270 (0x2E0). 0x29E680 / 0x29F470 are a 0.82 family.
- Suggested next group: 0x2A0180, then the VU0 functions starting with 0x2A7270 (smallest), and a
  last look at the LZ family.

## 6. Lessons for the next batch

- The store-order tool paid off twice outside store blasts: it found the two `MATCH*` causes
  (0x2A3A10 records, 0x29FB00 font globals) in one run each.
- A function blocked by a callee's static-ness can be proven blocked (and the fix confirmed) with
  one variant that calls already-C static leaves instead - cheaper than decompiling first.
- A "blocked" rodata range is worth one scratch compile of the emission order: here it showed
  the blocker (0x29FB00) was all that was needed, and three functions followed.
- Big draw functions with GS packets go fast when a sibling unit (PartsSugo6) already has the
  macros: copy the macro shape first.
