/* tu_00258A10: 0x258A10-0x25CDA0 (88 functions). Staging file (batch 128).
   One source file: the 13 file-map rows tu_00258A10 ... tu_0025A2A0 (docs/notes/batch128.md,
   "Unit boundary"). Group 1 (0x258A10-0x25ADF0, 45 functions) is C here; group 2
   (0x25ADF0-0x25CDA0, 43 functions) are promote.py placeholders.
   A character's timed "aura" effects: each character has 4 records of 0xB0
   (D_005A5080[143][4], T258Rec) with a type 0..0x17 (0x18 = free), the bit mask of its
   running types (D_005BD9C0[143]) and their count (D_005A4FF0[143]).
   - func_0025C020 (called from many units) starts type k on a character and dispatches to
     the type's start function through func_0025B760 (a switch on the type);
     func_0025BC30 runs each type's step, func_0025BA30 restarts a type that is waiting
     (f28 = 1), func_0025BDC0 runs the end test of the types that have one;
   - per type a family of static functions in this file: a start function (returns 1 when
     the effects were created; 0 and f28 = 1 when the effect budget D_0039C534 is too low,
     or 0 and the record freed), a step function and sometimes an end test. Several
     families are a 0x20 wrapper around a function that is also called directly (the
     dispatcher's restart case);
   - T258_END frees a record: clears its type bit, marks it free, counts it down. */

#include "common.h"
#include "types.h"          /* Chara, QVec, D_004E2F70, func_00169350 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0SubVector / vu0ScaleVector / vu0AddVector / vu0CopyVector */
#include "effect.h"         /* func_001CEB30, func_001CE720 */
#include "tu_00234E40.h"    /* func_00235B70, func_00235E10 */

/* ---- types ---- */

/* effect.c's effect object (FxN2 / FxLists) as this file sees it */
typedef struct {
    u8 pad00[0x28];
    f32 f28;            /* 0x28 time; >= 1.0 = played through */
    f32 f2C;            /* 0x2C strength (c->f14D / 128) */
    u8 pad30[4];
    u32 f34;            /* 0x34 flags: 1 = loops, 0x400 / 0x800 = fade out */
    u32 f38;            /* 0x38 flags: 8 = end; 4 / 8 = ended */
    u8 pad3C[0xF0 - 0x3C];
    QVec *fF0;          /* 0xF0 position the effect follows */
} T258Fx;

/* D_005A5080[143][4]: a character's effect records (0xB0) */
typedef struct {
    int type;           /* 0x00 0..0x17; 0x18 = free */
    int f04;            /* 0x04 effect id (restart of 0x25A6F0 / 0x25A970 families) */
    u32 f08;            /* 0x08 step 0..11 (0x258B70) */
    int f0C;            /* 0x0C done flag (0x25AB50) */
    int f10;            /* 0x10 level at the start (func_00277FD0) */
    u8 pad14[8];
    f32 f1C;            /* 0x1C interpolation 0..1 (0x258B70) */
    f32 f20;            /* 0x20 its speed */
    u8 pad24[4];
    int f28;            /* 0x28 1 = start failed, restart later (func_0025BA30) */
    Chara *f2C;         /* 0x2C the held character (0x259B80) */
    T258Fx *f30[16];    /* 0x30 the effects */
    QVec f70;           /* 0x70 */
    QVec f80;           /* 0x80 */
    QVec f90;           /* 0x90 */
    QVec fA0;           /* 0xA0 */
} T258Rec;

#define T258_POS(m) ((QVec *)((u8 *)(m) + 0x30))        /* translation row of a part matrix */
#define T258_F176(c) (*(u16 *)((u8 *)(c) + 0x176))      /* Chara 0x176 (types.h: pad176) */

/* ---- data ---- */
extern u32 D_0039C534;              /* .sbss, effect.c: effect budget */
extern u8 D_005A4FF0[];             /* .bss [143] running records per character */
extern u32 D_005BD9C0[];            /* .bss [143] type bits per character (tu_00151020 ...) */
extern u8 D_0036C708[16];           /* .data part ids, 12 steps (0x258B70) */
extern u8 D_0036C718[16];           /* .data part ids, 12 steps (0x258B70) */
extern u8 D_0036C728[16];           /* .data 14 part ids (0x258E20 / 0x259050) */
extern u8 D_0036C738[16];           /* .data 11 part ids (0x2595C0 / 0x2597B0) */
extern u8 D_0039C128[8];            /* .sdata 7 part ids (0x25A480 / 0x25A5B0) */

