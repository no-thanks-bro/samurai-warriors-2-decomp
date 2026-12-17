/* func_00276CA0 (tu_002691D0, 0x690, VU0 FPU): best 64.8%. PARKED by batch 226 after 3 runs (+ one
   pragma_variants run, --set all). A --variants file against src/tu_002691D0.c (batch 226
   wrote it against staging/tu_0026A1B0.c). The one-player KO counter's zoom-in: the timer r->f29 (0..105) picks
   the scale (cubic 12.8 -> 3.2 in 30 frames, linear 3.2 -> 3.5 in 60, cubic out in 15) and
   the alpha; the digit strips f14F0[4 - j] of the frame being built get their XYZ words
   through VU0 (t26a_xyz = MiniMap.c's mn_xyz / mn_scr: y * 7/6 / 2, + (1792, 1936),
   65534 - z, vftoi4, z >> 4); at 105 every strip of both buffers is cleared.

   Without the pragma the same C scores 39.0%; `#pragma opt_rotateloops off` (the pragma_variants run)
   gives 64.8%, so the loop shape is the main difference, not the VU0 part.
   What made it: the two inlines of MiniMap.c (copied here as t26a_scr / t26a_xyz), the
   static func_00276980 (n stays in t8 across it), `QVec v` declared before `QVec pos` (pos
   at 0x160, v at 0x170 as in the original), (int)r->f29 for the int conversion (as u8 it
   is converted unsigned: bltz / srl / andi).
   The constants are the lerps' folded differences: 0x3E999998 is (3.5f - 3.2f), not 0.3f;
   0x40C33334 is (9.6f - 3.5f); 0xC119999A is (3.2f - 12.8f).
   Still wrong: the head (the original computes h + k * 44 and r before it loads the frame
   buffer pointer through SPR 0x150 - r before b), the loop shape (try a while / do-while or
   the counter compared the other way, see guide 6 "Loop pragmas as plain C"), the register
   choice of the loop (t-registers in the original). The twin func_00277330 (0x6D0, two
   players: 111 of ~430 asm lines differ) was not started; it should follow this one. */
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
//@ func_00276CA0 0x276ca0
//== best
#pragma push
#pragma opt_rotateloops off
void func_00276CA0(int k) {
    T26AHud *const h = &D_00583100;
    T26ABuf *b = D_005833E0[SPR(int, 0x150)];
    T26ARec *r = &h->r[k];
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
    if ((int)r->f29 < 30) {
        f = (f32)(int)r->f29 / 30.0f;
        c = f * f * f;
        a = (int)(80.0f * c);
        sx = sy = 12.8f + (3.2f - 12.8f) * c;
    } else if ((int)r->f29 < 90) {
        c = (f32)((int)r->f29 - 30) / 60.0f;
        a = (int)(-30.0f * c) + 80;
        sx = sy = 3.2f + (3.5f - 3.2f) * c;
    } else {
        f = (f32)((int)r->f29 - 90) / 15.0f;
        c = f * f * f;
        a = (int)(-50.0f * c) + 50;
        sx = 3.5f + (9.6f - 3.5f) * c;
        sy = 3.5f + (0.0f - 3.5f) * c;
    }
    n = r->f28;
    pos.z = 0.0f;
    pos.w = 0.0f;
    func_00276980(&pos.x, &pos.y, 40.0f + 36.0f * (f32)(n - 1), 48.0f, sx, sy);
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
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 5; j++) {
                    h->buf[i]->part[k].f14F0[j].v[0].xyz = 0;
                    h->buf[i]->part[k].f14F0[j].v[1].xyz = 0;
                    h->buf[i]->part[k].f14F0[j].v[2].xyz = 0;
                    h->buf[i]->part[k].f14F0[j].v[3].xyz = 0;
                }
            }
        }
    }
}
#pragma pop
