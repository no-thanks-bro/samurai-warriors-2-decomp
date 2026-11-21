# Batch 3 - first batch done directly in the real build (im_main, Bullet, ev_config, sc_ubase)

Date: 2026-11-21. Compiler/flags: `config/compiler.txt` (unchanged). Procedure:
`docs/decomp_guide.md`, followed cold. **[V]** = checked with the harness / build,
**[I]** = inference.

## 1. Result

Final gate [V]: `OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches`
after a clean `configure.py && ninja`; `ninja progress`: **0.537 % - 11,904 / 2,215,120
bytes, 103 / 4974 functions** (was 4,800 B / 44 functions).

| unit | matched | bytes | notes |
| --- | ---: | ---: | --- |
| im_main.c 0x223270-0x223410 | 4/4 | 416/416 | rodata 0x37BE18-0x37BE30 ("im_main.c") now from C |
| Bullet.c 0x1B4A30-0x1B5390 | 5/8 | 1,600/2,400 | 2 nonmatching, 1 not attempted (VU0) |
| ev_config.c 0x2167F0-0x2179F0 | 47/47 | 4,608/4,608 | all C; rodata 0x37BD30-0x37BD40 from C |
| sc_ubase.c 0x19A520-0x19AD10 | 5/6 | 608/2,032 | rodata 0x3779E0-0x377A60 (jump table + "sc_ubase.c") from C |

New this session: 59 functions, 7,104 bytes, ~80 harness runs.

### Per function

"runs" = harness runs for that function (one run may try several variants).

| address | size | result | runs | what it took |
| --- | --- | --- | ---: | --- |
| 0x223270 | 0xD0 | MATCH | 7 | store-forwarded zero index (idiom 1) |
| 0x223340 | 0x70 | MATCH | 1 | |
| 0x2233B0 | 0x20 | MATCH | 1 | |
| 0x1B4A30 | 0x110 | MATCH | 1 | 4 signed 1-bit fields at 0x8C, `u64` at 0xB0 |
| 0x1B4B40 | 0x30 | MATCH | 1 | |
| 0x1B4B70 | 0x60 | nonmatching 85.7 % | 6 | 3 bad: `q->f1A` loaded into a0, original a1 (see file) |
| 0x1B4BD0 | 0x1A0 | nonmatching 84.8 % | ~14 | VU0 inline asm: hazard nop + peephole (section 3) |
| 0x1B4D70 | 0x120 | not attempted | 0 | VU0 matrix multiply + vcallms + scratchpad packet; same blockers |
| 0x1B4ED0 | 0x20 | MATCH | 1 | |
| 0x1B4EF0 | 0x4A0 | MATCH | 3 | m2c draft; if/else for the -1 channels; ternary for `t` (idioms 10, 11) |
| 0x2167F0..0x2179F0 (47 f) | 4,608 B | 47 MATCH | ~35 | 33 first try; see below |
| 0x2167F0 | 0x20 | MATCH | 2 | must be `static` (idiom 2) |
| 0x216810 / 0x216860 | 0x50 / 0x30 | MATCH | 3 | `u32 *p = &bits[n >> 5]; u32 b = n & 0x1F;` locals |
| 0x216970 / 0x2169C0 / 0x217570 | | MATCH | 2 | need the static callee |
| 0x216A10 | 0x70 | MATCH | 4 | conditions written directly, no helpers |
| 0x216A80 / 0x216AB0 / 0x216AE0 | | MATCH | 4 | `int r = 0;` first (idiom 3, 4) |
| 0x216C50 | 0x40 | MATCH | 2 | returns `int`, not `u16` (idiom 12) |
| 0x216E30 | 0x180 | MATCH | 2 | `x |= A; x |= B;` (idiom 5) |
| 0x217320 | 0xD0 | MATCH | 2 | one `d = NULL` for both branches |
| 0x2173F0 / 0x217500 | 0xA0 / 0x70 | MATCH | 2 / 3 | EV_SLOT cast (idiom 6); `u32 i` (idiom 7) |
| 0x2175D0 | 0x60 | MATCH | 2 | `u32` sbss counters (`sltu`) + `MAX` |
| 0x2178D0 / 0x217980 | 0xB0 / 0x70 | MATCH | 2 | declaration order (pilot 7) |
| other 30 ev_config functions | | MATCH | 1 | |
| 0x19A520 | 0x110 | MATCH | 1 | 26-case switch -> jump table, first try |
| 0x19A630 / 0x19A6A0 | 0x70 | MATCH | 2 | hoisted record pointer (idiom 14) |
| 0x19A710 / 0x19A730 | | MATCH | 1 | |
| 0x19A780 | 0x590 | nonmatching 67.5 % | 5 | VU0 sin/cos block (same nop) + prologue order; time-boxed |

