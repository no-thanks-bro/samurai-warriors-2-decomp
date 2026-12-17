# Batch 234 (harness only): the engine's front - tu_00100240 (two files) and tu_00100DE0

## Summary

The two asm rows before `src/file.c` (0x100240-0x1023E0, 51 functions, 0x21A0 bytes) are
written from scratch as three staging files. **51/51 MATCH** in the harness against the live
`include/` (`tools/mwcc_try.py <file> --data`), `tools/verify.sh staging/<file>` PASS for each:

| staging file | range | functions | bytes |
|---|---|---|---|
| `staging/tu_00100240.c` | 0x100240-0x100840 | 6 (the mode loop) | 0x600 |
| `staging/tu_00100840.c` | 0x100840-0x100DE0 | 10 (the CD read queue) | 0x5A0 |
| `staging/tu_00100DE0.c` | 0x100DE0-0x1023E0 | 35 (display, vsync, DMA packets) | 0x1600 |

- Nothing parked. One function needed an optimizer pragma: func_00100FC0
  (`opt_dead_assignments off`, found by the pragma sweep after 12 runs at 98.5%).
- **Boundary:** the file map's row tu_00100240 (0x100240-0x100DE0) is two source files
  (evidence below); the row tu_00100DE0_gs_dma stands as it is. `NEEDS FABLE: yes — boundary`.
- `tools/loop_guards.py --unit tu_00100240` and `--unit tu_00100DE0_gs_dma`: 0 and 0.
- `tools/rodata_range.py --staging`: none of the three files' C functions use `.rodata`
  (the mode table D_00374300 is kept extern - it holds function pointers); every object
  is extern.
- Labels: every gp-relative (95) and every `%lo` (52) reference of tu_00100DE0 checked
  against the original's offsets (a script over the `--diff` output): 0 mismatches. The
  stores of one value to separate labels in tu_00100240 / tu_00100840 (func_00100260,
  func_00100570, func_00100950, func_00100D70) were checked by hand.

## Per-function table

Runs = harness compiles that changed this function (the first "draft all" compile is 1).

### staging/tu_00100240.c (the mode loop)

| func | size | runs | what made it match |
|---|---|---|---|
| func_00100240 | 0x20 | 1 | `*(int *)0x70000174 = t >= 0x107;` (the vsync-start callback) |
| func_00100260 | 0x190 | 1 | mode table entry copied as a struct from `(T100Mode *)D_00374300` |
| func_001003F0 | 0x90 | 1 | plain calls |
| func_00100480 | 0x50 | 1 | plain calls |
| func_001004D0 | 0xA0 | 1 | struct copy of the entry (lwc1/swc1 word copies) |
| func_00100570 | 0x2D0 | 1 | the two nested loops as drafted |

### staging/tu_00100840.c (the CD read queue)

