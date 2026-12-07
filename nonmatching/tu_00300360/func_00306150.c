/* func_00306150 - NON-MATCHING (batch 106, harness): 6 bad of 70 (94.3%), same length.
 * The type's f00 (ObjAction type table row 15): copy the stage table rows (0x60 bytes) of this
 * stage, kind 0 into D_005EBD30[] (at most 4, count D_0039C7B8), others into D_005EBEB0.
 * Diff class: register copy. The original divides the size parameter in a1 directly
 * (multu v1, a1; srl s2) and keeps the count in s2 with data in s1 / the output pointer in s0;
 * ours copies a1 to s2 first (daddu s2, a1) and divides s2 - one extra copy, one missing nop
 * in the multu shadow (the other "bad" lines are the shifted scheduling of those two).
 * Matched parts: a = (T305Area *)data as the walking pointer (the record compares read a),
 * p = D_005EBD30 assigned after the two zero stores, the count as the parameter itself
 * (size /= 96 in the for).
 * Tried (all worse, 58.9 - 85.7%): a separate counter n (declared first / after a / last,
 * initialised at the declaration or in the for, while loop), an up-counting index (i < size /
 * 96, with data += 96, data + i * 96 or ((T305Area *)data)[i]), the parameter typed T305Area *,
 * index stores &D_005EBD30[D_0039C7B8] instead of p.
 * This file carries a copy of the (batch 106 staging) types and helpers so it compiles alone;
 * the unit is src/tu_00300360.c since batch 107.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/tu_00300360/func_00306150.c --diff
 */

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

/* the type's f00: take the stage table rows of this stage */
//@ func_00306150 0x306150
void func_00306150(u8 *data, u32 size)
{
    T305Area *a = (T305Area *)data;
    T305Area *p;

    D_005EBEB0.n = 0;
    D_0039C7B8 = 0;
    p = D_005EBD30;
    for (size /= 96; size != 0; size--, a++) {
        if (a->stage == t305_stage()) {
            if (a->kind == 0) {
                if (D_0039C7B8 >= 4) {
                    return;
                }
                func_00118E30(p, a, 0x60);
                p++;
                D_0039C7B8++;
            } else {
                func_00118E30(&D_005EBEB0, a, 0x60);
            }
        }
    }
}
