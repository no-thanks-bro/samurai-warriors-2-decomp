/* tu_0024EDC0: staging file (batch 146), written from scratch. The file map's row is
   0x24EDC0-0x250F30 (48 functions); this file is 0x24E980-0x250FD0 (56 functions): the last
   five functions of tu_0024E5C0's row (0x24E980-0x24EDC0, the task pool) and the whole row
   tu_00250F30 (0x250F30-0x250FD0) belong to it (notes: docs/notes/batch146.md, "Unit
   boundary").

   The stage objects' tasks and hit points. A task (T24Task, 0x20) runs a class (T24Class:
   init / free / update / draw ... functions; the classes of tu_00332E20 and three of this
   file) for an object (types.h's Obj70); the tasks come from a pool (T24Pool: free list, two
   lists a / b, 200 tasks), D_0039C6B4 points at the pool in use (D_005A02E0's, or D_0059E9C0's
   while ObjAction.c swaps it in). func_0024EB50 starts a task, func_00250690 updates every
   task, func_00250BF0 / func_00250C90 / func_00250D20 draw them. An object gets a slot in
   the hit tables when it is registered (func_0024EF60): its hit points (u16 hp[slot]), 32
   two-bit part states (8 bytes per slot) and per frame and side one "hit" bit. func_00250970
   applies a hit: damage through the per-weapon table D_0036C390, the break (func_00250520 /
   func_002500A0) when the hit points are used up.

   Data of this file (all extern):
     .data   0x36C390            the damage functions (D_0036C390[8])
     .rodata 0x389CB0..0x389D10  three class tables (D_00389CB0, D_00389CD0, D_00389CF0)
     .sbss   0x39C6A8..0x39C6BC  D_0039C6A8[5] timers, D_0039C6B0 their count, D_0039C6B4
                                 the pool in use, D_0039C6B8 the free list of T24Rec
     .bss    0x59E9C0..0x5A2210  the second pool D_0059E9C0, the main block D_005A02E0
                                 (T24Main, 0x1B30), the T24Rec records D_005A1E10[0x80] */

#include "common.h"
#include "macros.h"         /* SPR */
#define func_002081F0 t24_func_002081F0_u16   /* types.h says u16 id; this file passes int ids unmasked (notes) */
#define func_002081D0 t24_func_002081D0_u16
#include "types.h"          /* Obj70, QVec, Chara, D_004E5BE0, D_004E2F70, D_004E2F7C, D_0039C4C0, func_002081B0 / 81D0 / 81F0 / 82B0, func_00118xxx, func_002EACD0, func_00255E90 */
#include "vu0.h"
#include "linkdata.h"       /* func_00102D00, func_00102E90 */
#include "effect.h"         /* func_001CE7B0 */
#include "tu_00234E40.h"    /* func_00235B70 */
#undef func_002081F0
#undef func_002081D0
void *func_002081F0(int id); /* keeps its view: the definition (tu_002081B0) has (u16 id); with it func_0024F8B0 falls to 98.4% (batch 261) */
int func_002081D0(int id); /* keeps its view: the definition (tu_002081B0) has (u16 id); with it func_002500A0 falls to 99.2% (batch 261) */
#include "tu_0024EDC0.h"    /* this file's functions other units call; T24Class (tag only) */
#include "tu_002F3C20.h"    /* func_002F5310 / 5340 (batch 163) */
#include "tu_002081B0.h"    /* func_002084D0 (batch 181) */
#include "tu_003524F0.h"    /* func_003525B0 (batch 229) */
#include "tu_002105B0.h"    /* func_002106B0 (batch 247) */

/* ---- types ---- */

typedef struct { QVec r[4]; } T24Mat;

typedef struct T24Task T24Task;

/* a task class (8 words; .rodata tables here and in tu_00332E20; the typedef is in tu_0024EDC0.h) */
struct T24Class {
    void *(*init)(T24Task *t, void *arg);   /* 0x00 returns the task's data, NULL = no task */
    void (*free)(T24Task *t);               /* 0x04 */
    int (*update)(T24Task *t, f32 dt);      /* 0x08 nonzero = done */
    void (*draw)(T24Task *t);               /* 0x0C */
    void (*f10)(T24Task *t);                /* 0x10 */
    void (*f14)(T24Task *t);                /* 0x14 */
    void *f18;
    void *f1C;
};

typedef struct {
    T24Task *head;      /* 0x0 */
    T24Task *tail;      /* 0x4 */
} T24List;

struct T24Task {
    T24List *list;      /* 0x00 */
    T24Task *prev;      /* 0x04 */
    T24Task *next;      /* 0x08 */
    T24Class *cls;      /* 0x0C */
    void *data;         /* 0x10 */
    Obj70 *obj;         /* 0x14 */
    void *key;          /* 0x18 */
    f32 f1C;            /* 0x1C */
};

