#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "vu0.h"
#include "model.h"
#include "SecretsScene.h"
#include "MotionManager.h"
#include "ModelManager.h"
#include "macros.h"
#include "Weapon.h"      /* func_0016BEF0 / func_0016BF20 (batch 83) */
#include "HorseModel.h"  /* func_002F3B80 (batch 163) */
#include "tu_002DC670.h" /* func_002DCFC0 (batch 251) */
#include "tu_00204B00.h" /* func_00205150 */
#include "tu_0017CEA0.h" /* the search grid func_0017CEA0 / func_0017D2C0 (batch 253) */
#include "effect.h"      /* func_001CE7B0 */
#include "tu_002E9440.h" /* func_002EB0E0 */
#include "tu_001652F0.h" /* func_00166C40 */

typedef QVec Vec;  /* include/types.h */
typedef struct { f32 m[4][4]; } __attribute__((aligned(16))) MmMat;

int func_0016ABA0(Chara *p, Chara *o, int k, int m);
int func_00169C30(Chara *p, Chara *o, int k, Vec *pos, s16 *out, int m);   /* tu_00167600.c (its result: func_00172DD0) */

inline int act_busy(Chara *p) {
    u32 f = p->m.f30->f18;
    if (f & 0x100000) {
        return 1;
    }
    if (f & 0x20) {
        return 1;
    }
    if (f & 0x40) {
        return 1;
    }
    if (f & 0x8000000) {
        return 1;
    }
    if (p->b19F_3) {
        return 1;
    }
    return 0;
}

//@ func_001713B0 0x1713b0
static int func_001713B0(Chara *o, Chara *p, int k) {
    Vec v;
    s16 t;
    u8 a;
    if (act_busy(p)) {
        return 0;
    }
    a = p->f154;
    if (o->f154 != a) {
        return 0;
    }
    if (func_0016ABA0(p, o, k, -1)) {
        return 0;
    }
    if (o->b19C_5 && !p->b19C_5) {
        return 0;
    }
    vu0CopyVector(&v, &o->f90);
    func_00169C30(p, o, k, &v, &t, -1);
    p->b19F_3 = 1;
    vu0SubVector(&p->f80, &p->f90, &p->f40);
    return 1;
}

//@ func_00171540 0x171540
static int func_00171540(Chara *o, Chara *p, int k) {
    Vec v;
    s16 t;
    u8 a;
    if (p->m.f30->f18 & 0x40) {
        return 0;
    }
    a = p->f154;
    if (o->f154 == a) {
        return 0;
    }
    if (func_0016ABA0(p, o, k, -1)) {
        return 0;
    }
    if (p->f118 == 0x3C) {
        p = p->m.fAC;
        if (!p) {
            return 0;
        }
    }
    vu0CopyVector(&v, &o->f90);
    func_00169C30(p, o, k, &v, &t, -1);
    p->b19F_3 = 1;
    vu0SubVector(&p->f80, &p->f90, &p->f40);
    return 1;
}

/* D_00378680 (.rodata table): types.h (batch 60) */
/* func_002DCFC0: tu_002DC670.h (batch 251; was `int k`, the attack record) */

//@ func_00171650 0x171650
static int func_00171650(Chara *o, Chara *p, int k) {
    Vec v;
    s16 t;
    Chara *q;
    u8 a;
    if (act_busy(p) || !(q = o->m.fAC)) {
        return 0;
    }
    a = p->f154;
    if (q->f154 == a) {
        return 0;
    }
    if (func_0016ABA0(p, q, k, o->f14E + 0x40)) {
        return 0;
    }
    if (p->f154 != o->f154) {
        int r = 0;
        u8 *b = D_00378680 + o->f180 * 2;
        u8 c = b[0x1D07];
        if (c < 3) {
            if (p->f1BA < 4) {
                r = 1;
            }
        } else if (c < 4) {
            if (p->f1BA < 2) {
                r = 1;
            }
        }
        if (r) {
            return 1;
        }
    }
    vu0CopyVector(&v, &o->f90);
    func_00169C30(p, q, k, &v, &t, o->f14E + 0x40);
    func_002DCFC0(p, q, (Atk *)k, o->f14E + 0x40);
    p->b19F_3 = 1;
    vu0SubVector(&p->f80, &p->f90, &p->f40);
    return 0;
}

//@ func_00171860 0x171860
static f32 func_00171860(f32 a) {
    f32 s, c;
    vu0Micro20(a, &s, &c);
    s *= 45.0f;
    c *= 140.0f;
    return vu0Sqrt(c * c + s * s);
}

void func_0015FB70(Chara *c, u16 k);     /* tu_0015FB70.c */
extern f32 D_0039BF78;                   /* .sdata, 1.0f: scale of the sum of the radii */
extern u8 D_00363110[];                  /* .data: the effect record of Chara.f180 */

/* the effect parameter records at D_0039C4F0 + 0x10 (tu_00151020.c's Rec48 / FXT / fx) */
typedef struct { u8 b[0x48]; } MmRec48;
static inline MmRec48 *mmc_fx(MmRec48 *t, int i) {
    return t + i;
}
#define MMC_FXT ((MmRec48 *)((u8 *)D_0039C4F0 + 0x10))

/* members of Chara that are padding in types.h */
typedef struct {
    u8 pad000[0x150];
    f32 f150;           /* 0x150 */
    u8 pad154[0x17A - 0x154];
    u16 f17A;           /* 0x17A frames in a row in which it gave way */
    u8 pad17C[0x197 - 0x17C];
    union {
        u8 f197;
        struct {
            s8 b0 : 1;  /* 0x197: takes part in the test */
            s8 b1 : 1;  /* its body strikes its own side (func_001713B0) */
            s8 b2 : 1;  /* a ridden 0x3C one whose action strikes (third loop) */
            s8 b3 : 1;  /* its body strikes the others (func_00171540) */
        } b;
    } u;
} MmCol;
#define MMC(c) ((MmCol *)(c))

extern u8 D_004C2120[];
/* = ChList, which the unit defines further down */
typedef struct {
    Chara *e[160];
    u32 n;
} MmcList;
/* = mm_held, further down in the unit */
static inline int mmc_held(Chara *c) {
    return c->m.fA4 != NULL ? c->m.f95 < 0xFF : 0;
}
/* volatile: abs.s right after its lwc1 (as mm_abs) */
static inline f32 mmc_abs(f32 a) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}
static inline f32 mmc_wrap(f32 a) {
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}
/* the side read first from o */
static inline int mmc_side(Chara *t, Chara *o) {
    u8 a = o->f154;
    return t->f154 == a;
}
/* k * v as an inline: the constant in $f0, the loaded value in $f1 (plain `0.5f * v`: swapped) */
static inline f32 mmc_mul(f32 k, f32 v) {
    return k * v;
}
static inline int mmc_run(Chara *c) {
    Mov *m = &c->m;
    if ((m->f30->f1C & 0x8000000) && !(m->f4C < 13.9999f)) {
        return 1;
    }
    return 0;
}
static inline int mmc_act(Chara *c) {
    u32 f = c->m.f30->f18;
    if ((f & 0x20) && (f & 0x800)) {
        return 1;
    }
    return 0;
}
/* who gives way when c and o overlap: 1 = o is pushed, 0 = c */
static inline int mmc_first(Chara *c, Chara *o) {
    if ((u32)(c->f118 - 0x3D) < 3) {
        return 1;
    }
    if ((u32)(o->f118 - 0x3D) < 3) {
        return 0;
    }
    if (c->b199_3) {
        return 1;
    }
    if (o->b199_3) {
        return 0;
    }
    if (c->f118 == 0x3C) {
        Chara *a = c->m.fAC;
        if (o->f118 == 0x3C) {
            Chara *b = o->m.fAC;
            if (!a) {
                return 0;
            }
            if (!b) {
                return 1;
            }
            if (a->f14E < 2) {
                if (b->f14E < 2) {
                    if (c->f180 == o->f180) {
                        return a->f14E == 0;
                    }
                    return c->f180 > o->f180;
                }
                return 1;
            }
            if (b->f14E < 2) {
                return 0;
            }
        }
        return 1;
    }
    if (o->f118 == 0x3C) {
        Chara *a = o->m.fAC;
        if (c->f118 == 0x3C) {
            Chara *b = c->m.fAC;
            if (!a) {
                return 0;
            }
            if (!b) {
                return 1;
            }
            if (a->f14E < 2) {
                if (b->f14E < 2) {
                    if (c->f180 == o->f180) {
                        return a->f14E == 0;
                    }
                    return c->f180 <= o->f180;
                }
                return 0;
            }
            if (b->f14E < 2) {
                return 1;
            }
        }
        return 0;
    }
    if (c->f14E < 2) {
        return 1;
    }
    if (o->f14E < 2) {
        return 0;
    }
    if (mmc_act(c)) {
        return 1;
    }
    if (mmc_act(o)) {
        return 0;
    }
    {
        u32 a = c->f1BA;
        u32 b = o->f1BA;
        if (a < b) {
            return 1;
        }
        if (a > b) {
            return 0;
        }
    }
    {
        Obj4F5940 *a = &D_004E5BE0.e[c->f178];
        Obj4F5940 *b = &D_004E5BE0.e[o->f178];
        u32 x = a->data[0x7B];
        u32 y = b->data[0x7B];
        if (x == y) {
            return MMC(c)->f150 < MMC(o)->f150;
        }
        return x > y;
    }
}

/* keeps the characters from standing inside each other */
//@ func_001718D0 0x1718d0
static void func_001718D0(void) {
    Vec p;
    Vec q;
    Vec d;
    MmcList l;
    f32 box[4];
    Chara *c;
    Chara *o;
    int i;
    u32 n;
    int k1 = (int)mmc_fx(MMC_FXT, 0xB3);
    int k2 = (int)mmc_fx(MMC_FXT, 0xB4);
    /* who takes part, and how */
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        MMC(c)->u.f197 = 0;
        c->b199_2 = 0;
        if (!c->b198_1 || !c->f11C || (c->m.f30->f18 & 0x200) || c->m.fA8 || mmc_held(c)
            || c->b19E_7 || c->b19C_7 || c->b19D_3) {
            continue;
        }
        MMC(c)->u.b.b0 = 1;
        if (c->f118 == 0x3C) {
            if (c->m.fAC && (c->m.f30->f1C & 0x8000000)) {
                MMC(c)->u.b.b2 = 1;
            }
        } else if (c->f118 < 0x3C) {
            if (c->f192) {
                MMC(c)->u.b.b3 = 1;
            } else if (!(c->m.f30->f18 & 0x8000000) && mmc_run(c)) {
                MMC(c)->u.b.b1 = 1;
            }
        }
    }
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        f32 e;
        f32 h;
        f32 rad;
        if (!MMC(c)->u.b.b0) {
            continue;
        }
        e = 22.0f + c->f114->f80.z;
        box[0] = c->f40.x - e;
        box[1] = c->f40.x + e;
        box[2] = c->f40.z - e;
        box[3] = c->f40.z + e;
        l.n = 0;
        func_0017D2C0((T17Grid *)D_004C2120, (T17List *)&l, box);
        h = mmc_mul(0.5f, c->f114->f80.y);
        if ((u32)(c->f118 - 0x3D) < 3) {
            vu0CopyVector(&p, &c->f40);
        } else {
            vu0CopyVector(&p, &c->f90);
            p.y += h;
        }
        rad = c->f114->f80.z;
        for (n = 0; n < l.n; n++) {
            f32 oh;
            f32 r;
            f32 sum;
            f32 d2;
            f32 len;
            f32 push;
            o = l.e[n];
            if (o == c || !MMC(o)->u.b.b0 || o == c->m.fA8 || o->m.fA8 == c || o == c->m.fAC
                || o->m.fAC == c) {
                continue;
            }
            oh = mmc_mul(0.5f, o->f114->f80.y);
            if ((u32)(o->f118 - 0x3D) < 3) {
                vu0CopyVector(&q, &o->f40);
            } else {
                vu0CopyVector(&q, &o->f90);
                q.y += oh;
            }
            vu0SubVector(&d, &q, &p);
            if (c->f118 == 0x3C) {
                rad = func_00171860(mmc_wrap(vu0Micro30(d.x, d.z) - c->f50.y));
                r = o->f114->f80.z;
            } else if (o->f118 == 0x3C) {
                f32 a = vu0Micro30(-1.0f * d.x, -1.0f * d.z);
                a += 3.1415927f;
                if (a > 3.1415927f) {
                    a -= 6.2831855f;
                }
                r = func_00171860(mmc_wrap(a - o->f50.y));
            } else {
                r = o->f114->f80.z;
            }
            sum = D_0039BF78 * (rad + r);
            d2 = vu0Distance2XZ(&d, (void *)0x700000C0);
            if (!(d2 <= sum * sum) || !(mmc_abs(d.y) <= h + oh)) {
                continue;
            }
            if (MMC(c)->u.b.b3 && !o->b19F_3 && func_00171540(c, o, k2)) {
                continue;
            }
            if (MMC(c)->u.b.b1 && o->f118 < 0x3C && func_001713B0(c, o, k1)) {
                continue;
            }
            d.y = 0.0f;
            len = vu0Sqrt(d2);
            push = sum - len;
            vu0DivVector(&d, &d, len);
            if (mmc_first(c, o)) {
                vu0ScaleVector(&d, &d, push);
                vu0AddVector(&o->f90, &o->f90, &d);
                vu0SubVector(&o->f40, &o->f90, &o->f80);
            } else {
                vu0ScaleVector(&d, &d, -1.0f * push);
                vu0AddVector(&c->f90, &c->f90, &d);
                vu0SubVector(&c->f40, &c->f90, &c->f80);
                c->b199_2 = 1;
            }
            if (c->f118 == 0x3C && o->f14E < 2) {
                Chara *t = c->m.fAC;
                if (!t) {
                    t = c;
                }
                if (t->f14E >= 2 && mmc_side(t, o) && (c->m.f30->f18 & 0x80)) {
                    func_0015FB70(c, 9);
                    c->b19F_7 = 1;
                }
            }
        }
    }
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        f32 e;
        f32 h;
        f32 rad;
        if (c->b199_2) {
            MMC(c)->f17A++;
        } else {
            MMC(c)->f17A = 0;
        }
        if (!MMC(c)->u.b.b2 || c->f118 != 0x3C) {
            continue;
        }
        e = 50.0f + c->f114->f80.z;
        box[0] = c->f40.x - e;
        box[1] = c->f40.x + e;
        box[2] = c->f40.z - e;
        box[3] = c->f40.z + e;
        l.n = 0;
        func_0017D2C0((T17Grid *)D_004C2120, (T17List *)&l, box);
        h = mmc_mul(0.5f, c->f114->f80.y);
        vu0CopyVector(&p, &c->f90);
        p.y += h;
        rad = mmc_mul(1.1f, c->f114->f80.z);
        for (n = 0; n < l.n; n++) {
            f32 oh;
            f32 sum;
            f32 d2;
            o = l.e[n];
            if (o == c || !MMC(o)->u.b.b0 || o->f118 >= 0x3C || o == c->m.fA8 || o->m.fA8 == c
                || o == c->m.fAC || o->m.fAC == c) {
                continue;
            }
            oh = mmc_mul(0.5f, o->f114->f80.y);
            vu0CopyVector(&q, &o->f90);
            q.y += oh;
            vu0SubVector(&d, &q, &p);
            sum = D_0039BF78 * (rad + o->f114->f80.z);
            d2 = vu0Distance2XZ(&d, (void *)0x700000C0);
            if (!(d2 <= sum * sum) || !(mmc_abs(d.y) <= h + oh)) {
                continue;
            }
            d.y = 0.0f;
            vu0Normalize(&d, &d);
            if (vu0InnerProduct(&d, &c->f70) < 0.75f) {
                continue;
            }
            if (func_00171650(c, o, (int)mmc_fx(MMC_FXT, D_00363110[c->f180]))) {
                if (c->m.f30->f18 & 0x80) {
                    func_0015FB70(c, 9);
                    c->b19F_7 = 1;
                }
                break;
            }
        }
    }
}

