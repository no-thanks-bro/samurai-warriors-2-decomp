/* tu_002B6E30: written from scratch in staging (batch 240). The file map's rows tu_002B6E30
   (0x2B6E30-0x2B7310) and tu_002B7310 (0x2B7310-0x2B75C0) as one file (7 functions, no data);
   boundary: docs/notes/batch240.md, "Unit boundary" (func_002B6E30 calls func_002B7310).

   The officers' fight routine of character kind 13 (the battle entries of D_004E5BE0.e[],
   types.h Obj4F5940; here the view T2B6E = tu_002413E0.c's T241E, tu_0020ABD0.c's T20AE):
   tu_0020ABD0's func_0020C430 calls the dispatcher func_002B7290, which switches on the
   distance class e->f7C (0..3) as the other kind files do; its func_0020CFF0 calls the
   kind's target search func_002B7310 (an enemy entry within the range r whose map cell is
   at most 3 steps away, from a random start). The near-class routine (func_002B7170) first
   tries the item use of func_002B7010 (item 12 when its life is under half), then the
   chances of the kind's byte table (tu_001F6F20's func_001F96F0).

   No data of its own; everything is game state owned elsewhere. */

#include "common.h"
#include "types.h"          /* Chara, QVec, Unit88, UnitCell, D_004E5BE0, func_00191510 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0Distance2XZ, vu0CopyVector */
#include "Field.h"          /* func_0018FA80 */

/* ---- types ---- */

