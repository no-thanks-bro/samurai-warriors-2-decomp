# Compiler: build, flags, harness

Date: 2026-11-21. **[V]** = checked here by running the tools. **[I]** = inference.

## 1. Result

**Compiler: Metrowerks CodeWarrior for PS2, `mwccps2.exe` 3.0.1 build 198, 205 or 210
(indistinguishable so far). Use build 210 (`mwcps2-3.0.1b210-060308`).**

**Flags: `-O4,p -flag no-tailcall -flag no_branch_likely -str readonly`** (plus `-c -nostdinc -stderr`).
(`-str readonly` added 2026-11-21 from the data layout, section 11; it changes no code of the
20 samples, only where string literals go.)

- 20 of 20 test functions match byte for byte (after masking relocated fields) with
  b198, b205 and b210 using these flags [V]. 15 were used to tune; 5 more ("holdout")
  were written afterwards with the flags fixed, and needed only C-level fixes [V].
- No other build reaches 20/20. Best of the rest: b119 19/20, b103/b145/b151/b87 17/20 [V].
- `-O3,p` gives the same code as `-O4,p` on every test, including a stress file [V].
  `-O4,p` is kept (it is the usual MWCC "full" setting) [I].
- These three things all matter and are each proven by a sample:
  - **`,p`** (`-opt speed`): without it, s08 and s15 differ.
  - **`#pragma tailcall off`**: with tail calls on, a wrapper like s07 becomes `j func`.
    The game code has **0** tail calls from 0x150000 to 0x356100, except 2 inside the
    GCC libpad/libmtap island (0x16F968-0x171350) [V].
  - **`#pragma no_branch_likely on`**: b198+ otherwise fill delay slots with `beql`/`bnel`.
    The same range has **0** branch-likely instructions outside that GCC island (all 20
    found lie in 0x16FA34-0x171320) [V]. The pragma
    exists only in b198 and later (string `no_branch_likely` is new in b198) [V].
- VU0 code needs no pragma and no flag: it is GCC-style inline asm bracketed by
  `.set noreorder` / `.set reorder` (`include/vu0.h`, `docs/guide/vu0.md`) [V, 70+ functions].
- The `.comment` string `MW MIPS C Compiler (2.4.1.01)` / `PlayStation2` is written by the
  **linker** `mwldps2.exe`, not the compiler (section 3). It says nothing about the
  compiler build.

## 2. Getting the compilers

`tools/fetch_compilers.sh` downloads all 23 PS2 MWCC builds of the decomp.me set into
`tools/compilers/<id>/` (git-ignored; archives in `tools/downloads/`, git-ignored).

```sh
tools/dk.sh bash tools/fetch_compilers.sh            # in the container (or plain bash on the host)
tools/fetch_compilers.sh mwcps2-3.0.1b210-060308     # only one build
```

- Sources: 21 tarballs from the GitHub release `compilers` of
  `github.com/decompme/compilers`, and 2 OCI packages (`mwcps2-2.3-991202`,
  `mwcps2-3.0b22-020926`) from `ghcr.io/decompme/compilers/ps2/<id>` (the one layer blob).
- `tools/compilers.sha256` pins the sha256 of every archive (recorded on first download,
  2026-11-21; upstream publishes none). An archive is unpacked only if it matches.
  Member names are checked (no absolute paths, `..` or links) before unpacking.
- Each build has `mwccps2.exe` (2.3-991202: `mwccmips.exe`), `asm_r5900_elf.exe`,
  `LMGR*.DLL`; most also have `mwldps2.exe`; b95+ add `eefixup/eelibgen/eelibld`. No
  headers or runtime libraries are included (none needed: we compile with `-nostdinc`).

## 3. Builds, banners and `.comment` [V]

All 23 run under wibo 1.2.0. "obj .comment" is what `-c` writes into the object.

