/* func_00265BD0: sets up every sprite of player k's part of the battle HUD at its place on the
   screen (the texture header, colour, UV corners and position; half of them hidden until the draw).

   Fix file of study 304 Part D: MATCH (1504 / 1504) in src/tu_00260250.c.
   Outside the function: nothing (no data, no linkage, no prototype change); it stays global,
   func_00204350 of tu_001FEBA0 calls it. Its head adds T260Reg, T260_ALPHA, T260_SPR and
   T260_HIDE. After the apply T260Part's padBB0 / padC20 could become T260Reg members and
   T260_HIDE could serve T260_CLR (not tested).

   T260_SY is written out at every use: a local sy for it gives 52.5%. The last row's y goes
   through ty (its sum is numbered after the shift then); used in both icons after the loop too. */

/* one GS register (func_00105190): the blend mode, ALPHA_2 */
typedef struct {
    u64 tag[2];         /* 0x00 */
    u64 val;            /* 0x10 */
    u64 reg;            /* 0x18 */
} T260Reg;              /* 0x20 */
#define T260_ALPHA(a, b, c, d, fix) \
    ((u64)(a) | ((u64)(b) << 2) | ((u64)(c) << 4) | ((u64)(d) << 6) | ((u64)(fix) << 32))

/* texture header, white, the UV corners and the place on the screen (y1 = the lower edge) */
#define T260_SPR(q, h, id, u0, v0, u1, v1, x0, y0, x1, y1) \
    func_00105910((q)->hdr, func_00107040(h, id), 0); \
    (q)->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000); \
    (q)->uv0 = SCE_GS_SET_UV(u0, v0); \
    (q)->uv1 = SCE_GS_SET_UV(u1, v1); \
    (q)->xyz0 = SCE_GS_SET_XYZ(T260_X(x0), T260_Y(y0), 0xFFFD); \
    (q)->xyz1 = SCE_GS_SET_XYZ(T260_X(x1), T260_Y(y1), 0xFFFD)
/* not drawn yet */
#define T260_HIDE(q) \
    (q)->xyz0 = 0; \
    (q)->xyz1 = 0

