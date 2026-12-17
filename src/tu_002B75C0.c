/* tu_002B75C0: written from scratch in staging (batch 240). The file map's row tu_002B75C0
   (0x2B75C0-0x2B79A0, 4 functions, no data); boundary: docs/notes/batch240.md, "Unit
   boundary".

   The officers' fight routine of character kind 14 (the battle entries of D_004E5BE0.e[],
   types.h Obj4F5940; here the view T2B75E = tu_002413E0.c's T241E, tu_0020ABD0.c's T20AE):
   tu_0020ABD0's func_0020C430 calls the dispatcher func_002B7920, which switches on the
   distance class e->f7C (0..3) as the other kind files do (the kind's target search is
   kind 15's func_002B7E10, tu_0020ABD0's func_0020CFF0 calls it for both kinds). The middle
   class (func_002B76E0) is tu_00240CE0.c's func_00240F30 with a factor for the player's
   life: the lower the life of the player it fights, the likelier the attack
   (func_002B75C0). Its helpers func_00240D20 / func_00240DC0 / func_00240E20 are kind 1's.

   No data of its own; everything is game state owned elsewhere. */

#include "common.h"
#include "types.h"          /* Chara, QVec, Act, Unit88, D_004E5BE0 */
#include "macros.h"         /* SPR */

/* ---- types ---- */

/* an x / z pair (copied with ld / sd; tu_002413E0.c's T241XZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T2B75XZ;

/* the life block of a battle entry (+0x80; tu_002413E0.c's T241Life) */
typedef struct {
    s16 f0;             /* 0x80 life maximum */
    s16 f2;             /* 0x82 life */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 musou maximum */
    s16 f8;             /* 0x88 musou */
} T2B75Life;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_002413E0.c's T241E) */
typedef struct T2B75E {
    struct T2B75E *f00; /* 0x00 */
    struct T2B75E *f04; /* 0x04 */
    struct T2B75E *f08; /* 0x08 the entry it targets */
    struct T2B75E *f0C; /* 0x0C */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T2B75XZ f18;        /* 0x18 */
    QVec f20;           /* 0x20 goal position */
    T2B75XZ f30;        /* 0x30 */
    u8 pad38[0x78 - 0x38];
    u16 f78;            /* 0x78 timer */
    u8 pad7A;
    u8 f7B;             /* 0x7B */
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E[2];
    T2B75Life f80;      /* 0x80 */
    u8 pad8A[0xB8 - 0x8A];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T2B75E; /* 0xC0 */

#define T2B75_E(k) ((T2B75E *)&D_004E5BE0.e[k])

/* the motion set of a character (Chara.f110; tu_00240CE0.c's T240Mot) */
typedef struct {
    u8 pad00[0x1C];
    u8 f1C;             /* 0x1C character id */
} T2B75Mot;

/* ---- functions of other units ---- */

u8 *func_001F96F0(T2B75E *e);                       /* tu_001F6F20.c (T1F6E *) */
void func_0020D9E0(T2B75E *e, u32 m);               /* tu_0020ABD0.c (T20AE *) */
void func_0020EC00(T2B75E *e);
void func_00240D20(T2B75E *e);                      /* tu_00240CE0.c (T240E *) */
void func_00240DC0(T2B75E *e);
int func_00240E20(T2B75E *e);
void func_00243600(T2B75E *e, int b);               /* tu_002413E0.c (T241E *) */

/* ---- this unit ---- */

static void func_002B75C0(T2B75E *e);
static void func_002B7660(T2B75E *e);
static void func_002B76E0(T2B75E *e);
void func_002B7920(T2B75E *e);

/* ---- helpers (tu_002F5C40.c's forms) ---- */

/* the game's LCG on the scratchpad seed in tu_001D5740.c's form: the result is read back
   from the seed, so a second roll starts from the stored value in a register */
static inline u32 t2b75_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* a chance of n percent: n is evaluated before the seed is read and stored */
static inline int t2b75_chance(u32 n) {
    if (t2b75_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t2b75_state(T2B75E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* the character id of its motion set, 0x3E without one (tu_00240CE0.c's t240_id) */
static inline u8 t2b75_id(Chara *c) {
    return c->f110 ? ((T2B75Mot *)c->f110)->f1C : 0x3E;
}

/* ---- functions ---- */

//@ func_002B75C0 0x2b75c0
static void func_002B75C0(T2B75E *e) {
    u8 *p = func_001F96F0(e);
    t2b75_state(e, 2);
    if (t2b75_chance(p[1])) {
        func_0020D9E0(e, 2);
    } else {
        func_0020D9E0(e, 1);
    }
}

//@ func_002B7660 0x2b7660
static void func_002B7660(T2B75E *e) {
    u8 *p = func_001F96F0(e);
    if (t2b75_chance(p[3])) {
        func_00240D20(e);
    } else {
        func_002B76E0(e);
    }
}

//@ func_002B76E0 0x2b76e0
static void func_002B76E0(T2B75E *e) {
    u8 *p = func_001F96F0(e);
    Chara *c;
    T2B75Life *l;
    f32 f;
    f32 g;
    u32 m;
    u8 k;
    int z;
    int n;
    if (!func_00240E20(e)) {
        return;
    }
    func_00240DC0(e);
    m = e->f08->f14->m.f30->f18;
    if ((m & 0x800) || (m & 0x2000)) {
        return;
    }
    c = e->f14;
    /* tu_00240CE0.c's func_00240F30: the materialised `||`, the id read again */
    k = t2b75_id(c);
    z = k == 0x2C;
    if (!z) {
        z = k == 0x1F;
    }
    if (z) {
        f = 1.0f;
    } else {
        k = t2b75_id(c);
        z = k == 0x2D;
        if (!z) {
            z = k == 0x1E;
        }
        if (z) {
            f = 0.5f;
        } else {
            f = 1.0f;
        }
    }
    if (c->f14E == 3) {
        l = &T2B75_E(1)->f80;
    } else {
        l = &T2B75_E(0)->f80;
    }
    /* the cast keeps mul.s + sub.s (plain gives adda.s / msub.s); the `||` above is one
       return in the original (two ifs give one bnez less) */
    if (l->f2 <= l->f0 / 2) {
        g = (50.0f - (f32)(100.0f * ((f32)l->f2 / (f32)l->f0))) / 50.0f;
    } else {
        g = 0.0f;
    }
    n = (int)((int)p[8] * f);
    n += (int)(n * g);
    if (t2b75_chance(n)) {
        func_002B75C0(e);
    } else {
        func_0020EC00(e);
    }
}

//@ func_002B7920 0x2b7920
void func_002B7920(T2B75E *e) {
    switch (e->f7C) {
    case 0:
        func_002B7660(e);
        break;
    case 1:
        func_002B76E0(e);
        break;
    case 2:
    case 3:
        func_00243600(e, 1);
        break;
    }
}
