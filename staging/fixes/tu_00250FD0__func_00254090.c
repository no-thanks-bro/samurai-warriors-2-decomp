/* func_00254090 (0x254090, 0x3B0) -- MATCH against src/tu_00250FD0.c (batch 334 Part E).
   What it is: writes one gauge into its packet: the dark strip (150 wide at cap 1000) and the fill of value v in the side's colour.
   What made it match: the Y word of each XYZ read as volatile (as in func_00252FC0), the half alpha
   as `al / 2`, and the strip's width put back into `w` (no local of its own).
   Outside the function: the prototype becomes static (its one caller is func_00254440). */
//@ func_00254090 0x254090
//== fix
static void func_00254090(int side, int v, int cap, QVec *pos, u8 al) {
    T250St *const s = &D_005833E8;
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    f32 w = 150.0f * cap / 1000.0f;
    f32 x = 150.0f * v / 1000.0f;
    if (v) {
        T250Bar *r = &b->bar[s->n];
        T250Strip *g = &r->bar;
        T250Quad *q = &r->fill;
        QVec p;
        T250IVec i0;
        T250IVec i1;
        T250IVec i2;
        T250IVec i3;
        T250IVec i4;
        T250IVec i5;
        u64 c;
        u8 *cl;
        vu0CopyVector(&p, pos);
        /* from here on the width on screen */
        w = 0.8f * (4.0f + w);
        p.x = p.x - 0.5f * w;
        vu0FTOI4Vector(&i0, &p);
        i0.z >>= 4;
        p.x += w;
        g->v[0].xyz = SCE_GS_SET_XYZ(i0.x, *(volatile int *)&i0.y, i0.z);
        vu0FTOI4Vector(&i1, &p);
        i1.z >>= 4;
        g->v[1].xyz = SCE_GS_SET_XYZ(i1.x, *(volatile int *)&i1.y, i1.z);
        p.x -= w;
        p.y += 3.0f;
        vu0FTOI4Vector(&i2, &p);
        i2.z >>= 4;
        g->v[2].xyz = SCE_GS_SET_XYZ(i2.x, *(volatile int *)&i2.y, i2.z);
        p.x += w;
        vu0FTOI4Vector(&i3, &p);
        i3.z >>= 4;
        g->v[3].xyz = SCE_GS_SET_XYZ(i3.x, *(volatile int *)&i3.y, i3.z);
        c = SCE_GS_SET_RGBAQ(8, 8, 8, al / 2, 0x3F800000);
        g->v[0].rgbaq = c;
        g->v[1].rgbaq = c;
        g->v[2].rgbaq = c;
        g->v[3].rgbaq = c;
        if (side == 0) {
            cl = D_00377CD0[0];
        } else if (side == 1) {
            cl = D_00377CD0[1];
        } else if (side == 2) {
            cl = D_00377CD0[2];
        }
        q->rgbaq = SCE_GS_SET_RGBAQ(cl[0], cl[1], cl[2], al, 0x3F800000);
        vu0CopyVector(&p, pos);
        p.x = p.x - 0.5f * w;
        p.x += 1.6f;
        p.y += 1.0f;
        vu0FTOI4Vector(&i4, &p);
        i4.z >>= 4;
        q->xyz0 = SCE_GS_SET_XYZ(i4.x, *(volatile int *)&i4.y, i4.z);
        p.x += t250_fmax(1.0f, 0.8f * x);
        p.y += 1.0f;
        vu0FTOI4Vector(&i5, &p);
        i5.z >>= 4;
        q->xyz1 = SCE_GS_SET_XYZ(i5.x, i5.y, i5.z);
    }
}
