# Toolchain

Everything runs inside one Docker image defined in `docker/Dockerfile`, with one
exception: the one-time disc extraction (`tools/extract_iso.py`) runs on the host and
needs Python 3 with the `pycdlib` package (`docs/build.md`). The repo is mounted at
`/work` inside the container.

The game's compiler is not part of the image: `tools/fetch_compilers.sh` downloads it
into `tools/compilers/` (git-ignored), and `docs/compiler.md` says which build it is and
how it was identified. Sections 6 and 8 below are the notes from that search.

## 1. Commands

| What | Git Bash | PowerShell |
| --- | --- | --- |
| Build / rebuild the image | `tools/dk.sh --build` | `.\tools\dk.ps1 --build` |
| Show tool versions | `tools/dk.sh --versions` | `.\tools\dk.ps1 --versions` |
| Shell in the container | `tools/dk.sh --shell` | `.\tools\dk.ps1 --shell` |
| Run one command | `tools/dk.sh <cmd> [args]` | `.\tools\dk.ps1 <cmd> [args]` |
| Smoke test | `tools/smoke_test.sh` | `.\tools\dk.ps1 bash /work/tools/smoke_test.sh` |

- Image tag: `sw2-decomp-toolchain:latest` (override with `SW2_IMAGE`). First build
  takes about 1-2 minutes. Image size: about 765 MB on disk (190 MB compressed).
- The working directory in the container follows your current directory when
  that directory is inside the repo (`cd tools; ../tools/dk.sh pwd` prints
  `/work/tools`); otherwise it is `/work`.
- Paths with spaces work when quoted:
  `tools/dk.sh ls -l "/work/Samurai Warriors 2 (USA).iso"`.
- Piping works: `echo hi | tools/dk.sh cat`. The exit code of the command is
  passed back.
- Use `bash -c '...'` for pipes, globs, `&&` and so on inside the container.

### Pitfalls the wrappers deal with

- **MSYS path conversion (Git Bash).** Git Bash rewrites arguments that look like
  POSIX paths (`/work/x` becomes `C:/Program Files/Git/work/x`). `dk.sh` sets
  `MSYS_NO_PATHCONV=1` and `MSYS2_ARG_CONV_EXCL='*'`, and turns the repo path into
  `C:/...` form with `cygpath -m` for `docker -v`.
- **TTY.** `-t` is added only when stdin and stdout are terminals. Under mintty,
  `winpty` is used. `-i` is always on so stdin can be piped. Force with `DK_TTY=0|1`.
- **PowerShell argument quoting.** Windows PowerShell 5.1 breaks embedded double
  quotes, empty strings and trailing backslashes when it calls native programs.
  `dk.ps1` sends each argument as `b64:<base64>`. A small helper in the image,
  `docker/dk-exec`, decodes them and runs the command. Checked: `'x="a b"'`, `''`,
  `'C:\dir with space\'` and `-march=r5900` all arrive unchanged. `dk.ps1` reads
  `$args` itself, not through a `param()` block, so PowerShell does not try to
  treat `-o` or `-march=...` as its own parameters.
- **Piped text from PowerShell** is re-encoded by PowerShell (a BOM or CRLF can
  appear). Use `dk.sh` to pipe binary data or data that must stay exact.
- **Line endings.** `.gitattributes` forces LF. A `.sh` file with CRLF line endings
  fails in the container.