/* a task pool (0x1920) */
typedef struct {
    T24Task *free;      /* 0x00 */
    u8 pad04[0xC];
    T24List a;          /* 0x10 the tasks of objects with f69 bit 0 */
    T24List b;          /* 0x18 the others */
    T24Task t[200];     /* 0x20 */
} T24Pool;

/* the main block (0x1B30) */
typedef struct {
    T24Pool pool;               /* 0x0000 */
    u16 *hp;                    /* 0x1920 (D_005A1C00) hit points per slot, 0x200 */
    u8 *part;                   /* 0x1924 (D_005A1C04) 8 bytes per slot: 32 two-bit states */
    u32 n;                      /* 0x1928 (D_005A1C08) slots in use */
    int cur;                    /* 0x192C (D_005A1C0C) the bit row of this frame */
    u8 bits[2][4][0x40];        /* 0x1930 (D_005A1C10, D_005A1D10) a bit per slot and side */
} T24Main;

/* the data of this file's classes (D_005A1E10[0x80]; free list D_0039C6B8) */
typedef struct T24Rec {
    struct T24Rec *next;    /* 0x0 */
    f32 t;                  /* 0x4 */
} T24Rec;

/* an object record (func_002081F0) */
typedef struct {
    u16 f0;
    u16 f2;             /* 0x02 number of stage parts (func_002F5340) / nonzero = no effect */
    u16 f4;             /* 0x04 number of entries */
    u8 pad06[0xA];
    QVec f10;           /* 0x10 the box */
    QVec f20;
    u16 e[1];           /* 0x30 the entries: u16 id, a vector at +0x10 */
} T24Obj;

/* the stats part of a character's battle entry (+0x80) */
typedef struct {
    u8 pad00[0xA];
    s16 fA;             /* 0x0A (entry 0x8A) attack */
    s16 fC;             /* 0x0C (entry 0x8C) defence */
    s16 fE;             /* 0x0E (entry 0x8E) level? */
    u8 pad10[8];
    f32 f18;            /* 0x18 (entry 0x98) attack factor */
    f32 f1C;            /* 0x1C (entry 0x9C) defence factor */
    u8 pad20[0x20];
} T24Sub;

/* the battle entry of a character (D_004E5BE0.e[c->f178], 0xC0) */
typedef struct {
    u8 pad00[0x80];
    T24Sub s;           /* 0x80 */
} T24Ent;

/* the record at SPR 0x70C (the attack in progress?) */
typedef struct {
    u8 pad0[4];
    u8 f4;              /* 0x4 */
} T24Atk;

/* ---- data ---- */

extern T24Pool *D_0039C6B4;         /* .sbss the pool in use */
extern T24Rec *D_0039C6B8;          /* .sbss free list */
extern u8 D_0039C6A8[5];            /* .sbss */
extern int D_0039C6B0;              /* .sbss */
extern T24Pool D_0059E9C0;          /* .bss */
extern T24Main D_005A02E0;          /* .bss */
extern T24Rec D_005A1E10[0x80];     /* .bss */
extern T24Class D_00389CB0;         /* .rodata */
extern T24Class D_00389CD0;         /* .rodata */
extern T24Class D_00389CF0;         /* .rodata */
extern u32 (*D_0036C390[8])(u32 k, Chara *c);   /* .data the damage functions */
extern int D_0036E760[];            /* .data object flags by kind (tu_00300360.c) */
extern void (*D_0036E700[])(Obj70 *o, QVec *a, QVec *b, int k, int id);  /* .data */
extern void (*D_0039C288[2])(Obj70 *o);         /* .sdata (tu_00300360) */
extern void (*D_003993A0[])(Obj70 *o, Chara *c, QVec *pos);    /* .rodata (tu_00332E20) */
extern void (*D_003993F8[])(Obj70 *o, u16 *e, u32 i);          /* .rodata (tu_00332E20) */

#define T24_POS(o) ((QVec *)(o) + 3)

/* ---- functions of other units ---- */

void func_00333310(Obj70 *o, f32 dt);
f32 func_00301D80(QVec *h, QVec *p);
void func_0018F570(void);
void func_00353130(Obj70 *o);
void func_00332390(void);
void func_00333560(void);
void func_00333910(void);
void func_00334510(void);
void func_00332CF0(void);
void func_00335EE0(void);

/* ---- this file ---- */

static void func_0024FAC0(void);
static void func_002500A0(Obj70 *o, Chara *c, QVec *pos);