/* ---- other units ---- */
int func_00277FD0(Chara *c);                        /* tu_00277F50 (asm): level */

/* clear type bit k of character c. The u32 parameter numbers k before the constant 1
   (with an int k, or the expression written out, the two swap registers) */
static inline void t258_clr(Chara *c, u32 k) {
    D_005BD9C0[c->f14E] &= ~(1 << k);
}

#define T258_END(c, st)                                 \
    t258_clr(c, (st)->type);                            \
    (st)->type = 0x18;                                  \
    D_005A4FF0[(c)->f14E]--

static inline int t258_done(T258Fx *f) {
    return f->f28 >= 1.0f && !(f->f34 & 1);
}

static inline u32 t258_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* ---- this file ---- */
static int func_00258E20(Chara *c, T258Rec *st, int k);
static void func_00258FE0(Chara *c, T258Rec *st, int k);
static void func_00259050(Chara *c, T258Rec *st, int k);
static int func_00259210(Chara *c, T258Rec *st);
static void func_002592D0(Chara *c, T258Rec *st);
static int func_00259960(Chara *c, T258Rec *st);
static void func_00259A50(Chara *c, T258Rec *st);
static int func_00259B80(Chara *c, T258Rec *st);
static void func_00259D50(Chara *c, T258Rec *st);
static void func_00259E40(Chara *c, T258Rec *st);
static int func_0025A120(Chara *c, T258Rec *st);
static void func_0025A1C0(Chara *c, T258Rec *st);
static void func_0025A230(Chara *c, T258Rec *st);
static int func_0025A2E0(Chara *c, T258Rec *st, int id0, int id1);
static void func_0025A3D0(Chara *c, T258Rec *st);
static int func_0025A750(Chara *c, T258Rec *st, int id);
static void func_0025A800(Chara *c, T258Rec *st);
static void func_0025A870(Chara *c, T258Rec *st);
static int func_0025A9D0(Chara *c, T258Rec *st, int id);
static void func_0025AAE0(Chara *c, T258Rec *st);
static void func_0025AB50(Chara *c, T258Rec *st);

/* ---- type 3 (start / step) ---- */

//@ func_00258A10 0x258a10
static int func_00258A10(Chara *c, T258Rec *st) {
    u32 fl;
    void *m7;
    void *m6;
    if (D_0039C534 >= 3 && !c->b19C_7) {
        fl = func_0016B230(c) ? 0x200 : 0;
        SPR(int, 0xD60) = 0;
        m7 = func_00169350(c, 7);
        func_001CE720(0xF, T258_POS(m7), NULL, fl | 8);
        m6 = func_00169350(c, 6);
        func_001CE720(0xF, T258_POS(m6), NULL, fl | 8);
        st->f08 = 0;
        st->f1C = 0.0f;
        st->f20 = 0.16666667f;
        st->f30[2] = (T258Fx *)func_001CEB30(0x10, &c->f40, NULL, fl);
        func_00222FF0(4, &c->f40);
        return 1;
    }
    T258_END(c, st);
    return 0;
}

//@ func_00258B70 0x258b70
static void func_00258B70(Chara *c, T258Rec *st) {
    QVec t;
    u32 fl;
    void *a;
    void *b;
    st->f1C += st->f20;
    if (st->f1C >= 1.0f) {
        st->f1C = 0.0f;
        st->f08 = (st->f08 + 1) % 12;
    }
    if (st->f08 >= 11) {
        func_00258A10(c, st);
        return;
    }
    if (D_0036C708[st->f08 + 1] != 0x2E) {
        fl = func_0016B230(c) ? 0x200 : 0;
        SPR(int, 0xD60) = 0;
        a = func_00169350(c, D_0036C708[st->f08]);
        b = func_00169350(c, D_0036C708[(st->f08 + 1) % 12]);
        vu0SubVector(&t, T258_POS(b), T258_POS(a));
        vu0ScaleVector(&t, &t, st->f1C);
        vu0AddVector(&st->f70, &t, T258_POS(a));
        func_001CE720(0xF, &st->f70, NULL, fl | 8);
        a = func_00169350(c, D_0036C718[st->f08]);
        b = func_00169350(c, D_0036C718[(st->f08 + 1) % 12]);
        vu0SubVector(&t, T258_POS(b), T258_POS(a));
        vu0ScaleVector(&t, &t, st->f1C);
        vu0AddVector(&st->f80, &t, T258_POS(a));
        func_001CE720(0xF, &st->f80, NULL, fl | 8);
    }
}

