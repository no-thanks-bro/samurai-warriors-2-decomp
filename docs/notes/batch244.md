# Batch 244 (harness only): the allocator and the pads - tu_00102A50 and tu_00103060

## Summary

Queue item 244: the two asm rows after file.c, written from scratch as two staging files.

- `staging/tu_00102A50.c` - the memory allocator (two heaps over one arena from the end of
  .bss + 0x1000 to 0x1FFF000): **11 of 13 match**, 2 parked.
- `staging/tu_00103060.c` - the pads / multitap (libpad + libmtap, five pads, buttons,
  repeat, dead zones, vibration, soft reset): **19 of 20 match**, 1 parked.
- 30 of 33 functions in C; both files `--data` clean, no `LABELS:` lines, no .rodata used.
- Parked: func_00102BA0 (94.3%, one label-padding nop), func_00102FF0 (86.7%, one register
  move), func_001038F0 (0x4E0, 87.8%, two saved registers swapped).
- main (0x1029F0) does not belong to the allocator (below); the border at 0x103060 stands;
  the pad row's `.bss` row in the file map is too long (0x43FC10-0x46FC20 is the next
  units').

## Per-function table

### staging/tu_00102A50.c (the allocator)

| function | size | result | note |
|---|---|---|---|
| func_00102A50 | 0x60 | MATCH | static; the heap in use; a bad mode resets it to 1 and retries |
| func_00102AB0 | 0x80 | MATCH | static; makes the arena (perm sweep for the store order) |
| func_00102B30 | 0x20 | MATCH | static; mark one heap |
| func_00102B50 | 0x50 | MATCH | mark both heaps + the arena's words |
| func_00102BA0 | 0x160 | PARKED 94.3% | take a free block (split / exact) |
| func_00102D00 | 0x80 | MATCH | alloc |
| func_00102D80 | 0xC0 | MATCH | aligned alloc |
| func_00102E40 | 0x50 | MATCH | static; merge a free block with its neighbour |
| func_00102E90 | 0x100 | MATCH | free |
| func_00102F90 | 0x40 | MATCH | static; the top of memory (malloc / free probe, 0x1FFF000) |
| func_00102FD0 | 0x20 | MATCH | set the heap in use, returns the old one |
| func_00102FF0 | 0x40 | PARKED 86.7% | make the arena (end of .bss + 0x1000 .. top) |
| func_00103030 | 0x30 | MATCH | make the arena once (D_0039C400) |

### staging/tu_00103060.c (the pads)

| function | size | result | note |
|---|---|---|---|
| func_00103060 | 0x120 | MATCH | static; send the actuator words, count the vibration time down |
| func_00103180 | 0xE0 | MATCH | static; trig / repeat words (16 / 4 frames) - variants |
| func_00103260 | 0x40 | MATCH | static; pressure dead zone (< 0x20 = 0) |
| func_001032A0 | 0x190 | MATCH | static; stick dead zones (vu0InnerProduct), left stick as d-pad |
| func_00103430 | 0x50 | MATCH | static; the button word from the read |
| func_00103480 | 0x90 | MATCH | static; clear the button state |
| func_00103510 | 0x120 | MATCH | static; reset a pad's record |
| func_00103630 | 0x90 | MATCH | vibration request (tu_0016BB80) - switch form |
| func_001036C0 | 0xC0 | MATCH | vibration on / off (StateConfig, tu_0028AFD0, tu_00337D30) |
| func_00103780 | 0x90 | MATCH | static; stick-as-d-pad on / off |
| func_00103810 | 0x10 | MATCH | soft reset enable, returns the old value |
| func_00103820 | 0xD0 | MATCH | static; soft reset: Start + Select held 10 frames |
| func_001038F0 | 0x4E0 | PARKED 87.8% | the frame update (state machine, read, words) |
| func_00103DD0 | 0x110 | MATCH | static; open a pad |
| func_00103EE0 | 0x100 | MATCH | static; close a pad |
| func_00103FE0 | 0x70 | MATCH | close all pads (tu_00100240) |
| func_00104050 | 0x90 | MATCH | open the allowed pads (tu_00100240) |
| func_001040E0 | 0x30 | MATCH | multitap connected (saveload.c) |
| func_00104110 | 0xE0 | MATCH | libmtap / libpad start (tu_00106300_cdvd_dma) |
| func_001041F0 | 0xA0 | MATCH | close all, libpad / libmtap end (tu_00106300_cdvd_dma) |

The pad row matched 13/20 at the first compile; the misses were bitfield addressing (6),
the repeat loop's init order (1) and the frame update.

## New idioms (for guide §6 at the promotion)

- **A unit's .bss words as one struct, not one incomplete array per word**
  (func_00102BA0 / func_00102E90): MWCC reloads a struct member after a store through a
  pointer, but kept the mode word of an `extern int D[]` in a register across such
  stores. The allocator's 0x3C bytes are one `T102Arena D_0043F4A0` and every word is
  `D_0043F4A0.member`; all 11 matches hold with it.
