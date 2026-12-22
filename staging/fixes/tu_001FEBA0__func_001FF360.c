/* Draws the big number's animation each frame, backwards from D_00583498.f00 = 200 frames: the pieces
   gather from their random places (func_00201470), the digits shrink into place, a turning strip
   passes over them, then the pieces scatter and the digits fade out; the messages at 160 and 60.
   func_001FF360 (tu_001FEBA0, 0x1FF360, 0x2110, VU0 + FPU) -- MATCH, batch 318 Part B.
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001FEBA0__func_001FF360.c
   Outside the function: #include "vu0.h" (the unit did not have it) and the extern of D_00369130,
   both in this file's head; the function is static now (only caller func_00204790, same unit;
   it matches as a global too); no data range (docs/notes/batch318.md, Part B). */
#include "vu0.h"

/* a GS point before its XYZ word */
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) T1FEIVec;
extern s16 D_00369130[];        /* .data: the places of the nine sprites (x) */

/* screen position -> GS XYZ (MiniMap.c's mn_scr / mn_xyz) */
static inline u64 t1fe_scr(QVec *s) {
    T1FEIVec i;
    QVec b;
    vu0CopyVector(&b, s);
    b.x += 1792.0f;
    b.y += 1936.0f;
    b.z = 65534.0f - b.z;
    vu0FTOI4Vector(&i, &b);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}
static inline u64 t1fe_pt(QVec *p) {
    QVec v;
    vu0CopyVector(&v, p);
    v.y = 0.5f * (f32)(1.1666666f * v.y);
    return t1fe_scr(&v);
}
/* v kept inside lo .. hi with the EE's max.s / min.s (PartsSugo6.c's psp_clamp) */
static inline f32 t1fe_clamp(f32 v, f32 lo, f32 hi) {
    f32 r;
    __asm__ __volatile__(VU0_NR
        "max.s %0, %1, %2\n"
        "min.s %0, %0, %3\n"
        VU0_RE : "=f"(r) : "f"(v), "f"(lo), "f"(hi));
    return r;
}
/* the strip's four corners: the centre cx, cy and the turned half diagonal r */
#define T1FE_CORNER(k, px, py) \
    v.x = px; \
    v.y = py; \
    v.z = 0.0f; \
    v.w = 0.0f; \
    p->v[k].xyz = t1fe_pt(&v)
#define T1FE_TURN(size) \
    r.x = size; \
    r.y = 0.0f; \
    r.z = size; \
    r.w = 1.0f; \
    vu0Micro70(mat, (void *)0x70000000, ang); \
    vu0ApplyMatrix(&r, mat, &r); \
    p = &b->fDD40; \
    T1FE_CORNER(0, x - r.x, y - r.z); \
    T1FE_CORNER(1, x + r.z, y - r.x); \
    T1FE_CORNER(2, x - r.z, y + r.x); \
    T1FE_CORNER(3, x + r.x, y + r.z)
/* sprite q's corners: x, y (480 lines) and its size on the screen */
#define T1FE_BOX(w, h) \
    q->xyz0 = T1FE_XYZ((int)x, T1FE_SY((int)y)); \
    q->xyz1 = T1FE_XYZ((int)(w + x), h)
/* the two sprites over sprite j hidden */
#define T1FE_HIDE(j) \
    for (m = 0; m < 2; m++) { \
        q = &b->fD4B0[j][m]; \
        q->xyz0 = 0; \
        q->xyz1 = 0; \
    }
/* from the random place of sprite j to its own */
#define T1FE_MOVE(u, tx, ty) \
    x = u * (f32)(tx) + (f32)s->f04[j] * (1.0f - u); \
    y = ty * u + (f32)s->f16[j] * (1.0f - u)
#define T1FE_LATE(m) MIN(t + 1 + (m), 200)

