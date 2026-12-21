/* func_00277330 (tu_002691D0, 0x6D0, VU0 FPU): best 85.0% (96 bad, 434 / 434). PARKED by batch 227
   after 1 run (8 versions). A --variants file against src/tu_002691D0.c. The two-player twin of
   func_00276CA0 (parked, 87.1%; read its header first): the same KO-count zoom-in, with half the
   scales (cubic 6.4 -> 1.6, linear 1.6 -> 2.0, out to 5.0 / 0.0 - the folded differences
   0xC099999A = (1.6f - 6.4f), 0x3ECCCCCC = (2.0f - 1.6f)) and the digits moved down by fo = 0 /
   0xC0 (player 1, when D_004E2F70 bit 2 is set) after func_00276980: `pos.y += fo;` before
   the x line (the other order 85.0% too, 8 bad more). The head (fo, the offset, the lerps) is
   exact but for two registers (b in t3 / the alpha in a3, the original a3 / t0); everything
   else that differs is func_00276CA0's open main-loop shape (the pragma's `b` to the test
   where the original has the rotated, guarded loop) - solve that one first, then copy it here.
   The offset forms `(k == 0) ? 0 : 0xC0` and an if / else into an int local, with fo declared
   with its 0.0f or assigned before the test: all the same code. 
   Batch 257 Part D (one run): r taken from the symbol before h, `T26ARec *r = &D_00583100.r[k];
   T26AHud *const h = &D_00583100;` (the form that matched three siblings in batch 294): 85.0%,
   no change.
   Batch 291 Part B (1 run): `0.5f * (f32)(1.1666666f * (f32)v.y)` in t26a_xyz (the func_0018B1B0 /
   func_00181470 cast form) - 85.0%, no change (same bad count). */
#include "vu0.h"
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) T26AIVec;
static inline u64 t26a_scr(QVec *s) {
    T26AIVec i;
    QVec b;
    vu0CopyVector(&b, s);
    b.x += 1792.0f;
    b.y += 1936.0f;
    b.z = 65534.0f - b.z;
    vu0FTOI4Vector(&i, &b);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}
static inline u64 t26a_xyz(QVec *p) {
    QVec v;
    vu0CopyVector(&v, p);
    v.y = 0.5f * (f32)(1.1666666f * v.y);
    return t26a_scr(&v);
}
//@ func_00277330 0x277330
//== best
#pragma push
#pragma opt_rotateloops off
void func_00277330(int k) {
    T26AHud *const h = &D_00583100;
    T26ARec *r = &h->r[k];
    T26ABuf *b = D_005833E0[SPR(int, 0x150)];
    f32 fo = 0.0f;
    T26AStrip *s;
    QVec v;
        QVec pos;
    f32 f;
    f32 c;
    f32 sx;
    f32 sy;
    int a;
    int n;
    int j;
    int i;
    int t;
    if (D_004E2F70[0] & 2) {
        fo = (k == 0) ? 0 : 0xC0;
    }
    if ((int)r->f29 < 30) {
        f = (f32)(int)r->f29 / 30.0f;
        c = f * f * f;
        sx = sy = 6.4f + (1.6f - 6.4f) * c;
        a = (int)(80.0f * c);
    } else if ((int)r->f29 < 90) {
        c = (f32)((int)r->f29 - 30) / 60.0f;
        sx = sy = 1.6f + (2.0f - 1.6f) * c;
        a = (int)(-30.0f * c) + 80;
    } else {
        f = (f32)((int)r->f29 - 90) / 15.0f;
        c = f * f * f;
        sx = 2.0f + (5.0f - 2.0f) * c;
        sy = 2.0f + (0.0f - 2.0f) * c;
        a = (int)(-50.0f * c) + 50;
    }
    n = r->f28;
    pos.z = 0.0f;
    pos.w = 0.0f;
    func_00276980(&pos.x, &pos.y, 40.0f + 36.0f * (f32)(n - 1), 48.0f, sx, sy);
    pos.y += fo;
    pos.x += 36.0f * (f32)(n - 1) * sx;
    for (j = 0; j < n; j++) {
        vu0CopyVector(&v, &pos);
        s = &b->part[k].f14F0[4 - j];
        s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        s->v[0].xyz = t26a_xyz(&v);
        v.x += 40.0f * sx;
        s->v[1].xyz = t26a_xyz(&v);
        v.x -= 40.0f * sx;
        v.y += 48.0f * sy;
        s->v[2].xyz = t26a_xyz(&v);
        v.x += 40.0f * sx;
        s->v[3].xyz = t26a_xyz(&v);
        pos.x -= 36.0f * sx;
    }
    if (r->f29 < 0x69) {
        r->f29++;
        if (r->f29 == 0x69) {
            i = 0;
            do {
                s = &h->buf[i]->part[k].f14F0[0];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
                s = &h->buf[i]->part[k].f14F0[1];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
                s = &h->buf[i]->part[k].f14F0[2];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
                s = &h->buf[i]->part[k].f14F0[3];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
                s = &h->buf[i]->part[k].f14F0[4];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
            } while (++i < 2);
        }
    }
}
#pragma pop