- **Bind-mount speed.** `/work` is a 9p (drvfs) mount of `C:\`. It is fine for
  splitting and building, but slower than the container's own filesystem. If
  builds get slow, put `build/` on a Docker volume.
- **64-bit inode numbers on `/work` (a risk for 32-bit compilers).** Files on `/work`
  have inode numbers above 2^32 (for example `23362423067179439`). An old
  32-bit Linux program that calls `stat()` without large-file support fails on them
  with `EOVERFLOW` ("Value too large for defined data type"). The CrystalOSD project
  reports this exact problem with native `ee-gcc` on WSL `/mnt/c`. If a native
  32-bit `ee-gcc` fails like this, compile in `/tmp` inside the container (copy the
  input in and the `.o` out), or keep the working tree on a Docker volume. wibo
  (for Windows compilers) is a modern static build and should not be affected,
  but this is not tested yet.

## 2. What is in the image

Base: `debian:trixie-slim`, pinned by multi-arch digest
`sha256:a72b4433de1cf7d6bae0c4cee74d0547f58601a643b3375f070c51600d63b6b2` (Debian 13).
Python packages are pinned exactly in `docker/requirements.txt` (transitive
dependencies included, and `pip check` passes). Upstream git tools are pinned to a
commit. Release binaries are pinned to a version and checked against a sha256.

| Tool | Version | Source |
| --- | --- | --- |
| GNU binutils `mips-linux-gnu-*` (as, ld, objcopy, objdump, readelf, nm, strip...) | 2.44 (deb `2.44-3cross1+nmu1+b1`) | Debian package `binutils-mips-linux-gnu` |
| decompals PS2 binutils `mips-ps2-decompals-*` | v0.10 (GNU binutils 2.40 + patches) | github.com/decompals/binutils-mips-ps2-decompals release, sha256 checked |
| splat (`splat64[mips]`) | 0.50.1 | PyPI |
| spimdisasm | 1.42.4 | PyPI |
| rabbitizer | 1.16.2 | PyPI |
| crunch64 / n64img / pygfxd / pypng | 0.6.2 / 0.3.3 / 1.0.5 / 0.20220715.0 | PyPI (splat `[mips]` extras) |
| pyelftools | 0.33 | PyPI |
| asm-differ (`asm-differ` = `diff.py`) | commit `0dd09af8f800` | github.com/simonlindholm/asm-differ; deps colorama 0.4.6, watchdog 6.0.0, levenshtein 0.27.5, cxxfilt 0.3.0 |
| m2c | commit `c632946b8cfb` | github.com/matt-kempster/m2c (+ graphviz 0.20.3) |
| objdiff-cli | 3.8.3 | github.com/encounter/objdiff release, sha256 checked |
| wibo | 1.2.0 (`wibo-i686`, static) | github.com/decompals/wibo release, sha256 checked |
| Python | 3.13.5 | Debian |
| ninja / make / git | 1.12.1 / 4.4.1 / 2.47.3 | Debian |
| host gcc / cpp | 14.2.0 | Debian (for helper tools, `cpp` for `.s` preprocessing and m2c context files) |
| i386 runtime | `libc6:i386`, `libstdc++6:i386`, `zlib1g:i386` | Debian (for 32-bit native `ee-gcc` builds, added later) |

`tools/dk.sh --versions` prints the full list (`/opt/toolchain-versions.txt`,
including `pip freeze`).

Not fully pinned: Debian point releases can update the apt packages when the image
is rebuilt (the base digest is pinned, but `apt-get update` fetches current trixie).
For byte-for-byte rebuilds of the image later, switch the apt sources to
`snapshot.debian.org`. What matters for matching is the binutils version, and that
is printed in the version list.

## 3. Assembling R5900 code: Debian's binutils is enough

Debian's `binutils-mips-linux-gnu` 2.44 fully supports `-march=r5900`. **No custom
build of binutils was needed.** Checked in the smoke test and in a separate probe:

- 128-bit `lq` / `sq`
- the whole MMI set we tried: `paddw`, `pextlw`, `pcpyld`, `por`, `plzcw`, `pmfhl.lw`
- 3-operand `mult` / `multu`
- pipeline-1 ops: `mult1`, `madd1`, `div1`, `mflo1`
- `mfsa` / `mtsa`, `sync.p`, `ei` / `di` / `eret`
- VU0 macro mode: `qmfc2`, `qmtc2`, `lqc2`, `sqc2`, `vadd.xyzw`, `vcallms`

All of these assemble, and objdump (`-m mips:5900`) reads them back correctly. An
unknown opcode is still rejected. The encodings were also checked by hand against
the EE Core instruction formats and decoded independently with rabbitizer.

With `-march=r5900 -mabi=eabi`, the object's ELF `e_flags` = `0x20924001`
(noreorder, 5900, eabi64, mips3).

The decompals fork is installed as a second toolchain because PS2 projects use it
(himuro, ssxdvd, decomp.me, and Persona 4 recommends it). What it adds:

- `as --align-section=SECTION:ALIGN`
- `as -mbranch-relocs` / `-mno-branch-relocs`
- `objdump` support for MWCC objects: the custom `R_MIPS15_S3` relocation, line
  and debug info, and DVP relocations
- named EABI registers in `objdump`

On the smoke test it gives the same `.text` bytes as Debian's `as`.

## 4. Smoke test (`tools/smoke_test.sh`)

It needs no game data. It checks seven things:

1. EE code (MMI, 128-bit load/store, 3-operand mult, pipeline-1 ops, VU0 macro
   mode) assembles to the expected words.
2. The code links at `0x00100000`, and `readelf` / `objcopy` work on the result.
3. rabbitizer (R5900 mode) agrees with every word.
4. spimdisasm (`elfObjDisasm --instr-category r5900`) disassembles the linked ELF.
5. **splat round trip, PS2 "whole file" style.** The toy ELF's header is split as a
   `databin`, its code and data as `asm` / `data` / `rodata` / `bss`, and its
   trailing symtab and section headers as a `databin`. Then: re-assemble, link with
   the linker script splat wrote, run `objcopy -O binary`, and the result is
   **byte-identical to the original ELF**. This is the same method we will use for
   Milestone 1.
6. decompals `as` gives the same `.text` bytes as Debian's.
7. A report (no pass/fail) on the R5900 short-loop workaround.

Result on 2026-11-20 (image `f52d4a3356e0`): **PASS**.

```
== tool versions
  [INFO] GNU assembler (GNU Binutils for Debian) 2.44
  [INFO] GNU ld (GNU Binutils for Debian) 2.44
  [INFO] splat 0.50.1
  [INFO] spimdisasm 1.42.4
  [INFO] rabbitizer 1.16.2
  [INFO] objdiff-cli 3.8.3
  [INFO] GNU assembler (GNU Binutils) 2.40 [decompals PS2 fork]
  [INFO] wibo: wibo 1.2.0 (Linux i686)
  [INFO] m2c: ok
  [INFO] asm-differ: ok