static inline f32 t24_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 t24_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline u32 t24_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* take a task out of its list and give it back to the pool in use */
static inline void t24_unlink(T24Task *t) {
    if (t->prev == NULL) {
        t->list->head = t->next;
    } else {
        t->prev->next = t->next;
    }
    if (t->next == NULL) {
        t->list->tail = t->prev;
    } else {
        t->next->prev = t->prev;
    }
    t->next = D_0039C6B4->free;
    D_0039C6B4->free = t;
}

static inline T24Rec *t24_rec(void) {
    T24Rec *r = D_0039C6B8;
    if (r != NULL) {
        D_0039C6B8 = r->next;
        r->t = 0.0f;
    }
    return r;
}

static inline void t24_rec_free(T24Rec *r) {
    r->next = D_0039C6B8;
    D_0039C6B8 = r;
}

//@ func_0024E980 0x24E980
static void func_0024E980(T24Pool *p) {
    T24Task *t;
    int n;
    p->a.head = NULL;
    p->a.tail = NULL;
    p->b.head = NULL;
    p->b.tail = NULL;
    t = p->t;
    n = 200;
    p->free = t;
    while (--n) {
        t->next = t + 1;
        t = t + 1;
    }
    t->next = NULL;
}

//@ func_0024E9D0 0x24E9D0
static void func_0024E9D0(T24Pool *p) {
    T24Task *t;
    T24Task *next;
    for (t = p->a.head; t != NULL; t = next) {
        if (t->cls->free != NULL) {
            t->cls->free(t);
        }
        next = t->next;
        t24_unlink(t);
    }
    for (t = p->b.head; t != NULL; t = next) {
        if (t->cls->free != NULL) {
            t->cls->free(t);
        }
        next = t->next;
        t24_unlink(t);
    }
}

//@ func_0024EB20 0x24EB20
void *func_0024EB20(Obj70 *o, T24Class *cls, void *arg) {
    return func_0024EB50(o, NULL, cls, arg);
}

//@ func_0024EB50 0x24EB50
void *func_0024EB50(Obj70 *o, void *key, T24Class *cls, void *arg) {
    void *r = NULL;
    T24Pool *p = D_0039C6B4;
    T24Task *t = p->free;
    if (t != NULL) {
        T24List *l;
        p->free = t->next;
        t->cls = cls;
        t->obj = o;
        t->key = key;
        r = cls->init(t, arg);
        if (r == NULL) {
            t->next = D_0039C6B4->free;
            D_0039C6B4->free = t;
        } else {
            t->data = r;
            if (o->f69 & 1) {
                t->f1C = 1.0f;
                l = &D_0039C6B4->a;
            } else {
                l = &D_0039C6B4->b;
            }
            if (l->head == NULL) {
                l->head = t;
            }
            if (l->tail != NULL) {
                l->tail->next = t;
            }
            t->list = l;
            t->prev = l->tail;
            t->next = NULL;
            l->tail = t;
        }
    }
    return r;
}

//@ func_0024EC30 0x24EC30
void func_0024EC30(Obj70 *o) {
    T24Task *t;
    T24Task *next;
    t = D_0039C6B4->a.head;
    while (t != NULL) {
        if (t->obj == o) {
            if (t->cls->free != NULL) {
                t->cls->free(t);
            }
            next = t->next;
            t24_unlink(t);
            t = next;
        } else {
            t = t->next;
        }
    }
    t = D_0039C6B4->b.head;
    while (t != NULL) {
        if (t->obj == o) {
            if (t->cls->free != NULL) {
                t->cls->free(t);
            }
            next = t->next;
            t24_unlink(t);
            t = next;
        } else {
            t = t->next;
        }
    }
}

//@ func_0024EDC0 0x24EDC0
static void func_0024EDC0(Obj70 *o, void *key) {
    T24Task *t;
    T24Task *next;
    t = D_0039C6B4->a.head;
    while (t != NULL) {
        if (t->obj == o && t->key == key) {
            if (t->cls->free != NULL) {
                t->cls->free(t);
            }
            next = t->next;
            t24_unlink(t);
            t = next;
        } else {
            t = t->next;
        }
    }
    t = D_0039C6B4->b.head;
    while (t != NULL) {
        if (t->obj == o && t->key == key) {
            if (t->cls->free != NULL) {
                t->cls->free(t);
            }
            next = t->next;
            t24_unlink(t);
            t = next;
        } else {
            t = t->next;
        }
    }
}

