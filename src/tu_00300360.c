/* tu_00300360: 0x300360-0x30B0B0 - one source file (batch 107 merged the file map's 24 units
   tu_00300360 ... tu_0030AAD0, among them the C units tu_00300360, tu_00300B80 and tu_00302200:
   func_00300360 and func_00302500 are static callees of tu_00305AE0 / tu_00307DD0 / tu_0030AAD0
   - the callers keep argument registers across them - and the .bss / .sbss of 0x302200-0x30B0B0
   lie in reverse text order; docs/notes/batch106.md "Unit boundary", docs/notes/batch107.md).
   .rodata 0x398070-0x398410 (stays asm), .data 0x36DDE0-0x36DFE0, .bss 0x5E7BD0-0x5EC590,
   .sbss 0x39C770-0x39C7CC.
   0x300360-0x301FC0: vector / quaternion helpers and the physics object of func_003013E0
   (callback tables D_003981A0 / D_003981B0).
   0x302200-0x305AE0 (the former tu_00302200; batch 101 merged it from three map units, the
   front was written in staging by batch 104 and merged by batch 105):
   Stage-object action handlers called through ObjAction.c's type table D_0038DDC0 (types 0, 1, 2,
   4: init / f14 iterator func_003022A0 / f18 / f1C) and helpers for the other action units
   (0x305AE0, 0x307DB0, 0x307DD0, 0x308FE0, 0x309000 - all in this file now):
   - the 32 sound slots D_005EC090 (T302Snd, 0x20; free list D_0039C7C4): init func_00302410
     (ObjAction), alloc func_00302450, free func_003024A0, by id func_003024E0;
   - the camera tests func_00302500 (box) / func_003025D0 (distance), the object sound
     func_003026B0;
   - the four "move" action types with a 0x30-byte parameter block each (T302Par: D_005EBF50,
     D_005EBFC0, D_005EBFF0, D_005EC020; one wrapper family per block);
   - the spawner groups (T302Grp: four 0x30-byte rows from a stage table) and their 16 events
     D_005EC490 (T302Ev; free list D_0039C7C8): func_00302F50, func_00303010 (ObjAction),
     func_00303080, func_00303190, func_003031A0, func_00303550, func_00303CF0 / func_00303D10;
   - action type 0 (D_005EC050 table, func_00303DE0 / func_00304200 / func_003042D0 /
     func_003043F0). */

#include "common.h"
#include "types.h"          /* Obj70, Chara D_00484350, Rec240 D_004C4130, GameState, QVec */
#include "vu0.h"
#include "macros.h"         /* SPR */
#include "MotionManager.h"  /* Eff, func_001776A0 */
#include "ObjAction.h"      /* func_002BB340 */

/* ---- types ---- */

/* 0x300360-0x301FC0 (the old units tu_00300360 / tu_00300B80 had their own Vec with QVec's
   layout) */
typedef QVec Vec;
typedef struct { Vec r[4]; } Mat;
typedef struct { Vec f00; Vec f10; } PQ301;
typedef struct { Vec f00; Vec f10; } Seg301;
typedef struct { u8 pad[0x114]; Seg301 *f114; f32 *f118; } Obj301;

/* the player loop counter (an enum: the loop keeps its constant-init guard) and the camera
   flag view of D_004C4130 */
typedef enum { T304_0 } T304Idx;
typedef struct { u8 pad[0x230]; s8 b0 : 1; s8 rest : 7; u8 pad2[0xF]; } T304Cam;

/* ObjAction.c's running action slot (0x0C bytes, D_005C4820[50]; there `ActSlot`) */
typedef struct {
    Obj70 *obj;         /* 0x00 */
    f32 f4;             /* 0x04 timer */
    u8 f8;              /* 0x08 action type, 0x1E = free */
    u8 f9;              /* 0x09 state 0..3 */
    u8 fA;              /* 0x0A sound slot / event index, 0xFF = none */
    u8 fB;              /* 0x0B */
} ActSlot;

/* ObjAction.c's OaRec: the func_002081F0 record of an object */
typedef struct { u8 pad[0x10]; QVec a; QVec b; } T302ORec;

/* a sound slot (D_005EC090[32], 0x20) */
typedef struct T302Snd {
    struct T302Snd *next;   /* 0x00 free list */
    int h;                  /* 0x04 sound handle, 0x107 = none */
    u16 id;                 /* 0x08 sound id (func_00304880 restarts it) */
    u8 pad0A[6];
    QVec pos;               /* 0x10 */
} T302Snd;

/* the parameter block of a "move" action type (D_005EBF50 / D_005EBFC0 / D_005EBFF0 /
   D_005EC020, 0x30; filled by func_00302C00 from the stage data) */
typedef struct {
    u8 mode;            /* 0x00 0 offset, 1 turn, 2 turn by asin */
    u8 mask;            /* 0x01 */
    u8 f02;             /* 0x02 */
    u8 f03;             /* 0x03 length from the object's record */
    f32 len;            /* 0x04 */
    u8 snd[4];          /* 0x08 sounds of states 0..3 */
    u8 pad0C[4];
    f32 v0, a0;         /* 0x10 speed, acceleration in state 0 / 2 */
    f32 v1, a1;         /* 0x18 in state 1 / 3 */
    QVec dir;           /* 0x20 */
} T302Par;

/* a row of a spawner group (0x30): state, then the 0x20-byte stage table row */
typedef struct {
    u8 f00;             /* 0x00 count */
    u8 f01;             /* 0x01 */
    u8 pad02[2];
    f32 f04;            /* 0x04 */
    f32 f08;            /* 0x08 mean x */
    f32 f0C;            /* 0x0C mean z */
    u8 d00;             /* 0x10 stage */
    u8 d01;             /* 0x11 row index */
    u8 d02;             /* 0x12 */
    u8 d03;             /* 0x13 cell kind (func_00190F50) */
    u8 d04;             /* 0x14 */
    u8 d05;             /* 0x15 effect record */
    u8 d06;             /* 0x16 0 = random cell, else near a player */
    u8 pad17;
    u16 d08;            /* 0x18 count min */
    u16 d0A;            /* 0x1A count max */
    f32 d0C;            /* 0x1C interval */
    f32 d10, d14;       /* 0x20 random start range */
    f32 d18;            /* 0x28 */
    f32 d1C;            /* 0x2C */
} T302Rec;

