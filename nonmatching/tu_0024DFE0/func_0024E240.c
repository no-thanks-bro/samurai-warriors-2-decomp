/* func_0024E240 - NON-MATCHING (batch 242): best 99.1% (4 bad of 222), standalone file (the same
 * after the promotion, batch 243); diff class: scheduling only - the original loads o->f118 ($a1) after the
 * masked character id ($a2, andi 0xFF) of t24e_id(o); MWCC here loads $a1 first.
 * This score needs func_00165450 declared (Chara *, int, u8, u8, u8, u8, u8, int); with the
 * real u32 prototype (tu_001652F0.c's definition, the one staging/tu_0024DFE0.c keeps for
 * func_0024E5C0's match) the best was 96.4% (8 bad: also andi vs daddu of e/f/g).
 * Tried (8 runs + the core pragma sweep, best of it 97.7% with dead_assignments off on the
 * u32 form): the order of the four saved loads (all 24 orders: s15A first fixes the f160
 * load), u8 / u32 / int for e, f, g and the prototype's kind / chara, the id and the kind as
 * locals, a cast on o->f118, a volatile read of o->f118.
 * Untried: e, f, g as u32 locals declared at the top after the other locals (func_0024E5C0
 * matched only so, with the u32 prototype).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/tu_0024DFE0/func_0024E240.c --diff
 */
#include "common.h"
#include "types.h"          /* Chara, D_00484350, D_004E5BE0 */
#include "macros.h"         /* SPR */
#include "tu_00258A10.h"    /* func_0025C020, func_0025C990, func_0025C9D0, func_0025CC50 */
#include "tu_002E9440.h"    /* func_002EB0E0 */

/* ---- types ---- */

/* the item record the start functions read (tu_00151020's func_0015AEF0 passes it) */
typedef struct {
    u8 pad00[0x2C];
    u32 f2C;            /* 0x2C flags (0x20 / 0x10: level) */
} T24EItem;

/* the motion set (Chara.f110; tu_00151020.c's MotSet): the character id at 0x1C */
typedef struct {
    u8 pad00[0x1C];
    u8 f1C;             /* 0x1C */
} T24EMot;

/* the character record of a battle entry (D_004E5BE0.e[k] + 0x68) */
typedef struct {
    u8 pad00[6];
    u8 f06;             /* 0x06 kind */
    u8 f07;             /* 0x07 character id */
    u8 pad08;
    u8 f09;             /* 0x09 */
} T24EChr;

/* a battle entry (types.h Obj4F5940) */
typedef struct {
    u8 pad00[0x68];
    T24EChr *f68;       /* 0x68 */
    u8 pad6C[0xC0 - 0x6C];
} T24EEnt;

/* a candidate of func_0024E100 (0x10) */
typedef struct {
    f32 f0;             /* 0x00 its kind */
    int f4;             /* 0x04 its index in D_00484350 */
    u8 pad08[8];
} T24ECand;

/* the unit's boolean: a test stored in it keeps its branches (func_0024E820) */
typedef enum { T24E_FALSE, T24E_TRUE } T24EBool;

/* Chara bytes past types.h's fields */
#define T24E_F187(c) (*(u8 *)((u8 *)(c) + 0x187))
#define T24E_F192(c) (*(s16 *)((u8 *)(c) + 0x192))

extern u32 D_005BD9C0[];            /* .bss [143] aura type bits per character (tu_00151020.c) */

/* ---- functions of other units ---- */

void func_0015FB70(Chara *o, int k);                /* tu_0015FB70 (asm) */
void func_00164F30(Chara *c, int k);                /* tu_00164C10 */
void func_00165450(Chara *c, int kind, u8 chara, u8 d, u8 e, u8 f, u8 g, int h);  /* tu_001652F0 (its definition has u32 params; this file's best score needs these) */
void func_00165A90(Chara *c);                       /* tu_001652F0 */
void func_0016B970(int i);                          /* tu_0016B970.c */

/* the character id of c's motion set (0x3E without one) */
inline u8 t24e_id(Chara *c) {
    return c->f110 ? ((T24EMot *)c->f110)->f1C : 0x3E;
}

