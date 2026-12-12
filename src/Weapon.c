/* Weapon.c -- 0x16BDA0-0x16E910 (23 functions, 0x2B70 bytes).
   The character weapons (written in batch 82 as staging, promoted in batch 83). A weapon
   object `Wp` (0x70, cleared by func_0016D310, set up by func_0016D330, released by
   func_0016D940, updated by func_0016DCC0) owns a model instance and up to four "blade"
   records `WpRec` (0xB0) taken from the pool D_0047D000[0xA0]; a record holds a start point
   and a tip offset, the matrix they are transformed by, the transformed base / tip of this
   and of the previous frame and a trail object (f68, tu_00210B60's func_002111B0 /
   func_00211270). Two LINKDATA tables (1/0x14F: 0x20-byte model id lists, 1/0x150: 0x30-byte
   blade definitions) are loaded by func_0016BDA0; D_00483E00 is a per-weapon-model "loaded"
   flag array (func_0016C0A0 sets it, func_0016C170 reads it).
   Notes: docs/notes/batch82.md, docs/notes/batch83.md.

   All 23 functions in C (func_0016C7B0 batch 83). Statics: func_0016C1B0, func_0016C250,
   func_0016C420, func_0016C5B0 (their callers keep t-registers / v0 / a0 / a1 / f13 across
   the calls). No pragmas. Bullet.c keeps its own declaration of func_0016C7B0 (it passes an
   int as `out`).

   Data (docs/notes/batch82.md):
     .sbss   0x39C494-0x39C4A0: D_0039C494 (model id lists), D_0039C498 (blade table),
             D_0039C49C (number of blade table entries) - externs
     .bss    0x47D000-0x483E00 the record pool D_0047D000[0xA0], 0x483E00 the flags
             D_00483E00[0x85] - externs; D_0047CFE0 (a WpSeg, 0x47CFE0, inside the file map's
             tu_0016B970 range, but Weapon's func_0016D330 is its only user) - extern
     .rodata 0x376F08-0x376F18: "Weapon.c" (func_0016BDA0 only; the file map's end was
             corrected in batch 83: 0x376F18 is libpad's string) */

#include "common.h"
#include "types.h"
#include "linkdata.h"       /* func_001026A0 / 0x102650 / 0x102E90 */
#include "model.h"          /* Model, ModelInst, ModelInst2, func_00150070, func_001499F0 */
#include "ModelManager.h"   /* D_00515060, func_001C50C0 / 0x1C5200 / 0x1C5A30 / 0x1C5A80 */
#include "vu0.h"            /* vu0Distance2XY (batch 83) */
#include "Weapon.h"

/* func_00118950 (fill), QVec: include/types.h */

/* ---- types ---- */

/* a blade definition: start point and offset to the tip (0x18; func_0016C1B0's source) */
typedef struct {
    f32 p[3];           /* 0x00 */
    f32 d[3];           /* 0x0C */
} WpSeg;

/* blade table entry (LINKDATA 1/0x150, D_0039C498[], func_0016BFB0) */
typedef struct {
    WpSeg s[2];         /* 0x00 */
} WpSegs;               /* 0x30 */

/* model id list (LINKDATA 1/0x14F, D_0039C494[], func_0016BFA0): 2 x 4 model ids, 0xFF = none */
typedef struct {
    u8 f00[2];
    struct {
        u8 f0;
        u8 id;          /* model index of ModelManager (func_001C50C0 / func_001C5200) */
    } e[2][4];          /* 0x02 */
    u8 pad12[0xE];
} WpMdl;                /* 0x20 */

/* the trail object of a blade (tu_00210B60, asm); only the two points are known */
typedef struct WpTrail {
    u8 pad00[0x20];
    QVec f20;           /* 0x20 */
    QVec f30;           /* 0x30 */
} WpTrail;

