/* tu_00300360 group B: 0x309350-0x30B0B0 (42 functions: 39 match, 3 parked - their
   placeholders below, attempts in staging/nonmatching/tu_00300360/). Staging file (batch 114).
   The unit tu_00300360 (0x300360-0x30B0B0, one source file, batch 107) is in the build as
   src/tu_00300360.c; its C runs to 0x309350 since batch 111. This file is the last part of it
   and goes in place of the INCLUDE_ASM lines of 0x309350-0x30AFA0 at the promotion
   (docs/notes/batch114.md, promotion list). Types, data and helpers marked "from
   src/tu_00300360.c" are copies of the unit's own (the promotion drops them); func_00300360 is a
   static C copy of the unit's static function.
   Stage-object action types of ObjAction.c's type table D_0038DDC0 (rows of 0x30: f00 init
   (data, size), f08 / f0C (i, p, st), f14 iterator (p, fn, arg), f18 step (slot), f1C (object,
   st), f20 / f24 save / restore):
   - types 6 / 7 (rows 0x38DEE0 / 0x38DF10): cell kind switches (D_0039C798[2], one kind per
     mode; StgAmbient's slots through the .data lists D_0036DF80): f1C func_00309B30, f00
     func_00309BF0, f14 func_00309C20, f0C func_00309F50, f20 func_0030A130, f24 func_0030A1D0;
   - type 9 (row 0x38DF70): f1C func_00309830 (half the time func_00309990);
   - type 10 (row 0x38DFA0): f00 func_00309960 (D_005E8150, read by ObjAction through
     func_00309B10), f18 func_00309AD0, f1C func_00309990 (also type 28's); func_003098F0 is
     entry 3 of the .data draw table D_0036DFA0;
   - type 22 (row 0x38E1E0): objects thrown along a parabola at a stage time (D_005E8200 rows,
     D_005E8180 states, count D_0039C79C): f00 func_00309350, f08 func_003094B0, f18
     func_00309590;
   - type 26 (row 0x38E2A0): one counter slot (D_0039C790, free list D_0039C788): func_0030A330
     (ObjAction's reset), f08 func_0030A4C0, f0C func_0030A560, f14 func_0030A3F0, f1C
     func_0030A600, f20 func_0030A7F0, f24 func_0030A820;
   - type 27 (row 0x38E2D0): slot id lists D_005E8110: f00 func_0030A890, f08 func_0030A8D0;
   - type 28 (row 0x38E300): object bit rows D_005E8010 (rows 0 / 1 for ObjAction through
     func_0030AAB0 / func_0030AAC0): f00 func_0030A950, f14 func_0030A990, f1C func_00309990;
   - type 29 (row 0x38E330): effects spawned at an object (16 records D_005E7BD0, active list
     D_0039C770, free list D_0039C774, parameters D_005E7FD0): func_0030AB40 (ObjAction's
     reset), func_0030AB90 (ObjAction), f00 func_0030ABD0, f0C func_0030AC00, f18
     func_0030AC80, f1C func_0030AFA0 (type 21's spawner group D_0036DEB0; f08 is type 21's
     func_00309060). */

#include "common.h"
#include "types.h"          /* Obj70, GameState, QVec */
#include "vu0.h"
#include "macros.h"         /* SPR, MIN */
#include "MotionManager.h"  /* Eff */
#include "ObjAction.h"      /* func_002BB340 */

/* ---- types ---- */

/* from src/tu_00300360.c: ObjAction.c's running action slot (0x0C bytes, D_005C4820[50]) */
typedef struct {
    Obj70 *obj;         /* 0x00 */
    f32 f4;             /* 0x04 timer */
    u8 f8;              /* 0x08 action type, 0x1E = free */
    u8 f9;              /* 0x09 state 0..3 */
    u8 fA;              /* 0x0A sound slot / event index, 0xFF = none */
    u8 fB;              /* 0x0B */
} ActSlot;

/* from src/tu_00300360.c: a row of a spawner group (0x30) */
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

