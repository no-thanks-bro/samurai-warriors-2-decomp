/* tu_00212E40: written from scratch as a staging file (batch 156), promoted in batch 155 (the two rows joined: 0x212E40-0x2167F0). The file map's row
   0x212E40-0x2166E0 (39 functions) plus the next row tu_002166E0 (0x2166E0-0x2167F0, one
   function: the dispatcher over this file's table D_003693E0); boundary: docs/notes/batch156.md,
   "Unit boundary".

   The stage-object hit tests of a moving point (the hit record T212Hit = types.h SecHit, the
   SecretsScene.c / StgTexture.c tests' record): for every stage object (Obj70, SPR 0x1D0) of the
   cells the test touches (D_005F2C50 lists, SPR 0x709 of them) whose kind matches, test the
   segment h->f0 .. h->f4 against the object's box (SPR 0x1D4, 0x20 bytes each) or against
   each shape box of its record (func_002081F0 entries, func_00210670 boxes each): the slope test
   func_002130D0, the box tests of the micro-routine tables D_00399520 / D_00399540 (scratchpad
   0x710..0x71F as their arguments), and the hit reactions (func_00212E40 / func_00213000 apply a
   hit through func_00250970). SecretsScene.c calls func_002158E0 / func_00215B50;
   func_002166E0 (StgTexture.c) runs entry k of D_003693E0 (func_00215D80 .. func_00216630) on
   every object.

   No data of its own in .rodata / .bss; the .data table D_003693E0 (0x3693E0-0x369400) holds
   only this file's functions (kept extern here). */

#include "common.h"
#include "types.h"          /* Obj70, ObjNode, Chara, QVec, Rec2081F0, D_004E2DC0, D_0039C4F0, func_002081B0 / 81F0 / 82B0, func_00118920 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0GrowBoxXZ, vu0ScaleVector, vu0AddVector, vu0CopyVector */
#include "MotionManager.h"  /* Eff, func_001776A0 */
#include "ObjAction.h"      /* OBJ_SEEN, func_002BB320 */
#include "StgTexture.h"     /* func_001FC9F0 */
#include "tu_0024EDC0.h"    /* func_00250970 */

/* ---- types ---- */

/* a box: min a, max b (0x20; the object boxes at SPR 0x1D4, the record's shape boxes) */
typedef struct {
    QVec a;             /* 0x00 min */
    QVec b;             /* 0x10 max */
} T212Box;

/* the hit record (types.h SecHit, 0x30) as this unit reads it */
typedef struct {
    QVec *f0;           /* 0x00 segment start */
    QVec *f4;           /* 0x04 segment end */
    Chara *f8;          /* 0x08 */
    f32 fC;             /* 0x0C radius */
    f32 f10;            /* 0x10 height */
    f32 f14;            /* 0x14 */
    union {
        u32 w;
        u8 b;
    } f18;              /* 0x18 flags (0x10 hit, 0x100 on top, 0x200 reacted, 0x4000, 0x8000) */
    f32 f1C;            /* 0x1C top height (func_00213790) */
    QVec f20;           /* 0x20 hit point */
} T212Hit;

/* a cell of D_005F2C50 (0x50): bit 7 of f2 = used, f4 its object list */
typedef struct {
    u8 pad0[2];
    u8 f2;              /* 0x02 */
    u8 pad3;
    ObjNode *f4;        /* 0x04 */
    u8 pad8[0x50 - 8];
} T212Cell;

/* an entry of the object record (types.h Rec2081F0 e[], func_002082B0 = next): id first,
   the turn (0..3) of its shape boxes at 8 */
typedef struct {
    u16 id;             /* 0x00 */
    u8 pad2[6];
    u8 f8;              /* 0x08 */
} T212Ent;

/* ---- variables ---- */

extern T212Cell D_005F2C50[];                           /* .bss (tu_00341980, tu_00341D40, tu_002166E0) */
extern int (*const D_00399520[])(T212Hit *h);           /* .rodata: box tests (tu_0033F1B0's row) */
extern int (*const D_00399540[])(T212Hit *h);           /* .rodata: four more */
extern void (*D_003693E0[])(T212Hit *h, u32 n);         /* .data: this file's object tests */
extern u8 D_004CA8CC[];                                 /* (sc_ctrl.c, tu_00197AB0.c) */

/* ---- functions of other units ---- */

u32 func_00210670(int id);                              /* tu_00210220 (asm): number of shape boxes */
u8 *func_00210690(int id);                              /* tu_00210220 (asm): their kinds */
u8 func_002082E0(T212Ent *e, u8 v);                     /* tu_002081B0 (asm); StgTexture.c: u16 *e */
int func_00208310(T212Ent *e, u8 v);                    /* tu_002081B0 (asm); StgTexture.c: u8, u16 *e - */
int func_00208340(T212Ent *e, u8 v);                    /*   0x215780 / 0x214840 compare the result unmasked */
void func_0033F050(T212Hit *h, T212Box *b, int k);      /* tu_0033F050 (asm): side test */
void func_0033F1B0(T212Hit *h);                         /* tu_0033F1B0 (asm) */
void func_001B3410(Eff *e, void *a, QVec *b, QVec *c, Chara *o);  /* tu_001B2E80 (asm) (tu_001D5740.c) */
int func_002BA640(int i);                               /* ObjAction.c (u8 there; 0x213EF0 stores it unmasked) */
int func_001C5EE0(u8 k);                                /* tu_001C5DE0 (asm); StateBattle.c has int k */
void func_00204F90(Obj70 *o, f32 f);                    /* tu_00204B00 (asm) (tu_00196E60.c) */