== 1-2. assemble + link R5900 code
  [PASS] as -march=r5900 assembled smoke.s
  [PASS] ld linked smoke.elf
  [PASS] objcopy -O binary (.text)
  [PASS] readelf: Machine = MIPS
  [PASS] readelf: entry = 0x100000
  [PASS] readelf: e_flags has 5900 (0x20924001, noreorder, 5900, eabi64, mips3)
  [PASS] .text VMA = 0x00100000
  [INFO] +0x44: 00a61819 (multu rd,rs,rt) encoded correctly by gas; rabbitizer 1.16.2 cannot decode it (known gap) -> '.word       0x00A61819'
  [PASS] all 20 instruction words have the expected encoding, rabbitizer (R5900) decodes each one as expected
== 4. spimdisasm on the linked ELF
  [PASS] spimdisasm elfObjDisasm -> spim_out/smoke.text.s
== 5. splat round trip (whole-file split -> rebuild -> byte compare)
  [INFO] splat produced 6 objects: build/asm/data/elf_header.s.o, build/asm/text.s.o, build/asm/data/data.data.s.o, build/asm/data/rodata.rodata.s.o, build/asm/data/bss.bss.s.o, build/asm/data/elf_trailer.s.o
  [PASS] splat split + assemble
  [PASS] splat/spimdisasm emitted real EE mnemonics in asm/text.s (not .word)
  [PASS] rebuilt file is byte-identical to the original ELF (sha1 1dad152b392f10249af48385744c2cbadd9c09c3, 4824 bytes)
