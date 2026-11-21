# Segment map — SLUS_214.62

Date: 2026-11-21. Where the original translation units (TUs: `.c` files and library
objects) start and end inside the stripped boot ELF, and which compiler built them.
**[V]** = checked directly on the binary by `tools/segmap.py` (counts are printed in the
generated block at the end). **[I]** = inference; the reasoning is given.

Files:

| file | content | made by |
|---|---|---|
| `config/functions.csv` | one row per function: `addr,size,class,tu_name,name,name_confidence,start_evidence,class_rule` | `tools/segmap.py --functions` |
| `config/file_map.csv` | one row per unit and section: `start,end,section,compiler,name,confidence,evidence` | `tools/segmap.py --file-map` |
| this file, generated block | summary counts, zone table, library-unit table, game-unit table, target list | `tools/segmap.py --doc` |

Regenerate everything (about 2 s):

```
.venv/Scripts/python -I tools/segmap.py disc/SLUS_214.62 \
    --functions config/functions.csv --file-map config/file_map.csv --doc docs/segments.md
```

`tools/segmap.py` uses `tools/eeimage.py` (image loading, branch decoding, jump tables).
Unknown function names use splat's style `func_%08X`, so the CSVs join with splat symbols.
`size` = start of the next function minus start (trailing nop padding included, as splat
does). `start_evidence` letters: `J` jal target, `D` pointed to by a data word, `T` target of
a tail `j`, `A` preceded by nop padding, `R` starts right after the previous `jr ra` + delay
slot, `C` address built in code with lui/addiu, `-` none.

## 1. Results in one screen

- **6,109 functions** in .text (6,108 + the 2-nop word pair at 0x100000 that splat also
  lists). Classes: **mwcc 4,974, gcc 938, asm 197, unknown 0** [V rules, I meaning].
- splat (Milestone 1) found the same starts except one: **0x1193E0**. splat folds it into
  0x119310; 0x119310 ends in an unconditional backward branch (an endless thread loop,
  libcdvd callback thread) with no forward branch past it, so 0x1193E0 cannot be part of it
  [V]. Nothing references 0x1193E0 (dead or unknown use).
- **8 compiler zones** (link order): crt0 · MWCC · GCC · MWCC · GCC · MWCC · GCC · MWCC (table
  in the generated block) [V].
- **420 units**: 1 crt0, 59 GCC library units, 360 MWCC game units. Start-boundary
  confidence over all units: high 18, medium 133, low 269; game units: high 11,
  medium 119, low 230 (meaning of the levels in section 5).
- **47 game files are named** by `__FILE__` strings, each lands in its own unit, and no
  bond ever joins two different names (section 5) [V].
- **Data follows text order** in every section: at the compiler-zone level almost perfectly,
  at the unit level 92–97 % for data/sdata/sbss/bss and 73 % for rodata (section 4) [V].
- Section boundaries corrected; a second VU microcode block (0x370100–0x374210) that triage
  did not know about sits between .data and .rodata (section 3) [V].
- **194 functions have names** (157 high, 37 medium; section 6): the 163 syscall stubs
  (153 named from their syscall number, `_root` among them; 10 left as `syscall_N`),
  29 SDK functions named from strings only they use, `_start` and `main`.

## 2. Functions

Method [V]: a control-flow linear sweep from 0x100000. A function ends at `jr ra` + delay
slot (or a tail `j`, or an unconditional backward branch) when no earlier branch in it
targets a later address; jump tables are followed (197 tables, 2,818 entries); every `jal`
target is a hard start. Then nop padding is skipped.

Cross-checks (all [V]):

| method | finds | agreement with the sweep |
|---|---:|---|
| `jal` targets | 5,095 | all 5,095 are sweep starts; 0 point inside a function |
| data words that point to text (outside jump tables) | 557 distinct starts (618 words) | 277 more words point inside functions: spot checks were numeric constants (0x100000, 0x200000, ...) and libkernl kernel-mode tables, not entry points |
| code-built pointers (lui+addiu) | 95 distinct starts | 20 more fall inside functions: all checked, numeric constants or kernel-code self-relocation |
| prologue `addiu sp,sp,-N` in the first 3 words | 4,468 starts | 0 prologues found right after an inner `jr ra` (no missed split by this test) |
| nop padding before the start | 4,270 starts | GCC code has 6 internal `jr ra; nop`-padded labels (aligned branch targets), all inside functions |
| tail `j` targets | 70 (29 also jal targets) | used only in GCC code; MWCC never emits `j` |
| splat 0.50.1 | 6,108 | identical except 0x1193E0 (above) |

365 starts have no reference of any kind (no jal, j, data or code pointer). They are
reached only by the sweep: unused statics (MWCC links whole objects) or functions reached
through a path not modelled (e.g. a pointer computed at run time) [I]. 4 `jr reg` jumps
have no resolvable table base; none of them caused a split [V].

### Compiler classification

Per-function score [V rules]:

- GCC points: start at 8 mod 16 (+3, GCC `.align 3`; every MWCC function is 16-aligned);
  s-registers saved with `sd` and none with `sq` (+2); uses `j` (+1).
