# Batch 303 (real build): three tool fixes, fresh functions of tu_002691D0, the fix files of studies 312 / 314

## Part E

### Summary

Study 314's seven fix files (Parts A-E) go in as one group, all MATCH: +7 functions, 8992 bytes. The units im_manager,
tu_002ED2E0 and tu_0031EF00 have no asm function left.

| address | unit | size | linkage | outside the function |
| --- | --- | --- | --- | --- |
| 0x188660 | sc_ctrl | 0x3C0 | static | - |
| 0x188A20 | sc_ctrl | 0x440 | static | - |
| 0x1E73A0 | tu_001E2F60 | 0x6E0 | global (asm caller func_001E5D60) | a second prototype of func_00147FA0 dropped |
| 0x223EB0 | im_manager | 0x2F0 | static | - |
| 0x2EE2A0 | tu_002ED2E0 | 0x790 | static | - |
| 0x31F300 | tu_0031EF00 | 0x2B0 | global (see below) | - |
| 0x33DA40 | tu_0033BE60 | 0x710 | global (func_0032D360, tu_00329680) | two prototypes that `sugoroku.h` has dropped |

No compile runs were needed: `tools/check_fixes.py --apply` on the seven files gave 7 MATCH and six clean units.

- Stale comments repaired: the heads of `src/im_manager.c`, `src/tu_002ED2E0.c`, `src/tu_0031EF00.c`, the "still asm" list in
  `src/sc_ctrl.c`, the "(parked)" mark in `src/tu_00329680.c`, a remark in the parked func_00183F40.
- The new leads of study 314 Part E stand in the headers of `nonmatching/Stage/func_001941E0.c` and
  `nonmatching/tu_00197AB0/func_00199120.c` (scores unchanged, 91.0% / 98.5%).
- Nine idioms of study 314 at the end of `docs/guide/idioms.md`, one index line each (`tools/guide_index.py --check`: OK).
- Checks after the edits: `tools/harness_all.py`: 238 units, 0 bad; `tools/check_parked.sh`: 187 parked files, 0 broken.
- MotionManager's fix file is untouched (Part F).

### For the next review

- func_0031F300 also matches as `static`, but the head of `src/tu_0031EF00.c` records a decision to keep all its
  functions global "for now". `tools/static_scan.py` names six candidates there (0x31EF00, 0x31F0A0, 0x31F290, 0x31F300,
  0x31F5B0, 0x31F640); with the unit complete the decision can be taken again.
- `tools/static_scan.py` also still lists func_00182BE0, func_00188EC0, func_0018B130 (sc_ctrl) and func_0033BEB0,
  func_0033BFB0 (tu_0033BE60), left global by earlier batches; not tried here.
- `tools/refs.py` in a loop is slow: one scan and a loop over six symbols ran past two minutes. `tools/static_scan.py` gives the
  same answer for a whole unit.

## Part F

### Summary

The two MotionManager fix files of studies 312 / 314 go in as one group, both MATCH: +2 functions, 8320 bytes. The unit's
only asm function left is the parked func_00177CB0 (69.6%).

| address | unit | size | linkage | outside the function |
| --- | --- | --- | --- | --- |
| 0x172DD0 | MotionManager | 0x5B0 | global (asm caller func_00177CB0) | - |
| 0x174ED0 | MotionManager | 0x1AD0 | static | the draw-list type and eight externs moved up (below) |

No compile runs were needed. The edit made first: the draw-list entry `Mm10` has the sort key as a float in its first word
and stands above func_00174150 (`MmDraw` is a second name of it), with the externs D_004BCA00, D_004BC110, D_004BB820,
D_0039C4AC, D_0039C4B0, D_0039C4B4, D_0039C4C4 and D_0039BF84. Then
`tools/check_fixes.py --apply` on both files: 2 MATCH, unit 49/49.

