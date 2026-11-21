# Pilot 1 — first matching units (StateInitialize.c, file.c, HorseModel.c)

Date: 2026-11-21. Compiler/flags: b210, harness defaults
(`-O4,p -flag no-tailcall -flag no_branch_likely -str readonly`) plus `#pragma divbyzerocheck on`
in StateInitialize.c. **[V]** = checked with the harness or a script, **[I]** = inference.

## 1. Result

| unit | functions | bytes | harness summary line [V] |
| --- | ---: | ---: | --- |
| StateInitialize.c 0x161110–0x161620 | 8/8 | 0x510 | `... 8/8 match` |
| file.c 0x1023E0–0x1029F0 | 10/10 | 0x610 | `... 10/10 match` |
| HorseModel.c 0x2F3750–0x2F3AD0 | 5/5 | 0x380 | `... 5/5 match` |

All 23 are `MATCH` (not `MATCH*`), exit code 0. Nothing parked. String literal bytes were
checked separately (the harness masks relocations, so it never looks at data) [V].

About 45 compile-compare runs in total; 14 of 23 functions matched on the first compile.

### Per function

"runs" = harness runs until it matched (a run may test several variants at once).

| address | size | result | runs | data it emits / needs | what it took |
| --- | --- | --- | ---: | --- | --- |
| 0x161110 | 0x90 | MATCH | 1 | emits .rodata 0x376E60 "StateInitialize.c" (0x12, align 16); uses sbss 0x39C47C/480/488 | first try |
| 0x1611A0 | 0x140 | MATCH | 3 | sbss 0x39C47C, 0x39C480 | inline helper must not use `return a && b` |
| 0x1612E0 | 0xF0 | MATCH | 3 | sbss 0x39C488 | `divbyzerocheck`; store order p[7] before p[6] |
| 0x1613D0 | 0x20 | MATCH | 1 | sbss 0x39C490 | |
| 0x1613F0 | 0x30 | MATCH | 1 | – | |
| 0x161420 | 0x180 | MATCH | 1 | sbss 0x39C490; bss 0x39C894..0x39C8A3 (not owned) | switch, first try |
| 0x1615A0 | 0x10 | MATCH | 1 | – | empty function |
| 0x1615B0 | 0x70 | MATCH | 1 | sbss 0x39C490 | switch case order read from the compare chain |
| 0x1023E0 | 0x200 | MATCH | 2 | emits .rodata 0x374778 "\\LINKDATA.ANS", 0x374788 "file.c", 0x374790 "\\LINKDATA.BNS", 0x3747A0 "\\LINKDATA.CNS"; uses .data 0x35D6A0, bss 0x43F460 | local `LinkHeader *h` |
| 0x1025E0 | 0x70 | MATCH | 4 | bss 0x43F460 | local `LinkHeader *h` |
| 0x102650 | 0x50 | MATCH | 5 | bss 0x43F460 | cast on struct base (see 2.12) |
| 0x1026A0 | 0x190 | MATCH | 8 | bss 0x43F460, .sdata 0x39BF04 | cast + parameter reuse + single return |
| 0x102830 | 0x20 | MATCH | 1 | – | |
| 0x102850 | 0xE0 | MATCH | 2 | – | copy the parameter before changing it |
| 0x102930 | 0x30 | MATCH | 1 | – | |
| 0x102960 | 0x20 | MATCH | 1 | – | |
| 0x102980 | 0x50 | MATCH | 1 | bss 0x43F460 | short-loop NOP padding comes for free |
| 0x1029D0 | 0x20 | MATCH | 1 | bss 0x43F460 | |
| 0x2F3750 | 0x150 | MATCH | 5 | emits .rodata 0x38F580 "HorseModel.c" (0xD, align 8, one copy for both uses); .data 0x36D9B0; bss 0x5D3010/0x5E07B0/0x5E0AE0; sbss 0x39C500/508 (not owned) | explicit pointer IV + literal range check |
| 0x2F38A0 | 0x80 | MATCH | 1 | bss | |
| 0x2F3920 | 0x70 | MATCH | 4 | bss 0x5D3010 | declaration order swaps s0/s1 |
| 0x2F3990 | 0x20 | MATCH | 1 | .data 0x36D950 (u8[16]) | |
| 0x2F39B0 | 0x120 | MATCH | 1 | .data 0x36D960 (u8[16][5]); bss | two inline helpers, first try |

### Data per unit (for whoever places data in the real build)

