/* tu_0017DAE0: written from scratch as a staging file (batch 276), promoted in batch 267; all
   12 functions are C, seven static (func_0017DAE0, the largest, since batch 309). The file map's row
   tu_0017DAE0 (0x17DAE0-0x180FF0, 12 functions), between tu_0017D360 and tu_00180FF0.
   Boundary: docs/notes/batch276.md, "Unit boundary: tu_0017DAE0".

   The battle-map units' per-frame pass (types.h Unit88, D_004E5BE0.unit[0x184]; here the
   view TdaU): func_0017FD00 walks the used units and runs for each its position update
   (func_0017F9D0: the x / z point of a unit that walks with its soldiers (flag 0x20000) from
   its leading entry, the map cells, the BGM cue of the unit-base record 0x11), its timers
   (func_0017F6C0) and the drawing of its markers on the mini-maps (func_0017DAE0). The route helpers
   tu_001BF8E0.c calls: func_0017FE10 (troops from the soldiers' life), func_0017FF80 (taken
   off its soldiers), func_0017FFB0 (put on them); the soldiers' move speed (func_0017FFF0)
   and the per-frame soldier pass func_001808D0 with its steps func_00180290 / 0x180110.

   No data of its own; everything is extern. */

#include "common.h"
#include "types.h"          /* Unit88, UnitCell, Chara, Big4E5BE0 D_004E5BE0, D_004E2F70,
                               func_00191510, func_001F5DC0 */
#include "macros.h"         /* MIN, MAX, SPR */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */
#include "sc_ctrl.h"        /* func_00182770 */
#include "tu_0017BFE0.h"    /* func_0017C250 */
#include "vu0.h"            /* wrap_h */

/* ---- types ---- */

/* the unit's boolean (tu_001F2180.c's T1F2Bool): a test stored in it is materialised before
   the branch, an if / else setting it keeps the branches */
typedef enum { TDA_FALSE, TDA_TRUE } TdaBool;

/* an x / z pair (copied with ld / sd) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) TdaXZ;

/* the object at Unit88 + 4 (tu_001DB650.c's TdbF04) */
typedef struct {
    u8 pad00[0xE];
    u8 fE;              /* 0x0E direction index into D_003772B0 */
} TdaW;

/* the life block of a battle entry (+0x80) */
typedef struct {
    s16 f0;             /* 0x80 maximum */
    s16 f2;             /* 0x82 life */
    s16 f4;             /* 0x84 */
} TdaLife;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_001BF8E0.c's T1BFE) */
typedef struct TdaE {
    struct TdaE *f00;   /* 0x00 previous soldier of the unit */
    struct TdaE *f04;   /* 0x04 next */
    struct TdaE *f08;   /* 0x08 the entry it targets */
    struct TdaE *f0C;   /* 0x0C */
    void *f10;          /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x80 - 0x18];
    TdaLife f80;        /* 0x80 */
    u8 pad86[0xB8 - 0x86];
    u32 fB8;            /* 0xB8 flags */
    u32 fBC;            /* 0xBC */
} TdaE; /* 0xC0 */

