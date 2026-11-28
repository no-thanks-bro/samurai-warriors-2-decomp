# Batch 52 - build dependencies (Job A) and cmnparts.c continued (Job B)

## Job A - header changes and the build

### What was wrong (found by test, not assumed)

The C build lines already listed every `include/*.h` as an implicit input (`c_deps()` in
`configure.py`), so `touch include/types.h` did rebuild all C units before this batch too. The gap
was narrower: that list is written when `configure.py` runs, and `build.ninja` is only regenerated
when `configure.py` or a config input changes. **A header created after the last configure run is
no dependency of anything.** `include/cmnparts.h` was created in batch 50 (units.csv last changed in
batch 48), which fits the batch-50 observation (a broken header, the OK line anyway).

Reproduced before the fix: a new `include/zz_probe.h`, included from `cmnparts.h`; one build (all 52
units recompiled because `cmnparts.h` itself changed); then `#error` appended to `zz_probe.h`:

```
copy compiler to /tmp
CHECK build/SLUS_214.62
OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches disc/SLUS_214.62 (2739504 bytes)
real	0m2.366s
```

### The change (configure.py, the `cc` rule only)

```python
n.rule("cc", f"SW2_CC_ID={MWCC_ID} python3 tools/cc.py $in $out --mwcc $mwcc --data=$datasects -- $cflags"
       " && echo \"$out: $$(ls include/*.h include/*.inc src/*.h 2>/dev/null | tr '\\n' ' ')\" > $out.d",
       "CC $in", depfile="$out.d", deps="gcc")
```

- After each successful compile the rule writes a depfile with every `include/*.h`,
  `include/*.inc` and `src/*.h` that exists at that moment (all headers a unit can include: the
  flags are `-Iinclude -Isrc`; `ls` skips a pattern with no match, so no phantom dependency).
  ninja (1.12.1) reads it into `.ninja_deps` (git-ignored by `.ninja_*`). The static header list on
  each build line stays (first build, fresh checkout).
- `SW2_CC_ID=<compiler id>` in front of the command: the compiler id is now part of the command, so
  changing it rebuilds every C object (before: the objects only had an order-only edge on the `/tmp`
  compiler copy, so a new compiler id would have re-copied the compiler and rebuilt nothing).
- Nothing else in `configure.py` changed (`git diff configure.py`: 10 insertions, 1 deletion).

### What else rebuilds C objects (checked)

| change | before batch 52 | check |
| --- | --- | --- |
| `cflags` in `config/compiler.txt` | yes: `compiler.txt` is an input of the configure edge (`touch` -> `[0/1] Re-running configure.py (splat split)` in a dry run), the `cc` command changes, ninja rebuilds on a changed command | `-O4,p` -> `-O3,p` edited into `build.ninja`: dry run 52 CC, `ninja explain: command line changed for build/src/file.c.o`; `build.ninja` regenerated afterwards (0 CC) |
| compiler id (`cc =`) | **no** (order-only) | fixed with `SW2_CC_ID`: id edited in `build.ninja` -> dry run 52 CC |
| `tools/cc.py` | yes (implicit input of every C line) | `touch` -> dry run 52 CC; mtime restored -> 0 CC |

### The four proofs (actual output, `sed 's/^\[[0-9/]*\] //'` applied)

1. Full build after the change (`configure.py --skip-split` first): 52 `CC` lines, then
   `OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches disc/SLUS_214.62 (2739504 bytes)`,
   `real 1m6.132s`. `tools/dk.sh ninja -t deps build/src/cmnparts.c.o` ->
   `build/src/cmnparts.c.o: #deps 27, deps mtime 1795864233387924200 (VALID)` (25 headers + 2 .inc).
2. `touch include/types.h; ninja` -> `CC lines: 52`, the OK line, `real 0m27.942s`.
3. Nothing touched, `ninja`:
   ```
   copy compiler to /tmp
   CHECK build/SLUS_214.62
   OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches disc/SLUS_214.62 (2739504 bytes)
   real	0m2.819s
   ```
   (`copy compiler to /tmp` is the order-only compiler copy of every fresh container - no CC.)
4. Breakage with a header created AFTER the configure run (the case that failed before):
   `include/zz_probe.h` (comment only) + `#include "zz_probe.h"` appended to `cmnparts.h` (not in
   the build lines: `grep -c zz_probe build.ninja` = 0) -> `ninja`: 52 CC, OK, 27.7 s; then
   `#error batch52 breakage probe` appended to `zz_probe.h` -> `ninja`:
   ```
   FAILED: build/src/cmnparts.c.o
   SW2_CC_ID=mwcps2-3.0.1b210-060308 python3 tools/cc.py src/cmnparts.c build/src/cmnparts.c.o ...
   #      In: include\zz_probe.h
   #    From: src\cmnparts.c
   #       2: #error batch52 breakage probe
   #   preprocessor #error directive
   ninja: build stopped: subcommand failed.
   ninja exit: 1
   ```
   Reverted (`cmnparts.h` restored byte-identical from a copy, `zz_probe.h` deleted): `ninja` -> 52
   CC (a deleted recorded dependency makes each object dirty once), OK, 27.6 s; again -> no CC, OK, 2.4 s.

