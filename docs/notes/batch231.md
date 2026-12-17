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

## For the next review

- (filled in at the end of the batch)