/* ---- level effect (start 0x258DA0 / step 0x258DC0 / end test 0x258FE0) ---- */

//@ func_00258DA0 0x258da0
static int func_00258DA0(Chara *c, T258Rec *st, int k) {
    return func_00258E20(c, st, k);
}

//@ func_00258DC0 0x258dc0
static void func_00258DC0(Chara *c, T258Rec *st) {
    int k = func_00277FD0(c);
    func_00258FE0(c, st, k);
    func_00259050(c, st, k);
}

//@ func_00258E20 0x258e20
static int func_00258E20(Chara *c, T258Rec *st, int k) {
    u32 fl;
    u32 f;
    int a;
    int b;
    int d;
    u32 i;
    if (D_0039C534 >= 14) {
        st->f10 = k;
        SPR(int, 0xD60) = 0;
        fl = func_0016B230(c) ? 0x200 : 0;
        if (k == 3) {
            a = 0x18;
            b = 0x19;
            d = 0x1A;
        } else if (k == 2) {
            a = 0x15;
            b = 0x16;
            d = 0x17;
        } else {
            a = 0x12;
            b = 0x13;
            d = 0x14;
        }
        f = fl | 1;
        for (i = 0; i < 9; i++) {
            st->f30[i] = (T258Fx *)func_001CEB30(a, T258_POS(func_00169350(c, D_0036C728[i])), NULL, f);
        }
        for (i = 9; i < 13; i++) {
            st->f30[i] = (T258Fx *)func_001CEB30(b, T258_POS(func_00169350(c, D_0036C728[i])), NULL, f);
        }
        for (i = 13; i < 14; i++) {
            st->f30[i] = (T258Fx *)func_001CEB30(d, T258_POS(func_00169350(c, D_0036C728[i])), NULL, f);
        }
        return 1;
    }
    st->f28 = 1;
    return 0;
}

//@ func_00258FE0 0x258fe0
static void func_00258FE0(Chara *c, T258Rec *st, int k) {
    if (k <= 0) {
        T258_END(c, st);
    }
}

//@ func_00259050 0x259050
static void func_00259050(Chara *c, T258Rec *st, int k) {
    u32 i;
    u32 j;
    if (k <= 0) {
        for (i = 0; i < 14; i++) {
            if (st->f30[i] != NULL) {
                st->f30[i]->f38 |= 8;
                st->f30[i] = NULL;
            }
        }
    } else if (k != st->f10 && !c->b19C_1) {
        for (i = 0; i < 14; i++) {
            if (st->f30[i] != NULL) {
                st->f30[i]->f38 |= 8;
                st->f30[i] = NULL;
            }
        }
        if (!func_00258DA0(c, st, k)) {
            st->f28 = 1;
        }
    } else {
        for (i = 0; i < 14; i++) {
            if (st->f30[i] != NULL) {
                st->f30[i]->fF0 = T258_POS(func_00169350(c, D_0036C728[i]));
            } else {
                for (j = 0; j < 14; j++) {
                    if (st->f30[j] != NULL) {
                        st->f30[j]->f38 |= 8;
                        st->f30[j] = NULL;
                    }
                }
                st->f28 = 1;
            }
        }
    }
}

/* ---- 0x2591D0 / 0x2591F0 ---- */

//@ func_002591D0 0x2591d0
static int func_002591D0(Chara *c, T258Rec *st) {
    return func_00259210(c, st);
}

//@ func_002591F0 0x2591f0
static void func_002591F0(Chara *c, T258Rec *st) {
    func_002592D0(c, st);
}