| func | size | runs | what made it match |
|---|---|---|---|
| func_00100840 | 0x50 | 1 | `while (!func_00115E10(fp, name, 0)) {}` |
| func_00100890 | 0xC0 | 3 | bubble sort over two walking pointers, compare written `a->file + a->sector > b->file + b->sector` (14.6% with indexes, 84.8% with `<`) |
| func_00100950 | 0xB0 | 3 | `if (func_00116040(1) == 1 \|\| D_0039C380 == 0) return;` (the original's `bnez; nop; b epilogue+4`) |
| func_00100A00 | 0x70 | 1 | |
| func_00100A70 | 0x20 | 1 | `return func_00116100();` |
| func_00100A90 | 0xD0 | 2 | member stores at `D_0039C8F0[D_0039C380]`, `D_0039C380++` after them (71.4% with `k = D_0039C380++`) |
| func_00100B60 | 0xD0 | 2 | the same |
| func_00100C30 | 0xA0 | 1 | |
| func_00100CD0 | 0xA0 | 1 | |
| func_00100D70 | 0x70 | 1 | |

### staging/tu_00100DE0.c (display, vsync, DMA)

| func | size | runs | what made it match |
|---|---|---|---|
| func_00100DE0 | 0xC0 | 2 | DISPLAY as **u32** bitfields (u64 fields give ld/sd and a sign extension) |
| func_00100EA0 | 0xC0 | 1 | clamp to +-24 with nested `?:` |
| func_00100F60 .. func_00100FB0 | 4 x 0x10, 0x20 | 1 | getters |
| func_00100FC0 | 0x410 | 13 + sweep | see "func_00100FC0" below |
| func_001013D0 | 0x70 | 1 | |
| func_00101440 | 0x60 | 1 | `func_00125B08()->sceGsFFMode = 1` (sceGsGetGParam) |
| func_001014A0, func_001014B0 | 0x10, 0x20 | 1 | |
| func_001014D0 | 0x1A0 | 2 | the two XYZ2 stores before the two UV stores (24 orders tried) |
| func_00101670 | 0xA0 | 2 | `(tbw << 14) \| (fbp << 5) \| (tw << 26) \| (th << 30)` |
| func_00101710 | 0x90 | 1 | |
| func_001017A0 | 0x220 | 2 | `b = &D_0039EC20;` set right before the mode-1 part (keeps the base in s3 across the call) |
| func_001019C0 | 0x90 | 1 | |
| func_00101A50 | 0x1A0 | 8 | the A+D helper `t100_ad` (idiom 2) with a `T100Ad buf[32]` |
| func_00101BF0 | 0x70 | 2 | `D_0039C384 > D_0039C390` (operand order), D_0039C384 volatile |
| func_00101C60 | 0x390 | 2 | the SPR packet macros of StgTexture.c (PKTDMA / PKT32 / PKT64) |
| func_00101FF0 | 0x50 | 1 | |
| func_00102040 | 0x50 | 2 | D_0039C3AC volatile; must stay global (see Linkage) |
| func_00102090, func_001020A0 | 0x10 | 1 | |
| func_001020B0 | 0x70 | 3 | D_0039C3A8 and D_0039C3B0 volatile |
| func_00102120 | 0xB0 | 3 | D_0039C3A8 / D_0039C3AC / D_0039C3F0 volatile |
| func_001021D0 | 0x90 | 1 | |
| func_00102260 | 0xB0 | 3 | 1/3600 is `(1.0f / 60.0f) * (1.0f / 60.0f)` (0x3991A2B5; `1.0f / 3600.0f` is ...B4); store order 3C0, 3BC, 3B8, 3F0, 3B4 (120 orders tried) |
| func_00102310 .. func_001023B0 | small | 1 | |

### func_00100FC0 (0x410, the screen mode setup)

- 71.3% drafted; the bitfields as u32 and the clear colours stored clear0 first
  (`clear1.rgbaq = clear0.rgbaq = ...`) - 78.9%.
- PMODE: the original sets disp[1] through one base register (lui + addiu 0x28) and stores
  its ALP byte directly. Only a loop gives that: `for (i = 0; i < 2; i++) { disp[i].pmode...
  }`, unrolled by MWCC. The field order is EN1, EN2, MMOD, SLBG, ALP (all 120 orders run:
  98.5%). Straight-line code (direct or through a pointer `d = &disp[1]`) stays at 80-93%.
  Loop shape (for / while / do, `++i`, `<= 1`, u32 counter) does not matter.
- Left: the giftag's two stores went sp-relative (`sd 0x40(sp)`) where the original stores
  through the packet pointer s0. Six spellings of the pointer's start (`&buf`, `&buf[0]`,
  `u64 buf[8]`, ...) and the pointer set in both branches did not move it. The pragma sweep
  (`tools/pragma_variants.py ... --set all`, 58 versions): **`opt_dead_assignments off`
  MATCH**, every other setting 98.5%.

## New idioms (for guide §6 at the promotion)

1. **Words shared with an interrupt handler are `volatile`**: D_0039C3A8 / D_0039C3AC /
   D_0039C3B0 / D_0039C3F0 / D_0039C384 (the original keeps every store in place and
   reloads D_0039C384 right after storing it). Other units declare D_0039C3F0 / D_0039C3AC
   as plain `int`; that is fine for them.
