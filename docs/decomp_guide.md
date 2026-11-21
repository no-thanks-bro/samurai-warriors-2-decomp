# Decompiling functions — the procedure

For an agent that has to turn a batch of functions of one unit into matching C.
Everything runs in the toolchain container through `tools/dk.sh` (Git Bash) or
`.\tools\dk.ps1` (PowerShell). How the build works inside: `docs/build.md`.
Compiler facts: `docs/compiler.md`. Unit map: `docs/segments.md`, `config/file_map.csv`,
`config/functions.csv`. Files the tools read must be inside the repo (the container only
sees the repo): keep scratch files in a git-ignored `scratch_<name>/` folder.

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
- **Overview of a unit:** `tools/dk.sh python3 tools/funcasm.py --unit SecretsScene` - one
  line per function: address, size, `C`/`asm` (still an `INCLUDE_ASM` line), number of calls,
  `VU0` (skip, section 7), `FPU`, and the class if not `mwcc`.
- **Read a function:** `tools/dk.sh python3 tools/funcasm.py 0x1F90B0 [0x1F9200 ...] --refs`
  (addresses or names). Compact view: `ADDR  mnemonic operands`, a delay-slot instruction
  indented one more space, labels `.L<addr>:`, alignment nops after the end dropped. Line
  ends note the section of each data symbol and the address of renamed symbols, raw
  `OFF($gp)` and unpaired `lui` constants (`--raw` turns the notes off). `--refs` lists the
  symbols used and which are gp-relative. `--full` prints splat's lines, `--path` only the file.
- Who else uses a symbol (static or global?): `tools/dk.sh python3 tools/refs.py D_0043F460`
  (or an address) - functions grouped by unit.

## 2. Make the unit a C unit (first function of a unit only)

1. Add one line to `config/units.csv` (address order): `name,c,text,,,` with `name` = the
   `file_map.csv` name without `.c` (`StateInitialize.c` -> `StateInitialize`, `tu_001F6F20`
   stays) and `text` = that unit's `.text` range from `file_map.csv`, e.g.
   `StateInitialize,c,0x161110-0x161620,,,`.
2. `tools/dk.sh python3 configure.py`. splat creates `src/<name>.c` holding one
   `INCLUDE_ASM("asm/nonmatchings/<name>", func_XXXXXXXX);` line per function, and the
   per-function asm in `asm/nonmatchings/<name>/`. Build: `tools/dk.sh ninja` -> OK.
   (Nothing is decompiled yet; mwccgap puts the assembled functions into the MWCC
   object, so the output is unchanged.) `src/<name>.c` is ours: commit it.
   configure.py may print `Rodata segment '...' may belong to the text segment '<name>'`:
   harmless splat noise.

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
     across the call; use the variable from before the call;
   - conversions: m2c.py rewrites the unsigned int -> float branch to `(f32) (u32) x`; a
     compare with `2.1474836e9f` around two conversions is float -> unsigned, also just the
     plain cast (`(u32)f`, `(u8)f`).
2. **Write the C in place**: replace the function's `INCLUDE_ASM(...)` line in
   `src/<unit>.c` with the function, and put a tag line right above it:
   `//@ func_001F90B0 0x1f90b0` (the harness reads these).