== 6. decompals PS2 binutils give identical .text
  [PASS] mips-ps2-decompals-as .text == mips-linux-gnu-as .text
== 7. R5900 short-loop erratum handling (informational)
  [INFO] loop_noreorder.s: default (fix on) = 20 bytes, -mno-fix-r5900 = 20 bytes
  [INFO] loop_reorder.s: default (fix on) = 24 bytes, -mno-fix-r5900 = 20 bytes

SMOKE TEST: PASS
```

The test is deterministic: the toy ELF has the same sha1 on every run.
`SMOKE_KEEP=1 tools/smoke_test.sh` keeps the generated files (the splat yaml,
`asm/`, the linker script) in `build/smoke_test/`. They are a small working example
of the configure-and-build flow.

### Findings from the smoke test

- **rabbitizer 1.16.2 cannot decode the EE's 3-operand `multu rd, rs, rt`** when
  `rd != 0`. Its R5900 table overrides only `mult`. As a result, spimdisasm and
  splat emit **the whole function as `.word`** (marked "invalid instruction").
  The bytes still match, but the function cannot be read. In practice ee-gcc
  usually uses `mult` for 32-bit products, so this may be rare in the game. If it
  shows up, fix it upstream in rabbitizer, or add the function to splat's
  allow-list.
- **`-mfix-r5900` is on by default** in gas with `-march=r5900`. It only matters in
  `.set reorder` mode: gas then refuses to fill the branch delay slot of a short
  loop (24 bytes instead of 20). splat writes `.set noreorder`, so split asm is not
  affected. It does matter when assembling compiler output written in reorder
  mode. If the original assembler did not apply this workaround, use
  `-mno-fix-r5900`. sly1 has the opposite problem, with the old assembler (see
  "Known pitfalls" in section 7).

## 5. Typical commands (inside the container)

```sh
# assemble (as used by sly1 / ssxdvd)
mips-linux-gnu-as -EL -march=r5900 -mabi=eabi -no-pad-sections -Iinclude -o out.o in.s
#   add -G0 if the code was built with -G0 (no gp-relative small data)
#   .s files that use #include / #define: cpp -Iinclude in.s | mips-linux-gnu-as ... -o out.o
# link with the splat linker script, then rebuild the whole file and compare
mips-linux-gnu-ld -EL --no-warn-rwx-segments -T undefined_syms_auto.txt \
    -T undefined_funcs_auto.txt -T game.ld -Map build/game.map -o build/game.elf
mips-linux-gnu-objcopy -O binary build/game.elf build/SLUS_xxx.yy
sha1sum -c config/checksum.sha1
# inspect
mips-linux-gnu-objdump -d -m mips:5900 file.o
spimdisasm elfObjDisasm --instr-category r5900 SLUS_xxx.yy outdir/
splat split config/sw2.yaml
```

## 6. Adding a compiler later

- Do **not** bake a compiler into the image. Proprietary compilers must not be
  committed or published. Download into `tools/bin/compilers/<decomp.me id>/`, for
  example `tools/bin/compilers/ee-gcc2.96/`. `/tools/bin/` is already in
  `.gitignore`. Inside the container the folder is
  `/work/tools/bin/compilers/<id>/`. Write a small `tools/get_compiler.sh` that
  downloads a pinned asset, checks its sha256 and unpacks it.
- Native Linux `ee-gcc` builds (2.9-99xxxx, 2.96, 3.2-03xxxx/04xxxx) run directly,
  for example `.../bin/ee-gcc -c -B .../bin/ee- ...`. The image already has the
  i386 libraries they are expected to need. Watch for the inode/`EOVERFLOW` risk
  in section 1.
- Windows builds (SN `ee-gcc.exe` 2.95.x, `mwccps2.exe`, ProDG) run through
  `wibo` (already in the image): `wibo .../mwccps2.exe -c ...`. If wibo cannot run
  a particular exe, the fallback is to add `wine` (Debian `wine32`) to the image.
  Do this only if it is needed.
- If the compiler turns out to be MWCC, also add `mwccgap` (github.com/mkst/mwccgap,
  the `INCLUDE_ASM` processor for MWCC). Set splat `compiler: MWCCPS2`.

## 7. Byte-identical rebuild: how PS2 projects do it

There are two strategies.

**A. Whole-file split (sly1, ssxdvd).** This is what our Milestone 1 gate needs.
The splat yaml covers the ELF file from offset 0:

```yaml
segments:
  - [0, databin, elf_header]          # ELF header + program headers + padding
  - name: main
    type: code
    start: 0x1000                     # file offset of .text
    vram: 0x100000
    bss_size: 0x...
    subsegments: [...]
  - [0x..., databin, elf_trailer]     # .mdebug/.comment/.symtab/.shstrtab/section headers
  - [<file size>]
