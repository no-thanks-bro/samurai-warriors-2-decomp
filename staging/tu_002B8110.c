/* tu_002B8110: written from scratch in staging (batch 240). The file map's rows tu_002B8110
   (0x2B8110-0x2B85C0), tu_002B85C0 (0x2B85C0-0x2B8870) and tu_002B8870 (0x2B8870-0x2B8AF0)
   as one file (10 functions, no data); boundary: docs/notes/batch240.md, "Unit boundary"
   (func_002B8640 calls func_002B82D0 / 0x2B8410 / 0x2B8450).

   The officers' fight routine of character kind 17 (the battle entries of D_004E5BE0.e[],
   types.h Obj4F5940; here the view T2B81E = tu_002413E0.c's T241E, tu_0020ABD0.c's T20AE):
   tu_0020ABD0's func_0020C430 calls the dispatcher func_002B87F0, which switches on the
   distance class e->f7C as the other kind files do; its func_0020ABD0 starts the charge
   func_002B8450(e, 1) and its func_0020CFF0 calls the kind's target search func_002B8870
   (the enemy entry with the lowest life within the range r whose map cell is at most 3
   steps away). The charge first tries the item use of func_002B8110 (only when no item of
   kind 5 lies on the field, D_005A2450, and the player's life is under half). Kind 7
   (tu_00241190.c) calls func_002B82D0 / 0x2B8410 / 0x2B8450 / 0x2B8730 too.

   No data of its own; everything is game state owned elsewhere. */

#include "common.h"
#include "types.h"          /* Chara, QVec, Unit88, UnitCell, D_004E5BE0, func_00191510 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0SubVector, vu0Normalize, vu0Distance2, vu0Distance2XZ,
                               vu0CopyVector */
#include "Field.h"          /* func_0018FA80 */

/* ---- types ---- */

