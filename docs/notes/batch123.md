# Batch 123 (real build): tu_001F6F20's staging group merged, tu_001DDC50's remainder

Queue item 123.

## Summary

- **Item 1 (merge)**: the 39 matching staging functions of tu_001F6F20 (batch 124, 0x1FE0
  bytes) are in `src/tu_001F6F20.c`; 40 of its 45 functions are C now. sha1 OK at the first
  build; progress 29.745% -> 30.113% (1903 -> 1942 functions). The `.rodata` range is
  0x37B480-0x37B7B0 with INCLUDE_RODATA lines (no fallback needed, see below).
  `staging/tu_001F6F20.c` deleted, the two parked files moved to `nonmatching/tu_001F6F20/`
  (99.0% / 95.2% as before). Guide §6 got the batch 124 idioms, §5 the INCLUDE_RODATA rule.
- **Item 2 (tu_001DDC50)**: all 11 functions C (10 new, 0xC70 bytes), every one MATCH; 30.254%.
  Eighteen declarations moved to their owners' headers.
- **Item 3**: func_001F8220 (0x360, 4 runs), func_001F7160 (0x440, 3 runs) and func_001F75A0
  (0x5A0, 5 runs) MATCH; tu_001F6F20 is **43 / 45** C (the two parked ones left). One more run
  on the parked func_001F6F20 (address spellings): no change.
- In all: **52 functions** added to the build (39 merged + 10 + 3; 0x1FE0 + 0xC70 + 0xD40 =
  14,736 bytes), 0 newly parked. sha1 OK; progress 29.745% -> **30.407%** (1903 -> 1955
  functions).

## Item 1: the merge

Script `scratch_b123/merge.py` (scratch is not tracked; what it does): takes the staging file
whole, replaces each `/* func_X: asm ... */` placeholder by the function's `INCLUDE_ASM` line
(the two parked ones keep a one-line comment pointing at `nonmatching/tu_001F6F20/`), puts the
ten `INCLUDE_RODATA` lines of func_001F8220's tables directly above its `INCLUDE_ASM` line and
one `INCLUDE_RODATA` line above each of func_001F8DA0 / 8E60 / 8F10, and inserts src's own
func_001F90B0 block (batch 10) between func_001F9030 and func_001F9120. The function order was
compared with the old skeleton's `INCLUDE_ASM` list (identical).