- `T102Heap *const hb = &D_0043F4A0.h[1];` keeps heap 1's address in a register
  (`addiu` once, stores at 0/4/8); without the const pointer each store got its own
  `%lo(sym+0x18)` (func_00102AB0).
- A two-definition local decides a register pair: `n = size & 0xF; n = size - 0x20 - n;`
  (func_00102AB0, after a perm sweep of the store blocks fixed the `lui` order).
- Constant reassociation: `size += align - 1;` as its own statement keeps the `+0x2F`
  separate (func_00102D80); in func_00102F90 `u32 n = 0x2000000 - ((u32)D_615000 + 0x1000);`
  (integer arithmetic on the symbol, a local) keeps `+0x1000` out of the `%lo`.
- **Flag bits through a pointer to the flag byte**: the pad's byte at 0x64 is its own
  bitfield struct (`T103Flags fl;`) and `T103Flags *f = &p->fl;` reproduces the
  original's `addiu sX, p, 0x64` with `sb 0(sX)` (func_001036C0, func_00103DD0,
  func_00103EE0); `p->fl.x` each time folds 0x64 into every load / store.
- Declaring `int slot, port;` before the pointers gave the original's saved-register order
  in func_00103DD0 / func_00103EE0 (pointer s0/s1, slot s2).
- A downward enum counter: `typedef enum { T103_NONE = -1, T103_K0 } T103Idx;` - the -1
  member makes the enum signed so `for (k = 4; k >= 0; k--)` keeps the guard
  (`li s0, 4; bltz s0`) and the test; an int counter dropped both (21.4%).
- `if (i == 1) ... else if (i == 0) ...` compiled with the cases swapped; a `switch (i)`
  with case 0 before case 1 matched (func_00103630).
- An inline that answers 0 first (`if (!open) return 0; ... if (m == ...) return 1;
  return 0;`) gives the original's `bnez; nop; b end; li v1, 0` (the analog test in
  func_001038F0); `if (open) { ... } return 0;` gives a `beqz` and one more branch.
- `p->trig = p->btn & (p->old ^ 0xFFFF);` is the original's `xori 0xFFFF` (`~p->old`
  gives `not`).

## Hand-written / SDK lines

- The libpad / libmtap entry points (gcc library code, class gcc in functions.csv) are
  declared in the pad file with the SDK's names in comments: scePadInit 0x16F7D0,
  scePadEnd 0x16FA60, scePadPortOpen 0x16FC28, scePadPortClose 0x16FE10, scePadRead
  0x170078 (returns 0x20), scePadGetState 0x1700F0, scePadGetReqState 0x170258,
  scePadSetMainMode 0x170650 (port, slot, 1, 3), scePadSetActDirect 0x170708,
  scePadSetActAlign 0x1707D0, scePadInfoPressMode 0x170A08, scePadEnterPressMode
  0x170A88, 0x170D40 (one int, 0), sceMtapInit 0x170F88, sceMtapEnd 0x171088,
  sceMtapPortOpen 0x1710A8, sceMtapPortClose 0x171118, sceMtapGetConnection 0x171268.
  Only scePadInit / scePadPortOpen / sceMtapInit have names in config/symbol_addrs.txt.
- func_0011E320 / func_0011E378 (libc_0011BAF0) are used as malloc / free by
  func_00102F90.
- D_615000 is the end of .bss (build/undefined_syms_auto.txt; crt0 uses it too).

## Promotion list: staging/tu_00102A50.c

- `config/units.csv` row after file.c's (and after tu_001029F0 if main becomes C):
  `tu_00102A50,c,0x102A50-0x103060,,,`
- Data: none from C (`tools/rodata_range.py --staging`: no .rodata). `.sbss` D_0039C400
  and `.bss` 0x43F4A0-0x43F4DC (the row ends 0x43F500: alignment of the pad unit's DMA
  buffers) stay extern.
- Linkage: **static** func_00102A50, func_00102AB0, func_00102B30, func_00102E40,
  func_00102F90 (only own-unit callers; func_00102AB0 / func_00102F90 have only the asm
  func_00102FF0 as caller now - guide: a static whose only caller is same-unit asm is
  kept and links). func_00102A50 global gives 11/11 too. Global: func_00102B50,
  func_00103030 (tu_00106300_cdvd_dma), func_00102D00, func_00102D80, func_00102E90,
  func_00102FD0 (many units).
- Prototypes: the file includes include/linkdata.h and uses its four lines as they are
  (`void *func_00102D00(u32 size); void *func_00102D80(u32 align, u32 size);
  void func_00102E90(void *p); int func_00102FD0(int mode);`); its comment "still asm"
  changes at the promotion. New for a header if another unit becomes C:
  `void func_00102B50(void); void func_00103030(void);`.
- Disagreements: none among C declarations. func_00102FD0 takes `int mode` but tests it
  unsigned (`(u32)mode < 2` in the body; the int parameter is what matches).

## Promotion list: staging/tu_00103060.c

