/* func_0026EBA0 (tu_002691D0, 0xBB0, FPU): best 46.4%. PARKED by batch 237 after 3 runs.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_002691D0.c --variants nonmatching/tu_002691D0/func_0026EBA0.c
   The KO counter's rolling digits: func_0026B840 / func_0026A9A0 by r->f26 < 4, the digit
   count of r->f18 (func_001A7980), the target c = f18 + 100 / 10 / 1 by f10 - f18; per digit j
   (x = 432 - j * 27) a steady strip f410[4 - j] when the digit does not change (or f24 == 0,
   or mode < 4), else the roll: the flash quad fAA0[4 - j] for t = 11 - f24 - 2j in 0..3, the
   two halves f640[4 - j][0/1] fading out for t in 3..9 ((t - 3) / 7, y = 24 f f, g = 16 f f),
   the new digit fading in for t in 8..11 ((t - 8) / 4); then the f24 countdown and the f18
   step, func_00277A00 when f18 / 50 changes. Semantics believed right (740 of 746 insns, the
   same branches); the difference is register colouring / scheduling and the frame (0x1B0 in
   the original: four more quad spill slots, the original spills g at once - sq / lq 0xA0).
   Runs: base 44.8% (COND / DEC / LT forms: no change); 120 declaration orders x the f3C0
   pointer: 46.0%; the order of d, x, u, w, e and d == e / e == d: 46.4%.
   Next: the six 64-bit GS constants the original keeps in quad stack slots (0x120-0x190)
   as u64 locals set before the loop, and the fade block's xyz values as locals. */
