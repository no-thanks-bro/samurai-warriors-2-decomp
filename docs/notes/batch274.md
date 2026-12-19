# Batch 274 (harness-only): the rows around tu_00114ED0

Queue item 274: the seven asm rows between the Sony library islands around tu_00114ED0 -
tu_001145F0 (0x1145F0-0x114ED0) and the six rows 0x118010-0x119208 (tu_00118010_sound,
tu_00118150, tu_001181A0_sound, tu_001181C0, tu_00118310_dma_gs, tu_00118670); 27 functions.
`tools/loop_guards.py --unit` found no guards in any of the seven rows.

## Summary

- **26 of 27 functions MATCH** in five staging files (MWCC b210, the project flags; every file
  checked with `--data`, no `LABELS:` line, and against the live `include/` with
  `tools/verify.sh staging/<file>.c` - VERIFY PASS):
  - `staging/tu_001145F0.c` 6/7 (func_00114840 parked at 93.7%)
  - `staging/tu_00118010.c` 7/7 (the rows tu_00118010_sound + tu_00118150 + tu_001181A0_sound)
  - `staging/tu_001181C0.c` 5/5
  - `staging/tu_00118310.c` 2/2 (with its .data 0x35E050-0x35E0F0 from C: `data OK`)
  - `staging/tu_00118670.c` 6/6
- **Answer to the queue's question**: tu_00118150 and tu_001181A0 (and tu_00118010_sound before
  them) are most likely the **tail of tu_00114ED0's source file** - see "Unit boundary:
  staging/tu_00118010.c". They are written as a file of their own so that staging/tu_00114ED0.c
  stays as batch 272 left it; the merge is for the promotion. NEEDS FABLE (boundary).