/* func_00172790 (batch 251): the wall / floor test of a moving character. Two hit tests
   (func_001FAA80) of the move from fB0 to f90 lowered by 50: on a floor hit (0x100) the
   heights follow the floor; 0x8000 = blocked (back to fB0, unless the action or a grab says
   no); a wall hit is slid along the wall normal (the second test from the hit point to the
   slid point). The 0x40-byte block: tu_00151020.c Hit40, SecHit (types.h) + the normal. */
typedef struct {
    Vec *f0;            /* 0x00 from (SecHit.f0) */
    Vec *f4;            /* 0x04 to */
    Chara *f8;          /* 0x08 */
    f32 fC;             /* 0x0C */
    f32 f10;            /* 0x10 */
    f32 f14;
    u32 f18;            /* 0x18 result flags */
    f32 f1C;            /* 0x1C floor height */
    Vec f20;            /* 0x20 hit point */
    Vec f30;            /* 0x30 wall normal */
} MmHit;
int func_001523B0(Chara *o, Vec *v);     /* tu_00151020.c: the wall normal test */
static inline int mm_held(Chara *c) {
    return c->m.fA4 != NULL ? c->m.f95 < 0xFF : 0;
}
/* volatile: abs.s right after its lwc1 (the non-volatile form lets the constant move up) */
static inline float mm_abs(float a) {
    float r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}
static inline void mm_mark(Chara *t, int wall, int x) {
    t->b19D_2 = wall;
    t->b19F_6 = x;
}
/* a wall bit: u32 return and `? 1 : 0` at the use give the original's
   lw (reload) / sltu / sltu / andi 1 before the bitfield insert */
static inline u32 mm_hw(MmHit *h) {
    return (h->f18 & 2) != 0;
}
//@ func_00172790 0x172790
static void func_00172790(Chara *c) {
    MmHit w;
    MmHit w2;
    Vec f;
    Vec e;
    Vec d;
    Vec from;
    Vec to;
    f32 top = c->f90.y;
    f32 base = c->f40.y;
    f32 r = c->f114->f80.y;
    f32 k;
    vu0CopyVector(&from, &c->fB0);
    vu0CopyVector(&to, &c->f90);
    to.y = from.y = c->f40.y - 50.0f;
    w.f0 = &from;
    w.f4 = &to;
    w.f8 = c;
    w.fC = c->f114->f80.z;
    w.f10 = r;
    func_001FAA80((SecHit *)&w);
    if (w.f18 & 0x100) {
        f32 dy = top - base;
        base = 50.0f + w.f1C;
        top = base + dy;
    }
    if (c->f14E < 2) {
        c->b19D_2 = mm_hw(&w) ? 1 : 0;
    } else if (c->f118 == 0x3C) {
        Chara *t = c->m.fAC;
        if (t != NULL) {
            if (t->f14E < 2) {
                t->b19D_2 = mm_hw(&w) ? 1 : 0;
                t->b19F_6 = (w.f18 & 4) ? 1 : 0;
            } else {
                mm_mark(t, 0, 0);
            }
        }
    }
    if (w.f18 & 0x8000) {
        if (!(c->m.f30->f18 & 0x8000000) && !mm_held(c)) {
            vu0SubVector(&d, &c->f90, &c->fB0);
            vu0CopyVector(&c->f90, &c->fB0);
            vu0SubVector(&c->f40, &c->f40, &d);
            c->f90.y = top;
            c->f40.y = base;
        }
        return;
    }
    if (!(w.f18 & 0xFF)) {
        c->f188 = 0;
        c->f90.y = top;
        c->f40.y = base;
        return;
    }
    if (mm_abs(w.f30.y) < 0.0001f && func_001523B0(c, &w.f30)) {
        vu0SubVector(&d, &c->f90, &w.f20);
        vu0CopyVector(&c->f90, &w.f20);
        vu0SubVector(&c->f40, &c->f40, &d);
        c->f90.y = top;
        c->f40.y = base;
        c->f188 = 0;
        return;
    }
    vu0CopyVector(&f, &w.f20);
    {
        f32 pd = -1.0f * vu0InnerProduct(&w.f30, &f);
        f32 inv = 1.0f / vu0InnerProduct(&w.f30, &w.f30);
        k = 1.05f * (inv * (-pd - vu0InnerProduct(&w.f30, w.f4)));
    }
    vu0ScaleVector(&e, &w.f30, k);
    vu0AddVector(&e, &e, w.f4);
    w2.f0 = &f;
    w2.f4 = &e;
    *(u64 *)&w2.f8 = *(u64 *)&w.f8;
    w2.f10 = r;
    func_001FAA80((SecHit *)&w2);
    if (w2.f18 & 0x100) {
        f32 dy = top - base;
        base = 50.0f + w2.f1C;
        top = base + dy;
    }
    if (w2.f18 & 0x8000) {
        if (!(c->m.f30->f18 & 0x8000000) && !mm_held(c)) {
            vu0SubVector(&d, &c->f90, w2.f0);
            vu0CopyVector(&c->f90, w2.f0);
            vu0SubVector(&c->f40, &c->f40, &d);
            c->f90.y = top;
            c->f40.y = base;
        }
    } else if (!(w2.f18 & 0xFF)) {
        vu0SubVector(&d, &c->f90, &e);
        vu0CopyVector(&c->f90, &e);
        vu0SubVector(&c->f40, &c->f40, &d);
        c->f90.y = top;
        c->f40.y = base;
    } else {
        vu0SubVector(&d, &c->f90, &w2.f20);
        vu0CopyVector(&c->f90, &w2.f20);
        vu0SubVector(&c->f40, &c->f40, &d);
        c->f90.y = top;
        c->f40.y = base;
    }
    c->f188++;
}

//@ func_00172CD0 0x172cd0
static void func_00172CD0(void) {
    int i;
    Chara *c;
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        if (!c->b198_1) {
            continue;
        }
        if (c->b19C_7 && (c->f15A == 0 || c->f15A == 3)) {
            continue;
        }
        if (c->m.fA8) {
            u16 k = c->m.f30->f00;
            if (k != 0x55 && k != 0x56 && k != 0x60 && k != 0x61) {
                continue;
            }
        }
        if ((u32)(c->f118 - 0x3D) <= 2) {
            continue;
        }
        if (c->b198_4) {
            func_00172790(c);
        }
    }
}

/* characters near a box: list filled by func_0017D2C0 (count after the array) */
typedef struct {
    Chara *e[160];
    u32 n;
} ChList;
extern u8 D_004C2120[];

/* a blade record of a weapon (tu_00167600.c T167Rec): lit = bit 1 of 0x60 */
typedef struct {
    u8 pad00[0x60];
    s8 b60_0 : 1;
    s8 b60_1 : 1;
} MmBlade;
/* a weapon (Chara + 0x290, 0x70 each; tu_00167600.c T167Wpn) */
typedef struct {
    u8 pad00[0x4C];
    s8 b4C_0 : 1;
    s8 b4C_1 : 1;       /* lit */
    u8 pad4D[3];
    MmBlade *r50[2];    /* 0x50 */
    MmBlade *r58[2];    /* 0x58 */
    u8 pad60[0x10];
} MmWpn;
/* a body point (Chara + 0x450, 0x30 each; tu_00167600.c T167Fx) */
typedef struct {
    Vec f00;            /* 0x00 */
    Vec f10;            /* 0x10 the previous frame's */
    f32 f20;            /* 0x20 radius */
    s8 b24_0 : 1;       /* 0x24 on */
    u8 pad25[0xB];
} MmFx;
typedef struct {
    u8 pad000[0x290];
    MmWpn w[4];         /* 0x290 */
    MmFx fx[10];        /* 0x450 */
} MmChW;
#define MM_W(c) (((MmChW *)(c))->w)
#define MM_FX(c) (((MmChW *)(c))->fx)

int func_00152DA0(Chara *o, Chara *p, int a);           /* tu_00151020.c */
void func_00152080(Chara *o, int f);                    /* tu_00151020.c */
void func_00153420(Chara *o, Chara *p);                 /* tu_00151020.c */
int func_0016A820(MmWpn *w, Chara *o, Vec *out);        /* tu_00167600.c */
int func_0016A910(Chara *o, Vec *p, Vec *out, f32 r);   /* tu_00167600.c */
void func_00169A70(Chara *o, Chara *p, int k, int on, Vec *v); /* tu_00167600.c */
void func_0015FB90(Chara *o, Chara *p);                 /* tu_0015FB70 */
int func_001FB080(MmBlade *r, Chara *c, int a);         /* StgTexture.c */
int func_001FAEF0(SecHit *h, int a);                           /* StgTexture.c */

/* the rider of a horse (kind 0x3C, its link 0x28C), else the character itself */
static inline Chara *mm_rider(Chara *c) {
    Chara *p;
    if (c->f118 == 0x3C && (p = c->m.fAC) != NULL) {
        return p;
    }
    return c;
}

/* the hit pass of the characters: every attack in progress against the characters near it
   (blades, then body points), and the two players' attacks against the stage */
//@ func_00172DD0 0x172dd0
static void func_00172DD0(void) {
    s16 t;
    Vec v;
    ChList l;
    f32 box[4];
    MmHit h;
    int i;
    Chara *c;
    Chara *o;
    u32 n;
    int k;
    int j;
    MmFx *f;

    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        int a;
        f32 sc;
        f32 e;
        if (!c->b198_1 || !c->f11C) {
            continue;
        }
        a = (int)c->m.f30->f14;
        if (!a) {
            continue;
        }
        if (((Atk *)a)->f28 & 0x1000) {
            sc = 2.0f;
        } else {
            sc = 1.0f;
        }
        e = 500.0f + c->f114->f80.z;
        box[0] = c->f40.x - e;
        box[1] = c->f40.x + e;
        box[2] = c->f40.z - e;
        box[3] = c->f40.z + e;
        l.n = 0;
        func_0017D2C0((T17Grid *)D_004C2120, (T17List *)&l, box);
        for (n = 0; n < l.n; n++) {
            int done = 0;
            o = l.e[n];
            if (!o->b198_1 || o == c || o->f154 == c->f154) {
                continue;
            }
            if (c->b19C_1 && o->b19C_1) {
                if (func_00152DA0(o, c, a) == 1) {
                    func_00152080(o, 1);
                    func_00152080(c, 1);
                    o->b19C_1 = 0;
                    c->b19C_1 = 0;
                    func_00153420(o, c);
                }
                continue;
            }
            if (func_0016ABA0(o, c, a, -1)) {
                continue;
            }
            for (k = 0; k < 2; k++) {
                MmWpn *w = &MM_W(c)[k];
                if (!done && w->b4C_1 && func_0016A820(w, o, &v)) {
                    Chara *p;
                    if (o->f118 == 0x3C) {
                        p = o->m.fAC;
                    } else {
                        p = o;
                    }
                    if (p) {
                        func_00169A70(c, p, a, func_00169C30(p, c, a, &v, &t, -1), &v);
                        func_002DCFC0(p, c, (Atk *)a, -1);
                        if (c->f14E < 2) {
                            func_0015FB90(c, p);
                        }
                    }
                    done = 1;
                }
            }
            if (!o->b198_1) {
                continue;
            }
            /* two steps: `f = MM_FX(c)` would be computed once before the list loop */
            f = (MmFx *)c;
            f = MM_FX(f);
            for (j = 0; j < 10; j++, f++) {
                if (!done && f->b24_0 && func_0016A910(o, &f->f00, &v, f->f20 * sc)) {
                    Chara *p = mm_rider(c);
                    Chara *q;
                    if (o->f118 == 0x3C) {
                        q = o->m.fAC;
                    } else {
                        q = o;
                    }
                    if (q) {
                        func_00169A70(p, q, a, func_00169C30(q, p, a, &v, &t, -1), &v);
                        func_002DCFC0(q, p, (Atk *)a, -1);
                        if (p->f14E < 2) {
                            func_0015FB90(p, q);
                        }
                    }
                    break;
                }
            }
        }
    }
    for (i = 0, c = D_00484350; i < 2; i++, c++) {
        int a;
        if (!c->b198_1 || !c->f11C) {
            continue;
        }
        a = (int)c->m.f30->f14;
        if (!a) {
            continue;
        }
        for (k = 0; k < 2; k++) {
            MmWpn *w = &MM_W(c)[k];
            if (w->b4C_1) {
                for (j = 0; j < 2; j++) {
                    if (w->r50[j] && w->r50[j]->b60_1) {
                        func_001FB080(w->r50[j], c, a);
                    }
                }
                for (j = 0; j < 2; j++) {
                    if (w->r58[j] && w->r58[j]->b60_1) {
                        func_001FB080(w->r58[j], c, a);
                    }
                }
            }
        }
        for (f = MM_FX(c), k = 0; k < 10; k++, f++) {
            if (f->b24_0) {
                h.f0 = &f->f10;
                h.f4 = &f->f00;
                h.f8 = c;
                h.fC = f->f20;
                h.f10 = 0.0f;
                func_001FAEF0((SecHit *)&h, a);
            }
        }
    }
}

/* an effect parameter record (0x48) at D_0039C4F0 + 0x10 (tu_00151020.c's Rec48); its flags
   at 0x28 are read by the same functions as an attack record's (Atk) */
