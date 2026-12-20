/* func_00277A00 (tu_002691D0, 0x550, FPU): best 48.8% (batch 257 Part D, one run: r taken from the
   symbol before h as statements, `r = &D_00583100.r[k]; h = &D_00583100;` with h not const - the
   form that matched three siblings in batch 294 - one instruction more; 48.5% with h first).
   PARKED by batch 226 after 3 runs (+ one
   pragma_variants run, --set all: no gain). A --variants file against
   src/tu_002691D0.c (the staging file of batch 226 was staging/tu_0026A1B0.c). The KO-count digits: v rounded down to
   a multiple of 50, its digit count (func_001A7980) into r->f28, the start position from
   func_00276980 (half size 6.4 for two players, else 12.8), then per digit and per buffer
   one strip f14F0[4 - j] with the digit's cell of the font (u = d % 5 * 40 + 200,
   w = d / 5 * 48).

   It has the same frame 0xC0 and the same head up to the call of func_00276980).
   What made it (21% -> 48.5%):
   - func_00276980 made `static` in the unit (defined above): MWCC then keeps n in t6 and
     36 * (n - 1) in f3 across the call, as the original does (before: s7 and f20 with a
     larger frame);
   - `y = (int)py;` in each arm and T26A_SY(y) there: the original computes the / 480 of
     the y in each arm (only (int)py * 640 is hoisted); with T26A_SY((int)py) written in
     both arms MWCC hoists the whole y out of both loops;
   - n = r->f28 read back once after the store (lbu into t6), the UV fields as `<< 4 | 8`.
   Still wrong: k in s2 / r in s1 (original k s1, r s2), the order of the k * 44 head,
   and the register colouring of the loop body.
   Batch 237 (one run): all 720 orders of the declarations of h, r, two, off, n, j: 48.5%
   each - the declaration order does not move it.
   Next: the head order
   (r = &h->r[k] before / after off = 0 / two = 0). */
#define T26A_TU(t) ((t) * 16 + 8)
#define T26A_TO(t) ((t) << 4 | 8)
int func_001A7980(int v);
//@ func_00277A00 0x277a00
//== best
void func_00277A00(int k, int v) {
    T26AHud *h;
    T26ARec *r;
        int two;
        int off;
        f32 px;
        f32 py;
        int n;
        int j;
        int i;
        int d;
        int u;
        int w;
        int x;
        int y;
        T26AStrip *s;
    two = 0;
    off = 0;
    r = &D_00583100.r[k];
    h = &D_00583100;
    if (D_004E2F70[0] & 2) {
        off = (k == 0) ? 0 : 0xC0;
        two = 1;
    }
    r->f29 = 0;
    v = v / 50 * 50;
    r->f28 = func_001A7980(v);
    n = r->f28;
    if (two) {
        func_00276980(&px, &py, 40.0f + 36.0f * (f32)(n - 1), 48.0f, 6.4f, 6.4f);
        px += 6.4f * (36.0f * (f32)(n - 1));
    } else {
        func_00276980(&px, &py, 40.0f + 36.0f * (f32)(n - 1), 48.0f, 12.8f, 12.8f);
        px += 12.8f * (36.0f * (f32)(n - 1));
    }
    py += (f32)off;
    for (j = 0; j < n; j++) {
        d = v % 10;
        u = d % 5 * 40 + 200;
        w = d / 5 * 48;
        v /= 10;
        for (i = 0; i < 2; i++) {
            s = &h->buf[i]->part[k].f14F0[4 - j];
            if (two) {
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0, 0x3F800000);
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                s->v[1].uv = SCE_GS_SET_UV(T26A_TO(u + 0x27), T26A_TO(w));
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 0x2F));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 0x27), T26A_TO(w + 0x2F));
                y = (int)py;
                s->v[0].xyz = T26A_XYZ(T26A_X((int)px), T26A_Y8(T26A_SY(y)));
                s->v[1].xyz = T26A_XYZ(T26A_X((int)px + 0x100), T26A_Y8(T26A_SY(y)));
                s->v[2].xyz = T26A_XYZ(T26A_X((int)px), T26A_Y8(T26A_SY(y) + 0x165));
                s->v[3].xyz = T26A_XYZ(T26A_X((int)px + 0x100), T26A_Y8(T26A_SY(y) + 0x165));
                px -= 230.4f;
            } else {
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0, 0x3F800000);
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                s->v[1].uv = SCE_GS_SET_UV(T26A_TO(u + 0x27), T26A_TO(w));
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 0x2F));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 0x27), T26A_TO(w + 0x2F));
                y = (int)py;
                s->v[0].xyz = T26A_XYZ(T26A_X((int)px), T26A_Y8(T26A_SY(y)));
                s->v[1].xyz = T26A_XYZ(T26A_X((int)px + 0x200), T26A_Y8(T26A_SY(y)));
                s->v[2].xyz = T26A_XYZ(T26A_X((int)px), T26A_Y8(T26A_SY(y) + 0x2CB));
                s->v[3].xyz = T26A_XYZ(T26A_X((int)px + 0x200), T26A_Y8(T26A_SY(y) + 0x2CB));
                px -= 460.8f;
            }
        }
    }
}