//@ func_0024EF60 0x24ef60
u16 func_0024EF60(Obj70 *o) {
    u16 id = o->f54;
    int fl = D_0036E760[func_002081B0(id, 11)];
    u16 key;
    u16 *hp;
    u32 n;
    if (fl & 0x100) {
        return 0xFFFF;
    }
    key = (fl & 0x8000) == 0 ? id : func_002081D0(id);
    if (key == 0xFFFF) {
        return 0xFFFF;
    }
    if (D_005A02E0.n >= 0x200) {
        return 0xFFFF;
    }
    hp = &D_005A02E0.hp[D_005A02E0.n];
    if (D_004E2F7C[0] == 1) {
        if (fl & 0x4000) {
            int v = func_002081B0(id, 13);
            u32 m = 0;
            u32 j;
            if (*hp * 2 <= v) {
                m++;
            }
            if (*hp * 4 <= v) {
                m++;
            }
            for (j = 0; j < m; j++) {
                u32 k;
                int s;
                for (k = 0, s = 0; k < 0x20; k++, s += 2) {
                    u8 *b = &D_005A02E0.part[D_005A02E0.n * 8];
                    int sh = s % 8;
                    int x = (b[s >> 3] >> sh) & 3;
                    if (x < 2 && t24_rand() % 100 < 25) {
                        b[s >> 3] &= ~(3 << sh);
                        b[s >> 3] |= (x + 1) << sh;
                    }
                }
            }
            if (m != 0) {
                o->f68 = 2;
            }
        }
    } else {
        *hp = func_002081B0(id, 13);
    }
    n = D_005A02E0.n;
    D_005A02E0.n = n + 1;
    return n;
}

//@ func_0024F1C0 0x24F1C0
void func_0024F1C0(void) {
    D_005A02E0.cur ^= 1;
    func_00118920(D_005A02E0.bits[D_005A02E0.cur], 0x10);
}

//@ func_0024F210 0x24F210
int func_0024F210(Obj70 *o, int i) {
    u8 *b;
    int s;
    if (!(D_0036E760[func_002081B0(o->f54, 11)] & 0x4000)) {
        return 0;
    }
    b = &D_005A02E0.part[o->f58 * 8];
    s = i * 2;
    return (b[s >> 3] >> (s % 8)) & 3;
}

//@ func_0024F2C0 0x24F2C0
void func_0024F2C0(Obj70 *o, int i, int k) {
    int s = i * 2;
    u8 *b = &D_005A02E0.part[o->f58 * 8] + (s >> 3);
    int sh = s % 8;
    *b &= ~(3 << sh);
    *b |= k << sh;
}

//@ func_0024F330 0x24F330
static void func_0024F330(int k, Obj70 *o) {
    u32 i = o->f58;
    D_005A02E0.bits[D_005A02E0.cur][k][i >> 3] |= 1 << (i & 7);
}

//@ func_0024F380 0x24F380
static int func_0024F380(int k, Obj70 *o) {
    u32 i = o->f58;
    u8 m = 1 << (i & 7);
    return (D_005A02E0.bits[0][k][i >> 3] & m) || (D_005A02E0.bits[1][k][i >> 3] & m);
}

static inline u16 *t24_hp(Obj70 *o) {
    if (o->f58 == 0xFFFF) {
        return NULL;
    }
    return &D_005A02E0.hp[o->f58];
}

//@ func_0024F3F0 0x24F3F0
static u16 func_0024F3F0(Obj70 *o) {
    return *t24_hp(o);
}

//@ func_0024F420 0x24F420
static int func_0024F420(Obj70 *o, u32 d) {
    u16 *p = t24_hp(o);
    if (d < *p) {
        *p -= d;
        return 0;
    }
    *p = 0;
    return 1;
}

#define T24_ENT(c) ((T24Ent *)&D_004E5BE0.e[(c)->f178])


//@ func_0024F480 0x24f480
u32 func_0024F480(u32 k, Chara *c) {
    T24Ent *e = T24_ENT(c);
    T24Atk *a = SPR(T24Atk *, 0x70C);
    u32 r;
    if (a == NULL) {
        return 1;
    }
    r = (f32)(int)a->f4 * ((f32)e->s.fA * e->s.f18) / (f32)k;
    return r > 1 ? r : 1;
}

/* (0x36C394 is 0) */

//@ func_0024F580 0x24f580
u32 func_0024F580(u32 k, Chara *c) {
    T24Ent *e = T24_ENT(c);
    T24Atk *a = SPR(T24Atk *, 0x70C);
    T24Sub *s = &e->s;
    f32 m;
    u32 r;
    if (a == NULL) {
        return 1;
    }
    m = 200.0f + (f32)s->fE;
    m /= 400.0f;
    r = m * ((f32)(int)a->f4 * ((f32)e->s.fA * e->s.f18)) / (f32)k;
    return r > 1 ? r : 1;
}