typedef struct {
    void (*fn)(u8 *row, ActSlot *s);    /* 0x00 */
    u8 f04;             /* 0x04 action type */
    u8 f05;             /* 0x05 current row */
    u8 pad06[0xA];
    T302Rec rec[4];     /* 0x10 */
} T302Grp; /* 0xD0 */

/* a spawner event (D_005EC490[16], 0x10) */
typedef struct T302Ev {
    struct T302Ev *next;    /* 0x00 free list */
    u8 k;                   /* 0x04 group row */
    u8 pad5[3];
    u16 i;                  /* 0x08 */
    u16 n;                  /* 0x0A */
    f32 t;                  /* 0x0C */
} T302Ev;

/* func_00302F90's collector */
typedef struct {
    u8 *f0;             /* 0x00 */
    u16 n;              /* 0x04 */
    u16 list[0x15];     /* 0x06 */
} T302Col;

/* an effect parameter record (0x48) at D_0039C4F0 + 0x10 (tu_00151020.c's Rec48) */
typedef struct { u8 pad[0x39]; u8 f39; u8 pad3A[0xE]; } T302Fx;

/* func_00191510's x / z pair */
typedef struct { f32 x; f32 z; } T302XZ;

/* func_002081F0's record (types.h Rec2081F0 with the word at 0x2) */
typedef struct {
    u16 f0;
    u16 f2;             /* 0x2 count of func_002F50B0 ids */
    u16 f4;             /* 0x4 number of entries */
    u8 pad6[0x30 - 6];
    u16 e[1];           /* 0x30 first entry */
} T302Hdr;

/* a row of action type 0's table D_005EC050 (0x20) */
typedef struct {
    u8 f00;             /* 0x00 */
    u8 pad01[3];
    f32 len;            /* 0x04 */
    f32 t[2];           /* 0x08 time in state 0 / 1 */
    u8 snd[4];          /* 0x10 */
    u8 pad14[0xC];
} T302Row0;

/* a row of action type 5's table D_005EBF80 (0x10; func_003050A0 takes the stage's rows) */
typedef struct {
    int stage;          /* 0x00 */
    f32 len;            /* 0x04 */
    f32 v[2];           /* 0x08 speed in state 0 / 2, in state 1 / 3 */
} T302Row5;

/* the parameter block of action type 0x25 (D_005EBF10, 0x40; func_00305590 fills it): the
   object rises by h at speed up and sinks back at speed down, turning about axis */
typedef struct {
    QVec pivot;         /* 0x00 */
    QVec axis;          /* 0x10 */
    u8 snd0;            /* 0x20 */
    u8 pad21[3];
    f32 h;              /* 0x24 */
    f32 down;           /* 0x28 */
    f32 up;             /* 0x2C */
    u8 snd1;            /* 0x30 */
    u8 pad31[3];
    f32 h1;             /* 0x34 */
    f32 v1;             /* 0x38 */
    u8 pad3C[4];
} T302Lift;

/* ---- data ---- */

extern u8 D_005EC090[];             /* .bss T302Snd[32] */
extern T302Par D_005EBF50;          /* .bss */
extern T302Snd *D_0039C7C4;         /* .sbss free sound slots */
extern int D_0039C7C0;              /* .sbss rows of D_005EC050 */
extern T302Ev *D_0039C7C8;          /* .sbss free events */
extern T302Ev D_005EC490[16];       /* .bss */
extern u8 D_005EC050[];             /* .bss 0x40: 0x20-byte rows of action type 0 */
extern T302Par D_005EBFC0;          /* .bss */
extern T302Par D_005EBFF0;          /* .bss */
extern T302Par D_005EC020;          /* .bss */
extern const f32 D_00398170[];      /* .rodata {-1.0f, 1.0f} (func_00303E20 only) */
extern f32 D_00398180[];            /* .rodata 5 floats for func_002E9E20 (func_00304AB0, func_003057F0) */
extern int D_0039C7BC;              /* .sbss rows of D_005EBF80 */
extern T302Row5 D_005EBF80[4];      /* .bss */
extern T302Lift D_005EBF10;         /* .bss */

/* ---- functions of other units ---- */

void func_001B3410(Eff *e, void *a, QVec *b, QVec *c, Chara *o);  /* tu_00151020.c (local there) */
void func_002084D0(Obj70 *o, f32 f);
int func_00190F50(u8 *cell, u8 k);
void func_001907E0(int (*fn)(u8 *cell, T302Col *c), T302Col *c);     /* Stage (asm): for each cell */
void func_00191510(T302XZ *d, QVec *pos);                           /* Stage (asm) */
f32 func_00193780(int i);                                           /* Stage.c */
float func_001FA700(void *p);                                       /* SecretsScene.c: height under p */
void func_002065B0(void *o, int id, void *m, f32 t);                /* tu_00332E20.c's declaration */
void func_00208390(void *m, u16 *e);                                /* StgTexture.c's declaration */
QVec *func_002106B0(int id);                                        /* tu_00332E20.c: a vector pair */
void func_002F50B0(int id, int mode, f32 t);
void func_002E9E20(int h, f32 a, f32 b, f32 c, f32 d, f32 e);
void func_002E9ED0(int h);
void func_003008A0(QVec *d, QVec *v);       /* asm */
void func_00300590(void *m, QVec *v);       /* asm */
f32 func_00300360(f32 lo, f32 hi);          /* asm: random in lo..hi */
u32 func_00210670(int id);                  /* tu_00210220 (asm); StgTexture.c's declaration */
int func_00309B30(Obj70 *o, int st);        /* tu_00309B30 (asm): a type table's f1C */
/* ObjAction.c */
ActSlot *func_002BA7D0(int i);
void func_002BA7F0(int i);
ActSlot *func_002BAAA0(int i, int a1);
void func_002BA9E0(Obj70 *o, int a1);
ActSlot *func_002BA840(Obj70 *o);
void func_002BA880(Obj70 *o);
void func_002BA910(Obj70 *o, int a1);
ActSlot *func_002BAB70(int a0, Obj70 *o, int a2);
u8 *func_002BB300(int i);
f32 func_002BB490(void);

/* this unit, defined further down */
Eff *func_003037D0(T302Rec *r);
Eff *func_00303D30(T302Fx *a, QVec *pos, QVec *dir, f32 t);

/* ---- helpers ---- */

#define OBJ_POS(o) ((QVec *)((u8 *)(o) + 0x30))
#define OBJ_POS40(o) ((QVec *)((u8 *)(o) + 0x40))