- **file.c** [V]: if `D_0035D6A0[4]` and `D_0039BF04` are *defined* at the top of the file
  (`-DPILOT_DEFINE_DATA` in `staging/file.c`), MWCC emits .rodata in exactly the original
  order and alignment, 0x3746F0–0x3747AE: the four "cdrom0:LINKDATA.?NS;1" (0x16 bytes, align 16),
  "/LINKDATA.BNS" (align 8), then the function literals in order of first use (align 8).
  .data 0x35D6A0 (0x10, align 16), .sdata 0x39BF04 (4). .bss `D_0043F460` is 0x34 bytes, align 16
  (unit bss ends at 0x43F4A0). `D_0043F460` is also used by code outside file.c
  (0x17BED0.., 0x244014) [V], so it is a global, and `FileState` belongs in a shared header.
- **StateInitialize.c**: .rodata 0x376E60 (0x12). .sbss 0x39C47C u8, 0x39C480 u8, 0x39C488 u64,
  0x39C490 int; every reference is inside this unit [V: gp-offset scan], so `static` is likely [I].
  Defined as statics they still match [V]. MWCC gives each its own .sbss section with natural
  alignment (u8 = 1), yet the original places the two u8 4 bytes apart — not solved.
- **HorseModel.c**: .rodata 0x38F580 (0xD). .data 0x36D950 u8[16], 0x36D960 u8[16][5],
  0x36D9B0 u16[17] (+pad to 0x36D9E0). .bss 0x5D3010 (0xD7A0), 0x5E07B0 (0x330), 0x5E0AE0 (0x4060
  assumed = gap to 0x5E4B40). MWCC emits the three .bss sections in **reverse declaration
  order** [V]. Caution: 0x5E0B80 (= 0x5E0AE0+0xA0) is referenced from 0x2AF9D0 and from the next
  unit (0x2F4xxx), so "HorseShared" may be several objects or a shared global [I].
- String literal rule [V]: one .rodata section per literal, align 16 if size ≥ 16 else 8,
  literals from data initialisers first, then function literals by first use, duplicates merged.
- `__FILE__` in MWCC is the **basename** even when compiling `scratch_pilot/StateInitialize.c` [V],
  so `__FILE__` works if the file keeps its original name. `__LINE__` would need the same line
  number, so keep line numbers as literals (or use `#line`). The literals give the original line
  of each call: StateInitialize.c:25, file.c:61/74/87, HorseModel.c:104/116.

## 2. Idiom log (what made functions match)

1. **Switch compare chains are emitted in reverse order of the case labels; case bodies in
   source order.** The chain order gives the source case order back.
   func_001615B0 compares 4,3,1,2,0 →
   ```c
   switch (x) { case 0: f(); break; case 2: g(); break; case 1: case 3: case 4: break; }
   ```
   Small switches (≤5 cases, no dense range) become beq chains, not jump tables.
2. **`return a && b;` inside an inline helper compiles to branches; the original materialises
   0/1 first.** Write it with if/return (a ternary also works):
   ```c
   /* no */  return (p.f18 & 1) && (p.f19 & 1) == 1;
   /* yes */ if (p.f18 & 1) return (p.f19 & 1) == 1; return 0;
   ```
   `x == 1` becomes `xori; sltiu 1`. Seen also for `(x == 0 || x == 0xFF) ? 0 : 1` helpers.
3. **Division by a variable carries a zero check** `bnez rt,+2; div; break 7` →
   `#pragma divbyzerocheck on` (`-flag divbyzerocheck`). See section 3.
4. **`long` is 64-bit in MWCC PS2** (`ld`/`sd`, `dsll32`). Sony's `u_long` GS macros
   (`SCE_GS_SET_RGBAQ/UV/XYZ` with `(u_long)` casts) reproduce the packet code exactly, including the
   `dsll32; dsra32` sign extension of an `int` field. Adding 0x8000 shows up as
   `addiu 0x7FFF; addiu 1` (natural, nothing to do).
5. **Statement order = store order** when a later load may alias (here a scratchpad load
   `*(int *)0x70000154`): the original stored p[7] before computing p[6], so the C must assign
   p[7] first.
6. **A pointer to an array element held in its own register = a local pointer variable** in the
   source. Symptom: an extra callee-saved register equal to "IV + constant" and a bigger frame.
   ```c
   for (i = 0; i < 4; i++) { LinkHeader *h = &D.hdr[i]; ... h->buf ... }
   ```
   (file.c 0x1023E0 and 0x1025E0.)
