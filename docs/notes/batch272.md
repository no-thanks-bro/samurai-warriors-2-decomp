# Batch 272 (harness only): the CD / GS / sound service row tu_00114ED0 (queue item 272)

## Summary

- The file map row `tu_00114ED0_gs_cdvd` (0x114ED0-0x118010, 82 functions, 0x3140 bytes) in one
  staging file, `staging/tu_00114ED0.c`: **77 MATCH (0x2B10 bytes), 5 parked**
  (`staging/nonmatching/tu_00114ED0/`), nothing left as a plain `asm` placeholder - the whole
  row is done, item 274 can start with its own rows.
- **The row is MWCC with the project flags** (`config/compiler.txt`): the first five test
  functions matched within two runs, and 77 of 82 match now.
- Content, in address order: the stream / music volume ramps (0x114ED0-0x115020), the sound
  start / reverb / bank setup (0x115040-0x115580), the music stream control (0x1156E0-0x115C20),
  the CD file layer (path building, sceCdSearchFile retries, the read-request queue,
  sceCdSync-like wait: 0x115C60-0x116160), the CD read thread and its helpers
  (0x1161C0-0x1168E0), the movie player's callbacks and driver (0x1169D0-0x117330), the GS
  display setup (0x117340) and the sound command buffer with the 16 sound libraries
  (0x117530-0x118000).
- `tools/loop_guards.py --unit tu_00114ED0_gs_cdvd`: 0 constant-init guards.
- `tools/rodata_range.py --staging`: the C functions use no .rodata of their own; "cdrom0:"
  (D_00374848) stays an extern until func_00115C60 (the user of "\\%s;1" at 0x374840) is C.
