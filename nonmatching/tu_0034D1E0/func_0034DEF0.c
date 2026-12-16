/* func_0034DEF0 (0x34DEF0, 0x780) -- PARKED, batch 223: best 21.5% (653 bad, comp 476 vs orig 480).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0034D1E0.c --variants nonmatching/tu_0034D1E0/func_0034DEF0.c --short
   A nine-slice frame: nine GS sprites into the packet p (0x50 bytes each, from p + 0x20: RGBAQ,
   UV0, XYZ0, UV1, XYZ1 - stored in the order RGBAQ, UV0, UV1, XYZ0, XYZ1) for a box at x / y of
   w x h (h and y scaled by T34D_SY, w and the scaled h at least 8), depth 0xFFFE - z, alpha, frame
   kind k: the layout table D_00399FC0[k] (6 ints, 0x18 apart - lw / mw / rw / th / mh / bh) cuts
   the texture into 3 x 3 cells at v = 0 / 8 / 0x10. The semantics follow the m2c draft and the
   store order (tools/store_decode.py: 45 sd, no call); the bottom row's y is `sy + sh - th` (th,
   not bh, as the original computes it).
   4 runs, all 15-22%: the residual is scheduling and colouring, not a missing operation - the
   original keeps sy in s0, the scaled h in t1 (h's own register), x + lw in s2, sy + th in s4,
   and loads the four table fields in the order rw, lw, bh, th (t8 / t7 / t6 / t5, k * 0x18 in
   t9). Tried: sy / sh as locals (21.5%), both parameters reassigned (20.6%), sy a local and h
   reassigned - the original's registers - (20.6%); the field-load
   order (4 orders, at most 0.7 points apart); a const table (15-17.5%); the coordinates
   x + lw / sy + th / the third column's x as locals in three orders (15.0-18.8%; 480 instructions,
   the original's count, against 476 here). Next idea: write the per-sprite values in the
   original's computation order (m2c's order) instead of the macro. */
//@ func_0034DEF0 0x34DEF0
/* a frame's texture layout (.rodata D_00399FC0, 0x18 per frame kind k): the widths of the left /
   middle / right columns and the heights of the top / middle / bottom rows (texels) */
typedef struct {
    int lw;     /* 0x00 */
    int mw;     /* 0x04 */
    int rw;     /* 0x08 */
    int th;     /* 0x0C */
    int mh;     /* 0x10 */
    int bh;     /* 0x14 */
} T34DFrame;
extern T34DFrame D_00399FC0[];

/* a y already scaled by T34D_SY */
#define T34D_YS(s) (((s) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define T34D_UV(u, v) SCE_GS_SET_UV((u) * 16 | 8, (v) * 16 | 8)
#define T34D_XYZ(x, y) SCE_GS_SET_XYZ(T34D_X(x), T34D_YS(y), 0xFFFE - z)
#define T34D_SPR9(q, u0, v0, u1, v1, x0, y0, x1, y1)                                     \
    (q)[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);                       \
    (q)[5] = T34D_UV(u0, v0);                                                             \
    (q)[7] = T34D_UV(u1, v1);                                                             \
    (q)[6] = T34D_XYZ(x0, y0);                                                            \
    (q)[8] = T34D_XYZ(x1, y1);
//== best
void func_0034DEF0(u64 *p, int x, int y, int z, int w, int h, int alpha, int k) {
    int sy;
    int sh;
    int lw;
    int rw;
    int th;
    int bh;
    sy = T34D_SY(y);
    sh = T34D_SY(h);
    if (w < 8) {
        w = 8;
    }
    if (sh < 8) {
        sh = 8;
    }
    rw = D_00399FC0[k].rw;
    lw = D_00399FC0[k].lw;
    bh = D_00399FC0[k].bh;
    th = D_00399FC0[k].th;
    T34D_SPR9(p, 0, 0, lw, th, x, sy, x + lw, sy + th)
    T34D_SPR9(p + 10, lw, 0, D_00399FC0[k].mw + lw, th, x + lw, sy, w - lw - rw + (x + lw), sy + th)
    T34D_SPR9(p + 20, D_00399FC0[k].mw + lw, 0, rw + (D_00399FC0[k].mw + lw), th, w - lw - rw + (x + lw), sy, rw + (w - lw - rw + (x + lw)), sy + th)
    T34D_SPR9(p + 30, 0, 8, lw, D_00399FC0[k].mh + 8, x, sy + th, x + lw, sh - th - bh + (sy + th))
    T34D_SPR9(p + 40, lw, 8, D_00399FC0[k].mw + lw, D_00399FC0[k].mh + 8, x + lw, sy + th, w - lw - rw + (x + lw), sh - th - bh + (sy + th))
    T34D_SPR9(p + 50, D_00399FC0[k].mw + lw, 8, rw + (D_00399FC0[k].mw + lw), D_00399FC0[k].mh + 8, w - lw - rw + (x + lw), sy + th, rw + (w - lw - rw + (x + lw)), sh - th - bh + (sy + th))
    T34D_SPR9(p + 60, 0, 0x10, lw, bh + 0x10, x, sy + sh - th, x + lw, bh + (sy + sh - th))
    T34D_SPR9(p + 70, lw, 0x10, D_00399FC0[k].mw + lw, bh + 0x10, x + lw, sy + sh - th, w - lw - rw + (x + lw), bh + (sy + sh - th))
    T34D_SPR9(p + 80, D_00399FC0[k].mw + lw, 0x10, rw + (D_00399FC0[k].mw + lw), bh + 0x10, w - lw - rw + (x + lw), sy + sh - th, rw + (w - lw - rw + (x + lw)), bh + (sy + sh - th))
}
