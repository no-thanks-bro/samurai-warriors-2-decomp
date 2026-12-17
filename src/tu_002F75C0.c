/* tu_002F75C0 (0x2F75C0-0x2F9D10): the flag-driven behaviours of the battle entries that
   tu_0020A1F0.c's func_0020C590 picks by e->f68->f28 (4: func_002F98A0, 8: func_002F9C50,
   0x10: func_002F7A50, 0x20: func_002F8110, 0x40: func_002F8970, 0x80: func_002F9270). Each
   entry routine takes the target entry (itself for officers, fB8 & 0x180, else its unit's
   battle entry), clears the state field unless the entry is busy (fBC & 0x10000), and switches
   on the target's distance class f7C: 0 / 1 to the unit's own routine, 2 / 3 to func_002F9C10
   (stop and drop the 0x210000 flags).

   Batch 160 (harness-only): the small functions from scratch (docs/notes/batch160.md).
   Batch 163: promoted into the build; the 12 remaining functions decompiled, 11 match
   (with the VU0 pair func_002F8220 / func_002F8B30, copies of tu_0020A1F0.c's turn code);
   func_002F8690 (parked at 93.9% in batch 163) matches since batch 165: all 21 are C.
   Data: none of its own (game state owned elsewhere). */

#include "common.h"
#include "types.h"          /* Chara, Act, Mov, QVec, D_004E5BE0 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector, vu0Micro30, vu0DistanceXZ, wrap_h */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */
#include "tu_002E9440.h"    /* func_002EADC0 */

/* ---- types (tu_0020A1F0.c's T20AE / T20AU / T20ARec views) ---- */

