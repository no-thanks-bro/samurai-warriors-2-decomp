# STATE — Samurai Warriors 2 (PS2, USA) decomp

Working memory for the project. Read `CLAUDE.md` first (ground rules), then this.

## Goal (decided by Fable, 2026-11-20)

A **matching decompilation** of the main game executable on the disc:

- Milestone 1: split the ELF and rebuild it **byte-identical** from disassembly
  (sha1 of rebuilt ELF == original). This is the hard verification gate.
- Milestone 2+: replace assembly with C, function by function, keeping the build
  byte-identical. Progress number = % of code bytes that are matching C.
- "Done" = 100% of game code (non-library) in matching C. Realistically a very long
  road; the loop runs until the user says stop.

If the compiler turns out to be unobtainable or matching is impractical, fall back to
"functionally equivalent, documented C" and note the change here.

## Rules of thumb

- Game data (ISO, extracted files, ELF, generated asm) is never committed — see `.gitignore`.
- Everything must be reproducible from the ISO + this repo + documented tool setup.
- Tools go in project-local places only (`.venv/`, Docker image, `tools/`); nothing system-wide.

## Environment (checked 2026-11-20)

- Windows 11, Git Bash + PowerShell. Python 3.12. Docker Desktop running (Linux
  containers). WSL2 Ubuntu available. No native gcc/make/binutils on Windows.
- Plan: run the build toolchain (mips binutils, splat, compiler) in Docker.

## Key facts (from triage, 2026-11-21 — details in `docs/triage.md`)

- Boot ELF: `disc/SLUS_214.62`, 2,739,504 B, sha1 `fbf675a6e7b35440f08999acb01f9b34c5cb0eb4`.
  Stripped, no symbols, no debug info. One unnamed section holding the whole image
  (vaddr 0x100000, filesz 0x29C380, memsz 0x515000), entry 0x100008, gp 0x3A3EF0.
- Compiler: **Metrowerks CodeWarrior for PS2** (`.comment` = "MW MIPS C Compiler (2.4.1.01)").
  Language: **C** (45 `.c` file names in strings, no C++ markers).
- Text 0x100000–0x356100 (~2.45 MB, ~5,700–6,200 functions). Game code (MWCC) is mostly
  0x172000–0x356100 (~4,500 functions). Sony SDK 3.0.x libs (built with GCC) sit in
  islands between ~0x107000 and 0x172000, mixed with game files.
- After text: 15 VU1 microcode packets, then data / rodata / sdata, then bss to 0x615000.
- No overlays: all EE code is in the boot ELF. One custom IOP module (KOEI_Sound_Driver).
- No public decomp or symbols found for this or sibling Koei Musou PS2 games.

## Decisions

- Scope of "game code" = the MWCC-compiled functions. Sony library islands (GCC) stay as
  assembly and do not count toward the progress number.
- The ELF has no real sections, so the byte-identical gate is: rebuilt image bytes ==
  original LOAD segment, then wrap to a full ELF whose sha1 matches (custom wrapper step
  is fine).
- Compiler to use: an MWCC PS2 build from the `decompme/compilers` GitHub set, run via
  wibo in Docker, kept in `tools/compilers/<id>/` (git-ignored). The user approved this
  download on 2026-11-21 (that source, PS2 MWCC builds only). Exact build/flags to be
  found by test-compiling sample functions.

## Phase

**Phase 1 — decompiling (paused by the user 2026-11-21; resume here)**

Phase 0 (triage, toolchain, byte-identical rebuild, compiler, segment map) is complete.

**Progress: 0.217% — 44 / 4,974 game functions, 4,800 / 2,215,120 bytes in matching C,
compiled inside the real build with the sha1 check OK** (verified by the main session at
the stop: `configure.py` → 454 objects, 19 from C → `OK ... sha1 fbf675a6…`).
Number comes from `tools/dk.sh python3 tools/progress.py`.

### Stopped mid-task (both agents were killed at the user's stop; nothing is lost, but
### these are UNREVIEWED — check before relying on them)

