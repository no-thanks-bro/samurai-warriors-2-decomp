# Triage — Samurai Warriors 2 (USA, PS2)

Date: 2026-11-21. Everything marked **[V]** was checked directly on the files in this
repo with the scripts in `tools/`. Everything marked **[I]** is an inference from that
evidence; the reasoning is given.

## 1. Disc

| item | value |
|---|---|
| Image | `Samurai Warriors 2 (USA).iso`, 4,580,737,024 bytes (2,236,688 x 2048) [V] |
| ISO SHA-1 | `28796131ffd8eb41803f7410309a5b9228b9af46` [V] |
| ISO MD5 | `36e0917ad5e5eea576940bfdfce0707a` [V] |
| Filesystem | ISO9660 + UDF bridge (same 7 files in both trees), no Joliet / Rock Ridge [V] |
| PVD | system id `PLAYSTATION`, volume id empty, copyright file id `KOEI CO.,LTD.`, created 2006-07-28 [V] |
| Redump check | not done (redump.org unreachable from here) |

`SYSTEM.CNF` [V]:

```
BOOT2 = cdrom0:\SLUS_214.62;1
VER = 1.01
VMODE = NTSC
```

Files (full listing with LBAs in `docs/disc_files.txt`) [V]:

| file | size | SHA-1 | what it is |
|---|---:|---|---|
| `SLUS_214.62` | 2,739,504 | `fbf675a6e7b35440f08999acb01f9b34c5cb0eb4` | boot ELF (EE). MD5 `3bf936e4148c5895d69dfe2b07b23f8c` |
| `SYSTEM.CNF` | 57 | `b887a17a7a51ed89244285d0ca02028701898640` | boot config |
| `MODULES/IOPRP300.IMG` | 275,345 | `51fe51e904bb4ef87e996b8a5062aaeb46d53b31` | IOP replacement image (ROMDIR), SDK 3.0 |
| `MODULES/MODULES.BIN` | 348,944 | `03c4ddda1123c921b4bd262806441609e4844849` | 9 IRX files concatenated |
| `LINKDATA.ANS` | 611,954,688 | `227d89bc0ac8cee8fdec5b204af108b1be2edf55` | Koei LINKDATA archive, 41 entries |
| `LINKDATA.BNS` | 623,179,776 | `d1190fd507d4748b58433cedca6d6a0e632de05e` | Koei LINKDATA archive, 2,661 entries |
| `LINKDATA.CNS` | 3,218,845,696 | `9af401e9bacd01bb901de5641fe515560d75a8d4` | Koei LINKDATA archive, 77 entries (movies) |

The ELF also names `cdrom0:LINKDATA.DNS;1` and `/LINKDATA.BNS` (host-style path); there is
no `LINKDATA.DNS` on the disc [V]. Probably dev/HDD leftovers [I].

Extraction: `python tools/extract_iso.py "Samurai Warriors 2 (USA).iso" disc --list docs/disc_files.txt`
(pycdlib in `.venv/`). Output in `disc/` (git-ignored).

## 2. Boot ELF `SLUS_214.62` — container

`python -I tools/elf_info.py disc/SLUS_214.62` [V]:

- ELF32 little-endian, `ET_EXEC`, `EM_MIPS`, entry `0x00100008`.
- `e_flags = 0x20924000` = MIPS III, mach R5900, ABI **EABI64**.
- Program headers:

| type | offset | vaddr | filesz | memsz | flags |
|---|---|---|---|---|---|
| LOAD | 0x800 | 0x00100000 | 0x29C380 | 0x515000 | RWX |
| LOAD | 0x29CB80 | 0x00615000 | 0 | 0 | RW |

- Section headers (8): `NULL`, `.shstrtab`, `.strtab` (size 0), `.symtab` (size 0),
  **one unnamed PROGBITS `WAX` section covering the whole image 0x100000–0x39C380**,
  one unnamed empty section at 0x615000, `.comment`, `.reginfo`.
- **Stripped: yes.** `.symtab`/`.strtab` exist but are empty (offset 0, size 0). No
  `.mdebug`, no DWARF, no STABS, no other debug data. 0 symbols.