//@ func_00259210 0x259210
static int func_00259210(Chara *c, T258Rec *st) {
    void *m = func_00169350(c, 10);
    u32 fl;
    if (D_0039C534 != 0) {
        fl = func_0016B230(c) ? 0x200 : 0;
        SPR(int, 0xD60) = 0;
        vu0CopyVector(&st->f70, T258_POS(m));
        vu0CopyVector(&st->f90, (void *)0x70000030);
        st->f30[0] = (T258Fx *)func_001CEB30(0xE, &st->f70, &st->f90, fl | 1);
        return 1;
    }
    st->f28 = 1;
    return 0;
}

//@ func_002592D0 0x2592d0
static void func_002592D0(Chara *c, T258Rec *st) {
    void *m = func_00169350(c, 10);
    vu0CopyVector(&st->f70, T258_POS(m));
    st->f90.y += 0.034906585f;
}

/* ---- between the hands (start 0x259330 with an id / step 0x259480) ---- */

//@ func_00259330 0x259330
static int func_00259330(Chara *c, T258Rec *st, int id) {
    void *m7 = func_00169350(c, 7);
    void *m6 = func_00169350(c, 6);
    u32 fl;
    if (D_0039C534 != 0) {
        fl = func_0016B230(c) ? 0x200 : 0;
        vu0SubVector(&st->f70, T258_POS(m6), T258_POS(m7));
        vu0ScaleVector(&st->f70, &st->f70, 0.5f);
        vu0AddVector(&st->f70, &st->f70, T258_POS(m7));
        SPR(int, 0xD60) = 0;
        st->f30[0] = (T258Fx *)func_001CEB30(id, &st->f70, NULL, fl);
        return 1;
    }
    T258_END(c, st);
    return 0;
}

//@ func_00259480 0x259480
static void func_00259480(Chara *c, T258Rec *st) {
    void *m7 = func_00169350(c, 7);
    void *m6 = func_00169350(c, 6);
    T258Fx *f = st->f30[0];
    int d = 0;
    if (f->f28 >= 1.0f) {
        int idle = !(f->f34 & 1);
        if (idle) d = 1;
    }
    if (!d) {
        vu0SubVector(&st->f70, T258_POS(m6), T258_POS(m7));
        vu0ScaleVector(&st->f70, &st->f70, 0.5f);
        vu0AddVector(&st->f70, &st->f70, T258_POS(m7));
        return;
    }
    T258_END(c, st);
    st->f30[0] = NULL;
}

/* ---- 11 parts (start 0x2595C0 / step 0x2597B0) ---- */

//@ func_002595C0 0x2595c0
static int func_002595C0(Chara *c, T258Rec *st) {
    int id;
    u32 fl;
    u32 f;
    u32 i;
    void *m;
    if (D_0039C534 >= 11 && !c->b19C_7) {
        if (c->f118 == 0xB) {
            id = 0x28;
        } else if (c->f118 == 0x18) {
            id = 0x29;
        } else if (c->f118 == 0x17) {
            id = 0x2A;
        } else {
            id = 0x17E;
        }
        if (id < 0x17E) {
            fl = func_0016B230(c) ? 0x200 : 0;
            f = fl | 8;
            for (i = 0; i < 11; i++) {
                m = func_00169350(c, D_0036C738[i]);
                SPR(int, 0xD60) = 0;
                st->f30[i] = (T258Fx *)func_001CEB30(id, T258_POS(m), NULL, f);
            }
            return 1;
        }
        T258_END(c, st);
        return 0;
    }
    T258_END(c, st);
    return 0;
}

//@ func_002597B0 0x2597b0
static void func_002597B0(Chara *c, T258Rec *st) {
    T258Fx *f = st->f30[0];
    u32 i;
    if (t258_done(f) || (f->f38 & 0xC)) {
        T258_END(c, st);
        for (i = 0; i < 11; i++) {
            st->f30[i] = NULL;
        }
    } else {
        for (i = 0; i < 11; i++) {
            if (st->f30[i] != NULL) {
                st->f30[i]->fF0 = T258_POS(func_00169350(c, D_0036C738[i]));
            }
        }
    }
}