/* the unit of an entry (+0x10; only the index of its battle entry is used here) */
typedef struct {
    u8 pad00[0x14];
    u32 f14;            /* 0x14 index into D_004E5BE0.e */
} T2F7U;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0) */
typedef struct T2F7E {
    struct T2F7E *f00;  /* 0x00 */
    struct T2F7E *f04;  /* 0x04 next */
    struct T2F7E *f08;  /* 0x08 the entry it targets */
    struct T2F7E *f0C;  /* 0x0C grab partner */
    T2F7U *f10;         /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[8];
    QVec f20;           /* 0x20 goal position */
    u8 pad30[0x68 - 0x30];
    UBaseRec *f68;      /* 0x68 its unit-base record */
    u8 pad6C[0x78 - 0x6C];
    u16 f78;            /* 0x78 timer */
    u8 pad7A;
    u8 f7B;             /* 0x7B kind */
    u8 f7C;             /* 0x7C distance class (0..3) */
    u8 f7D;             /* 0x7D state */
    u8 pad7E;
    u8 f7F;             /* 0x7F */
    u8 pad80[0xB8 - 0x80];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T2F7E; /* 0xC0 */

#define T2F7_E(k) ((T2F7E *)&D_004E5BE0.e[k])

typedef enum { T2F7_FALSE, T2F7_TRUE } T2F7Bool;

/* ---- other units ---- */

void func_0020D9B0(T2F7E *e, u32 m);    /* tu_0020A1F0.c (T20AE *) */
void func_0020D9E0(T2F7E *e, u32 m);    /* tu_0020A1F0.c */
void func_0020EC00(T2F7E *e);           /* tu_0020A1F0.c */
void func_0020DB80(T2F7E *e);           /* tu_0020A1F0.c */
int func_0020F9B0(T2F7E *e);            /* tu_0020A1F0.c */
int func_00240E20(T2F7E *e);            /* tu_00240CE0.c (T240E *) - the reach test */
int func_001FC110(void *a, void *b);    /* StgTexture.c (void there; tu_001F6F20.c's declaration) */
void func_0020FB30(T2F7E *e, QVec *p);  /* tu_0020A1F0.c (asm) */
void func_0020FE90(T2F7E *e, QVec *p, int k, f32 dir); /* tu_0020A1F0.c (asm) */
void func_0020D840(T2F7E *e, int k);    /* tu_0020A1F0.c (asm) */
void func_0020D890(T2F7E *e);           /* tu_0020A1F0.c */
int func_001FC140(void *a, void *b);    /* StgTexture.c (void there) */
int func_001FC170(QVec *a, QVec *b);    /* StgTexture.c (asm); tu_00240CE0.c's declaration */
extern const u8 D_00397FE0[][7];        /* .rodata per entry kind (tu_0020A1F0.c: u8, not const) */

/* ---- this unit ---- */

static int func_002F8690(T2F7E *e);
static void func_002F9C10(T2F7E *e);

/* ---- helpers (staging/tu_002F5C40.c's forms) ---- */

static inline u32 t2f7_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t2f7_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t2f7_state(T2F7E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* the entry whose distance class decides: itself for officers, else its unit's entry */
static inline T2F7E *t2f7_tgt(T2F7E *e) {
    T2F7E *t;
    if (e->fB8 & 0x180) {
        t = e;
    } else {
        t = T2F7_E(e->f10->f14);
    }
    return t;
}

/* abs.s (tu_0020A1F0.c's t20a_fabs) */
static inline f32 t2f7_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* abs.s in place (ModelSugo6.c's fabsf_m) */
static inline f32 t2f7_fabs_m(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %0" : "=f"(r) : "0"(x));
    return r;
}

/* a percent chance as a materialised 0 / 1 (tu_0020A1F0.c's t20a_chance) */
static inline int t2f7_chance(u32 n) {
    if (t2f7_rand() % 100 < n) {
        return 1;
    }
    return 0;
}

/* ---- code ---- */

//@ func_002F75C0 0x2f75c0
static int func_002F75C0(T2F7E *e, T2F7E *t) {
    QVec d;
    QVec p;
    if (e->fB8 & 0x180) {
        T2F7Bool has = e->f08 != NULL;
        Chara *tc;
        Chara *c;
        QVec *v;
        QVec *tp;
        QVec *cp;
        f32 ip;
        if (!has) {
            return 0;
        }
        tc = e->f08->f14;
        if (tc->m.b9C_2) {
            return 0;
        }
        c = e->f14;
        cp = &c->f40;
        v = &c->f70;
        tp = &tc->f40;
        vu0SubVector(&d, tp, cp);
        ip = vu0InnerProduct(&d, v);
        vu0OuterProduct(&d, &d, v);
        if (ip < 0.0f || !(vu0Distance2(&d, &SPR(QVec, 0xC0)) <= 250000.0f)) {
            return 0;
        }
        ip = vu0Distance(cp, tp);
        vu0ScaleVector(&d, v, 1.2f * ip);
        vu0AddVector(&p, cp, &d);
        if (!func_001FC110(cp, &p)) {
            return 0;
        }
        func_0020FB30(e, &p);
        return 1;
    }
    if (!(t->fBC & 0x10000)) {
        return 0;
    }
    {
        QVec *g = &t->f20;
        vu0CopyVector(&p, g);
    }
    func_0020FE90(e, &p, 1, t->f14->f50.y);
    func_0020FB30(e, &p);
    return 1;
}

//@ func_002F7800 0x2F7800
static void func_002F7800(T2F7E *e, T2F7E *t) {
    u32 fl = e->fBC;
    if (!(fl & 0x200000)) {
        if (!(e->fB8 & 0x180) && !(t->fBC & 0x200000)) {
            t2f7_stop(e->f14);
        } else {
            u32 m = 0x200000;
            u32 n;
            if (func_002F75C0(e, t)) {
                n = 10;
                m |= 0x10000;
            } else {
                n = 20;
            }
            e->fBC |= m;
            e->f78 = (u8)((n ? t2f7_rand() % n : 0) + 1);
        }
    } else if (!(e->fB8 & 0x180) && !(t->fBC & 0x200000)) {
        t2f7_stop(e->f14);
    } else if (fl & 0x10000) {
        if (e->f14->f13C == 0) {
            func_0020D9E0(e, 1);
            func_0020D9B0(e, 0x1008000);
            e->f78 = 0x78;
        } else if (func_0020F9B0(e) || !(t->fBC & 0x10000)) {
            t2f7_stop(e->f14);
            e->fBC &= ~0x210000;
        } else {
            t2f7_stop(e->f14);
            func_0020D9E0(e, 2);
            func_0020D9B0(e, 0x1010000);
        }
    } else {
        func_0020D9E0(e, 1);
        func_0020D9B0(e, 0x1008000);
    }
}

//@ func_002F7A50 0x2F7A50
void func_002F7A50(T2F7E *e) {
    T2F7E *t = t2f7_tgt(e);
    if (!(e->fBC & 0x10000)) {
        t2f7_state(e, 0);
    }
    switch (t->f7C) {
    case 0:
    case 1:
        func_002F7800(e, t);
        break;
    case 2:
    case 3:
        func_002F9C10(e);
        break;
    }
}

//@ func_002F7B20 0x2F7B20
static f32 func_002F7B20(T2F7E *e) {
    T2F7Bool has = e->f08 != NULL;
    QVec d;
    QVec *r;
    f32 a;
    f32 x;
    f32 ax;
    f32 lim;
    f32 s;
    if (!has) {
        return 0.0f;
    }
    vu0SubVector(&d, &e->f08->f14->f40, &e->f14->f40);
    a = vu0Micro30(d.x, d.z);
    r = &e->f14->f50;
    x = a - r->y;
    x = (3.1415927f < x) ? x - 6.2831855f : ((-3.1415927f >= x) ? 6.2831855f + x : x);
    ax = t2f7_fabs(x);
    if (!(ax <= 0.7853982f)) {
        func_0020D890(e);
        return ax;
    }
    t2f7_stop(e->f14);
    {
        f32 rate = e->f14->m.f6C;
        lim = 0.017453292f * rate;
    }
    if (!(ax <= lim)) {
        if (x >= 0.0f) {
            s = lim;
        } else {
            s = -lim;
        }
        a = wrap_h(r->y + s);
    }
    {
        Chara *c = e->f14;
        c->m.f58 = a;
        c->m.b9C_0 = 0;
        c->f50.y = a;
    }
    return ax;
}

//@ func_002F7D30 0x2f7d30
void func_002F7D30(T2F7E *e) {
    Chara *c;
    T2F7Bool has;
    f32 d;
    int far;
    if (e->fB8 & 0x180) {
        c = e->f14;
        if (e->fBC & 0x10000) {
            if ((c->m.f30->f18 & 1) && c->f13C == 0) {
                func_0020DB80(e);
            }
            return;
        }
        has = e->f08 != NULL;
        if (has) {
            far = func_002F7B20(e) > 1.5707964f;
            d = c->f50.y;
            for (e = e->f04; e != NULL; e = e->f04) {
                if (!(e->fBC & 0x10000)) {
                    Chara *o = e->f14;
                    o->m.f58 = d;
                    o->m.b9C_0 = 0;
                    o->f50.y = d;
                }
                if (far) {
                    u32 k = e->f7F;
                    if (k > 1) {
                        if (!(k & 1)) {
                            k++;
                        } else {
                            k--;
                        }
                    }
                    e->f7F = k;
                }
            }
        }
    }
}

//@ func_002F7E80 0x2f7e80
static void func_002F7E80(T2F7E *e, T2F7E *t) {
    QVec p;
    QVec d;
    if (e->fB8 & 0x180) {
        T2F7Bool has;
        Chara *tc;
        Chara *c;
        QVec *v;
        QVec *tp;
        QVec *cp;
        f32 ip;
        {
            const u8 *row = D_00397FE0[e->f7B];
            {
                u32 n = row[1];
                if (!(t2f7_rand() % 100 < n)) {
                    return;
                }
            }
        }
        has = e->f08 != NULL;
        if (!has) {
            return;
        }
        tc = e->f08->f14;
        if (tc->m.b9C_2) {
            return;
        }
        c = e->f14;
        cp = &c->f40;
        v = &c->f70;
        tp = &tc->f40;
        vu0SubVector(&d, tp, cp);
        ip = vu0InnerProduct(&d, v);
        vu0OuterProduct(&d, &d, v);
        if (ip < 0.0f || !(vu0Distance2(&d, &SPR(QVec, 0xC0)) <= 250000.0f)) {
            return;
        }
        ip = vu0Distance(cp, tp);
        vu0ScaleVector(&d, v, ip - 500.0f);
        vu0AddVector(&p, cp, &d);
        if (!func_001FC110(cp, &p)) {
            return;
        }
        func_0020FB30(e, &p);
    } else {
        if (!(t->fBC & 0x10000)) {
            return;
        }
        {
            QVec *g = &t->f20;
            vu0CopyVector(&p, g);
        }
        func_0020FE90(e, &p, 1, t->f14->f50.y);
        func_0020FB30(e, &p);
    }
    func_0020D840(e, 0x1010002);
    e->fBC |= 0x10000;
}

//@ func_002F8110 0x2F8110
void func_002F8110(T2F7E *e) {
    T2F7E *t = t2f7_tgt(e);
    if (e->fBC & 0x10000) {
        if (func_0020F9B0(e)) {
            t2f7_stop(e->f14);
        }
    } else {
        t2f7_state(e, 0);
        switch (t->f7C) {
        case 0:
        case 1:
            func_002F7E80(e, t);
            break;
        case 2:
        case 3:
            func_002F9C10(e);
            break;
        }
    }
}

/* Turns the character toward its target (called by tu_0020A1F0.c's func_0020D2C0 when the
 * record's f28 has 0x40; 0x80 calls 0x2F8B30): with f7F 1..6 the aim point moves sideways
 * (along the normal of the line, on the side away from the unit leader) by
 * ((f7F + 1) / 2) * 30; then a turn of 4 degrees per step (times m.f6C) toward it inside
 * +-45 degrees, and with flag 1 the pitch m.f60 (clamped to +-30 degrees).
 * A copy of tu_0020A1F0.c's turn code; the leader through an entry pointer local (a member
 * written directly folds 0xFD60 + 0x14 into one offset). 0x2F8B30 is the same for f7F 1..4 /
 * 6..9 with ((f7F % 5 + 1) / 2) * 40. Batch 163. */
//@ func_002F8220 0x2f8220
void func_002F8220(T2F7E *e) {
    T2F7Bool has = e->f08 != NULL;
    QVec cp;
    QVec tp;
    QVec d;
    QVec q;
    QVec *r;
    f32 a;
    f32 x;
    f32 ax;
    f32 lim;
    if (has) {
        int k;
        vu0CopyVector(&cp, &e->f14->f40);
        vu0CopyVector(&tp, &e->f08->f14->f40);
        vu0SubVector(&d, &tp, &cp);
        k = e->f7F;
        if (k > 0 && k < 7) {
            f32 f;
            vu0OuterProduct(&d, &d, &SPR(QVec, 0x10));
            vu0Normalize(&d, &d);
            f = ((k + 1) / 2) * 30;
            {
                T2F7E *o = T2F7_E(e->f10->f14);
                vu0SubVector(&q, &cp, &o->f14->f40);
            }
            if (vu0InnerProduct(&d, &q) < 0.0f) {
                f *= -1.0f;
            }
            vu0ScaleVector(&d, &d, f);
            vu0AddVector(&tp, &tp, &d);
            vu0SubVector(&d, &tp, &cp);
        }
        a = vu0Micro30(d.x, d.z);
        r = &e->f14->f50;
        x = a - r->y;
        x = (3.1415927f < x) ? x - 6.2831855f : ((-3.1415927f >= x) ? 6.2831855f + x : x);
        ax = t2f7_fabs(x);
        if (ax <= 0.7853982f) {
            {
                f32 rate = e->f14->m.f6C;
                lim = 0.06981317f * rate;
            }
            if (!(ax <= lim)) {
                f32 s;
                if (x >= 0.0f) {
                    s = lim;
                } else {
                    s = -lim;
                }
                a = wrap_h(r->y + s);
            }
            {
                Chara *c = e->f14;
                if (e->fBC & 1) {
                    f32 p;
                    if (ax <= 0.06981317f) {
                        p = -vu0Micro30(d.y, vu0DistanceXZ(&d, &SPR(QVec, 0xC0)));
                    } else {
                        p = 0.0f;
                    }
                    c->m.f58 = a;
                    c->m.b9C_0 = 0;
                    c->m.f50 = 0.034906585f;
                    c->m.f60 = p;
                    c->m.f60 = 0.5235988f > c->m.f60 ? c->m.f60 : 0.5235988f;
                    c->m.f60 = -0.5235988f > c->m.f60 ? -0.5235988f : c->m.f60;
                } else {
                    c->m.f58 = a;
                    c->m.b9C_0 = 0;
                    c->f50.y = a;
                }
            }
        }
    }
}

/* the officer's charge test (func_002F8970, distance class 0 / 1) */
//@ func_002F8690 0x2F8690
static int func_002F8690(T2F7E *e) {
    QVec d;
    QVec *r;
    Chara *tc;
    Chara *c;
    QVec *tp;
    QVec *cp;
    f32 x;
    if (!(e->fB8 & 0x180)) {
        return 0;
    }
    {
        /* the record pointer as a real local first: its load is numbered before the row's
           (batch 165) */
        UBaseRec *u = e->f68;
        const u8 *row = D_00397FE0[e->f7B];
        u32 n;
        if (u - D_004C7850[0] == 0x22F) {
            n = row[2];
        } else {
            n = row[3];
        }
        if (!t2f7_chance(n)) {
            return 0;
        }
    }
    {
        T2F7Bool has = e->f08 != NULL;
        if (!has) {
            return 0;
        }
    }
    cp = &e->f14->f40;
    tp = &e->f08->f14->f40;
    vu0SubVector(&d, tp, cp);
    r = &e->f14->f50;
    x = vu0Micro30(d.x, d.z) - r->y;
    if (x > 3.1415927f) {
        x -= 6.2831855f;
    } else if (x < -3.1415927f) {
        x += 6.2831855f;
    }
    x = t2f7_fabs_m(x);
    if (!(x <= 0.7853982f)) {
        return 0;
    }
    if (!func_001FC170(cp, tp)) {
        return 0;
    }
    c = e->f14;
    func_002EADC0(c->f14E, (t2f7_rand() & 1) ? 0x14 : 0x15);
    for (; e != NULL; e = e->f04) {
        e->fBC |= 0x10000;
        func_0020D9B0(e, 0x40000);
        func_0020D9E0(e, 1);
        e->fBC &= ~1;
    }
    return 1;
}

//@ func_002F8920 0x2F8920
static void func_002F8920(T2F7E *e) {
    if (func_00240E20(e)) {
        func_0020D9B0(e, 0x40000);
        e->fBC |= 1;
        func_0020EC00(e);
    }
}

//@ func_002F8970 0x2F8970
void func_002F8970(T2F7E *e) {
    T2F7E *t;
    u32 f = e->fB8;
    if (f & 0x180) {
        t = e;
    } else {
        T2F7Bool has = e->f08 != NULL;
        if (has) {
            QVec d;
            vu0SubVector(&d, &e->f08->f14->f40, &e->f14->f40);
            if (vu0Distance2(&d, &SPR(QVec, 0xC0)) <= 90000.0f) {
                f &= ~0x2000;
                e->fB8 = f;
                f |= 0x4000;
                e->fB8 = f;
                func_0020EC00(e);
                return;
            }
        }
        t = T2F7_E(e->f10->f14);
    }
    if (e->fBC & 0x10000) {
        e->fBC &= ~0x10000;
    } else {
        t2f7_state(e, 0);
        switch (t->f7C) {
        case 0:
        case 1:
            if (!func_002F8690(e)) {
                func_002F8920(e);
            }
            break;
        case 2:
        case 3:
            func_002F8920(e);
            break;
        }
    }
}

//@ func_002F8B30 0x2f8b30
void func_002F8B30(T2F7E *e) {
    T2F7Bool has = e->f08 != NULL;
    QVec cp;
    QVec tp;
    QVec d;
    QVec q;
    QVec *r;
    f32 a;
    f32 x;
    f32 ax;
    f32 lim;
    if (has) {
        int k;
        vu0CopyVector(&cp, &e->f14->f40);
        vu0CopyVector(&tp, &e->f08->f14->f40);
        vu0SubVector(&d, &tp, &cp);
        k = e->f7F;
        if ((k >= 1 && k <= 4) || (k >= 6 && k <= 9)) {
            f32 f;
            vu0OuterProduct(&d, &d, &SPR(QVec, 0x10));
            vu0Normalize(&d, &d);
            f = ((k % 5 + 1) / 2) * 40;
            {
                T2F7E *o = T2F7_E(e->f10->f14);
                vu0SubVector(&q, &cp, &o->f14->f40);
            }
            if (vu0InnerProduct(&d, &q) < 0.0f) {
                f *= -1.0f;
            }
            vu0ScaleVector(&d, &d, f);
            vu0AddVector(&tp, &tp, &d);
            vu0SubVector(&d, &tp, &cp);
        }
        a = vu0Micro30(d.x, d.z);
        r = &e->f14->f50;
        x = a - r->y;
        x = (3.1415927f < x) ? x - 6.2831855f : ((-3.1415927f >= x) ? 6.2831855f + x : x);
        ax = t2f7_fabs(x);
        if (ax <= 0.7853982f) {
            {
                f32 rate = e->f14->m.f6C;
                lim = 0.06981317f * rate;
            }
            if (!(ax <= lim)) {
                f32 s;
                if (x >= 0.0f) {
                    s = lim;
                } else {
                    s = -lim;
                }
                a = wrap_h(r->y + s);
            }
            {
                Chara *c = e->f14;
                if (e->fBC & 1) {
                    f32 p;
                    if (ax <= 0.06981317f) {
                        p = -vu0Micro30(d.y, vu0DistanceXZ(&d, &SPR(QVec, 0xC0)));
                    } else {
                        p = 0.0f;
                    }
                    c->m.f58 = a;
                    c->m.b9C_0 = 0;
                    c->m.f50 = 0.034906585f;
                    c->m.f60 = p;
                    c->m.f60 = 0.5235988f > c->m.f60 ? c->m.f60 : 0.5235988f;
                    c->m.f60 = -0.5235988f > c->m.f60 ? -0.5235988f : c->m.f60;
                } else {
                    c->m.f58 = a;
                    c->m.b9C_0 = 0;
                    c->f50.y = a;
                }
            }
        }
    }
}

//@ func_002F8FC0 0x2f8fc0
static int func_002F8FC0(T2F7E *e, T2F7E *t) {
    u32 fl = e->fBC;
    if (!(fl & 0x200000)) {
        if (e->fB8 & 0x180) {
            QVec d;
            QVec *r;
            Chara *c;
            QVec *tp;
            QVec *cp;
            f32 x;
            {
                const u8 *row = D_00397FE0[e->f7B];
                if (!t2f7_chance(row[5])) {
                    return 0;
                }
            }
            {
                T2F7Bool has = e->f08 != NULL;
                if (!has) {
                    return 0;
                }
            }
            cp = &e->f14->f40;
            tp = &e->f08->f14->f40;
            vu0SubVector(&d, tp, cp);
            r = &e->f14->f50;
            x = vu0Micro30(d.x, d.z) - r->y;
            if (x > 3.1415927f) {
                x -= 6.2831855f;
            } else if (x < -3.1415927f) {
                x += 6.2831855f;
            }
            x = t2f7_fabs_m(x);
            if (!(x <= 0.7853982f)) {
                return 0;
            }
            if (!func_001FC170(cp, tp)) {
                return 0;
            }
            c = e->f14;
            func_002EADC0(c->f14E, (t2f7_rand() & 1) ? 0x14 : 0x15);
        } else if (!(t->fBC & 0x200000)) {
            return 0;
        }
        e->fBC |= 0x200000;
        if (e->f7F < 5) {
            e->f78 = 0x78;
        }
    } else {
        fl &= ~0x200000;
        e->fBC = fl;
        e->fBC = fl | 0x10000;
        func_0020D9B0(e, 0x40000);
        func_0020D9E0(e, 2);
        if (e->f7F >= 5) {
            e->f78 = 0x78;
        }
        e->fBC &= ~1;
    }
    return 1;
}

//@ func_002F9270 0x2F9270
void func_002F9270(T2F7E *e) {
    T2F7E *t;
    u32 f = e->fB8;
    if (f & 0x180) {
        t = e;
    } else {
        T2F7Bool has = e->f08 != NULL;
        if (has) {
            QVec d;
            vu0SubVector(&d, &e->f08->f14->f40, &e->f14->f40);
            if (vu0Distance2(&d, &SPR(QVec, 0xC0)) <= 90000.0f) {
                f &= ~0x2000;
                e->fB8 = f;
                f |= 0x4000;
                e->fB8 = f;
                func_0020EC00(e);
                return;
            }
        }
        t = T2F7_E(e->f10->f14);
    }
    if (e->fBC & 0x10000) {
        e->fBC &= ~0x10000;
    } else {
        t2f7_state(e, 0);
        switch (t->f7C) {
        case 0:
        case 1:
            if (!func_002F8FC0(e, t)) {
                func_002F8920(e);
            }
            break;
        case 2:
        case 3:
            func_002F8920(e);
            break;
        }
    }
}

//@ func_002F9430 0x2F9430
static void func_002F9430(T2F7E *e, T2F7E *t) {
    QVec p;
    QVec d;
    QVec s;
    if (!(e->fBC & 0x200000)) {
        t2f7_stop(e->f14);
        if (e->fB8 & 0x180) {
            T2F7E *o;
            Chara *c;
            Chara *tc;
            QVec *cp;
            f32 dist;
            f32 d2;
            {
                const u8 *row = D_00397FE0[e->f7B];
                u32 k = row[0];
                if (!(t2f7_rand() % 100 < k)) {
                    return;
                }
            }
            o = e->f08;
            {
                T2F7Bool has = o != NULL;
                if (!has) {
                    return;
                }
            }
            c = e->f14;
            if (c->f11C == 0) {
                return;
            }
            tc = o->f14;
            if (tc->m.b9C_2) {
                return;
            }
            for (e = e->f04; e != NULL; e = e->f04) {
                if (e->fBC & 0x10000) {
                    t->f78 = 0x3C;
                    return;
                }
            }
            e = t;
            cp = &c->f40;
            vu0SubVector(&d, &tc->f40, cp);
            dist = vu0Distance(&d, &SPR(QVec, 0xC0));
            vu0ScaleVector(&s, &d, (1500.0f + dist) / dist);
            vu0AddVector(&p, cp, &s);
            if (!func_001FC140(cp, &p)) {
                d2 = vu0Distance(cp, &SPR(QVec, 0x740));
                if (d2 < 1000.0f + dist) {
                    return;
                }
                vu0ScaleVector(&s, &d, (d2 - 500.0f) / dist);
                vu0AddVector(&p, cp, &s);
            }
            func_0020FB30(e, &p);
        } else {
            if (!(t->fBC & 0x10000)) {
                return;
            }
            {
                QVec *g = &t->f20;
                vu0CopyVector(&p, g);
            }
            func_0020FE90(e, &p, 1, t->f14->f50.y);
            func_0020FB30(e, &p);
        }
        e->fBC |= 0x200000;
        e->f78 = (u8)(t2f7_rand() % 20 + 1);
    } else {
        func_0020D840(e, 0x1008001);
        e->fBC &= ~0x200000;
        e->fBC |= 0x10000;
    }
}

//@ func_002F97C0 0x2F97C0
static void func_002F97C0(T2F7E *e, T2F7E *o) {
    if (e->fBC & 0x200000) {
        if ((e->f0C->f14->m.f30->f18 & 1) && (o->f0C->f14->m.f30->f18 & 1)) {
            e->fBC &= ~0x210000;
        }
    } else if (func_0020F9B0(e) || (o->fBC & 0x200000)) {
        t2f7_stop(e->f14);
        e->fBC |= 0x200000;
    }
}

//@ func_002F98A0 0x2F98A0
void func_002F98A0(T2F7E *e) {
    T2F7Bool has = e->f0C != NULL;
    T2F7E *t;
    if (!has) {
        e->fB8 &= ~0x6000;
        e->fBC &= ~0x210000;
    } else {
        t = t2f7_tgt(e);
        if (e->fBC & 0x10000) {
            func_002F97C0(e, t);
        } else {
            t2f7_state(e, 0);
            switch (t->f7C) {
            case 0:
            case 1:
                func_002F9430(e, t);
                break;
            case 2:
            case 3:
                func_002F9C10(e);
                break;
            }
        }
    }
}

//@ func_002F99C0 0x2f99c0
void func_002F99C0(T2F7E *e) {
    T2F7Bool has = e->f08 != NULL;
    QVec d;
    QVec *r;
    f32 a;
    f32 x;
    f32 ax;
    f32 lim;
    f32 s;
    if (has) {
        vu0SubVector(&d, &e->f08->f14->f40, &e->f14->f40);
        a = vu0Micro30(d.x, d.z);
        r = &e->f14->f50;
        x = a - r->y;
        x = (3.1415927f < x) ? x - 6.2831855f : ((-3.1415927f >= x) ? 6.2831855f + x : x);
        ax = t2f7_fabs(x);
        if (ax <= 0.7853982f) {
            {
                f32 rate = e->f14->m.f6C;
                lim = 0.0043633231f * rate;
            }
            if (!(ax <= lim)) {
                if (x >= 0.0f) {
                    s = lim;
                } else {
                    s = -lim;
                }
                a = wrap_h(r->y + s);
            }
            {
                Chara *c = e->f14;
                c->m.f58 = a;
                c->m.b9C_0 = 0;
                c->f50.y = a;
            }
        }
    }
}

//@ func_002F9B80 0x2F9B80
static void func_002F9B80(T2F7E *e) {
    if (!(e->fBC & 0x200000)) {
        e->fBC |= 0x200000;
        e->f78 = (u8)(t2f7_rand() % 20 + 1);
    } else {
        func_0020D9E0(e, 1);
        func_0020D9B0(e, 0x1008000);
    }
}

//@ func_002F9C10 0x2F9C10
static void func_002F9C10(T2F7E *e) {
    t2f7_stop(e->f14);
    e->fBC &= ~0x210000;
}

//@ func_002F9C50 0x2F9C50
void func_002F9C50(T2F7E *e) {
    T2F7E *t = t2f7_tgt(e);
    t2f7_state(e, 0);
    switch (t->f7C) {
    case 0:
    case 1:
        func_002F9B80(e);
        break;
    case 2:
    case 3:
        func_002F9C10(e);
        break;
    }
}
