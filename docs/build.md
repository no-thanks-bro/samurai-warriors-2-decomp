# Build

Rebuilds the boot ELF `SLUS_214.62` from C (where decompiled) and the splat split
(everything else), and checks that it is byte-identical to the original
(sha1 `fbf675a6e7b35440f08999acb01f9b34c5cb0eb4`). Everything except the one-time
disc extraction runs in the toolchain container (`docs/toolchain.md`). How to decompile
functions: `docs/decomp_guide.md`.

## From a clean checkout

You need:

- your own copy of the game: the ISO of *Samurai Warriors 2* (USA, `SLUS-214.62`);
- Docker, running (on Windows: Docker Desktop);
- a bash shell with `curl`, `sha256sum` and `tar` (on Windows: Git Bash);
- Python 3 with `venv` on the host, for the disc extraction only;
- network access for the first run (the image build, the `pycdlib` package, the compiler
  download from the `decompme/compilers` releases on GitHub);
- about 4.5 GB of free disk space for the extracted disc.

```sh
tools/dk.sh --build                                   # once: toolchain image
python -m venv .venv                                  # once: host Python for the next step
.venv/Scripts/python -m pip install pycdlib           # once (Linux/macOS: .venv/bin/python)
.venv/Scripts/python tools/extract_iso.py "Samurai Warriors 2 (USA).iso" disc   # once: the disc -> disc/
tools/fetch_compilers.sh mwcps2-3.0.1b210-060308      # once: the compiler (git-ignored)
tools/dk.sh python3 configure.py                      # splat split + build.ninja  (~20-30 s)
tools/dk.sh ninja                                     # compile, assemble, link, objcopy, check (~30 s)
tools/dk.sh ninja progress                            # % of game code in matching C
```

The extraction step takes the path of your ISO (put the file in the repo root, where
`*.iso` is git-ignored, or pass its full path in quotes). It extracts the whole disc,
about 4.3 GB, into `disc/`; the build uses only `disc/SLUS_214.62`.

The last line of `ninja` is the check, e.g.

```
OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches disc/SLUS_214.62 (2739504 bytes)
```

On a mismatch it prints `FAIL`, the first differing file offset, its vaddr
(`offset - 0x800 + 0x100000`), the nearest symbol from `build/SLUS_214.62.map`
and both words; `ninja` then exits non-zero. `tools/dk.sh ninja check` re-runs only
the check. PowerShell: `.\tools\dk.ps1` takes the place of `tools/dk.sh` in the container
steps; the compiler download is a bash script, so run it (and the two `.venv` lines as
written) from Git Bash.

Verified 2026-12-02 on Windows 11 (Git Bash, Docker Desktop): a fresh clone and exactly
these steps give the OK line and the current progress number; the compiler archive was
downloaded and matched `tools/compilers.sha256`. Not verified: a first image build
without Docker's layer cache, the PowerShell route, Linux and macOS hosts.

## Times (Windows 11, Docker Desktop, repo on the 9p mount)

