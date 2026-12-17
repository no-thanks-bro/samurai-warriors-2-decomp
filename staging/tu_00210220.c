/* tu_00210220: written from scratch in staging (batch 248). The first function of the file
   map's row tu_00210220 alone: func_00210220 (0x390), the walk step of a battle entry on its
   route (tu_00236970's walker at e + 0x38). Boundary: docs/notes/batch248.md, "Unit
   boundary" - it works only on src/tu_0020A1F0.c's battle entry and calls five of that
   file's functions, and the next function (0x2105B0) starts the scratchpad model set
   (staging/tu_002105B0.c), so it is most likely tu_0020A1F0.c's last function. The types
   below are copies of tu_0020A1F0.c's (same names), with the entry's 0x8C / 0x90 fields
   that the copy there still keeps in its padding. */

#include "common.h"
#include "types.h"          /* Chara, QVec, func_00191510 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector */
#include "tu_002E9440.h"    /* func_002EADC0 */

/* ---- types (tu_0020A1F0.c's) ---- */

/* an x / z pair (copied with ld / sd) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T20AXZ;

/* the battle entry's unit (tu_0020A1F0.c's T20AU): only its state */
typedef struct {
    u8 pad00[0x7A];
    u8 f7A;             /* 0x7A state (2 = fighting, 3 = ...) */
} T20AU;

/* the walker at e + 0x38 (tu_00236970.c's TuNav, 0x30) */
typedef struct {
    u8 pad00[0x30];
} T20ANav;

/* a battle entry, D_004E5BE0.e[k] (tu_0020A1F0.c's T20AE, 0xC0) */
typedef struct T20AE {
    u8 pad00[0x10];
    T20AU *f10;         /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T20AXZ f18;         /* 0x18 x / z of f20 */
    QVec f20;           /* 0x20 goal position */
    T20AXZ f30;         /* 0x30 the point the entry walks to */
    T20ANav f38;        /* 0x38 the walker (overlaps tu_0020A1F0.c's f38 pair) */
    u8 pad68[0x7B - 0x68];
    u8 f7B;             /* 0x7B kind */
    u8 pad7C;
    u8 f7D;             /* 0x7D state */
    u8 pad7E[0x8C - 0x7E];
    u16 f8C;            /* 0x8C */
    u8 pad8E[2];
    f32 f90;            /* 0x90 */
    u8 pad94[0xB8 - 0x94];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T20AE; /* 0xC0 */

/* ---- functions of other units ---- */

void func_0020D890(T20AE *e);               /* tu_0020A1F0.c */
void func_0020D9B0(T20AE *e, u32 m);        /* tu_0020A1F0.c */
int func_0020F9B0(T20AE *e);                /* tu_0020A1F0.c */
void func_0020FB30(T20AE *e, QVec *p);      /* tu_0020A1F0.c */
void func_0020FB70(T20AE *e, T20AXZ *p);    /* tu_0020A1F0.c */
int func_00239890(T20ANav *n, T20AXZ *from, T20AXZ *to);   /* tu_00236970.c (TuNav *, XY8 *) */
int func_00239920(T20ANav *n, T20AXZ *out);                /* tu_00236970.c */
int func_00239DD0(T20ANav *n, T20AXZ *p);                  /* tu_00236970.c */

/* ---- helpers (tu_0020A1F0.c's) ---- */

/* the game's LCG on the scratchpad seed (sc_ctrl.c's sc_rand) */
static inline u32 t20a_rand(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t20a_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* min.s / max.s (SecretsScene.c's fminf_ee; MIN / MAX give c.lt.s branches) */
inline f32 t21_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

inline f32 t21_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* ---- functions ---- */

/* the three entry pointers are locals set where the original first computes them (s1 / s0 /
   s3; declared t, d, n for the register numbers); the goal copy takes its source through a
   block pointer (src address first) and the walk point is stored through e, not t */
//@ func_00210220 0x210220
void func_00210220(T20AE *e) {
    T20AXZ p;
    QVec g;
    int ok;
    T20AXZ *t;
    T20AXZ *d;
    T20ANav *n;
    t20a_stop(e->f14);
    n = &e->f38;
    func_00191510(&p, &e->f14->f90);
    d = &e->f18;
    if (e->fBC & 4) {
        if (!(e->fBC & 2)) {
            if (!func_00239890(n, &p, d)) {
                e->fBC &= 0xFFF8003F;
                e->f7D = 0;
                return;
            }
            e->fBC |= 2;
            e->fBC &= ~8;
        } else if (!func_00239DD0(n, d)) {
            e->fBC &= ~2;
            return;
        }
        e->fBC &= ~4;
    }
    { QVec *s = &e->f20; vu0CopyVector(&g, s); }
    t = &e->f30;
    if (func_0020F9B0(e)) {
        e->fBC &= ~2;
        ok = 0;
    } else if (*(u64 *)d == *(u64 *)t) {
        e->fBC &= ~8;
        ok = 1;
    } else {
        func_0020FB70(e, t);
        ok = 1;
        if (!(e->fBC & 8) || func_0020F9B0(e)) {
            if (func_00239920(n, &p)) {
                e->fBC |= 8;
                if (p.x != 0.0f && p.z != 0.0f) {
                    func_0020FB70(e, &p);
                    e->f30 = p;
                }
            } else {
                e->fBC |= 4;
                e->fBC &= ~2;
            }
            if (func_0020F9B0(e)) {
                ok = 0;
            }
        }
    }
    if (ok) {
        e->fBC &= 0xFFF8003F;
        e->f7D = 1;
        func_0020D890(e);
        if (!(e->fB8 & 0x8400) && e->f10->f7A == 3) {
            func_0020D9B0(e, 0x1000000);
            if (!(e->fBC & 0x800000)) {
                u32 r;
                e->fBC |= 0x800000;
                r = (t20a_rand() & 3) + 6;
                e->f90 = t21_max(t21_min(0.1f * ((f32)(int)r * e->f90), 24.0f), 1.0f);
                e->f8C = 1;
                e->f7B = 0x13;
                if (t20a_rand() % 100 < 10) {
                    func_002EADC0(e->f14->f14E, 0x17);
                }
            }
        }
    } else {
        e->fBC &= 0xFFF8003F;
        e->f7D = 0;
    }
    func_0020FB30(e, &g);
}
