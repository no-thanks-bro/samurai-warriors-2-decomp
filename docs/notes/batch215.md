# Batch 215 (real build): promote the units of batch 214, fix files of study 216

## Summary

- Queue item 215 (the sitting's last batch). This file is updated per part.
- **Part 1 - tu_001AD1A0** (commit 40b9bdb; one C unit 0x1AD1A0-0x1AE940, the main session's
  decision on batch 214's boundary): the row change alone first (the file map's rows
  tu_001AD1A0 / tu_001AD7E0 / tu_001ADFD0 joined into one row, `config/functions.csv`'s tu_name set
  for the seven functions of the two old rows, `config/units.csv` row
  `tu_001AD1A0,c,0x1AD1A0-0x1AE940,,,` between tu_001AABA0 and cmnparts): configure + ninja, sha1
  OK with every function still `INCLUDE_ASM`. Then `tools/promote.py tu_001AD1A0`: 9 of 10
  functions C (0x1040 bytes), all MATCH with `--data`; func_001ADFD0 (90.4%) moved to
  `nonmatching/tu_001AD1A0/` (`tools/check_parked.sh`: 90.4%, as its header).
  `tools/static_scan.py` (also re-run after the staging file was deleted): 4 global
  (func_001AD6D0 / 0x1ADF40 / 0x1ADFA0 / 0x1AE8F0, callers in other units), 5 static (as the
  staging file had them), 0 more candidates. Header move: ScenePreBattle.c's local prototype of
  func_001ADF40 now in `include/types.h` next to func_001ADFA0 (ScenePreBattle 46 / 46).
  `tools/harness_all.py`: 123 units, bad 0. Progress 58.539% (3557 functions, 123 C units).
- **Part 2 - tu_00268030, func_001AFF60's prototype, study 216's three fix files, the twins'
  lead** (one configure / build, one commit):
  - tu_00268030 as a unit of its own (`tu_00268030,c,0x268030-0x2691D0,,,` after tu_00260250):
    `tools/promote.py`: 4 of 5 C (0x1A40 bytes: 0x100 + 0x8D0 + 0xF0 + 0x30), all MATCH;
    func_00268A00 (63.5%) to `nonmatching/tu_00268030/`. `tools/static_scan.py`: one candidate,
    func_00268030 (its only caller is the unit's asm func_00268A00) - made static, the unit 4 / 4
    and the parked 63.5% unchanged, sha1 OK (the asm `jal` links to the local symbol, guide §9).
  - **func_001AFF60's shared prototype** (`include/cmnparts.h`) has the definition's order now
    (`..., int alpha, f32 sx, f32 sy, int f, u32 *out)`), in one step with the parked definition
    `nonmatching/cmnparts/func_001AFF60.c` (both versions, 97.5% unchanged) and the parked caller
    `nonmatching/tu_00268030/func_00268A00.c` (63.5% unchanged). tu_001B5390.c and tu_00250FD0.c
    keep their local copies (same order now; neither includes cmnparts.h, so batch 211's "drop
    them" would need a new include - left, only their comments updated).
  - **tu_002C2160: study 216's three fix files applied** (`tools/apply_variant.py ... fix`, in
    the order 0x2C69E0, 0x2C7350, 0x2C5FC0) - func_002C69E0 (0x8B0) and func_002C7350 (0x800)
    were parked at 98.7% / 99.0%, func_002C5FC0 (0x8E0) was asm: **3 functions, 0x1F90 bytes**.
    The fix files' header comments became short function comments, their heads' declarations
    (two typedefs T2C2E5 / T2C2Def, 13 table externs, 7 + 4 prototypes, 4 macros) moved to the
    unit's lists, deduplicated (a script on a scratch copy, then copied over; 51 / 51, data OK).
    The two parked files and the three fix files deleted. The unit's `.rodata` column
    0x38E860-0x38E900 -> **0x38E860-0x38E978** (the C jump tables jtbl_0038E930 / jtbl_0038E950;
    `tools/rodata_range.py` proposed 0x38E634-0x38E978 because D_0038E634 is a splat label inside
    the extern table D_0038E630 - dropped, guide §5; the range ends at the extern D_0038E978, as
    the old one ended at the next item). sha1 OK at the first build.
  - **Step 3, the lead**: `extern const T2C2Pos D_0038E800[8];` in the unit (no other C user):
    the twins func_002C44C0 / func_002C4840 94.6% -> **97.3%** each (study 216's number), the unit
    51 / 51. Two template runs on func_002C44C0 (38 versions; `scratch_b215/t44c0.c`,
    `t44c0b.c`, not committed): nothing above 97.3%. Both parked headers rewritten with the new
    score and what was tried (residual: two scheduler ties - the `i = 0` before `sq s4`, the
    template copy's word-3 load one slot early). Run 3 was the prototype below.
  - `func_001AE8F0`'s prototype moved to `include/types.h` with the definition's `u8 ab, u8 ac`
    (tu_002C2160.c had a local copy with `int f, int g`): the twins 97.3% either way, both units
    unchanged.
  - Checks: `tools/harness_all.py` 124 units, bad 0; `tools/check_parked.sh` 195 files, every
    score equal to its header (the two known Stage MATCH* files only), 0 broken.

## Per-function table

| unit | function | size | result | what it took |
|---|---|---|---|---|
| tu_001AD1A0 | func_001AD1A0 / 0x1AD5E0 / 0x1AD6D0 / 0x1AD7E0 / 0x1ADE10 / 0x1ADF40 / 0x1ADFA0 / 0x1AE730 / 0x1AE8F0 | 0x1040 together | MATCH | promoted as batch 214 wrote them (0 runs) |
| tu_001AD1A0 | func_001ADFD0 | 0x760 | parked 90.4% | moved |
| tu_00268030 | func_00268030 / 0x268130 / 0x2690B0 / 0x2691A0 | 0x1A40 together | MATCH | promoted (0 runs); func_00268030 static |
| tu_00268030 | func_00268A00 | 0x6B0 | parked 63.5% | moved; its func_001AFF60 call reordered |
| tu_002C2160 | func_002C69E0 | 0x8B0 | MATCH | fix file of study 216 (rules 1 + 2) |
| tu_002C2160 | func_002C7350 | 0x800 | MATCH | fix file of study 216 (rules 1 + 2) |
| tu_002C2160 | func_002C5FC0 | 0x8E0 | MATCH | fix file of study 216 (written from scratch) |
| tu_002C2160 | func_002C44C0 / 0x2C4840 | 0x380 each | parked 97.3% (was 94.6%) | D_0038E800 const; 2 runs |

## Idioms

Copied into guide §6 (block "tu_001AD1A0 (three map rows as one unit) and tu_00268030
promoted, study 216's fix files applied to tu_002C2160"): study 216's two rules (const `.rodata`
argument table; the volatile argument read as an accepted pin), batch 214's idioms 1-4 (a
product assigned twice, `T *const r` in a whole small unit, an inline with early returns inside a
loop, store order moving loads), and one on changing a shared prototype's parameter order.
Guide §4 headers table: types.h (func_001ADF40, func_001AE8F0) and cmnparts.h (func_001AFF60).

## Part 3 - tu_002C2160 func_002C5390 MATCH (0xAC0, 6 runs + 1 linkage check)

The result page of the normal case (StatePostBattle.c calls func_002C5FC0 when D_004E2DC0 is 2,
else this one): written from scratch as a `tools/gen_variants.py` template in the form of
func_002C5FC0 (the twin search: same icon loops, number arms and step switch), against the
unit's extended record view (T2C2C now has the SpoC members 0x24..0x9C: T2C2Lv f24, u32 f4C /
f50, u32 f74 / f78, f7C..f90, u8 f94, f98, f9C; f50 became u32 - func_002C5250 still matches;
T2C2Lv's typedef moved above it). Runs (templates in `scratch_b215/t5390.c`, not committed):

| run | versions | best | what moved |
|---|---|---|---|
| 1 | 4 | 91.2% | first draft (int / u32 money local, if / ternary clamps) |
| 2 | 7 | 92.9% | if / else instead of an early return for `c->f98 == 0` (the shared tail `b join+4`), a separate counter j for the third icon loop (s-register order) |
| 3 | 8 | 98.1% | the step tests as `W.f340 > n` (the original's `slti $at`; `>= n + 1` gives `slti $v0`), clamps as `> 9999999` / `> 99999`, the dash string through `extern char *const D_003896E4[]` (hoisted into s1; a plain local s was numbered before the row IV and swapped s1 / s2) |
| 4 | 6 | 99.1% | the money in the call argument as T2C2_MAX7(...) (puts `sd zero, 0(sp)` into the clamp's delay slot) |
| 5 | 16 | 99.1% | addu operand / load orders of the two sums (`a + b`, `b + a`, `a - -b`): no gain |
| 6 | 4 | 99.6% | `m = c->f78;` before each call and `T2C2_MAX7(c->f74 + m)`: f78 loaded first, f74 the first operand (the original's v1 / v0) |
| check | 1 | MATCH | **func_002C3AD0 global instead of static**: with the static callee defined above, MWCC put case 4's `W.f340++` (stored in the jal's delay slot) into a0; as a global callee v1, as the original |

The opposite of the usual "a static callee above its caller" rule (guide §6, batches 80 / 175):
here the callee must NOT be static. func_002C3AD0 has a comment at its definition saying so;
`tools/static_scan.py` will list it as a candidate - leave it. The C jump table jtbl_0038E900 lies
inside the unit's range already (it was the asm function's table in the C object). Unit 52 / 52,
data OK; sha1 OK.

## Part 4 - tu_002C2160 func_002C8EA0 MATCH (0xD90, 3 runs + the caller)

The pick-up slide of row k (func_002C9C80 calls it once or twice): W.f34C[k] 1 steps the
counter W.f37C[k] through 0..24 (the box on interpolator 4+k, the flash bar 7+k re-aimed at
steps 11 and 14 with t2c_put / t2c_to, the images f+0x5C / f+0x66 / f+0x1E on 10+k / 13+k with
the GS ALPHA_2 register additive (0x48) in between and back to normal at the end), step 24 plays
sound 7 and ends the slide (W.f34C[k] = 2; with f == 0 and W.f35C == 0 func_002C8300); state 2
draws the end positions. Returns 1 while sliding, else 0. The branch for step 19 has the same
body as 15..18 (the original tests `== 0x13` on its own). Template `scratch_b215/t8ea0.c`.

| run | versions | best | what moved |
|---|---|---|---|
| 1 | 2 | 62.6% | first draft, interpolators as `W.lerp[4 + k]` (two local orders: same) |
| 2 | 9 | 95.0% | `(&W.lerp[g])[k]` (the folded member symbol + k * 0x14), int v |
| 3 | 14 | MATCH | the state pointer `(int *)&W.f34C + k` (the cast keeps `%lo(D_005C509C)`; three equal forms matched) |
| caller | 25 + 3 | MATCH | int v broke func_002C9C80 (93.3%: the lbu of e->v moves; 25 argument casts and an old-style definition did not help); u8 v with **func_002C7EC0's lv u8** and the u8 lv of func_0031B090 / func_0031D170 (as tu_00310490.c already declares them) matches all 53 |

func_002C8EA0 is static now (only func_002C9C80 calls it; 53 / 53 with static); its prototype
returns int. Unit 53 / 53 with data, sha1 OK, the parked files of the unit unchanged.

## Parked / what remains

- func_001ADFD0 (tu_001AD1A0, 90.4%), func_00268A00 (tu_00268030, 63.5%) - unchanged.
- tu_002C2160: the twins func_002C44C0 / func_002C4840 at 97.3% (two scheduler ties: see their
  headers); asm still: func_002C2AA0 (parked), func_002C4DA0, func_002C7B50, func_002CBBD0
  (parked, 99.9% since part 5).

## For the next review

- func_002C3AD0 must stay global (static_scan lists it): a new linkage idiom, guide §6.
- func_001AFF60: tu_001B5390.c and tu_00250FD0.c keep local prototypes (same order) because they
  do not include cmnparts.h.
- The u8 chain func_002C8EA0 -> func_002C7EC0 -> func_0031B090 / func_0031D170 now agrees with
  tu_00310490.c's prototypes; ScenePreBattle.c and tu_002ED2E0.c declare func_0031B090 with u8 lv
  too (tu_002ED2E0.c with `u8 a` as well - a candidate for a shared header once the owner is C).

## Part 5 - func_002CBBD0 (parked) 94.9% -> 99.9%

The batch 207 residual (the 12 stores of the lerp[17] set-up in the frame-9 / frame-14 arms)
was the wrong helper: the original writes `t2c_put` (cur and tgt, len / time 0, both alphas)
then `t2c_to` - the same pair as func_002C8EA0's flash bar at its steps 11 and 14. Batch 207 had
t2c_at + t2c_to and 140 store orders. Left: one `subu` (the index n - i of d[n - i - 1]) one
slot early in the last loop; 12 forms of that loop tried (all 2 bad or worse), listed in the
file's header. The file stays parked (not a MATCH), header updated.
