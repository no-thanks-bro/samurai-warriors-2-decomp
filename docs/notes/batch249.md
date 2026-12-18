# Batch 249 (real build): promote the units of batches 250 and 252

## Summary

Queue item 249, in the item's order (a commit after each promotion).

- **tu_00104290** (0x104290-0x106300, the file map's rows tu_00104290 / tu_00104560 /
  tu_00104F90 / tu_00105100 as one row): 57/57 C, sha1 OK at the first build.

## Promotion 1: tu_00104290

- `config/units.csv`: `tu_00104290,c,0x104290-0x106300,,,` after tu_00103060 (data columns
  empty). `config/file_map.csv`: the four `.text` rows joined into one row tu_00104290 (57
  funcs, the evidence column says why); the `.bss` row `unknown_0043FC10` (0x43FC10-0x46FC20)
  renamed `tu_00104290` as its likely owner, nothing else (the data stays extern: `.bss` from C
  is not solved). `config/functions.csv`: tu_name of the 57 functions is tu_00104290.
- configure + `tools/promote.py tu_00104290`: 57/57 C, `--data` 57/57, no `LABELS:`; `ninja`
  sha1 OK at the first build. The eight statics of the promotion list were already static in
  the staging file. `tools/static_scan.py tu_00104290` (staging file deleted first) lists
  func_00105BE0 / func_00105EE0 - they stay global (batch 250's idiom 10: static, their
  callers fall to 12.8% / 73.7%).
- The file includes only `common.h` / `macros.h` as written (the header questions come after
  the four promotions, see "Prototypes").

## Promotion 2: tu_00106300

- `config/units.csv`: `tu_00106300,c,0x106300-0x106C80,0x3747B0-0x3747F0,0x35D6B0-0x35D6F8,`
  after tu_00104290 (the decision: the border 0x106300 stands, the row tu_00106C10_gs split
  at 0x106C80, the unit drops `_cdvd_dma`). `config/file_map.csv`: the `.text` row
  tu_00106300_cdvd_dma became tu_00106300 0x106300-0x106C80 (13 funcs); the rest of
  tu_00106C10_gs is the row tu_00106C80 0x106C80-0x106E30 (joined in promotion 3); the data
  rows of the old name renamed (`.rodata` 0x3747B0-0x3747F0, `.bss` 0x46FC20-0x46FC30), the
  `.data` row 0x35D6B0-0x35D6FC split at 0x35D6F8 (D_0035D6F8 is gcclib_00107928's / 0x10B320's,
  a row `gcclib_00107928` of its own). `config/functions.csv`: tu_name tu_00106300 for the 13,
  tu_00106C80 for 0x106C80 / 0x106D10 / 0x106D50.
- configure + `tools/promote.py tu_00106300`: 13/13, `--data` OK (`.data` 0x48 @0x35D6B0,
  `.rodata` 0x17 @0x3747B0, 0x1F @0x3747D0). **The first build failed 16 bytes long**: the
  module table (func_00106820's local initializer, from C) ends at 0x35D6F8, and every
  following object's `.data` was aligned to 16 - GNU as (mips-linux) gives each object's
  `.data` an alignment of 16 that `.align` cannot lower, both the empty `.data` of the asm text
  units (tu_00106C80.s.o ...) and the chunk data_0035D6F8 itself (its `.align 3` was no use).
  Fixed in `configure.py` (`docs/build.md` "fixups" item 4): a `.data` chunk at an address
  that is not 16-aligned is assembled into the section `.data.chunk` and the linker script
  names only that section; the linker script no longer lists the empty `.data` of the 151 asm
  text units (/DISCARD/ takes them); `objects_from_ld_script` reads section names with dots.
  sha1 OK after that, with the data from C as decided (no fallback needed).
- Linkage: `tools/static_scan.py tu_00106300` (staging file deleted first) listed the six of the
  promotion list - func_00106300, func_00106670, func_001067B0, func_00106820, func_001069C0,
  func_00106A90 - `tools/make_static.py` made them static; 13/13 and sha1 OK.

## Promotion 3: tu_00106C80

- `config/units.csv`: `tu_00106C80,c,0x106C80-0x107928,,,` after tu_00106300 (no data).
  `config/file_map.csv`: the rows tu_00106C80 (0x106C80-0x106E30, the rest of tu_00106C10_gs),
  tu_00106E30 and tu_00107830 joined into one row tu_00106C80 0x106C80-0x107928 (19 funcs; ends
  at the compiler switch to gcclib_00107928); `config/functions.csv`: tu_name tu_00106C80 for
  the 19.
- configure + `tools/promote.py tu_00106C80`: 19/19, `--data` clean; `ninja` sha1 OK at the
  first build. `tools/static_scan.py tu_00106C80` (staging file deleted first): func_00106E30,
  func_00107310, func_001074F0, func_00107650 (batch 252's list) - made static, 19/19 and
  sha1 OK.
- The file includes only `common.h` as written (header questions: "Prototypes" below).

## Promotion 4: tu_0030B0B0

- `config/units.csv`: `tu_0030B0B0,c,0x30B0B0-0x30BFF0,,,` between tu_00300360 and tu_0030BFF0
  (no data). `config/file_map.csv`: the row keeps its range, the evidence column now names
  batch 252's boundary section; `config/functions.csv` already had the tu_name.
- configure + `tools/promote.py tu_0030B0B0`: 14/14, `--data` clean; `ninja` sha1 OK at the
  first build. `tools/static_scan.py tu_0030B0B0` (staging file deleted first): no candidate
  (every function has callers in other units).