/* ObjAction.c's act_on: 1 for state 0 / 2 */
static inline int act_on(u8 a1)
{
    int on;

    switch (a1) {
    case 0:
    case 2:
        on = 1;
        break;
    case 1:
    case 3:
        on = 0;
        break;
    default:
        on = 0;
        break;
    }
    return on;
}

static inline f32 fabsf_ee(f32 x)
{
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* ---- functions ---- */

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00300360);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003003E0);

//@ func_003004E0 0x3004e0
void func_003004E0(Vec *d, Vec *a, Vec *b) {
    Vec s1;     /* declared first = highest stack slot (sp+0x20) */
    Vec s2;
    Vec c;
    f32 w;
    vu0ScaleVectorXYZ(&s1, b, a->w);
    vu0ScaleVectorXYZ(&s2, a, b->w);
    vu0OuterProduct(&c, a, b);
    w = a->w * b->w - vu0InnerProduct(a, b);
    vu0AddVector(d, &s1, &s2);
    vu0AddVector(d, d, &c);
    d->w = w;
}

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00300590);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003006E0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003008A0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00300980);

//@ func_00300B40 0x300b40
void func_00300B40(Mat *m, Vec *v, Vec *out) {
    Vec t;
    vu0OuterProduct(&t, &m->r[3], v);
    vu0AddVector(out, &m->r[2], &t);
}

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00300B80);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00300C80);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00300CE0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00300D30);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00300E50);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00300F80);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003013E0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00301510);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00301530);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00301760);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00301810);

//@ func_00301A30 0x301a30
void func_00301A30(PQ301 *pq, Mat *out) {
    Mat m;
    func_00300590(&m, &pq->f10);
    vu0TransMatrix(out, &m, &pq->f00);
}

//@ func_00301AA0 0x301aa0
f32 func_00301AA0(Obj301 *o) {
    Vec t;
    Seg301 *s = o->f114;
    vu0SubVector(&t, &s->f10, &s->f00);
    return 0.5f * vu0Distance(&t, (Vec *)0x700000C0);
}

//@ func_00301B30 0x301b30
f32 func_00301B30(Obj301 *o) {
    Vec t;
    /* no local for o->f114 here (with one, as in func_00301AA0, v0/v1 swap) */
    vu0SubVector(&t, &o->f114->f10, &o->f114->f00);
    return *o->f118 * t.x * t.y * t.z;
}

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00301B80);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00301C40);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00301D80);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00301E50);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00301EA0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00301F00);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00301FC0);

//@ func_00302200 0x302200
static Eff *func_00302200(void *a, QVec *b, QVec *v, QVec *c)
{
    Eff *e = func_001776A0();

    if (e != NULL) {
        func_001B3410(e, a, b, c, NULL);
        vu0CopyVector(e, v);
        vu0CopyVector(&e->f30, v);
        vu0CopyVector(e->pad40, v);
    }
    return e;
}

/* the type table's f14: how many of the stage objects fn accepts */
//@ func_003022A0 0x3022A0
int func_003022A0(int a0, int (*fn)(u32, void *), void *arg)
{
    int cnt = 0;
    u32 i = 0;
    u32 n = func_00196F70();

    for (; i < n; i++) {
        if (fn(i, arg)) {
            cnt++;
        }
    }
    return cnt;
}

//@ func_00302330 0x302330
void func_00302330(int i)
{
    func_002BB340(i, 3);
}

//@ func_00302350 0x302350
static void func_00302350(Obj70 *o, void *m, f32 f)
{
    QVec save[4];
    QVec *mm = (QVec *)o;   /* a second name: the first copy and the call keep o in a0 */

    vu0CopyMatrix(save, o);
    vu0MulMatrix(mm, mm, m);
    func_002084D0(o, f);
    vu0CopyMatrix(mm, save);
}

//@ func_00302410 0x302410
void func_00302410(void)
{
    T302Snd *p = (T302Snd *)D_005EC090;
    int n = 32;

    D_0039C7C4 = p;
    while (--n) {
        p->next = p + 1;
        p = p + 1;
    }
    p->next = NULL;
}

//@ func_00302450 0x302450
static u8 func_00302450(void)
{
    T302Snd *p = D_0039C7C4;

    if (p == NULL) {
        return 0xFF;
    }
    D_0039C7C4 = p->next;
    p->h = 0x107;
    return ((u8 *)p - D_005EC090) / 32;
}

//@ func_003024A0 0x3024A0
static void func_003024A0(u8 id)
{
    if (id != 0xFF) {
        T302Snd *p = (T302Snd *)(D_005EC090 + id * 32);
        p->next = D_0039C7C4;
        D_0039C7C4 = p;
    }
}

/* from src/tu_00302200.c (already C there, batch 101) */
//@ func_003024E0 0x3024E0
static u8 *func_003024E0(u8 id) {
    return D_005EC090 + id * 32;
}

/* is a player inside the x / z box lo..hi */
//@ func_00302500 0x302500
int func_00302500(f32 *lo, f32 *hi)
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

/* is a player within r of pos */
//@ func_003025D0 0x3025D0
static int func_003025D0(QVec *pos, f32 r)
{
    T304Idx i;

    for (i = 0; i < 2; i++) {
        if (((T304Cam *)D_004C4130)[i].b0) {
            if (vu0Distance(pos, &D_00484350[i].f40) <= r) {
                break;
            }
        }
    }
    return i != 2;
}

static inline int t302_snd(int n)
{
    if (n <= 0) {
        return 0xFF;
    }
    if (n < 0x30) {
        return n + 0x6FF;
    }
    if (n < 0x78) {
        return n + 0x1D0;
    }
    if (n < 0x84) {
        return n + 0x588;
    }
    return 0xFF;
}

/* the object's sound k (bit 7: only near a player, bit 6: follows a slot, bits 0-5: offset);
   returns the sound slot or 0xFF */