/* from src/tu_00300360.c: a spawner group (0xD0) */
typedef struct {
    void (*fn)(u8 *row, ActSlot *s);    /* 0x00 */
    u8 f04;             /* 0x04 action type */
    u8 f05;             /* 0x05 current row */
    u8 pad06[0xA];
    T302Rec rec[4];     /* 0x10 */
} T302Grp; /* 0xD0 */

/* from src/tu_00300360.c: func_002081F0's record (types.h Rec2081F0 with the word at 0x2) */
typedef struct {
    u16 f0;
    u16 f2;             /* 0x2 count of func_002F50B0 ids */
    u16 f4;             /* 0x4 number of entries */
    u8 pad6[0x30 - 6];
    u16 e[1];           /* 0x30 first entry */
} T302Hdr;

/* (new) an effect.c record as func_001CEB30 / func_001CECA0 return it (0x120; tu_00257480.c's
   HxFx, StgAmbient.c's AmbFx) */
typedef struct {
    u8 pad00[0x38];
    u32 f38;            /* 0x38 flags, 8 = end */
} T309Fx;

/* (new) a row of action type 22's stage table (D_005E8200[4], 0x40; func_00309350 takes the
   stage's rows): at time t an object is thrown so that it lands at pos after len */
typedef struct {
    int stage;          /* 0x00 */
    int fx0;            /* 0x04 effect id (+ 0xE2) while it flies */
    int fx1;            /* 0x08 second effect (+ 0xE2) */
    int fx2;            /* 0x0C effect (+ 0xE2) where it lands */
    f32 t;              /* 0x10 start time */
    f32 len;            /* 0x14 flight time */
    f32 k;              /* 0x18 speed along dir */
    f32 a;              /* 0x1C fall acceleration */
    QVec pos;           /* 0x20 landing point */
    QVec dir;           /* 0x30 */
} T309Row;

/* (new) the flying object of a type 22 row (D_005E8180[4], 0x20) */
typedef struct {
    f32 v;              /* 0x00 step along dir */
    f32 vy;             /* 0x04 vertical speed */
    T309Fx *fx0;        /* 0x08 */
    T309Fx *fx1;        /* 0x0C */
    QVec pos;           /* 0x10 */
} T309Obj;

/* (new) type 26's counter slot (D_0039C790[1], 8 bytes; free list D_0039C788) */
typedef struct T30ASlot {
    u8 id;                  /* 0x0 the entry's byte 0 */
    u8 n;                   /* 0x1 count */
    u8 m;                   /* 0x2 */
    u8 pad3;
    struct T30ASlot *next;  /* 0x4 free list */
} T30ASlot;

/* (new) an effect record of action type 29 (D_005E7BD0[16], 0x40; lists D_0039C770 /
   D_0039C774) */
typedef struct T30BRec {
    struct T30BRec *next;   /* 0x00 */
    T309Fx *fx;             /* 0x04 */
    f32 t;                  /* 0x08 time left */
    u8 pad0C[4];
    QVec pos;               /* 0x10 */
    QVec v;                 /* 0x20 step per frame */
    QVec f30;               /* 0x30 */
} T30BRec;

/* (new) the parameter block of action type 29 (D_005E7FD0, 0x40; func_0030ABD0 copies it) */
typedef struct {
    int fx;             /* 0x00 effect id (+ 0x112) */
    f32 t;              /* 0x04 life time */
    f32 w0, w1;         /* 0x08 random wait range between two spawns */
    QVec lo;            /* 0x10 the velocity box */
    QVec hi;            /* 0x20 */
    QVec f30;           /* 0x30 */
} T30BPar;

/* ---- data ---- */

