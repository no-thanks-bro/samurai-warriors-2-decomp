/* func_00267350 (0x267350, 0xCE0, FPU) -- PARKED, batch 209: best 87.6% (151 bad of 822, comp
   822; diff class: registers and scheduling), batch 205: 10 runs (80.2%), batch 209: 6 runs
   with func_00261DB0 now C and static (82.2% at once, then 87.6%).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00260250.c --variants nonmatching/tu_00260250/func_00267350.c --short
   A fighter's gauge panel (life bar, musou bar and the musou stock icons) for battle entry e
   (Obj4F5940, 0xC0; the types below are views for this function only): player pl from the
   entry's flags fB8 (4 / 8), rows 0xC0 apart; an optional mount bar (e->fC) above it; the bar
   widths are 250 * v / 430 px; the life colour by cur < min(max / 4, 50) / < min(max / 2, 100);
   then func_00261270 (the frame), func_00262240 / func_00261DB0 (the stock icons' pop-ins) and
   the stock icons (n = mmax / seg, lit while i < mcur / seg).
   What helped (batch 205): dy = pl == 0 ? 0 : 0xC0; the life colour through q2 = &p->f2D0[3];
   x = w + 0x10 locals for the bar ends; the w8x order w80, w84, w82 with f = 250 * r shared.
   What helped (batch 209, four gen_variants runs, templates in the batch's notes):
   - the float block with seg computed AFTER w80 / w84 / w82 (before the mmax part): the whole
     FPU block exact (82.5 -> 84.7%);
   - `if (n <= m)` for the clear arm of the m loop (the original's `slt at`, and the padding
     nop after the clear arm's `b`; `m >= n` gives a GPR, `!(m < n)` / swapped arms worse);
   - `if ((u8)(e->fC != NULL))` gives the original's `sltu v0, zero, v1; beqz v0` (!=, == 1,
     (u32) > 0 and a pointer > 0 do not) - 85.4%;
   - the icon loop's x as its own local xx (not the bar-end temp x) and i declared last -
     87.6%. The call results in fresh locals (r1 / r2) instead of hm / hc: no change.
   No effect: the declaration order of pl / dy / l (all 6), l assigned at the top or twice,
   the life-colour test as `>` / `!(>=)`, a = 0 / b = 0 order.
   Left: (1) pl in s1 / l in s0 (original pl s0, l = e + 0x80 s1) - nothing tried moved it;
   (2) the life-colour compares: the original `slt v1, cur, lim; beqz v1` (a GPR, the lim's
   own register), ours `slt at`; (3) xx = 12 in s2 (original s3, hm's register); (4)
   scheduling of the f410[2] block (the original computes w88 + 0x10 before dy + 0xA6) and of
   the f5A0[8] / f2D0[1] / f410[1] block (v0 / v1 swapped, the T260_SY(dy + 0x9B) division
   earlier).
*/
//@ func_00267350 0x267350
/* a fighter's gauges in a battle entry (D_004E5BE0.e[], tu_001FEBA0's T1FEE) */
typedef struct {
    s16 max;            /* 0x80 life maximum */
    s16 cur;            /* 0x82 life */
    s16 f84;            /* 0x84 */
    s16 mmax;           /* 0x86 musou maximum */
    s16 mcur;           /* 0x88 musou */
} T260Life;

/* a battle entry (Obj4F5940, 0xC0) as func_00267350 reads it */
typedef struct T260E {
    u8 pad00[0xC];
    struct T260E *fC;   /* 0x0C the entry's mount (its life bar), NULL = none */
    u8 pad10[0x80 - 0x10];
    T260Life l;         /* 0x80 */
    u8 pad8A[0xB8 - 0x8A];
    u32 fB8;            /* 0xB8 flags (4: player 1, 8: player 2) */
    u8 padBC[4];
} T260E;                /* 0xC0 */

/* the game state's player records (types.h GsPlayer) as a cast view: the musou segment
   size at +0x3C */
