# Decompiling functions — the procedure

For an agent that has to turn a batch of functions of one unit into matching C.
Everything runs in the toolchain container through `tools/dk.sh` (Git Bash) or
`.\tools\dk.ps1` (PowerShell). How the build works inside: `docs/build.md`.
Compiler facts: `docs/compiler.md`. Unit map: `docs/segments.md`, `config/file_map.csv`,
`config/functions.csv`.

## 0. Once per checkout

```sh
tools/dk.sh --build                                  # toolchain image (pinned tools, incl. mwccgap)
.venv/Scripts/python tools/extract_iso.py "Samurai Warriors 2 (USA).iso" disc
tools/fetch_compilers.sh mwcps2-3.0.1b210-060308     # the one compiler the build uses
tools/dk.sh python3 configure.py                     # splat split + build.ninja   (~30 s)
tools/dk.sh ninja                                    # must end with the OK line  (~11-14 s)
```

The gate for everything below is this line from `tools/dk.sh ninja`:

```
OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches disc/SLUS_214.62 (2739504 bytes)
```

## 1. Pick the work

- Units and their functions: `config/file_map.csv` (`.text` rows), `config/functions.csv`
  (`tu_name`, `size`, `class`). Only `class = mwcc` functions count; GCC library code
  (`gcc`) and hand-written asm (`asm`) stay assembly.
- Good starting points: small integer-only functions with few calls
  (`docs/segments.md`, "First-target candidates"). Work through one unit at a time:
  decompiling a unit's functions together lets you share its types and statics.
- See a function: `tools/dk.sh python3 tools/funcasm.py 0x1F90B0 --refs`
  (address or name). Every line carries its address; branch targets are labels named
  after their address (`.L001F910C`); line ends note the section of each data symbol and
  the address of renamed symbols, raw `OFF($gp)` and unpaired `lui` constants (`--raw`
  turns the notes off). `--refs` lists the symbols used and which are gp-relative.
  `--path` prints only the file.
- Who else uses a symbol (static or global?): `tools/dk.sh python3 tools/refs.py D_0043F460`
  (or an address) - functions grouped by unit.

## 2. Make the unit a C unit (first function of a unit only)

1. Add one line to `config/units.csv`: `name,c,text,,,` with `name` = the `file_map.csv`
   name without `.c` (`StateInitialize.c` -> `StateInitialize`, `tu_001F6F20` stays) and
   `text` = that unit's `.text` range from `file_map.csv`, e.g.
   `StateInitialize,c,0x161110-0x161620,,,`.
2. `tools/dk.sh python3 configure.py`. splat creates `src/<name>.c` holding one
   `INCLUDE_ASM("asm/nonmatchings/<name>", func_XXXXXXXX);` line per function, and the
   per-function asm in `asm/nonmatchings/<name>/`. Build: `tools/dk.sh ninja` -> OK.
   (Nothing is decompiled yet; mwccgap puts the assembled functions into the MWCC
   object, so the output is unchanged.) `src/<name>.c` is ours: commit it.

## 3. The loop for one function

1. **Draft:** `tools/dk.sh python3 tools/m2c.py 0x1F90B0 --ctx`
   (m2c `mipsee-mwcc-c`; `--ctx` feeds it the unit's C file for types and prototypes;
   extra m2c options after `--`, e.g. `-- --valid-syntax`). Known m2c gaps:
   - it assumes o32: arguments 5-8 (EE EABI: `$t0`-`$t3`) are missing from calls and
     signatures; m2c.py renames reads of unset `$t0`-`$t3` to `arg4`..`arg7` (add them
     to the parameter list), outgoing arguments 5-8 of calls you read from the asm;
   - VU0 macro ops, `lqc2/sqc2`, `min.s/max.s`, `vsqrt` stay as
     `M2C_ERROR(unknown instruction ...)`; the EE accumulator ops (`mula.s`, `madd.s` ...)
     are rewritten with `$f31` as ACC so the arithmetic shows;
   - `Read from unset register $tN` after a call: a value kept in a temp register
     across the call; use the variable from before the call.
