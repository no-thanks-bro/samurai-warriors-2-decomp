# Batch 201 — real build: large functions left in the units of batches 185–199

Queue item 201. Scratch: `scratch_201/` (git-ignored).

## Summary

- **tu_00167600 func_00167AD0 (0x1000)**: PARKED at 71.3% after 12 runs (a gen_variants
  template; `nonmatching/tu_00167600/func_00167AD0.c`, two versions). The whole structure is
  right; what is left is one s-register question (below). The unit's head now has the types and
  prototypes the function needs, so the next attempt starts from the parked file directly.
- Shared header: **types.h `Atk` gained `u16 f12`** (0x12, the parts a hit touches, a bit each -
  the bits of Chara.f148; tu_00151020.c's Rng14 has the same member). Only a pad split;
  `tools/harness_all.py` 118 units clean, `tools/check_parked.sh` 193 OK, no score changed.

## Per function

| function | unit | size | runs | result |
|---|---|---|---|---|
| func_00167AD0 | tu_00167600 | 0x1000 | 12 | PARKED 71.3% (m_twice) / 69.7% (m_once) — registers |

## func_00167AD0: what is exact, what is left

The parked file's header has the full list. In short:

- Exact: every loop has an enum counter (`T167Idx`; all six loops are entered with `b test`
  and recompute `o->w[i]` from i; the weapon pointer w is stepped beside i); the weapon kind
  tests (0x30..0x37, 0x14..0x1B) are beq chains = an inline `if (k == 0x30 || ... || k ==
  0x37) return 1; return 0;` (a `return a || b ...` value merges the chain into one range test
  `addiu -0x30; sltiu at, 8`, a `u8` parameter too; a switch gives a beq tree); the model
  instance's two link stores through an inline `t167_link(p, h, b)` (written in place, the
  second store reloads `o->f11C` and the bone byte is loaded after the first store);
  `D_0039C4C8` read into a local before the `% 2` of the side byte; `o->f181 > 1` and
  `o->f1BA <= 3u` for the `slti at` / `sltiu at` compares; the `f214 > 0` test and act_in
  (tu_00151020.c's) as `if (...) return 1; return 0;`; `D_00363010[i]` read into an int local
  before the vector copy (else MWCC loads the low byte with `lbu`); `m->f3C <= (int)atk->f06`
  (a u8 compared with a float without the cast gives the u32 -> float sequence).
- Left: (1) the s-registers. Original: o s0, atk s1, m (`&o->m`) s2, on1 / e / on s3, w s4,
  i s5, mi s6, on0 s7. Ours: m s7 and the five loop locals one lower. The five follow their
  declaration order as usual, but **m is coloured last whatever its declaration place or form**
  (initialiser, an inline returning `&o->m`, a cast, defined in each arm of the first if,
  before atk, through an inner block; on0 / on1 as if / ternary / `!= 0`). Defined twice
  (again before the trail block) its first web gets s2 and the whole top block matches, but the
  weapon loop then has s2 free (s7 unused, frame 0xF0). (2) `func_0014D760((void *)o->f11C,
  o->f155)`: the original loads a1 first and a0 in the jal delay slot (try an `int` first
  parameter - the batch 87 rule; not tried). (3) temps of the three blade-bit loops and a few
  padding nops.

## Other changes in tu_00167600

- `T167Wpn` (Weapon.c's Wp) completed: f44 model instance, f49 bone, the 0x4C bits (b4C_0 set
  up, b4C_1 lit, b4C_2 big, b4C_3 two blades, b4C_4 no blades, b4C_5 / b4C_6), b4D_0 trail, f60
  animation, f64 its time, size 0x70. `T167Fx` (0x30): f00 / f10 points, b24_0, f28 trail.
  New: `T167ChW` view (Chara + 0x290 four T167Wpn, + 0x450 ten T167Fx; macros `T167W(o)` /
  `T167FX(o)`), `T167Inst` (ModelInst2 as func_00167AD0 sets it: m1A0, f1FC, f201, b20C_4,
  f214), the prototypes of func_00167AD0's ten callees and `D_00363010[12]`, forward
  declarations of func_00169350 / static func_0016B040 / func_0016B100; `t167_held` moved up.
- func_00167600 / func_001676C0: the first parameter is the side byte (`int side`, Chara.f14E;
  func_00167AD0 passes `o->f14E`, func_0016E910 hands it to func_00211110's u8), not a Chara *.
  Same code.
- The parked func_00168AD0.c: its own T167Slot / T167ChW typedefs gave way to the unit's
  (`typedef T167Wpn T167Slot;`); score unchanged 84.8%.

## For the next review

- func_00167AD0 is one question away: how a `Mov *m = &o->m` local gets a register below
  every loop local with one web. A miniature study (od.sh) of "a pointer local equal to
  param + const, live across calls, against five real locals" could answer it.