```

Link with the splat linker script. Each segment is placed with
`AT(<seg>_ROM_START)`, that is, at its file offset. Then
`objcopy -O binary linked.elf OUT` gives the original file **byte for byte**, and
the check is the sha1 of the whole ELF. Header fields (`e_flags`, `e_entry`, the
program headers), `.reginfo`, `.mdebug` and the symtab are all inside the binary
blobs, so they cannot differ. Only the loadable bytes are rebuilt from asm or C.
The smoke test does exactly this.

**B. ROM split (`splat create_config`, Persona 4).**
`python3 -m splat create_config SLUS_xxx.yy` writes a yaml and a `.rom`, made with
`mips-linux-gnu-objcopy -O binary --gap-fill=0x00 SLUS_xxx.yy SLUS_xxx.yy.rom`.
This splits only the loadable bytes. The build then makes a "proper" ELF with its
own headers, and the check compares only the loadable image (`image.bin`). This
is better for shiftability, but it does **not** give an ELF identical to the
original.

`create_config` is still useful at the start, to learn the layout: the section
list, `gp_value` and `ld_gp_expression` read from `.reginfo`, the compiler guess
(EEGCC, or MWCCPS2 if a `.mwcats` section exists), and `section_order`. Take its
findings and write the strategy-A yaml by hand.

### Key splat options for PS2

| Option | Typical value | Notes |
| --- | --- | --- |
| `platform` | `ps2` | |
| `compiler` | `EEGCC` or `MWCCPS2` | EEGCC: `align_on_branch_labels` (emits `.align 3` like ee-gcc). MWCCPS2: `uses_include_asm=False` |
| `basename`, `target_path`, `elf_path`, `base_path` | | `target_path` = the original ELF for strategy A |
| `section_order` | e.g. `[.text, .vutext, .data, .vudata, .rodata, .gcc_except_table, .lit8, .lit4, .sdata, .sbss, .bss, .vubss]` | use the order the real ELF has |
| `auto_link_sections` | `[.data, .rodata, .bss]` (+ `.sdata`, `.sbss`...) | |
| `gp_value` / `ld_gp_expression` | from `.reginfo` | only needed when the code uses `$gp`-relative data (not built with `-G0`); `use_gp_rel_macro_nonmatching` controls how `%gp_rel` is emitted |
| `subalign` | `null` or `8` / `16` | wrong subalign breaks matching; `null` uses each object's own alignment |
| `ld_bss_is_noload` | `True` (default) | |
| `find_file_boundaries` | `True` for exploring, `False` once splits are known | |
| `disasm_unknown`, `rodata_string_guesser_level`, `migrate_rodata_to_functions`, `pair_rodata_to_text` | | data handling |
| `create_undefined_funcs_auto` / `create_undefined_syms_auto` | `True` | the linker gets these with `-T` |
| `symbol_addrs_path` | `config/symbol_addrs.txt` | missing files are skipped **without a warning** (ssxdvd notes this) |
| `generate_asm_macros_files` | `True` at first, then own `include/macro.inc` | |

splat maps `.vutext` and `.vudata` to `textbin` and `databin` (no real VU support
yet). It skips `.reginfo` when splitting.

### Assembler and linker flags used by the reference projects

- `as`: `-EL -march=r5900 -mabi=eabi -no-pad-sections -Iinclude`. sly1 and ssxdvd
  write `-march=5900`, which is the same. `-no-pad-sections` stops gas from padding
  section sizes up to their alignment, which matters for matching. Use `-G0` for
  `-G0` code.
- `ld`: `-EL -T undefined_syms_auto.txt -T undefined_funcs_auto.txt -T <game>.ld -Map <map> --no-warn-rwx-segments`
  (binutils 2.39 and later warn about RWX segments).
- Final step: `objcopy -O binary`, then `sha1sum -c`.
- After compiling each object, sly1 and ssxdvd run `strip <obj> -N dummy-symbol-name`.
  This passes the old compiler's object through modern BFD once. We assume this
  normalises the symbol tables of old `ee-as` objects, which modern `ld` otherwise
  complains about. This is not verified here.

### Known pitfalls

- **Short-loop workaround in old EE assemblers.** In sly1, the assembler of the
  original toolchain (ee-gcc 2.95.2 SN, run through wibo or wine) adds NOPs around
  short loops in some functions, even in `INCLUDE_ASM` code. sly1 replaces the
  branch instructions in about 20 affected functions with raw `.word`s (see
  `PROBLEMATIC_FUNCS` in their `configure.py`). Modern gas only does this in
  reorder mode (section 4).
- **`.reginfo`** (type `MIPS_REGINFO`) holds the gp value. In strategy A it lives
  in the header or trailer blob. In strategy B, discard it or regenerate it.
- **`.mdebug` / stabs / `.comment`** from old toolchains: in strategy A they are in
  the trailer blob. Do not let `ld` create or keep its own `.MIPS.abiflags`,
  `.pdr` or `.gnu.attributes` in the loadable area (put them in `/DISCARD/`).
- **`e_flags`**: GNU as gives `0x20924001` for `-march=r5900 -mabi=eabi`. Compare
  with the game's ELF header (`docs/triage.md`). In strategy A this does not matter.
- **Section alignment**: `.text` in an EE ELF usually starts at file offset
  `0x1000`, vram `0x100000`. Real files have padding between sections. Model it in
  the yaml or with `subalign`, `ld_align_*` and `ld_fill_value`.
- **MWCC objects** use custom relocations and a `.mwcats` section. Use decompals
  `objdump` to read them. MWCC needs `mwccgap` for `INCLUDE_ASM`.
- **The VU micro-code area** (`.vutext`, `.vudata`) is kept as binary for now.

## 8. Research notes: where the candidate compilers come from

There are two main sources, and decomp.me uses both:

1. The GitHub release `compilers` of **github.com/decompme/compilers**
   (`https://github.com/decompme/compilers/releases/download/compilers/<asset>`).
   These are plain tarballs, and most PS2 decomps download from here.
