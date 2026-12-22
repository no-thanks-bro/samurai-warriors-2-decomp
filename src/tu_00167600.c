/* tu_00167600: written from scratch in staging (batch 183), promoted in batch 184 with the
   functions still in asm as INCLUDE_ASM lines. The file map's row 0x167600-0x16B1C0 (30
   functions; .data 0x363010-0x363040 stays asm data - only func_00168AD0 uses it); boundary:
   docs/notes/batch185.md, "Unit boundary".

   Character motion helpers of MotionManager.c: the weapon trails (func_00167600), the part
   matrices of a character's model (func_00169350 / func_00169370 / func_001692B0), the grab
   link between two characters (func_0016AF20 / func_0016AF70 / func_0016B030) and the motion
   speed factor (func_0016B040), the hit tests (func_00169580 block, func_00169A70 hit,
   func_0016ABA0 immune, func_0016A740 / func_0016A910 / func_0016AA40 the body tests) and the
   pick-up rolls (func_001693F0, func_0016A1A0, func_0016A420), and a hit's outcome
   (func_00169C30). All 30 in C (func_00168AD0 last, batch 313). */

#include "common.h"
#include "types.h"          /* Chara, Mov, Act, Atk, QVec */
#include "vu0.h"            /* vu0CopyVector, vu0ApplyMatrix, vu0Distance2XZ ... */
#include "macros.h"         /* SPR */
#include "effect.h"         /* func_001CE7B0 */
#include "tu_001D5740.h"    /* func_001D5740 */
#include "tu_00250FD0.h"    /* func_002513E0 */
#include "tu_0015FB70.h"    /* func_0015FB70 */
#include "tu_001652F0.h"    /* func_00166C40 */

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
    u8 pad00[0x20];
    QVec cur[2];        /* 0x20 base / tip (WpRec.cur) */
    QVec old[2];        /* 0x40 the previous frame's (WpRec.old) */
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

/* the effect slot of func_00167930 / func_001679C0 (its trail at 0x28; Chara + 0x450, ten of
   0x30 - func_00167AD0) */
typedef struct {
    QVec f00;           /* 0x00 the point (part D_00363010[k] of the model) */
    QVec f10;           /* 0x10 the previous frame's */
    u8 pad20[4];
    s8 b24_0 : 1;       /* 0x24 on */
    u8 pad25[3];
    T167Trail *f28;     /* 0x28 */
    u8 pad2C[4];
} T167Fx;

/* a weapon (Weapon.c Wp, 0x70): the blade records at 0x50 and 0x58; Chara + 0x290, four */
typedef struct {
    u8 pad00[0x44];
    void *f44;          /* 0x44 model instance (Wp.mdl) */
    u8 f48;             /* 0x48 weapon kind */
    u8 f49;             /* 0x49 the bone of the holder it hangs on */
    u8 pad4A[2];
    s8 b4C_0 : 1;       /* 0x4C set up */
    s8 b4C_1 : 1;       /*      lit (the blades' b60_1) */
    s8 b4C_2 : 1;       /*      f44 is a ModelInst2 */
    s8 b4C_3 : 1;       /*      two blades (r50[1]) */
    s8 b4C_4 : 1;       /*      no blades */
    s8 b4C_5 : 1;
    s8 b4C_6 : 1;
    s8 b4C_7 : 1;
    s8 b4D_0 : 1;       /* 0x4D trail */
    u8 pad4E[2];
    T167Rec *r50[2];    /* 0x50 */
    T167Rec *r58[2];    /* 0x58 */
    void *f60;          /* 0x60 animation of f44 */
    f32 f64;            /* 0x64 its time */
    f32 f68;            /* 0x68 */
    u8 pad6C[4];
} T167Wpn;

/* Chara's weapon slots and effect slots (func_00167AD0, a view: Chara has a pad there) */
typedef struct {
    u8 pad000[0x290];
    T167Wpn w[4];       /* 0x290 */
    T167Fx fx[10];      /* 0x450 */
} T167ChW;
#define T167W(o) (((T167ChW *)(o))->w)
#define T167FX(o) (((T167ChW *)(o))->fx)

/* the model instance of a character (model.h ModelInst2, 0x220) as func_00167AD0 sets it */
typedef struct {
    u8 pad000[0x1A0];
    QVec m1A0[4];       /* 0x1A0 */
    u8 pad1E0[0x1C];
    int f1FC;           /* 0x1FC the holder's model instance */
    u8 pad200;
    u8 f201;            /* 0x201 its bone */
    u8 pad202[0xA];
    s8 b20C_0 : 1;      /* 0x20C */
    s8 b20C_1 : 1;
    s8 b20C_2 : 1;
    s8 b20C_3 : 1;
    s8 b20C_4 : 1;
    u8 pad20D[7];
    f32 f214;           /* 0x214 */
} T167Inst;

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
    u8 pad12;
    u8 f13;             /* 0xAB guard level */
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
    u8 pad86[0x8A - 0x86];
    s16 f8A;            /* 0x8A attack */
    s16 f8C;            /* 0x8C defence */
    u8 pad8E[0x98 - 0x8E];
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

/* the side of a unit block record (ItemModel.c ImSide: an enum, so `pl = 0` is not folded into
   the pl[] address) */
enum T167Side { T167_P0, T167_P1, T167_P2 };

/* an item-count byte of GameChara.fC5[]: set and bit 7 clear (ItemModel.c im_on) */
static inline int t167_on(u8 x) {
    return x == 0 ? 0 : (x & 0x80) == 0;
}

extern u8 D_0037A30F[];     /* .rodata of another unit (ItemModel.c's declaration) */

/* c holds someone (grab link) and its grab slot is set */
static inline int t167_held(Chara *c) {
    return c->m.fA4 != NULL ? c->m.f95 < 0xFF : 0;
}

/* |x| through the EE abs.s (tu_00151020.c / MotionManager.c fabsf_ee) */
static inline f32 t167_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* ---- functions of other units ---- */