/* a unit slot (types.h Unit88, 0x88) as this unit reads it (tu_001BF8E0.c's T1BFU) */
typedef struct TdaU {
    struct TdaU *f00;   /* 0x00 group leader */
    TdaW *f04;          /* 0x04 */
    UBaseRec *f08;      /* 0x08 unit-base record (types.h info) */
    UBaseRec *f0C;      /* 0x0C its original record */
    u32 f10;            /* 0x10 group */
    u32 f14;            /* 0x14 index into D_004E5BE0.e (flag 0x20000) */
    struct TdaU *f18;   /* 0x18 the unit it fights */
    struct TdaU *f1C;   /* 0x1C target unit */
    f32 f20;            /* 0x20 direction */
    f32 f24;            /* 0x24 speed */
    TdaXZ f28;          /* 0x28 x / z point */
    TdaXZ f30;          /* 0x30 the same, used when flags & 0x20000 */
    TdaXZ f38;          /* 0x38 goal point */
    UnitCell f40;       /* 0x40 map cell (in 5000s) */
    UnitCell f42;       /* 0x42 */
    UnitCell f44;       /* 0x44 */
    UnitCell f46;       /* 0x46 the map cell in 1000s */
    UnitCell f48;       /* 0x48 */
    u16 f4A;            /* 0x4A */
    s16 f4C;            /* 0x4C troops (maximum) */
    s16 f4E;            /* 0x4E troops */
    s16 f50;            /* 0x50 */
    s16 f52;            /* 0x52 */
    s16 f54;            /* 0x54 */
    s16 f56;            /* 0x56 */
    f32 f58;            /* 0x58 */
    f32 f5C;            /* 0x5C */
    int f60;            /* 0x60 */
    int f64;            /* 0x64 fight timer */
    int f68;            /* 0x68 frames */
    int f6C;            /* 0x6C */
    int f70;            /* 0x70 */
    u8 f74;             /* 0x74 */
    u8 pad75[0x78 - 0x75];
    u8 f78;             /* 0x78 kind */
    u8 f79;             /* 0x79 side */
    u8 f7A;             /* 0x7A state, 2 = fighting */
    u8 f7B;             /* 0x7B move kind */
    u8 f7C;             /* 0x7C */
    u8 f7D;             /* 0x7D */
    u8 f7E;             /* 0x7E */
    u8 f7F;             /* 0x7F */
    u32 flags;          /* 0x80 bit 0: used, 0x20000: walks with its soldiers */
    u32 f84;            /* 0x84 */
} TdaU; /* 0x88 */

/* a cell as two bytes (tu_001F6F20.c's T1F6C2); func_001F8220 writes eight of them, four
   rectangles low / high corner */
typedef struct {
    u8 x;
    u8 z;
} TdaC2;

#define TDA_UNIT        ((TdaU *)D_004E5BE0.unit)
#define TDA_E(k)        ((TdaE *)&D_004E5BE0.e[k])
#define TDA_POS(u)      (((u)->flags & 0x20000) ? &(u)->f30 : &(u)->f28)

/* ---- data (all extern) ---- */

extern int D_004FC4D8[];        /* .bss: a timer per player (tu_001BF8E0.c) */
extern int D_004FC4E0[];        /* .bss: a unit index per player, 0x184 = none (tu_001BF8E0.c) */
extern u8 D_004CA8CB[];         /* .bss flag byte (sc_ctrl.c) */
extern f32 D_003772B0[];        /* angle table (another unit's .rodata; sc_ubase.c) */
extern u32 D_004E5C60[];        /* = D_004E5BE0.unit[0].flags, read through its own label */
extern u32 D_004E5CE8[];        /* = D_004E5BE0.unit[1].flags */
extern int D_004FC4F0[];        /* .bss: 1 = measure every unit next frame (tu_001BF8E0.c) */
extern QVec D_004843E0;         /* .bss: player 1's point */
extern QVec D_00484A10;         /* .bss: player 2's point */

/* ---- functions of other units ---- */

f32 func_0018C890(TdaXZ *a, TdaXZ *b);          /* tu_0018C480.c: squared distance */
int func_0018C640(u8 *c);                        /* tu_0018C480.c */
void func_0018F370(u8 *c);                       /* Field.c */
int func_0017C260(void);                         /* tu_0017BFE0.c */
void func_001F9EC0(TdaU *u);                     /* tu_001F6F20.c */
void func_001F9FC0(TdaU *u);                     /* tu_001F6F20.c */
void func_001C02B0(TdaU *u);                     /* tu_001BF8E0.c */
int func_00191070(u8 *c);                        /* tu_00190780.c: the area of cell c (0 = none) */
int func_00190890(u8 *c, int k);                 /* tu_00190780.c */
int func_001F8220(u8 *c, TdaC2 *out);            /* tu_001F6F20.c: the gates of c's area */
void func_001C3260(int on, f32 x);               /* tu_001BF8E0.c */
void func_001C1470(TdaU *u);                     /* tu_001BF8E0.c: give the unit its soldiers */
void func_002EB0E0(u32 obj, int se);             /* tu_002E9440.h: a sound on an object */
int func_001CE720(int p, QVec *pos, QVec *dir, int x);  /* effect.h */
void func_001914E0(void *out, void *pos);        /* tu_00190780.c: an area-local x / z to the world */

/* ---- this unit ---- */

/* the s16 min the original inlined; MAX (macros.h) evaluates it twice (tu_001F2180.c's
   t1f2_lt16, sc_ctrl.c's sc_lt16) */