- `config/units.csv` row after tu_00102A50's: `tu_00103060,c,0x103060-0x104290,,,`
  (the file map calls the row tu_00103060_pad_multitap; the queue drops the suffix -
  rename the map's rows if promote.py needs the names equal).
- Data: none from C (no .rodata; 0.0f / 1.0f are `mtc1 zero` / `lui 0x3F80`). `.sbss`
  0x39C404-0x39C418 and `.bss` 0x43F500-0x43FC08 extern.
- Linkage: **static** (11): func_00103060, func_00103180, func_00103260, func_001032A0,
  func_00103430, func_00103480, func_00103510, func_00103780, func_00103820,
  func_00103DD0, func_00103EE0 - all have only own-unit callers (func_00103060,
  func_00103430 and func_00103820 only the parked func_001038F0). 19/19 match with them
  static; func_00103EE0 global gives 19/19 too.
  Global: func_00103630, func_001036C0, func_00103810, func_00103FE0, func_00104050,
  func_001040E0, func_00104110, func_001041F0 (+ func_001038F0, asm).
- **Do not include types.h in this file**: types.h declares `extern Pad68 D_0043FA00[];`
  (the 0x68 record as seen by its readers, with `f64` / `f65` bytes and the padn_* inlines)
  while the pad unit needs the full record `T103Pad` with the flag bitfields. At the
  promotion either keep the file free of types.h (it needs nothing else from it), or move
  T103Pad / T103Flags into a header and make Pad68 a name for it (the offsets agree:
  0x4C trig, 0x4E rep, 0x64 flags, 0x65 ok bit).
- Uses include/vu0.h (vu0InnerProduct) for the stick dead zone.

### Prototypes (the definitions decide)

```
void func_00103630(int k, int i, int t, int v);  /* pad k, motor i, strength t, frames v */
void func_001036C0(int k, int off);              /* vibration on (0) / off */
int  func_00103810(int on);                      /* soft reset enable; old value (types.h: same) */
void func_001038F0(void);                        /* frame update (asm, parked) */
void func_00103FE0(void);  void func_00104050(void);   /* tu_00100240.c: same */
int  func_001040E0(void);                        /* saveload.c: same */
void func_00104110(void);  void func_001041F0(void);
```

No disagreements among C callers. tu_0016BB80's func_0016BD30 (asm) passes four values
to func_00103630, StateConfig's parked func_001EA8C0 (asm) calls func_001036C0.

## Unit boundary: tu_00102A50

- **main is not part of it.** main (0x1029F0, row tu_001029F0) calls func_001181C0,
  func_00106AE0, func_00100570 (until nonzero, with func_00106BA0), func_00106B60,
  func_00118200 and returns 0 - no allocator function and no allocator data; the
  allocator's functions are reached only from other units' code (and func_00103030 /
  func_00102B50 from tu_00106300_cdvd_dma). main stays its own row (crt0 calls it).
- The 13 functions call only each other and libc's malloc / free; their data is `.sbss`
  0x39C400 and `.bss` 0x43F4A0-0x43F4DC, both directly before the pad row's data
  (0x39C404, 0x43F500) - the same order as the code. No call either way between the two
  rows. **The border at 0x103060 stands.**

## Unit boundary: tu_00103060

- The start is the allocator's end (above).
- The 20 functions share `.sbss` 0x39C404-0x39C418 and `.bss` D_0043F500 / D_0043FA00
  and call each other densely; **the .text end 0x104290 stands**.
- **The file map's `.bss` row for the pad unit is too long**: 0x43F500-0x46FC20, but the
  pad data ends at 0x43FC08. D_0043FC10 (a 0x30000-byte buffer) and D_0046FC10 /
  D_0046FC14 are used by tu_00104290, tu_00104560, tu_00104F90, tu_00105100,
  tu_00106300_cdvd_dma and tu_0017B170_gs_dma, never by the pad functions. No effect on
  the staging file (all data extern); it matters when the map's data rows are trusted.

## What remains

- Parked (staging/nonmatching/tu_00102A50/, staging/nonmatching/tu_00103060/):
  func_00102BA0 94.3% (label-padding nop at 0x102CBC), func_00102FF0 86.7% (`subu v0` +
  `daddu a1, v0` vs `subu a1`), func_001038F0 87.8% (registers only: port s0 and the
  &D_0043FA00[k] pointer s3 swapped). Each header lists what was tried and what was not.
- func_001038F0's callees func_00103060 / func_00103430 / func_00103510 / func_00103820
  are static C above it, so its retry needs nothing else from the unit.

## For the next review

- Boundary: main is separate; 0x103060 stands; the pad `.bss` row should end at 0x43FC10
  (0x43FC10-0x46FC20 belongs to tu_00104290's family).
- types.h's `Pad68 D_0043FA00[]` vs the pad unit's own full record (promotion list above).
- func_001038F0: the register pair follows the creation order of port and of MWCC's
  strength-reduced pointer; writing port / slot as `k / 4`, `k % 4` at every call fixed
  port / slot but swapped p and the pointer - a promising lead for one more pass with the
  untried forms in its header.
- `tools/rodata_range.py --staging` failed once with "asm/ has no code for 19 of the
  file's tagged functions" (and once with a missing asm/matchings file) while another
  agent's build rewrote asm/; a rerun a minute later worked.