2. **Write the C in place**: replace the function's `INCLUDE_ASM(...)` line in
   `src/<unit>.c` with the function, and put a tag line right above it:
   `//@ func_001F90B0 0x1f90b0` (the harness reads these).
3. **Compare** (about 1.5 s per run):
   ```sh
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_001F90B0          # MATCH / n bad
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_001F90B0 --short  # only differing lines
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_001F90B0 --diff   # whole side by side
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c --data                    # every //@ function + its data
   ```
   The harness compiles the file exactly as the build does (compiler and flags from
   `config/compiler.txt`, `-I` the source's directory and `include/`), takes the
   function's bytes and compares them with the game, masking relocated fields. `MATCH*` =
   matches but one symbol would need two addresses (usually a wrong extern) - fix it.
   **The code comparison never looks at data**: a wrong string literal still says MATCH.
   `--data` compares every data item of the object (literals, jump tables, defined
   variables) with the game's bytes at the address the original code uses for it
   (`data OK` / `DIFF` with both byte strings / `??` = address unknown) and makes the exit
   code non-zero on a DIFF. Several C variants of one function may share an address in a
   scratch file: one run tries them all.
4. **Full build:** `tools/dk.sh ninja` -> the OK line. If it fails:
   - `cc.py: the compiled C emits data in .rodata ...` -> the function owns data, see
     section 5;
   - link error `undefined reference to D_XXXXXXXX` -> the address you used is not a
     symbol in the asm (e.g. the middle of a struct): use the containing symbol plus an
     offset, or add `D_XXXXXXXX = 0xXXXXXXXX;` to `config/symbol_addrs.txt` (the next
     `ninja` re-runs configure.py);
   - `FAIL ... first difference at ... nearest symbol ...` -> the symbol named is where
     the bytes start to differ; usually a function in your unit that does not match yet,
     or data placed at a wrong address.
5. **Progress:** `tools/dk.sh ninja progress` (headline % + table of C units).

### Done = all three

- [ ] `mwcc_try.py src/<unit>.c --data` says `MATCH` for the function and no `data DIFF`
- [ ] `tools/dk.sh ninja` prints the OK line
- [ ] `tools/dk.sh ninja progress` counts the function (it counts every function of a C
      unit that is not an `INCLUDE_ASM` line)

Then commit `src/`, `include/`, `config/` changes together, in small commits.

## 4. Conventions

**Files.** One C file per unit: `src/<unit>.c` (name from `file_map.csv`, see section 2).
Shared declarations go to `include/`:

| file | what |
| --- | --- |
| `include/common.h` | base types (`u8`..`u64`, `s8`..`s64`, `f32`), `NULL`, `INCLUDE_ASM` macros. Every C file starts with `#include "common.h"` |
| `include/macros.h` | `MIN`/`MAX`, `SCE_GS_SET_RGBAQ/UV/XYZ` |
| `include/linkdata.h` | file.c's public interface: `LinkEntry`, `LinkHeader`, `FileState` + `D_0043F460`, the LINKDATA loader `func_001026A0` (125 calls), `func_00102850`, `func_00102E90` |
| `include/<unit>.h` | a unit's public types and prototypes, once another C file needs them (named after the unit that *defines* them, like `linkdata.h` for file.c - pick a descriptive name) |
| `include/types.h` | structs used by several units before their owner is known (create when first needed) |

The rule: a declaration lives in the C file that uses it while only that file uses it
(unit-private: `static` functions, the unit's own structs, externs only it needs). As soon
as a second C file needs the same type, prototype or extern, move it to the header of the
unit that defines the object/function (or `types.h` if unknown) and include that header
in both - never two copies of one declaration (MWCC rejects conflicting ones, and a copy
with a different size silently changes gp-relative access). Never put game data or asm
under `include/` or `src/`; only our own C.

**File names in strings.** `__FILE__` is the basename, but for a C unit that still has
`INCLUDE_ASM` lines mwccgap compiles a temporary copy (`src/tmpXXXX.c`), so `__FILE__`
would be wrong there: write the name and line as literals (`"file.c", 61`), as the
matched units do.

**Types.** MWCC PS2: `int` 4, `long` **8**, `long long` 8, pointer 4, `short` 2, `enum` 4
bytes; plain `char` is signed. `u64`/`s64` are `long`.

**Names.** Unknown functions are `func_XXXXXXXX`, data `D_XXXXXXXX`, jump tables
`jtbl_XXXXXXXX` (upper-case hex, the address). To give something a real name, add
`RealName = 0xADDR; // type:func` (or without `type:func` for data) to
`config/symbol_addrs.txt`, re-run configure.py (the next `ninja` does it by itself),
and rename it in every C file that uses it (`grep -rn func_XXXXXXXX src include`).
Names found by the segment map are copied in with
`.venv/Scripts/python -I tools/import_names.py` (between markers at the end of the file).
Keep the `//@` tag line in sync with the name.

**Externs and gp-relative access.** MWCC accesses an `extern` object with
`%gp_rel` (one instruction, `$gp`) if its declared size is **8 bytes or less**, and with
`lui`+`%lo` otherwise. So every extern must have the right size:

```c
extern s32 D_0039C5A0;          /* 4 bytes  -> gp-relative (asm shows %gp_rel(D_0039C5A0)) */
extern Big_597ab0 D_00597AB0;   /* 64 bytes -> lui/addiu  (asm shows %hi/%lo)            */
extern u8 D_005C1280[16];       /* size unknown but > 8: give it a size > 8               */
```

`tools/funcasm.py ADDR --refs` marks which symbols the original reads gp-relative.
A struct declared too small silently turns an absolute access into a gp-relative one
(mwcc_try then shows a mismatch at that instruction). Objects in `.sdata`/`.sbss`
(0x39BF00-0x39C880) are the gp-relative ones.

**Prototypes.** Declare every called function with the right parameter types; a `u8`/`s16`
parameter makes the *callee* zero/sign-extend it (`andi 0xff` at the top of the
function), a caller passing a `u8` value does not.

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
   `--also func_X` before). It prints e.g. `rodata 0x37B710-0x37B730` and checks each
   item inside: `ok` = used only by this unit's C functions, or by exactly one asm
   function of the unit; `INCLUDE` = needs an `INCLUDE_RODATA` line; `SHARED` = used by
   other units too - keep it out of the range (use an extern for it in C).
2. Put the range into the `rodata` column of the unit's line in `config/units.csv`.
3. `tools/dk.sh ninja` (re-runs configure.py). Data of the unit's *asm* functions that lies
   inside the range is moved into their `INCLUDE_ASM` files by splat and copied by
   mwccgap, so it stays in place (verified: `tu_001F6F20`). Items no single function
   owns need `INCLUDE_RODATA("asm/nonmatchings/<unit>", D_XXXXXXXX);` at their address
   position in the C file; splat writes such lines only when it creates a new C file
   (and the .s file next to the function files). **Not tried yet in this project** -
   prefer a range that `rodata_range.py` reports as all `ok`.

Examples in the tree: `tu_001F6F20` (jump table of `func_001F90B0` from C, plus the jump
table of the asm function at 0x1F925C migrated in the same range), `Bullet`
(`"Bullet.c"` literal of `func_001B4E90`), `StateInitialize`, `HorseModel` (one
literal each), and **`file`**: an all-C unit that also *defines* its variables -
`char *D_0035D6A0[4]` (.data 0x35D6A0-0x35D6B0) and `char *D_0039BF04` (.sdata
0x39BF04-0x39BF08) - so the C object provides its .rodata 0x3746F0-0x3747B0 including
the literals those initialisers point to (MWCC emits initialiser literals first, then
the functions' literals in order of first use, equal literals merged).

**Defining variables in C** (`data`/`sdata` columns): works when every item in the range
is defined in the C file, in address order (verified for `file`). The variable keeps its
`D_` name so asm elsewhere still links to it.

**String used by several functions, or a mixed C/asm unit you do not want to give a
range:** reference the existing data instead of a literal:
`extern const char D_00377D40[];  /* "Bullet.c" */` and pass `D_00377D40`. The code bytes
are the same (both are `lui`/`addiu` of the address).

**Not solved yet:**
- `.data`/`.sdata` in a unit that still has asm functions using data in the same range:
  mwccgap has no INCLUDE_DATA, so such data cannot come from the C object. Keep
  variables as externs until the unit's users of that range are all C.
- `.sbss`/`.bss` from C are not supported (cc.py refuses them; splat config has one
  sbss and one bss block). Two known obstacles from the pilot: MWCC gives each variable
  its own section with natural alignment while the original spaces two `u8` 4 bytes
  apart (StateInitialize.c 0x39C47C/0x39C480), and it emits a unit's .bss sections in
  reverse declaration order (HorseModel.c). Keep them as externs (`extern u8 D_0039C47C;`).
- A literal that the original shares between a C function and an asm function of the
  same unit (MWCC pools equal strings per file) would be emitted twice: use the extern.

## 6. MWCC idioms that mattered so far

From the 44 matched functions (`docs/compiler.md` section 4, `docs/notes/pilot1.md`
section 2 - read it, it has more - and this guide's examples):

- Flags are fixed in `config/compiler.txt` (`-O4,p -flag no-tailcall -flag
  no_branch_likely -str readonly -flag divbyzerocheck`): no tail calls (`jal`+return,
  never `j func`), no branch-likely, every division by a variable gets
  `bnez; div; break 7`. `-inline auto` is wrong.
- `x != 0` as a value -> `sltu rd, $zero, rs`; `x == y` -> `xor`+`sltiu`; `!(x & 8)` ->
  `sltu`+`xori`.
- Statement and operand order matter: `a = b = 0x28` vs two statements, `x == *p` vs
  `*p == x`, declaration order of locals.
- Loops: write `for (i = 0; i < n; i++, p++)` with pointer walking as the asm shows; an
  early exit is `break` (s15) or `return` (s8) - try both.
- A small helper the original inlined: declare it `inline` (s15).
- `u8` parameter -> `andi 0xff` in the callee (s8 must take `int`, s10 takes `u8`).
- Return address saved with `sd ra`, callee-saved registers with `sq`: that is just the
  compiler, not 64-bit/128-bit variables.
- `daddu rd, rs, $zero` is a register move.
- Floats: `mula.s`/`madd.s` come from `a*b + c*d` patterns (s11).
- 1-bit bitfields (s17) and globals > 8 bytes (s3, s17, s18) need the right struct size.

Add new idioms here when a function teaches one.

## 7. A function that will not match

After reasonable effort (roughly: an hour of attempts, or the same 1-3 instructions
wrong for many variants):

1. Put the `INCLUDE_ASM` line back in `src/<unit>.c` (the build must stay OK).
2. Save the best attempt as `nonmatching/<unit>/<func>.c` (repo root, committed): the C
   with `#include "common.h"`, its externs and the `//@` tag, so
   `tools/dk.sh python3 tools/mwcc_try.py nonmatching/<unit>/<func>.c --diff` re-runs it.
   At the top, a comment with the result (`n bad`, what differs: register swap,
   instruction order, a missing `andi`...) and what was tried.
3. Move on. Do not hold up the rest of the unit.

## 8. When unit boundaries change

`config/file_map.csv` can be regenerated (`tools/segmap.py`) and units merged, split or
renamed. Asm units follow automatically (configure.py reads the map). For a C unit:

- configure.py prints `note: <unit>: 0x... is not a unit boundary in config/file_map.csv`
  when a `units.csv` range no longer lines up; it keeps building with the units.csv range
  (map units around it are clipped), so nothing breaks until you act.
- To follow the map: change the line in `units.csv` (name, range), rename the C file to
  the new name, run configure.py. Functions that left the range: delete their lines/C
  (move the C to the other unit's file). Functions that joined: configure.py prints
  `WARNING: func_X lies in <unit> but src/<unit>.c has neither its INCLUDE_ASM line nor
  a definition` - add `INCLUDE_ASM("asm/nonmatchings/<unit>", func_X);` lines in address
  order. A new C file for a range can always be had by moving the old one away; splat
  then writes a fresh one and the C functions are pasted back over their lines.
- Splitting a real file in two at a map boundary still matches (data order is kept);
  merging two units into one C file also works as long as the INCLUDE_ASM lines stay in
  address order.
