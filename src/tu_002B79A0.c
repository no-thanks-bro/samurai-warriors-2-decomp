/* tu_002B79A0: written from scratch in staging (batch 240). The file map's rows tu_002B79A0
   (0x2B79A0-0x2B7E10) and tu_002B7E10 (0x2B7E10-0x2B8110) as one file (4 functions, no
   data); boundary: docs/notes/batch240.md, "Unit boundary".

   The officers' fight routine of character kind 15 (the battle entries of D_004E5BE0.e[],
   types.h Obj4F5940; here the view T2B79E = tu_002413E0.c's T241E, tu_0020ABD0.c's T20AE):
   tu_0020ABD0's func_0020C430 calls the dispatcher func_002B7D80, which first tries the
   charge of func_002B79A0 (at the player of the other side when it is near and its life
   low, and it has no item effect running), then switches on the distance class e->f7C as
   the other kind files do. func_002B7E10 is the target search of kinds 14 and 15
   (tu_0020ABD0's func_0020CFF0 calls it for both): the nearest and the second-nearest enemy
   entry within the range r whose map cell is at most 3 steps away; the second is taken
   when the nearest is busy with a target that is fighting.

   No data of its own; everything is game state owned elsewhere. */

#include "common.h"
#include "types.h"          /* Chara, QVec, Unit88, UnitCell, D_004E5BE0, D_004DEAB0,
                               func_00191510 */
#include "macros.h"         /* SPR, MIN */
#include "vu0.h"            /* vu0SubVector, vu0Distance2XZ, vu0CopyVector */
#include "Field.h"          /* func_0018FA80 */

/* ---- types ---- */