2. **A+D packet on the stack, the pointer advanced before the stores**:
   `static inline u64 *t100_ad(u64 *p, u64 v, u64 r) { p += 2; p[-2] = v; p[-1] = r; return p; }`
   with `T100Ad buf[N]` (a struct of two u64) and `u64 *p = (u64 *)buf; p = t100_ad(p, v, r);`
   gives the original's chain of `addiu v0, v0, 0x10` before the first call and, after a
   call, the next qword at +0x10 of the saved pointer. The helper `p[0] = v; p[1] = r;
   return p + 2;` is one qword ahead (69.9%), the one that increments first and writes p[0]
   one behind (76.7%); plain `p[0] = ..; p[1] = ..; p += 2;` folds everything into sp
   offsets (20%). With a `u64 buf[64]` the same helper gives 60%. (func_00101A50,
   func_00100FC0.)
3. **libgraph's register structs (sceGsDBuffDc: PMODE, DISPFB, DISPLAY, FRAME, ZBUF) are u32
   bitfields** (lbu/sb, lhu/sh, lw/sw), not u64.
4. **A 2-iteration loop over `disp[i]` is unrolled**: disp[1] gets one base register and a
   whole-byte field is stored directly; straight-line `disp[1].x` uses `%lo(sym)+0x28` on
   every access.
5. **Float constants**: 0x3991A2B5 is `(1.0f / 60.0f) * (1.0f / 60.0f)`.
6. **Operand order of a compare decides the load order**: `D_0039C384 > D_0039C390`
   matched, `D_0039C390 < D_0039C384` did not (the volatile word is loaded last).
7. **A local pointer set just before a group of uses** (`b = &D_0039EC20;`) keeps the
   address in an s-register across the next call; `D_0039EC20.x` re-materializes it, and the
   same pointer initialized at its declaration gives 76%.
8. From the CD queue: `||` early return gives `bnez; nop; b epilogue+4`; a global count
   incremented after the member stores (not `k = n++`); a pointer bubble sort compares
   `a > b`.

## Hand-written / SDK lines