2. **OCI packages** `ghcr.io/decompme/compilers/<platform>/<compiler id>:latest`.
   The current decomp.me backend (`cromper/compilers/download.py`) pulls these.
   They include some ids that have no tarball in the release.

The list of ids is in decomp.me's `cromper/compilers/compilers.linux.yaml`, under
`ps2:`. How each one is run is in `cromper/cromper/compilers.py`.

### 8.1 Sony/Cygnus ee-gcc 2.9 (EE GCC "2.9-ee-99xxxx"), 1999-2001 SDK

- Release assets: `ee-gcc2.9-990721.tar.xz`, `ee-gcc2.9-991111.tar.xz` (also
  `.tar.gz`), `ee-gcc2.9-991111a.tar.xz`, `ee-gcc2.9-991111-01.tar.xz`,
  `ee-gcc2.9-991111-01-dtls13010.tar.gz`. All about 2-5 MB.
- These are native Linux binaries. decomp.me runs
  `${DIR}/bin/ee-gcc -c $FLAGS in.c -o out.o`; for 990721 it adds `-B ${DIR}/bin/ee-`.
  decomp.me installs `libc6-dev-i386`, so the binaries are probably 32-bit (not
  checked, since nothing was downloaded).
- Used by: himuro (Fatal Frame, Tecmo 2001) with `ee-gcc2.9-991111-01`; CrystalOSD
  (OSDSYS) with `ee-gcc2.9-991111`, `-O2 -G0`; ssxdvd (SSX, EA 2001) with
  `ee-gcc2.9-991111-01`, `-O2 -fno-edge-lcm -fomit-frame-pointer`.