/* a blade record (pool D_0047D000[0xA0], 0xB0 bytes) */
typedef struct {
    QVec p;             /* 0x00 start point (w = 1) */
    QVec d;             /* 0x10 offset to the tip (w = 0) */
    QVec cur[2];        /* 0x20 base / tip transformed by m */
    QVec old[2];        /* 0x40 the previous frame's cur */
    s8 used : 1;        /* 0x60 bit 0 */
    s8 b1 : 1;          /*      bit 1 */
    s8 b2 : 1;          /*      bit 2 */
    u8 pad61[3];
    f32 f64;            /* 0x64 length scale */
    WpTrail *f68;       /* 0x68 */
    u8 pad6C[4];
    QVec m[4];          /* 0x70 */
} WpRec;                /* 0xB0 */

/* a weapon (0x70; inside the character objects of tu_00151020 / tu_00164C10 / tu_002EC250) */
typedef struct {
    QVec m[4];          /* 0x00 matrix */
    u8 pad40[4];
    union {
        void *p;
        ModelInst *a;   /* big == 0 (ModelManager func_001C5A30) */
        ModelInst2 *b;  /* big == 1 (ModelManager func_001C5A80) */
    } mdl;              /* 0x44 */
    u8 kind;            /* 0x48 weapon kind (index of both LINKDATA tables and of D_00515060) */
    u8 f49;             /* 0x49 copied to ModelInst + 0x165 */
    u8 pad4A[2];
    s8 b0 : 1;          /* 0x4C bit 0: set up */
    s8 b1 : 1;          /*      bit 1 */
    s8 big : 1;         /*      bit 2: mdl is a ModelInst2 */
    s8 two : 1;         /*      bit 3: two blades (r50[1]) */
    s8 skip : 1;        /*      bit 4: no blades */
    s8 b5 : 1;          /*      bit 5 (func_0016DCC0: copy cur to old) */
    s8 b6 : 1;          /*      bit 6 */
    s8 b7 : 1;          /*      bit 7 */
    s8 trail : 1;       /* 0x4D bit 0: the blades have trail objects (func_0016D890) */
    u8 pad4E[2];
    WpRec *r50[2];      /* 0x50 */
    WpRec *r58[2];      /* 0x58 */
    u8 pad60[8];
    f32 f68;            /* 0x68 */
    f32 f6C;            /* 0x6C */
} Wp;                   /* 0x70 */

/* ---- externs ---- */

extern WpMdl *D_0039C494;       /* .sbss */
extern WpSegs *D_0039C498;      /* .sbss */
extern u32 D_0039C49C;          /* .sbss */
extern WpSeg D_0047CFE0;        /* .bss */
extern WpRec D_0047D000[0xA0];  /* .bss */
extern u8 D_00483E00[0x85];     /* .bss */

/* tu_00147B30 (asm): the model's bone matrix k. Unit-local on purpose (batch 83): u8 from the
   callee's andi; effect.c's caller needs `int k` (model.h) */
QVec *func_0014FBE0(void *mdl, u8 k);
/* tu_00210B60 (asm): the trail objects */
void func_002111B0(WpTrail *t);
void func_00211270(WpTrail *t, QVec *m, int b);

/* this unit, defined later */
static void func_0016C190(WpRec *r);
void func_0016D940(Wp *w);

/* ---- helpers ---- */

/* lo <= k <= hi. Two spellings: func_0016D330's count chain recomputes `k - 0x3C` after the
 * test chain computed it; the signed subtraction of WP_IN and the unsigned one of WP_INU are
 * not CSE'd with each other (one spelling for both chains reuses the first result). */
#define WP_IN(k, lo, hi) ((u32)((k) - (lo)) <= (hi) - (lo))
#define WP_INU(k, lo, hi) ((k) - (u32)(lo) <= (hi) - (lo))

/* the 0x85 model flags (func_0016BDA0, func_0016BF20) */
static inline void wp_clr_flags(void) {
    int i;
    for (i = 0; i < 0x85; i++) {
        D_00483E00[i] = 0;
    }
}

