/* tu_0024A2C0: written from scratch in staging (batch 242). The file map's row tu_0024A2C0
   (0x24A2C0-0x24A750, 7 functions); boundary: docs/notes/batch242.md, "Unit boundary".

   Small character helpers other units call (all global):
   - func_0024A2C0 (tu_00151020's func_0015AEF0): a timer of 1/12 per frame in D_0039C6A4;
     when it has reached 1.0 a 40% roll starts effect 0x20 on the character, then it restarts;
   - func_0024A370 (func_0015AEF0): c->f184 from the element bits of an attack's flags;
   - func_0024A440 (tu_00164C10's func_00164F30): effect 0x1D on a kind-2 character while
     tu_002488C0's record of the character has room;
   - func_0024A500 / func_0024A580 / func_0024A690 / func_0024A700: tests of the current
     action (func_0024A580 = the grab target in front, StateBattle.c's func_001D8F20).

   Data: .sbss D_0039C6A4 (the timer; stays an extern). */

#include "common.h"
#include "types.h"          /* Chara, Mov, Act, SecHit, func_0016B230 */
#include "macros.h"         /* SPR */

/* ---- types ---- */

/* Chara.m (Mov, +0x1E0) as this unit reads it: the int at +0x40 is not in types.h's Mov */
typedef struct {
    u8 pad00[0x30];
    Act *f30;           /* 0x210 current action */
    u8 pad34[0x40 - 0x34];
    int f40;            /* 0x220 (> 0 / >= 3 tested here) */
    u8 pad44[0xA8 - 0x44];
    Chara *fA8;         /* 0x288 */
    Chara *fAC;         /* 0x28C */
} T24AMov;

#define T24A_M(c) ((T24AMov *)&(c)->m)

/* the 0x40-byte hit-test block (SecHit is its first 0x30 bytes; tu_00151020.c's Hit40) */
typedef struct {
    SecHit h;
    u8 pad30[0x10];
} T24AHit;

/* tu_002488C0's record of a character (T24Rec there, 0x70): the free count of its list */
typedef struct {
    int n50;            /* 0x00 */
    u8 pad04[0x70 - 4];
} T24ARec;

extern T24ARec D_0059AB28[143];     /* .bss (tu_002488C0.c) */
extern f32 D_0039C6A4;              /* .sbss, the timer of func_0024A2C0 */

/* ---- functions of other units ---- */

/* effect.c defines it `void`; it leaves func_001CD5A0's result in v0, which
   func_0024A440 uses (effect.h is not included for that reason) */
void *func_001CEF70(int id, Chara *o, int b, int c);
void func_001CF670(void *o);                        /* effect.c */
int func_00277F50(Chara *o);                        /* tu_00277F50.c */
Chara *func_00173C10(Chara *o, int side, f32 r, f32 h);    /* MotionManager.c */
int func_001FB290(QVec *p, f32 r);                  /* StgTexture.c (StVec *) */
void func_001FAA80(SecHit *o);                      /* SecretsScene.c */

/* ---- functions ---- */

//@ func_0024A2C0 0x24A2C0
void func_0024A2C0(Chara *c) {
    if (c->f11C) {
        if (!(D_0039C6A4 < 1.0f)) {
            SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
            if (((SPR(u32, 0x15C) >> 16) & 0xFFFF) % 100 < 40) {
                SPR(int, 0xD60) = 0;
                func_001CEF70(0x20, c, 0x14, 0x10200);
            }
            D_0039C6A4 = 0.0f;
        }
        D_0039C6A4 += 0.083333336f;
    }
}

//@ func_0024A370 0x24A370
void func_0024A370(Chara *c, u32 f) {
    if (c->b19C_1) {
        c->f184 = 1;
    } else if (f & 0x1F00000) {
        if (f & 0x100000) {
            c->f184 = 2;
        } else if (f & 0x400000) {
            c->f184 = 3;
        } else if (f & 0x200000) {
            c->f184 = 4;
        } else if (f & 0x800000) {
            c->f184 = 5;
        } else if (f & 0x1000000) {
            c->f184 = 6;
        }
    } else {
        c->f184 = 0;
    }
}

//@ func_0024A440 0x24A440
void func_0024A440(Chara *c) {
    void *fx = NULL;
    int f;
    if (c->f11C && D_0059AB28[c->f14E].n50 > 0) {
        if (func_0016B230(c)) {
            f = 0x200;
        } else {
            f = 0;
        }
        if (c->f118 == 2) {
            fx = func_001CEF70(0x1D, c, 0x14, f | 0x10001);
        }
        if (fx) {
            func_001CF670(fx);
        }
    }
}

//@ func_0024A500 0x24a500
int func_0024A500(Chara *c) {
    T24AMov *m = T24A_M(c);
    if (c->b19C_7) {
        return 0;
    }
    if (!(c->f13C & 4)) {
        return 0;
    }
    if (!func_00277F50(c)) {
        return 0;
    }
    if (m->f30->f18 & 0x400000) {
        return 1;
    }
    return 0;
}

//@ func_0024A580 0x24A580
Chara *func_0024A580(Chara *c) {
    T24AMov *m = T24A_M(c);
    Chara *t;
    T24AHit w;
    u32 f;
    if (c->f14E >= 2) {
        return NULL;
    }
    if (m->fA8 == NULL) {
        f = m->f30->f18;
        if ((f & 8) && !(f & 0x20)) {
            t = func_00173C10(c, 1, 260.0f, 220.0f);
            if (t && T24A_M(t)->fAC == NULL && T24A_M(t)->f30->f00 < 3U) {
                if (!func_001FB290(&t->f90, t->f114->f80.z)) {
                    w.h.f8 = c;
                    w.h.f0 = &c->f90;
                    w.h.f4 = &t->f90;
                    w.h.fC = c->f114->f80.z;
                    w.h.f10 = c->f114->f80.y;
                    func_001FAA80(&w.h);
                    if (!w.h.f18.b) {
                        return t;
                    }
                }
            }
        }
    }
    return NULL;
}

//@ func_0024A690 0x24a690
int func_0024A690(Chara *c) {
    T24AMov *m = T24A_M(c);
    Chara *t = c->m.fAC;
    Act *a = c->m.f30;
    if (t == NULL || t->m.f30->f14 == NULL) {
        if ((a->f18 & 4) && !(a->f18 & 0x20) && (a->f18 & 8) && m->f40 > 0) {
            return 1;
        }
    }
    return 0;
}

//@ func_0024A700 0x24a700
int func_0024A700(Chara *c) {
    T24AMov *m;
    if (c->f118 >= 0x3C) {
        return 0;
    }
    m = T24A_M(c);
    return c->m.f30->f00 == 5 && m->f40 >= 3;
}