//@ func_003026B0 0x3026B0
static u8 func_003026B0(Obj70 *o, u8 k)
{
    u8 id = 0xFF;       /* declared before pos: pos gets the lower register */
    QVec *pos = (QVec *)((u8 *)o + 0x40);
    f32 r;
    int s;
    int h;
    int b;              /* named: k & 0x3F (unnamed, numbered later) gets the lower register */

    if (k & 0x80) {
        r = 5000.0f;
        if (func_003025D0(pos, r)) {
            s = t302_snd(func_002081B0(o->f54, 8));
            if (s != 0xFF) {
                b = k & 0x40;
                s += k & 0x3F;
                if (b) {
                    id = func_00302450();
                    if (id == 0xFF) {
                        h = 0x107;
                    } else {
                        T302Snd *p = (T302Snd *)func_003024E0(id);
                        vu0CopyVector(&p->pos, pos);
                        h = func_002EACD0(s, 1, &p->pos);
                        p->h = h;
                        if (h == 0x107) {
                            func_003024A0(id);
                            id = 0xFF;
                        }
                    }
                } else {
                    h = func_002EACD0(s, 0, pos);
                }
                if (h != 0x107) {
                    func_002E9E20(h, 0.0f, 600.0f, 3000.0f, r, 0.5f);
                }
            }
        }
    }
    return id;
}

/* has the slot's object moved its full length */
//@ func_00302850 0x302850
static int func_00302850(T302Par *p, ActSlot *s)
{
    Obj70 *o = s->obj;
    f32 len;
    f32 t;
    f32 v, a;
    int on;

    if (p->f03 == 0) {
        len = p->len;
    } else {
        T302ORec *r = func_002081F0(o->f54);
        len = r->b.y - r->a.y;
    }
    t = s->f4;
    on = act_on(s->f9);
    v = on ? p->v0 : p->v1;
    a = on ? p->a0 : p->a1;
    return fabsf_ee(t * (v + 0.5f * a * t)) >= fabsf_ee(len);
}

/* move the object along the block's direction (the type table's f1C wrappers) */
//@ func_00302950 0x302950
static void func_00302950(T302Par *p, Obj70 *o, f32 f)
{
    ActSlot *s = func_002BA840(o);
    f32 d;
    QVec v;             /* declared in reverse address order */
    QVec m[4];
    QVec q;

    if (p->f03 == 0) {
        d = p->len;
    } else {
        T302ORec *r = func_002081F0(o->f54);
        d = r->b.y - r->a.y;
    }
    if (s == NULL) {
        u8 b = (D_004E2F70[0] & 0x100000) ? 2 : 1;
        if (p->mask & b) {
            return;
        }
    } else {
        int on = act_on(s->f9);
        f32 t = s->f4;
        f32 sv = on ? p->v0 : p->v1;
        f32 sa = on ? p->a0 : p->a1;
        f32 x = t * (sv + 0.5f * sa * t);
        if (on) {
            if (fabsf_ee(x) < fabsf_ee(d)) {
                d = x;
            }
        } else if (fabsf_ee(x) > fabsf_ee(d)) {
            d = 0.0f;
        } else {
            d += x;
        }
    }
    switch (p->mode) {
    case 0:
        vu0ScaleVector(&v, &p->dir, d);
        vu0TransMatrix(m, (void *)0x70000000, &v);
        break;
    case 2:
        {
            f32 c = vu0Sqrt(1.0f - d * d);
            d = vu0Micro30(d, c);
        }
    case 1:
        vu0ScaleVector(&v, &p->dir, d);
        func_003008A0(&q, &v);
        func_00300590(m, &q);
        break;
    default:
        return;
    }
    func_00302350(o, m, f);
}

//@ func_00302C00 0x302C00
static void func_00302C00(T302Par *p, void *src, int size)
{
    func_00118E30(p, src, 0x30);
}

/* stop the slot's sound */
static inline void t302_stop(ActSlot *s)
{
    if (s->fA != 0xFF) {
        T302Snd *p = (T302Snd *)func_003024E0(s->fA);
        if (p != NULL) {
            func_002E9ED0(p->h);
            func_003024A0(s->fA);
        }
    }
}

//@ func_00302C20 0x302C20
static int func_00302C20(T302Par *p, ActSlot *s)
{
    int k;

    if (func_00302850(p, s)) {
        if (act_on(s->f9)) {
            k = 1;
        } else {
            s->obj->f68 = 0;
            k = 3;
        }
        t302_stop(s);
        func_003026B0(s->obj, p->snd[k]);
        return 1;
    }
    return 0;
}

//@ func_00302D10 0x302D10
static int func_00302D10(Obj70 *o, int st, int type, int f)
{
    ActSlot *s = func_002BA840(o);

    if (s != NULL && s->f8 == type) {
        t302_stop(s);
    }
    func_002BA880(o);
    switch ((u8)st) {
    case 0:
    case 1:
        func_002BAB70(type, o, st);
        o->f68 = f;
        return 1;
    case 2:
        o->f68 = f;
        return 1;
    case 3:
        o->f68 = 0;
        return 1;
    }
    return 0;
}

//@ func_00302E20 0x302E20
static int func_00302E20(T302Par *p, Obj70 *o, int st)
{
    ActSlot *s;

    if (p->f02) {
        func_002BA910(o, !act_on(st));
    }
    switch ((u8)st) {
    case 0:
        s = func_002BA840(o);
        if (s != NULL) {
            s->fA = func_003026B0(o, p->snd[0]);
        }
        /* fall through */
    case 2:
        return 1;
    case 1:
        s = func_002BA840(o);
        if (s != NULL) {
            s->fA = func_003026B0(o, p->snd[2]);
        }
        return 1;
    case 3:
        return 1;
    }
    return 0;
}

//@ func_00302F50 0x302F50
void func_00302F50(T302Grp *g)
{
    int i;

    for (i = 0; i < 4; i++) {
        g->rec[i].f00 = 0;
        g->rec[i].f01 = 3;
        g->rec[i].d01 = 0xFF;
    }
}

//@ func_00302F90 0x302F90
static int func_00302F90(u8 *cell, T302Col *c)
{
    if (func_00190F50(cell, c->f0[0x13])) {
        if (c->n == 0x15) {
            return 0;
        }
        c->list[c->n] = *(u16 *)cell;
        c->n++;
    }
    return 1;
}

//@ func_00303010 0x303010
void func_00303010(void)
{
    u32 n;              /* u32 count-down declared before p: the original's a2 / a1 */
    T302Ev *p;

    func_00118BC0(D_005EC490, 0x100);
    p = D_005EC490;
    D_0039C7C8 = p;
    for (n = 15; n != 0; n--) {
        p->next = p + 1;
        p = p + 1;
    }
    p->next = NULL;
}

/* the stage word (the != 2 arm first, as MiniMap.c mn_dd) */
static inline int t302_stage(void)
{
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004DEAB0.f432C[D_004E2FA8[0] % 5];
}

