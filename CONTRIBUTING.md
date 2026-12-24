# Contributing

The game's code is fully decompiled, so the work left is making it easier to read. Most
functions and variables are still named after their address (`func_0016B2A0`, `D_00376C80`), most
struct fields after their offset (`f140`), and many files after the address of their first
function (`tu_0016B1C0.c`).

Good ways to help:

- give a function, variable, struct field or file a real name
- add or correct a comment that says what the code does
- replace a bare number with a named constant, or a cast with the right type
- fix a mistake in the build or the guides

You don't need to send code. If you only know what something does,
[open an issue](../../issues/new/choose).

## The two rules

**The build must still match.** After every change, `tools/dk.sh ninja` has to end with this line:

```
OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches disc/SLUS_214.62 (2739504 bytes)
```

Fixes for bugs of the original game and new features change the executable, so they belong in a
fork.

**No game data.** Never commit or attach the disc image, the executable, files extracted from
them, generated assembly (`asm/`), the compiler or a BIOS. Work only from the game itself: no
leaked source code or confidential documents.

## Setup

Follow [docs/build.md](docs/build.md) and build once before changing anything. The first build
takes a few minutes, later ones only compile what changed.

## Renaming something

Choose a name that says what the code does, and only when the code shows it. A plain address is
better than a wrong name. If you are not sure, write your guess in a comment instead.

| What | Where to change it |
| --- | --- |
| Function | everywhere in `src/` and `include/`, including the `//@ name address` line above it; its row in `config/functions.csv`; a new line `NewName = 0x16B2A0; // type:func` in `config/symbol_addrs.txt` |
| Global variable | everywhere in `src/` and `include/`; a new line `gNewName = 0x376C80;` in `config/symbol_addrs.txt` |
| Struct field | the struct and every use of the field; nothing in `config/` |
| File | the file itself, and its name in `config/units.csv`, `config/file_map.csv` and `config/functions.csv` |

If a name is already in `config/symbol_addrs.txt`, change that line instead of adding a second one.
Search for the old name when you are done: comments often mention it too.

## Changing code

Small changes that look harmless, such as reordering local variables, can change the machine code.
[docs/compiler.md](docs/compiler.md) explains the usual reasons. To check one file and see where a
function differs:

```sh
tools/dk.sh python3 tools/compare.py src/Bullet.c --data
tools/dk.sh python3 tools/compare.py src/Bullet.c -f func_001B4E90 --diff
```

## Sending a pull request

Keep each pull request to one topic, and say how you know what a name or comment claims. By
sending it you agree that your work is released under [CC0 1.0](LICENSE), like the rest of the
repository.
