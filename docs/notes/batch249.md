# Batch 249 (real build): promote the units of batches 250 and 252

## Summary

Queue item 249, in the item's order (a commit after each promotion).

- **tu_00104290** (0x104290-0x106300, the file map's rows tu_00104290 / tu_00104560 /
  tu_00104F90 / tu_00105100 as one row): 57/57 C, sha1 OK at the first build.
- **tu_00106300** (0x106300-0x106C80): 13/13, `.rodata` / `.data` from C - needed two
  `configure.py` fixups (a `.data` range ending at a non-16-aligned address; see promotion 2).
- **tu_00106C80** (0x106C80-0x107928, three rows joined): 19/19.
- **tu_0030B0B0** (0x30B0B0-0x30BFF0): 14/14.
- Header step (the decision's last bullet): `include/tu_00104290.h` shared by tu_00104290.c and
  tu_00106300.c; types.h's `TexInfo` completed, three prototypes widened to `u64`; both new
  units include types.h. Every unit and parked score unchanged.
- 103 functions added to the build (57 + 13 + 19 + 14), 0 parked. Nothing of "as budget
  allows" was started: a power cut stopped the session during the header commit; it was
  resumed only to finish that step (the main session: no new large functions).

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

## Prototypes and the shared packet header (the item's last decision)

Every step checked with `tools/harness_all.py` (171 units, bad 0) and `tools/check_parked.sh`
(232 files, output identical to the run before the step); `ninja` sha1 OK at the end.

1. **types.h widths**: `u64 func_00104B00` / `u64 func_00104E20` (were `int`), `u64
   func_00107000(u64 a, u64 b)` (was `int, int`); PartsSugo6.c's local `func_00104B70` /
   `func_00104D50` return `u64` (were `int`), ModelSugo6.c's `func_00104DB0` returns `u64` (was
   `void`). Four callers kept the results in `int` locals and changed with the u64 returns
   (PartsSugo6 func_0028D130 59.5%, SceneChapterTitle func_00355230 95.6%, SceneCharaSel
   func_002A9410 96.9%, cmnparts func_001B0E20 96.8%); with those locals `u64` all four match
   again - kept (the locals hold TEX0 words).
2. **effect.c keeps its `u64 func_001072F0(void *t)`**: the definition returns `int`, but with
   `int` effect.c's func_001D2970 falls to 93.9% (the original's code treats the result as
   64-bit there and as int in func_001D1480's block-scope view). Its `int func_001072D0(void *t)`
   agrees already.
3. **TexInfo** (types.h) is now the full TIM2 picture header (0x30 bytes, the short field names of
   batch 250's T104Tim; `w` / `h` stay). tu_00104290.c (`typedef TexInfo T104Tim;`) and
   tu_00106C80.c (`typedef TexInfo T106Pic;`, Sony's field names renamed to the short ones)
   **include types.h now**. In tu_00106C80.c the five functions types.h declares with `void *`
   (func_001072C0, func_00107790, func_001077D0, func_001077F0, func_00107830) take `void *tim`
   (FlagModel.c and others pass struct pointers, so a `u8 *` in types.h would not compile; the
   two bodies that do arithmetic cast `(u8 *)tim` - same code). tu_00104290.c dropped its local
   `void *func_001072C0(void *)`.
4. **include/tu_00104290.h** (new): `T104Node` / `T104Ot` / `T104Fill`, `D_0043FC10` /
   `D_0046FC10`, func_00104290 / 0x104320 / 0x104380 and the alloc inline `t104_get`.
   tu_00106300.c includes it and dropped `T106Ot` / `T106Pk` / `T106Fill`, its externs, its two
   prototypes and its own alloc inline `t106_alloc` - with `t104_get` its ordering-table set-up
   still matches (13/13; two casts `(T104Node *)&ot[i]` where a head is linked as a node).
   tu_00104290.c 57/57, tu_00106300.c 13/13.
5. tu_0030B0B0: types.h's five lines (func_0030B380 / 0x30B420 / 0x30B500 / 0x30B610 /
   0x30B810) agree with the definitions (the unit includes types.h). The other prototypes of the
   unit stay local in their callers (they disagree in pointer / width types: sc_ctrl.c
   `ScPt8 *`, tu_00245B90.c `T245XZ *`, SceneTitle.c `int b` for func_0030B220, four units
   `char *s` for func_0030B750, tu_0023C8C0.c `int m, int n` for func_0030BC00) - not part of the
   decision; a candidate for a later header step.

After a power cut during the commit of this step: `configure.py --clean` + `ninja` sha1 OK,
`tools/harness_all.py` 171 units bad 0, `tools/check_parked.sh` identical to the baseline (232
files, OK 232, MATCH 2) - the step committed as it was.

## What remains

- In the four new units: nothing (103/103 C, nothing parked).
- Item 3 ("as budget allows") was not started. The smallest untried functions in C units
  (`tools/untried.py --list --max 0x900`): MiniMap 0x21ABF0 (0x410), PartsSugo6 0x299220
  (0x430) and 0x2916A0 (0x4B0 - it inlines ps_badge and reads D_0039C140, whose
  `config/symbol_addrs.txt` line can go once it is C), tu_002691D0 0x2691D0 (0x4D0), ModelSugo6
  0x2E6990 (0x510; the unit's last asm function), effect 0x1D0F10 (0x570).

## For the next review

- **configure.py changed** (promotion 2, `docs/build.md` fixups item 4): a `.data` chunk at a
  non-16-aligned address gets the section `.data.chunk`, and the linker script no longer lists
  the empty `.data` of asm text units. Any later C `.data` range that ends off 16 relies on it.
- File map: `.data` 0x35D6F8-0x35D6FC is a row `gcclib_00107928` now (D_0035D6F8, GCC library
  data); the `.bss` row 0x43FC10-0x46FC20 is named tu_00104290 (likely owner, still extern).
- tu_0030B0B0's other prototypes stay local in nine callers with differing pointer / width
  types (header candidate, see step 5 above); effect.c keeps its `u64` view of func_001072F0.
- The many local copies of tu_00104290's GIF-tag / packet functions (MiniMap.c, tu_001B5390.c,
  tu_001FEBA0.c, tu_00250FD0.c, tu_002691D0.c, im_manager.c, ...) could move into
  `include/tu_00104290.h` in a later header step (not part of this item).