int func_0016E910(T167Rec *r, int side, f32 f);  /* tu_0016E910 (its T16ERec view; f widens the trail): side = Chara.f14E, for func_00211110; keeps its view: the definition (tu_0016E910) has (T16ERec *r, u8 side, f32 f); with it func_00167600 falls to 73.9% (batch 261) */
void func_002111B0(T167Trail *t);               /* tu_00210B60 */
void func_00211A80(QVec *a, QVec *b, u8 k, int n);  /* tu_00211A80 */
T167Trail *func_00211090(void);
void func_00211110(T167Trail *t, QVec *a, QVec *b, u8 k);
void func_00211270(T167Trail *t, void *p, u8 k);
void func_0016DAE0(T167Rec *r, f32 f);              /* Weapon.c */
void func_00352BB0(int side, int k);                /* tu_00352680 */
int func_0016C7B0(QVec *q, QVec *pos, QVec *out, f32 v, f32 h);    /* Weapon.c */
int func_0029DA60(void);
int func_00152330(Chara *o);
void func_001D8900(int i, int n);
void func_00155610(Chara *o, Chara *p, T167Mot *m, int v);
void *func_0014FBE0(void *mdl, u8 k);
void func_00150F80(Chara *o);                   /* tu_0014FF00 (model.h has the same; this file does not include it:
                                                   func_00168AD0 declares func_0014FD40(void *)) */
int func_001C5EC0(u8 k);
int func_0029D4D0(Chara *o);
int func_0029D760(Chara *o, T167Mot *m);
int func_00152DA0(Chara *o, Chara *p, T167Mot *m);                  /* tu_00151020.c (Atk *) */
void func_00152080(Chara *o, int f);                                /* tu_00151020.c */
void func_00153420(Chara *o, Chara *p);                             /* tu_00151020.c */
int func_001D7820(Chara *o, Chara *p, T167Mot *m, QVec *v);         /* tu_001D5740.c (struct Atk *) */
void func_001536D0(Chara *o);                                       /* tu_00151020.c */
int func_00152AA0(Chara *o, Chara *p, T167Mot *m);                  /* tu_00151020.c (Atk *) */
void func_00153650(Chara *o, QVec *v);                              /* tu_00151020.c (Vec *) */
int func_00152B30(Chara *o, Chara *p, T167Mot *m, QVec *v, int *k); /* tu_00151020.c */
int func_001D34B0(Chara *o, Chara *p, T167Mot *m, QVec *pos);       /* tu_001D34B0 */
int func_00153770(Chara *o, void *b, T167Mot *m, QVec *v, int k, int keep_dir, int no_act); /* tu_00151020.c */
void func_0016BD30(Chara *o, int pad, int a, int b, int c);         /* tu_0016BB80.c */
int func_001D37B0(Chara *o, Chara *p, T167Mot *m, QVec *d, QVec *pos, int f, int g, int h, int i, int j); /* (tu_001D34B0.c) */
int func_00154380(Chara *o, Chara *p, T167Mot *m, QVec *pos, QVec *d, s16 k, int r); /* tu_00151020 (its view of m: HitPrm) */
Chara *func_0016B030(Chara *o);
/* func_00167AD0's callees */
void func_0014D760(void *p, u8 flag);                               /* tu_00147B30.c (T147Inst2 *, int flag): u8 loads a1 before a0 */
void func_0014D780(void *p);                                        /* tu_00147B30.c */
void func_0014DA90(void *p);                                        /* tu_00147B30.c */
void func_0014DD70(void *p, void *a, f32 t);                        /* tu_00147B30.c (T147Anm *) */
void func_0014E750(void *p);                                        /* tu_00147B30.c */
void func_0016DCC0(T167Wpn *w, void *m, int b, int upd, int upd2, f32 p, f32 q);   /* Weapon.c (Wp *) */
void func_0016F120(T167Wpn *w, int on, void *a, void *b, int c);    /* tu_0016E9E0.c */
void func_0016F540(T167Wpn *w, int on, void *a, void *b);           /* tu_0016E9E0.c */
int func_00211A50(void);                                            /* tu_00210B60.c */
extern int D_00363010[12];  /* .data of this unit (asm): the model part of each effect slot */

/* this unit, defined below */
void *func_00169350(Chara *o, u8 k);
static int func_0016B040(Chara *o, f32 *f);
static f32 func_0016B100(Chara *o);


/* ---- functions ---- */

