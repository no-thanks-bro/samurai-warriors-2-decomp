/* func_002DCC40 - NON-MATCHING (batch 254): best 99.1% (2 bad, orig 222 / compiled 222 insns)
 * from staging/tu_002DC670.c (its head copied above the function). Diff class: one value
 * copy - in the branch f14E >= 2 of the case "k && func_00277F50(c)" the original stores the
 * default kind as `andi a0, s0, 0xFF` (computed in the delay slot of the f14E test) and
 * `sb a0, 0x17E`, ours `sb s0` (no andi); everything else matches, including the s0 / s1
 * order (l = &e->f98 assigned before def) and the ternary `(def != 0) ? def : 4`.
 * Tried (5 runs + the full pragma sweep, all 99.1%): `def & 0xFF`, `(u8)(def & 0xFF)`,
 * `(int)def`, the else branch as an inline with a u8 / int kind parameter (also with the
 * rank in a local).
 * Untried: def as a second local (u8 copy) for the last branches, the whole k-branch as an
 * inline returning the kind.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/nonmatching/tu_002DC670/func_002DCC40.c --diff
 */
#include "common.h"
#include "types.h"          /* Chara, Act, QVec, D_004E5BE0, D_004E2F70, D_0039C4A8, D_0039C4F0 */
#include "macros.h"         /* SPR */
#include "vu0.h"
#include "MotionManager.h"  /* Eff, func_001776A0 */
#include "tu_00258A10.h"    /* func_0025CD50 */
#include "tu_002E9440.h"    /* func_002EB0E0 */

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

/* the attack record (types.h's Atk) as this file reads it */
typedef struct {
    u8 pad00[0x19];
    u8 f19;             /* 0x19 the reaction kind it causes (1..5; 6 = held) */
    u8 pad1A[2];
    u16 f1C;            /* 0x1C flags (0x200: the attacker's own reaction) */
    u8 pad1E[0xA];
    u32 f28;            /* 0x28 flags (0x4000 / 0x8000: the level from f14 / f15 below) */
} T2DEAtk;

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
extern const QVec D_0038EC20;           /* .rodata (0, 0, 1, 0) */

/* ---- other units ---- */
void func_0017A840(T2DEShake *p, int a);            /* MotionManager.c */
void func_001B3410(Eff *e, T2DE48 *a, QVec *b, QVec *c, Chara *o);  /* tu_001B2E80 */
void func_001536F0(Chara *o);                       /* tu_00151020.c */
void func_001FB4C0(T2DERay *r);                     /* StgTexture (asm) */
int func_00277F50(Chara *o);                        /* tu_00277F50 */
f32 func_002DBDE0(QVec *p, int k);                  /* tu_002DBD20: ground height */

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

/* a level of at least 1 */
static inline s16 t2de_lv1(u8 v) {
    return (v > 1) ? v : 1;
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
        c->f17E = def;
        if (c->f14E < 2) {
            if (k->f28 & 0x4000) {
                c->f17F = l->f14;
            } else if (k->f28 & 0x8000) {
                c->f17F = l->f15;
            } else {
                c->f17F = 0;
            }
        } else {
            c->f17E = def;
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