| id | `-help` banner | obj .comment | linker in package |
| --- | --- | --- | --- |
| mwcps2-2.3-991202 | 2.3, Dec 2 1999 | MW MIPS C Compiler (2.3.1.01) | none |
| mwcps2-2.3.3-000906 | 2.3.3, Sep 6 2000 | (2.3.1.01) | 2.4 EB 0017 |
| mwcps2-2.4-001213 | 2.4 (Engineering Build 0017), Dec 13 2000 | (2.4.1.01) | 2.4 EB 0017 |
| mwcps2-3.0-011126 | 3.0, Nov 26 2001 | (2.4.1.01) | none |
| mwcps2-3.0.1-020123 | 3.0.1, Jan 23 2002 | (2.4.1.01) | none |
| mwcps2-3.0.3-020716 | 3.0.3, Jul 16 2002 | (2.4.1.01) | none |
| mwcps2-3.0b22-020926 | 3.0 build 22, Sep 26 2002 | (2.4.1.01) | none |
| mwcps2-3.0b38/b50/b52 | 3.0 build 38/50/52, Mar-Jul 2003 | (3.0.0) | 3.0 b25 |
| mwcps2-3.0.1b44 ... b95 | 3.0.1 build 44/51/74/75/87/95, 2003-Mar 2004 | (3.0.0) | 3.0 b26 ... |
| mwcps2-3.0.1b103/b119 | 3.0.1 build 103/119, May/Sep 2004 | (3.0.0) | 3.7 b22 (b119) |
| mwcps2-3.0.1b145/b151 | 3.0.1 build 145/151, Feb/Mar 2005 | (3.0.0) | |
| mwcps2-3.0.1b198 | 3.0.1 build 198, Oct 11 2005 | (3.0.0) | 3.9 b52 |
| mwcps2-3.0.1b205 | 3.0.1 build 205, Dec 27 2005 | (3.0.0) | 3.9 b55 |
| mwcps2-3.0.1b210 | 3.0.1 build 210, Mar 8 2006 | (3.0.0) | 3.9 b56 |

- **Every** `mwldps2.exe` (2.4 EB0017 up to 3.9 b56) contains the bytes
  `MW MIPS C Compiler (2.4.1.01)\0PlayStation2\0`. Linking a test object with b210's
  `mwldps2.exe` produced exactly the game's 0x2B-byte `.comment` (the object's own
  "(3.0.0)" comment is dropped) [V]. So the game's `.comment` comes from the linker.
- The game was linked with `mwldps2` [I: same `.comment`; the build agent's ELF wrapper
  must reproduce that section, not our compiler].

## 4. Test functions (all in `scratch_mwcc/`, not committed)

`scratch_mwcc/all.c` = `s01.c` (s1-s15) + `h01.c` (s16-s20). Every one is a **confirmed
match** with b198/b205/b210 + the flags above; they can become the first decompiled
functions once the C build exists.

| # | address | what it exercises |
| --- | --- | --- |
| s1 | 0x18CEA0 | leaf, struct fields through pointers, unsigned shift |
| s2 | 0x1905A0 | gp-relative pointer load, `!= 0` as `sltu rd,zero,rs` |
| s3 | 0x185E20 | absolute global (`lui`/`lw`), `==` as `xor`+`sltiu` |
| s4 | 0x17C2E0 | two gp-relative byte stores, chained assignment |
| s5 | 0x191540 | 4 args, store through 4th, `return 0` in delay slot |
| s6 | 0x191550 | volatile scratchpad stores, `srav` |
| s7 | 0x178CA0 | non-leaf wrapper (no tail call), `sd ra` frame |
| s8 | 0x18AEE0 | search loop over a global array, early return |
| s9 | 0x182040 | `sq s0` save, call, `if (!f()) return 0`, `&= ~3` |
| s10 | 0x18B0F0 | call result as pointer, caller-side `andi 0xff` for a u8 parameter |
| s11 | 0x18C890 | floats, R5900 `mula.s`/`madd.s` |
| s12 | 0x1DE880 | gp-relative floats, `float` argument in `$f12` |
| s13 | 0x1F90B0 | `switch` with a jump table in .rodata |
| s14 | 0x2233D0 | two calls, `!(x & 8)` as `sltu`+`xori` |
| s15 | 0x197620 | loop, two `sq` saves, inline helper, `break` |
| s16 | 0x2406C0 | void wrapper, `jal` + `nop` |
| s17 | 0x287BF0 | 1-bit bitfield set, re-emitted `lui` |
| s18 | 0x2C0490 | call, then copy between two absolute globals |
| s19 | 0x305500 | wrapper passing `&global` + argument |
| s20 | 0x3367C0 | 5-argument wrapper (`$t0` = 5th argument) |

