/* tu_0024DFE0: written from scratch in staging (batch 242). The file map's rows tu_0024DFE0
   (0x24DFE0-0x24E5C0) and tu_0024E5C0 (0x24E5C0-0x24E980) as one file (8 functions, no data
   of its own); boundary: docs/notes/batch242.md, "Unit boundary". The next function,
   0x24E980, is tu_0024EDC0.c's.

   Item effects of a character (the start functions are called from tu_00151020's
   func_0015AEF0 with the item record t):
   - func_0024E240 turns the character into another one: a random living character outside
     the reserve slots (func_0024DFE0) whose kind lies in one of the ranges func_0024E100 is
     given (the order of the three tries by the item's level bits), or, while it is already
     turned (b19C_7), back into D_00484350[f15B]; it sets b19E_2 and does the same for the
     three escorts (D_00484350[0x89 + 3 * side + i]);
   - func_0024E5C0 (tu_00151020's func_0015EE50, tu_0024A750's func_0024AAE0) turns it back
     into its own kind (the battle entry's record at +0x68) and clears b19E_2;
   - func_0024E7C0 (func_00154380): c->f187 / f18A by the level bits;
   - func_0024E820 / func_0024E940 / func_0024E970: aura type 0x14 + level, the status bit
     b19E_3, the time c->f192. */

#include "common.h"
#include "types.h"          /* Chara, D_00484350, D_004E5BE0 */
#include "macros.h"         /* SPR */
#include "tu_00258A10.h"    /* func_0025C020, func_0025C990, func_0025C9D0, func_0025CC50 */
#include "tu_002E9440.h"    /* func_002EB0E0 */
#include "tu_0015FB70.h"    /* func_0015FB70 */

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

int func_00164F30(Chara *c, int k);                /* tu_00164810 (returns 0 / 1; its T165Ch view) */
void func_00165450(Chara *c, int kind, u32 chara, u32 d, u32 e, u32 f, u32 g, u32 h);  /* tu_001652F0 (u32 params there; int kind = a caller's view: func_0024E240 loads it after the converted u8 arguments, batch 292) */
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

//@ func_0024E240 0x24e240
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
        u32 e = c->f156;
        u32 f = c->f154;
        u32 g = c->f14F;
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

//@ func_0024E5C0 0x24e5c0
int func_0024E5C0(Chara *c) {
    T24EChr *r;
    int back;
    u8 s15A;
    u8 s15B;
    f32 s160;
    f32 s164;
    u32 e;
    u32 f;
    u32 g;
    int i;
    e = c->f156;
    f = c->f154;
    g = c->f14F;
    r = ((T24EEnt *)&D_004E5BE0.e[c->f178])->f68;
    back = 0;
    if (c->b19C_7) {
        s15A = c->f15A;
        s160 = c->f160;
        s15B = c->f15B;
        s164 = c->f164;
        back = 1;
    } else {
        func_002EB0E0(c->f14E, 0x231);
    }
    func_00165A90(c);
    func_00165450(c, r->f06, r->f07, r->f09, e, f, g, 0);
    func_00164F30(c, 1);
    if (back) {
        c->b19C_7 = 1;
        c->f160 = s160;
        c->f164 = s164;
        c->f15A = s15A;
        c->f15B = s15B;
        func_0025C9D0(c, s15A);
    }
    c->b19E_2 = 0;
    func_0025C990(c);
    if (!c->b19C_7) {
        for (i = 0; i < 3; i++) {
            Chara *s = &D_00484350[c->f14E * 3 + 0x89 + i];
            if (s && s->b198_1) {
                func_0024E5C0(s);
                func_0015FB70(s, 0xF);
            }
        }
    }
    return 0xF;
}

//@ func_0024E7C0 0x24E7C0
void func_0024E7C0(Chara *c, T24EItem *t) {
    if (t->f2C & 0x20) {
        T24E_F187(c) = 60;
        c->f18A = 3;
    } else if (t->f2C & 0x10) {
        T24E_F187(c) = 90;
        c->f18A = 2;
    } else {
        T24E_F187(c) = 120;
        c->f18A = 1;
    }
}


//@ func_0024E820 0x24e820
void func_0024E820(Chara *c, T24EItem *t) {
    u32 b = D_005BD9C0[c->f14E];
    T24EBool on2 = T24E_TRUE;
    T24EBool on1 = on2;
    if (!(b & 0x100000) && !(b & 0x200000)) {
        on1 = T24E_FALSE;
    }
    if (!on1 && !(b & 0x400000)) {
        on2 = T24E_FALSE;
    }
    if (on2) {
        func_0025CC50(c);
    }
    if (t->f2C & 0x20) {
        c->f157 = 15;
        c->f194 = 600;
        func_0025C020(0x16, c);
    } else if (t->f2C & 0x10) {
        c->f157 = 10;
        c->f194 = 450;
        func_0025C020(0x15, c);
    } else {
        c->f157 = 5;
        c->f194 = 300;
        func_0025C020(0x14, c);
    }
}

//@ func_0024E940 0x24E940
void func_0024E940(Chara *c, T24EItem *t) {
    c->b19E_3 = 1;
    c->f15E = 600;
}

//@ func_0024E970 0x24E970
void func_0024E970(Chara *c, T24EItem *t) {
    T24E_F192(c) = 600;
}