/* this unit */
T212Box *func_00213E20(T212Hit *h, T212Box *b, Obj70 *o, T212Ent *e);  /* (called before its definition) */
void func_002145F0(T212Hit *h, T212Box *b, Obj70 *o);
void func_002146D0(T212Hit *h, T212Box *b, Obj70 *o);
void func_00214840(T212Hit *h, T212Box *b, Obj70 *o);
void func_00214970(T212Hit *h, T212Box *b, Obj70 *o);
void func_00214CA0(T212Hit *h, T212Box *b, Obj70 *o);
void func_00214DC0(T212Hit *h, Obj70 *o);
void func_002150D0(T212Hit *h, T212Box *b, Obj70 *o);
void func_00215310(T212Hit *h, T212Box *b, Obj70 *o);
void func_002156B0(T212Hit *h, T212Box *b, Obj70 *o);
void func_00215780(T212Hit *h, T212Box *b, Obj70 *o);

/* ---- helpers ---- */

#define T212_OBJ(n) (&SPR(Obj70 *, 0x1D0)[n])
#define T212_BOX(o) (&SPR(T212Box *, 0x1D4)[(o)->f56])
#define T212_E0(r) ((T212Ent *)(r)->e)  /* the record's first entry */
#define T212_C(v) (&(v)->x)     /* a vector's coordinates as an array */

/* the entry after e */
static inline T212Ent *t212_next(T212Ent *e) {
    return (T212Ent *)func_002082B0(&e->id);
}

/* the object takes part in this test: kind bit m and not hidden */
static inline int t212_ok(Obj70 *o, int m) {
    return (o->f65 & m) && !(o->f69 & 2);
}

/* not hidden, as a stored flag */
static inline int t212_vis(Obj70 *o) {
    int t = !(o->f69 & 2);
    return t;
}

/* the height a point must reach to stand on b */
static inline f32 t212_top(T212Hit *h, T212Box *b) {
    return b->b.y + h->f10;
}

static inline int t212_below(QVec *p, f32 y) {
    return p->y <= y;
}

/* p strictly inside b */
static inline int t212_in(QVec *p, T212Box *b) {
    return b->b.x > p->x && b->b.y > p->y && b->b.z > p->z && p->x > b->a.x && p->y > b->a.y && p->z > b->a.z;
}

/* p inside g (x / z) with a margin of 0.1 */
static inline int t212_on(QVec *p, T212Box *g) {
    return 0.1f + g->b.x > p->x && 0.1f + g->b.z > p->z && p->x > g->a.x - 0.1f && p->z > g->a.z - 0.1f;
}

/* ---- functions ---- */

//@ func_00212E40 0x212e40
int func_00212E40(Obj70 *o, Chara *c, QVec *v) {
    u16 id;
    u8 k;
    if (!c) {
        return 0;
    }
    if (!(o->f65 & 0x80)) {
        return 0;
    }
    id = o->f54;
    k = func_002081B0(id, 0xC);
    if (k == 1) {
        return 0;
    }
    if ((u8)func_002081B0(id, 0xB) == 2) {
        return 0;
    }
    if (c->f118 == 0x3C) {
        if (k > 1) {
            if (!c->m.fAC) {
                return 0;
            }
            if (c->m.fAC->f14E >= 2) {
                return 0;
            }
            if (!(c->m.f30->f1C & 0x8000000)) {
                return 0;
            }
        }
        func_00250970(o, v, c, 3);
        return 1;
    }
    if (k > 1) {
        if (!(c->m.f30->f1C & 0x8000000)) {
            return 0;
        }
        if (c->f14E >= 2) {
            if ((u8)func_002081B0(o->f54, 0xD) > 1) {
                return 0;
            }
        }
    }
    func_00250970(o, v, c, 4);
    return 1;
}

//@ func_00213000 0x213000
int func_00213000(QVec *v, Obj70 *o) {
    u8 k;
    if (!(o->f65 & 0x80)) {
        return 0;
    }
    k = func_002081B0(o->f54, 0xC);
    if (k == 1) {
        return 0;
    }
    if (k > 1) {
        if ((u8)func_002081B0(o->f54, 0xD) > 1) {
            return 0;
        }
    }
    if ((u8)func_002081B0(o->f54, 0xB) == 2) {
        return 0;
    }
    func_00250970(o, v, NULL, 1);
    return 1;
}