1. **C build workflow agent** (id a3a4c09175225b5fc, can be resumed with SendMessage, or
   start a fresh agent from this list). Landed and working: mixed C/asm build
   (`src/*.c`, `config/units.csv`, `include/include_asm.inc`, `tools/cc.py`), flags in
   `config/compiler.txt` (single source for build + harness; now includes
   `-str readonly -flag divbyzerocheck`), `tools/progress.py`, `tools/funcasm.py`,
   `tools/m2c.py`, `tools/import_names.py`, `tools/rodata_range.py`,
   `docs/decomp_guide.md`, the 20 samples + the 3 pilot units promoted into `src/`.
   It never sent its final report, so **not confirmed**: which mechanism it chose and
   why (read `docs/decomp_guide.md` / `docs/build.md`); whether C-emitted data is placed
   in the real build (`src/file.c` data is still behind `PILOT_DEFINE_DATA`, i.e. probably
   NOT yet); harness `--data` check and diff-only mode (no such option found in
   `tools/mwcc_try.py` at the stop → still to do); `funcasm.py` resolved branch/gp
   addresses; shared headers (`include/linkdata.h`, `include/macros.h` just started);
   the splat-config fixes from the segment map (second VU block 0x370100, `iFlushCache`
   → CpuConfig at 0x1282F0, 0x1193E0 split); whether `docker/Dockerfile` changes were
   built and `tools/smoke_test.sh` re-run; incremental build times.
2. **Decomp batch 2 agent** (id a09cd6e22ada0fef1): was on its first unit.
   `staging/FlagModel.c` is a partial, unverified draft (it was fixing declaration order
   in `func_002EC070`). Remaining targets, untouched: BriefingCmnParts.c
   0x31DD00–0x31DDD0, sc_sysmsg.c 0x2486C0–0x2488C0, RelayCamera.c 0x343710–0x343F40,
   SecretsScene.c 0x1FA130–0x1FACE0, StateDemo.c 0x1C5F00–0x1C6780. No
   `docs/notes/batch2.md` yet.

### Next steps on resume (in order)

1. Run the build + `tools/progress.py` to confirm the state above.
2. One Opus agent: finish the workflow list in item 1 (first: review what exists and
   report; then data placement for C-owned rodata/data, harness `--data`, config fixes).
3. One Opus agent: redo decomp batch 2 following `docs/decomp_guide.md` directly in
   `src/` (no more `staging/` once the guide is confirmed), starting from the FlagModel draft.
4. Then keep batches going: small named state/manager/model units first (list with sizes:
   `config/file_map.csv`; e.g. SeManager.c, ev_config.c, ModelManager.c, StateDemo.c).
   Later: decomp-permuter with MWCC for register-only diffs.

## Done

- 2026-11-20: repo created, `.gitignore`, this file.
- 2026-11-21: ISO extracted to `disc/` (`tools/extract_iso.py`), triage written, helper
  scripts in `tools/` (elf_info, code_scan, xrefs, strings_scan, disasm_range, irx_scan,
  linkdata_scan). Python venv at `.venv/` (pycdlib, rabbitizer, spimdisasm, pyelftools, capstone).

- 2026-11-21: Docker toolchain image `sw2-decomp-toolchain` (Debian trixie; binutils
  mips-linux-gnu 2.44 + decompals PS2 binutils 0.10; splat 0.50.1, spimdisasm 1.42.4,
  rabbitizer 1.16.2, asm-differ, m2c, objdiff-cli 3.8.3, wibo 1.2.0, ninja, make). No
  compiler in it yet. Smoke test (toy ELF split → rebuild → byte-identical) passes.
- 2026-11-21: **Milestone 1 reached.** `configure.py` + ninja split the ELF with splat and
  rebuild it; sha1 matches the original. 6,108 functions found; 99.95% of text is real
  instructions; a shift test (relink 0x40 higher) shows all references are symbolic
  except a handful listed below. 23 MWCC PS2 builds fetched to `tools/compilers/`.