/* an x / z pair (copied with ld / sd; tu_002413E0.c's T241XZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T2B81XZ;

/* the life block of a battle entry (+0x80; tu_002413E0.c's T241Life) */
typedef struct {
    s16 f0;             /* 0x80 life maximum */
    s16 f2;             /* 0x82 life */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 musou maximum */
    s16 f8;             /* 0x88 musou */
} T2B81Life;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_002413E0.c's T241E) */
typedef struct T2B81E {
    struct T2B81E *f00; /* 0x00 */
    struct T2B81E *f04; /* 0x04 */
    struct T2B81E *f08; /* 0x08 the entry it targets */
    struct T2B81E *f0C; /* 0x0C */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T2B81XZ f18;        /* 0x18 */
    QVec f20;           /* 0x20 goal position */
    T2B81XZ f30;        /* 0x30 */
    u8 pad38[0x78 - 0x38];
    u16 f78;            /* 0x78 timer */
    u8 pad7A;
    u8 f7B;             /* 0x7B */
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E[2];
    T2B81Life f80;      /* 0x80 */
    u8 pad8A[0xB8 - 0x8A];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T2B81E; /* 0xC0 */

#define T2B81_E(k) ((T2B81E *)&D_004E5BE0.e[k])

extern T2B81E D_004F5C40[];         /* = D_004E5BE0.e[4], the officers (a splat label) */

/* an item on the field (ItemModel.c's ImItem, D_005A2450[16], 0x1A0) */
typedef struct {
    u8 pad000[0x19D];
    u8 kind;            /* 0x19D item kind, 0x17 = none */
    u8 alpha;           /* 0x19E */
    s8 used : 1;        /* 0x19F bit 0 */
} T2B81Item;            /* 0x1A0 */

extern T2B81Item D_005A2450[16];    /* .bss, ItemModel.c's items */

/* the unit's boolean (tu_002413E0.c's T241Bool): a test stored in it is materialised */
typedef enum { T2B81_FALSE, T2B81_TRUE } T2B81Bool;

/* ---- functions of other units ---- */

u8 *func_001F96F0(T2B81E *e);                       /* tu_001F6F20.c (T1F6E *) */
int func_00190910(QVec *pos, int k);                /* (tu_0020ABD0.c) */
void func_0020D840(T2B81E *e, int k);               /* tu_0020ABD0.c (T20AE *) */
void func_0020D930(T2B81E *e);
void func_0020D990(T2B81E *e, QVec *d);
void func_0020D9B0(T2B81E *e, u32 m);
void func_0020D9E0(T2B81E *e, u32 m);
void func_0020EC00(T2B81E *e);
void func_00242A10(T2B81E *e, u16 t);               /* tu_002413E0.c (T241E *) */
int func_002436B0(T2B81E *e);
void func_00243600(T2B81E *e, int b);
void func_00278750(T2B81E *e, int k);               /* tu_00277F50 */

/* ---- this unit ---- */

static int func_002B8110(T2B81E *e);
void func_002B82D0(T2B81E *e);
void func_002B8410(T2B81E *e);
void func_002B8450(T2B81E *e, int k);
static void func_002B85C0(T2B81E *e);
static void func_002B8600(T2B81E *e);
static void func_002B8640(T2B81E *e);
void func_002B8730(T2B81E *e);
void func_002B87F0(T2B81E *e);
int func_002B8870(T2B81E *e, T2B81E *t, f32 r);

/* ---- helpers (tu_002F5C40.c's forms) ---- */

/* the game's LCG on the scratchpad seed in tu_001D5740.c's form: the result is read back
   from the seed, so a second roll starts from the stored value in a register */
static inline u32 t2b81_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* a chance of n percent: n is evaluated before the seed is read and stored */
static inline int t2b81_chance(u32 n) {
    if (t2b81_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t2b81_state(T2B81E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* set the target entry; a new target clears fBC bit 1 (tu_0020ABD0.c's t20a_target) */
static inline void t2b81_target(T2B81E *e, T2B81E *t) {
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}

/* ---- functions ---- */

/* the item use of the charge: the player entry's life (e[0], or e[1] when fB8 bit 5 is
   clear) under half, a chance that grows as it falls, and no item of kind 5 on the field */
//@ func_002B8110 0x2b8110
static int func_002B8110(T2B81E *e) {
    T2B81Life *l;
    u32 i;
    T2B81Item *it;
    u8 *p;
    f32 cur;
    f32 max;
    f32 f;
    u32 n;
    T2B81Bool k;
    if (e->fB8 & 0x20) {
        k = T2B81_FALSE;
    } else {
        k = T2B81_TRUE;
    }
    l = &T2B81_E(k)->f80;
    cur = l->f2;
    max = l->f0;
    if (!(2.0f * cur <= max)) {
        return 0;
    }
    p = func_001F96F0(e);
    /* the roll comes before the formula (not the chance inline, which takes n first) */
    n = p[9];
    f = 1.0f + 0.01f * (50.0f - 100.0f * (cur / max));
    if (!(t2b81_rand() % 100 < (int)(f * n))) {
        return 0;
    }
    it = D_005A2450;
    for (i = 0; i < 16; i++, it++) {
        if (it->used && it->kind == 5) {
            return 0;
        }
    }
    return 1;
}

//@ func_002B82D0 0x2b82d0
void func_002B82D0(T2B81E *e) {
    Chara *c = e->f14;
    Chara *t = e->f08->f14;
    if (vu0Distance2(&c->f40, &t->f40) <= 90000.0f) {
        t2b81_state(e, 2);
        func_0020D930(e);
        e->fBC |= 0x10000;
        e->f78 = t2b81_rand() % 30 + 60;
    } else {
        func_00242A10(e, t2b81_rand() % 40 + 40);
    }
}

//@ func_002B8410 0x2b8410
void func_002B8410(T2B81E *e) {
    t2b81_state(e, 2);
    func_0020D840(e, 2);
}

/* the charge away from the target (or the player entry without one) */
//@ func_002B8450 0x2b8450
void func_002B8450(T2B81E *e, int k) {
    QVec d;
    T2B81E *o;          /* the entry (not its character) is chosen: o->f14 is loaded twice */
    T2B81Bool has;
    T2B81Bool s;
    t2b81_state(e, 2);
    if (k && func_002B8110(e)) {
        func_0020D9B0(e, 0x1000000);
    }
    func_0020D9E0(e, 1);
    has = e->f08 != NULL;
    if (has) {
        o = e->f08;
    } else {
        if (e->fB8 & 0x20) {
            s = T2B81_FALSE;
        } else {
            s = T2B81_TRUE;
        }
        o = T2B81_E(s);
    }
    vu0SubVector(&d, &e->f14->f40, &o->f14->f40);
    vu0Normalize(&d, &d);
    d.y = 0.0f;
    func_0020D990(e, &d);
    e->fBC |= 0x10000;
    e->f78 = t2b81_rand() % 60 + 180;
}

//@ func_002B85C0 0x2b85c0
static void func_002B85C0(T2B81E *e) {
    t2b81_state(e, 2);
    func_0020D840(e, 0x200);
}

//@ func_002B8600 0x2b8600
static void func_002B8600(T2B81E *e) {
    t2b81_state(e, 2);
    func_00278750(e, 7);
}

//@ func_002B8640 0x2b8640
static void func_002B8640(T2B81E *e) {
    u8 *p = func_001F96F0(e);
    if (t2b81_chance(p[0])) {
        func_002B8450(e, 1);
    } else if (t2b81_chance(p[1])) {
        func_002B8410(e);
    } else if (t2b81_chance(p[3])) {
        func_002B82D0(e);
    } else {
        func_0020EC00(e);
    }
}

//@ func_002B8730 0x2b8730
void func_002B8730(T2B81E *e) {
    u8 *p = func_001F96F0(e);
    if (t2b81_chance(p[0])) {
        func_002B8600(e);
    } else if (t2b81_chance(p[1])) {
        func_002B85C0(e);
    } else {
        func_002436B0(e);
    }
}

//@ func_002B87F0 0x2b87f0
void func_002B87F0(T2B81E *e) {
    switch (e->f7C) {
    case 0:
        func_002B8640(e);
        break;
    case 1:
        func_002B8730(e);
        break;
    case 2:
    case 3:
        func_00243600(e, 1);
        break;
    }
}

/* the target search of kind 17: the enemy entry with the lowest life */
//@ func_002B8870 0x2b8870
int func_002B8870(T2B81E *e, T2B81E *t, f32 r) {
    UnitCell a;
    UnitCell b;
    T2B81XZ xz;
    QVec tp;
    QVec op;
    u32 i;
    T2B81E *o;
    T2B81E *sel;
    int best;
    int side = e->f10->f79;
    vu0CopyVector(&tp, &t->f14->f40);
    func_00191510(&xz, &tp);
    a.x = (int)xz.x / 5000;
    a.z = (int)xz.z / 5000;
    sel = NULL;
    best = 1000;
    o = D_004F5C40;
    for (i = 0; i < 118; i++, o++) {
        if (!(o->fB8 & 1)) {
            continue;
        }
        if (o->fB8 & 2) {
            continue;
        }
        if (side == o->f10->f79) {
            continue;
        }
        if (o->f10->f84 & 2) {
            continue;
        }
        vu0CopyVector(&op, &o->f14->f40);
        if (!(vu0Distance2XZ(&op, &tp) <= r)) {
            continue;
        }
        if (func_00190910(&op, 2)) {
            continue;
        }
        func_00191510(&xz, &op);
        b.x = (int)xz.x / 5000;
        b.z = (int)xz.z / 5000;
        if (func_0018FA80((s8 *)&a, (s8 *)&b, 0) >= 4) {
            continue;
        }
        if (o->f80.f2 < best) {
            best = o->f80.f2;
            sel = o;
        }
    }
    if (sel) {
        t2b81_target(e, sel);
        return 1;
    }
    return 0;
}
