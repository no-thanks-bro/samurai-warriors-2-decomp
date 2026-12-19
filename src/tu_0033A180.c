/* tu_0033A180: written from scratch as a staging file (batch 264). The file map's row
   tu_0033A180 (0x33A180-0x33A640, 4 functions). Boundary: docs/notes/batch264.md, "Unit
   boundary: tu_0033A180".

   The battle entries' routine of event mode 3 (tu_0020A1F0's func_0020CBF0 switches on
   D_004E2DC8[0] when D_004E2F70 bit 3 is set: 0 tu_0033B5C0 func_0033B5C0, 1 func_0033B6D0,
   2 tu_00339C10 func_00339CF0, 3 here, 4 tu_0033A640, 5 tu_0033AAC0; tu_002413E0's
   func_00243C80 calls func_0033A5E0 too). The entry view T33A1E is tu_0020A1F0.c's T20AE.
   func_0033A5E0 (k = 1: func_0033A370, the hunt for the nearest entry of record 0x1FA; k = 0:
   the side of the map the character stands on, func_0033A180, picks the player entry
   func_0033A1E0 targets).

   No data of its own. */

#include "common.h"
#include "types.h"          /* Chara, QVec, D_004E5BE0, func_00191510 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector, vu0Distance2XZ */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */

/* ---- types ---- */

/* an x / z pair (func_00191510's out; copied with ld / sd; tu_0020A1F0.c's T20AXZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T33A1XZ;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_0020A1F0.c's T20AE) */
typedef struct T33A1E {
    struct T33A1E *f00; /* 0x00 */
    struct T33A1E *f04; /* 0x04 */
    struct T33A1E *f08; /* 0x08 the entry it targets */
    struct T33A1E *f0C; /* 0x0C */
    void *f10;          /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x68 - 0x18];
    UBaseRec *f68;      /* 0x68 its record of D_004C7850 */
    u8 pad6C[0x78 - 0x6C];
    u16 f78;            /* 0x78 timer */
    u8 pad7A[3];
    u8 f7D;             /* 0x7D state */
    u8 pad7E[0x8C - 0x7E];
    u16 f8C;            /* 0x8C */
    u8 pad8E[2];
    f32 f90;            /* 0x90 */
    u8 pad94[0xB8 - 0x94];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T33A1E; /* 0xC0 */

#define T33A1_E(k) ((T33A1E *)&D_004E5BE0.e[k])

extern T33A1E D_004F5C40[];         /* = D_004E5BE0.e[4] (a splat label; tu_002413E0.c) */

/* ---- functions of other units ---- */

u8 *func_001F96F0(T33A1E *e);                       /* tu_001F6F20.c (T1F6E *) */
void func_0020AA80(T33A1E *e);                      /* tu_0020A1F0.c (T20AE *) */
void func_0020D840(T33A1E *e, int k);               /* tu_0020A1F0.c, parked */
void func_0020D9E0(T33A1E *e, u32 m);               /* tu_0020A1F0.c */
int func_0020EE40(T33A1E *e);                       /* tu_0020A1F0.c */
void func_00210220(T33A1E *e);                      /* tu_0020A1F0.c */
void func_00242A10(T33A1E *e, u16 t);               /* tu_002413E0.c (T241E *) */
void func_00278750(T33A1E *e, int k);               /* tu_00277F50 (asm; tu_0020A1F0.c) */

/* ---- this unit ---- */

static int func_0033A180(T33A1XZ *p);
static void func_0033A1E0(int side, T33A1E *e);
static void func_0033A370(T33A1E *e);
void func_0033A5E0(T33A1E *e, int k);

/* ---- helpers (tu_0020A1F0.c's / tu_002B79A0.c's forms) ---- */

/* the game's LCG on the scratchpad seed: the result is read back from the seed, so a second
   roll starts from the stored value in a register */
static inline u32 t33a1_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t33a1_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t33a1_state(T33A1E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* set the target entry; a new target clears fBC bit 1 */
static inline void t33a1_target(T33A1E *e, T33A1E *t) {
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}

/* min.s / max.s (tu_0020A1F0.c's t20a_min / t20a_max) */
static inline f32 t33a1_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 t33a1_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* ---- functions ---- */

/* 0 when the x / z point lies in the strip of map cells 10..14 (x in 1000 units), else 1
   (`c < 10 || c >= 15` returning 1 gives the other branch sense, 82.6%) */
//@ func_0033A180 0x33a180
static int func_0033A180(T33A1XZ *p) {
    u8 c = (int)p->x / 1000;
    if (c >= 10 && c < 15) {
        return 0;
    }
    return 1;
}

/* target the player entry of the side, then attack it (25%) or wait 60..299 frames; a
   character without the 0x19D bit 3 falls back to func_0020D840 mode 2 */
//@ func_0033A1E0 0x33a1e0
static void func_0033A1E0(int side, T33A1E *e) {
    e->f8C = 1;
    e->f90 = t33a1_max(t33a1_min(24.0f, 24.0f), 1.0f);
    t33a1_target(e, T33A1_E(side));
    func_0020EE40(e);
    if (e->f14->b19D_3) {
        if (t33a1_rand() % 100 < 25) {
            t33a1_state(e, 2);
            t33a1_stop(e->f14);
            func_00278750(e, 0x21);
            return;
        }
        func_00242A10(e, t33a1_rand() % 240 + 60);
    } else {
        t33a1_state(e, 1);
        func_0020D840(e, 2);
    }
}

/* state 2: the reaction; else when the timer has run out, the nearest live entry of record
   0x1FA (within 125000): target it, and when it is nearer than 150 attack (when it has the
   0x19D bit 3 and the own action allows it) or wait, else walk */
//@ func_0033A370 0x33a370
static void func_0033A370(T33A1E *e) {
    QVec p;
    u32 i;
    T33A1E *o;
    T33A1E *best;
    f32 d0;
    f32 d;
    if (e->f7D == 2) {
        func_0020AA80(e);
        return;
    }
    if (e->f78 > 0) {
        return;
    }
    best = NULL;
    d0 = 1.5625e10f;
    vu0CopyVector(&p, &e->f14->f40);
    o = D_004F5C40;
    for (i = 4; i < 0x8F; i++, o++) {
        if (!(o->fB8 & 1)) {
            continue;
        }
        if (o->fB8 & 2) {
            continue;
        }
        if (o->f68 - D_004C7850[0] != 0x1FA) {
            continue;
        }
        d = vu0Distance2XZ(&p, &o->f14->f40);
        if (d < d0) {
            d0 = d;
            best = o;
        }
    }
    if (best == NULL) {
        return;
    }
    t33a1_target(e, best);
    func_0020EE40(e);
    if (vu0Distance2XZ(&e->f14->f40, &best->f14->f40) < 22500.0f) {
        if (best->f14->b19D_3) {
            if (e->f14->m.f30->f18 & 8) {
                t33a1_state(e, 2);
                func_00278750(e, 0x1A);
                return;
            }
        } else {
            func_0020D9E0(e, 1);
            e->f78 = (func_001F96F0(e)[0xD] + 1) * 5;
            return;
        }
    }
    func_00210220(e);
}

/* the mode's routine: k set - the hunt; else target the player of the side the character is
   on (outside the middle strip = side 1) */
//@ func_0033A5E0 0x33a5e0
void func_0033A5E0(T33A1E *e, int k) {
    T33A1XZ xz;
    if (k) {
        func_0033A370(e);
        return;
    }
    func_00191510(&xz, &e->f14->f40);
    func_0033A1E0(func_0033A180(&xz), e);
}