/* the slope (ramp) test of box b on side `side`: 8 = no hit */
//@ func_002130D0 0x2130d0
static int func_002130D0(T212Hit *h, T212Box *b, int side) {
    f32 hy = b->b.y - b->a.y;
    u8 j;
    u8 i;
    int r;
    QVec *q;
    f32 t;
    f32 x;
    f32 d;
    f32 y;
    if (side & 1) {
        j = 2;
        i = 0;
        r = 0;
    } else {
        j = 0;
        r = 2;
        i = 2;
    }
    if (T212_C(h->f0)[i] < T212_C(&b->a)[i]) {
        q = h->f4;
        r += 4;
        t = (T212_C(h->f0)[i] - T212_C(&b->a)[i]) / (T212_C(q)[i] - T212_C(h->f0)[i]);
    } else if (T212_C(h->f0)[i] > T212_C(&b->b)[i]) {
        q = h->f4;
        t = (T212_C(&b->b)[i] - T212_C(h->f0)[i]) / (T212_C(q)[i] - T212_C(h->f0)[i]);
    } else {
        return 8;
    }
    x = T212_C(h->f0)[j] + t * (T212_C(q)[j] - T212_C(h->f0)[j]);
    d = T212_C(&b->a)[j] - T212_C(&b->b)[j];
    if (side == 0) {
        y = b->b.x - x;
    } else if (side == 1) {
        y = b->b.z - x;
    } else if (side == 2) {
        y = x - b->a.x;
    } else {
        y = x - b->a.z;
    }
    y = b->b.y + y * hy / d;
    if (h->f0->y < y && q->y < y) {
        r = 8;
    }
    return r;
}

//@ func_00213260 0x213260
void func_00213260(T212Hit *h, T212Box *b, int side) {
    T212Box g;
    if (0.1f <= h->fC && !(h->f18.w & 0x80FF)) {
        vu0GrowBoxXZ(&g, b, h->fC);
        if (t212_in(h->f4, &g)) {
            if (func_002130D0(h, b, side) != 8) {
                SPR(f32, 0x710) = 0.2f + (b->b.x - b->a.x);
                SPR(f32, 0x714) = 0.2f + (b->b.z - b->a.z);
                SPR(T212Box *, 0x718) = b;
                SPR(T212Box *, 0x71C) = &g;
                func_0033F1B0(h);
            }
        }
    }
}

//@ func_002133F0 0x2133f0
void func_002133F0(T212Hit *h, T212Box *b, int side) {
    T212Box g;
    int k;
    if (D_004E2DC0[0] == 2 && h->f8 && h->f8->f14E < 2) {
        if (t212_in(h->f0, b)) {
            D_004CA8CC[0] = 1;
        }
    }
    k = func_002130D0(h, b, side);
    if (k != 8) {
        vu0GrowBoxXZ(&g, b, h->fC);
        SPR(f32, 0x710) = 0.2f + (b->b.x - b->a.x);
        SPR(f32, 0x714) = 0.2f + (b->b.z - b->a.z);
        SPR(T212Box *, 0x718) = b;
        SPR(T212Box *, 0x71C) = &g;
        D_00399520[k](h);
        if (h->f18.w & 0x4000) {
            vu0GrowBoxXZ(&g, b, 0.1f);
            SPR(T212Box *, 0x718) = &g;
            SPR(T212Box *, 0x71C) = &g;
            D_00399520[k](h);
        }
    }
}

//@ func_00213630 0x213630
void func_00213630(T212Hit *h, T212Box *b) {
    T212Box g;
    f32 r;
    int i;
    if (h->f0->y < b->a.y) {
        if (h->f4->y < b->a.y) {
            return;
        }
    } else if (h->f0->y > b->b.y) {
        if (h->f4->y > b->b.y) {
            return;
        }
    }
    vu0GrowBoxXZ(&g, b, h->fC);
    r = 2.0f * (0.1f + h->fC);
    SPR(f32, 0x710) = r + (b->b.x - b->a.x);
    SPR(f32, 0x714) = r + (b->b.z - b->a.z);
    SPR(T212Box *, 0x718) = &g;
    SPR(T212Box *, 0x71C) = &g;
    for (i = 0; i < 4; i++) {
        if (D_00399520[(u32)(i * 2)](h)) {
            h->f18.w |= 0x10;
            break;
        }
    }
}

/* standing on top of b */
//@ func_00213790 0x213790
static void func_00213790(T212Hit *h, T212Box *b) {
    T212Box g;
    QVec *p;
    f32 y = b->b.y + h->f10;
    if (h->f18.w & 0x8000) {
        p = h->f0;
    } else if (h->f18.w & 0xFF) {
        p = &h->f20;
    } else {
        p = h->f4;
    }
    if (p->y <= y) {
        vu0GrowBoxXZ(&g, b, h->fC - 0.2f);
        if (t212_on(p, &g)) {
            h->f18.w |= 0x100;
            h->f1C = y;
        }
    }
}

//@ func_002138E0 0x2138e0
void func_002138E0(T212Hit *h, T212Box *b) {
    T212Box g;
    f32 r;
    int i;
    if (t212_below(h->f4, t212_top(h, b))) {
        vu0GrowBoxXZ(&g, b, h->fC);
        r = 2.0f * (0.1f + h->fC);
        SPR(f32, 0x710) = r + (b->b.x - b->a.x);
        SPR(f32, 0x714) = r + (b->b.z - b->a.z);
        SPR(T212Box *, 0x718) = &g;
        SPR(T212Box *, 0x71C) = &g;
        for (i = 0; i < 4; i++) {
            if (D_00399520[(u32)(i * 2)](h)) {
                h->f18.w |= 0x10;
                break;
            }
        }
    }
}

