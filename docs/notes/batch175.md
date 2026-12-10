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