**The three C-only tables D_0037B690 / 6E0 / 700.** mwccgap replaces an `INCLUDE_RODATA` line by
`const unsigned char D_X[size] = {0, ...};` before MWCC compiles the file, so the staging
file's `extern int D_0037B690[17];` would conflict with it. The externs are now `extern const u8
D_0037B690[];` and the three reads go through `T1F6_IDS(t)` = `((const int *)(t))`. Harness
40/40 MATCH with `--data` OK, then configure (splat wrote `D_0037B5B8.s` ... `D_0037B700.s`
into `asm/nonmatchings/tu_001F6F20/` by itself) and `ninja`: sha1 OK at the first build. So the
fallback of the queue item (keep 8DA0 / 8E60 / 8F10 asm) was not needed.

Checks: `mwcc_try.py src/tu_001F6F20.c --data` 40/40; `ninja` OK; `ninja progress` tu_001F6F20
40/45 (8,272 / 12,816 bytes); `rodata_range.py tu_001F6F20` = the units.csv column;
`tools/check_parked.sh` 103 files OK (the two moved ones 99.0% / 95.2%, as their headers).

Row: `tu_001F6F20,c,0x1F6F20-0x1FA130,0x37B480-0x37B7B0,,` (was rodata 0x37B710-0x37B750).
No boundary change (batch 124 checked it).

## Item 2: tu_001DDC50 - all 11 functions C

The unit was 1 of 11 C (func_001DE880, batch 12); now **11 / 11** (10 new, 0xC70 bytes). All
ten drafted in one file, first compile 6 / 11; the other four in one `--variants` run each
(7 compile runs in all, the large func_001DE0A0 in 3). Progress after item 2: 30.254% (1952
functions).

| address | size | runs | what made it match |
|---|---|---|---|
| 0x1DDC50 | 0x100 | 2 | the clear of the play list through a record pointer (`TdcEv *e = &D_00582340[k]; e->f20 = 0; e->f64 = 0;`); written as two `D_00582340[k].fXX = 0` it computes two addresses |
| 0x1DDD50 | 0x210 | 2 | the side record's f4C through a cast view `((TdcSide *)D_00581DA0)[k].f4C = tdc_next();` (keeps `sw 0x4C(v1)`; the direct member folds 0x4C into %lo, a pointer local moves the address computation) - 9 variants, only cast / cast matched |
| 0x1DDF60 | 0x140 | 1 | `int two = D_0058D678[0] != EV_NUM;` before the first call (`xori; sltu s0`) |
| 0x1DE0A0 | 0x460 | 3 | pad 1's test byte through a pointer formed at the top: `u8 *b1 = &D_0043FBEC.f18;` and an inline `tdc_pad1_trig(b1)` (f19 / trig stay direct) - the original keeps `&D_0043FC04` in s0 across four calls; padn_trig(4) / pad1_trig do not |
| 0x1DE500 / 0x1DE570 / 0x1DE600 / 0x1DE860 | 0x70 / 0x90 / 0x40 / 0x20 | 1 | first draft |
| 0x1DE640 | 0x140 | 2 | `30.0f < D_0039C5A8` (`c.lt.s 30, x; bc1f`; `x > 30.0f` gives `c.le.s; bc1t`) and `D_0039C5AC += dt; D_0039C5A8 += dt;` in that order (the original's registers; it still stores A8 first) |
| 0x1DE780 | 0xE0 | 2 | the effect record's flag store through a cast view (`TDC_FX->f38 |= 8`, TdcFx = a view of D_00581C80): the store kills MWCC's knowledge of the mode block, so the mode words are loaded after it as in the original; with `extern u32 D_00581CB8[]` the cur / next loads were hoisted to the top (44%). The mode block itself stays direct (a cast view of it: 26%) |

**The unit's side pattern** (`TDC_SIDE(k)` = `D_0058D685[0] = k, D_0039C5C0 = k`, then the
tu_001DEA00 function on `&D_00581DA0[k]`, the second side only when ev_config's second event
D_0058D678 is not EV_NUM 0xB0): five of the functions. The mode helpers are StateBattle.c's
mode_req / mode_step copied as `tdc_mode_req` / `tdc_mode_step` (a third copy - see "For the
next review").

**Header moves** (each prototype went to the owner's header; every unit and parked score
unchanged: `harness_all.py` 72 units bad 0, `check_parked.sh` 103 files, output identical
before / after):
- `ev_config.h`: `int func_00216A80 / 0x216AB0 / 0x216AE0 / 0x216B30(void)`, `void
  func_00216DE0 / 0x2177A0(void)` (ev_config.c dropped its forward `func_002177A0`).
- `SeManager.h`: `int func_00244140(int a, int b)`, `void func_00244E70(void)`.
- `ObjAction.h`: `void func_002BB9E0 / 0x2BBB60(void)` (ObjAction.c dropped its forward
  `func_002BBB60`).
- `MotionManager.h`: `void func_00179BE0(void)`.
- `StgAmbient.h`: `void func_002213B0 / 0x221860(int c, int sel)`.
- `StateBattle.h`: `void func_001D9150 / 0x1DA950(void)` (StateBattle.c dropped its forward
  `func_001DA950`).
- `types.h` (owners asm): `extern int D_0039C5C0;` (from ev_config.c), `void
  func_00343530(f32 t)` (from StateBattle.c), `void func_00343660(void)` (from StgAmbient.c).
- Unit-local (only this C unit): func_001020B0 (tu_00100DE0_gs_dma), the seven tu_001DEA00
  functions (typed with this unit's TdcSide / TdcEv), the ev_config labels D_0058D674 /
  D_0058D678 / D_0058D685 (ev_config.c reads them as members of its own `EvConfig
  D_0058D360`; different symbols, as StateShop.c's D_005EC7C8).

**Data**: no `.rodata`; `.sbss` 0x39C5A0-0x39C5B0 and `.bss` 0x581C80-0x581E60 stay externs.
D_00582340 (the 0x174-byte play lists, `TdcEv`) belongs to another unit (tu_001DEA00 /
tu_001E2F60 / tu_0027B5C0 use it).

**Unit boundary**: no change - no function needed one of tu_001DD9B0's or tu_001DE8B0's
functions as static C; the unit's `.sbss` / `.bss` are used by its own functions only.

## Item 3: tu_001F6F20's last three large functions

All three MATCH; written from the asm as one template each (`tools/gen_variants.py`), the run
counts are compile runs (`--variants`).

| address | size | runs | what made it match |
|---|---|---|---|
| 0x1F8220 | 0x360 | 4 | the ten tables as `extern const u8 D_X[];` (INCLUDE_RODATA lines above the function), picked by a switch over `t1f6_stg_a()`; locals declared i, k, a, b (s-registers); the 8-byte row copied as eight byte stores through `u8 *p` / `const u8 *q`; the pair read member by member; the first distance test `<= 5`, the second `< 6`; `n = 2;` first in cases 5 and 6 |
| 0x1F7160 | 0x440 | 3 | the first draft had every instruction right and only the stack slots wrong (frame 0x70 for 0x80): the 3 / 4 path's copy of f38 is a declared block local `{ T1F6XZ p = a->f38; ... }` (above `f32 r[3]`), the other path a by-value inline (its temp below); the type byte in a u8 block local `k = a->f7D` |
| 0x1F75A0 | 0x5A0 | 5 | `u8 kind = a->f7B; u16 n; ... n = kind;` with both kind tests on n and the 3 / 4 / other limit as an if chain rewriting n (s0 shared by the kind copy, n and lim as in the original); func_001F90B0's parameter made u8 (no `andi` at the calls; func_001F90B0 still MATCH with `switch (x)`); the f08 test through an inline returning T1F6Bool (`sltu`); the end as `if (d > lim && dist > rr * rr) return 0;` with one `return 1` after the if / else |

Unit changes: T1F6E got `u32 f08` (0x08); `f32 func_0018C890(T1F6XZ *a, T1F6XZ *b);` as a local
prototype (tu_0018C480.c's own type V2 is local there, as tu_00236970.c does); the asm
func_001F6F20 got a prototype in the unit's own list; inlines `t1f6_c5000v` / `t1f6_c5000p` (the
5000-unit cell of a position, by value / by pointer) and `t1f6_e08`.

Checks after item 3: `mwcc_try.py src/tu_001F6F20.c --data` 43 / 43; the two parked files
99.0% / 95.2% (unchanged); `ninja` sha1 OK; `ninja progress` 30.407% (673,552 / 2,215,120
bytes; 1955 / 4974 functions), tu_001F6F20 43 / 45 (11,664 / 12,816 bytes), tu_001DDC50 11 / 11.

The parked func_001F6F20 (one addu operand order) got one more run: the second entry address as
`b->f14 + D_004E5BE0.e`, `D_004E5BE0.e + b->f14` and two byte-offset sums - 99.0% / 98.0%, no
change (its header has the line).

## Guide

§5: "INCLUDE_RODATA for a table the C reads". §6: the batch 124 block (tu_001F6F20 staging) and a
new block "tu_001F6F20's last three and tu_001DDC50 (batch 123)" - by-value temp vs declared
block local stack order, a u8 kind copied into a u16 limit, a callee's u8 parameter and the
`andi` at the call, a materialised `!= 0` through an enum-returning inline, one shared `return 1`
after if / else, ten .rodata tables with a byte-by-byte row copy, `<= 5` vs `< 6`, the cast-view
store that forces reloads, the cast-view record member store, a record pointer for two clears, a
pad byte address kept in s0, `30.0f < x`.

## What remains

- tu_001F6F20: func_001F6F20 (parked 99.0%, one addu operand order, 9 runs) and func_001F8580
  (parked 95.2%, the CSE of the test load) - both in `nonmatching/tu_001F6F20/`.
- tu_001DDC50: nothing (11 / 11).

## For the next review

- StateBattle.c's mode_req / mode_step now have a third copy (tu_001DDC50's tdc_mode_req /
  tdc_mode_step): a shared inline in a header (types.h or StateBattle.h) would remove the copies.
- `rodata_range.py` lists an extern both as "keep it an extern" and as "ok" in range when the
  table is read by the C and has an INCLUDE_RODATA line (tu_001F6F20's D_0037B690 / 6E0 / 700):
  the merge worked, but the tool's wording could be clearer for this case.
- INCLUDE_RODATA plus a C-read `extern const u8 D_X[]` (and a cast at the read) is a working
  pattern for tables inside a unit's `.rodata` range; it saved the fallback (keeping three
  functions asm).
- func_0018C890 (tu_0018C480.c, `float (V2 *, V2 *)`) is declared locally in two C units with two
  local types; a header line would need a shared 2-float type.