/* ---- 0x259920 / 0x259940 ---- */

//@ func_00259920 0x259920
static int func_00259920(Chara *c, T258Rec *st) {
    return func_00259960(c, st);
}

//@ func_00259940 0x259940
static void func_00259940(Chara *c, T258Rec *st) {
    func_00259A50(c, st);
}

//@ func_00259960 0x259960
static int func_00259960(Chara *c, T258Rec *st) {
    void *m = func_00169350(c, 0);
    int id;
    if (D_0039C534 >= 2) {
        if (c->f118 == 0xB) {
            id = 0x2C;
        } else if (c->f118 == 0x18) {
            id = 0x2D;
        } else {
            id = 0x2E;
        }
        if (!(D_004E2F70[0] & 2)) {
            SPR(int, 0xD60) = 3;
            st->f30[0] = (T258Fx *)func_001CEB30(0x2B, T258_POS(m), NULL, 0x209);
        }
        SPR(int, 0xD60) = 0;
        st->f30[1] = (T258Fx *)func_001CEB30(id, T258_POS(m), NULL, 0x209);
        return 1;
    }
    st->f28 = 1;
    return 0;
}

//@ func_00259A50 0x259a50
static void func_00259A50(Chara *c, T258Rec *st) {
    void *m = func_00169350(c, 0);
    if (!(D_004E2F70[0] & 2) && st->f30[0] != NULL) {
        st->f30[0]->fF0 = T258_POS(m);
        st->f30[0]->f2C = (f32)(int)c->f14D / 128.0f;
    }
    if (st->f30[1] != NULL) {
        st->f30[1]->fF0 = T258_POS(m);
        st->f30[1]->f2C = (f32)(int)c->f14D / 128.0f;
    }
}

/* ---- the held character (0x259B10 / 0x259B30; end test 0x259D50) ---- */

//@ func_00259B10 0x259b10
static int func_00259B10(Chara *c, T258Rec *st) {
    return func_00259B80(c, st);
}

//@ func_00259B30 0x259b30
static void func_00259B30(Chara *c, T258Rec *st) {
    func_00259D50(c, st);
    if (st->type != 0x18) {
        func_00259E40(c, st);
    }
}

//@ func_00259B80 0x259b80
static int func_00259B80(Chara *c, T258Rec *st) {
    QVec *p = &st->f70;
    Chara *h = c->m.fA4;
    void *a;
    void *b;
    int id;
    u32 fl;
    if (h != NULL) {
        if (c->f11C != 0 && h->f11C != 0 && D_0039C534 != 0 && c->m.b9C_2) {
            a = func_00169350(c, 1);
            b = func_00169350(c->m.fA4, 1);
            st->f2C = c->m.fA4;
            vu0SubVector(p, T258_POS(a), T258_POS(b));
            vu0ScaleVector(p, p, 0.5f);
            vu0AddVector(p, T258_POS(b), p);
            if (c->f14E < 2 || st->f2C->f14E < 2) {
                func_00235B70(0);
                id = 0xC;
            } else {
                id = 0xCD;
            }
            if (func_0016B230(c) || func_0016B230(st->f2C)) {
                fl = 0x200;
            } else {
                fl = 0;
            }
            SPR(int, 0xD60) = 0;
            st->f30[0] = (T258Fx *)func_001CEB30(id, p, NULL, fl | 9);
            return 1;
        }
        return 0;
    }
    T258_END(c, st);
    return 0;
}

//@ func_00259D50 0x259d50
static void func_00259D50(Chara *c, T258Rec *st) {
    u32 i;
    int b = c->m.b9C_2;
    if (!b && st->f30[0] == NULL && st->f30[1] == NULL) {
        T258_END(c, st);
        st->f2C = NULL;
    } else if (st->f2C != NULL && b && !st->f2C->f11C) {
        for (i = 0; i < 2; i++) {
            if (st->f30[i] != NULL) {
                st->f30[i]->f38 |= 8;
                st->f30[i] = NULL;
            }
        }
        st->f28 = 1;
    }
}