/* func_0024F6B0 (tu_0024EDC0, 0x110) - MATCH, batch 288 Part C (study): the attack as a two-definition local a whose second definition comes after the quotient: m = 200.0f + (f32)s->fE; a = (f32)s->fA; m /= 400.0f; a = a + 5.0f; r = 250.0f * a * m / (f32)k; (tools/regwhatif.py: the quotient r38 after the attack cvt r40; the two-definition a also gives the add.s operand order). Every declaration order of m / a / r matches; with both a statements before or after m /= 400.0f the quotient keeps the dividend register. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0024EDC0.c --variants staging/fixes/tu_0024EDC0__func_0024F6B0.c */

//@ func_0024F6B0 0x24f6b0
u32 func_0024F6B0(u32 k, Chara *c) {
    T24Sub *s = &T24_ENT(c)->s;
    f32 m;
    f32 a;
    u32 r;
    m = 200.0f + (f32)s->fE;
    a = (f32)s->fA;
    m /= 400.0f;
    a = a + 5.0f;
    r = 250.0f * a * m / (f32)k;
    return r > 1 ? r : 1;
}

//@ func_0024F7C0 0x24f7c0
u32 func_0024F7C0(u32 k, Chara *c) {
    T24Ent *e = T24_ENT(c);
    f32 d = (f32)e->s.fC * e->s.f1C;
    u32 r;
    d += 200.0f;
    r = 5.0f * d / (f32)k;
    return r > 1 ? r : 1;
}

//@ func_0024F8B0 0x24F8B0
void func_0024F8B0(int id, QVec *pos) {
    int k = func_002081B0(id, 7);
    if (k == 0) {
        k = 0x28;
    } else {
        k = k - 1;
    }
    if (((T24Obj *)func_002081F0(id))->f2 != 0) {
        return;
    }
    SPR(int, 0xD60) = (D_004E2F70[0] & 0x100000) ? 0xB : 0;
    if (k < 0x28) {
        k = func_002F5310(k);
        if (k != 0x17E) {
            func_001CE7B0(k, pos, NULL, 0);
            switch (k) {
            case 0xA:
                func_00235B70(0x1C);
                break;
            case 0xB:
                func_00235B70(0x1D);
                break;
            }
        }
    }
}

//@ func_0024F9B0 0x24F9B0
void func_0024F9B0(int id, QVec *pos) {
    int v = func_002081B0(id, 8);
    int s;
    if (v <= 0) {
        s = 0xFF;
    } else if (v < 0x30) {
        s = v + 0x6FF;
    } else if (v < 0x78) {
        s = v + 0x1D0;
    } else if (v < 0x84) {
        s = v + 0x588;
    } else {
        s = 0xFF;
    }
    if (s != 0xFF) {
        func_002EACD0(s, 0, pos);
    }
}

//@ func_0024FA50 0x24FA50
int func_0024FA50(void) {
    u32 i;
    if (D_0039C6B0 == 5) {
        return 0;
    }
    D_0039C6B0++;
    for (i = 0; i < 5; i++) {
        if (D_0039C6A8[i] == 0xFF) {
            D_0039C6A8[i] = 0;
            break;
        }
    }
    return 1;
}

//@ func_0024FAC0 0x24FAC0
static void func_0024FAC0(void) {
    u32 i;
    for (i = 0; i < 5; i++) {
        if (D_0039C6A8[i] != 0xFF) {
            D_0039C6A8[i]++;
            if (!((f32)(u32)D_0039C6A8[i] < 60.0f)) {
                D_0039C6A8[i] = 0xFF;
                D_0039C6B0--;
            }
        }
    }
}

//@ func_0024FB50 0x24FB50
static void func_0024FB50(Obj70 *o) {
    func_0024EC30(o);
    func_0024EB20(o, &D_00389CB0, NULL);
}

//@ func_0024FB90 0x24FB90
static void func_0024FB90(void) {
    T24Rec *r = D_005A1E10;
    int n = 0x80;
    D_0039C6B8 = r;
    while (--n) {
        r->next = r + 1;
        r = r + 1;
    }
    r->next = NULL;
}

/* class D_00389CB0: the object spins and shrinks for 0.2 s */

//@ func_0024FBD0 0x24FBD0
void *func_0024FBD0(T24Task *t, void *arg) {
    T24Rec *r = t24_rec();
    if (r != NULL) {
        t->obj->f68 = 1;
    }
    return r;
}

//@ func_0024FC10 0x24FC10
void func_0024FC10(T24Task *t) {
    T24Rec *r = t->data;
    if (!(D_0036E760[func_002081B0(t->obj->f54, 11)] & 0x4000)) {
        t->obj->f68 = 0;
    } else {
        t->obj->f68 = 2;
    }
    t24_rec_free(r);
}

