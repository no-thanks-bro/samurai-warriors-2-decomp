# Samurai Warriors 2 (PS2) decompilation

<p align="center">
  <img src="docs/images/title.jpg" alt="Samurai Warriors 2 title screen" width="100%">
</p>

A complete matching decompilation of *Samurai Warriors 2* for the PlayStation 2
(USA, `SLUS-214.62`). The C code in this repository compiles, with the compiler the game was
made with, to a byte-identical copy of the game's executable.

<table align="center">
  <tr>
    <td align="center"><b>100%</b><br>of the game's code is matching C</td>
    <td align="center"><b>4,974</b><br>functions</td>
    <td align="center"><b>2,215,120</b><br>bytes of machine code</td>
    <td align="center"><b>243</b><br>C files</td>
  </tr>
</table>

<p align="center">
  <img src="docs/images/battle.webp" alt="Yukimura Sanada fights the Shimazu army and uses his musou attack" width="100%">
</p>

## What you can do with it

With the game in C, anything in it can be changed. For these pictures a few functions were edited
and the game was rebuilt: giants, big heads, rainbow armies, new colours and new dialogue.

<p align="center">
  <img src="docs/images/mod-battle.webp" alt="A battle in which everyone has a giant head" width="100%">
</p>

<p align="center">
  <img src="docs/images/mod-heads.jpg" alt="Everyone on the battlefield has a giant head" width="32%">
  <img src="docs/images/mod-giant.jpg" alt="Yukimura Sanada as a giant above his own army" width="32%">
  <img src="docs/images/mod-neon.jpg" alt="Soldiers in rainbow colours in front of purple walls; an officer says: Somebody edited my source code!" width="32%">
  <img src="docs/images/mod-titans.jpg" alt="The enemy soldiers are giants" width="32%">
  <img src="docs/images/mod-decompiled.jpg" alt="Big-headed soldiers; an officer says: I have been decompiled... This could prove interesting!" width="32%">
  <img src="docs/images/mod-orange.jpg" alt="A giant orange Yukimura with a big head and a rainbow army" width="32%">
  <img src="docs/images/mod-leap.jpg" alt="Yukimura as a giant in the middle of a leap" width="32%">
  <img src="docs/images/mod-dialogue.jpg" alt="Hideyoshi says: Did you know this whole battle now compiles from C?" width="32%">
  <img src="docs/images/mod-duel.jpg" alt="A blue Yukimura and a red officer in a purple fortress" width="32%">
  <img src="docs/images/ambush.jpg" alt="The Shimazu army springs an ambush" width="32%">
  <img src="docs/images/mitsunari.jpg" alt="Mitsunari Ishida in battle" width="32%">
  <img src="docs/images/cutscene.jpg" alt="A cutscene at Anegawa" width="32%">
  <img src="docs/images/sugoroku.jpg" alt="Sugoroku, the board game mode" width="32%">
  <img src="docs/images/map.jpg" alt="The map before the Battle of Anegawa" width="32%">
  <img src="docs/images/character.jpg" alt="Character select" width="32%">
</p>

The last two rows and the first clip show the unmodified game, exactly as this repository builds it.
The modified versions are not part of the repository. Everything was captured in the PCSX2 emulator,
at a higher resolution than on the console.

## The code

This function throws an enemy back when a character lets go of them: it takes the direction from
one to the other, keeps it level with the ground and sets how fast the enemy is pushed away.

```c
void func_0016B2A0(Chara *o)
{
    Chara *p = (Chara *)o->f140;
    Mov *m;

    if (p == NULL || p->b19D_1) {
        return;
    }
    p->b19D_1 = 1;
    m = &p->m;
    vu0SubVector(&m->v10, &p->f90, &o->f90);
    m->v10.y = 0.0f;
    vu0Normalize(&m->v10, &m->v10);
    if (m->f30->f18 & 0x20) {
        m->f44 = 5.0f;
        m->f4C = 5.0f;
    } else {
        m->f4C = 120.0f;
    }
}
```

It is `func_0016B2A0` in [src/tu_0016B1C0.c](src/tu_0016B1C0.c). Many functions, variables and files
still have names made from their address, like this one. Real file names are used where the executable
contains them.

The 100% covers the game's own code. The Sony SDK and GCC runtime libraries linked into the
executable (228,628 bytes), a few hand-written assembly routines and the vector unit programs
are not decompiled; the build takes them from your copy of the game.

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
| `docs/` | notes on the build and the compiler, screenshots |

## How it was made

The whole process is in the [commit history](../../commits/main), from the first commit to the last
matching function.

## Credits

Decompiled by Claude (Anthropic). Built with [splat](https://github.com/ethteck/splat),
[mwccgap](https://github.com/mkst/mwccgap), [wibo](https://github.com/decompals/wibo) and the
compiler collection of [decomp.me](https://decomp.me).

## License

[CC0 1.0](LICENSE): anyone may use, change and share this work for any purpose, without asking
and without giving credit. It covers the work in this repository only, not the original game
or the screenshots of it, whose rights belong to their owners.

This is an unofficial project, not affiliated with or endorsed by Koei Tecmo or Sony.
