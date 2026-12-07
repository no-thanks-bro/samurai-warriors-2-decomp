/* tu_00305AE0 -- 0x305AE0-0x3077F0 (17 functions). Staging file (batch 106).
   Stage-object action type 15 of ObjAction.c's type table D_0038DDC0 (row 0x38E090: f00
   func_00306150, f08 func_00306270, f0C func_00306280, f10 0xD, f14 func_003022A0, f18
   func_003074B0, f1C func_00307650): an object of kind 0x8F is thrown out of one of the stage's
   areas (D_005EBD30, 0x60-byte rows of the stage table), flies under func_003013E0's physics
   (func_003069D0, the callback func_00305AE0 steers it along the stage's path D_005EBEB0) and
   breaks into its parts when it leaves the area or hits a player (func_00306D20 /
   func_00306F50 / func_00307250). Four work records D_005E8BB0 (T305Work, 0xC60; free list
   D_0039C7B4); the slots waiting for their spawn are the list D_0039C7AC (length D_0039C7B0).

   Unit boundary (docs/notes/batch106.md "Unit boundary"): this unit is part of tu_00302200's
   source file (which starts at or before 0x300360). func_003065E0 keeps t1 across its calls of
   func_00306540 (-> func_00302500) and func_00300360, func_00305AE0 keeps a1 / a2 / a3 / f2 /
   f12 across func_00300360: MWCC does that only for STATIC callees defined earlier in the same
   file. For the harness this file carries static C copies of func_00300360 (tu_00300360, asm
   there) and func_00302500 (src/tu_00302200.c, global there) above their callers; global
   copies do not keep the registers. The promotion drops them. */

#include "common.h"
#include "types.h"          /* Obj70, Chara D_00484350, Rec240 D_004C4130, GameState, QVec */
#include "vu0.h"
#include "macros.h"         /* SPR */
#include "MotionManager.h"  /* Eff, func_001776A0 */
#include "SecretsScene.h"   /* func_001FA700 */

/* ---- types ---- */

/* from src/tu_00302200.c (func_00304AB0's loop counter and camera flag view) */
typedef enum { T304_0 } T304Idx;
typedef struct { u8 pad[0x230]; s8 b0 : 1; s8 rest : 7; u8 pad2[0xF]; } T304Cam;

/* from src/tu_00302200.c: ObjAction.c's running action slot (0x0C bytes, D_005C4820[50]) */
typedef struct {
    Obj70 *obj;         /* 0x00 */
    f32 f4;             /* 0x04 timer */
    u8 f8;              /* 0x08 action type, 0x1E = free */
    u8 f9;              /* 0x09 state 0..3 */
    u8 fA;              /* 0x0A work record (T305Work) index */
    u8 fB;              /* 0x0B */
} ActSlot;

/* from src/tu_00302200.c: func_002081F0's record (types.h Rec2081F0 with the word at 0x2) */
typedef struct {
    u16 f0;
    u16 f2;             /* 0x2 */
    u16 f4;             /* 0x4 number of entries */
    u8 pad6[0x30 - 6];
    u16 e[1];           /* 0x30 first entry */
} T302Hdr;

/* from src/tu_00302200.c: an effect parameter record (0x48) at D_0039C4F0 + 0x10 */
typedef struct { u8 pad[0x39]; u8 f39; u8 pad3A[0xE]; } T302Fx;

/* the object's size box in its func_002081F0 record (ObjAction.c's OaRec a / b) */
typedef struct { QVec a; QVec b; } T305Box;
typedef struct { u8 pad[0x10]; T305Box box; } T305ORec;

/* an entry of the func_002081F0 record (a part of the object) */
typedef struct {
    u16 id;             /* 0x00 */
    u8 pad02[2];
    f32 f4;             /* 0x04 angle of the part's start matrix */
    u8 pad08[8];
    QVec f10;           /* 0x10 the part's offset */
} T305Ent;

/* a row of the stage table of action type 15 (0x60): kind 0 = an area (D_005EBD30[4], count
   D_0039C7B8), else the stage's path (D_005EBEB0) */
