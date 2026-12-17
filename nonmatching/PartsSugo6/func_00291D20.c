/* func_00291D20 (PartsSugo6, 0x5B0, FPU): best 99.4%. PARKED by batch 237 after 6 runs.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/PartsSugo6.c --variants nonmatching/PartsSugo6/func_00291D20.c
   A three-tab panel: lerp[4] gives the rectangle / alpha a (none: return); when that lerp is
   not running (an inline ps_busy as tu_00327170's t327_busy), func_0030C740's cursor bar at
   y 0x5B / 0x7B / 0x139 by sel; then per tab a func_00291C20 bar, a tab sprite (image 0xA5 with
   col = 0x80 grey for the selected tab, else 0x40) and the on / off buttons (0xA3 / 0xA4) for
   b (2) and c (4). The 4 bad lines: in the 2nd and 3rd func_0028CF00 calls the original has
   `mov.s f13, f12` before `daddu t0` / `sb a, col[3]`; ours after (the 1st call matches).
   No effect: r / q store order (q first is right), the 24 declaration orders, the colour as
   a chained store / an if-assign / u8 v / col[3] first / col[2..0] / v before the rects, an
   inline wrapper of the colour + call, and all 57 pragmas (pragma_variants.py).
   Next: a different source shape of the colour block (a struct / u32 colour, a loop). */
void func_0030C740(int x, int y, int w, int h, int k, int a);
static inline int ps_busy(PsLerp *l)
{
    if (l->len == 0) {
        return 0;
    }
    if (l->time == l->len) {
        return 0;
    }
    return 1;
}
#define PS_RQ(R, Q, rx, ry, rw, rh, qx, qy, qw, qh) \
    Q[0] = qx; Q[1] = qy; Q[2] = qw; Q[3] = qh; \
    R[0] = rx; R[1] = ry; R[2] = rw; R[3] = rh;
#define PS_RQ2(R, Q, rx, ry, rw, rh, qx, qy, qw, qh) \
    R[0] = rx; R[1] = ry; R[2] = rw; R[3] = rh; \
    Q[0] = qx; Q[1] = qy; Q[2] = qw; Q[3] = qh;
//@ func_00291D20 0x291D20
//== best
static void func_00291D20(int sel, int b, int c) {
    s16 r[4];
    s16 q[4];
    u8 col[4];
    u8 a;
    int v;
    func_001B4EF0(&D_005C1290.s.lerp[4], r, &a, 0, 1.0f);
    if (a == 0) {
        return;
    }
    if (!ps_busy(&D_005C1290.s.lerp[4])) {
        switch (sel) {
        case 0:
            func_0030C740(-0x3C, 0x5B, 0xC8, 0x20, 0, a);
            break;
        case 1:
            func_0030C740(-0x3C, 0x7B, 0xC8, 0x20, 0, a);
            break;
        case 2:
            func_0030C740(-0x3C, 0x139, 0xC8, 0x20, 0, a);
            break;
        }
    }
    v = sel == 0 ? 0x80 : 0x40;
    col[0] = v;
    col[1] = v;
    col[2] = v;
    col[3] = a;
    func_00291C20(8, 0x79, 0x1F0, 8, a, 0);
    PS_RQ(r, q, 0x12, 0x60, 0x60, 0x20, 0, 0, 0x60, 0x20)
    func_0028CF00(0xA5, r, q, col, 0, 1.0f, 1.0f, 0);
    PS_RQ(r, q, 0xF8, 0x56, 0x60, 0x28, 0, 0, 0x60, 0x28)
    if (b == 0) {
        func_0028CDE0(0xA3, r, q, a, 0, 0);
    } else {
        func_0028CDE0(0xA4, r, q, a, 0, 0);
    }
    PS_RQ(r, q, 0x168, 0x56, 0x60, 0x28, 0, 0x28, 0x60, 0x28)
    if (b == 1) {
        func_0028CDE0(0xA3, r, q, a, 0, 0);
    } else {
        func_0028CDE0(0xA4, r, q, a, 0, 0);
    }
    func_00291C20(8, 0x99, 0x1F0, 8, a, 0);
    PS_RQ(r, q, 0x12, 0x80, 0x60, 0x20, 0, 0x20, 0x60, 0x20)
        v = sel == 1 ? 0x80 : 0x40;
        col[0] = v;
        col[1] = v;
        col[2] = v;
        col[3] = a;
    func_0028CF00(0xA5, r, q, col, 0, 1.0f, 1.0f, 0);
    PS_RQ(r, q, 0x7C, 0x7A, 0x60, 0x28, 0, 0x50, 0x60, 0x28)
    if (c == 0) {
        func_0028CDE0(0xA3, r, q, a, 0, 0);
    } else {
        func_0028CDE0(0xA4, r, q, a, 0, 0);
    }
    PS_RQ(r, q, 0xD8, 0x7A, 0x60, 0x28, 0, 0x78, 0x60, 0x28)
    if (c == 1) {
        func_0028CDE0(0xA3, r, q, a, 0, 0);
    } else {
        func_0028CDE0(0xA4, r, q, a, 0, 0);
    }
    PS_RQ(r, q, 0x134, 0x7A, 0x60, 0x28, 0, 0xA0, 0x60, 0x28)
    if (c == 2) {
        func_0028CDE0(0xA3, r, q, a, 0, 0);
    } else {
        func_0028CDE0(0xA4, r, q, a, 0, 0);
    }
    PS_RQ(r, q, 0x190, 0x7A, 0x60, 0x27, 0, 0xC8, 0x60, 0x27)
    if (c == 3) {
        func_0028CDE0(0xA3, r, q, a, 0, 0);
    } else {
        func_0028CDE0(0xA4, r, q, a, 0, 0);
    }
    PS_RQ(r, q, 0x12, 0x13D, 0x60, 0x20, 0, 0x40, 0x60, 0x1F)
        v = sel == 2 ? 0x80 : 0x40;
        col[0] = v;
        col[1] = v;
        col[2] = v;
        col[3] = a;
    func_0028CF00(0xA5, r, q, col, 0, 1.0f, 1.0f, 0);
}