typedef struct {
    u8 pad00[0x28];
    u32 f28;            /* 0x28 flags (0x80000000: may hit the same group again) */
    u8 pad2C[4];
    u32 f30;            /* 0x30 flags */
    u8 f34;             /* 0x34 (func_002DCFC0's last argument) */
    u8 pad35[0x43 - 0x35];
    u8 f43;             /* 0x43 the record it goes on with (flag 0x400) */
    u8 pad44[4];
} MmFxRec;
#define MM_FXT ((MmFxRec *)((u8 *)D_0039C4F0 + 0x10))

/* an effect object of the pool D_004BD2F0 (MotionManager.h's Eff, Bullet.c's Bullet) */
typedef struct {
    Vec f00;
    Vec f10;            /* 0x10 direction */
    Vec f20;            /* 0x20 */
    Vec f30;            /* 0x30 position */
    Vec f40;            /* 0x40 the previous frame's */
    u8 pad50[0x20];
    MmFxRec *f70;       /* 0x70 its record */
    u8 pad74[4];
    f32 f78;            /* 0x78 radius */
    u8 pad7C[4];
    f32 f80;            /* 0x80 half height */
    u8 pad84[4];
    Chara *f88;         /* 0x88 owner */
    s8 b8C_0 : 1;       /* 0x8C in use */
    u8 pad8D[0x96 - 0x8D];
    u16 f96;            /* 0x96 the owner's side (f154), 3 = none */
    u8 pad98[0xA4 - 0x98];
    int fA4;            /* 0xA4 */
    u32 fA8;            /* 0xA8 */
    u8 padAC[4];
    u64 fB0;            /* 0xB0 the groups it has hit, a bit each */
    u8 padB8[8];
} MmShot;

/* a weapon of a character (Chara + 0x290, 0x70 each; tu_00167600.c T167Wpn) */
typedef struct {
    u8 pad00[0x4C];
    s8 b0 : 1;          /* 0x4C */
    s8 b1 : 1;
    s8 b2 : 1;
    s8 b3 : 1;
    s8 b4 : 1;
    u8 pad4D[0x70 - 0x4D];
} MmShWpn;
typedef struct {
    u8 pad000[0x290];
    MmShWpn w[2];
} MmShCh;
#define MM_SHW(c) (((MmShCh *)(c))->w)

int func_001B4BD0(MmShot *e, MmShWpn *w, Vec *out, Vec *a);    /* Bullet.c */
int func_0016AA40(Chara *o, Vec *p, Vec *prev, Vec *out, f32 r, f32 hr);  /* tu_00167600.c */
void func_0016A1A0(Chara *o, int v);                           /* tu_00167600.c */
void func_0016A420(Chara *o, int v);                           /* tu_00167600.c */
void func_0016A690(Chara *o);                                  /* tu_00167600.c */
void func_00169A70(Chara *o, Chara *p, int k, int on, Vec *v); /* tu_00167600.c */
void func_001D7A10(Chara *o, Chara *p);                        /* tu_001D5740.c */
void func_001D7B50(Chara *o, Chara *p);                        /* tu_001D5740.c */
int func_0029D9C0(Chara *o);                                   /* tu_0029D080.c */
int func_0029D6D0(Chara *o, Atk *a);                           /* tu_0029D080.c */
void func_001B3A30(MmShot *e);                                 /* Bullet.c */
void func_001B4B40(MmShot *e);                                 /* Bullet.c */
void func_001B3410(MmShot *e, MmFxRec *r, Vec *p, Vec *d, Chara *o);  /* Bullet.c */
int func_001FAEF0(SecHit *h, int a);                           /* StgTexture.c */
void func_001B4A30(Eff *p);

/* the end of an effect object: it goes on as another record */
static inline void mm_restart(MmShot *e, Chara *o, MmFxRec *r) {
    func_001B3A30(e);
    func_001B4B40(e);
    func_001B3410(e, r, &e->f30, &e->f20, o);
}

/* the hits of the 64 effect objects (shots) on the characters near them and on the stage */
//@ func_00173380 0x173380

//@ func_00173380 0x173380
static void func_00173380(void) {
    s16 t;
    Vec pos;
    ChList l;
    f32 box[4];
    Vec d;
    MmHit h;
    int i;
    MmShot *e;

    for (i = 0, e = (MmShot *)D_004BD2F0; i < 0x40; i++, e++) {
        MmFxRec *rec;
        Chara *o;
        f32 s;
        u32 n;
        if (!e->b8C_0) {
            continue;
        }
        rec = e->f70;
        if (rec->f30 & 0x80) {
            continue;
        }
        o = e->f88;
        s = 200.0f + e->f78;
        box[0] = e->f30.x - s;
        box[1] = e->f30.x + s;
        box[2] = e->f30.z - s;
        box[3] = e->f30.z + s;
        l.n = 0;
        func_0017D2C0((T17Grid *)D_004C2120, (T17List *)&l, box);
        for (n = 0; n < l.n; n++) {
            Chara *c = l.e[n];
            Chara *p;       /* the owner, or the rider of an owner that is a horse */
            Chara *q;       /* the character hit, or its rider */
            int r;
            if (!c->b198_1) {
                continue;
            }
            if (o && o->f118 == 0x3C && !o->m.fAC) {
                continue;
            }
            if ((e->f70->f30 & 0x40000) && c->f14E < 2 && o && c->m.f30->f14 && o->f118 < 0x3C &&
                c->f154 != o->f154) {
                int k;
                /* struck back by a player's weapon */
                for (k = 0; k < 2; k++) {
                    MmShWpn *w = &MM_SHW(c)[k];
                    if (w->b0 && !w->b4 && func_001B4BD0(e, w, &d, &pos)) {
                        if (!(0.0001f <= vu0Distance2(&d, (void *)0x700000C0))) {
                            vu0ScaleVector(&e->f10, &e->f10, -1.0f);
                        } else {
                            vu0CopyVector(&e->f10, &d);
                        }
                        e->f88 = c;
                        e->f96 = c->f154;
                        func_002EB0E0(c->f14E, 0x22E);
                        *(int *)0x70000D60 = 1;
                        func_001CE7B0(7, &e->f30, &d, 0x200);
                    }
                }
            }
            if (c == o || func_0016ABA0(c, o, (int)rec, i)) {
                continue;
            }
            if (c->f118 >= 0x3C && !c->m.fAC) {
                u32 f = e->f70->f30;
                if ((f & 0x100000) || (f & 0x400000) || (f & 0x2000) || (f & 0x1000)) {
                    continue;
                }
            }
            if (c->f11C && !(rec->f28 & 0x80000000) && (e->fB0 & (1 << ((u8 *)c->f11C)[0x202]))) {
                continue;
            }
            if (!func_0016AA40(c, &e->f30, &e->f40, &pos, e->f78, e->f80)) {
                continue;
            }
            r = 0;
            if (c->f11C) {
                e->fB0 |= 1 << ((u8 *)c->f11C)[0x202];
            }
            if (o && o->f118 == 0x3C && o->m.fAC) {
                p = o->m.fAC;
            } else {
                p = o;
            }
            if (c->f118 == 0x3C) {
                q = c->m.fAC;
            } else {
                q = c;
            }
            if (!q) {
                continue;
            }
            if (e->f70->f30 & 0x100000) {
                if (q->f154 == e->f96 && (!p || e->f96 == q->f154)) {
                    func_0016A1A0(q, i);
                }
            } else if (e->f70->f30 & 0x400000) {
                if (p && q->f154 == e->f96 && e->f96 == q->f154 && q->f14E >= 2) {
                    func_0016A420(q, i);
                    func_0016A690(p);
                }
            } else if (q->f154 != e->f96 && !q->b19F_5) {
                r = func_00169C30(q, p, (int)rec, &pos, &t, i);
                if (p) {
                    func_00169A70(p, q, (int)rec, r, &pos);
                    func_002DCFC0(q, p, (Atk *)rec, e->f70->f34);
                }
            }
            q->b19F_5 = 1;
            e->fA4 = 0;
            if (r && p) {
                if (p->f14E < 2 && (e->f70->f30 & 0x2000)) {
                    func_001D7A10(q, p);
                } else if (e->f70->f30 & 0x1000) {
                    func_001D7B50(q, p);
                }
            }
            if ((e->f70->f30 & 0x40000) && func_0029D9C0(q)) {
                vu0Normalize(&e->f10, &q->f70);
                e->f88 = c;
                if (c) {
                    e->f96 = c->f154;
                } else {
                    e->f96 = 3;
                }
                continue;
            }
            if (p && func_0029D6D0(p, (Atk *)rec)) {
                continue;
            }
            if (e->f70->f30 & 0x20) {
                continue;
            }
            if (p && (e->f70->f30 & 0x40) && q->f154 == p->f154) {
                continue;
            }
            if ((e->f70->f30 & 0x10000000) && e->fA8 <= 10) {
                continue;
            }
            if (e->f70->f30 & 0x400) {
                mm_restart(e, e->f88, &MM_FXT[e->f70->f43]);
            } else {
                func_001B4A30((Eff *)e);
            }
            break;
        }
        if ((D_004E2F70[0] & 8) && e->b8C_0 && o && o->f14E < 2) {
            h.f0 = &e->f40;
            h.f4 = &e->f30;
            h.f8 = o;
            h.fC = e->f78;
            h.f10 = e->f80;
            if (func_001FAEF0((SecHit *)&h, (int)rec)) {
                if (e->f70->f30 & 0x400) {
                    mm_restart(e, e->f88, &MM_FXT[e->f70->f43]);
                } else {
                    func_001B4A30((Eff *)e);
                }
            }
        }
    }
}

/* |a| through the EE abs.s instruction (as tu_00151020.c / StgTexture.c fabsf_ee) */
inline float fabsf_ee(float a) {
    float r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}

//@ func_00173C10 0x173c10
Chara *func_00173C10(Chara *o, int side, f32 r, f32 h) {
    Vec d;
    ChList l;
    f32 box[4];
    u32 i;
    f32 rr = r * r;
    f32 e = h + o->f114->f80.z;
    box[0] = o->f40.x - e;
    box[1] = o->f40.x + e;
    box[2] = o->f40.z - e;
    box[3] = o->f40.z + e;
    l.n = 0;
    func_0017D2C0((T17Grid *)D_004C2120, (T17List *)&l, box);
    for (i = 0; i < l.n; i++) {
        Chara *c = l.e[i];
        if (c->b198_1 && c->f11C && c != o && side == c->f155 &&
            fabsf_ee(o->f40.y - c->f40.y) <= h) {
            vu0SubVector(&d, &o->f40, &c->f40);
            if (!(rr <= vu0Distance2XZ(&d, (void *)0x700000C0))) {
                return c;
            }
        }
    }
    return NULL;
}

extern u8 D_004C02F0[];

//@ func_00173DA0 0x173da0
int func_00173DA0(Vec *a, f32 r) {
    ChList l;
    f32 box[4];
    int n = 0;
    u32 i;
    box[0] = a->x - r;
    box[1] = a->x + r;
    box[2] = a->z - r;
    box[3] = a->z + r;
    l.n = 0;
    func_0017D2C0((T17Grid *)D_004C02F0, (T17List *)&l, box);
    for (i = 0; i < l.n; i++) {
        Chara *c = l.e[i];
        if (c->b198_1) {
            f32 dx = c->f40.x - a->x;
            f32 dz = c->f40.z - a->z;
            if (dx > -r && r > dx && dz > -r && r > dz) {
                n++;
            }
        }
    }
    return n;
}

//@ func_00173EB0 0x173eb0
int func_00173EB0(Vec *a, Vec *b, f32 w) {
    ChList l;
    f32 box[4];
    MmMat m;
    MmMat rot;
    Vec p;
    int n = 0;
    u32 i;
    f32 dx = 0.5f * (b->x - a->x);
    f32 dz = 0.5f * (b->z - a->z);
    f32 ang = vu0Micro30(dx, dz);
    f32 ra;
    f32 len;
    f32 cx, cz;
    ra = -1.0f * ang;
    len = vu0Sqrt(dx * dx + dz * dz);
    cx = dx + a->x;
    cz = dz + a->z;
    l.n = 0;
    box[0] = cx - len;
    box[1] = cx + len;
    box[2] = cz - len;
    box[3] = cz + len;
    func_0017D2C0((T17Grid *)D_004C02F0, (T17List *)&l, box);
    vu0Micro70(&rot, (void *)0x70000000, ra);
    vu0UnitMatrix(&m);
    m.m[3][0] = -1.0f * a->x;
    m.m[3][2] = -1.0f * a->z;
    vu0MulMatrix(&m, &rot, &m);
    for (i = 0; i < l.n; i++) {
        Chara *c = l.e[i];
        if (c->b198_1) {
            vu0ApplyMatrix(&p, &m, &c->f40);
            p.x /= p.w;
            if (p.x > -w && w > p.x && p.z >= -50.0f && 2.0f * len > p.z) {
                n++;
            }
        }
    }
    return n;
}

void func_001692B0(Chara *o, QVec *v, int k);   /* tu_00167600.c */
int func_001936F0(int mode, u8 *p);             /* Stage.c */

/* an entry of the draw lists: two 0x10-byte records per character (0x8F each) */
typedef struct {
    f32 f0;             /* 0x00 the sort key */
    int f4;             /* 0x04 character index */
    u8 pad8[8];
} Mm10;
typedef Mm10 MmDraw;
extern Mm10 D_004BCA00[];       /* .bss */
extern Mm10 D_004BC110[];       /* .bss */
extern u32 D_0039C4AC;          /* .sbss */
extern u32 D_0039C4B0;
extern u32 D_0039C4B4;
extern int D_0039C4C4;          /* .sbss (StateBattle.c) */
extern int D_0039BF84;          /* .sdata */
extern Mm10 D_004BB820[];       /* .bss: as D_004BC110, for the second player */
typedef struct {
    u8 pad000[0x1BB];
    u8 f1BB;            /* 0x1BB counts the calls beyond the far limit */
    u8 pad1BC[4];
    f32 f1C0[2];        /* 0x1C0 distance from camera 0 / 1 (types.h Chara: padding) */
} MmDist;
#define MMV_1C0(c) (((MmDist *)(c))->f1C0)
#define MMV_1BB(c) (((MmDist *)(c))->f1BB)

/* the flags of the second camera, D_004C4130[1] + 0x230 (= D_004C45A0): b0 = in use */
#define MMV_CAM1 ((Flags4C4360 *)((u8 *)&D_004C4130[1] + 0x230))

/* clip space test against w: 1 = outside the view */
static inline int mmv_out(QVec *v) {
    if (v->x < -v->w || !(v->x <= v->w)) {
        return 1;
    }
    if (v->y < -v->w || !(v->y <= v->w)) {
        return 1;
    }
    if (v->z < -v->w || !(v->z <= v->w)) {
        return 1;
    }
    return 0;
}

