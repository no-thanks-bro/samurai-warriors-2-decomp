/* Fix file, batch 84 (study: which of two live values gets which register).
   func_00178240 (0x178240, 0x200) -- MATCH. Replaces the parked attempt
   nonmatching/MotionManager/func_00178240.c (batch 22: 94.4%, 7 bad: the Act pointer o->m.f30
   in a2 and the inline's `Mov *mv = &o->m` in a1; the original has a1 / a2).
   What made it match (the batch 84 rule): the value the original keeps in the HIGHER register
   although it is computed later (mv, `addiu a2, s0, 0x1E0` in a delay slot) is defined FIRST:
   `Mov *mv = &o->m;` as the first statement of the else block, before `Act *a = o->m.f30;`,
   and passed to the inline (mm_land takes it as a parameter). The addiu still floats down to
   the original's place. (mv after a, or the inline forming &o->m itself: 7 bad.)
   Checked against: src/MotionManager.c (commit da8c929, INCLUDE_ASM line; the unit has MmGnd,
   GND, MV98 and func_001FA780 above it), with the live include/ and with batch 84's snapshot:
     tools/dk.sh python3 tools/mwcc_try.py src/MotionManager.c --variants staging/fixes/MotionManager__func_00178240.c
     -> fix  MATCH  0 bad  comp 125  100.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/MotionManager.c staging/fixes/MotionManager__func_00178240.c fix
   (the head's inline goes above the function), then delete this file and
   nonmatching/MotionManager/func_00178240.c, and update the comment above the INCLUDE_ASM line. */
static inline int mm_land(Chara *o, Act *a, Mov *mv) {
    u32 f = a->f18;
    if (f & 0x40000020) {
        return 0;
    }
    if (o->m.fA8) {
        return 1;
    }
    if (((MmGnd *)o->pad0D0)->f10 - o->f40.y < 50.0f) {
        return 0;
    }
    if (f & 0x440) {
        if (f & 0x1000000) {
            MV98(mv) = 0x33;
        } else {
            MV98(mv) = 0x32;
        }
        return 1;
    }
    if (o->f11C && *(u32 *)(o->f11C + 0x204) < 2) {
        return 0;
    }
    if (o->f118 == 0x3C) {
        MV98(mv) = 0x11;
    } else {
        MV98(mv) = 0xD;
    }
    return 1;
}
//@ func_00178240 0x178240
//== fix
void func_00178240(Chara *o) {
    Vec v;
    f32 y0 = GND(o)->f10;
    f32 y;
    vu0CopyVector(&v, &o->f90);
    v.y = o->f40.y - o->f114->f80.x;
    GND(o)->f00 = &v;
    func_001FA780(GND(o));
    y = GND(o)->f10;
    if (o->f14E < 2 && 400.0f < y - y0) {
        D_004C3F50[o->f14E].b3C_1 = 1;
    }
    if (!o->b19E_6) {
        if (o->m.b9C_1) {
            if (y < o->f40.y) {
                o->f40.y = y;
            }
        } else {
            Mov *mv = &o->m;
            Act *a = o->m.f30;
            MV98(&o->m) = 0xFFFF;
            if (!mm_land(o, a, mv)) {
                o->f40.y = y;
            }
        }
    }
}