//@ func_00259E40 0x259e40
static void func_00259E40(Chara *c, T258Rec *st) {
    QVec *p = &st->f70;
    void *a;
    void *b;
    int id;
    u32 fl;
    if (st->f2C != NULL && c->f11C != 0 && st->f2C->f11C != 0) {
        a = func_00169350(c, 1);
        b = func_00169350(st->f2C, 1);
        vu0SubVector(p, T258_POS(a), T258_POS(b));
        vu0ScaleVector(p, p, 0.5f);
        vu0AddVector(p, T258_POS(b), p);
    }
    if (st->f30[0] != NULL) {
        if ((st->f30[0]->f34 & 1) && !c->m.b9C_2) {
            if (c->f14E < 2 || st->f2C->f14E < 2) {
                id = 0xD;
            } else {
                id = 0xCE;
            }
            if (func_0016B230(c) || func_0016B230(st->f2C)) {
                fl = 0x200;
            } else {
                fl = 0;
            }
            SPR(int, 0xD60) = 0;
            st->f30[0]->f34 &= ~1;
            st->f30[0]->f34 |= 0x800;
            st->f30[0] = NULL;
            st->f30[1] = (T258Fx *)func_001CEB30(id, p, NULL, fl | 8);
        } else if (!func_00235E10(0)) {
            if (t258_rand() % 100 < 5) {
                if (c->f14E < 2 || st->f2C->f14E < 2) {
                    func_00235B70(0);
                }
            }
        }
    } else if (st->f30[1] != NULL) {
        if (t258_done(st->f30[1]) || (st->f30[1]->f38 & 0xC)) {
            st->f30[1] = NULL;
        }
    }
}

/* ---- 0x25A0C0 / 0x25A0E0 ---- */

//@ func_0025A0C0 0x25a0c0
static int func_0025A0C0(Chara *c, T258Rec *st) {
    return func_0025A120(c, st);
}

//@ func_0025A0E0 0x25a0e0
static void func_0025A0E0(Chara *c, T258Rec *st) {
    func_0025A1C0(c, st);
    func_0025A230(c, st);
}

//@ func_0025A120 0x25a120
static int func_0025A120(Chara *c, T258Rec *st) {
    void *m = func_00169350(c, 10);
    u32 fl;
    if (D_0039C534 != 0) {
        fl = func_0016B230(c) ? 0x200 : 0;
        SPR(int, 0xD60) = 0;
        st->f30[0] = (T258Fx *)func_001CEB30(0x37, T258_POS(m), NULL, fl | 1);
        return 1;
    }
    st->f28 = 1;
    return 0;
}

//@ func_0025A1C0 0x25a1c0
static void func_0025A1C0(Chara *c, T258Rec *st) {
    if (T258_F176(c) == 0) {
        T258_END(c, st);
    }
}

//@ func_0025A230 0x25a230
static void func_0025A230(Chara *c, T258Rec *st) {
    void *m = func_00169350(c, 10);
    if (T258_F176(c) == 0) {
        if (st->f30[0] != NULL) {
            st->f30[0]->f38 |= 8;
            st->f30[0] = NULL;
        }
    } else {
        st->f30[0]->fF0 = T258_POS(m);
    }
}

/* ---- two ids (0x25A2A0 / 0x25A2C0) ---- */

//@ func_0025A2A0 0x25a2a0
static int func_0025A2A0(Chara *c, T258Rec *st, int id0, int id1) {
    return func_0025A2E0(c, st, id0, id1);
}

//@ func_0025A2C0 0x25a2c0
static void func_0025A2C0(Chara *c, T258Rec *st) {
    func_0025A3D0(c, st);
}

//@ func_0025A2E0 0x25a2e0
static int func_0025A2E0(Chara *c, T258Rec *st, int id0, int id1) {
    void *m = func_00169350(c, 0);
    u32 fl;
    if (D_0039C534 >= 2) {
        fl = func_0016B230(c) ? 0x200 : 0;
        if (!(D_004E2F70[0] & 2)) {
            SPR(int, 0xD60) = 3;
            st->f30[0] = (T258Fx *)func_001CEB30(id0, T258_POS(m), NULL, fl | 9);
        }
        SPR(int, 0xD60) = 0;
        st->f30[1] = (T258Fx *)func_001CEB30(id1, T258_POS(m), NULL, fl | 9);
        return 1;
    }
    st->f28 = 1;
    return 0;
}