- MWCC points: s-registers saved with `sq` and none with `sd` (+2); ≥ 8 bytes of nop padding
  before the start (+1, only a 16-aligned function needs that); `sltu rd,zero,rs; xori rd,rd,1`
  (+1, MWCC's `!x`).
- `asm` before scoring: crt0 (0x100000–0x100240), syscall stubs (`addiu v1,zero,N; syscall;
  jr ra; nop`, 163), frameless routines with ≥ 3 cop0/cache/sync.p/eret instructions (5,
  libkernl kernel-mode code) and frameless routines that are ≥ 50 % COP2/VU0-macro
  instructions in a GCC zone (26, libvu0 and friends; they may be C with inline asm).
  Frameless VU0-heavy functions inside MWCC zones stay `mwcc` (game code with inline asm).
- Undecided functions take the zone they sit in; islands of ≤ 2 functions inside a long run
  of the other compiler are smoothed (`class_rule` says `smoothed`). Result: 8 clean zones,
  0 `unknown`.

Not used for scoring (tested, not specific enough): re-emitted `lui` of the same `%hi`
(GCC repeats it across basic blocks too) and `sltu; xori` with a non-zero `rs` (GCC emits it
for unsigned `>=`).

## 3. Sections (corrected)

| range | section | evidence |
|---|---|---|
| 0x100000–0x356100 | .text | last epilogue 0x3560E8, VU data after [V] |
| 0x356100–0x35D5C0 (+ zeros to 0x35D600) | VU1 microcode, 15 DMA-ret/VIF-MPG packets | splat config; zero tail checked [V] |
| 0x35D600–0x370080 (+ zeros to 0x370100) | .data | first referenced item 0x35D600; last item is a 20-pointer table 0x370030–0x37007C, zeros after; highest store target 0x370008 [V]. Includes libkernl kernel-mode code around 0x360608 (triage) |
| **0x370100–0x374210** (+ zeros to 0x374300) | **second VU microcode block** (DMA tags + VIF MPG) | referenced only by game functions 0x1501D0/0x150280/0x150330 (labels inside it and its end 0x374210) [V]. Triage called this "unclear"; splat currently keeps it inside its `data` subsegment |
| 0x374300–0x39BF00 | .rodata | first item 0x374300 (used by crt0-area code); 0 stores into the range; last non-gp item 0x39BE80 [V] |
| 0x39BF00–0x39C380 | .sdata | lowest gp-relative target is exactly gp−0x7FF0 = 0x39BF00 [V]; ends at the end of file data [V] |
| 0x39C380–0x39C880 | .sbss | highest gp target 0x39C854; first non-gp (bss) item 0x39C880, so the boundary is in 0x39C858–0x39C880, most likely 0x39C880 [V/I] |
| 0x39C880–0x615000 | .bss | crt0 clears 0x39C380–0x615000 [V] |

## 4. Does data follow text order? Yes.

Each object's .data/.rodata/.sdata/.sbss/.bss contribution is placed in the same object
order as its .text. Checks [V]:

1. **SDK version strings.** Each `PsIIlibXXX` string is the first data of its library, and
   the code that uses the very next data item is that library's code: libcdvd → 0x119310,
   libdma → 0x11B3C0, libgraph → 0x125B08, libipu → 0x1279F8, libkernl → 0x12D0F0, libmc →
   0x141858, libvu0 → 0x143150, libpad → 0x16F7D0. Eight out of eight, in text order.
2. **Zone level.** Items used by only one compiler zone, sorted by address: zone order goes
   down only 2 times in 1,369 .data items, 4/1,500 rodata, 1/210 sdata, 1/271 sbss,
   10/3,224 bss.
3. **Unit level.** Items used by only one unit: share that fits one monotone chain is
   97.4 % (.data), 72.7 % (.rodata), 92.6 % (.sdata), 91.7 % (.sbss), 93.2 % (.bss). The
   misses come from extern globals (a file using another file's global that its owner never
   touches) and from our own unit errors. Rodata is lowest because shared const tables
   (vectors, lookup tables) are read from many files.
4. **`__FILE__` strings** in rodata are in exactly the same order as the functions that use
   them (all 47).

Within one file the items mostly follow function order too (pairs of single-function items
close together: 2,050 forward vs 8 backward in .data). So ordering alone cannot show where a
file ends — it can only forbid cuts (section 5).

## 5. Translation units

### Principle

A cut is never placed where evidence says "same file" (a **bond**). Bonds [V]:

- **call**: a function whose callers all lie within K = 40 functions of it (a static helper
  or a file-local API) bonds itself and its callers;
- **data**: a data item (any section) used by functions that all lie within K functions
  bonds them;
- **fptr**: a run of function pointers in data (state tables) whose targets lie within K;
- **file**: functions using the same `__FILE__` string.

Items used across more than K functions (601 "hub" globals) are ignored. Units are the
stretches between un-bonded gaps; two different labels (`__FILE__` names in MWCC code,
string-identified libraries in GCC code) inside one stretch are split at its weakest gap
(3 cases). A function whose callers all sit in one neighbouring unit joins it; leftover
runs of un-bonded functions form one unit each.

**Calibration [V]:** with K = 40 bonds join two differently named files only once
(SecretsScene.c / StgTexture.c, through a single call bond; split at the weakest gap).
K = 60 gives 3 such conflicts, 80 gives 5, 120 gives 15, so larger windows merge real
files; K = 20 gives ~45 % more units and still the same one conflict. Without any
window everything collapses into one unit (tested with prefix-max/suffix-min ordering:
one extern reference is enough).

### Confidence levels

- **high**: compiler switch, or the functions on both sides carry different labels.
- **medium**: a gap between two bonded groups. It is a *safe* cut (nothing local crosses it),
  but it may still be inside one file that has two independent halves.
- **low**: next to functions with no bonding evidence at all (small leaf/accessor functions
  called from far away). The grouping of those runs is arbitrary.

Practical meaning for matching: every cut, whatever its level, is a place where splitting the
build does not cross a static call, a shared data item or a pointer table inside the window,
and where the data order stays monotone. Splitting a real file in two at such a place still
links to the same bytes (data blocks stay in order); merging two real files is the riskier
error, and the K calibration keeps it rare. So the map can be used as-is to start; real file
borders will become clearer once code is decompiled (headers, static data, line numbers in
the `__FILE__`/`__LINE__` loader calls).

### Signals tried that did not work

- **Text padding**: MWCC pads every function to 16, so object borders are invisible in
  MWCC text. GCC objects are only 8-aligned (the first GCC object starts at 0x107928 = 8 mod
  16); only 2 gaps ≥ 8 bytes exist in all GCC zones [V].
- **Global data ordering (prefix max / suffix min)**: one extern reference blocks every cut
  between its two ends; collapses to one unit [V].
- **Data interleaving between neighbouring units** as a "same file" bond: tested as merge
  rule (even requiring mutual interleave) it joined 5–12 pairs of differently named files;
  as a check it fires on 4 of the 18 certain (high) cuts as often as on medium ones, so it is
  dominated by extern references. It is only reported in the evidence column
  (`[data interleaves: ...]`) [V].
- **Object alignment in data**: .sbss items of neighbouring files are packed at 4-byte
  granularity, no padding to see [V].

## 6. Libraries (GCC zones)

Hand-checked summary of the generated library-unit table (ranges are unit borders):

| range | library | evidence |
|---|---|---|
| 0x100000–0x100240 | crt0 (asm) | entry 0x100008, InitThread/InitHeap/FlushCache/main sequence; `_root` 0x100220 = ExitThread stub [V] |
| 0x107928–0x1145F0 | **unidentified GCC library with two `sd_call.c` RPC objects** | "EE sd_call.c -- Error ee SifBindRpc" used at 0x10FE78 and 0x1142F0; 101 calls to SignalSema, SIF RPC use; called almost only by game unit 0x114ED0. Most likely the EE side of Koei's sound system talking to the `KOEI_Sound_Driver` IOP module [I, medium]. No SDK version string |
| 0x119208–0x11B268 | libcdvd | version string + sceCd strings [V] |
| 0x11B268–0x11BA98 | libdma | version string + "libdma: sync timeout" [V] |
| 0x11BA98–0x11BAF0 | ? (3 tiny functions) | between libdma and libc [I] |
| 0x11BAF0–0x125978 | libc (newlib-style: `_vfprintf_r`, dtoa, ...) | strings; no version string [V strings / I extent] |
| 0x125978–0x1275F0 | libgraph | version string, `sceGsSyncPath` [V] |
| 0x1275F0–0x127C40 | libipu | version string by data order only (one function, 0x1279F8, uses libipu data) [V/I] |
| 0x127C40–0x1340F0 | libkernl | version string, 163 syscall stubs, SIF RPC, `sceOpen`... stdio semaphores, TLB/kernel-mode code, `rom0:UDNL` reboot, its own printf formatter at 0x129340 (its rodata sits inside libkernl's rodata) [V] |
| 0x1340F0–0x134350 | ? (5 functions, data right after libkernl's) | probably libkernl tail [I, low] |
| 0x134350–0x137068 | probably libm (float math) | 20 % FPU instructions, many rodata constants, no strings [I, low] |
| 0x137068–0x1370B0 | ? (3 tiny functions) | [I] |
| 0x1370B0–0x1415C8 | libmpeg (MPEG/IPU decode) | strings [V]; no version string |
| 0x1415C8–0x142E00 | libmc | version string + `sceMc_sema_*` [V] |
| 0x142E00–0x143B50 | libvu0 | version string + 35–90 % VU0-macro code [V] |
| 0x16F7D0–0x170F00 | libpad | version string + libpad strings [V] |
| 0x170F00–0x1713B0 | libmtap | `[libmtap.a ...]` string [V] |

Link order (text and data agree): game · sound lib · game · libcdvd · libdma · libc ·
libgraph · libipu · libkernl · (libm?) · libmpeg · libmc · libvu0 · game · libpad · libmtap ·
game.

Inside the library blocks the per-object borders are mostly **low** confidence: Sony archive
members are small, GCC objects are only 8-aligned, and there are no per-object strings. The
labels and block extents above are the useful part.

**Names [V]:** 163 syscall stubs named from the syscall number using the ps2sdk number table
(`ee/kernel/include/syscallnr.h`; ps2sdk-style names, e.g. `SetupThread` for Sony's
`InitThread`); 10 stubs with numbers not in that table stay `syscall_N` (medium). From
strings used by exactly one function (medium unless the string names the function):
`sceGsSyncPath`, `sceCdStRead` (high); `sceCdInit`, `scePadInit`, `scePadPortOpen`,
`sceMtapInit`, `_vfprintf_r`, `sceSifBindRpc`, and the 21 stdio calls `sceOpen` …
`sceReadlink` (medium). Plus `_start`, `_root`, `main`.

**Disagreement to resolve:** `config/symbol_addrs.txt` names 0x1282F0 `iFlushCache`, but its
stub loads syscall **0x66 (102) = CpuConfig** in the ps2sdk table (iFlushCache is −0x68).
The next stub, 0x128300, is −0x67 (iGetCop0). `functions.csv` uses `CpuConfig`.

## 7. Game code (MWCC zones)

The full per-unit table (range, name, function count, bytes, average function size, number
of functions ≥ 0x1000 bytes, largest function, FPU and VU0 share) is in the generated block.
Units without a `__FILE__` name are called `tu_<start>`, with a suffix when the unit calls
into a library (`_sound`, `_cdvd`, `_gs`, `_dma`, `_pad`, `_memcard`, `_movie`).

Overall [V]: 4,974 MWCC functions, 2,215,120 bytes (average ~445 bytes). The upper zone
0x1713B0–0x356100 holds 4,348 of them. FPU use is highest in Weapon.c (26 % COP1),
Bullet.c, SceneLoading.c, MiniMap.c (~21 %), im_manager.c (18 %); VU0 macro code appears in
model/effect/texture units (StgTexture.c 17 %, Bullet.c and Weapon.c 11 %, effect.c 10 %).

### Recommended first targets (to pin the compiler build and flags)

1. **StateInitialize.c, 0x161110–0x161620** — 8 functions, 0x510 bytes, largest 0x17C,
   no FPU/VU0, file name known, both cuts medium. Plain integer state code that calls the
   loader with `__FILE__`/`__LINE__`.
2. **file.c, 0x1023E0–0x1029F0** — 10 functions, 0x610 bytes, largest 0x1F8, integer only.
   Holds the LINKDATA loader 0x1026A0 (125 callers, `__FILE__`/`__LINE__` arguments), so its
   prototype helps every other file. Start cut medium; end cut low (`main` follows at
   0x1029F0, probably its own file).
3. **HorseModel.c, 0x2F3750–0x2F3AD0** — 5 functions, 0x380 bytes, largest 0x14C, integer
   only.

Backups: FlagModel.c (0x2EBD50, 8 functions, 0x500 bytes, integer only), SeManager.c
(0x243FC0, 50 small functions, 0x1B90 bytes, integer only). For compiler-flag tests the
exact file borders matter little: any small leaf function from these units can be compiled
alone.

## 8. Open questions

- Real borders inside the 230 low-confidence game cuts and inside the library blocks.
  Better evidence will come from decompiled code (static data per file, header-inlined
  helpers, the `__LINE__` values passed to the loader).
- Identity of the GCC library at 0x107928–0x10D5D0 (the part before the `sd_call.c` objects)
  and of the small unlabeled GCC blocks (0x11BA98, 0x1340F0, 0x137068); libm is a guess.
- Which part of `.data` is the libkernl kernel-mode code (copied to kernel memory at run
  time; needs its own VRAM if it is ever disassembled).
- Whether the second VU block (0x370100) should become its own splat subsegment
  (recommended; it is microcode, not data).
- 277 data words point inside functions; samples were constants, but they were not all
  checked one by one.
- 365 functions have no reference at all; some may be reached in ways not modelled.

## Generated

<!-- BEGIN GENERATED -->
### Generated summary (tools/segmap.py)

```
== functions
sweep functions: 6109 {'leading_padding': 1, 'tail_j': 62, 'jr_ra': 6041, 'back_branch': 4, 'split_at_call_target': 1}
jal targets in text: 5095 -> at a sweep start: 5095 inside a function: 0
j targets: 70 (of which also jal targets: 29)
data words -> text: at function start 618 (distinct 557), inside functions 277 (16-aligned 164), jump-table entries 2818 in 197 tables
starts with prologue (addiu sp,-N in first 3 words): 4468 | prologue right after an inner jr ra (missed split?): 0
starts preceded by nop padding: 4270 | starts reached only by sweep (no jal/ptr/j): 452 | unresolved jr reg: 4
start alignment mod16: {0: 5617, 8: 491, 12: 1}
== classification
classes: {'asm': 197, 'mwcc': 4974, 'gcc': 938}
asm rules: {'leading_nops': 1, 'crt0_entry': 1, 'crt0_object': 1, 'syscall_stub zone_edge': 1, 'syscall_stub': 162, 'cop0_noframe': 5, 'vu0_macro_noframe': 26}
compiler zones (first function .. end):
  asm   0x100000-0x100240     4 funcs  0x000240 bytes
  mwcc  0x100240-0x107928   184 funcs  0x0076E8 bytes
  gcc   0x107928-0x1145F0   244 funcs  0x00CCC8 bytes
  mwcc  0x1145F0-0x119208   109 funcs  0x004C18 bytes
  gcc   0x119208-0x143B50   844 funcs  0x02A948 bytes
  mwcc  0x143B50-0x16F7D0   333 funcs  0x02BC80 bytes
  gcc   0x16F7D0-0x1713B0    43 funcs  0x001BE0 bytes
  mwcc  0x1713B0-0x356100  4348 funcs  0x1E4D50 bytes
code-built pointers (lui+addiu) to function starts: 95 distinct; to non-starts: 20
starts with no reference of any kind (jal, j, data pointer, code pointer): 365
== sections
data refs from code: 29195 {'addr': 8365, 'store': 8167, 'load': 9555, 'gp_load': 1930, 'gp_store': 995, 'gp_addr': 183}
gp-relative targets: lowest 0x39BF00 (gp-0x7FF0 = 0x39BF00) highest 0x39C854
first non-gp ref >= sbss items end: 0x39C880
last non-gp ref below sdata start: 0x39BE80
checks: vu1 tail 0x35D5C0-0x35D600 zero: True | data tail 0x370080-0x370100 zero: True | vu2 tail 0x374210-0x374300 zero: True
highest non-gp store target below sdata: 0x370008 | stores into rodata range: 0
vu2 block referenced by functions: 0x1501D0 0x150280 0x150330
== libraries
  version string libcdvd   at 0x35E100 -> next data item used by 15 gcc functions, first 0x119310
  version string libdma    at 0x35FCC0 -> next data item used by 2 gcc functions, first 0x11B3C0
  version string libgraph  at 0x360460 -> next data item used by 1 gcc functions, first 0x125B08
  version string libipu    at 0x3604A0 -> next data item used by 1 gcc functions, first 0x1279F8
  version string libkernl  at 0x360520 -> next data item used by 2 gcc functions, first 0x12D0F0
  version string libmc     at 0x361DE0 -> next data item used by 18 gcc functions, first 0x141858
  version string libvu0    at 0x361E00 -> next data item used by 1 gcc functions, first 0x143150
  version string libpad    at 0x3630C0 -> next data item used by 2 gcc functions, first 0x16F7D0
gcc functions with a library label: 759 of 1131 {'none': 372, 'string': 219, 'between': 408, 'calls': 90, 'version_string': 42}
== units
bonds: gaps covered 5128 of 6108; gaps >= 8 bytes inside gcc zones: 2; label conflicts split: 3; hub data items (span > K): 601
  label conflict: libgraph@0x126898 / libipu@0x1279F8 cut after 0x127590 (cover 1: {'call': 1})
  label conflict: libipu@0x1279F8 / libkernl@0x127C40 cut after 0x1279F8 (cover 1: {'call': 1})
  label conflict: SecretsScene.c@0x1FA130 / StgTexture.c@0x1FC840 cut after 0x1FAA80 (cover 1: {'call': 1})
cuts whose two sides have interleaving unit-private data (by original confidence): {'medium': 29, 'low': 21, 'high': 4}
units: 420 by compiler: {'asm': 1, 'mwcc': 360, 'gcc': 59}
start-boundary confidence: {'high': 18, 'medium': 133, 'low': 269}
mwcc units by confidence: {'high': 11, 'medium': 119, 'low': 230}
named mwcc units (__FILE__): 47 | names with no code reference found: -
== data order vs text order
  vu1    unit-private items    15, in longest monotone chain     6 (40.0%), descents    7 | single-zone items    15, zone descents 0
  data   unit-private items  1339, in longest monotone chain  1304 (97.4%), descents   15 | single-zone items  1369, zone descents 2
  vu2    unit-private items     5, in longest monotone chain     5 (100.0%), descents    0 | single-zone items     5, zone descents 0
  rodata unit-private items  1421, in longest monotone chain  1033 (72.7%), descents   57 | single-zone items  1500, zone descents 4
  sdata  unit-private items   202, in longest monotone chain   187 (92.6%), descents    1 | single-zone items   210, zone descents 1
  sbss   unit-private items   254, in longest monotone chain   233 (91.7%), descents   14 | single-zone items   271, zone descents 1
  bss    unit-private items  2928, in longest monotone chain  2729 (93.2%), descents   84 | single-zone items  3224, zone descents 10
per-unit data ranges: 467 {'data': 108, 'rodata': 152, 'sdata': 38, 'sbss': 54, 'bss': 115}
```

### Compiler zones

| zone | range | functions | bytes |
|---|---|---:|---:|
| asm | 0x100000-0x100240 | 4 | 0x240 |
| mwcc | 0x100240-0x107928 | 184 | 0x76E8 |
| gcc | 0x107928-0x1145F0 | 244 | 0xCCC8 |
| mwcc | 0x1145F0-0x119208 | 109 | 0x4C18 |
| gcc | 0x119208-0x143B50 | 844 | 0x2A948 |
| mwcc | 0x143B50-0x16F7D0 | 333 | 0x2BC80 |
| gcc | 0x16F7D0-0x1713B0 | 43 | 0x1BE0 |
| mwcc | 0x1713B0-0x356100 | 4348 | 0x1E4D50 |

### Library units (GCC zones)

| range | name | funcs | bytes | fpu% | vu0% | start conf | start evidence |
|---|---|---:|---:|---:|---:|---|---|
| 0x100000-0x100240 | crt0 | 4 | 0x240 | 23.9 | 0.0 | high | text start |
| 0x107928-0x10B320 | gcclib_00107928 | 81 | 0x39F8 | 0.4 | 0.0 | high | compiler switch mwcc->gcc |
| 0x10B320-0x10B4A0 | gcclib_0010B320 | 3 | 0x180 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x10B4A0-0x10B698 | gcclib_0010B4A0 | 4 | 0x1F8 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x10B698-0x10BDA0 | gcclib_0010B698 | 13 | 0x708 | 0.0 | 0.0 | medium | gap between two bonded units |
| 0x10BDA0-0x10D378 | gcclib_0010BDA0 | 46 | 0x15D8 | 0.0 | 0.0 | medium | gap between two bonded units |
| 0x10D378-0x10D440 | gcclib_0010D378 | 2 | 0xC8 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x10D440-0x10D4E0 | gcclib_0010D440 | 2 | 0xA0 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x10D4E0-0x10D5D0 | gcclib_0010D4E0 | 4 | 0xF0 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x10D5D0-0x111E38 | sd_call_0010D5D0 | 55 | 0x4868 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x111E38-0x1145F0 | sd_call_00111E38 | 34 | 0x27B8 | 0.0 | 0.0 | medium | gap between two bonded units |
| 0x119208-0x11B268 | libcdvd_00119208 | 38 | 0x2060 | 0.0 | 0.0 | high | compiler switch mwcc->gcc |
| 0x11B268-0x11BA98 | libdma_0011B268 | 18 | 0x830 | 0.0 | 0.0 | high | last/first functions carry different libraries |
| 0x11BA98-0x11BAF0 | libgraph_0011BA98 | 3 | 0x58 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x11BAF0-0x11F2E0 | libc_0011BAF0 | 39 | 0x37F0 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x11F2E0-0x11F5C8 | libc_0011F2E0 | 4 | 0x2E8 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x11F5C8-0x1201E0 | libc_0011F5C8 | 11 | 0xC18 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x1201E0-0x120250 | gcclib_001201E0 | 1 | 0x70 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x120250-0x122E18 | libc_00120250 | 31 | 0x2BC8 | 1.8 | 0.0 | low | next to functions with no bonding evidence |
| 0x122E18-0x1247B0 | libc_00122E18 | 6 | 0x1998 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x1247B0-0x124B80 | libc_001247B0 | 4 | 0x3D0 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x124B80-0x125978 | libc_00124B80 | 18 | 0xDF8 | 0.2 | 0.0 | medium | gap between two bonded units |
| 0x125978-0x125B80 | libgraph_00125978 | 3 | 0x208 | 0.0 | 1.6 | low | next to functions with no bonding evidence |
| 0x125B80-0x125FA8 | libgraph_00125B80 | 3 | 0x428 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x125FA8-0x1275F0 | libgraph_00125FA8 | 17 | 0x1648 | 0.0 | 0.2 | medium | split between different libraries at weakest bond |
| 0x1275F0-0x127C40 | libipu_001275F0 | 7 | 0x650 | 0.0 | 0.0 | medium | split between different libraries at weakest bond |
| 0x127C40-0x127D50 | libkernl_00127C40 | 17 | 0x110 | 0.0 | 0.0 | high | last/first functions carry different libraries |
| 0x127D50-0x1283D0 | libkernl_00127D50 | 104 | 0x680 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x1283D0-0x128720 | libkernl_001283D0 | 22 | 0x350 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x128720-0x1288B0 | libc_00128720 | 11 | 0x190 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x1288B0-0x1289D8 | gcclib_001288B0 | 2 | 0x128 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x1289D8-0x1289F0 | gcclib_001289D8 | 1 | 0x18 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x1289F0-0x128B18 | gcclib_001289F0 | 2 | 0x128 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x128B18-0x128B30 | gcclib_00128B18 | 1 | 0x18 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x128B30-0x129318 | libkernl_00128B30 | 16 | 0x7E8 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x129318-0x129340 | libkernl_00129318 | 1 | 0x28 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x129340-0x12AE48 | libkernl_00129340 | 34 | 0x1B08 | 0.2 | 0.0 | low | next to functions with no bonding evidence |
| 0x12AE48-0x12AE78 | libkernl_0012AE48 | 2 | 0x30 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x12AE78-0x12C6D8 | libkernl_0012AE78 | 39 | 0x1860 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x12C6D8-0x130310 | libkernl_0012C6D8 | 44 | 0x3C38 | 0.0 | 0.0 | medium | gap between two bonded units |
| 0x130310-0x130860 | libkernl_00130310 | 11 | 0x550 | 0.0 | 0.0 | medium | gap between two bonded units |
| 0x130860-0x1315C0 | libkernl_00130860 | 18 | 0xD60 | 0.0 | 0.0 | medium | gap between two bonded units |
| 0x1315C0-0x1318A0 | libkernl_001315C0 | 4 | 0x2E0 | 0.0 | 0.0 | medium | gap between two bonded units |
| 0x1318A0-0x1340F0 | libkernl_001318A0 | 94 | 0x2850 | 0.2 | 0.0 | medium | gap between two bonded units |
| 0x1340F0-0x134350 | gcclib_001340F0 | 5 | 0x260 | 0.0 | 0.0 | medium | gap between two bonded units |
| 0x134350-0x137068 | gcclib_00134350 | 16 | 0x2D18 | 19.7 | 0.0 | medium | gap between two bonded units |
| 0x137068-0x1370B0 | gcclib_00137068 | 3 | 0x48 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x1370B0-0x13D1E0 | libmpeg_001370B0 | 101 | 0x6130 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x13D1E0-0x13D248 | libmpeg_0013D1E0 | 3 | 0x68 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x13D248-0x13E3A0 | libmpeg_0013D248 | 7 | 0x1158 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x13E3A0-0x13E5C0 | libmpeg_0013E3A0 | 2 | 0x220 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x13E5C0-0x1413B8 | libmpeg_0013E5C0 | 8 | 0x2DF8 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x1413B8-0x141588 | libmpeg_001413B8 | 4 | 0x1D0 | 0.0 | 0.0 | medium | gap between two bonded units |
| 0x141588-0x1415C8 | gcclib_00141588 | 1 | 0x40 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x1415C8-0x142E00 | libmc_001415C8 | 26 | 0x1838 | 0.0 | 0.0 | low | next to functions with no bonding evidence |
| 0x142E00-0x142E30 | gcclib_00142E00 | 1 | 0x30 | 0.0 | 90.9 | low | next to functions with no bonding evidence |
| 0x142E30-0x143718 | libvu0_00142E30 | 31 | 0x8E8 | 15.5 | 34.7 | low | next to functions with no bonding evidence |
| 0x143718-0x143B50 | gcclib_00143718 | 10 | 0x438 | 37.3 | 38.0 | low | next to functions with no bonding evidence |
| 0x16F7D0-0x170F00 | libpad_0016F7D0 | 33 | 0x1730 | 0.0 | 0.0 | high | compiler switch mwcc->gcc |
| 0x170F00-0x1713B0 | libmtap_00170F00 | 10 | 0x4B0 | 0.0 | 0.0 | high | adjacent bonded units with different libraries |

### Game-code units (MWCC zones)

avg = average function size in bytes; big = functions >= 0x1000 bytes; fpu/vu0 = % of instructions that are COP1 / COP2 (VU0 macro).

| range | name | funcs | bytes | avg | big | max | fpu% | vu0% | start conf |
|---|---|---:|---:|---:|---:|---:|---:|---:|---|
| 0x100240-0x100DE0 | tu_00100240 | 16 | 0xBA0 | 186 | 0 | 0x2C4 | 5.4 | 0.0 | high |
| 0x100DE0-0x1023E0 | tu_00100DE0_gs_dma | 35 | 0x1600 | 160 | 0 | 0x40C | 0.1 | 0.0 | medium |
| 0x1023E0-0x1029F0 | file.c | 10 | 0x610 | 155 | 0 | 0x1F8 | 0.0 | 0.0 | medium |
| 0x1029F0-0x102A50 | tu_001029F0 | 1 | 0x60 | 96 | 0 | 0x58 | 0.0 | 0.0 | low |
| 0x102A50-0x103060 | tu_00102A50 | 13 | 0x610 | 119 | 0 | 0x15C | 0.0 | 0.0 | low |
| 0x103060-0x104290 | tu_00103060_pad_multitap | 20 | 0x1230 | 232 | 0 | 0x4E0 | 1.6 | 1.1 | medium |
| 0x104290-0x104560 | tu_00104290 | 5 | 0x2D0 | 144 | 0 | 0xCC | 0.0 | 0.0 | low |
| 0x104560-0x104F90 | tu_00104560 | 14 | 0xA30 | 186 | 0 | 0x174 | 0.0 | 0.0 | low |
| 0x104F90-0x105100 | tu_00104F90 | 3 | 0x170 | 122 | 0 | 0xB8 | 0.0 | 0.0 | low |
| 0x105100-0x106300 | tu_00105100 | 35 | 0x1200 | 131 | 0 | 0xD0 | 0.0 | 0.0 | low |
| 0x106300-0x106C10 | tu_00106300_cdvd_dma | 11 | 0x910 | 210 | 0 | 0x22C | 0.0 | 0.0 | medium |
| 0x106C10-0x106E30 | tu_00106C10_gs | 5 | 0x220 | 108 | 0 | 0xE0 | 0.0 | 0.0 | low |
| 0x106E30-0x107830 | tu_00106E30 | 15 | 0xA00 | 170 | 0 | 0x1DC | 0.0 | 0.0 | low |
| 0x107830-0x107928 | tu_00107830 | 1 | 0xF8 | 248 | 0 | 0xF8 | 0.0 | 0.0 | low |
| 0x1145F0-0x114ED0 | tu_001145F0 | 7 | 0x8E0 | 324 | 0 | 0x3FC | 32.3 | 23.9 | high |
| 0x114ED0-0x118010 | tu_00114ED0_gs_cdvd | 82 | 0x3140 | 153 | 0 | 0x23C | 0.5 | 0.0 | low |
| 0x118010-0x118150 | tu_00118010_sound | 4 | 0x140 | 80 | 0 | 0xE0 | 0.0 | 0.0 | medium |
| 0x118150-0x1181A0 | tu_00118150 | 2 | 0x50 | 40 | 0 | 0x3C | 0.0 | 0.0 | medium |
| 0x1181A0-0x1181C0 | tu_001181A0_sound | 1 | 0x20 | 32 | 0 | 0x20 | 0.0 | 0.0 | low |
| 0x1181C0-0x118310 | tu_001181C0 | 5 | 0x150 | 67 | 0 | 0x78 | 0.0 | 0.0 | low |
| 0x118310-0x118670 | tu_00118310_dma_gs | 2 | 0x360 | 432 | 0 | 0x23C | 38.7 | 5.7 | medium |
| 0x118670-0x119208 | tu_00118670 | 6 | 0xB98 | 494 | 0 | 0x3D4 | 8.4 | 0.0 | low |
| 0x143B50-0x143B80 | tu_00143B50 | 1 | 0x30 | 48 | 0 | 0x24 | 0.0 | 0.0 | high |
| 0x143B80-0x144340 | tu_00143B80 | 14 | 0x7C0 | 141 | 0 | 0x1A4 | 0.0 | 0.0 | low |
| 0x144340-0x146310 | tu_00144340 | 6 | 0x1FD0 | 1357 | 0 | 0xBD0 | 0.0 | 0.0 | medium |
| 0x146310-0x147B20 | font.c | 11 | 0x1810 | 560 | 0 | 0x8D8 | 11.4 | 0.0 | medium |
| 0x147B20-0x147B30 | tu_00147B20 | 1 | 0x10 | 16 | 0 | 0x8 | 0.0 | 0.0 | low |
| 0x147B30-0x14FF00 | tu_00147B30 | 65 | 0x83D0 | 519 | 1 | 0x3C58 | 10.2 | 24.0 | low |
| 0x14FF00-0x151020 | tu_0014FF00 | 17 | 0x1120 | 257 | 0 | 0x334 | 13.1 | 3.4 | low |
| 0x151020-0x15FB70 | tu_00151020 | 72 | 0xEB50 | 836 | 4 | 0x1930 | 13.1 | 8.4 | low |
| 0x15FB70-0x15FE20 | tu_0015FB70 | 4 | 0x2B0 | 172 | 0 | 0x1A0 | 22.5 | 9.5 | low |
| 0x15FE20-0x15FFD0 | tu_0015FE20 | 5 | 0x1B0 | 86 | 0 | 0xEC | 0.0 | 0.0 | low |
| 0x15FFD0-0x161110 | tu_0015FFD0 | 11 | 0x1140 | 401 | 0 | 0x8D4 | 0.0 | 0.0 | medium |
| 0x161110-0x161620 | StateInitialize.c | 8 | 0x510 | 162 | 0 | 0x17C | 0.0 | 0.0 | medium |
| 0x161620-0x164810 | tu_00161620 | 22 | 0x31F0 | 581 | 0 | 0x5F4 | 21.6 | 21.9 | medium |
| 0x164810-0x164C10 | tu_00164810 | 4 | 0x400 | 256 | 0 | 0x2C4 | 3.2 | 14.5 | low |
| 0x164C10-0x1652F0 | tu_00164C10 | 4 | 0x6E0 | 440 | 0 | 0x3B8 | 1.4 | 0.0 | low |
| 0x1652F0-0x167600 | tu_001652F0 | 10 | 0x2310 | 897 | 0 | 0x9B8 | 9.0 | 7.6 | low |
| 0x167600-0x16B1C0 | tu_00167600 | 30 | 0x3BC0 | 509 | 0 | 0xFF8 | 6.4 | 5.1 | low |
| 0x16B1C0-0x16B6D0 | tu_0016B1C0 | 7 | 0x510 | 185 | 0 | 0x308 | 10.5 | 5.7 | low |
| 0x16B6D0-0x16B970 | tu_0016B6D0 | 2 | 0x2A0 | 336 | 0 | 0x158 | 0.6 | 0.0 | low |
| 0x16B970-0x16BB80 | tu_0016B970 | 3 | 0x210 | 176 | 0 | 0x16C | 0.8 | 0.0 | medium |
| 0x16BB80-0x16BDA0 | tu_0016BB80 | 5 | 0x220 | 108 | 0 | 0x104 | 5.4 | 0.0 | low |
| 0x16BDA0-0x16E910 | Weapon.c | 23 | 0x2B70 | 483 | 0 | 0xC44 | 26.1 | 10.5 | low |
| 0x16E910-0x16E9E0 | tu_0016E910 | 1 | 0xD0 | 208 | 0 | 0xD0 | 32.7 | 0.0 | low |
| 0x16E9E0-0x16F7D0 | tu_0016E9E0 | 7 | 0xDF0 | 509 | 0 | 0x3A0 | 9.5 | 36.9 | low |
| 0x1713B0-0x17B170 | MotionManager.c | 50 | 0x9DC0 | 807 | 1 | 0x1AC4 | 11.9 | 7.5 | high |
| 0x17B170-0x17BFE0 | tu_0017B170_gs_dma | 6 | 0xE70 | 616 | 0 | 0x8DC | 0.0 | 0.0 | medium |
| 0x17BFE0-0x17C2F0 | tu_0017BFE0 | 14 | 0x310 | 56 | 0 | 0xE0 | 0.0 | 0.0 | medium |
| 0x17C2F0-0x17CF00 | tu_0017C2F0 | 2 | 0xC10 | 1544 | 0 | 0xBA8 | 0.0 | 0.0 | low |
| 0x17CF00-0x17D0C0 | tu_0017CF00 | 2 | 0x1C0 | 224 | 0 | 0x114 | 15.9 | 0.0 | low |
| 0x17D0C0-0x17D360 | tu_0017D0C0 | 2 | 0x2A0 | 336 | 0 | 0x1FC | 26.7 | 0.0 | medium |
| 0x17D360-0x17DAE0 | tu_0017D360 | 1 | 0x780 | 1920 | 0 | 0x774 | 0.0 | 0.0 | low |
| 0x17DAE0-0x180FF0 | tu_0017DAE0 | 12 | 0x3510 | 1132 | 1 | 0x1BD8 | 19.1 | 2.7 | low |
| 0x180FF0-0x181470 | tu_00180FF0 | 4 | 0x480 | 288 | 0 | 0x244 | 0.0 | 0.0 | low |
| 0x181470-0x181970 | tu_00181470 | 2 | 0x500 | 640 | 0 | 0x430 | 24.0 | 0.0 | low |
| 0x181970-0x181EC0 | tu_00181970 | 6 | 0x550 | 226 | 0 | 0x1F0 | 0.9 | 0.0 | low |
| 0x181EC0-0x18BC80 | sc_ctrl.c | 130 | 0x9DC0 | 310 | 0 | 0x8D4 | 4.5 | 0.0 | low |
| 0x18BC80-0x18BDA0 | tu_0018BC80 | 1 | 0x120 | 288 | 0 | 0x114 | 18.8 | 0.0 | low |
| 0x18BDA0-0x18C1A0 | tu_0018BDA0 | 2 | 0x400 | 512 | 0 | 0x3B4 | 0.0 | 0.0 | low |
| 0x18C1A0-0x18C230 | tu_0018C1A0 | 3 | 0x90 | 48 | 0 | 0x38 | 0.0 | 0.0 | low |
| 0x18C230-0x18C2C0 | tu_0018C230 | 2 | 0x90 | 72 | 0 | 0x4C | 0.0 | 0.0 | low |
| 0x18C2C0-0x18C480 | tu_0018C2C0 | 5 | 0x1C0 | 89 | 0 | 0x78 | 0.0 | 0.0 | medium |
| 0x18C480-0x18C930 | tu_0018C480 | 10 | 0x4B0 | 120 | 0 | 0x100 | 7.1 | 0.0 | low |
| 0x18C930-0x190780 | Field.c | 50 | 0x3E50 | 319 | 0 | 0x5D8 | 2.0 | 0.8 | low |
| 0x190780-0x190C90 | tu_00190780 | 7 | 0x510 | 185 | 0 | 0x130 | 1.9 | 0.0 | low |
| 0x190C90-0x190F10 | tu_00190C90 | 3 | 0x280 | 213 | 0 | 0x180 | 3.8 | 0.0 | low |
| 0x190F10-0x191160 | tu_00190F10 | 7 | 0x250 | 84 | 0 | 0x88 | 0.0 | 0.0 | low |
| 0x191160-0x191540 | tu_00191160 | 6 | 0x3E0 | 165 | 0 | 0x180 | 21.2 | 0.0 | low |
| 0x191540-0x191570 | tu_00191540 | 2 | 0x30 | 24 | 0 | 0x1C | 0.0 | 0.0 | low |
| 0x191570-0x1961E0 | Stage.c | 72 | 0x4C70 | 271 | 0 | 0x6F4 | 9.3 | 3.8 | low |
| 0x1961E0-0x196C20 | tu_001961E0 | 6 | 0xA40 | 437 | 0 | 0x640 | 6.6 | 0.0 | medium |
| 0x196C20-0x196D40 | tu_00196C20 | 1 | 0x120 | 288 | 0 | 0x114 | 0.0 | 0.0 | low |
| 0x196D40-0x196E60 | tu_00196D40 | 2 | 0x120 | 144 | 0 | 0xA8 | 0.0 | 64.2 | low |
| 0x196E60-0x197AB0 | tu_00196E60 | 33 | 0xC50 | 95 | 0 | 0x170 | 1.8 | 1.5 | medium |
| 0x197AB0-0x19A520 | tu_00197AB0 | 43 | 0x2A70 | 252 | 0 | 0x334 | 0.7 | 0.0 | medium |
| 0x19A520-0x19AD10 | sc_ubase.c | 6 | 0x7F0 | 338 | 0 | 0x588 | 13.8 | 0.8 | low |
| 0x19AD10-0x19BA20 | tu_0019AD10 | 7 | 0xD10 | 477 | 0 | 0x348 | 4.1 | 0.0 | low |
| 0x19BA20-0x19CBE0 | tu_0019BA20 | 10 | 0x11C0 | 454 | 0 | 0x3A0 | 1.6 | 0.0 | medium |
| 0x19CBE0-0x19D020 | tu_0019CBE0 | 6 | 0x440 | 181 | 0 | 0x158 | 10.9 | 0.0 | low |
| 0x19D020-0x19D310 | tu_0019D020 | 6 | 0x2F0 | 125 | 0 | 0xB4 | 0.0 | 0.0 | low |
| 0x19D310-0x19E2E0 | tu_0019D310 | 9 | 0xFD0 | 449 | 0 | 0x884 | 3.1 | 0.0 | low |
| 0x19E2E0-0x19F230 | tu_0019E2E0 | 3 | 0xF50 | 1306 | 0 | 0x7EC | 3.1 | 0.0 | low |
| 0x19F230-0x1A0380 | tu_0019F230 | 1 | 0x1150 | 4432 | 1 | 0x1150 | 15.3 | 0.0 | low |
| 0x1A0380-0x1A0B20 | tu_001A0380 | 2 | 0x7A0 | 976 | 0 | 0x5A0 | 7.2 | 0.0 | low |
| 0x1A0B20-0x1A1CA0 | tu_001A0B20 | 2 | 0x1180 | 2240 | 1 | 0x1018 | 26.5 | 0.0 | medium |
| 0x1A1CA0-0x1A1EB0 | tu_001A1CA0 | 2 | 0x210 | 264 | 0 | 0x15C | 0.0 | 0.0 | low |
| 0x1A1EB0-0x1A7980 | tu_001A1EB0 | 64 | 0x5AD0 | 363 | 0 | 0x870 | 2.5 | 0.0 | low |
| 0x1A7980-0x1A7B50 | tu_001A7980 | 3 | 0x1D0 | 154 | 0 | 0xC4 | 0.0 | 0.0 | low |
| 0x1A7B50-0x1A7EA0 | tu_001A7B50 | 2 | 0x350 | 424 | 0 | 0x20C | 0.0 | 0.0 | low |
| 0x1A7EA0-0x1A8A00 | tu_001A7EA0 | 2 | 0xB60 | 1456 | 0 | 0x9B4 | 0.0 | 0.0 | medium |
| 0x1A8A00-0x1A9210 | tu_001A8A00 | 2 | 0x810 | 1032 | 0 | 0x710 | 0.0 | 0.0 | medium |
| 0x1A9210-0x1AABA0 | tu_001A9210 | 6 | 0x1990 | 1090 | 0 | 0x710 | 0.0 | 0.0 | low |
| 0x1AABA0-0x1ACA90 | tu_001AABA0 | 22 | 0x1EF0 | 360 | 0 | 0x208 | 0.0 | 0.0 | low |
| 0x1ACA90-0x1ACD60 | tu_001ACA90 | 2 | 0x2D0 | 360 | 0 | 0x208 | 0.0 | 0.0 | medium |
| 0x1ACD60-0x1AD1A0 | tu_001ACD60 | 2 | 0x440 | 544 | 0 | 0x21C | 0.0 | 0.0 | low |
| 0x1AD1A0-0x1AD7E0 | tu_001AD1A0 | 3 | 0x640 | 533 | 0 | 0x438 | 2.0 | 0.0 | low |
| 0x1AD7E0-0x1ADFD0 | tu_001AD7E0 | 4 | 0x7F0 | 508 | 0 | 0x630 | 9.9 | 0.0 | medium |
| 0x1ADFD0-0x1AE940 | tu_001ADFD0 | 3 | 0x970 | 805 | 0 | 0x758 | 9.2 | 0.0 | medium |
| 0x1AE940-0x1B2E80 | cmnparts.c | 40 | 0x4540 | 443 | 0 | 0xACC | 11.0 | 0.3 | medium |
| 0x1B2E80-0x1B4A30 | tu_001B2E80 | 6 | 0x1BB0 | 1181 | 0 | 0xF94 | 22.9 | 29.5 | medium |
| 0x1B4A30-0x1B5390 | Bullet.c | 8 | 0x960 | 300 | 0 | 0x494 | 21.4 | 10.7 | low |
| 0x1B5390-0x1BF8E0 | tu_001B5390 | 44 | 0xA550 | 961 | 2 | 0x1EF0 | 10.2 | 0.8 | low |
| 0x1BF8E0-0x1C3350 | tu_001BF8E0 | 20 | 0x3A70 | 748 | 0 | 0xB34 | 7.3 | 0.0 | medium |
| 0x1C3350-0x1C40D0 | tu_001C3350 | 4 | 0xD80 | 864 | 0 | 0x680 | 5.8 | 0.0 | medium |
| 0x1C40D0-0x1C5DE0 | ModelManager.c | 37 | 0x1D10 | 201 | 0 | 0x594 | 2.1 | 1.7 | medium |
| 0x1C5DE0-0x1C5F00 | tu_001C5DE0 | 9 | 0x120 | 32 | 0 | 0x20 | 0.0 | 0.0 | low |
| 0x1C5F00-0x1C6780 | StateDemo.c | 11 | 0x880 | 197 | 0 | 0x4B4 | 0.0 | 0.0 | low |
| 0x1C6780-0x1D34B0 | effect.c | 163 | 0xCD30 | 322 | 0 | 0x82C | 9.0 | 10.3 | high |
| 0x1D34B0-0x1D5280 | tu_001D34B0 | 8 | 0x1DD0 | 954 | 1 | 0x1850 | 1.3 | 0.2 | low |
| 0x1D5280-0x1D5740 | tu_001D5280 | 2 | 0x4C0 | 608 | 0 | 0x430 | 0.0 | 0.0 | low |
| 0x1D5740-0x1D8470 | tu_001D5740 | 20 | 0x2D30 | 578 | 1 | 0x1500 | 15.9 | 1.0 | low |
| 0x1D8470-0x1DB650 | StateBattle.c | 33 | 0x31E0 | 386 | 0 | 0x554 | 2.3 | 1.4 | low |
| 0x1DB650-0x1DD9B0 | tu_001DB650 | 31 | 0x2360 | 292 | 0 | 0x430 | 2.6 | 1.4 | medium |
| 0x1DD9B0-0x1DDC50 | tu_001DD9B0 | 4 | 0x2A0 | 168 | 0 | 0x140 | 0.0 | 0.0 | low |
| 0x1DDC50-0x1DE8B0 | tu_001DDC50 | 11 | 0xC60 | 288 | 0 | 0x460 | 4.1 | 0.0 | low |
| 0x1DE8B0-0x1DEA00 | tu_001DE8B0 | 4 | 0x150 | 84 | 0 | 0xA0 | 3.7 | 0.0 | low |
| 0x1DEA00-0x1E2F60 | tu_001DEA00 | 80 | 0x4560 | 222 | 0 | 0x3A8 | 3.2 | 4.2 | low |
| 0x1E2F60-0x1EA080 | tu_001E2F60 | 70 | 0x7120 | 413 | 0 | 0x6D8 | 3.7 | 4.3 | medium |
| 0x1EA080-0x1EA370 | tu_001EA080 | 3 | 0x2F0 | 250 | 0 | 0x244 | 0.0 | 0.0 | low |
| 0x1EA370-0x1EE660 | StateConfig.c | 34 | 0x42F0 | 504 | 0 | 0x694 | 0.0 | 0.0 | low |
| 0x1EE660-0x1F0AA0 | StateTreasures.c | 17 | 0x2440 | 545 | 0 | 0x6BC | 0.0 | 0.0 | high |
| 0x1F0AA0-0x1F2180 | MovieTelop.c | 16 | 0x16E0 | 366 | 0 | 0x41C | 6.9 | 0.0 | high |
| 0x1F2180-0x1F5F00 | tu_001F2180 | 49 | 0x3D80 | 321 | 0 | 0x514 | 8.6 | 0.1 | medium |
| 0x1F5F00-0x1F6F20 | tu_001F5F00 | 11 | 0x1020 | 375 | 0 | 0x510 | 0.6 | 0.0 | low |
| 0x1F6F20-0x1FA130 | tu_001F6F20 | 45 | 0x3210 | 284 | 0 | 0x594 | 5.7 | 0.8 | low |
| 0x1FA130-0x1FACE0 | SecretsScene.c | 20 | 0xBB0 | 149 | 0 | 0x258 | 6.1 | 14.7 | medium |
| 0x1FACE0-0x1FEBA0 | StgTexture.c | 51 | 0x3EC0 | 314 | 0 | 0x3C0 | 7.5 | 16.9 | medium |
| 0x1FEBA0-0x204B00 | tu_001FEBA0 | 16 | 0x5F60 | 1526 | 1 | 0x2110 | 10.2 | 1.1 | medium |
| 0x204B00-0x2081B0 | tu_00204B00 | 34 | 0x36B0 | 411 | 0 | 0x7DC | 7.0 | 9.6 | medium |
| 0x2081B0-0x208760 | tu_002081B0 | 11 | 0x5B0 | 132 | 0 | 0x290 | 4.0 | 20.1 | low |
| 0x208760-0x208B40 | tu_00208760 | 6 | 0x3E0 | 165 | 0 | 0x184 | 3.8 | 18.4 | low |
| 0x208B40-0x208D40 | tu_00208B40 | 2 | 0x200 | 256 | 0 | 0x1F0 | 19.0 | 0.0 | low |
| 0x208D40-0x208EC0 | tu_00208D40 | 2 | 0x180 | 192 | 0 | 0x15C | 23.2 | 21.1 | low |
| 0x208EC0-0x209B20 | tu_00208EC0 | 7 | 0xC60 | 452 | 0 | 0x30C | 5.9 | 1.0 | medium |
| 0x209B20-0x20A1F0 | tu_00209B20 | 5 | 0x6D0 | 348 | 0 | 0x230 | 0.0 | 0.0 | low |
| 0x20A1F0-0x20ABD0 | tu_0020A1F0 | 9 | 0x9E0 | 280 | 0 | 0x29C | 0.8 | 6.6 | low |
| 0x20ABD0-0x210220 | tu_0020ABD0 | 57 | 0x5650 | 387 | 0 | 0xAB4 | 10.3 | 6.8 | medium |
| 0x210220-0x2106E0 | tu_00210220 | 10 | 0x4C0 | 121 | 0 | 0x384 | 6.1 | 0.0 | low |
| 0x2106E0-0x210B60 | tu_002106E0 | 6 | 0x480 | 192 | 0 | 0x12C | 12.0 | 0.0 | low |
| 0x210B60-0x211A80 | tu_00210B60 | 11 | 0xF20 | 352 | 0 | 0x670 | 6.0 | 7.0 | medium |
| 0x211A80-0x211C00 | tu_00211A80 | 1 | 0x180 | 384 | 0 | 0x17C | 0.0 | 10.5 | low |
| 0x211C00-0x212E40 | tu_00211C00 | 8 | 0x1240 | 584 | 0 | 0x304 | 22.5 | 1.2 | low |
| 0x212E40-0x2166E0 | tu_00212E40 | 39 | 0x38A0 | 371 | 0 | 0x398 | 12.4 | 2.6 | medium |
| 0x2166E0-0x2167F0 | tu_002166E0 | 1 | 0x110 | 272 | 0 | 0x110 | 0.0 | 0.0 | low |
| 0x2167F0-0x2179F0 | ev_config.c | 47 | 0x1200 | 98 | 0 | 0x208 | 0.0 | 0.0 | low |
| 0x2179F0-0x217CC0 | tu_002179F0 | 5 | 0x2D0 | 144 | 0 | 0xE8 | 26.0 | 2.4 | medium |
| 0x217CC0-0x217F50 | tu_00217CC0 | 2 | 0x290 | 328 | 0 | 0x24C | 21.1 | 7.5 | low |
| 0x217F50-0x218550 | tu_00217F50 | 2 | 0x600 | 768 | 0 | 0x390 | 15.7 | 5.5 | low |
| 0x218550-0x218C10 | tu_00218550 | 1 | 0x6C0 | 1728 | 0 | 0x6B8 | 28.8 | 7.0 | low |
| 0x218C10-0x21DAA0 | MiniMap.c | 21 | 0x4E90 | 957 | 0 | 0xDD4 | 20.9 | 2.4 | low |
| 0x21DAA0-0x21DBB0 | tu_0021DAA0 | 2 | 0x110 | 136 | 0 | 0xC0 | 0.0 | 0.0 | medium |
| 0x21DBB0-0x21DFD0 | tu_0021DBB0 | 2 | 0x420 | 528 | 0 | 0x3EC | 0.0 | 0.0 | low |
| 0x21DFD0-0x21E350 | tu_0021DFD0 | 6 | 0x380 | 149 | 0 | 0x114 | 0.0 | 0.0 | low |
| 0x21E350-0x221AA0 | StgAmbient.c | 23 | 0x3750 | 615 | 0 | 0xA14 | 11.4 | 9.6 | medium |
| 0x221AA0-0x221B50 | tu_00221AA0 | 1 | 0xB0 | 176 | 0 | 0xA8 | 0.0 | 0.0 | low |
| 0x221B50-0x223270 | tu_00221B50 | 12 | 0x1720 | 493 | 0 | 0x74C | 19.2 | 15.5 | low |
| 0x223270-0x223410 | im_main.c | 4 | 0x1A0 | 104 | 0 | 0xC4 | 0.0 | 0.0 | medium |
| 0x223410-0x223470 | tu_00223410 | 2 | 0x60 | 48 | 0 | 0x34 | 0.0 | 0.0 | low |
| 0x223470-0x22AB40 | im_manager.c | 81 | 0x76D0 | 375 | 0 | 0x9C0 | 18.4 | 1.4 | low |
| 0x22AB40-0x22AF30 | tu_0022AB40 | 6 | 0x3F0 | 168 | 0 | 0x244 | 0.0 | 0.0 | medium |
| 0x22AF30-0x22FAA0 | StatePostBattle.c | 19 | 0x4B70 | 1016 | 1 | 0x1AC8 | 4.0 | 0.0 | medium |
| 0x22FAA0-0x234E40 | StatePreBattle.c | 27 | 0x53A0 | 792 | 0 | 0xCEC | 0.6 | 0.6 | high |
| 0x234E40-0x236970 | tu_00234E40 | 18 | 0x1B30 | 386 | 0 | 0x4BC | 5.9 | 0.0 | medium |
| 0x236970-0x23A040 | tu_00236970 | 37 | 0x36D0 | 379 | 0 | 0x598 | 4.6 | 0.8 | medium |
| 0x23A040-0x23AA00 | tu_0023A040_memcard | 28 | 0x9C0 | 89 | 0 | 0x1EC | 0.0 | 0.0 | medium |
| 0x23AA00-0x23BAE0 | DistantView.c | 8 | 0x10E0 | 540 | 0 | 0x6F4 | 9.5 | 7.0 | medium |
| 0x23BAE0-0x23C8C0 | tu_0023BAE0_gs | 10 | 0xDE0 | 355 | 0 | 0x7F0 | 0.5 | 0.0 | low |
| 0x23C8C0-0x240BA0 | tu_0023C8C0 | 23 | 0x42E0 | 744 | 0 | 0xCFC | 1.1 | 1.2 | low |
| 0x240BA0-0x240C90 | tu_00240BA0 | 5 | 0xF0 | 48 | 0 | 0xB0 | 0.0 | 0.0 | medium |
| 0x240C90-0x240CE0 | tu_00240C90 | 5 | 0x50 | 16 | 0 | 0x8 | 0.0 | 0.0 | medium |
| 0x240CE0-0x241190 | tu_00240CE0 | 8 | 0x4B0 | 150 | 0 | 0x17C | 2.8 | 0.0 | medium |
| 0x241190-0x2413E0 | tu_00241190 | 2 | 0x250 | 296 | 0 | 0x168 | 8.3 | 0.0 | medium |
| 0x2413E0-0x243DB0 | tu_002413E0 | 41 | 0x29D0 | 261 | 0 | 0x364 | 6.3 | 4.8 | medium |
| 0x243DB0-0x243FC0 | tu_00243DB0 | 2 | 0x210 | 264 | 0 | 0x16C | 9.2 | 0.0 | medium |
| 0x243FC0-0x245B50 | SeManager.c | 50 | 0x1B90 | 141 | 0 | 0x2D0 | 0.0 | 0.0 | medium |
| 0x245B50-0x245B90 | tu_00245B50 | 2 | 0x40 | 32 | 0 | 0x24 | 0.0 | 0.0 | low |
| 0x245B90-0x248460 | tu_00245B90 | 25 | 0x28D0 | 417 | 0 | 0x438 | 1.0 | 0.0 | low |
| 0x248460-0x2486C0 | tu_00248460 | 5 | 0x260 | 121 | 0 | 0xEC | 0.0 | 0.0 | medium |
| 0x2486C0-0x2488C0 | sc_sysmsg.c | 2 | 0x200 | 256 | 0 | 0x1D4 | 0.0 | 0.0 | low |
| 0x2488C0-0x24A2C0 | tu_002488C0 | 20 | 0x1A00 | 332 | 0 | 0x45C | 0.2 | 1.5 | low |
| 0x24A2C0-0x24A750 | tu_0024A2C0 | 7 | 0x490 | 166 | 0 | 0x110 | 5.3 | 0.0 | low |
| 0x24A750-0x24BF70 | tu_0024A750 | 2 | 0x1820 | 3088 | 1 | 0x1490 | 4.0 | 2.2 | low |
| 0x24BF70-0x24C7F0 | tu_0024BF70 | 2 | 0x880 | 1088 | 0 | 0x5A4 | 0.7 | 0.0 | medium |
| 0x24C7F0-0x24D360 | tu_0024C7F0 | 3 | 0xB70 | 976 | 0 | 0x760 | 0.5 | 0.0 | medium |
| 0x24D360-0x24D480 | tu_0024D360 | 1 | 0x120 | 288 | 0 | 0x120 | 0.0 | 0.0 | low |
| 0x24D480-0x24DAA0 | tu_0024D480 | 6 | 0x620 | 261 | 0 | 0x34C | 15.1 | 14.1 | low |
| 0x24DAA0-0x24DFE0 | tu_0024DAA0 | 3 | 0x540 | 448 | 0 | 0x4E0 | 12.7 | 0.0 | low |
| 0x24DFE0-0x24E5C0 | tu_0024DFE0 | 3 | 0x5E0 | 501 | 0 | 0x378 | 2.9 | 0.0 | low |
| 0x24E5C0-0x24EDC0 | tu_0024E5C0 | 10 | 0x800 | 204 | 0 | 0x200 | 1.6 | 0.0 | low |
| 0x24EDC0-0x250F30 | tu_0024EDC0 | 48 | 0x2170 | 178 | 0 | 0x274 | 8.7 | 5.5 | low |
| 0x250F30-0x250FD0 | tu_00250F30 | 3 | 0xA0 | 53 | 0 | 0x34 | 0.0 | 0.0 | low |
| 0x250FD0-0x254C10 | tu_00250FD0 | 30 | 0x3C40 | 514 | 0 | 0x64C | 11.3 | 3.4 | low |
| 0x254C10-0x257480 | ItemModel.c | 19 | 0x2870 | 544 | 1 | 0x10D4 | 13.0 | 5.5 | medium |
| 0x257480-0x258A10 | tu_00257480 | 11 | 0x1590 | 501 | 0 | 0xB18 | 6.4 | 16.3 | medium |
| 0x258A10-0x258DC0 | tu_00258A10 | 3 | 0x3B0 | 314 | 0 | 0x224 | 4.8 | 10.4 | low |
| 0x258DC0-0x2591D0 | tu_00258DC0 | 4 | 0x410 | 260 | 0 | 0x1B4 | 0.0 | 0.0 | low |
| 0x2591D0-0x2591F0 | tu_002591D0 | 1 | 0x20 | 32 | 0 | 0x1C | 0.0 | 0.0 | low |
| 0x2591F0-0x259330 | tu_002591F0 | 3 | 0x140 | 106 | 0 | 0xB8 | 5.4 | 0.0 | low |
| 0x259330-0x2595C0 | tu_00259330 | 2 | 0x290 | 328 | 0 | 0x14C | 5.0 | 15.0 | low |
| 0x2595C0-0x259920 | tu_002595C0 | 2 | 0x360 | 432 | 0 | 0x1E4 | 1.9 | 0.0 | low |
| 0x259920-0x259940 | tu_00259920 | 1 | 0x20 | 32 | 0 | 0x1C | 0.0 | 0.0 | low |
| 0x259940-0x259B10 | tu_00259940 | 3 | 0x1D0 | 154 | 0 | 0xEC | 8.9 | 0.0 | low |
| 0x259B10-0x259B30 | tu_00259B10 | 1 | 0x20 | 32 | 0 | 0x1C | 0.0 | 0.0 | low |
| 0x259B30-0x25A0C0 | tu_00259B30 | 4 | 0x590 | 356 | 0 | 0x274 | 2.3 | 6.8 | low |
| 0x25A0C0-0x25A0E0 | tu_0025A0C0 | 1 | 0x20 | 32 | 0 | 0x1C | 0.0 | 0.0 | low |
| 0x25A0E0-0x25A2A0 | tu_0025A0E0 | 4 | 0x1C0 | 112 | 0 | 0x9C | 0.0 | 0.0 | low |
| 0x25A2A0-0x25CDA0 | tu_0025A2A0 | 59 | 0x2B00 | 186 | 0 | 0x2C8 | 2.5 | 1.3 | medium |
| 0x25CDA0-0x260250 | tu_0025CDA0 | 23 | 0x34B0 | 586 | 0 | 0xE64 | 18.1 | 7.9 | medium |
| 0x260250-0x268030 | tu_00260250 | 16 | 0x7DE0 | 2014 | 3 | 0x1E64 | 11.1 | 1.4 | medium |
| 0x268030-0x2691D0 | tu_00268030 | 5 | 0x11A0 | 902 | 0 | 0x8C4 | 2.8 | 0.0 | medium |
| 0x2691D0-0x26A1B0 | tu_002691D0 | 2 | 0xFE0 | 2032 | 0 | 0xB10 | 10.5 | 1.2 | low |
| 0x26A1B0-0x277F50 | tu_0026A1B0 | 23 | 0xDDA0 | 2466 | 4 | 0x2ED4 | 25.3 | 3.1 | low |
| 0x277F50-0x278980 | tu_00277F50 | 13 | 0xA30 | 200 | 0 | 0x244 | 4.1 | 0.0 | low |
| 0x278980-0x278E50 | tu_00278980 | 3 | 0x4D0 | 410 | 0 | 0x294 | 6.0 | 8.3 | low |
| 0x278E50-0x27B5C0 | tu_00278E50 | 14 | 0x2770 | 721 | 1 | 0x1468 | 0.0 | 0.0 | medium |
| 0x27B5C0-0x27C0C0 | tu_0027B5C0 | 20 | 0xB00 | 140 | 0 | 0x1B0 | 1.9 | 7.0 | medium |
| 0x27C0C0-0x27C110 | tu_0027C0C0 | 1 | 0x50 | 80 | 0 | 0x4C | 0.0 | 0.0 | low |
| 0x27C110-0x2889A0 | tu_0027C110 | 97 | 0xC890 | 529 | 2 | 0x16F8 | 5.0 | 0.4 | low |
| 0x2889A0-0x288B80 | tu_002889A0 | 3 | 0x1E0 | 160 | 0 | 0xC8 | 0.0 | 0.0 | medium |
| 0x288B80-0x288D20 | tu_00288B80 | 2 | 0x1A0 | 208 | 0 | 0x110 | 8.8 | 0.0 | low |
| 0x288D20-0x2890D0 | tu_00288D20 | 3 | 0x3B0 | 314 | 0 | 0x18C | 3.9 | 0.0 | low |
| 0x2890D0-0x289490 | tu_002890D0 | 4 | 0x3C0 | 240 | 0 | 0x198 | 0.0 | 0.0 | low |
| 0x289490-0x289F90 | tu_00289490 | 13 | 0xB00 | 216 | 0 | 0x194 | 0.0 | 0.0 | low |
| 0x289F90-0x28AFD0 | tu_00289F90 | 16 | 0x1040 | 260 | 0 | 0x1F4 | 0.0 | 0.0 | low |
| 0x28AFD0-0x28CC60 | tu_0028AFD0 | 2 | 0x1C90 | 3656 | 1 | 0x1238 | 0.0 | 0.0 | low |
| 0x28CC60-0x28CD50 | tu_0028CC60 | 2 | 0xF0 | 120 | 0 | 0xAC | 0.0 | 0.0 | medium |
| 0x28CD50-0x29D080 | PartsSugo6.c | 87 | 0x10330 | 762 | 0 | 0xBD0 | 4.6 | 1.2 | medium |
| 0x29D080-0x29DAD0 | tu_0029D080 | 13 | 0xA50 | 203 | 0 | 0x158 | 3.9 | 0.0 | low |
| 0x29DAD0-0x2A93A0 | SceneTitle.c | 71 | 0xB8D0 | 666 | 1 | 0x1E30 | 16.1 | 0.9 | low |
| 0x2A93A0-0x2AF810 | SceneCharaSel.c | 25 | 0x6470 | 1028 | 1 | 0x1440 | 9.2 | 0.3 | high |
| 0x2AF810-0x2B03C0 | tu_002AF810 | 7 | 0xBB0 | 427 | 0 | 0xA68 | 13.5 | 17.9 | medium |
| 0x2B03C0-0x2B6E30 | SceneStageSel.c | 38 | 0x6A70 | 717 | 2 | 0x14D0 | 12.4 | 1.1 | medium |
| 0x2B6E30-0x2B7310 | tu_002B6E30 | 6 | 0x4E0 | 208 | 0 | 0x158 | 9.1 | 0.0 | medium |
| 0x2B7310-0x2B75C0 | tu_002B7310 | 1 | 0x2B0 | 688 | 0 | 0x2B0 | 10.5 | 8.7 | low |
| 0x2B75C0-0x2B79A0 | tu_002B75C0 | 4 | 0x3E0 | 248 | 0 | 0x238 | 9.5 | 0.0 | low |
| 0x2B79A0-0x2B7E10 | tu_002B79A0 | 3 | 0x470 | 378 | 0 | 0x2E0 | 1.1 | 6.8 | medium |
| 0x2B7E10-0x2B8110 | tu_002B7E10 | 1 | 0x300 | 768 | 0 | 0x2F4 | 14.3 | 7.9 | low |
| 0x2B8110-0x2B85C0 | tu_002B8110 | 4 | 0x4B0 | 300 | 0 | 0x1BC | 11.6 | 11.6 | low |
| 0x2B85C0-0x2B8870 | tu_002B85C0 | 5 | 0x2B0 | 137 | 0 | 0xF0 | 0.0 | 0.0 | medium |
| 0x2B8870-0x2B8AF0 | tu_002B8870 | 1 | 0x280 | 640 | 0 | 0x274 | 11.5 | 9.6 | low |
| 0x2B8AF0-0x2B8F50 | tu_002B8AF0 | 6 | 0x460 | 186 | 0 | 0x120 | 7.7 | 0.0 | low |
| 0x2B8F50-0x2B9230 | tu_002B8F50 | 1 | 0x2E0 | 736 | 0 | 0x2D4 | 13.8 | 16.6 | low |
| 0x2B9230-0x2B9520 | tu_002B9230 | 3 | 0x2F0 | 250 | 0 | 0x148 | 0.0 | 0.0 | low |
| 0x2B9520-0x2B9890 | tu_002B9520 | 1 | 0x370 | 880 | 0 | 0x368 | 15.1 | 13.8 | low |
| 0x2B9890-0x2BBF00 | ObjAction.c | 46 | 0x2670 | 213 | 0 | 0x2D8 | 1.5 | 2.7 | low |
| 0x2BBF00-0x2C2160 | tu_002BBF00 | 24 | 0x6260 | 1049 | 1 | 0x10A8 | 6.7 | 0.6 | medium |
| 0x2C2160-0x2CDB80 | tu_002C2160 | 59 | 0xBA20 | 807 | 0 | 0xD84 | 2.8 | 0.0 | medium |
| 0x2CDB80-0x2DB8E0 | ScenePreBattle.c | 51 | 0xDD60 | 1111 | 3 | 0x1284 | 12.8 | 1.3 | medium |
| 0x2DB8E0-0x2DBD20 | tu_002DB8E0 | 6 | 0x440 | 181 | 0 | 0x180 | 38.0 | 22.1 | medium |
| 0x2DBD20-0x2DC210 | tu_002DBD20 | 4 | 0x4F0 | 316 | 0 | 0x2AC | 38.3 | 25.2 | low |
| 0x2DC210-0x2DC670 | tu_002DC210 | 2 | 0x460 | 560 | 0 | 0x2E8 | 16.6 | 13.0 | low |
| 0x2DC670-0x2DD390 | tu_002DC670 | 8 | 0xD20 | 420 | 0 | 0x578 | 10.5 | 7.8 | low |
| 0x2DD390-0x2E6190 | StateShop.c | 43 | 0x8E00 | 845 | 0 | 0xD38 | 0.1 | 0.0 | low |
| 0x2E6190-0x2E9440 | ModelSugo6.c | 57 | 0x32B0 | 227 | 0 | 0x50C | 13.4 | 9.4 | high |
| 0x2E9440-0x2EBD50 | tu_002E9440 | 41 | 0x2910 | 256 | 0 | 0x3BC | 4.6 | 4.3 | medium |
| 0x2EBD50-0x2EC250 | FlagModel.c | 8 | 0x500 | 160 | 0 | 0x100 | 0.0 | 0.0 | medium |
| 0x2EC250-0x2ECBE0 | tu_002EC250 | 16 | 0x990 | 153 | 0 | 0x398 | 7.4 | 6.4 | low |
| 0x2ECBE0-0x2ED2E0 | tu_002ECBE0 | 6 | 0x700 | 298 | 0 | 0x1FC | 11.4 | 7.7 | low |
| 0x2ED2E0-0x2F3750 | tu_002ED2E0 | 30 | 0x6470 | 857 | 0 | 0xF64 | 3.2 | 0.0 | medium |
| 0x2F3750-0x2F3AD0 | HorseModel.c | 5 | 0x380 | 179 | 0 | 0x14C | 0.0 | 0.0 | medium |
| 0x2F3AD0-0x2F3C20 | tu_002F3AD0 | 4 | 0x150 | 84 | 0 | 0x6C | 0.0 | 0.0 | low |
| 0x2F3C20-0x2F5C40 | tu_002F3C20 | 21 | 0x2020 | 391 | 0 | 0x5B0 | 10.5 | 5.3 | low |
| 0x2F5C40-0x2F75C0 | tu_002F5C40 | 21 | 0x1980 | 310 | 0 | 0x374 | 9.1 | 4.1 | medium |
| 0x2F75C0-0x2F9D10 | tu_002F75C0 | 21 | 0x2750 | 479 | 0 | 0x48C | 14.0 | 15.6 | medium |
| 0x2F9D10-0x300360 | tu_002F9D10 | 31 | 0x6650 | 844 | 0 | 0xEB0 | 2.4 | 0.0 | medium |
| 0x300360-0x300B80 | tu_00300360 | 8 | 0x820 | 260 | 0 | 0x1C0 | 40.3 | 19.4 | low |
| 0x300B80-0x301FC0 | tu_00300B80 | 20 | 0x1440 | 259 | 0 | 0x460 | 20.5 | 38.9 | low |
| 0x301FC0-0x302200 | tu_00301FC0 | 1 | 0x240 | 576 | 0 | 0x240 | 25.7 | 31.9 | low |
| 0x302200-0x304700 | tu_00302200 | 39 | 0x2500 | 242 | 0 | 0x514 | 13.9 | 5.1 | low |
| 0x304700-0x304880 | tu_00304700 | 6 | 0x180 | 64 | 0 | 0x60 | 0.0 | 0.0 | low |
| 0x304880-0x305AE0 | tu_00304880 | 20 | 0x1260 | 235 | 0 | 0x35C | 12.3 | 7.3 | low |
| 0x305AE0-0x3077F0 | tu_00305AE0 | 17 | 0x1D10 | 437 | 0 | 0x46C | 15.5 | 16.3 | medium |
| 0x3077F0-0x307DB0 | tu_003077F0 | 9 | 0x5C0 | 163 | 0 | 0x188 | 0.0 | 0.0 | medium |
| 0x307DB0-0x307DD0 | tu_00307DB0 | 1 | 0x20 | 32 | 0 | 0x20 | 0.0 | 0.0 | low |
| 0x307DD0-0x308700 | tu_00307DD0 | 21 | 0x930 | 112 | 0 | 0x188 | 11.2 | 6.9 | low |
| 0x308700-0x308760 | tu_00308700 | 1 | 0x60 | 96 | 0 | 0x58 | 0.0 | 0.0 | low |
| 0x308760-0x308810 | tu_00308760 | 2 | 0xB0 | 88 | 0 | 0x78 | 0.0 | 0.0 | low |
| 0x308810-0x308A80 | tu_00308810 | 3 | 0x270 | 208 | 0 | 0x16C | 0.0 | 0.0 | low |
| 0x308A80-0x308FE0 | tu_00308A80 | 5 | 0x560 | 275 | 0 | 0x260 | 10.3 | 13.0 | low |
| 0x308FE0-0x309000 | tu_00308FE0 | 1 | 0x20 | 32 | 0 | 0x20 | 0.0 | 0.0 | low |
| 0x309000-0x309350 | tu_00309000 | 5 | 0x350 | 169 | 0 | 0x238 | 10.8 | 0.0 | low |
| 0x309350-0x309830 | tu_00309350 | 4 | 0x4E0 | 312 | 0 | 0x298 | 22.1 | 5.2 | medium |
| 0x309830-0x309960 | tu_00309830 | 2 | 0x130 | 152 | 0 | 0xB4 | 12.5 | 0.0 | low |
| 0x309960-0x309B30 | tu_00309960 | 4 | 0x1D0 | 116 | 0 | 0x13C | 3.7 | 0.0 | low |
| 0x309B30-0x309BF0 | tu_00309B30 | 1 | 0xC0 | 192 | 0 | 0xB8 | 0.0 | 0.0 | low |
| 0x309BF0-0x30A330 | tu_00309BF0 | 7 | 0x740 | 265 | 0 | 0x198 | 0.0 | 0.0 | low |
| 0x30A330-0x30A890 | tu_0030A330 | 10 | 0x560 | 137 | 0 | 0x1F0 | 0.0 | 0.0 | medium |
| 0x30A890-0x30A950 | tu_0030A890 | 2 | 0xC0 | 96 | 0 | 0x7C | 0.0 | 0.0 | low |
| 0x30A950-0x30AAC0 | tu_0030A950 | 3 | 0x170 | 122 | 0 | 0x114 | 0.0 | 0.0 | low |
| 0x30AAC0-0x30AAD0 | tu_0030AAC0 | 1 | 0x10 | 16 | 0 | 0xC | 0.0 | 0.0 | low |
| 0x30AAD0-0x30B0B0 | tu_0030AAD0 | 8 | 0x5E0 | 188 | 0 | 0x320 | 12.6 | 4.4 | low |
| 0x30B0B0-0x30BFF0 | tu_0030B0B0 | 14 | 0xF40 | 278 | 0 | 0x3F0 | 3.2 | 0.0 | low |
| 0x30BFF0-0x30C0C0 | tu_0030BFF0 | 3 | 0xD0 | 69 | 0 | 0x50 | 0.0 | 0.0 | low |
| 0x30C0C0-0x30CAD0 | tu_0030C0C0 | 9 | 0xA10 | 286 | 0 | 0x404 | 2.1 | 0.0 | low |
| 0x30CAD0-0x30CDE0 | tu_0030CAD0 | 2 | 0x310 | 392 | 0 | 0x230 | 0.0 | 0.0 | low |
| 0x30CDE0-0x30D340 | tu_0030CDE0 | 2 | 0x560 | 688 | 0 | 0x384 | 0.0 | 0.0 | medium |
| 0x30D340-0x30EAA0 | tu_0030D340 | 6 | 0x1760 | 997 | 0 | 0x87C | 0.0 | 0.0 | medium |
| 0x30EAA0-0x30F010 | tu_0030EAA0 | 2 | 0x570 | 696 | 0 | 0x384 | 0.0 | 0.0 | medium |
| 0x30F010-0x30F810 | tu_0030F010 | 2 | 0x800 | 1024 | 0 | 0x6EC | 0.0 | 0.0 | medium |
| 0x30F810-0x30FB80 | tu_0030F810 | 1 | 0x370 | 880 | 0 | 0x368 | 0.0 | 0.0 | low |
| 0x30FB80-0x310000 | tu_0030FB80 | 2 | 0x480 | 576 | 0 | 0x37C | 0.0 | 0.0 | low |
| 0x310000-0x310490 | tu_00310000 | 2 | 0x490 | 584 | 0 | 0x384 | 0.0 | 0.0 | medium |
| 0x310490-0x312030 | tu_00310490 | 15 | 0x1BA0 | 471 | 0 | 0x450 | 14.6 | 0.0 | low |
| 0x312030-0x3126C0 | tu_00312030 | 2 | 0x690 | 840 | 0 | 0x63C | 0.0 | 0.0 | low |
| 0x3126C0-0x312BE0 | tu_003126C0 | 2 | 0x520 | 656 | 0 | 0x4BC | 0.0 | 0.0 | medium |
| 0x312BE0-0x313FD0 | tu_00312BE0 | 8 | 0x13F0 | 638 | 0 | 0x46C | 1.8 | 1.9 | low |
| 0x313FD0-0x314CC0 | tu_00313FD0 | 10 | 0xCF0 | 331 | 0 | 0x24C | 1.9 | 0.0 | low |
| 0x314CC0-0x315070 | tu_00314CC0 | 2 | 0x3B0 | 472 | 0 | 0x240 | 9.9 | 0.0 | medium |
| 0x315070-0x315390 | tu_00315070 | 6 | 0x320 | 133 | 0 | 0xB4 | 5.2 | 0.0 | low |
| 0x315390-0x31D9C0 | tu_00315390 | 33 | 0x8630 | 1040 | 1 | 0x1DA0 | 3.4 | 0.0 | low |
| 0x31D9C0-0x31DD00 | tu_0031D9C0 | 2 | 0x340 | 416 | 0 | 0x28C | 0.0 | 0.0 | medium |
| 0x31DD00-0x31DDD0 | BriefingCmnParts.c | 3 | 0xD0 | 69 | 0 | 0x54 | 0.0 | 0.0 | medium |
| 0x31DDD0-0x31DFC0 | tu_0031DDD0 | 5 | 0x1F0 | 99 | 0 | 0x98 | 5.1 | 0.0 | low |
| 0x31DFC0-0x31E250 | tu_0031DFC0 | 2 | 0x290 | 328 | 0 | 0x14C | 0.0 | 0.0 | low |
| 0x31E250-0x31E7F0 | tu_0031E250 | 2 | 0x5A0 | 720 | 0 | 0x3A8 | 0.0 | 0.0 | medium |
| 0x31E7F0-0x31EF00 | tu_0031E7F0 | 5 | 0x710 | 361 | 0 | 0x3A0 | 0.0 | 0.0 | low |
| 0x31EF00-0x31FBB0 | tu_0031EF00 | 9 | 0xCB0 | 360 | 0 | 0x2B0 | 8.8 | 8.1 | low |
| 0x31FBB0-0x31FC30 | tu_0031FBB0 | 4 | 0x80 | 32 | 0 | 0x2C | 0.0 | 0.0 | low |
| 0x31FC30-0x323850 | saveload.c | 38 | 0x3C20 | 405 | 0 | 0x6FC | 0.1 | 0.0 | low |
| 0x323850-0x323930 | tu_00323850 | 2 | 0xE0 | 112 | 0 | 0x70 | 0.0 | 0.0 | low |
| 0x323930-0x327170 | SceneMugenSel.c | 31 | 0x3840 | 464 | 0 | 0xBC8 | 0.6 | 0.0 | low |
| 0x327170-0x329680 | tu_00327170 | 17 | 0x2510 | 558 | 0 | 0x680 | 0.6 | 0.0 | medium |
| 0x329680-0x332310 | tu_00329680 | 33 | 0x8C90 | 1090 | 1 | 0x12C0 | 2.7 | 1.6 | medium |
| 0x332310-0x332390 | tu_00332310 | 1 | 0x80 | 128 | 0 | 0x80 | 31.2 | 0.0 | low |
| 0x332390-0x332500 | tu_00332390 | 3 | 0x170 | 122 | 0 | 0x104 | 25.6 | 4.7 | low |
| 0x332500-0x332CF0 | tu_00332500 | 2 | 0x7F0 | 1016 | 0 | 0x6EC | 35.5 | 22.9 | low |
| 0x332CF0-0x332E20 | tu_00332CF0 | 3 | 0x130 | 101 | 0 | 0xAC | 0.0 | 0.0 | low |
| 0x332E20-0x337D30 | tu_00332E20 | 56 | 0x4F10 | 361 | 0 | 0x880 | 14.8 | 26.3 | medium |
| 0x337D30-0x339C10 | tu_00337D30 | 4 | 0x1EE0 | 1976 | 0 | 0xA38 | 0.5 | 0.0 | medium |
| 0x339C10-0x33A180 | tu_00339C10 | 2 | 0x570 | 696 | 0 | 0x490 | 10.7 | 4.3 | medium |
| 0x33A180-0x33A640 | tu_0033A180 | 4 | 0x4C0 | 304 | 0 | 0x26C | 5.7 | 10.1 | medium |
| 0x33A640-0x33AAC0 | tu_0033A640 | 1 | 0x480 | 1152 | 0 | 0x47C | 10.8 | 0.0 | low |
| 0x33AAC0-0x33B5C0 | tu_0033AAC0 | 6 | 0xB00 | 469 | 0 | 0x33C | 6.9 | 4.3 | low |
| 0x33B5C0-0x33BAB0 | tu_0033B5C0 | 2 | 0x4F0 | 632 | 0 | 0x3E0 | 5.4 | 13.7 | low |
| 0x33BAB0-0x33BE60 | tu_0033BAB0 | 5 | 0x3B0 | 188 | 0 | 0x114 | 3.5 | 10.4 | low |
| 0x33BE60-0x33F050 | tu_0033BE60 | 23 | 0x31F0 | 555 | 0 | 0x70C | 6.4 | 0.0 | medium |
| 0x33F050-0x33F1B0 | tu_0033F050 | 1 | 0x160 | 352 | 0 | 0x154 | 54.1 | 0.0 | low |
| 0x33F1B0-0x341060 | tu_0033F1B0 | 13 | 0x1EB0 | 604 | 0 | 0x4CC | 47.1 | 5.6 | low |
| 0x341060-0x3412E0 | tu_00341060 | 1 | 0x280 | 640 | 0 | 0x27C | 46.5 | 0.0 | low |
| 0x3412E0-0x341980 | tu_003412E0 | 3 | 0x6A0 | 565 | 0 | 0x458 | 24.7 | 15.2 | low |
| 0x341980-0x341D40 | tu_00341980 | 2 | 0x3C0 | 480 | 0 | 0x26C | 18.5 | 5.9 | low |
| 0x341D40-0x342260 | tu_00341D40 | 3 | 0x520 | 437 | 0 | 0x1F8 | 17.6 | 14.9 | low |
| 0x342260-0x343710 | tu_00342260 | 15 | 0x14B0 | 353 | 0 | 0x694 | 3.5 | 12.5 | medium |
| 0x343710-0x343F40 | RelayCamera.c | 13 | 0x830 | 161 | 0 | 0x1B8 | 11.8 | 9.5 | medium |
| 0x343F40-0x346AD0 | tu_00343F40 | 24 | 0x2B90 | 464 | 0 | 0x548 | 20.2 | 0.0 | medium |
| 0x346AD0-0x348540 | tu_00346AD0 | 13 | 0x1A70 | 520 | 0 | 0x564 | 12.7 | 8.8 | medium |
| 0x348540-0x3498E0 | tu_00348540 | 11 | 0x13A0 | 456 | 0 | 0x534 | 16.8 | 9.9 | medium |
| 0x3498E0-0x34A6A0 | tu_003498E0 | 3 | 0xDC0 | 1173 | 0 | 0x660 | 16.7 | 36.8 | low |
| 0x34A6A0-0x34B300 | tu_0034A6A0 | 6 | 0xC60 | 528 | 0 | 0x548 | 6.3 | 1.3 | low |
| 0x34B300-0x34CB00 | tu_0034B300 | 8 | 0x1800 | 768 | 0 | 0x91C | 31.1 | 16.5 | medium |
| 0x34CB00-0x34D1E0 | tu_0034CB00 | 2 | 0x6E0 | 880 | 0 | 0x5D0 | 15.0 | 5.2 | low |
| 0x34D1E0-0x3524F0 | tu_0034D1E0 | 25 | 0x5310 | 850 | 0 | 0xD10 | 1.3 | 0.0 | low |
| 0x3524F0-0x352660 | tu_003524F0 | 5 | 0x170 | 73 | 0 | 0x8C | 0.0 | 0.0 | medium |
| 0x352660-0x352680 | tu_00352660 | 1 | 0x20 | 32 | 0 | 0x14 | 0.0 | 0.0 | low |
| 0x352680-0x352ED0 | tu_00352680 | 6 | 0x850 | 354 | 0 | 0x410 | 14.3 | 6.5 | low |
| 0x352ED0-0x353EC0 | tu_00352ED0 | 11 | 0xFF0 | 370 | 0 | 0x330 | 8.6 | 4.7 | medium |
| 0x353EC0-0x354200 | tu_00353EC0 | 1 | 0x340 | 832 | 0 | 0x33C | 13.5 | 7.2 | low |
| 0x354200-0x355230 | SceneLoading.c | 13 | 0x1030 | 318 | 0 | 0x838 | 21.3 | 3.1 | low |
| 0x355230-0x356100 | SceneChapterTitle.c | 15 | 0xED0 | 252 | 0 | 0x464 | 15.7 | 0.0 | high |

### First-target candidates (computed: small, integer-only, few outside calls)

| unit | range | funcs | bytes | outside calls | boundary conf (start/end) |
|---|---|---:|---:|---:|---|
| StateDemo.c | 0x1C5F00-0x1C6780 | 11 | 0x880 | 15 | low/high |
| BriefingCmnParts.c | 0x31DD00-0x31DDD0 | 3 | 0xD0 | 3 | medium/low |
| sc_sysmsg.c | 0x2486C0-0x2488C0 | 2 | 0x200 | 2 | low/low |
| ev_config.c | 0x2167F0-0x2179F0 | 47 | 0x1200 | 13 | low/medium |
| FlagModel.c | 0x2EBD50-0x2EC250 | 8 | 0x500 | 13 | medium/low |
| tu_00191540 | 0x191540-0x191570 | 2 | 0x30 | 0 | low/low |
| tu_00240C90 | 0x240C90-0x240CE0 | 5 | 0x50 | 0 | medium/medium |
| tu_0030BFF0 | 0x30BFF0-0x30C0C0 | 3 | 0xD0 | 0 | low/low |
| tu_00323850 | 0x323850-0x323930 | 2 | 0xE0 | 0 | low/low |
| tu_00240BA0 | 0x240BA0-0x240C90 | 5 | 0xF0 | 0 | medium/medium |
| StateInitialize.c | 0x161110-0x161620 | 8 | 0x510 | 14 | medium/medium |
| tu_001C5DE0 | 0x1C5DE0-0x1C5F00 | 9 | 0x120 | 0 | low/low |
<!-- END GENERATED -->
