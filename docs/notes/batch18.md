# Batch 18 - im_manager promoted; 0x224AC0, 0x153770, 0x15C240 (in the real build)

[V] = verified (harness / full build), [I] = inference. Runs = compile-compare runs for that
function (a `--variants` run counts as one; a re-run only to view a diff counts too).

## Job A - `staging/im_manager.c` promoted into `src/im_manager.c` [V]

- The staging file replaced `src/im_manager.c` (which held only 0x2236C0 and 0x228290 as C;
  both are in the staging file unchanged, 0x228290 now with `Im *`). 0x223EB0 and 0x224AC0
  went back in as `INCLUDE_ASM` lines in address order; the 0x223EB0 attempt moved to
  `nonmatching/im_manager/func_00223EB0.c` (a `--variants` file for the real unit, re-run line
  at its top: still 90.4 %, 20 bad); the batch-16 structure note sat above 0x224AC0's line
  until 0x224AC0 matched in Job B. `staging/im_manager.c` deleted.
- Harness 79/79, exit 0, data OK; full build OK; `ninja progress` after Job A:
  **6.506 % (144,112 / 2,215,120 bytes; 648 / 4974 functions)**, im_manager 79/81, 27,168 B.
- **Static callee called from asm of the same unit** works: func_002236C0 (static, called by
  C 0x2254F0 and by the asm 0x223EB0) and func_002246A0 (static, called by C 0x225BF0 and the
  then-asm 0x224AC0). In `build/src/im_manager.c.o` both are local (`t`) symbols and the asm
  functions' `R_MIPS_26` relocations point at those local symbols (4 each); link and sha1 OK.
  No fix needed.
- **Rodata range** `0x37BE30-0x37BEA0` in `config/units.csv` (jump table 0x60 of 0x228730 +
  "im_manager.c" 0xD bytes at 0x37BE90, padded to the 16-byte boundary as HorseModel's literal;
  `rodata_range.py` printed the same range, both items `ok`). Full build OK at the first try.
- **`__fixunssfdi`**: compiled from C, 0x2254F0 calls `__fixunssfdi` (MWCC's own name for float
  -> u64); the first full build failed with `undefined reference to '__fixunssfdi'`. Fix:
  `__fixunssfdi = 0x124A58; // type:func` in `config/symbol_addrs.txt` (the libgcc function,
  was func_00124A58; splat now names it in the asm too) and `u64 __fixunssfdi(f32 x);` with a
  comment in `include/types.h`. A declaration under the address name `func_00124A58` could not
  work: nothing would define `__fixunssfdi` for the linker without a config/linker change.
- **Header moves** (then `mwcc_try --data` on every `src/*.c` and `staging/StateConfig.c`
  read-only: all clean):
  - new `include/im_manager.h`: the manager struct `Im` (tag `struct Im`; `struct ImRec *f88`,
    `struct ImKey *f90`) and the 9 functions `im_main.c` calls (func_00229070 / 9120 / 91C0 /
    9230 / 9260 / 92F0, func_0022A880 / A980 / A9D0). `im_main.c` now uses `extern Im
    D_00597AB0;` (its `Big_597ab0` with `flags` / `f38` / `f3C` / `f7C` is gone; same offsets)
    and `int func_002233D0(f32 dt)` passes `dt` through to `func_00229260(Im *, f32)` (the asm
    leaves f12 untouched: pass-through parameter; still MATCH). `Rec` / `ImKey` stay in the unit
    as `typedef struct ImRec {...} Rec;` / `typedef struct ImKey {...} ImKey;`.
  - `include/SeManager.h`: `extern int D_0039C678;`, `func_00244110`, `func_00244260`,
    `func_00244840` (the last was called without a prototype); the extern left `SeManager.c`.
  - `include/types.h`: `func_00104F90`, `func_001051D0`, `func_00105310`, `func_00105C70`,
    `func_00105D10` (removed from `SceneLoading.c`, and `func_001051D0` from `RelayCamera.c`).
  - `include/vu0.h` (end): `fabs_bits` (the 5-instruction `$t1/$t2` fabs, now with `\n`
    escapes - the staging copy had raw newlines inside the string literals).
  - Unit-private, kept in `im_manager.c`: `Rec`, `ImKey`, `ImIVec`, `ImAnim`, `ImAnimHdr`,
    `Mgr`/`Scr` aliases, `rec_*`, `scr_*`, `im_xyz*`, `GS_ST`, `rnd`, `near1`.
