# Batch 179 (real build): tu_00346AD0 and tu_00348540 promoted

## Summary

Step 1 done: `staging/tu_00346AD0.c` and `staging/tu_00348540.c` (batch 178) promoted as two
new C units - tu_00346AD0 10 of 13 C, tu_00348540 9 of 11 C (+19 functions, 0x1688 bytes);
sha1 OK at the first build. The file map's `.sbss` row of tu_00348540 corrected first (alone,
sha1 OK, progress unchanged). func_003433F0 returns `f32`; the callers' local prototypes of the
two units moved into two new headers; 7 same-unit callees made `static` (static_scan.py).

## Step 1: the promotion

- `config/file_map.csv` first, alone (the main session's decision): `0x39C820-0x39C844 .sbss
  tu_00348540` became `0x39C820-0x39C840`, plus a new row `0x39C840-0x39C844 .sbss tu_0034B300`
  (D_0039C840: tu_0034B300 and StatePreBattle.c use it). configure + `ninja`: sha1 OK, progress
  unchanged at 46.932%.
- `config/units.csv` after tu_00343F40: `tu_00346AD0,c,0x346AD0-0x348540,,,` and
  `tu_00348540,c,0x348540-0x3498E0,,,` (no data columns; batch 178: no `.rodata`, all data
  extern). configure, `tools/promote.py` for each (13 functions: 10 C, 3 INCLUDE_ASM, parked
  func_00346AF0; 11 functions: 9 C, 2 INCLUDE_ASM, parked func_00348540).
- Parked files moved with `git mv` to `nonmatching/tu_00346AD0/func_00346AF0.c` and
  `nonmatching/tu_00348540/func_00348540.c`, their check line pointing at `src/`;
  `tools/check_parked.sh`: 99.6% / 93.4%, as their headers say.
- `mwcc_try.py --data` 10/10 and 9/9 MATCH; `ninja` sha1 OK at the first build: 47.194%,
  3132 functions (+19).
- `staging/tu_00346AD0.c` / `staging/tu_00348540.c` deleted (verified in the build).

### Prototypes and headers

- **func_003433F0 returns f32** (the main session's decision): tu_00342260.c's definition is
  now `f32 func_003433F0(void *p) { return func_001FA700(p); }`; `tools/harness_all.py` 99 units
  clean, its parked func_00343290 unchanged (65.1%), every parked score unchanged (164 files,
  `tools/check_parked.sh`: the only `OK MATCH` are Stage's two standalone files, as before).
- **New headers** `include/tu_00346AD0.h` (func_00346AD0 / 6AE0 / 6ED0 / 7440 / 7570 / 7600 /
  8050) and `include/tu_00348540.h` (func_003488E0 / 89A0 / 8A30 / 9590): batch 174's
  suggestion ("keep them in one header when the units come to C"). The definitions agree with
  the old local prototypes (batch 178 checked them). tu_00342260.c and StgAmbient.c dropped
  their local copies and include the headers; each unit includes its own.
- `include/tu_00342260.h` gained func_00343150 / func_003431D0 / func_00343290 /
  func_003433F0 (tu_00346AD0.c's draw uses them); tu_00346AD0.c and tu_00342260.c dropped their
  local copies.
- Every unit (`harness_all.py`) and every parked file (`check_parked.sh`, 164) unchanged after
  the moves.
- The "asm callees whose prototypes tu_00343F40.c took from register use only" of the queue
  item: those prototypes are in tu_00342260.c (batch 174's idiom 7 was found there, 343410 /
  3435A0), not tu_00343F40.c; they all agree with the definitions (batch 178) and are now the
  two headers above.

### Static callees

`tools/static_scan.py tu_00346AD0 tu_00348540`: func_00347C30 / 7C80 / 7E30 and func_00348F70
/ 9010 / 9060 / 9190 have no caller outside their unit; made `static` with
`tools/make_static.py` - both units still 10/10 and 9/9, parked scores unchanged. (Batch 178's
func_00347D90 / func_00349260 / func_003492C0 were static already.) func_00347B30 came out
`TBL` (an address use in its own file) only because a multi-line comment of the unit names it
on a continuation line; made static by hand, still 10/10.

**Tool fix: `tools/static_scan.py` now blanks every C comment before scanning** (it skipped
only lines starting with `//`, `/*` or `*`, so a function named on a comment's continuation
line - in its own file or in any other src / staging file - counted as a use). Candidates over
the default units (every C unit with parked files): 20 before, **336 after** - most of them
were held back by a mention in another unit's comment, not by a real reference.

## Step 2: the large functions of the two units

Batch 178 left nothing under 0x400 except its two parked functions (not retried); 0x348050 was
already matched by batch 178. Twin search: func_00347600 and func_00348A30 are each other's
twin (the step of the snow / rain system; no C twin elsewhere in `src/`).

| function | size | result | runs | what made it match |
|---|---|---|---|---|
| func_00347600 | 0x530 VU0 | MATCH | 5 | the four wrap bounds as locals before the loop (`x0 = d.x - h; x1 = d.x + h; z0 = ...; z1 = ...`) - their FPRs (f4 / f3 / f2 / f1) and the hoisted `y - 1200.0f` in f6; the vectors declared `w, d, v, r` (the frame: r 0x60, v 0xA0, d 0xB0, w 0xC0); `p->f28 > p->f2C` and `p->f2C > -2` (the load order of the two fields and the `slti at`) |
| func_00348A30 | 0x540 VU0 | MATCH | 2 | written from func_00347600's form; `int s;` declared before `T348Pt *p;` (s in s3, p in s2); the clamps as `x = (x > k) ? k : x;` (the store before the test and again at the join; `MIN()` gives `sltiu 0x78; beqz`), `D_0039C820[s] > 4`, `50.0f > m - p->b.y` (`c.le.s` + `bc1t`); D_0039C820 is `u32` (`sltiu`, the unsigned int -> float conversion) |
| func_00346ED0 | 0x570 VU0 | PARKED 98.8% | 9 | see below |

- **func_00346ED0** (`nonmatching/tu_00346AD0/func_00346ED0.c`): every instruction right at the
  first compile apart from the angle (0.6981317f gives 0x3F32B8C2, the original's 0x3F32B8C3 is
  0.69813174f). What is left is branch delay slots only: without a pragma the entry `b` of the
  two rand loops has a `nop` in its slot where the original copies the loop test `slti t3, s0,
  8` (the "b filled from its target" class, guide section 8); with `#pragma
  opt_returnloopdepthinstatementvalue on` (the only one of the 57 sweep settings that moves it)
  both are filled, but the ApplyMatrix loop then loses the `nop` the original has between its
  increment and its test label. The pragma is function-level (placed before each loop, only the
  last setting counted). A second sweep on top, int / enum counter, while / goto / do-while
  loops and six forms of the ApplyMatrix loop changed nothing. **Lead for a study**: the
  original has both effects at once; this pragma is the first knob found that controls the
  fill-from-target of a loop's entry `b` at all. (StgAmbient 0x2210F0, 96.2%, the same class but
  no loop: the pragma does not move it - checked, 1 run.)
- `src/tu_00348540.c` gained the declarations func_00190910 / func_001DF460 (local, as in
  tu_00346AD0.c) and `extern T348Cam *D_0058D380[]`, and includes tu_00342260.h for
  func_003433F0.
- New idiom (both functions): **a wrap test against bounds computed from a loop-invariant
  vector** - write the bounds as locals assigned before the loop; written inline
  (`p->a.x < d.x - h`) MWCC hoists them itself but numbers them after the other invariants
  (all four FPRs shifted, 77%).