typedef struct {
    u16 stage;          /* 0x00 */
    u16 kind;           /* 0x02 0 */
    f32 w;              /* 0x04 chance weight (func_003062F0) */
    f32 size;           /* 0x08 the smallest object size it takes */
    u16 snd;            /* 0x0C sound (+ 0x700) */
    u16 fx;             /* 0x0E effect record (D_0039C4F0 + 0x10) */
    f32 x, z;           /* 0x10 spawn point */
    f32 y0, y1;         /* 0x18 random height range */
    QVec v;             /* 0x20 start velocity */
    f32 x0, z0, x1, z1; /* 0x30 the area's box */
    QVec f40;           /* 0x40 (func_003069D0's T305Phys.f118) */
    f32 t0, t1;         /* 0x50 random wait range */
    f32 a0, a1;         /* 0x58 random start time range */
} T305Area;

typedef struct { f32 x, z; } T305XZ;

typedef struct {
    u16 stage;          /* 0x00 */
    u16 kind;           /* 0x02 != 0 */
    u8 pad04[8];
    u32 n;              /* 0x0C number of points */
    T305XZ pt[10];      /* 0x10 */
} T305Path;

/* a node of the spawn list D_0039C7AC (in the work record) */
typedef struct T305Node {
    struct T305Node *next;  /* 0x0 */
    ActSlot *s;             /* 0x4 */
} T305Node;

/* a part of the broken object (0x60) */
typedef struct {
    QVec m[4];          /* 0x00 matrix */
    QVec v;             /* 0x40 velocity */
    QVec spin;          /* 0x50 */
} T305Part;

/* a work record (D_005E8BB0[4], 0xC60) */
typedef struct T305Work {
    struct T305Work *next;  /* 0x00 free list D_0039C7B4 */
    u8 st;                  /* 0x04 0 idle, 1 flying, 2 left its area, 3 broken */
    u8 area;                /* 0x05 D_005EBD30 index */
    u8 pad06[2];
    Eff *e;                 /* 0x08 the flying object's effect */
    f32 t;                  /* 0x0C wait before the next spawn */
    T305Node node;          /* 0x10 */
    int h;                  /* 0x18 sound handle, 0x107 = none */
    u8 pad1C[4];
    QVec pos;               /* 0x20 (pos, rot: func_00301A30's PQ301) */
    QVec rot;               /* 0x30 */
    QVec v;                 /* 0x40 velocity */
    QVec spin;              /* 0x50 */
    T305Part part[32];      /* 0x60 */
} T305Work; /* 0xC60 */

/* MotionManager.h's Eff with the words this unit sets (Bullet.c's f78 / f80) */
typedef struct {
    u8 pad00[0x20];
    QVec f20;           /* 0x20 */
    u8 pad30[0x48];
    f32 f78;            /* 0x78 radius */
    u8 pad7C[4];
    f32 f80;            /* 0x80 size */
    int f84;            /* 0x84 */
    u8 pad88[4];
    s8 b8C_0 : 1;       /* 0x8C */
    s8 b8C_1 : 1;
    s8 b8C_2 : 1;       /* busy */
    s8 b8C_3 : 1;
    u8 pad8D[0x33];
} T305Eff; /* 0xC0 */

/* the physics object of func_003013E0 / func_00301530 / func_00301510 (tu_00300B80's Obj301:
   f114 / f118); func_00305AE0 is entry 3 of its callback table */
typedef struct {
    u8 pad000[0x110];
    QVec *pos;          /* 0x110 the work record's pos (velocity at pos[2]) */
    T305Box *box;       /* 0x114 */
    QVec *f118;         /* 0x118 */
    void **fn;          /* 0x11C D_003981A0 */
    f32 f120;           /* 0x120 */
    int f124;           /* 0x124 */
    int f128;           /* 0x128 */
    int f12C;           /* 0x12C */
} T305Phys; /* 0x130 */

/* ItemModel.c's ImGnd: the ground probe of func_001FA780 (SecretsScene.c's HitObj, 0x40) */
typedef struct {
    QVec *pos;          /* 0x00 the point to probe */
    u8 pad04[0xC];
    QVec hit;           /* 0x10 .x = the ground height */
    QVec f20;           /* 0x20 */
    QVec nrm;           /* 0x30 the ground normal */
} T305Gnd; /* 0x40 */