//@ func_0024FCA0 0x24FCA0
int func_0024FCA0(T24Task *t, f32 dt) {
    T24Rec *r = t->data;
    r->t += dt;
    return r->t >= 0.2f;
}

//@ func_0024FCE0 0x24fce0
void func_0024FCE0(T24Task *t) {
    T24Mat m;
    QVec ax;
    QVec d;
    T24Rec *r = t->data;
    Obj70 *o = t->obj;
    int fl = D_0036E760[func_002081B0(o->f54, 11)];
    u8 *cam = D_0039C4C0;
    QVec *p = T24_POS(o);
    f32 s;
    f32 a;
    s = 4.0f - 20.0f * r->t;
    a = 81.68141f * r->t;
    a = a - 6.2831855f * (f32)(int)(0.5f + a / 6.2831855f);
    a = t24_max(a, -3.1415927f);
    a = t24_min(a, 3.1415927f);
    vu0SubVector(&d, cam + 0x1C0, p);
    vu0Normalize(&d, &d);
    vu0OuterProduct(&ax, (void *)0x70000010, &d);
    vu0ScaleVector(&ax, &ax, s * vu0Micro00(a));
    vu0CopyMatrix(&m, o);
    vu0TransMatrix(o, o, &ax);
    if (!(fl & 0x4000)) {
        func_002084D0(o, t->f1C);
    } else {
        func_00333310(o, t->f1C);
    }
    vu0CopyMatrix(o, &m);
}

/* class D_00389CD0: the object fades out in 1 s */

//@ func_0024FF10 0x24FF10
void *func_0024FF10(T24Task *t, void *arg) {
    return t24_rec();
}

//@ func_0024FF30 0x24FF30
void func_0024FF30(T24Task *t) {
    t24_rec_free(t->data);
}

//@ func_0024FF50 0x24FF50
int func_0024FF50(T24Task *t, f32 dt) {
    T24Rec *r = t->data;
    r->t += dt;
    return r->t >= 1.0f;
}

//@ func_0024FF80 0x24FF80
void func_0024FF80(T24Task *t) {
    T24Rec *r = t->data;
    func_002084D0(t->obj, 1.0f - r->t);
}

/* class D_00389CF0: the object is hidden (f69 bit 1) for 0.5 s */

//@ func_0024FFB0 0x24FFB0
void *func_0024FFB0(T24Task *t, void *arg) {
    T24Rec *r = t24_rec();
    if (r != NULL) {
        t->obj->f69 &= ~2;
    }
    return r;
}

//@ func_0024FFF0 0x24FFF0
void func_0024FFF0(T24Task *t) {
    t->obj->f69 |= 2;
    t24_rec_free(t->data);
}

//@ func_00250020 0x250020
int func_00250020(T24Task *t, f32 dt) {
    T24Rec *r = t->data;
    r->t += 0.016666668f;
    return r->t >= 0.5f;
}

//@ func_00250060 0x250060
void func_00250060(T24Task *t) {
    t->obj->f69 |= 2;
}

//@ func_00250080 0x250080
void func_00250080(T24Task *t) {
    t->obj->f69 &= ~2;
}

//@ func_002500A0 0x2500a0
static void func_002500A0(Obj70 *o, Chara *c, QVec *pos) {
    int id = o->f54;
    T24Obj *q = func_002081F0(id);
    int k = func_002081B0(id, 11);
    int fl = D_0036E760[k];
    QVec v;
    id = (u16)((fl & 0x8000) == 0 ? id : func_002081D0(id));
    func_0024EC30(o);
    if (D_0039C288[o->f67] != NULL) {
        D_0039C288[o->f67](o);
    }
    o->f69 |= 7;
    if ((u16)id == 0xFFFF) {
        return;
    }
    if (D_0036E700[k] != NULL) {
        D_0036E700[k](o, pos == NULL ? (QVec *)0x700000C0 : pos, c == NULL ? (QVec *)0x700000C0 : &c->f90, k, id);
    }
    if (D_003993A0[k] != NULL) {
        D_003993A0[k](o, c, pos);
    }
    vu0InterVector(&v, &q->f10, &q->f20, 0.5f);
    vu0ApplyMatrix(&v, o, &v);
    if (fl & 0x20) {
        func_0024F8B0(id, &v);
    }
    if (fl & 0x40) {
        func_0024F9B0(id, &v);
    }
}

