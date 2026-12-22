/* What it is: mode 2 draw: the split screen, each half (character, element, work camera) through func_0025FEB0.
 * func_0025FFA0 (0x25FFA0, 0x2B0, tu_0025CDA0) - MATCH, study 330 Part F (was 71.8%).
 * No edit outside the function (its two inlines and the enum go in with it). func_001FA470 (SecretsScene) calls it: global.
 * What made it match: the image volatile (its stores keep their order), its address in a pointer local that one arm of
 * each half's call uses and the other does not; c loaded first and a copied from it; the hidden test as a switch. */
static inline int t25c_hidden(T25CScene *s) {
    return s->f20 == 5 || s->f20 == 6;
}
/* the clear colour's packet (func_0025E580's) */
static inline void t25c_pkt(void) {
    u32 *q = T25C_SPR_PKT;
    *q++ = 0x10000001;
    *q++ = 0;
    T25C_SPR_PKT = q;
    T25C_PKT32(0);
    T25C_PKT32(0x6C010001);
    D_00484300.w = 255.0f;
    vu0FTOI4Vector(T25C_SPR_PKT, &D_00484300);
    T25C_SPR_PKT += 4;
}
typedef enum { T25K_0, T25K_1 } T25K;   /* an enum keeps the if / else arms of `k` */
//@ func_0025FFA0 0x25ffa0
//== fix
void func_0025FFA0(T25CScene *s) {
    Chara *a;
    Chara *b;
    Chara *c;
    T25CEl *e;
    T25CCam *cam;
    volatile T25CImg img;
    T25CImg *im;
    T25K k;
    c = s->p28;
    b = s->p2C;
    a = c;
    if (s->step < 6) {
        switch (t25c_hidden(s)) {
        case 0:
            break;
        default:
            return;
        }
        if (c->f14E == 0) {
            e = &s->e[0];
            cam = func_0025CDA0(0);
        } else {
            c = b;
            e = &s->e[1];
            cam = func_0025CDA0(1);
        }
        t25c_pkt();
        /* the upper half */
        im = (T25CImg *)&img;
        im->f[0] = 0.0f;
        im->f[1] = 0.0f;
        im->f[2] = 512.0f;
        im->f[3] = 0.0f;
        im->f[4] = 0.0f;
        im->f[5] = 224.0f;
        im->f[6] = 512.0f;
        im->f[7] = 224.0f;
        D_0039C4C0 = &D_004C4130[0];
        if (b->f14E < 2) {
            k = (a->f14E == 0) ? T25K_0 : T25K_1;
            func_0025FEB0(c, e, (T25CImg *)&img, cam, 0, k);
        } else {
            func_0025FEB0(c, e, im, cam, 0, 2);
        }
        if (a->f14E == 1) {
            c = a;
            e = &s->e[0];
            cam = func_0025CDA0(0);
        } else {
            c = b;
            e = &s->e[1];
            cam = func_0025CDA0(1);
        }
        /* the lower half */
        im = (T25CImg *)&img;
        im->f[0] = 0.0f;
        im->f[1] = 224.0f;
        im->f[2] = 512.0f;
        im->f[3] = 224.0f;
        im->f[4] = 0.0f;
        im->f[5] = 448.0f;
        im->f[6] = 512.0f;
        im->f[7] = 448.0f;
        if (b->f14E < 2) {
            D_0039C4C0 = &D_004C4130[1];
            k = (a->f14E == 1) ? T25K_0 : T25K_1;
            func_0025FEB0(c, e, (T25CImg *)&img, cam, 1, k);
        } else {
            D_0039C4C0 = &D_004C4130[0];
            func_0025FEB0(c, e, im, cam, 1, 2);
        }
        if (b->f14E >= 2) {
            D_0039C4C0 = &D_004C4130[0];
            func_001CFDB0(0, 2);
            func_001CFDB0(1, 3);
        }
    }
}
