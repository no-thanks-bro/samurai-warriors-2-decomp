/* tu_0033BAB0: written from scratch in staging (batch 186, harness only; promoted in batch 187). The file map's row
   0x33BAB0-0x33BE60 (5 functions); boundary: docs/notes/batch186.md, "Unit boundary -
   tu_0033BAB0".

   The officers' fight routine of one character kind (the battle entries of D_004E5BE0.e[],
   types.h Obj4F5940; here the view T33BE = tu_0020ABD0.c's T20AE, tu_00241190.c's T2411E):
   tu_0020ABD0's func_0020C430 calls the dispatcher func_0033BDC0, which switches on the
   distance class e->f7C (0..3) as the other kind files do (tu_00241190.c's func_00241300 is
   its twin). The kind's own steps: func_0033BAB0 (state 2: attack, or a fallback),
   func_0033BB40 (class 0: chances from the kind's table), func_0033BC40 (class 1: stop and
   face the target), func_0033BCA0 (class 2 / 3: stop, and chase the target unless it is
   ahead within 45 degrees).

   No data of its own. */

#include "common.h"
#include "types.h"          /* Chara, QVec, Unit88 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector, vu0SubVector, vu0Normalize, vu0InnerProduct */

/* ---- types ---- */

/* an x / z pair (copied with ld / sd; tu_0020ABD0.c's T20AXZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T33BXZ;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_0020ABD0.c's T20AE) */
typedef struct T33BE {
    struct T33BE *f00;  /* 0x00 */
    struct T33BE *f04;  /* 0x04 */
    struct T33BE *f08;  /* 0x08 the entry it targets */
    struct T33BE *f0C;  /* 0x0C */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T33BXZ f18;         /* 0x18 */
    QVec f20;           /* 0x20 goal position */
    T33BXZ f30;         /* 0x30 */
    u8 pad38[0x78 - 0x38];
    u16 f78;            /* 0x78 timer */
    u8 pad7A[2];
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E[0xBC - 0x7E];
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T33BE; /* 0xC0 */

/* tu_0020ABD0.c's boolean enum: a test stored in it is materialised before the branch */
typedef enum { T33B_FALSE, T33B_TRUE } T33BBool;

/* ---- functions of other units ---- */

u8 *func_001F96F0(T33BE *e);                        /* tu_001F6F20.c (T1F6E *) */
void func_0020D840(T33BE *e, int k);                /* tu_0020ABD0.c (T20AE *), parked */
void func_0020D890(T33BE *e);                       /* tu_0020ABD0.c (T20AE *) */
void func_0020D9B0(T33BE *e, u32 m);                /* tu_0020ABD0.c (T20AE *) */
void func_0020EC00(T33BE *e);                       /* tu_0020ABD0.c (T20AE *) */
void func_00242A10(T33BE *e, u16 t);                /* tu_002413E0.c (T241E *) */
int func_002436B0(T33BE *e);                        /* tu_002413E0.c (T241E *) */
int func_0024A700(Chara *c);                        /* tu_0024A2C0 (asm; tu_002413E0.c) */

/* ---- this unit ---- */

static void func_0033BAB0(T33BE *e, int k);
static void func_0033BB40(T33BE *e);
static void func_0033BC40(T33BE *e);
static void func_0033BCA0(T33BE *e);
void func_0033BDC0(T33BE *e);

/* ---- helpers (tu_0020ABD0.c's / tu_00241190.c's forms) ---- */

/* the game's LCG on the scratchpad seed */
static inline u32 t33b_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* a chance of n percent */
static inline int t33b_chance(u32 n) {
    if (t33b_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t33b_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t33b_state(T33BE *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* ---- functions ---- */

/* state 2: k set - attack (func_0020D840 mode 2); else stop where the character may, or
   fall back to mode 1 */
//@ func_0033BAB0 0x33bab0
static void func_0033BAB0(T33BE *e, int k) {
    t33b_state(e, 2);
    if (k) {
        func_0020D840(e, 2);
        return;
    }
    if (func_0024A700(e->f14)) {
        t33b_stop(e->f14);
    } else {
        func_0020D840(e, 1);
    }
}

/* distance class 0: by the kind's chances p[0] / p[1] / p[3] */
//@ func_0033BB40 0x33bb40
static void func_0033BB40(T33BE *e) {
    u8 *p = func_001F96F0(e);
    if (t33b_chance(p[0])) {
        func_0033BAB0(e, 0);
        return;
    }
    if (t33b_chance(p[1])) {
        func_0033BAB0(e, 1);
    } else if (t33b_chance(p[3])) {
        func_00242A10(e, 0x3C);
    } else {
        func_0020EC00(e);
    }
}

/* distance class 1: stop, face the target */
//@ func_0033BC40 0x33bc40
static void func_0033BC40(T33BE *e) {
    T33BBool has;
    t33b_state(e, 0);
    t33b_stop(e->f14);
    has = e->f08 != NULL;
    if (has) {
        func_0020D890(e);
    }
}

/* distance class 2: stop; chase the target (flag 0x80000) unless it is in front within
   45 degrees (cos^2 >= 0.5) */
//@ func_0033BCA0 0x33bca0
static void func_0033BCA0(T33BE *e) {
    T33BBool has;
    QVec d;
    f32 c;
    t33b_state(e, 0);
    t33b_stop(e->f14);
    has = e->f08 != NULL;
    if (has) {
        vu0SubVector(&d, &e->f08->f14->f90, &e->f14->f90);
        d.y = 0.0f;
        vu0Normalize(&d, &d);
        c = vu0InnerProduct(&d, &e->f14->f70);
        if (c < 0.0f || c * c < 0.5f) {
            return;
        }
    }
    func_0020D9B0(e, 0x80000);
}

/* the kind's routine: by the distance class */
//@ func_0033BDC0 0x33bdc0
void func_0033BDC0(T33BE *e) {
    switch (e->f7C) {
    case 0:
        func_0033BB40(e);
        break;
    case 1:
        func_0033BC40(e);
        break;
    case 2:
        func_0033BCA0(e);
        break;
    case 3:
        if (!func_002436B0(e)) {
            func_0033BCA0(e);
        }
        break;
    }
}
