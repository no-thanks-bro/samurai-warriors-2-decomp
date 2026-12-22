/* Starts player k's KO count display: v rounded down to a multiple of 50, its digits laid out at
   their first size with alpha 0 in both frame buffers (one player / two players at half the size).
   func_00277A00 (tu_002691D0, 0x277A00, 0x550) -- MATCH, batch 322 Part B (was parked at 48.8%,
   batches 226 / 257).
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_002691D0__func_00277A00.c
   Edits outside the function:
   - none in config/units.csv, no new type, macro or prototype;
   - the unit's head comment says 25 functions: with this one all 25 are C;
   - the two callers (func_0026EBA0 / func_0026F750) are in this unit: `static` in the
     definition and in the prototype (line 164 of the unit) matches too, 25/25 with data OK. */
//@ func_00277A00 0x277a00
//== fix
void func_00277A00(int k, int v) {
    T26AHud *const h = &D_00583100;
    T26ARec *r = &h->r[k];
    int off = 0;
    int two = 0;
    f32 px;
    f32 py;
    int x;
    int y;
    int d;
    int u;
    int w;
    int n;
    int i;
    int j;
    T26AStrip *s;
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
                x = (int)px;
                y = (int)py;
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0, 0x3F800000);
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                /* the two halves in this order here only, as in func_0026EBA0 */
                s->v[1].uv = (u64)T26A_TO(w) << 16 | (u64)T26A_TO(u + 39);
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 47));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 39), T26A_TO(w + 47));
                s->v[0].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
                s->v[1].xyz = T26A_XYZ(T26A_X(x + 0x100), T26A_Y8(T26A_SY(y)));
                s->v[2].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y) + 0x165));
                s->v[3].xyz = T26A_XYZ(T26A_X(x + 0x100), T26A_Y8(T26A_SY(y) + 0x165));
                px -= 36.0f * 6.4f;
            } else {
                x = (int)px;
                y = (int)py;
                s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0, 0x3F800000);
                s->v[0].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w));
                s->v[1].uv = (u64)T26A_TO(w) << 16 | (u64)T26A_TO(u + 39);
                s->v[2].uv = SCE_GS_SET_UV(T26A_TO(u), T26A_TO(w + 47));
                s->v[3].uv = SCE_GS_SET_UV(T26A_TO(u + 39), T26A_TO(w + 47));
                s->v[0].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y)));
                s->v[1].xyz = T26A_XYZ(T26A_X(x + 0x200), T26A_Y8(T26A_SY(y)));
                s->v[2].xyz = T26A_XYZ(T26A_X(x), T26A_Y8(T26A_SY(y) + 0x2CB));
                s->v[3].xyz = T26A_XYZ(T26A_X(x + 0x200), T26A_Y8(T26A_SY(y) + 0x2CB));
                px -= 36.0f * 12.8f;
            }
        }
    }
}