| step | time |
| --- | --- |
| `configure.py --clean` (splat writes ~1,100 files) | 26-30 s |
| full `ninja` after configure (454 objects, 19 C units, ~650 INCLUDE_ASM functions) | 10-14 s |
| `ninja` after editing one C unit with 126 INCLUDE_ASM lines (`sc_ctrl.c`) | 5.7-8.5 s |
| `ninja` after editing a small or all-C unit (`file.c`) | 3.6-5.4 s |
| `ninja` with nothing to do | 2.2-3.3 s |
| `mwcc_try.py` on one file | ~1.5 s |
| `ninja` after a header edit (all 52 C units, 474 objects; batch 52) | 27.6-28.0 s (the first run after the change took 66 s, cause not checked) |
| `ninja` with nothing to do (batch 52) | 2.4-2.8 s |
| `configure.py` in a fresh clone (65 C units, 484 objects; 2026-12-02) | 42 s |
| first full `ninja` in a fresh clone (65 C units, 484 objects; 2026-12-02) | 28 s |
| `configure.py` before batch 271 (205 C units, split written straight into the repo) | 70 s; the next `ninja` rebuilt 305 of 306 steps (40 s) |
| `configure.py` since batch 271, a split with nothing changed | 21 s (split 13 s, copy-back 3 s); next `ninja` 2 s, 1 step |
| `configure.py` since batch 271, split skipped (stamp current) | 5-7 s |
| `configure.py` + `ninja` after one new row in `config/units.csv` (batch 271 test) | 21 s + 5 s (the new unit's CC, LD, OBJCOPY, CHECK) |
| `tools/verify.sh` with nothing changed (batch 271) | 43 s (configure 5, ninja 3, units 35) |
| `tools/verify.sh --clean` (batch 271) | 112 s (configure 31, ninja 47, units 34) |

(Ranges = two measuring rounds on 2026-11-21, batch-52 rows 2026-11-28. Before the switch
to units, one big `text.s` took ~18 s to assemble on every change.)

About 1 s of each is container start. The compiler is copied to `/tmp` in the container
(order-only ninja edge `/tmp/sw2_mwcc/mwccps2.exe`), since wibo runs it ~15x faster
from there. Option: keeping `build/` on a Docker volume
(`DK_DOCKER_ARGS="-v sw2_build:/work/build" tools/dk.sh ...` for every command, configure.py
included) measured full 9.0 s / one small unit 2.5 s / nothing 2.4 s, but `build/` is then
invisible on the host; not the default.

## What is where

| path | what | in git |
| --- | --- | --- |
| `config/SLUS_214.62.yaml` | splat config: segments, options (text as one asm block; configure.py expands it) | yes |
| `config/file_map.csv`, `config/functions.csv` | unit and function map (`tools/segmap.py`, not edited by hand) | yes |
| `config/units.csv` | **C units**: name, text range, data ranges the C object provides | yes |
| `config/compiler.txt` | compiler id + flags: the one place both the build and `mwcc_try.py` read | yes |
| `config/symbol_addrs.txt` | symbol names (hand-written part + imported block) | yes |
| `config/reloc_addrs.txt` | relocation overrides (`MIPS_NONE` = keep raw number) | yes |
| `configure.py` | units -> `build/splat.yaml`, splat, post-split fixups (since batch 241 also: absolute entries for `D_` names of `config/symbol_addrs.txt` that only a C unit's unlinked data file defines), `build.ninja` | yes |
| `src/<unit>.c` | our C: decompiled functions + `INCLUDE_ASM` lines for the rest | yes |
| `include/common.h`, `include/*.h` | our headers (rules: `docs/decomp_guide.md` section 4; what each declares: `docs/guide/headers.md`) | yes |
| `include/include_asm.inc` | prelude mwccgap puts before each INCLUDE_ASM .s file | yes |
| `include/macro.inc` | asm macros (regenerated by splat) | yes |
| `tools/cc.py` | compile one C unit (mwccgap + object fixes/checks) | yes |
| `tools/mwcc_try.py`, `funcasm.py`, `m2c.py`, `refs.py`, `rodata_range.py`, `progress.py`, `import_names.py` | per-function tools (`docs/decomp_guide.md`) | yes |
| `asm/<unit>.s` | asm units; `asm/text_<ADDR>.s` code outside any unit | **no** |
| `asm/nonmatchings/<unit>/<func>.s` | functions of C units still in asm (INCLUDE_ASM) | **no** |
| `asm/matchings/<unit>/<func>.s` | original asm of functions already in C (reference) | **no** |
| `asm/data/` | shared data chunks `<kind>_<ADDR>.<kind>.s`, VU blobs, ELF header/trailer | **no** |
| `assets/` | binary blobs | **no** |
| `build/` | `splat.yaml`, objects, `SLUS_214.62.ld`, `undefined_*_auto.txt`, map, ELF, rebuilt file | **no** |
| `build.ninja` | generated | no |

Editing the yaml, `units.csv`, `file_map.csv`, `compiler.txt` or the two symbol txt files makes the next
`ninja` re-run `configure.py` (and so the split) by itself. `configure.py --skip-split`
only rewrites `build.ninja`; `--clean` deletes `asm/ assets/ build/` first; `--force` splits
even when the stamp below says nothing changed. `asm/` is always made equal to a fresh split
(it is all generated).

### How configure avoids rebuilds (batch 271)

Before batch 271 a configure deleted `asm/` and let splat write its ~5,100 files into the
repo: about 70 s on the bind mount, and every file got a new mtime, so the next `ninja`
rebuilt nearly every object (305 of 306 steps) - every promotion paid this, and paid it
twice (see the restat point below). Now:

- **The split runs beside the repo.** `configure.py` copies what splat reads (the target
  binary, `config/symbol_addrs.txt`, `config/reloc_addrs.txt`, `include/macro.inc`, each C
  unit's `src/<unit>.c`) into a temporary directory in the container, writes
  `build/splat.yaml` there and runs splat and the fixups there (13 s instead of about 60 s).
- **Only differences go into the repo.** `asm/` and `assets/` are made equal to the new split
  (16 threads: files whose bytes differ or are new are written, files the split no longer
  makes are deleted, empty directories go); `build/splat.yaml`, `build/SLUS_214.62.ld`,
  `build/undefined_*_auto.txt` and `include/macro.inc` are written only when their bytes
  differ; a new unit's skeleton `src/<unit>.c` is created. Unchanged files keep their mtime,
  so ninja's own graph rebuilds only what changed. The line `configure.py: split beside the
  repo, copied back: asm/ N written, N deleted, N unchanged; ...` says what happened. A split
  that fails leaves the repo's `asm/` as it was. `build.ninja` is always rewritten (no object
  depends on it; only the regeneration edge looks at it).
- **The split is skipped when nothing it reads changed** (`build/configure_stamp.json`): a
  sha256 over `configure.py`, the generated `build/splat.yaml` text (so `units.csv`,
  `file_map.csv` and the base yaml), the target binary, the two symbol lists, the toolchain
  versions, and for each C unit what splat takes from its file (the functions splat's regex
  sees defined, the `INCLUDE_ASM` / `INCLUDE_RODATA` names, whether the file exists - computed
  with splat's own code), plus the size and mtime of every file the split wrote. Either one
  different = a full split. So an edit inside a C function, a header, a notes file does not
  re-split; a function moved between C and `INCLUDE_ASM`, a new unit row, a deleted or edited
  `asm/` file does. Tested in batch 271: a deleted `asm/` file and a stray new one each forced
  a split (which restored / removed them); a comment or body edit kept the digest, a removed
  `INCLUDE_ASM` line or a renamed definition changed it.
- **ninja is told that `build.ninja` is current.** ninja 1.12 remembers in `.ninja_log` the
  mtime `build.ninja` had when ninja itself last ran the configure edge, and re-runs
  `configure.py` while that recorded mtime is older than an input - even right after a
  configure run by hand. So `tools/verify.sh`'s configure was followed by a second one inside
  its `ninja` after every `units.csv` change (batch 259's 105-125 s "ninja" phases). A
  configure run by hand now ends with `ninja -t restat build.ninja`; the configure edge sets
  `SW2_FROM_NINJA=1` so that a configure run by ninja leaves the log to ninja.
- **`tools/verify.sh --clean`** is the same full check from nothing: it deletes `asm/`,
  `assets/`, `build/`, `.ninja_log` and `.ninja_deps`, runs `configure.py --clean` and a full
  build. The main session runs it at each checkpoint; the commit script keeps the incremental
  check.

Not done: a content-addressed object cache (not needed - with mtimes kept, ninja rebuilds
only the objects whose inputs changed).

## Dependencies (what makes `ninja` rebuild a C object)

A C object `build/src/<unit>.c.o` is rebuilt when any of these changes (checked 2026-11-28,
batch 52):

| change | why it rebuilds | checked |
| --- | --- | --- |
| `src/<unit>.c` | explicit input | |
| any header: `include/*.h`, `include/*.inc`, `src/*.h` | (a) implicit inputs of the build line: all `include/*.h` that existed when configure.py ran, plus `include_asm.inc` and `macro.inc`; (b) the depfile: after each successful compile the `cc` rule writes `$out.d` listing every `include/*.h`, `include/*.inc` and `src/*.h` existing at that moment (`deps = gcc`, kept in `.ninja_deps`; `tools/dk.sh ninja -t deps build/src/<unit>.c.o` shows it) | `touch include/types.h` -> 52 CC, OK; a header created after configure, included by `cmnparts.h`, then given an `#error` -> `FAILED: build/src/cmnparts.c.o` (before batch 52: the OK line) |
| an `INCLUDE_ASM` file `asm/nonmatchings/<unit>/<func>.s` | implicit input (listed by configure.py) | |
| `tools/cc.py` | implicit input | `touch` -> 52 CC (dry run) |
| flags (`cflags` in `config/compiler.txt`) | `build.ninja` is regenerated (configure edge), the `cc` command line changes, ninja rebuilds objects whose command changed | -O4 -> -O3 in build.ninja -> 52 CC, "command line changed" |
| compiler id (`cc` in `config/compiler.txt`) | it is in the command as `SW2_CC_ID=<id>` (the `/tmp` compiler copy is only an order-only input) | id edited in build.ninja -> 52 CC (dry run) |

Every compile records all headers, not the ones the unit really includes, so one header
edit rebuilds all C units (~28 s for 52 units; the per-unit include lists would need MWCC's
own dependency output through mwccgap). A header created after the last configure.py run is
a dependency of a unit from that unit's next compile on: any way of starting to use it
(editing a `.c` or an existing header to include it) causes that compile. Deleting a header
that is still in the build lines' static list stops ninja with "missing and no known rule"
until `tools/dk.sh python3 configure.py --skip-split` rewrites `build.ninja`. The first
`ninja` after batch 52's change rebuilt all C units once (new command, no `.ninja_deps` yet).

## How C and asm are mixed (decided 2026-11-21)

**Mechanism: mwccgap `INCLUDE_ASM` inside the unit's C file** (official repo
`github.com/mkst/mwccgap`, commit `147598b`, in the Docker image as `mwccgap`).

A C unit is one `src/<unit>.c` that holds the decompiled functions and one
`INCLUDE_ASM("asm/nonmatchings/<unit>", func_X);` line for each function still in asm,
in address order. `tools/cc.py` runs mwccgap: MWCC compiles the file, then compiles it
again with every INCLUDE_ASM replaced by a `nop` stub of the same size, GNU as assembles
each function's .s, and mwccgap copies bytes, relocations and symbols into the stubs.
The result is one MWCC object per unit whose `.text` sections are in source order, each
16-byte aligned like the original; the linker script puts `build/src/<unit>.c.o(.text)`
at the unit's address.

Why this and not the alternatives:
- byte-identical: every function keeps MWCC's own section layout/alignment; verified
  with 44 functions in C across 19 units, 3 of them entirely C (sha1 OK).
- simplest step per function: replace one line with C; no linker-script editing, no
  per-function bookkeeping. splat writes the C file with all the lines.
- fast: only the edited unit recompiles (one MWCC run + GNU as per INCLUDE_ASM).
- per-function asm objects interleaved by a generated linker script were rejected: MWCC
  names every function section `.text`, so ld cannot pick one function out of a C object
  without rewriting the object; that is what mwccgap already does, maintained upstream
  and used by other PS2 MWCC decomps.
- units without any C stay plain asm files (`asm/<unit>.s`, assembled directly): no
  mwccgap cost for the ~400 units nobody has started.

Units: `config/file_map.csv` gives every `.text` unit (asm by default, file
`asm/<map name without .c>.s`); `config/units.csv` lists the C units (they win where they
overlap; configure.py prints a note if their bounds differ from the map). Text no unit
covers becomes `asm/text_<ADDR>.s`. Asm units that start 8-aligned (23 GCC library
units) get their `.text` alignment lowered to 8 with objcopy after assembling.

Data: all data stays in shared chunks (`asm/data/<kind>_<ADDR>.<kind>.s`) except the
ranges a C unit claims in `units.csv` (`rodata`, `data`, `sdata` columns), which become
splat `.rodata`/... subsegments filled by the C object (`docs/guide/data.md`).
`.mwcats`, `.comment`, `.reginfo` and the like of the objects are dropped by the linker
script's `/DISCARD/ : { *(*) }` (the ELF trailer is a databin).

### Fixes applied by configure.py / tools/cc.py (why the bytes come out right)

1. **`cvt.w.s` -> `trunc.w.s`** (1,231). The EE's `cvt.w.s` always truncates; GNU as
   `-march=r5900` rejects `cvt.w.s` and encodes `trunc.w.s` as the same word.
2. **Self-defined symbols dropped from `undefined_*_auto.txt`** (178), so they stay
   section-relative (splat lists some symbols the asm defines itself).
3. **Per-function files** (`asm/nonmatchings/`): `$` added to VU0 special registers
   (`ACC`/`Q`/`I`/`R`; splat only does it for asm segments), and `nonmatching` lines in
   migrated `.rodata` removed (mwccgap's parser does not know them).
   `include/include_asm.inc` adds `.set noat`/`.set noreorder` and `macro.inc` (the
   per-function files have neither; gas must not reorder).
4. **Shared data chunks** start with `.align` = their start address's alignment (max 16),
   so ld puts back exactly the padding a preceding C object does not carry.
   Batch 249 (a C unit's `.data` range ending at 0x35D6F8, not 16-aligned): GNU as gives
   every object's `.data` an alignment of 16 that `.align` cannot lower, so (a) a `.data`
   chunk at an address that is not 16-aligned is assembled into the section `.data.chunk`
   and its linker-script entry names only that section (`fixup_data_chunks`), and (b) the
   linker script no longer lists the empty `.data` of the asm text units
   (`fixup_ld_empty_data`; /DISCARD/ takes them) - each of them padded to 16 too. Both
   were needed for tu_00106300 (data_0035D6F8 is the only such chunk so far); sha1 OK.
5. **`tools/cc.py` after mwccgap** (mwccgap 147598b was written for PSP):
   - migrated `.rodata` sections get the alignment of their original address (mwccgap
     forces 4; this game's MWCC aligns jump tables to 16) - verified necessary:
     without it `jtbl_0037B730` lands 8 bytes early;
   - labels of INCLUDE_ASM functions used by their own branches (global jump-table
     targets) get their function's `.text` section index back (mwccgap copies the index
     from the assembled object, which made ld resolve the branch to garbage: "relocation
     truncated to fit: R_MIPS_PC16");
   - refuses an object with data in a section the unit has no range for (clear message
     instead of a silent mismatch).

Other choices: `disasm_unknown: True` (an unknown opcode becomes one `.word`, not the
whole function); `_gp` comes from `ld_gp_expression: main_SDATA_START + 0x7FF0` so it
moves with the data; `as -G0` (all gp accesses are explicit `%gp_rel`); splat
`disassemble_all` (writes `asm/matchings/`); `use_legacy_include_asm: False`.

## Layout of the split (whole-file, docs/toolchain.md section 7, strategy A)

| file offset | vaddr | segment | type |
| --- | --- | --- | --- |
| 0x0 | - | `elf_header` (ELF + program headers + pad) | databin |
| 0x800 | 0x100000 | .text: 420 map units (`asm/<unit>.s` or `src/<unit>.c`) | asm / c |
| 0x256900 | 0x356100 | `vu1_mpg_00..14` (15 VU1 microcode DMA/MPG packets) | databin |
| 0x25DE00 | 0x35D600 | `.data` (incl. kernel-mode code near 0x360608) | data |
| 0x270900 | 0x370100 | `vu_mpg2_00..04`, second VU microcode block (to 0x374300) | databin |
| 0x274B00 | 0x374300 | `.rodata` (jump tables, strings, const tables) | rodata |
| 0x29C700 | 0x39BF00 | `.sdata` (= `_gp` - 0x7FF0) | sdata |
| - | 0x39C380 | `.sbss` (to 0x39C880) | sbss |
| - | 0x39C880 | `.bss` (to 0x615000, not in the file) | bss |
| 0x29CB80 | - | `elf_trailer` (.shstrtab, .comment, .reginfo, section headers) | databin |

Section bounds from `docs/segments.md` section 3. The second VU block is split only at
the 16-aligned addresses code refers to (a databin object is 16-aligned); its two
8-aligned labels `D_00371F58` and `D_003730E8` are absolute linker-script symbols.

## Quality checks

```sh
tools/dk.sh python3 tools/split_stats.py     # instructions vs .word, symbolic relocs, absolute syms
tools/dk.sh python3 tools/shift_test.py      # relink 0x40 higher; every changed word must be a reloc
```

(Both were written for the one-file split of Milestone 1 and not re-run after the
switch to units.)

Known leftovers: 283 `vsqrt` stay `.word` (the game's encoding differs from what
GNU as emits); 4 data words inside text at 0x139BD0; ~60 `lui` whose `%hi` MWCC
spilled to the stack with `sq` stay raw (spimdisasm cannot pair them); `D_615000`
(end of bss / heap start), a few masks (`D_FFFF`, `D_FFFFFF`) and the two VU labels
above are absolute.