//@ func_0025A3D0 0x25a3d0
static void func_0025A3D0(Chara *c, T258Rec *st) {
    void *m = func_00169350(c, 0);
    if (!(D_004E2F70[0] & 2)) {
        st->f30[0]->f2C = (f32)(int)c->f14D / 128.0f;
        st->f30[0]->fF0 = T258_POS(m);
    }
    st->f30[1]->f2C = (f32)(int)c->f14D / 128.0f;
    st->f30[1]->fF0 = T258_POS(m);
}

/* ---- 7 parts (start 0x25A480 with an id / step 0x25A5B0) ---- */

//@ func_0025A480 0x25a480
static int func_0025A480(Chara *c, T258Rec *st, int id) {
    u32 fl;
    u32 f;
    u32 i;
    void *m;
    if (D_0039C534 >= 7) {
        fl = func_0016B230(c) ? 0x200 : 0;
        f = fl | 0x208;
        for (i = 0; i < 7; i++) {
            m = func_00169350(c, D_0039C128[i]);
            SPR(int, 0xD60) = 0;
            st->f30[i] = (T258Fx *)func_001CEB30(id, T258_POS(m), NULL, f);
        }
        return 1;
    }
    T258_END(c, st);
    return 0;
}

//@ func_0025A5B0 0x25a5b0
static void func_0025A5B0(Chara *c, T258Rec *st) {
    T258Fx *f = st->f30[0];
    u32 i;
    if (t258_done(f) || (f->f38 & 0xC)) {
        for (i = 0; i < 7; i++) {
            st->f30[i] = NULL;
        }
        T258_END(c, st);
        return;
    }
    for (i = 0; i < 7; i++) {
        st->f30[i]->fF0 = T258_POS(func_00169350(c, D_0039C128[i]));
    }
}

/* ---- timer 0x15C (start 0x25A6F0 / step 0x25A710 / end test 0x25A800) ---- */

//@ func_0025A6F0 0x25a6f0
static int func_0025A6F0(Chara *c, T258Rec *st, int id) {
    return func_0025A750(c, st, id);
}

//@ func_0025A710 0x25a710
static void func_0025A710(Chara *c, T258Rec *st) {
    func_0025A800(c, st);
    func_0025A870(c, st);
}

//@ func_0025A750 0x25a750
static int func_0025A750(Chara *c, T258Rec *st, int id) {
    void *m = func_00169350(c, 0);
    u32 fl;
    if (D_0039C534 != 0) {
        fl = func_0016B230(c) ? 0x200 : 0;
        st->f04 = id;
        SPR(int, 0xD60) = 0;
        st->f30[0] = (T258Fx *)func_001CEB30(id, T258_POS(m), NULL, fl | 1);
        return 1;
    }
    st->f28 = 1;
    return 0;
}

//@ func_0025A800 0x25a800
static void func_0025A800(Chara *c, T258Rec *st) {
    if (c->f15C == 0) {
        T258_END(c, st);
    }
}

//@ func_0025A870 0x25a870
static void func_0025A870(Chara *c, T258Rec *st) {
    void *m = func_00169350(c, 0);
    if (c->f15C == 0) {
        if (st->f30[0] != NULL) {
            st->f30[0]->f38 |= 8;
            st->f30[0] = NULL;
        }
    } else if (c->f15C < 0x12) {
        if (st->f30[0] != NULL) {
            st->f30[0]->f34 |= 0x800;
            vu0CopyVector(&st->f70, T258_POS(m));
            st->f30[0]->fF0 = &st->f70;
            st->f30[0] = NULL;
        }
    } else if (st->f30[0] != NULL) {
        st->f30[0]->fF0 = T258_POS(m);
        st->f30[0]->f2C = (f32)(int)c->f14D / 128.0f;
    } else {
        func_0025A6F0(c, st, st->f04);
    }
}

/* ---- timer 0x172 (start 0x25A970 / step 0x25A990 / end test 0x25AAE0) ---- */

//@ func_0025A970 0x25a970
static int func_0025A970(Chara *c, T258Rec *st, int id) {
    return func_0025A9D0(c, st, id);
}