## 5. Flag/build matrix (from `tools/mwcc_try.py -g`)

Final sources (`all.c`, 20 functions). "+pragmas" = `-pragma "tailcall off" -pragma
"no_branch_likely on"` (same as the two `-flag` options). Numbers = matches out of 20 [V].

| build | -O4,p +pragmas | -O4,p |
| --- | ---: | ---: |
| 2.3-991202, 2.3.3, 2.4 | (option error) | 3 |
| 3.0-011126 | 8 | 6 |
| 3.0.1-020123, 3.0.3 | (option error) | 7 |
| 3.0b22, b38, b50, b52 | 7 | 5 |
| 3.0.1b44, b51 | 13 | 11 |
| 3.0.1b74, b75 | 15 | 11 |
| 3.0.1b87 | 17 | 13 |
| 3.0.1b95 | 16 | 12 |
| 3.0.1b103 | 17 | 13 |
| 3.0.1b119 | 19 | 15 |
| 3.0.1b145, b151 | 17 | 13 |
| **3.0.1b198, b205, b210** | **20** | 12 |

Other flags on b210 (base = `-O4,p -flag no-tailcall -flag no_branch_likely`, s1-s15):

| flags | matches /15 |
| --- | ---: |
| base | 15 |
| `-O3,p` + pragmas | 15 (same code as `-O4,p`, also on `stress.c`) |
| `-O4` or `-O3` or `-O4,s` + pragmas | 13 (s8, s15 differ) |
| `-O2,p` + pragmas | 0 (no scheduling: `jr ra; nop` everywhere) |
| base + `-inline auto` / `-sym on` / `-char unsigned` / `-lang c -Cpp_exceptions off` | 15 (no effect on these) |
| base + `-sdatathreshold 0` | 12 (gp-relative accesses become absolute) |

Notes:
- With the first-guess C, b119 was ahead (11/15). Two samples then turned out to be
  source problems (operand order, declaration order), and the loop sample s15 matched
  only on b198+ once written with `break`. No build before b198 matched that version
  or any of 8 other versions tried [V]. Older builds might match other C for it, so the
  b198+ verdict rests mainly on s15 plus the branch-likely pragma [I].
- **b198 vs b205 vs b210:** identical output on all samples and on `scratch_mwcc/stress.c`
  (25 functions with switches, 64-bit math, division by constants, float conversion, struct
  copies, bitfields, varargs, nested loops, recursion), with and without `-inline auto` [V].
  No discriminating test found. For matching it does not matter which is used [I]. b210 is
  the newest one dated before the disc (2006-07-28) and the one Persona 4 uses.

## 6. Same flags everywhere?

Counts per 64 KB block of .text (`scratch_mwcc/region_stats.py`) [V]:

- Branch-likely: 0 from 0x150000 to 0x356100 except 20 in the GCC libpad/libmtap island
  (0x16FA34-0x171320). Common in the GCC islands lower down (e.g. 252 in 0x110000-0x11FFFF).
- `j` to a function start (tail call): 0 in the same range, except 2 in that island.
- `jr ra; nop` is 4-27% of returns in every game block. An unscheduled (`-O2`) file would
  show close to 100%. No block looks like that.
- Return address always saved with `sd ra` (64-bit), callee-saved registers with `sq`.

So there is no sign of files built with different flags [I]. Only `-O3,p` vs `-O4,p`
cannot be told apart, and not per file either.

## 7. Using it in the project build

### Command for a C file

```sh
wibo tools/compilers/mwcps2-3.0.1b210-060308/mwccps2.exe -c \
    -O4,p -flag no-tailcall -flag no_branch_likely \
    -nostdinc -stderr -I include -o build/src/foo.o src/foo.c
```

- Equivalent: `-pragma "tailcall off" -pragma "no_branch_likely on"`, or the two
  `#pragma`s at the top of a common header.
