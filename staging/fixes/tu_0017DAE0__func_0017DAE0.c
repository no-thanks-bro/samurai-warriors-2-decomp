/* Draws a battle unit's markers on the mini-maps (one map per player): the marker of a player's
   horse, the dots of the unit or of its soldiers in the side's colour, the growing ring of a unit
   with flag 0x200.
   func_0017DAE0 (tu_0017DAE0, 0x17DAE0, 0x1BE0, FPU) -- MATCH, batch 320 Part C.
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0017DAE0__func_0017DAE0.c
   Edits outside the function: its prototype becomes static (check_fixes.py does it; the only
   caller is func_0017FD00 of this unit); the head below brings the types TdaQuad / TdaBuf / TdaFl /
   TdaMap / TdaCol (views of MiniMap.c's MnQuad / MnBuf / MnFlags / MnMap), the extern D_0037BD40
   (.rodata, 13 colours, stays in asm), the macro TDA_QUAD and four inlines. No data range, no
   include. */
/* the GS quad of a mini-map marker (MiniMap.c's MnQuad) */
typedef struct {
    u64 hdr[4];         /* 0x00 */
    u64 rgbaq;          /* 0x20 */
    u64 uv0;            /* 0x28 */
    u64 xyz0;           /* 0x30 */
    u64 uv1;            /* 0x38 */
    u64 xyz1;           /* 0x40 */
    u64 pad48;
} TdaQuad; /* 0x50 */

/* a map's packet buffer (MiniMap.c's MnBuf), the unit markers */
typedef struct {
    u8 pad0000[0x22F0];
    TdaQuad dyn[0x184]; /* 0x22F0 quads in use from f268 */
    TdaQuad f9C30[6];   /* 0x9C30 */
    TdaQuad f9E10;      /* 0x9E10 */
    TdaQuad f9E60;      /* 0x9E60 */
} TdaBuf;

/* the map's flag byte 0x283 (MiniMap.c's MnFlags) */
typedef struct {
    u8 b0 : 1;          /* on */
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;          /* hidden */
    u8 b6 : 1;
    u8 b7 : 1;
} TdaFl;

/* a map object D_0058DBA0[2] (MiniMap.c's MnMap) */
typedef struct {
    u64 tex;            /* 0x000 */
    TdaBuf *buf[2];     /* 0x008 */
    u8 pad010[0x244 - 0x10];
    f32 f244;           /* 0x244 scale */
    u8 pad248[8];
    f32 f250;           /* 0x250 screen x */
    f32 f254;           /* 0x254 screen y */
    u8 pad258[8];
    f32 f260;           /* 0x260 player position */
    f32 f264;           /* 0x264 */
    int f268;           /* 0x268 first free dyn quad */
    u8 pad26C[0x283 - 0x26C];
    TdaFl fl;           /* 0x283 */
    u8 pad284[0x290 - 0x284];
} TdaMap; /* 0x290 */
#define TDA_MAP     ((TdaMap *)D_0058DBA0)

typedef struct {
    u8 r, g, b, a;
} TdaCol;
extern const TdaCol D_0037BD40[];   /* .rodata: the markers' colours */

/* is the point 50 / f244 or farther from the player (MiniMap.c mn_far) */
static inline int tda_far(TdaMap *m, f32 x, f32 z)
{
    f32 dx = x - m->f260;
    f32 dz = z - m->f264;
    f32 r = 50.0f / m->f244;
    return r * r <= dx * dx + dz * dz;
}

/* the two corners of a square marker: half size d around the screen point, depth z */
#define TDA_QUAD(q, sx, sy, d, z) { \
    (q)->xyz0 = SCE_GS_SET_XYZ(((int)((sx) - (d)) << 4) + 0x7000, \
                               ((int)(1.1666666f * ((f32)(sy) - (d))) << 3) + 0x7900, z); \
    (q)->xyz1 = SCE_GS_SET_XYZ(((int)((sx) + (d)) << 4) + 0x7000, \
                               ((int)(1.1666666f * ((f32)(sy) + (d))) << 3) + 0x7900, z); \
}

/* the marker of a player's horse on the player's own map k */
static inline void tda_mark(TdaMap *m, TdaFl *fl, int k, f32 x, f32 z)
{
    TdaBuf *b = m->buf[SPR(int, 0x150)];
    TdaQuad *q;
    f32 sx;
    f32 sy;

    if (!(D_004DEAB0.f44C0 & 2) && k == 1) {
        return;
    }
    if (fl->b5) {
        return;
    }
    q = &b->f9E60;
    if (fl->b0) {
        if (tda_far(m, x, z)) {
            return;
        }
    }
    sx = m->f250 + x * m->f244;
    sy = m->f254 - z * m->f244;
    TDA_QUAD(q, sx, sy, 3.2f, 0xFFFB);
}

/* the ring that grows and fades around a unit (flag 0x200), quad n of map k; the three sides
   take turns of 90 frames */
static inline void tda_blink(int k, f32 x, f32 z, int side, int n)
{
    TdaMap *m = &TDA_MAP[k];
    TdaQuad *q = &m->buf[SPR(int, 0x150)]->f9C30[n];
    f32 sy;
    f32 sx;
    f32 t;
    f32 d;
    u8 al;

    if (!(D_004DEAB0.f44C0 & 2) && k == 1) {
        return;
    }
    if (m->fl.b0) {
        if (tda_far(m, x, z)) {
            return;
        }
    }
    sx = m->f250 + x * m->f244;
    sy = m->f254 - z * m->f244;
    if (side != func_00102090() / 90 % 3) {
        q->xyz0 = 0;
        q->xyz1 = 0;
        return;
    }
    t = (f32)(func_00102090() % 90) / 90.0f;
    al = (u8)(128.0f * (1.0f - t * t * t));
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);
    t = t * t;
    d = 12.0f * t;
    TDA_QUAD(q, sx, sy, d, 0xFFFB);
}