Nonmatching files: `nonmatching/Bullet/func_001B4B70.c`, `nonmatching/Bullet/func_001B4BD0.c`,
`nonmatching/sc_ubase/func_0019A780.c` (each re-runs with `mwcc_try.py ... --diff`).

## 2. New idioms (not in pilot1.md)

1. **A zero kept in a register for an index = a store-forwarded global.** `daddu v1,0,0;
   addiu a0,v1,1; sw a0,cnt; sll v1,2; ... lw arr(v1)`. Every form of `i = 0` (locals,
   inline params, 1-trip loops, guards) is constant-folded; this is not [V]:
   ```c
   D.f38 = 0;
   D.f7C = D.f3C[D.f38++];
   ```
2. **`static` functions: callers do not reload argument registers the callee keeps.**
   Symptom: `jal f; daddu a0,s0` then later `jal g` with *no* a0 setup although a0 must be
   s0. MWCC knows the register use of a static function defined earlier in the file. Make
   the callee `static` (0x2167F0) [V]. Works in the build even while an asm caller of the
   same unit still references the symbol [V: sha1 OK with 0x217570 still asm at the time].
3. **Boolean "house style" with the result declared first.**
   ```c
   int r = 0;                       /* declared FIRST */
   if (x >= 0x28 && x < 0x42) r = 1;
   return r;
   ```
   `int x = ...; int r = 0;` (r second), or the same body in an inline function that takes
   x as a parameter, is if-converted to `slti/xori` [V].
4. An inline helper **without parameters** (reads the global itself) keeps the
   materialised 0/1 inside a caller (`daddu a1,0,0 ... addiu a1,1`) (0x216AE0) [V].
5. **`x |= A; x |= B;`** keeps two `lui`+`or`; `x = x | A | B` and `x |= A | B` fold to
   one constant (0x216E30) [V].
