# Batch 5 — ObjAction.c, MovieTelop.c (harness only)

Files: `staging/ObjAction.c`, `staging/MovieTelop.c`. SceneChapterTitle.c not started (budget).
All results are `tools/mwcc_try.py --data` with the project defaults (`config/compiler.txt`).

## 1. Result

| unit | MATCH | parked | VU0 skipped | not attempted | matched bytes |
| --- | --- | --- | --- | --- | --- |
| ObjAction.c (46 fn, 0x2670) | 37 | 6 | 2 | 1 (0x2BBB60) | 5520 / 9840 |
| MovieTelop.c (16 fn, 0x16E0) | 12 | 1 | 0 | 3 (0x1F11E0, 0x1F1960, 0x1F1D30) | 2016 / 5856 |

Harness summary lines (verified at the end of the batch):

```
staging/ObjAction.c   ... 37/43 match   data OK D_0038E360 (u8[4]), D_0038E368 (u8[4]), "ObjAction.c" @0x38E370
staging/MovieTelop.c  ... 12/13 match   data OK "MovieTelop.c" @0x37B340
```
(the 6 / 1 missing tags are the parked functions under `#if 0`; no MATCH*).

### Per function — ObjAction.c (runs = harness runs incl. multi-variant runs)

| addr | size | status | runs | data owned |
| --- | --- | --- | --- | --- |
| 0x2B9890 | 0x2B0 | parked 96.0% (7 bad) | 6 | |
| 0x2B9B40 | 0x2A0 | parked 89.7% (20 bad) | 4 | |
| 0x2B9DE0 | 0x40 | MATCH | 1 | |
| 0x2B9E20 | 0x50 | MATCH | 1 | |
| 0x2B9E70 | 0x150 | MATCH | 2 | |
| 0x2B9FC0 | 0x70 | MATCH | 2 | |
| 0x2BA030 | 0x50 | MATCH | 1 | .rodata 0x38E360 u8[4] {0,1,2,3} (local static const) |
| 0x2BA080 | 0xF0 | MATCH | 4 | .rodata 0x38E368 u8[4] {0,1,2,3} (local static const) |
| 0x2BA170 | 0xA0 | skipped VU0 | 0 | |
| 0x2BA210 | 0x1F0 | skipped VU0 | 0 | |
| 0x2BA400 | 0x240 | parked 65.2% (56 bad) | 5 | (.rodata 0x38DDB0 u8[16] {0x11,0..} in the parked C) |
| 0x2BA640 | 0x10 | MATCH | 1 | |
| 0x2BA650 | 0x180 | parked 85.4% (18 bad) | 5 | |
| 0x2BA7D0 / 7F0 / 840 / 880 / 8C0 | 0x20-0x50 | MATCH ×5 | 1 each | |
| 0x2BA910 / 9E0 | 0xD0 / 0xC0 | MATCH ×2 | 2 each | |
| 0x2BAAA0 / AB70 | 0xD0 / 0x80 | MATCH ×2 | 1 each | |
| 0x2BABF0 | 0x60 | MATCH | 2 | |
| 0x2BAC50 | 0xA0 | MATCH | 1 | |
| 0x2BACF0 / AE20 / AFE0 | 0x130 / 0x150 / 0x130 | MATCH ×3 | 2 each | |
| 0x2BAF70 | 0x70 | MATCH | 3 | |
| 0x2BB110 / B1C0 | 0xB0 / 0xE0 | MATCH ×2 | 1 each | |
| 0x2BB2A0 | 0x60 | MATCH | 5 | |
| 0x2BB300 / B320 | 0x20 | MATCH ×2 | 1 each | |
| 0x2BB340 | 0xF0 | parked 84.7% (9 bad) | 8 | |
| 0x2BB430 | 0x60 | MATCH | 2 | |
| 0x2BB490 | 0x10 | MATCH | 1 | |
| 0x2BB4A0 | 0x170 | parked 91.2% (10 bad) | 8 | |
| 0x2BB610 | 0x30 | MATCH | 1 | |
| 0x2BB640 | 0x170 | MATCH | 2 | |
| 0x2BB7B0 | 0x40 | MATCH | 1 | |
| 0x2BB7F0 | 0xC0 | MATCH | 3 | .rodata 0x38E370 "ObjAction.c" |
| 0x2BB8B0 / B8D0 / B9E0 | 0x20 / 0x110 / 0x180 | MATCH ×3 | 1 each | |
| 0x2BBB60 | 0x2E0 | not attempted | 0 | |
| 0x2BBE40 | 0xC0 | MATCH | 1 | |

