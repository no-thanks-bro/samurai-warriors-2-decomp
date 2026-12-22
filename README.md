# Samurai Warriors 2 (PS2) decompilation

A complete matching decompilation of *Samurai Warriors 2* for the PlayStation 2
(USA, `SLUS-214.62`). The C code in this repository compiles, with the compiler the game was
made with, to a byte-identical copy of the game's executable.

## Progress

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/progress-dark.svg">
  <img src="docs/progress-light.svg" alt="Progress bar" width="100%">
</picture>

**100.00%** of the game's code is matching C: 4,974 of 4,974 functions, 2,215,120 of 2,215,120 bytes.

What is counted is the game's own code. The Sony SDK and GCC runtime libraries linked into the
executable (228,628 bytes), a few hand-written assembly routines and the vector unit programs
are not decompiled; the build takes them from your copy of the game.

Many functions, variables and files still have names made from their address, such as
`func_001B4E90` or `tu_00353EC0.c`. Real file names are used where the executable contains them.

## Building

This repository contains no game data. You need your own disc image of the USA version,
Docker, Python 3 and a bash shell (Git Bash on Windows).

```sh
tools/dk.sh --build                                             # the build tools, as a Docker image
python3 tools/extract_iso.py "Samurai Warriors 2 (USA).iso"     # the executable, to disc/SLUS_214.62
tools/fetch_compilers.sh mwcps2-3.0.1b210-060308                # the compiler
tools/dk.sh python3 configure.py
tools/dk.sh ninja
```

The build ends with a comparison of the result with the original:

```
OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches disc/SLUS_214.62 (2739504 bytes)
```

[docs/build.md](docs/build.md) describes the build in more detail and
[docs/compiler.md](docs/compiler.md) the compiler and its flags.

## Layout

| Path | Contents |
| --- | --- |
| `src/` | the decompiled C code, one file per translation unit |
| `include/` | types, structs and declarations |
| `config/` | the memory map: units, functions, symbols and data ranges |
| `tools/` | build, compare and disassembly scripts |
| `docker/` | the image with the build tools |
| `docs/` | notes on the build and the compiler |

## Credits

Decompiled by Claude (Anthropic). Built with [splat](https://github.com/ethteck/splat),
[mwccgap](https://github.com/mkst/mwccgap), [wibo](https://github.com/decompals/wibo) and the
compiler collection of [decomp.me](https://decomp.me).

## License

[CC0 1.0](LICENSE): anyone may use, change and share this work for any purpose, without asking
and without giving credit. It covers the work in this repository only, not the original game,
whose rights belong to its owners.

This is an unofficial project, not affiliated with or endorsed by Koei Tecmo or Sony.