inline u32 t24e_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* ---- functions ---- */

//@ func_0024DFE0 0x24dfe0
static int func_0024DFE0(Chara *c) {
    int k;
    u8 id;
    if (c->b19C_7) {
        return 1;
    }
    k = c->f118;
    if (k == 0x27 || k == 0x28 || k == 0x2F || (u32)(k - 0x39) < 7) {
        return 1;
    }
    id = t24e_id(c);
    if (id == 0x1C || id == 0x1D || id == 0x22 || id == 0x23 || id == 0x2E || id == 0x2F ||
        id == 0x1E || id == 0x1F || id == 0x2C || id == 0x2D || id == 0x33 ||
        (u32)(id - 0x36) < 4) {
        return 1;
    }
    return 0;
}

//@ func_0024E100 0x24E100
static Chara *func_0024E100(Chara *self, int a, int b, int c, int d) {
    T24ECand l[143];
    int n = 0;
    int i;
    T24ECand *p;
    int k;
    u32 j;
    p = l;
    for (i = 0; i < 143; i++) {
        Chara *o = &D_00484350[i];
        if (o->b198_1 && self != o && !func_0024DFE0(o)) {
            k = o->f118;
            if ((k >= a && k <= b) || (k >= c && k <= d)) {
                n++;
                p->f0 = k;
                p->f4 = o->f14E;
                p++;
            }
        }
    }
    if (n == 0) {
        return NULL;
    }
    j = n ? t24e_rand() % n : 0;
    return &D_00484350[l[j].f4];
}

//@ func_0024E240 0x24E240
void func_0024E240(Chara *c, T24EItem *t) {
    Chara *o;
    int back = 0;
    u8 s15A;
    u8 s15B;
    f32 s160;
    f32 s164;
    int i;
    if (c->b19C_7) {
        s15A = c->f15A;
        s15B = c->f15B;
        s160 = c->f160;
        s164 = c->f164;
        back = 1;
        o = &D_00484350[s15B];
    } else if (t->f2C & 0x20) {
        o = func_0024E100(c, 0, 0x1B, 0x40, 0x40);
        if (!o) {
            o = func_0024E100(c, 0x1C, 0x21, 0x2E, 0x38);
        }
        if (!o) {
            o = func_0024E100(c, 0x22, 0x32, 0x40, 0x40);
        }
    } else if (t->f2C & 0x10) {
        o = func_0024E100(c, 0x1C, 0x21, 0x2E, 0x38);
        if (!o) {
            o = func_0024E100(c, 0, 0x1B, 0x40, 0x40);
        }
        if (!o) {
            o = func_0024E100(c, 0x22, 0x32, 0x40, 0x40);
        }
    } else {
        o = func_0024E100(c, 0x22, 0x32, 0x40, 0x40);
        if (!o) {
            o = func_0024E100(c, 0, 0x1B, 0x40, 0x40);
        }
        if (!o) {
            o = func_0024E100(c, 0x1C, 0x21, 0x2E, 0x38);
        }
    }
    if (!o) {
        func_0015FB70(c, 0xF);
        return;
    }
    {
        u8 e = c->f156;
        u8 f = c->f154;
        u8 g = c->f14F;
        func_00165A90(c);
        func_00165450(c, o->f118, t24e_id(o), o->f158, e, f, g, 0);
    }
    func_00164F30(c, 1);
    if (back) {
        c->b19C_7 = 1;
        c->f160 = s160;
        c->f164 = s164;
        c->f15A = s15A;
        c->f15B = s15B;
        func_0025C9D0(c, s15A);
    }
    c->b19E_2 = 1;
    func_0015FB70(c, 0xF);
    func_0025C990(c);
    if (c->f14E < 2) {
        func_0016B970(c->f14E);
    }
    if (!c->b19C_7) {
        for (i = 0; i < 3; i++) {
            Chara *s = &D_00484350[c->f14E * 3 + 0x89 + i];
            if (s && s->b198_1) {
                func_0024E240(s, t);
            }
        }
    }
}
