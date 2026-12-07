# Batch 119 (real build): tu_00300360's front merged, func_00191510 shared, tu_001D5740 0x1D5B60

Queue item 119.

## Summary

- **Item 1 (promotion)**: the 22 matching staging functions of tu_00300360's front (batch 118,
  0x3003E0-0x301FC0, 0x19B0 bytes) are in `src/tu_00300360.c` in place of their `INCLUDE_ASM`
  lines; func_00301530 keeps its line, its attempt moved to `nonmatching/tu_00300360/`.
  195/195 MATCH in the harness and sha1 OK at the first build, no code change; progress
  28.636% -> 28.933% (1846 -> 1868 functions). `staging/tu_00300360.c` deleted. The unit
  starts at 0x300360 (batch 118 checked it), so no widening.
- **Item 2**: one shared declaration `void func_00191510(void *xz, void *pos);` in types.h;
  the four units' local prototypes and three parked files' copies dropped; every unit and
  every parked score unchanged (before / after lists compared).
- **Item 3**: **tu_001D5740 func_001D5B60 (0x1500) MATCH** in 5 template runs (8 compiles with
  the diff views); progress 28.933% -> 29.175% (1869 functions). The unit's `.rodata` range
  starts at 0x378600 now (its jump table). types.h: `func_00169350(Chara *, u8 k)` (was `int`),
  every unit and parked score unchanged.
- Chore (backlog): the empty `staging/nonmatching/` directories (StgAmbient, font,
  tu_0021DBE0, tu_00302200, and tu_00300360 after the move) removed; `staging/` now holds only
  `fixes/` and `nonmatching/` (empty; batch 120 writes `staging/fixes/`).

## Item 1: the merge

A small script (`scratch_b119/merge.py`, described here because scratch is not tracked): takes
every chunk after `/* ---- functions ---- */` of the staging file (the comment lines above a
`//@` tag, the tag, the definition up to the first `}` in column 0) and replaces the matching
`INCLUDE_ASM` line of `src/tu_00300360.c` with it; for the parked placeholder it puts only the
leading comment above the kept `INCLUDE_ASM` line. The C functions between them (0x300360,
0x3004E0, 0x300B40, 0x301A30, 0x301AA0, 0x301B30) stayed where they were, so the address
order holds by construction.

Promotion list points of `docs/notes/batch118.md`, as done:

1. Types: `T305Phys` members 0x000-0x10F (`m00`, `m40`, `f80`, `m90`, `mD0`), `f128` as f32,
   comments from the staging file; the callback typedefs `T301Mass` / `T301Inertia` /
   `T301Contact` after it; `T305Gnd.f04` (u8) + `pad05[0xB]`. func_00308B80's
   `c.pad000 + 0x40` is now `&c.m40` (still MATCH).
2. Data externs D_00398070, D_00398080, D_0039C4A4 at the top of the data block (new section
   comments `/* 0x300360-0x301FC0 */` / `/* 0x302200-0x3077F0 */`); `int func_0024FA50(void);`
   in the other-units list.
3. Forward prototypes func_00300C80 / func_00300E50 / func_00301810 in the unit's "defined
   further down" list; the old "asm" comments of the front's prototypes now say "this unit
   (front)" (func_00301530: "asm, parked").
4. Helpers: t302_min / t302_max moved up beside fabsf_ee; the `T301_MICRO20` macro there too
   (left in the unit, not in vu0.h - see "For the next review").
5. Functions: 22 `INCLUDE_ASM` lines replaced; func_00301530 stays `INCLUDE_ASM`, its parked
   file moved to `nonmatching/tu_00300360/func_00301530.c` (re-run line updated: against
   `src/tu_00300360.c`, 92.0% as before).
6. The staging copies were not merged (only the function chunks were taken).
7. Linkage: all 22 global, as batch 118 decided.
8. The file's header comment describes the front and lists the six parked functions.

Checks: `mwcc_try.py src/tu_00300360.c --data` 195/195, `ninja` sha1 OK.

