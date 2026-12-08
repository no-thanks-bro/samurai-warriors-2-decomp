# Batch 129 (real build): tu_001E2F60 widened and group A merged; tu_002BBF00's large functions

Queue item 129. Written as the batch goes; the summary is updated at each commit.

## Summary

- **Item 1 (merge)**: tu_001E2F60 is **0x1E2F60-0x1EA370** now (the old file-map row tu_001EA080
  merged in, batch 130's boundary finding as the main session confirmed it). The widening alone
  first: sha1 OK and the same progress (32.039%, 2077 functions). Then the 41 matching staging
  functions of batch 130 (0x1C30 bytes) through `tools/promote.py`: **sha1 OK at the first
  build**, progress 32.039% -> **32.365%** (2077 -> 2118 functions); the unit is 42 / 73 C.
  `staging/tu_001E2F60.c` deleted; its six parked files moved to `nonmatching/tu_001E2F60/`.
- **Item 2 (tu_002BBF00's large functions)**: see section 2.

## 1. The merge (item 1)

**Rows (the widening alone, first build).**
- `config/units.csv`: `tu_001E2F60,c,0x1E2F60-0x1EA080,,,` -> `tu_001E2F60,c,0x1E2F60-0x1EA370,,,`.
- `config/file_map.csv` `.text`: the rows tu_001E2F60 (0x1E2F60-0x1EA080) and tu_001EA080
  (0x1EA080-0x1EA370) joined into one row `0x001E2F60,0x001EA370,...,tu_001E2F60` (73 funcs).
- `config/file_map.csv` `.data`: `0x00369060,0x003690F0,...,tu_001E2F60` (the old row plus the
  handler tables D_00369090 / D_003690D0 of the old row tu_001EA080), and **a row of its own for
  D_003690F0**: `0x003690F0,0x00369110,.data,mwcc,unknown,low,...` - read by StateConfig.c and
  PartsSugo6.c, owner not decided (main session's decision; the name `unknown` is only a marker,
  no tool reads the `.data` rows' names). It stays in the data asm.
- `config/functions.csv`: tu_name of func_001EA080 / EA2D0 / EA320 set to tu_001E2F60.
- `src/tu_001E2F60.c` got three `INCLUDE_ASM` lines for them; `configure.py` wrote their `.s`
  into `asm/nonmatchings/tu_001E2F60/` and dropped `asm/tu_001EA080.s`. `ninja`: sha1 OK,
  progress 32.039% / 2077 (unchanged).

**The code.** src was turned back into the skeleton (func_001E8B70's body -> its `INCLUDE_ASM`
line; the staging file has the same body) and `tools/dk.sh python3 tools/promote.py
tu_001E2F60` wrote the unit from the staging file (73 functions in the skeleton's order, 42 C,
31 `INCLUDE_ASM`, 7 of them parked with a NON-MATCHING comment). func_001E2FB0 / func_001E3010
are `static` (as the staging file had them). The file's header comment now says where things
are. Harness `--data` 42 / 42 MATCH, no data items; `ninja` sha1 OK at the first build.

**Parked files.** `staging/nonmatching/tu_001E2F60/*.c` (six) -> `nonmatching/tu_001E2F60/`, the
re-run lines changed to `src/tu_001E2F60.c`. `tools/check_parked.sh`: 113 files, all OK after one
repair - **func_001E3580.c (batch 69) was BROKEN** (it defined its own `E2Link` / `E2Obj` /
`extern E2Rec38 D_00582670[]`, which the unit now has with other layouts). Repaired: it uses the
unit's E2Link / E2Obj and `u8 D_00582670[]`, keeps `E2Rec38` only as a cast view, and reads the
part pointer as `((E2Part *)l->f8)->f14` (E2Link.f8 is an int in the unit) - still 84.4%, as its
header. The batch 130 files score as their headers (39D0 99.1%, 4150 85.4%, 4370 70.8%, 4730
95.1%, 6640 89.9%); func_001E6A60 scores 95.9% against src (its header's 100% needs
func_001E6640's C above it - as the header says; both stay `INCLUDE_ASM`).

**Guide.** §6 got the block "tu_001E2F60 group A ... (batch 130 staging, merged in batch 129)"
with batch 130's idioms.