Data not emitted by the C: 0x38E37C `""` (same splat label as "ObjAction.c", no reference found
in this unit) and the ActType table 0x38DDC0 (30 × 0x30, function pointers into 0x3022A0..; kept
extern). For the real build the unit rodata range would be 0x38E360-0x38E37C plus an
INCLUDE_RODATA/extern decision for the "" and the table.

### Per function — MovieTelop.c

| addr | size | status | runs | data owned |
| --- | --- | --- | --- | --- |
| 0x1F0AA0 | 0xE0 | MATCH | 2 | |
| 0x1F0B80 / 0B90 | 0x10 | MATCH ×2 (written `static`) | 1 | |
| 0x1F0BA0 / 0C80 / 0D00 | 0xE0 / 0x80 / 0x90 | MATCH ×3 | 1 | |
| 0x1F0D90 | 0x80 | MATCH | 3 | .rodata 0x37B340 "MovieTelop.c" (also used by 0x1F1870, one copy) |
| 0x1F0E10 | 0x20 | MATCH | 1 | |
| 0x1F0E30 | 0x3B0 | parked 90.6% (25 bad) | 4 | |
| 0x1F11E0 | 0x360 | not attempted | 0 | |
| 0x1F1540 | 0x190 | MATCH | 5 | |
| 0x1F16D0 | 0x1A0 | MATCH | 2 | |
| 0x1F1870 | 0xF0 | MATCH | 2 | |
| 0x1F1960 / 1D30 | 0x3D0 / 0x420 | not attempted | 0 | |
| 0x1F2150 | 0x30 | MATCH | 1 | |

### Parked (best attempt under `#if 0` in the file, residual in the comment above it)

- **0x2BB4A0, 0x2BA650, 0x2BA400 — the "unfolded loop" pattern (unsolved, ~18 runs).** A loop
  `for (j = 0|1; j < D_0039C740; j++)` where the original keeps the start value in an
  s-register for the guard (`addiu s3,zero,1; sltu at,s3,v1`) and recomputes `j*3` / `j*4` every
  iteration. MWCC here folds the guard (`sltiu at,v0,2` / `beqz n`) and strength-reduces. The
  *same* loop shape in 0x2BBE40 / 0x2BB9E0 is folded + strength-reduced in the original too, and
  matched. 0x2BA400's `for (k = 0; k < 48; k++)` after two `k = 0` paths also keeps its guard in
  the original. Tried without effect: int/u32 IV, separate IV, while, goto-rotated do/while,
  continue, copies of the IV, inline accessors (int/u32 parameter), the loop inside an inline
  helper, `register`, -O2/-O3. `#pragma opt_propagation off` + `#pragma opt_strength_reduction
  off` around 0x2BA400 reproduces its loop shapes (56 -> 25 bad) but makes 0x2BB4A0 and
  0x2BA650 worse, so it is not the explanation [V experiments, I conclusion].
- **0x2BB340, 0x2B9890 — switch-join delay slot (unsolved, ~14 runs).** After the 0↔1, 2↔3
  remap switch the original has the join `b L; andi a1,a1,0xFF` (andi in the delay slot) and
  `b join; nop` for the default case; MWCC here puts the andi before the `b`, fills the `b`'s
  delay slot from the target and copies the andi into the default branch.
- **0x2B9B40** — register/stack allocation only (p1[0] in a3 instead of v1, spilled a0 at
  sp+0xBC instead of sp+0xB0).
- **0x1F0E30** — prologue order, `cnt[0] = cnt[1] = 0` with one shared lui (original two), parse
  loop reusing the loop-test load. Only 4 runs; worth another try with the new idioms below.