- func_00101BF0 (the DMAC channel 1 handler) ends with `sync; ei` - written as two
  `__asm__ __volatile__` lines (the end of an interrupt handler; libkernl's ExitHandler).
- func_00100260 passes `(u8 *)_root + 0x10` (crt0: an empty function, `jr ra`) as the
  DMA-end callback.
- Sony library callees are declared in the staging files with the SDK's names in comments:
  sceGsResetGraph (0x125978), sceGsGetGParam (0x125B08), sceGsResetPath (0x125B18),
  sceGsSetDefDispEnv (0x125C30), sceGsSetDefDrawEnv (0x126130), sceGsSyncV (0x126800),
  sceGsSetHalfOffset / 2 (0x126FB8 / 0x127220), sceGsSetDefDBuffDc (0x1272A8),
  sceGsSwapDBuffDc (0x127590), sceDmaSend / sceDmaSendN (0x11B6F0 / 0x11B758), a DMA sync
  (0x11BA00), DI / EI (0x132120 / 0x132170), EnableIntc / EnableDmac (0x128BA8 / 0x128C78),
  AddDmacHandler (0x127D70, called by address), SetAlarm / ReleaseAlarm (0x133DB0 /
  0x133FD0); the handler setup pair 0x10B508 / 0x10B548 is gcclib.

## Promotion list: staging/tu_00100240.c

- `config/units.csv` row, before `file,...` (with the next file's row after it):
  `tu_00100240,c,0x100240-0x100840,,,`
- Data: none from C (`.rodata` D_00374300 0x374300-0x3746F0 stays extern: it holds the
  mode functions' addresses, asm data). `.bss` 0x39C880-0x39C8D0 extern.
- Linkage: func_00100570 global (called by main in tu_001029F0); func_00100240,
  func_00100260, func_001003F0, func_00100480, func_001004D0 are **static** in the staging
  file (only func_00100570 calls them; func_00100240's address is passed by func_00100260)
  - 6/6 match either way.
- Declarations it needs from the other units: Mode39C894 / D_0039C894 / D_0039C890 /
  func_00103810 (types.h, used as is); func_001014A0, func_001020B0, func_00102390,
  func_001023A0 (tu_00100DE0, see the prototypes below).

## Promotion list: staging/tu_00100840.c

- `config/units.csv` row right after tu_00100240's: `tu_00100840,c,0x100840-0x100DE0,,,`
- Data: none from C; `.sbss` D_0039C380 and `.bss` 0x39C8D0-0x39D900 extern.
- Linkage: func_00100890 and func_00100950 **static** (one caller each, inside the unit);
  the rest global (file.c, tu_00343F40).
- Types: `sceCdlFILE` is defined locally here and in `src/file.c` (the same 0x24 layout) -
  one shared definition would be better if a header gets the CD prototypes.

## Promotion list: staging/tu_00100DE0.c

- `config/units.csv` row after tu_00100840's: `tu_00100DE0,c,0x100DE0-0x1023E0,,,`
  (the file map calls the row tu_00100DE0_gs_dma; rename its rows if promote.py needs the
  names equal).
- Data: none from C. `.data` D_0035D600 (the GS init packet), `.sdata` D_0039BF00, `.sbss`
  0x39C384-0x39C400 and `.bss` 0x39D900-0x43F460 all extern. D_0039EC20 is declared as one
  0x510-byte object; the asm labels D_0039EC20 (0x10) / D_0039EC30 (0x500) are its tag and
  the rest (only this unit uses either).
- Linkage: **static** (13): func_00100FC0, func_001014D0, func_00101670, func_00101710,
  func_001017A0, func_001019C0, func_00101A50, func_00101BF0, func_00101C60,
  func_00101FF0, func_00102120, func_001021D0, func_00102260 (35/35 match with them static).
  **func_00102040 must stay global** although only func_00102260 calls it: as a static
  callee, func_00102260 keeps its `lui 0x7000` across the call (95.3%). The rest are called
  from other units (func_00100DE0 also by the asm func_00117340; func_001014B0 by
  tu_0017B170_gs_dma; func_001020A0 / func_00102350 / func_001023B0 by tu_00106300_cdvd_dma).
- One function-scope pragma pair around func_00100FC0 (`#pragma push` /
  `opt_dead_assignments off` / `#pragma pop`).

### Prototypes (the definitions decide; item 235 step 2)

```
void func_00100840(sceCdlFILE *fp, char *name, int);   int func_00100A00(int wait);
int  func_00100A70(void);                               void func_00100D70(void);
void *func_00100A90(u32 lsn, u32 sector, u32 n, void *buf);   /* returns buf, or 0 */
void *func_00100B60(char *path, u32 sector, u32 n, void *buf);
void *func_00100C30(u32 lsn, u32 sector, u32 n, void *buf);
void *func_00100CD0(char *path, u32 sector, u32 n, void *buf);
void func_00100EA0(int *x, int *y);    void func_00100F60(int *x, int *y);
int  func_00100F80(void);  int func_00100F90(void);  f32 func_00100FA0(void);  u32 func_00100FB0(void);
void func_001013D0(int mode);  void func_00101440(int mode);  void func_001014A0(int on);
u8  *func_001014B0(int k);     int  func_00102090(void);       void func_001020A0(void);
void func_001020B0(void);      void func_00102310(int id);
int  func_00102330(int ticks, void *cb, int *flag);
void func_00102350(void);      void func_00102380(void (*cb)(void));
void func_00102390(void (*cb)(u32 t), u32 n);   void func_001023A0(void (*cb)(u32 t), u32 n);
void func_001023B0(void);      void func_00100DE0(sceGsDBuffDc *db);
```

Callers that disagree:
- func_00100A90 / B60 / C30 / CD0: `src/file.c` declares them `void`; they return the
  buffer (or 0 when the drive is busy / buf is 0). file.c ignores the value - harmless.
- func_00100A70: `int (void)` in file.c, `void (void)` in `src/tu_00343F40.c`; it returns
  func_00116100()'s value.
- func_00102330: `int (int ticks, int (*cb)(int, int, int, int *), int *flag)` in Field.c /
  tu_0020ABD0.c, `int (int ticks, void *cb, int *flag)` in effect.c / tu_001F2180.c (a
  pass-through to SetAlarm; the staging file uses `void *`).
- func_00102090: include/types.h calls it "random number [I]" - it returns the vsync
  counter D_0039C3A4 (incremented by the vsync handler func_00102120). The comment is wrong.
- func_00102390 / func_001023A0: the callbacks get the timer-0 count (`void (*)(u32)`),
  the threshold is compared unsigned (`u32 n`); staging/tu_00100240.c uses the same.

## Unit boundary: tu_00100240 / tu_00100840

The file map's row tu_00100240 (0x100240-0x100DE0, 16 functions) is two files:

- **No link between the two halves**: no call and no shared data between 0x100240-0x100840
  (the mode loop) and 0x100840-0x100DE0 (the CD queue). Different callers: func_00100570
  is called only by main (tu_001029F0); the CD functions only by file.c (and func_00100A70
  also by tu_00343F40).
- **`.bss` gap at an object end**: the mode loop's objects end at 0x39C8C8 (D_0039C8A4,
  0x24); the CD queue's D_0039C8D0 starts at the next 16-aligned address - the unit's bss
  end is 16-aligned as file.c's is (0x43F4A0).
- **`.sbss`**: the CD queue's count D_0039C380 is the first word of the file map's
  tu_00100DE0_gs_dma `.sbss` row (crt0's reference to 0x39C380 is only the section start);
  the gs unit's own words start at 0x39C384. The order crt0 < mode loop < CD queue < gs <
  file.c < main holds in `.text`, `.bss`, `.sbss`, `.rodata`, `.data`.
- **`.rodata`**: the file map's row 0x374300-0x374778 overlaps file.c's own range
  (0x3746F0-0x3747B0 in units.csv); the mode table is 0x374300-0x3746F0 (28 x 0x24) and
  only func_00100260 / func_001004D0 use it.

Corrected rows (`config/file_map.csv`):
```
0x00100240,0x00100840,.text,mwcc,tu_00100240,...
0x00100840,0x00100DE0,.text,mwcc,tu_00100840,...
0x00374300,0x003746F0,.rodata,mwcc,tu_00100240,...
0x0039C380,0x0039C384,.sbss,mwcc,tu_00100840,...
0x0039C384,0x0039C400,.sbss,mwcc,tu_00100DE0_gs_dma,...
0x0039C880,0x0039C8D0,.bss,mwcc,tu_00100240,...
0x0039C8D0,0x0039D900,.bss,mwcc,tu_00100840,...
```
and the units.csv rows above. **Fallback** if the split is not wanted: one unit
tu_00100240 (0x100240-0x100DE0) = the two staging files one after the other (no name
clashes: T100Mode / T1008Req; both include common.h; the second's `sceCdlFILE` typedef
stays) - its row `tu_00100240,c,0x100240-0x100DE0,,,`.

## Unit boundary: tu_00100DE0

The row 0x100DE0-0x1023E0 stands: all 35 functions share the `.sbss` words
0x39C384-0x39C3FC and call each other densely; the next row is file.c (its own `.sbss`
0x39BF04 / `.bss` 0x43F460 begin right after this unit's D_0043F130, 0x43F130-0x43F460,
which is the libgraph double buffer, 0x330). The unit's start is the CD queue's end above.

## What remains

Nothing in these rows: 51/51. Next to the west is crt0 (asm, 0x100000-0x100240); to the
east file.c is already C.

## For the next review

- Decide the split of tu_00100240 (above; the evidence is good, the fallback is a plain
  concatenation).
- Item 235 step 2: the prototypes and disagreements above; func_00102090's comment in
  include/types.h is wrong (vsync counter, not a random number).
- The pragma sweep found the last 4 bad instructions of func_00100FC0 in one run; for a
  large function at 95%+ after its runs, the sweep is cheap and should come before parking
  (as the brief already says).
- `tools/users.py` failed once with "No such file asm/matchings/tu_00277F50/..." while the
  real-build agent was working; a rerun 20 s later worked.