#define T26A_TO(t) ((t) << 4 | 8)
int func_001A7980(int v);
//@ func_0026EBA0 0x26eba0
//== best
void func_0026EBA0(int k) {
    T26ABuf *b;
    int c;
    int j;
    int a;
    T26ARec *r;
    int n;
    int dd;
    int x;
    int t;
    int d;
    int e;
    int u;
    int w;
    int g;
    int y;
    f32 f;
    T26AStrip *s;
    T26AQuad *q;
    u64 col;
    b = D_005833E0[SPR(int, 0x150)];
    r = &D_00583100.r[k];
    if (r->f26 < 4) {
        func_0026B840(k);
    } else {
        func_0026A9A0(k);
    }
    n = func_001A7980(r->f18);
    a = r->f18;
    dd = r->f10 - a;
    if (dd >= 100) {
        c = a + 100;
    } else if (dd >= 10) {
        c = a + 10;
    } else if (dd > 0) {
        c = a + 1;
    } else {
        c = a;
    }
    for (j = 0; j < n; j++) {
        d = a % 10;
                x = 432 - j * 27;
                u = d % 5 * 40 + 200;
                w = d / 5 * 48;
                e = c % 10;
        if (d == e || r->f24 == 0 || r->f26 < 4) {
            q = &b->part[k].f3C0;
            if (r->f26 < 4) {
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x20, 0x3F800000);
            } else {
                q->rgbaq = T26A_GREY;
            }
            s = &b->part[k].f410[4 - j];
            s->rgbaq = T26A_GREY;
            s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
            s->v[1].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w));
            s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 48));
            s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w + 48));
            s->v[0].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0x174));
            s->v[1].xyz = T26A_XYZ(T26A_X(x + 0x24), T26A_Y8(0x174));
            s->v[2].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(0x1A5));
            s->v[3].xyz = T26A_XYZ(T26A_X(x + 0x24), T26A_Y8(0x1A5));
            if (r->f26 < 4) {
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x20, 0x3F800000);
            }
            q = &b->part[k].fAA0[4 - j];
            q->xyz0 = 0;
            q->xyz1 = 0;
            s = &b->part[k].f640[4 - j][0];
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
            s = &b->part[k].f640[4 - j][1];
            s->v[0].xyz = 0;
            s->v[1].xyz = 0;
            s->v[2].xyz = 0;
            s->v[3].xyz = 0;
        } else {
            t = 11 - r->f24 - j * 2;
            if (t >= 0 && t < 4) {
                q = &b->part[k].fAA0[4 - j];
                q->uv0 = SCE_GS_SET_UV(T26A_TO(0x1E8), T26A_TO(t * 28 + 0x38));
                q->uv1 = SCE_GS_SET_UV(T26A_TO(0x1FF), T26A_TO(t * 28 + 0x54));
                q->xyz0 = T26A_XYZ(T26A_X(x - 0x24), T26A_Y8(0x150));
                q->xyz1 = T26A_XYZ(T26A_X(x + 0x3C), T26A_Y8(0x1D2));
            } else {
                q = &b->part[k].fAA0[4 - j];
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
            if (t >= 3 && t < 10) {
                f = (f32)(t - 3) / 7.0f;
                col = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - f)), 0x3F800000);
                s = &b->part[k].f640[4 - j][0];
                s->rgbaq = col;
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                s->v[1].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w));
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 48));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w + 48));
                y = (int)(24.0f * f * f);
                g = (int)(16.0f * f * f);
                s->v[0].xyz = T26A_XYZ(T26A_X(x + g), T26A_Y8(T26A_SY(320 - y)));
                s->v[1].xyz = T26A_XYZ(T26A_X(x + g + 0x24), T26A_Y8(T26A_SY(320 - y)));
                s->v[2].xyz = T26A_XYZ(T26A_X(x + g), T26A_Y8(T26A_SY(320 - y) + 0x31));
                s->v[3].xyz = T26A_XYZ(T26A_X(x + g + 0x24), T26A_Y8(T26A_SY(320 - y) + 0x31));
                s->v[3].xyz = s->v[2].xyz;
                s = &b->part[k].f640[4 - j][1];
                s->rgbaq = col;
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                s->v[1].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w));
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 48));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w + 48));
                s->v[0].xyz = T26A_XYZ(T26A_X(x - g), T26A_Y8(T26A_SY(y + 320)));
                s->v[1].xyz = T26A_XYZ(T26A_X(x - g + 0x24), T26A_Y8(T26A_SY(y + 320)));
                s->v[2].xyz = T26A_XYZ(T26A_X(x - g), T26A_Y8(T26A_SY(y + 320) + 0x31));
                s->v[3].xyz = T26A_XYZ(T26A_X(x - g + 0x24), T26A_Y8(T26A_SY(y + 320) + 0x31));
                s->v[0].xyz = s->v[1].xyz;
                s = &b->part[k].f410[4 - j];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
            } else {
                s = &b->part[k].f640[4 - j][0];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
                s = &b->part[k].f640[4 - j][1];
                s->v[0].xyz = 0;
                s->v[1].xyz = 0;
                s->v[2].xyz = 0;
                s->v[3].xyz = 0;
            }
            if (t >= 8 && t < 12) {
                s = &b->part[k].f410[4 - j];
                f = (f32)(t - 8) / 4.0f;
                u = e % 5 * 40 + 200;
                w = e / 5 * 48;
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * f), 0x3F800000);
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                s->v[1].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w));
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 48));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 40), T26A_TO(w + 48));
                y = (int)(4.0f * f);
                s->v[0].xyz = T26A_XYZ(T26A_X(x - y), T26A_Y8(T26A_SY(y + 320)));
                s->v[1].xyz = T26A_XYZ(T26A_X(x - y + 0x24), T26A_Y8(T26A_SY(y + 320)));
                s->v[2].xyz = T26A_XYZ(T26A_X(x - y), T26A_Y8(T26A_SY(y + 320) + 0x31));
                s->v[3].xyz = T26A_XYZ(T26A_X(x - y + 0x24), T26A_Y8(T26A_SY(y + 320) + 0x31));
            }
        }
        a /= 10;
        c /= 10;
    }
    if (r->f24 > 0) {
        r->f24--;
                if (r->f24 == 0) {
            a = r->f18;
            dd = r->f10 - a;
            if (dd >= 100) {
                r->f18 = a + 100;
            } else if (dd >= 10) {
                r->f18 = a + 10;
            } else if (dd > 0) {
                r->f18 = a + 1;
            }
            if (r->f18 < r->f10) {
                r->f24 = 11;
            }
            if (a / 50 != r->f18 / 50) {
                func_00277A00(k, r->f18);
            }
        }
    }
}