/* the dot of a unit or soldier, the next free quad of map k: large in the side's second colour
   (big) or small; flash = the colour goes to D_0037BD40[12] and back (180 frames) */
static inline void tda_dot(int k, f32 x, f32 z, u8 side, int big, int flash)
{
    TdaMap *m = &TDA_MAP[k];
    TdaBuf *b = m->buf[SPR(int, 0x150)];
    TdaQuad *q;
    TdaCol c;
    f32 sx;
    f32 sy;
    int d;

    if (!(D_004DEAB0.f44C0 & 2) && k == 1) {
        return;
    }
    if (m->fl.b5) {
        return;
    }
    q = &b->dyn[m->f268];
    if (m->fl.b0) {
        if (tda_far(m, x, z)) {
            return;
        }
    }
    sx = m->f250 + x * m->f244;
    sy = m->f254 - z * m->f244;
    d = side == 0 ? 6 : 5;
    if (big) {
        TDA_QUAD(q, sx, sy, 5.0f, 0xFFFA);
        c = D_0037BD40[side + 4];
    } else {
        TDA_QUAD(q, sx, sy, 3.2f, 0xFFFE - d);
        c = D_0037BD40[side + 1];
    }
    if (flash) {
        f32 t = (f32)((u32)(m->f268 + func_00102090()) % 180) / 180.0f;
        f32 r;
        f32 p;

        if (0.5f < t) {
            t = 1.0f - t;
        }
        r = 0.5f - t;
        p = 0.5f + t;
        c.r = (int)(c.r * p + D_0037BD40[12].r * r);
        c.g = (int)(c.g * p + D_0037BD40[12].g * r);
        c.b = (int)(c.b * p + D_0037BD40[12].b * r);
        c.a = (int)(c.a * p + D_0037BD40[12].a * r);
    }
    q->rgbaq = SCE_GS_SET_RGBAQ(c.r, c.g, c.b, c.a, 0x3F800000);
    m->f268++;
}

//@ func_0017DAE0 0x17DAE0
//== fix
static void func_0017DAE0(TdaU *u, int *n, int a, int b)
{
    TdaXZ xz;
    QVec p;
    int np;
    int i;
    int f4;
    int walks;
    int big;
    int fight;
    int off;
    TdaE *e;
    int lead;
    u8 side;

    np = a ? 2 : 1;
    if (u->flags & 0x30) {
        return;
    }
    if (u->flags & 0x180) {
        TdaBool k;
        TdaMap *m;
        TdaFl *fl;

        if (u->flags & 0x2000000) {
            return;
        }
        if (u->flags & 0x80) {
            k = TDA_FALSE;
        } else {
            k = TDA_TRUE;
        }
        vu0CopyVector(&p, &D_00484350[k + 2].f90);
        m = &TDA_MAP[k];
        fl = &m->fl;
        if (fl->b0) {
            func_00191510(&xz, &p);
            tda_mark(m, fl, k, xz.x, xz.z);
        } else {
            tda_mark(m, fl, k, p.x, p.z);
        }
    } else if (u->flags & 0x8000) {
        side = u->f79;
        if (u->f14 < 0x8F) {
            Chara *o = TDA_E(u->f14)->f14;

            vu0CopyVector(&p, &o->f90);
            for (i = 0; i < np; i++) {
                tda_dot(i, p.x, p.z, side, 1, 0);
            }
        }
    } else if (!(u->flags & 0x2104000)) {
        side = u->f79;
        f4 = u->flags & 4;
        if (!f4 && (u->flags & 0x200)) {
            if (u->flags & 0x20000) {
                func_00191510(&xz, &TDA_E(u->f14)->f14->f90);
            } else {
                xz = *TDA_POS(u);
            }
            for (i = 0; i < np; i++) {
                tda_blink(i, xz.x, xz.z, side, *n);
            }
            (*n)++;
        }
        walks = u->flags & 0x20000;
        big = f4 ? 0 : u->flags & 0x800;
        fight = u->f7A == 2;
        off = u->flags & 0x4000000;
        xz = *(walks ? &u->f30 : &u->f28);
        if (walks) {
            e = TDA_E(u->f14);
            lead = e->fB8 & 0x80;
        }
        for (i = 0; i < np; i++) {
            if (TDA_MAP[i].fl.b0) {
                if (walks) {
                    TdaE *s = e;

                    if (lead) {
                        func_00191510(&xz, &s->f14->f90);
                        tda_dot(i, xz.x, xz.z, side, big, 0);
                        s = e->f04;
                    }
                    for (; s != NULL; s = s->f04) {
                        func_00191510(&xz, &s->f14->f90);
                        tda_dot(i, xz.x, xz.z, side, 0, 0);
                    }
                } else if (b) {
                    tda_dot(i, xz.x, xz.z, side, big, fight);
                }
            } else if (!off) {
                tda_dot(i, xz.x, xz.z, side, big, fight);
            }
        }
    }
}
