/* tu_002B8AF0: written from scratch in staging (batch 240). The file map's rows tu_002B8AF0
   (0x2B8AF0-0x2B8F50) and tu_002B8F50 (0x2B8F50-0x2B9230) as one file (7 functions, no
   data); boundary: docs/notes/batch240.md, "Unit boundary".

   The officers' fight routine of character kind 16 (the battle entries of D_004E5BE0.e[],
   types.h Obj4F5940; here the view T2B8AE = tu_002413E0.c's T241E, tu_0020ABD0.c's T20AE):
   tu_0020ABD0's func_0020C430 calls the dispatcher func_002B8ED0, which switches on the
   distance class e->f7C as the other kind files do; its func_0020ABD0 calls func_002B8C40
   (e, 0) and its func_0020CFF0 the kind's target search func_002B8F50 (the enemy entry
   nearest to the officer itself among those within the range r of the player entry whose
   map cell is at most 3 steps away). The near-class chances grow when the officer's own
   life is under half (func_002B8AF0). Kind 4 (tu_00243DB0.c) calls func_002B8BA0 /
   0x2B8C40 / 0x2B8DF0 too.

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
} __attribute__((aligned(8))) T2B8AXZ;

/* the life block of a battle entry (+0x80; tu_002413E0.c's T241Life) */
typedef struct {
    s16 f0;             /* 0x80 life maximum */
    s16 f2;             /* 0x82 life */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 musou maximum */
    s16 f8;             /* 0x88 musou */
} T2B8ALife;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_002413E0.c's T241E) */
typedef struct T2B8AE {
    struct T2B8AE *f00; /* 0x00 */
    struct T2B8AE *f04; /* 0x04 */
    struct T2B8AE *f08; /* 0x08 the entry it targets */
    struct T2B8AE *f0C; /* 0x0C */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T2B8AXZ f18;        /* 0x18 */
    QVec f20;           /* 0x20 goal position */
    T2B8AXZ f30;        /* 0x30 */
    u8 pad38[0x78 - 0x38];
    u16 f78;            /* 0x78 timer */
    u8 pad7A;
    u8 f7B;             /* 0x7B */
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E[2];
    T2B8ALife f80;      /* 0x80 */
    u8 pad8A[0xB8 - 0x8A];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T2B8AE; /* 0xC0 */

#define T2B8A_E(k) ((T2B8AE *)&D_004E5BE0.e[k])

extern T2B8AE D_004F5C40[];         /* = D_004E5BE0.e[4], the officers (a splat label) */

/* the unit's boolean (tu_002413E0.c's T241Bool): a test stored in it is materialised */
typedef enum { T2B8A_FALSE, T2B8A_TRUE } T2B8ABool;

/* ---- functions of other units ---- */

u8 *func_001F96F0(T2B8AE *e);                       /* tu_001F6F20.c (T1F6E *) */
int func_00190910(QVec *pos, int k);                /* (tu_0020ABD0.c) */
void func_0020D840(T2B8AE *e, int k);               /* tu_0020ABD0.c (T20AE *) */
void func_0020D890(T2B8AE *e);
void func_0020EC00(T2B8AE *e);
void func_00242A10(T2B8AE *e, u16 t);               /* tu_002413E0.c (T241E *) */
void func_00243600(T2B8AE *e, int b);
void func_00278750(T2B8AE *e, int k);               /* tu_00277F50 */

/* ---- this unit ---- */

static int func_002B8AF0(T2B8AE *e, int n);
void func_002B8BA0(T2B8AE *e);
void func_002B8C40(T2B8AE *e, int k);
static void func_002B8CD0(T2B8AE *e);
void func_002B8DF0(T2B8AE *e);
void func_002B8ED0(T2B8AE *e);
int func_002B8F50(T2B8AE *e, T2B8AE *t, f32 r);

/* ---- helpers (tu_002F5C40.c's forms) ---- */

/* the game's LCG on the scratchpad seed in tu_001D5740.c's form: the result is read back
   from the seed, so a second roll starts from the stored value in a register */
static inline u32 t2b8a_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* a chance of n percent: n is evaluated before the seed is read and stored */
static inline int t2b8a_chance(u32 n) {
    if (t2b8a_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t2b8a_state(T2B8AE *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* set the target entry; a new target clears fBC bit 1 (tu_0020ABD0.c's t20a_target) */
static inline void t2b8a_target(T2B8AE *e, T2B8AE *t) {
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}

/* ---- functions ---- */

/* a chance n raised when its own life is under half (at most 50); static and above its
   caller: func_002B8CD0 keeps p in a3 across the call */
//@ func_002B8AF0 0x2b8af0
static int func_002B8AF0(T2B8AE *e, int n) {
    f32 cur = e->f80.f2;
    f32 max = e->f80.f0;
    if (2.0f * cur < max) {
        n += (int)(n * (0.02f * (50.0f - 100.0f * (cur / max))));
        n = (n > 50) ? 50 : n;      /* the game's MIN (an if gives one branch less) */
    }
    return n;
}

//@ func_002B8BA0 0x2b8ba0
void func_002B8BA0(T2B8AE *e) {
    u8 *p = func_001F96F0(e);
    if (t2b8a_chance(p[4])) {
        t2b8a_state(e, 2);
        func_00278750(e, 2);
    } else {
        func_00242A10(e, 40);
    }
}

//@ func_002B8C40 0x2b8c40
void func_002B8C40(T2B8AE *e, int k) {
    int m;
    t2b8a_state(e, 2);
    if (k) {
        m = 0x1000001;
    } else if (t2b8a_rand() % 100 < 50) {
        m = 1;
    } else {
        m = 2;
    }
    func_0020D840(e, m);
}

//@ func_002B8CD0 0x2b8cd0
static void func_002B8CD0(T2B8AE *e) {
    u8 *p = func_001F96F0(e);
    if (t2b8a_chance(func_002B8AF0(e, p[0]))) {
        func_002B8C40(e, 0);
    } else if (t2b8a_chance(func_002B8AF0(e, p[1]))) {
        func_002B8C40(e, 1);
    } else if (t2b8a_chance(p[3])) {
        func_002B8BA0(e);
    } else {
        func_0020EC00(e);
    }
}

//@ func_002B8DF0 0x2b8df0
void func_002B8DF0(T2B8AE *e) {
    T2B8AE *t = e->f08;
    u8 *p;
    T2B8ABool has;
    if (!t) {
        return;
    }
    p = func_001F96F0(e);
    has = t->f0C != NULL;
    if (!has && t2b8a_chance(p[6])) {
        t2b8a_state(e, 2);
        func_00278750(e, 2);
        return;
    }
    func_0020D890(e);
    t2b8a_state(e, 1);
}

//@ func_002B8ED0 0x2b8ed0
void func_002B8ED0(T2B8AE *e) {
    switch (e->f7C) {
    case 0:
        func_002B8CD0(e);
        break;
    case 1:
        func_002B8DF0(e);
        break;
    case 2:
    case 3:
        func_00243600(e, 1);
        break;
    }
}

/* the target search of kind 16: the entry nearest to the officer itself */
//@ func_002B8F50 0x2b8f50
int func_002B8F50(T2B8AE *e, T2B8AE *t, f32 r) {
    UnitCell a;
    UnitCell b;
    T2B8AXZ xz;
    QVec ep;
    QVec tp;
    QVec op;
    u32 i;
    T2B8AE *o;
    T2B8AE *sel;
    f32 best;
    f32 d;
    int side = e->f10->f79;
    vu0CopyVector(&ep, &e->f14->f40);
    vu0CopyVector(&tp, &t->f14->f40);
    func_00191510(&xz, &tp);
    a.x = (int)xz.x / 5000;
    a.z = (int)xz.z / 5000;
    sel = NULL;
    o = D_004F5C40;
    best = SPR(f32, 0x170);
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
        d = vu0Distance2XZ(&op, &ep);
        if (d < best) {
            best = d;
            sel = o;
        }
    }
    if (sel) {
        t2b8a_target(e, sel);
        return 1;
    }
    return 0;
}