### Build times now (Windows 11, Docker Desktop)

| build | time |
| --- | --- |
| header edit (all 52 C units, 474 objects) | 27.6-28.0 s (the very first run after the change: 66 s, cause not checked) |
| one C unit (`cmnparts.c`, 10 INCLUDE_ASM) | 4.9 s / 9.5 s |
| nothing to do | 2.4-2.8 s |

Docs: `docs/build.md` new section "Dependencies" + two time rows; `docs/decomp_guide.md` section 3
step 4: the "touch the C files after a header edit" note replaced.

Not changed (noted): `configure.py` prints `WARNING: func_0017A530 lies in MotionManager but
src/MotionManager.c has neither its INCLUDE_ASM line nor a definition` on every run; it comes from
`check_c_units()` and was there before this change (not investigated; the build is OK).

## Job B - cmnparts.c (real build)

Result: **6 attempted (all never attempted before), 4 MATCH = 2,640 B, 2 parked**; `ninja
progress` 11.533% -> 11.652% (255,472 -> 258,112 B; 1,056 -> 1,060 functions); cmnparts 30 / 40 in C.
Stopped after 6: every other function left in the unit is >= 0x400 bytes (0x1AEAF0, 0x1AF330,
0x1B04F0, 0x1B1B30) or parked.

| addr | size | VU0/FPU | result | runs | data |
|---|---|---|---|---|---|
| 0x1B2840 | 0x190 | - | MATCH | 3 | work block lerps 0x4E3008-0x4E306B (extern, .bss) |
| 0x1B2660 | 0x1C0 | - | MATCH | 3 | same, records 0-3 |
| 0x1AFF60 | 0x1F0 | FPU | parked 95.1% (10 bad): delay slots at both calls of func_001AF990 - **blocked by func_001AF990** (suspected static-callee effect, as 0x1B0150) | 2 + 1 check | - |
| 0x1B2AA0 | 0x220 | FPU | MATCH (first run) | 1 | work block (base register) |
| 0x1B0E20 | 0x4E0 | - | MATCH | 2 | D_0039C3C8 (.sbss int, extern) |
| 0x1AF990 | 0x5D0 | VU0 + FPU | parked 67.6% (139 bad): register colouring that survives the static linkage | 7 + 1 check | D_00361E70 font block (CpFont, extern), D_00376C80 (.rodata colour table, extern) |
| 0x1B0150 | 0x100 | FPU | still blocked by func_001AF990 (parked file updated for `D_00361E70.tex`; re-check 90.8%, unchanged) | 0 + 1 check | - |

No function owns data: nothing was emitted into .rodata/.data (all float constants are `lui/ori`
loads), so `config/units.csv` needed no rodata range.

Parked files (each a `--variants` file for the real unit; re-run command + residual in the header):
`nonmatching/cmnparts/func_001AF990.c` (new), `func_001AFF60.c` (new), `func_001B0150.c` (updated).

### 0x1AF990 residual in detail

Every block of the draft is exact in shape (372 / 373 instructions): the width (`sx * width[id] /
20` with the u8 through the unsigned conversion), two `vu0CopyVector`, the texture pick, RGBAQ
from the colour table, the cell position (flagged code: table; else `% / ` by cols, two forms), the
two ST words (bits of two float locals), integer XYZ (640/480 * 448/512, 65534 - z) or two
`vu0FTOI4Vector` (z >> 4 stored back). The colouring differs from the first instruction: original
font pointer v1, pos copy t2, code a2, flag v0; ours t2, t3, v1, v0 - and every later register
follows. Tried without effect: six declaration orders, the pointer as a statement / `const` /
inline getter / inline parameter, the code as `int`, an explicit flag variable, a bitfield union
(worse, 60%), `f32 w` without initialiser (worse). The cell + ST part as an inline with its own
`CpFont *fn` moves the code to a2 (73.5%) but loads the pointer twice. It is a leaf (no calls), so
the linkage cannot be the cause. Unparking it would also unblock 0x1B0150 (90.8%) and very likely
0x1AFF60 (95.1%): 0x8C0 bytes in all.

### API changes (include/cmnparts.h)

