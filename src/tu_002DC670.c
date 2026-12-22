/* tu_002DC670: written from scratch as a staging file (batch 254). The file map's row
   tu_002DC670 (0x2DC670-0x2DD390, 8 functions), the last row before StateShop.c. Boundary:
   docs/notes/batch254.md, "Unit boundary: tu_002DC670".

   Two subjects: the battle camera's record (func_002DC670 / DC680 / DC6A0 / DCC20, called by
   tu_00151020.c, tu_00161620.c, tu_001D34B0 and tu_00300360) and the hit reaction of a
   character (func_002DCC40 picks the reaction kind / level 0x17E / 0x17F from the action;
   func_002DCFC0 applies the attacker's to the one hit (MotionManager.c); func_002DD150 counts
   the stun 0x15C and 0x172 down (tu_001652F0); func_002DD350 (tu_00151020.c)).

   Data: .rodata 0x38EC20-0x38EC50: D_0038EC20 (the unit z vector, func_002DC6A0) and
   jtbl_0038EC30 (func_002DCFC0's switch). Both from C since batch 251 (D_0038EC20 defined
   below, the jump table is the compiler's): the unit's .rodata column is the whole row. */

#include "common.h"
#include "types.h"          /* Chara, Act, QVec, D_004E5BE0, D_004E2F70, D_0039C4A8, D_0039C4F0 */
#include "macros.h"         /* SPR */
#include "vu0.h"
#include "MotionManager.h"  /* Eff, func_001776A0 */
#include "tu_00258A10.h"    /* func_0025CD50 */
#include "tu_002E9440.h"    /* func_002EB0E0 */
#include "tu_002DBD20.h"    /* func_002DBDE0 */
#include "tu_002DC670.h"    /* this unit's functions other units call */

/* ---- types ---- */

/* the camera (tu_00161620.c's T161Cam) as this file reads it */
typedef struct {
    u8 pad000[0x1C0];
    QVec eye;           /* 0x1C0 */
} T2DECam;

/* the camera's shake block (0x50; MotionManager.c's MmObj50, tu_00161620.c's T161Shake) */
typedef struct {
    u8 pad[0x50];
} T2DEShake;

/* the camera record D_004C3F50[side] (0xF0; tu_00161620.c's T161Rec) */
typedef struct {
    T2DECam *cam;       /* 0x00 */
    u8 pad04[0x1C];
    Chara *f20;         /* 0x20 two-point view: first */
    Chara *f24;         /* 0x24 two-point view: second */
    void *f28;          /* 0x28 the running event camera */
    Chara *f2C;         /* 0x2C held character */
    u8 pad30[0xC];
    s8 b3C_0 : 1;       /* 0x3C far view */
    s8 b3C_1 : 1;
    s8 b3C_2 : 1;
    u8 pad3D[3];
    T2DEShake shake;    /* 0x40 */
    u8 pad90[0x50];
    QVec fE0;           /* 0xE0 the eye of the two-point view */
} T2DERec; /* 0xF0 */

/* the ray test of func_001FB4C0 (StgTexture; tu_00161620.c's T161Ray) */
typedef struct {
    QVec *a;            /* 0x00 */
    QVec *b;            /* 0x04 */
    int f08;            /* 0x08 */
    f32 f0C;            /* 0x0C */
    f32 f10;            /* 0x10 */
    u8 pad14[4];
    union {
        u32 w;          /* 0x18 result flags */
        u8 b;           /* 0x18 its low byte: hit */
    } f18;
    f32 f1C;            /* 0x1C */
    QVec f20;           /* 0x20 */
    QVec f30;           /* 0x30 */
} T2DERay; /* 0x40 */

/* the attack record: types.h's Atk (f19 the reaction kind it causes, 1..5, 6 = held; f1C flags,
   0x200 = the attacker's own reaction; f28 flags, 0x4000 / 0x8000 = the level from f14 / f15) */
typedef Atk T2DEAtk;

/* the levels block of a character's entry (at 0x98 of T2DEEnt) */
typedef struct {
    u8 pad00[0x14];
    u8 f14;             /* 0x14 */
    u8 f15;             /* 0x15 */
    u8 f16;             /* 0x16 */
    u8 pad17;
    u8 f18;             /* 0x18 */
    u8 pad19[3];
} T2DELv;