7. **Declaration order of locals decides callee-saved registers.** Swapping two declarations
   swaps s0/s1 (0x2F3920):
   ```c
   HorseInst *p = D_005D3010;  /* declared before i -> p in s1, i in s0 */
   int i;
   for (i = 0; i < 150; i++, p++) { ... }
   ```
8. **Explicit pointer induction variable vs `&arr[i]`** changes the order of the loop-end
   increments (which one lands in the delay slot). 0x2F3750 needed `m = D; for (...; i++, m++)`
   for the model array while the u16 table stays `D_0036D9B0[i]`.
9. **Unsigned range tests must be written literally.** `(u32)(i - 14) < 3` gives
   `addiu -14; sltiu 3`. Neither `i >= 14 && i <= 16` nor a switch with case 14/15/16 produces it.
10. **Commutative operand order:** two plain variables keep source order in `addu rs, rt`, but
    `x = y + x` is turned into `x += y` (rs = x). Reusing a *parameter* as the temporary kept the
    original order in 0x1026A0:
    ```c
    idx = LINK_TABLE(arc)[idx].sector;   /* instead of a new local "sector" */
    lsn = D_0043F460.lsn[arc] + idx;
    ```
11. **Copy a parameter before overwriting it** (`u32 len = size; if (size == 0) size = f();`):
    the copy and the parameter land in different s-registers; doing it the other way round
    swaps them (0x102850).
12. **Folding of member offsets into `%lo()`:** `D.hdr[arc].buf` → `addiu %lo(D+0x14)`, `lw 0`.
    The original loads the `table` member as `lw 0x18(%lo(D) + 8*arc)`, which only an explicit
    cast of the base reproduces: `((FileState *)&D_0043F460)->hdr[arc].table` [V]. `(&D)->`,
    a local pointer, an inline accessor and a `void *` member all fold. Probably a macro in the
    original; kept as `LINK_TABLE(arc)` in `staging/file.c`.
13. **One `return` at the end** instead of an early `return buf;` inside the if-branch was needed
    for the branch layout of 0x1026A0.
14. **Short loops are padded by MWCC itself** to 7 instructions (`jal; nop; nop×4; bltz; nop` in
    0x102980) and the delay slot is left as `nop` when filling it would make the loop too short
    (0x2F38A0). NOPs before labels after `b; <delay>` also come out by themselves. Never add NOPs
    by hand.
15. **Bitfields:** `s8 used : 1` (or plain `char` with the default signed char) gives `lb`,
    `and -2`, `or`, `sb`. Reading the signed 1-bit field gives `dsll32 31; dsra32 31`. Assigning 0
    produces an unfolded `andi v1, zero, 1`; assigning 1 gives `daddiu a0, zero, 1`. All natural,
    nothing to fake.
16. **Inline helpers must be declared `inline`** (`-inline auto` is wrong for this game, see 3).
    The pad helpers at 0x43FA4C appear inlined at ~50 places across the game (53 code refs to
    0x43FA64, 89 to 0x43FA65 [V]; same
    `lbu 0x43FA64 / lbu 0x43FA65 / lhu 0x43FA4C` sequence at 0x160814, 0x17BC78, 0x1DE15C,
    0x1EB0AC, ...) → put `pad_ok()` / `pad_trig()` in a shared header.
17. **`MIN(a,b)` = `((a) < (b) ? (a) : (b))`** is behind `bgtz; ... andi 0xFF` in 0x1611A0
    (`MIN(timer, 1)`), and the global is loaded again afterwards. Use the macro, do not write
    the branch out by hand.
18. **Extern sizes:** `extern u8 D_004E5BCE[];` (incomplete array) is addressed with `lui`, which
    is right for a byte inside a big unknown object. Objects ≤ 8 bytes must be complete types
    of the right size to get `%gp_rel`.

Things that were *not* a problem: struct field access, `!= 0`/`== 1` forms, the 8-argument EE
calls (5th–8th in t0–t3), u16 table loads, delay-slot scheduling of calls, stack locals of a
block-scoped struct (`sceCdlFILE f;` per case gets its own slot, 16-byte aligned).

## 3. Open compiler questions