//@ func_00213A00 0x213a00
void func_00213A00(T212Hit *h, T212Box *b) {
    T212Box g;
    if (h->f0->y < b->a.y && h->f4->y < b->a.y) {
        return;
    }
    if (0.1f <= h->fC && !(h->f18.w & 0x80FF)) {
        vu0GrowBoxXZ(&g, b, h->fC);
        if (t212_in(h->f4, &g)) {
            SPR(f32, 0x710) = 0.2f + (b->b.x - b->a.x);
            SPR(f32, 0x714) = 0.2f + (b->b.z - b->a.z);
            SPR(T212Box *, 0x718) = b;
            SPR(T212Box *, 0x71C) = &g;
            func_0033F1B0(h);
        }
    }
}

//@ func_00213BA0 0x213ba0
void func_00213BA0(T212Hit *h, T212Box *b) {
    T212Box g;
    int i;
    if (h->f0->y < b->a.y && h->f4->y < b->a.y) {
        return;
    }
    vu0GrowBoxXZ(&g, b, h->fC);
    SPR(f32, 0x710) = 0.2f + (b->b.x - b->a.x);
    SPR(f32, 0x714) = 0.2f + (b->b.z - b->a.z);
    SPR(T212Box *, 0x718) = b;
    SPR(T212Box *, 0x71C) = &g;
    for (i = 0; i < 4; i++) {
        if (D_00399520[(u32)(i * 2)](h)) {
            h->f18.w |= 0x10;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_00399540[i](h)) {
            h->f18.w |= 0x10;
            return;
        }
    }
}

//@ func_00213D00 0x213d00
void func_00213D00(T212Hit *h, T212Box *b) {
    T212Box g;
    int i;
    vu0GrowBoxXZ(&g, b, h->fC);
    SPR(f32, 0x710) = 0.2f + (b->b.x - b->a.x);
    SPR(f32, 0x714) = 0.2f + (b->b.z - b->a.z);
    SPR(T212Box *, 0x718) = b;
    SPR(T212Box *, 0x71C) = &g;
    for (i = 0; i < 4; i++) {
        if (D_00399520[(u32)(i * 2)](h)) {
            h->f18.w |= 0x10;
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_00399540[i](h)) {
            h->f18.w |= 0x10;
        }
    }
}

/* the side test on every shape box of e, turned by (kind + o->f5B + e->f8) % 4. The turn sum
   matched in batch 155 (92.2% in batch 156): two int locals with two definitions each, k and
   e->f8 loaded into them first, then s += f5B, m += s - the colour rule of guide §6. */
//@ func_00213E20 0x213e20
T212Box *func_00213E20(T212Hit *h, T212Box *b, Obj70 *o, T212Ent *e) {
    u32 n = func_00210670(e->id);
    u8 *q = func_00210690(e->id);
    u32 i;
    int s;
    int m;
    for (i = 0; i < n; i++, b++) {
        s = q[i];
        m = e->f8;
        s = s + o->f5B;
        m = m + s;
        func_0033F050(h, b, m % 4);
    }
    return b;
}

//@ func_00213EF0 0x213ef0
T212Box *func_00213EF0(T212Hit *h, T212Box *b, T212Ent *e) {
    QVec v;
    u32 n = func_00210670(e->id);
    u32 i;
    Eff *f;
    void *a;
    if (h->f18.w & 0x80FF) {
        return b + n;
    }
    if (!h->f8) {
        return b + n;
    }
    for (i = 0; i < n; i++, b++) {
        if (h->f8->f118 == 0x3C) {
            func_00213D00(h, b);
        } else {
            func_00213630(h, b);
        }
        if (h->f18.b) {
            vu0ScaleVector(&v, (void *)0x700006F0, 30.0f);
            vu0AddVector(&v, &v, &h->f20);
            v.y = 30.0f + b->b.y;
            a = (u8 *)D_0039C4F0 + 0x1F48;
            f = func_001776A0();
            if (f) {
                func_001B3410(f, a, &v, (QVec *)0x70000130, NULL);
                f->f96 = func_002BA640(0);
                h->f18.w = 0;
                h->f14 = 1.0f;
            }
        }
    }
    return b;
}

//@ func_00214090 0x214090
T212Box *func_00214090(T212Hit *h, T212Box *b, Obj70 *o, T212Ent *e) {
    u32 n = func_00210670(e->id);
    u8 *q = func_00210690(e->id);
    u8 k;
    u32 i;
    for (i = 0; i < n; i++, b++) {
        k = q[i];
        if (k < 4) {
            func_00213260(h, b, (k + o->f5B + e->f8) % 4);
        } else {
            func_00213A00(h, b);
        }
    }
    return b;
}

//@ func_00214180 0x214180
T212Box *func_00214180(T212Hit *h, T212Box *b, T212Ent *e) {
    u32 n = func_00210670(e->id);
    u32 i;
    for (i = 0; i < n; i++, b++) {
        func_00213790(h, b);
    }
    return b;
}

//@ func_002141E0 0x2141e0
T212Box *func_002141E0(T212Hit *h, T212Box *b, T212Ent *e) {
    u32 n = func_00210670(e->id);
    u32 i;
    for (i = 0; i < n; i++, b++) {
        func_002138E0(h, b);
    }
    return b;
}