//@ func_00265BD0 0x265bd0
//== fix
void func_00265BD0(T260Part *p, int k) {
    T260Quad *q;
    int i;
    T260Strip *s;
    T260Reg *t;
    int x;
    int y;
    int ty;
    T260Pl *r = &((T260Hud *)&D_00583100)->pl[k];
    r->f18 = 0;
    r->f19 = 0;
    r->f1A = 0;
    if (k == 0) {
        y = 0;
    } else {
        y = 0xC0;
    }
    q = &p->f870;
    T260_CLR(q, D_004E3080[0], 0x3F93);
    for (i = 0; i < 3; i++) {
        s = &p->f9B0[i];
        func_00105E90(s->hdr, func_00107040(D_004E3070[0], 0x3F2C));
        s->v[0].xyz = 0;
        s->v[1].xyz = 0;
        s->v[2].xyz = 0;
        s->v[3].xyz = 0;
        s->v[4].xyz = 0;
        s->v[5].xyz = 0;
    }
    q = &p->f5A0[0];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x388, 0x8C8, 0x508, 0x988, -8, T260_SY(y + 0x86), 16, T260_SY(y + 0x86) + 14);
    T260_HIDE(q);
    q = &p->f5A0[1];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x508, 0x8C8, 0x578, 0x988, 16, T260_SY(y + 0x86), 24, T260_SY(y + 0x86) + 14);
    T260_HIDE(q);
    q = &p->f5A0[2];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x588, 0x8C8, 0x788, 0x988, 24, T260_SY(y + 0x86), 56, T260_SY(y + 0x86) + 14);
    T260_HIDE(q);
    q = &p->f5A0[6];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x388, 0x988, 0x4F8, 0xA38, -8, T260_SY(y + 0x91), 16, T260_SY(y + 0x91) + 14);
    q = &p->f5A0[7];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x508, 0x988, 0x578, 0xA38, 16, T260_SY(y + 0x91), 24, T260_SY(y + 0x91) + 14);
    q = &p->f5A0[8];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x588, 0x988, 0x778, 0xA38, 24, T260_SY(y + 0x91), 56, T260_SY(y + 0x91) + 14);
    q = &p->f5A0[3];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0xC08, 0xB08, 0xD78, 0xBF8, -8, T260_SY(y + 0x9d), 16, T260_SY(y + 0x9d) + 14);
    q = &p->f5A0[4];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0xD88, 0xB08, 0xDF8, 0xBF8, 16, T260_SY(y + 0x9d), 24, T260_SY(y + 0x9d) + 14);
    q = &p->f5A0[5];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0xE08, 0xB08, 0xFF8, 0xBF8, 24, T260_SY(y + 0x9d), 56, T260_SY(y + 0x9d) + 14);
    q = &p->f2D0[0];
    T260_SPR(q, D_004E3070[0], 0x3F2A, 0x888, 0xB08, 0x8F8, 0xB78, 16, T260_SY(y + 0x88), 24, T260_SY(y + 0x88) + 5);
    T260_HIDE(q);
    q = &p->f410[0];
    T260_SPR(q, D_004E3070[0], 0x3F29, 0x808, 0xB08, 0x878, 0xB78, 16, T260_SY(y + 0x88), 24, T260_SY(y + 0x88) + 4);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x6B, 0x38, 0x08, 0x80, 0x3F800000);
    T260_HIDE(q);
    q = &p->f2D0[1];
    T260_SPR(q, D_004E3070[0], 0x3F2A, 0x888, 0xB08, 0x8F8, 0xB78, 16, T260_SY(y + 0x93), 24, T260_SY(y + 0x93) + 8);
    q = &p->f410[1];
    T260_SPR(q, D_004E3070[0], 0x3F29, 0x808, 0xB08, 0x878, 0xB78, 16, T260_SY(y + 0x93), 24, T260_SY(y + 0x93) + 7);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x26, 0x4F, 0x40, 0x80, 0x3F800000);
    q = &p->f2D0[3];
    T260_SPR(q, D_004E3070[0], 0x3F2A, 0x888, 0xB08, 0x8F8, 0xB78, 16, T260_SY(y + 0x93), 24, T260_SY(y + 0x93) + 7);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x26, 0x4F, 0x40, 0x78, 0x3F800000);
    q = &p->f2D0[2];
    T260_SPR(q, D_004E3070[0], 0x3F2A, 0x888, 0xB08, 0x8F8, 0xB78, 16, T260_SY(y + 0x9f), 24, T260_SY(y + 0x9f) + 8);
    q = &p->f410[2];
    T260_SPR(q, D_004E3070[0], 0x3F29, 0x808, 0xB08, 0x878, 0xB78, 16, T260_SY(y + 0x9f), 24, T260_SY(y + 0x9f) + 7);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x5C, 0x26, 0x3E, 0x80, 0x3F800000);
    for (i = 0; i < 2; i++) {
        q = &p->f500[i];
        T260_SPR(q, D_004E3070[0], 0x3EF8, 0x788, 0x9C8, 0x7F8, 0xA38, 16, T260_SY(y + 0x9f), 24, T260_SY(y + 0x9f) + 8);
        T260_HIDE(q);
    }
    x = 12;
    ty = y + 0xA7;
    for (i = 0; i < 3; i++) {
        q = &p->f8C0[i];
        T260_SPR(q, D_004E3070[0], 0x3F41, 0x1588, 0xC08, 0x1688, 0xD08, x, T260_SY(ty), x + 16, T260_SY(ty) + 18);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        T260_HIDE(q);
        x += 14;
    }
    q = &p->fB60;
    T260_SPR(q, D_004E3070[0], 0x3F40, 0x1588, 0xC08, 0x1678, 0xD08, x, T260_SY(ty), x + 16, T260_SY(ty) + 18);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    T260_HIDE(q);
    q = &p->fBD0;
    T260_SPR(q, D_004E3070[0], 0x3F40, 0x1588, 0xC08, 0x1678, 0xD08, x, T260_SY(ty), x + 16, T260_SY(ty) + 18);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    T260_HIDE(q);
    t = (T260Reg *)p->padC20;
    func_00105190(t->tag);
    t->val = T260_ALPHA(0, 1, 0, 1, 0x80);
    t->reg = 0x43;
    t = (T260Reg *)p->padBB0;
    func_00105190(t->tag);
    t->val = T260_ALPHA(0, 2, 0, 1, 0);
    t->reg = 0x43;
    func_00260E80(&p->f000, k, 0, y);
}
