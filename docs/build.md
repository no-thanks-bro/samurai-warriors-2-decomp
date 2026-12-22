# Building

The build splits the original executable, compiles the C code, links it with the parts that are
not C and compares the result with the original, byte for byte.

## Requirements

- a disc image of the USA version (`SLUS-214.62`). The build needs one file of it, the executable
  `SLUS_214.62`: 2,739,504 bytes, sha1 `fbf675a6e7b35440f08999acb01f9b34c5cb0eb4`
- Docker
- Python 3, and bash with `curl`, `sha256sum` and `tar` (Git Bash on Windows)

## Steps

```sh
tools/dk.sh --build                                             # once
python3 tools/extract_iso.py "Samurai Warriors 2 (USA).iso"     # once
tools/fetch_compilers.sh mwcps2-3.0.1b210-060308                # once
tools/dk.sh python3 configure.py
tools/dk.sh ninja
tools/dk.sh ninja progress
```

`tools/dk.sh` runs a command inside the build image with the repository mounted at `/work`
(`tools/dk.ps1` does the same from PowerShell). On Windows the Python command may be `python`.

The compiler comes from the public collection of decomp.me and is checked against
`tools/compilers.sha256`. The disc image, the executable, the compiler and everything made from
them are ignored by git.

If the result differs, `ninja` prints `FAIL` with the first differing address and the nearest
symbol, and stops with an error.

## How it works

1. `configure.py` combines `config/SLUS_214.62.yaml` (the segments), `config/file_map.csv` (all
   units) and `config/units.csv` (the units built from C and the data they own), runs splat and
   writes `build.ninja`.
2. C units are compiled by `tools/cc.py`: MWCC running under wibo, with mwccgap for the few
   data items that are still taken from the split. Everything else is assembled with GNU as.
3. The objects are linked in their original order, and `tools/check.py` compares the result with
   `disc/SLUS_214.62`.

`ninja` runs `configure.py` again when one of its inputs changes. The split is skipped when
nothing it depends on has changed; `--force` splits anyway, `--clean` deletes `asm/`, `assets/`
and `build/` first.

| Path | Contents |
| --- | --- |
| `config/units.csv` | C units: name, code range, data ranges |
| `config/file_map.csv`, `config/functions.csv` | all units and all functions with their addresses |
| `config/symbol_addrs.txt`, `config/reloc_addrs.txt` | symbol names and relocation overrides for splat |
| `config/compiler.txt` | compiler build and flags |
| `asm/`, `assets/`, `build/`, `build.ninja` | generated, not in git |

## Tools

```sh
tools/dk.sh python3 tools/compare.py src/Bullet.c --data      # each function and its data against the original
tools/dk.sh python3 tools/compare.py src/Bullet.c -f func_001B4E90 --diff
tools/dk.sh python3 tools/compare_all.py                      # the same for every unit
tools/dk.sh python3 tools/funcasm.py 0x1B4E90                 # a function's original assembly
tools/dk.sh python3 tools/funcasm.py --unit Bullet            # the functions of a unit
```

`compare.py` finds the functions of a file by the `//@ name address` line above each of them.