/* an x / z pair (copied with ld / sd; tu_002413E0.c's T241XZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T2B6XZ;

/* the life block of a battle entry (+0x80; tu_002413E0.c's T241Life) */
typedef struct {
    s16 f0;             /* 0x80 life maximum */
    s16 f2;             /* 0x82 life */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 musou maximum */
    s16 f8;             /* 0x88 musou */
} T2B6Life;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_002413E0.c's T241E) */
typedef struct T2B6E {
    struct T2B6E *f00;  /* 0x00 */
    struct T2B6E *f04;  /* 0x04 */
    struct T2B6E *f08;  /* 0x08 the entry it targets */
    struct T2B6E *f0C;  /* 0x0C */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T2B6XZ f18;         /* 0x18 */
    QVec f20;           /* 0x20 goal position */
    T2B6XZ f30;         /* 0x30 */
    u8 pad38[0x78 - 0x38];
    u16 f78;            /* 0x78 timer */
    u8 pad7A;
    u8 f7B;             /* 0x7B */
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E[2];
    T2B6Life f80;       /* 0x80 */
    u8 pad8A[0xA4 - 0x8A];
    u16 fA4;            /* 0xA4 (no item use while nonzero) */
    u8 padA6[0xB8 - 0xA6];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T2B6E; /* 0xC0 */

#define T2B6_E(k) ((T2B6E *)&D_004E5BE0.e[k])

/* the unit's boolean (tu_002413E0.c's T241Bool): a test stored in it is materialised */
typedef enum { T2B6_FALSE, T2B6_TRUE } T2B6Bool;

/* ---- functions of other units ---- */

u8 *func_001F96F0(T2B6E *e);                        /* tu_001F6F20.c (T1F6E *) */
f32 func_001F9410(T2B6E *e, int b);                 /* tu_001F6F20.c */
int func_00190910(QVec *pos, int k);                /* (tu_0020ABD0.c) */
void func_0020EC00(T2B6E *e);                       /* tu_0020ABD0.c (T20AE *) */
void func_00243530(T2B6E *e, int b);                /* tu_002413E0.c (T241E *) */
void func_00243600(T2B6E *e, int b);
void func_002561A0(int k, Chara *c);                /* ItemModel.c */
void func_00278750(T2B6E *e, int k);                /* tu_00277F50 */
void func_002F63A0(T2B6E *e, int b);                /* tu_002F5C40.c (T2F5E *) */

/* ---- this unit ---- */

static void func_002B6E30(T2B6E *e);
void func_002B6EB0(T2B6E *e, int k);
static void func_002B6EF0(T2B6E *e, u8 *p);
static int func_002B7010(T2B6E *e, u8 *p);
static void func_002B7170(T2B6E *e);
void func_002B7290(T2B6E *e);
int func_002B7310(T2B6E *e, T2B6E *t, f32 r);

/* ---- helpers (tu_002F5C40.c's forms) ---- */

/* the game's LCG on the scratchpad seed in tu_001D5740.c's form: the result is read back
   from the seed, so a second roll starts from the stored value in a register */
static inline u32 t2b6_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* a chance of n percent: n is evaluated before the seed is read and stored */
static inline int t2b6_chance(u32 n) {
    if (t2b6_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t2b6_state(T2B6E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* set the target entry; a new target clears fBC bit 1 (tu_0020ABD0.c's t20a_target) */
static inline void t2b6_target(T2B6E *e, T2B6E *t) {
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}

/* ---- functions ---- */

/* look for a new target around the player entry (e[0], or e[1] when fB8 bit 5 is clear) */
//@ func_002B6E30 0x2b6e30
static void func_002B6E30(T2B6E *e) {
    T2B6Bool k;     /* the enum keeps the branches (an int becomes sltu / xori) */
    if (e->fB8 & 0x20) {
        k = T2B6_FALSE;
    } else {
        k = T2B6_TRUE;
    }
    func_002B7310(e, T2B6_E(k), func_001F9410(e, 1));
}

//@ func_002B6EB0 0x2b6eb0
void func_002B6EB0(T2B6E *e, int k) {
    t2b6_state(e, 2);
    func_00278750(e, k);
}

//@ func_002B6EF0 0x2b6ef0
static void func_002B6EF0(T2B6E *e, u8 *p) {
    if (t2b6_chance(p[0])) {
        func_002B6EB0(e, 0x1C);
    } else if (t2b6_chance(p[1])) {
        func_002B6EB0(e, 0x1D);
    } else if (t2b6_chance(p[2])) {
        func_002B6E30(e);
    } else if (t2b6_chance(p[3])) {
        func_002B6EB0(e, 0x1B);
    } else {
        func_002B6E30(e);
    }
}

/* item 12 when the life is at most half the maximum (the lower, the likelier) */
//@ func_002B7010 0x2b7010
static int func_002B7010(T2B6E *e, u8 *p) {
    T2B6Bool on;
    f32 cur;
    f32 max;
    f32 f;
    on = 0 < e->fA4;
    if (on) {
        return 0;
    }
    cur = e->f80.f2;
    max = e->f80.f0;
    if (!(2.0f * cur <= max)) {
        return 0;
    }
    f = 1.0f + 0.01f * (50.0f - 100.0f * (cur / max));
    if (!t2b6_chance((int)(f * (u32)p[9]))) {
        return 0;
    }
    func_002561A0(0xC, e->f14);
    func_0020EC00(e);
    return 1;
}

//@ func_002B7170 0x2b7170
static void func_002B7170(T2B6E *e) {
    u8 *p = func_001F96F0(e);
    if (func_002B7010(e, p)) {
        return;
    }
    if (t2b6_chance(p[0])) {
        func_002F63A0(e, 0);
    } else if (t2b6_chance(p[3])) {
        func_002B6EF0(e, p);
    } else if (t2b6_chance(p[1])) {
        func_002F63A0(e, 1);
    } else {
        func_0020EC00(e);
    }
}

//@ func_002B7290 0x2b7290
void func_002B7290(T2B6E *e) {
    switch (e->f7C) {
    case 0:
        func_002B7170(e);
        break;
    case 1:
        func_00243530(e, 1);
        break;
    case 2:
    case 3:
        func_00243600(e, 1);
        break;
    }
}

/* the kind's target search: from a random entry on, the first active enemy entry (not of the
   side of e's unit, unit not flagged 2) within the squared range r of t, on an open cell,
   at most 3 map cells away from t's cell; the copies are vu0CopyVector (lq / sq a2, a plain
   struct copy loses a stack slot), the side an int (a u8 adds an andi) */
//@ func_002B7310 0x2b7310
int func_002B7310(T2B6E *e, T2B6E *t, f32 r) {
    UnitCell a;
    UnitCell b;
    T2B6XZ xz;
    QVec tp;
    QVec op;
    T2B6E *o;
    u32 i;
    u32 k;
    int side = e->f10->f79;
    vu0CopyVector(&tp, &t->f14->f40);
    func_00191510(&xz, &tp);
    a.x = (int)xz.x / 5000;
    a.z = (int)xz.z / 5000;
    k = t2b6_rand() % 118;
    for (i = 0; i < 118; i++) {
        o = T2B6_E(k + 4);
        if (k < 117) {
            k++;
        } else {
            k = 0;
        }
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
        if (func_0018FA80((s8 *)&a, (s8 *)&b, 0) < 4) {
            t2b6_target(e, o);
            return 1;
        }
    }
    return 0;
}