## 2. New idioms (relative to pilot1 / batch2 / batch3 / batch4)

1. **`1U << k` changes evaluation order.** Bit test (0x2BB2A0, and the same inline in 4 callers):
   ```c
   b = bits[n / 8];
   return ((1 << (n % 8)) & b) != 0;   /* reschedules everything (19 bad) */
   return ((1U << (n % 8)) & b) != 0;  /* MATCH: and v0,mask,byte with the byte loaded first */
   ```
2. **Value range of a `u8` local survives into inlines**: `u8 n = f(); helper(n)` with
   `n / 8` in the helper gives `srl`; the original has *both* forms of the same helper.
   `int n = f()` (f returns u8, caller still emits `andi 0xFF`) or passing `f()` directly as the
   argument keeps the signed `bgez/addiu 7/sra` division (0x2BA910 vs 0x2BA9E0) [V].
3. **`x == 0 || x == 1` is merged into `sltiu 2`**; the original's `beq 1; beqz` chain came from
   `switch (x) { case 0: case 1: ... }` (no break needed, 0x2BA080) [V].
4. **u8 argument masking is decided by the callee prototype**: passing a u8 variable to an `int`
   parameter emits `andi 0xFF` at the call, to a `u8` parameter nothing (0x2BAF70 -> 0x2BA080,
   0x2BA080 -> func_00190350). An `int` parameter used as u8 is masked at *every* use
   (`andi s0,s0,0xFF` before an inline u8 parameter) — 0x2B9890 / 0x2BB340 take `int a1`.
5. **`a = c ? a : !a;`** gives `beqz; b over; ... sltu; xori` (0x2BA9E0); the `if (!c) a = !a`
   forms drop the `b over`.
6. **Single `return 0` at the end via nested ifs** instead of early returns when the original
   shares one `v0 = 0` block (0x2BACF0, 0x2BAE20, 0x2BAFE0); and
   `if (ok) { return r; } else { r = 0; return r; }` for a duplicated `daddu v0,s1` tail
   (0x2BAFE0; `if (!ok) r = 0; return r;` gives `bnez`).
7. **Permute declarations / statements wholesale.** 0x2B9E70 needed the full reverse of
   first-assignment order (`ObjNode *n; int x, y1, y, x1, x0;` for code computing x0, x1, y, y1);
   0x2BB7F0 needed `u32 i` first (24 permutations × 2 loop forms in one run, 1 match);
   0x1F0D90 needed store order DD0, DD4, DD8, DDC (24 permutations, 1 match). One run each.
8. **Compute from the global just stored, not the constant**: `B74 = 8; B78 = B74 + p[1];`
   reuses the register holding 8 (`addu v0,t1,t0`); `B78 = 8 + p[1]` gives `addiu` (0x1F1870).
9. **Two `x |= (u8)(1 << (i % 8));` statements** instead of a `u8 m` temporary fixed the register
   choice of the bit-set pair (0x2BB640).
10. **Byte scan: write `!= 0` and use an index**: `for (; buf[k] != 0; k++) if (buf[k] == '\n')`
    with `int k` not reset between lines; `while (*p)` / pointer forms add an `andi 0xFF` on the
    reused u8 load (0x1F1540).
11. **Chained stores of separate lui-addressed bytes store the *left* lvalue first** here:
    `D_0047C0C9[0] = D_0047C0C8[0] = a3;` stores C9 then C8 (0x1F0AA0); batch4's struct-member
    chain stored the rightmost first. The harness flags a swap as MATCH* (symbol inconsistency),
    not as a diff — check `--syms` when MATCH* shows up.
12. **Separate local for a value used as a late call argument**: `f = o->f69 & 1; ...;
    func(o, act_on(a1), !f);` — the original loads the third argument before the second
    argument's inline switch (0x2B9890, 13 -> 7 bad).
