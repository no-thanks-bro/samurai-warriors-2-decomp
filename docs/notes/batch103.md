# Batch 103: real build - batch 102's fixes applied, the stack-slot lead, loop-guard and large functions

## Summary

12 functions added to the build as matching C (0xB00 bytes): ModelSugo6 0x2E64B0 / 0x2E6690 /
0x2E67E0, MovieTelop 0x1F0E30, StgTexture 0x1FDAA0 and seven functions at the front of
tu_00236970 (0x236A80 / AC0 / AE0 / B20 / B30 / C00 / D10). Four functions parked in
tu_00236970 (0x236970 96.9%, 0x236C40 92.3%, 0x2374F0 91.6%, 0x238780 70.1%; their files are
in `nonmatching/tu_00236970/`). Field 0x18DE30 and item 4 (ScenePreBattle 0x2CDBF0, SceneCharaSel
0x2AC6E0's VU0 form, ScenePreBattle 0x2D0970) were not reached (tool budget). Guide §6 got the
batch 102 study block and a new "tu_00236970 (batch 103)" block; `include/Field.h` got two
fields (below). Progress after the batch: 1609 functions, 25.64%.

## Step 1: batch 102's fix files

| Function | Size | Runs | Result |
|---|---|---|---|
| ModelSugo6 0x2E64B0 | 0x90 | 1 (check) | MATCH, applied as `static int` (fix file: the last compare returned as a value) |
| ModelSugo6 0x2E6690 | 0x150 | 1 | MATCH (new): static; it was BLOCKED on 0x2E64B0 (keeps f3 across the call). One if / else-if chain with a result variable; the early-return form gave 7 bad (one more branch per arm) |
| ModelSugo6 0x2E67E0 | 0x1B0 | 2 | MATCH (new): global (the hand-written asm func_002E6990 calls it). Was BLOCKED on 0x2E6690. Batch 46's draft gave 1 bad once both callees were static C above it: the first `lwc1 f12, 0x1C0(a1)` read p through a0. Fix: **func_002E6540's parameter order** `(f32 *p, f32 a)` (was `(f32 a, f32 *p)`; same code in the callee, now static) - the pointer argument is evaluated first, so a0 is overwritten before the float load and the load reads the a1 copy |
| MovieTelop 0x1F0E30 | 0x3B0 | 1 (check) | MATCH, applied with the four label externs D_00582DA0 / DA4 / DC0 / DC1 |

ModelSugo6 is now 56 of 57 functions C (func_002E6990 is hand-written VU0 asm); its two parked
files and both fix files are deleted. MovieTelop 15 / 16.

The study's rules went into guide §6 as the block "Which locals keep declaration order;
unnamed CSE values (batch 102 study ...)", right after batch 96's register-numbering block,
with the parameter-order lesson of 0x2E67E0 as its last item.

## Step 2: the stack-slot lead (batch 98, research1 §8)

| Function | Runs | Result |
|---|---|---|
| StgTexture 0x1FDAA0 | 1 | **MATCH** (0x1F0; 96.7% since batch 6). The spilled return value: a block-local `void *r` set to p / NULL on the two arms, copied into the function-scope `ret` after the if/else. K&R definition kept (func_001FDC90 calls it without an argument) |
| ObjAction 0x2B9B40 | 2 | unchanged (89.7%): the spilled **parameter** a0 stays at 0xBC (original 0xB0). 8 forms: `g = a0` in both arms (g gets a home at 0xAC, x0 moves to 0xB0: 49 bad), `int g = a0` at function / y-loop / x-loop scope, K&R, an inline taking a0 |

Guide line: under "tu_00257480 (batch 98)" (confirmed for a merged local; still open for a
parameter, which has one definition only).

## Step 3: loop-guard templates (tu_00236970)

| Function | Size | Runs | Result |
|---|---|---|---|
| 0x238780 | 0x2D0 | 8 | PARKED 70.1% (65.5% after 6 runs, then TU_ENTS and the `f1D` read) |
| 0x236A80 | 0x40 | 1 | MATCH (global: the compare function of the asm sort 0x236970) |
| 0x236AC0 / 0x236AE0 / 0x236B20 / 0x236D10 | 0x20 / 0x40 / 0x10 / 0x10 | 1 | MATCH, static (node / set / link setters) |
| 0x236B30 | 0xD0 | 4 | MATCH, static: TU_ENTS(c) for the entry pointer, `u32 i` declared before `tail` |
| 0x236C00 | 0x40 | 1 | MATCH (global) |
| 0x236970 | 0x110 | 3 | PARKED 96.9%: the entry test reads a0, ours the s0 copy |
| 0x236C40 | 0xD0 | 4 | PARKED 92.3%: two strength-reduced IVs in swapped s-registers |
| 0x2374F0 | 0x5A0 | 12 | PARKED 91.6% (73.7% at run 1) |
| Field 0x18DE30 | 0x5E0 | - | not attempted (tool budget) |

The unit had no types. It works on the Field object (`StageHdr`, `FldCell`, `FldInfo` of
Field.h); the unit now includes `types.h` / `Field.h` and has `TuFlag`, `TuNode` (0x10),
`TuSet` (0x90), `TuLink` (0x10), `TuPath` (0x70 + 6 sets), the enum `TuE` for the 2-pass loop
counters, `TU_ENTS(c)`, the externs D_003775E0 / D_0037C410 / D_0037C150 and a prototype of
Field.c's func_0018F590 with the out parameters as `u16 *` / `int *` (Field.c's own prototype
says `s8 *to, int a3`; the callee null-checks a3 and stores an int through it).

