/* func_00159190 (tu_00151020, 0x1B0) - MATCH, batch 288 Part C (study): the parked best (a standalone file) with the constant of the first test in a declared local, int k = 1; Chara *c = CH(o->f15B); if (o->f15A == k) - a declared local is numbered before the codegen temps of c's address chain (tools/regwhatif.py: number the constant 1 r63 first, before r53); its li 1 gets a3 as in the original. u8 k, k declared before / after c, k assigned in a statement before c also match; k assigned after c, or 1 == o->f15A, give no change. The head carries the parked file's 0x40-byte work block as T151Trace (the frame needs 0x40 bytes; SecretsScene.h's SecHit is 0x30 and aligned), passed to func_001FAA80 through a cast to SecHit *. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00151020.c --variants staging/fixes/tu_00151020__func_00159190.c */
/* work block of SecretsScene.c func_001FAA80 */
typedef struct {
    Vec *f00;
    Vec *f04;
    Chara *f08;
    f32 f0C;
    int f10;
    f32 f14;
    u8 f18;
    u8 pad19[0x40 - 0x19];
} T151Trace; /* 0x40 (frame size of func_00159190) */
//@ func_00159190 0x159190
//== fix
void func_00159190(Chara *o) {
    int k = 1;
    Chara *c = CH(o->f15B);
    if (o->f15A == k) {
        T151Trace w;
        Vec p;
        Vec t;
        Vec q;
        Vec r;
        if (25.0f <= o->f164) {
            return;
        }
        vu0ScaleVector(&t, &o->fC0, 4.0f);
        vu0AddVector(&p, &o->f40, &t);
        p.y = func_001FA700(&p);
        func_001659F0(o, &p);
        o->m.f58 = c->f50.y;
        set_b9C_0(o, 0);
        vu0CopyVector(&o->f50, &c->f50);
        vu0CopyVector(&q, &c->f40);
        vu0CopyVector(&r, &p);
        q.y -= c->f114->f80.x;
        r.y -= c->f114->f80.x;
        w.f00 = &q;
        w.f04 = &r;
        w.f08 = c;
        w.f0C = c->f114->f80.z;
        w.f10 = 0;
        func_001FAA80((SecHit *)&w);
        if (w.f18) {
            o->f160 = 0;
        }
        o->f13C = 0;
        vu0CopyVector(&o->f1D0, SPR_VEC);
    } else if (o->f15A == 2) {
        o->f14D = 0x30;
    } else {
        o->f14D = 0x60;
    }
}
