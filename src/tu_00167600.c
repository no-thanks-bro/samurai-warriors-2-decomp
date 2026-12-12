/* tu_00167600: written from scratch in staging (batch 183), promoted in batch 184 with the
   functions still in asm as INCLUDE_ASM lines. The file map's row 0x167600-0x16B1C0 (30
   functions; .data 0x363010-0x363040 stays asm - only func_00168AD0, asm, uses it); boundary
   not checked yet: docs/notes/batch183.md, "Unit boundary - tu_00167600".

   Character motion helpers of MotionManager.c: the weapon trails (func_00167600), the part
   matrices of a character's model (func_00169350 / func_00169370), the grab link between two
   characters (func_0016AF20 / func_0016AF70 / func_0016B030) and the motion speed factor
   (func_0016B040), the hit and pick-up rolls (func_001693F0, func_0016A420). Only functions
   without VU0 are in C so far (17 of 30; 3 parked in nonmatching/tu_00167600). */

#include "common.h"
#include "types.h"          /* Chara, Mov, Act, Atk, QVec */
#include "vu0.h"            /* vu0CopyVector */
#include "macros.h"         /* SPR */
#include "effect.h"         /* func_001CE7B0 */
#include "tu_001D5740.h"    /* func_001D5740 */
#include "tu_00250FD0.h"    /* func_002513E0 */

/* ---- types ---- */

/* the trail object of a blade (Weapon.c WpTrail, tu_00210B60) */
typedef struct {
    u8 pad00[0xA];
    u8 fA;              /* 0x0A */
    u8 pad0B[5];
    int f10;            /* 0x10 */
    u8 pad14[0xC];
    QVec f20;           /* 0x20 */
    QVec f30;           /* 0x30 */
} T167Trail;

/* a blade record (Weapon.c WpRec, 0xB0) */
typedef struct {
    u8 pad00[0x60];
    s8 b60_0 : 1;       /* 0x60 */
    s8 b60_1 : 1;
    s8 b60_2 : 1;
    u8 pad61[7];
    T167Trail *f68;     /* 0x68 */
} T167Rec;

/* a part of a character's model: its matrix at 0x20 (0x70 bytes) */
typedef struct {
    u8 pad00[0x20];
    QVec m[4];          /* 0x20 */
    u8 pad60[0x10];
} T167Part;

typedef struct {
    u8 pad000[0x208];
    T167Part *f208;     /* 0x208 */
} T167Mdl;

/* the effect slot of func_00167930 / func_001679C0 (its trail at 0x28) */
typedef struct {
    u8 pad00[0x28];
    T167Trail *f28;     /* 0x28 */
} T167Fx;

/* a weapon (Weapon.c, 0x70): the blade records at 0x50 and 0x58 */
typedef struct {
    u8 pad00[0x48];
    u8 f48;             /* 0x48 weapon kind */
    u8 pad49[7];
    T167Rec *r50[2];    /* 0x50 */
    T167Rec *r58[2];    /* 0x58 */
    u8 pad60[8];
    f32 f68;            /* 0x68 */
} T167Wpn;

/* k in a .. a + n - 1 */
#define T167_IN(k, a, n) ((u32)((k) - (a)) < (n))

/* the record the motion tests read (func_00169C30's second argument) */
typedef struct {
    u8 pad00[0x1C];
    u16 f1C;            /* 0x1C */
    u8 pad1E[0xA];
    u32 f28;            /* 0x28 */
    u32 f2C;            /* 0x2C */
} T167Mot;

/* Chara words: f120 / f140 / f144 / f168 / f184 / f18B are types.h members since batch 184
   (batch 183 read them through the pad arrays - a cast view of the whole object, `((View
   *)o)->f168` or `*(f32 *)((u8 *)o + 0x168)`, makes MWCC keep the word's address in a register
   when it is used more than once, func_001699F0). f194 is s16 in types.h; this unit loads it
   lhu, so it keeps its own u16 view. */
#define CH_F194(o) (*(u16 *)&(o)->f194)             /* types.h: s16; the code loads it lhu */
/* the cast form, for the parked func_00169A70 (the pad form gives the same there) */
#define CH_AT(o, T, ofs) (*(T *)((u8 *)(o) + (ofs)))