//@ func_001FF360 0x1ff360
//== fix
static void func_001FF360(void) {
    T1FESt *const s = &D_00583498;
    int t = s->f00;
    T1FEBuf *b;
    int n;
    int j;
    int m;
    T1FEQuad *q;
    T1FEStrip *p;
    f32 f;
    f32 g;
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    f32 ang;
    int a;
    int c;
    QVec r;
    QVec v;
    QVec mat[4];

    if (t <= 0) {
        func_001FF2D0();
        return;
    }
    s->f00 = t - 1;
    b = D_005833E0[SPR(int, 0x150)];
    n = s->f28[0] >= 10 ? 9 : 8;
    if (t == 160) {
        if (s->f28[2] == 1) {
            func_00253490(s->f28[3], s->f28[3]);
            s->f28[2] = 0;
        } else if (s->f28[1] == 1) {
            func_002535C0(s->f28[3], s->f28[3]);
            s->f28[1] = 0;
        }
    }
    if (t == 60 && s->f28[1] == 1) {
        func_002535C0(s->f28[3], s->f28[3]);
        s->f28[1] = 0;
    }
    if (t <= 40) { /* the digits fade out, the pieces are transparent */
        f = (f32)(40 - t) / 40.0f;
        a = (int)(128.0f * (1.0f - f * f));
        for (j = 7; n > j; j++) {
            q = &b->fDA50[j];
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
            for (m = 0; m < 2; m++) {
                g = 1.0f - (f32)(40 - T1FE_LATE(m)) / 40.0f;
                c = (int)(g * (f32)(0x80 - m * 0x30));
                q->rgbaq = SCE_GS_SET_RGBAQ(c, c, c, c, 0x3F800000);
            }
        }
        x = (f32)D_00369130[8] - 73.0f;
        y = 209.5f;
        a = (int)(128.0f * (1.0f - f));
        ang = 3.1415927f * (360.0f * f - 180.0f) / 180.0f;
        /* the strip turns half a round while it grows and fades out */
        T1FE_TURN(96.0f * f);
        p->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        for (j = 0; j < 7; j++) {
            q = &b->fDA50[j];
            x = (f32)s->f04[j];
            y = (f32)s->f16[j];
            q->rgbaq = T1FE_GREY(0x80);
            T1FE_BOX(34.0f, T1FE_SY((int)y) + 0x34);
            T1FE_HIDE(j)
        }
    } else if (t <= 60) { /* the pieces fly apart, the digits slide left */
        f = 1.0f - (f32)(60 - t) / 20.0f;
        a = (int)(128.0f * f);
        for (j = 0; j < 7; j++) {
            q = &b->fDA50[j];
            T1FE_MOVE(f, D_00369130[j], 196.0f);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
            T1FE_BOX(34.0f, T1FE_SY((int)y) + 0x34);
            for (m = 0; m < 2; m++) {
                g = 1.0f - (f32)(60 - T1FE_LATE(m)) / 20.0f;
                T1FE_MOVE(g, D_00369130[j], 196.0f);
                q = &b->fD4B0[j][m];
                c = (int)(g * (f32)(0x80 - m * 0x30));
                q->rgbaq = SCE_GS_SET_RGBAQ(c, c, c, c, 0x3F800000);
                T1FE_BOX(34.0f, T1FE_SY((int)y) + 0x34);
            }
        }
        for (j = 7; n > j; j++) {
            q = &b->fDA50[j];
            g = t1fe_clamp(2.0f * (1.0f - f), 0.0f, 1.0f);
            x = (f32)D_00369130[j] - 73.0f * g;
            y = 176.0f;
            w = 56.0f;
            h = 67.0f;
            T1FE_BOX(w, T1FE_SY((int)h) + T1FE_SY((int)y));
            T1FE_HIDE(j)
        }
    } else if (t <= 120) { /* the number stands still */
        p = &b->fDD40;
        p->v[0].xyz = 0;
        p->v[1].xyz = 0;
        p->v[2].xyz = 0;
        p->v[3].xyz = 0;
    } else if (t <= 160) { /* the strip turns and slides over the digits */
        f = (f32)(160 - t) / 40.0f;
        x = (f32)D_00369130[8] * (1.0f - f) + (f32)D_00369130[1] * f;
        y = 216.0f;
        a = (int)(128.0f * (1.0f - f * f));
        ang = 3.1415927f * (360.0f * f - 180.0f) / 180.0f;
        T1FE_TURN(160.0f);
        p->rgbaq = SCE_GS_SET_RGBAQ(0x40, 0x40, 0x40, a, 0x3F800000);
        for (j = 7; n > j; j++) {
            q = &b->fDA50[j];
            x = (f32)D_00369130[j];
            y = 176.0f;
            w = 56.0f;
            h = 67.0f;
            T1FE_BOX(w, T1FE_SY((int)h) + T1FE_SY((int)y));
            T1FE_HIDE(j)
        }
    } else if (t <= 180) { /* the digits shrink into place, the pieces slide home */
        f = (f32)(180 - t) / 20.0f;
        a = (int)(128.0f * f);
        for (j = 7; n > j; j++) {
            q = &b->fDA50[j];
            T1FE_MOVE(f, D_00369130[j], 176.0f);
            w = 56.0f + 224.0f * (1.0f - f);
            h = 67.0f + 268.0f * (1.0f - f);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
            T1FE_BOX(w, T1FE_SY((int)h) + T1FE_SY((int)y));
            for (m = 0; m < 2; m++) {
                g = (f32)(180 - T1FE_LATE(m)) / 20.0f;
                T1FE_MOVE(g, D_00369130[j], 176.0f);
                q = &b->fD4B0[j][m];
                c = (int)(f * (f32)(0x80 - m * 0x30));
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, c, 0x3F800000);
                w = 56.0f + 224.0f * (1.0f - f);
                h = 67.0f + 268.0f * (1.0f - f);
                T1FE_BOX(w, T1FE_SY((int)h) + T1FE_SY((int)y));
            }
        }
        for (j = 0; j < 7; j++) {
            q = &b->fDA50[j];
            g = t1fe_clamp(1.0f - 2.0f * f, 0.0f, 1.0f);
            x = (f32)D_00369130[j] + 60.0f * g;
            y = 196.0f;
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            T1FE_BOX(34.0f, T1FE_SY((int)y) + 0x34);
            T1FE_HIDE(j)
        }
    } else if (t <= 200) { /* the pieces gather 60 to the right of their places */
        f = (f32)(200 - t) / 20.0f;
        a = (int)(128.0f * f);
        for (j = 0; j < 7; j++) {
            q = &b->fDA50[j];
            T1FE_MOVE(f, D_00369130[j] + 60, 196.0f);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
            T1FE_BOX(34.0f, T1FE_SY((int)y) + 0x34);
            for (m = 0; m < 2; m++) {
                g = (f32)(200 - T1FE_LATE(m)) / 20.0f;
                T1FE_MOVE(g, D_00369130[j] + 60, 196.0f);
                q = &b->fD4B0[j][1 - m];
                c = (int)(g * (f32)(0x80 - m * 0x30));
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, c, 0x3F800000);
                T1FE_BOX(34.0f, T1FE_SY((int)y) + 0x34);
            }
        }
    }
}
