# Compiler

The game's code was compiled with **Metrowerks CodeWarrior for PlayStation 2, version 3.0.1**.
This repository uses build 210 (`mwcps2-3.0.1b210-060308`).

```
-O4,p -flag no-tailcall -flag no_branch_likely -str readonly -flag divbyzerocheck
```

`config/compiler.txt` holds the build and the flags. They are the same for every file.

## Which build

Builds 198, 205 and 210 produce the same code in every comparison made, so the exact one cannot
be told from the executable. Build 210 is the newest of them that is older than the disc
(July 2006). In a test with 20 functions from all over the game, these three matched all 20;
build 119 matched 19, and all other builds fewer.

The string `MW MIPS C Compiler (2.4.1.01)` in the executable's `.comment` section is written by
the linker. It says nothing about the compiler's version.

## What each flag does

| Flag | Evidence in the executable |
| --- | --- |
| `-O4,p` | instructions are scheduled for speed. `-O3,p` gives the same code |
| `-flag no-tailcall` | the game's functions never end in a jump to another function |
| `-flag no_branch_likely` | the game's code has no branch-likely instructions |
| `-str readonly` | string literals, including short ones, are in `.rodata` |
| `-flag divbyzerocheck` | integer divisions check the divisor and trap on zero |

## Things to know when reading the code

- Variables of 8 bytes or less are accessed relative to `$gp`, larger ones by absolute address.
  The declared size of an `extern` therefore changes the code.
- A call without a prototype in scope compiles without an error, but passes `float` arguments as
  `double`.
- The order of local variables, and the split of an expression into statements, can change which
  registers are used. Where the code looks odd for this reason, a comment says so.
- Vector unit (VU0) code is inline assembly, collected in `include/vu0.h`.
- The compiler emits data in the order of the functions that use it, so the data of a file
  follows the order of its functions.

The Sony libraries in the executable were compiled with GCC and are not part of the C code here.