- func_00174150 is static too: func_00174ED0, now C, is its only caller.
- Ten idioms at the end of `docs/guide/idioms.md` (three of study 314 Part F, seven of study 312 Part F), one index line
  each; the old line on the parked func_00172DD0 now points to the form that matched it.
- func_00177CB0's parked file: score unchanged after the edits; the lead of study 314 added to its header, not tried.

### For the next review

- `struct Chara` (`include/types.h`) has 0x150, 0x1BB, 0x1BD, 0x1BE, 0x1C0 and 0x1C8 as padding; MotionManager.c reads them
  through the views `MmDist` and `MmOrd`. func_00174ED0's match depends on some of these views (0x118, 0x150), so
  naming the members needs a check there. Not tried.
- `D_0051F8A0` has three local types (MdlRes, T164Res, MmRes), as study 312 noted.

## Part A

### Summary

Three tool fixes and `docs/parked_triage.md` rebuilt; no function added, nothing under `src/` changed. Standing line 3 was
done by Parts E and F; what is in `staging/fixes/` now belongs to the running study 316 and was left alone.

**1. `tools/check_fixes.py --apply`, a comment below the `//@` tag** (the cause is in `tools/apply_variant.py`).
Correction to the item: the case batch 297 met (a `/* */` comment below the tag, right above code, with a header above the
tag) was already covered by batch 299's fix. Still dropped until now, and kept now:
- a `//` comment below the tag when the header is of `//` lines too (they were read as one block);
- a comment with a blank line under it, or standing right above `//== fix`;
- a comment right above a code line in a file that has no header above the tag.