//@ func_00214250 0x214250
T212Box *func_00214250(T212Hit *h, T212Box *b, Obj70 *o, T212Ent *e) {
    u32 n = func_00210670(e->id);
    u8 *q = func_00210690(e->id);
    u8 k;
    u32 i;
    for (i = 0; i < n; i++, b++) {
        k = q[i];
        if (k < 4) {
            func_002133F0(h, b, (k + o->f5B + e->f8) % 4);
        } else {
            func_00213BA0(h, b);
        }
    }
    return b;
}

//@ func_00214340 0x214340
T212Box *func_00214340(T212Hit *h, T212Box *b, T212Ent *e) {
    u32 n = func_00210670(e->id);
    u32 i;
    for (i = 0; i < n; i++, b++) {
        func_00213D00(h, b);
    }
    return b;
}

//@ func_002143B0 0x2143b0
T212Box *func_002143B0(T212Hit *h, T212Box *b, Obj70 *o, T212Ent *e) {
    u16 id = o->f54;
    u8 k = func_002082E0(e, func_002081B0(id, 1));
    u8 k2;
    Chara *c;
    if (k == 1) {
        k2 = func_00208310(e, func_002081B0(id, 0));
        if (k2 == 0) {
            b = func_00214340(h, b, e);
        } else if (k2 == 2) {
            b = func_002141E0(h, b, e);
        } else {
            b = func_00214250(h, b, o, e);
        }
    } else if (k == 2) {
        k2 = func_00208310(e, func_002081B0(id, 0));
        if (k2 == 2) {
            b = func_002141E0(h, b, e);
        } else {
            b = func_00214250(h, b, o, e);
        }
    } else if (k == 4) {
        b = func_00213E20(h, b, o, e);
    } else if (k == 5) {
        b = func_00213EF0(h, b, e);
    } else if (k == 6) {
        c = h->f8;
        if (!c || c->f14E >= 2 || !func_001C5EE0(c->f110 ? ((u8 *)c->f110)[0x1C] : 0x3E)) {
            b = func_00213E20(h, b, o, e);
        } else {
            b += func_00210670(e->id);
        }
    } else {
        b += func_00210670(e->id);
    }
    return b;
}

//@ func_002145F0 0x2145f0
void func_002145F0(T212Hit *h, T212Box *b, Obj70 *o) {
    int id = o->f54;
    Rec2081F0 *r = func_002081F0(id);
    u32 m = o->f5C;
    T212Ent *p;
    u32 i;
    if (func_002081B0(id, 1) & 0xFF) {
        p = T212_E0(r);
        for (i = 0; i < r->f4; i++, p = t212_next(p)) {
            if (m & (1 << i)) {
                b = func_002143B0(h, b, o, p);
            }
        }
    }
}

//@ func_002146D0 0x2146d0
void func_002146D0(T212Hit *h, T212Box *b, Obj70 *o) {
    int id = o->f54;
    Rec2081F0 *r = func_002081F0(id);
    u32 m = o->f5C;
    T212Ent *p;
    u32 i;
    u32 n;
    u8 *q;
    u8 k;
    u32 j;
    if (func_002081B0(id, 5) & 0xFF) {
        p = T212_E0(r);
        for (i = 0; i < r->f4; i++, p = t212_next(p)) {
            if (m & (1 << i)) {
                n = func_00210670(p->id);
                q = func_00210690(p->id);
                for (j = 0; j < n; j++, b++) {
                    k = q[j];
                    if (k < 4) {
                        func_002133F0(h, b, (k + o->f5B + p->f8) % 4);
                    } else {
                        func_00213630(h, b);
                    }
                }
            }
        }
    }
}

//@ func_00214840 0x214840
void func_00214840(T212Hit *h, T212Box *b, Obj70 *o) {
    int id = o->f54;
    Rec2081F0 *r = func_002081F0(id);
    u32 m = o->f5C;
    u8 k2 = func_002081B0(id, 2);
    T212Ent *p;
    u32 i;
    if (func_002081B0(id, 1) & 0xFF) {
        p = T212_E0(r);
        for (i = 0; i < r->f4; i++, p = t212_next(p)) {
            if (m & (1 << i)) {
                if (func_00208340(p, k2) != 1) {
                    b += func_00210670(p->id);
                } else {
                    b = func_002143B0(h, b, o, p);
                }
            }
        }
    }
}

//@ func_00214970 0x214970
void func_00214970(T212Hit *h, T212Box *b, Obj70 *o) {
    T212Box g;
    int id = o->f54;
    Rec2081F0 *r = func_002081F0(id);
    u32 m = o->f5C;
    u8 k2 = func_002081B0(id, 2);
    T212Ent *p;
    u32 i;
    u32 n;
    u32 j;
    QVec *v;
    if (func_002081B0(id, 1) & 0xFF) {
        p = T212_E0(r);
        for (i = 0; i < r->f4; i++, p = t212_next(p)) {
            if (m & (1 << i)) {
                n = func_00210670(p->id);
                if (func_00208340(p, k2) != 2) {
                    b += n;
                } else {
                    for (j = 0; j < n; j++, b++) {
                        func_00213D00(h, b);
                        vu0GrowBoxXZ(&g, b, h->fC);
                        v = h->f0;
                        if (t212_in(v, b)) {
                            h->f18.w |= 0x10;
                            vu0CopyVector(&h->f20, v);
                        }
                        v = h->f4;
                        if (t212_in(v, b)) {
                            h->f18.w |= 0x10;
                            vu0CopyVector(&h->f20, v);
                        }
                    }
                }
            }
        }
    }
}

