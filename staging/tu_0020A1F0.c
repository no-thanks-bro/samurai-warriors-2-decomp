/* tu_0020A1F0: written from scratch in staging (batch 236). The file map's row
   0x20A1F0-0x20ABD0 (9 functions, no data); boundary: docs/notes/batch236.md, "Unit boundary"
   (it calls tu_0020ABD0.c's func_0020D840 / D890 / D930 / D990 / EC00 and tu_0020ABD0.c's
   func_0020C650 calls its func_0020AA80: a candidate head of tu_0020ABD0.c).

   The timed reactions of a battle entry (D_004E5BE0.e[], tu_0020ABD0.c's T20AE): func_0020AA80
   picks one by the entry's reaction bits (fBC bits 6..18) - 0x200 step aside (func_0020A5E0),
   0x4000 (func_0020A560), 0x10000 wait (func_0020A500), 0x40 / 0x80 / 0x100 the guard
   (func_0020A980 / 0x20A8F0 / 0x20A880), 0x8000 (tu_002413E0's func_00241AA0), 0x20000
   (func_0020A3D0) and 0x40000 the item use (func_0020A1F0); with none of them set it calls
   func_0020EC00 when the character runs no attack. Each ends by stopping the character and
   clearing its bit (or the whole field with the state byte). */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* Chara, D_004E5BE0, QVec */
#include "vu0.h"            /* vu0CopyVector, vu0SubVector, vu0DistanceXZ, vu0OuterProduct, vu0ScaleVector */

/* ---- types ---- */

/* tu_0020ABD0.c's boolean enum (T20ABool): a test stored in it is materialised before the
   branch */
typedef enum { T20A1_FALSE, T20A1_TRUE } T20A1Bool;

/* the life block of a battle entry (+0x80; tu_0020ABD0.c's T20ALife and two more halfwords) */
typedef struct {
    s16 f0;             /* 0x80 maximum */
    s16 f2;             /* 0x82 current */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 */
    s16 f8;             /* 0x88 */
} T20A1Life;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_0020ABD0.c's T20AE) */
typedef struct T20A1E {
    struct T20A1E *f00; /* 0x00 */
    struct T20A1E *f04; /* 0x04 next */
    struct T20A1E *f08; /* 0x08 the entry it targets */
    struct T20A1E *f0C; /* 0x0C */
    void *f10;          /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x6C - 0x18];
    int f6C;            /* 0x6C */
    u8 pad70[4];
    int f74;            /* 0x74 */
    u16 f78;            /* 0x78 timer */
    u8 pad7A;
    u8 f7B;             /* 0x7B kind */
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E[2];
    T20A1Life f80;      /* 0x80 */
    u8 pad8A[0xB8 - 0x8A];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 the reaction field, cleared with the state) */
} T20A1E; /* 0xC0 */

#define T20A1_E(k) ((T20A1E *)&D_004E5BE0.e[k])

/* ---- other units' functions ---- */

void func_002561A0(int k, Chara *c);        /* ItemModel.c */
void func_0025C3B0(int k, Chara *c);        /* tu_00258A10.c */
int func_00278BB0(T20A1E *e);               /* tu_00277F50 (asm) */
void func_00241AA0(T20A1E *e);              /* tu_002413E0.c (T241E *) */
void func_0020D840(T20A1E *e, int k);       /* tu_0020ABD0.c (T20AE *) */
void func_0020D890(T20A1E *e);              /* tu_0020ABD0.c */
void func_0020D930(T20A1E *e);              /* tu_0020ABD0.c */
void func_0020D990(T20A1E *e, QVec *d);     /* tu_0020ABD0.c */
void func_0020EC00(T20A1E *e);              /* tu_0020ABD0.c */

/* ---- this unit's functions ---- */

void func_0020A1F0(T20A1E *e);
void func_0020A3D0(T20A1E *e);
void func_0020A500(T20A1E *e);
void func_0020A560(T20A1E *e);
void func_0020A5E0(T20A1E *e);
void func_0020A880(T20A1E *e);
void func_0020A8F0(T20A1E *e);
void func_0020A980(T20A1E *e);
void func_0020AA80(T20A1E *e);

/* ---- helpers (tu_0020ABD0.c's) ---- */

/* the game's LCG on the scratchpad seed, without the 0xFFFF mask (tu_0020ABD0.c's t20a_rand16) */
static inline u32 t20a1_rand16(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return x >> 16;
}

/* the same LCG as one expression: the seed stored, then read back (the stored value stays in a
   register for the next draw and the store moves into the branch's delay slot; func_0020A5E0) */
