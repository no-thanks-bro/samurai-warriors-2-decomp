# Batch 135 (real build): tu_00147B30's group A merged; large functions of tu_0020ABD0 / tu_00161620

Queue item 135. Written as the batch goes; the summary is updated at each commit.

## Summary

- **Item 1 (merge)**: the 51 matching staging functions of tu_00147B30's group A (batch 136)
  are in `src/tu_00147B30.c`, with src's two older C functions rewritten on the T147 types:
  **53 of 65 C**; harness `--data` 53 / 53 MATCH, jtbl_00376D70 `data OK`; **sha1 OK at the
  first build**. `staging/tu_00147B30.c` deleted; the two parked files moved to
  `nonmatching/tu_00147B30/` (45.1% / 78.6%, as in staging). `tools/check_parked.sh`: 122 OK,
  0 broken.
- **func_0014D930 has one shared declaration** now: `include/model.h` `void
  func_0014D930(ModelInst2 *p, int flag, int n)`. harness_all 74 units 0 bad and the full
  check_parked output identical before / after.

## 1. The merge (item 1)

- `config/units.csv`: `tu_00147B30,c,0x147B30-0x14FF00,0x376D70-0x376D90,,` (batch 136's
  promotion list; jtbl_00376D70 of 0x147D80 only - the other jump tables of the file map's
  range belong to asm functions).
- src had two C bodies (0x148DC0, 0x14FC20), so promote.py would refuse it: src was turned back
  into the 65-line `INCLUDE_ASM` skeleton first (a small awk over the old file), then configure
  and `tools/dk.sh python3 tools/promote.py tu_00147B30` ("65 functions, 53 C (tagged), 12
  INCLUDE_ASM, parked: func_00147B90 func_0014DBB0").
- The parked files' re-run lines now point at `src/tu_00147B30.c` / `nonmatching/...`; the file
  head comment says where the file came from.
- No boundary change (batch 136 "Unit boundary": both ends checked, no evidence).
- Guide §6: block "tu_00147B30 group A, the model module" with batch 136's idioms (DMA tag
  inline, sub.s against zero = inline with a constant, cubic term order, key-stream loop,
  two-step element pointer, bitfields saved as ints, two adds, declaration order of a loop
  counter) and the pass-through rule below.

## 2. One declaration for func_0014D930

Before: tu_00147B30 (owner) `(T147Inst2 *, T147Anm *, int)`, tu_00161620.c `(int, int, int)`,
tu_001E2F60.c `(E2Mi *, int, int)`.

- The second argument is **a flag, not an anim pointer**: func_0014D930 passes it unchanged
  to the asm func_00149B00, which does `andi a1, a1, 0xFF; bnez a1` (0x149C44); the C callers
  pass 0 / 1 (tu_00161620) or an int (tu_001E2F60). func_0014D760 passes its own second
  argument to func_00149B00 in the same way.
- Decision: the declaration goes into `include/model.h` (the header that already shares this
  unit's functions with the `ModelInst2` type): `void func_0014D930(ModelInst2 *p, int flag,
  int n);`. tu_00161620.c includes model.h now and casts `(ModelInst2 *)h->f11C` (Chara.f11C
  is an `int` in types.h); tu_001E2F60.c casts its `E2Mi *` (its 0x220 view of ModelInst2).
  Both dropped their local copies.
- The owner does not include model.h (its T147 views conflict with model.h's declarations of
  other functions - batch 136 "Type conflicts"); its definition is now `(T147Inst2 *p, int
  flag, int n)`, and func_0014D760 / the asm func_00149B00's prototype take `int flag` too.
- Check: `tools/harness_all.py` 74 units, 0 bad (before and after);
  `tools/check_parked.sh` output identical before and after (122 OK, MATCH 2, 0 broken).

## 3. Large functions (item 2)

Each was written as a `tools/gen_variants.py` template (`scratch_b135/t_*.c`, git-ignored).
Runs = harness compile runs of that function (a variants run counts once).

| function | size | runs | result | what decided it |
|---|---|---|---|---|
| tu_0020ABD0 0x20BBB0 | 0x390 | 5 | MATCH | inlines: `t20a_same_side` (t's side read first), `t20a_kind_8_11` (T20ABool range test), `t20a_atk2C` / `t20a_atk28` (attack flag words), `t20a_chance` (materialised percent test), `t20a_act_pre(Chara *)` with the frame read into a block local after the NULL test |
| tu_0020ABD0 0x20F2E0 | 0x3B0 | 5 | MATCH | `(k & 1) == 0 ? k - 1 : k + 1`; `j == q->f7F`; `u32 k`; the best distance **reuses** the player branch's `bd` (f0) and the player branch has its own `ppos` (pos stays a2) |
| tu_0020ABD0 0x20AC50 | 0x410 | 10 | MATCH | wrap as the inline `t20a_wrap`; the rate in a block local; ternary clamps `X > v ? v : X` / `-X > v ? -X : v`; `if (x >= 0.0f) s = lim; else s = -lim;`; `vu0CopyVector` for the two copies; the entry through a block local `o` |

New in the unit: `T20AU.f20` (f32 direction at 0x20; was `pad20[8]`), the prototype of the C
`func_0020D990` in the unit's list, the helpers above. **types.h**: `Mov.f6C` (f32 at Chara +
0x24C, the turn rate; `pad68[0x14]` became `pad68[4]` + `f6C` + `pad70[0xC]`) - harness_all 74
units 0 bad, check_parked output unchanged.