/* first free blade record (func_0016D330, three times) */
static inline WpRec *wp_alloc(void) {
    int i;
    WpRec *r;
    for (i = 0, r = D_0047D000; i < 0xA0; i++, r++) {
        if (!r->used) {
            return r;
        }
    }
    return NULL;
}

#define WP_MAX(a, b) ((a) > (b) ? (a) : (b))
#define WP_MIN(a, b) ((a) > (b) ? (b) : (a))

/* func_0016C7B0 (batch 83): the five points of a quad projected to two axes, and the bounding
 * box of the first four (nested macros: the original's double evaluation) */
#define WP_PT2(a, b) \
    pt[0].x = q[0].a; pt[0].y = q[0].b; \
    pt[1].x = q[1].a; pt[1].y = q[1].b; \
    pt[2].x = q[2].a; pt[2].y = q[2].b; \
    pt[3].x = q[3].a; pt[3].y = q[3].b; \
    pt[4].x = q[4].a; pt[4].y = q[4].b;
#define WP_MIN4(c) WP_MIN(pt[0].c, WP_MIN(pt[1].c, WP_MIN(pt[2].c, pt[3].c)))
#define WP_MAX4(c) WP_MAX(pt[0].c, WP_MAX(pt[1].c, WP_MAX(pt[2].c, pt[3].c)))

/* number of r58 blades of a weapon kind (func_0016DCC0, twice; func_0016D330 writes the same
 * chain in place) */
static inline int wp_n58(int k) {
    int m;
    if (WP_INU(k, 0x3C, 0x3F)) {
        m = 2;
    } else if (WP_INU(k, 0x6C, 0x6F)) {
        m = 2;
    } else if (WP_INU(k, 0x64, 0x67)) {
        m = 2;
    } else if (WP_INU(k, 0x68, 0x6B)) {
        m = 1;
    } else {
        m = 0;
    }
    return m;
}

/* copy a blade's cur[] to old[] (func_0016DCC0, seven times). A macro: as a static inline
 * (int i) the two addresses are formed in the other order (src before dst) */
#define WP_KEEP(r) { int k; for (k = 0; k < 2; k++) vu0CopyVector(&(r)->old[k], &(r)->cur[k]); }

/* ---- functions ---- */

//@ func_0016BDA0 0x16BDA0
void func_0016BDA0(void) {
    int i;
    WpRec *r;
    func_00102650(1, 0x14F);
    D_0039C494 = func_001026A0(1, 0x14F, 0, 1, 0, 0, "Weapon.c", 0x1C);
    D_0039C49C = func_00102650(1, 0x150) / sizeof(WpSegs);
    D_0039C498 = func_001026A0(1, 0x150, 0, 1, 0, 0, "Weapon.c", 0x23);
    for (r = D_0047D000, i = 0; i < 0xA0; i++, r++) {
        func_0016C190(r);
    }
    wp_clr_flags();
}

//@ func_0016BEF0 0x16BEF0
void func_0016BEF0(void) {
    func_00102E90(D_0039C494);
    D_0039C494 = NULL;
    func_00102E90(D_0039C498);
    D_0039C498 = NULL;
    D_0039C49C = 0;
}

//@ func_0016BF20 0x16BF20
void func_0016BF20(void) {
    wp_clr_flags();
}

//@ func_0016BFA0 0x16BFA0
WpMdl *func_0016BFA0(int i) {
    return &D_0039C494[i];
}

//@ func_0016BFB0 0x16BFB0
WpSegs *func_0016BFB0(u32 i) {
    WpSegs *s;
    if (i < D_0039C49C) {
        s = &D_0039C498[i];
    } else {
        s = NULL;
    }
    return s;
}

//@ func_0016BFF0 0x16BFF0
int func_0016BFF0(int k, int wait) {
    WpMdl *t = func_0016BFA0(k);
    int i;
    int j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            if (t->e[i][j].id != 0xFF && !func_001C50C0(t->e[i][j].id, wait)) {
                return 0;
            }
        }
    }
    return 1;
}