/* a character's entry D_004E5BE0.e[Chara.f178] (0xC0; types.h's Obj4F5940) */
typedef struct {
    u8 pad00[0x7B];
    u8 f7B;             /* 0x7B */
    u8 pad7C[4];
    s16 f80;            /* 0x80 */
    s16 f82;            /* 0x82 */
    s16 f84;            /* 0x84 */
    u8 pad86[0x12];
    T2DELv f98;         /* 0x98 */
    u8 fB4;             /* 0xB4 the default reaction kind */
    u8 padB5[3];
    u32 fB8;            /* 0xB8 flags */
    u8 padBC[4];
} T2DEEnt; /* 0xC0 */

/* an effect parameter record (0x48; tu_00151020.c's Rec48) */
typedef struct {
    u8 d[0x48];
} T2DE48;

/* the effect parameter records (0x48) at D_0039C4F0 + 0x10 (tu_00151020.c's Rec48 / FXT / fx) */
#define T2DE_FXT ((T2DE48 *)((u8 *)D_0039C4F0 + 0x10))
inline T2DE48 *t2de_fx(T2DE48 *t, int i) {
    return &t[i];
}

/* ---- data ---- */
const QVec D_0038EC20 = { 0.0f, 0.0f, 1.0f, 0.0f };    /* .rodata 0x38EC20 (batch 251: from C) */

/* ---- other units ---- */
void func_0017A840(T2DEShake *p, int a);            /* MotionManager.c */
void func_001B3410(Eff *e, void *a, QVec *b, QVec *c, Chara *o);   /* Bullet.c (as tu_00151020.c, tu_001D5740.c, tu_00212E40.c, tu_0024D360.c) */
void func_001536F0(Chara *o);                       /* tu_00151020.c */
void func_001FB4C0(T2DERay *r);                     /* StgTexture.c */
int func_00277F50(Chara *o);                        /* tu_00277F50 */