### 8.2 SN Systems ee-gcc 2.95.x (ProDG for PS2 compiler)

- Release assets: `ee-gcc2.95.2-273a.tar.gz`, `ee-gcc2.95.3-114.tar.gz`,
  `ee-gcc2.95.3-136.tar.gz`. Only as OCI packages: `ee-gcc2.95.2-274`,
  `ee-gcc2.95.3-107`.
- These are Windows exes, run through wibo:
  `wibo ${DIR}/bin/ee-gcc.exe -c -B ${DIR}/lib/gcc-lib/ee/2.95.x/ $FLAGS in.c -o out.o`.
- Full ProDG for PS2 toolchains are mirrored by AngheloAlf on GitHub:
  - `AngheloAlf/SN-Systems-ProDG_for_PS2_3.01`: GCC 2.95.3, SN BUILD v1.36
  - `AngheloAlf/sce_ps2_sdk_24`: GCC 2.95.2 SN BUILD v2.74, and GCC 2.95.3 SN BUILD 1.14

  rac1-decomp clones both and runs them through Wine (it also uses SN's own
  `make.exe`, `ee-as.exe` and `ee-ld.exe`).
- Used by: sly1 (Sly Cooper, 2002) with `ee-gcc.exe` 2.95.2, `-x c++ -O2 -G0 -ffast-math`;
  rac1-decomp (Ratchet & Clank) with SN ProDG.
- Warning: the decomp.me assets `ProDG-v3.5/3.7/3.9.3` and `prodg_35..393` are the
  **GameCube** ProDG (`ngccc.exe`), **not PS2**.

### 8.3 Sony ee-gcc 2.96 and 3.2 (newer SDKs, 2001-2005)

- Release assets: `ee-gcc2.96.tar.xz`, `ee-gcc3.2-030210-beta2.tar.gz`,
  `ee-gcc3.2-030926.tar.gz`, `ee-gcc3.2-040921.tar.xz`.
- Native Linux. decomp.me runs `${DIR}/bin/ee-gcc -c -B ${DIR}/bin/ee- $FLAGS in.c -o out.o`.
- Used by: Persona 4 (2008), whose CRI and other GCC units use ee-gcc 2.96 with
  `-O2 -G0`. For a 2006 game, `ee-gcc3.2-040921` is a plausible candidate by date.

### 8.4 Metrowerks CodeWarrior for PS2 (`mwccps2.exe`)

- Release assets, all `mwcps2-<ver>-<yymmdd>.tar.gz`, about 1-2.5 MB:
  2.3.3-000906, 2.4-001213, 3.0-011126, 3.0.1-020123, 3.0.3-020716,
  3.0b38-030307, 3.0b50-030527, 3.0b52-030722, 3.0.1b44-030325,
  3.0.1b51-030512, 3.0.1b74-030811, 3.0.1b75-030916, 3.0.1b87-031208,
  3.0.1b95-040309, 3.0.1b103-040528, 3.0.1b119-040914, 3.0.1b145-050209,
  3.0.1b151-050317, 3.0.1b198-051011, 3.0.1b205-051227, 3.0.1b210-060308.
- Only as OCI packages: `mwcps2-2.3-991202` (`mwccmips.exe`) and
  `mwcps2-3.0b22-020926`.
- Windows exes, run through wibo:
  `wibo ${DIR}/mwccps2.exe -c $FLAGS -nostdinc -stderr in.c -o out.o`.