- `.comment` = `"MW MIPS C Compiler (2.4.1.01)\0PlayStation2\0"`.
- `.reginfo`: gprmask `0xf7fffffe`, cprmask[1] `0xffffffff`, **gp = `0x003A3EF0`**.

Matching note [I]: text, data and bss boundaries are not in the headers. A byte-identical
rebuild must also reproduce this unusual container (one merged unnamed section, empty
symtab/strtab, `.comment`, `.reginfo`, the 0-size second segment). The simplest way is
probably to build the flat 0x29C380-byte image and wrap it with a small custom ELF writer.

## 3. Memory layout (worked out from code, no section names exist)

| range | size | content | how known |
|---|---:|---|---|
| 0x00100000–0x00356100 | 0x256100 (2,449,664) | **.text** | last function epilogue at 0x3560E8; VU data starts 0x356100 [V] |
| 0x00356100–~0x0035D5C0 | ~0x74C0 (~30 KB) | VU1 microcode: 15 packets, each a DMA `ret` tag (id 6) + VIF `MPG` | referenced by game code; headers checked [V] |
| ~0x0035D600–~0x00370000 | ~0x12A00 (~75 KB) | .data (object order restarts at the first game file; SDK lib version strings live here) | xref order [I] |
| ~0x00370000–~0x00374300 | ~0x4300 | unclear (tail of .data or start of .rodata) | [I] |
| ~0x00374300–~0x0039BF00 | ~0x27C00 (~159 KB) | .rodata (strings, float/jump tables; order restarts at the first game file) | xref order [I] |
| ~0x0039BF00–0x0039C380 | ~0x480 | .sdata (gp − 0x7FF0 = 0x39BF00) | gp value + 795 gp-relative accesses below 0x39C380 [V/I] |
| 0x0039C380–0x00615000 | 0x278C80 (2,526,336) | .sbss + .bss (crt0 clears exactly 0x39C380..0x615000) | crt0 code [V] |

- 3,108 gp-relative loads/stores in .text (795 to sdata, 2,313 to sbss) [V]. Splat needs
  `gp_value: 0x3A3EF0`.
- Inside .data, 0x360608.. holds **kernel-mode code** from Sony libkernl (TLB / `mtc0`
  routines that use addresses like 0x80075300). It is copied into kernel memory at runtime.
  Treat it as data (or as its own segment with a different VRAM) when splitting [V/I].

### crt0 (0x100008) [V]
Zeroes every GPR with `padduw`, clears HI/LO/HI1/LO1/SA and all FPRs, clears bss byte-wise
to the next 16 bytes, then with `sq`, then byte-wise again. Then calls `InitThread`
(syscall 0x3C) with gp=0x3A3EF0, **stack=0x70001000 size 0x3000 (main-thread stack in the
scratchpad)**, args=0x47BF00, root=0x100220 (`ExitThread`). Then `InitHeap(0x615000, -1)`
(syscall 0x3D), `jal 0x1323D8`, `FlushCache(0)` (stub at 0x1282E0), `ei`,
`main(argc, argv)` = **`0x1029F0`**, then `j 0x11D0A8` (exit). Same steps as Sony's crt0.s,
but the register-zeroing start is different from the stock GCC crt0 [I: CodeWarrior runtime].

## 4. Compiler

**Verdict: Metrowerks CodeWarrior for PS2 (MWCC) for the game code, linked with the
CodeWarrior linker. Sony SDK libraries inside are prebuilt GCC objects. Confidence: high
for "MWCC", low for the exact build.**

Evidence [V unless marked]:

1. `.comment` = `MW MIPS C Compiler (2.4.1.01)` / `PlayStation2`. No `GCC:` string, no SN
   Systems / ProDG / `snc` markers anywhere in the file.
2. Container shape (one unnamed merged section, emptied symtab) is not GNU ld output [I].
3. **Function alignment:** all 3,845 jal targets in 0x172000–0x356100 are 16-byte aligned
   (0 at 8 mod 16). In the Sony library areas about half the function starts sit at 8 mod 16,
   which is GCC's `.align 3`. Two different compilers are linked together.