- 2026-11-21: **Compiler found.** MWCC PS2 3.0.1 build 210 (`mwcps2-3.0.1b210-060308`;
  b198/b205 give identical output) with `-O4,p -flag no-tailcall -flag no_branch_likely`.
  20 of 20 sample functions match byte for byte (5 were holdouts written after the flags
  were fixed). Their C is saved in `src/_pending/matched_samples.c` until the C build
  workflow places them in real source files. Compare tool: `tools/mwcc_try.py`.
- 2026-11-21: **Segment map done** (`tools/segmap.py` regenerates it in ~2 s).
  6,109 functions: **4,974 MWCC game functions = 2,215,120 bytes (the progress
  denominator)**, 938 GCC library, 197 hand-written asm (163 syscall stubs). 420 text units
  (360 game, 59 library, crt0); all 47 `__FILE__` names land in separate units. 194
  functions named (syscall stubs + some SDK). Corrected section map: .data 0x35D600,
  second VU block 0x370100–0x374210, .rodata 0x374300, .sdata 0x39BF00, .sbss 0x39C380,
  .bss 0x39C880–0x615000. MWCC zones: 0x100240–0x107928, 0x1145F0–0x119208,
  0x143B50–0x16F7D0, 0x1713B0–0x356100.
- First decomp targets (small, integer-only, named): `StateInitialize.c`
  0x161110–0x161620 (8 funcs), `file.c` 0x1023E0–0x1029F0 (10 funcs, holds the LINKDATA
  loader with 125 callers), `HorseModel.c` 0x2F3750–0x2F3AD0 (5 funcs). Backups:
  FlagModel.c, SeManager.c.
- 2026-11-21: **Pilot decomp batch 1: 23/23 functions match** (harness-verified by main
  session): `staging/StateInitialize.c` 8/8, `staging/file.c` 10/10, `staging/HorseModel.c`
  5/5 — 3.7 KB. Not yet in the real build (waiting for the C workflow). Notes, idioms,
  struct layouts, name suggestions: `docs/notes/pilot1.md`.

## Lessons learned

- **Pilot 1 (decomp procedure):** 14 of 23 small functions matched on first compile; most
  retries were register/schedule-only diffs in 5 functions. Throughput estimate per Opus
  session (integer code): 30–40 small (<0x80 B), 12–20 medium, 3–6 large; ~5–10 KB.
- The harness masks relocated fields and does **not** check data bytes (a wrong string
  literal still showed MATCH). "Done" must include a data check — prototype
  `scratch_pilot/objdata.py`, to be folded into the harness as `--data`.
- `#pragma divbyzerocheck on` (or `-flag divbyzerocheck`) is needed — very likely
  game-wide (1,274 checked divisions in the ELF). `-inline auto` is wrong (default inline
  only). Char is probably signed (default). `-O3,p` vs `-O4,p` and enum size still open.
- Key MWCC idioms (full list with examples in `docs/notes/pilot1.md`): switch compare
  chains are emitted in reverse case order; local declaration order picks s-registers;
  write unsigned range tests literally; never add NOPs by hand; `long` is 64-bit;
  `__FILE__` is the basename so files must keep original names and line numbers literal.
- Data rule: one rodata section per literal, align 16 if ≥16 bytes else 8;
  data-initialiser strings first, then function literals by first use, duplicates merged.
- Wanted tooling (ranked): harness `--data` + diff-only mode + `-I`; disassembly view
  with resolved branch targets and gp/`lui` addresses; gp/abs reference finder;
  decomp-permuter with MWCC for register-only diffs; shared header (loader prototype,
  `FileState`, pad struct at 0x43FA4C with ~50 inlined uses, `SCE_GS_SET_*`).
- Order of attack: small named state/manager/model units first; units with jump tables or
  float constants once data placement works; VU0/float-heavy code and library islands last.

- Unit boundaries: only compiler switches and differently-named neighbours are certain.
  Most cuts are "safe to split the build at" but not proven real file borders — treat
  unit names without a `__FILE__` string as placeholders, and expect to merge units later.
- Each object's data/rodata/sdata/bss follows text link order (verified on the 8 Sony
  libs and all 47 `__FILE__` strings) — use this to place C-emitted data.

- The ELF's "MW MIPS C Compiler (2.4.1.01)" string is written by the **linker**, not the
  compiler — it says nothing about the compiler build.