//@ func_0016C0A0 0x16C0A0
int func_0016C0A0(int k, int fmt, int area) {
    WpMdl *t = func_0016BFA0(k);
    int i;
    int j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            if (t->e[i][j].id != 0xFF && !func_001C5200(t->e[i][j].id, fmt, area)) {
                return 0;
            }
        }
    }
    D_00483E00[k] = 1;
    return 1;
}

//@ func_0016C170 0x16C170
u8 func_0016C170(int k) {
    return D_00483E00[k];
}

//@ func_0016C190 0x16C190
static void func_0016C190(WpRec *r) {
    func_00118950(r, sizeof(WpRec), 0);
}

//@ func_0016C1B0 0x16C1B0
static void func_0016C1B0(WpRec *r, WpSeg *s) {
    QVec t;
    r->p.x = s->p[0];
    r->p.y = s->p[1];
    r->p.z = s->p[2];
    r->p.w = 1.0f;
    r->d.x = s->d[0];
    r->d.y = s->d[1];
    r->d.z = s->d[2];
    r->d.w = 0.0f;
    vu0AddVector(&t, &r->d, &r->p);
    vu0CopyVector(&r->cur[0], &r->p);
    vu0CopyVector(&r->old[0], &r->p);
    vu0CopyVector(&r->cur[1], &t);
    vu0CopyVector(&r->old[1], &t);
    r->f64 = 1.0f;
}

//@ func_0016C250 0x16c250
static void func_0016C250(WpRec *r, QVec *m, f32 a, f32 b, f32 c, f32 d) {
    u32 i;
    f32 x;
    QVec t;
    for (i = 0; i < 2; i++) {
        vu0CopyVector(&r->old[i], &r->cur[i]);
    }
    vu0CopyMatrix(r->m, m);
    r->f64 = b;
    if (1.0f != r->p.w) {
        r->p.w = 1.0f;
    }
    if (r->d.x < 0.0f) {
        x = r->d.x - a;
    } else {
        x = r->d.x + a;
    }
    x *= b;
    x += c;
    x *= d;
    t.w = 1.0f;
    t.x = r->p.x + x;
    t.y = r->p.y + r->d.y;
    t.z = r->p.z + r->d.z;
    vu0CopyVector(&r->cur[0], &r->p);
    vu0ApplyMatrix(&r->cur[0], r->m, &r->cur[0]);
    if (0.0f != r->cur[0].w) {
        vu0DivVector(&r->cur[0], &r->cur[0], r->cur[0].w);
    }
    vu0CopyVector(&r->cur[1], &t);
    vu0ApplyMatrix(&r->cur[1], r->m, &r->cur[1]);
    if (0.0f != r->cur[0].w) {
        vu0DivVector(&r->cur[1], &r->cur[1], r->cur[1].w);
    }
}

//@ func_0016C420 0x16c420
static int func_0016C420(QVec *p, QVec *a, QVec *b, f32 rad) {
    int ret = 0;
    f32 r2 = rad * rad;
    f32 dx;
    f32 dy;
    f32 t;
    f32 d3;
    QVec q;
    if (!(r2 < vu0Distance2XY(p, a)) || !(r2 < vu0Distance2XY(p, b))) {
        return 1;
    }
    dx = b->x - a->x;
    dy = b->y - a->y;
    t = (dx * (p->x - a->x) + dy * (p->y - a->y)) / (dx * dx + dy * dy);
    if (0.0f <= t && !(1.0f < t)) {
        q.x = a->x + dx * t;
        q.y = a->y + dy * t;
        d3 = vu0Distance2XY(p, &q);
        if (!(r2 < d3)) {
            ret = 1;
        }
    }
    return ret;
}

