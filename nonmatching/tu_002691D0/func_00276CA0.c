/* func_00276CA0 (tu_002691D0, 0x690, VU0 FPU): best 87.1% (81 bad, 420 / 418). PARKED by batch 226
   (64.8%, 3 runs), raised by batch 227 (6 runs). A --variants file against src/tu_002691D0.c (batch
   226 wrote it against staging/tu_0026A1B0.c). The one-player KO counter's zoom-in: the timer
   r->f29 (0..105) picks the scale (cubic 12.8 -> 3.2 in 30 frames, linear 3.2 -> 3.5 in 60, cubic
   out in 15) and the alpha; the digit strips f14F0[4 - j] of the frame being built get their XYZ
   words through VU0 (t26a_xyz = MiniMap.c's mn_xyz / mn_scr: y * 7/6 / 2, + (1792, 1936),
   65534 - z, vftoi4, z >> 4); at 105 every strip of both buffers is cleared.

   What batch 227 found (64.8% -> 87.1%):
   - The clear at 105 is the original's fully unrolled inner loop (5 strips, `ori at, 0xB800 +
     j * 0x70` each) only when written out by hand: `i = 0; do { s = &h->buf[i]->part[k].f14F0[0];
     s->v[0..3].xyz = 0; ... f14F0[4] ...; } while (++i < 2);` (78.1%). As a `for (j < 5)` loop
     MWCC keeps it rolled (with or without the pragma; `s = &...[j]` per strip unrolls it only
     without the pragma, 50.0%).
   - Each lerp branch writes sx / sy BEFORE the alpha a (`sx = sy = 12.8f + (3.2f - 12.8f) * c;
     a = (int)(80.0f * c);`): the constants' registers follow the source order (87.1%; a first
     82.6%).
   - `#pragma opt_rotateloops off` is still needed: without it MWCC gives the long-lived k / h /
     r / b the low t-registers and the loop's own values the s-registers - the original has k in
     s2, h in s1, the loop's invariants in t0..t7 (plain C at best 50.0%, register colouring only).
     A guarded do-while (`j = 0; if (n > 0) do {..} while (++j < n);`) flips the colouring back
     to the plain one (40-50%), with or without the pragma.
   Still wrong: the main loop's shape - the original has the rotated form (`blez t8` guard right
   after the call, the body, `slt at; bnez at` at the bottom; its invariants (0xB800 in t7, the
   stack addresses) are hoisted INSIDE the guard), ours under the pragma `b` to a test at the
   bottom, so its invariants dominate the clear loop and 0xB800 is reused there (t7 instead of
   `ori at`). The open question is the colouring: which C form gives the rotated loop AND k / h
   in s-registers. Ideas not tried: the loop body's VU0 inlines written out (the asm blocks
   change liveness?), k / h used again after the clear loop, n as a u8 local.
   The twin func_00277330 (0x6D0, two players) follows this one. 
   Batch 257 Part D (one run): r taken from the symbol before h, `T26ARec *r = &D_00583100.r[k];
   T26AHud *const h = &D_00583100;` (the form that matched three siblings in batch 294): 87.1%,
   no change.
   Batch 291 Part B (1 run): `0.5f * (f32)(1.1666666f * (f32)v.y)` in t26a_xyz (the func_0018B1B0 /
   func_00181470 cast form) - 87.1%, no change (same bad count). */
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
    T26ARec *r = &h->r[k];
    T26ABuf *b = D_005833E0[SPR(int, 0x150)];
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
        sx = sy = 12.8f + (3.2f - 12.8f) * c;
        a = (int)(80.0f * c);
    } else if ((int)r->f29 < 90) {
        c = (f32)((int)r->f29 - 30) / 60.0f;
        sx = sy = 3.2f + (3.5f - 3.2f) * c;
        a = (int)(-30.0f * c) + 80;
    } else {
        f = (f32)((int)r->f29 - 90) / 15.0f;
        c = f * f * f;
        sx = 3.5f + (9.6f - 3.5f) * c;
        sy = 3.5f + (0.0f - 3.5f) * c;
        a = (int)(-50.0f * c) + 50;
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