/* the trail of blade r: start it (on, none yet), or let it run out / free it */
//@ func_00167600 0x167600
static void func_00167600(int side, T167Rec *r, int on, f32 f)
{
    T167Trail *t = r->f68;
    u8 live;    /* a u8 flag: the compare as a value (slt), not a branch (blez) */

    if (on && t == NULL) {
        func_0016E910(r, side, f);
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

/* the trails of weapon w's blades. The tests read the blade into p (batch 185): p's first web
   must come before the first loop's counter i, so that the last loop's reuses of both are
   numbered p first - the counter i then gets the lowest s-register (guide §6 "Register
   numbering"); with the w->r50[1] test written without p the last loop's counter and blade
   swap (94.2%) */
//@ func_001676C0 0x1676C0
static int func_001676C0(int side, T167Wpn *w, int on, int on2, f32 f, int follow, u16 mask)
{
    int r = 0;
    u32 i;
    T167Rec *p;

    if ((u32)(w->f48 - 0x6C) <= 3 || (u32)(w->f48 - 0x3C) <= 3) {
        p = w->r58[1];
        if (p != NULL && p->b60_0) {
            func_00167600(side, p, on, f);
            r = 1;
        }
    } else {
        p = w->r50[1];
        if (p != NULL && p->b60_0) {
            for (i = 0; i < 2; i++) {
                p = w->r50[i];
                if (p != NULL && p->b60_0) {
                    func_00167600(side, p, on && (mask & (1 << i)), f);
                    r = 1;
                }
            }
        } else {
            p = w->r50[0];
            if (p != NULL && p->b60_0) {
                func_00167600(side, p, on && on2, f);
                r = 1;
                if (follow && p->f68 != NULL) {
                    func_0016DAE0(p, w->f68);
                }
            }
        }
        if (!((u32)(w->f48 - 0x30) <= 7) && !((u32)(w->f48 - 0x14) <= 7)) {
            for (i = 0; i < 2; i++) {
                p = w->r58[i];
                if (p != NULL && p->b60_0) {
                    func_00167600(side, p, on && on2, f);
                    r = 1;
                    if (follow && p->f68 != NULL) {
                        func_0016DAE0(p, w->f68);
                    }
                }
            }
        }
    }
    return r;
}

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

/* the hit of t is active at frame f (tu_00151020.c act_in) */
static inline int t167_act_in(Atk *t, f32 f) {
    if (t && (int)t->f05 <= f && !((int)t->f06 < f)) {
        return 1;
    }
    return 0;
}

/* kinds 0x30..0x37 / 0x14..0x1B, as compares */
static inline int t167_k30(int k) {
    if (k == 0x30 || k == 0x31 || k == 0x32 || k == 0x33 || k == 0x34 || k == 0x35 || k == 0x36 || k == 0x37) {
        return 1;
    }
    return 0;
}
static inline int t167_k14(int k) {
    if (k == 0x14 || k == 0x15 || k == 0x16 || k == 0x17 || k == 0x18 || k == 0x19 || k == 0x1A || k == 0x1B) {
        return 1;
    }
    return 0;
}

/* o's model is drawn (not hidden by the side / frame parity) */
static inline int t167_show(Chara *o) {
    int fr;

    if (o->f118 == 0x3C) {
        return 1;
    }
    fr = D_0039C4C8;
    if (o->f14E % 2 == (fr & 1) && o->f181 > 1 && (o->m.f30->f18 & 0x20101)) {
        return 0;
    }
    return 1;
}

/* o's model instance is shown (its f214) */
static inline int t167_mdl_on(Chara *o) {
    if (o->f11C != 0 && ((T167Inst *)o->f11C)->f214 > 0.0f) {
        return 1;
    }
    return 0;
}

/* the model instance's link to the holder's model (its bone b) */
static inline void t167_link(T167Inst *p, int h, u8 b) {
    p->f1FC = h;
    p->f201 = b;
}

/* the attack a leaves blade trails */
static inline int t167_atk_on(Atk *a) {
    return a != NULL && (a->f2C & 0x2000000);
}

/* light weapon w's blades (b4C_5 / b4C_6 when they were not lit) */
#define T167_LIT(w) \
    if (!(w)->b4C_1) { \
        (w)->b4C_5 = 1; \
        (w)->b4C_6 = 1; \
    } \
    (w)->b4C_1 = 1

#pragma push
#pragma opt_propagation off
/* a character's per-frame matrix update: its matrix (following the grab link) and the model
   instance's, then for kinds < 0x3C the two weapon slots, the ten effect points and the trails */
//@ func_00167AD0 0x167ad0
void func_00167AD0(Chara *o)
{
    f32 fac;
    QVec v;
    QVec mat[4];
    int on0;
    void *mi;
    int i;
    T167Wpn *w;
    int on1;
    T167Fx *e;
    int on;
    Mov *m;
    Atk *atk;
    f32 spd;
    int ka;
    int kb;
    int kc;
    void *mj;
    int up;
    int act;
    int hit;
    int part;
    T167ChW *cw;

    m = &o->m;
    atk = m->f30->f14;
    if (o->m.f30->f18 & 0x8000000) {
        vu0CopyVector(&o->f40, &m->fA8->f40);
        vu0CopyVector(&o->f50, &m->fA8->f50);
    } else if (t167_held(o)) {
        vu0ApplyMatrix(&o->f40, func_00169350(m->fA4, m->f95), (QVec *)0x70000030);
        vu0DivVector(&o->f40, &o->f40, o->f40.w);
        vu0CopyVector(&o->f50, &m->fA4->f50);
    }
    if (!o->b19C_7 && (o->f1BA <= 3u || o->f118 >= 0x3C)) {
        vu0Micro50(o, &o->f50, &o->f40);
    } else {
        vu0Micro50(o, &o->f50, &o->f40);
        vu0UnitMatrix(mat);
        mat[0].x = o->f60.x;
        mat[1].y = o->f60.y;
        mat[2].z = o->f60.z;
        vu0MulMatrix(o, o, mat);
    }
    if (o->m.f30->f18 & 0x8000000) {
        vu0UnitMatrix(((T167Inst *)o->f11C)->m1A0);
        t167_link((T167Inst *)o->f11C, m->fA8->f11C, m->f94);
    } else if (t167_held(o)) {
        vu0UnitMatrix(((T167Inst *)o->f11C)->m1A0);
        t167_link((T167Inst *)o->f11C, m->fA4->f11C, m->f95);
    } else {
        vu0CopyMatrix(((T167Inst *)o->f11C)->m1A0, o);
        t167_link((T167Inst *)o->f11C, 0, 0);
    }
    ((T167Inst *)o->f11C)->b20C_4 = o->b19C_0;
    if (t167_show(o)) {
        func_0014D760((void *)o->f11C, o->f155);
    } else {
        func_0014D780((void *)o->f11C);
    }
    if (o->f118 < 0x3C) {
        spd = func_0016B100(o);
        w = T167W(o);
        if (o->f148 & 1) {
            on0 = 1;
        } else {
            on0 = 0;
        }
        if (o->f148 & 2) {
            on1 = 1;
        } else {
            on1 = 0;
        }
        for (i = 0; i < 2; i++, w++) {
            if (w->b4C_0) {
                if (w->b4C_2 && (mi = w->f44) != NULL) {
                    func_0014DD70(mi, w->f60, w->f64);
                    if (t167_mdl_on(o)) {
                        func_0014E750(mi);
                    }
                    func_0014DA90(mi);
                    func_0014D760(mi, 3);
                }
                if (!w->b4C_4) {
                    if (w->b4C_3) {
                        if (!w->b4C_1 && (on0 | on1)) {
                            w->b4C_5 = 1;
                            w->b4C_6 = 1;
                        }
                        w->b4C_1 = on0 | on1;
                        w->r50[0]->b60_1 = on0;
                        for (ka = 0; ka < 2; ka++) {
                            if (w->r58[ka] != NULL) {
                                w->r58[ka]->b60_1 = on0;
                            }
                        }
                        w->r50[1]->b60_1 = on1;
                    } else if (o->f148 & (1 << i)) {
                        T167_LIT(w);
                        w->r50[0]->b60_1 = 1;
                        for (kb = 0; kb < 2; kb++) {
                            if (w->r58[kb] != NULL) {
                                w->r58[kb]->b60_1 = 1;
                            }
                        }
                    } else {
                        w->b4C_1 = 0;
                        w->r50[0]->b60_1 = 0;
                        for (kc = 0; kc < 2; kc++) {
                            if (w->r58[kc] != NULL) {
                                w->r58[kc]->b60_1 = 0;
                            }
                        }
                    }
                    if (func_0016B040(o, &fac)) {
                        up = o->m.f30->f14 != NULL;
                        func_0016DCC0(w, func_0014FBE0((void *)o->f11C, w->f49), o->f184, o->b19C_0, up, fac, spd);
                    } else {
                        f32 one;    /* its own local, set after the call: loaded before o->b19C_0 */
                        void *mt;

                        up = o->m.f30->f14 != NULL;
                        mt = func_0014FBE0((void *)o->f11C, w->f49);
                        one = 1.0f;
                        func_0016DCC0(w, mt, o->f184, o->b19C_0, up, one, spd);
                    }
                }
                if (t167_k30(w->f48)) {
                    act = t167_act_in(o->m.f30->f14, o->m.f3C);
                    if (act && (on0 || on1) && (o->m.f30->f1C & 0x2000)) {
                        T167_LIT(w);
                        mj = func_00169350(o, 0x12);
                        func_0016F120(w, 1, mj, func_00169350(o, 0x14), 1);
                    } else if (act && (o->m.f30->f1C & 0x1000)) {
                        T167_LIT(w);
                        mj = func_00169350(o, 0x13);
                        func_0016F120(w, 1, mj, func_00169350(o, 0x15), 0);
                    } else {
                        func_0016F120(w, 0, NULL, NULL, 1);
                    }
                }
                /* &T167W(o)[i], in two steps for the operand order of the sum */
                part = i * 0x70;
                part += (int)o;
                if (t167_k14(((T167ChW *)part)->w[0].f48)) {
                    if (t167_act_in(o->m.f30->f14, o->m.f3C) && on1 && (o->m.f30->f1C & 0x3000)) {
                        T167_LIT(w);
                        mj = func_00169350(o, 0x15);
                        func_0016F540(&T167W(o)[i], 1, mj, func_00169350(o, 0x14));
                    } else {
                        func_0016F540(w, 0, NULL, NULL);
                    }
                }
                /* removed late by the compiler: this loop's code then counts as straight code (the
                   registers, no padding before its labels) */
                if (0) {
                    func_0014E750(w->f44);
                }
            }
        }
        e = T167FX(o);
        for (i = 2; i < 12; i++, e++) {
            if (o->f148 & (1 << i)) {
                part = D_00363010[i];
                vu0CopyVector(&e->f10, &e->f00);
                vu0ApplyMatrix(&v, func_00169350(o, part), (QVec *)0x70000030);
                vu0DivVector(&e->f00, &v, v.w);
                if (!e->b24_0) {
                    vu0CopyVector(&e->f10, &e->f00);
                }
                e->b24_0 = 1;
            } else {
                e->b24_0 = 0;
            }
        }
        if ((o->f181 == 0 || o->b19E_5) && (o->f14E < 2 || func_00211A50() || o->b19E_5)) {
            on = 0;
            if (t167_atk_on(atk) && m->f3C <= (int)atk->f06) {
                on = 1;
            }
            for (i = 0; i < 2; i++) {
                if (T167W(o)[i].b4C_0 && !T167W(o)[i].b4C_4) {
                    hit = atk != NULL ? atk->f12 & (1 << i) : 0;
                    part = atk != NULL ? atk->f12 : 0;
                    cw = (T167ChW *)((u8 *)o + i * 0x70);
                    up = m->f3C <= 1.0f;
                    func_001676C0(o->f14E, cw->w, on, hit, spd, up, part);
                }
            }
            for (i = 0; i < 10; i++) {
                hit = atk != NULL ? atk->f12 & (1 << (i + 2)) : 0;
                if (!on) {
                    hit = 0;
                }
                func_001679C0(o, &T167FX(o)[i], (u8)i, T167FX(o)[i].b24_0 && hit, o->b19C_0);
            }
            for (i = 0; i < 2; i++) {
                T167W(o)[i].b4D_0 = o->b19E_5;
            }
        }
    }
    o->b19C_0 = 0;
}
#pragma pop

typedef struct { u8 pad00[0x2F]; u8 f2F; } T8M1E8;
typedef struct { u8 pad000[0x1E8]; T8M1E8 *f1E8; } T8Mi;

extern Chara *D_004C3F70[];   /* .bss (tu_00161620's records; not gp-relative) */
extern Chara *D_004C3F74[];
extern u32 D_005BD9C0[];    /* .bss, per side (tu_00151020.c) */
extern int D_0039C4A8;      /* .sbss */
extern QVec D_00484300;     /* .bss (types.h) */

void func_0025C5E0(u8 ch, u8 v);                     /* tu_00258A10.c */
void func_002AF950(Chara *o);                        /* tu_002AF810.c (T2AFChr *) */
void func_0014F4B0(void *m, u8 a);                   /* tu_00147B30.c (T147Inst2 *) */
void func_0016F0D0(void *w, u8 a);                   /* tu_0016E9E0.c (T16EWpn *) */
void func_0016F330(void *w, void *a, void *b, void *c);  /* tu_0016E9E0.c */
void func_0016F6D0(void *w, void *a, void *b);       /* tu_0016E9E0.c */
void func_0014FD40(void *m);                         /* tu_00147B30.c (T147Inst *) */
void func_002F3BC0(void *m);                         /* HorseModel.c (ModelInst **) */

#define T8_PKT SPR(u32 *, 0x158)
#define T8_PKT32(v) (*T8_PKT++ = (v))

/* side c is 2 or 3 */
static inline int t8_troop(u8 c)
{
    u32 k = c;
    int r = k >= 2;

    if (r) {
        r = k < 4;
    }
    return r;
}

/* the alpha before any dimming */
static inline u8 t8_alpha(Chara *o, u8 c)
{
    return c < 2 ? 0x80 : o->f14D;
}

/* Sets up a character's model draw: its alpha, the GS packets, the weapon slots and the closing
   packet */
//@ func_00168AD0 0x168ad0
void func_00168AD0(Chara *o, int k)
{
    int sh = 0;
    s8 boss;
    u8 c;
    int i;
    u8 a;
    int n;
    int fl;
    u32 *q;
    u64 *g;
    f32 f;
    f32 h;
    u8 nb;

    boss = o->b19C_7;
    if (boss && o->f15A == 3) {
        sh = 1;
    }
    if (o->b19D_3) {
        return;
    }
    c = o->f14E;
    a = t8_alpha(o, c);
    if (k) {
        if (!(c < 2) && o->b198_3 && !(c < 2) && !t8_troop(c)) {
            a = 0;
        }
        if (boss) {
            a = 0;
        }
    } else if (D_0039C4A8 != 0) {
        Chara *e0 = D_004C3F70[0];
        Chara *e1 = D_004C3F74[0];
        if (o != e0 && o != e1) {
            int sp = o->f118 == 0x3C;
            if (!sp || (e0 != o->m.fAC && e1 != o->m.fAC)) {
                if (o->b198_3) {
                    u8 v = sp ? 0x40 : 0x20;
                    if (v < a) {
                        a = v;
                    }
                } else if (o->b19F_2) {
                    f = 1.0f - (u32)D_0039C4A8 / 120.0f;
                    if (f < 0.75f) {
                        h = 0.0f;
                    } else {
                        f = (f - 0.75f) / 0.25f;
                        f = 1.0f > f ? f : 1.0f;
                        h = 0.0f > f ? 0.0f : f;
                    }
                    a = (u8)(a * h);
                }
            }
        }
    } else if (o->b198_3) {
        if (c < 2) {
            a = 0;
        } else if (a > 0x20) {
            a = 0x20;
        }
    }
    if (k) {
        if (D_005BD9C0[(u8)c] & 0x3E640) {
            func_0025C5E0(c, a);
        }
        if (!(a & 0xFF) || o->f14E < 2) {
            func_001CF6C0(o->f14E);
        }
    }
    func_002AF950(o);
    n = sh ? 2 : 1;
    q = T8_PKT;
    q[0] = (n + 1) | 0x10000000;
    q[1] = 0;
    T8_PKT = q + 2;
    T8_PKT32(0);
    T8_PKT32((n + 1) | 0x50000000);
    g = (u64 *)T8_PKT;
    *g++ = (u64)(u32)n | 0x1000000000008000;
    *g++ = 0xE;
    if (a < 0x80) {
        *g++ = 0x5001B;
    } else {
        *g++ = (u64)((T8Mi *)o->f11C)->f1E8->f2F << 4 | 0x5000B;
    }
    *g++ = 0x47;
    if (sh) {
        if (o->f186 < 0x80) {
            *g++ = 0x44;
        } else {
            *g++ = 0x48;
        }
        *g++ = 0x42;
    }
    T8_PKT = (u32 *)g;
    nb = o->f186;
    f = (f32)nb;
    q = T8_PKT;
    *q++ = 0x10000001;
    *q++ = 0;
    T8_PKT = q;
    T8_PKT32(0);
    T8_PKT32(0x6C010001);
    D_00484300.w = (f32)nb;
    vu0FTOI4Vector(T8_PKT, &D_00484300);
    T8_PKT += 4;
    func_0014F4B0((void *)o->f11C, a);
    for (i = 0; i < 4; i++) {
        if (!(o->m.f30->f1C & (1 << (i + 0x15))) && T167W(o)[i].b4C_0) {
            func_0016F0D0(&T167W(o)[i], a);
            if (T167_IN(T167W(o)[i].f48, 0x30, 8)) {
                fl = o->m.f30->f1C;
                if (fl & 0x2000) {
                    func_0016F330(&T167W(o)[i], func_00169350(o, 0x12), func_00169350(o, 0x15), func_00169350(o, 0x14));
                } else if (fl & 0x1000) {
                    func_0016F330(&T167W(o)[i], func_00169350(o, 0x13), func_00169350(o, 0x15), func_00169350(o, 0x14));
                }
            }
            if (T167_IN(T167W(o)[i].f48, 0x14, 8) && (o->m.f30->f1C & 0x3000)) {
                func_0016F6D0(&T167W(o)[i], func_00169350(o, 0x15), func_00169350(o, 0x14));
            }
        }
    }
    if (*(void **)o->pad134 != NULL) {
        func_0014FD40(*(void **)o->pad134);
    }
    if (o->f118 == 0x3C && o->f180 < 0x10) {
        func_002F3BC0(o->pad1A0);
    }
    if (sh) {
        q = T8_PKT;
        q[0] = 0x10000002;
        q[1] = 0;
        T8_PKT = q + 2;
        T8_PKT32(0);
        T8_PKT32(0x50000002);
        g = (u64 *)T8_PKT;
        g[0] = 0x1000000000008001;
        g[1] = 0xE;
        g[2] = 0x44;
        g[3] = 0x42;
        T8_PKT = (u32 *)(g + 4);
    }
    q = T8_PKT;
    q[0] = 0x10000000;
    q[1] = 0;
    T8_PKT = q + 2;
    T8_PKT32(0x13000000);
    T8_PKT32(0);
}

/* the origin of part k of o's model in world space (the matrix applied to (0, 0, 0, 1),
   divided by w). k is an int: the original masks it (andi) for func_0014FBE0's u8 */
//@ func_001692B0 0x1692B0
void func_001692B0(Chara *o, QVec *v, int k)
{
    void *m;

    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
    v->w = 1.0f;
    m = func_0014FBE0((void *)o->f11C, k);
    vu0ApplyMatrix(v, m, v);
    vu0ScaleVector(v, v, 1.0f / v->w);
}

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

/* does o block p's hit m (1) or take it (0)? The guard level, the action, the troops (a u8
   flag for the compare: it is a value, slt v0), then defence against attack. `p->f1BA > 4`
   (`>= 5` is computed as a value, slti v0) */
//@ func_00169580 0x169580
static int func_00169580(Chara *o, Chara *p, T167Mot *m)
{
    Mov *mv = &o->m;
    T167Obj *e;
    Act *a;
    s16 x;
    s16 y;

    if (p == NULL) {
        return 0;
    }
    if ((m->f28 & 0x20) && o->m.f30->f14 != NULL) {
        return 1;
    }
    if (p->m.f30->f1C & 0x20) {
        return 0;
    }
    e = T167E(o);
    if (e->f98.f13 >= 2 && (m->f28 & 0x20000000)) {
        return 1;
    }
    if (e->f98.f13 >= 3 && (o->m.f30->f14 != NULL ? o->m.f30->f14->f28 & 1 : 0) && !(m->f28 & 0x400001D)) {
        return 1;
    }
    if (mv->f30->f18 & 0x200000) {
        return 0;
    }
    if (m->f28 & 0x400001D) {
        return 0;
    }
    if (func_0029D760(o, m)) {
        return 1;
    }
    if (o->b19E_0) {
        T167Tr *t = &e->f80;
        u8 lo;
        
        if ((lo = t->f2 < MIN(t->f0 / 4, 50))) {
            return 1;
        }
    }
    a = mv->f30;
    if (a->f18 & 0x420) {
        return 0;
    }
    if (a->f1C & 0x4000000) {
        return 1;
    }
    x = (f32)e->f8C * e->f98.f4;
    y = (f32)T167E(p)->f8A * T167E(p)->f98.f0;
    if (o->f1BA < 5 && p->f1BA > 4) {
        if ((f32)x / (f32)y < 4.0f) {
            return 0;
        }
    } else if ((f32)x / (f32)y < 2.2f) {
        return 0;
    }
    return 1;
}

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
    if (o->f194 > (s16)(k * 5)) {
            o->f194 -= (s16)(k * 5);
        } else {
            o->f194 = 0;
        }
    if (o->f157 == 0 || o->f194 == 0) {
        o->f157 = 0;
        o->f194 = 0;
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

/* o is hit by p: mark the part p hit, link o to its attacker, and start the grab of p when p
   is in a grab action (0x87..0x8A) and free. mv is reused for &p->m (batch 185: a pointer
   local of its own or the plain p->m.fA0 keep the offset in the displacement, 97.3%) */
//@ func_00169A70 0x169A70
void func_00169A70(Chara *o, Chara *p, T167Mot *m, int on, int v)
{
    Mov *mv = &o->m;
    Act *prev = p->m.f34;

    if (!(m->f28 & 0xC0000000) && p->f11C != 0) {
        o->f120 |= 1 << ((u8 *)p->f11C)[0x202];
    }
    if (((u8 *)p->f110)[0x1C] != 0x3A || (p->m.f30->f18 & 0x800)) {
        if (on) {
            mv->b9C_3 = 1;
            if (o->f14E < 2) {
                func_001D8900(o->f14E, 1);
            } else if (o->b19C_7) {
                func_001D8900(o->f15B, 1);
            }
        }
    }
    o->f144 = p;
    if (prev != NULL && (prev->f1C & 0x80000)) {
        func_00152330(o);
    }
    if (p != NULL && (m->f2C & 0x400) && !o->b19C_7) {
        mv = &p->m;
        if (p->m.f30->f00 >= 0x87 && p->m.f30->f00 < 0x8B && mv->fA0 == NULL && mv->fA4 == NULL && !p->b19C_7) {
            func_00155610(o, p, m, v);
        }
    }
}

/* p's hit on o (MotionManager.c's five hit handlers): the tests of tu_00151020.c in turn
   (guard, counter, block ...), else the damage (func_001D37B0) or the knock-down, the pad
   rumble of a player, and o's last attacker / hit sound class. Batch 187: the result's tests
   are an if chain (a switch compiles to a beq tree), the f157 / f194 test an int flag, the
   bytes passed on the stack ints read x first (the asm callee func_001694F0 between keeps
   a3 / t0: it is a static C function above) */
//@ func_00169C30 0x169c30
int func_00169C30(Chara *o, Chara *p, T167Mot *m, QVec *pos, s16 *out, int v)
{
    QVec d;
    int k;
    int r;
    int a;
    int b;
    int e;
    int t;
    s16 h;
    int c;
    int x;
    int y;
    int il;     /* the f157 / f194 test as an int flag (a value: sltu, then beqz) */

    *out = 0;
    r = 0;
    if (p != NULL) {
        vu0SubVector(&d, &p->f90, &o->f90);
    } else {
        vu0SubVector(&d, pos, &o->f90);
    }
    t = func_00152DA0(o, p, m);
    if (t == 1) {
        if (o->b19C_1) {
            func_00152080(o, 1);
            o->b19C_1 = 0;
        }
        func_00153420(o, p);
    } else if (t == 2) {
        func_00152330(p);
    } else if (t == 3) {
        func_00152330(o);
    } else if (t == 4) {
        func_00152330(p);
        func_00152330(o);
    } else {
        if (p != NULL && func_001D7820(o, p, m, &d)) {
            func_001536D0(o);
        } else if (func_00152AA0(o, p, m)) {
            func_00153650(o, &d);
        } else if (func_00152B30(o, p, m, &d, &k)) {
            h = func_001D34B0(o, p, m, pos);
            if (func_00153770(o, p, m, &d, h, k, 0)) {
                SPR(int, 0xD60) = 1;
                func_001CE920(5, &o->f90, NULL, 8, o->f14E);
            }
            if (o->f14E < 2) {
                c = ((GameState *)&D_004DEAB0)->pl[o->f14E].f42;
                func_0016BD30(o, c, 1, 0x80, 0xA);
                func_0016BD30(o, c, 0, 1, 0xA);
            }
        } else {
            a = func_001693F0(o, p, m);
            r = func_00169580(o, p, m);
            if (p != NULL) {
                if (m->f1C & 0x200) {
                    if (p->m.fA8 != NULL && p->m.fA8->f180 == 0xD) {
                        x = 1;
                        y = 1;
                    } else {
                        x = p->f17E;
                        y = p->f17F;
                    }
                } else {
                    x = p->f17E;
                    y = p->f17F;
                }
            } else {
                x = 0;
                y = 0;
            }
            b = func_001694F0(p, m);
            if ((il = o->f157 != 0 || o->f194 != 0)) {
                h = func_001D34B0(o, p, m, pos);
                func_00153770(o, p, m, &d, h, k, 1);
                o->b19D_1 = 0;
                o->m.f4C = 0.0f;
                SPR(int, 0xD60) = 1;
                func_001CE920(5, &o->f90, NULL, 8, o->f14E);
                func_001698B0(o, m, &d, h);
                *out = 0;
                r = 1;
            } else {
                *out = func_001D37B0(o, p, m, &d, pos, b, a, r, x, y);
            }
            if (o->f168 > 0.0001f) {
                func_001699F0(o, *out);
            }
            e = func_00154380(o, p, m, pos, &d, *out, r);
            o->pad17D++;
            if (e && o->m.fA8 != NULL) {
                func_001D59D0(o, func_0016B030(o), 1);
            }
            if (o->f14E < 2) {
                c = ((GameState *)&D_004DEAB0)->pl[o->f14E].f42;
                if (r) {
                    func_0016BD30(o, c, 1, 0, 0);
                } else {
                    func_0016BD30(o, c, 1, 0xA0, 0x14);
                }
                func_0016BD30(o, c, 0, 1, 0xF);
            }
            r = 1;
        }
    }
    o->f140 = (int)p;
    if (m->f28 & 0x80000000) {
        o->f14C = v;
    } else {
        o->f14C = 0x40;
    }
    return r;
}

/* o picks up a rice ball: life + 50 (times the owner's item factor, ItemModel.c's item 0),
   clamped to 0..max, the peak raised; the message; then o's 0x14C = v */
//@ func_0016A1A0 0x16A1A0
void func_0016A1A0(Chara *o, u8 v)
{
    T167Obj *e = T167E(o);
    T167Tr *t;
    enum T167Side pl;
    int ch;
    int lv;
    f32 fh;

    if (e->fB8 & 2) {
        o->f14C = v;
        return;
    }
    t = &e->f80;
    pl = T167_P2;
    ch = 0x1A;
    if (e->fB8 & 4) {
        pl = T167_P0;
        ch = ((GameState *)&D_004DEAB0)->pl[pl].chara;
    } else if (e->fB8 & 8) {
        pl = T167_P1;
        ch = ((GameState *)&D_004DEAB0)->pl[pl].chara;
    }
    fh = 1.0f;
    lv = 6;
    if (pl != T167_P2) {
        u8 x = ((GameState *)&D_004DEAB0)->chara[ch].fC5[0x1E];

        if (t167_on(x)) {
            fh += (f32)(u8)(x & ~0x80) / (f32)D_0037A30F[0];
            lv = (u8)(x & ~0x80) - 1;
        }
    }
    {
        s16 n = MIN((s16)(50.0f * fh) + t->f2, t->f0);

        t->f2 = MAX(MIN(t->f0, n), 0);
        if (t->f4 < t->f2) {
            t->f4 = t->f2;
        }
    }
    func_002513E0(o->f14E, 1, lv);
    o->f14C = v;
}

/* o picks up a random item: 10% troops + 50, 40% attack x2, 40% defence x2, 10% the third
   boost (600 frames each); then o's 0x14C = v. The record pointers t / q are taken before the
   roll and the troop maximum read into mx (batch 185: with t / q after the roll 64.9%, with
   t->f0 read twice the maximum and n swap registers, 92.2%) */
//@ func_0016A420 0x16A420
void func_0016A420(Chara *o, u8 v)
{
    T167Obj *e = T167E(o);
    T167Tr *t;
    T167Sub *q;
    u32 r;
    s16 mx;
    s16 n;

    if (e->fB8 & 2) {
        o->f14C = v;
        return;
    }
    t = &e->f80;
    q = &e->f98;
    r = t167_rand() % 100;
    if (r < 10) {
        mx = t->f0;
        n = t->f2 + 50;
        n = MIN(n, mx);
        t->f2 = MAX(MIN(mx, n), 0);
        if (t->f4 < t->f2) {
            t->f4 = t->f2;
        }
        func_002513E0(o->f14E, 1, 6);
    } else if (r < 50) {
        e->fBC |= 0x8000000;
        q->f0 = 2.0f;
        q->fC = 600;
        func_002513E0(o->f14E, 9, 6);
        if (o->f14E < 2) {
            func_00352BB0(o->f14E, 0);
        }
    } else if (r < 90) {
        e->fBC |= 0x10000000;
        q->f4 = 2.0f;
        q->fC = 600;
        func_002513E0(o->f14E, 0xB, 6);
        if (o->f14E < 2) {
            func_00352BB0(o->f14E, 1);
        }
    } else {
        e->fBC |= 0x20000000;
        q->f11 = 1;
        q->fC = 600;
        func_002513E0(o->f14E, 0xF, 6);
        if (o->f14E < 2) {
            func_00352BB0(o->f14E, 2);
        }
    }
    o->f14C = v;
}

//@ func_0016A690 0x16A690
void func_0016A690(Chara *o)
{
    if (o->f14E < 2 && !o->b19C_1) {
        func_0016B370(o, 20.0f + (1.0f + (f32)(int)((T167GChara *)((GameState *)&D_004DEAB0)->chara)[((GameState *)&D_004DEAB0)->pl[o->f14E].chara].f28 / 49.0f));
    }
}

/* does blade r's sweep (the quad of its last and current base / tip) hit o's body? out = the
   tip. pos declared before q (stack order); the last argument read into rad first (batch 185:
   as a plain argument its load came after the other one's, 98.1%) */
//@ func_0016A740 0x16A740
static int func_0016A740(Chara *o, T167Rec *r, QVec *out)
{
    QVec pos;
    QVec q[5];
    int hit;
    Chara *c;
    f32 rad;

    vu0CopyVector(&q[0], &r->old[0]);
    vu0CopyVector(&q[4], &r->old[0]);
    vu0CopyVector(&q[1], &r->old[1]);
    vu0CopyVector(&q[2], &r->cur[1]);
    vu0CopyVector(&q[3], &r->cur[0]);
    vu0CopyVector(&pos, &o->f90);
    c = o->f114;
    pos.y += c->f80.x;
    rad = c->f80.z;
    hit = func_0016C7B0(q, &pos, out, c->f80.y, rad);
    vu0SubVector(out, &r->cur[1], &r->cur[0]);
    vu0AddVector(out, out, &r->cur[0]);
    return hit;
}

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

/* is point p within r (xz) of o's body and within half its height + r (y)? out = the point
   on o's cylinder towards p, at p's height. s before h, and the height read into a block
   local (batch 185: `h = 0.5f * c->f80.y` swaps the registers of 0.5 and the height; `h =
   c->f80.y; h = 0.5f * h` swaps the mul.s operands); t167_fabs volatile (else the h + r sum is
   scheduled above the abs.s) */
//@ func_0016A910 0x16A910
int func_0016A910(Chara *o, QVec *p, QVec *out, f32 r)
{
    QVec d;
    Chara *c = o->f114;
    f32 h;
    f32 s;
    f32 len;

    s = r + c->f80.z;
    {
        f32 y = c->f80.y;

        h = 0.5f * y;
    }
    vu0CopyVector(&d, &o->f90);
    vu0SubVector(&d, p, &d);
    if (h + r > t167_fabs(d.y)) {
        len = vu0Distance2XZ(&d, (void *)0x700000C0);
        if (len < s * s) {
            len = vu0Sqrt(len);
            vu0DivVector(&d, &d, len);
            vu0ScaleVector(out, &d, c->f80.z);
            vu0AddVector(out, &o->f90, out);
            out->y = p->y;
            out->w = 1.0f;
            return 1;
        }
    }
    return 0;
}

/* func_0016A910 with its own height margin hr (when it differs from r by 10 or more) */
//@ func_0016AA40 0x16AA40
int func_0016AA40(Chara *o, QVec *p, void *unused, QVec *out, f32 r, f32 hr)
{
    QVec d;
    Chara *c;
    f32 h;
    f32 s;
    f32 len;

    if (10.0f > t167_fabs(r - hr)) {
        return func_0016A910(o, p, out, r);
    }
    c = o->f114;
    s = r + c->f80.z;
    {
        f32 y = c->f80.y;

        h = 0.5f * y;
    }
    vu0SubVector(&d, p, &o->f90);
    if (h + hr > t167_fabs(d.y)) {
        len = vu0Distance2XZ(&d, (void *)0x700000C0);
        if (len < s * s) {
            len = vu0Sqrt(len);
            vu0DivVector(&d, &d, len);
            vu0ScaleVector(out, &d, c->f80.z);
            vu0AddVector(out, &o->f90, out);
            out->y = p->y;
            out->w = 1.0f;
            return 1;
        }
    }
    return 0;
}

/* kind 0x3C..0x3F (as branches: the `||` returned as a value gave 93.2%) */
static inline int t167_boss(Chara *o) {
    if (o->f118 == 0x3C || T167_IN(o->f118, 0x3D, 3)) {
        return 1;
    }
    return 0;
}

/* is o immune to p's hit m (k = the hit's group)? Follows o's link 0x28C (recursively) */
//@ func_0016ABA0 0x16ABA0
int func_0016ABA0(Chara *o, Chara *p, T167Mot *m, int k)
{
    Mov *mv = &o->m;
    Act *a;

    if (o->b19C_1) {
        return 1;
    }
    if (o->f14E < 2 && (D_004E2F70[0] & 0x4000000)) {
        return 1;
    }
    if (o->b19C_7) {
        return 1;
    }
    if (o->b19D_3 && !(m->f2C & 2)) {
        return 1;
    }
    if (D_0039C4A8 != 0) {
        if (o->f14E < 2) {
            return 1;
        }
        if (t167_boss(o) && o->m.fAC != NULL && o->m.fAC->f14E < 2) {
            return 1;
        }
    }
    if (T167_IN(o->f118, 0x3D, 3) && (m->f2C & 0x400)) {
        return 1;
    }
    if (o->f13C & 0x40) {
        if (!func_001C5EC0(o->f110 != NULL ? ((u8 *)o->f110)[0x1C] : 0x3E)) {
            if (func_0029D4D0(o) || ((mv->f30->f1C & 0x400) && !(mv->f30->f18 & 0x20))) {
                return 1;
            }
        }
    }
    if (m->f28 & 0x80000000) {
        if (o->f14C == (u8)k) {
            return 1;
        }
    } else if (!(m->f28 & 0x40000000) && p != NULL) {
        if (p->b19C_7 && (m->f2C & 0x400)) {
            return 1;
        }
        if (o->f11C != 0 && (p->f120 & (1 << ((u8 *)o->f11C)[0x202]))) {
            return 1;
        }
    }
    if (mv->fA0 != NULL && t167_held(mv->fA0)) {
        return 1;
    }
    if (t167_held(o)) {
        return 1;
    }
    a = mv->f30;
    if ((a->f18 & 0x2000) && (!(a->f18 & 0x40) || !(m->f2C & 2))) {
        return 1;
    }
    if (o->m.fAC != NULL) {
        return o->m.fAC == p ? 1 : func_0016ABA0(o->m.fAC, p, m, k);
    }
    return o->f118 == 0x3C;
}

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
