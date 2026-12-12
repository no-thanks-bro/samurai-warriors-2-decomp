# Batch 185 (real build): tu_00167600's remainder, its boundary, linkage of the unswept units, parked functions with new linkage

## Summary

- **Step 1: tu_00167600 17 -> 27 of 30 in C** (+10 functions, 0x1C20 bytes): the three parked
  ones matched (func_00169A70, func_001676C0, func_0016A420 - nonmatching/tu_00167600/ is gone)
  and all seven smaller VU0 / FPU / recursive ones (func_001692B0, func_0016A740, func_0016A910,
  func_0016AA40, func_00169580, func_0016A1A0, func_0016ABA0). Left in asm: func_00167AD0
  (0x1000), func_00168AD0 (0x7E0), func_00169C30 (0x570) - the queue's "only if everything else is
  done" ones. func_001676C0 and func_00169580 became static (`tools/static_scan.py`; their only
  callers are the unit's asm func_00167AD0 / func_00169C30). **49.363% (3251 functions, 106 C
  units)**, sha1 OK.

## Step 1: tu_00167600

| function | size | before | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_00169A70 | 0x1C0 | parked 97.3% | 1 (5 versions) | `mv = &p->m;` - the dead `Mov *mv` (= &o->m) reused for p's grab links; Chara f120 / f144 as types.h members (the `CH_AT` cast macro is gone) |
| func_001676C0 | 0x270 | parked 95.5% | 2 (24 versions) | the blade read into `p` already in the first branch's test (`p = w->r50[1]; if (p != NULL ...`), the last loop reusing `i` / `p` |
| func_0016A420 | 0x270 | parked 64.9% | 2 (16 versions) | `t = &e->f80; q = &e->f98;` before the roll (92.2%), the troop maximum in a local `mx` |
| func_001692B0 | 0xA0 | asm, VU0 | 2 | `int k` (the call's andi); vu0ApplyMatrix + vu0ScaleVector(1 / w) |
| func_0016A740 | 0xE0 | asm, VU0 | 3 (7 versions) | `QVec pos` declared before `QVec q[5]` (stack order); the last float argument read into `rad` first |
| func_0016A910 | 0x130 | asm, VU0 | 3 (37 versions) | volatile abs.s helper; `s` before `h`; `{ f32 y = c->f80.y; h = 0.5f * y; }` |
| func_0016AA40 | 0x160 | asm, VU0 | 2 | the form of func_0016A910 plus `if (10.0f > fabs(r - hr)) return func_0016A910(...)` |
| func_0016A1A0 | 0x280 | asm, FPU | 2 | ItemModel.c's item-0 code: an enum side `pl` with its default assigned before the if chain |
| func_00169580 | 0x330 | asm, FPU | 2 (23 versions) | the troop compare as a u8 flag (batch 183 idiom 7); `p->f1BA > 4` |
| func_0016ABA0 | 0x380 | asm, recursive | 1 (4 versions) | `t167_boss()` with if / return 1 / return 0; `t167_held()` as a value |

Types added in the unit: T167Rec `cur[2]` / `old[2]` (Weapon.c's WpRec), T167Obj `f8A` / `f8C`
(attack / defence s16), T167Sub `f13` (0xAB guard level), `enum T167Side`, the inlines
`t167_on` (ItemModel.c im_on), `t167_fabs` (volatile abs.s), `t167_boss`, `t167_held`; externs
`D_0037A30F` (ItemModel.c's declaration), prototypes func_0016C7B0 (Weapon.c's definition),
func_001C5EC0, func_0029D4D0, func_0029D760 (asm owners).

Prototype notes: MotionManager.c declares `int func_0016ABA0(Chara *p, Chara *o, int k, int m)`
- the third argument is the hit record (`T167Mot *`, read at 0x28 / 0x2C) here. Not changed
(MotionManager.c's callers pass an int they got as one; same code), recorded for a later header.
func_0016AA40 takes `(Chara *o, QVec *p, void *unused, QVec *out, f32 r, f32 hr)` - a2 is not read.

New idioms: guide §6 "tu_00167600 to 27 of 30 (batch 185)".
