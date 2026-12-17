/* tu_00208760: written from scratch in staging (batch 236). The file map's row
   0x208760-0x208B40 (6 functions); boundary: docs/notes/batch236.md, "Unit boundary".

   A stage object's parts drawn in the order of their model ids, each with its own matrix
   turned by pi: func_00208760 sorts the part pointers of an object record (tu_002081B0's
   func_002081F0 / func_002082B0) by model id; func_002087E0 takes the matrices of the
   parts of the object's character (D_00484350[o->f6B], tu_00167600's func_00169370),
   func_00208970 those of a model instance's part records (m + 0x208, 0x70 each; called
   from tu_00196E60's func_00197400). The three 0x20 wrappers have no callers in the code
   (no jal, no table word found).

   No data of its own. */

#include "common.h"
#include "types.h"          /* Obj70, Chara, D_00484350, func_002081F0 / func_002082B0 */
#include "model.h"          /* ModelInst2 */
#include "vu0.h"            /* vu0Micro70, vu0MulMatrix */
#include "tu_00204B00.h"    /* func_002065B0 */

/* ---- types ---- */

/* a part of an object record (tu_002081B0.c's T208Ent): the model id first */
typedef struct {
    u16 id;             /* 0x00 model id */
} T2087Ent;

/* an object record (tu_002081B0.c's T208Rec) */
typedef struct {
    u16 f0;             /* 0x00 */
    u16 f2;             /* 0x02 number of lights */
    u16 f4;             /* 0x04 number of parts */
    u8 pad6[0x30 - 6];
    T2087Ent e[1];      /* 0x30 the parts (0x10 or 0x20 each: func_002082B0) */
} T2087Rec;

typedef struct {
    QVec r[4];
} T2087Mat;

/* a part record of a model instance (ModelInst2 + 0x208 points to an array of them) */
typedef struct {
    u8 pad00[0x20];
    T2087Mat m;         /* 0x20 the part's matrix */
    u8 pad60[0x10];
} T2087Part; /* 0x70 */

/* the model instance as this unit reads it (model.h ModelInst2, 0x220) */
typedef struct {
    u8 pad000[0x1A0];
    T2087Mat m1A0;      /* 0x1A0 the instance's matrix */
    u8 pad1E0[0x208 - 0x1E0];
    T2087Part *f208;    /* 0x208 the part records */
} T2087Mi;

/* ---- other units' functions ---- */

void *func_00169370(Chara *c, u8 k);        /* tu_00167600 (asm): the matrix of c's part k */

/* ---- this unit's functions ---- */

static void func_00208760(int n, T2087Ent **p);
static void func_002087E0(Obj70 *o, f32 f);
void func_00208970(Obj70 *o, ModelInst2 *m);

/* insertion sort of n part pointers by model id */
//@ func_00208760 0x208760
static void func_00208760(int n, T2087Ent **p)
{
    int i;
    int j;
    T2087Ent *e;
    for (i = 1; i < n; i++) {
        e = p[i];
        for (j = i - 1; j >= 0; j--) {
            p[j + 1] = p[j];
            if (p[j]->id <= e->id) {
                break;
            }
        }
        p[j + 1] = e;
    }
}

/* the parts of object o drawn with the matrices of its character's parts */
//@ func_002087E0 0x2087e0
static void func_002087E0(Obj70 *o, f32 f)
{
    Chara *c;
    T2087Rec *r;
    u32 n;
    T2087Ent *e;
    u32 i;
    T2087Mat m;
    T2087Ent *list[16];
    c = &D_00484350[o->f6B];
    if (!c->f11C) {
        return;
    }
    r = func_002081F0(o->f54);
    n = r->f4;
    e = r->e;
    i = 0;
    while (i < n) {
        list[i] = e;
        i++;
        e = (T2087Ent *)func_002082B0(&e->id);
    }
    func_00208760(n, list);
    i = 0;
    while (i < n) {
        vu0Micro70(&m, func_00169370(c, i), 3.1415927f);
        vu0MulMatrix(&m, c, &m);
        func_002065B0(o, list[i]->id, &m, f);
        i++;
    }
}

/* the parts of object o drawn with the part matrices of model instance mi */
//@ func_00208970 0x208970
void func_00208970(Obj70 *o, ModelInst2 *mi)
{
    T2087Mi *v;
    T2087Rec *r;
    u32 n;
    T2087Ent *e;
    T2087Part *p;
    u32 i;
    T2087Mat m;
    T2087Ent *list[16];
    v = (T2087Mi *)mi;
    r = func_002081F0(o->f54);
    n = r->f4;
    e = r->e;
    i = 0;
    while (i < n) {
        list[i] = e;
        i++;
        e = (T2087Ent *)func_002082B0(&e->id);
    }
    func_00208760(n, list);
    p = v->f208;
    i = 0;
    while (i < n) {
        vu0Micro70(&m, &p->m, 3.1415927f);
        vu0MulMatrix(&m, &v->m1A0, &m);
        func_002065B0(o, list[i]->id, &m, 1.0f);
        i++;
        p++;
    }
}

//@ func_00208AE0 0x208ae0
void func_00208AE0(Obj70 *o, f32 f)
{
    func_002087E0(o, f);
}

//@ func_00208B00 0x208b00
void func_00208B00(Obj70 *o, f32 f)
{
    func_002087E0(o, f);
}

//@ func_00208B20 0x208b20
void func_00208B20(Obj70 *o, f32 f)
{
    func_002087E0(o, f);
}