**The unit's parked functions with the front in C** (`tools/check_parked.sh
nonmatching/tu_00300360`): 0x301530 92.0%, 0x3037D0 98.2%, 0x306150 94.3%, 0x309C20 99.0%,
0x30A990 98.6%, 0x30AFA0 97.0% - all as before. Only 0x301530 calls front functions
(0x3003E0, 0x300B40, 0x300C80, 0x300F80; they were C above it in staging too); 0x3037D0 /
0x306150 are standalone files and call none of them; 0x309C20 / 0x30A990 / 0x30AFA0 call
none either. Nothing moved, as expected.

## Item 2: func_00191510

The callee (tu_00191160, asm) writes the world x / z pair of a vector. Each caller has its own
pair type and they differ in alignment, so the pair type cannot be shared: tu_00236970.c `XY8`
(aligned 8, ld / sd), tu_001D5740.c `T57XZ` (aligned 8), tu_001DB650.c `TdbXZ`, tu_00300360.c
`T302XZ` (both 4-aligned); tu_00236970 passes its own `Vec` (not QVec). So the declaration
follows its neighbour func_001914B0 (same owner, types.h): `void func_00191510(void *xz, void
*pos);`, next to it in types.h. Dropped: the local prototypes in tu_00236970.c, tu_001D5740.c,
tu_001DB650.c, tu_00300360.c and in the parked files `nonmatching/MiniMap/func_00218550.c`,
`func_0021CC70.c` (`f32 *, void *`) and `nonmatching/tu_00300360/func_003037D0.c` (those three
were BROKEN with the new declaration until then).

Test: `tools/harness_all.py` 71 units bad 0; `tools/check_parked.sh` before (the old
declarations restored) and after: 102 files, identical scores. Guide headers table (types.h row)
says so.

## Item 3: tu_001D5740 func_001D5B60 (0x1500) - MATCH

The step sounds and dust of a character: on the frames of the current action
(`mv->f30->f00`: cases 3, 4, 5, 6, the group 7 / 0x13 / 0x99 / 0x9A / 0x1C, the group 0xA-0xD)
that the motion time `mv->f3C` passes in this step (`dt`), a foot sound (func_002EB0E0, ids
0x11C-0x11F, + 4 on the ground kinds 5 / 11) and a ground dust effect (id from the ground kind,
the jump table at 0x378600) at foot part n (func_00169350 + func_001CE5A0); characters whose
kind (f118) is not 0x3C use the frame table D_00368DE0 (u8 [][3], per character id and f).
Called only by tu_00151020's func_0015AEF0 (asm), so global.

Template `scratch_b119/t60.c` (parts CR the test inline, ID, RG, K, KT, DECL perm, CA, XC, CT).

| run | versions | result |
|-----|----------|--------|
| 1 | 24: CR x RG x K | `if (x >= t && t + dt > x) return 1; return 0;` 94.6% (77 bad); the m2c-style `!(x < t) && !(t + dt <= x)` the same; `t <= x && x < t + dt` 75.8%, the inverted if 80.4% |
| 2 | 24: K x KT x DECL, `int c` | 98.8% (19 bad): id declared before fx (s2 / s1), `int kind` (no `andi` before `* 3`), `int c` (`cvt.s.w`, not the unsigned path) |
| 3 | 4: K, with types.h `func_00169350(Chara *, u8)` | 99.8% (3 bad): `soft = a == 5; if (!soft) soft = a == 11;` (and an inline with `int r` the same way) |
| 4 | 8: CA (inline argument order, `m->f3C` read inside) | no change |
| 5 | 10: XC x CT | `fc = c; if (T57_FRAME(fc))` MATCH |

Diff-only compiles (`--short` / `--diff`): 3. The final form in the unit writes the comma form
of run 5 as `else { fc = c; if (T57_FRAME(fc)) ... }` (18/18 with `--data`).

The u8 prototype: func_00169350 (tu_00167600, asm) passes a1 straight on to func_0014FBE0,
which starts with `andi v1, a1, 0xFF` - so `u8 k` is its real type. With `int k`, the caller
reused the `andi` copy of its `n < 0x16` test as the argument (and took a1 for it); with `u8 k`
it passes `daddu a1, s3` as the original does. Checked: `tools/harness_all.py` bad 0,
`tools/check_parked.sh` identical to the list before, sha1 OK.

`config/units.csv`: `tu_001D5740,c,0x1D5740-0x1D8470,0x378600-0x378680,,` (was 0x378640;
`tools/rodata_range.py tu_001D5740`: both jump tables `ok`), configure + ninja: sha1 OK at the
first build.

## Per-function table

| address | size | runs | what made it match |
|---|---|---|---|
| tu_00300360 0x3003E0-0x301FC0 (22) | 0x19B0 | 0 | merged as written (batch 118) |
| tu_001D5740 0x1D5B60 | 0x1500 | 5 (+3 diff views) | the frame-window inline; id before fx; `int kind`, `int c`; the materialised `||` (`soft = ..; if (!soft) soft = ..`); `func_00169350(Chara *, u8)`; `fc = c` before the last test |

## New idioms (in guide §6: "tu_00300360 0x300360-0x302200" and "tu_001D5740 0x1D5B60")

- Batch 118's seven (unrolled 3-iteration loop, separate arrays, compiler-hoisted invariant,
  reused variable, float bits, T301_MICRO20, declaration order) copied into the guide.
- A frame-window test inline in if-return form: `if (x >= t && t + dt > x) return 1; return 0;`.
- A `||` value with materialised operands: `soft = a == 5; if (!soft) soft = a == 11;`.
- A pass-through callee's byte parameter: read the callee's callee - if it masks the byte, the
  prototype is `u8` (the caller then passes the register unmasked).
- An int-to-float conversion into its own variable gave the next load the original's register.
- A byte in an `int` local is used unmasked; in a `u8` local it is masked again before
  arithmetic, and converts to float by the unsigned path.

## What remains

- tu_00300360: parked 0x301530 (92.0%), 0x3037D0 (98.2%), 0x306150 (94.3%), 0x309C20 (99.0%),
  0x30A990 (98.6%), 0x30AFA0 (97.0%) - the unit is otherwise complete.
- tu_001D5740: parked 0x1D5740 (95.7%) and 0x1D5B10 (77.8%); 18 of 20 in C.

## For the next review

- `T301_MICRO20` stays in `src/tu_00300360.c`: worth a vu0.h macro (the inline vu0Micro20 swaps
  its two outputs' FPRs) when a second unit needs it.
- `D_0039C4A4` is declared in MotionManager.c and tu_00300360.c (a MotionManager.h candidate).
- The pass-through byte parameter (func_00169350 -> func_0014FBE0) is a cheap scan: other asm
  callees that hand an argument register unmasked to a callee that masks it are `u8` too, and a
  C caller that passes a `u8` local to them may be one of the "argument register" parked
  cases. The argument-load study in the backlog could take it as a member.
- The materialised `||` form (an assignment, then `if (!v) v = ...`) may explain parked
  functions with `xori; sltiu; bnez` where ours branches with `beq`.