//@ func_0025A990 0x25a990
static void func_0025A990(Chara *c, T258Rec *st) {
    func_0025AAE0(c, st);
    func_0025AB50(c, st);
}

//@ func_0025A9D0 0x25a9d0
static int func_0025A9D0(Chara *c, T258Rec *st, int id) {
    void *m7 = func_00169350(c, 7);
    void *m6 = func_00169350(c, 6);
    u32 fl;
    if (D_0039C534 != 0) {
        fl = func_0016B230(c) ? 0x200 : 0;
        vu0SubVector(&st->f70, T258_POS(m6), T258_POS(m7));
        vu0ScaleVector(&st->f70, &st->f70, 0.5f);
        vu0AddVector(&st->f70, &st->f70, T258_POS(m7));
        SPR(int, 0xD60) = 0;
        st->f30[0] = (T258Fx *)func_001CEB30(id, &st->f70, NULL, fl | 9);
        st->f0C = 0;
        st->f04 = id;
        return 1;
    }
    st->f28 = 1;
    return 0;
}

//@ func_0025AAE0 0x25aae0
static void func_0025AAE0(Chara *c, T258Rec *st) {
    if (c->f172 == 0) {
        T258_END(c, st);
    }
}

//@ func_0025AB50 0x25ab50
static void func_0025AB50(Chara *c, T258Rec *st) {
    u32 fl;
    void *m;
    void *m7;
    void *m6;
    if (c->f172 == 0) {
        if (st->f30[0] != NULL) {
            st->f30[0]->f38 |= 8;
            st->f30[0] = NULL;
        }
        if (st->f0C == 0) {
            fl = func_0016B230(c) ? 0x200 : 0;
            m = func_00169350(c, 0);
            SPR(int, 0xD60) = 1;
            if (st->f04 == 0x51) {
                func_001CE920(0x52, T258_POS(m), NULL, fl | 8, c->f14E);
            } else {
                func_001CE920(0x50, T258_POS(m), NULL, fl | 8, c->f14E);
            }
        }
    } else if (c->f172 < 10) {
        if (st->f30[0] != NULL) {
            st->f0C = 1;
            fl = func_0016B230(c) ? 0x200 : 0;
            m7 = func_00169350(c, 7);
            m6 = func_00169350(c, 6);
            vu0SubVector(&st->f70, T258_POS(m6), T258_POS(m7));
            vu0ScaleVector(&st->f70, &st->f70, 0.5f);
            vu0AddVector(&st->f70, &st->f70, T258_POS(m7));
            st->f30[0]->f34 |= 0x400;
            st->f30[0] = NULL;
            m = func_00169350(c, 0);
            SPR(int, 0xD60) = 1;
            if (st->type == 0x10) {
                func_001CE920(0x52, T258_POS(m), NULL, fl | 8, c->f14E);
            } else {
                func_001CE920(0x50, T258_POS(m), NULL, fl | 8, c->f14E);
            }
        }
    } else {
        m7 = func_00169350(c, 7);
        m6 = func_00169350(c, 6);
        vu0SubVector(&st->f70, T258_POS(m6), T258_POS(m7));
        vu0ScaleVector(&st->f70, &st->f70, 0.5f);
        vu0AddVector(&st->f70, &st->f70, T258_POS(m7));
        if (st->f30[0] != NULL) {
            st->f30[0]->f2C = (f32)(int)c->f14D / 128.0f;
        }
    }
}

/* ---- group 2 (0x25ADF0-0x25CDA0): not decompiled yet ---- */

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025ADF0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025AE10);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025AE30);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025AEE0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025AFA0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025AFC0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025AFE0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B090);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B150);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B200);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B2F0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B310);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B350);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B410);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B490);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B500);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B520);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B560);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B620);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B690);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025B760);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025BA30);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025BC30);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025BDC0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025BE90);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025BF70);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025C020);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025C1A0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025C3B0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025C4B0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025C520);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025C5E0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025C710);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025C780);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025C870);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025C990);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025C9D0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025CA40);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025CB60);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025CBC0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025CC50);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025CCE0);

INCLUDE_ASM("asm/nonmatchings/tu_00258A10", func_0025CD50);
