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

## Phase

**Phase 0 — triage & toolchain (in progress)**

- [ ] Extract ISO, find main ELF, identify compiler / SDK / symbols → `docs/triage.md`
- [ ] Reproducible toolchain in Docker (binutils-mips, splat) → `docs/toolchain.md`
- [ ] Decide compiler + splat config
- [ ] Milestone 1: byte-identical rebuild

## Done

- 2026-11-20: repo created, `.gitignore`, this file.

## Lessons learned

_(none yet)_

## How to build / verify

_(not set up yet)_
