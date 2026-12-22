# Samurai Warriors 2 (PS2) decompilation

A work-in-progress matching decompilation of the main executable of
*Samurai Warriors 2* (PlayStation 2, USA, `SLUS-214.62`). The goal is C source that
compiles to a byte-identical copy of the original executable.

## Progress

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/progress-dark.svg">
  <img src="docs/progress-light.svg" alt="Progress bar" width="100%">
</picture>

<!-- progress:begin -->
**100.00%** of the game's code is matching C: 4,974 of 4,974 functions, 2,215,120 of 2,215,120 bytes.
<!-- progress:end -->

## Building

This repository contains no game data. To build it you need your own copy of the game;
see `docs/build.md`.

## How it is made

The work is done by AI coding agents (Claude) under human direction. A function only
counts as matched when the build reproduces the original executable byte for byte. The
working process is kept in the open: `CLAUDE.md` (the rules), `STATE.md` (status and
lessons learned), `docs/playbook.md` and `docs/notes/`.