| question | answer | evidence |
| --- | --- | --- |
| `-O3,p` vs `-O4,p` | no evidence | all 23 identical with both [V] |
| `-inline` | **not `-inline auto`** (default "on": only `inline` functions are inlined) | `-inline auto` breaks 4/23: it inlines func_00161110/func_001611A0 into func_00161420, func_001612E0 into func_001615B0, func_00102650 into func_001026A0, func_001025E0 into func_001029D0 — the original calls them [V]. `-inline off` breaks the functions that use inline helpers (0x1611A0, 0x2F39B0) [V], so the source used `inline` functions or macros. |
| char signedness | weak evidence for **signed** (default) | the HorseInst flag is read with `lb` + sign extension; plain `char used:1` matches by default and fails with `-char unsigned` [V]. It could also be declared `signed char`. Nothing contradicts the default. |
| enum size | no evidence | the sub-state D_0039C490 is a 4-byte int; if it is an enum, enums are int-sized (default) [I] |
| **NEW: divbyzerocheck** | **on, very likely for the whole game** | needed for 0x1612E0 [V]. Scan of all MWCC functions: 1274 variable-divisor div/divu have the `break 7` check, 160 seem not to; the ones inspected are divisions by a loop-invariant constant kept in a register (inline `rand() % n`) or have the check further away [V/I]. Recommend adding `-flag divbyzerocheck` to the harness and build defaults. |
| **NEW: `long`** | 64-bit | [V] 0x1612E0 |

## 4. Name suggestions (not applied)

| address | suggestion | confidence | why |
| --- | --- | --- | --- |
| 0x1026A0 | `LinkData_Load(arc, idx, buf, wait, size, ofs, file, line)` | high (behaviour), medium (name) | reads entry `idx` of LINKDATA.?NS; callers pass `__FILE__/__LINE__` |
| 0x102650 | `LinkData_GetSize(arc, idx)` | high | returns `table[idx].size` |
| 0x1023E0 | `LinkData_LoadHeaders` | high | loads the 3 headers, checks magic 0x33B59 |
| 0x1025E0 | `LinkData_FreeHeaders` | high | |
| 0x102980 | `File_Init` | medium | waits for func_00115580() ≥ 0, func_00100D70, load headers, `inited = 1` |
| 0x1029D0 | `File_Exit` | medium | `inited = 0`, free headers |
| 0x102850 | `File_Load(path, buf, wait, size, ofs, file, line)` | medium | plain file read, zero-fills the last sector |
| 0x102830 | `File_GetSize(path)` | medium | wrapper of func_00115E80 |
| 0x102930 | `File_IsReady` / `File_IsDone` | low | `func_00100A00() == 1` |
| 0x102960 | `File_Sync` | low | wrapper of func_00100A70 |
| 0x102D80 / 0x102E90 | `MemAlign(align, size)` / `MemFree(p)` | medium | alloc with 0x40 alignment / free of loaded buffers |
| 0x100840 | `CdSearchFile(sceCdlFILE *, name, ?)` | medium | fills a 0x24-byte sceCdlFILE whose `lsn` is used |
| 0x1613D0 / 0x1613F0 / 0x161420 / 0x1615B0 / 0x1615A0 | `StateInitialize_Init / _Exit / _Update / _Draw / _Dummy` | medium | state machine shape: init sets sub-state 0, update switch 0..4 returns 1, draw switch |
| 0x161110 / 0x1611A0 / 0x1612E0 | `Logo_Load / Logo_Update / Logo_Draw` | low | loads BNS #3, 180-frame timer, START (0x800) skips after 60 frames, draws a 272×144 sprite |
| 0x2F3750 / 0x2F38A0 / 0x2F3920 | `HorseModel_Init / _Release / _ResetInsts` | medium | |
| 0x2F39B0 | `HorseModel_Alloc(type, out[5])` | medium | 5 parts per horse type, free-slot search over 150 instances |
| 0x2F3990 | `HorseModel_GetXxx(i)` | low | u8 table lookup |

## 5. Structures found

- **FileState @0x43F460** (0x34 bytes, global) [V offsets]: `+0x00 int inited; +0x04 u32 lsn[4];
  +0x14 LinkHeader hdr[4]` with `LinkHeader = { void *buf; LinkEntry *table; }` (8 bytes),
  `table = buf + 0x10`. `LinkEntry = { u32 sector; u32 size; }` [V for these two fields].
  Header block starts with magic 0x33B59 [V]. Archives: 0 = ANS (0x800 header), 1 = BNS (0x5800),
  2 = CNS (0x800), 3 = DNS (not loaded).
- **sceCdlFILE** on stack, 0x24 bytes (lsn, size, name[16], date[8], flag) [I: matches the
  0x30 slot spacing and the use of field 0].
- **Pad @0x43FA4C** [V offsets, I meaning]: `+0x00 u16 trigger` (0x800 = START), `+0x02 u16`
  (probably held), `+0x18 u8 bit0` (connected?), `+0x19 u8 bit0 == 1` (ready?). 317 references.
