# Functions that own data (guide §5 before batch 275)

Reference file of the guide: rodata ranges, literals, jump tables, data defined in C. Unchanged text; search it.

Old section numbers (`guide §N`, `section N` in notes, tools and this text) point here:
§0–§3, §8, §9 = the core `docs/decomp_guide.md` (long form: `docs/guide/procedure.md`);
§4 = `docs/guide/conventions.md` + `docs/guide/headers.md`; §5 = `docs/guide/data.md`;
§6 = `docs/guide/idioms.md` (by symptom: `docs/guide/index.md`); §7 = `docs/guide/vu0.md`.

---

## 5. Functions that own data

What MWCC emits as data for a function (verified with this compiler and these flags):

| C construct | where MWCC puts it | what to do |
| --- | --- | --- |
| `switch` compiled to a jump table | `.rodata`, 16-aligned, its own section, before the function's code | give the unit a rodata range (below) |
| string literal (any length) | `.rodata` (`-str readonly`), one section per literal (aligned 16 if >= 16 bytes, else 8; 4 for <= 4), before the function | rodata range, or an extern (below) |
| float constant | immediate (`lui`+`mtc1`), no data | nothing |
| `static`/global variable | `.data`/`.sdata` (<= 8 bytes)/`.bss`/`.sbss` | keep it in asm: declare it `extern` with its `D_` name |
| `static const` table | `.rodata`, 16-aligned | rodata range, or keep as extern |

**Rodata range.** The C object can provide a contiguous piece of `.rodata`:

1. `tools/dk.sh python3 tools/rodata_range.py <unit>` (after writing the C; or with
   `--also func_X` before; for a staging file whose unit is not in `config/units.csv` yet:
   `tools/dk.sh python3 tools/rodata_range.py --staging staging/<Unit>.c` - the `//@` tags are
   the C functions, the text range comes from the unit's `file_map.csv` row; batch 81). Items
   outside the unit's `.rodata` row(s) of `file_map.csv` (splat labels of a folded offset into
   another unit's table, e.g. `%lo(D_00388EC0 + 0x444)` = D_00389304) are listed and do not
   decide the range (batch 81); since batch 89 the range also ends at the first item after its
   start that another unit uses (the same folded labels inside a wide file-map row: StatePreBattle
   now gets 0x37C0A0-0x37C150, was 0x37C0A0-0x389358). It prints e.g. `rodata 0x37B710-0x37B730` and checks each
   item inside: `ok` = used only by this unit's C functions, or a jump table of exactly
   one asm function of the unit; `INCLUDE` = needs an `INCLUDE_RODATA` line; `SHARED` = used by
   other units too - keep it out of the range (use an extern for it in C). Items your C
   uses that other units use too (a shared table reached through an extern) are listed
   as `keep it an extern` and do not decide the range.
2. Put the range into the `rodata` column of the unit's line in `config/units.csv`.
3. `tools/dk.sh ninja` (re-runs configure.py). Data of the unit's *asm* functions that lies
   inside the range is moved into their `INCLUDE_ASM` files by splat and copied by
   mwccgap, so it stays in place - **jump tables only** (verified: `tu_001F6F20`). Other
   data (floats, tables), and items no single function owns, get their own
   `asm/nonmatchings/<unit>/D_XXXXXXXX.s` and need
   `INCLUDE_RODATA("asm/nonmatchings/<unit>", D_XXXXXXXX);` at their address position in
   the C file (else the link fails with `undefined reference to D_XXXXXXXX`). **Works**
   (StgTexture.c: the float pair `D_0037BB08` of the asm `func_001FCFA0`, line placed just
   above that function's `INCLUDE_ASM` line, between the C literal at 0x37BAF8 and the C
   jump table at 0x37BB10).

**INCLUDE_RODATA for a table the C reads** (batch 123, tu_001F6F20: the id tables D_0037B690 /
6E0 / 700 of three C functions, between two C jump tables). The table is game data, so the C
does not define it; an `INCLUDE_RODATA` line at its address position (just above the first C
function that reads it) places it. mwccgap replaces that line by `const unsigned char
D_X[size] = {0, ...};` before MWCC runs, so the C's extern must have a compatible type:
`extern const u8 D_0037B690[];` and the reads go through a cast,
`((const int *)D_0037B690)[k]` (the unit's macro `T1F6_IDS`) - an `extern int D_X[17]` would
conflict with the replacement. Same code as the int extern (harness 40/40, sha1 OK at the first
build). splat writes `asm/nonmatchings/<unit>/D_X.s` for such an item by itself.

**A local array initializer inside a `static inline` (batch 241, PartsSugo6 func_002962F0).**
`u8 t[5] = {0, 2, 3, 4, 1};` in an inline makes ONE anonymous .sdata template, shared by every
call of the inline (each call copies it into its own stack slot with the `lb / sb / bgtz` loop);
the same lines written out twice make two templates. MWCC emits the template where the inline
is *defined*, in file order with the other functions' templates: PartsSugo6's ps_badge had to
stand before func_002948C0 (whose five templates follow it at 0x39C148), else the build put it
after them (sha1 FAIL at the first `%gp_rel` user). When an asm function still reads such a
template by its splat name (func_002916A0 reads D_0039C140 - it inlines the same helper), the
label is gone once the unit's range covers it (`undefined reference`): list it in
`config/symbol_addrs.txt` (`D_0039C140 = 0x39C140;`) and configure.py's
add_unlinked_data_refs gives it an absolute entry in `build/undefined_syms_auto.txt` (opt-in,
only names listed there). The same for a C table that an asm function of the unit still
reads (batch 251, the join of tu_00211A80 into tu_00210B60): the table is a **global** `const u8
D_0037BCF0[10][2]` at file scope (a `static const` is emitted too, but its local name does not
resolve the asm's reference), the asm links to it by name, and its folded label `D_0037BCF1` (= `[0][1]`) is a `config/symbol_addrs.txt`
line; MWCC put the file-scope object before func_00211270's jump table, as the original has it.

**`--data` checks contents, not spacing.** It compares each item with the bytes at the address
the original code uses, but not where the linker will put it. ObjAction's two function-local
`static const u8 t[4] = {0,1,2,3}` tables were `data OK`, yet the build packed them 4 bytes
apart where the original has them 8 apart (4 zero bytes after each): the build failed 16 bytes
short. `t[5] = {0,1,2,3,0}` (the code reads index 4 too) gave the original layout. When
`ninja` fails right after a rodata range is set, compare the built bytes of the range with
the original before suspecting code. Since batch 255 `--data` prints a `layout` line that
shows such a spacing error before the build (section 2, step 3: how to read it). A harness-only fix with a function-local `static const`
table that lies OUTSIDE the unit's rodata range (ObjAction 0x2BA400: `D_0038DDB0[16]`, the
range is 0x38E360-0x38E37C) would add those bytes to the C object: make it an extern of the
splat label instead. When the code indexes `t[a0 - 1]`, splat's label is the folded one
(`extern const u8 D_0038DDAF[]; ... D_0038DDAF[a0]`, same code; there is no `D_0038DDB0`
symbol to link against).

`rodata_range.py` lists a splat label inside an extern table (e.g. `D_0038DDDC`, made by a
folded `%lo(D_0038DDC0+0x1C)`) as an item of the C and widens the range to it: drop it.
It also extends the last item to the next splat label (ObjAction: up to 0x38E380, over a
`""` the C does not emit); end the range where the C's last item ends (0x38E37C there).

`rodata_range.py` leaves out items the C file declares `extern` (a table kept in asm, or a
literal reached through its `D_` name): they never decide the range. A literal that is
`SHARED` between a C and an asm function of the unit (ModelManager's "ModelManager.c", also
used by the VU0 function 0x1C4330) is passed as `extern char D_00377E60[];` - then the unit
may need no range at all.

A 13-byte literal at the end of a range: end the range at the next 16-byte boundary (HorseModel
0x38F580-0x38F590, im_manager 0x37BE30-0x37BEA0: jump table + "im_manager.c"; both build OK).

Examples in the tree: `tu_001F6F20` (jump table of `func_001F90B0` from C, plus the jump
table of the asm function at 0x1F925C migrated in the same range), `StateDemo` (literal +
26-entry jump table), `Bullet`, `HorseModel` (one literal each), and **`file`**: an all-C
unit that also *defines* its variables - `char *D_0035D6A0[4]` (.data 0x35D6A0-0x35D6B0)
and `char *D_0039BF04` (.sdata 0x39BF04-0x39BF08) - so the C object provides its .rodata
0x3746F0-0x3747B0 including the literals those initialisers point to (MWCC emits
initialiser literals first, then the functions' literals in order of first use, equal
literals merged).

**Defining variables in C** (`data`/`sdata` columns): works when every item in the range
is defined in the C file, in address order (verified for `file`). The variable keeps its
`D_` name so asm elsewhere still links to it. **A variable whose initial value is 0** goes to
`.sbss` / `.bss` (`u32 D_0039BF70 = 0;` - `--data` says `data bss`): wrap the definitions in
`#pragma explicit_zero_data on` ... `#pragma explicit_zero_data reset` and the zeros stay in
`.sdata` / `.data` at their place (batch 255, tu_0015FFD0's `.sdata` 0x39BF70-0x39BF78: a u32 and
three u8, three of them 0 - `data OK`, `layout .sdata OK 4 items`, sha1 OK). Initialisers of a
struct table can be written by a script from the asm data file (floats in the shortest decimal
form that gives the same word; batch 255, tu_00221B50's seven trail definitions).

**String used by several functions, or a mixed C/asm unit you do not want to give a
range:** reference the existing data instead of a literal:
`extern const char D_00377D40[];  /* "Bullet.c" */` and pass `D_00377D40`. The code bytes
are the same (both are `lui`/`addiu` of the address).

**Not solved yet:**
- `.data`/`.sdata` in a unit that still has asm functions using data in the same range:
  mwccgap has no INCLUDE_DATA, so such data cannot come from the C object. Keep
  variables as externs until the unit's users of that range are all C.
- `.sbss`/`.bss` from C are not supported (cc.py refuses them; splat config has one
  sbss and one bss block). Two known obstacles: MWCC gives each variable its own section
  with natural alignment while the original spaces two `u8` 4 bytes apart
  (StateInitialize.c 0x39C47C/0x39C480), and it emits a unit's .bss sections in reverse
  declaration order (HorseModel.c). Keep them as externs (`extern u8 D_0039C47C;`).
- `INCLUDE_RODATA` of a splat item holding *strings* fails in mwccgap ("Unexpected entry in
  .rodata section" on splat's `/* hex */` comment line; floats/words work), and an asm item
  that follows a C literal is placed by its `.align 2`, not at the original 8-aligned address.
  For literals inside a range, make every user C and let the C object emit them (saveload:
  "%s\n%s" was shared with two asm functions; decompiling both solved it; SceneTitle, batch 58:
  the two strings of func_0029FB00 blocked func_0029DB30's jump table until 0x29FB00 was C).
  **Short strings spaced 8 apart (batch 213, tu_00310490):** define each as an 8-byte const array at its place in the source order, `const char D_00398650[8] = "'";` - MWCC gives it an 8-aligned `.rodata` section (not `.sdata`; the global name stays), where a 1-4 byte literal gets a 4-aligned one. A const word table can be defined with its values the same way (`const T313Glyph D_003985F0[6] = {...};`, 16-aligned). MWCC refuses a `const char[8]` for a `char *` parameter ("illegal implicit conversion"): cast `(char *)D_X` at the call (same code). That made tu_00310490's `.rodata` one range across a glyph table and four strings (sha1 OK at the first build). The same for a string an asm function of the unit reads by name (batch 257, PartsSugo6: `const char D_0038D2D0[8] = "%d";` just above func_00298590's `INCLUDE_ASM` line, the asm links to the global; with "%4d" defined the same way the range could grow over func_00299220's jump table at 0x38D2E0; a parked file's `extern char D_X[];` then goes, its calls cast). Such a string needs `D_X = 0xADDR; // force_not_migration:True` in `config/symbol_addrs.txt`: else splat moves an item that one asm function alone uses into that function's INCLUDE_ASM file, and mwccgap refuses the string there ("Unexpected entry in .rodata section", the build stops).
- A literal that the original shares between a C function and an asm function of the
  same unit (MWCC pools equal strings per file) would be emitted twice: use the extern.