/* LCG on the scratchpad word 0x7000015C (tu_00151020.c's rand_sp) */
inline u32 rand_sp(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* Chara bytes types.h does not name yet */
#define T2DE_1BF(c) (((u8 *)(c))[0x1BF])            /* 0x1BF a forced reaction kind */
#define T2DE_170(c) (*(s16 *)((u8 *)(c) + 0x170))   /* 0x170 the stun step */

/* EE FPU abs (abs.s) */
static inline f32 t2de_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* ---- functions ---- */

//@ func_002DC670 0x2DC670
void func_002DC670(T2DERec *r) {
    r->f28 = NULL;
}

//@ func_002DC680 0x2DC680
void func_002DC680(T2DERec *r, Chara *o) {
    r->f2C = o;
    D_0039C4A8 = 0;
    func_0025CD50();
}

/* the two-point view of a and b: near (closer than 500) an eye 500 off their middle, tried in
   four directions; far an eye 100 to either side of the camera's */
//@ func_002DC6A0 0x2DC6A0
void func_002DC6A0(T2DERec *r, Chara *a, Chara *b) {
    QVec d;
    QVec p;
    T2DERay ray;
    QVec m[4];
    f32 ang = 0.0f;
    f32 h;
    u32 n;
    int i;

    func_002DC670(r);
    r->f20 = a;
    r->f24 = b;
    vu0SubVector(&d, &a->f90, &b->f90);
    if (250000.0f > vu0Distance2XZ(&d, (QVec *)0x700000C0)) {
        r->b3C_0 = 0;
        vu0ScaleVector(&d, &d, 0.5f);
        vu0AddVector(&d, &d, &b->f90);
        vu0CopyVector(&r->fE0, &r->cam->eye);
        for (i = 0; i < 4; i++, ang += 0.7853982f) {
            vu0UnitMatrix(m);
            vu0Micro70(m, m, ang);
            vu0ApplyMatrix(&p, m, (QVec *)&D_0038EC20);
            vu0ScaleVector(&p, &p, 500.0f);
            vu0AddVector(&p, &d, &p);
            h = func_002DBDE0(&p, 0);
            n = rand_sp() % 0xFFFF;
            p.y = (50.0f + d.y) - (100.0f / 65535.0f) * n;
            if (h - 50.0f < p.y) {
                p.y = h - 50.0f;
            }
            ray.a = &d;
            ray.b = &p;
            ray.f08 = 0;
            ray.f0C = 30.0f;
            ray.f10 = 0.0f;
            func_001FB4C0(&ray);
            if (!ray.f18.b && t2de_fabs(p.y - d.y) < 300.0f) {
                vu0CopyVector(&r->fE0, &p);
                return;
            }
        }
        return;
    }
    r->b3C_0 = 1;
    vu0CopyVector(&d, &b->f90);
    vu0CopyVector(&p, &r->cam->eye);
    h = func_002DBDE0(&p, 0);
    n = rand_sp() % 0xFFFF;
    p.y = d.y + (100.0f / 65535.0f) * n;
    p.x += 100.0f;
    if (h - 50.0f < p.y) {
        p.y = h - 50.0f;
    }
    ray.a = &d;
    ray.b = &p;
    ray.f08 = 0;
    ray.f0C = 30.0f;
    ray.f10 = 0.0f;
    func_001FB4C0(&ray);
    if (!ray.f18.b) {
        vu0CopyVector(&r->fE0, &p);
        return;
    }
    vu0CopyVector(&p, &r->cam->eye);
    h = func_002DBDE0(&p, 0);
    n = rand_sp() % 0xFFFF;
    p.y = d.y + (100.0f / 65535.0f) * n;
    p.x -= 100.0f;
    if (h - 50.0f < p.y) {
        p.y = h - 50.0f;
    }
    ray.a = &d;
    ray.b = &p;
    ray.f08 = 0;
    ray.f0C = 30.0f;
    ray.f10 = 0.0f;
    func_001FB4C0(&ray);
    if (!ray.f18.b) {
        vu0CopyVector(&r->fE0, &p);
    }
}
//@ func_002DCC20 0x2DCC20
void func_002DCC20(T2DERec *r, int a) {
    func_0017A840(&r->shake, a);
}

/* a level of at least 1 */
static inline s16 t2de_lv1(u8 v) {
    return (v > 1) ? v : 1;
}

/* the default kind as a u8 through an int (batch 255: gives the original's `andi 0xFF` before the
   two stores of the case "k && func_00277F50(c)"; a plain `def` / cast / `& 0xFF` does not) */
static inline u8 t2de_u8(int v) {
    return v;
}

/* the reaction kind (0x17E) and level (0x17F) of c's current action */
//@ func_002DCC40 0x2DCC40
void func_002DCC40(Chara *c) {
    T2DEAtk *k = (T2DEAtk *)c->m.f30->f14;
    T2DEEnt *e;
    T2DELv *l;
    u8 def;

    if (c->b19C_7) {
        c->f17E = 0;
        c->f17F = 0;
        return;
    }
    e = (T2DEEnt *)&D_004E5BE0.e[c->f178];
    l = &e->f98;
    def = e->fB4;
    if (c->b19E_1 && func_00277F50(c)) {
        if (T2DE_1BF(c) != 0 && T2DE_1BF(c) < 6) {
            c->f17E = T2DE_1BF(c);
        } else {
            c->f17E = (def != 0) ? def : 4;
        }
        c->f17F = 2;
    } else if (c->b19D_5 && c->b19C_1) {
        c->f17E = 3;
        if (c->f14E < 2) {
            c->f17F = l->f16 + 1;
        } else {
            c->f17F = 1;
        }
    } else if (c->f14E < 2 && c->b19F_1 && c->b19C_1) {
        if (l->f18 >= 3) {
            c->f17E = 5;
        } else {
            c->f17E = 1;
        }
        c->f17F = l->f16 + 1;
    } else if (k != NULL && k->f19 != 0 && k->f19 < 6) {
        c->f17E = k->f19;
        if (k->f28 & 0x4000) {
            c->f17F = t2de_lv1(l->f14);
        } else if (k->f28 & 0x8000) {
            c->f17F = t2de_lv1(l->f15);
        } else {
            c->f17F = 1;
        }
    } else if (k != NULL && func_00277F50(c)) {
        c->f17E = t2de_u8(def);
        if (c->f14E < 2) {
            if (k->f28 & 0x4000) {
                c->f17F = l->f14;
            } else if (k->f28 & 0x8000) {
                c->f17F = l->f15;
            } else {
                c->f17F = 0;
            }
        } else {
            c->f17E = t2de_u8(def);
            if (e->f7B < 11) {
                c->f17F = 0;
            } else if (e->f7B < 14) {
                c->f17F = 1;
            } else if (e->f7B < 17) {
                c->f17F = 2;
            } else {
                c->f17F = 3;
            }
        }
    } else if (k != NULL || (c->m.f30->f18 & 0x8000000)) {
        c->f17E = def;
        c->f17F = 0;
    }
    if ((c->m.f30->f18 & 0x8000000) && c->f17E != 1) {
        c->f17E = 0;
    }
}

/* c is hit by o with the attack k: the reaction of o's kind / level (or the attacker's own,
   k->f1C & 0x200) */
//@ func_002DCFC0 0x2DCFC0
void func_002DCFC0(Chara *c, Chara *o, T2DEAtk *k, int m) {
    QVec v;
    int kind;
    int lv;

    if (k->f1C & 0x200) {
        if (o->m.fA8 != NULL && o->m.fA8->f180 == 0xD) {
            lv = kind = 1;
        } else {
            kind = o->f17E;
            lv = o->f17F;
        }
    } else {
        kind = o->f17E;
        lv = o->f17F;
    }
    switch (kind) {
    case 1:
        if (c->f172 > 0) {
            break;
        }
        if (lv > 0) {
            c->f15C = 0xB4;
            T2DE_170(c) = 16 / lv;
        } else {
            c->f15C = 0;
            T2DE_170(c) = 0;
        }
        break;
    case 3:
        if (lv > 0 && m != 0x75) {
            T2DE48 *rec = t2de_fx(T2DE_FXT, lv + 0x74);
            if (c->f11C) {
                vu0CopyVector(&v, &c->f90);
            } else {
                vu0CopyVector(&v, &c->f40);
            }
            func_001B3410(func_001776A0(), rec, &v, &c->f70, o);
        }
        break;
    case 0:
    case 2:
    case 4:
    case 5:
        break;
    }
    if (k->f19 == 6) {
        c->f16C = o;
    } else {
        c->f16C = NULL;
    }
}

/* the lower of a and b */
static inline s16 t2de_low(int a, int b) {
    return (a < b) ? a : b;
}

/* the lower of n and m, at least 0 */
static inline s16 t2de_clamp0(s16 n, s16 m) {
    return (t2de_low(n, m) > 0) ? t2de_low(n, m) : 0;
}

/* Counts the stun 0x15C and the timer 0x172 of c down by t frames; each time the stun has run a
   multiple of the step 0x170, f82 drops by one, at least 1 and at most f80, and f84 is kept at
   least f82 */
//@ func_002DD150 0x2dd150
void func_002DD150(Chara *c, f32 t) {
    s16 n;
    T2DEEnt *e;
    s16 *h;
    s16 x;
    int d;

    n = (int)((t > 1.0f) ? t : 1.0f);
    if (c->f15C > 0) {
        if (!(c->m.f30->f18 & 0x800)) {
            c->f15C = 0;
        } else {
            e = (T2DEEnt *)&D_004E5BE0.e[c->f178];
            d = 0xB4 - c->f15C;
            if (!(D_004E2F70[0] & 0x14280000) && !(e->fB8 & 2) && d % T2DE_170(c) == 0) {
                h = &e->f80;
                if (e->f82 > 0) {
                    x = e->f82 - 1;
                    if (x <= 0) {
                        x = 1;
                    }
                    h[1] = t2de_clamp0(h[0], x);
                    if (h[2] < h[1]) {
                        h[2] = h[1];
                    }
                }
            }
            if (n < c->f15C) {
                c->f15C -= n;
            } else {
                c->f15C = 0;
            }
        }
    }
    if (c->f172 > 0) {
        if (n < c->f172) {
            c->f172 -= n;
        } else {
            c->f172 = 0;
        }
        if (c->f172 == 0) {
            func_002EB0E0(c->f14E, 0x234);
            func_001536F0(c);
        }
    }
}

/* 1 while c's timer 0x172 is within 10 of its start 0x174 */
//@ func_002DD350 0x2DD350
f32 func_002DD350(Chara *c) {
    return (c->f174 - c->f172 < 10) ? 1.0f : 0.0f;
}
