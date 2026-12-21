/* func_00202CA0 (0x202CA0, 0x9F0, FPU) -- PARKED, batch 205: best 67.0% (version xy_s, batch 290 Part B; batch 205: 58.1%, diff class:
   scheduling only - every instruction is there but 10, the order of the w[] loads differs),
   3 runs (under 70%: parked by the rule).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001FEBA0.c --variants nonmatching/tu_001FEBA0/func_00202CA0.c --short
   Player k's score panel per frame (the sibling of func_00202440, same T1FESc): counts the
   reset timer D_005834C8.f00 down (at 0: f1C = 4, base = cur), sums base / cur of the unit
   kinds not left out (GameState f4508[], as ScenePreBattle.c's func_002D0070), widths
   w = 108 * base / sum and v = 108 * cur / sum (the last one 108 minus the others), then
   f1C == 0: w = v * (1 - f00 / 60) (the bars grow); f1C 1..3: t = 0.5 * ((60 - f00) % 20) / 20
   (if t >= 1: t = 2 - t, w = v). Draws the three bars a[n] (x + 0xE + w[0] + ..), and over
   them b[n] with alpha 192 * t; b[0] / b[1] are full height only when f1C == 1 / 2 (else
   y1 = y0), b[2] always full height.
   Right at the first compile: the head, the sums (`f4508[(u32)i]`), the widths, the f1C
   branches. Fixed: the float tests as `0.0f < sb` and `1.0f <= t` (MWCC turns > / >= into
   the inverted c.le / c.lt with bc1t; the original has c.lt / c.le with bc1f).
   Left: from the bars on, the original loads w[] for a quad's second X before storing its
   xyz0 (and a[1]'s first X before b[0].rgbaq, b[2]'s before a[2].xyz1); ours loads them
   after. int or long locals for the X words (computed before the stores, as ScenePreBattle's
   xm / xl) made it much worse (31-35%, 612 instructions: the locals are shared).
   Next ideas: one X local per quad only where the original hoists; T1FE_X as an inline
   function; the w[] values copied to scalar locals first.
   Batch 290 Part B (the GS-word form, 1 run of 6): best 67.0% [order], version xy_s (put in by
   batch 269 Part C; was 58.1%, the old best is now version b205) - every XYZ word as `xv =
   T1FE_X(<x>); ya = (u64)T1FE_Y(<y>) << 16; q->xyzN = (u64)xv | ya | ((u64)0xFFFE << 32);` with
   `int xv; s64 ya;` (one ya for all sixteen words); the y local before xv: 54.5%; the y local alone
   (x in place), one or two y locals, s64 / u64: 54.8%. Left: the w[] loads (the original's lead
   above stands).
   Batch 291 Part B (no run): the 7/6 product already casts the screen y,
   `1.1666666f * (f32)(y + 4)`, and the original adds the 4 as an int before its cvt.s.w
   (0x202FA0), so the func_0018B1B0 / func_00181470 cast form has nothing to change here.
*/
//@ func_00202CA0 0x202ca0
typedef struct {
    u8 pad0000[0x4508];
    u8 f4508[3];        /* 0x4508 per unit kind: set = left out (ScenePreBattle.c's PbGs) */
} T1FEGs;
#define T1FE_GS ((T1FEGs *)&D_004DEAB0)
//== xy_s
void func_00202CA0(int k, int x, int y) {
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
    long x0;
    long x1;
    s64 ya;
    s64 yb;
    int xv;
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
        xv = T1FE_X(x + 0xE);
        ya = (u64)T1FE_Y(y0) << 16;
        q->xyz0 = (u64)xv | ya | ((u64)0xFFFE << 32);
        xv = T1FE_X(w[0] + (x + 0xE));
        ya = (u64)T1FE_Y(y0 + 3) << 16;
        q->xyz1 = (u64)xv | ya | ((u64)0xFFFE << 32);
        q = &b->f9CF0[k].b[0];
        if (s->f1C == 1) {
            xv = T1FE_X(x + 0xE);
            ya = (u64)T1FE_Y(y0) << 16;
            q->xyz0 = (u64)xv | ya | ((u64)0xFFFE << 32);
            xv = T1FE_X(w[0] + (x + 0xE));
            ya = (u64)T1FE_Y(y0 + 3) << 16;
            q->xyz1 = (u64)xv | ya | ((u64)0xFFFE << 32);
        } else {
            xv = T1FE_X(x + 0xE);
            ya = (u64)T1FE_Y(y0) << 16;
            q->xyz0 = (u64)xv | ya | ((u64)0xFFFE << 32);
            xv = T1FE_X(w[0] + (x + 0xE));
            ya = (u64)T1FE_Y(y0) << 16;
            q->xyz1 = (u64)xv | ya | ((u64)0xFFFE << 32);
        }
        al = (int)(192.0f * t);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x14, 0x1D, 0x51, al, 0x3F800000);
        q = &b->f9CF0[k].a[1];
        xv = T1FE_X(w[0] + (x + 0xE));
        ya = (u64)T1FE_Y(y0) << 16;
        q->xyz0 = (u64)xv | ya | ((u64)0xFFFE << 32);
        xv = T1FE_X(w[1] + (w[0] + (x + 0xE)));
        ya = (u64)T1FE_Y(y0 + 3) << 16;
        q->xyz1 = (u64)xv | ya | ((u64)0xFFFE << 32);
        q = &b->f9CF0[k].b[1];
        if (s->f1C == 2) {
            xv = T1FE_X(w[0] + (x + 0xE));
            ya = (u64)T1FE_Y(y0) << 16;
            q->xyz0 = (u64)xv | ya | ((u64)0xFFFE << 32);
            xv = T1FE_X(w[1] + (w[0] + (x + 0xE)));
            ya = (u64)T1FE_Y(y0 + 3) << 16;
            q->xyz1 = (u64)xv | ya | ((u64)0xFFFE << 32);
        } else {
            xv = T1FE_X(w[0] + (x + 0xE));
            ya = (u64)T1FE_Y(y0) << 16;
            q->xyz0 = (u64)xv | ya | ((u64)0xFFFE << 32);
            xv = T1FE_X(w[1] + (w[0] + (x + 0xE)));
            ya = (u64)T1FE_Y(y0) << 16;
            q->xyz1 = (u64)xv | ya | ((u64)0xFFFE << 32);
        }
        q->rgbaq = SCE_GS_SET_RGBAQ(0x32, 0x03, 0x00, al, 0x3F800000);
        q = &b->f9CF0[k].a[2];
        xv = T1FE_X(w[1] + (w[0] + (x + 0xE)));
        ya = (u64)T1FE_Y(y0) << 16;
        q->xyz0 = (u64)xv | ya | ((u64)0xFFFE << 32);
        xv = T1FE_X(w[2] + (w[1] + (w[0] + (x + 0xE))));
        ya = (u64)T1FE_Y(y0 + 3) << 16;
        q->xyz1 = (u64)xv | ya | ((u64)0xFFFE << 32);
        q = &b->f9CF0[k].b[2];
        xv = T1FE_X(w[1] + (w[0] + (x + 0xE)));
        ya = (u64)T1FE_Y(y0) << 16;
        q->xyz0 = (u64)xv | ya | ((u64)0xFFFE << 32);
        xv = T1FE_X(w[2] + (w[1] + (w[0] + (x + 0xE))));
        ya = (u64)T1FE_Y(y0 + 3) << 16;
        q->xyz1 = (u64)xv | ya | ((u64)0xFFFE << 32);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x3F, 0x32, 0x00, al, 0x3F800000);
    }
}
//== b205
void func_00202CA0(int k, int x, int y) {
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
    long x0;
    long x1;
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
        q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(x + 0xE), T1FE_Y(y0), 0xFFFE);
        q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(w[0] + (x + 0xE)), T1FE_Y(y0 + 3), 0xFFFE);
        q = &b->f9CF0[k].b[0];
        if (s->f1C == 1) {
            q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(x + 0xE), T1FE_Y(y0), 0xFFFE);
            q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(w[0] + (x + 0xE)), T1FE_Y(y0 + 3), 0xFFFE);
        } else {
            q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(x + 0xE), T1FE_Y(y0), 0xFFFE);
            q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(w[0] + (x + 0xE)), T1FE_Y(y0), 0xFFFE);
        }
        al = (int)(192.0f * t);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x14, 0x1D, 0x51, al, 0x3F800000);
        q = &b->f9CF0[k].a[1];
        q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(w[0] + (x + 0xE)), T1FE_Y(y0), 0xFFFE);
        q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(w[1] + (w[0] + (x + 0xE))), T1FE_Y(y0 + 3), 0xFFFE);
        q = &b->f9CF0[k].b[1];
        if (s->f1C == 2) {
            q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(w[0] + (x + 0xE)), T1FE_Y(y0), 0xFFFE);
            q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(w[1] + (w[0] + (x + 0xE))), T1FE_Y(y0 + 3), 0xFFFE);
        } else {
            q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(w[0] + (x + 0xE)), T1FE_Y(y0), 0xFFFE);
            q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(w[1] + (w[0] + (x + 0xE))), T1FE_Y(y0), 0xFFFE);
        }
        q->rgbaq = SCE_GS_SET_RGBAQ(0x32, 0x03, 0x00, al, 0x3F800000);
        q = &b->f9CF0[k].a[2];
        q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(w[1] + (w[0] + (x + 0xE))), T1FE_Y(y0), 0xFFFE);
        q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(w[2] + (w[1] + (w[0] + (x + 0xE)))), T1FE_Y(y0 + 3), 0xFFFE);
        q = &b->f9CF0[k].b[2];
        q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(w[1] + (w[0] + (x + 0xE))), T1FE_Y(y0), 0xFFFE);
        q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(w[2] + (w[1] + (w[0] + (x + 0xE)))), T1FE_Y(y0 + 3), 0xFFFE);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x3F, 0x32, 0x00, al, 0x3F800000);
    }
}
