/* func_0025D480 (0x25D480, 0x200, tu_0025CDA0) - PARKED, batch 176. 88.3% (21 bad, 128 / 128).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0025CDA0.c --variants nonmatching/tu_0025CDA0/func_0025D480.c
 * Pushes b out of a by their radii (f114->f80.z), tests the move with func_001FAA80, turns
 * both with func_0025D030. Same code, registers only: the original loads a->f114 into $v0 and
 * keeps &b->f90 in $v1 and &n (sp+0x70) in $v0; here the two are swapped ($v1 / $v0), which
 * also moves one `addiu a0, sp, 0x30`. Needed for the rest: the hit record as a local 0x40
 * struct (SecHit is 0x30: the frame is 0x90), locals in the order d, n, h, `r` computed
 * through an inline (t25c_rad) and assigned after the declarations. Tried without effect:
 * a / b operand order, a pointer local for &b->f90 (81%), cast spellings of &b->f90, the
 * radius inline in the call, the pragma sweep. Batch 175 (2 runs, no gain): &b->f90 as a pointer
 * local first / last, &n as a later web (np = &a->f90; ... np = &n;), the subtraction before
 * the radius (the VU0 asm blocks keep their order: 81%). */
//@ func_0025D480 0x25d480
typedef struct {
    void *f0;
    void *f4;
    Chara *f8;
    f32 fC;
    f32 f10;
    f32 f14;
    union { u32 w; u8 b; } f18;
    u8 pad1C[4];
    QVec f20;
    QVec f30;
} T25CHit;
static inline f32 t25c_rad(Chara *c) {
    return c->f114->f80.z;
}
//== a_r_r
int func_0025D480(Chara *a, Chara *b) {
    f32 ang, d2;
    f32 r;
    QVec d;
    QVec n;
    T25CHit h;
    r = t25c_rad(a) + t25c_rad(b);
    vu0SubVector(&d, &a->f90, &b->f90);
    vu0Normalize(&n, &d);
    vu0ScaleVector(&n, &n, -r);
    vu0AddVector(&d, &d, &n);
    vu0AddVector(&n, &d, &b->f90);
    h.f0 = &a->f90;
    h.f4 = &n;
    h.f8 = b;
    h.fC = b->f114->f80.z;
    h.f10 = b->f114->f80.y - 50.0f;
    func_001FAA80((SecHit *)&h);
    if (h.f18.b) {
        return 0;
    }
    vu0AddVector(&b->f90, &b->f90, &d);
    vu0AddVector(&b->f40, &b->f40, &d);
    ang = vu0Micro30(d.x, d.z);
    d2 = ang - a->f50.y;
    if (d2 > 3.1415927f) {
        d2 -= 6.2831855f;
    } else if (d2 < -3.1415927f) {
        d2 += 6.2831855f;
    }
    func_0025D030(a, a->f50.y + d2);
    func_0025D030(b, 3.1415927f + a->f50.y);
    return 1;
}
