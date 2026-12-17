/* tu_002B9230: written from scratch in staging (batch 240). The file map's rows tu_002B9230
   (0x2B9230-0x2B9520) and tu_002B9520 (0x2B9520-0x2B9890) as one file (4 functions, no
   data); boundary: docs/notes/batch240.md, "Unit boundary". The next row is ObjAction's.

   The officers' fight routine of character kind 12 (the battle entries of D_004E5BE0.e[],
   types.h Obj4F5940; here the view T2B92E = tu_002413E0.c's T241E, tu_0020ABD0.c's T20AE):
   tu_0020ABD0's func_0020C430 calls the dispatcher func_002B94A0, which switches on the
   distance class e->f7C as the other kind files do; its func_0020CFF0 calls the kind's
   target search func_002B9520 (the nearest and second-nearest enemy entry to the officer
   itself among those within the range r of the player entry whose map cell is at most 3
   steps away; the second is taken when the nearest is busy with a target that is
   fighting). The near-class routine first tries the item use of func_002B9230 (item 8 or
   9 when the player's life is under a quarter, at most 50).

   No data of its own; everything is game state owned elsewhere. */

#include "common.h"
#include "types.h"          /* Chara, QVec, Unit88, UnitCell, D_004E5BE0, func_00191510 */
#include "macros.h"         /* SPR, MIN */
#include "vu0.h"            /* vu0Distance2XZ, vu0CopyVector */
#include "Field.h"          /* func_0018FA80 */

/* ---- types ---- */