- `-sym on` (debug info) does not change the code [V]; leave it off unless a tool wants it.
- Paths: wibo accepts absolute Linux paths for the source, `-I` and `-o` [V].
- Object layout [V]: each function gets its **own `.text` section** (16-byte aligned) plus
  a `.mwcats` section and `.rel.mwcats`; small data goes to `.sdata`/`.sbss`. The linker
  script must discard `.mwcats*` and `.comment`, and keep the `.text` input sections in
  file order. The 16-byte alignment gives the zero padding seen between game functions [I].
- Relocations seen: `R_MIPS_26`, `R_MIPS_HI16`/`LO16` (MWCC does not share `%hi` between
  accesses), `R_MIPS_GPREL16` [V]. The decompals `objdump` and pyelftools read these
  objects [V].

### Small data (gp-relative)

The default threshold (8 bytes) matches the game: `extern` objects of 8 bytes or less are
accessed `%gp_rel`, larger ones with `lui`/`addiu` [V: s2, s4, s12 vs s3, s17]. So **every
`extern` declaration needs the right size**. A struct declared too small silently turns an
absolute access into a gp-relative one (this happened with s17 before its type was fixed).

### Assembly next to C: `mwccgap`

**Now in use** (2026-11-21): the project build compiles C units through mwccgap, see
`docs/build.md` "How C and asm are mixed" for the real command (`tools/cc.py`) and the two
fixes it needs on top of mwccgap 147598b. The notes below are the original research.

- What it is: "MWCC Global Assembly Processor", `github.com/mkst/mwccgap` (official repo,
  MIT, single script `mwccgap.py` + package dir). **Not on PyPI** (pypi.org returns 404).
  Pin to commit `147598b36b198f267e80adbe04dd5804d070dbb3` (2026-06-22) if added.
- How it works: functions written as `INCLUDE_ASM("dir", name);` are compiled as `nop`
  stubs of the right size; the `.s` files are assembled with GNU as, and their bytes,
  symbols, relocations (and `INCLUDE_RODATA` data) are transplanted into the MWCC object.
  The header needs empty macros: `#define INCLUDE_ASM(FOLDER, NAME)` and
  `#define INCLUDE_RODATA(FOLDER, NAME)`.
- Used by PS2 MWCC decomps (sfiii-decomp, SPPS, Silent Hill 3, mh1j) and Persona 4.
- Expected call for this project (from its README; **not verified**):

```sh
python3 mwccgap.py src/foo.c build/src/foo.o \
    --mwcc-path tools/compilers/mwcps2-3.0.1b210-060308/mwccps2.exe --use-wibo \
    --as-path mips-ps2-decompals-as --as-march r5900 --as-mabi eabi \
    --as-flags "-EL -G0 -no-pad-sections" \
    --asm-dir-prefix asm/nonmatchings --macro-inc-path include/macro.inc \
    -O4,p -flag no-tailcall -flag no_branch_likely -nostdinc -stderr -I include
```

  Its defaults are for PSP (`mwccpsp.exe`, `allegrex`, `-mabi=32`), so all of these must
  be set. splat should use `compiler: MWCCPS2`.

## 8. The harness: `tools/mwcc_try.py`

Runs in the container. Compiles a C file with one or more builds and flag sets, takes
each function's bytes from the object, and compares them with the game ELF.

```sh
# default build + flags (section 1), every "//@ name 0xADDR" function in the file
tools/dk.sh python3 tools/mwcc_try.py scratch_mwcc/all.c
# one function, side-by-side diff (orig | compiled, relocations shown)
tools/dk.sh python3 tools/mwcc_try.py scratch_mwcc/all.c -f func_00197620 --diff
# builds x flag sets as a grid (M = match, number = differing instructions)
tools/dk.sh python3 tools/mwcc_try.py scratch_mwcc/all.c -c all --matrix flags.txt -g
tools/dk.sh python3 tools/mwcc_try.py x.c -c b119,b210 --flags="-O4,p" --flags="-O3,p" -g
# addresses implied by the relocations (for symbol_addrs.txt)
tools/dk.sh python3 tools/mwcc_try.py x.c --syms
```