/* r = is v outside the view (clip), *zz = its distance (whole number) from the screen matrix (scr) */
#define MMV_PROJ(r, v, zz) do { \
    Vec t; \
    vu0ApplyMatrix(&t, &clip, v); \
    r = mmv_out(&t); \
    vu0ApplyMatrix(&t, &scr, v); \
    *(zz) = (int)(t.z / t.w); \
} while (0)

/* the "not drawn for camera k" bit */
static inline void mmv_set(Chara *c, int k, int v) {
    if (k == 0) {
        c->b198_6 = v;
    } else {
        c->b198_7 = v;
    }
}

/* the characters 2 and 3 */
static inline int mmv_second(Chara *c) {
    u32 k = c->f14E;
    return k >= 2 && k < 4;
}

/* two more points of a character of kind 0x3C, when it is active */
static inline int mmv_marks(Chara *c, Vec *a, Vec *b) {
    if (c->f11C) {
        func_001692B0(c, a, 0x11);
        func_001692B0(c, b, 0xE);
        return 1;
    }
    return 0;
}

/* lists the characters to draw for camera k */
//@ func_00174150 0x174150
static int func_00174150(int k, MmDraw *out) {
    int n = 0;
    int i;
    int r;
    Chara *c;
    Vec v;
    Vec a;
    Vec b;
    MmMat scr;
    MmMat clip;
    Vec p;
    Rec240 *cam = &D_004C4130[k];
    f32 near = (D_004E2F70[0] & 2) ? 64.0f : 32.0f;
    f32 far = (D_004E2F70[0] & 2) ? 4500.0f : 10000.0f;
    vu0CopyMatrix(&scr, cam);
    vu0CopyMatrix(&clip, (u8 *)cam + 0x140);
    for (c = &D_00484350[142], i = 142; i >= 0; i--, c--) {
        Chara *o;
        if (!c->b198_1) {
            continue;
        }
        o = c->m.fAC;
        if (c->f14E < 2 || mmv_second(c) || (o && o->f14E < 2)
            || !((u32)(c->f118 + -0x3Du) > 2) || (c->b19C_7 && !c->f15A)) {
            int r;
            f32 z;
            MMV_1C0(c)[k] = 0.0f;
            vu0CopyVector(&v, &c->f90);
            if (c->m.f30->f18 & 0x20) {
                v.y = c->f40.y;
            } else {
                v.y = c->f40.y - c->f114->f80.x;
            }
            MMV_PROJ(r, &v, &z);
            mmv_set(c, k, r);
            if (k == i) {
                mmv_set(c, k, 0);
                goto add;
            }
            if (!(far < z)) {
                goto add;
            }
            if ((u32)(c->f118 + -0x3Du) < 3 && (D_004E2F70[0] & 0x400000)) {
                mmv_set(c, k, 0);
                goto add;
            }
            if (c->f11C) {
                c->b199_0 = 1;
            }
            MMV_1BB(c) = 0;
            continue;
        } else {
            Chara *q = c->m.fA8;
            f32 z;
            u32 f;
            if (c->f118 < 0x3C && q) {
                MMV_1BB(c) = MMV_1BB(q);
                if (q->f11C) {
                    int h;
                    MMV_1C0(c)[k] = 10.0f + near;
                    if (k == 0) {
                        mmv_set(c, k, q->b198_6);
                        h = q->b198_6;
                    } else {
                        mmv_set(c, k, q->b198_7);
                        h = q->b198_7;
                    }
                    if (h) {
                        continue;
                    }
                    goto add;
                }
                if (c->f11C) {
                    c->b199_0 = 1;
                }
                if (k == 0) {
                    mmv_set(c, k, q->b198_6);
                } else {
                    mmv_set(c, k, q->b198_7);
                }
                continue;
            }
            vu0CopyVector(&p, &c->f90);
            f = c->m.f30->f18;
            if (!(f & 0x40000)) {
                if (f & 0x20) {
                    p.y = c->f40.y;
                } else {
                    p.y = c->f40.y - c->f114->f80.x;
                }
            }
            MMV_PROJ(r, &p, &z);
            MMV_1C0(c)[k] = z;
            if (c->f118 == 0x3C) {
                if (mmv_marks(c, &a, &b)) {
                    int s;
                    f32 z2;
                    MMV_PROJ(s, &a, &z2);
                    if (r) {
                        r = s;
                    }
                    if (c->f118 == 0x3C && c->f11C) {
                        MMV_PROJ(s, &b, &z2);
                        if (r) {
                            r = s;
                        }
                    }
                }
            }
            if (!(MMV_1C0(c)[k] <= far) || MMV_1C0(c)[k] < near) {
                if (c->f11C) {
                    c->b199_0 = 1;
                }
                mmv_set(c, k, 1);
                if (!(MMV_1C0(c)[k] <= far)) {
                    MMV_1BB(c)++;
                } else {
                    MMV_1BB(c) = 0;
                }
                continue;
            }
            mmv_set(c, k, r);
            if (r) {
                MMV_1BB(c) = 0;
            }
            if (c->b19F_0 || c->m.fA4) {
                goto add;
            }
            if (MMV_CAM1->b0) {
                if (!r) {
                    if (func_001936F0(2, c->pad0D0)) {
                        goto add;
                    }
                    if (func_001936F0(3, c->pad0D0)) {
                        goto add;
                    }
                }
                if (c->f11C && !c->b19F_0) {
                    c->b199_0 = 1;
                }
                mmv_set(c, k, 1);
                continue;
            }
            if (!r) {
                if (func_001936F0(0, c->pad0D0)) {
                    goto add;
                }
            }
            if (c->f11C && !c->b19F_0) {
                c->b199_0 = 1;
            }
            mmv_set(c, k, 1);
            continue;
        }
    add:
        if (c->b199_0) {
            c->b199_0 = 0;
        }
        out->f4 = c->f14E;
        n++;
        out++;
    }
    return n;
}

/* members of Chara that are padding in types.h */
typedef struct {
    u8 pad000[0x118];
    int f118;           /* 0x118 */
    u8 pad11C[0x1BD - 0x11C];
    u8 f1BD;            /* 0x1BD place in the draw list D_004BCA00 */
    u8 f1BE;            /* 0x1BE place in the list by importance */
    u8 pad1BF[0x1C8 - 0x1BF];
    f32 f1C8;           /* 0x1C8 the sort key of the draw lists */
} MmOrd;
#define MMO(c) ((MmOrd *)(c))
#define MMO_F118(c) (((MmOrd *)(c))->f118)      /* Chara.f118 read again (with c->f118 it is not) */
#define MMO_F150(c) (*(f32 *)(c)->pad150)       /* Chara 0x150: the nearer player's distance, squared */
/* the model instance Chara.f11C */
typedef struct {
    u8 pad000[0x20C];
    s8 b20C_0 : 1;
    s8 b20C_1 : 1;      /* 0x20C the simple model */
} MmInst;
/* the model resources (ModelManager.c, 0x150 each) */
typedef struct {
    u8 pad000[0xE8];
    int fE8;            /* 0x0E8 */
    u8 pad0EC[0x150 - 0xEC];
} MmRes;
extern MmRes D_0051F8A0[];      /* .bss */
extern int D_0039C4A0;          /* .sbss */
void func_00118740(int n, Mm10 *a);     /* tu_00118670: sorts by the key */
void func_001652F0(Chara *c);
void func_001D8280(Chara *c);
int func_00164F30(Chara *c, int k);     /* tu_00164810 (its T165Ch view) */

/* the key of a character with a 0x3C character: before those further away */
#define MMO_RIDE(c, o, d, far) do { \
    if (o) { \
        int k = (o)->f1BA; \
        if (k < 5) { \
            f32 r; \
            kind = (o)->f118; \
            r = (d) + (far) * (o)->f1BA; \
            return r + kind; \
        } \
        kind = (o)->f118; \
        return kind + k * ((far) + (d)); \
    } \
    return 4.0f * (far) + (d); \
} while (0)

/* the sort key of a character: d = its distance, side = the player's side */
static inline f32 mmo_key(Chara *c, int side, f32 d, f32 far) {
    Chara *o = c->m.fAC;
    int kind;
    int lv;
    if (D_004DEAB0.f44C0 & 2) {
        if ((c->f14E < 2 && side == c->f154) || (o && o->f14E < 2) || (u32)(c->f118 + -0x3Du) < 3) {
            return 0.0f;
        }
        lv = c->f1BA;
        if (c->f118 == 0x3C) {
            MMO_RIDE(c, o, d, far);
        }
        if (lv < 4) {
            if (side == c->f154) {
                return c->f118 + 2.0f * (far + d);
            }
            {
                f32 r = far + d;
                r += c->f118;
                return r;
            }
        }
        if (side == c->f154) {
            return c->f118 + 2.0f * (10.0f * (far + d));
        }
        return c->f118 + 10.0f * (far + d);
    }
    if (c->f14E < 2 || mmv_second(c) || (o && o->f14E < 2) || !((u32)(c->f118 + -0x3Du) > 2)
        || (c->b19C_7 && !c->f15A)) {
        return 0.0f;
    }
    lv = c->f1BA;
    if (c->f118 == 0x3C) {
        MMO_RIDE(c, o, d, far);
    }
    return MMO_F118(c) + lv * (far + d);
}

/* EE min.s / max.s, as fx_min / fx_max in effect.c */
static inline f32 mmo_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 mmo_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
#define MMO_NEAR(p, v) do { (p)->f0 = (v); (p)->f0 = mmo_max(near, (p)->f0); } while (0)

/* puts the characters to draw in order (one list, or one for each player) and decides which of
   them get a model, a simple model or none */