4. **Code idioms**, counted in the game area (2,209 KB) vs. the GCC library islands (183 KB):

   | idiom | game code | GCC islands |
   |---|---:|---|
   | `lui` of the same high half re-emitted for each access (no CSE of `%hi`) | 1,356 (0.61/KB) | 5 (0.03/KB) |
   | `!x` as `sltu rd,zero,rs; xori rd,rd,1` | 252 | 0 |
   | callee-saved regs spilled with 128-bit `sq`/`lq` on sp | 20,100 | 52 |

   The re-emitted `lui` and the `sltu/xori` not-pattern are well-known MWCC traits; GCC
   would CSE the `lui` and use `sltiu rd,rs,1`.
5. Moves are `daddu rd,rs,zero` everywhere (both compilers). Calls use 8 integer argument
   registers (`a0–a3, t0–t3`), which matches the EABI64 flag (example: the function at
   0x1026A0 gets a source-file name string in `t2`, its 7th argument, and a small number,
   probably the line, in `t3`).

Version question [I]: "2.4.1.01" is old for a 2006 game (the SDK 3.0 libs date from late
2003). Either Koei kept an old CodeWarrior PS2 2.4.x compiler, or this string comes from
the linker and not the compiler. decomp.me packages these PS2 CodeWarrior builds:
`mwcps2-2.3-991202, 2.3.3-000906, 2.4-001213, 3.0-011126, 3.0.1-020123, 3.0.3-020716,
3.0b22..3.0b52, 3.0.1b44..3.0.1b210-060308` (from `github.com/decompme/compilers`,
`platforms/ps2/`). **Next step for the toolchain:** search those packages'
`mwccps2.exe` / `mwldps2.exe` for the strings `MW MIPS C Compiler` and `2.4.1` to find which
build writes exactly this `.comment`. Then test-compile a few small leaf functions against
`2.4-001213` and the 3.0.x builds.

## 5. Language: C

- 45 source-file name strings, all `*.c` (examples: `file.c`, `font.c`, `Weapon.c`,
  `MotionManager.c`, `StateBattle.c`, `SceneTitle.c`, `HorseModel.c`, `RelayCamera.c`,
  `CSecretsScene.c`, `sc_ctrl.c`, `im_manager.c`) [V].
- No mangled names, no RTTI/typeinfo strings, no `pure virtual`, no exception-table markers,
  no `new`/`delete` runtime strings [V].
- Verdict: plain C [I, high]. (C++ without RTTI cannot be ruled out completely, but nothing
  points to it.)

## 6. Code size and function count

| measure | value |
|---|---:|
| .text | 0x256100 = 2,449,664 bytes (612,416 instructions) [V] |
| `jr $ra` in .text | 6,098 [V] |
| `addiu sp,sp,-N` prologues | 4,486 [V] |
| distinct `jal` targets | 5,095 [V] |
| function starts after `jr ra; delay; nop padding` | 4,242 [V] |
| jal targets ∪ padded starts | 5,717 [V] |
| code pointers in data (function-pointer tables and jump tables mixed) | 3,003 distinct [V] |
| **estimated functions** | **~5,700–6,200** [I] |

Rough split [I]: about 4,500 functions in the pure-MWCC game area 0x172000–0x356100; about
1,500 in 0x100000–0x172000, where game code (crt0, `file.c`, `font.c`, `Weapon.c`, ...) is
mixed with the SDK libraries.

Most-called functions (call counts): 0x244890 (740), 0x107040 (420), 0x105980 (290),
0x120820 (276), 0x1B4EF0 (262) [V].

## 7. Libraries and middleware

Sony EE libraries, from the version strings in .data [V]:

| string | lib |
|---|---|
| `PsIIlibcdvd 3000` | libcdvd (with streaming `sceCdSt*`) |
| `PsIIlibdma  3000` | libdma |
| `PsIIlibgraph3000` | libgraph |
| `PsIIlibipu  3000` | libipu |
| `PsIIlibkernl3000` | libkernl (SIF RPC, TTY, Sce stdio semaphores) |
| `PsIIlibmc   3020` | libmc |
| `PsIIlibvu0  3000` | libvu0 |
| `PsIIlibpad  3020` | libpad |

Found from error strings, no version string [V]: libmtap (`sceMtap*`), libmpeg
(`_sceMpegSliceA0`, `sceMpegGetPicture`), a newlib-style libc (`bug in vfprintf: bad base`,
`(null)`, dtoa `Infinity`/`NaN`), and an EE sound RPC client `sd_call.c` (`EE sd_call.c --
Error ee SifBindRpc`, present **twice**, at 0x10FEBC and 0x114334).