//@ func_00214CA0 0x214ca0
void func_00214CA0(T212Hit *h, T212Box *b, Obj70 *o) {
    Rec2081F0 *r = func_002081F0(o->f54);
    u32 m = o->f5C;
    T212Ent *p;
    u32 i;
    u32 n;
    u32 j;
    p = T212_E0(r);
    for (i = 0; i < r->f4; i++, p = t212_next(p)) {
        if (m & (1 << i)) {
            n = func_00210670(p->id);
            if (o->f5B == 4 || p->f8 == 4) {
                b += n;
            } else {
                for (j = 0; j < n; j++, b++) {
                    func_00213630(h, b);
                }
            }
        }
    }
}

//@ func_00214DC0 0x214dc0
void func_00214DC0(T212Hit *h, Obj70 *o) {
    T212Box g;
    Rec2081F0 *r = func_002081F0(o->f54);
    T212Box *b = T212_BOX(o);
    u32 m = o->f5C;
    T212Ent *p;
    u32 i;
    u32 n;
    u32 j;
    int f;
    QVec *v;
    p = T212_E0(r);
    for (i = 0; i < r->f4; i++, p = t212_next(p)) {
        if (m & (1 << i)) {
            n = func_00210670(p->id);
            if (o->f5B == 4 || p->f8 == 4) {
                b += n;
            } else {
                for (j = 0; j < n; j++, b++) {
                    f = SPR(u8, 0x708) & 1;
                    vu0GrowBoxXZ(&g, b, h->fC);
                    v = h->f0;
                    if (t212_in(v, b)) {
                        h->f18.w |= 0x10;
                        vu0CopyVector(&h->f20, v);
                    }
                    if (!f) {
                        v = h->f4;
                        if (t212_in(v, b)) {
                            h->f18.w |= 0x10;
                            vu0CopyVector(&h->f20, v);
                        }
                    }
                }
            }
        }
    }
}

//@ func_002150D0 0x2150d0
void func_002150D0(T212Hit *h, T212Box *b, Obj70 *o) {
    int id = o->f54;
    Rec2081F0 *r = func_002081F0(id);
    u32 m = o->f5C;
    u8 k1;
    u8 k0;
    T212Ent *p;
    u32 i;
    u8 a;
    u32 n;
    u8 *q;
    u8 k;
    u32 j;
    u32 d;
    k1 = func_002081B0(id, 1);
    if (k1) {
        k0 = func_002081B0(id, 0);
        p = T212_E0(r);
        for (i = 0; i < r->f4; i++, p = t212_next(p)) {
            if (m & (1 << i)) {
                a = func_002082E0(p, k1);
                n = func_00210670(p->id);
                if (a == 1 || a == 2) {
                    if ((u8)func_00208310(p, k0) == 2) {
                        b += n;
                    } else {
                        q = func_00210690(p->id);
                        for (j = 0; j < n; j++, b++) {
                            k = q[j];
                            if (k < 4) {
                                d = (k + o->f5B + p->f8 + 1) % 4;
                                func_0033F050(h, b, d);
                                func_0033F050(h, b, (d + 2) % 4);
                            } else {
                                func_00213D00(h, b);
                            }
                        }
                    }
                } else if (a == 4 || a == 6) {
                    b = func_00213E20(h, b, o, p);
                } else {
                    b += n;
                }
            }
        }
    }
}

//@ func_00215310 0x215310
void func_00215310(T212Hit *h, T212Box *b, Obj70 *o) {
    int id = o->f54;
    Rec2081F0 *r = func_002081F0(id);
    u32 m = o->f5C;
    u8 k0;
    u8 k1;
    T212Ent *p;
    u32 i;
    u8 a;
    u32 n;
    u8 *q;
    u8 k;
    u32 j;
    u32 d;
    k1 = func_002081B0(id, 1);
    if (k1) {
        k0 = func_002081B0(id, 0);
        p = T212_E0(r);
        for (i = 0; i < r->f4; i++, p = t212_next(p)) {
            if (m & (1 << i)) {
                a = func_002082E0(p, k1);
                n = func_00210670(p->id);
                if (a == 2 || (a == 1 && !func_00208310(p, k0))) {
                    q = func_00210690(p->id);
                    for (j = 0; j < n; j++, b++) {
                        k = q[j];
                        if (k < 4) {
                            d = (k + o->f5B + p->f8 + 1) % 4;
                            func_0033F050(h, b, d);
                            func_0033F050(h, b, (d + 2) % 4);
                        } else {
                            func_00213D00(h, b);
                        }
                    }
                } else if (a == 4 || a == 6) {
                    b = func_00213E20(h, b, o, p);
                } else {
                    b += n;
                }
            }
        }
    }
}

