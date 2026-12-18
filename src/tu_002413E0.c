/* tu_002413E0: staging file (batch 150), written from scratch. The file map's row
   0x2413E0-0x243DB0 (41 functions); boundary: docs/notes/batch150.md, "Unit boundary".

   The officers' fight routines of some character kinds (the battle entries of
   D_004E5BE0.e[], types.h Obj4F5940; here the view T241E, tu_0020A1F0.c's T20AE):
   tu_0020A1F0's func_0020C430 picks a routine by the kind e->f68->f1C - kind 3
   func_00241480, kind 6 func_002424A0, kind 0 func_00243720, kind 5 func_00243C80 (kinds 1,
   7 and 4 are the neighbouring rows tu_00240CE0, tu_00241190 and tu_00243DB0) - and each
   routine switches on the distance class e->f7C (0..3). In between the shared helpers that
   the other kinds' units call too: the attack chance (func_00242860 with its target test
   func_00242640), the musou start (func_00242E20), the turn to the target (func_00242A10),
   the crowd tests (func_00242CB0 / func_00242D50 with func_00242B60), the guard / jump
   helpers (func_00242FC0 / func_00243150). The chances come from the per-kind byte table
   that tu_001F6F20's func_001F96F0 returns.

   No data of its own (no .data / .rodata / .bss rows; everything is extern). */

#include "common.h"
#include "types.h"          /* Chara, QVec, Unit88, Rec6C, D_004E5BE0, D_004E2F70, D_004E2DC8, D_004E18C5, D_004E2F98 */
#include "macros.h"         /* SPR, MIN, MAX */
#include "vu0.h"            /* vu0SubVector / vu0CopyVector / vu0ScaleVector / vu0AddVector / vu0OuterProduct / vu0Normalize / vu0InnerProduct / vu0Distance2XZ / vu0Micro30 */
#include "tu_00258A10.h"    /* func_0025C020 */

/* ---- types ---- */

/* the unit's boolean (tu_0020A1F0.c's T20ABool): a test stored in it is materialised before
   the branch (`sltu; beqz`) */
typedef enum { T241_FALSE, T241_TRUE } T241Bool;

/* an x / z pair (copied with ld / sd) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T241XZ;

/* the record a battle entry points to (e->f68; tu_0020A1F0.c's T20ARec) */
typedef struct {
    u8 pad00[0x16];
    s16 f16;            /* 0x16 */
    u8 pad18[4];
    u8 f1C;             /* 0x1C character kind */
} T241Rec;