//@ func_00174ED0 0x174ed0
static void func_00174ED0(int n) {
    Mm10 list[143];
    f32 near;
    f32 far;
    Chara *p0;
    Chara *p1;
    Chara *c;
    Mm10 *p;
    Mm10 *q;
    int i;
    int cut;
    u32 lim;
    u32 made;
    int cnt;
    int two = (D_004E2F70[0] & 2) != 0;
    near = two ? 64.0f : 32.0f;
    far = two ? 4500.0f : 10000.0f;
    if (D_004E2F70[0] & 0x20000000) {
        near = 300.0f;
    }
    p0 = &D_00484350[0];
    if (!p0->b198_1) {
        p0 = NULL;
    }
    p1 = &D_00484350[1];
    if (!p1->b198_1) {
        p1 = NULL;
    }
    for (c = D_00484350, i = 0; i < 143; i++, c++) {
        if (c->b198_1) {
            c->b19C_4 = 0;
            MMV_1C0(c)[0] = far;
            MMV_1C0(c)[1] = far;
            c->b198_6 = 1;
            c->b198_7 = 1;
            c->b199_1 = 0;
            c->b199_0 = 0;
        }
    }
    if (two) {
        D_0039C4B0 = func_00174150(0, D_004BC110);
        for (p = D_004BC110, i = 0; i < D_0039C4B0; i++, p++) {
            c = &D_00484350[p->f4];
            p->f0 = mmo_key(c, p0 ? p0->f154 : 3, MMV_1C0(c)[0], far);
            c->b198_6 = 0;
        }
        func_00118740(D_0039C4B0, D_004BC110);
        cut = 0;
        {
        u32 k;
        k = 0;
        for (p = D_004BC110, i = 0; i < D_0039C4B0; i++, p++) {
            c = &D_00484350[p->f4];
            p->f0 = i;
            if (!D_0051F8A0[c->f118].fE8) {
                if (k > 5) {
                    p->f0 += 100.0f;
                    if (c->f11C) {
                        c->b199_0 = 1;
                    }
                    cut++;
                }
                k++;
            }
        }
        }
        func_00118740(D_0039C4B0, D_004BC110);
        D_0039C4B0 -= cut;
        D_0039C4B4 = func_00174150(1, D_004BB820);
        for (p = D_004BB820, i = 0; i < D_0039C4B4; i++, p++) {
            c = &D_00484350[p->f4];
            p->f0 = mmo_key(c, p1 ? p1->f154 : 3, MMV_1C0(c)[1], far);
            c->b198_7 = 0;
        }
        func_00118740(D_0039C4B4, D_004BB820);
        cut = 0;
        {
        u32 k;
        k = 0;
        for (p = D_004BB820, i = 0; i < D_0039C4B4; i++, p++) {
            c = &D_00484350[p->f4];
            p->f0 = i;
            if (!D_0051F8A0[c->f118].fE8) {
                if (k > 5) {
                    p->f0 += 100.0f;
                    if (c->f11C) {
                        c->b199_0 = 1;
                    }
                    cut++;
                }
                k++;
            }
        }
        }
        func_00118740(D_0039C4B4, D_004BB820);
        D_0039C4B4 -= cut;
        D_0039C4AC = 0;
        q = list;
        for (p = D_004BC110, i = 0; i < D_0039C4B0; i++, p++) {
            c = &D_00484350[p->f4];
            if (c->b198_1) {
                if (i < 15) {
                    q->f4 = c->f14E;
                    q++;
                    D_0039C4AC++;
                    c->b199_0 = 0;
                } else if (c->f11C && !c->b19F_0) {
                    c->b199_0 = 1;
                }
            }
        }
        for (p = D_004BB820, i = 0; i < D_0039C4B4; i++, p++) {
            c = &D_00484350[p->f4];
            if (c->b198_1) {
                if (i < 15) {
                    int j; int dup = 0;
                    for (j = 0; j < D_0039C4AC; j++) {
                        if (c->f14E == list[j].f4) {
                            dup = 1;
                        }
                    }
                    if (!dup) {
                        q->f4 = c->f14E;
                        q++;
                        D_0039C4AC++;
                    }
                    c->b199_0 = 0;
                } else if (c->f11C && !c->b19F_0) {
                    c->b199_0 = 1;
                }
            }
        }
        for (q = list, i = 0; i < D_0039C4AC; i++, q++) {
            c = &D_00484350[q->f4];
            c->b199_0 = 0;
            if (c->f14E < 2) {
                q->f0 = 0.0f;
            } else if (c->b198_6) {
                MMO_NEAR(q, MMV_1C0(c)[1]);
            } else if (c->b198_7) {
                MMO_NEAR(q, MMV_1C0(c)[0]);
            } else {
                MMO_NEAR(q, mmo_min(MMV_1C0(c)[0], MMV_1C0(c)[1]));
            }
        }
        func_00118740(D_0039C4AC, list);
    } else {
        D_0039C4AC = func_00174150(0, list);
        for (p = list, i = 0; i < D_0039C4AC; i++, p++) {
            c = &D_00484350[p->f4];
            p->f0 = mmo_key(c, 3, MMV_1C0(c)[0], far);
        }
        func_00118740(D_0039C4AC, list);
    }
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        if (c->b198_1 && c->b199_0 && c->f11C) {
            func_001652F0(c);
            func_001D8280(c);
        }
    }
    {
        int a = 0;
        int b = 0;
        int h = 0;
        int y; int x; int z;
        u32 sum;
        if (SPR(u32, 0x168) < D_0039C4C4) {
            SPR(u32, 0x168)++;
        } else {
            SPR(u32, 0x168) = D_0039C4C4;
        }
        for (i = D_0039C4AC - 1, p = &list[i]; i >= 0; i--, p--) {
            c = &D_00484350[p->f4];
            if (!((u32)i > SPR(u32, 0x168))) {
                if (!D_0051F8A0[c->f118].fE8) {
                    if (c->f118 < 0x1C) {
                        a++;
                    } else {
                        b++;
                    }
                }
                if (MMO_F118(c) == 0x3C) {
                    h++;
                }
            }
            MMO(c)->f1BE = i;
        }
        if (two) {
            x = a * 2 - a;
            y = 0;
            z = 0;
        } else {
            x = a * 2;
            y = b * 2 - b;
            z = h * 2 - h;
        }
        sum = x + y + z;
        if (sum < SPR(u32, 0x168)) {
            lim = SPR(u32, 0x168) - sum;
            lim = lim > 2 ? lim : 2;
        } else {
            lim = 2;
        }
    }
    i = D_0039C4AC - 1;
    D_0039C4AC = 0;
    for (p = &list[i]; i >= 0; i--, p--) {
        c = &D_00484350[p->f4];
        if (lim < i) {
            if (c->f11C && !c->b19F_0 && !c->m.fA4) {
                func_001652F0(c);
                func_001D8280(c);
            }
            MMV_1BB(c)++;
        } else {
            if (i < 5 || c->f14E < 2 || mmv_second(c)) {
                c->f181 = 0;
            } else if (i < 15) {
                c->f181 = 1;
            } else {
                c->f181 = 2;
            }
            MMV_1BB(c) = 0;
            D_0039C4AC++;
        }
    }
    made = 0;
    cnt = 0;
    if (SPR(int, 0x174) && !D_0039BF80) {
        n = 1;
    }
    if (D_0039C4A0) {
        cnt = 7;
    }
    for (i = 0, p = list; i < (int)D_0039C4AC; i++, p++) {
        c = &D_00484350[p->f4];
        if (!c->f11C) {
            if (c->f118 >= 0x3C) {
                func_00164F30(c, D_0039BF80 != 0);
            } else if (c->m.fAC) {
                if (c->m.fAC->f11C) {
                    func_00164F30(c, D_0039BF80 != 0);
                }
            } else if (c->f1BA == 3) {
                func_00164F30(c, D_0039BF80 != 0);
            } else if (made < n) {
                func_00164F30(c, D_0039BF80 != 0);
                made++;
            }
        }
        if (c->f11C) {
            if (!D_0051F8A0[c->f118].fE8) {
                ((MmInst *)c->f11C)->b20C_1 = 0;
                c->b19C_4 = 0;
                cnt += 2;
            } else if (!two && cnt < (u32)D_0039BF84) {
                ((MmInst *)c->f11C)->b20C_1 = 0;
                cnt++;
            } else {
                ((MmInst *)c->f11C)->b20C_1 = 1;
            }
            if (p0) {
                MMO_F150(c) = vu0Distance2XZ(&p0->f40, &c->f40);
                if (p1) {
                    f32 d = vu0Distance2XZ(&p1->f40, &c->f40);
                    MMO_F150(c) = d > MMO_F150(c) ? MMO_F150(c) : d;
                }
            } else if (p1) {
                MMO_F150(c) = vu0Distance2XZ(&p1->f40, &c->f40);
            } else {
                MMO_F150(c) = 0.0f;
            }
            if (!two && c->b19C_7) {
                p->f0 = (c->f118 + 1) * (100.0f * far);
            } else if (c->f14E < 2) {
                p->f0 = 0.0f;
            } else if (c->f118 == 0x3C) {
                p->f0 = (c->f118 + 1) * far;
            } else if ((u32)c->f1BA < 5) {
                p->f0 = (c->f118 + 1) * (10.0f * far);
            } else {
                p->f0 = (0x80 - c->f118) * (10.0f * far);
            }
            MMO(c)->f1C8 = p->f0;
        }
    }
    {
        Mm10 *p; Mm10 *q;
        u32 m;
        m = D_0039C4AC;
        for (p = list, q = D_004BCA00, D_0039C4AC = 0, i = 0; i < m; i++, p++) {
            if (D_00484350[p->f4].f11C) {
                *q = *p;
                q++;
                D_0039C4AC++;
            }
        }
    }
    func_00118740(D_0039C4AC, D_004BCA00);
    if (two) {
        for (p = D_004BC110, i = 0; i < D_0039C4B0; i++, p++) {
            c = &D_00484350[p->f4];
            if (!c->b198_1 || !c->f11C) {
                p->f0 = 1000000.0f;
            } else {
                p->f0 = MMO(c)->f1C8;
            }
        }
        func_00118740(D_0039C4B0, D_004BC110);
        for (p = D_004BB820, i = 0; i < D_0039C4B4; i++, p++) {
            c = &D_00484350[p->f4];
            if (!c->b198_1 || !c->f11C) {
                p->f0 = 1000000.0f;
            } else {
                p->f0 = MMO(c)->f1C8;
            }
        }
        func_00118740(D_0039C4B4, D_004BB820);
    }
    for (i = 0, p = D_004BCA00; i < (int)D_0039C4AC; i++, p++) {
        MMO(&D_00484350[p->f4])->f1BD = i;
    }
}

struct MmCam {   /* typedef in MotionManager.h (batch 67) */
    MmMat m00;          /* 0x000 view */
    MmMat m40;          /* 0x040 */
    MmMat m80;          /* 0x080 */
    MmMat mC0;          /* 0x0C0 = m40 * m00 */
    MmMat m100;         /* 0x100 = m80 * mC0 */
    MmMat m140;         /* 0x140 */
    MmMat m180;         /* 0x180 */
    Vec eye;            /* 0x1C0 */
    Vec at;             /* 0x1D0 */
    Vec dir;            /* 0x1E0 */
    f32 f1F0;           /* 0x1F0 */
    f32 f1F4;
    f32 f1F8;
    f32 f1FC;
    f32 f200;           /* 0x200 */
    f32 f204;
    f32 f208;
    f32 f20C;
    f32 f210;
    f32 f214;
    f32 f218;
    f32 f21C;
    f32 f220;           /* 0x220 roll angle */
    f32 f224;           /* 0x224 field of view */
    f32 f228;           /* 0x228 */
    f32 f22C;           /* 0x22C */
    s8 b230_0 : 1;      /* 0x230 */
    s8 b230_1 : 1;
    s8 b230_2 : 1;      /* far clip: 4500 / 10000 */
    u8 pad231[7];
    f32 f238;           /* 0x238 */
    f32 f23C;           /* 0x23C */
};

/* the pads, read through a pointer: each test loads the address again */
#define MMP_PAD ((Pad68 *)(u8 *)D_0043FA00)
typedef struct { u8 b[0x68]; } MmpRd;           /* a pad record seen from its rd (+4) */
typedef struct { u8 pad0[0x2E1C]; u8 it[2][18]; } MmpGs; /* the action of each button, per player */
#define MM_CAM ((MmCam *)D_0039C4C0)            /* the current camera */
static inline int mmp_on(int n) { if (!(MMP_PAD[n].f64 & 1)) { return 0; } return 1; }
static inline int mmp_ok(int n) {
    if (!mmp_on(n)) {
        return 0;
    }
    if ((MMP_PAD[n].f65 & 1) == 1) {
        return 1;
    }
    return 0;
}
static inline u16 mmp_trig(int n) {
    if (!mmp_ok(n)) {
        return 0;
    }
    return D_0043FA00[n].trig;
}
static inline u16 mmp_btn(int n) {
    if (!mmp_ok(n)) {
        return 0;
    }
    return D_0043FA00[n].btn;
}
/* the left stick (rd[6] / rd[7]); 0x80 = centre, also when the pad is not read */
static inline u8 mmp_lx(int n) {
    if (!mmp_ok(n)) {
        return 0x80;
    }
    return ((MmpRd *)D_0043FA00[0].rd)[n].b[6];
}
static inline u8 mmp_ly(int n) {
    if (!mmp_ok(n)) {
        return 0x80;
    }
    return ((MmpRd *)D_0043FA00[0].rd)[n].b[7];
}

/* turns the pad input of player k into the movement of his character */
//@ func_001769A0 0x1769a0
void func_001769A0(int k) {
    QVec pos;
    QVec d;
    QVec mat[4];
    int n;
    u32 mask = 0;
    Chara *ch;
    Chara *c;
    u32 trig;
    u32 btn;
    int i;
    int j;          /* its own counter: with i the pointer / constant registers swap */
    int v;
    int w;
    f32 ang;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    pos.w = 0.0f;
    n = ((GameState *)&D_004DEAB0)->pl[k].f42;
    v = mmp_lx(n);
    if (v != 0x80) {
        pos.x = 128.0f - v;
    } else if (mmp_btn(n) & 0x8000) {
        pos.x = 127.0f;
    } else if (mmp_btn(n) & 0x2000) {
        pos.x = -128.0f;
    } else {
        pos.x = 0.0f;
    }
    w = mmp_ly(n);
    if (w != 0x80) {
        pos.z = 128.0f - w;
    } else if (mmp_btn(n) & 0x1000) {
        pos.z = 127.0f;
    } else if (mmp_btn(n) & 0x4000) {
        pos.z = -128.0f;
    } else {
        pos.z = 0.0f;
    }
    pos.z *= -1.0f;
    vu0SubVector(&d, &MM_CAM->at, &MM_CAM->eye);
    vu0ScaleVector(&d, &d, -1.0f);
    vu0UnitMatrix(mat);
    ang = vu0Micro30(d.x, d.z);
    vu0Micro70(mat, mat, ang);
    vu0ApplyMatrix(&pos, mat, &pos);
    trig = mmp_trig(n);
    btn = mmp_btn(n);
    for (j = 0; j < 16; j++) {
        u8 *it = ((MmpGs *)&D_004DEAB0)->it[k];
        int b = it[j];
        if (b < 10) {
            if (trig & (1 << j)) {
                mask |= 1 << b;
            }
            if (btn & (1 << j)) {
                mask |= 1 << (b + 15);
            }
        }
    }
    ch = &D_00484350[k];
    func_00150660(ch, &pos, mask);
    if (mmp_trig(n) & 0x1000) {
        ch->f13C |= 0x800;
    }
    if (mmp_trig(n) & 0x4000) {
        ch->f13C |= 0x1000;
    }
    if (mmp_trig(n) & 0x2000) {
        ch->f13C |= 0x2000;
    }
    if (mmp_trig(n) & 0x8000) {
        ch->f13C |= 0x4000;
    }
    for (i = 0; i < 3; i++) {
        c = &D_00484350[k * 3 + 0x89 + i];
        if (c->b198_1) {
            if (c->f15A == 1) {
                vu0CopyVector(&c->f1D0, &ch->f1D0);
                c->f13C = ch->f13C;
            } else {
                c->f13C = 0;
                vu0CopyVector(&c->f1D0, (void *)0x700000C0);
            }
        }
    }
}

/* effect object Eff + pool D_004BD2F0: include/MotionManager.h */
extern u32 D_0039C4BC;      /* .sbss: next pool slot (0..0x3F) */
void func_001B4A30(Eff *p);

//@ func_001776A0 0x1776a0
Eff *func_001776A0(void) {
    Eff *p;
    for (;;) {
        p = &D_004BD2F0[D_0039C4BC];
        if (!p->b8C_2) {
            if (p->b8C_0) {
                func_001B4A30(p);
            }
            if (++D_0039C4BC >= 0x40) {
                D_0039C4BC = 0;
            }
            return p;
        }
        if (++D_0039C4BC >= 0x40) {
            D_0039C4BC = 0;
        }
    }
}

/* batch 221: the start-up reset (func_00177A20 is the per-battle one; struct MmCam stands
   above func_001769A0). Matched with the declarations h, c, e, i, a, b, the camera loop's
   pointer initialised before the counter and the character loop walking D_004BCA00 /
   D_004BC110 with pointers (init h, a, i, b; steps i, h, b, a) */
void func_00254C10(void);       /* ItemModel.c */
void func_001C4330(void);       /* ModelManager.c */
static void func_0017ABC0(void);
void func_0016BDA0(void);       /* Weapon.c */
void func_002EBD50(void);       /* FlagModel.c */
void func_001B4E90(void);       /* Bullet.c */
void func_00164810(Chara *c);   /* tu_00164810 */
void func_00164850(Chara *c, u8 i);
extern int D_0039C4A4;          /* .sbss */
extern Chara *D_00484310[];     /* .bss: 16 pointers right before D_00484350 */
extern u32 D_0039C4B8;          /* .sbss: count of D_00484310 */

//@ func_00177750 0x177750
void func_00177750(void) {
    Chara *h;
    MmCam *c;
    Eff *e;
    int i;
    Mm10 *a;
    Mm10 *b;
    func_00254C10();
    func_001C4330();
    func_0017ABC0();
    func_0016BDA0();
    func_002EBD50();
    func_001B4E90();
    for (i = 0, e = D_004BD2F0; i < 0x40; i++, e++) {
        e->f70 = 0;
        e->f88 = 0;
        e->b8C_0 = 0;
        e->b8C_1 = 0;
        e->b8C_2 = 0;
        e->b8C_3 = 0;
        e->f90 = 0;
        e->fA4 = 0;
        e->f96 = 3;
        e->fB0 = 0;
        e->fAC = 0;
        e->fA0 = 0;
        e->f98 = 0;
        e->f9C = 0;
        e->fB8 = 0;
        e->f94 = i;
    }
    D_0039C4BC = 0;
    for (c = (MmCam *)D_004C4130, i = 0; i < 2; i++, c++) {
        func_00179EC0(c);
        c->b230_0 = 0;
    }
    for (h = D_00484350, a = D_004BCA00, i = 0, b = D_004BC110; i < 143; i++, h++, b++, a++) {
        func_00164810(h);
        a->f0 = 0;
        a->f4 = 0;
        func_00164850(h, i);
        b->f0 = 0;
        b->f4 = 0;
    }
    D_0039C4AC = 0;
    D_0039C4B0 = 0;
    D_0039C4B4 = 0;
    func_0017CEA0((T17Grid *)D_004C2120);
    func_0017CEA0((T17Grid *)D_004C02F0);
    D_0039BF7C = 1.0f;
    D_0039C4A4 = 0;
    D_0039C4C8 = 0;
    D_0039C4C4 = 0x33;
    SPR(int, 0x168) = 0x33;
    D_0039BF84 = 15;
    D_0039C4A8 = 0;
    D_0039C4B8 = 0;
    for (i = 0; i < 15; i++) {
        D_00484310[i] = 0;
    }
}