A comment right above `//== fix` now goes directly above the function, without a blank line.
An older header (it opens with the function's name or `batch N`, or says PARKED) still goes.

Tests: five small files, one per case above plus a comment below `//== fix`; old against new code on 325 files (the
fix files deleted from `staging/fixes/` since they exist, today's, all parked files): 320 the same, 5 differ by the one
blank line. The old fix file of func_0034CC10 with two probe comments: MATCH, unit 9/9, both comments kept.

**2. `tools/card.py`, "nearest parked in the unit"**: also names a parked sibling (up to two) that has at least 60% of the
function's callees, and at least three, whatever its branches; the line shows "shares N of M callees". Tests, with
the matched sibling counted as parked: func_00264A70 names func_00267350 (branches 0.47, shares 6 of 7);
func_0026F750 names func_0026EBA0 as before (0.85, shares 3 of 4). Over the 186 parked functions the new rule adds a name for
two only: func_0019C050 and func_0019C3F0 name each other (0.42, 4 shared callees).

**3. `tools/check_parked.sh --unit U`** without a file: takes `nonmatching/U/` and `staging/nonmatching/U/`. Tests:
tu_002691D0: 3 files, 3 OK (no run over the other units' files); a unit without parked files: one line saying so.

`tools/check_parked.sh`: 186 parked files, 0 broken. `docs/parked_triage.md`: 190 files (198 before), STALE 0, WAITS 2
(func_00195130 and func_001954B0 of Stage: they match only with func_00194F50 in C, as their headers say).

### For the next review

- Parts B-D: the card finds few models for them. No parked sibling is near (best 0.26 / 0.30 / 0.30); func_0026EBA0 and
  func_0026F750 share a caller with func_002696A0, func_0026A9A0 shares one with func_0026B840 and func_0026D1D0.
- Not covered: when `check_fixes.py` leaves out an item the unit already has, a comment separated from that item by a blank
  line now stays behind without its code. No fix file so far has this form.

## Part G

### Summary

The four SceneTitle fix files of study 316 Parts A-D go in as one group, all MATCH: +4 functions, 7232 bytes. The unit's
asm functions left are func_002A1970 (0x1E30, VU0, never tried) and the five parked LZ functions.

| address | size | linkage | outside the function |
| --- | --- | --- | --- |
| 0x29E680 | 0x630 | static | `StV3`, its extern line, `ST_V3` and `st_fmax` moved up above it |
| 0x29ECB0 | 0x7C0 | static | func_002A7610: floats before the two trailing ints, and a prototype |
| 0x29F470 | 0x690 | static | the same two edits |
| 0x2A11B0 | 0x7C0 | static | - |

No compile runs were needed: after the edits `tools/check_fixes.py --apply` on the four files gave 4 MATCH, unit 65/65, data OK.

- The first three came as global functions; their only caller, func_002A6BF0, is C in this unit, so they were made static
  (`tools/static_scan.py`, `tools/make_static.py`): still 65/65.
- Stale comments repaired: the status line in the unit's head, the "(asm)" mark at `StV3`.
- Nine idioms at the end of `docs/guide/idioms.md`, one index line each (`tools/guide_index.py --check`: OK). The parameter
  order rule of func_002A7610 was known: one example added to its entry.
- Checks after the edits: `tools/harness_all.py`: 238 units, 0 bad; `tools/check_parked.sh`: 186 parked files, 0 broken
  (all units before the three became static, SceneTitle's five again after it).

### For the next review

- func_002A1970 is the unit's only untried function; its callees func_002A11B0 and func_002A7610 are C now, and it reads the
  same curve (`ST_SEG`, `st_out`).
- `D_0039C3C8` has a local extern in six units now (SceneTitle is the sixth): a candidate for a header.
- `t1b5_scr` / `T1B5_PT` (tu_001B5390) and `st_scr` / `ST_PT` (here) are the same code: a candidate for a shared header.
- `tools/static_scan.py` still lists func_0029DE40, left global by an earlier batch; not tried here.

## Part B

### Summary

func_002696A0 (tu_002691D0, 0xB10, 708 insns; the battle time left on a player's screen, each frame) written from the asm:
**MATCH** in 19 compile runs (the item's cap is ten: 98.4% stood after run 5, the other 14 went into one block). +1 function, 2832 bytes. Global
(tu_001FEBA0's func_00204790 calls it). tu_002691D0: 18 of 25 functions C now. Parked: none.

| run | what | score |
| --- | --- | --- |
| 1 | draft: 32 versions of the head and of the time expression | 88.3% |
| 2-4 | the frame buffer in a local in the last loop; the offset as `(k == 0) ? 0 : 0xC0` | 93.9% |
| 5 | the four clears as an inner loop that MWCC unrolls | 98.4% |
| 6-10 | the effect block's statement orders (f2B--, v.z, v.w, the size), 768 versions | 98.6% |
| 11 | the size set in the loop body from the quotient t | 98.7% |
| 12-17 | other places and spellings of the size, the start height as a local | 98.7% |
| 18-19 | the size in the for-init after `i = 0` | MATCH |

### Models

- The card's "same unit" functions gave only the record / buffer locals. The pieces came from a search for the constants:
  `st_time` (SceneTitle; `ss_hms` in SceneStageSel is the same) for the `% 60` / `/ 60` block with the NULL-tested stack
  addresses, `mn_scr` / `mn_xyz` (MiniMap) for the VU0 part.
- What it does: draws mm : ss . cc of the time shown last (`r->f00`) in f000; a digit of mm / ss that differs from the time now
  is drawn again in f280 and shrinks over 30 frames (`r->f2B`).

### Outside the function

- `vu0.h` is included; `t26a_scr` / `t26a_xyz` / `T26AIVec` stand in the unit now, and were taken out of the parked files of
  func_00276CA0 and func_00277330 (still 87.1% / 85.0%).
- The comments of `f000`, `f280`, `f00`, `f2B` say what they are.

### New idioms (in the guide)

Two: a value set in the for-init after the counter; four constant stores as an inner loop that is unrolled.

### For the next review

- func_00276CA0 / func_00277330 (87.1% / 85.0%) have the same kind of open preheader (which invariants are hoisted, and
  where): a value set in their main loop's for-init is a form their headers do not list. Not tried here (parked).
- `mn_scr` / `mn_xyz` now stand under other names in four units (MiniMap, tu_00260250, here, and `ps_scr` in PartsSugo6);
  `st_time` in three: candidates for a shared header.

## Part H

### Summary

Study 316's last fix files go in, two commits. First cmnparts, one group, all MATCH: +3 functions, 3552 bytes. The unit is at 38 of
40; its two asm functions are the parked func_001AF1F0 (81.2%) and func_001B0150 (96.8%).

| address | size | linkage | outside the function |
| --- | --- | --- | --- |
| 0x1AF990 | 0x5D0 | static | its prototype: `static`, the two scales between col and alpha |
| 0x1AFF60 | 0x1F0 | global | - |
| 0x1B04F0 | 0x620 | global | its prototype: returns int, `u32 *out` (as tu_00268030.c has it) |

No compile runs were needed: after the two prototype edits `tools/check_fixes.py --apply` on the three files gave 3 MATCH, unit
38/38, data OK.

- The improved func_001B0150 is over its parked file, its header rewritten for the unit as it is now (96.8%, 4 bad).
- `vu0.h` moved from the middle of the unit to its include block; the unit's head comment brought up to date.
- Four idioms at the end of `docs/guide/idioms.md`, one index line each.

Then, alone, tu_001652F0 func_00166280 (0x9C0, the pose of a character for this frame): MATCH, +1 function, 2496 bytes. Its jump
table comes from C, so the unit's row in `config/units.csv` has the `.rodata` range 0x376ED0-0x376EF0 now. Global (callers
func_00178440 in MotionManager, func_00161FA0 in tu_00161620); `tools/static_scan.py`: no candidate. The unit has 8 of 10 functions
in C; left are the parked func_00166C40 (77.8%) and func_00166FC0 (72.4%), both unchanged. Its head comment is up to date. Five more
idioms in the guide.

### Checks

- `tools/check_parked.sh`: all 184 parked files OK after the cmnparts group; tu_001652F0's two OK after the second.
- `tools/harness_all.py`: 238 units, 0 bad.

### For the next review

- func_001B0150 (0x100, 96.8%) has an untried lead with a small cost: its own parameter order, or a third place of the scales in
  func_001AF990's prototype. Its header says it in full.
- The key loop of func_00166280 (`ty = type; switch (ty)`, the keys in the order k, n, cnt, q) is a lead for the parked
  func_002EC600 (88.8%), func_0014DBB0 (81.2%) and func_00147B90 (45.1%), and maybe func_00166FC0 of the same unit, whose key loop
  misses in the same registers. None was tried here.
- `tools/static_scan.py` lists func_001B2820 of cmnparts, left global by an earlier batch; not tried here.

## Part C

### Summary

func_0026B840 (tu_002691D0, 0x1990, 1633 insns; the one-player screen's timed KO panel, each frame) written from the asm: **MATCH** in
13 steps of variants (about 30 calls of the harness, as several steps were small sweeps; the item's cap is ten: 95.6% stood after
step 9). +1 function, 6544 bytes. Static (its only caller is func_0026EBA0). tu_002691D0: 19 of 25 functions C now. Parked: none.

| step | what | score |
| --- | --- | --- |
| 1 | first draft from the asm | 60.7% |
| 2 | the clamp as a max.s inline (`t26a_fmax`); the panel's pointer set before its first store | 79.9% |
| 3-4 | sizes of the standing panel in w / h; the digit's pointer after the position; the ALPHA pair through a `u64 *` | 83.8% |
| 5-8 | orders of mode 2 and of the digit arms; the float coordinates in locals (right length, registers still off) | 78.8% |
| 9 | `x = fx; y = fy;` in each arm of the counting digits | 95.6% |
| 10 | the second pointer of the changing digit after its u / v; `r->f1C += 100` in the last block | 98.7% |
| 11 | `n > i` as the loop test | 99.3% |
| 12 | mode 2: p, position, sizes, then the two pointers | 99.8% |
| 13 | the fade's square in its own early statement, clamped in place later | MATCH |

### What it does

`r->f26` is the panel's mode: 0 start (20 frames, the 0 grows and fades in), 1 counting (a changed digit fades out, the new one unfolds
over it; steps of 100 / 10 / 1), 2 the end (30 frames, the count shrinks from 3.2 to 2.2 times its size, an additive copy over it), 3 (120
frames, it stands and fades), 4 off. `r->f14` is the count, `r->f1C` the count shown before. The mode 4 arm of the panel block is
not reached from func_0026EBA0 (it calls the function only below 4).

### Outside the function

- `t26a_fmax` stands above it; the comments of `f14`, `f1C`, `f26` in `T26ARec` say what they are.
- Checks: `--data` 19/19; `tools/check_parked.sh --unit tu_002691D0`: 3 OK, scores unchanged; `tools/harness_all.py`: 238 units, 0 bad.

### New idioms (in the guide)

Four: `n > i` for `slt at` at a loop's end; a sprite's int coordinates set in each arm; swapped spill slots of two hoisted values;
the place of a pointer assignment and the preheader's constants.

### For the next review

- Part D, func_0026D1D0, is the two-player sibling (0.93 by opcodes): start from a copy of this function, with `n > i`, the pointer places
  and the early `f` as they are; to change are the positions, the sizes and the player's offset (`ofs`, `T26A_SY` as in func_0026F750).
- `tools/static_scan.py` still lists func_0026A520, left global by an earlier batch; not tried here.
- The same max.s inline now stands under its own name in at least nine units: a candidate for a shared header.
- `tools/gen_variants.py` indents the lines of a multi-line part by the placeholder's column on top of their own: write such parts
  without indentation.

## Part D

### Summary

func_0026D1D0 (tu_002691D0, 0x19D0, 1651 insns; the timed KO panel on the two-player screen, each frame) written as a copy of
func_0026B840: **MATCH** in 5 steps. +1 function, 6608 bytes. Static (its only caller is func_0026F750). tu_002691D0: 20 of 25 functions
C now. Parked: none.

| step | what | score |
| --- | --- | --- |
| 1 | the copy with this screen's positions and sizes (read from an opcode diff of the two asm files) and `ofs` | 97.2% |
| 2 | 160 respellings: `fx` / `fy`, the `ofs` sums, the fade's place, the `ofs` test | 97.2% |
| 3 | four sweeps of 300 random legal statement orders, over the whole loop | MATCH (3 versions) |
| 4 | the one move they share (`y = fy;` early in the arm of a changing digit) in five plain forms | MATCH (4 of 5) |
| 5 | in the unit, static, `--data` | MATCH, 20/20 |

The form kept: `x = fx; y = fy;` first in both arms of the counting digits.

### What differs from func_0026B840

- The panel is about half the size (25 x 21, standing 30 x 25; digits 18 x 21, counting and end 21 x 25; steps of 33 and 16 between
  digits); every y has `+ ofs`, 0 or 0xC0 for k = 1 on the split screen (`D_004E2F70[0] & 2`).
- `ofs` is added to float constants (`157.0f + ofs`).

### New tool, new idiom (in the guide)

- `tools/order_sweep.py`: the sweep of step 3 for any variants file. Test: from the 97.2% version seeds 1 and 3 give MATCH, seeds 2
  and 4 do not (300 versions each).
- One idiom: a preheader two instructions short with the hoisted y conversion in another place.

### Checks

`--data` 20/20; `tools/check_parked.sh --unit tu_002691D0`: 3 OK, scores unchanged (87.1 / 85.0 / 48.8%).

### For the next review

- `tools/order_sweep.py` on parked files above about 95% whose class is [order] or [regs]: cheap (about 5 s a seed), not tried here.
- `tools/check_parked.sh` runs directly, not through `tools/dk.sh` (inside the container it says the image is not found, which reads like
  a broken setup).
- Left in the unit: the giants func_00270C00 / func_00273AA0 (asm) and the three parked files.