3. **Compare** (about 1.5 s per run):
   ```sh
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_001F90B0          # MATCH / n bad
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_001F90B0 --short  # only differing lines
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c -f func_001F90B0 --diff   # whole side by side
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c --data                    # every //@ function + its data
   tools/dk.sh python3 tools/mwcc_try.py src/<unit>.c --variants scratch_x/v.c  # several versions, one line each
   ```
   The harness compiles the file exactly as the build does (compiler and flags from
   `config/compiler.txt`, `-I` the source's directory and `include/`), takes the
   function's bytes and compares them with the game, masking relocated fields. `MATCH*` =
   matches but one symbol would need two addresses (usually a wrong extern) - fix it.
   Per function: `orig` = the original's length in instructions (exact, from
   `functions.csv`), `comp` = yours, `bad` = differing + unpaired instructions, score =
   equal instructions / the longer length.
   **The code comparison never looks at data**: a wrong string literal still says MATCH.
   `--data` compares every data item of the object (literals, jump tables, defined
   variables) with the game's bytes at the address the original code uses for it
   (`data OK` / `DIFF` with both byte strings / `??` = address unknown) and makes the exit
   code non-zero on a DIFF.
   **Variants** (most fixes are register or order details: try 4-8 forms per run): a file
   with versions of one function, each after a line `//== NAME`; text before the first
   `//==` (extra externs, helpers) goes in front of every version, and a `//@ func_X 0xADDR`
   line there (or `-f func_X`) names the function. Each version replaces that function's
   `INCLUDE_ASM` line or its tagged definition in `src/<unit>.c`; the rest of the unit stays:
   ```c
   //@ func_001FA5E0 0x1FA5E0
   //== if_else
   int func_001FA5E0(int id) { int i; if (id == x) i = 0; else i = 1; return f(i); }
   //== flag_first
   int func_001FA5E0(int id) { int i = 1; if (id == x) i = 0; return f(i); }
   ```
   prints one line per version (`NAME  status  n bad  comp N  score`, or `COMPILE ERROR`
   with the message) and `best: NAME`; `--short` adds the differing lines of each version.
4. **Full build:** `tools/dk.sh ninja` -> the OK line. If it fails:
   - `cc.py: the compiled C emits data in .rodata ...` -> the function owns data, see
     section 5;
   - link error `undefined reference to D_XXXXXXXX` -> the address you used is not a
     symbol in the asm (e.g. the middle of a struct): use the containing symbol plus an
     offset (mind the `%lo` folding rule, section 6), or add `D_XXXXXXXX = 0xXXXXXXXX;` to
     `config/symbol_addrs.txt` (the next `ninja` re-runs configure.py);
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
| `include/linkdata.h` | file.c's interface: `LinkEntry`, `LinkHeader`, `FileState` + `D_0043F460`, the LINKDATA loader `func_001026A0` (125 calls), entry size `func_00102650`, `func_00102850`, read status `func_00102930(int)` / `func_00102960`; the allocator `func_00102D00` / `func_00102D80(align, size)` / free `func_00102E90` |
| `include/model.h` | `Model` (0x30) / `ModelInst` (0x170, `used` bit at 0x168) and their functions `func_00148500`..`func_00150070` (HorseModel.c, FlagModel.c) |
| `include/sc_ubase.h` | `UBaseRec`, the record table `D_004C7850` and block `D_004C784C` (sc_ubase.c) |
| `include/types.h` | declarations several units share whose owner is unknown or still asm: `PackHeader`/`PackEntry`, `Mode39C894` + `D_0039C894`, `D_004E5BCE`, `D_004E2F70`, prototypes `func_001077F0`, `func_00118BC0`, `func_0017BD10` |
| `include/<unit>.h` | a unit's public types and prototypes, once another C file needs them (named after the unit that *defines* them, like `sc_ubase.h`) |