/* an x / z pair (copied with ld / sd; tu_002413E0.c's T241XZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T2B79XZ;

/* the life block of a battle entry (+0x80; tu_002413E0.c's T241Life) */
typedef struct {
    s16 f0;             /* 0x80 life maximum */
    s16 f2;             /* 0x82 life */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 musou maximum */
    s16 f8;             /* 0x88 musou */
} T2B79Life;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_002413E0.c's T241E) */
typedef struct T2B79E {
    struct T2B79E *f00; /* 0x00 */
    struct T2B79E *f04; /* 0x04 */
    struct T2B79E *f08; /* 0x08 the entry it targets */
    struct T2B79E *f0C; /* 0x0C */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T2B79XZ f18;        /* 0x18 */
    QVec f20;           /* 0x20 goal position */
    T2B79XZ f30;        /* 0x30 */
    u8 pad38[0x78 - 0x38];
    u16 f78;            /* 0x78 timer */
    u8 pad7A;
    u8 f7B;             /* 0x7B */
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E[2];
    T2B79Life f80;      /* 0x80 */
    u8 pad8A[0xB8 - 0x8A];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T2B79E; /* 0xC0 */

#define T2B79_E(k) ((T2B79E *)&D_004E5BE0.e[k])

extern T2B79E D_004F5C40[];         /* = D_004E5BE0.e[4], the officers (a splat label) */

/* a player of the game state (types.h GsPlayer; tu_001A1EB0.c's T1APl) */
typedef struct {
    u8 pad00[0x20];
    u32 f20[5];         /* 0x20 item-effect timers */
    u8 pad34[0x48 - 0x34];
} T2B79Pl; /* 0x48 */

/* the game state D_004DEAB0 as this unit reads it (types.h GameState) */
typedef struct {
    u8 pad0000[0x4340];
    T2B79Pl pl[2];      /* 0x4340 */
} T2B79Gs;

#define T2B79_GS ((T2B79Gs *)&D_004DEAB0)

/* the unit's boolean (tu_002413E0.c's T241Bool): a test stored in it is materialised */
typedef enum { T2B79_FALSE, T2B79_TRUE } T2B79Bool;

/* ---- functions of other units ---- */

u8 *func_001F96F0(T2B79E *e);                       /* tu_001F6F20.c (T1F6E *) */
f32 func_001F9410(T2B79E *e, int b);                /* tu_001F6F20.c */
int func_00190910(QVec *pos, int k);                /* (tu_0020ABD0.c) */
void func_0020D990(T2B79E *e, QVec *d);             /* tu_0020ABD0.c (T20AE *) */
void func_0020D9B0(T2B79E *e, u32 m);
void func_0020D9E0(T2B79E *e, u32 m);
void func_0020EC00(T2B79E *e);
void func_00243530(T2B79E *e, int b);               /* tu_002413E0.c (T241E *) */
void func_00243600(T2B79E *e, int b);
void func_002F5E40(T2B79E *e);                      /* tu_002F5C40.c (T2F5E *) */
void func_002F63A0(T2B79E *e, int b);

/* ---- this unit ---- */

static int func_002B79A0(T2B79E *e);
static void func_002B7C80(T2B79E *e);
void func_002B7D80(T2B79E *e);
int func_002B7E10(T2B79E *e, T2B79E *t, f32 r);

/* ---- helpers (tu_002F5C40.c's forms) ---- */

/* the game's LCG on the scratchpad seed in tu_001D5740.c's form: the result is read back
   from the seed, so a second roll starts from the stored value in a register */
static inline u32 t2b79_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* a chance of n percent: n is evaluated before the seed is read and stored */
static inline int t2b79_chance(u32 n) {
    if (t2b79_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t2b79_state(T2B79E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* set the target entry; a new target clears fBC bit 1 (tu_0020ABD0.c's t20a_target) */
static inline void t2b79_target(T2B79E *e, T2B79E *t) {
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}

/* "p is set", materialised (sltu; beqz) through the unit's boolean */
static inline int t2b79_has(T2B79E *p) {
    T2B79Bool b = p != NULL;
    return b;
}

/* ---- functions ---- */

/* the charge at the player entry (e[0], or e[1] when fB8 bit 5 is clear) */
//@ func_002B79A0 0x2b79a0
static int func_002B79A0(T2B79E *e) {
    QVec d;
    T2B79E *o;
    T2B79Life *l;
    u8 *p;
    f32 r;
    u32 i;
    T2B79Bool low;
    T2B79Bool k;
    if (e->fB8 & 0x20) {
        k = T2B79_FALSE;
    } else {
        k = T2B79_TRUE;
    }
    o = T2B79_E(k);
    if (o->fB8 & 2) {
        return 0;
    }
    r = func_001F9410(e, 1);
    vu0SubVector(&d, &o->f14->f40, &e->f14->f40);
    d.y = 0.0f;
    if (!(vu0Distance2XZ(&d, (void *)0x700000C0) <= r)) {
        return 0;
    }
    p = func_001F96F0(e);
    l = &o->f80;
    /* the tests are stored (slt v1; beqz v1) and l is taken again for the second; the
       timer test's index is (int)i (no pointer IV); n a local of its own (a3 / v1) */
    low = l->f2 < MIN(l->f0 / 4, 50);
    if (low) {
        if (!t2b79_chance(p[9])) {
            return 0;
        }
    } else {
        l = &o->f80;
        low = l->f2 < MIN(l->f0 / 2, 100);
        if (low) {
            {
                u32 n = p[9];
                if (!t2b79_chance(n >> 1)) {
                    return 0;
                }
            }
            for (i = 0; i < 5; i++) {
                if (T2B79_GS->pl[k].f20[(int)i] != 0) {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    }
    t2b79_state(e, 2);
    func_0020D990(e, &d);
    func_0020D9B0(e, 0x1000000);
    func_0020D9E0(e, 1);
    e->fBC |= 0x40000;
    e->f78 = 50;
    return 1;
}

//@ func_002B7C80 0x2b7c80
static void func_002B7C80(T2B79E *e) {
    u8 *p = func_001F96F0(e);
    if (t2b79_chance(p[0])) {
        func_002F63A0(e, 0);
    } else if (t2b79_chance(p[1])) {
        func_002F63A0(e, 1);
    } else if (t2b79_chance(p[3])) {
        func_002F5E40(e);
    } else {
        func_0020EC00(e);
    }
}

//@ func_002B7D80 0x2b7d80
void func_002B7D80(T2B79E *e) {
    if (func_002B79A0(e)) {
        return;
    }
    switch (e->f7C) {
    case 0:
        func_002B7C80(e);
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

/* the target search of kinds 14 and 15: the nearest (e0) and second-nearest (e1) entry */
//@ func_002B7E10 0x2b7e10
int func_002B7E10(T2B79E *e, T2B79E *t, f32 r) {
    UnitCell a;
    UnitCell b;
    T2B79XZ xz;
    QVec tp;
    QVec op;
    u32 i;
    T2B79E *o;
    T2B79E *e0;
    T2B79E *e1;
    T2B79E *c;
    f32 d0;
    f32 d1;
    f32 d;
    f32 s;
    int side = e->f10->f79;
    vu0CopyVector(&tp, &t->f14->f40);
    func_00191510(&xz, &tp);
    a.x = (int)xz.x / 5000;
    a.z = (int)xz.z / 5000;
    e1 = NULL;
    e0 = NULL;
    o = D_004F5C40;
    d0 = r;
    d1 = r;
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
        if (func_00190910(&op, 2)) {
            continue;
        }
        func_00191510(&xz, &op);
        b.x = (int)xz.x / 5000;
        b.z = (int)xz.z / 5000;
        if (func_0018FA80((s8 *)&a, (s8 *)&b, 0) >= 4) {
            continue;
        }
        d = vu0Distance2XZ(&op, &tp);
        c = o;
        if (d < d0) {
            s = d0;
            c = e0;
            d0 = d;
            e0 = o;
            d = s;
        }
        if (d < d1) {
            d1 = d;
            e1 = c;
        }
    }
    /* written as the `||` of the other target: the e0 call comes first (the last test
       branches to the e1 call); the registers follow the declaration order (i, o, e0, e1) */
    if (e0) {
        if (!e1 || !(e0->fB8 & 0x200) || !t2b79_has(e0->f08) || !(e0->f08->fB8 & 0xC)) {
            t2b79_target(e, e0);
        } else {
            t2b79_target(e, e1);
        }
        return 1;
    }
    return 0;
}
