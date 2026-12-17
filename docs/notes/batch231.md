# Batch 231 (real build): study 232's fix files, then leads and large functions

## Summary

- **Part 1 (study 232's fix files): two functions MATCH in the build** (0x260 + 0x3C0 = 0x620
  bytes), sha1 OK at the first build:
  - tu_001E2F60 **func_001E44D0** (0x260): the two arms' instance pointers declared at the head
    before the counter (study 232 idiom 1);
  - tu_0033BE60 **func_0033D680** (0x3C0): sq[i] in a local defined first, the f11[k] byte read
    through a volatile pointer (study 232 idiom 3 = the brief's pin).
  Both applied with `tools/apply_variant.py` (the fix file's long header replaced by a short
  comment above each function); their parked files and the fix files are deleted
  (`staging/fixes/` is empty and gone). Every other parked file of the two units keeps its score
  (`tools/check_parked.sh`: 14 OK, scores = headers). Study 232's idioms are in guide section 6,
  "Register numbering" (after study 224's block), and the open-class line of guide section 8 is
  updated (the counter in the HIGHER register is only open without arm pointers, func_00168AD0).
- **Part 2 lead**: tu_00348540 func_00348540's parked file now has study 232's 97.8% form as its
  best (`//== best`; the older form kept as `//== b178`, 94.3%); the unit's comment says 97.8%.
  Four more parked functions got one run each with study 232's idioms / rule (B) - none moved
  (table below; one line in each header).
- **Part 3**: tu_001A1EB0 func_001A36D0 80.0% -> 88.7% (2 runs, parked); **sc_ctrl func_00182BE0
  (0x4B0) MATCH** in 12 runs (untried before; sha1 OK); **sc_ctrl func_00188EC0 (0x430) MATCH** in
  8 runs (untried before; its jump table 0x377260 joined the unit's rodata range: units.csv
  0x377230-0x377260 -> 0x377230-0x377280, `tools/rodata_range.py --staging src/sc_ctrl.c`).

## Per function

| unit | function | size | runs | what made it match |
|---|---|---|---|---|
| tu_001E2F60 | func_001E44D0 | 0x260 | 1 (harness --data) | study 232's fix file as it was |
| tu_0033BE60 | func_0033D680 | 0x3C0 | 1 (harness --data) | study 232's fix file as it was |
| tu_00348540 | func_00348540 | 0x3A0 | 1 | parked: 94.3% -> 97.8% (study 232's form written in) |
| sc_ctrl | func_00182BE0 | 0x4B0 | 12 | template; see "func_00182BE0" below |
| sc_ctrl | func_00188EC0 | 0x430 | 8 | template; see "func_00188EC0" below |

### Part 2: the leads (one run each, nothing moved)

| unit / function | parked | form tried | result |
|---|---|---|---|
| tu_001B5390 func_001BF3A0 | 91.0% | idiom 1: the two arms' text pointers at the head before i (typed / reversed / one shared / after i / `it` at the head) | 91.0% each |
| ScenePreBattle func_002CF4C0 | 78.0% | the four loops' u at the head (shared / four typed, before k / after v) | 78.0% each |
| effect func_001C6870 | 42.3% | rule (B): `GV[(int)i]` / `D_0057EA10[(int)i]` with u32 i, int i with `(u32)i`, inlines with the other parameter signedness (2 runs) | unrolled 5x but the copies folded to +0x350 (one mult per pass): 31-38% |
| tu_00236970 func_00238A50 | 91.4% | idiom 2: the loop block's ne / cb / nd / j / n / t at the head (before tail / head, after d; j / nd first) | 91.4% each |

The other shapes the scan found (`scratch_b231/armptr.py`: block-local pointers two levels inside
a loop) were not taken: tu_001E2F60 func_001E73A0 (its residual is a clamp's nop), the
tu_00147B30 / tu_001E2F60 bone loops (study 232 swept them), tu_00167600 func_00168AD0 (open).
No parked header names a loop where the original recomputes `i * stride` and ours keeps an IV
except func_001C6870 (above) - rule (B) does not reach an unrolled loop whose copies each add
their own `i + k`.

### tu_001A1EB0 func_001A36D0 (80.0% -> 88.7%, parked, 2 runs)

The peak test compares the stored value: `s16 h = MAX(MIN(e->max, v1), 0); e->hp = h; if (e->f84
< h) e->f84 = h;` (the original re-extends h for the compare; 80.0 -> 83.8%, length exact). A
player pointer `T1APl *pl = &GS->pl[p]` used as `(*pl).f04` empties the clamp's delay slot (88.7%,
one instruction more); `u64 v = f04; v = (u64)a + v;` gives the sum's registers (87.6%, length
exact). Left: the store's address (the original addresses 0x4344(base) with no pointer) and the
bonus block's load order. Header updated.

### func_00182BE0 (sc_ctrl, 0x4B0): MATCH

The group values: every 0x168 frames each used group whose leader is usable gains 1 on f48
(1..1000); while D_004CA8C0 is set, the per-side sums, the side shares into GsX.f44D8[] and each
group's f4C. What it took (template `scratch_b231/t2be0.c`, 12 runs, ~700 versions):
- the parameter a is passed on to func_00203690 (the original never uses a0 before that call -
  a function whose a0 is never touched still has a live parameter);
- `MAX(SC_LIM1000(v), 1)` (the unit's macro, `v > 1000 ? 1000 : v`), not `MIN`;
- `sc_unit_ok` (moved above the function: it was defined after it) and a `sc_tick()` inline for
  the `D != 0 && --D == 0` countdown;
- loop 1 `for (g = grp, i = 0; ...)`, loop 2 reusing i / g (later webs: i below the list IV);
- `int func_001F9030(Unit88 *)` locally (the C definition returns u8 on its own view - with u8
  the caller masks v0, the original does not);
- the mix as a two-definition local `v = k * f48; v = (v + (10 - k) * s[side]) / 10;` (the mult
  on k * f48; both plain operand orders give the same code);
- `sum +=` before `s[side] +=`;
- **the for-init of loop 2 `for (g = grp, n = 0, i = 0; ...)`** with n not set before it: the
  last miss was where n's `daddu` is scheduled (no INIT order of 240 moved it; the for-init did:
  `g, i, n` 99.7%, `n, g, i` 99.3%);
- the mode-4 stores through the labels D_004E2F88 / 8C / 90 (through one GsX base MWCC sorts
  them by offset). **The two stores of one value come out in reverse source order, and the
  harness said MATCH for both orders** (it masks the labels): the first build failed (`word at
  0x182DFC: built ...2f8c original ...2f90`), the swapped source built sha1 OK.

### func_00188EC0 (sc_ctrl, 0x430): MATCH

Command 0x1B's handler: a 7-case switch on p[0] (jump table) - case 6 drops a map point at each
of `func_00190F40() - 2` positions (`func_001975B0(i)` through func_00191510 to x / z), with the
two map blocks of the parked func_00182810 written in place (their parked form as it is, x / z
read from the stack in each block). What it took (template `scratch_b231/t8ec0.c`, ~90 versions):
- the inner switches' case labels in reverse order of the compare chains (guide section 6),
  `if (D_004E2DC0[0] != 2)` for the mode (as 0x1836C0), `(u8)p[2]` for case 0's lbu,
  `default: return;` for case 0's `b; ld ra`;
- the clamp `k > 2 ? k - 2 : 0` (`sltiu at` + branches; `>= 3` gives `sltiu v1`, the value form);
- `vu0CopyVector(&pos, func_001975B0(i))` (a struct assignment: 2 more bad);
- **the hoisting**: the original keeps the map bases inside the loop body (`lui` each pass) but
  has &D_0058E0B3 (block 2's flag) in s0 from the guard on. With LICM on, MWCC hoists the map
  bases into s1 / s3 (and with a flag pointer, the pointer is hoisted instead): 67-73%. With
  `#pragma opt_loop_invariants off` around the function and the flag pointer a local set inside
  the guard of a written-out loop, `i = 0; if (n != 0) { fl = &D_0058E0B3; do { ... i++; } while
  (i < n); }`, it matches (set before the guard: 98.9%; set in the body: 98.9%).
- The map-block form here does NOT carry over to func_00182810 as a fix: that function has no
  outer loop, its residual (x's load vs `best = NULL`) is untouched by the pragma.

### func_00183F40 (sc_ctrl, 0x810): parked at 70.2% (4 runs)

The players' unit setup: for each player (1 or 2), f[i] = "has an own item" (the f43D0 test as in
func_00183D70, with the mode-4 / mode-8 cases), the unit's stats f4C..f56 from its UBaseRec
record (clamps to 1000 / 10000, the `sc_lt16` min, MAX with 0 / 1), for f[i] the partner unit
(i + 2, func_0019C590(i), the same stats, f7D from the record's f09: 0x7D -> 2, 0x7E -> 3, else
4), and with no mode bits the l2E12 mark (bit 6 for player 1, bit 7 else) into the record's f08
through the 0x80000000 bit of f28 and the unit flag 0x80000; then func_00183D70's two loops.
The parked file (nonmatching/sc_ctrl/func_00183F40.c) has the right shape, 512 of 516 instructions; left: the
register numbering of the stat block (the original computes the record address first, keeps the
stat in a1 and the clamps in v1; ours a2 / a0, with the unit address scheduled first - no order
of r / u / the stat, no inline form moved it) and the spill choice (the original spills
`two = D_004E2F70 & 2` to 0xB0 and keeps `show` in fp; ours the other way round). Parked with
its own record / unit views (`ScUb`, `ScU88`: UBaseRec and Unit88 lack these fields and
Unit88's `pad48` is used by a parked file) and a local copy of sc_lt16 (defined below it in the
unit; the C function would need sc_lt16 moved up, as sc_unit_ok was for func_00182BE0).

## Where the batch stopped and what is left

- The usage limit cut the batch during func_00183F40's fourth run; after the reset the
  coordinator asked to finish without starting a new function, so this last commit only parks
  func_00183F40 and completes these notes (verify run first: PASS).
- sc_ctrl: untried now 0x1851C0 (0x8C0, FPU) and 0x18B1B0 (0x8E0, FPU); parked 11 (the ten
  before plus func_00183F40). The unit's .rodata range is 0x377230-0x377280 (both jump tables;
  done in part 3, nothing open).
- tu_001A1EB0: func_001A36D0 parked at 88.7% (the store address, the bonus block).
- Not reached from item 231's list: PartsSugo6 0x299BF0 / 0x2922D0 / 0x297CC0 / 0x298590 (twin
  search first: batch 51 notes, 0x292780 / 0x298C20 share the per-player row with 0x2922D0 /
  0x298590), the tu_0030BFF0 giant 0x31B3D0 (0x1DA0) and the largest pools.

## For the next review

- Batch 231 matched 4 functions in the build (0x260 + 0x3C0 + 0x4B0 + 0x430 = 0xF50 bytes):
  two from study 232's fix files, two untried sc_ctrl functions. Progress 63.796% after part 3.
- **The harness cannot see the order of stores to separate labels** (it masks relocations):
  func_00182BE0 said MATCH with the two 450 stores in either order; only the sha1 told. Worth a
  line in the brief: after any change to stores through extern labels, build before trusting
  MATCH (guide section 6, sc_ctrl block of batch 231).
- `#pragma opt_loop_invariants off` with the one hoisted address written as a local inside the
  loop's guard is a new recipe (func_00188EC0); other parked functions whose original keeps
  invariant addresses inside a loop but has one value in an s-register from the guard on may
  fit it.
- A parameter passed on to a callee keeps a0 busy even when the function never reads it -
  check the callers' a0 before dropping a parameter (func_00182BE0: 48.7% -> 89.7%).
- The study 232 idioms (block-local pointers at the head, rule (B)) moved none of the four
  parked leads tried in part 2; they look specific to the shapes the study found.