/* init: take the rows of the stage table for this stage */
//@ func_00303080 0x303080
void func_00303080(T302Grp *g, u8 *data, u32 size)
{
    u32 n;
    u32 k;

    for (n = size / 32; n != 0; n--, data += 32) {
        if (data[0] == t302_stage()) {
            func_00118E30(&g->rec[data[1]].d00, data, 32);
        }
    }
    for (k = 0; k < 4; k++) {
        T302Rec *r = &g->rec[k];
        if (g->rec[k].d01 == k) {
            f32 v = 60.0f * r->d1C;
            r->f04 = 0.5f * v * v;
        }
    }
}

//@ func_00303190 0x303190
int func_00303190(T302Grp *g, u8 *data)
{
    g->f05 = data[0];
    return 1;
}

static inline u32 t302_rand(void)
{
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* step a spawner event of the slot; 0 = keep it, 1 = done */
//@ func_003031A0 0x3031A0
int func_003031A0(T302Grp *g, ActSlot *s)
{
    T302Ev *ev = &D_005EC490[s->fA];
    f32 t = s->f4;
    T302Rec *r = &g->rec[ev->k];
    f32 t0 = t - func_002BB490();
    f32 t1;
    f32 end;

    for (;;) {
        if (t0 <= 0.0f && 0.0f < t) {
            ev->t = func_00300360(r->d10, r->d14);
        }
        if (t0 <= ev->t && ev->t < t) {
            g->fn(&r->d00, s);
        }
        t1 = ev->t + r->d18;
        if (t0 <= t1 && t1 < t) {
            u32 span = (u16)(r->d0A - r->d08);  /* masked once, before ev->i = 0 */
            ev->i = 0;
            ev->n = r->d08 + (span ? t302_rand() % span : 0);
        }
        end = t1 + ev->n * r->d0C;
        for (; ev->i < ev->n; ev->i++) {
            f32 te = t1 + ev->i * r->d0C;
            Eff *e;
            if (!(t0 <= te && te < t)) {
                break;
            }
            e = func_003037D0(r);
            if (e != NULL) {
                e->f96 = r->f01;
            }
        }
        if (!(end <= t)) {
            break;
        }
        t0 -= end;
        t -= end;
    }
    s->f4 = t;
    if (s->obj->f69 & 8) {
        return 0;
    }
    r->f00--;
    if (r->f00 > 0) {
        QVec *p = OBJ_POS(s->obj);
        f32 inv = 1.0f / r->f00;
        r->f08 *= r->f00 + 1;
        r->f0C *= r->f00 + 1;
        r->f08 -= p->x;
        r->f0C -= p->z;
        r->f08 *= inv;
        r->f0C *= inv;
    }
    ev->next = D_0039C7C8;
    D_0039C7C8 = ev;
    return 1;
}

/* start a spawner event for the object (the current row of g, state st) */
//@ func_00303550 0x303550
int func_00303550(T302Grp *g, Obj70 *o, int st)
{
    T302Rec *r;
    int n;
    ActSlot *s;

    /* the select keeps the empty then-arm (`b` over r = NULL) */
    r = &g->rec[g->f05];
    r = (r->d01 == g->f05) ? r : NULL;
    /* if / else, not ?: (with ?: the r != NULL test moves above it) */
    n = func_002081B0(o->f54, 7);
    if (n == 0) {
        n = 0x28;
    } else {
        n = n - 1;
    }
    if (r != NULL && n == r->d04) {
        if (act_on(st)) {
            if (D_0039C7C8 == NULL) {
                return 0;
            }
            s = func_002BAB70(g->f04, o, st);
            if (s != NULL) {
                QVec *p = OBJ_POS(o);
                f32 inv;
                r->f08 *= r->f00;
                r->f0C *= r->f00;
                r->f00++;
                r->f08 += p->x;
                r->f0C += p->z;
                inv = 1.0f / r->f00;
                r->f08 *= inv;
                r->f0C *= inv;
                s->fA = D_0039C7C8 - D_005EC490;
                D_0039C7C8->k = g->f05;
                D_0039C7C8 = D_0039C7C8->next;
                return 1;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}

/* PARKED 98.2% (batch 104: one unfolded stack offset in a vu0CopyVector operand),
   nonmatching/tu_00302200/func_003037D0.c; static-able once C (only 0x3031A0 calls it) */
INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003037D0);

//@ func_00303CF0 0x303CF0
void func_00303CF0(T302Grp *g, u8 *k, int v)
{
    T302Rec *r = &g->rec[*k];
    r->f01 = v;
}

//@ func_00303D10 0x303D10
u8 func_00303D10(T302Grp *g, u8 *k)
{
    T302Rec *r = &g->rec[*k];
    return r->f01;
}

//@ func_00303D30 0x303D30
Eff *func_00303D30(T302Fx *a, QVec *pos, QVec *dir, f32 t)
{
    f32 ft = 60.0f * t;
    QVec p;
    QVec q;

    vu0CopyVector(&p, pos);
    p.y = p.y - 0.5f * ft * ft;
    vu0ScaleVectorXYZ(&q, dir, -a->f39 * ft);
    vu0AddVector(&q, &p, &q);
    q.y = p.y;
    return func_00302200(a, &p, &q, dir);
}

/* the type table's f00 of action type 0 */
//@ func_00303DE0 0x303DE0
void func_00303DE0(u8 *data, u32 size)
{
    D_0039C7C0 = size / 32;
    func_00118E30(D_005EC050, data, size);
}

/* EE min.s / max.s through one-instruction inline asm (as amb_min / amb_max in StgAmbient.c) */
static inline f32 t302_min(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 t302_max(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* pose the object's parts for action type 0: the first two parts turn by +-len (the time in
   the slot's state, up to the row's len), then the object's own matrix */
//@ func_00303E20 0x303E20
void func_00303E20(Obj70 *o, f32 t)
{
    ActSlot *s = func_002BA840(o);
    int ids[2] = {0};
    QVec n[4];
    QVec m[4];
    T302Row0 *row;
    f32 len;
    f32 k;
    T302Hdr *h;
    u32 cnt;
    u16 *e;
    u32 i;

    row = (T302Row0 *)(D_005EC050 + *func_002BB300(func_002081B0(o->f54, 10)) * 32);
    if (s == NULL) {
        k = 1.0f;
        len = row->len;
    } else {
        int on = act_on(s->f9);
        int j;
        f32 x;
        switch (on) {
        case 0:
            j = 1;
            break;
        default:
            j = 0;
            break;
        }
        x = s->f4 * row->t[j];
        if (on) {
            len = t302_min(x, row->len);
        } else {
            len = t302_max(row->len - x, 0.0f);
        }
        k = len / row->len;
    }
    h = func_002081F0(o->f54);
    cnt = h->f4;
    for (i = 0, e = h->e; i < cnt && i < 2; e = func_002082B0(e), i++) {
        ids[i] = *e;
    }
    for (i = 0, e = h->e; i < cnt && i < 2; e = func_002082B0(e), i++) {
        QVec *v = func_002106B0(*e);
        if (i < 2) {
            vu0Micro70(m, (void *)0x70000000, len * D_00398170[i]);
        } else {
            vu0UnitMatrix(m);
        }
        func_00208390(n, e);
        vu0MulMatrix(n, n, m);
        if (v != NULL) {
            n[3].z -= k * (v[1].z - v[0].z);
        }
        vu0MulMatrix(n, o, n);
        func_002065B0(o, *e, n, t);
    }
    if (!(o->f69 & 0x10)) {
        u32 b = o->f5A;
        if (b < 0xFF) {
            int mode = (o->f69 & 0x20) ? 1 : 2;
            for (i = 0; i < h->f2; i++) {
                func_002F50B0(b + i, mode, t);
            }
        }
    }
}

//@ func_00304200 0x304200
static int func_00304200(ActSlot *s)
{
    int on = act_on(s->f9);
    T302Row0 *row;
    int i;

    row = (T302Row0 *)(D_005EC050 + *func_002BB300(func_002081B0(s->obj->f54, 10)) * 32);
    /* a switch: `on ? 0 : 1` and if / else become sltu / xori */
    switch (on) {
    case 0:
        i = 1;
        break;
    default:
        i = 0;
        break;
    }
    return s->f4 * row->t[i] >= row->len;
}

//@ func_003042D0 0x3042D0
int func_003042D0(ActSlot *s)
{
    Obj70 *o;
    u8 *row;
    int k;

    if (func_00304200(s)) {
        o = s->obj;
        row = D_005EC050 + *func_002BB300(func_002081B0(o->f54, 10)) * 32;
        if (act_on(s->f9)) {
            k = 1;
        } else {
            o->f68 = 0;
            k = 3;
        }
        t302_stop(s);
        func_003026B0(o, row[0x10 + k]);
        return 1;
    }
    return 0;
}

//@ func_003043F0 0x3043F0
int func_003043F0(Obj70 *o, int st)
{
    u8 *e = func_002BB300(func_002081B0(o->f54, 10));
    ActSlot *s = func_002BA840(o);
    u8 *row;

    if (s != NULL && s->f8 == 0) {
        t302_stop(s);
    }
    row = D_005EC050 + *e * 32;
    func_002BA880(o);
    switch ((u8)st) {
    case 0:
        func_002BA910(o, 0);
        s = func_002BAB70(0, o, st);
        if (s == NULL) {
            return 0;
        }
        o->f68 = 4;
        s->fA = func_003026B0(o, row[0x10]);
        return 1;
    case 1:
        func_002BA910(o, 1);
        s = func_002BAB70(0, o, st);
        if (s == NULL) {
            return 0;
        }
        s->fA = func_003026B0(o, row[0x12]);
        return 1;
    case 2:
        func_002BA910(o, 0);
        o->f68 = 4;
        return 1;
    case 3:
        func_002BA910(o, 1);
        o->f68 = 0;
        return 1;
    }
    return 0;
}

/* the wrappers of one parameter block (the fourth family, D_005EBF50, is in the back) */
#define T302_F1C(name, P)                                                       \
    void name(Obj70 *o, f32 f) { func_00302950(&P, o, f); }
#define T302_F00(name, P)                                                       \
    void name(void *data, int size) { func_00302C00(&P, data, size); }
#define T302_F18(name, P)                                                       \
    int name(ActSlot *s) { return func_00302C20(&P, s); }
#define T302_F14(name, P, T, F)                                                 \
    int name(Obj70 *o, int st) {                                                \
        if (func_00302D10(o, st, T, F)) {                                       \
            return func_00302E20(&P, o, st);                                    \
        }                                                                       \
        return 0;                                                               \
    }

//@ func_003045B0 0x3045B0
T302_F1C(func_003045B0, D_005EC020)
//@ func_003045E0 0x3045E0
T302_F00(func_003045E0, D_005EC020)
//@ func_00304610 0x304610
T302_F18(func_00304610, D_005EC020)
//@ func_00304640 0x304640
T302_F14(func_00304640, D_005EC020, 1, 5)
//@ func_003046A0 0x3046A0
T302_F1C(func_003046A0, D_005EBFF0)
//@ func_003046D0 0x3046D0
T302_F00(func_003046D0, D_005EBFF0)
//@ func_00304700 0x304700
T302_F18(func_00304700, D_005EBFF0)
//@ func_00304730 0x304730
T302_F14(func_00304730, D_005EBFF0, 2, 6)
//@ func_00304790 0x304790
T302_F1C(func_00304790, D_005EBFC0)
//@ func_003047C0 0x3047C0
T302_F00(func_003047C0, D_005EBFC0)
//@ func_003047F0 0x3047F0
T302_F18(func_003047F0, D_005EBFC0)
//@ func_00304820 0x304820
T302_F14(func_00304820, D_005EBFC0, 4, 7)

/* ---- the back: action types 5, 0xB and 0x25, the camera-gated sound of type 1 ---- */

/* restart the slot's sound if it is not playing (d = the five func_002E9E20 values) */
//@ func_00304880 0x304880
static void func_00304880(ActSlot *s, f32 *d)
{
    T302Snd *p = (T302Snd *)func_003024E0(s->fB);

    if (p != NULL && p->h == 0x107) {
        p->h = func_002EACD0(p->id, 1, &p->pos);
        if (p->h != 0x107) {
            func_002E9E20(p->h, d[0], d[1], d[2], d[3], d[4]);
        }
    }
}

/* stop the slot's sound (keep the sound slot) */
//@ func_00304910 0x304910
static void func_00304910(ActSlot *s)
{
    T302Snd *p = (T302Snd *)func_003024E0(s->fB);

    if (p != NULL && p->h != 0x107) {
        func_002E9ED0(p->h);
        p->h = 0x107;
    }
}

//@ func_00304960 0x304960
int func_00304960(int i, u8 *data, int st)
{
    return func_002BA7D0(i) != NULL || act_on(st);
}

//@ func_003049E0 0x3049E0
int func_003049E0(int i, u8 *data, int st)
{
    ActSlot *s = func_002BA7D0(i);

    if (s != NULL && s->fA == 0) {
        func_00304910(s);
        func_003024A0(s->fB);
        func_002BA7F0(i);
        s = NULL;
    }
    if (act_on(st)) {
        return s != NULL;
    }
    return s == NULL;
}

/* Is either camera (D_004C4130[i], flag bit 0 of byte 0x230) closer than 5000 to the
   object's slot vector? The enum counter keeps the loop's constant-init guard. p stays in a1
   across func_003024E0 because that is a static function defined above (batch 97 / 101). */
//@ func_00304AB0 0x304AB0
int func_00304AB0(ActSlot *p) {
    u8 *q = func_003024E0(p->fB);
    T304Idx i;
    for (i = 0; i < 2; i++) {
        if (((T304Cam *)D_004C4130)[i].b0) {
            if (vu0Distance(&D_00484350[i].f40, q + 0x10) < 5000.0f) {
                break;
            }
        }
    }
    if (i == 2) {
        func_00304910(p);
    } else {
        func_00304880(p, D_00398180);
    }
    return 0;
}

/* type 1's f1C: the object's sound follows the mean position of the objects in the group */
//@ func_00304BE0 0x304be0
int func_00304BE0(Obj70 *o, int st)
{
    u16 id = o->f54;
    int snd = t302_snd(func_002081B0(id, 8));
    u8 n;
    ActSlot *s;
    T302Snd *p;
    QVec v;

    func_00309B30(o, st);
    if (snd != 0xFF) {
        func_002081F0(id);
        n = func_002081B0(id, 10);
        s = func_002BA7D0(n);
        if (s == NULL && act_on(st)) {
            s = func_002BAAA0(n, st);
            if (s != NULL) {
                u8 k = func_00302450();
                if (k == 0xFF) {
                    func_002BA7F0(n);
                    s = NULL;
                } else {
                    p = (T302Snd *)func_003024E0(k);
                    s->fA = 0;
                    s->fB = k;
                    p->h = 0x107;
                }
            }
        }
        if (s != NULL) {
            int b8;
            u8 k;
            p = (T302Snd *)func_003024E0(s->fB);
            b8 = o->f69 & 8;
            if (act_on(st)) {
                p->id = snd;
                /* each count converted in its own block-scoped float (the original's empty
                   bltz before the u8 -> float diamond, and the addresses recomputed) */
                if (!b8) {
                    s->fA++;
                    k = s->fA;
                    {
                        f32 f1 = k - 1;
                        vu0ScaleVector(&v, &p->pos, f1);
                    }
                    vu0AddVector(&v, &v, OBJ_POS(o));
                    {
                        f32 fk = k;
                        vu0DivVector(&p->pos, &v, fk);
                    }
                }
            } else if (b8) {
                s->fA--;
                k = s->fA;
                if (k > 0) {
                    {
                        f32 f1 = k + 1;
                        vu0ScaleVector(&v, &p->pos, f1);
                    }
                    vu0SubVector(&v, &v, OBJ_POS(o));
                    {
                        f32 fk = k;
                        vu0DivVector(&p->pos, &v, fk);
                    }
                }
            }
        }
    }
    return 1;
}

/* type 5's f1C: raise / lower the object by the row's length */
//@ func_00304F40 0x304F40
void func_00304F40(Obj70 *o, f32 f)
{
    int b8 = o->f69 & 8;
    u8 n = func_002081B0(o->f54, 10);
    ActSlot *s = func_002BA7D0(n);
    T302Row5 *r = &D_005EBF80[*func_002BB300(n)];
    f32 d;
    QVec v;
    QVec m[4];

    if (s == NULL) {
        if (b8) {
            d = r->len;
        } else {
            d = 0.0f;
            o->f68 = 0;
        }
    } else if (b8) {
        f32 x = s->f4 * r->v[0];
        d = x;
        if (fabsf_ee(x) > fabsf_ee(r->len)) {
            d = r->len;
        }
    } else {
        f32 x = s->f4 * r->v[1];
        if (fabsf_ee(x) > fabsf_ee(r->len)) {
            d = 0.0f;
        } else {
            d = x + r->len;
        }
    }
    v.x = 0.0f;
    v.y = d;
    v.z = 0.0f;
    v.w = 1.0f;
    vu0TransMatrix(m, (void *)0x70000000, &v);
    func_00302350(o, m, f);
}

/* type 5's f00: take the rows of this stage */
//@ func_003050A0 0x3050a0
void func_003050A0(u8 *data, u32 size)
{
    u32 n = size / 16;
    T302Row5 *r;
    u8 *p = data;       /* a copy declared last: data gets s0 below n s2 / r s1 */

    D_0039C7BC = 0;
    /* the count against sizeof (size_t): dsll32 / dsra32 + sltiu */
    for (r = D_005EBF80; n != 0 && D_0039C7BC < sizeof(D_005EBF80) / sizeof(D_005EBF80[0]);
         p += 16, n--) {
        if (*(int *)p == t302_stage()) {
            func_00118E30(r, p, 16);
            r++;
            D_0039C7BC++;
        }
    }
}

/* type 5's f18: has the slot's object moved its full length */
//@ func_00305180 0x305180
int func_00305180(ActSlot *s)
{
    int on = act_on(s->f9);
    T302Row5 *r = &D_005EBF80[s->fA];
    f32 v = on ? r->v[0] : r->v[1];

    return fabsf_ee(s->f4 * v) >= fabsf_ee(r->len);
}

/* type 5's f1C: move the object's parts (their vector pairs) by the row's length */
//@ func_00305220 0x305220
int func_00305220(Obj70 *o, int st)
{
    u8 *e = func_002BB300(func_002081B0(o->f54, 10));
    T302Hdr *h = func_002081F0(o->f54);
    u32 bits;
    u16 *ent;
    u32 i;
    QVec *v;
    u32 b8;
    int on;
    f32 d;

    /* declared in register order, assigned in this order (the b8 andi lands in the
       switch's first delay slot) */
    bits = o->f5C;
    ent = h->e;
    v = (QVec *)(SPR(u8 *, 0x1D4) + o->f56 * 32);
    i = 0;
    b8 = o->f69 & 8;
    on = act_on(st);
    if ((!b8 && on) || (b8 && !on)) {
        d = D_005EBF80[*e].len;
        d = on ? d : -d;
        for (; i < h->f4; ent = func_002082B0(ent), i++) {
            if (bits & (1 << i)) {
                u32 n = func_00210670(*ent);
                while (n != 0) {
                    n--;
                    v[0].y += d;
                    v[1].y += d;
                    v += 2;
                }
            }
        }
        o->f68 = 8;
        func_002BA9E0(o, on);
    }
    return 1;
}

/* type 5's f0C */
//@ func_003053F0 0x3053f0
int func_003053F0(int i, u8 *data, int st)
{
    ActSlot *s;

    func_002BA7F0(i);
    switch ((u8)st) {
    case 0:
    case 1:
        s = func_002BAAA0(i, st);
        if (s != NULL) {
            s->fA = data[0];
            return 1;
        }
        break;
    case 2:
    case 3:
        return 1;
    }
    return 0;
}

//@ func_003054A0 0x3054A0
T302_F1C(func_003054A0, D_005EBF50)
//@ func_003054D0 0x3054D0
T302_F00(func_003054D0, D_005EBF50)
//@ func_00305500 0x305500
T302_F18(func_00305500, D_005EBF50)
//@ func_00305530 0x305530
T302_F14(func_00305530, D_005EBF50, 0xB, 9)

/* type 0x25's f00 */
//@ func_00305590 0x305590
void func_00305590(void *data, int size)
{
    func_00118E30(&D_005EBF10, data, 0x40);
}

/* the time of one rise and fall of type 0x25 */
static inline f32 t302_total(void)
{
    f32 rise = D_005EBF10.h / D_005EBF10.up;
    f32 fall = D_005EBF10.h / D_005EBF10.down;

    return rise + fall;
}

/* the height of type 0x25 at time t */
//@ func_003055C0 0x3055C0
static f32 func_003055C0(f32 t)
{
    f32 t0 = D_005EBF10.h / D_005EBF10.up;

    if (t < t0) {
        return D_005EBF10.up * t;
    }
    return D_005EBF10.h - D_005EBF10.down * (t - t0);
}

/* type 0x25's f1C: turn the object about the axis through the pivot */
//@ func_00305610 0x305610
void func_00305610(Obj70 *o, f32 f)
{
    ActSlot *s = func_002BA840(o);
    f32 d;
    QVec n[4];
    QVec m[4];
    QVec a;
    QVec b;

    if (s == NULL) {
        d = D_005EBF10.h1;
    } else if (s->obj->f69 & 8) {
        f32 t = s->f4;
        if (t < 0.0f) {
            f32 tt = t302_total();
            d = func_003055C0(tt + t);
        } else {
            d = t * D_005EBF10.v1;
        }
    } else {
        d = func_003055C0(s->f4);
    }
    vu0ScaleVector(&a, &D_005EBF10.pivot, -1.0f);
    vu0ScaleVector(&b, &D_005EBF10.axis, d);
    vu0Micro40(m, &b);
    vu0TransMatrix(n, (void *)0x70000000, &a);
    vu0MulMatrix(n, m, n);
    vu0TransMatrix(n, n, &D_005EBF10.pivot);
    func_00302350(o, n, f);
}

/* type 0x25's f18 */
//@ func_003057F0 0x3057f0
int func_003057F0(ActSlot *s)
{
    Obj70 *o = s->obj;
    int near = !(o->f69 & 1);
    f32 t;

    if (o->f69 & 8) {
        if (!(s->f4 < D_005EBF10.h1 / D_005EBF10.v1)) {
            func_00304910(s);
            func_003024A0(s->fB);
            return 1;
        }
        if (!(s->f4 < 0.0f)) {
            if (near && func_003025D0(OBJ_POS40(o), 2250.0f)) {
                func_00304880(s, D_00398180);
            } else {
                func_00304910(s);
            }
        }
        return 0;
    }
    t = t302_total();
    if (!(s->f4 < t)) {
        QVec *pos = OBJ_POS40(o);
        s->f4 -= t;
        if (near && func_003025D0(pos, 2250.0f)) {
            int h = func_002EACD0(D_005EBF10.snd0 + 0x700, 0, pos);
            if (h != 0x107) {
                func_002E9E20(h, 270.0f, 600.0f, 2000.0f, 2250.0f, 1.0f);
            }
        }
    }
    return 0;
}

/* type 0x25's f14 */
//@ func_003059A0 0x3059A0
int func_003059A0(Obj70 *o, int st)
{
    ActSlot *s = func_002BA840(o);

    if (s != NULL) {
        func_003024A0(s->fB);
        s->fB = 0xFF;
    }
    switch ((u8)st) {
    case 0:
        if (s != NULL) {
            u8 id = func_00302450();
            f32 t = t302_total();
            s->f4 -= t;
            s->fB = id;
            if (id != 0xFF) {
                T302Snd *p = (T302Snd *)func_003024E0(id);
                p->h = 0x107;
                p->id = D_005EBF10.snd1 + 0x700;
                vu0CopyVector(&p->pos, OBJ_POS40(o));
            }
        }
        return 1;
    case 2:
        func_002BA880(o);
        return 1;
    case 1:
    case 3:
        o->f68 = 10;
        func_002BAB70(0xD, o, st);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00305AE0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00305F50);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00305FA0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00306070);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00306150);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00306270);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00306280);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003062F0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00306540);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003065E0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00306990);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003069D0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00306D20);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00306F50);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307250);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003074B0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307650);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003077F0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307830);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307890);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307A20);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307A50);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307AA0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307B10);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307BD0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307C60);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307DB0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307DD0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307E00);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307E50);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307FB0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00307FD0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308000);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308030);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308160);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308180);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003081B0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003081E0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308250);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308260);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308290);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308390);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308450);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003084C0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308650);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003086D0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003086E0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003086F0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308700);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308760);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308790);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308810);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003088C0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308910);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308A80);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308B40);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308B70);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308B80);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308D80);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00308FE0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309000);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309060);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309080);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003090B0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309110);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309350);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309420);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003094B0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309590);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309830);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003098F0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309960);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309990);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309AD0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309B10);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309B30);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309BF0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309C20);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309DB0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00309F50);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A0A0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A130);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A1D0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A330);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A360);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A390);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A3D0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A3F0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A4C0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A560);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A600);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A7F0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A820);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A890);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A8D0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A950);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030A990);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030AAB0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030AAC0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030AAD0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030AB00);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030AB40);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030AB90);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030ABD0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030AC00);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030AC80);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_0030AFA0);