//@ func_002502B0 0x2502b0
static void func_002502B0(Obj70 *o, QVec *pos, QVec *unused) {
    T24Mat m;
    QVec h;
    QVec p;
    QVec d;
    int key;
    int id = o->f54;
    T24Obj *q;
    u32 n;
    u32 i;
    u16 *e;
    key = (u16)func_002081D0(id);
    func_002081F0(id);
    q = func_002081F0(key);
    vu0Micro70(&m, (void *)0x70000000, -o->f50);
    n = q->f4;
    for (i = 0, e = q->e; i < n; i++, e = func_002082B0(e)) {
        QVec *b = func_002106B0(*e);
        if (b != NULL) {
            vu0SubVector(&h, &b[1], b);
            vu0ScaleVector(&h, &h, 0.5f);
            vu0ApplyMatrix(&p, o, (u8 *)e + 0x10);
            vu0SubVector(&d, pos, &p);
            vu0ApplyMatrix(&d, &m, &d);
            if (func_00301D80(&h, &d) < 10000.0f) {
                u8 k = 0;
                func_0024EDC0(o, e);
                if (D_003993F8[k] != NULL) {
                    D_003993F8[k](o, e, i);
                }
            }
        }
    }
}

//@ func_002504A0 0x2504A0
void func_002504A0(Obj70 *o) {
    func_002500A0(o, NULL, NULL);
}

//@ func_002504C0 0x2504C0
void func_002504C0(Obj70 *o) {
    o->f69 |= 7;
    func_0024EB20(o, &D_00389CD0, NULL);
}

//@ func_002504F0 0x2504F0
void func_002504F0(Obj70 *o) {
    func_0024EB20(o, &D_00389CF0, NULL);
}

//@ func_00250520 0x250520
static void func_00250520(Obj70 *o, Chara *c, QVec *pos) {
    QVec v;
    u16 id = o->f54;
    u32 k = func_002081B0(id, 9);
    u32 b = o->f5A;
    T24Obj *q = func_002081F0(id);
    if (b < 0xFF) {
        u32 i;
        for (i = 0; i < q->f2; i++) {
            func_002F5340(b + i);
        }
    }
    func_002500A0(o, c, pos);
    func_0018F570();
    if (k != 0) {
        vu0InterVector(&v, &q->f10, &q->f20, 0.5f);
        vu0ApplyMatrix(&v, o, &v);
        func_00255E90(k - 1, &v);
        func_0024EB20(o, &D_00389CF0, NULL);
    }
    if (D_004E2F70[0] & 8) {
        func_00353130(o);
    }
}

/* func_00250690: the per-frame update of all tasks (list a, then list b; a task whose class
   update returns nonzero is freed and unlinked), then func_0024FAC0. Matched in batch 177 once
   func_0024FAC0 (and the other same-unit callees no other unit uses) became static: the
   original keeps $v0 free outside the update call (46.8% with the callees global). */
//@ func_00250690 0x250690
void func_00250690(void) {
    f32 dt = SPR(f32, 0x878);
    T24Task *t;
    T24Task *next;
    t = D_0039C6B4->a.head;
    while (t != NULL) {
        if (t->cls->update(t, dt)) {
            if (t->cls->free != NULL) {
                t->cls->free(t);
            }
            next = t->next;
            t24_unlink(t);
            t = next;
        } else {
            t = t->next;
        }
    }
    t = D_0039C6B4->b.head;
    while (t != NULL) {
        if (t->cls->update(t, dt)) {
            if (t->cls->free != NULL) {
                t->cls->free(t);
            }
            next = t->next;
            t24_unlink(t);
            t = next;
        } else {
            t = t->next;
        }
    }
    func_0024FAC0();
}

//@ func_00250850 0x250850
void func_00250850(void) {
    T24Task *t;
    for (t = D_0039C6B4->a.head; t != NULL; t = t->next) {
        if (t->cls->f10 != NULL) {
            t->cls->f10(t);
        }
    }
    for (t = D_0039C6B4->b.head; t != NULL; t = t->next) {
        if (t->cls->f10 != NULL) {
            t->cls->f10(t);
        }
    }
}

//@ func_002508E0 0x2508E0
void func_002508E0(void) {
    T24Task *t;
    for (t = D_0039C6B4->a.head; t != NULL; t = t->next) {
        if (t->cls->f14 != NULL) {
            t->cls->f14(t);
        }
    }
    for (t = D_0039C6B4->b.head; t != NULL; t = t->next) {
        if (t->cls->f14 != NULL) {
            t->cls->f14(t);
        }
    }
}

