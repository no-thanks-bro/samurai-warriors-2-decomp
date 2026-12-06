/* tu_00302200 -- the front of the unit: 0x302200-0x304880 (45 functions). Staging file (batch 104).
   The back (0x304880-0x305AE0) is in the build as src/tu_00302200.c (batch 101 merged the map's
   tu_00302200 / tu_00304700 / tu_00304880); this file is that file's first part and goes in front
   of its functions at the promotion (docs/notes/batch104.md, promotion list).
   Stage-object action handlers called through ObjAction.c's type table D_0038DDC0 (types 0, 1, 2,
   4: init / f14 iterator func_003022A0 / f18 / f1C) and helpers for the other action units
   (tu_00305AE0, tu_00307DB0, tu_00307DD0, tu_00308FE0, tu_00309000):
   - the 32 sound slots D_005EC090 (T302Snd, 0x20; free list D_0039C7C4): init func_00302410
     (ObjAction), alloc func_00302450, free func_003024A0, by id func_003024E0;
   - the camera tests func_00302500 (box) / func_003025D0 (distance), the object sound
     func_003026B0;
   - the four "move" action types with a 0x30-byte parameter block each (T302Par: D_005EBF50,
     D_005EBFC0, D_005EBFF0, D_005EC020; one wrapper family per block, the D_005EBF50 one is in
     the back of the file);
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

/* from src/tu_00302200.c (func_00304AB0's loop counter and camera flag view) */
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
    u8 pad08[8];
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

/* ---- data ---- */

extern u8 D_005EC090[];             /* .bss T302Snd[32] (src/tu_00302200.c's declaration) */
extern T302Snd *D_0039C7C4;         /* .sbss free sound slots */
extern int D_0039C7C0;              /* .sbss rows of D_005EC050 */
extern T302Ev *D_0039C7C8;          /* .sbss free events */
extern T302Ev D_005EC490[16];       /* .bss */
extern u8 D_005EC050[];             /* .bss 0x40: 0x20-byte rows of action type 0 */
extern T302Par D_005EBFC0;          /* .bss */
extern T302Par D_005EBFF0;          /* .bss */
extern T302Par D_005EC020;          /* .bss */
extern const f32 D_00398170[];      /* .rodata {-1.0f, 1.0f} (func_00303E20 only) */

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
void func_003008A0(QVec *d, QVec *v);       /* tu_00300360 (asm) */
void func_00300590(void *m, QVec *v);       /* tu_00300360 (asm); tu_00300B80.c: (Mat *, Vec *) */
f32 func_00300360(f32 lo, f32 hi);          /* tu_00300360 (asm): random in lo..hi */
/* ObjAction.c */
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

/* func_003037D0: asm -- PARKED 98.2% (one unfolded stack offset in a vu0CopyVector operand), staging/nonmatching/tu_00302200/func_003037D0.c */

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