/* Bullet.c's Hit / Seg: the two hit records of a character (Chara + 0x290, 0x70 each) */
typedef struct { QVec f00, f10, f20, f30, f40, f50; } T305Seg;
typedef struct {
    u8 pad00[0x4C];
    s8 b0 : 1;          /* 0x4C */
    s8 b1 : 1;          /* active */
    s8 rest : 6;
    u8 pad4D[3];
    T305Seg *seg;       /* 0x50 */
    u8 pad54[0x1C];
} T305Hit; /* 0x70 */
typedef struct { u8 pad[0x290]; T305Hit hit[2]; u8 pad370[0x630 - 0x370]; } T305Chara;

/* ---- data ---- */

extern T305Work D_005E8BB0[4];      /* .bss */
extern T305Area D_005EBD30[4];      /* .bss */
extern T305Path D_005EBEB0;         /* .bss (D_005EBEBC = .n) */
extern T305Node *D_0039C7AC;        /* .sbss the slots waiting for their spawn */
extern u32 D_0039C7B0;              /* .sbss its length */
extern T305Work *D_0039C7B4;        /* .sbss free work records */
extern u32 D_0039C7B8;              /* .sbss number of areas */
extern int D_0036E760[];            /* .data (tu_0024EDC0, tu_00309960) */
extern void *D_003981A0[];          /* .rodata {func_00301E50, func_00301EA0, func_00301F00,
                                       func_00305AE0} (this unit's row) */

/* ---- functions of other units ---- */

void func_001B3410(Eff *e, void *a, QVec *b, QVec *c, Chara *o);  /* tu_00151020.c (local there) */
void func_001B3A30(Eff *e);                 /* Bullet.c (Bullet *) */
void func_001B4A30(Eff *e);                 /* Bullet.c (Bullet *) */
void func_001B4B40(Eff *e);                 /* Bullet.c (Bullet *) */
int func_001B4BD0(Eff *e, T305Hit *h, QVec *a, QVec *b);   /* Bullet.c (void there, returns v0) */
f32 func_00193780(int i);                   /* Stage.c */
void func_001FA780(T305Gnd *g);             /* SecretsScene.c */
int func_001FCD00(void);                    /* StgTexture.c */
int func_001FCE50(int a);                   /* StgTexture.c (void there; this caller sets a0 = 0) */
void func_002050E0(Obj70 *o, f32 f);
void func_002084D0(Obj70 *o, f32 f);
int func_002081D0(int id);                  /* tu_00332E20.c's declaration */
void func_002065B0(void *o, int id, void *m, f32 t);    /* tu_00332E20.c's declaration */
void func_0024F8B0(u16 id, QVec *pos);
void func_0024F9B0(u16 id, QVec *pos);
void func_002E9E20(int h, f32 a, f32 b, f32 c, f32 d, f32 e);
void func_002E9ED0(int h);
void func_003013E0(T305Phys *c, f32 dt);    /* tu_00300B80 (asm) */
void func_00301510(T305Phys *c, f32 dt);    /* tu_00300B80 (asm) */
int func_00301530(T305Phys *c, QVec *n, f32 dt);   /* tu_00300B80 (asm) */
void func_00301A30(void *pq, void *out);    /* tu_00300B80.c (PQ301 *, Mat *) */
void func_00300B40(void *m, QVec *v, QVec *out);   /* tu_00300360.c (Mat *, Vec *, Vec *) */
void func_00301FC0(void *d, void *m, QVec *axis);  /* tu_00301FC0 (asm) */
/* ObjAction.c */
ActSlot *func_002BA7D0(int i);
void func_002BA7F0(int i);
ActSlot *func_002BA840(Obj70 *o);
ActSlot *func_002BAAA0(int i, int a1);
ActSlot *func_002BAB70(int a0, Obj70 *o, int a2);
f32 func_002BB490(void);

/* this unit, defined further down */
static int func_003069D0(ActSlot *s);
static void func_00306D20(ActSlot *s);
static void func_00306F50(ActSlot *s, QVec *at, QVec *f);

/* ---- helpers ---- */

#define OBJ_POS(o) ((QVec *)((u8 *)(o) + 0x30))
#define SPR_C0 ((QVec *)0x700000C0)