- **Mode @0x39C894** (bss, absolute, not owned): `prev, cur, next, req` ints; 0x1C = "none" [I].
- **HorseInst** 0x170 bytes, `+0x168 bit0 used` (signed 1-bit); **HorseModel** 0x30 bytes [V sizes].
- Byte at 0x4E5BCE (inside a big object): 0xFF = idle, 0 = idle, other = busy [I].

## 6. Recommendations (ranked by value)

1. **Check data, not just code.** The harness masks relocated fields, so a wrong string literal
   passes as MATCH — this happened here (`"\LINKDATA"` with a bad escape compiled to a
   different string and still showed MATCH). `scratch_pilot/objdata.py` (compiles with the harness
   defaults, lists every data symbol and finds its bytes in the ELF) caught it. Fold this into the
   harness (`--data`) and make it part of "done".
2. **Add `-flag divbyzerocheck` to the defaults** (harness `DEFAULT_FLAGS` and the build).
3. **Set up decomp-permuter with MWCC/wibo** for the register/schedule-only diffs (items 7, 8,
   10, 11, 12 above). Those took more than half of all runs here (26 of ~45, in 5 functions);
   a permuter would find them unattended.
   Until then: write several variants in one scratch file (variants may share an address) and
   run once — much cheaper than one run per idea.
4. **Better disassembly view for agents:** absolute branch targets, gp-relative addresses resolved
   (`-0x7A68($gp)` → `0x39C488`), `lui/addiu` pairs resolved, function boundaries. Computing
   branch targets by hand from `. + 4 + (n << 2)` was the main reading cost.
   `asm/*.s` from splat already has labels (better than `disasm_range.py`).
5. **Harness: add `-I <dir of the source>`** (a variant file could not `#include` a shared
   header; I had to concatenate) and a `--short` diff that prints only differing lines.
6. **Reference finder for data** (gp-relative and `lui`-pair): `scratch_pilot/gpref.py` and
   `scratch_pilot/absref.py` answered "static or global?" and "is this pattern an inline used
   elsewhere?" in seconds. Worth a proper `tools/refs.py`.
7. **Shared header early:** the LINKDATA prototype, `FileState`, the pad struct with `pad_ok/
   pad_trig` inlines, `SCE_GS_SET_*` macros, `MIN`. 125 callers of the loader and ~50 inlined pad
   checks will reuse them. `FileState` must be shared anyway (used outside file.c).
8. **m2c:** `m2c -t mipsee-mwcc-c -f FUNC asm/<unit>.s` gives a good control-flow draft
   (it got 0x1611A0's structure right), but does not know the EE EABI: arguments 5–8 in t0–t3 come
   out as `M2C_ERROR(Read from unset register $t0)`, even with a `--context` prototype. A sed
   post-pass (`$t0..$t3` → `arg4..arg7`) fixes that. For small integer functions writing C straight
   from the disassembly was as fast; for medium/large ones use m2c for the first draft.

### Throughput estimate (one Opus agent session, integer code like this)

This session: 23 functions / 0xEA0 bytes (3.7 KB), all matched, with time left. Realistic
per session, including notes: **small (< 0x80) 30–40 functions; medium (0x80–0x200) 12–20;
large (> 0x400) 3–6**, i.e. roughly **5–10 KB of integer code per session**. Float/VU0 code,
jump tables, and big functions will be slower; 2.2 MB in total means a few hundred sessions
unless the permuter and shared headers cut the long tail.

### What to do next / defer

- **Next:** small units with a `__FILE__` name and a state-machine/manager shape (StateXxx.c,
  SeManager.c, FlagModel.c, other *Model.c) — same idioms, few floats; and callers of the
  LINKDATA loader. Several units per agent session.
- **Next, once data placement exists:** units with jump tables or float constants in .rodata
  (they need the data-ownership rule above).
- **Defer:** VU0/float-heavy code (math, camera, effects with `.word` vsqrt), functions with
  EE 3-operand `multu` (rabbitizer can't show them), very large functions, and anything in the
  GCC islands (not counted).

## 7. Files

- `staging/StateInitialize.c`, `staging/file.c` (data definitions under `PILOT_DEFINE_DATA`),
  `staging/HorseModel.c` — all functions tagged, all MATCH.
- Scratch (git-ignored, `scratch_pilot/`): variant files, `objdata.py`, `gpref.py`, `absref.py`,
  `divscan2.py`.