//@ func_00215550 0x215550
T212Box *func_00215550(T212Hit *h, T212Box *b, Obj70 *o, T212Ent *e) {
    int id = o->f54;
    u32 n = func_00210670(e->id);
    u8 k = func_00208310(e, func_002081B0(id, 0));
    int g;
    if (k == 2) {
        b = func_00214180(h, b, e);
    } else if (k == 1) {
        b = func_00214090(h, b, o, e);
    } else if (func_002082E0(e, func_002081B0(id, 1)) == 2) {
        b = func_00214090(h, b, o, e);
    } else if ((g = func_002081B0(id, 10)) && (u32)func_002BB320(g) < 2) {
        return func_00214090(h, b, o, e);
    } else {
        b += n;
    }
    return b;
}

//@ func_002156B0 0x2156b0
void func_002156B0(T212Hit *h, T212Box *b, Obj70 *o) {
    Rec2081F0 *r = func_002081F0(o->f54);
    u32 m = o->f5C;
    T212Ent *p;
    u32 i;
    p = T212_E0(r);
    for (i = 0; i < r->f4; i++, p = t212_next(p)) {
        if (m & (1 << i)) {
            b = func_00215550(h, b, o, p);
        }
    }
}

//@ func_00215780 0x215780
void func_00215780(T212Hit *h, T212Box *b, Obj70 *o) {
    int id = o->f54;
    Rec2081F0 *r = func_002081F0(id);
    u32 m = o->f5C;
    u8 k0 = func_002081B0(id, 0);
    u8 k2 = func_002081B0(id, 2);
    T212Ent *p;
    u32 i;
    u32 n;
    u32 j;
    p = T212_E0(r);
    for (i = 0; i < r->f4; i++, p = t212_next(p)) {
        if (m & (1 << i)) {
            n = func_00210670(p->id);
            if (func_00208340(p, k2) != 1) {
                b += n;
            } else if (func_00208310(p, k0) != 2) {
                b += n;
            } else {
                for (j = 0; j < n; j++, b++) {
                    func_00213790(h, b);
                }
            }
        }
    }
}

//@ func_002158E0 0x2158e0
void func_002158E0(T212Hit *h) {
    T212Cell *c;
    ObjNode *n;
    u8 i;
    Obj70 *o;
    func_00118920(OBJ_SEEN, 0x50);
    c = D_005F2C50;
    for (i = 0; i < SPR(u8, 0x709); i++, c++) {
        if (c->f2 & 0x80) {
            for (n = c->f4; n; n = n->next) {
                u32 id = n->id;
                u8 *bp = OBJ_SEEN + (id >> 3);
                u8 m = 1 << (id & 7);
                if (!(m & *bp)) {
                    *bp |= m;
                    o = T212_OBJ(id);
                    if (t212_ok(o, 1)) {
                        if (o->f66 == 1) {
                            func_00213D00(h, T212_BOX(o));
                        } else if (o->f66 == 2) {
                            func_00213BA0(h, T212_BOX(o));
                        } else if (o->f66 == 3) {
                            func_002138E0(h, T212_BOX(o));
                        } else if (o->f66 == 5) {
                            func_002145F0(h, T212_BOX(o), o);
                        } else {
                            continue;
                        }
                        if (h->f18.w & 0xF0) {
                            if (!(h->f18.w & 0x200) && (SPR(u8, 0x708) & 2)) {
                                if (func_00212E40(o, h->f8, &h->f20)) {
                                    h->f18.w |= 0x200;
                                }
                            }
                            SPR(u8, 0x708) &= ~2;
                        }
                    }
                }
            }
        }
    }
}

//@ func_00215B50 0x215b50
void func_00215B50(T212Hit *h) {
    T212Cell *c;
    ObjNode *n;
    u8 i;
    Obj70 *o;
    func_00118920(OBJ_SEEN, 0x50);
    c = D_005F2C50;
    for (i = 0; i < SPR(u8, 0x709); i++, c++) {
        if (c->f2 & 0x80) {
            for (n = c->f4; n; n = n->next) {
                u32 id = n->id;
                u8 *bp = OBJ_SEEN + (id >> 3);
                u8 m = 1 << (id & 7);
                if (!(m & *bp)) {
                    *bp |= m;
                    o = T212_OBJ(id);
                    if (t212_ok(o, 5)) {
                        if (o->f66 == 2) {
                            func_00213A00(h, T212_BOX(o));
                        } else if (o->f66 == 3 || o->f66 == 4) {
                            func_00213790(h, T212_BOX(o));
                        } else if (o->f66 == 5) {
                            func_002156B0(h, T212_BOX(o), o);
                        } else {
                            continue;
                        }
                        if ((h->f18.w & 0x120) && !(h->f18.w & 0x200) && (SPR(u8, 0x708) & 2)) {
                            if (func_00212E40(o, h->f8, h->f4)) {
                                h->f18.w |= 0x200;
                            }
                        }
                    }
                }
            }
        }
    }
}

/* ---- the object tests of D_003693E0 (func_002166E0) ---- */

//@ func_00215D80 0x215d80
void func_00215D80(T212Hit *h, u32 n) {
    Obj70 *o = T212_OBJ(n);
    if (t212_ok(o, 0x20)) {
        if (o->f66 == 5) {
            func_002146D0(h, T212_BOX(o), o);
        } else if (o->f66 == 0) {
            return;
        } else {
            func_00213630(h, T212_BOX(o));
        }
        if (h->f18.w & 0xF0) {
            if (!(h->f18.w & 0x200) && (SPR(u8, 0x708) & 2)) {
                if (func_00213000(&h->f20, o)) {
                    h->f18.w |= 0x200;
                }
            }
            SPR(u8, 0x708) &= ~2;
        }
    }
}