typedef struct {
    u8 pad00[0x3C];
    s16 f3C;            /* 0x3C */
    u8 pad3E[0x48 - 0x3E];
} T260GsPl;             /* 0x48 */
typedef struct {
    u8 pad0000[0x4340];
    T260GsPl pl[2];     /* 0x4340 */
} T260Gs;
#define T260_Y8(v) (T260_SY(v) * 8 + 0x7900)
#define T260_Y8D(v, d) ((T260_SY(v) + (d)) * 8 + 0x7900)
//== best
void func_00267350(T260Part *p, T260E *e) {
    int pl;
    int dy;
    T260Life *l;
    s16 *g;
    int hm;
    int hc;
    int n;
    int seg;
    int w80;
    int w82;
    int w84;
    int w86;
    int w88;
    int m;
    int a;
    int b;
    int c;
    int m6;
    int x;
    int y;
    int xx;
    int i;
    f32 r;
    f32 f;
    T260Quad *q;
    T260Quad *q2;
    
    if (e->fB8 & 4) {
        pl = 0;
    } else if (e->fB8 & 8) {
        pl = 1;
    }
    dy = pl == 0 ? 0 : 0xC0;
    if ((u8)(e->fC != NULL)) {
        r = (f32)e->fC->l.max / 430.0f;
        hm = (int)(250.0f * r);
        hc = (int)(250.0f * (r * ((f32)e->fC->l.cur / (f32)e->fC->l.max)));
    } else {
        hm = 0;
        hc = 0;
    }
    l = &e->l;
    g = &((T260Gs *)&D_004DEAB0)->pl[pl].f3C;
    n = l->mmax / *g;
    r = (f32)l->max / 430.0f;
    f = 250.0f * r;
    w80 = (int)f;
    w84 = (int)(f * (f32)l->f84 / (f32)l->max);
    w82 = (int)(250.0f * (r * ((f32)l->cur / (f32)l->max)));
    seg = (int)(250.0f * ((f32)*g / 430.0f));
    r = (f32)l->mmax / 430.0f;
    w86 = (int)(250.0f * r);
    w88 = (int)(250.0f * (r * ((f32)l->mcur / (f32)l->mmax)));
    if (hm > 0) {
        q = &p->f5A0[0];
        q->xyz0 = SCE_GS_SET_XYZ(T260_X(-8), T260_Y8(dy + 0x86), 0xFFFD);
        q->xyz1 = SCE_GS_SET_XYZ(T260_X(0x10), T260_Y8D(dy + 0x86, 0xE), 0xFFFD);
        p->f5A0[1].xyz0 = SCE_GS_SET_XYZ(T260_X(0x10), T260_Y8(dy + 0x86), 0xFFFD);
        x = hm + 0x10;
        p->f5A0[1].xyz1 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8D(dy + 0x86, 0xE), 0xFFFD);
        p->f5A0[2].xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0x86), 0xFFFD);
        p->f5A0[2].xyz1 = SCE_GS_SET_XYZ(T260_X(x + 0x20), T260_Y8D(dy + 0x86, 0xE), 0xFFFD);
        q = &p->f2D0[0];
        q->xyz0 = SCE_GS_SET_XYZ(T260_X(0x10), T260_Y8(dy + 0x88), 0xFFFD);
        q->xyz1 = SCE_GS_SET_XYZ(T260_X(hm + 0x14), T260_Y8D(dy + 0x88, 5), 0xFFFD);
        p->f410[0].xyz0 = SCE_GS_SET_XYZ(T260_X(0x10), T260_Y8(dy + 0x88), 0xFFFD);
        p->f410[0].xyz1 = SCE_GS_SET_XYZ(T260_X(hc + 0x10), T260_Y8D(dy + 0x88, 4), 0xFFFD);
        p->f410[0].rgbaq = SCE_GS_SET_RGBAQ(0x6B, 0x38, 0x08, 0x80, 0x3F800000);
    } else {
        p->f5A0[0].xyz0 = 0;
        p->f5A0[0].xyz1 = 0;
        p->f5A0[1].xyz0 = 0;
        p->f5A0[1].xyz1 = 0;
        p->f5A0[2].xyz0 = 0;
        p->f5A0[2].xyz1 = 0;
        p->f2D0[0].xyz0 = 0;
        p->f2D0[0].xyz1 = 0;
        p->f410[0].xyz0 = 0;
        p->f410[0].xyz1 = 0;
    }
    for (m = 0; m < 2; m++) {
        q = &p->f500[m];
        if (n <= m) {
            q->xyz0 = 0;
            q->xyz1 = 0;
        } else {
            x = m * seg + seg + 0xC;
            q->xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0x9F), 0xFFFD);
            q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 8), T260_Y8D(dy + 0x9F, 0xB), 0xFFFD);
        }
    }
    x = w86 + 0x10;
    q = &p->f5A0[4];
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0xA8), 0xFFFD);
    q = &p->f5A0[5];
    q->xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0x9D), 0xFFFD);
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 0x20), T260_Y8D(dy + 0x9D, 0xE), 0xFFFD);
    q = &p->f2D0[2];
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 4), T260_Y8(dy + 0xA7), 0xFFFD);
    q = &p->f410[2];
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(w88 + 0x10), T260_Y8(dy + 0xA6), 0xFFFD);
    func_00261B50(q, l->mcur / *g);
    x = w80 + 0x10;
    p->f5A0[7].xyz1 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0x9D), 0xFFFD);
    q = &p->f5A0[8];
    q->xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0x91), 0xFFFD);
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 0x20), T260_Y8D(dy + 0x91, 0xE), 0xFFFD);
    q = &p->f2D0[1];
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 4), T260_Y8(dy + 0x9B), 0xFFFD);
    q = &p->f410[1];
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(w82 + 0x10), T260_Y8(dy + 0x9A), 0xFFFD);
    p->f2D0[3].xyz1 = SCE_GS_SET_XYZ(T260_X(w84 + 0x10), T260_Y8(dy + 0x9A), 0xFFFD);
    a = 0;
    b = 0;
    q2 = &p->f2D0[3];
    if (l->cur < MIN(l->max / 4, 50)) {
        q2->rgbaq = SCE_GS_SET_RGBAQ(0x60, 0x25, 0x27, 0x78, 0x3F800000);
        a = 1;
    } else if (l->cur < MIN(l->max / 2, 100)) {
        q2->rgbaq = SCE_GS_SET_RGBAQ(0x69, 0x50, 0x1E, 0x78, 0x3F800000);
        b = 1;
    } else {
        q2->rgbaq = SCE_GS_SET_RGBAQ(0x26, 0x4F, 0x40, 0x78, 0x3F800000);
    }
    c = 0;
    if (l->cur == l->max) {
        c = 1;
    }
    func_00261870(q, a, b, c);
    if (hm > 0) {
        func_00261270(pl, &p->f000, 0, dy - 0xC);
    } else {
        func_00261270(pl, &p->f000, 0, dy);
    }
    m6 = l->mcur / *g;
    y = dy + 0xA7;
    xx = 12;
    hm = func_00262240(p, n, pl, xx, y);
    hc = func_00261DB0(p, m6, pl, xx, y);
    for (i = 0; i < n; i++) {
        q = &p->f8C0[i];
        if (hm != 0 || i != n - 1) {
            if (hc == 0 && i < m6) {
                q->hdr[3] = func_00107040(D_004E3070[0], 0x3F40);
                func_00262140(q);
            } else {
                q->hdr[3] = func_00107040(D_004E3070[0], 0x3F41);
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            }
            q->xyz0 = SCE_GS_SET_XYZ(T260_X(xx), T260_Y8(y), 0xFFFD);
            q->xyz1 = SCE_GS_SET_XYZ(T260_X(xx + 0x10), T260_Y8D(y, 0x12), 0xFFFD);
            xx += 14;
        }
    }
}