The rule: a declaration lives in the C file that uses it while only that file uses it
(unit-private: `static` functions, the unit's own structs, externs only it needs). As soon
as a second C file needs the same type, prototype or extern, move it to the header of the
unit that defines the object/function (or `types.h` if that unit is unknown or still asm)
and include that header in both - never two copies of one declaration (MWCC rejects
conflicting ones, and a copy with a different size silently changes gp-relative access).
Before declaring a `func_`/`D_` symbol, `grep -n NAME include/` - it may be there already.
Never put game data or asm under `include/` or `src/`; only our own C.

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
extern void *D_004C784C[];      /* 4-byte object the original reaches with lui: use [0]  */
```

`tools/funcasm.py ADDR --refs` marks which symbols the original reads gp-relative.
A struct declared too small silently turns an absolute access into a gp-relative one
(mwcc_try then shows a mismatch at that instruction). Objects in `.sdata`/`.sbss`
(0x39BF00-0x39C880) are the gp-relative ones; a small object elsewhere (`.bss`, or a word
inside a big block) that the original reaches with `lui` is declared as an incomplete array.

**Prototypes.** Declare every called function with the right parameter types; a `u8`/`s16`
parameter makes the *callee* zero/sign-extend it (`andi 0xff` at the top of the
function), and the *caller* masks the argument (`andi 0xFF`) when calling it.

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
   other units too - keep it out of the range (use an extern for it in C). Items your C
   uses that other units use too (a shared table reached through an extern) are listed
   as `keep it an extern` and do not decide the range.
2. Put the range into the `rodata` column of the unit's line in `config/units.csv`.
3. `tools/dk.sh ninja` (re-runs configure.py). Data of the unit's *asm* functions that lies
   inside the range is moved into their `INCLUDE_ASM` files by splat and copied by
   mwccgap, so it stays in place (verified: `tu_001F6F20`). Items no single function
   owns need `INCLUDE_RODATA("asm/nonmatchings/<unit>", D_XXXXXXXX);` at their address
   position in the C file; splat writes such lines only when it creates a new C file
   (and the .s file next to the function files). **Not tried yet in this project** -
   prefer a range that `rodata_range.py` reports as all `ok`.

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
  sbss and one bss block). Two known obstacles: MWCC gives each variable its own section
  with natural alignment while the original spaces two `u8` 4 bytes apart
  (StateInitialize.c 0x39C47C/0x39C480), and it emits a unit's .bss sections in reverse
  declaration order (HorseModel.c). Keep them as externs (`extern u8 D_0039C47C;`).
- A literal that the original shares between a C function and an asm function of the
  same unit (MWCC pools equal strings per file) would be emitted twice: use the extern.

## 6. MWCC idioms

What made the matched functions match. When the diff is small, look here first.

**Fixed by the flags** (`config/compiler.txt`: `-O4,p -flag no-tailcall -flag
no_branch_likely -str readonly -flag divbyzerocheck`): no tail calls (`jal`+return,
never `j func`), no branch-likely, every division by a variable gets `bnez; div; break 7`;
`% constant` stays a real `div`/`divu` without the check. `-inline auto` is wrong: only
functions declared `inline` are inlined. `sd ra` / `sq s0` in the prologue are just the
compiler; `daddu rd, rs, $zero` is a move. MWCC pads short loops (7 instructions) and
leaves nops before labels by itself - never add nops by hand.

**Addressing and `%lo` folding**
- *Member offset folding, two directions*. A load `S.arr[i].f` folds the member
  offset into `%lo(S+off)`. If the original keeps it in the load (`lw 0x18(base)`), cast the
  base: `((FileState *)&D_0043F460)->hdr[arc].table`. For an *address* `&S.arr[i]` (variable
  i) MWCC adds the offset separately (`addiu %lo(S); addu; addiu +off`); if the original
  has `%lo(S+off)`, write `&((T *)S.arr)[i]` or use the member's own `D_` symbol.
  Changing a plain extern into a struct member (or back) flips this.
- *Small globals reached with `lui`*: declare as an incomplete array and use
  `[0]`: `extern UBaseRec *D_004C7850[]; ... D_004C7850[0][i]`, `extern int D_004E2DC0[];`.
  Typical for words inside big game-state blocks and some 4-byte `.bss` objects.
- *`T *const r = &global;`* keeps the address in a register for all `r->x`; a plain
  `T *r = &global` is constant-propagated to `%lo(D+ofs)` per access. Try both.
- *A pointer kept in its own register = a local pointer variable*: an
  extra s-register equal to "IV + constant", an inner-array base (`PackEntry *e = h->e;`),
  or a global base hoisted out of a loop:
  ```c
  UBaseRec *rec = &D_004C7850[0][0x24E];
  for (i = 0x24E; i < 0x252; i++, rec++) { memcpy(rec, src, 0x2C); src += 0x2C; }
  ```
- *Index vs element pointer*: `k = rand() % 19; tbl[k].a / tbl[k].b` vs
  `DemoPair *e = &tbl[k]` assign the loop registers differently - try both.

**Register assignment and order**
- *Static callee keeps registers*: callers of a `static` function defined earlier in
  the file do not reload argument registers the callee leaves alone. Symptom: `jal f;
  daddu a0, s0` and then `jal g` with no `a0` setup although `a0` must be `s0` -> make the
  callee `static` (works while asm callers in the unit still reference it).
- *Declaration order of locals*: declared first = higher s-register (also with
  initialisers: `u32 size; u8 *p = ...;` gives p s2, size s3) and higher stack address.
  `ModelInst *p = D_005D3010; int i;` swaps s0/s1 against `int i; ModelInst *p`.
- *Statement order matters even for independent statements*: it decides
  temp/`lui` register assignment and the order of stores before a possibly aliasing load.
  When only registers differ, try the permutations of the independent statements (variants).
- *Loop forms*: `for (i = 0, p = D; ...; i++, p++)` vs `p = D; for (i = 0;
  ...)` moves `daddu sN, zero, zero` between the `lui`/`addiu`; a pointer IV vs `&arr[i]`
  changes which increment lands in the delay slot; a fully unrolled loop over a global
  array needs a pointer IV to get one base register.
- *Commutative operands*: `x = y + x` is turned into `x += y`; reusing a parameter as
  the temporary (`idx = table[idx].sector; lsn = base + idx;`) kept the original order.
  Copy a parameter before overwriting it (`u32 len = size; if (!size) size = f();`).
- *Parameter signedness*: `u32 i` instead of `int i` moved the copy of the parameter
  to its s-register from a delay slot to the top.
- *Store-forwarded zero index*: a zero kept in a register for an index
  (`daddu v1,0,0; addiu a0,v1,1; sw a0,cnt; sll v1,2; lw arr(v1)`) comes from a global:
  `D.f38 = 0; D.f7C = D.f3C[D.f38++];` (every local form of `i = 0` is folded).

**Booleans, conditions, branches**
- `x != 0` as a value -> `sltu rd, $zero, rs`; `x == y` -> `xor`+`sltiu`; `!(x & 8)` ->
  `sltu`+`xori`; `x == 1` -> `xori; sltiu 1`.
- *Boolean result declared first*: `int r = 0; if (x >= 0x28 && x < 0x42) r = 1;
  return r;` keeps branches; `r` declared second, or the body in an inline function with x
  as a parameter, is if-converted to `slti/xori`. An inline helper *without* parameters
  keeps the materialised 0/1 inside the caller.
- *`return a && b;` in an inline helper* gives branches; when the original materialises
  0/1 first, write `if (a) return b == 1; return 0;`.
- *Ternary vs if/else*: `t = c ? 0.0f : a / b;` avoids two padding nops after
  `div.s` that the if/else gets; `out = (a && b) ? X : -1` materialises the `&&` first.
  A two-armed if/else producing 0/1 is always if-converted (`xor+sltu`).
  `flag = x ? 1 : 0;` vs `flag = x != 0;` swaps load registers in a bitfield store.
- *`x |= A; x |= B;`* keeps two `lui`+`or`; `x |= A | B` folds to one constant.
- *`&&` grouping*: `a && (b && c)` sends every failing test to the return;
  `a && b && c` sends the first to the second test.
- *Unsigned range tests literally*: `(u32)(i - 14) < 3` gives `addiu -14; sltiu 3`;
  `i >= 14 && i <= 16` and a switch do not.
- *Float compares*: write the operand order of the `c.cond.s`: `c.lt.s 188,t; bc1f`
  needs `188.0f < t` (`t > 188.0f` gives `c.le.s t,188; bc1t`); `xori 1` after
  `c.le.s a,b` is `return !(a <= b);`.
- *One `return` at the end* instead of an early return can be needed for the branch
  layout; an if/else-if chain with a shared fall-through `return 1` is natural.
- *Switch*: compare chains (<= 5 cases, no dense range) test the case labels in
  reverse source order - the chain gives the case order back; bigger dense switches become
  jump tables (section 5). `st = 0; switch (a) { case 0: st = 0; break; ... }` gives the
  `v1 = 0` in the bounds-check delay slot plus a `b join` stub for case 0.

**Types, conversions, calls**
- `u8` parameter -> `andi 0xff` in the callee; if the original compares a raw `a0`, the
  parameter is `int`. Return type shows in the callee only: `u16` adds `andi 0xFFFF` before
  `jr`; no mask = `int`, even if every caller stores a byte.
- `(f32)u32`/`(f32)u8` give the unsigned sequence (`bltz; srl; andi; or; cvt.s.w; add.s`)
  and `(u8)f` the 2^31-compare sequence by themselves: write the plain cast.
- A float constant one ulp off (0x3E4CCCCC = 0.19999999f) is a compile-time expression
  such as `1.0f - 0.8f`. `mula.s`/`madd.s` come from `a*b + c*d`.
- Bitfields: `s8 used : 1` gives `lb; and -2; or; sb`; reading a signed 1-bit field gives
  `dsll32 31; dsra32 31`. 1-bit fields and globals > 8 bytes need the right struct size.
- Signed bit-array test `flags[n >> 3] & (u8)(1 << (n % 8))` gives the
  `bgez/andi/beqz/addiu -8/sllv/andi 0xFF` sequence.
- Stack arguments 9+ are stored with `sd`, even for `int`.
- 16-byte copies with one `lq`/`sq` need `typedef struct {...} __attribute__((aligned(16))) T;`
  (attribute before the name).
- GS packet words: Sony's 64-bit macros from `macros.h` (`SCE_GS_SET_XYZ` ...).
- `MIN(a, b)` from `macros.h` for `bgtz ... andi` patterns; `min.s`/`max.s` come from
  tiny inline asm: `__asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));` (see
  `fminf_ee` in `src/SecretsScene.c`).
- A small helper the original inlined: declare it `inline` in the C file.

## 7. VU0 / inline-asm functions: skip for now

A function whose asm uses COP2 - `lqc2`, `sqc2`, `qmtc2`, `qmfc2`, `ctc2`, `cfc2`,
`vcallms`, or any VU0 macro op (`vmulax.xyzw`, `vsub.xyzw`, `vsqrt`, `vnop` ...) - stays an
`INCLUDE_ASM` line: no attempt, no nonmatching file. `funcasm.py --unit` marks them `VU0`.
More than 20 harness runs on four such functions gave no match; a dedicated study comes
first.
Known so far (for that study; best attempts in `nonmatching/Bullet/func_001B4BD0.c`,
`nonmatching/sc_ubase/func_0019A780.c`, `nonmatching/RelayCamera/func_00343A10.c`):

- MWCC accepts GCC-style `__asm__ __volatile__("..." : outs : ins : clobbers)` with VU0
  mnemonics, `"r"`/`"f"` operands, `$8`-style registers and multi-line strings; operands are
  evaluated in operand-list order. CW-style `asm { lqc2 vf1, 0(a) }` also assembles, but
  evaluates inline-function arguments right to left, takes C names like `v0`/`a0` as
  registers, and is optimised (`sqc2` + `lqc2` of one address became `vmove`) unless
  `#pragma volatileasm on`.