/* a unit block record D_004E5BE0.e[] (Obj4F5940, 0xC0) as func_001693F0 reads it */
typedef struct {
    u8 pad00[0x1A];
    s16 f1A;            /* 0x1A */
} T167Lv;
typedef struct {
    f32 f0;             /* 0x98 */
    f32 f4;             /* 0x9C */
    u8 pad8[4];
    s16 fC;             /* 0xA4 timer */
    u8 padE;
    u8 fF;              /* 0xA7 */
    u8 pad10;
    u8 f11;             /* 0xA9 */
    u8 pad12[2];
} T167Sub;
typedef struct {
    s16 f0;             /* 0x80 max */
    s16 f2;             /* 0x82 current */
    s16 f4;             /* 0x84 peak (tu_001F5F00 T1F5Tr) */
} T167Tr;
typedef struct {
    u8 pad00[0x68];
    T167Lv *f68;        /* 0x68 */
    u8 pad6C[0x80 - 0x6C];
    T167Tr f80;         /* 0x80 troops */
    u8 pad86[0x98 - 0x86];
    T167Sub f98;        /* 0x98 */
    u8 padAC[0xB8 - 0xAC];
    u32 fB8;            /* 0xB8 */
    u32 fBC;            /* 0xBC */
} T167Obj;
#define T167E(p) ((T167Obj *)&D_004E5BE0.e[(p)->f178])