- Used by: Persona 4, where the Atlus game code uses MWCCPS2 3.0.1 build 210 with
  `-O2`, and RenderWare 3.7 uses build 119 with `-O4,p -inline auto`. Persona 4
  also uses the decompals binutils and wibo.
- For a 2006 game, builds 145 to 210 (2005 to early 2006) are the most plausible.
- A game built with MWCC usually has a `.mwcats` section in its ELF. splat's
  `create_config` uses this to choose `compiler: MWCCPS2`.

### 8.5 How to decide

The triage agent's look at the ELF tells us most of this:

- A `.comment` section and gcc strings such as `GCC: (GNU) 2.96 ...`, or
  SN/ProDG version strings, point to ee-gcc.
- A `.mwcats` section, or names typical of the Metrowerks runtime (for example
  `__destroy_global_chain` or `__register_global_object`), point to MWCC.
- The `.mdebug` or stabs format and the libsn / libgcc versions help to narrow it
  further.

## 9. Reference projects looked at

| Project | Game | Compiler | Build | Rebuild check |
| --- | --- | --- | --- | --- |
| [TheOnlyZac/sly1](https://github.com/TheOnlyZac/sly1) | Sly Cooper (2002) | SN ee-gcc 2.95.2 (`ee-gcc.exe` via wibo or wine), C++ | `configure.py` (splat API + ninja_syntax) and ninja | strategy A: `[0, databin, elf_header]`, `objcopy -O binary`, sha1 of the whole ELF |
| [ssxdecomp/ssxdvd](https://github.com/ssxdecomp/ssxdvd) | SSX (2001) | ee-gcc 2.9-991111-01 (native) | `configure.py` and ninja; **decompals binutils** | strategy A, sha1 |
| [mikompilation/himuro](https://github.com/mikompilation/himuro) | Fatal Frame (2001) | ee-gcc 2.9-991111-01, `-O2 -g2 -gstabs` | `configure.py`; decompals binutils (`CROSS = "mips-ps2-decompals-"`) | splat-based |
| [OpenRAC/rac1-decomp](https://github.com/OpenRAC/rac1-decomp) | Ratchet & Clank (2002) | SN ProDG 3.01 / SDK 2.4 toolchain (AngheloAlf mirrors) through Wine in Docker | splat (`compiler: EEGCC`, `platform: ps2`) and SN make | own sha1 and layout checks |
| [Raikaru/Persona4-Decompilation](https://github.com/Raikaru/Persona4-Decompilation) | Persona 4 (2008) | MWCCPS2 3.0.1 b210 and b119, ee-gcc 2.96 | Makefile and Python tools; decompals binutils; wibo | strategy B: `image.bin` (loadable bytes) |
| CrystalOSD by JeanxPereira (OSDSYS; found by web search, repo not opened) | PS2 BIOS menu | ee-gcc 2.9-991111 `-O2 -G0`, native | | notes the WSL `/mnt/c` `stat()` `EOVERFLOW` problem |
| [decompme/decomp.me](https://github.com/decompme/decomp.me) | | all PS2 compilers above | `cromper` runs ee-gcc natively and the `.exe`s through wibo 1.2.0, with decompals binutils v0.8 | |

splat's own PS2 guide is [docs/Quickstart-Elf.md](https://github.com/ethteck/splat/blob/main/docs/Quickstart-Elf.md)
(strategy B); its options are in [docs/Configuration.md](https://github.com/ethteck/splat/blob/main/docs/Configuration.md).
splat's PS2 ELF reader is `src/splat/util/ps2/ps2elfinfo.py`.

## 10. Not verified yet

- Running any compiler: none was downloaded, by design.
- Whether the native `ee-gcc` builds are 32-bit, and whether the `/work` inode
  problem really hits them.
- That the `strip -N dummy-symbol-name` trick is needed with Debian's binutils 2.44.
- The 9p bind-mount speed on a full split of the real ELF (about 4 MB of code). It
  is expected to be fine.