//@ func_00215EB0 0x215eb0
void func_00215EB0(T212Hit *h, u32 n) {
    Obj70 *o = T212_OBJ(n);
    if (t212_ok(o, 8)) {
        if (o->f66 == 1) {
            func_00213D00(h, T212_BOX(o));
        } else if (o->f66 == 2) {
            func_00213BA0(h, T212_BOX(o));
        } else if (o->f66 == 3) {
            func_002138E0(h, T212_BOX(o));
        } else if (o->f66 == 5) {
            func_00214840(h, T212_BOX(o), o);
        }
    }
}

//@ func_00215FC0 0x215fc0
void func_00215FC0(T212Hit *h, u32 n) {
    T212Box g;
    Obj70 *o = T212_OBJ(n);
    T212Box *b;
    QVec *v;
    f32 s;
    int k;
    int ok;
    ok = 0;
    if ((o->f65 & 0x10) && t212_vis(o)) {
        ok = 1;
    }
    if (!ok || (o->f69 & 1) || o->f66 == 4 || o->f66 == 0) {
        return;
    }
    if (o->f66 == 5) {
        func_00214970(h, T212_BOX(o), o);
    } else {
        func_00213D00(h, T212_BOX(o));
        if (~h->f18.w & 0xF0) {
            b = T212_BOX(o);
            vu0GrowBoxXZ(&g, b, h->fC);
            v = h->f0;
            if (t212_in(v, b)) {
                h->f18.w |= 0x10;
                vu0CopyVector(&h->f20, v);
            }
            v = h->f4;
            if (t212_in(v, b)) {
                h->f18.w |= 0x10;
                vu0CopyVector(&h->f20, v);
            }
        }
    }
    if (h->f18.w & 0xF0) {
        s = 0.3f;
        if ((o->f69 & 8) && (k = func_002081B0(o->f54, 10)) && !func_002BB320(k)) {
            s = 0.15f;
        }
        func_001FC9F0(n, SPR(u32, 0x88C));
        func_00204F90(o, s);
    }
    h->f18.w = 0;
    h->f14 = 1.0f;
}

//@ func_00216360 0x216360
void func_00216360(T212Hit *h, u32 n) {
    Obj70 *o = T212_OBJ(n);
    T212Box *b;
    u32 f;
    if (t212_ok(o, 0x80)) {
        b = T212_BOX(o);
        if (SPR(u8, 0x708) & 1) {
            func_00214DC0(h, o);
        } else {
            if (o->f66 == 0) {
                return;
            } else if (o->f66 == 5) {
                func_00214CA0(h, b, o);
            } else {
                func_00213630(h, b);
            }
            if (!(h->f18.w & 0xF0)) {
                func_00214DC0(h, o);
            }
        }
        f = h->f18.w;
        if ((f & 0xF0) && h->f8 && !(f & 0x200)) {
            h->f18.w = f | 0x200;
            if (h->f8->m.fA8) {
                func_00250970(o, &h->f20, h->f8, 2);
            } else {
                func_00250970(o, &h->f20, h->f8, 0);
            }
        }
    }
}

//@ func_002164C0 0x2164c0
void func_002164C0(T212Hit *h, u32 n) {
    Obj70 *o = T212_OBJ(n);
    if (t212_ok(o, 1)) {
        if (o->f66 == 1 || o->f66 == 2) {
            func_00213D00(h, T212_BOX(o));
        } else if (o->f66 == 5) {
            func_002150D0(h, T212_BOX(o), o);
        }
    }
}

//@ func_00216570 0x216570
void func_00216570(T212Hit *h, u32 n) {
    Obj70 *o = T212_OBJ(n);
    if (t212_ok(o, 1)) {
        if (o->f66 == 1) {
            func_00213D00(h, T212_BOX(o));
        } else if (o->f66 == 2 || o->f66 == 5) {
            func_00215310(h, T212_BOX(o), o);
        }
    }
}

//@ func_00216630 0x216630
void func_00216630(T212Hit *h, u32 n) {
    Obj70 *o = T212_OBJ(n);
    if (t212_ok(o, 8)) {
        if (o->f66 == 5) {
            func_00215780(h, T212_BOX(o), o);
        } else if (o->f66 == 3 || o->f66 == 4) {
            func_00213790(h, T212_BOX(o));
        }
    }
}

/* the file map's row tu_002166E0: run test k of D_003693E0 on every object of the cells */
//@ func_002166E0 0x2166e0
void func_002166E0(T212Hit *h, int k) {
    T212Cell *c;
    ObjNode *n;
    u8 i;
    func_00118920(OBJ_SEEN, 0x50);
    c = D_005F2C50;
    for (i = 0; i < SPR(u8, 0x709); i++, c++) {
        if (c->f2 & 0x80) {
            for (n = c->f4; n; n = n->next) {
                u32 id = n->id;
                u8 *bp = OBJ_SEEN + (id >> 3);
                u8 m = 1 << (id & 7);
                if (!(m & *bp)) {
                    *bp |= m;
                    D_003693E0[k](h, id);
                }
            }
        }
    }
}
