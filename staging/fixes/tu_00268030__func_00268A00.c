/* What it is: draws the officer box into this frame's buffer, or hides it when its time is up: the frame, the gauge (cap f8 = 300 pixels, the shown value f6 counts down to f4), the kind's glyph, the officer's name and a bar behind the name.
 * func_00268A00 (0x268A00, 0x6B0, tu_00268030) - MATCH 425/425, batch 334 Part I (was 63.5%). Stays global (tu_001FEBA0.c calls it).
 *
 * Edits outside the function (FIRST, the fix does not compile to a match without them): func_001B04F0's parameter order
 * is (.., int alpha, f32 sx, f32 sy, int e, u32 *out), as func_001AFF60's. The sed lines:
 *   sed -i 's/int alpha, int e, f32 sx, f32 sy, u32 \*out/int alpha, f32 sx, f32 sy, int e, u32 *out/' src/cmnparts.c src/tu_001B5390.c src/tu_00268030.c
 *   sed -i 's/func_001B04F0(p, a, &v.q, col, alpha, 1, sx, sy, 0)/func_001B04F0(p, a, \&v.q, col, alpha, sx, sy, 1, 0)/' src/cmnparts.c
 *   sed -i 's/0x80, 1, 16.0f, 16.0f, NULL)/0x80, 16.0f, 16.0f, 1, NULL)/' src/tu_001B5390.c
 * What matched it: every sprite through one pointer `q = &p->q[k]` (as func_00268130), also in the two clearing loops;
 * x += out; before the last call; the order above; the parts object copied through its address. */
//@ func_00268A00 0x268a00
//== fix
void func_00268A00(void) {
    T268Rec *const r = &D_00583488;
    T268Part *p;
    CpObj *o;
    T268Quad *q;
    QVec v;
    u32 out;
    int f;
    int n;
    int i;
    int x;
    int l;
    int lw;
    f32 m;
    f32 sc;
    f32 w;
    f32 s;
    if (r->f0 == 0) {
        func_00268030();
        return;
    }
    f = SPR(int, 0x150);
    p = &D_005833E0[f]->part;
    {
        CpObj *t = &D_00583100.cp[f];
        o = *(CpObj **)&t;  /* a copy the compiler does not look through: r->fF is loaded after the stores to o */
    }
    if (r->f4 < r->f6) {
        r->f6--;
    }
    m = (f32)r->f8;
    sc = m / 1000.0f;
    w = 300.0f * sc;
    lw = (int)w;
    l = (int)(w * (f32)r->f6 / m);
    s = sc * ((f32)r->f4 / m);
    q = &p->q[11];
    q->xyz0 = T268_XYZ(T268_X(0x11), T268_Y2(0x19));
    q->xyz1 = T268_XYZ(T268_X(0x49), T268_Y2(0x51));
    o->f150 = T268_XYZ(T268_X(0x13), T268_Y2(0x16));
    o->f160 = T268_XYZ(T268_X(0x40), T268_Y2(0x4F));
    func_001AF1F0(o, r->fF, 1);
    q = &p->q[8];
    q->xyz0 = T268_XYZ(T268_X(0x2D), T268_Y2(0x23));
    q->xyz1 = T268_XYZ(T268_X(0x45), T268_Y2(0x31));
    q = &p->q[9];
    q->xyz0 = T268_XYZ(T268_X(0x45), T268_Y2(0x23));
    q->xyz1 = T268_XYZ(T268_X(lw + 0x45), T268_Y2(0x31));
    q = &p->q[10];
    q->xyz0 = T268_XYZ(T268_X(lw + 0x45), T268_Y2(0x23));
    q->xyz1 = T268_XYZ(T268_X(lw + 0x65), T268_Y2(0x31));
    q = &p->q[5];
    q->xyz0 = T268_XYZ(T268_X(0x43), T268_Y2(0x26));
    q->xyz1 = T268_XYZ(T268_X(lw + 0x43), T268_Y2(0x2E));
    q = &p->q[7];
    q->xyz0 = T268_XYZ(T268_X(0x43), T268_Y2(0x26));
    q->xyz1 = T268_XYZ(T268_X((int)(300.0f * s) + 0x43), T268_Y2(0x2E));
    if (r->fE == 1) {
        q->rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0x49, 0x4E, 0x4E, 0x3F800000);
    } else if (r->fE == 2) {
        q->rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0xC0, 0x4E, 0x4E, 0x3F800000);
    }
    q = &p->q[6];
    q->xyz0 = T268_XYZ(T268_X(0x43), T268_Y2(0x26));
    q->xyz1 = T268_XYZ(T268_X(l + 0x43), T268_Y2(0x2E));
    if (r->fE == 1) {
        q->rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0x49, 0x4E, 0x28, 0x3F800000);
    } else if (r->fE == 2) {
        q->rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0xC0, 0x4E, 0x28, 0x3F800000);
    }
    v.x = 72.0f;
    v.y = 46.0f;
    v.w = 0.0f;
    v.z = 0.0f;
    x = 0;
    n = func_001B04F0(p->q[2].hdr, D_004E2FBE[r->fE], &v, 5, 0x80, 16.0f, 16.0f, 1, &out);
    for (i = n; i < 1; i++) {
        q = &p->q[2] + i;
        q->xyz0 = 0;
        q->xyz1 = 0;
    }
    x += out + 0x10;
    v.x = (f32)(x + 0x48);
    n = func_001AFF60(p->q[3].hdr, r->fA, r->fC, &v.x, 5, 0x80, 16.0f, 16.0f, 1, &out);
    for (i = n; i < 2; i++) {
        q = &p->q[3] + i;
        q->xyz0 = 0;
        q->xyz1 = 0;
    }
    x += out;
    func_001AA340(p->q[0].hdr, 0x37, 0x2B, 0, x + 0x26, 0x18, 0x80, 1, 1);
    r->f0--;
}