6. **Address of a struct-member array element, variable index:** `&S.arr[i]` gives
   `addiu %lo(S); addu; addiu +off`; the original folds the member offset into
   `%lo(S+off)`. `&((T *)S.arr)[i]` (or the member's own `D_` symbol) does it [V]. Value
   loads `S.arr[i]` fold either way. (Opposite direction of pilot 12.)
7. **Parameter signedness moves code:** `u32 i` instead of `int i` made MWCC copy the
   parameter to its s-register at the top instead of in a delay slot (0x217500) [V].
8. `(f32)u8` gives the *unsigned* int-to-float sequence (`bltz; srl; andi; or; cvt; add.s`)
   and `(u8)f` the 2^31-compare sequence by themselves - write the plain cast [V].
9. A float constant one ulp off (0x3E4CCCCC = 0.19999999f) is compile-time
   `1.0f - 0.8f` [V] (0x1B4EF0, `LERP_K + ((1.0f - LERP_K) * ...)`).
10. **`t = c ? 0.0f : a / b;`** - the if/else form gets two padding nops after `div.s`
    before the join; the ternary does not (0x1B4EF0) [V].
11. **`if (a && b) out = X; else out = -1;`** - the ternary `out = (a && b) ? X : -1`
    materialises the `&&` into t0 first [V].
12. **Return type shows in the callee only:** `u16` adds `andi 0xFFFF` before `jr`; if the
    original has none the return type is `int` even if every caller stores a byte [V].
13. **Stack layout of locals: declared first = highest address** (0x1B4BD0: `pos` before
    a 0x50-byte struct puts pos at sp+0xA0) [V]. s-registers: declared first = higher
    s-register also holds with initialisers: `u32 size; u8 *p = ...;` gives p s2, size s3.
14. **Strength-reduced loop with a hoisted global base** = a local pointer in the source:
    ```c
    UBaseRec *rec = &D_004C7850[0][0x24E];
    for (i = 0x24E; i < 0x252; i++, rec++) { memcpy(rec, src, 0x2C); src += 0x2C; }
    ```
    `&D_004C7850[0][i]` in the call reloads the global every iteration [V].
15. **4-byte .bss variable addressed with lui/%lo** (not $gp), e.g. D_004C7850,
    D_004E2F70: declare it as an incomplete array `extern T *D_X[];` and use `[0]` [V].
16. `if (p && q->f && q->f != 0xFF)` - fine; `== 0x1C || == 0x24` as a value compiles to
    the branchy `xori/sltiu/bnez` form directly (0x2167F0) [V].

### VU0 inline asm (first attempts, 0x1B4BD0) [V unless marked]

- MWCC accepts GCC-style `__asm__ __volatile__("..." : outs : ins : clobbers)` with VU0
  macro instructions (`lqc2`, `vsub.xyzw`, `qmtc2.ni`, `vcallms`, `vsqrt` ...), `"r"` and
  `"f"` operands, `$8`-style registers, and multi-line string literals. CW-style
  `asm { lqc2 vf1, 0(a) }` also compiles.
- Operands are evaluated in **operand-list order** in GCC style (d, a, b), like the
  original; CW-style blocks evaluate the inline function's arguments right to left.
- CW-style blocks are **optimised** (sqc2 + lqc2 of the same address became `vmove`)
  unless `#pragma volatileasm on`.
- 16-byte struct copies come out as `lq/sq` only if the type is
  `typedef struct {...} __attribute__((aligned(16))) T;` (attribute *before* the name;
  after the name it is ignored). The original used an asm copy helper `lq $6 / sq $6`.
- **Peephole folds** `addiu rX, base, off` into the asm memory operand `0x0(%1)`
  (`lqc2 $vf1, 0x20($s0)`); the original keeps the address in a register.
  `#pragma peephole off` reproduces the original here but breaks 1-2 matched functions in
  every other unit, so it would have to be scoped to the function (is that what the
  original did? [I] unknown).
- **Unsolved:** MWCC puts a `nop` between `mfc1 $8, %2` and `qmtc2.ni $8, $vf2` inside the
  asm block; the original has none (seen in 0x1B4BD0 and 0x19A780). Tried: `.set
  noreorder/nomacro/noat/asm_nonvolatile` in the template, `#pragma nomacro on`,
  `-flag nomacro`, `"r"` instead of `"f"` operand (compiler emits its own mfc1, same nop).
  Compiler-generated `mfc1; nop; mult` elsewhere in the same original function *does*
  have the nop, so only asm blocks were exempt in the original.
- Pragmas present in mwccps2.exe (string table): `volatileasm`, `enable_vu0_registers`,
  `vu0_register_number`, `cse_hard_reg_vu0`, `cse_vector_type`, `usefloatacc`,
  `memoryrewrite`, `peephole`, `schedule`, `nomacro`, `warn_inlineasm`; `.set` options:
  `asm_volatile`, `asm_nonvolatile`, `reorder`, `noreorder`, `noat`, `nomacro`, `macro`,
  `push`, `pop`. Not tried yet: `enable_vu0_registers`, `cse_vector_type`,
  `.set asm_volatile`, function-level `asm` functions.

## 3. Structures and prototypes other units need

- **`include/sc_ubase.h` (new):** `UBaseRec` (0x2C bytes; +6 u8 read by ev_config),
  `D_004C7850` (record table, 73 functions in 32 units use it) and `D_004C784C` (loaded
  block), defined by sc_ubase.c (func_0019A730 loads BNS 0x26, table = block + 4).
- **EvConfig @0x58D360** (.bss, 0x330 bytes, global; layout in `src/ev_config.c`):
  `+0x24 EvData *data[0xB0]` (LINKDATA BNS 0x892 + i; block = `u32 num; u32 ofs[num]`),
  `+0x2E4 u32 loaded[6]`, `+0x2FC u32 bits2[6]`, `+0x314 int cur` (also read by
  tu_001DDC50), `+0x318 int`, `+0x320..0x327 u8`. Move to a header once tu_001DDC50 or
  tu_001E2F60 become C: they call `int func_00216A80(void)` / `func_00216AB0` (event
  0x28..0x41 / 0x42..0x5B).
- **Mode39C894** (0x39C894 prev/cur/next/req) is now declared in both StateInitialize.c
  and ev_config.c (identical) - should move to `include/types.h`. ev_config also writes
  `D_0039C890` (int just before it; may be part of the same block [I]).
- **file.c interface gaps** (each user declares them locally now):
  `u32 func_00102650(int arc, int idx)` (entry size), `void *func_00102D00(u32 size)`,
  `void *func_00102D80(u32 align, u32 size)`, `func_00102960`, and
  **func_00102930: file.c defines `int (void)`, but im_main calls it with a0 = 1 / 0**;
  the body passes a0 through to func_00100A00, so the real prototype is probably
  `int func_00102930(int)` [I]. Put them into linkdata.h and fix file.c.
- Library-like helpers: `func_00118BC0(void *p, u32 size)` = clear, `func_00118E30(dst,
  src, n)` = memcpy [I, from use].
- **BulletLerp** (0x14 bytes, `src/Bullet.c`): `s16 cur[4], tgt[4]; u8 f10, f11, len,
  time;` and **Bullet** object offsets 0x30..0xB8 (in `src/Bullet.c`). 0x1B4B40 clears the
  same 0x168 "used" bit as HorseInst - a shared model-instance type [I].

## 4. Name suggestions (not applied)

| address | suggestion | confidence |
| --- | --- | --- |
| 0x216810 / 0x216860 / 0x216890 | `Bits_Set(n, on, bits)` / `Bits_Test(n, bits)` / `Bits_Clear192(bits)` | high |
| 0x2173F0 / 0x217500 | `Ev_Load(i, wait, alt)` / `Ev_Free(i)` | medium |
| 0x2178D0 | `Ev_LoadToPool(idx, wait)` (64-aligned bump pool) | medium |
| 0x217710 / 0x217750 / 0x2177A0 / 0x217780 | `Work_Create(size)` / `Work_Destroy` / `Work_Reset` / `Work_Alloc16(size)` | medium |
| 0x2177D0 / 0x217860 / 0x217980 | `Pool_Create(size)` / `Pool_Destroy` / `Pool_Reset` | medium |
| 0x216E30 / 0x216FB0 | `Ev_Start(on, ev, sub)` / `Ev_Start2(...)` | medium |
| 0x217320 | `Ev_GetCurrentEntry()` | medium |
| 0x216D40 / 0x216DB0 | `EvConfig_Init` / `EvConfig_Exit` | medium |
| 0x1B4EF0 | `Lerp_Update(l, out, outb, linear, scale)` | high (behaviour) |
| 0x1B4A30 | `Bullet_Release` | medium |
| 0x0019A730 / 0x0019A710 | `UBase_Load` / `UBase_Free` | high |
| 0x0019A630 / 0x0019A6A0 | `UBase_RestoreRecords(src)` / `UBase_SaveRecords(dst)` | medium |
| 0x0019A780 | `FindFreeSpotNear(obj, dir, x, z)` | medium |
| 0x223270 / 0x223340 | `ImMain_Init(idx)` / `ImMain_Exit` | low |

## 5. Guide and tooling defects (ranked by cost)

1. **No VU0 inline-asm guidance** (~20 runs, 0 matches: 0x1B4BD0, 0x19A780). The guide
   only says m2c cannot show VU0 ops. Fix: add the section 2 findings to the guide and
   give one agent a focused research task on the two blockers (asm hazard nop, peephole
   folding into asm operands): try `enable_vu0_registers`, `cse_vector_type`,
   `.set asm_volatile`, function-level `asm` functions, `#pragma peephole` push/pop per
   function, and check libvu0-style headers. Until solved, skip functions with
   `lqc2/qmtc2/vcallms`.
2. **Interprocedural register knowledge of static functions is undocumented** (cost 1 run
   because the "a0 not reloaded" pattern was recognisable; easily many runs otherwise).
   Fix: add idiom 2 to the guide section 6.
3. **Member-offset folding works both ways** (2-3 runs). The guide's link-error advice
   ("use the containing symbol plus an offset") does not warn that using a struct changes
   `%lo` folding for `&S.arr[i]`. Fix: add idiom 6 next to pilot 12.
4. **`rodata_range.py` lists `D_X.NON_MATCHING` aliases as `INCLUDE  used by -` items**
   (every unit, every symbol). Per the legend `INCLUDE` means "needs an INCLUDE_RODATA
   line", which made me stop and check each time. Fix: skip symbols ending in
   `.NON_MATCHING`.
5. **funcasm.py has no compact view** (token cost). For 47 small functions I used a sed
   wrapper (`scratch_batch3/cf.sh`: address + instruction only, nops dropped) - about
   half the tokens. Fix: `funcasm.py --compact` (and accept several addresses).
6. **mwcc_try.py instruction counts and scores are confusing:** "orig N insns" changes
   between variants of the same function (0x1B4BD0: 103 / 96 / 92; 0x216AE0: 16 / 19) and
   scores go negative (`-13.3%`). Fix: print the real original size/4 and a clamped score
   (or "aligned N" explicitly).
7. **4-byte .bss variables addressed absolutely** (D_004C7850, D_004E2F70, D_0039C890):
   the guide says objects <= 8 bytes are gp-relative, but not what to do when the
   original uses lui for one. Fix: add idiom 15 (incomplete array + `[0]`).
8. **Shared declarations without owner headers:** file.c's helpers (section 3) are
   re-declared in each unit, already with one conflicting prototype (func_00102930).
   Fix: put file.c's whole interface in linkdata.h now.
9. configure.py prints `Rodata segment 'rodata_00376E80' may belong to the text segment
   'sc_ubase'` when a unit becomes C - harmless splat noise, not mentioned in the guide.
10. m2c.py: the unsigned conversions come out as the raw branchy sequence
    (`x >= 0 ? (f32)x : 2.0f * (f32)((x >> 1) | (x & 1))`); a note in the guide ("this is
    just `(f32)unsigned`") would save a reader a minute.

What worked well: the procedure itself (units.csv -> configure -> INCLUDE_ASM -> replace
-> `--data` -> ninja) had no blocking errors; `ninja` re-running configure.py on a
units.csv change; `--data` catching literal/jump-table placement; `rodata_range.py`
ranges were right first time for all three units; scratch files with several variants
sharing one address (most fixes here came from one 4-6-variant run).

## 6. Throughput

59 functions / 7,104 bytes matched in one session (plus 3 nonmatching attempts). Where
the effort went (harness runs): ev_config 47 functions ~35 runs; VU0 research ~20 runs
(0 matches); 0x223270 7 runs; 0x1B4B70 6 runs (failed, register only); 0x19A780 5 runs
(failed); the rest 1-3 runs each. Without the VU0 detours, plain integer units like
ev_config go at roughly 1.3 functions per run.
