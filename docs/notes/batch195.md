# Batch 195 (real build): promote tu_00327170, tu_0016B1C0 and tu_001652F0, then their large functions

## Summary

- **Step 1: three units promoted** from batch 196's staging files, as the file map's rows (the
  main session's decision under queue item 195): +23 functions (tu_00327170 11 of 17,
  tu_0016B1C0 7 of 7 - a complete C file, tu_001652F0 5 of 10). Progress 52.263% -> **52.509%
  (3394 functions, 116 C units)**, sha1 OK.
  - `config/units.csv`: `tu_001652F0,c,0x1652F0-0x167600,,,` (before tu_00167600),
    `tu_0016B1C0,c,0x16B1C0-0x16B6D0,,,` (after tu_00167600), `tu_00327170,c,0x327170-0x329680,
    0x398E70-0x398E9C,,` (between SceneMugenSel and tu_00329680).
  - `tools/promote.py` for each, `--data` 11/11 (+ the jump table), 7/7, 5/5.
  - **The first build was 16 bytes short**: with the staging notes' range 0x398E70-0x398EA0 the
    C object gives jtbl_00398E70 as 0x2C bytes, but splat's label (and the original) runs to
    0x398EA0 over a zero word that no code reads (`refs.py` / grep of `asm/`: no user of
    0x398E9C). tu_00329680's `"%s"` (4-aligned) then moved from 0x398EA0 to 0x398E9C and its jump
    table from 0x398EB0 to 0x398EA0. Fix: the range ends where the C's last item ends,
    **0x398E70-0x398E9C**; configure makes the zero word the asm gap chunk `rodata_00398E9C` -
    sha1 OK, no C change. The same shape as ObjAction's D_0038E37C (guide §5). A map scan
    (`build/SLUS_214.62.map`) found no short C literal at a 4-mod-8 address anywhere else, and
    batch 164's `""` after a 0x2C jump table may be the same zero word seen from the literal's
    side; written into guide §6 as a check for "16 bytes short after a promotion".
  - The four parked files moved to `nonmatching/tu_00327170/` and `nonmatching/tu_001652F0/`
    (Re-run lines now point at `src/`); `tools/check_parked.sh`: 93.3 / 96.9 / 77.8 / 72.4%, as
    in batch 196 (func_003283A0's header also names its earlier 94.4% with another declaration).
  - `tools/static_scan.py tu_00327170 tu_0016B1C0 tu_001652F0`: no candidates (every C function
    has a caller in another unit or in the scene table).
  - Shared declarations (the queue: shared if nothing gets worse) - **types.h**:
    - Chara: `u8 pad1BB; u8 f1BC; u8 pad1BD[...]` (0x1BC the musou fraction in sixteenths).
      tu_0016B1C0.c's union T16BCh is gone; func_0016B370 takes `Chara *o` and writes
      `o->f1BC` (batch 196 had checked this with a header copy: same code - 7/7 MATCH).
    - `int func_0016B260(Chara *o);` (was local in ItemModel.c, StateBattle.c, tu_00161620.c,
      tu_001652F0.c).
    - `int func_0016B370(Chara *o, f32 f);` (was a local `void` in tu_00151020.c,
      tu_00167600.c, tu_001D5740.c and the four parked nonmatching/tu_00151020/func_00152B30.c,
      0x156AF0, 0x159190, 0x15EB70; the callers ignore the result - no code change).
    - func_0016B230's comment no longer says asm.
    - `tools/harness_all.py`: 116 units, 0 bad; `tools/check_parked.sh`: 192 OK, every score
      equal to its header (the known exceptions: Stage's two standalone MATCH files, im_manager's
      header without a score, func_003283A0 above); ninja sha1 OK, progress unchanged.
  - Left as they are (separate files, no conflict): Bullet.c's `extern void
    func_0016B1C0(void *, Bullet *)` (the definition takes `Chara *, T16BBul *`, a view of
    Bullet) and tu_00327170.c's `extern T327Game D_005BE140` against sugoroku.h's type (the unit
    does not include sugoroku.h).
  - Guide §6: "tu_00327170 ..., tu_0016B1C0 ... and tu_001652F0 ... promoted" (batch 196's
    idioms and the zero-word rule); the headers table's types.h row.
  - The staging files `staging/tu_00327170.c`, `staging/tu_0016B1C0.c`, `staging/tu_001652F0.c`
    are deleted.

- **Step 2 (the large functions batch 196 left), part 1:**
  - **func_00165DC0 (tu_001652F0, 0x4C0 FPU) MATCH** in 11 runs (+ one pragma sweep that showed
    the lead): a character's frame step (the musou gauge's frame func_0016B830, the troop refill
    of the unit record, the last attacker forgotten, the countdown 0x176, the fade 0x12C / 0x12E
    and its alpha 0x14D). The unit's T165Ch view gained `u16 f12C, f12E` and `f176` is `u16`
    (lhu); T165E80 / T165Obj / T165E (the troops of the unit record) and four prototypes added;
    the unit now includes macros.h. Global (MotionManager.c's asm func_00177CB0 calls it).
    What decided it:
    - the troop test `(u8)(s->f2 < MIN(s->f0 / 4, 50)) && !(o->x.f138 & 7)`: the original
      computes the compare as a value (`slt v0` + `beqz v0` after the MIN's join); plain `a < b`
      duplicates the `slt at` into both arms of the MIN (98.0%). The pragma sweep found
      `opt_arithtransformation off` with `(a < b) != 0`; the `(u8)` cast does the same in
      plain C;
    - the clamp `v = (128.0f > v) ? v : 128.0f;` (`c.le.s 128, v` + `bc1t` to the 128 arm;
      MIN gives `c.lt.s v, 128` + `bc1f`) and one float `v` for both arms, converted at the join
      (`t = v;` - the original's first arm ends `b join+4; trunc.w.s` = the join's first
      instruction in the delay slot);
    - `if (o->x.f12E > o->x.f12C) o->x.f12C++;` (f12E loaded first);
    - u16 fields convert to float through the unsigned path by themselves (no `(u32)` needed).
  - **func_00327EA0 (tu_00327170, 0x500) PARKED 98.4%** after 12 runs + the pragma sweep
    (`nonmatching/tu_00327170/func_00327EA0.c`): phase 3, the set-up panel. Registers only: in
    the back path the constant 5 and the reloaded index D_0039C7D2 are in t3 / t2, the
    original t2 / t3. T327Game gained `u8 f3140` (D_005C1280, the panel's second option).
    Lessons (in the parked file's header):
    - a clamp `(x > K) ? K : x` (not MIN, not an if): the K arm is empty because the result is
      coalesced with a register that already holds K (here the switch's case constant 1);
    - **two arms that both end by falling to the function's `return 3`, the first one compiled
      as `b epilogue; li v0, 3` and the second as `b L_return3; nop`**: neither has an explicit
      `return` - the delay-slot filler took the first one's target instruction only. An
      explicit `return 3` in the first arm gave the filled form to the second arm too.
- **Step 2, part 2:**
  - **func_00165450 (tu_001652F0, 0x560) MATCH** in 3 runs: a character's set-up (kind,
    motion set, the side / level bytes, the state reset, the size class, the colour f60). The
    unit gained views of MotionManager.c's records (T165Set, the motion set at 0x40 with its
    loaded bit `b10_0`), ModelManager.c's resources and parameter records (T165Res / T165Prm),
    the colour tables D_00362F10 / F50 / F90 / FD0 (`QVec [4]` each: the lui of each is its own
    symbol, one `[4][4]` array gave `inconsistent`), `f1BB` in the x-view and T165Obj's officer
    pointer f10 / flags fB8. Its prototype is now `int func_00165450(T165Ch *o, ...)` in the
    unit (tu_00151020's local `void (Chara *, ...)` copies are untouched: other units).
    What decided it:
    - the resource search test `if ((D_0051F8A0[i].f4 != 0) ^ 1) continue;` - the original's
      `sltu v0, zero, v0; xori v0, 1; bnez`. `!x`, `!(u8)(x != 0)`, `(u8)!(...)` and a bool
      inline all give `xor v0, v0, zero; sltiu v0, 1` (98.8%): **`sltu; xori 1` = `(x != 0) ^ 1`**;
    - the colour copies as `vu0CopyVector(&o->c.f60, &D_00362F50[o->c.f14E % 4])` (`lq a2` /
      `sq a2` through the address; a struct assignment gives `lq v0` and no `addiu` of the
      destination: 89.5%);
    - the default colour arm first: `if (f1BA <= 3 || f118 >= 0x3C || !h) default; else by kind`
      (the other sense: 94-96%), the size clamp `(f1BA < 3) ? f1BA : 3` after a plain store.
  - **func_00327840 (tu_00327170, 0x570) MATCH** in 3 runs: phase 1, the character picks (see
    the comment above it). T327Ps gained `f591` (D_005C1821), the unit a view of SceneCharaSel.c's
    work block (T327Cs, `CSW.list[CSW.cur]`). What decided it:
    - the cursor's character as a member of a struct global: outside the loop the address folds
      into `%lo(D_005C1CDC)` (the same code as extern arrays), in the found-loop the hoisted
      load is `D_005C1B00 + cur` with `0x1DC` in the `lbu`, which only the struct gives;
    - the set-up end `PS.f590 = D_0039C7D2; PS.f591 = 0; PS.f589 = 0;` (the store order moves
      the first `sb` between the three `lui`s; four other orders: 98.6-99.7%);
    - the start condition `(trig & 0x20) && D_0039C7D1 > D_0039C7D2` (the `slt` operands follow
      the load order: `D_0039C7D2 < D_0039C7D1` swapped them);
    - the pad loop, the back path's natural order (stores through the old index, then `--`, then
      the store through the reloaded one) and `GC->pl[D_0039C7D2].f04 = func_003277D0(0x40);
      D_0039C7D2++;` all as written first.
- **Step 2, part 3:**
  - **func_00328850 (tu_00327170, 0x680) MATCH** in 11 runs: phase 6, the stage choice and its
    option (see the comment above it). T327Ps gained `f594` / `f595` (D_005C1824 / 1825), the
    unit the struct-typed extern `T327N D_0039C2A8` (the eight option counts in .sdata, still asm
    data). What decided it:
    - the first pad as types.h's `pad_trig()` / `pad_rep()` (`%lo(D_0043FA65)` loads);
      `padn_*(0)` computes the record address once (`addiu D_0043FA00; lbu 0x65`);
    - **the two byte-pair copies of the count table**: `T327N n = D_0039C2A8;` (`ld / sd`, the
      struct-typed extern), then `*(T327N *)a = n;` and later `*(T327N *)b = n;` into `u8 a[8]`,
      `u8 b[8]` (declared before n: their slots lie above it). A struct local copied from
      `*(T327N *)n.v`, an inline with a by-value parameter, a struct-returning inline - all go
      through one temporary (byte-pair into it, then `ld / sd` into each copy) and the second
      copy reuses it (91%); an initialised local array copies from an anonymous template
      (95.9%);
    - PS.f595 read once into a local after the first copy (`c = PS.f595`): the cast store into
      b otherwise forces a reload of it (94.5%);
    - up: `x = old - 1; if (x < 4) x = 4;` in an `old >= 4` arm first (MAX: other branches);
      down: `MIN(old + 1, 3)` / `MIN(old + 1, 7)`; left / right `(old + 4) % 8`.
  - **func_003271F0 (tu_00327170, 0x5E0) PARKED 90.2%** after 12 runs + the pragma sweep
    (`nonmatching/tu_00327170/func_003271F0.c`): phase 0, the player count. One reload: the
    original reads D_0039C7D1 again (`lbu a3`) for the guard of the unrolled first loop's
    remainder; MWCC here keeps the stored value (`andi a3, a3, 0xFF`) and every register of the
    unrolled body moves by one. Tried (see the file's header): eleven spellings of the store and
    the loop, the loops as an inline, the cast view in either loop, the byte defined in the file.
    T327Ps gained `f586` (T327Bits, D_005C1816), T327Pl `f2C` (T327Bits at 0x2E74; T327Bits now
    comes before T327Ps).

## Per-function table (step 2)

| Function | Unit | Size | Runs | Result | What decided it |
|---|---|---|---|---|---|
| func_00165DC0 | tu_001652F0 | 0x4C0 FPU | 11 + sweep | MATCH | `(u8)(a < b)` compare kept as a value; `v = (128.0f > v) ? v : 128.0f` |
| func_00327EA0 | tu_00327170 | 0x500 | 12 + sweep | parked 98.4% | registers: the constant 5 / reloaded index in t3 / t2 |
| func_00165450 | tu_001652F0 | 0x560 | 3 | MATCH | `(x != 0) ^ 1` + continue; colours as vu0CopyVector |
| func_00327840 | tu_00327170 | 0x570 | 3 | MATCH | SceneCharaSel's block as a struct global; the end stores' order |
| func_003271F0 | tu_00327170 | 0x5E0 | 12 + sweep | parked 90.2% | one reload of D_0039C7D1 (remainder guard of the unrolled loop) |
| func_00328850 | tu_00327170 | 0x680 | 11 | MATCH | the table copied into two byte arrays through a cast pointer |

Six large functions of the cap of eight; four matched, two parked. Progress 52.263% at the
start -> **52.764% (3398 functions, 116 C units)** after part 4, sha1 OK.

## Parked (this batch)

- `nonmatching/tu_00327170/func_00327EA0.c` - 98.4%, registers only (the back path's constant 5
  and reloaded D_0039C7D2 index swap t2 / t3).
- `nonmatching/tu_00327170/func_003271F0.c` - 90.2%, one reload: the original reads D_0039C7D1
  again for the remainder guard of the unrolled first loop, MWCC here forwards the stored value
  and the unrolled body's registers move by one.
- (moved from staging in step 1, not retried, as the queue said) `nonmatching/tu_00327170/
  func_003283A0.c` 93.3%, `func_00329370.c` 96.9%, `nonmatching/tu_001652F0/func_00166C40.c`
  77.8%, `func_00166FC0.c` 72.4%.

## What remains

- **The batch was stopped by a power loss after part 4** (5f0bd98); nothing after it was on
  disk. Not started in the build: the two remaining asm functions of tu_001A9210 (queue item
  193's remainder, step 3 of item 195):
  - **func_001A9DE0 (0x560)**: a three-piece bar of texture 0x3F3E - the twin of func_001AA340
    in the same file (same y conversion, `/ *(int *)0x70000154 + 0x8000`, RGBAQ reused). Read
    from the asm: arguments `(u64 *p, int x, int y, int z, int w, int h, int a, int f)`; `t =
    func_00107040(D_004E3070[0], 0x3F3E)` first, then `m = w - 0x18`, `y0 = T1A9_Y(y)`, `y1 =
    T1A9_Y(h)`; piece 1 at p[3..8]: f ? UV(0x1908, 8) / UV(0x1A08, 0x1C8), width 0x10 : (p[7]
    before p[5]) UV(0x1A88, 0x1C8) / UV(0x1B08, 8), width 8; piece 2 at p[13..18]: UV(0x1A08,
    8) / UV(0x1A88, 0x1C8), width m; piece 3 at p[23..28]: f ? UV(0x1A88, 8) / UV(0x1B08,
    0x1C8), width 8 : (p[27] before p[25]) UV(0x1908, 0x1C8) / UV(0x1A08, 8), width 0x10;
    `p[3]` / `p[23] = t` in the delay slot of each `beqz f` (inside both arms, as func_001AA340).
    Not compiled yet.
  - **func_001A9210 (0x710)**: the nine-sprite frame of texture 0x3EF4 (`(u64 *p, int x, int y,
    int z, int w, int h, int a)`; w at least 0x20 and the converted h at least 0x10; corners
    0x10 wide and 8 high, the edges stretched by w - 0x20 / h - 0x10). Not started.
- tu_00329680's four asm functions (0x32E8C0, 0x32AD30, 0x32F1C0, 0x32A530) and tu_00167600
  func_00167AD0 (0x1000): not started (item 199 applies study 200's fix files to tu_00329680
  first).
- tu_00327170: func_003271F0, func_00327EA0 (parked above), func_003283A0, func_00329370 (parked
  in batch 196).

## For the next review

- **A reload after a store that MWCC here forwards** (func_003271F0's D_0039C7D1, the remainder
  guard of an unrolled loop): eleven spellings, the loops as an inline, a cast view, the pragma
  sweep and a file-scope definition did not give the reload. batch193.md found that only a
  volatile view gave such a reload (func_001BB4A0, the second D_004E5BD8 read); a volatile view
  for the remainder guard is the one thing not tried (it may stop the unrolling). A study item
  rather than a per-function fight.
- Idioms that may help elsewhere (in guide §6): `(x != 0) ^ 1` for `sltu; xori 1`; two
  byte-pair copies of one stack table need byte arrays written through a cast pointer (a struct
  or an inline's parameter goes through one shared temporary); the first pad through types.h's
  `pad_rep()` / `pad_trig()`; a global read both `%lo`-folded and as base + offset in one
  function = the owner's struct global.
- The tool-call budget went mostly to the two parked functions (12 runs each + sweeps); the four
  matches took 3-11 runs.