//@ func_0016C5B0 0x16C5B0
static int func_0016C5B0(QVec *r, QVec *a, QVec *b) {
    int ret = 0;
    f32 dx;
    f32 dy;
    f32 k;
    f32 c;
    f32 y0;
    f32 y1;
    if (WP_MAX(a->x, b->x) >= r->x && WP_MIN(a->x, b->x) <= r->x + r->z
        && WP_MAX(a->y, b->y) >= r->y && WP_MIN(a->y, b->y) <= r->y + r->w) {
        if ((a->x >= r->x && a->x <= r->x + r->z && a->y >= r->y && a->y <= r->y + r->w)
            || (b->x >= r->x && b->x <= r->x + r->z && b->y >= r->y && b->y <= r->y + r->w)) {
            ret = 1;
        } else if (0.0f == (dy = b->y - a->y)) {
            if (a->y >= r->y && a->y <= r->y + r->w) {
                ret = 1;
            }
        } else if (0.0f == (dx = b->x - a->x)) {
            if (a->x >= r->x && a->x <= r->x + r->z) {
                ret = 1;
            }
        } else {
            k = dy / dx;
            c = a->y - a->x * k;
            y0 = c + k * r->x;
            y1 = c + k * (r->x + r->z);
            if (WP_MAX(y0, y1) >= r->y && WP_MIN(y0, y1) <= r->y + r->w) {
                ret = 1;
            }
        }
    }
    return ret;
}

//@ func_0016C7B0 0x16c7b0
int func_0016C7B0(QVec *q, QVec *pos, QVec *out, f32 v, f32 h) {
    int ret = 0;
    u32 i;
    QVec pt[5];
    QVec r;
    QVec t;
    r.x = pos->x - h;
    r.y = pos->y - v;
    r.z = 2.0f * h;
    r.w = v;
    WP_PT2(x, y)
    for (i = 0; i < 4; i++) {
        if (func_0016C5B0(&r, &pt[i], &pt[i + 1])) {
            break;
        }
    }
    if (i < 4 || (WP_MIN4(y) < r.y && WP_MAX4(y) > r.y + r.w && WP_MIN4(x) < r.x
                  && WP_MAX4(x) > r.x + r.z)) {
        r.x = pos->z - h;
        WP_PT2(z, y)
        for (i = 0; i < 4; i++) {
            if (func_0016C5B0(&r, &pt[i], &pt[i + 1])) {
                break;
            }
        }
        if (i < 4 || (WP_MIN4(y) < r.y && WP_MAX4(y) > r.y + r.w && WP_MIN4(x) < r.x
                      && WP_MAX4(x) > r.x + r.z)) {
            WP_PT2(x, z)
            if (WP_MIN4(y) < pos->z - h && WP_MAX4(y) > pos->z + h && WP_MIN4(x) < pos->x - h
                && WP_MAX4(x) > pos->x + h) {
                ret = 1;
                vu0CopyVector(out, q);
            } else {
                vu0CopyVector(&t, pos);
                t.y = t.z;
                for (i = 0; i < 4; i++) {
                    if (func_0016C420(&t, &pt[i], &pt[i + 1], h)) {
                        ret = 1;
                        vu0CopyVector(out, &t);
                        break;
                    }
                }
            }
        }
    }
    return ret;
}

//@ func_0016D310 0x16D310
void func_0016D310(Wp *w) {
    func_00118950(w, sizeof(Wp), 0);
}