//@ func_00250970 0x250970
void func_00250970(Obj70 *o, QVec *pos, Chara *c, int n) {
    u16 id = o->f54;
    u8 w = func_002081B0(id, 12);
    int fl = D_0036E760[func_002081B0(id, 11)];
    int brk = 0;
    int big = 0;
    int hit;
    if (o->f69 & 1) {
        return;
    }
    hit = fl & 1;
    if (hit && !(fl & 0x10)) {
        if (func_0024F3F0(o) == 0) {
            return;
        }
    }
    if (c == NULL) {
        brk = 1;
    } else {
        u32 side;
        int f;
        if (c->f118 == 0x3C) {
            Chara *h = c->m.fAC;
            if (h == NULL) {
                return;
            }
            side = h->f14E;
            f = 1;
        } else {
            side = c->f14E;
            f = 0;
        }
        if (side < 2) {
            int r;
            if (f) {
                side += 2;
            }
            r = func_0024F380(side, o);
            func_0024F330(side, o);
            if (r) {
                return;
            }
            if (hit) {
                u32 d;
                if (w < 2) {
                    d = func_0024F3F0(o);
                } else {
                    d = D_0036C390[n](w, c);
                }
                brk = func_0024F420(o, d);
                if (brk == 0) {
                    u16 x = func_002081B0(id, 13);
                    big = x >= func_0024F3F0(o) * 2;
                }
            }
        } else {
            brk = 1;
        }
    }
    if (fl & 2) {
        func_0024F8B0(id, pos);
    }
    if (fl & 4) {
        func_0024F9B0(id, pos);
    }
    if (brk) {
        func_00250520(o, c, pos);
        return;
    }
    if ((fl & 0x4000) && big) {
        func_002502B0(o, pos, &c->f90);
    }
    if (fl & 8) {
        func_0024FB50(o);
    }
}

//@ func_00250BF0 0x250BF0
void func_00250BF0(void) {
    int mode = SPR(int, 0x888);
    T24Task *t;
    for (t = D_0039C6B4->a.head; t != NULL; t = t->next) {
        void (*f)(T24Task *) = t->cls->draw;
        u8 k = func_002081B0(t->obj->f54, 4);
        if (f != NULL && (mode != 4 || k == 3)) {
            t->cls->draw(t);
        }
    }
}

//@ func_00250C90 0x250C90
void func_00250C90(Obj70 *o, f32 v) {
    T24Task *t;
    for (t = D_0039C6B4->b.head; t != NULL; t = t->next) {
        if (t->obj == o && t->key == NULL && t->cls->draw != NULL) {
            t->f1C = v;
            t->cls->draw(t);
        }
    }
}

//@ func_00250D20 0x250D20
void func_00250D20(Obj70 *o, f32 v) {
    T24Task *t;
    for (t = D_0039C6B4->b.head; t != NULL; t = t->next) {
        if (t->obj == o && t->key != NULL && t->cls->draw != NULL) {
            t->f1C = v;
            t->cls->draw(t);
        }
    }
}

//@ func_00250DB0 0x250DB0
void func_00250DB0(void) {
    if (D_005A02E0.hp != NULL) {
        func_00102E90(D_005A02E0.hp);
        D_005A02E0.hp = NULL;
        func_00102E90(D_005A02E0.part);
        D_005A02E0.part = NULL;
    }
}

void func_00250E60(void);

//@ func_00250E00 0x250E00
void func_00250E00(void) {
    func_00118BC0(&D_005A02E0, 0x1B30);
    D_005A02E0.hp = func_00102D00(0x400);
    D_005A02E0.part = func_00102D00(0x1000);
    D_0039C6B4 = &D_005A02E0.pool;
    func_00250E60();
}

//@ func_00250E60 0x250E60
void func_00250E60(void) {
    if (D_004E2F7C[0] == 1) {
        func_00118E30(D_005A02E0.hp, func_003525B0(7), 0x400);
    } else {
        func_00118BC0(D_005A02E0.hp, 0x400);
    }
    func_00118BC0(D_005A02E0.part, 0x1000);
    D_005A02E0.n = 0;
    func_0024E980(D_0039C6B4);
    func_0024FB90();
    func_00332390();
    func_00333560();
    func_00333910();
    func_00334510();
    func_00332CF0();
    func_00335EE0();
    D_0039C6B0 = 0;
    func_00118950(D_0039C6A8, 5, 0xFF);
}

//@ func_00250F30 0x250F30
void func_00250F30(void) {
    D_0039C6B4 = &D_0059E9C0;
    func_0024E980(&D_0059E9C0);
}

//@ func_00250F60 0x250F60
void func_00250F60(void) {
    func_0024E9D0(D_0039C6B4);
    D_0039C6B4 = &D_005A02E0.pool;
}

//@ func_00250F90 0x250F90
u8 *func_00250F90(u8 *p) {
    func_00118E30(p, D_005A02E0.hp, 0x400);
    return p + 0x400;
}