/* the game's LCG on the scratchpad seed (sc_ctrl.c's sc_rand) */
static inline u32 t167_rand(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

typedef struct { u8 pad0[0x28]; u8 f28; u8 pad29[0xEC - 0x29]; } T167GChara;   /* tu_00151020.c GChara */

/* ---- functions of other units ---- */

void func_0016E910(T167Rec *r, Chara *o);       /* Weapon.c */
void func_002111B0(T167Trail *t);               /* tu_00210B60 */
void func_00211A80(QVec *a, QVec *b, u8 k, int n);  /* tu_00211A80 */
T167Trail *func_00211090(void);
void func_00211110(T167Trail *t, QVec *a, QVec *b, u8 k);
void func_00211270(T167Trail *t, void *p, u8 k);
void func_0016DAE0(T167Rec *r, f32 f);              /* Weapon.c */
void func_00352BB0(int side, int k);                /* tu_00352680 */
int func_0016A740(void *a, T167Rec *r, void *b);
void func_0016B370(Chara *o, f32 f);
int func_0029DA60(void);
int func_00152330(Chara *o);
void func_001D8900(int i, int n);
void func_00155610(Chara *o, Chara *p, T167Mot *m, int v);
void *func_0014FBE0(void *mdl, u8 k);
void func_00150F80(Chara *o);
void func_0015FB70(Chara *o, int k);
void func_00166C40(Chara *o);

/* ---- functions ---- */

/* the trail of blade r: start it (on, none yet), or let it run out / free it */
//@ func_00167600 0x167600
static void func_00167600(Chara *o, T167Rec *r, int on, f32 f)
{
    T167Trail *t = r->f68;
    u8 live;    /* a u8 flag: the compare as a value (slt), not a branch (blez) */

    if (on && t == NULL) {
        func_0016E910(r, o);
        r->b60_2 = 0;
    } else if (!on) {
        if (t != NULL) {
            if ((live = t->fA > 0)) {
                t->f10 = 0;
            } else {
                func_002111B0(t);
                r->f68 = NULL;
            }
        }
    } else if (t != NULL && t->f10 == 0) {
        func_002111B0(t);
        r->f68 = NULL;
    }
}

/* func_001676C0: NON-MATCHING (95.5% (registers of the last loop)), best attempt in nonmatching/tu_00167600/func_001676C0.c */
INCLUDE_ASM("asm/nonmatchings/tu_00167600", func_001676C0);

//@ func_00167930 0x167930
static int func_00167930(Chara *o, T167Fx *m, int n)
{
    QVec a;
    QVec b;
    T167Trail *t;

    if (o->f11C == 0) {
        return 0;
    }
    if (m == NULL) {
        return 0;
    }
    func_00211A80(&a, &b, o->f14E, n);
    t = func_00211090();
    m->f28 = t;
    if (t != NULL) {
        func_00211110(t, &a, &b, o->f14E);
        return 1;
    }
    return 0;
}

/* the trail of effect slot e: start it, let it run out (and follow the blade), or free it */
//@ func_001679C0 0x1679C0
static void func_001679C0(Chara *o, T167Fx *e, int n, int on, int spr)
{
    T167Trail *t = e->f28;
    u8 live;

    if (on && t == NULL) {
        func_00167930(o, e, n);
    } else if (!on) {
        if (t != NULL) {
            live = t->fA > 0;
            if (live) {
                t->f10 = 0;
                func_00211A80(&t->f20, &t->f30, o->f14E, n);
                if (spr) {
                    func_00211270(t, (void *)0x70000000, o->f184);
                }
            } else if (!live) {
                func_002111B0(t);
                e->f28 = NULL;
            }
        }
    } else if (t != NULL) {
        t->f10 = 1;
        func_00211A80(&t->f20, &t->f30, o->f14E, n);
        if (spr) {
            func_00211270(t, (void *)0x70000000, o->f184);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/tu_00167600", func_00167AD0);

INCLUDE_ASM("asm/nonmatchings/tu_00167600", func_00168AD0);

INCLUDE_ASM("asm/nonmatchings/tu_00167600", func_001692B0);

/* the matrix of part k of o's model */
//@ func_00169350 0x169350
void *func_00169350(Chara *o, u8 k)
{
    return func_0014FBE0((void *)o->f11C, k);
}

//@ func_00169370 0x169370
void *func_00169370(Chara *o, u8 k)
{
    return ((T167Mdl *)o->f11C)->f208[k].m;
}

//@ func_001693A0 0x1693A0
void func_001693A0(Chara *o)
{
    o->b19D_1 = 0;
    o->f148 = 0;
    o->f14A = 0;
    o->f140 = 0;
    o->f14C = 0x40;
    o->f120 = 0;
    o->b19F_7 = 0;
}

/* does o's hit on p go through (1), get blocked (2), or miss (0, a random roll against
   p's level squared / 8000 + its defence) */
//@ func_001693F0 0x1693F0
static int func_001693F0(Chara *o, Chara *p, T167Mot *m)
{
    T167Obj *e;
    T167Sub *q;
    u32 n;

    if (p == NULL) {
        return 0;
    }
    e = T167E(p);
    q = &e->f98;
    if (o->m.f30->f14 != NULL && (m->f2C & 0x80000000)) {
        return 2;
    }
    {
        int x = e->f68->f1A;    /* the square / 8000 in x first (in one expression e and q swap registers) */

        x = x * x / 8000;
        n = x + q->fF;
    }
    if (n == 0) {
        n = 1;
    }
    if (t167_rand() % 100 <= n) {
        return 1;
    }
    return 0;
}

//@ func_001694F0 0x1694F0
static int func_001694F0(Chara *o, T167Mot *m)
{
    Act *a;

    if (o == NULL) {
        return 5;
    }
    if (m->f1C & 0x400) {
        return 3;
    }
    a = o->m.f30;
    if (a->f1C & 0x8000000) {
        return 4;
    }
    if (m->f28 & 0x40000000) {
        return 1;
    }
    if (a->f18 & 0x8000000) {
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/tu_00167600", func_00169580);

/* the hit stun of o: count 0x157 down by the hit's weight and 0x194 by 5 k; when one runs
   out, end it (an effect at o) */
//@ func_001698B0 0x1698B0
static void func_001698B0(Chara *o, T167Mot *m, QVec *dir, s16 k)
{
    Atk *a = o->m.f30->f14;
    u8 n;       /* u8, and `-=` below (`o->f157 = o->f157 - n` masks n first) */
    int x;

    if (a != NULL ? a->f28 & 0x1C : 0) {
        n = 3;
    } else if (m->f28 & 1) {
        n = 2;
    } else {
        n = 1;
    }
    if (o->f157 > n) {
            o->f157 -= n;
        } else {
            o->f157 = 0;
        }
    if (CH_F194(o) > (s16)(k * 5)) {
            CH_F194(o) -= (s16)(k * 5);
        } else {
            CH_F194(o) = 0;
        }
    if (o->f157 == 0 || CH_F194(o) == 0) {
        o->f157 = 0;
        CH_F194(o) = 0;
        func_00152330(o);
        x = func_0016B230(o) ? 0x200 : 0;
        SPR(int, 0xD60) = 1;
        func_001CE7B0(6, &o->f90, dir, x);
    }
}

/* count o's timer 0x168 down by 5 k; at the end clear it and 0x18B */
//@ func_001699F0 0x1699F0
static void func_001699F0(Chara *o, s16 k)
{
    if (o->f168 > (s16)(k * 5)) {
        o->f168 -= (s16)(k * 5);
    } else {
        o->f168 = 0.0f;
    }
    if (o->f168 <= 0.0001f) {
        o->f168 = 0.0f;
        o->f18B = 0;
    }
}

/* func_00169A70: NON-MATCHING (97.3% (one address: &p->m)), best attempt in nonmatching/tu_00167600/func_00169A70.c */
INCLUDE_ASM("asm/nonmatchings/tu_00167600", func_00169A70);

INCLUDE_ASM("asm/nonmatchings/tu_00167600", func_00169C30);

INCLUDE_ASM("asm/nonmatchings/tu_00167600", func_0016A1A0);

/* func_0016A420: NON-MATCHING (64.9% (registers)), best attempt in nonmatching/tu_00167600/func_0016A420.c */
INCLUDE_ASM("asm/nonmatchings/tu_00167600", func_0016A420);

//@ func_0016A690 0x16A690
void func_0016A690(Chara *o)
{
    if (o->f14E < 2 && !o->b19C_1) {
        func_0016B370(o, 20.0f + (1.0f + (f32)(int)((T167GChara *)((GameState *)&D_004DEAB0)->chara)[((GameState *)&D_004DEAB0)->pl[o->f14E].chara].f28 / 49.0f));
    }
}

INCLUDE_ASM("asm/nonmatchings/tu_00167600", func_0016A740);

/* the blades of weapon w that are on (bit 1): func_0016A740 on each, the results or-ed */
//@ func_0016A820 0x16A820
int func_0016A820(T167Wpn *w, void *a, void *b)
{
    int r = 0;      /* r before i (else the loop registers swap) */
    int i;
    T167Rec *p;

    for (i = 0; i < 2; i++) {
        p = w->r50[i];
        if (p != NULL && p->b60_1) {
            r |= func_0016A740(a, p, b);
        }
    }
    for (i = 0; i < 2; i++) {
        p = w->r58[i];
        if (p != NULL && p->b60_1) {
            r |= func_0016A740(a, p, b);
        }
    }
    return r;
}

INCLUDE_ASM("asm/nonmatchings/tu_00167600", func_0016A910);

INCLUDE_ASM("asm/nonmatchings/tu_00167600", func_0016AA40);

INCLUDE_ASM("asm/nonmatchings/tu_00167600", func_0016ABA0);

/* release o's holder: hand the positions back and clear the link */
//@ func_0016AF20 0x16AF20
void func_0016AF20(Chara *o)
{
    Mov *mv = &o->m;
    Chara *p;

    vu0CopyVector(&o->m.fA0->fB0, &o->f90);
    vu0CopyVector(&mv->fA0->fA0, &o->f40);
    p = mv->fA0;
    mv->fA0 = NULL;
    p->m.fA4 = NULL;
    p->m.f95 = 0xFF;
    p->m.f96 = 0xFF;
}

/* o takes hold of p (kind k) */
//@ func_0016AF70 0x16AF70
void func_0016AF70(Chara *o, Chara *p, int k)
{
    Mov *mv = &o->m;

    func_00150F80(o);
    mv->fA8 = p;
    mv->f94 = k;
    p->m.fAC = o;
    func_0015FB70(o, 0x57);
    vu0CopyVector(&o->f40, &p->f40);
    vu0CopyVector(&o->f50, &p->f50);
    func_00166C40(o);
    func_001D5740(o, p);
    vu0CopyVector(&o->fB0, &o->f90);
    vu0CopyVector(&o->fA0, &o->f40);
}

//@ func_0016B030 0x16B030
Chara *func_0016B030(Chara *o)
{
    Chara *p = o->m.fA8;

    o->m.fA8 = NULL;
    p->m.fAC = NULL;
    return p;
}

/* the motion speed factor of o into *f; 1 when it is not 1.0 */
//@ func_0016B040 0x16B040
static int func_0016B040(Chara *o, f32 *f)
{
    Act *a = o->m.f30;

    if (a->f14 != NULL ? a->f14->f28 & 0x1000 : 0) {
        *f = 2.0f;
        return 1;
    }
    if (!(a->f18 & 0x8000000) && o->b19C_1) {
        if (o->f182 == 0) {
            *f = 1.5f;
        } else if (o->f182 == 1) {
            *f = 1.7f;
        } else {
            *f = 2.0f;
        }
        return 1;
    }
    *f = 1.0f;
    return 0;
}

//@ func_0016B100 0x16B100
static f32 func_0016B100(Chara *o)
{
    f32 r = *(f32 *)&D_004E5BE0.e[o->f178].data[0xA0];

    if (o->f168 > 0.0001f) {
        if (o->f18B == 0) {
            r += 30.0f;
        } else if (o->f18B > 0) {
            r += 50.0f;
        }
        if (func_0029DA60()) {
            r += 20.0f;
        }
    }
    return r;
}