/* from src/tu_00300360.c */
extern int D_0036E760[];            /* .data (tu_0024EDC0, tu_00309960) */
extern T302Grp D_0036DEB0;          /* .data type 21's spawner group (fn func_00309110) */
/* 0x309350-0x30B0B0 */
extern u32 D_0039C79C;              /* .sbss type 22: rows of D_005E8200 */
extern T309Row D_005E8200[4];       /* .bss */
extern T309Obj D_005E8180[4];       /* .bss */
extern u8 D_005E8150[0x30];         /* .bss type 10 (func_00309B10) */
extern u8 D_0039C798[2];            /* .sbss type 7: the cell kind, [0] 1 player / [1] 2 */
extern int *D_0036DF80[8];          /* .data type 7: StgAmbient slot lists (end >= 0x1E) */
extern u8 D_0058E1A0[];             /* .bss StgAmbient.c's slot "on" bytes */
extern T30ASlot *D_0039C788;        /* .sbss type 26: free slots */
extern T30ASlot D_0039C790[1];      /* .sbss type 26: the slot */
extern u8 D_005E8110[8][8];         /* .bss type 27: slot ids per entry (0xFF ends) */
extern u32 D_0039C784;              /* .sbss type 28: rows of D_005E8010 */
extern u8 D_005E8010[8][32];        /* .bss type 28: object bits per row */
extern T30BRec *D_0039C770;         /* .sbss type 29: active records */
extern T30BRec *D_0039C774;         /* .sbss type 29: free records */
extern f32 D_0039C778;              /* .sbss type 29: wait before the next spawn */
extern Obj70 *D_0039C780;           /* .sbss type 29: the object to spawn at */
extern T30BRec D_005E7BD0[16];      /* .bss */
extern T30BPar D_005E7FD0;          /* .bss */
extern void (*D_0036DFA0[])(Obj70 *o, f32 f);   /* .data draw table (tu_00196E60, tu_00204B00) */

/* ---- functions of other units ---- */

void func_002084D0(Obj70 *o, f32 f);
void func_002F5020(u32 k, int mode);        /* tu_002F3C20 (asm; switch on (u8)mode) */
void func_002F5340(u32 k);                  /* tu_002F3C20 (asm) */
int func_00194CC0(int i, int x, int z);     /* Stage.c */
void func_00220B60(int i);                  /* StgAmbient.c */
void func_00220C90(int i);                  /* StgAmbient.c */
void func_00220D10(int i);                  /* StgAmbient.c */
void func_0024EC30(Obj70 *o);               /* tu_0024E5C0 (asm) */
void func_002504A0(Obj70 *o);               /* tu_0024EDC0 (asm) */
void func_002504C0(Obj70 *o);               /* tu_0024EDC0 (asm) */
/* ObjAction.c */
ActSlot *func_002BA7D0(int i);
void func_002BA7F0(int i);
ActSlot *func_002BAAA0(int i, int a1);
ActSlot *func_002BA840(Obj70 *o);
void func_002BA880(Obj70 *o);
void func_002BA910(Obj70 *o, int a1);
ActSlot *func_002BAB70(int a0, Obj70 *o, int a2);
f32 func_002BB490(void);
/* effect.c, declared here instead of through effect.h: the third parameter is a pointer (the
   effect's direction, tu_00257480.c's fF8 is a QVec *). With effect.h's `int b` the cast
   argument (int)&r->dir is kept across the call in a saved register (func_00309590 63%). */
int func_001CEB30(int id, void *a, void *b, int c);
int func_001CECA0(int id, void *a, void *b, int c);
int func_001CE7B0(int p, QVec *pos, QVec *dir, int x);

/* this unit */
int func_00309990(Obj70 *o, int st);

/* ---- helpers ---- */

/* from src/tu_00300360.c */
#define OBJ_POS(o) ((QVec *)((u8 *)(o) + 0x30))

/* from src/tu_00300360.c: ObjAction.c's act_on: 1 for state 0 / 2 */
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

