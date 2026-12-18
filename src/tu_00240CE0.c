/* tu_00240CE0: written from scratch in batch 158 (staging), a C unit since batch 157.
   The file map's row 0x240CE0-0x241190 (8 functions); boundary: docs/notes/batch158.md, "Unit boundary"
   (the next row tu_00241190 stays a row of its own).

   The officers' fight routine of character kind 1 (the battle entries of D_004E5BE0.e[],
   types.h Obj4F5940; here the view T240E = tu_002413E0.c's T241E, tu_0020A1F0.c's T20AE):
   tu_0020A1F0's func_0020C430 calls func_002410F0 for kind 1, which switches on the
   distance class e->f7C (0..3) as the kinds of tu_002413E0 do. Its helpers are shared with
   other files: func_00240D20 (tu_002B75C0), func_00240DC0 (tu_0020A1F0's func_0020EC00,
   tu_002B75C0), func_00240E20 (the reach test; tu_002B75C0, tu_002F75C0).

   No data of its own; everything is game state owned elsewhere. */

#include "common.h"
#include "types.h"          /* Chara, QVec, Act, Unit88, D_004E2F94 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector */

/* ---- types ---- */

/* an x / z pair (copied with ld / sd; tu_002413E0.c's T241XZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T240XZ;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_002413E0.c's T241E) */
typedef struct T240E {
    struct T240E *f00;  /* 0x00 */
    struct T240E *f04;  /* 0x04 */
    struct T240E *f08;  /* 0x08 the entry it targets */
    struct T240E *f0C;  /* 0x0C */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T240XZ f18;         /* 0x18 */
    QVec f20;           /* 0x20 goal position */
    T240XZ f30;         /* 0x30 */
    u8 pad38[0x78 - 0x38];
    u16 f78;            /* 0x78 timer */
    u8 pad7A[2];
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E[0xBC - 0x7E];
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T240E; /* 0xC0 */

/* the motion set of a character (Chara.f110; tu_00151020.c's MotSet, StateBattle.c's
   BtlMot) */
typedef struct {
    u8 pad00[0x1C];
    u8 f1C;             /* 0x1C character id */
} T240Mot;

/* ---- functions of other units ---- */

u8 *func_001F96F0(T240E *e);                        /* tu_001F6F20.c (T1F6E *) */
int func_001FC170(QVec *a, QVec *b);                /* StgTexture.c (asm) */
void func_0020D930(T240E *e);                       /* tu_0020A1F0.c (T20AE *) */
void func_0020D9B0(T240E *e, u32 m);
void func_0020D9E0(T240E *e, u32 m);
void func_0020EC00(T240E *e);
void func_00210220(T240E *e);                       /* tu_0020A1F0.c (its last function) */
int func_002436B0(T240E *e);                        /* tu_002413E0.c (T241E *) */

/* ---- this unit ---- */

static void func_00240CE0(T240E *e);
void func_00240D20(T240E *e);
void func_00240DC0(T240E *e);
int func_00240E20(T240E *e);
static void func_00240EB0(T240E *e);
static void func_00240F30(T240E *e);
static void func_002410B0(T240E *e);
void func_002410F0(T240E *e);

/* ---- helpers (tu_002413E0.c's forms) ---- */

/* the game's LCG on the scratchpad seed in tu_001D5740.c's form */
static inline u32 t240_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* a chance of n percent: n is evaluated before the seed is read and stored */
static inline int t240_chance(u32 n) {
    if (t240_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t240_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t240_state(T240E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* the character id of its motion set, 0x3E without one (StateBattle.c's form) */
static inline u8 t240_id(Chara *c) {
    return c->f110 ? ((T240Mot *)c->f110)->f1C : 0x3E;
}

/* ---- functions ---- */

//@ func_00240CE0 0x240ce0
static void func_00240CE0(T240E *e) {
    t240_state(e, 2);
    func_0020D9E0(e, 1);
}

//@ func_00240D20 0x240d20
void func_00240D20(T240E *e) {
    t240_state(e, 1);
    e->fBC &= ~1;
    t240_stop(e->f14);
    func_0020D930(e);
    e->f78 = (t240_rand() & 7) * 8 + 80;
}

//@ func_00240DC0 0x240dc0
void func_00240DC0(T240E *e) {
    t240_state(e, 0);
    e->fBC |= 1;
    t240_stop(e->f14);
    func_0020D9B0(e, 0x40000);
}

//@ func_00240E20 0x240e20
int func_00240E20(T240E *e) {
    Chara *c = e->f14;
    if (!func_001FC170(&c->f40, &e->f08->f14->f40)) {
        t240_stop(c);
        e->fBC &= ~1;
        func_00210220(e);
        return 0;
    }
    return 1;
}

//@ func_00240EB0 0x240eb0
static void func_00240EB0(T240E *e) {
    /* the word read first (before the seed): a volatile read as its own statement pins it
       (guide §6 "Scheduling order of independent chains"); the plain incomplete-array read
       is scheduled after the seed store, a cast view of the game state (GS->f44E4) reads it
       first but colours the roll's registers differently (67.7%) */
    int n = *(volatile int *)D_004E2F94 + 11;
    if (t240_chance(n * 3)) {
        func_00240D20(e);
    } else {
        func_00240F30(e);
    }
}

//@ func_00240F30 0x240f30
static void func_00240F30(T240E *e) {
    u8 *p = func_001F96F0(e);
    Chara *c = e->f14;
    f32 f;
    u8 k;
    int z;
    if (!func_00240E20(e)) {
        return;
    }
    func_00240DC0(e);
    if (e->f08->f14->m.f30->f18 & 0x2800) {
        return;
    }
    /* the materialised `||` (`xori; sltiu; bnez` - `a || b` gives `beq`): an assignment, then
       `if (!z) z = ...` (batch 119's lead); the id is read again for the second test */
    k = t240_id(c);
    z = k == 0x2C;
    if (!z) {
        z = k == 0x1F;
    }
    if (z) {
        f = 1.0f;
    } else {
        k = t240_id(c);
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
    if (t240_chance((int)((int)p[8] * f))) {
        func_00240CE0(e);
    } else {
        func_0020EC00(e);
    }
}

//@ func_002410B0 0x2410b0
static void func_002410B0(T240E *e) {
    if (func_00240E20(e)) {
        func_00240DC0(e);
    }
}

//@ func_002410F0 0x2410f0
void func_002410F0(T240E *e) {
    switch (e->f7C) {
    case 0:
        func_00240EB0(e);
        break;
    case 1:
        func_00240F30(e);
        break;
    case 2:
        func_002410B0(e);
        break;
    case 3:
        if (!func_002436B0(e)) {
            func_002410B0(e);
        }
        break;
    }
}