/* EE max.s through one-instruction inline asm (src/tu_00302200.c's t302_max) */
static inline f32 t305_max(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 t305_abs(f32 x)
{
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline u32 t305_rand(void)
{
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* an effect parameter record by index: the index is added after the + 0x10 (tu_00151020.c's fx) */
static inline T302Fx *t305_fx(T302Fx *t, int i)
{
    return &t[i];
}

/* the stage word (src/tu_00302200.c's t302_stage) */
static inline int t305_stage(void)
{
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004DEAB0.f432C[D_004E2FA8[0] % 5];
}

/* ---- copies of functions of the same source file (dropped at the promotion) ---- */

/* copy of tu_00300360's func_00300360 (asm there): random in lo..hi */
static f32 func_00300360(f32 lo, f32 hi)
{
    return lo + (hi - lo) * (f32)t305_rand() / 65535.0f;
}

/* copy of src/tu_00302200.c's func_00302500: is a player inside the x / z box lo..hi */
static int func_00302500(f32 *lo, f32 *hi)
{
    T304Idx i;

    for (i = 0; i < 2; i++) {
        if (((T304Cam *)D_004C4130)[i].b0) {
            if (!(D_00484350[i].f40.x < lo[0]) && !(hi[0] < D_00484350[i].f40.x) &&
                !(D_00484350[i].f40.z < lo[1]) && !(hi[1] < D_00484350[i].f40.z)) {
                break;
            }
        }
    }
    return i != 2;
}

/* ---- functions ---- */

/* entry 3 of the physics callback table D_003981A0: steer the object along the stage's path
   (pushed away from the path's nearest segment within 3000) and turn the normal n into out */
//@ func_00305AE0 0x305AE0
f32 func_00305AE0(T305Phys *o, QVec *n, QVec *out)
{
    T305XZ acc;
    QVec d;
    QVec t;
    QVec a;
    QVec b;
    QVec dir;
    QVec h;
    f32 r;
    f32 m;
    u32 i;

    vu0SubVector(&d, &o->box->b, &o->box->a);
    m = t305_max(t305_max(d.x, d.y), d.z);
    r = 0.5f * m;
    acc.x = 0.0f;
    acc.z = 0.0f;
    if (func_00300360(0.0f, 1.0f) < 0.75f) {
        for (i = 0; i + 1 < D_005EBEB0.n; i++) {
            f32 da, db, dp, dist;
            a.x = D_005EBEB0.pt[i].x;
            a.y = 0.0f;
            a.z = D_005EBEB0.pt[i].z;
            a.w = 1.0f;
            b.x = D_005EBEB0.pt[i + 1].x;
            b.y = 0.0f;
            b.z = D_005EBEB0.pt[i + 1].z;
            b.w = 1.0f;
            vu0SubVector(&dir, &b, &a);
            vu0Normalize(&dir, &dir);
            da = vu0InnerProduct(&a, &dir);
            db = vu0InnerProduct(&b, &dir);
            dp = vu0InnerProduct(o->pos, &dir);
            if (da <= dp && dp <= db) {
                vu0ScaleVector(&h, &dir, dp - da);
                vu0AddVector(&h, &a, &h);
                vu0SubVector(&dir, &h, o->pos);
                dist = vu0DistanceXZ(&dir, SPR_C0);
                vu0Normalize(&dir, &dir);
                if (0.0f < dist && dist < 3000.0f) {
                    acc.x += 0.75f * dir.x;
                    acc.z += 0.75f * dir.z;
                }
            }
        }
    }
    vu0Normalize(out, n);
    out->w = 0.0f;
    if (!(vu0Distance(&o->pos[2], SPR_C0) <= 150.0f)) {
        out->x += acc.x + func_00300360(-0.15f, 0.15f);
        out->z += acc.z + func_00300360(-0.15f, 0.15f);
        out->y += func_00300360(-0.15f, 0.15f);
    }
    vu0ScaleVectorXYZ(out, out, -r);
    vu0AddVector(&t, o->pos, out);
    return vu0InnerProduct(n, &t) - n->w;
}

/* init of the work records (ObjAction.c func_002BB640) */
//@ func_00305F50 0x305F50
void func_00305F50(void)
{
    T305Work *w;
    int i;

    func_00118BC0(D_005E8BB0, sizeof(D_005E8BB0));
    w = D_005E8BB0;
    D_0039C7B4 = w;
    for (i = 0; i < 3; i++) {
        w[i].next = &w[i + 1];
    }
    w[3].next = NULL;
}

static void func_00306070(Obj70 *o, f32 f);

/* the object's draw (.data table D_0036DFA0) */
//@ func_00305FA0 0x305FA0
void func_00305FA0(Obj70 *o, f32 f)
{
    ActSlot *s;
    T305Work *w;

    if (!(D_004E2F70[0] & 0x100000)) {
        s = func_002BA840(o);
        if (s != NULL) {
            w = &D_005E8BB0[s->fA];
            switch (w->st) {
            case 1:
                func_002050E0(o, f);
            case 2:
                func_002084D0(o, f);
                break;
            case 3:
                func_00306070(o, f);
                break;
            }
        }
    }
}

/* draw the parts */
//@ func_00306070 0x306070
static void func_00306070(Obj70 *o, f32 f)
{
    ActSlot *s = func_002BA840(o);
    T305Work *w = &D_005E8BB0[s->fA];
    T302Hdr *h = func_002081F0(func_002081D0(o->f54));
    u32 i;
    u32 n = h->f4;
    u16 *e;
    f32 k = 1.0f - s->f4;

    for (i = 0, e = h->e; i < n; i++) {
        func_002065B0(o, *e, &w->part[i], f * k);
        e = func_002082B0(e);
    }
}

/* the type's f00: take the stage table rows of this stage */
/* func_00306150: asm -- PARKED 94.3% (register copy of the size parameter), staging/nonmatching/tu_00305AE0/func_00306150.c */

/* the type's f08 */
//@ func_00306270 0x306270
int func_00306270(int i, u8 *p, int st)
{
    return D_0039C7B8 != 0;
}

/* the type's f0C */
//@ func_00306280 0x306280
int func_00306280(int i, u8 *p, int st)
{
    switch ((u8)st) {
    case 0:
    case 2:
        func_002BA7F0(i);
        D_0039C7B0 = 0;
        D_0039C7AC = NULL;
        return 1;
    case 1:
    case 3:
        return func_002BAAA0(i, st) != 0;
    }
    return 0;
}

/* choose the slot's area (by chance and size) and wait, and put the slot into the spawn list */
//@ func_003062F0 0x3062F0
static void func_003062F0(ActSlot *s)
{
    QVec d;
    T305Work *w = &D_005E8BB0[s->fA];
    T305ORec *h = func_002081F0(s->obj->f54);
    T305Box *b = &h->box;
    T305Area *r;
    T305Node **pp;
    f32 m;
    f32 rem;
    f32 x;
    u32 k;
    u8 i;

    vu0SubVector(&d, &b->b, &b->a);
    m = t305_max(t305_max(d.x, d.y), d.z);
    i = 0;
    r = D_005EBD30;
    rem = 1.0f;
    for (; i + 1 < D_0039C7B8; i++, r++) {
        if (m < r->size) {
            continue;
        }
        x = r->w;
        if (t305_abs(x - rem) < 0.0001f) {
            break;
        }
        if (t305_rand() % 100 < (u32)(100.0f * x / rem)) {
            break;
        }
        rem -= r->w;
    }
    w->area = i;
    w->t = func_00300360(r->t0, r->t1);
    w->st = 0;
    k = D_0039C7B0 + 1;
    k = k ? t305_rand() % k : 0;
    pp = &D_0039C7AC;
    for (; k != 0; k--) {
        pp = &(*pp)->next;
    }
    w->node.s = s;
    w->node.next = *pp;
    *pp = &w->node;
    D_0039C7B0++;
}

/* is a player inside the slot's area grown by 5000 */
//@ func_00306540 0x306540
static int func_00306540(ActSlot *s)
{
    f32 lo[2];
    f32 hi[2];
    T305Work *w = &D_005E8BB0[s->fA];
    T305Area *r = &D_005EBD30[w->area];

    lo[0] = r->x0 - 5000.0f;
    lo[1] = r->z0 - 5000.0f;
    hi[0] = 5000.0f + r->x1;
    hi[1] = 5000.0f + r->z1;
    return func_00302500(lo, hi);
}

/* spawn the flying object of the slot's area; 0 = not now (a player is near) */
//@ func_003065E0 0x3065E0
static int func_003065E0(ActSlot *s)
{
    QVec d;
    QVec p;
    QVec q;
    ActSlot *t = func_002BA7D0(func_002081B0(s->obj->f54, 10));
    T305Work *w;
    T305Area *r;
    T305ORec *h;
    T305Box *bx;
    T305Eff *e;
    T302Fx *fx;
    T304Idx i;
    f32 m;

    if (!func_00306540(s)) {
        return 0;
    }
    w = &D_005E8BB0[s->fA];
    r = &D_005EBD30[w->area];
    t->f4 = -func_00300360(r->a0, r->a1);
    p.x = r->x;
    p.z = r->z;
    for (i = 0; i < 2; i++) {
        if (((T304Cam *)D_004C4130)[i].b0) {
            if (vu0DistanceXZ(&D_00484350[i].f40, &p) < 5000.0f) {
                return 0;
            }
        }
    }
    h = func_002081F0(s->obj->f54);
    bx = &h->box;
    vu0SubVector(&d, &bx->b, &bx->a);
    m = t305_max(t305_max(d.x, d.y), d.z);
    fx = t305_fx((T302Fx *)((u8 *)D_0039C4F0 + 0x10), r->fx);
    e = (T305Eff *)func_001776A0();
    if (e != NULL) {
        f32 y;
        w->pos.x = r->x;
        w->pos.y = func_00193780(0);
        w->pos.z = r->z;
        w->pos.w = 1.0f;
        y = func_00300360(r->y0, r->y1);
        w->pos.y = y + func_001FA700(&w->pos) - 0.5f * m;
        vu0CopyVector(&w->v, &r->v);
        vu0CopyVector(&w->rot, (void *)0x70000030);
        vu0CopyVector(&w->spin, SPR_C0);
        func_00301A30(&w->pos, s->obj);
        vu0CopyVector(&q, &w->pos);
        q.y += 0.5f * m;
        func_001B3410((Eff *)e, fx, &q, &w->v, NULL);
        func_001B3A30((Eff *)e);
        func_001B4B40((Eff *)e);
        vu0CopyVector(&e->f20, SPR_C0);
        e->f78 = 0.8f * (0.5f * m);
        e->f80 = m;
        s->obj->f69 &= ~7;
        e->f84 = 0;
        e->b8C_1 = 1;
        e->b8C_2 = 1;
        w->e = (Eff *)e;
        w->h = 0x107;
        w->st = 1;
    }
    return 1;
}

//@ func_00306990 0x306990
static void func_00306990(ActSlot *s)
{
    if (func_003069D0(s)) {
        func_00306D20(s);
    }
}

/* one physics step of the flying object; 0 = it broke */
//@ func_003069D0 0x3069D0
static int func_003069D0(ActSlot *s)
{
    T305Phys c;
    QVec d;
    QVec v;
    QVec nrm;
    f32 dt = func_002BB490();
    T305Work *w = &D_005E8BB0[s->fA];
    Eff *e = w->e;
    T305Area *r = &D_005EBD30[w->area];
    Obj70 *o = s->obj;
    QVec *pos = OBJ_POS(o);
    T305ORec *h = func_002081F0(o->f54);
    T305Box *bx = &h->box;
    f32 m;
    int hit;

    vu0SubVector(&d, &bx->b, &bx->a);
    m = t305_max(t305_max(d.x, d.y), d.z);
    c.pos = &w->pos;
    c.box = bx;
    c.f118 = &r->f40;
    c.fn = D_003981A0;
    c.f120 = 3600.0f;
    c.f124 = 0;
    c.f12C = 0;
    func_003013E0(&c, dt);
    vu0Normalize(&nrm, &w->v);
    hit = func_00301530(&c, &v, dt);
    func_00301510(&c, dt);
    vu0CopyVector(&e->f30, &w->pos);
    e->f30.y += 0.5f * m;
    func_00301A30(&w->pos, o);
    if (pos->x < r->x0 || r->x1 < pos->x || pos->z < r->z0 || r->z1 < pos->z) {
        w->st = 2;
    }
    if (hit && w->h == 0x107) {
        w->h = func_002EACD0(r->snd + 0x700, 1, &w->pos);
        func_002E9E20(w->h, 1.0f, 300.0f, 7000.0f, 7500.0f, 1.0f);
    }
    if (hit) {
        if (w->st == 2) {
            func_00306F50(s, SPR_C0, SPR_C0);
            return 0;
        }
        if (vu0InnerProduct(&v, (void *)0x70000010) <= -0.8f) {
            return 1;
        }
        if (vu0InnerProduct(&v, &nrm) < -0.5f) {
            func_00306F50(s, SPR_C0, SPR_C0);
            return 0;
        }
        return 1;
    }
    return 1;
}

/* break the object when it hits a player's hit record */
//@ func_00306D20 0x306D20
static void func_00306D20(ActSlot *s)
{
    QVec hb;
    QVec ha;
    QVec p;
    QVec q;
    QVec d;
    T304Idx i;
    Eff *e;
    T305Hit *hp;
    int found;
    int j;

    if (D_0036E760[func_002081B0(s->obj->f54, 11)] & 1) {
        found = 0;
        hp = NULL;
        e = ((T305Work *)D_005E8BB0)[s->fA].e;
        for (i = 0; i < 2 && !found; i++) {
            if (((T304Cam *)D_004C4130)[i].b0) {
                T305Chara *c = (T305Chara *)&D_00484350[i];
                for (j = 0; j < 2; j++) {
                    hp = &c->hit[j];
                    if (hp->b1 && func_001B4BD0(e, hp, &ha, &hb)) {
                        found = 1;
                        break;
                    }
                }
            }
        }
        if (found) {
            T305Seg *g = hp->seg;
            vu0InterVector(&p, &g->f20, &g->f30, 0.5f);
            vu0InterVector(&q, &g->f40, &g->f50, 0.5f);
            vu0SubVector(&d, &p, &q);
            vu0ScaleVector(&d, &d, 100000.0f);
            func_00306F50(s, &p, &d);
        }
    }
}

/* break the object into its parts: each part gets the object's matrix, a velocity and a spin
   from the force f at the point at */
//@ func_00306F50 0x306F50
static void func_00306F50(ActSlot *s, QVec *at, QVec *f)
{
    QVec tmp;
    QVec d;
    QVec u;
    T305Work *w = &D_005E8BB0[s->fA];
    Eff *e = w->e;
    u16 id;

    if (w->h != 0x107) {
        func_002E9ED0(w->h);
        w->h = 0x107;
    }
    id = func_002081D0(s->obj->f54);
    if (id == 0xFFFF) {
        func_003062F0(s);
    } else {
        T302Hdr *h;
        u32 n;
        QVec *op;
        T304Idx i;
        T305Ent *en;
        Obj70 *o;
        f32 k2;
        f32 k1;

        func_0024F8B0(id, &w->pos);
        func_0024F9B0(id, &w->pos);
        h = func_002081F0(id);
        n = h->f4;
        k1 = 1e-8f;
        k2 = 3.2e-9f;
        en = (T305Ent *)h->e;
        o = s->obj;
        op = OBJ_POS(o);
        s->f4 = 0.0f;
        for (i = 0; i < n; i++) {
            T305Part *p = &w->part[i];
            vu0Micro70(p, (void *)0x70000000, en->f4);
            vu0TransMatrix(p, p, &en->f10);
            vu0MulMatrix(p, p, o);
            vu0ApplyMatrix(&tmp, o, &en->f10);
            vu0SubVector(&d, &tmp, op);
            func_00300B40(&w->pos, &en->f10, &p->v);
            vu0ScaleVector(&u, f, k1);
            vu0AddVector(&p->v, &p->v, &u);
            vu0SubVector(&tmp, at, &tmp);
            vu0OuterProduct(&p->spin, &tmp, f);
            vu0ScaleVector(&p->spin, &p->spin, k2);
            en = (T305Ent *)func_002082B0((u16 *)en);
        }
        w->st = 3;
    }
    func_001B4A30(e);
    w->e = NULL;
}

/* move the parts (ground bounce, spin, gravity) */
//@ func_00307250 0x307250
static void func_00307250(ActSlot *s)
{
    T305Gnd g;
    QVec t;
    QVec old;
    QVec r;
    QVec tmp;
    T305Work *w = &D_005E8BB0[s->fA];
    T302Hdr *h;
    u32 i;
    u16 *e;
    f32 dt;
    u32 n;

    if (!(s->f4 < 1.0f)) {
        func_003062F0(s);
    } else {
        h = func_002081F0(func_002081D0(s->obj->f54));
        dt = func_002BB490();
        for (i = 0, n = h->f4, e = h->e; i < n; i++) {
            T305Part *p = &w->part[i];
            g.pos = &p->m[3];
            func_001FA780(&g);
            if (g.hit.x < p->m[3].y) {
                f32 dn;
                p->m[3].y = g.hit.x;
                dn = vu0InnerProduct(&p->v, &g.nrm);
                if (dn < 0.0f) {
                    vu0ScaleVector(&tmp, &g.nrm, 1.5f * -dn);
                    vu0AddVector(&p->v, &p->v, &tmp);
                }
            }
            vu0CopyVector(&old, &p->m[3]);
            vu0CopyVector(&p->m[3], (void *)0x70000030);
            vu0ScaleVector(&r, &p->spin, dt);
            func_00301FC0(p, p, &r);
            vu0ScaleVector(&t, &p->v, dt);
            vu0AddVector(&old, &old, &t);
            vu0TransMatrix(p, p, &old);
            p->v.y += 3600.0f * dt;
            e = func_002082B0(e);
        }
    }
}

/* the type's f18: the spawner slot (no object) starts the waiting slots in turn, an object's
   slot runs its work record; 1 = done */
//@ func_003074B0 0x3074B0
int func_003074B0(ActSlot *s)
{
    Obj70 *o = s->obj;
    T305Work *w;

    if (o == NULL) {
        if (s->f8 == 15) {
            if (D_0039C7B0 != 0) {
                ActSlot *t = D_0039C7AC->s;
                T305Work *tw = &D_005E8BB0[t->fA];
                if (!(s->f4 < tw->t)) {
                    s->f4 -= tw->t;
                    D_0039C7AC = D_0039C7AC->next;
                    D_0039C7B0--;
                    if (!func_003065E0(t)) {
                        func_003062F0(t);
                    }
                }
            }
            return 0;
        }
        return 1;
    }
    w = &D_005E8BB0[s->fA];
    if (o->f6B == 0x8F) {
        w->next = D_0039C7B4;
        D_0039C7B4 = w;
        return 1;
    }
    if (func_002BA7D0(func_002081B0(o->f54, 10)) == NULL) {
        w->next = D_0039C7B4;
        D_0039C7B4 = w;
        return 1;
    }
    switch (w->st) {
    case 0:
        break;
    case 1:
    case 2:
        func_00306990(s);
        break;
    case 3:
        func_00307250(s);
        break;
    }
    return 0;
}

/* the type's f1C */
//@ func_00307650 0x307650
int func_00307650(Obj70 *o, int st)
{
    ActSlot *s;
    T305Work *w;

    switch ((u8)st) {
    case 0:
    case 2:
        if (o->f6B == 0x8F) {
            o->f69 |= 7;
        } else {
            s = func_002BA840(o);
            o->f69 &= ~7;
            func_001FCE50(0);
            if (s != NULL) {
                w = &D_005E8BB0[s->fA];
                if (w->e != NULL) {
                    func_001B4A30(w->e);
                    w->e = NULL;
                }
                w->st = 0;
            }
        }
        return 1;
    case 3:
    case 1:
        if (o->f6B == 0x8F && func_002BA840(o) == NULL && D_0039C7B4 != NULL) {
            o->f69 |= 7;
            func_001FCD00();
            s = func_002BAB70(15, o, st);
            if (s == NULL) {
                return 0;
            }
            w = D_0039C7B4;
            D_0039C7B4 = w->next;
            s->fA = w - D_005E8BB0;
            func_003062F0(s);
            return 1;
        }
        return 0;
    }
    return 0;
}