SDK version [I]: Sony PS2 SDK **3.0.x** (lib strings 3000/3020; `IOPRP300.IMG` built
2003-10-22, `20031022-190110,conffile,ioprp300.img`).

Where the libraries sit [V]: **not at the end of .text.** They are spread through
0x107000–0x172000, in "islands" with GCC 8-byte function alignment, mixed with game files
in link order:
`~0x107928–0x110570` (incl. sd_call.c), `0x113F38–0x114580` (second sd_call.c),
`0x119538–0x12D680` (libcdvd 0x119xxx–0x11B2xx, libdma, libc printf/dtoa ~0x11B–0x121,
libgraph 0x125–0x127, libkernl 0x128–0x12D), `0x130398–0x1342B0` (libkernl/sif/reboot,
`rom0:UDNL`), `0x1366D8–0x13F040` (libipu/libmpeg 0x13A–0x13D), `0x1413B8–0x143950`
(libmc), `0x16F968–0x171350` (libpad, libmtap). Game files sit between them
(`font.c` 0x147988, `StateInitialize.c` 0x161134, `Weapon.c` 0x16BDD8).
The exact boundaries need a proper pass, ideally by signature-matching the SDK 3.0 `.a`
files if we can get them.

Middleware: **none found.** No CRI/ADX/Sofdec, Bink, RenderWare, Havok or CriWare strings [V].
Movies are MPEG program streams (see LINKDATA.CNS), decoded with libmpeg/libipu [I].
Sound goes through Koei's own IOP driver plus Sony libsd/sdhd [V].

## 8. Strings

- 13,166 printable runs of 4 or more characters in the ELF; 2,969 of 5 or more in the
  data area (≥0x35D600); 158 contain `%` [V].
- Almost no debug text: the game was built as a release build. Debug/printf strings come
  from the Sony libs only. Game strings are English UI text, mission text and officer
  names [V].
- Useful names: the 45 `*.c` file names. They are passed (with what looks like a line
  number) to the function at 0x1026A0, which has 125 callers [V]. That function sits next to
  the `file.c` code and rounds sizes up to 0x800-byte sectors, so it is probably the LINKDATA
  file loader taking `__FILE__`/`__LINE__` [I]. Each name ties a code area to its source
  file.
- Disc paths in the ELF: `cdrom0:LINKDATA.ANS/BNS/CNS/DNS;1`, `\MODULES\MODULES.BIN;1`,
  `cdrom0:\MODULES\IOPRP300.IMG;1`, `rom0:ROMVER`, `rom0:UDNL` [V].
- Save text mentions Samurai Warriors and Samurai Warriors Xtreme Legends save data [V]
  (probably a bonus for owning the older games [I]).

## 9. Other code on the disc

IOP modules (`python -I tools/irx_scan.py disc/MODULES/MODULES.BIN disc/MODULES/IOPRP300.IMG`) [V]:

`MODULES.BIN` (9 IRX files, raw module version in hex):

| module | ver | size | stock Sony? |
|---|---|---:|---|
| sio2man | 0x0301 | 6,656 | yes |
| multitap_manager (mtapman) | 0x0310 | 10,864 | yes |
| padman | 0x0422 | 45,936 | yes |
| mcman | 0x0230 | 96,192 | yes |
| mcserv | 0x0210 | 7,392 | yes |
| Sound_Device_Library (libsd) | 0x0303 | 30,096 | yes |
| Sound_Data_HD (sdhd) | 0x0202 | 14,688 | yes |
| cdvd_st_driver (cdvdstm) | 0x0202 | 33,536 | yes |
| **KOEI_Sound_Driver** | 0x0103 | 103,584 | **no — Koei's own IOP sound driver** (imports libsd, sdhd, cdvdman, sif*, timrman, ...) |

`IOPRP300.IMG` (ROMDIR, built 2003-10-22): SYSMEM 0x0203, LOADCORE 0x0206, SIFCMD 0x0208,
SIFMAN 0x0203, THREADMAN 0x0203, IOMAN 0x0203, MODLOAD 0x0209, FILEIO 0x0212,
CDVDMAN 0x0225, CDVDFSV 0x0225, LOADFILE 0x0202, TIMEMANI 0x0202, ROMDRV 0x0201,
EESYNC 0x0202, SYSCLIB 0x0203, STDIO 0x0203. All stock Sony.

