# Batch 175 (real build): tu_0025CDA0 promoted

## Summary

Step 1 done: `staging/tu_0025CDA0.c` (batch 176) promoted as a C unit - 14 of 23 C (0xB80
bytes), sha1 OK at the first build. Progress 46.517% (3093) -> 46.650% (3107 functions), 97 C
units. The file map's `.bss` row of the unit now ends at 0x5BE0E0 (sha1 OK at the first try).
Batch 176's idioms are in guide §6.

## Step 1: the promotion

- `config/units.csv` (the main session's decision): `tu_0025CDA0,c,0x25CDA0-0x260250,,,`
  between tu_00258A10 and tu_0027C110 - no data columns (the `.rodata` row 0x38BBE0-0x38BC40
  is three jump tables of the asm functions 0x25E070 / 0x25F040).
- configure, `tools/promote.py tu_0025CDA0` (23 functions, 14 C, 9 INCLUDE_ASM, the five
  parked ones), the parked files moved (`git mv`) from `staging/nonmatching/tu_0025CDA0/` to
  `nonmatching/tu_0025CDA0/` with their check line pointing at `src/`. `mwcc_try.py --data`
  14/14 MATCH; `ninja` sha1 OK at the first build; `tools/check_parked.sh
  nonmatching/tu_0025CDA0`: the five keep their scores (95.5 / 88.3 / 51.6 / 58.0 / 71.8%).
- `staging/tu_0025CDA0.c` deleted (verified in the build, no other agent running).
- No header moves: SecretsScene.c keeps its own `extern void func_X(SecretScene *)` handler
  declarations (its 0xD0 SecretScene; this unit's handlers take the 0x310 T25CScene), as batch
  176's promotion list says. The unit's local prototypes of other units' functions stay local.

### `.bss` row (file map only)

`config/file_map.csv`: `0x5BDC00-0x5BE120 tu_0025CDA0` became `0x5BDC00-0x5BE0E0 tu_0025CDA0`
plus a new row `0x5BE0E0-0x5BE120 tu_00260250` (low). Both D_005BE0E0 and D_005BE100 are used
by tu_00260250 (func_00260760, func_00261270) and tu_00352680 (func_00352740); they go to
tu_00260250, the next unit in text order (tu_00352680's own `.bss` lies at 0x614230). configure
+ `ninja`: sha1 OK, progress unchanged (configure reads only the `.text` rows).

## Step 2: what batch 176 left of the unit

| function | size | result | runs | what it took |
|---|---|---|---|---|
| func_0025E710 | 0x100 | MATCH (was 51.6%) | 1 + 1 | **func_0025CDC0 made `static`**: with a static C callee MWCC knows its registers, and the camera save block before the call keeps out of `$v0` as in the original. The plain form (as func_0025DF00) matches; one run of six other spellings (an `int` return for func_00147D70, model / buf / c locals, member-wise copy) had changed nothing before. The parked file is deleted |
| func_0025D480 | 0x200 | PARKED 88.3% (unchanged) | 2 | `&b->f90` as a pointer local (first / last), `&n` as a later web (`np = &a->f90; ... np = &n;`), the subtraction before the radius (the VU0 asm blocks are not moved by the scheduler: 81%): 80.5-88.3%. The original's numbering (&b->f90 before a->f114, &n last) is not reached |
| func_0025D030 | 0x270 | PARKED 95.5% (unchanged) | 2 | x as a later web of the parameter `a`, dz as a later web of `t` / `d` (6 forms), all 16 operand orders of the four products: none beats 95.5% (x / s and co / dz keep their swapped FPRs) |
| func_0025E8B0 | 0x4B0 | MATCH | 7 | template from the first draft (scratch only). What it took: the key pick `if (k) key = *k; else t25c_kcpy(&key, &D_005BDC00);` (struct copy in one arm, member copy in the other: 90 -> 94%); the animation test as an inline `t25c_anm(&s->f50, s->t2)` (its t is loaded before the u32 -> float conversion and again for the call: 95.6%); **func_0025CF00 made `static`** and the hands position's fallback `vu0CopyVector(&pos, &c->f40)` (the original copies through `$a3`, the 4th argument of the func_0025CF00 call before it: `daddu v0, a3; lq; sq` - `pos = c->f40` gives `lq 0x40(s2)`); case 0's flag byte read into a local before the SPR store, `s->f45 = 1; sp = 0.0f; e = D_00378000[ch]; SPR(int, 0xD60) = 0; if (e)` (the store lands in the branch's delay slot; a volatile read matched as well). The switch on s->step: cases 0..3 in source order (chain 3, 2, 1, 0), case 0 increments the step twice |

func_0025ED70 and func_0025FFA0 were not retried here (FFA0 does not move with func_0025FEB0
static; ED70's open point is MWCC's unroll limit).