- Game code has no tail calls and no branch-likely instructions → needs the two `-flag`s.
  Default small-data threshold (8 bytes) is right: `extern`s must be declared with the
  correct size or gp-relative vs `lui` access comes out wrong.
- wibo on the 9p mount is ~15x slower than in `/tmp`; the harness copies the compiler
  to `/tmp/mwcc_cc` first. The project build should do the same.
- Still open (no sample distinguishes them): `-O3,p` vs `-O4,p`, `-inline` setting, char
  signedness, enum size.

- splat 0.50.1 lists symbols in `undefined_*_auto.txt` that the asm itself defines; this
  silently makes them absolute (non-shiftable). `configure.py` strips them.
- EE `cvt.w.s` must be written as `trunc.w.s` for gas (`configure.py` rewrites 1,231).
- 283 `vsqrt` stay `.word` (game encoding 0x4A0503BD differs from gas's) — needs a macro
  before m2c can read those functions.
- `.gitignore` pattern `SLUS_*` also hid `config/SLUS_214.62.yaml`; fixed with a negation.
  Always check `git status` for expected new files after an agent finishes.
- Known non-shiftable leftovers (matter only once C replaces asm): ~60 `lui` halves that
  MWCC saves to the stack and reloads (cannot be auto-paired), 237 raw data words inside
  the image range (unchecked), `D_615000` heap-start marker.
- No 3-operand `multu` in this game, so the rabbitizer gap does not matter here.

- **Usage limit (2026-11-21):** three heavy Opus agents at once (after two earlier ones)
  hit the 5-hour usage limit and all three died mid-task. From now on run **2 agents at
  a time**, give them narrower tasks, and tell them to keep bulk output (disassembly,
  dumps) out of their context by using scripts that print summaries. Interrupted agents
  can be resumed with SendMessage; their partial files are checkpoint-committed.

- Debian's stock mips binutils handle R5900 fine (`-march=r5900`); no custom build needed.
- rabbitizer 1.16.2 cannot decode EE 3-operand `multu rd,rs,rt` → such functions come out
  as `.word` (bytes still match, just unreadable). Watch for it; may need a workaround.
- `/work` is a 9p mount of C:\ — old 32-bit tools may fail `stat()` (EOVERFLOW) there;
  if a compiler misbehaves, compile under `/tmp` in the container or use a Docker volume.
- gas adds R5900 short-loop NOPs only in `.set reorder` mode; splat output is noreorder (safe).
- Whole-file rebuild recipe (from sly1): split as `[0, databin, elf_header]` + code
  segment + databin trailer, link with splat's script, `objcopy -O binary`, compare sha1.
- Reference MWCC PS2 project: Persona 4 decomp (MWCCPS2 3.0.1 via wibo, `mwccgap` for
  INCLUDE_ASM, splat `compiler: MWCCPS2`).

## How to build / verify

- Build image: `tools/dk.sh --build` (Git Bash) or `.	ools\dk.ps1 --build`.
- Run anything in the container (repo at `/work`): `tools/dk.sh <cmd> [args]`.
- Toolchain self-check: `tools/smoke_test.sh` → must end with `SMOKE TEST: PASS`.
- Extract the disc: `.venv/Scripts/python tools/extract_iso.py "<iso>" disc`.
- Game build + match check (details in `docs/build.md`):
  `tools/dk.sh python3 configure.py` then `tools/dk.sh ninja` → must print
  `OK   build/SLUS_214.62: sha1 fbf675a6… matches`. `tools/dk.sh ninja check` re-checks.
- Try a C function against the original: `tools/dk.sh python3 tools/mwcc_try.py FILE.c`
  (functions tagged `//@ name 0xADDR`; `--diff` for a side-by-side; see `docs/compiler.md`).
- Fetch compilers: `tools/fetch_compilers.sh` (checksums in `tools/compilers.sha256`).
- Progress: `tools/dk.sh python3 tools/progress.py`. Decomp procedure: `docs/decomp_guide.md`.
- Stats: `tools/dk.sh python3 tools/split_stats.py`; shiftability: `tools/dk.sh python3 tools/shift_test.py`.