IOP code is R3000 code and outside the main EE decomp.

LINKDATA archives (`python -I tools/linkdata_scan.py disc/LINKDATA.?NS`) [V]:

- Header: `u32 0x00033B59` (same in all three files), `u32 count`, `u32 0x800`, `u32 0`,
  then `count` x {`u32 sector_offset`, `u32 byte_size`}.
- ANS: 41 entries, 40 of them start with `00 00 08 00` (probably audio/streams) [I].
- BNS: 2,661 entries: 431 `TIM2` textures, 237 starting with `PS2 `, 50 nested archives
  with the same `0x33B59` magic, `EFB\0` (26), and many starting with small counts
  (probably nested containers) [V counts / I meaning].
- CNS: 77 entries, all starting `00 00 01 BA` (MPEG-PS pack header) = movies (3.2 GB) [V].
- **No ELF anywhere** inside the top-level entries, and no uncompressed MIPS code found
  (looked for aligned `jr ra` in every BNS/ANS entry) [V]. Compressed entries were not
  unpacked.
- Code overlays [I]: none found. FlushCache has 32 callers, which looks like normal DMA
  and cache upkeep. No relocatable modules on disc. All EE code seems to be in the boot ELF.

## 10. Community work and symbol leads

- No public decomp, symbol map or `.mdebug` build found for SW2 (SLUS-21462) or other
  Koei Musou PS2 games (a few web searches) [V, limited search].
- Closest relevant Koei Tecmo PS2 decomps are Fatal Frame 1/2 (`mikompilation/himuro`,
  `mikompilation/minakami`). These are Tecmo games, not Omega Force, so probably a different
  toolchain [I].
- decomp.me has many `mwcps2-*` CodeWarrior PS2 compilers (list in section 4). These are
  the main toolchain lead.
- Leads not checked: the Japanese original (Sengoku Musou 2), the PAL build, Xtreme
  Legends / Empires, demo discs, and the PC port (2008). Any of these might have an
  unstripped ELF or a map file. A cheap check if those images become available:
  `tools/elf_info.py` on their boot ELF.

## 11. What this means for the plan [I]

- Compiler: MWCC for PS2, exact build still unknown → find it first (section 4).
- Splat: single segment VRAM 0x100000, file offset 0x800; .text to 0x356100; VU microcode
  0x356100–~0x35D5C0 as data; gp 0x3A3EF0; ABI EABI64; R5900 instructions.
- Library code (~180–440 KB) is GCC-built Sony SDK 3.0 code. Mark it as library and match
  it with ee-gcc (decomp.me has 2.95.x/2.96/3.2 builds) or leave it as assembly.
- Byte-identical gate: compare the flat image first (0x29C380 bytes from offset 0x800),
  then rebuild the ELF wrapper.

## Tools used

| script | use |
|---|---|
| `tools/extract_iso.py <iso> <out_dir> [--list file] [--list-only]` | ISO9660 extract + listing (pycdlib) |
| `tools/elf_info.py <elf>` | headers, sections, symbols, .comment, .reginfo |
| `tools/code_scan.py <elf> [--text-end 0x356100]` | code/data map, prologue / jr / jal counts, function estimate, alignment per 64 KB |
| `tools/xrefs.py <elf> --text-end 0x356100 [--gp 0x3a3ef0] REGEX...` | which code references which strings |
| `tools/strings_scan.py <file> [--base 0x100000 --off 0x800] [--grep RE...]` | string categories / grep |
| `tools/disasm_range.py <elf> <vaddr_hex> <n>` | quick R5900 disassembly (rabbitizer) |
| `tools/irx_scan.py <file>...` | IRX / IOPRP module listing |
| `tools/linkdata_scan.py <LINKDATA.?NS>... [--list]` | LINKDATA TOC + first-bytes histogram |

venv packages: `pycdlib`, `rabbitizer`, `spimdisasm`, `pyelftools`, `capstone`. Run
scripts that read disc data with `python -I` (or the venv python) from the repo root.