//@ func_0016D330 0x16D330
int func_0016D330(Wp *w, int kind, int f49, int big, int two, int skip) {
    int n;
    int i;
    int m;
    WpSegs *s;
    vu0UnitMatrix(w->m);
    w->kind = kind;
    w->f49 = f49;
    if (two) {
        n = 2;
    } else {
        n = 1;
    }
    if (!skip) {
        s = func_0016BFB0(w->kind);
        for (i = 0; i < n; i++) {
            w->r50[i] = wp_alloc();
            w->r50[i]->used = 1;
            w->r50[i]->b1 = 0;
            w->r50[i]->b2 = 0;
            func_0016C1B0(w->r50[i], &s->s[i]);
        }
        if (WP_IN(w->kind, 0x3C, 0x3F) || WP_IN(w->kind, 0x6C, 0x6F) || WP_IN(w->kind, 0x64, 0x67)
            || WP_IN(w->kind, 0x68, 0x6B)) {
            if (WP_INU(w->kind, 0x3C, 0x3F)) {
                m = 2;
            } else if (WP_INU(w->kind, 0x6C, 0x6F)) {
                m = 2;
            } else if (WP_INU(w->kind, 0x64, 0x67)) {
                m = 2;
            } else if (WP_INU(w->kind, 0x68, 0x6B)) {
                m = 1;
            } else {
                m = 0;
            }
            for (i = 0; i < m; i++) {
                w->r58[i] = wp_alloc();
                w->r58[i]->used = 1;
                w->r58[i]->b1 = 0;
                w->r58[i]->b2 = 0;
                func_0016C1B0(w->r58[i], s->s);
            }
        }
        if (WP_IN(w->kind, 0x30, 0x37) || WP_IN(w->kind, 0x14, 0x1B)) {
            w->r58[0] = wp_alloc();
            w->r58[0]->used = 1;
            w->r58[0]->b1 = 0;
            w->r58[0]->b2 = 0;
            func_0016C1B0(w->r58[0], &D_0047CFE0);
        }
    }
    if (big) {
        w->mdl.b = func_001C5A80();
        if (w->mdl.b == NULL) {
            func_0016D940(w);
            return 0;
        }
        w->mdl.b->used = 1;
        func_001499F0(w->mdl.b, &D_00515060[kind], 0);
    } else {
        ModelInst *a;
        w->mdl.a = a = func_001C5A30();
        if (a == NULL) {
            func_0016D940(w);
            return 0;
        }
        a->used = 1;
        func_00150070(a, &D_00515060[kind]);
        a->f165 = w->f49;
    }
    w->b0 = 1;
    w->b1 = 0;
    w->big = big;
    w->two = two;
    w->skip = skip;
    w->b7 = 0;
    w->trail = 0;
    return 1;
}

//@ func_0016D890 0x16D890
static void func_0016D890(Wp *w) {
    u32 i;
    for (i = 0; i < 2; i++) {
        if (w->r50[i] != NULL && w->r50[i]->f68 != NULL) {
            func_002111B0(w->r50[i]->f68);
            w->r50[i]->f68 = NULL;
        }
    }
    for (i = 0; i < 2; i++) {
        if (w->r58[i] != NULL && w->r58[i]->f68 != NULL) {
            func_002111B0(w->r58[i]->f68);
            w->r58[i]->f68 = NULL;
        }
    }
}