/* flags D_004C4360 / D_004C45A0 (Flags4C4360): include/MotionManager.h */
/* func_00177C30: MotionManager.h (batch 60) */
static void func_0017ACE0(void);
void func_001C48D0(void);
void func_001B4ED0(void);
void func_002EBDE0(void);
void func_00254DF0(void);

//@ func_00177990 0x177990
void func_00177990(void) {
    func_00177C30();
    func_001C48D0();
    func_0017ACE0();
    func_001B4ED0();
    func_002EBDE0();
    func_0016BEF0();
    func_00254DF0();
    D_0039C4C0 = 0;
    D_004C4360.b0 = 0;
    D_004C45A0.b0 = 0;
}

/* the 0xF0 records, one per player (Rec0F0 D_004C3F50[]): types.h (batch 60) */
extern int D_0039BF84;          /* .sdata */
extern int D_0039C4A4;          /* .sbss */
extern Chara *D_00484310[];     /* .bss: 16 pointers right before D_00484350 */
extern u32 D_0039C4B8;          /* .sbss: count of D_00484310 */
void func_00164B20(Chara *c);
void func_00164850(Chara *c, u8 i);

//@ func_00177A20 0x177a20
void func_00177A20(void) {
    Chara *c;
    int i;
    Eff *e;
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        if (c->b198_0) {
            func_00164B20(c);
        }
        func_00164850(c, i);
    }
    for (i = 0, e = D_004BD2F0; i < 0x40; i++, e++) {
        e->f70 = 0;
        e->f88 = 0;
        e->b8C_0 = 0;
        e->b8C_1 = 0;
        e->b8C_2 = 0;
        e->b8C_3 = 0;
        e->f90 = 0;
        e->fA4 = 0;
        e->f96 = 3;
        e->fB0 = 0;
        e->fAC = 0;
        e->fA0 = 0;
        e->f98 = 0;
        e->f9C = 0;
        e->fB8 = 0;
        e->f94 = i;
    }
    D_0039C4BC = 0;
    func_0017CEA0((T17Grid *)D_004C2120);
    func_0017CEA0((T17Grid *)D_004C02F0);
    D_0039BF7C = 1.0f;
    D_0039BF84 = 15;
    D_0039C4A4 = 0;
    D_0039C4C8 = 0;
    D_0039C4A8 = 0;
    func_00118BC0(D_004C2120, 0x1E30);
    func_00118BC0(D_004C02F0, 0x1E30);
    D_0039C4C0 = 0;
    D_0039C4B8 = 0;
    D_004C4360.b0 = 0;
    D_004C3F50[0].f0 = 0;
    D_004C3F50[0].f4 = 0;
    D_004C45A0.b0 = 0;
    D_004C3F50[1].f0 = 0;
    D_004C3F50[1].f4 = 0;
    for (i = 0; i < 15; i++) {
        D_00484310[i] = 0;
    }
}

/* func_00177A20: MotionManager.h (batch 60) */
void func_002EC120(void);
/* func_0017AD60: MotionManager.h (batch 46) */
void func_00254EC0(void);

//@ func_00177C30 0x177c30
void func_00177C30(void) {
    func_00177A20();
    func_002EC120();
    func_001C4970();
    func_0017AD60();
    func_00254EC0();
    func_0016BF20();
    D_0039C4C0 = 0;
    D_004C4360.b0 = 0;
    D_004C45A0.b0 = 0;
}

void func_0025CD50(void);
void func_0015EE50(Chara *c, f32 dt, f32 s);
void func_00165DC0(Chara *c, f32 dt);
void func_001B3A90(Eff *e, f32 dt);
void func_002550A0(f32 dt);
void func_002AF860(void);
/* a character's kind: byte 0x1C of its f110, 0x3E without one */
#define MM_KIND(c) ((c)->f110 ? ((u8 *)(c)->f110)[0x1C] : 0x3E)
static inline int mm_kind_a(Chara *c) {
    int k = (u8)MM_KIND(c);
    int r = k == 0x2C;
    return r || k == 0x1F;
}
static inline int mm_kind_b(Chara *c) {
    int k = (u8)MM_KIND(c);
    int r = k == 0x2D;
    return r || k == 0x1E;
}
static inline int mm_act(Act *a) { return a->f00 == 0x4E || a->f00 == 0x4F; }
/* every sixth frame, by the character's index (never while D_0039C4A0 counts) */
static inline int mm_turn(int i) {
    if (D_0039C4A0) {
        return 0;
    }
    return (u32)D_0039C4C8 % 6 == (u32)i % 6;
}
#define MM_UPDATE(c, dt, s) \
    func_0015EE50(c, dt, s); \
    func_00165DC0(c, (s) * dt); \
    c->b198_4 = 1

/* One battle frame: refills the two search grids, runs the effects and every character (dt = the
   frame step) */
//@ func_00177CB0 0x177cb0
void func_00177CB0(f32 dt) {
    Chara *c;
    int i;
    Eff *e;
    Chara *l;

    *(volatile int *)0x10000000;
    if (D_004E2F70[0] & 0x100000) {
        return;
    }
    if (D_0039C4A0) {
        D_0039C4A0--;
    }
    if (SPR(int, 0x174)) {
        D_0039C4A0 = 0x14;
    }
    if (D_0039C4A8) {
        dt *= 0.25f;
        if (--D_0039C4A8 == 0) {
            func_0025CD50();
        }
    }
    D_0039C4A4 = 0;
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        if (c->b198_1 && c->b19C_1) {
            D_0039C4A4 = 1;
        }
    }
    if (!D_0039C4A4) {
        D_0039BF7C = 1.0f;
    }
    func_00118BC0(D_004C2120, 0x1E30);
    if (D_0039C4A0 == 0) {
        func_00118BC0(D_004C02F0, 0x1E30);
    }
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        if (!c->b198_1) {
            continue;
        }
        if (c->b19C_7) {
            continue;
        }
        if (D_0039C4A0 == 0) {
            func_0017CFA0((T17Grid *)D_004C02F0, &c->f40, c, c->f114->f80.z, 0);
        }
        if (c->f11C) {
            func_0017CFA0((T17Grid *)D_004C2120, &c->f40, c, c->f114->f80.z, (u32)(c->f118 - 0x3D) < 3);
        }
    }
    if (!(D_004E2F70[0] & 0x280000)) {
        func_00172DD0();
        func_00173380();
    }
    for (i = 0, e = D_004BD2F0; i < 0x40; i++, e++) {
        if (e->b8C_0) {
            func_001B3A90(e, dt);
        }
    }
    func_002550A0(dt);
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        if (!c->b198_1) {
            continue;
        }
        c->b198_4 = 0;
        if (c->f11C) {
            MM_UPDATE(c, dt, 1.0f);
        } else if (c->m.f30->f18 & 0x40020) {
            MM_UPDATE(c, dt, 1.0f);
        } else if ((mm_kind_a(c) || mm_kind_b(c)) && ((c->f13C & 0x783F) || mm_act(c->m.f30))) {
            MM_UPDATE(c, dt, 1.0f);
        } else if (mm_turn(i)) {
            MM_UPDATE(c, dt, 6.0f);
        } else {
            c->b198_4 = 0;
        }
        l = c->m.fA8;
        if (l && (c->m.f30->f18 & 0x8000000)) {
            l->f13C = c->f13C;
            vu0CopyVector(&l->f1D0, &c->f1D0);
        }
        if (c->b198_4) {
            c->f13C &= 0x3FFF8000;
        }
        c->b199_3 = 0;
    }
    func_002AF860();
    D_0039C4C8++;
}

/* Chara + 0xD0 (types.h pad0D0): ground block (as tu_00151020.c Gnd, plus f00); GND / MV98 /
 * func_001FA780 are for func_00178240 (MATCH since batch 85, batch 84's colour rule) */
typedef struct {
    void *f00;          /* 0xD0 position vector for func_001FA780 */
    u8 pad04[0xC];
    f32 f10;            /* 0xE0 ground height */
    u8 pad14[0x1C];
    QVec f30;           /* 0x100 ground normal */
} MmGnd;
typedef struct {
    u8 pad000[0xD0];
    MmGnd g;            /* 0xD0 */
} MmCharaD0;
#define GND(o) (&((MmCharaD0 *)(o))->g)  /* a member path: folded into the loads */
/* u16 at Mov + 0x98 (types.h: pad97) */
#define MV98(mv) (*(u16 *)((u8 *)(mv) + 0x98))
void func_001FA780(void *p);

static inline int mm_land(Chara *o, Act *a, Mov *mv) {
    u32 f = a->f18;
    if (f & 0x40000020) {
        return 0;
    }
    if (o->m.fA8) {
        return 1;
    }
    if (((MmGnd *)o->pad0D0)->f10 - o->f40.y < 50.0f) {
        return 0;
    }
    if (f & 0x440) {
        if (f & 0x1000000) {
            MV98(mv) = 0x33;
        } else {
            MV98(mv) = 0x32;
        }
        return 1;
    }
    if (o->f11C && *(u32 *)(o->f11C + 0x204) < 2) {
        return 0;
    }
    if (o->f118 == 0x3C) {
        MV98(mv) = 0x11;
    } else {
        MV98(mv) = 0xD;
    }
    return 1;
}

//@ func_00178240 0x178240
void func_00178240(Chara *o) {
    Vec v;
    f32 y0 = GND(o)->f10;
    f32 y;
    vu0CopyVector(&v, &o->f90);
    v.y = o->f40.y - o->f114->f80.x;
    GND(o)->f00 = &v;
    func_001FA780(GND(o));
    y = GND(o)->f10;
    if (o->f14E < 2 && 400.0f < y - y0) {
        D_004C3F50[o->f14E].b3C_1 = 1;
    }
    if (!o->b19E_6) {
        if (o->m.b9C_1) {
            if (y < o->f40.y) {
                o->f40.y = y;
            }
        } else {
            Mov *mv = &o->m;
            Act *a = o->m.f30;
            MV98(&o->m) = 0xFFFF;
            if (!mm_land(o, a, mv)) {
                o->f40.y = y;
            }
        }
    }
}

void func_00193B30(int mode, void *cam);   /* RelayCamera.c */
static void func_001718D0(void);
static void func_00174ED0(int n);
void func_00166FC0(Chara *c);
void func_00166280(Chara *c);
void func_00167390(Chara *c);
void func_00167AD0(Chara *c);
/* the EE timer 0 count: read between the phases (a profiler) */
#define MM_T0() ((void)*(volatile u32 *)0x10000000)
/* Rec0F0's camera pointer and its word at 0x28 */
typedef struct {
    MmCam *cam;         /* 0x00 */
    u8 pad04[0x24];
    int f28;            /* 0x28 */
    u8 pad2C[0xF0 - 0x2C];
} MmR0F0;
/* a far character is moved every second frame: the half of the side its index says */
static inline int mm_due(Chara *c) {
    int k;
    if (!c->b198_4) {
        return 0;
    }
    k = c->f14E;
    if (k < 2 || c->f118 >= 0x3C || c->m.b9C_2 || (c->m.f30->f18 & 0x400A0)) {
        return 1;
    }
    return k % 2 == (D_0039C4C8 & 1);
}
/* func_00178240's body (the ground under the character) as a macro: as an inline function
   its own inline mm_land stays a call (a second inline level is not expanded) */
#define MM_GROUND(o) do { \
    Vec v;                                                                                \
    f32 y0 = GND(o)->f10;                                                                 \
    f32 y;                                                                                \
    vu0CopyVector(&v, &o->f90);                                                           \
    v.y = o->f40.y - o->f114->f80.x;                                                      \
    GND(o)->f00 = &v;                                                                     \
    func_001FA780(GND(o));                                                                \
    y = GND(o)->f10;                                                                      \
    if (o->f14E < 2 && 400.0f < y - y0) {                                                 \
        D_004C3F50[o->f14E].b3C_1 = 1;                                                    \
    }                                                                                     \
    if (!o->b19E_6) {                                                                     \
        if (o->m.b9C_1) {                                                                 \
            if (y < o->f40.y) {                                                           \
                o->f40.y = y;                                                             \
            }                                                                             \
        } else {                                                                          \
            Mov *mv = &o->m;                                                              \
            Act *a = o->m.f30;                                                            \
            MV98(&o->m) = 0xFFFF;                                                         \
            if (!mm_land(o, a, mv)) {                                                     \
                o->f40.y = y;                                                             \
            }                                                                             \
        }                                                                                 \
    }                                                                                     \
} while (0)

//@ func_00178440 0x178440
void func_00178440(void) {
    int i;
    MmCam *cam;
    Chara *c;
    int busy;
    MmR0F0 *r;
    if (!(D_004E2F70[0] & 0x100000)) {
        for (cam = (MmCam *)D_004C4130, i = 0; i < 2; i++, cam++) {
            if (cam->b230_0) {
                func_0017A1F0(cam);
            }
        }
        if (((MmCam *)&D_004C4130[1])->b230_0 && (!(D_004E2F70[0] & 0x800000) || !func_001FA550())) {
            if (((MmCam *)&D_004C4130[0])->b230_0) {
                D_0039C650 = 0;
                func_00193B30(2, &D_004C4130[0]);
            }
            D_0039C650 = 1;
            func_00193B30(3, &D_004C4130[1]);
        } else if (((MmCam *)&D_004C4130[0])->b230_0) {
            D_0039C650 = 0;
            func_00193B30(0, &D_004C4130[0]);
        }
        MM_T0();
        MM_T0();
        func_00174ED0(D_0039BF80 ? 0x8F : 2);
        if (D_0039BF80) {
            D_0039BF80--;
        }
        MM_T0();
        MM_T0();
                for (i = 142, c = &D_00484350[142]; i >= 0; i--, c--) {
            if (c->b198_1) {
                if (c->f11C) {
                    if ((u32)(c->f118 - 0x3D) < 3) {
                        func_00166FC0(c);
                    } else {
                        func_00166280(c);
                    }
                } else if (c->b198_4) {
                    func_00166C40(c);
                }
            }
        }
        MM_T0();
        MM_T0();
        func_001718D0();
        MM_T0();
        MM_T0();
        func_00172CD0();
        MM_T0();
        MM_T0();
        busy = 0;
        for (i = 0, r = (MmR0F0 *)D_004C3F50; i < 2; i++, r++) {
            if (r->cam && r->cam->b230_0 && r->f28) {
                busy = 1;
            }
        }
        for (i = 0, c = D_00484350; i < 143; i++, c++) {
            if (c->b198_1 && (busy || mm_due(c))) {
                                MM_GROUND(c);
            }
        }
        MM_T0();
        MM_T0();
                for (i = 142, c = &D_00484350[142]; i >= 0; i--, c--) {
            if (c->b198_1) {
                if (c->f11C) {
                    func_00167AD0(c);
                } else if (c->b198_4) {
                    func_00167390(c);
                }
            }
        }
        for (i = 0, c = D_00484350; i < 143; i++, c++) {
            if (c->b198_1 && c->b198_4) {
                                vu0CopyVector(&c->fB0, &c->f90);
                                vu0CopyVector(&c->fA0, &c->f40);
            }
        }
        MM_T0();
    }
}