#define T20A1_RAND() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039, (SPR(u32, 0x15C) >> 16) & 0xFFFF)
#define T20A1_RAND16() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039, SPR(u32, 0x15C) >> 16)

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t20a1_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t20a1_state(T20A1E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* ---- functions ---- */

/* 0x40000: use an item on the player's character (8 / 9 / 10 / 12 at random, 0 when its life
   is under a quarter of the maximum, at most 50) */
/* func_0020A1F0: asm -- PARKED best 93.2% (register only: a0 / a1 swap of the life pointer and the clamped quarter), staging/nonmatching/tu_0020A1F0/func_0020A1F0.c */

/* 0x20000 */
//@ func_0020A3D0 0x20a3d0
void func_0020A3D0(T20A1E *e)
{
    Chara *c = e->f14;
    T20A1Life *l;
    int k;
    if (c->m.f30->f18 & 0x800) {
        e->fBC &= ~0x20000;
        func_0025C3B0(0xB, c);
        t20a1_stop(c);
        t20a1_state(e, 0);
        return;
    }
    l = &e->f80;
    if (e->f78 > 0 && (T20A1Bool)(l->f6 > l->f8)) {
        return;
    }
    e->fBC &= ~0x20000;
    func_0025C3B0(0xB, c);
    t20a1_stop(c);
    func_002561A0((t20a1_rand16() & 1) == 0 ? 8 : 9, c);
}

/* 0x10000: wait */
//@ func_0020A500 0x20a500
void func_0020A500(T20A1E *e)
{
    if (e->f78 > 0) {
        func_0020D930(e);
        return;
    }
    e->fBC &= ~0x10000;
    t20a1_stop(e->f14);
}

/* 0x4000 */
//@ func_0020A560 0x20a560
void func_0020A560(T20A1E *e)
{
    Chara *c = e->f14;
    if (e->f78 != 0 && func_00278BB0(e)) {
        return;
    }
    e->fBC &= ~0x4000;
    e->f6C = 0;
    e->f74 = -1;
    t20a1_stop(c);
}

/* 0x200: step aside from the target (back, to the side or the other side at random by the
   distance class) */

//@ func_0020A5E0 0x20a5e0
void func_0020A5E0(T20A1E *e)
{
    QVec d;
    f32 r;
    int q;
    int p;
    if (e->f78 > 0) {
        r = vu0DistanceXZ(&e->f08->f14->f40, &e->f14->f40);
        vu0SubVector(&d, &e->f08->f14->f40, &e->f14->f40);
        d.y = 0.0f;
        if (!(e->fBC & 0x3C00)) {
            if (e->f7C == 0) {
                p = 1;
                q = 90;
            } else if (e->f7C == 1) {
                p = 25;
                q = 20;
            } else if (e->f7C == 2) {
                p = 20;
                q = 10;
            } else {
                p = 10;
                q = 1;
            }
            if (T20A1_RAND() % 100 < p) {
                e->fBC |= 0x400;
            } else if (T20A1_RAND() % 100 < q) {
                e->fBC |= 0x800;
            } else {
                e->fBC |= (T20A1_RAND16() & 1) ? 0x1000 : 0x2000;
            }
        }
        if (e->fBC & 0x800) {
            vu0ScaleVector(&d, &d, -1.0f);
        } else if (e->fBC & 0x1000) {
            vu0OuterProduct(&d, &d, &SPR(QVec, 0x10));
        } else if (e->fBC & 0x2000) {
            vu0OuterProduct(&d, &d, &SPR(QVec, 0x10));
            vu0ScaleVector(&d, &d, -1.0f);
        }
        func_0020D990(e, &d);
        return;
    }
    e->fBC &= ~0x3E00;
    t20a1_stop(e->f14);
}

/* 0x100 */
//@ func_0020A880 0x20a880
void func_0020A880(T20A1E *e)
{
    func_0020D890(e);
    if (!e->f14->b19C_1) {
        e->fBC &= ~0x100;
        t20a1_stop(e->f14);
    }
}

/* 0x80 */
//@ func_0020A8F0 0x20a8f0
void func_0020A8F0(T20A1E *e)
{
    if (e->f78 > 0) {
        return;
    }
    if (e->f14->m.f30->f18 & 0x400000) {
        e->fBC &= ~0x80;
        e->f80.f8 = e->f80.f6;
        func_0020D840(e, 0x20004);
        e->fBC |= 0x100;
    } else {
        e->fBC &= ~0x80;
    }
}

/* 0x40 */
//@ func_0020A980 0x20a980
void func_0020A980(T20A1E *e)
{
    Chara *c = e->f14;
    T20A1Life *l;
    if (c->m.f30->f18 & 0x800) {
        e->fBC &= ~0x40;
        func_0025C3B0(0xB, c);
        t20a1_stop(c);
        t20a1_state(e, 0);
        return;
    }
    l = &e->f80;
    if (e->f78 > 0 && (T20A1Bool)(l->f6 > l->f8)) {
        return;
    }
    e->fBC &= ~0x40;
    func_0025C3B0(0xB, c);
    t20a1_stop(c);
    e->fBC |= 0x80;
    e->f78 = 1;
}

/* the entry's reaction: one by its reaction bits, else func_0020EC00 when its character runs no
   attack */
//@ func_0020AA80 0x20aa80
void func_0020AA80(T20A1E *e)
{
    u32 m = e->fBC;
    if (m & 0x7FFC0) {
        if (m & 0x200) {
            func_0020A5E0(e);
        } else if (m & 0x4000) {
            func_0020A560(e);
        } else if (m & 0x10000) {
            func_0020A500(e);
        } else if (m & 0x40) {
            func_0020A980(e);
        } else if (m & 0x80) {
            func_0020A8F0(e);
        } else if (m & 0x100) {
            func_0020A880(e);
        } else if (m & 0x8000) {
            func_00241AA0(e);
        } else if (m & 0x20000) {
            func_0020A3D0(e);
        } else if (m & 0x40000) {
            func_0020A1F0(e);
        }
        return;
    }
    if (e->f14->m.f30->f14 == NULL) {
        func_0020EC00(e);
    }
}