/* from src/tu_00300360.c: the stage's random generator (SPR 0x15C) */
static inline u32 t302_rand(void)
{
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* from src/tu_00300360.c: the stage word (the != 2 arm first, as MiniMap.c mn_dd) */
static inline int t302_stage(void)
{
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004DEAB0.f432C[D_004E2FA8[0] % 5];
}

/* from src/tu_00300360.c: random in lo..hi (static: the unit's callers keep their argument
   registers across it) */
//@ func_00300360 0x300360
static f32 func_00300360(f32 lo, f32 hi)
{
    return lo + (hi - lo) * (f32)t302_rand() / 65535.0f;
}

/* the object's cell kind (func_002081B0 key 7): 0 = none (0x28), else k - 1 */
static inline int t309_cell(Obj70 *o)
{
    u8 k = func_002081B0(o->f54, 7);

    if (k == 0) {
        return 0x28;
    }
    return k - 1;
}

/* StgAmbient's slot k is on (slots 0..9) */
static inline u8 t309_amb(int k)
{
    u8 v = 0;

    if (k < 10) {
        v = D_0058E1A0[k];
    }
    return v;
}

/* ---- functions ---- */

/* ==== action type 22: thrown objects (D_005E8200 / D_005E8180) ==== */

/* the type's f00: the rows of this stage */
//@ func_00309350 0x309350
void func_00309350(T309Row *data, u32 size)
{
    T309Row *d = D_005E8200;
    u32 n = size / 64;

    D_0039C79C = 0;
    while (n--) {
        if (data->stage == t302_stage()) {
            func_00118E30(d, data, 0x40);
            d++;
            D_0039C79C++;
        }
        data++;
    }
}

/* end the effects of the rows flying at the slot's time */
//@ func_00309420 0x309420
static void func_00309420(ActSlot *s)
{
    u32 n = D_0039C79C;
    u32 i;

    for (i = 0; i < n; i++) {
        T309Row *r = &D_005E8200[i];
        T309Obj *b = &D_005E8180[i];
        f32 t = r->t;
        f32 e = t + r->len;
        if (t < s->f4 && s->f4 <= e) {
            if (b->fx0 != NULL) {
                b->fx0->f38 |= 8;
            }
            if (b->fx1 != NULL) {
                b->fx1->f38 |= 8;
            }
        }
    }
}

/* the type's f08 */
//@ func_003094B0 0x3094B0
int func_003094B0(int i, u8 *p, int st)
{
    ActSlot *s = func_002BA7D0(i);

    if (act_on(st)) {
        if (s == NULL) {
            if (D_0039C79C != 0) {
                return func_002BAAA0(i, st) != 0;
            }
            return 0;
        }
        func_00309420(s);
        s->f4 = 0.0f;
        return 1;
    }
    if (s != NULL) {
        func_00309420(s);
        func_002BA7F0(i);
    }
    return 1;
}

/* the type's f18: start, move and land the rows' objects */
//@ func_00309590 0x309590
int func_00309590(ActSlot *s)
{
    int ret = 1;
    f32 dt = func_002BB490();
    f32 t = s->f4;
    u32 n = D_0039C79C;
    f32 t0 = t - dt;
    u32 i;

    if (D_004E2F70[0] & 0x100000) {
        SPR(int, 0xD60) = 11;
    } else {
        return ret;
    }
    for (i = 0; i < n; i++) {
        T309Row *r = &D_005E8200[i];
        T309Obj *b = &D_005E8180[i];
        f32 a = r->t;
        f32 e = a + r->len;
        QVec w;
        QVec v;

        if (t0 <= a && a < t) {
            f32 len = r->len;
            vu0ScaleVectorXYZ(&w, &r->dir, r->k * len);
            vu0SubVector(&b->pos, &r->pos, &w);
            b->pos.y -= r->a * (0.5f * len * len);
            b->v = r->k * dt;
            b->vy = 0.0f;
            b->fx0 = (T309Fx *)func_001CECA0(r->fx0 + 0xE2, &b->pos, &r->dir, 1);
            b->fx1 = (T309Fx *)func_001CECA0(r->fx1 + 0xE2, &b->pos, &r->dir, 0x2001);
        }
        if (t0 <= e && e < t) {
            if (b->fx0 != NULL) {
                b->fx0->f38 |= 8;
            }
            if (b->fx1 != NULL) {
                b->fx1->f38 |= 8;
            }
            func_001CE7B0(r->fx2 + 0xE2, &r->pos, NULL, 0);
        }
        if (t <= e) {
            ret = 0;
            if (!(t0 <= a)) {
                vu0ScaleVectorXYZ(&v, &r->dir, b->v);
                b->vy += r->a * dt;
                v.y += b->vy * dt;
                vu0AddVector(&b->pos, &b->pos, &v);
            }
        }
    }
    return ret;
}

/* ==== action type 9 ==== */

/* the type's f1C: half the time func_00309990 in state 0 / 2 */
//@ func_00309830 0x309830
int func_00309830(Obj70 *o, int st)
{
    if (act_on(st)) {
        if (t302_rand() % 100 < 50) {
            func_00309990(o, st);
        }
        return 1;
    }
    func_00309990(o, st);
    return 0;
}

/* ==== action type 10 ==== */

/* entry 3 of the .data draw table D_0036DFA0: fade with the slot's timer */
//@ func_003098F0 0x3098F0
void func_003098F0(Obj70 *o, f32 f)
{
    ActSlot *s = func_002BA840(o);

    if (s == NULL) {
        o->f68 = 0;
    } else if (s->f4 < 1.0f) {
        f *= s->f4;
    }
    func_002084D0(o, f);
}

/* the type's f00 */
//@ func_00309960 0x309960
void func_00309960(u8 *data, u32 size)
{
    func_00118E30(D_005E8150, data, 0x30);
}

/* the type's f1C (types 10 and 28) */
//@ func_00309990 0x309990
int func_00309990(Obj70 *o, int st)
{
    if (D_0036DFA0[o->f68] == func_003098F0) {
        func_002BA880(o);
    }
    switch ((u8)st) {
    case 0:
        if (D_0036E760[func_002081B0(o->f54, 11)] & 0x200) {
            func_002504A0(o);
        } else {
            func_002504C0(o);
        }
    case 2:
        o->f69 |= 1;
        func_002BA910(o, 0);
        return 1;
    case 1:
        if (func_002BAB70(10, o, st) != NULL) {
            o->f68 = 3;
        }
    case 3:
        o->f69 &= ~1;
        func_002BA910(o, 1);
        func_0024EC30(o);
        return 1;
    }
    return 0;
}

/* the type's f18 */
//@ func_00309AD0 0x309AD0
int func_00309AD0(ActSlot *s)
{
    if (!(s->f4 < 1.0f)) {
        s->obj->f68 = 0;
        return 1;
    }
    return 0;
}

/* ObjAction 0x2BA400 */
//@ func_00309B10 0x309B10
u8 func_00309B10(int i)
{
    return D_005E8150[i];
}

/* ==== action types 6 / 7: cell kind switches ==== */

/* the f1C of types 6 / 7 (and of tu_00300360 0x304BE0 / 0x3090B0): the object's ids */
//@ func_00309B30 0x309B30
int func_00309B30(Obj70 *o, int st)
{
    T302Hdr *h = func_002081F0(o->f54);
    u32 k = o->f5A;
    u32 i;

    if (k < 0xFF) {
        for (i = 0; i < h->f2; i++) {
            u32 j = k + i;
            if ((u8)st == 3) {
                func_002F5340(j);
            }
            func_002F5020(j, st);
        }
        return 1;
    }
    return 0;
}

/* type 7's f00 */
//@ func_00309BF0 0x309BF0
void func_00309BF0(u8 *data, u32 size)
{
    func_00118E30(D_0039C798, data, 2);
}

/* func_00309C20: asm -- PARKED 99.0% (type 7's f14; staging/nonmatching/tu_00300360/) */

/* switch the objects of kind D_0039C798[a] / [b] on a cell of id id */
//@ func_00309DB0 0x309DB0
static void func_00309DB0(int id, int a, int b)
{
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i = 0;
    u32 n = func_00196F70();

    for (; i < n; i++, o++) {
        int c = t309_cell(o);
        int found = 0;
        int same = D_0039C798[b] == c;
        int x;
        int z;

        if (D_0039C798[a] == c || same) {
            u8 *bx = &o->f6C;

            for (z = bx[1]; z <= bx[3] && !found; z++) {
                for (x = bx[0]; x <= bx[2] && !found; x++) {
                    if (id == func_00194CC0(o->pad60, x, z)) {
                        found = 1;
                    }
                }
            }
        }
        if (found) {
            func_00309B30(o, (u8)(same ? 2 : 3));
        }
    }
}

/* type 7's f0C: StgAmbient's slots of the entry on / off */
//@ func_00309F50 0x309F50
int func_00309F50(int i, u8 *p, u8 st)
{
    int *r = D_0036DF80[p[0]];
    int *q;

    if (r == NULL) {
        return 0;
    }
    for (q = r; *q < 0x1E; q++) {
        switch (st) {
        case 0:
            if (!t309_amb(*q)) {
                func_00220B60(*q);
            }
            break;
        case 2:
            if (!t309_amb(*q)) {
                func_00220C90(*q);
            }
            break;
        case 1:
        case 3:
            if (t309_amb(*q)) {
                func_00220D10(*q);
            }
            break;
        }
    }
    return 1;
}

/* the state of entry k's slots: 2 all on, 3 not */
//@ func_0030A0A0 0x30A0A0
static u8 func_0030A0A0(int k)
{
    int *p = D_0036DF80[k];
    int *q;
    if (p == NULL) return 3;
    for (q = p; *q < 0x1E; q++) { if (!t309_amb(q[0])) return 3; }
    return 2;
}

/* type 7's f20 */
//@ func_0030A130 0x30A130
u8 func_0030A130(int i, u8 *p)
{
    u8 k = p[0];
    u8 st = func_0030A0A0(k);

    if (act_on(st) && (D_004E2F70[0] & 0x100000)) {
        func_00309DB0(k, 0, 1);
    }
    return st;
}

/* type 7's f24 */
//@ func_0030A1D0 0x30A1D0
void func_0030A1D0(int i, u8 *p, int v)
{
    u8 k = p[0];
    u8 cur = func_0030A0A0(k);

    if (act_on(v)) {
        if (!act_on(cur)) {
            func_002BB340(i, v);
        }
        if (D_004E2F70[0] & 0x100000) {
            func_00309DB0(k, 1, 0);
        }
    } else if (act_on(cur)) {
        func_002BB340(i, v);
    }
}

/* ==== action type 26: a counter slot (D_0039C790) ==== */

/* ObjAction's reset */
//@ func_0030A330 0x30A330
void func_0030A330(void)
{
    func_00118BC0(D_0039C790, sizeof(D_0039C790));
    D_0039C788 = D_0039C790;
    D_0039C788->next = NULL;
}

//@ func_0030A360 0x30A360
static T30ASlot *func_0030A360(int id)
{
    T30ASlot *e = D_0039C788;

    if (e == NULL) {
        return NULL;
    }
    D_0039C788 = e->next;
    e->id = id;
    e->n = 0;
    return e;
}

//@ func_0030A390 0x30A390
static T30ASlot *func_0030A390(int id)
{
    T30ASlot *e = D_0039C790;
    int n = 1;

    while (n--) {
        if (e->id == id) {
            return e;
        }
    }
    return NULL;
}

//@ func_0030A3D0 0x30A3D0
static void func_0030A3D0(T30ASlot *e)
{
    if (e != NULL) {
        e->id = 0;
        e->next = D_0039C788;
        D_0039C788 = e;
    }
}

/* the type's f14: how many objects with byte p[0] (key 10) fn accepts */
//@ func_0030A3F0 0x30A3F0
int func_0030A3F0(u8 *p, int (*fn)(u32, void *), void *arg)
{
    int cnt = 0;
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i = 0;
    u32 n = func_00196F70();

    for (; i < n; i++, o++) {
        u8 c = func_002081B0(o->f54, 10);

        if (c == p[0]) {
            if (fn(i, arg)) {
                cnt++;
            }
        }
    }
    return cnt;
}

/* the type's f08 */
//@ func_0030A4C0 0x30A4C0
int func_0030A4C0(int i, u8 *p, u8 st)
{
    T30ASlot *e = func_0030A390(p[0]);

    if (act_on(st)) {
        if (e == NULL) {
            e = func_0030A360(p[0]);
        }
    } else if (e != NULL) {
        e->m = 0;
    }
    return e != NULL;
}

/* the type's f0C */
//@ func_0030A560 0x30A560
int func_0030A560(int i, u8 *p, u8 st)
{
    T30ASlot *e = func_0030A390(p[0]);

    if (e->n == 0) {
        func_0030A3D0(e);
        e = NULL;
    }
    if (act_on(st)) {
        return e != NULL;
    }
    return e == NULL;
}

/* a random number below n */
static inline u32 t30a_rnd(int n)
{
    if (n != 0) {
        return t302_rand() % n;
    }
    return 0;
}

/* the type's f1C */
//@ func_0030A600 0x30A600
int func_0030A600(Obj70 *o, int st)
{
    T30ASlot *e = func_0030A390(func_002081B0(o->f54, 10));
    int d;

    if (act_on(st)) {
        if (o->f69 & 1) {
            return 0;
        }
    } else if (!(o->f69 & 1)) {
        return 0;
    }
    switch ((u8)st) {
    case 0:
    case 2:
        if (func_00309990(o, 2)) {
            e->n++;
            return 1;
        }
        return 0;
    case 1:
        d = e->n - e->m;
        if (d < 0) {
            return 0;
        }
        if (d == 0) {
            return 0;
        }
        if (t30a_rnd(d) != 0) {
            e->m++;
            return 0;
        }
    case 3:
        if (func_00309990(o, 3)) {
            e->n--;
            e->m = e->n;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* the type's f20 */
//@ func_0030A7F0 0x30A7F0
u8 func_0030A7F0(int i, u8 *p)
{
    T30ASlot *e = func_0030A390(p[0]);

    if (e == NULL) {
        return 0;
    }
    return e->n;
}

/* the type's f24 */
//@ func_0030A820 0x30A820
void func_0030A820(int i, u8 *p, u8 v)
{
    T30ASlot *e = func_0030A390(p[0]);

    if (v == 0) {
        if (e != NULL) {
            func_0030A3D0(e);
        }
    } else {
        if (e == NULL) {
            e = func_0030A360(p[0]);
        }
        if (e != NULL) {
            e->n = v;
        }
    }
}

/* ==== action type 27: slot id lists (D_005E8110) ==== */

/* the type's f00 */
//@ func_0030A890 0x30A890
void func_0030A890(u8 *data, u32 size)
{
    func_00118E30(D_005E8110, data, MIN(size, 0x40));
}

/* the type's f08: pass st to the entry's slots */
//@ func_0030A8D0 0x30A8D0
int func_0030A8D0(int i, u8 *p, int st)
{
    u8 *ids = D_005E8110[p[0]];
    u32 k;

    for (k = 0; k < 8; k++) {
        if (ids[k] == 0xFF) {
            break;
        }
        func_002BB340(ids[k], st);
    }
    return 1;
}

/* ==== action type 28: object bit rows (D_005E8010) ==== */

/* the type's f00 */
//@ func_0030A950 0x30A950
void func_0030A950(u8 *data, u32 size)
{
    D_0039C784 = size / 32;
    func_00118E30(D_005E8010, data, size);
}

/* func_0030A990: asm -- PARKED 98.6% (type 28's f14; staging/nonmatching/tu_00300360/) */

/* ObjAction 0x2BB7F0 */
//@ func_0030AAB0 0x30AAB0
u8 *func_0030AAB0(void)
{
    return D_005E8010[0];
}

/* ObjAction 0x2BB7F0 */
//@ func_0030AAC0 0x30AAC0
u8 *func_0030AAC0(void)
{
    return D_005E8010[1];
}

/* ==== action type 29: effects spawned at an object (D_005E7BD0) ==== */

//@ func_0030AAD0 0x30AAD0
static T30BRec *func_0030AAD0(void)
{
    T30BRec *r = D_0039C774;

    if (r != NULL) {
        D_0039C774 = r->next;
        r->next = D_0039C770;
        D_0039C770 = r;
    }
    return r;
}

//@ func_0030AB00 0x30AB00
static void func_0030AB00(T30BRec **pp)
{
    T30BRec *r = *pp;

    if (r != NULL) {
        if (r->fx != NULL) {
            r->fx->f38 |= 8;
        }
        *pp = r->next;
        r->next = D_0039C774;
        D_0039C774 = r;
    }
}

/* ObjAction's reset */
//@ func_0030AB40 0x30AB40
void func_0030AB40(void)
{
    T30BRec *r = D_005E7BD0;
    int n = 16;

    D_0039C780 = NULL;
    D_0039C778 = 0.0f;
    D_0039C774 = r;
    D_0039C770 = NULL;
    while (--n) {
        r->next = r + 1;
        r = r + 1;
    }
    r->next = NULL;
}

/* ObjAction 0x2BB610: end every record */
//@ func_0030AB90 0x30AB90
void func_0030AB90(void)
{
    while (D_0039C770 != NULL) {
        func_0030AB00(&D_0039C770);
    }
}

/* the type's f00 */
//@ func_0030ABD0 0x30ABD0
void func_0030ABD0(u8 *data, u32 size)
{
    func_00118E30(&D_005E7FD0, data, 0x40);
}

/* the type's f0C */
//@ func_0030AC00 0x30AC00
int func_0030AC00(int i, u8 *p, int st)
{
    switch ((u8)st) {
    case 0:
    case 2:
        return func_002BAAA0(i, st) != 0;
    case 3:
        func_0030AB90();
        func_002BA7F0(i);
    case 1:
        return 1;
    }
    return 0;
}

/* the type's f18: move the records, spawn the next one at the object */
//@ func_0030AC80 0x30AC80
int func_0030AC80(ActSlot *s)
{
    f32 dt = func_002BB490();
    T30BRec **pp;
    T30BRec *r;
    QVec d;
    QVec v;

    if (D_004E2F70[0] & 0x100000) {
        SPR(int, 0xD60) = 11;
    } else {
        return 1;
    }
    for (pp = &D_0039C770; (r = *pp) != NULL;) {
        if (r->t <= 0.0f || r->fx == NULL) {
            func_0030AB00(pp);
        } else {
            r->t -= dt;
            vu0AddVector(&r->pos, &r->pos, &r->v);
            pp = &r->next;
        }
    }
    if (D_0039C780 != NULL && !(s->f4 < D_0039C778)) {
        r = func_0030AAD0();
        if (r != NULL) {
            vu0CopyVector(&r->pos, OBJ_POS(D_0039C780));
            vu0SubVector(&d, &D_005E7FD0.hi, &D_005E7FD0.lo);
            d.x = d.x * (f32)t302_rand() / 65535.0f;
            d.y = d.y * (f32)t302_rand() / 65535.0f;
            d.z = d.z * (f32)t302_rand() / 65535.0f;
            vu0AddVector(&v, &d, &D_005E7FD0.lo);
            vu0ScaleVector(&r->v, &v, dt);
            vu0CopyVector(&r->f30, &D_005E7FD0.f30);
            r->fx = (T309Fx *)func_001CEB30(D_005E7FD0.fx + 0x112, &r->pos, &r->f30, 0);
            r->t = D_005E7FD0.t;
            D_0039C778 = func_00300360(D_005E7FD0.w0, D_005E7FD0.w1);
            s->f4 = 0.0f;
        }
    }
    return 0;
}

/* func_0030AFA0: asm -- PARKED 97.0% (type 29's f1C; staging/nonmatching/tu_00300360/) */