| function | prototype | evidence |
|---|---|---|
| 0x1AFF60 (new) | `int f(u64 *p, int a, int b, f32 *pos /* QVec */, int col, int alpha, int f, u32 *out, f32 sx, f32 sy)` | [E] a0..t3 copied unmasked into s-registers, f12/f13 kept; `*out` stored with the float -> u32 sequence; returns 2 when a != b else 1; the second glyph uses `p + 0x50` (second packet) and `func_0019CDF0(a)`; pos read with `lwc1 0(a3)` (`f32 *`: the header has no QVec) |
| 0x1B2660 (new) | `void f(void)` | [E] |
| 0x1B2840 (new) | `void f(CpBuf *p, int i)` | [E] p NULL-checked, both passed on to func_001B2600 |
| 0x1B2AA0 (corrected) | `int f(CpBuf *p, int i0, int i1, int i2, int i3, int i4, int c, int img)` | [E] (MATCH) p NULL-checked (`return 0`) and passed to func_001B1890 as the pack; i0..i3 = images of lerp records 2, 3, 0, 1; img != 0 draws i4 with record 4; func_001B29D0(w, p, i4) |
| 0x1B2CC0 (corrected) | `int f(CpBuf *p, int i0, ..., int i4, int c)` | follows 0x1B2AA0 (still MATCH) |
| 0x1B0E20 | unchanged, now proven (MATCH) | 12th = `u8 *col` (four `lbu`), `b` = the GS argument for func_00104B00 / 00104E20 / 00105A20, `c != 0` = centred |

Unit-local (src/cmnparts.c): `func_001B4EF0(CpLerp *, s16 *out, u8 *outb, int linear, f32 scale)`
(Bullet.c's interpolator; its `BulletLerp` layout = `CpLerp`); `func_00104B00` / `func_00104E20` /
`func_00107000` as in SceneChapterTitle.c; `extern int D_0039C3C8` (1 = VRAM 0x1320, else 0x1D00).

### Data layout learned

- Work block: `u8 f28[0x50]`, `pad78`, `s16 f80..`, `u8 f88..f8B` of batch 50 are **five 0x14-byte
  interpolators** `CpLerp lerp[5]` at 0x28-0x8B (`s16 cur[4], tgt[4]; u8 a0, a1, len, time` -
  Bullet.c's `BulletLerp`): records 0-3 = four window parts sliding in (from y -0x10 / 0x168 /
  -0x28 / 0x170 to 0 / 0x158 / 0 / 0x148, 15 frames, alpha 0x80), record 4 = the image of
  func_001B2840 (0xC, -0x28, its size), whose target func_001B29D0 sets. func_001B29D0 now writes
  `w->lerp[4].tgt[...]`, `.a1`, `.len` (same offsets, still MATCH).
- Font block `D_00361E70` (font.c .data) as `CpFont` (0x2C): `u64 tex, tex2; u16 (*cell)[2]; int
  f14; u8 *width; u16 tw, th, cw, ch, f24, f26, cols, rows`. The separate externs D_00361E78 /
  E88 / E98 / E9A stay (the original reads them by name in the texture pick).

### New idioms (also in guide section 6, "cmnparts (batch 52)")

1. Store-order puzzles of multi-record inits: read the record order off the first stores of each
   field GROUP in the original. 0x1B2660:
   ```c
   CP_LERP_FROM(D.lerp[0], ...); CP_LERP_FROM(D.lerp[2], ...); /* ... 1, 3 */
   CP_LERP_TO(D.lerp[0], ...);   CP_LERP_TO(D.lerp[2], ...);   /* ... 1, 3 */
   ```
   (natural order 6.4%, FROMs then TOs in 0123 order 50.9%, FROM 0213 + TO 0123 75.5%, both 0213 MATCH).
2. Per-branch loads of the same global + a shared tail load = an inline helper with early returns:
   ```c
   static inline u64 cp_font_tex(u32 c) { int n = D98 * D9A;
       if (c & F) { if ((c & ~F) < 0x191) return D70; } else { if (D78 == -1) return D70;
       if (c < n) return D70; } return D78; }
   ```

Not new, confirmed: declaration order of two locals decides their evaluation order (`int y0 = y -
h / 2; int x0 = x - w / 2;` fixed 0x1B0E20, 85.4% -> MATCH); `return a != b ? 2 : 1;` (not `a == b ?
1 : 2`) for `beq; nop; b; li 2; li 1`; SceneChapterTitle.c 0x355230 was the right template for
0x1B0E20 (same packet words, same y transform).

### Header changes

Only `include/cmnparts.h` (prototypes above). `staging/PartsSugo6.c` does not include it
(`grep -c cmnparts.h` = 0), so it is unaffected; no other header was edited (the Job A probe added
and removed a line in `cmnparts.h` and created/deleted `include/zz_probe.h`; `cmnparts.h` was
restored byte-identical before the real edits). `src/BriefingCmnParts.c` (includes the header):
3/3 MATCH. `src/cmnparts.c` also includes `macros.h` now (SCE_GS_SET_* for 0x1B0E20).

### What remains in cmnparts (10 functions in asm)

- Parked: 0x1AF990 (colouring, above), 0x1AF1F0 (scheduling, batch 50), 0x1B0250 / 0x1B0B10
  (template vector copied twice).
- Blocked by 0x1AF990: 0x1B0150, 0x1AFF60.
- Not attempted (>= 0x400): 0x1AEAF0 (0x700), 0x1AF330 (0x5F0), 0x1B04F0 (0x620, VU0; its prototype has the
  same shape as 0x1AF990's - inferred: a sibling, try it after 0x1AF990), 0x1B1B30 (0xAD0).