- No `LABELS:` line in the final runs (func_00115360's version a_a had one: a_b taken).
- Final checks: `mwcc_try --data` against the live `include/` 77/77,
  `tools/check_parked.sh staging/nonmatching/tu_00114ED0` 5 OK, `tools/verify.sh
  staging/tu_00114ED0.c` PASS.

## Per-function table

Runs = mwcc_try compile runs of that function (a --variants run counts once; the whole-file
draft runs count once for every function in them). The first group (0x114ED0-0x116160) was
drafted and compiled together; functions without a note matched in that draft.

| Function | Size | Result | Runs | What made it match |
|---|---|---|---|---|
| func_00114ED0 | 0x50 | MATCH | 1 | |
| func_00114F20 / 4F60 / 4FC0 | 0x40 / 0x60 / 0x60 | MATCH | 1-2 | func_00114F60, the u16 ramp: `if (++r->i >= r->n)`, `r->i * (r->to - r->from) / r->n`; func_00114FC0: a `u16 k = v & 0x7FFF` local |
| func_00115020 | 0x20 | MATCH | 1 | |
| func_00115040 | 0xA0 | MATCH | 1-2 | a switch with the cases in ascending source order (the original's descending compare chain); func_001150E0 the same |
| func_001150E0 | 0x80 | MATCH | 1-2 | returns u8 (SeManager.c says void) |
| func_00115160 / 5170 / 51A0 | 0x10 / 0x30 / 0x40 | MATCH | 1 | |
| func_001151E0 | 0x180 | MATCH | 2 | `w = 0;` before `func_00115770();` |
| func_00115360 | 0x220 | MATCH | 3 | `m[0] = 0; m[0] \|= ...` (unfolded ORs), chained XOR stores, `r = 0; end: return r;` with `goto end` (`bltz v0, epilogue`) |
| func_00115580 | 0xB0 | parked 93.0% | 4 + sweep | see Parked |
| func_00115630 / 5660 | 0x30 / 0x80 | MATCH | 1 | |
| func_001156E0 | 0x90 | MATCH | 2 | store order `D_0039C440 = 0; flags = ...; f4; fC; f8; f10` |
| func_00115770 .. 5880 | 6 functions | MATCH | 1-2 | func_00115810: `from` stored before `to` in the else arm |
| func_00115910 / 5960 / 59B0 | 0x50 / 0x50 / 0x220 | MATCH | 1-2 | func_001159B0: three equal -1 arguments as `c = -1; b = c; a = ...;` in each arm, and `D_0039C458 = ~D_004703E0.f10 == 0;` (`not; sltiu`) |
| func_00115BD0 / 5BE0 / 5C20 | 0x10 / 0x40 / 0x40 | MATCH | 1 | |
| func_00115C60 | 0x100 | parked 73.8% | 8 + sweep | see Parked |
| func_00115D60 | 0xB0 | MATCH | 3 | `u32 n; for (n = 5; n; n--)` (`bnez`; int gives `bgtz`) |
| func_00115E10 | 0x70 | MATCH | 1 | |
| func_00115E80 | 0xB0 | MATCH | 3 | declaration order `int fd; int size; int m;` (perm 102) |
| func_00115F30 .. 6100 | 5 functions | MATCH | 1 | |
| func_00116160 | 0x60 | MATCH | 2 | 4-byte struct copy `*(T114RMode *)D = *(T114RMode *)m` (all bytes loaded first) |
| func_001161C0 | 0xC0 | MATCH | 2 | the lseek / read path in an `else` arm, one `return 1` at the end |
| func_00116280 | 0x170 | MATCH | 2 | `lsn = off + base;` as a local before the `reading` store; the error codes as a switch |
| func_001163F0 / 6450 / 64E0 | 0x60 / 0x90 / 0x60 | MATCH | 1 | |
| func_00116540 | 0x80 | MATCH | 2 | `u32 m = d & ~2;` local before the calls |
| func_001165C0 | 0x100 | MATCH | 1 | |
| func_001166C0 | 0x220 | parked 90.4% | 6 + sweep | see Parked |
| func_001168E0 | 0xF0 | MATCH | 2 | the sema parameter declared before the thread parameter (stack order) |
| func_001169D0 | 0x240 | parked 25.2% | 4 + sweep | see Parked |
| func_00116C10 | 0xE0 | parked 46.4% | 5 + sweep | see Parked |
| func_00116CF0 .. 6E50 | 5 functions | MATCH | 1 | func_00116DC0: a T114Pic struct assignment |
| func_00116EB0 | 0x20 | MATCH | 2 | `(*(volatile int *)&D_0039C45C)--` (a plain `--` drops the reload) |
| func_00116ED0 / 6F40 | 0x70 / 0xC0 | MATCH | 1 | |
| func_00117000 | 0x140 | MATCH | 1 | **static** (its one caller is func_001171B0) |
| func_00117140 | 0x70 | MATCH | 1 | |
| func_001171B0 | 0x180 | MATCH | 4 | matched only once func_00117000 is static (global: 97.8% after a 120-order sweep - the call's arguments scheduled around `jal func_00117000`) |
| func_00117330 | 0x10 | MATCH | 1 | |
| func_00117340 | 0x1F0 | MATCH | 1 | tu_00100DE0's libgraph field order: a `for (i = 0; i < 2; i++)` over `disp[i].pmode` EN1, EN2, MMOD, SLBG, ALP (other orders 75-81%) |
| func_00117530 .. 77A0 | 6 functions | MATCH | 2 | the buffer-full test `if (D_0039C470 > 0x3F2)` (`slti at`; `>= 0x3F3` gives `slti v0`) |
| func_00117880 / 79B0 | 0x130 / 0x30 | MATCH | 1 | |
| func_001179E0 | 0x130 | MATCH | 3 | `u8 v`; the call with `v & 0xFF`; `D_0039C470 += n;` written **before** `vol = v;` (the original's `sb` before `sw` comes from that order) |
| func_00117B10 / 7C30 | 0x120 / 0x40 | MATCH | 2 | |
| func_00117C70 | 0x160 | MATCH | 4 | `int v` parameter; the call with `v & 0xFF` (hoisted out of the loop as the original's `andi s0`) and func_0010F9F8's volume parameter `int`; again `+= n` before the byte store |
| func_00117DD0 .. 7E70 | 3 functions | MATCH | 1 | |
| func_00117EB0 | 0x70 | MATCH | 2 | `break` out of the slot loop and one `return j;` |
| func_00117F20 / 7F30 | 0x10 / 0x30 | MATCH | 1 | |
| func_00117F60 | 0xA0 | MATCH | 2 | declaration order `int i; T114SeLib *p; int j;` |
| func_00118000 | 0x10 | MATCH | 1 | |

## Parked

All five are `--variants` files in `staging/nonmatching/tu_00114ED0/`; each header has the diff
class, what was tried and a lead.

- **func_00115580** (93.0%, prologue schedule): the original loads the init flag D_0039C438
  above `sd ra` / `sq s0`; ours keeps the saves first. Lead: a static flag (.sbss from C) -
  this batch saw a `static` decide func_001171B0.
- **func_00115C60** (73.8%, registers): the path upper-casing loop; the char lives in v1 with
  an `andi a0, v1, 0xFF` for toupper, the flag in a1, the index in s3, a pointer IV in s1.
- **func_001166C0** (90.4%, registers only): the CD read thread; d and lsn swapped (original
  s1 / s5), every instruction else in place. 240 declaration orders, a `void *` parameter, the
  pragma sweep: none.
- **func_001169D0** (25.2%, copy form): the two FRAME registers copied field by field into a
  .data GS packet with one `ld` of each side, register inserts and one `sd`; MWCC either copies
  the struct (ld / sd, no inserts) or narrows each field (lhu / lbu / sb). The calls after the
  copies are the original's.
- **func_00116C10** (46.4%, copy form): DISPFB / DISPLAY of `disp[k]` copied with integer
  `lw / sw` from two folded addresses (`%lo(D_00471C40)` / `%lo(D_00471C48)`); a struct copy
  folds the addresses but uses `lwc1 / swc1`, word copies use lw but one shared base.

## New idioms

- *A `static` callee decides the caller's scheduling*: func_001171B0 matched only with
  func_00117000 `static` (as global, 97.8% - the argument setup was scheduled around the call
  differently). Check every function whose only caller is in the file.
- *The sound command macro*: `WaitSema(sema); if (pos > 0x3F2) { flush(3, pos, buf); pos = 0; }
  n = cmd(&buf[pos], ...); if (n > 0) pos += n; SignalSema(sema);` - eleven functions share it
  (a `#define SND_LOCK()` in the file). `> 0x3F2` gives the original's `slti at`.
- *An int store written before a byte store comes out after it*: `D_0039C470 += n;
  D_00472280[i].vol = v;` gives the original's `sb` then `sw` (the other source order gives the
  `lw` of the position after the address arithmetic and "inconsistent").
- *A loop-invariant byte argument*: `f(..., v & 0xFF)` with an `int` parameter on the callee is
  hoisted out of the loop (`andi s0` before it); a `u8` parameter re-masks inside the loop.
- *A search-retry loop with `sltu; xori; bnez`*: `for (;;) { if (f()) break; }`; `while (!f())`
  becomes `beqz`.
- *A clamp `sltiu at, n, 0x401; bnez; daddu k, n (slot); li k, 0x400`*: `k = n; if (k > 0x400)
  k = 0x400;` (the `?:` form adds a branch).
- *sceCdlFILE is 0x24 bytes* (with the `flag` word): the 0x20 version gives a 0x10 smaller frame.
- *A 31-bit pointer field* (`dsll32 x, w, 1; dsrl32 x, x, 1`): `((T114Name *)&w)->addr` with
  `u32 addr : 31; u32 isname : 1;`.
- *libgraph PMODE / FRAME / ZBUF fields as u32 bitfields* again (guide's sceGsDBuffDc note):
  func_00117340 matched first try with tu_00100DE0's field order.

## Promotion list: staging/tu_00114ED0.c

- units.csv: `tu_00114ED0,c,0x114ED0-0x118010,,,` between `tu_001145F0`'s row (asm, item 274)
  and `tu_00118010_sound` (asm). The unit is named after the file (the file map row
  `tu_00114ED0_gs_cdvd` is renamed, as tu_00100DE0_gs_dma was). Five functions stay asm
  (the parked ones; promote.py takes the placeholders).
- Data: all extern (no data range): .sbss 0x39C418-0x39C474 (25 words: ramp states, the stream
  semaphore D_0039C430, the movie callbacks D_0039C45C-68, the sound base D_0039C46C, the
  command position D_0039C470), .bss 0x470360-0x472680 (D_00470360 ramps, D_004703E0 stream,
  D_00470400 CD work block with the thread stack, D_00471C28 read mode, D_00471C30 the movie
  double buffer, D_00471E60 picture header, D_00471E80 command buffer, D_00472280 sound
  libraries), .data 0x35D6FC-0x35E050 (D_0035DE70 / DE80 / DEEC-DF04 sound tables, the GS
  packet D_0035DF60 / DFB0 / E000), .rodata 0x374840-0x374850 (the two strings; leave the
  column empty while func_00115C60 is asm).
- Linkage: func_00117000 `static` (keep it; its only caller is func_001171B0). Everything else
  global.
- Types / headers: `SeBank` is a copy of SeManager.c's (move it to a header and include it in
  both). The libgraph types here (T114PMode, T114DispFb, T114Display, T114Frame, T114Zbuf,
  T114DrawEnv, T114DispEnv, T114DBuff = sceGsDBuff, T114GParam = sceGsGParam) duplicate
  tu_00100DE0.c's (there sceGsDBuffDc, 0x330); func_00100DE0 is declared here with
  `T114DBuff *` (there `sceGsDBuffDc *`, only disp[] at offset 0 is used) - a shared libgraph
  header would solve both. Library prototypes (libcdvd, libsd, kernel, libgraph, libdma) are
  local.
- **Callers that disagree** (fix them at the promotion; the definitions here are the matched
  ones):
  - SeManager.c: `void func_001150E0(int)` (here `u8`), `void func_00115360(int, int)` (here
    `int`), `void func_00117880(int, int, int)` (here `u16 (int, int, u16)`),
    `void func_00118000(int)` (here `u16 (u16)`).
  - tu_0017BFE0.c: `void func_001156E0(u32, u32, int)` (here `int, int, int`),
    `void func_001157B0(int)` (here `u16`), `int func_001157F0(void)` (here `u16`),
    `void func_00115810(int, int)` (here `(int, u16)`).
  - tu_00100840.c: `int func_00115E10(sceCdlFILE *, char *, int)` (here `void *`),
    `void func_00115F80(T1008Req *)` (here `int (T114Req *)`), `int func_00116100(void)` (here
    `void` - check what the caller's `return func_00116100();` really returns).
  - file.c: `u32 func_00115E80(char *)` (here `int`).
  - func_00117C70 is `(int i, int v)` here; this file's own callers cast with `(u8)`.

## Unit boundary: staging/tu_00114ED0.c

NEEDS FABLE: the decision is the user-facing one of item 272 (one file for the whole row).

- **One source file for the whole row 0x114ED0-0x118010.** Calls cross the row from end to end
  (func_00115360 -> func_00117F30 / 7F60 / 8000 / 7330 / 79B0; func_001151E0 -> func_00117C70;
  func_001166C0 -> func_00115D60 / 165C0 / 163F0; func_00116540 -> func_00117540 / 175B0;
  func_00117140 -> func_00115910 / 16040), and the .sbss block 0x39C418-0x39C474 is shared by
  all parts (D_0039C420 by func_001151E0 and func_00116D80; D_0039C42C by func_00116D20 and
  func_00117330; D_0039C430 by the stream and the sound command functions). The file map gives
  this row all of .data 0x35D6FC-0x35E050, .rodata 0x374840-0x374850, .sbss 0x39C418-0x39C474
  and .bss 0x470360-0x472680.
- The function order is one MWCC file: no alignment gaps, one `static` (func_00117000) whose
  only caller follows it.
- **Callers outside**: SeManager.c (the sound start / bank / volume functions), tu_0017BFE0
  (stream), tu_00100840 and file.c (CD), tu_00106300 / tu_00343F40 (init), tu_002E9440
  (func_00115040), tu_0017B170_gs_dma (asm: func_00115160, 151E0, 171B0, 17340).
- **Neighbours**: tu_001145F0 (before) is called only by tu_002E9440 and shares no data with
  this row - a separate file. func_00115360 calls func_00118160 (tu_00118150) and
  func_001181A0 (tu_001181A0_sound) after the row; whether those belong to this file is open
  (item 274 looks at their data).
- **Open data question**: D_0035D6F8 (0x5C bytes, 0x35D6F8-0x35D754) is the movie library's
  configuration record (gcclib_00107928 reads it from 0x35D6F8); func_00117000 fills it. The
  file map gives only its first word to gcclib_00107928 and the rest (0x35D6FC-0x35D754) to
  this row's .data. It is the library's object, so the row's .data probably starts at
  0x35D754 (or the record is defined here and the library uses it) - a file-map question for
  the review, harmless while all .data stays extern.

## What remains / where I stopped

- The row is complete: 77 MATCH + 5 parked, no plain asm placeholder. Item 274 starts with its
  own rows (tu_001145F0 and 0x118010-0x119208), nothing of tu_00114ED0 is left for it except
  the five parked functions (leads in their headers).
- Suggested next for the parked ones: func_001166C0 (registers only, 90.4%) and
  func_00115580 (93.0%) are the closest.

## For the next review

- Boundary decision: one unit for the whole row (see above) and the .data start question of
  D_0035D6F8.
- The caller prototype conflicts listed in the promotion list (SeManager.c, tu_0017BFE0.c,
  tu_00100840.c, file.c) have to be fixed when the file is promoted.
- The `static` result (func_00117000 -> func_001171B0) may be worth a guide line: a 97.8%
  caller with a same-file callee - try the callee `static` before sweeping.