/* an x / z pair (copied with ld / sd; tu_002413E0.c's T241XZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T2B92XZ;

/* the life block of a battle entry (+0x80; tu_002413E0.c's T241Life) */
typedef struct {
    s16 f0;             /* 0x80 life maximum */
    s16 f2;             /* 0x82 life */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 musou maximum */
    s16 f8;             /* 0x88 musou */
} T2B92Life;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_002413E0.c's T241E) */
typedef struct T2B92E {
    struct T2B92E *f00; /* 0x00 */
    struct T2B92E *f04; /* 0x04 */
    struct T2B92E *f08; /* 0x08 the entry it targets */
    struct T2B92E *f0C; /* 0x0C */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T2B92XZ f18;        /* 0x18 */
    QVec f20;           /* 0x20 goal position */
    T2B92XZ f30;        /* 0x30 */
    u8 pad38[0x78 - 0x38];
    u16 f78;            /* 0x78 timer */
    u8 pad7A;
    u8 f7B;             /* 0x7B */
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E[2];
    T2B92Life f80;      /* 0x80 */
    u8 pad8A[0xA4 - 0x8A];
    u16 fA4;            /* 0xA4 (no item use while nonzero) */
    u8 padA6[0xB8 - 0xA6];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T2B92E; /* 0xC0 */

#define T2B92_E(k) ((T2B92E *)&D_004E5BE0.e[k])

extern T2B92E D_004F5C40[];         /* = D_004E5BE0.e[4], the officers (a splat label) */

/* the unit's boolean (tu_002413E0.c's T241Bool): a test stored in it is materialised */
typedef enum { T2B92_FALSE, T2B92_TRUE } T2B92Bool;

/* ---- functions of other units ---- */

u8 *func_001F96F0(T2B92E *e);                       /* tu_001F6F20.c (T1F6E *) */
int func_00190910(QVec *pos, int k);                /* (tu_0020ABD0.c) */
void func_0020EC00(T2B92E *e);                      /* tu_0020ABD0.c (T20AE *) */
void func_00243530(T2B92E *e, int b);               /* tu_002413E0.c (T241E *) */
void func_00243600(T2B92E *e, int b);
void func_002561A0(int k, Chara *c);                /* ItemModel.c */
void func_002F5E40(T2B92E *e);                      /* tu_002F5C40.c (T2F5E *) */
void func_002F63A0(T2B92E *e, int b);

/* ---- this unit ---- */

static int func_002B9230(T2B92E *e, u8 *p);
static void func_002B9380(T2B92E *e);
void func_002B94A0(T2B92E *e);
int func_002B9520(T2B92E *e, T2B92E *t, f32 r);

/* ---- helpers (tu_002F5C40.c's forms) ---- */

/* the game's LCG on the scratchpad seed in tu_001D5740.c's form: the result is read back
   from the seed, so a second roll starts from the stored value in a register */
static inline u32 t2b92_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* the same roll without the 16-bit mask (tu_002F5C40.c's t2f5_roll, a coin flip) */
static inline u32 t2b92_roll(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return SPR(u32, 0x15C) >> 16;
}

/* a chance of n percent: n is evaluated before the seed is read and stored */
static inline int t2b92_chance(u32 n) {
    if (t2b92_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* set the target entry; a new target clears fBC bit 1 (tu_0020ABD0.c's t20a_target) */
static inline void t2b92_target(T2B92E *e, T2B92E *t) {
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}

/* "p is set", materialised (sltu; beqz) through the unit's boolean */
static inline int t2b92_has(T2B92E *p) {
    T2B92Bool b = p != NULL;
    return b;
}

/* ---- functions ---- */

/* the item use: item 8 or 9 (a coin flip) when the player entry's life (e[0], or e[1] when
   fB8 bit 5 is clear) is under a quarter of its maximum (at most 50) */
//@ func_002B9230 0x2b9230
static int func_002B9230(T2B92E *e, u8 *p) {
    T2B92Life *l;
    T2B92Bool on;
    T2B92Bool k;
    T2B92Bool low;
    if (!t2b92_chance(p[9])) {
        return 0;
    }
    on = 0 < e->fA4;
    if (on) {
        return 0;
    }
    if (e->fB8 & 0x20) {
        k = T2B92_FALSE;
    } else {
        k = T2B92_TRUE;
    }
    l = &T2B92_E(k)->f80;
    /* the test is stored (slt v1; bnez v1), as tu_002B79A0.c's func_002B79A0; the coin is
       written `== 0 ? 8 : 9` (the 8 comes first) */
    low = l->f2 < MIN(l->f0 / 4, 50);
    if (!low) {
        return 0;
    }
    func_002561A0((t2b92_roll() & 1) == 0 ? 8 : 9, e->f14);
    func_0020EC00(e);
    return 1;
}

//@ func_002B9380 0x2b9380
static void func_002B9380(T2B92E *e) {
    u8 *p = func_001F96F0(e);
    if (func_002B9230(e, p)) {
        return;
    }
    if (t2b92_chance(p[0])) {
        func_002F63A0(e, 0);
    } else if (t2b92_chance(p[1])) {
        func_002F63A0(e, 1);
    } else if (t2b92_chance(p[3])) {
        func_002F5E40(e);
    } else {
        func_0020EC00(e);
    }
}

//@ func_002B94A0 0x2b94a0
void func_002B94A0(T2B92E *e) {
    switch (e->f7C) {
    case 0:
        func_002B9380(e);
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

/* the target search of kind 12: the nearest (e0) and second-nearest (e1) entry to itself */
//@ func_002B9520 0x2b9520
int func_002B9520(T2B92E *e, T2B92E *t, f32 r) {
    UnitCell a;
    UnitCell b;
    T2B92XZ xz;
    QVec ep;
    QVec tp;
    QVec op;
    u32 i;
    T2B92E *o;
    T2B92E *e0;
    T2B92E *e1;
    T2B92E *c;
    f32 d0;
    f32 d1;
    f32 d;
    f32 s;
    int side = e->f10->f79;
    vu0CopyVector(&ep, &e->f14->f40);
    vu0CopyVector(&tp, &t->f14->f40);
    func_00191510(&xz, &tp);
    a.x = (int)xz.x / 5000;
    a.z = (int)xz.z / 5000;
    e1 = NULL;
    e0 = NULL;
    o = D_004F5C40;
    d1 = SPR(f32, 0x170);
    d0 = d1;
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
    /* the `||` of the other target, as tu_002B79A0.c's func_002B7E10 */
    if (e0) {
        if (!e1 || !(e0->fB8 & 0x200) || !t2b92_has(e0->f08) || !(e0->f08->fB8 & 0xC)) {
            t2b92_target(e, e0);
        } else {
            t2b92_target(e, e1);
        }
        return 1;
    }
    return 0;
}