/* the life block of a battle entry (+0x80; ItemModel.c's ImE80) */
typedef struct {
    s16 f0;             /* 0x80 life maximum */
    s16 f2;             /* 0x82 life */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 musou maximum */
    s16 f8;             /* 0x88 musou */
} T241Life;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_0020A1F0.c's T20AE) */
typedef struct T241E {
    struct T241E *f00;  /* 0x00 */
    struct T241E *f04;  /* 0x04 */
    struct T241E *f08;  /* 0x08 the entry it targets */
    struct T241E *f0C;  /* 0x0C */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    T241XZ f18;         /* 0x18 */
    QVec f20;           /* 0x20 goal position */
    T241XZ f30;         /* 0x30 */
    u8 pad38[0x68 - 0x38];
    T241Rec *f68;       /* 0x68 */
    u8 pad6C[0x78 - 0x6C];
    u16 f78;            /* 0x78 timer */
    u8 pad7A;
    u8 f7B;             /* 0x7B */
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E[2];
    T241Life f80;       /* 0x80 */
    u8 pad8A[0x90 - 0x8A];
    f32 f90;            /* 0x90 */
    u8 pad94[0xA9 - 0x94];
    u8 fA9;             /* 0xA9 */
    u8 padAA[0xB8 - 0xAA];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T241E; /* 0xC0 */

#define T241_E(k) ((T241E *)&D_004E5BE0.e[k])

/* the ground block at Chara + 0xD0 (types.h pad0D0; tu_0020A1F0.c's T20AGnd) */
typedef struct {
    u8 pad00[0x18];
    u8 f18;             /* 0xE8 bit 0 */
} T241Gnd;
#define T241_GND(c) ((T241Gnd *)(c)->pad0D0)

/* ---- data (all extern) ---- */

extern T241E D_004F5C40[];          /* = D_004E5BE0.e[4] (a splat label) */

/* ---- functions of other units ---- */

int func_00173EB0(QVec *a, QVec *b, f32 w);         /* MotionManager.c (Vec *) */
int func_00190890(u8 *c, int k);                    /* tu_00190890 (tu_0020A1F0.c) */
u8 *func_001F96F0(T241E *e);                        /* tu_001F6F20.c (T1F6E *) */
void func_0020D840(T241E *e, int k);                /* tu_0020A1F0.c (T20AE *) */
void func_0020D890(T241E *e);
void func_0020D8D0(T241E *e);
void func_0020D930(T241E *e);
void func_0020D990(T241E *e, QVec *d);
void func_0020D9B0(T241E *e, u32 m);
void func_0020D9E0(T241E *e, u32 m);
void func_0020EC00(T241E *e);
int func_0020F2E0(T241E *e);
void func_0020FB30(T241E *e, QVec *p);
void func_00210220(T241E *e);                       /* tu_0020A1F0.c (its last function) */
int func_0024A700(Chara *c);                        /* tu_0024A2C0 */
void func_002561A0(int k, Chara *c);                /* ItemModel.c */
void func_00278750(T241E *e, int k);                /* tu_00277F50 */
void func_002B6EB0(T241E *e, int k);                /* tu_002B6E30 */
void func_002F6170(T241E *e, int k);                /* tu_002F5C40 */
void func_0033A5E0(T241E *e, int k);                /* tu_0033A180 */

/* ---- this unit ---- */

static void func_002413E0(T241E *e, u8 *p);
void func_00241480(T241E *e);
void func_00241670(T241E *e);
static void func_002416F0(T241E *e);
static int func_00241730(T241E *e);
static void func_00241840(T241E *e);
static void func_00241A40(T241E *e);
static void func_00241A80(T241E *e);
void func_00241AA0(T241E *e);
int func_00241C30(T241E *e);
void func_00241D10(T241E *e);
static void func_00241DC0(T241E *e);
static void func_00241E00(T241E *e);
static void func_00241E40(T241E *e);
static void func_00241E90(T241E *e);
static void func_00241ED0(T241E *e);
static void func_00241FC0(T241E *e);
static int func_00242130(T241E *e);
void func_002424A0(T241E *e);
void func_00242560(T241E *e, int k);
static int func_002425A0(T241E *e);
static int func_00242640(T241E *e);
int func_00242860(T241E *e, f32 *out);
void func_00242A10(T241E *e, u16 t);
static int func_00242B60(T241E *e, int b);
int func_00242CB0(T241E *e, int b);
static void func_00242D50(T241E *e, int b);
int func_00242E20(T241E *e);
int func_00242FC0(T241E *e, int b);
static void func_00243150(T241E *e, int b);
static void func_002433A0(T241E *e);
void func_00243530(T241E *e, int b);
void func_00243600(T241E *e, int b);
int func_002436B0(T241E *e);
void func_00243720(T241E *e);
static void func_002437C0(T241E *e);
static void func_00243800(T241E *e);
static void func_00243860(T241E *e);
static void func_002438F0(T241E *e);
static void func_00243AA0(T241E *e);
void func_00243C80(T241E *e);

/* ---- helpers ---- */

/* the game's LCG on the scratchpad seed in tu_001D5740.c's form (t57_rand): the result is
   read back from the seed, so a second roll starts from the stored value in a register
   (`mult v1, a3, t0`) instead of a new `lw` (func_002413E0: the t20a_rand form reloads) */
static inline u32 t241_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* a chance of n percent (tu_0020A1F0.c's t20a_chance): n is evaluated before the seed is
   read and stored, as in the original */
static inline int t241_chance(u32 n) {
    if (t241_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t241_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t241_state(T241E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* set the target entry; a new target clears fBC bit 1 */
static inline void t241_target(T241E *e, T241E *t) {
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}

/* sc_ctrl.c's sc_unit_ok: active and none of 0xC40002 */
static inline int t241_unit_ok(Unit88 *u) {
    int r = 0;
    if (u->flags & 1) {
        int z = !((u->flags & 0xC40002) != 0);
        if (z) {
            r = 1;
        }
    }
    return r;
}

/* the current action allows a musou: flag 8 and not 0x20 (the same value form; with the
   flags in a u32 local the first test turns into `sltu` and the r register goes) */
static inline int t241_act8(Act *a) {
    int r = 0;
    if (a->f18 & 8) {
        int z = !((a->f18 & 0x20) != 0);
        if (z) {
            r = 1;
        }
    }
    return r;
}

/* an angle difference into -pi .. pi (tu_0020A1F0.c's t20a_wrap) */
static inline f32 t241_wrap(f32 x) {
    if (x > 3.1415927f) {
        x -= 6.2831855f;
    } else if (x < -3.1415927f) {
        x += 6.2831855f;
    }
    return x;
}

/* abs.s right after its sub.s (tu_0020A1F0.c's t20a_fabs) */
static inline f32 t241_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* EE min.s / max.s through one-instruction inline asm (StgAmbient.c's amb_min / amb_max) */
static inline f32 t241_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 t241_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* the value of a unit group for the attack chance (func_00242860): the nested ternary
   keeps the unthreaded `b` chain of the original (an if / else inside threads it) */
static inline int t241_gval(u32 g, u32 fl) {
    int v;
    if (g < 0x70) {
        Rec6C *r = &D_004E5BE0.grp[g];
        v = (fl & 0xC) ? (r->u[0]->f79 == 0 ? 350 : 650) : r->f4C;
    } else {
        v = 1;
    }
    return v;
}

/* ---- functions ---- */

//@ func_002413E0 0x2413e0
static void func_002413E0(T241E *e, u8 *p) {
    if (t241_chance(p[0]) || t241_chance(p[1])) {
        func_002B6EB0(e, 0x1C);
    } else {
        func_002B6EB0(e, 0x1B);
    }
}

//@ func_00241480 0x241480
void func_00241480(T241E *e) {
    f32 f;
    u8 *p;
    switch (e->f7C) {
    case 0:
        if (func_00242860(e, &f)) {
            p = func_001F96F0(e);
            if (t241_chance((int)((int)p[0] * f))) {
                func_00243150(e, 0);
            } else if (t241_chance((int)((int)p[1] * f))) {
                func_00243150(e, 1);
            } else if (!func_00242E20(e)) {
                if (t241_chance(p[3])) {
                    func_002413E0(e, p);
                } else {
                    func_0020EC00(e);
                }
            }
        }
        break;
    case 1:
        func_00243530(e, 0);
        break;
    case 2:
        func_00243600(e, 0);
        break;
    case 3:
        if (!func_002436B0(e)) {
            func_00243600(e, 0);
        }
        break;
    }
}

//@ func_00241670 0x241670
void func_00241670(T241E *e) {
    QVec d;
    vu0OuterProduct(&d, &e->f14->f70, (void *)0x70000010);
    vu0ScaleVector(&d, &d, 90.0f);
    vu0AddVector(&d, &d, &e->f08->f14->f90);
    func_0020FB30(e, &d);
}

//@ func_002416F0 0x2416f0
static void func_002416F0(T241E *e) {
    t241_state(e, 2);
    func_002F6170(e, 8);
}

//@ func_00241730 0x241730
static int func_00241730(T241E *e) {
    f32 f;
    u8 *p;
    if (!func_00242860(e, &f)) {
        return 1;
    }
    p = func_001F96F0(e);
    if (t241_chance((int)((int)p[0] * f))) {
        func_002416F0(e);
        return 1;
    }
    if (t241_chance((int)((int)p[1] * f))) {
        func_002416F0(e);
        return 1;
    }
    return func_00242E20(e) != 0;
}

//@ func_00241840 0x241840
static void func_00241840(T241E *e) {
    QVec v;
    QVec d;
    f32 a;
    f32 b;
    f32 x;
    vu0CopyVector(&v, &e->f14->f70);
    vu0SubVector(&d, &e->f08->f14->f40, &e->f14->f40);
    a = vu0Micro30(d.x, d.z);
    b = vu0Micro30(v.x, v.z);
    x = t241_wrap(a - b);
    if (0.7853982f <= x && x <= 2.3561945f) {
        if (!func_00241730(e)) {
            func_0020EC00(e);
        }
    } else if (-0.7853982f <= x && x <= 0.7853982f) {
        func_0020D890(e);
        t241_state(e, 2);
        e->fBC |= 0x8000;
    } else {
        vu0ScaleVector(&v, &v, -1.0f);
        func_0020D990(e, &v);
        e->fBC |= 0x10;
    }
}

//@ func_00241A40 0x241a40
static void func_00241A40(T241E *e) {
    if (!func_00241730(e)) {
        func_0020D890(e);
    }
}

//@ func_00241A80 0x241a80
static void func_00241A80(T241E *e) {
    func_00210220(e);
}

//@ func_00241AA0 0x241aa0
void func_00241AA0(T241E *e) {
    QVec d;
    f32 x;
    int stop = 0;
    Chara *c = e->f14;
    if (!(vu0Distance2XZ(&c->f40, &e->f20) <= 160000.0f)) {
        stop = 1;
    } else {
        vu0SubVector(&d, &e->f20, &c->f40);
        vu0Normalize(&d, &d);
        x = vu0InnerProduct(&d, &c->f70);
        if (x < 0.0f || x * x < 0.5f) {
            stop = 1;
        }
    }
    if (stop) {
        t241_state(e, 0);
        e->fBC &= ~0x8000;
        t241_stop(e->f14);
    } else {
        func_0020D890(e);
    }
}

//@ func_00241C30 0x241c30
int func_00241C30(T241E *e) {
    T241XZ p;
    UnitCell c;
    p = e->f30;
    c.x = (s32)p.x / 5000;
    c.z = (s32)p.z / 5000;
    if (func_00190890((u8 *)&c, 8)) {
        func_0020EC00(e);
        if (!(e->fB8 & 0x800)) {
            func_0020D9E0(e, 0x20);
            e->f10->flags &= ~0x80000;
        }
        return 0;
    }
    return 1;
}

//@ func_00241D10 0x241d10
void func_00241D10(T241E *e) {
    if (func_00241C30(e)) {
        switch (e->f7C) {
        case 0:
            func_00241840(e);
            break;
        case 1:
            func_00241A40(e);
            break;
        case 2:
            func_00241A80(e);
            break;
        case 3:
            if (!func_002436B0(e)) {
                func_00241A80(e);
            }
            break;
        }
    }
}

//@ func_00241DC0 0x241dc0
static void func_00241DC0(T241E *e) {
    t241_state(e, 2);
    func_0020D840(e, 0x1000001);
}

//@ func_00241E00 0x241e00
static void func_00241E00(T241E *e) {
    t241_state(e, 2);
    func_00278750(e, 0x1E);
}

//@ func_00241E40 0x241e40
static void func_00241E40(T241E *e) {
    t241_state(e, 2);
    func_0020D9B0(e, 0x1000000);
    func_00278750(e, 0x1F);
}

//@ func_00241E90 0x241e90
static void func_00241E90(T241E *e) {
    t241_state(e, 2);
    func_00278750(e, 0x20);
}

//@ func_00241ED0 0x241ed0
static void func_00241ED0(T241E *e) {
    u8 *p = func_001F96F0(e);
    if (t241_chance(p[0])) {
        func_00241DC0(e);
        return;
    }
    if (func_00242E20(e)) {
        return;
    }
    if (t241_chance(p[3])) {
        func_00242A10(e, 60);
    } else {
        func_0020EC00(e);
    }
}

//@ func_00241FC0 0x241fc0
static void func_00241FC0(T241E *e) {
    u8 *p = func_001F96F0(e);
    u32 n = p[0];
    n >>= 1;
    if (t241_chance(n)) {
        func_00241E40(e);
    } else if (t241_chance(p[1])) {
        func_00241E90(e);
    } else if (t241_chance(p[6])) {
        func_00241E00(e);
    } else if (t241_chance(p[2])) {
        func_0020EC00(e);
    } else if (t241_chance(p[3])) {
        func_00242A10(e, 60);
    } else {
        func_0020EC00(e);
    }
}

//@ func_00242130 0x242130
static int func_00242130(T241E *e) {
    QVec d;
    Unit88 *u;
    Unit88 *l;
    T241E *t;
    T241Life *s;
    T241Bool has;
    f32 r;
    u8 *p;
    Rec6C *g;
    int m;
    if (!(e->fB8 & 0x80)) {
        return 0;
    }
    u = e->f10;
    if (u->flags & 0x1800) {
        return 0;
    }
    if (u->f10 >= 0x70) {
        return 0;
    }
    /* the group's address first (`ori at, 0xCE20; addu`; a direct load folds 0xCE20 into
       the symbol's relocation) */
    g = &D_004E5BE0.grp[u->f10];
    l = g->u[0];
    if (!t241_unit_ok(l)) {
        return 0;
    }
    if (!(l->flags & 0x20000)) {
        return 0;
    }
    t = T241_E(l->f14);
    if (t->fB8 & 2) {
        return 0;
    }
    if (!(t->fB8 & 0x80)) {
        return 0;
    }
    vu0SubVector(&d, &t->f14->f40, &e->f14->f40);
    d.y = 0.0f;
    r = vu0Distance2XZ(&d, &SPR(QVec, 0xC0));
    if (r < 160000.0f) {
        s = &t->f80;
        /* the limit in a local: the life is read after it, in both arms of the MIN */
        m = MIN(s->f0 / 2, 100);
        if (!(s->f2 < m)) {
            return 0;
        }
        p = func_001F96F0(e);
        if (!t241_chance(p[1])) {
            return 0;
        }
        func_002561A0(1, t->f14);
        t241_state(e, 2);
        t241_stop(e->f14);
        func_0020D990(e, &d);
        func_0020D9E0(e, 2);
        return 1;
    }
    has = e->f08 != NULL;
    if (has) {
        if (r < 640000.0f) {
            return 0;
        }
        t241_target(e, NULL);
    }
    t241_state(e, 1);
    t241_stop(e->f14);
    func_0020D990(e, &d);
    return 1;
}

//@ func_002424A0 0x2424a0
void func_002424A0(T241E *e) {
    if (!func_00242130(e)) {
        switch (e->f7C) {
        case 0:
            func_00241ED0(e);
            break;
        case 1:
            func_00241FC0(e);
            break;
        case 2:
            func_00243600(e, 0);
            break;
        case 3:
            if (!func_002436B0(e)) {
                func_00243600(e, 0);
            }
            break;
        }
    }
}

//@ func_00242560 0x242560
void func_00242560(T241E *e, int k) {
    if (k != 2) {
        e->fBC &= 0xFFEFFFFF;
    } else {
        func_0020D8D0(e);
    }
}

/* static: its only caller func_00242640 keeps e in $t1 across the call (batch 150) */
//@ func_002425A0 0x2425a0
static int func_002425A0(T241E *e) {
    u32 i;
    T241E *o = D_004F5C40;
    int n = 0;
    u8 side = e->f10->f79;
    for (i = 0; i < 0x76; i++, o++) {
        if ((o->fB8 & 1) && (o->fB8 & 0x80)) {
            T241Bool has = o->f08 != NULL;
            if (has && o->f08 == e && !(o->f7C > 0) && (o->f10->flags & 0x1800) &&
                side != o->f10->f79) {
                n++;
            }
        }
    }
    return n;
}

//@ func_00242640 0x242640
static int func_00242640(T241E *e) {
    T241E *t = e->f08;
    T241Bool has = t != NULL;
    Act *a;
    int z;
    u32 k;
    u32 c;
    if (has) {
        /* z set in an if / else: `b; li 1` / `li 0` (`z = a && b` folds into sltu) */
        a = t->f14->m.f30;
        if ((a->f18 & 0x20) && (a->f18 & 0x800)) {
            z = 1;
        } else {
            z = 0;
        }
        if (z) {
            k = (25 - e->f7B) * (25 - e->f7B) * 3;
            k /= 10;
            if (k > 100) {
                k = 100;
            }
            if (t241_chance(k)) {
                func_0020EC00(e);
                return 0;
            }
        }
        if ((t->fB8 & 0x80) && (t->f10->flags & 0x200)) {
            has = t->f08 != NULL;
            if (has && (t->f08->fB8 & 0xC)) {
                if (e->f10->flags & 0x800) {
                    switch (func_002425A0(t)) {
                    case 0:
                        c = 100;
                        break;
                    case 1:
                        c = 95;
                        break;
                    case 2:
                        c = 65;
                        break;
                    case 3:
                        c = 40;
                        break;
                    case 4:
                        c = 20;
                        break;
                    default:
                        c = 5;
                        break;
                    }
                    if (!t241_chance(c)) {
                        func_00242A10(e, 60);
                        return 0;
                    }
                } else {
                    func_00242A10(e, 60);
                    return 0;
                }
            }
        }
    } else {
        func_0020EC00(e);
        return 0;
    }
    return 1;
}

//@ func_00242860 0x242860
int func_00242860(T241E *e, f32 *out) {
    T241E *t;
    u32 ga;
    u32 gb;
    u32 fl;
    f32 a;
    f32 b;
    f32 f;
    if (!func_00242640(e)) {
        return 0;
    }
    fl = D_004E2F70[0];
    if (fl & 8) {
        f = 1.0f;
    } else {
        /* both group indices read before the first value */
        t = e->f08;
        ga = e->f10->f10;
        gb = t->f10->f10;
        a = t241_gval(ga, fl);
        b = t241_gval(gb, fl);
        f = 0.75f + 0.5f * a / (a + b);
        if (!(t->fB8 & 0xC)) {
            f *= 2.0f;
        }
    }
    /* one store for both arms (its `swc1` is copied into the 1.0f arm's delay slot) */
    *out = f;
    return 1;
}

//@ func_00242A10 0x242a10
void func_00242A10(T241E *e, u16 t) {
    QVec d;
    QVec *r;
    f32 a;
    /* e->f14 written twice, no Chara local (a local moves the registers of the vsub) */
    vu0SubVector(&d, &e->f08->f14->f40, &e->f14->f40);
    r = &e->f14->f50;
    a = vu0Micro30(d.x, d.z);
    if (!(t241_fabs(t241_wrap(a - r->y)) <= 0.08726647f)) {
        func_0020EC00(e);
        return;
    }
    t241_state(e, 2);
    func_0020D9B0(e, 0x80000);
    e->f78 = t;
    e->fBC |= 0x200;
}

//@ func_00242B60 0x242b60
static int func_00242B60(T241E *e, int b) {
    T241E *t = e->f08;
    int r;
    T241Bool has;
    if (e->fB8 & 0x10200) {
        r = 1;
    } else {
        has = t->f08 != NULL;
        if (!has) {
            r = 1;
        } else if (b && !(t->fB8 & 0xC) && (t->fB8 & 0x260)) {
            r = 0;
        } else if (t->f08->fB8 & 0x26C) {
            r = 0;
        } else {
            r = 1;
        }
    }
    if (r) {
        if (b) {
            func_00210220(e);
        } else {
            func_0020D890(e);
            t241_state(e, 1);
        }
    } else if (b) {
        has = e->f10->f18 != NULL;
        if (has && !func_0020F2E0(e)) {
            t241_target(e, t);
        }
    }
    return r;
}

//@ func_00242CB0 0x242cb0
int func_00242CB0(T241E *e, int b) {
    QVec *p;
    QVec *g;
    /* the two pointers are taken before the count (b ? 10 : 7): a comma expression with
       pointer locals (the goal's address kept in v1, copied into a1 in the call's delay slot) */
    if ((e->fB8 & 0x10200) ||
        (p = &e->f14->f40, g = &e->f20, func_00173EB0(p, g, 100.0f) < (b ? 10 : 7))) {
        if (func_00242B60(e, 1)) {
            return 1;
        }
    }
    return 0;
}

//@ func_00242D50 0x242d50
static void func_00242D50(T241E *e, int b) {
    QVec *p;
    QVec *g;
    if ((e->fB8 & 0x10200) ||
        (p = &e->f14->f40, g = &e->f20, func_00173EB0(p, g, 300.0f) < (b ? 5 : 2))) {
        if (func_00242B60(e, 0)) {
            return;
        }
    }
    func_00242A10(e, t241_rand() % 60 + 60);
}

//@ func_00242E20 0x242e20
int func_00242E20(T241E *e) {
    Chara *c;
    u8 *p;
    T241Life *s;
    if (D_004E2F70[0] & 0x10) {
        return 0;
    }
    c = e->f14;
    if (!t241_act8(c->m.f30)) {
        return 0;
    }
    p = func_001F96F0(e);
    if (!t241_chance(p[2])) {
        return 0;
    }
    s = &e->f80;
    if (e->f80.f8 < e->f80.f6) {
        return 0;
    }
    t241_state(e, 2);
    s->f8 = MAX(MIN(s->f6, (s16)0), 0);
    func_0020D9B0(e, 0x20000);
    e->f78 = func_001F96F0(e)[14];
    e->fBC |= 0x40;
    SPR(int, 0xD60) = 0;
    func_0025C020(11, c);
    return 1;
}

//@ func_00242FC0 0x242fc0
int func_00242FC0(T241E *e, int b) {
    Chara *c = e->f14;
    T241E *t;
    u32 k;
    if (!(c->m.f30->f18 & 8)) {
        return 0;
    }
    t = e->f08;
    if (!(t->f14->m.f30->f18 & 0x20) && !(c->f40.y - t->f14->f40.y <= 100.0f)) {
        if (t241_chance(50)) {
            func_0020D840(e, 0x100020);
        } else {
            func_00278750(e, 0x19);
        }
        return 1;
    }
    k = func_001F96F0(e)[7];
    if (b) {
        if (t->f7D == 3) {
            k *= 2;
        }
    } else if (t->f7D != 3) {
        return 0;
    }
    if (!t241_chance(k >> 1)) {
        return 0;
    }
    func_00278750(e, 0x1A);
    return 1;
}

//@ func_00243150 0x243150
static void func_00243150(T241E *e, int b) {
    u32 n;
    t241_state(e, 2);
    if (func_00242FC0(e, 0)) {
        return;
    }
    n = D_004E2F98[0] * 3;
    if (b) {
        if (t241_chance(n) &&
            !(vu0Distance2XZ(&e->f14->f40, &e->f08->f14->f40) <= 22500.0f)) {
            func_00278750(e, 0x25);
            return;
        }
        func_0020D840(e, 2);
    } else {
        if (func_0024A700(e->f14)) {
            t241_stop(e->f14);
            return;
        }
        if (t241_chance(n) &&
            !(vu0Distance2XZ(&e->f14->f40, &e->f08->f14->f40) <= 22500.0f)) {
            func_00278750(e, 0x24);
            return;
        }
        func_0020D840(e, 1);
    }
}

//@ func_002433A0 0x2433a0
static void func_002433A0(T241E *e) {
    f32 f;
    u8 *p;
    if (func_00242860(e, &f)) {
        p = func_001F96F0(e);
        if (t241_chance((int)((int)p[0] * f))) {
            func_00243150(e, 0);
        } else if (t241_chance((int)((int)p[1] * f))) {
            func_00243150(e, 1);
        } else if (!func_00242E20(e)) {
            if (t241_chance(p[3])) {
                func_00242A10(e, t241_rand() % 60 + 60);
            } else {
                func_0020EC00(e);
            }
        }
    }
}

//@ func_00243530 0x243530
void func_00243530(T241E *e, int b) {
    u8 *p = func_001F96F0(e);
    T241Bool has;
    if (t241_chance(p[6])) {
        has = e->f08->f0C != NULL;
        if (!has && func_0024A700(e->f14)) {
            func_0020D840(e, 1);
            t241_state(e, 2);
            return;
        }
    }
    func_00242D50(e, b);
}

//@ func_00243600 0x243600
void func_00243600(T241E *e, int b) {
    if (func_00242CB0(e, b)) {
        return;
    }
    if (t241_chance(50)) {
        func_00242A10(e, t241_rand() % 40 + 100);
    } else {
        func_0020EC00(e);
    }
}

//@ func_002436B0 0x2436b0
int func_002436B0(T241E *e) {
    T241E *t = e->f08;
    T241Bool has = t != NULL;
    if (has && !(t->fB8 & 0xC)) {
        return 0;
    }
    if (!func_00242CB0(e, 0)) {
        func_0020EC00(e);
    }
    return 1;
}

//@ func_00243720 0x243720
void func_00243720(T241E *e) {
    switch (e->f7C) {
    case 0:
        func_002433A0(e);
        break;
    case 1:
        func_00243530(e, 0);
        break;
    case 2:
        func_00243600(e, 0);
        break;
    case 3:
        if (!func_002436B0(e)) {
            func_00243600(e, 0);
        }
        break;
    }
}

//@ func_002437C0 0x2437c0
static void func_002437C0(T241E *e) {
    t241_state(e, 1);
    func_0020D840(e, 2);
}

//@ func_00243800 0x243800
static void func_00243800(T241E *e) {
    t241_state(e, 2);
    t241_stop(e->f14);
    func_00278750(e, 0x21);
}

//@ func_00243860 0x243860
static void func_00243860(T241E *e) {
    t241_state(e, 1);
    t241_stop(e->f14);
    func_0020D930(e);
    e->f78 = (t241_rand() & 7) * 8 + 80;
}

//@ func_002438F0 0x2438f0
static void func_002438F0(T241E *e) {
    u8 *p = func_001F96F0(e);
    Chara *c = e->f14;
    int n;
    if (c->b19D_3) {
        if (T241_GND(c)->f18 & 1) {
            func_00243800(e);
            return;
        }
        if (t241_chance(p[1])) {
            func_00243800(e);
            return;
        }
        if (t241_chance(p[0]) || t241_chance(p[3])) {
            func_00242A10(e, 90);
            e->f90 = t241_max(t241_min(24.0f, 24.0f), 1.0f);
            e->fA9 = 1;
            return;
        }
    } else {
        /* the square in its own statement (`n * n * 2` in one expression orders the
           mults differently) */
        n = D_004E18C5[0] + 2;
        n *= n;
        if (t241_chance(n * 2)) {
            func_00243860(e);
            return;
        }
    }
    /* one shared call for both "no" paths (the original's single func_0020EC00) */
    func_0020EC00(e);
}

//@ func_00243AA0 0x243aa0
static void func_00243AA0(T241E *e) {
    u8 *p = func_001F96F0(e);
    Chara *c = e->f14;
    T241E *t;
    if (c->b19D_3) {
        if (T241_GND(c)->f18 & 1) {
            func_00243800(e);
            return;
        }
        t241_state(e, 1);
        func_0020D840(e, 0);
        return;
    }
    if (c->f11C != 0) {
        t = e->f08;
        if (t != NULL && t->f14->f11C != 0 && !(T241_GND(c)->f18 & 1) &&
            func_00173EB0(&c->f40, &t->f14->f40, 1.0f) < 3) {
            if (t241_chance(p[0])) {
                func_002437C0(e);
                return;
            }
            if (t241_chance(p[1])) {
                func_002437C0(e);
                return;
            }
        }
    }
    if (t241_chance(p[3])) {
        func_00242D50(e, 1);
    } else {
        func_0020EC00(e);
    }
}

//@ func_00243C80 0x243c80
void func_00243C80(T241E *e) {
    e->fA9 = 0;
    e->f90 = t241_max(t241_min(0.1f * e->f68->f16, 24.0f), 1.0f);
    if ((D_004E2F70[0] & 8) && D_004E2DC8[0] == 3) {
        func_0033A5E0(e, 0);
        return;
    }
    switch (e->f7C) {
    case 0:
        func_002438F0(e);
        break;
    case 1:
        func_00243AA0(e);
        break;
    case 2:
        func_00243600(e, 0);
        break;
    case 3:
        if (!func_002436B0(e)) {
            func_00243600(e, 0);
        }
        break;
    }
}
