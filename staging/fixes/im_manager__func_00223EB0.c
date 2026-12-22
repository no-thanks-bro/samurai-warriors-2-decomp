/* func_00223EB0 (im_manager, 0x2F0): sets a record's screen rectangle - the scaled texture size,
   the position (relative, centred or as given) clamped to +-1200, the four rotated corners - and
   its alpha.

   MATCH (batch 314 Part A, 186 / 186). What decided it: the clamp's max.s and min.s in one asm
   statement between VU0_NR and VU0_RE (psp_clamp's form, src/PartsSugo6.c); as two one-instruction
   statements 90.4% (max.s in another register than min.s). MWCC takes an asm that names %0 twice.
   Linkage: global (as the unit declares it). */
/* x clamped to lo..hi: max.s and min.s in one asm statement (noreorder, as vu0.h's blocks) */
static inline f32 fclamp_ee(f32 x, f32 lo, f32 hi) {
    f32 r;
    __asm__ __volatile__(VU0_NR
        "max.s %0, %1, %2\n"
        "min.s %0, %0, %3\n"
        VU0_RE : "=f"(r) : "f"(x), "f"(lo), "f"(hi));
    return r;
}
//@ func_00223EB0 0x223eb0
//== fix
void func_00223EB0(Im *m, Rec *r) {
    TexInfo *t = func_001072C0(r->fB8);
    f32 sx = (0.0f > r->f20) ? 0.0f : r->f20;
    f32 w = (int)t->w * sx;
    f32 sy = (0.0f > r->f30) ? 0.0f : r->f30;
    f32 h = (int)t->h * sy;
    f32 x;
    f32 y;
    f32 cx;
    f32 cy;
    w = (2000.0f > w) ? w : 2000.0f;
    h = (2000.0f > h) ? h : 2000.0f;
    x = 0.0f + r->f00 - 0.5f * (w - (int)t->w);
    y = 0.0f + r->f04 - 0.5f * (h - (int)t->h);
    if (r->fA0 & 0x100) {
        Rec *o = func_00223AB0(m, r->fB0);
        if (o) {
            x += o->f00;
            y += o->f04;
        }
    }
    if (r->fA0 & 8) {
        x = 0.5f * (512.0f - w);
    }
    if (r->fA0 & 0x10) {
        y = 0.5f * (384.0f - h);
    }
    x = fclamp_ee(x, -1200.0f, 1200.0f);
    y = fclamp_ee(y, -1200.0f, 1200.0f);
    r->f70 = x;
    r->f74 = y;
    cx = 0.0f + x + 0.5f * w;
    cy = 0.0f + y + 0.5f * h;
    func_002236C0(&r->f70, &r->f74, cx, cy, r->f50);
    w = x + w - 1.0f;
    r->f78 = w;
    r->f7C = y;
    func_002236C0(&r->f78, &r->f7C, cx, cy, r->f50);
    h = y + h - 1.0f;
    r->f80 = x;
    r->f84 = h;
    func_002236C0(&r->f80, &r->f84, cx, cy, r->f50);
    r->f88 = w;
    r->f8C = h;
    func_002236C0(&r->f88, &r->f8C, cx, cy, r->f50);
    r->fB4 = (int)(128.0f * r->f40);
    if (r->fA0 & 4) {
        r->fB4 = (int)(128.0f * r->f40 * m->f2C);
    }
    r->fB4 = (r->fB4 < 0) ? 0 : r->fB4;
    r->fB4 = (r->fB4 > 0x80) ? 0x80 : r->fB4;
}