- Nothing failed to carry over.

## Job B - capped (4), 3 attempted, 3 MATCH [V]

| addr | unit | size | result | runs |
| --- | --- | --- | --- | --- |
| 0x224AC0 | im_manager | 0x9C0 (VU0) | MATCH | 5 |
| 0x153770 | tu_00151020 | 0x3E0 (VU0) | MATCH | 2 |
| 0x15C240 | tu_00151020 | 0x400 | MATCH | 4 |
| 0x151C00 | tu_00151020 | 0x480 | not attempted (stopped for context length) | 0 |

- 4,512 bytes in 11 runs -> **~410 bytes per run** (plus 3 whole-unit `--data` checks).
- Final: full build OK, **6.710 % (148,624 / 2,215,120 bytes; 651 / 4974 functions)**.
- func_00224840 / func_00223760 stay global: 0x224AC0 matched with them global (it reloads
  everything after both calls). func_002246A0 is now called only from C.
- New fields: tu_00151020 `Atk.f07` (s8) and `Atk.f22` (s16); types.h `Mov.f38` (`Act *`, next
  action, was `pad38[4]`; all units re-checked clean).

## New idioms (not in decomp_guide.md before this batch)

1. **The game's MIN as ONE assignment fixes callee-saved FPR colouring**: `ub = ua + du; ub =
   (wm1 > ub) ? ub : wm1;` gave the right instructions but f20-f23 rotated (90 %);
   `ub = SL_MIN((f32)(tex->w - 1), ua + du);` with `#define SL_MIN(a, b) ((a) > (b) ? (b) : (a))`
   gave the original registers (96.6 %) (0x224AC0).
2. **Independent float statements: permute them** - the last 31 bad of 0x224AC0 were schedule
   only; of 24 orders of `va = ...; ua = ...; du = ...; dv = ...;` exactly one matched
   (`du, dv, ua, va`), the others 95-97 % (one `--variants` run).
3. **`s16` field minus an `int`**: `o->f1B8 -= k;` sign-extends k (`dsll32/dsra32 16`) before the
   `subu`; `o->f1B8 = o->f1B8 - k;` gives the plain `lh; subu; sh` (0x153770).
4. **`lhu` of an `s16` field in a test**: `(u16)o->f194` inside `return o->f157 || (u16)o->f194;`
   (the field stays `s16` in types.h) (0x153770).
5. **MWCC's CSE is lexical on the base**: `Atk *t = o->m.f30->f14;` let MWCC reuse that load for
   every later `o->m.f30` (75 %); `Mov *mv = &o->m; Atk *t = mv->f30->f14;` keeps the later
   `o->m.f30` reloads (`lw 0x210(s1)`) and `mv->f30` reads (`lw 0x30(s0)`) apart (0x15C240).
6. **`addiu s0, s1, 0x1E0` again in a tail** (s0 already held it) = an inline helper with its own
   `Mov *mv = &o->m;` (and `o->m.f38` reads through o): `act_queued(o)` in 0x15C240.
7. **One stack slot per inlined copy of a flag local**: four `int f; ... func(o, &f, m)` copies at
   sp+0x3C/38/34/30 = the local lives in an inline helper (`act_go` / `act_go2`), as batch 16
   idiom 2 for vectors.

## What remains

- im_manager: 80 / 81 (29,664 / 30,416 B). Only 0x223EB0 (parked 90.4 %, `max.s`/`min.s` pair
  sharing one output register; `nonmatching/im_manager/func_00223EB0.c`).
- tu_00151020: 55 / 72 (18,480 / 60,240 B). Asm: 0x151C00 0x480 (next), 0x156450 0x6A0,
  0x15DF70 0xA60, 0x15AEF0 0x1350; VU0: 0x155830 0x530, 0x159340 0x600, 0x152DA0 0x680,
  0x15EE50 0xD20, 0x156EB0 0xD40, 0x154380 0x1290, 0x159A80 0x1470, 0x15C640 0x1930; parked
  (nonmatching/tu_00151020): 0x152B30, 0x156AF0, 0x1589F0, 0x159190, 0x15EB70.