| function | size | result | runs | what it is |
|---|---|---|---|---|
| func_001145F0 | 0x60 | MATCH | 1 | listener init (pos (0,0,0,1), dir (0,0,1), up (0,-1,0), 340 = speed of sound) |
| func_00114650 | 0x170 | MATCH | 1 | Sony's sceVu0CameraMatrix inlined (listener matrix from pos / dir / up) |
| func_001147C0 | 0x60 | MATCH | 1 | sound object init |
| func_00114820 | 0x20 | MATCH | 1 | object distances (f20, f24, f40, f44) |
| func_00114840 | 0x400 | PARKED 93.7% | 12 + pragma sweep | object vs listener: pan, distance gain, Doppler |
| func_00114C40 | 0x40 | MATCH | 1 | voice init |
| func_00114C80 | 0x250 | MATCH | 7 | voice volumes / pitch from its object (or its own pan) |
| func_00118010 | 0x10 | MATCH | 1 | `return D_0039C428` (tu_00114ED0's stream volume) |
| func_00118020 | 0x30 | MATCH | 1 | voice state of a stream channel |
| func_00118050 | 0x20 | MATCH | 1 | stop |
| func_00118070 | 0xE0 | MATCH | 1 | start a stream of a LINKDATA entry (SeManager.c) |
| func_00118150 | 0x10 | MATCH | 1 | the stream buffer (IOP) |
| func_00118160 | 0x40 | MATCH | 1 | allocate it (sceSifAllocIopHeap) |
| func_001181A0 | 0x20 | MATCH | 1 | library set-up call |
| func_001181C0 | 0x40 | MATCH | 2 | C runtime: static constructors |
| func_00118200 | 0x20 | MATCH | 1 | C runtime: exit -> destructor chain |
| func_00118220 | 0x60 | MATCH | 2 | the destructor chain walk (`bnel`: branch-likely on) |
| func_00118280 | 0x80 | MATCH | 3 | call each constructor, then func_00118300 |
| func_00118300 | 0x10 | MATCH | 1 | `return 0` |
| func_00118310 | 0x240 | MATCH | 1 | load the VU0 constant registers vf21..vf31 from eight initialised local arrays |
| func_00118550 | 0x120 | MATCH | 2 | VU0 / scratchpad set-up at start-up (tu_00106300) |
| func_00118670 | 0xD0 | MATCH | 1 | insertion sort of 16-byte keyed records |
| func_00118740 | 0x1E0 | MATCH | 4 | quicksort (explicit stack D_004726D0 / D_00472690), insertion sort to finish |
| func_00118920 | 0x30 | MATCH | 1 | clear n quadwords |
| func_00118950 | 0x270 | MATCH | 3 | memset with aligned quadword body |
| func_00118BC0 | 0x270 | MATCH | 1 | the same with 0 |
| func_00118E30 | 0x3D8 | MATCH | 6 | memcpy: memcpy call up to 0x1B800 bytes, else quadwords through a 4 KB stack buffer |

## Parked

- `staging/nonmatching/tu_001145F0/func_00114840.c`: best 93.7% (17 bad, 254 / 255 insns),
  diff class FP registers (r / g swapped, one lost delay-slot nop, the 0.0f of `h == 0.0f`
  scheduled above the sqrt asm). A second version rr_sd (93.3%, the original's length). The
  header lists the tries; `tools/pragma_variants.py --set all` on both versions: no change.

## New idioms (for the guide)

- *`sqrt.s` from C* (`c1 0x...` in objdump: EE sqrt.s with ft at bits 16-20, fd at 6-10):
  `float sqrtf(float);` + `sqrtf(x)` gives sqrt.s, but this library has it as a **volatile asm**
  `static inline f32 s114Sqrt(f32 x) { f32 r; __asm__ __volatile__("sqrt.s %0, %1\n" : "=f"(r)
  : "f"(x)); return r; }`: the asm version keeps a root whose result is never used
  (func_00114840 computes one; sqrtf drops it) and schedules the surrounding code as the original
  (func_00114C80 87.6% -> 93.1%, func_00114840 63.9% -> 80.4%). `__builtin_sqrtf` is a real call.
- *Sony libvu0 text in reorder mode* (no `.set noreorder`): Sony-register helpers (vf4..vf9,
  qmfc2.ni $2 + mtc1 for InnerProduct) without the noreorder brackets fold member addresses into
  the operands (`lqc2 $vf4, 0x60($a0)`) while local arrays stay `addiu vX, sp, n` - exactly
  tu_001145F0's code; func_00114650 (sceVu0CameraMatrix with UnitMatrix / OuterProduct /
  Normalize / TransMatrix / InversMatrix) matched at the first compile. The helpers are local
  (`s114*`) in the staging file; include/vu0.h's vu0ApplyMatrixSony is the noreorder variant.
- *A 128-bit integer type*: `typedef int T __attribute__((mode(TI)));` works in MWCC (lq / sq,
  `sq $zero` for `= 0`) - the quadword fill / copy loops of tu_00118670.
- *A float product's operand order*: `x = 16383.0f * x;` (result into an operand variable) is
  emitted `mul.s d, x, k`; `(int)(16383.0f * x * v->f00)` in one expression keeps `k, x` (and so
  does a product into a new variable). Mini test scratch, tools/od.sh.
- *An empty else-if arm* gives `bc1t next; nop; b join; nop`: `else if (d >= o->f44) { g = 0.0f; }`
  with g already 0.
- *Loops*: an int counter against `16u` stays rolled (func_00118950's byte loop) and reusing the
  earlier counter `i` gave the original's registers where a fresh `k` swapped them; the quicksort's
  push tests are `i - lo > 10` (not `>= 11`) and its partition test `i - lo > hi - j`
  (`hi - j < i - lo` swaps the subtraction registers).
- *A clamp by ternary* `k = (k < nq) ? k : nq;` (func_00118E30; the if-form schedules otherwise).
- *Call arguments sharing one `lui`*: `func_00143270((void *)0x70000040, (void *)0x70000000, f)`
  - a1 is the second pointer argument (the rotate-a-matrix form `d = s rotated`), not a temp.
- *A runtime file without `-flag no_branch_likely`*: func_00118220's `bnel` needs
  `#pragma no_branch_likely off` at the top of staging/tu_001181C0.c (the C runtime was built
  with other flags).
- *Four linker symbols at one address*: func_001181C0 passes D_0039BE80 four times, each with its
  own `lui / addiu`; one symbol gives one `lui` and three copies. Four distinct externs match
  (three of them have no game symbol - see the promotion list).

## Promotion list: staging/tu_001145F0.c

- units.csv: `tu_001145F0,c,0x1145F0-0x114ED0,,,` before `tu_00114ED0` (batch 272's row).
  func_00114840 stays asm (promote.py takes the placeholder).
- Data: D_0035DE40 (.data 0x35DE40-0x35DE70, the 12-float pitch table) stays extern - its .data
  is inside the file map's row tu_00114ED0_gs_cdvd (see "Unit boundary"); no .rodata (the
  constants are `lui` immediates).
- Linkage: all seven global (tu_002E9440.c calls each of them); the static inline `s114*`
  helpers are file-local.
- Types / headers: S114Lis / S114Obj / S114Voice are tu_002E9440.c's Se3Lis / Se3Obj /
  Se3Voice with the library's fields named (tu_002E9440.c has pads where this file has
  m[4] / vel / f80 / f88 / f8C, f2C / f3C / f40 / vel and the voice's f04..f28). A shared
  header (`include/tu_001145F0.h` with the library's structs and the seven prototypes) would
  replace tu_002E9440.c's seven local prototypes; its prototypes already agree with the
  definitions (only the struct names differ).

## Promotion list: staging/tu_00118010.c

- Recommended: **append the seven functions to tu_00114ED0's file** (after func_00118000) and make
  the unit `tu_00114ED0,c,0x114ED0-0x1181C0,,,` (one source file; the rows tu_00118010_sound,
  tu_00118150, tu_001181A0_sound and their .sbss row 0x39C474-0x39C47C join it). If Fable keeps
  them apart: `tu_00118010,c,0x118010-0x1181C0,,,`.
- Data: all extern: .sbss D_0039C474 (`u8 *`, the buffer) / D_0039C478 (its size), the file
  map's row tu_00118150 0x39C474-0x39C47C; D_0039C428 is tu_00114ED0's.
- Linkage: func_00118010 has only one caller (func_00118070, same file): a `static` candidate;
  the others are called from SeManager.c (func_00118020 / 8050 / 8070 / 8150) and
  tu_00114ED0's func_00115360 (func_00118160 / 81A0).
- Types: T118File = SeManager.c's SeFile (0x14; here the last 8 bytes are fC / f10, passed to
  func_00113CF0). Prototypes taken from SeManager.c: `int func_00118020(int)` (the code returns
  `(u8)`), `u8 *func_00118150(void)`. The sd_call_00111E38 prototypes are local.
- **Callers that disagree**: none of these seven. (Unrelated, seen here: tu_00114ED0's staging
  file declares `int func_00130398(void)`, tu_00106300.c `int func_00130398(u32 size)` - the
  latter is right: it takes the size in a0.)

## Promotion list: staging/tu_001181C0.c

- units.csv: `tu_001181C0,c,0x1181C0-0x118310,,,`.
- `#pragma no_branch_likely off` stays at the file's top (func_00118220's `bnel`).
- **Three new linker symbols** at 0x39BE80 for func_001181C0's four arguments: add to
  config/symbol_addrs.txt `_rt_ctors_end = 0x39BE80;`, `_rt_tbl_start = 0x39BE80;`,
  `_rt_tbl_end = 0x39BE80;` (or names Fable prefers; the harness warns "undefined symbol" until
  then). D_0039BE80 is the existing .rodata label (the word there is func_00100000, then zeros:
  the constructor table is empty).
- Data: .bss D_00472680 (0x472680-0x472690, the destructor chain head) stays extern.
- Linkage: func_00118220 / 8280 / 8300 have only same-file callers: `static` candidates;
  func_001181C0 / 8200 are called by main (staging/tu_001029F0.c declares both `void (void)`,
  as here).

## Promotion list: staging/tu_00118310.c

- units.csv: `tu_00118310,c,0x118310-0x118670,,0x35E050-0x35E0F0,` - the .data range comes from
  C (`data OK` for the eight templates @nn at 0x35E050 / E060 / E070 / E080 (0x30) / E0B0 / E0C0 /
  E0D0 / E0E0). The file map row tu_00118310_dma_gs .data 0x35E050-0x35E110 is too wide: 0x35E0F0
  is zero padding (alignment of the next object) and 0x35E100 is the string "PsIIlibcdvd 3000"
  of libcdvd_00119208 (the next row). Check at the promotion whether the padding 0x35E0F0-0x35E100
  must belong to this unit (alignment of libcdvd's .data) or to libcdvd's.
- Linkage: func_00118310 only called by func_00118550: `static` candidate; func_00118550 global
  (tu_00106300.c).
- Prototypes: func_00143270 / func_00143318 are `(void *d, void *s, f32 r)` (a rotation of s into
  d; first users of them in C). func_0011B3C0 / 0011B6F0 / sceGsSyncPath as in tu_00106300.c /
  tu_00100DE0.c (local here, typed with a local channel struct).

## Promotion list: staging/tu_00118670.c

- units.csv: `tu_00118670,c,0x118670-0x119208,,,`.
- Data: .bss D_00472690 / D_004726D0 (0x472690-0x472740: the quicksort's two 16-word stacks)
  stay extern.
- Linkage: func_00118670 has only one caller (func_00118740): `static` candidate. The others
  are global (im_manager.c: func_00118740; types.h prototypes: func_00118920 / 8950 / 8BC0 /
  8E30, used by ~70 units). The file includes `types.h` and compiles with its prototypes.
- func_0011EEF0 (memcpy, gcclib) is declared locally `void *(void *, void *, int)`.

## Unit boundary: staging/tu_001145F0.c

- **A separate source file.** Its only callers are tu_002E9440.c; it calls nothing; it shares no
  data with tu_00114ED0 (before: sd_call_00111E38, Sony GCC code; after: tu_00114ED0). Its
  register usage is Sony's VU0 text, its own small data object D_0035DE40.
- **File-map .data correction**: the row `tu_00114ED0_gs_cdvd` .data 0x35D6FC-0x35E050 holds other
  units' objects: 0x35D760 (gcclib_0010B698), 0x35D780 / 0x35D7C0 (sd_call_0010D5D0),
  0x35DC00 / 0x35DC40 (sd_call_00111E38), **0x35DE40-0x35DE70 (this unit's pitch table)**;
  tu_00114ED0's own .data starts at 0x35DE70 (batch 272 lists D_0035DE70 onwards). D_0035D750
  is used by gcclib_00107928, gcclib_0010B320 and tu_00114ED0's func_001169D0. Harmless while all
  of it stays extern.

## Unit boundary: staging/tu_00118010.c

NEEDS FABLE: whether these three rows join tu_00114ED0's file.

- **For one file with tu_00114ED0** (the queue's question about func_00118160 / func_001181A0):
  - func_00118010 reads **D_0039C428**, which is in tu_00114ED0's .sbss (0x39C418-0x39C474);
    tu_00114ED0's func_00118000 sets it and func_00115360 clears it; no other unit uses it.
  - func_00118160 and func_001181A0 are called only by tu_00114ED0's func_00115360.
  - tu_00118150's .sbss (0x39C474-0x39C47C, D_0039C474 / D_0039C478) directly follows
    tu_00114ED0's .sbss block, in text order.
  - func_00118150 / func_00118160 have the shape of tu_00114ED0's func_00117F20 / func_00117F30
    (a getter of an IOP buffer and its allocation through func_00130398).
  - No alignment gap between 0x118010 and tu_00114ED0's last function (func_00118000 ends at
    0x118010).
- **Against**: these rows call only the second sound library sd_call_00111E38 (func_00113910 /
  113A90 / 113BC0 / 113CF0 / 113F38 / 114120), tu_00114ED0 only sd_call_0010D5D0; and SeManager.c
  calls both rows (which fits a library wrapper file that serves both libraries just as well).
- Conclusion: one file 0x114ED0-0x1181C0 (tu_00114ED0 + these 7 functions) is the better
  reading; the staging file is separate only because tu_00114ED0.c is not to be edited by this
  item. func_001181C0 (next) is the C runtime and starts a new file.

## Unit boundary: staging/tu_001181C0.c

- **A separate source file**: the C runtime start-up / exit (called only by main,
  tu_001029F0), with its own .bss word D_00472680 and its own flags (branch-likely on, which no
  other MWCC file here has). Nothing in it refers to the sound rows before or the VU0 set-up
  after.

## Unit boundary: staging/tu_00118310.c

- **A separate source file**: the VU0 / scratchpad start-up (one caller, tu_00106300), with its
  own .data templates; it shares nothing with the runtime before or the memory utilities after.

## Unit boundary: staging/tu_00118670.c

- **A separate source file** (0x118670-0x119208, to libcdvd_00119208): sort and memory
  utilities with their own .bss (0x472690-0x472740); callers all over the game. The file map's
  end (0x119208, libcdvd) is a library island.

## Files

- staging/tu_001145F0.c, staging/tu_00118010.c, staging/tu_001181C0.c, staging/tu_00118310.c,
  staging/tu_00118670.c, staging/nonmatching/tu_001145F0/func_00114840.c, this note.