//@ func_0016D940 0x16D940
void func_0016D940(Wp *w) {
    int i;
    if (w->mdl.p != NULL) {
        if (w->big) {
            w->mdl.b->f1E8 = 0;
            w->mdl.b->used = 0;
        } else {
            w->mdl.a->f160 = 0;
            w->mdl.a->used = 0;
        }
    }
    w->mdl.p = NULL;
    if (w->trail) {
        func_0016D890(w);
    }
    for (i = 0; i < 2; i++) {
        if (w->r50[i] != NULL) {
            w->r50[i]->used = 0;
            w->r50[i]->b1 = 0;
            w->r50[i]->b2 = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (w->r58[i] != NULL) {
            w->r58[i]->used = 0;
            w->r58[i]->b1 = 0;
            w->r58[i]->b2 = 0;
        }
    }
    func_0016D310(w);
}

//@ func_0016DAE0 0x16DAE0
void func_0016DAE0(WpRec *r, f32 a) {
    WpTrail *t = r->f68;
    f32 x;
    vu0CopyVector(&t->f20, (void *)0x70000030);
    vu0CopyVector(&t->f30, (void *)0x70000030);
    if (r->d.x < 0.0f) {
        x = r->d.x - a;
    } else {
        x = r->d.x + a;
    }
    x *= r->f64;
    t->f20.x = r->p.x + x;
    t->f30.x = r->p.x;
}

//@ func_0016DB50 0x16DB50
static void func_0016DB50(WpRec *r, f32 a) {
    WpTrail *t = r->f68;
    f32 x;
    if (t == NULL) {
        return;
    }
    vu0CopyVector(&t->f20, (void *)0x70000030);
    vu0CopyVector(&t->f30, (void *)0x70000030);
    if (r->d.x < 0.0f) {
        x = r->d.x - a;
    } else {
        x = r->d.x + a;
    }
    t->f20.x = r->p.x + x;
    t->f30.x = r->p.x;
}

//@ func_0016DBC0 0x16DBC0
static void func_0016DBC0(WpTrail *t, QVec *m, int b) {
    if (t != NULL) {
        func_00211270(t, m, b);
    }
}

//@ func_0016DBE0 0x16DBE0
static void func_0016DBE0(Wp *w, QVec *m, int b) {
    u32 i;
    for (i = 0; i < 2; i++) {
        if (w->r50[i] != NULL) {
            func_0016DBC0(w->r50[i]->f68, m, b);
        }
    }
    if (w->r58[0] != NULL && !WP_IN(w->kind, 0x30, 0x37) && !WP_IN(w->kind, 0x14, 0x1B)) {
        func_0016DBC0(w->r58[0]->f68, m, b);
    }
    if (w->r58[1] != NULL) {
        func_0016DBC0(w->r58[1]->f68, m, b);
    }
}

//@ func_0016DCC0 0x16DCC0
void func_0016DCC0(Wp *w, QVec *m, int b, int upd, int upd2, f32 p, f32 q) {
    int i;
    int n;
    WpRec *r;
    QVec *m1;
    QVec *m0;
    f32 len;
    w->f68 = q;
    w->f6C = p;
    vu0CopyMatrix(w->m, m);
    if (WP_IN(w->kind, 0x3C, 0x3F)) {
        r = w->r50[0];
        if (upd && upd2) {
            m1 = func_0014FBE0(w->mdl.p, 1);
            func_0016C250(r, m1, w->f68, w->f6C, 0.0f, 1.0f);
            if (w->trail) {
                func_0016DBC0(r->f68, m1, b);
            }
            if (w->b5) {
                WP_KEEP(r);
            }
            for (i = 0; i < 2; i++) {
                r = w->r58[i];
                m1 = func_0014FBE0(w->mdl.p, i + 2);
                func_0016C250(r, m1, w->f68, w->f6C, 0.0f, 1.0f);
                if (w->trail) {
                    func_0016DBC0(r->f68, m1, b);
                }
                if (w->b5) {
                    WP_KEEP(r);
                }
            }
        } else if (w->trail) {
            m1 = func_0014FBE0(w->mdl.p, 1);
            func_0016DBC0(r->f68, m1, b);
            for (i = 0; i < 2; i++) {
                r = w->r58[i];
                m1 = func_0014FBE0(w->mdl.p, i + 2);
                func_0016DBC0(r->f68, m1, b);
            }
        }
    } else if (WP_IN(w->kind, 0x64, 0x67) || WP_IN(w->kind, 0x68, 0x6B)) {
        r = w->r50[0];
        if (upd && upd2) {
            m1 = func_0014FBE0(w->mdl.p, 0);
            func_0016C250(r, m1, w->f68, w->f6C, 0.0f, 1.0f);
            if (w->trail) {
                func_0016DBC0(r->f68, m1, b);
            }
            if (w->b5) {
                WP_KEEP(r);
            }
            n = wp_n58(w->kind);
            for (i = 0; i < n; i++) {
                WpRec *q = w->r58[i];
                m1 = func_0014FBE0(w->mdl.p, i + 1);
                func_0016C250(q, m1, w->f68, w->f6C, 0.0f, 1.0f);
                if (w->trail) {
                    func_0016DBC0(q->f68, m1, b);
                }
                if (w->b5) {
                    WP_KEEP(q);
                }
            }
        } else if (w->trail) {
            m1 = func_0014FBE0(w->mdl.p, 0);
            func_0016DBC0(r->f68, m1, b);
            n = wp_n58(w->kind);
            for (i = 0; i < n; i++) {
                r = w->r58[i];
                m1 = func_0014FBE0(w->mdl.p, i + 1);
                func_0016DBC0(r->f68, m1, b);
            }
        }
    } else if (WP_IN(w->kind, 0x6C, 0x6F)) {
        r = w->r50[0];
        if (upd && upd2) {
            QVec t1;
            QVec t0;
            m1 = func_0014FBE0(w->mdl.p, 1);
            m0 = func_0014FBE0(w->mdl.p, 0);
            vu0ApplyMatrix(&t1, m1, (void *)0x70000030);
            vu0DivVector(&t1, &t1, t1.w);
            vu0ApplyMatrix(&t0, m0, (void *)0x70000030);
            vu0DivVector(&t0, &t0, t0.w);
            len = vu0Distance(&t0, &t1);
            func_0016C250(r, m1, 0.0f, len, w->f68, w->f6C);
            if (w->trail) {
                func_0016DB50(r, len);
                func_0016DBC0(r->f68, m1, b);
            }
            if (w->b5) {
                WP_KEEP(r);
            }
            for (i = 0; i < 2; i++) {
                r = w->r58[i];
                m1 = func_0014FBE0(w->mdl.p, i + 2);
                m0 = func_0014FBE0(w->mdl.p, i + 1);
                vu0ApplyMatrix(&t1, m1, (void *)0x70000030);
                vu0DivVector(&t1, &t1, t1.w);
                vu0ApplyMatrix(&t0, m0, (void *)0x70000030);
                vu0DivVector(&t0, &t0, t0.w);
                len = vu0Distance(&t0, &t1);
                func_0016C250(r, m1, 0.0f, len, w->f68, w->f6C);
                if (w->trail) {
                    func_0016DB50(r, len);
                    func_0016DBC0(r->f68, m1, b);
                }
                if (w->b5) {
                    WP_KEEP(r);
                }
            }
        } else if (w->trail) {
            QVec t1;
            QVec t0;
            m1 = func_0014FBE0(w->mdl.p, 1);
            m0 = func_0014FBE0(w->mdl.p, 0);
            vu0ApplyMatrix(&t1, m1, (void *)0x70000030);
            vu0DivVector(&t1, &t1, t1.w);
            vu0ApplyMatrix(&t0, m0, (void *)0x70000030);
            vu0DivVector(&t0, &t0, t0.w);
            len = vu0Distance(&t0, &t1);
            if (w->trail) {
                func_0016DB50(r, len);
                func_0016DBC0(r->f68, m1, b);
            }
            for (i = 0; i < 2; i++) {
                r = w->r58[i];
                m1 = func_0014FBE0(w->mdl.p, i + 2);
                m0 = func_0014FBE0(w->mdl.p, i + 1);
                vu0ApplyMatrix(&t1, m1, (void *)0x70000030);
                vu0DivVector(&t1, &t1, t1.w);
                vu0ApplyMatrix(&t0, m0, (void *)0x70000030);
                vu0DivVector(&t0, &t0, t0.w);
                len = vu0Distance(&t0, &t1);
                if (w->trail) {
                    func_0016DB50(r, len);
                    func_0016DBC0(r->f68, m1, b);
                }
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            r = w->r50[i];
            if (r != NULL && upd && upd2) {
                func_0016C250(r, w->m, w->f68, w->f6C, 0.0f, 1.0f);
                if (w->b5) {
                    WP_KEEP(r);
                }
            }
        }
        if (upd && w->trail) {
            func_0016DBE0(w, w->m, b);
        }
    }
    w->b5 = 0;
}