/* DMA packet write pointer at SPR 0x158 (as src/StgTexture.c PKT32 / PKTDMA) */
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk)     ((u64)(zbp) | ((u64)(psm) << 24) | ((u64)(zmsk) << 32))
extern u8 D_003592F0[];     /* VU1 microprogram */
extern u8 D_00363120[];     /* .data */

//@ func_00178AA0 0x178aa0
static void func_00178AA0(MmMat *a, MmMat *b) {
    u64 *q;
    MmMat *m;
    PKTDMA(0x10000004, 0);
    PKT32(0x13000000);
    PKT32(0x50000004);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008003;  /* GIF tag: nloop 3, eop, A+D */
    q[1] = 0xE;
    q[2] = 0x7800D;
    q[3] = 0x47;                /* TEST_1 */
    q[4] = 0x44;
    q[5] = 0x42;                /* ALPHA_1 */
    q[6] = SCE_GS_SET_ZBUF(func_00100FB0(), 0x3A, 1);
    q[7] = 0x4E;                /* ZBUF_1 */
    SPR(u64 *, 0x158) = q + 8;
    PKTDMA(0x50000000, (u32)D_003592F0);
    PKT32(0x13000000);
    PKT32(0);
    PKTDMA(0x10000008, 0);
    PKT32(0);
    PKT32(0x6C08000C);
    m = SPR(MmMat *, 0x158);
    vu0CopyMatrix(m++, a);      /* m++ in the argument: end pointer formed before each copy */
    vu0CopyMatrix(m++, b);
    SPR(MmMat *, 0x158) = m;
    PKTDMA(0x3000000F, (u32)D_00363120);
    PKT32(0);
    PKT32(0);
}

/* ---- s07: 0x178ca0, non-leaf wrapper */
/* func_00178CC0: MotionManager.h (batch 60) */
//@ func_00178CA0 0x178ca0
void func_00178CA0(void) {
    func_00178CC0(0);
}

/* the effect objects (Bullet.c), the items (ItemModel.c) and the character models (tu_00147B30.c) */
void func_002558C0(void);
void func_00255420(f32 dt);
void func_001B4D70(void *p, f32 z);
void func_00148340(void *o, int k);
void func_00148440(void *o, int k);
void func_00150080(void *cam);  /* func_001501D0 / func_001504B0: model.h (batch 251) */
void func_00168AD0(Chara *c, int k);
/* a flag set through an inline: `andi rX, zero, 1` for the constant 0 */
static inline void mms_b198_3(Chara *c, int v) {
    c->b198_3 = v;
}
static inline void mms_b19F_2(Chara *c, int v) {
    c->b19F_2 = v;
}
/* DMA packet: the fog value for the VU1 program */
#define MMS_FOG(f) do { \
    u32 *q = PKT_SP; \
    *q++ = 0x10000001; \
    *q++ = 0; \
    PKT_SP = q; \
    PKT32(0); \
    PKT32(0x6C010001); \
    D_00484300.w = (f); \
    vu0FTOI4Vector(PKT_SP, &D_00484300); \
    PKT_SP += 4; \
} while (0)
/* DMA packet: the shadow matrix m and its strength c; uses the locals a and f (the fog) */
#define MMS_SEND(m, c) do { \
    u32 *q; \
    u32 *n; \
    q = PKT_SP; \
    *q++ = 0x10000005; \
    *q++ = 0; \
    PKT_SP = q; \
    PKT32(0x13000000); \
    PKT32(0x6C058000); \
    q = PKT_SP; \
    n = q + 16; \
    vu0CopyMatrix(q, m); \
    PKT_SP = n; \
    D_00484300.w = f; \
    vu0FTOI4Vector(PKT_SP, &D_00484300); \
    a = (c) / 128.0f; \
    PKT_SP[2] = *(u32 *)&a; \
    PKT_SP += 4; \
    q = PKT_SP; \
    *q++ = 0x10000000; \
    *q++ = 0; \
    PKT_SP = q; \
    PKT32(0); \
    PKT32(0x14000000); \
} while (0)

/* draws the characters in the list of the current camera (D_0039C4C0), with their shadows, and
   then the items and the effect objects */
//@ func_00178CC0 0x178cc0
void func_00178CC0(int side) {
    int n;
    u8 frame;
    Mm10 *p;
    Mm10 *list;
    int i;
    Chara *last = NULL;
    int k;
    Chara *c;
    Eff *e;
    f32 far;
    f32 dist;
    f32 lim;
    QVec pos;
    QVec t;
    MM_T0();
    MMS_FOG(255.0f);
    far = MM_CAM->f23C;
    k = func_001FA4E0();
    if (D_004E2F70[0] & 2) {
        if (side == 0) {
            n = D_0039C4B0;
            list = D_004BC110;
        } else {
            n = D_0039C4B4;
            list = D_004BB820;
        }
    } else {
        n = D_0039C4AC;
        list = D_004BCA00;
    }
    dist = vu0DistanceXZ(&MM_CAM->at, &MM_CAM->eye);
    lim = k ? dist : 100.0f;
    {
        MmMat *b = &MM_CAM->m80;
        func_00178AA0(&MM_CAM->mC0, b);
    }
    for (i = 0, p = list; i < n; i++, p++) {
        f32 f;
        c = &D_00484350[p->f4];
        if (!c->b198_1 || !c->f11C) {
            continue;
        }
        {
            MmCam *cam = MM_CAM;
            vu0ApplyMatrix(&t, cam, &c->f90);
        }
        vu0DivVector(&t, &t, t.w);
        f = func_001C5C10(t.z, far);
        if (!k && (D_004E2F70[0] & 2)) {
            mms_b198_3(c, 0);
            mms_b19F_2(c, 0);
        } else {
            if (c->f118 < 0x3C) {
                if (!(lim <= t.z)) {
                    mms_b198_3(c, !c->b198_5);
                } else {
                    mms_b198_3(c, 0);
                }
            } else {
                if ((k || !c->m.fAC) && !(dist <= t.z)) {
                    mms_b198_3(c, !c->b198_5);
                } else {
                    mms_b198_3(c, 0);
                }
            }
            if (D_0039C4A8 && !(dist <= t.z)) {
                mms_b19F_2(c, !c->b198_5);
            } else {
                mms_b19F_2(c, 0);
            }
        }
        if (k && c->f14E < 2) {
            mms_b198_3(c, 0);
            mms_b19F_2(c, 0);
        }
        if ((u32)(c->f118 + -0x3Du) > 2 && !c->b19D_3 && !(c->m.f30->f18 & 0x8000000)) {
            f32 r;
            if (c->f118 == 0x3C) {
                vu0ScaleVector(&pos, &c->f70, 40.0f);
                vu0AddVector(&pos, &pos, &c->f90);
                r = 100.0f;
            } else {
                vu0CopyVector(&pos, &c->f90);
                r = 50.0f;
            }
            pos.y = ((MmGnd *)c->pad0D0)->f10;
            if (!c->f181) {
                f32 a;
                QVec x;
                QVec z;
                QVec s[4];
                QVec m[4];
                QVec *up;
                f32 col = c->f14D;
                up = &((MmGnd *)c->pad0D0)->f30;
                vu0UnitMatrix(s);
                s[0].x = s[1].y = s[2].z = 0.75f * r;
                vu0OuterProduct(&x, up, &c->f70);
                vu0OuterProduct(&z, &x, up);
                z.w = 0.0f;
                x.w = 0.0f;
                vu0CopyVector(&m[0], &x);
                vu0CopyVector(&m[1], up);
                vu0CopyVector(&m[2], &z);
                m[3].x = 0.0f;
                m[3].y = 0.0f;
                m[3].z = 0.0f;
                m[3].w = 1.0f;
                vu0MulMatrix(m, s, m);
                vu0TransMatrix(m, m, &pos);
                MMS_SEND(m, col);
            } else {
                f32 a;
                QVec m[4];
                f32 col = c->f14D;
                vu0TransMatrix(m, (void *)0x70000000, &pos);
                m[0].x = m[1].y = m[2].z = 0.75f * r;
                MMS_SEND(m, col);
            }
        }
        c->f186 = f;
    }
    func_002558C0();
    func_00205150();
    D_0039C4B8 = 0;
    for (i = 0; i < 15; i++) {
        D_00484310[i] = 0;
    }
    func_00150080(D_0039C4C0);
    func_001501D0();
    func_001504B0(100);
    for (i = 0; i < n; i++, list++) {
        c = &D_00484350[list->f4];
        if (c->b198_1 && c->f11C && (u32)(c->f118 - 0x3D) > 2) {
            if (c->f118 == 0x3C && c->b198_3 && D_0039C4B8 < 15) {
                D_00484310[D_0039C4B8++] = c;
            } else {
                if (c->f118 == 0x3C) {
                    func_002F3B80(c);
                    frame = c->f14F;
                    last = c;
                } else if (last == NULL || last->f130 != c->f130) {
                    func_00148340(c->f130, c->f14F);
                    frame = c->f14F;
                    last = c;
                } else if (frame != c->f14F) {
                    func_00148440(c->f130, c->f14F);
                    frame = c->f14F;
                    last = c;
                }
                func_00168AD0(c, k);
            }
        }
    }
    MMS_FOG(255.0f);
    func_001504B0(4);
    func_00255420(far);
    for (i = 0, e = D_004BD2F0; i < 0x40; i++, e++) {
        if (e->b8C_0) {
            func_001B4D70(e, far);
        }
    }
    MM_T0();
    MM_T0();
}

//@ func_001798F0 0x1798f0
void func_001798F0(void) {
    u32 i;
    int k = func_001FA4E0();
    func_00150080(D_0039C4C0);
    func_001501D0();
    func_001504B0(100);
    if (D_0039C4B8) {
        for (i = 0; i < D_0039C4B8; i++) {
            Chara *c = D_00484310[i];
            if (c) {
                func_002F3B80(c);
                func_00168AD0(c, k);
            }
        }
    }
}



//@ func_001799A0 0x1799a0
void func_001799A0(int k) {
    int w = func_00100F80();
    int h;
    u64 *q;
    if (k == 0) {
        k = 0;
        h = func_00100F90() / 2;
    } else {
        k = func_00100F90() / 2;
        h = func_00100F90();
    }
    PKTDMA(0x10000003, 0);
    PKT32(0x13000000);
    PKT32(0x50000003);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008002;
    q[1] = 0xE;
    q[2] = SCE_GS_SET_SCISSOR(0, w - 1, k, h - 1);  /* written twice: one CSE'd value */
    q[3] = 0x40;
    q[4] = SCE_GS_SET_SCISSOR(0, w - 1, k, h - 1);
    q[5] = 0x41;
    SPR(u64 *, 0x158) = q + 6;
}

//@ func_00179AD0 0x179ad0
void func_00179AD0(void) {
    u64 *q;
    PKTDMA(0x10000003, 0);
    PKT32(0x13000000);
    PKT32(0x50000003);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008002;  /* GIF tag: nloop 2, eop, A+D */
    q[1] = 0xE;
    q[2] = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
    q[3] = 0x40;                /* SCISSOR_1 */
    q[4] = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
    q[5] = 0x41;                /* SCISSOR_2 */
    SPR(u64 *, 0x158) = q + 6;
}

/* D_0039BF80 (.sdata): types.h (batch 60) */
void func_001652F0(Chara *c);

//@ func_00179BE0 0x179be0
void func_00179BE0(void) {
    Chara *c;
    int i;
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        if (c->b198_1 && c->f11C) {
            func_001652F0(c);
        }
    }
    D_0039C4C8 = 0;
    D_0039BF80 = 8;
}

//@ func_00179C60 0x179C60
static void func_00179C60(MmMat *m, f32 a, f32 b, f32 c, f32 d, f32 e) {
    vu0UnitMatrix(m);
    m->m[0][0] = c / a;
    m->m[1][1] = c / b;
    m->m[2][2] = (e + d) / (e - d);
    m->m[3][2] = (-2.0f * (e * d)) / (e - d);
    m->m[2][3] = 1.0f;
    m->m[3][3] = 0.0f;
}

//@ func_00179CE0 0x179CE0
static void func_00179CE0(MmMat *m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    vu0UnitMatrix(m);
    m->m[0][0] = a * c;
    m->m[1][1] = b * d;
    m->m[2][2] = 0.5f * (-h + g);
    m->m[3][2] = 0.5f * (h + g);
    m->m[3][0] = e;
    m->m[3][1] = f;
}

//@ func_00179D50 0x179d50
static void func_00179D50(MmMat *m, Vec *pos, Vec *dir, Vec *up) {
    Vec x;
    MmMat t;
    vu0UnitMatrix(m);
    vu0OuterProduct(&x, up, dir);
    vu0Normalize(m, &x);
    vu0Normalize(&m->m[2], dir);
    vu0OuterProduct(&m->m[1], &m->m[2], m);
    vu0TransMatrix(&t, m, pos);
    vu0InversMatrix(m, &t);
}

/* camera object (the D_0039C4C0 kind): view / projection matrices, eye, target */
/* D_00377170 (.rodata vector): include/types.h */
f32 func_00136FF0(f32 a);

//@ func_00179EC0 0x179ec0
void func_00179EC0(MmCam *c) {
    c->eye.x = 0.0f;
    c->eye.y = 0.0f;
    c->eye.z = -100.0f;
    c->eye.w = 1.0f;
    c->at.x = 0.0f;
    c->at.y = 0.0f;
    c->at.z = 0.0f;
    c->at.w = 1.0f;
    c->f1F0 = 0.0f;
    c->f1F4 = 0.0f;
    c->f1F8 = 512.0f;
    c->f1FC = func_00100FA0();
    c->f200 = 2048.0f;
    c->f204 = 2048.0f;
    c->f208 = 0.8f;
    c->f20C = func_00100FA0() / 480.0f;
    c->f210 = 64.0f;
    c->f214 = 50000.0f;
    c->f218 = 2047.96875f;
    c->f21C = 2047.96875f;
    c->f220 = 0.0f;
    c->f224 = 0.2617994f;
    c->b230_1 = 0;
    c->f22C = 112.0f;
    c->f228 = c->f22C / func_00136FF0(0.5f * c->f224);
    c->b230_2 = 0;
    c->f238 = 1.0f;
    if (c->b230_2) {
        c->f23C = 4500.0f;
    } else {
        c->f23C = 10000.0f;
    }
}