static inline s16 tda_lt16(s16 a, s16 b) {
    return a < b ? a : b;
}

/* the unit's point (TDA_POS as an inline: two of them as call arguments are evaluated left to
   right, the ternary macro right to left) */
static inline TdaXZ *tda_pos(TdaU *u) {
    if (u->flags & 0x20000) {
        return &u->f30;
    }
    return &u->f28;
}

/* min.s (SecretsScene.c's fminf_ee) */
static inline f32 tda_fmin(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* vu0CopyVector with the operands the other way round (source first): the source address is
   set up before the destination (`lui; addiu v1` before `addiu v0, sp`) */
static inline void tda_cpy(void *d, void *s) {
    __asm__ __volatile__(VU0_NR
        "lq $6, 0x0(%0)\n"
        "sq $6, 0x0(%1)\n"
        VU0_RE : : "r"(s), "r"(d) : "memory", "$6");
}

/* cell c lies in the rectangle r[0] .. r[1] (func_001F8220's gates) */
#define TDA_IN(c, r) ((r)[0].x <= (c)[0] && (c)[0] <= (r)[1].x && (r)[0].z <= (c)[1] && (c)[1] <= (r)[1].z)

static void func_0017DAE0(TdaU *u, int *n, int a, int b);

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

/* Draws a battle unit's markers on the mini-maps (one map per player): the marker of a player's
   horse, the dots of the unit or of its soldiers in the side's colour, the growing ring of a
   unit with flag 0x200 */
//@ func_0017DAE0 0x17dae0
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

/* the unit's timers; a player's unit (D_004FC4E0) counts its own timer D_004FC4D8 down and is
   let go when it runs out; one that stays near the player's unit loses the bits 0x102 */
//@ func_0017F6C0 0x17F6C0
static void func_0017F6C0(TdaU *u)
{
    TdaBool k;
    int *t;
    TdaBool z;

    if (u->f7A == 2) {
        u->f64++;
    } else {
        u->f64 = 0;
    }
    u->f68++;
    if (u->flags & 0x200000) {
        if (D_004FC4E0[0] == u - TDA_UNIT) {
            k = TDA_FALSE;
        } else {
            k = TDA_TRUE;
        }
        t = &D_004FC4D8[k];
        if (*t) {
            (*t)--;
        }
        z = *t == 0;
        if (z && !(D_004E2F70[0] & 4)) {
            func_001F5DC0((Unit88 *)u);
            u->flags &= ~0x200000;
            D_004FC4E0[k] = 0x184;
        }
        if (u->f84 & 0x100) {
            TdaU *p = &TDA_UNIT[k];
            if (func_0018C890(tda_pos(u), tda_pos(p)) <= 90000.0f) {
                u->f84 &= ~0x101;
            }
        }
    }
}

/* the point and direction of a unit from its leading soldier */
//@ func_0017F890 0x17F890
static void func_0017F890(TdaU *u)
{
    TdaE *e = TDA_E(u->f14);
    TdaXZ p;
    UnitCell c;

    func_00191510(&p, &e->f14->f90);
    if (e->fB8 & 0xC) {
        c.x = (int)p.x / 5000;
        c.z = (int)p.z / 5000;
        func_0018F370((u8 *)&c);
        u->f20 = wrap_h(e->f14->f50.y);
    }
    u->f30 = p;
}

/* the unit's position step: point, cells, and the BGM cue of record 0x11 */
//@ func_0017F9D0 0x17F9D0
static void func_0017F9D0(TdaU *u)
{
    int a;
    int b;
    TdaXZ p;
    int x;
    int z;
    UnitCell c;
    UnitCell d;

    if (D_004E2F70[0] & 0x10000000) {
        return;
    }
    if (u->flags & 0x20000) {
        func_0017F890(u);
        a = 1;
        b = 0;
    } else {
        u32 f = u->f84;
        u->f84 = f & ~0x40;
        a = f & 0x40;
        b = f & 0x80;
    }
    p = u->f30;
    x = p.x;
    z = p.z;
    c.x = x / 1000;
    c.z = z / 1000;
    if (a && !b && func_0018C640((u8 *)&c)) {
        *(u64 *)&u->f28 = *(u64 *)&p;
        if (*(u64 *)&p == *(u64 *)&u->f38 && (u32)(u->f7B - 3) < 2 && u->f04 != NULL) {
            u->f20 = wrap_h(D_003772B0[u->f04->fE]);
        }
        if (c.w != u->f46.w) {
            u->f46.w = c.w;
            d.x = x / 5000;
            d.z = z / 5000;
            if (d.w != u->f40.w) {
                func_001F9EC0(u);
                u->f40.w = d.w;
                func_001F9FC0(u);
            }
        }
    }
    if (u->f08 - D_004C7850[0] == 0x11) {
        if ((u->flags & 0x20000) && !(u->flags & 4)) {
            if (D_004CA8CB[0] && func_0017C250() != 0x16 && func_0017C260() == 0x28 && u->f7A == 2 && u->f79) {
                TdaE *t = TDA_E(u->f14)->f08;
                TdaBool has = t != NULL;
                if (has && (t->fB8 & 0xC)) {
                    func_00182770(1);
                }
            }
        } else {
            func_00182770(0);
        }
    }
}

/* the per-frame pass over the used units */
//@ func_0017FD00 0x17fd00
void func_0017FD00(void)
{
    u32 i;
    TdaU *u;
    int a;
    TdaBool b;
    int n;

    a = D_004E2F70[0] & 2;
    if ((D_004E5C60[0] & 0x4000000) || (a && (D_004E5CE8[0] & 0x4000000))) {
        b = TDA_TRUE;
    } else {
        b = TDA_FALSE;
    }
    n = 0;
    for (u = TDA_UNIT, i = 0; i < 0x184; i++, u++) {
        int ok = (u->flags & 1) && !(u->flags & 0xC40002);
        if (ok) {
            func_0017F9D0(u);
            func_0017F6C0(u);
            if (!(u->f84 & 0x8000)) {
                func_0017DAE0(u, &n, a, b);
            }
        }
    }
}

/* the troops of a unit from its soldiers' life */
//@ func_0017FE10 0x17fe10
void func_0017FE10(TdaU *u)
{
    s16 n;
    TdaE *e = TDA_E(u->f14);

    if (e->fB8 & 0x100) {
        u->f4E = MAX(tda_lt16(u->f4C, 0), 0);
    } else {
        u->f4E = MAX(tda_lt16(u->f4C, e->f80.f2), 0);
    }
    for (n = 0; e != NULL; e = e->f04) {
        n += e->f80.f2;
    }
    u->f52 = MAX(tda_lt16(u->f50, n), 0);
}

/* the unit leaves its soldiers */
//@ func_0017FF80 0x17FF80
void func_0017FF80(TdaU *u)
{
    u->f14 = 0x8F;
    u->flags &= ~0x20000;
    u->f84 |= 0x10;
}

/* the unit walks with its soldiers from entry k on */
//@ func_0017FFB0 0x17FFB0
void func_0017FFB0(TdaU *u, int k)
{
    u->f30 = *TDA_POS(u);
    u->f14 = k;
    u->flags |= 0x20000;
}

/* the soldiers' move speed */
//@ func_0017FFF0 0x17FFF0
static f32 func_0017FFF0(TdaU *u, f32 v)
{
    u32 f = u->flags;

    if (f & 0x400) {
        v *= 0.85f;
    }
    if (u->f79) {
        v *= 0.9f;
    }
    if (f & 0x20000) {
        TdaE *e = TDA_E(u->f14);
        if (u->f08 - D_004C7850[0] == 0x11) {
            v *= 0.5f;
        } else {
            v *= 0.95f;
            if (e->f14->f11C) {
                v *= 0.8f;
            }
        }
        if (u->f7A == 3) {
            v *= 0.5f;
        }
    }
    return v;
}

/* all soldiers of the unit in the goal's cell: the unit leaves them (0); else 1 */
//@ func_00180110 0x180110
static int func_00180110(TdaU *u)
{
    TdaE *e;
    int ok;
    UnitCell d;
    UnitCell c;
    TdaXZ p;

    if (u->flags & 0x20000) {
        c.x = (int)u->f38.x / 1000;
        c.z = (int)u->f38.z / 1000;
        e = TDA_E(u->f14);
        ok = 1;
        for (; e != NULL; e = e->f04) {
            func_00191510(&p, &e->f14->f40);
            d.x = (int)p.x / 1000;
            d.z = (int)p.z / 1000;
            if (d.w != c.w) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            func_001C02B0(u);
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}

/* the squared x / z distance of the unit's point (f28 or f30 by sel; through its area's frame
   when it stands in an area, func_001914E0) to the two players' points pos[0] / pos[1]: the
   smaller one, *d; a player whose area (area[k], func_00191070) is not this one counts only
   through the gates r[k] of its area (on[k], func_001F8220: four cell rectangles). Returns 1
   when the unit is near (*d < SPR 0x170), with flags & 0x8000 marks it in 0x10000 instead */
//@ func_00180290 0x180290
static int func_00180290(TdaU *u, f32 *d, QVec *pos, int *on, int *area, TdaC2 (*r)[8], int sel)
{
    u8 c1[2];
    u8 c5[2];
    TdaXZ p;
    QVec q;
    f32 d0;
    f32 d1;
    int n;

    if (sel) {
        *(u64 *)&p = *(u64 *)&u->f28;
    } else {
        *(u64 *)&p = *(u64 *)&u->f30;
    }
    d1 = SPR(f32, 0x170);
    d0 = d1;
    if (u->flags & 0x4000000) {
        c5[0] = (int)p.x / 5000;
        c5[1] = (int)p.z / 5000;
        c1[0] = (int)p.x / 1000;
        c1[1] = (int)p.z / 1000;
        n = func_00191070(c5);
        if (n > 0) {
            func_001914E0(&q, &p);
        } else {
            q.x = p.x;
            q.y = 0.0f;
            q.z = p.z;
            q.w = 1.0f;
        }
        if (n == area[0]) {
            d0 = vu0Distance2XZ(&q, &pos[0]);
        } else if (on[0] && (TDA_IN(c1, &r[0][0]) || TDA_IN(c1, &r[0][2]) || TDA_IN(c1, &r[0][4]) || TDA_IN(c1, &r[0][6]))) {
            d0 = vu0Distance2XZ(&q, &pos[0]);
        }
        if (n == area[1]) {
            d1 = vu0Distance2XZ(&q, &pos[1]);
        } else if (on[1] && (TDA_IN(c1, &r[1][0]) || TDA_IN(c1, &r[1][2]) || TDA_IN(c1, &r[1][4]) || TDA_IN(c1, &r[1][6]))) {
            d1 = vu0Distance2XZ(&q, &pos[1]);
        }
    } else {
        q.x = p.x;
        q.y = 0.0f;
        q.z = p.z;
        q.w = 1.0f;
        if (area[0] == 0) {
            d0 = vu0Distance2XZ(&q, &pos[0]);
        }
        if (area[1] == 0) {
            d1 = vu0Distance2XZ(&q, &pos[1]);
        }
    }
    *d = tda_fmin(d0, d1);
    if (u->flags & 0x8000) {
        if (!(*d < SPR(f32, 0x170))) {
            u->flags &= ~0x10000;
        } else {
            u->flags |= 0x10000;
        }
        *d = 0.0f;
    } else if (!(*d < SPR(f32, 0x170))) {
        return 0;
    }
    return 1;
}

/* the soldiers' pass, once a frame (tu_001BF8E0.c): every tenth unit a frame (all of them after
   D_004FC4F0, and every one that walks with its soldiers or has flags & 0x8000) is measured
   against the players (func_00180290); the near ones that fit into the budget SPR 0x160 of
   soldiers (nearest first) are kept, the others lose their soldiers (func_001C02B0); a kept
   one gets them (func_001C1470), with a sound and a smoke on each when it comes from 0x100000 */
//@ func_001808D0 0x1808d0
void func_001808D0(void)
{
    f32 f;
    u8 c5a[2];
    u8 c5b[2];
    u8 c1[2];
    TdaXZ p0;
    int area[2];
    int on[2];
    TdaXZ p1;
    f32 dist[0x184];
    TdaU *list[0x184];
    QVec pos[2];
    TdaC2 r[2][8];
    int all;
    int x;
    int z;
    int rest;
    u32 i;
    u32 k;
    u32 n;
    u32 sum;
    u32 cnt;
    TdaU *u;
    TdaU **pl;
    f32 *pd;
    TdaU *t;
    TdaE *e;

    if (D_004FC4F0[0]) {
        all = 1;
        D_004FC4F0[0] = 0;
    } else {
        all = 0;
    }
    on[1] = 0;
    on[0] = 0;
    tda_cpy(&pos[0], &D_004843E0);
    pos[0].y = 0.0f;
    *(u64 *)&p0 = *(u64 *)TDA_POS(&TDA_UNIT[0]);
    x = (int)p0.x;
    z = (int)p0.z;
    c5a[0] = x / 5000;
    c5a[1] = z / 5000;
    area[0] = func_00191070(c5a);
    if (D_004E5C60[0] & 0x4000000) {
        c1[0] = x / 1000;
        c1[1] = z / 1000;
        on[0] = func_001F8220(c1, r[0]);
    }
    if (D_004E2F70[0] & 2) {
        tda_cpy(&pos[1], &D_00484A10);
        pos[1].y = 0.0f;
        *(u64 *)&p1 = *(u64 *)TDA_POS(&TDA_UNIT[1]);
        x = (int)p1.x;
        z = (int)p1.z;
        c5b[0] = x / 5000;
        c5b[1] = z / 5000;
        area[1] = func_00191070(c5b);
        if (D_004E5CE8[0] & 0x4000000) {
            c1[0] = x / 1000;
            c1[1] = z / 1000;
            on[1] = func_001F8220(c1, r[1]);
        }
        if (func_00190890(c5a, 0x8000) || func_00190890(c5b, 0x8000)) {
            f = 3000.0f;
        } else {
            f = 4000.0f;
        }
    } else {
        if (area[0] > 0) {
            f = 4000.0f;
        } else if (func_00190890(c5a, 0x8000)) {
            f = 4500.0f;
        } else {
            f = 7500.0f;
        }
        area[1] = -1;
    }
    func_001C3260(1, f);
    rest = D_004E2FAC[0] % 10;
    n = 0;
    sum = 0;
    for (u = &TDA_UNIT[4], i = 4, pl = list, pd = dist; i < 0x184; i++, u++) {
        int ok = (u->flags & 1) && !(u->flags & 0xC40002);
        if (ok && !(u->f84 & 0x20000)) {
            if ((u->flags & 0x20000) || all || i % 10 == rest || (u->flags & 0x8000)) {
                if (u->flags & 0x20000) {
                    if (!func_00180290(u, &f, pos, on, area, r, 0) && !func_00180290(u, &f, pos, on, area, r, 1)) {
                        func_001C02B0(u);
                        continue;
                    }
                } else if (!func_00180290(u, &f, pos, on, area, r, 1)) {
                    continue;
                }
                if (u->f7A == 3 && !func_00180110(u)) {
                    continue;
                }
                f = func_0017FFF0(u, f);
                *pd++ = f;
                *pl++ = u;
                n++;
                sum += u->f74 + 1;
            }
        }
    }
    if (sum <= SPR(u32, 0x160)) {
        cnt = n;
    } else {
        for (i = 1; i < n; i++) {
            for (k = i; k != 0; k--) {
                if (!(dist[k] < dist[k - 1])) {
                    break;
                }
                f = dist[k];
                dist[k] = dist[k - 1];
                dist[k - 1] = f;
                t = list[k];
                list[k] = list[k - 1];
                list[k - 1] = t;
            }
        }
        sum = 0;
        for (i = 0; i < n; i++) {
            sum += list[i]->f74 + 1;
            if (sum > SPR(u32, 0x160)) {
                break;
            }
        }
        cnt = i;
        for (; i < n; i++) {
            if (list[i]->flags & 0x20000) {
                func_001C02B0(list[i]);
            }
        }
    }
    for (i = 0; i < cnt; i++) {
        u = list[i];
        if (!(u->flags & 0x20000)) {
            if (u->flags & 0x100000) {
                if (dist[i] <= 1000000.0f) {
                    u->flags &= ~0x100000;
                    func_001C1470(u);
                    e = TDA_E(u->f14);
                    func_002EB0E0(u->f14, 0x231);
                    SPR(int, 0xD60) = 0;
                    for (; e != NULL; e = e->f04) {
                        func_001CE720(0x38, &e->f14->f40, NULL, 8);
                    }
                }
            } else {
                func_001C1470(u);
            }
        }
    }
}