13. Re-confirmed: pilot 12 (cast on the base keeps the member offset in the load:
    `ACT_TYPE(t) = ((ActType *)D_0038DDC0)[t]` vs plain `D_0038DDC0[t].f1C` folded into
    `%lo(D_0038DDDC)` — both forms occur in the same file), batch4 1 (bound spelling: SJIS
    ranges `c >= 0x80 && c <= 0x9F` 35 -> 25 bad), batch2 3 (`static` callee not reloading a0:
    MovieTelop's identity helpers 0x1F0B80/0x1F0B90 written `static` [I: not tried non-static]).

## 3. Types and prototypes other units will need

ObjAction (offsets [V] from code, meanings [I]):
- `Obj` 0x70, array at `*(Obj **)0x700001D0` (scratchpad): `+0x54 u16 id`, `+0x5B u8`,
  `+0x69 u8 flags` (1, 2, 4, 8, 0x40; masks 0x46 / 0xB0 / 0xB9), `+0x6A u8 slot` (0xFF none).
  `func_002081B0(u16 id, int k)` returns u8 (k = 10: action entry of the object);
  `func_002081F0(u16 id)` returns a matrix pointer. `func_00196F70()` = object count (u32).
- `ObjNode {u32 id; ObjNode *next;}` from `func_00194990(int zone, int x, int y)` (grid cells);
  scratchpad bit array 0x700001E0 (0x50 bytes) marks visited objects.
- `ActType` 0x30, `.rodata` table D_0038DDC0[30]: `f00(data, size)` init (LINKDATA BNS 0x37
  pack, entry i), `f04(i)`, `f08(i, &e->f2, a1)` pre-check, `f0C(i, &e->f2, a1)` post,
  `f10` flags (1: two-sided (sets/clears obj flag 8), 2: object mask test, 8: paused while
  `D_004E2F70 & 0x100000`, 0x10: fixed 1/60 s step, 0x20: auto-start), `f14(&e->f2, cb, ctx)`
  iterator over objects, `f18(slot)` update -> done, `f1C(obj, a1)`, `f20(i, &e->f2)` -> u8 state,
  `f24(i, &e->f2, u8 state)`, `f28(i, &e->f2, a1)`, `f2C(slot)` paused update.
- `ActEnt` 3 bytes at `D_0039C71C` (count `D_0039C740`, set by func_002BB8B0(p): `p[0]` count,
  entries from `p + 4`): `type`, `f1` (flip flag: mode 2 of D_004E2DC0 -> `!= 0`, else `== 1`),
  `f2` (callback data starts here).
- `ActSlot` 0xC × 50 at D_005C4820: `Obj *obj`, `float f4` timer (+= D_0039C730), `u8 f8` type
  (0x1E = free), `u8 f9`.
- `.sbss`: D_0039C720 u8[4], D_0039C724 u8 * (per-entry state, D_005C1F20 or
  func_003525B0(6)), D_0039C728 u8 * (per-object flag snapshot, D_005C2020), D_0039C72C float
  fps, D_0039C730 float dt (from 0x70000874/0x70000878 or 60 / 1/60), D_0039C734 /
  D_0039C738 u8 * bit arrays (func_0030AAC0 / func_0030AAB0), D_0039C73C ActSlot ** per entry.
- `StageInfo *D_0039C4E8`: `+0x10A u8 count`, `+0x10C` 12-byte entries (`+0xB u8`, 0xFF unused).
  `D_0058DBA0`: bit arrays at +0x278 and +0x508.
- Library: `func_00118920(p, n)` clear, `func_00118950(p, c, n)` memset, `func_00118E30(dst,
  src, n)` memcpy, `func_00309B10(int) -> int` entry index or 0, `func_001FCFA0(Obj *, int)`.
- `include/types.h` gained `Info64 *D_004C7844[]` during the batch: ObjAction's 0x2BA400 reads
  `u8` at +8 + a1 (a1 < 3) of that record.

MovieTelop:
- `TelopLayout` at 0x582B90 (.bss): `TelopEnt e[2][22]` (12 bytes: `u8 *text`, `u8 *ruby`,
  `int f8`), `+0x210/0x214` header words (named D_00582DA0/DA4 by splat), `+0x218 x0`,
  `+0x21C y0`, `+0x220 int x[2]`, `+0x228 int y[2]`, `+0x230 u8 cnt[2]` (D_00582DC0/DC1).
  The words 0x582DD0..0x582DDC (count, frame, read offsets) and 0x582B70..0x582B80 are reached
  by name (separate luis), declared as separate incomplete arrays.
- Text API (other unit): `func_001475B0(src, dst, 0x1B8, 0, 0)` convert, `func_001471D0(buf,
  &w, &h)` extent, `func_00146630(buf, x, y, 2, int *out)` draw; text state D_0047C0C0 / C4
  float scale (16 default, 20 while measuring), D_0047C0C8..CB u8 RGBA (0x80 default).
- `D_004E18F0` gains a 2-bit field at bits 3-4 (subtitle option; StateDemo.c's Flags4E18F0
  should grow `b2:1, f3:2`).

## 4. Name suggestions (not applied)

| address | suggestion | confidence |
| --- | --- | --- |
| 0x2BB7F0 / 0x2BB7B0 / 0x2BB610 | `ObjAction_LoadTypes` (BNS 0x37) / `ObjAction_Init` / `ObjAction_Exit` | medium |
| 0x2BB8B0 | `ObjAction_SetEntries(p)` | high |
| 0x2BB640 | `ObjAction_Reset` | medium |
| 0x2BA650 | `ObjAction_UpdateSlots` | medium |
| 0x2BAB70 / 0x2BAAA0 | `ActSlot_AllocForObj(type, obj, b)` / `ActSlot_AllocForEntry(i, b)` | high |
| 0x2BA840 / 0x2BA880 / 0x2BA7D0 / 0x2BA7F0 | `ActSlot_Get/ReleaseForObj`, `ActSlot_Get/ReleaseForEntry` | high |
| 0x2BB2A0 | `ObjAction_IsEnabled(n)` | medium |
| 0x2BBE40 | `ObjAction_SaveStates(buf)` (0x100 bytes, returns buf + 0x100) | medium |
| 0x2B9E70 / 0x2B9B40 | `ObjAction_ScanCells` / `ObjAction_ForObjectsBetween(zone, p1, p2, cb, ctx)` | medium |
| 0x1F0BA0 / 0x1F0C80 / 0x1F0D00 | `MovieTelop_Start(movie)` / `_End` / `_Update` | medium |
| 0x1F0D90 / 0x1F0E10 / 0x1F0E30 | `Telop1_Load(n)` / `Telop1_Free` / `Telop1_NextLine` | medium |
| 0x1F1870 / 0x1F2150 | `Telop2_Load(n)` / `Telop2_Free` | medium |
| 0x1F1540 / 0x1F16D0 | `Telop_Layout` / `Telop_LayoutCentred(L)` | medium |
| 0x1F0AA0 | `Telop_DrawText(t, x, y, alpha, out)` | low |

## 5. What slowed me down

1. **The unfolded-loop pattern** (0x2BB4A0, 0x2BA650, 0x2BA400): ~18 runs, no solution — this is
   the main open question of the batch; a focused compiler experiment (what makes MWCC keep a
   loop guard with a constant start) would unlock three functions here and probably more.
2. **Switch-join delay-slot residual** (0x2BB340, 0x2B9890): ~14 runs, unsolved.
3. **My variant generator** (`scratch_batch5/gen.py`, `[[[a@@b]]]` alternatives) first used
   `||` and `{{ }}` as separators, which collide with C (`||`, `}}` after a block, `]]]` after
   `[j]`): ~4 wasted runs. The harness's `--variants` mode itself worked well; a built-in
   alternative syntax with a C-safe delimiter would help everyone.
4. `tools/mwcc_try.py` had a syntax error for a few minutes at the start (the other agent was
   adding `--variants`); `include/types.h` gained `D_004C7844` mid-batch and broke the file
   until I removed my local extern.
5. `'\n'` inside Python heredoc edits turned into a raw newline twice; use `0x0A` or edit with
   the Edit tool.

Throughput: 49 functions / 7,536 bytes matched in ~95 harness runs (most of them multi-variant).