**Header change**: `include/Field.h` `FldInfo.f1D` (u8, number of 16-byte entries at the cell's
f4, was `pad1D`) and `FldCell.f20[11][8]` (per neighbour k the minimum byte per entry, was part
of `pad20`). `tools/check_parked.sh` (all 87 files): OK, nothing broken.

0x238780: the table D_0037C460 (11 x {fn, arg}) is shared with Field.c 0x18DE30 / 0x18F590.
The parked file's head carries its own declarations (TuK, TuFn, the extern, the callee
prototype) - they are not in the unit.

0x2374F0 (runs 1-12): the static callees above it (B20 / B30 / D10) let MWCC keep a0, a1, t1,
v0 and v1 across the calls, as the original does. Steps: declaration orders of the stack locals
(73.7 -> 78.8%), the third loop without a `TuSet *s` local (`&p->s[i]` in every call: the cell
is computed before the set address, 84.9%), `u16 c[2]` (86.0%) and `int k[2]` declared first
(88.0%): the frame then matches; the init order `flags[0]; d[1]; flags[1]; d[0]` (88.5%);
`int *dp = &d[i]` in the first loop (91.6%: d escapes, so the third loop reloads d[i] after the
call through t1 as the original). Left: s0 / s1 of dir and goal swapped (and with them goal &
0xFFFF / &D_0037C410[dir] after the call), and one reload of k in the first loop's else arm;
what was tried is in the parked file's header.

## New idioms (guide §6, block "tu_00236970 (batch 103)")

- A struct pointer field kept as an address in a register: read it as an array element,
  `((u8 **)c)[1]` (TU_ENTS).
- Declaration order of two plain locals (`u32 i;` before `TuNode **tail;`) decided their
  registers in 0x236B30.
- Small stack locals: top-down, smaller objects first, the first-declared highest within one
  size; holes in the original's frame give the real sizes (`u16 c[2]`, `int k[2]`).
- A local array reloaded after a call through a pointer register: the array escapes in the
  original (`int *dp = &d[i]`).
- (Step 1) the parameter order of a static callee decides which copy the caller's load reads.

## What remains

1. tu_00236970 0x2374F0 (91.6%): the s0 / s1 swap - perhaps the copies of the parameters
   (`int ty = y` form of SceneMugenSel 0x324F80) on dir *and* goal together, or a numbering
   test with a smaller function; the k reload.
2. Field 0x18DE30 (0x5E0, the D_0037C460 table and a binary heap) - not started.
3. Item 4 of the queue entry, untouched: ScenePreBattle 0x2CDBF0 (0x1290) as a template;
   SceneCharaSel 0x2AC6E0's `qmtc2.ni / vcallms 0x0 / qmfc2.i` form for include/vu0.h (at most 6
   `tools/od.sh` compiles); ScenePreBattle 0x2D0970 (89.1%) with batch 102's numbering findings
   on the font pointer / `t->f460` pair. 0x2D3850 waits for a matrix study.
4. tu_00236970's other functions (0x236D20 ... 0x239DD0) can use the unit's types now.

## For the next review

- `tools/check_parked.sh` reports two Stage files as MATCH standalone (`nonmatching/Stage/
  func_00195130.c`, `func_001954B0.c`, headers 87.3%) - not touched in this batch; they probably
  only match outside the unit (worth one look).
- The 0x2374F0 frame lesson (holes = real sizes) may help other parked functions with frame
  offsets off by 4 or 8.