- MWCC schedules C code into asm blocks, and its peephole pass folds `addiu rX, base, off`
  into the asm memory operand (`lqc2 $vf1, 0x20($s0)`) where the original keeps the
  register. `#pragma peephole off` fixes that but breaks matched functions in other units,
  so it would have to be limited to one function.
- **Unsolved:** MWCC puts a `nop` between `mfc1 $8, %2` and `qmtc2.ni $8, $vf2` inside the
  asm block; the original has none. Tried without effect: `.set noreorder/nomacro/noat/
  asm_nonvolatile`, `#pragma nomacro on`, `-flag nomacro`, an `"r"` operand.
- Not tried yet: `#pragma enable_vu0_registers`, `cse_vector_type`, `.set asm_volatile`,
  whole functions written as `asm`, `#pragma peephole` push/pop per function.

## 8. A function that will not match

After reasonable effort (roughly: an hour of attempts, or the same 1-3 instructions
wrong for many variants):

1. Put the `INCLUDE_ASM` line back in `src/<unit>.c` (the build must stay OK).
2. Save the best attempt as `nonmatching/<unit>/<func>.c` (repo root, committed): the C
   with `#include "common.h"`, its externs and the `//@` tag, so
   `tools/dk.sh python3 tools/mwcc_try.py nonmatching/<unit>/<func>.c --diff` re-runs it.
   At the top, a comment with the result (the harness line: `n bad`, `orig`/`comp`, score),
   what differs (register swap, instruction order, a missing `andi`...) and what was tried.
3. Move on. Do not hold up the rest of the unit.

## 9. When unit boundaries change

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