//@ func_0017A020 0x17a020
void func_0017A020(MmCam *c, int k) {
    c->eye.x = 0.0f;
    c->eye.y = 0.0f;
    c->eye.z = -100.0f;
    c->eye.w = 1.0f;
    c->at.x = 0.0f;
    c->at.y = 0.0f;
    c->at.z = 0.0f;
    c->at.w = 1.0f;
    c->f1F0 = 0.0f;
    c->f1F4 = 0.0f;
    c->f1F8 = 512.0f;
    c->f1FC = 0.5f * func_00100FA0();
    if (k == 0) {
        c->f200 = 2048.0f;
        c->f204 = 2048.0f - 0.5f * c->f1FC;
    } else {
        c->f200 = 2048.0f;
        c->f204 = 2048.0f + 0.5f * c->f1FC;
    }
    c->f208 = 0.8f;
    c->f20C = 224.0f / 480.0f;
    c->f210 = 64.0f;
    c->f214 = 50000.0f;
    c->f218 = 2047.96875f;
    c->f21C = 0.5f * (4095.9375f - func_00100FA0());
    c->f220 = 0.0f;
    c->f224 = 0.2617994f;
    c->b230_1 = 0;
    c->f22C = 0.5f * c->f1FC;
    c->f228 = c->f22C / func_00136FF0(0.5f * c->f224);
    c->b230_2 = 1;
    c->f238 = 1.0f;
    if (c->b230_2) {
        c->f23C = 4500.0f;
    } else {
        c->f23C = 10000.0f;
    }
}


//@ func_0017A1F0 0x17a1f0
void func_0017A1F0(MmCam *c) {
    Vec d;
    Vec up;
    vu0SubVector(&d, &c->at, &c->eye);
    d.w = 0.0f;
    vu0Normalize(&c->dir, &d);
    vu0ScaleVector(&up, &D_00377170, -1.0f);
    func_00179D50(&c->m00, &c->eye, &d, &up);
    c->f228 = c->f22C / func_00136FF0(0.5f * c->f224);
    vu0Micro80(c, c, c->f220);
    func_00179C60(&c->m40, c->f218, c->f21C, c->f228, c->f210, c->f214);
    func_00179CE0(&c->m80, c->f218, c->f21C, c->f208, c->f20C, c->f200, c->f204, 0.0f, 65525.0f);
    if (D_004E2F70[0] & 2) {
        func_00179C60(&c->m140, 415.0f, 300.0f, c->f228, 64.0f, 4500.0f);
        func_00179C60(&c->m180, c->f218, c->f21C, c->f228, c->f210, 4200.0f);
    } else {
        func_00179C60(&c->m140, 415.0f, 400.0f, c->f228, 32.0f, 10000.0f);
        func_00179C60(&c->m180, c->f218, c->f21C, c->f228, c->f210, c->f214);
    }
    vu0MulMatrix(&c->mC0, &c->m40, c);
    vu0MulMatrix(&c->m100, &c->m80, &c->mC0);
    vu0MulMatrix(&c->m140, &c->m140, c);
    vu0MulMatrix(&c->m180, &c->m180, c);
}

/* LCG on the scratchpad word 0x7000015C (as tu_00151020.c rand_sp) */
inline u32 rand_sp(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* angle wrap wrap_h (b join after the last arm, wrap study): include/vu0.h (batch 26) */

/* random unit direction: three LCG angles wrapped into -pi..pi, w = 0, normalised.
 * static (func_0017A840 / func_0017A950 rely on its clobber set) and K&R (func_0017A890 calls
 * it without an argument). */
//@ func_0017A530 0x17a530
static void func_0017A530(v) Vec *v; {
    v->x = wrap_h(9.5875264e-05f * (f32)(rand_sp() % 0xFFFF));
    v->y = wrap_h(9.5875264e-05f * (f32)(rand_sp() % 0xFFFF));
    v->z = wrap_h(9.5875264e-05f * (f32)(rand_sp() % 0xFFFF));
    v->w = 0.0f;
    vu0Normalize(v, v);
}

/* 0x50 block cleared by func_0017A7F0 / set up by func_0017A840 */
typedef struct {
    int f0;             /* 0x00 */
    int f4;             /* 0x04 */
    u8 pad8[8];
    Vec v10;            /* 0x10 random direction */
    Vec v20;            /* 0x20 */
    Vec v30;            /* 0x30 random direction */
    Vec v40;            /* 0x40 */
} MmObj50;

//@ func_0017A7F0 0x17a7f0
void func_0017A7F0(MmObj50 *p) {
    p->f0 = 0;
    p->f4 = 0;
    p->v10.x = 0.0f;
    p->v10.y = 0.0f;
    p->v10.z = 0.0f;
    p->v10.w = 0.0f;
    p->v20.x = 0.0f;
    p->v20.y = 0.0f;
    p->v20.z = 0.0f;
    p->v20.w = 0.0f;
    p->v30.x = 0.0f;
    p->v30.y = 0.0f;
    p->v30.z = 0.0f;
    p->v30.w = 0.0f;
    p->v40.x = 0.0f;
    p->v40.y = 0.0f;
    p->v40.z = 0.0f;
    p->v40.w = 0.0f;
}

/* p stays in t1 across both calls: needs the static C func_0017A530 above (batch 21/22) */
//@ func_0017A840 0x17a840
void func_0017A840(MmObj50 *p, int a) {
    p->f0 = a;
    p->f4 = a;
    func_0017A530(&p->v10);
    p->v20.x = 0.0f;
    p->v20.y = 0.0f;
    p->v20.z = 0.0f;
    p->v20.w = 0.0f;
    func_0017A530(&p->v30);
    p->v40.x = 0.0f;
    p->v40.y = 0.0f;
    p->v40.z = 0.0f;
    p->v40.w = 0.0f;
}

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) MmVec;
//@ func_0017A890 0x17a890
static void func_0017A890(MmVec *a, MmVec *p, f32 s, f32 t) {
    MmVec tmp;
    vu0ScaleVector(&tmp, a, s * t);
    vu0AddVector(p, p, &tmp);
    vu0ScaleVector(p, p, t);
    if (vu0Distance2(p, (void *)0x700000C0) > 25.0f) {
        func_0017A530();
    }
}

/* p stays in t2 and t in f13 across both func_0017A890 calls: needs static func_0017A890 and
 * the static C func_0017A530 (batch 22) */
//@ func_0017A950 0x17a950
void func_0017A950(MmObj50 *p) {
    f32 t = (f32)(u32)p->f0 / (f32)(u32)p->f4;
    t = t > 1.0f ? 1.0f : t;
    func_0017A890((MmVec *)&p->v10, (MmVec *)&p->v20, 10.0f, t);
    func_0017A890((MmVec *)&p->v30, (MmVec *)&p->v40, 10.0f, t);
    if (p->f0) {
        p->f0--;
    }
}

/* model set: data block, count, func_00102D00-allocated MdlObj20 array (MdlObj20 and
 * func_00147B70 / func_00147B90: include/model.h) */
typedef struct {
    u8 *f0;             /* 0x00 data: u32 n, u32 ofs[n] */
    u32 f4;             /* 0x04 n */
    MdlObj20 *f8;       /* 0x08 */
    s8 bC_0 : 1;        /* 0x0C */
} MmSet;

//@ func_0017AA40 0x17aa40
static int func_0017AA40(u32 *d, MmSet *s) {
    MdlObj20 *m;
    u32 i;
    s->f0 = (u8 *)d;
    s->f4 = *d++;
    s->f8 = m = func_00102D00(s->f4 * 32);
    for (i = 0; i < s->f4; i++, m++, d++) {
        func_00147B70(m);
        func_00147B90(s->f0 + (*d & ~3), m);
    }
    s->bC_0 = 1;
    return 1;
}

/* 62 records of 0xD0 at D_004C45D0, followed by D_004C7830; f0 / f4 are data blocks
 * (u32 n, u32 ofs[n]) whose entries are loaded into the model sets below */
typedef struct {
    void *f0;           /* 0x00 data block (func_00102E90) */
    void *f4;           /* 0x04 data block (func_00102E90) */
    u8 pad8[8];
    MmSet s10;          /* 0x10 */
    MmSet s20;          /* 0x20 */
    MmSet s30;          /* 0x30 */
    u8 f40[0x10];       /* 0x40 (func_0015FD30 / func_0015FD50) */
    s8 b50_0 : 1;       /* 0x50 */
    u8 pad51[0xF];
    MmSet s60;          /* 0x60 */
    MdlObj20 m70[3];    /* 0x70 */
} MmRec;
extern MmRec D_004C45D0[62];
extern void *D_004C7830[];
extern u8 D_004C45B0[];
int func_001C5E60(int i);
static void func_0017AB00(int i);
void func_00147D30(void *p);
void func_0015FD30(void *p);

//@ func_0017AB00 0x17ab00
static void func_0017AB00(int i) {
    MmRec *r = &D_004C45D0[i];
    MmSet *b;
    func_00102E90(r->s10.f8);
    b = &r->s60;
    if (b->bC_0) {
        func_00102E90(b->f8);
        func_00102E90(r->f4);
    }
    b = &r->s20;
    if (b->bC_0) {
        func_00102E90(b->f8);
    }
    b = &r->s30;
    if (b->bC_0) {
        func_00102E90(b->f8);
    }
    func_00102E90(r->f0);
    func_00118950(r, 0xD0, 0);
    func_0015FD30(r->f40);
}

extern const char D_00377180[];  /* "MotionManager.c" (func_0017ABC0, func_0017ADF0) */
static int func_0017B140(int i);

//@ func_0017ABC0 0x17abc0
static void func_0017ABC0(void) {
    int i;
    MmRec *r;
    for (i = 0, r = D_004C45D0; i < 0x3E; i++, r++) {
        func_00118950(r, 0xD0, 0);
        func_0015FD30(r->f40);
    }
    func_00147B70((MdlObj20 *)D_004C45B0);
    func_00147B90(func_001026A0(1, 0x151, 0, 1, 0, 0, (char *)D_00377180, 0x67), (MdlObj20 *)D_004C45B0);
    func_0017AA40(func_001026A0(1, 0x1DD, 0, 1, 0, 0, (char *)D_00377180, 0x6D), (MmSet *)D_004C7830);
    for (i = 0; i < 0x3E; i++) {
        if (func_001C5E60(i)) {
            func_0017ADF0(i, func_0017B140(i), 1);
            func_0017AEF0(i);
        }
    }
}

//@ func_0017ACE0 0x17ace0
static void func_0017ACE0(void) {
    int i;
    func_0017AD60();
    for (i = 0; i < 0x3E; i++) {
        if (func_001C5E60(i)) {
            func_0017AB00(i);
        }
    }
    {
        void **const r = D_004C7830;
        func_00102E90(r[0]);
        func_00102E90(r[2]);
    }
    func_00147D30(D_004C45B0);
}

//@ func_0017AD60 0x17ad60
void func_0017AD60(void) {
    int i;
    MmRec *r;
    for (i = 0, r = D_004C45D0; i < 0x3E; i++, r++) {
        if (!func_001C5E60(i)) {
            if (r->s10.bC_0) {
                func_0017AB00(i);
            } else {
                func_00118950(r, 0xD0, 0);
                func_0015FD30(r->f40);
            }
        }
    }
}

u16 func_001C5DE0(int i);
u16 func_001C5E00(int i);

//@ func_0017ADF0 0x17adf0
int func_0017ADF0(int i, int b, int w) {
    MmRec *r = &D_004C45D0[i];
    if (r->f0 || r->b50_0) {
        return 1;
    }
    r->f0 = func_001026A0(1, func_001C5DE0(i), 0, w, 0, 0, (char *)D_00377180, 0xC2);
    if (b) {
        r->f4 = func_001026A0(1, func_001C5E00(i), 0, w, 0, 0, (char *)D_00377180, 0xC6);
    }
    return 1;
}

int func_001C5E20(int i);
int func_001C5E40(int i);
int func_0015FD50(void *p, void *q, u8 k);   /* tu_0015FB70.c (returns 1 = set up; its T15FHdr / MotSet views) */
void func_00147D70(void *p, MdlObj20 *m);

/* record pointer through an accessor: gives r the lower s-register than i (batch 22) */
static inline MmRec *rec(int i) {
    return &D_004C45D0[i];
}

//@ func_0017AEF0 0x17aef0
int func_0017AEF0(int i) {
    u32 k;
    u8 *a;
    u32 *d;
    MmRec *r = rec(i);
    if (r->b50_0) {
        return 1;
    }
    d = r->f0;
    func_0017AA40((u32 *)((u8 *)d + (d[1] & ~3)), &r->s10);
    a = (u8 *)r->f0 + (d[2] & ~3);
    if (func_001C5E20(i)) {
        func_0017AA40((u32 *)a, &r->s20);
    }
    a = (u8 *)r->f0 + (d[3] & ~3);
    if (func_001C5E40(i)) {
        func_0017AA40((u32 *)a, &r->s30);
    }
    func_0015FD50((u8 *)r->f0 + (d[4] & ~3), r->f40, i);
    if (r->f4) {
        u32 *e = r->f4;
        u32 n = e[0];
        u32 *p = e + 2;
        func_0017AA40((u32 *)((u8 *)e + (e[1] & ~3)), &r->s60);
        if (n == 4) {
            for (k = 0; k < 3; k++) {
                u8 *b = (u8 *)r->f4 + (*p++ & ~3);
                func_00147B70(&r->m70[k]);
                func_00147D70(b, &r->m70[k]);
            }
        }
    }
    return 1;
}

//@ func_0017B090 0x17b090
void func_0017B090(void) {
    int i;
    MmRec *r;
    MmRec *q;
    for (i = 0, r = D_004C45D0, q = D_004C45D0; i < 0x3E; i++, r++, q++) {
        if (!func_001C5E60(i) && !r->b50_0 && r->f0) {
            func_00102E90(q->f0);
            q->f0 = 0;
            if (q->f4) {
                func_00102E90(q->f4);
                q->f4 = 0;
            }
        }
    }
}

//@ func_0017B140 0x17b140
static int func_0017B140(int i) {
    return func_001C5E00(i) != 0xFFFF;
}