- Functions: `-f NAME@0xADDR` (repeatable) or `//@ NAME 0xADDR` lines in the source.
  Several C variants of one function can share an address; `--variants FILE` tries the
  versions of one function in place inside a unit's C file (`docs/decomp_guide.md` section 3).
- `-c`: build ids, short forms (`b210`, `2.4`), comma lists or `all`. `--flags=` (use the
  `=` form, flags start with `-`) or `--matrix FILE` (one flag set per line). Flags are
  split like a shell (`shlex`), so `-pragma "tailcall off"` works.
- Comparison: instructions are aligned by opcode + registers, then compared exactly,
  except fields covered by a relocation in the object (jal target, `%hi`/`%lo`,
  `%gp_rel`), which are masked. Each relocated symbol's address is worked out from the
  original; if one symbol would need two addresses the status is `MATCH*`, not `MATCH`.
- Original function length: up to the next likely function start (jal targets and
  16-byte-aligned code after `jr ra` + padding); a `nop` in the delay slot of a final
  jump counts as code. If the next function was not detected and the compiled code ends
  at a 16-byte boundary right after `jr ra`, the compiled length is used.
- Exit code 0 if every function matched with at least one combination (scriptable).
- Speed: about 1.5 s per call for 20 functions, mostly container start-up. Compilers are
  copied to `/tmp` in the container first: a compile takes about 6 ms there, about 90 ms
  when the exe is read from the 9p mount `/work` [V].
- `DEFAULT_CC` / `DEFAULT_FLAGS` at the top of the script hold the settings from section 1.

## 9. wibo / environment notes [V]

- wibo 1.2.0 runs every build, on the `/work` 9p mount too. No `EOVERFLOW` problem.
  Only slower (see above).
- `-flag` is not accepted by the 2.x builds and some early 3.0 builds (compile error);
  irrelevant for b198+.
- `#pragma`s that b119 accepts include `tailcall`, `schedule`, `peephole`,
  `global_optimizer`, `optimization_level`, `opt_propagation`. Unknown pragmas only warn
  (`-w pragmas` shows them).

## 10. Open questions

- b198 vs b205 vs b210: no test tells them apart (section 5).
- `-O3,p` vs `-O4,p`: same code on everything tried.
- `-inline` setting: s15 needs its helper inlined; `inline` on the helper or
  `-inline auto` both work. Which one Koei used is unknown. Decide per file when a
  sample needs it.
- `char` signedness, `-enum` options: no sample depends on them yet (defaults: `char` signed,
  `enum` 4 bytes, section 11).
- The 0x100000-0x172000 game files (font.c, Weapon.c ...) were not sampled; the region
  counts look the same as the rest of the game code.

## 11. String literals, type sizes (2026-11-21)

- **`-str readonly`** [V]: with the default, MWCC puts string literals in `.data`, and those
  of 8 bytes or less in `.sdata` (accessed `%gp_rel`). The game has short literals in
  `.rodata` read with `lui`/`addiu` (`"The %s"` 0x377280, `"the %s"` 0x377288, `"Field.c"`
  0x3775C0; 93 short strings in .rodata referenced by game code, none gp-relative), and
  `.rodata` holds the `__FILE__` strings between jump tables. `-str readonly` gives exactly
  that: every literal in `.rodata`. `func_001B4E90` (`"Bullet.c"`) matches with it and links
  at the original address. Added to the build and to `tools/mwcc_try.py`'s default.
- Data sections MWCC emits [V]: one `.rodata` section per jump table (16-aligned) and per
  string literal (aligned 16 if >= 16 bytes, else 8; 4 for <= 4 bytes), placed before the code section of the function that
  uses them; `static const` tables 16-aligned; float constants are built with
  `lui`+`mtc1` (no data); variables in `.data`/`.sdata` (<= 8 bytes)/`.bss`/`.sbss`.
  Within an object, data sections keep source order, which is why the game's data follows
  function order (`docs/segments.md` section 4).
- Sizes [V]: `int` 4, `long` 8, `long long` 8, pointer 4, `short` 2, `enum` 4; plain `char`
  is signed by default.
