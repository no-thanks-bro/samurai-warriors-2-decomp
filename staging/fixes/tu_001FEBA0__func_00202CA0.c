/* What it does: draws player k's score panel per frame: counts the reset timer of the score block
   down, turns the base and current counts of the three unit kinds into bar widths (108 units in
   all, growing after a reset) and sets the three bars and the blinking bars over them.
   MATCH (batch 332; was 67.0%). The X word of each vertex must be complete (sign-extended to
   long) before the division of the Y word starts: an inline with a long local for X; every one
   of the sixteen words goes through it. The second X starts with w[0], the later ones with
   x + 0xE. Outside the function: static (only func_00204790 calls it), the type T1FEGs with its
   macro T1FE_GS, the inline t1fe_xyz. */
typedef struct {
    u8 pad0000[0x4508];
    u8 f4508[3];        /* 0x4508 per unit kind: set = left out (ScenePreBattle.c's PbGs) */
} T1FEGs;
#define T1FE_GS ((T1FEGs *)&D_004DEAB0)
/* a vertex word: the X word is finished before the Y word's division */
static inline u64 t1fe_xyz(int x, int y) {
    long xw = T1FE_X(x);
    return SCE_GS_SET_XYZ(xw, T1FE_Y(y), 0xFFFE);
}
//@ func_00202CA0 0x202ca0
//== fix
static void func_00202CA0(int k, int x, int y) {
    T1FEBuf *b = D_005833E0[SPR(int, 0x150)];
    T1FEScore *const s = &D_005834C8;
    int i;
    int w[3];
    int v[3];
    f32 sb;
    f32 sc;
    f32 t;
    f32 a;
    int y0;
    T1FEQuad *q;
    int al;
    if (s->f00 > 0) {
        if (--s->f00 == 0) {
            s->f1C = 4;
            s->base[0] = s->cur[0];
            s->base[1] = s->cur[1];
            s->base[2] = s->cur[2];
        }
    }
    sb = 0.0f;
    sc = 0.0f;
    for (i = 0; i < 3; i++) {
        if (!T1FE_GS->f4508[(u32)i]) {
            sb += (f32)s->base[i];
            sc += (f32)s->cur[i];
        }
        w[i] = 0;
        v[i] = 0;
    }
    if (0.0f < sb) {
        if (!T1FE_GS->f4508[0]) {
            w[0] = (int)(108.0f * (f32)s->base[0] / sb);
            v[0] = (int)(108.0f * (f32)s->cur[0] / sc);
        }
        if (s->cur[2] > 0) {
            if (!T1FE_GS->f4508[1]) {
                w[1] = (int)(108.0f * (f32)s->base[1] / sb);
                v[1] = (int)(108.0f * (f32)s->cur[1] / sc);
            }
            if (!T1FE_GS->f4508[2]) {
                w[2] = 108 - w[1] - w[0];
                v[2] = 108 - v[1] - v[0];
            }
        } else if (!T1FE_GS->f4508[1]) {
            w[1] = 108 - w[0];
            v[1] = 108 - v[0];
        }
        if (s->f1C == 0) {
            t = (f32)s->f00 / 60.0f;
            a = 1.0f - t;
            w[0] = (int)(a * (f32)v[0]);
            w[1] = (int)(a * (f32)v[1]);
            w[2] = (int)(a * (f32)v[2]);
        } else if (s->f1C < 4) {
            t = 0.5f * ((f32)((60 - s->f00) % 20) / 20.0f);
            if (1.0f <= t) {
                t = 2.0f - t;
                w[0] = v[0];
                w[1] = v[1];
                w[2] = v[2];
            }
        }
        y0 = (int)(1.1666666f * (f32)(y + 4));
        q = &b->f9CF0[k].a[0];
        q->xyz0 = t1fe_xyz(x + 0xE, y0);
        q->xyz1 = t1fe_xyz(w[0] + (x + 0xE), y0 + 3);
        q = &b->f9CF0[k].b[0];
        if (s->f1C == 1) {
            q->xyz0 = t1fe_xyz(x + 0xE, y0);
            q->xyz1 = t1fe_xyz(w[0] + (x + 0xE), y0 + 3);
        } else {
            q->xyz0 = t1fe_xyz(x + 0xE, y0);
            q->xyz1 = t1fe_xyz(w[0] + (x + 0xE), y0);
        }
        al = (int)(192.0f * t);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x14, 0x1D, 0x51, al, 0x3F800000);
        q = &b->f9CF0[k].a[1];
        q->xyz0 = t1fe_xyz(x + 0xE + w[0], y0);
        q->xyz1 = t1fe_xyz(w[1] + (x + 0xE + w[0]), y0 + 3);
        q = &b->f9CF0[k].b[1];
        if (s->f1C == 2) {
            q->xyz0 = t1fe_xyz(x + 0xE + w[0], y0);
            q->xyz1 = t1fe_xyz(w[1] + (x + 0xE + w[0]), y0 + 3);
        } else {
            q->xyz0 = t1fe_xyz(x + 0xE + w[0], y0);
            q->xyz1 = t1fe_xyz(w[1] + (x + 0xE + w[0]), y0);
        }
        q->rgbaq = SCE_GS_SET_RGBAQ(0x32, 0x03, 0x00, al, 0x3F800000);
        q = &b->f9CF0[k].a[2];
        q->xyz0 = t1fe_xyz(w[1] + (x + 0xE + w[0]), y0);
        q->xyz1 = t1fe_xyz(w[2] + (w[1] + (x + 0xE + w[0])), y0 + 3);
        q = &b->f9CF0[k].b[2];
        q->xyz0 = t1fe_xyz(w[1] + (x + 0xE + w[0]), y0);
        q->xyz1 = t1fe_xyz(w[2] + (w[1] + (x + 0xE + w[0])), y0 + 3);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x3F, 0x32, 0x00, al, 0x3F800000);
    }
}
