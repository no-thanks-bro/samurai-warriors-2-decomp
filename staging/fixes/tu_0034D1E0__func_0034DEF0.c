/* func_0034DEF0 (0x34DEF0, 0x780) -- MATCH against src/tu_0034D1E0.c (batch 334 Part D).
   What it is: a nine-slice frame, nine GS sprites into the packet p (0x50 bytes each) for a box at
   x / y of w x h, cut by the layout table D_00399FC0[k].
   What made it match: the inner width / height and the second column / row as locals that are set
   where they are first needed (between two sprites, not at the head), x + lw / sy + th written out
   until then; mw / mh are locals set before the first sprite that uses them.
   Outside the function: static (only func_0034E670 calls it), the macros T34D_YS / T34D_SPR. */
/* a y already scaled by T34D_SY */
#define T34D_YS(s) (((s) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define T34D_FUV(u, v) SCE_GS_SET_UV((u) * 16 | 8, (v) * 16 | 8)
#define T34D_FXYZ(x, y) SCE_GS_SET_XYZ(T34D_X(x), T34D_YS(y), 0xFFFE - z)
/* sprite n of the frame: colour, both UV words, the first corner; T34D_END its second corner */
#define T34D_SPR(n, x0, y0, u0, v0, u1, v1)                                              \
    p[(n) * 10 + 4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);              \
    p[(n) * 10 + 5] = T34D_FUV(u0, v0);                                                   \
    p[(n) * 10 + 7] = T34D_FUV(u1, v1);                                                   \
    p[(n) * 10 + 6] = T34D_FXYZ(x0, y0);
#define T34D_END(n, x1, y1) p[(n) * 10 + 8] = T34D_FXYZ(x1, y1);
//@ func_0034DEF0 0x34DEF0
//== fix
static void func_0034DEF0(u64 *p, int x, int y, int z, int w, int h, int alpha, int k) {
    int sy;
    int lw, rw, th, bh;
    int mw, mh;     /* the middle column's / row's texels */
    int iw, ih;     /* the middle column's / row's size on the screen */
    int x1, x2;
    int y1, y2;
    sy = T34D_SY(y);
    h = T34D_SY(h);
    if (w < 8) {
        w = 8;
    }
    if (h < 8) {
        h = 8;
    }
    rw = D_00399FC0[k].rw;
    lw = D_00399FC0[k].lw;
    bh = D_00399FC0[k].bh;
    th = D_00399FC0[k].th;
    T34D_SPR(0, x, sy, 0, 0, lw, th)
    T34D_END(0, x + lw, sy + th)
    mw = D_00399FC0[k].mw;
    x1 = x + lw;
    T34D_SPR(1, x1, sy, lw, 0, mw + lw, th)
    iw = w - lw - rw;
    x2 = iw + x1;
    T34D_END(1, x2, sy + th)
    y1 = sy + th;
    T34D_SPR(2, x2, sy, mw + lw, 0, rw + (mw + lw), th)
    T34D_END(2, rw + x2, y1)
    mh = D_00399FC0[k].mh;
    T34D_SPR(3, x, y1, 0, 8, lw, mh + 8)
    ih = h - th - bh;
    y2 = ih + y1;
    T34D_END(3, x1, y2)
    T34D_SPR(4, x1, y1, lw, 8, mw + lw, mh + 8)
    T34D_END(4, x2, y2)
    T34D_SPR(5, x2, y1, mw + lw, 8, rw + (mw + lw), mh + 8)
    T34D_END(5, rw + x2, y2)
    T34D_SPR(6, x, sy + h - th, 0, 0x10, lw, bh + 0x10)
    T34D_END(6, x1, bh + (sy + h - th))
    T34D_SPR(7, x1, sy + h - th, lw, 0x10, mw + lw, bh + 0x10)
    T34D_END(7, x2, bh + (sy + h - th))
    T34D_SPR(8, x2, sy + h - th, mw + lw, 0x10, rw + (mw + lw), bh + 0x10)
    T34D_END(8, rw + x2, bh + (sy + h - th))
}
