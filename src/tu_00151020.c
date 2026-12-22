/* tu_00151020 -- 0x151020-0x15FB70 (72 functions, 0xEB50 bytes). Character (Chara, 0x630)
   action / movement code: every function takes a character, most keep `Mov *mv = &o->m`
   (o + 0x1E0). Chara / Mov / Act: include/types.h. Matched in batch 9 (staging), promoted in
   batch 13; parked attempts: nonmatching/tu_00151020/. func_00157BF0 must stay static
   (func_00157C70 relies on it keeping t-registers); func_00156350 must stay global although
   tools/static_scan.py lists it (func_00156EB0 keeps its values in s-registers only with a
   global callee; docs/notes/batch298.md, Part B). The rodata range (units.csv) is the jump
   table jtbl_00376E00 of func_0015EA30; D_00376DE8 / D_00376DF0 stay extern (asm users).
   Notes: docs/notes/batch9.md, docs/notes/batch13.md (later: batch15, batch18, batch20). */

#include "common.h"
#include "types.h"
#include "vu0.h"
#include "SecretsScene.h"
#include "ModelManager.h"
#include "tu_00161620.h"
#include "MotionManager.h"
#include "macros.h"
#include "effect.h"
#include "tu_001D5740.h"    /* func_001D5740 .. func_001D7FF0 (batch 117) */
#include "tu_00258A10.h"    /* func_0025C020 / 0x25C3B0 / 0x25C9D0 (batch 131) */
#include "tu_002E9440.h"    /* func_002EADC0 / B0E0 (batch 155) */
#include "tu_0024A2C0.h"    /* func_0024A2C0 / A370 / A500 (func_0015AEF0) */
#include "StgAmbient.h"     /* D_0058E1A0 (func_0015AEF0) */

#define SPR_VEC ((void *)0x700000C0)

typedef QVec Vec;  /* include/types.h */
typedef struct { Vec r[4]; } Mat;

/* motion set (o->f110): header with counts, a table of 0x20 records indexed by action id
   and a list of 0x30 records */
typedef struct {
    u8 pad0[8];
    u32 f08;            /* 0x08 number of f08 records */
    int f0C;            /* 0x0C number of f0C records */
} MotHdr;
typedef struct {
    u8 pad0[2];
    u16 f02;            /* 0x02 0xFFFF = none; animation index */
    u8 pad4[0x14];
    u32 f18;            /* 0x18 flags (0x20, 0x400) */
    u32 f1C;            /* 0x1C flags (0x40000000, 0x80000000: animation table) */
} Mot20;
typedef struct {
    u8 pad00[2];
    u16 f02;            /* 0x02 */
    u8 pad04[0x22];
    u16 f26;            /* 0x26 */
    u8 pad28[8];
} Mot30;
typedef struct MotSet {
    u8 pad0[4];
    MotHdr *f04;        /* 0x04 */
    Mot20 *f08;         /* 0x08 */
    Mot30 *f0C;         /* 0x0C */
    u8 pad10[0xC];
    u8 f1C;             /* 0x1C character id */
} MotSet;

/* parameters of a hit / reaction (func_00155730, func_00153FF0, func_00152760) */
typedef struct {
    u8 pad00[8];
    s8 f08;             /* 0x08 */
    s8 f09;             /* 0x09 */
    s8 f0A;             /* 0x0A */
    s8 f0B;             /* 0x0B */
    u16 f0C;            /* 0x0C action id */
    u16 f0E;            /* 0x0E action id base */
    u16 f10;            /* 0x10 action id */
    u8 pad12[2];
    s8 f14;             /* 0x14 */
    u8 f15;             /* 0x15 frames of the f54 speed (func_00154380) */
    u8 pad16[0x1C - 0x16];
    u16 f1C;            /* 0x1C flags (8: func_0024E7C0) */
    u8 pad1E[0x28 - 0x1E];
    u32 f28;            /* 0x28 flags (0x10000: f54 from f15) */
    u32 f2C;            /* 0x2C flags (0x400) */
} HitPrm;

/* (func_001599E0) */
typedef struct {
    u8 pad00[5];
    u8 f05;
    u8 f06;
    u8 pad07[0xB];
    u16 f12;
} Rng14;

/* (func_001542D0 third argument) */
typedef struct {
    u8 pad00[0x80];
    s16 f80;
    s16 f82;
} Life;

#define CH(i) (&((Chara *)D_00484350)[i])

extern u16 D_0039BF60[4];
/* Rec240 D_004C4130[] (cameras), Rec0F0 D_004C3F50[]: types.h (batch 60) */
extern u16 D_00362E38[];
extern u16 D_00362E28[];
/* view of include/types.h GameChara with the byte at 0x28 */
typedef struct { u8 pad0[0x28]; u8 f28; u8 pad29[0xEC - 0x29]; } GChara;

void func_002DC210(Rec0F0 *p, int chara);
void func_002DC670(Rec0F0 *p);
void func_00165A90(Chara *c);
void func_00164B50(Chara *o);
static int func_001513A0(Chara *o, Chara *p, u16 k);
static void func_00159060(Chara *o, int k);
static int func_00152760(Chara *o, Act *a, HitPrm *p);
void func_00152990(Chara *o);
void func_002785B0(void);
extern u16 D_0039BF58[4];
/* view of ModelManager.c MdlRes (0x150): o130[0] at 0x130, o130[1] at 0x140 */
typedef struct { u8 pad000[0x130]; u8 f130[0x10]; u8 f140[0x10]; } MdlRes;
extern MdlRes D_0051F8A0[64];
typedef struct { u8 pad00[0x38]; u32 f38; u8 pad3C[0x120 - 0x3C]; } Rec120;
extern Rec120 D_0057E7D0[];
/* effect object Eff + pool D_004BD2F0 + func_001776A0: include/MotionManager.h */
void func_001B3320(Eff *e, void *a, void *b, Vec *pos, void *c);
extern const f32 D_00376DE8[2];
extern const f32 D_00376DF0[4];
void func_001B3A30(Eff *e);
void func_001B4B40(Eff *e);
void func_001B3410(Eff *e, void *a, Vec *b, Vec *c, Chara *o);
void func_001659F0(Chara *o, Vec *p);
extern int D_0039C564;
void func_002DC680(Rec0F0 *p, Chara *o);
void func_001D51F0(Chara *o);
void func_001D5210(Chara *o, Chara *p);
void func_00152080(Chara *o, int f);
/* D_00377170 (.rodata vector outside the unit's range): include/types.h */
void func_00165450(Chara *c, u32 kind, u32 chara, u32 d, u32 e, u32 f, u32 g, u32 h);  /* u32: the load order of the args needs unsigned params */
int func_0029D130(Chara *o);
/* view of a D_004E5BE0.e[] record (Obj4F5940, 0xC0) */
typedef struct {
    u8 pad00[0x8A];
    s16 f8A;
    s16 f8C;
    s16 f8E;            /* 0x8E turn rate in degrees a frame (func_0015C640) */
    f32 f90;            /* 0x90 walking speed (func_0015C640) */
    u8 pad94[4];
    f32 f98;
    f32 f9C;
    u8 padA0[6];
    u8 fA6;             /* 0xA6 each adds 5 % speed with fB8 bit 0x400 (func_0015C640) */
    u8 padA7[2];
    u8 fA9;             /* 0xA9 1: speed 20 (func_0015C640) */
    u8 padAA[0xB5 - 0xAA];
    u8 fB5;             /* 0xB5 1: speed * 0.8 (func_0015C640) */
    u8 padB6[2];
    u32 fB8;            /* 0xB8 flags (0x26C: func_00152DA0) */
    u8 padBC[4];
} UnitE;
/* +0x80 of a D_004E5BE0.e[] record: the s16 pair at +0x86 / +0x88 (func_00151C00,
   func_00157F00), a float at +0x94 (func_00155830 jump speed) */
typedef struct { u8 pad0[2]; s16 f2; u8 pad4[2]; s16 f6; s16 f8; u8 padA[6]; f32 f10; f32 f14; } E80;
/* records at 0x583544 + 0x14 * side */
typedef struct {
    int f0;
    int f4;
    u8 f8;
    u8 pad9[2];
    u8 fB;
    u8 fC;
    u8 padD[7];
} Rec14;
typedef struct { u8 pad[0x444]; Rec14 r[2]; } Big583100;
extern Big583100 D_00583100;
/* animation tables: 0x20-byte entries whose first word points at a header with a count */
typedef struct { u8 pad[8]; int f8; } AnmHdr;
typedef struct { AnmHdr *f00; u8 pad[0x1C]; } Anm20;
extern Anm20 *D_004C7838[];
typedef struct { Anm20 *f00; u8 pad04[0x4C]; Anm20 *f50; u8 pad54[0xD0 - 0x54]; } AnmSet;
extern AnmSet D_004C45E8[];

int func_00278290(Chara *o);
void func_00156EB0(Chara *o, u16 id);  /* the unit's action setter (0x156EB0) */
void func_001D37B0(Chara *a, Chara *b, void *c, void *d, void *e, int f, int g, int h, int i, int j);
static void func_00155730(Chara *a, HitPrm *b, Vec *c);
int func_0016AF20(Chara *o);
Chara *func_0016B030(Chara *o);

/* |a| through the EE abs.s instruction (inline asm, like SecretsScene.c fminf_ee) */
inline float fabsf_ee(float a) {
    float r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}

inline void set_b9C_0(Chara *o, int v) {
    o->m.b9C_0 = v;
}

/* LCG on the scratchpad word 0x7000015C. Written with the SPR() word (not a local pointer
   like StateDemo.c rand_sp): func_00152480 needs this form, all other users match either. */
inline u32 rand_sp(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* action id after the motion set's remap list (func_001522C0, func_00155610) */
inline u16 mot_remap(Chara *o) {
    int i;
    Mot30 *r;
    MotSet *t = o->f110;
    Act *a = o->m.f30;
    u16 id = a->f00;
    r = t->f0C;
    for (i = 0; i < t->f04->f0C; i++, r++) {
        if (r->f26 == a->f00) {
            id = r->f02;
            break;
        }
    }
    return id;
}

/* the original's inline: one masked value shared by five 1-bit stores (andi t2, zero, 1) */
inline void clr_bits(Chara *o, int v) {
    o->b19E_1 = v;
    o->b19D_6 = v;
    o->b19D_7 = v;
    o->b19E_0 = v;
    o->b19E_3 = v;
}

inline void mv_b1(Mov *mv, int v) {
    mv->b9C_1 = v;
}

//@ func_00151020 0x151020
static int func_00151020(Chara *o) {
    Mov *mv = &o->m;
    u16 id;
    if (o->f118 == 0x3C) {
        id = mv->b9C_7 ? 0x1D : 0x12;
    } else {
        Act *a = mv->f30;
        u32 fl = a->f18;
        if (!(fl & 0x800)) {
            if (a->f00 == 0x84) {
                id = 0x85;
            } else if (a->f00 == 0xAF || a->f00 == 0xB0) {
                id = 0xB1;
            } else if (a->f00 == 0xB3) {
                id = 0xB4;
            } else {
                id = 0xE;
            }
        } else {
            u16 cur = a->f00;
            if (cur == 0x76 || cur == 0x77) {
                mv->f44 = 0.0f;
                mv->f48 = 0.0f;
                mv_b1(mv, 0);
                return 0;
            }
            if (mv->f4C < 14.0f && !(mv->f44 <= -20.0f)) {
                if (cur == 0x34) {
                    id = 0x38;
                } else if (cur == 0x35) {
                    id = 0x39;
                } else {
                    id = (fl & 0x1000000) ? 0x35 : 0x34;
                }
            } else {
                id = (fl & 0x1000000) ? 0x37 : 0x36;
            }
        }
    }
    mv->f44 = 0.0f;
    mv->f48 = 0.0f;
    mv_b1(mv, 0);
    func_00156EB0(o, id);
    return 1;
}

//@ func_001511E0 0x1511e0
static int func_001511E0(Chara *o) {
    Mov *mv = &o->m;
    u16 id;
    if (o->f118 == 0x3C) {
        id = mv->b9C_7 ? 0x1D : 0x12;
    } else {
        Act *a = mv->f30;
        u32 fl = a->f18;
        if (!(fl & 0x800)) {
            if (a->f00 == 0x84) {
                id = 0x85;
            } else if (a->f00 == 0xAF || a->f00 == 0xB0) {
                id = 0xB1;
            } else if (a->f00 == 0xB3) {
                id = 0xB4;
            } else {
                id = 0xF;
            }
        } else {
            u16 cur = a->f00;
            if (cur == 0x76 || cur == 0x77) {
                mv->f44 = 0.0f;
                mv->f48 = 0.0f;
                mv_b1(mv, 0);
                return 0;
            }
            if (mv->f4C < 14.0f && !(mv->f44 <= -20.0f)) {
                if (cur == 0x34) {
                    id = 0x38;
                } else if (cur == 0x35) {
                    id = 0x39;
                } else {
                    id = (fl & 0x1000000) ? 0x35 : 0x34;
                }
            } else {
                id = (fl & 0x1000000) ? 0x37 : 0x36;
            }
        }
    }
    mv->f44 = 0.0f;
    mv->f48 = 0.0f;
    mv_b1(mv, 0);
    func_00156EB0(o, id);
    return 1;
}

//@ func_001513A0 0x1513a0
static int func_001513A0(Chara *o, Chara *p, u16 k) {
    Vec off;
    Vec d;
    Mat m;
    Mov *mv = &o->m;
    int side;
    vu0SubVector(&d, &o->f40, &p->f40);
    if (k == 0xFFFF) {
        f32 a = vu0Micro30(d.x, d.z);
        a -= p->f50.y;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        side = a < 0.0f;
    } else {
        side = k == 0x55;
    }
    if (side) {
        off.w = 0.0f;
        off.x = -100.0f;
        off.y = 2.326f;
        off.z = 11.9475f;
    } else {
        off.w = 0.0f;
        off.x = 100.0f;
        off.y = 2.326f;
        off.z = 11.9475f;
    }
    vu0Micro70(&m, (void *)0x70000000, p->f50.y);
    vu0ApplyMatrix(&off, &m, &off);
    vu0AddVector(&o->f40, &p->f40, &off);
    mv->f58 = o->f50.y = p->f50.y;
    mv->b9C_0 = 1;
    return side;
}

//@ func_00151590 0x151590
u16 func_00151590(Chara *o, Chara *p, int k) {
    u16 r;
    o->m.fA8 = p;
    o->m.f94 = k;
    p->m.fAC = o;
    r = func_001513A0(o, p, 0xFFFF) ? 0x55 : 0x56;
    func_001D5740(o, p);
    p->f154 = o->f154;
    if (o->f14E < 2) {
        o->f157 = 0;
        o->f194 = 0;
        func_00159060(o, 4);
        if (o->b19E_1) {
            clr_bits(o, 0);
            o->f15E = 0;
        }
    }
    return r;
}

typedef struct { u8 pad00[0x14]; Chara *f14; u8 pad18[0xB8 - 0x18]; u32 fB8; u8 padBC[4]; } RecC0;
extern RecC0 D_004F5940;
extern RecC0 D_004F5A00;
extern RecC0 D_004F5AC0;
extern RecC0 D_004F5B80;
int func_00278060(Chara *c);
/* the 0x40-byte hit-test block (types.h SecHit is its first 0x30 bytes) */
typedef struct { SecHit h; u8 pad30[0x10]; } Hit40;
//@ func_001516C0 0x1516c0
Chara *func_001516C0(Chara *o, f32 r) {
    Hit40 w;
    Vec a;
    Vec b;
    RecC0 *t;
    Chara *c;
    if (o->b19E_2) {
        return 0;
    }
    t = o->f14E == 0 ? &D_004F5A00 : &D_004F5940;
    if ((t->fB8 & 1) && !(t->fB8 & 2)) {
        c = t->f14;
        if (c->b198_1 && c->f11C) {
            if (!(r * r <= vu0Distance2(&o->f90, &c->f90))) {
                if (!c->b19E_2 && (c->m.f30->f18 & 0x400000) && !(c->m.f30->f18 & 0x8000000) &&
                    !c->b19C_1 && func_00278060(c)) {
                    vu0CopyVector(&a, &o->f90);
                    vu0CopyVector(&b, &c->f90);
                    a.y -= 50.0f;
                    b.y -= 50.0f;
                    w.h.f4 = &b;
                    w.h.f0 = &a;
                    w.h.f8 = o;
                    w.h.fC = o->f114->f80.z;
                    w.h.f10 = o->f114->f80.y;
                    if (!(w.h.f18.w & 0x100)) {
                        return c;
                    }
                }
            }
        }
    }
    if (D_004E2F70[0] & 2) {
        return 0;
    }
    t = o->f14E == 0 ? &D_004F5AC0 : &D_004F5B80;
    if (!(t->fB8 & 1) || (t->fB8 & 2)) {
        return 0;
    }
    c = t->f14;
    if (!c->b198_1) {
        return 0;
    }
    if (!c->f11C) {
        return 0;
    }
    if (!(r * r <= vu0Distance2(&o->f90, &c->f90)) && (c->m.f30->f18 & 0x400000) &&
        !(c->m.f30->f18 & 0x8000000) && !c->b19C_1 && func_00278060(c)) {
        vu0CopyVector(&a, &o->f90);
        vu0CopyVector(&b, &c->f90);
        a.y -= 50.0f;
        b.y -= 50.0f;
        if (!(w.h.f18.w & 0x100)) {
            return c;
        }
    }
    return 0;
}

inline void set_b19C_6(Chara *o, int v) {
    o->b19C_6 = v;
}

//@ func_00151A30 0x151a30
static void func_00151A30(Chara *o) {
    int a;
    int b;
    void *m;
    int f;
    int k;
    m = D_004C4130[o->f14E].pad + 0x180;
    D_0039C564 = 2;
    k = o->f182;
    if (o->f14E == 0) {
        f = 0x40;
    } else {
        f = 0x80;
    }
    SPR(int, 0xD60) = 0;
    if (k == 2) {
        int g = f | 0x4325;
        a = 0x14B;
        b = 0x14C;
        D_0057E0A0[o->f14E][0] = func_001CEB30(0x163, m, 0, g);
        D_0057E0A0[o->f14E][1] = func_001CEB30(0x163, m, 0, g);
    } else if (k == 1) {
        a = 0x147;
        b = 0x148;
        D_0057E0A0[o->f14E][0] = func_001CEB30(0x162, m, 0, f | 0x4325);
        D_0057E0A0[o->f14E][1] = 0;
    } else {
        a = 0x143;
        b = 0x144;
    }
    SPR(int, 0xD60) = 5;
    func_001CEE10((struct FxN2 *)&D_0057E7D0[o->f14E], a, m, 0, f | 0x324);
    SPR(int, 0xD60) = 0;
    func_001CEF70(b, o, 0, f | 0x208);
    func_0025C020(3, o);
}

extern u32 D_005BD9C0[];
int func_00278100(Chara *o);
f32 func_002780E0(int k);
inline void set_b19D_5(Chara *o, int v) {
    o->b19D_5 = v;
}
inline void set_b19D_4(Chara *o, int v) {
    o->b19D_4 = v;
}
/* MIN of two s16 (slt + branches, 16-bit sign extension after the join) */
inline s16 min16(s16 a, s16 b) {
    if (a < b) {
        return a;
    }
    return b;
}
/* the (s8) cast gives the dsll32/dsra32 24 between the materialised && and the bit store;
   `c = 0` before set_b19D_4 (after it: andi v0 / sll v1 colouring) */
//@ func_00151C00 0x151c00
void func_00151C00(Chara *o) {
    E80 *s;
    Chara *c;
    set_b19C_6(o, 0);
    s = (E80 *)(D_004E5BE0.e[o->f178].data + 0x80);
    o->f182 = s->f8 / func_00277F70(o);
    o->f182--;
    func_0025C3B0(1, o);
    D_005BD9C0[o->f14E] &= ~2;
    set_b19D_5(o, 0);
    o->b19F_1 = (s8)(func_00278100(o) && !o->b19E_2);
    if (o->f14E < 2 && func_001C5D80(o->f118) && o->f11C) {
        o->f1B4 = D_0051F8A0[o->f118].f130;
    }
    if (o->m.f30->f18 & 0x8000000) {
        s16 k;
        o->b19D_4 = 1;
        k = 0.7f * s->f8;
        s->f8 = min16(s->f6, k) > 0 ? min16(s->f6, k) : 0;
        func_001D7530(o);
        if (o->f14E < 2) {
            func_00151A30(o);
        }
    } else {
        c = 0;
        set_b19D_4(o, 0);
        if (o->f14E < 2) {
            c = func_001516C0(o, 300.0f);
            if (c) {
                func_001D7FF0(c);
                o->b19D_5 = 1;
            }
        }
        if (!(D_004E2F70[0] & 0x14000000) && func_001FA580()) {
            func_001FA5D0();
            D_0039C4C8 = 0;
            o->b19D_5 = 1;
        } else if (!(D_004E2F70[0] & 0x14000000) && o->b19D_5 && c) {
            D_004E2F70[0] |= 0x800000;
            func_001FA210(o, c, 2);
            D_0039C4C8 = 0;
            func_001CF140(1);
        } else if (!(D_004E2F70[0] & 0x14000002) && func_00278100(o) && !o->b19E_2) {
            if (o->f14E < 2) {
                D_004E2F70[0] |= 0x800000;
                func_001FA210(o, 0, 0);
                D_0039C4C8 = 0;
                func_001CF140(1);
            } else {
                func_001D7530(o);
            }
        } else {
            func_001D7530(o);
            if (o->f14E < 2) {
                func_00151A30(o);
            }
        }
    }
    if (o->f14E < 2 && !(D_004E2F70[0] & 8)) {
        f32 t = func_002780E0(o->f182);
        if (!(D_0039BF7C <= t)) {
            D_0039BF7C = t;
        }
    }
}

//@ func_00152080 0x152080
void func_00152080(Chara *o, int f) {
    func_001D75E0(o);
    if (o->f14E < 2 && func_001C5D80(o->f118) && o->f11C) {
        o->f1B4 = D_0051F8A0[o->f118].f140;
    }
    func_002785B0();
    if (f) {
        ((Rec120 *)&D_0057E7D0)[o->f14E].f38 |= 8;
    }
    if (!f && (o->b19F_1 || o->b19D_5) && !o->b19E_2 && o->f14E < 2 &&
        !(o->m.f30->f18 & 0x8000000) && !(D_004E2F70[0] & 0x14080002)) {
        D_004E2F70[0] |= 0x2000000;
        func_001FA210(o, NULL, 1);
        D_0039C4C8 = 0;
        func_001CF140(1);
    }
    if (o->f14E < 2) {
        D_0039BF7C = 1.0f;
    }
    set_b19C_6(o, 0);
}

//@ func_00152230 0x152230
int func_00152230(Chara *o) {
    Mov *mv = &o->m;
    u16 id = func_00278290(o);
    MotSet *t = o->f110;
    if (id < t->f04->f08) {
        Mot20 *e = &t->f08[id];
        if (e->f02 != 0xFFFF && id != mv->f30->f00) {
            func_00156EB0(o, id);
        }
    }
    return 1;
}

//@ func_001522C0 0x1522c0
static int func_001522C0(Chara *o) {
    func_00156EB0(o, mot_remap(o));
    return 1;
}

//@ func_00152330 0x152330
int func_00152330(Chara *o) {
    Act *a = o->m.f30;
    if ((a->f18 & 0x8000020) || (a->f14 ? a->f14->f2C & 0x400 : 0) || o->b19C_1) {
        return 0;
    }
    func_00156EB0(o, 0x64);
    return 1;
}

//@ func_001523B0 0x1523b0
int func_001523B0(Chara *o, Vec *v) {
    Mov *mv = &o->m;
    u32 fl = o->m.f30->f18;
    if (!(fl & 0x20) || !(fl & 0x800)) {
        return 0;
    }
    if (mv->f4C < 14.0f) {
        return 0;
    }
    if (fl & 0x1000000) {
        func_00156EB0(o, 0x31);
    } else {
        func_00156EB0(o, 0x30);
    }
    vu0CopyVector(&mv->v10, v);
    mv->f4C /= 16.0f;
    mv->f44 = 0.0f;
    return 1;
}

//@ func_00152480 0x152480
static int func_00152480(Chara *o, HitPrm *p, u8 k, Vec *v) {
    Mov *mv = &o->m;
    u16 id = p->f0C;
    Mot20 *e = &o->f110->f08[id];
    if (e->f18 & 0x400) {
        v->y = 0.0f;
        vu0Normalize(v, v);
        mv->f58 = vu0Micro30(v->x, v->z);
        mv->b9C_0 = 1;
        vu0ScaleVector(&mv->v10, v, -1.0f);
        mv->f4C = p->f08;
        func_00156EB0(o, id + k);
        if (p->f09 && (e->f18 & 0x20)) {
            o->m.f44 = p->f09;
            o->m.b9C_1 = 1;
        }
    } else {
        u32 r = rand_sp() % 5;
        if (D_00362E28[r] == 0x2C) {
            v->y = 0.0f;
            vu0Normalize(v, v);
            mv->f58 = vu0Micro30(v->x, v->z);
            mv->b9C_0 = 1;
            vu0ScaleVector(&mv->v10, v, -1.0f);
            mv->f4C = 10.0f;
        }
        func_00156EB0(o, k + D_00362E28[r]);
        if (D_00362E28[r] == 0x2C) {
            o->m.f44 = 8.0f;
            o->m.b9C_1 = 1;
        }
    }
    if (o->f14E < 2) {
        func_00159060(o, 4);
    }
    return 1;
}

//@ func_00152760 0x152760
static int func_00152760(Chara *o, Act *a, HitPrm *p) {
    Mov *mv = &o->m;
    vu0ScaleVector(&mv->v10, &o->f70, -1.0f);
    mv->f4C = 0.0f;
    if (a->f18 & 0x1000000) {
        func_00156EB0(o, 0x77);
    } else {
        func_00156EB0(o, 0x76);
    }
    o->f190 = 0x1E;
    if (p->f14) {
        o->m.f44 = p->f14;
        o->m.b9C_1 = 1;
    }
    return 1;
}

//@ func_00152820 0x152820
static void func_00152820(Chara *o, Act *a, HitPrm *p, int f, u8 k) {
    Mov *mv = &o->m;
    u32 fl = a->f18;
    if (fl & 0x20) {
        if (a->f00 != 0x34 && a->f00 != 0x35) {
            func_00156EB0(o, 0x2A);
            mv->f3C = 8.0f;
        }
        mv->f4C = 0.0f;
        o->m.f44 = 3.0f;
        o->m.b9C_1 = 1;
    } else if (fl & 0x40) {
        func_00152760(o, a, p);
    } else if (fl & 0x40000) {
        func_00156EB0(o, 0x2A);
        mv->f4C = 0.0f;
        o->m.f44 = 10.0f;
        o->m.b9C_1 = 1;
    } else if (f) {
        func_00152990(o);
    } else {
        u16 r = rand_sp() % 4;
        if (a->f00 == D_0039BF58[r]) {
            r = (r + 1) & 3;
        }
        func_00156EB0(o, (u16)(k + D_0039BF58[r]));
    }
}

//@ func_00152990 0x152990
void func_00152990(Chara *o) {
    func_00156EB0(o, D_0039BF60[rand_sp() % 4]);
}

//@ func_001529E0 0x1529e0
static int func_001529E0(Chara *o, int k) {
    func_00156EB0(o, D_00362E38[k]);
    if (o->f14E < 2) {
        if (k == 2) {
            func_002DC210(&D_004C3F50[o->f14E], o->f110->f1C);
            func_001CF140(1);
        } else {
            func_002DC670(&D_004C3F50[o->f14E]);
        }
    }
    return 1;
}

//@ func_00152AA0 0x152aa0
int func_00152AA0(Chara *o, Chara *p, Atk *q) {
    if (p == NULL || p->f118 >= 0x3C || (p->m.f30->f1C & 0x8000000)) {
        return 0;
    }
    if (q->f2C & 0x400) {
        return 0;
    }
    if (q->f28 & 0x40000000) {
        return 0;
    }
    return (o->m.f30->f1C & 0x80000) != 0;
}

inline void set_b19C_1(Chara *o, int v) {
    o->b19C_1 = v;
}
inline void grab_end(Chara *c) {
    if (c->b19C_1) {
        func_00152080(c, 1);
        set_b19C_1(c, 0);
    }
    func_00164B50(c);
    if (c->f14E < 2) {
        func_00159060(c, 4);
    }
}

/* func_00152B30 (tu_00151020, 0x270) - MATCH, batch 288 (study): the parked file's function with the y product as a two-definition local holding the float field first (`y = eo->f9C; y = eo->f8C * y;`, like batch 84's x; tools/regwhatif.py: number the f9C load r39 before the cvt r37 / r38 - 98.7%, left the x product's operand order) and `#pragma opt_arithtransformation off` around the function (found by the pragma sweep: it keeps the cvt operand first in the x product; with the plain y it gives 97.4%). Written against src/tu_00151020.c (the parked file was standalone; the unit's UnitE has the fields). Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00151020.c --variants staging/fixes/tu_00151020__func_00152B30.c */

#pragma push
#pragma opt_arithtransformation off
//@ func_00152B30 0x152b30
int func_00152B30(Chara *o, Chara *p, Atk *q, Vec *v, int *out) {
    u32 fl;
    *out = 0;
    if (p == NULL || (p->m.f30->f1C & 0x8000000)) {
        return 0;
    }
    if ((q->f28 & 0x4000000) || o->b19D_3) {
        return 0;
    }
    if (func_001D76B0(o, p, q, v)) {
        return 1;
    }
    if (o->f110->f1C == 0x3A && o->f1B8 <= 0) {
        return 0;
    }
    fl = o->m.f30->f18;
    if (!((fl & 2) && (o->f13C & 0x80000)) && !(fl & 0x10)) {
        return 0;
    }
    {
        UnitE *eo = (UnitE *)&D_004E5BE0.e[o->f178];
        UnitE *ep = (UnitE *)&D_004E5BE0.e[p->f178];
        f32 y;
        f32 x;
        y = eo->f9C;
        y = eo->f8C * y;
        x = ep->f98;
        x = ep->f8A * x;
        if (!(x / y < 4.0f)) {
            if (q->f04 * x / y < 80.0f) {
                goto no;
            }
        }
        if (func_0029D130(o)) {
            *out = 1;
            return 1;
        }
        {
            f32 z = 0.0f;
            if (z < vu0InnerProduct(&o->f70, v)) {
                return 1;
            }
        }
    }
no:
    return 0;
}
#pragma pop

//@ func_00152DA0 0x152da0
typedef struct {
    u8 pad00[0x10];
    f32 f10;
    u8 pad14[4];
    u8 b18_0 : 1;
    u8 b18_1 : 1;
    u8 pad19[7];
    Vec f20;
    u8 pad30[0x10];
} GndX;
#define GNDX(o) ((GndX *)(o)->pad0D0)
#define UE(i) ((UnitE *)&D_004E5BE0.e[i])
inline int act_in(Atk *t, f32 f) {
    if (t && (int)t->f05 <= f && !((int)t->f06 < f)) {
        return 1;
    }
    return 0;
}
/* angle wrap wrap_h (b join after the last arm): include/vu0.h (batch 26) */
inline u32 ue_fl(Obj4F5940 *r) {
    return ((UnitE *)r)->fB8 & 0x26C;
}
/* the same abs.s as volatile asm: merely DEFINING it changes fabsf_ee's colouring in this
   function to the original's (lwc1 f0; abs.s f1, f0) - batch 20 */
static inline float fabsf_v(float a) {
    float r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}
int func_00152DA0(Chara *o, Chara *c, Atk *t) {
    Vec d;
    Mov *mv = &o->m;
    Mov *cm = &c->m;
    Atk *ot = o->m.f30->f14;
    u32 a;
    u32 b;
    if (!c || !t) {
        return 0;
    }
    if (c->f118 >= 0x3C || o->f118 >= 0x3C) {
        return 0;
    }
    if (t->f28 & 0x40000000) {
        return 0;
    }
    if (!ot || o->b19C_7 || c->b19C_7) {
        return 0;
    }
    if (!o->b19C_1 && !c->b19C_1) {
        if (!act_in(ot, o->m.f3C) || !act_in(c->m.f30->f14, c->m.f3C)) {
            return 0;
        }
    }
    if (GNDX(o)->b18_1 == 1 || GNDX(c)->b18_1 == 1) {
        return 0;
    }
    if (t->f2C & 0x400) {
        return 0;
    }
    if (c->m.b9C_2) {
        return 0;
    }
    if (o->b19E_2 || c->b19E_2) {
        return 0;
    }
    if ((mv->f30->f18 & 0x8000020) || (cm->f30->f18 & 0x8000020)) {
        return 0;
    }
    a = ue_fl(&D_004E5BE0.e[o->f178]);
    b = ue_fl(&D_004E5BE0.e[c->f178]);
    if (a && !b) {
        return 2;
    }
    if (!a && b) {
        return 3;
    }
    if (a && b) {
        if (o->b19C_1 && !c->b19C_1) {
            return 2;
        }
        if (c->b19C_1 && !o->b19C_1) {
            return 3;
        }
    } else if (!a && !b) {
        if ((ot->f28 & 0x1C) && !(t->f28 & 0x1C)) {
            return 2;
        }
        if ((t->f28 & 0x1C) && !(ot->f28 & 0x1C)) {
            return 3;
        }
        if (!(t->f28 & 0x1C) && !(ot->f28 & 0x1C)) {
            return 4;
        }
    }
    if (!o->b19C_1 && !c->b19C_1) {
        if (!(t->f28 & 2) || !(ot->f28 & 2)) {
            return 0;
        }
        if ((t->f28 & 1) || (ot->f28 & 1)) {
            return 0;
        }
    }
    vu0SubVector(&d, &c->f40, &o->f40);
    if (fabsf_ee(d.y) < 20.0f) {
        if (vu0Distance2XZ(&d, SPR_VEC) < 40000.0f) {
            f32 ang = vu0Micro30(d.x, d.z);
            f32 k = ang - o->f50.y;
            if (k > 3.1415927f) {
                k -= 6.2831855f;
            } else if (k < -3.1415927f) {
                k += 6.2831855f;
            }
            if (fabsf_ee(k) < 0.7853982f) {
                ang = wrap_h(3.1415927f + ang);
                k = ang - c->f50.y;
                if (k > 3.1415927f) {
                    k -= 6.2831855f;
                } else if (k < -3.1415927f) {
                    k += 6.2831855f;
                }
                if (fabsf_ee(k) < 0.7853982f) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

//@ func_00153420 0x153420
void func_00153420(Chara *o, Chara *p) {
    Mov *mo = &o->m;
    Mov *mp = &p->m;
    func_001529E0(o, 0);
    func_001529E0(p, 0);
    if (p->f14E < 2) {
        mo->fA4 = p;
        mo->f95 = 0xFF;
        mo->f96 = 0xFF;
        mp->fA0 = o;
    } else {
        mp->fA4 = o;
        mp->f95 = 0xFF;
        mp->f96 = 0xFF;
        mo->fA0 = p;
    }
    o->m.b9C_2 = 1;
    p->m.b9C_2 = 1;
    if (o->f14E < 2) {
        func_002DC680(&D_004C3F50[o->f14E], p);
    } else if (p->f14E < 2) {
        func_002DC680(&D_004C3F50[p->f14E], o);
    }
    if (o->m.fA4) {
        func_001D51F0(o);
    } else {
        func_001D51F0(p);
    }
    grab_end(o);
    grab_end(p);
    o->f159 = 0;
    p->f159 = 0;
    func_001D5210(o, p);
    func_001D5210(p, o);
}

//@ func_00153650 0x153650
void func_00153650(Chara *o, Vec *v) {
    Mov *mv = &o->m;
    v->y = 0.0f;
    vu0Normalize(v, v);
    mv->f58 = func_00137080(v->x, v->z);
    func_001522C0(o);
}

//@ func_001536D0 0x1536d0
void func_001536D0(Chara *o) {
    func_00156EB0(o, 0x78);
}

//@ func_001536F0 0x1536f0
void func_001536F0(Chara *o) {
    Mov *mv = &o->m;
    vu0ScaleVector(&mv->v10, &o->f70, -1.0f);
    mv->f4C = 3.0f;
    func_00156EB0(o, 0x2A);
    o->m.f44 = 10.0f;
    o->m.b9C_1 = 1;
}

int func_0029D1A0(Chara *o, void *b);
int func_0029D860(Chara *o, int k, f32 *out);
void func_002AF8A0(QVec *pos, int a, int b, f32 f);

/* f194 read as u16 (lhu) */
inline int chr_busy(Chara *o) {
    return o->f157 || o->f194;
}

/* knock-back by a hit: direction from v (y = 0, normalised; facing unless keep_dir),
   sound / effect, action 0x5D / 0x64 / 0x10 (unless no_act), Mov f4C = q->f07 and the
   speed factor f54 from the animation length; returns 0 when the effect path ran.
   "o->f1B8 = o->f1B8 - k" (not -=, which sign-extends k as s16) */
//@ func_00153770 0x153770
int func_00153770(Chara *o, void *b, Atk *q, Vec *v, int k, int keep_dir, int no_act) {
    Mov *mv = &o->m;
    int r = 1;
    int s;
    u16 id;
    int a;
    f32 t;
    v->y = 0.0f;
    vu0Normalize(v, v);
    if (!keep_dir) {
        mv->f58 = func_00137080(v->x, v->z);
    }
    if (mv->f30->f18 & 0x8000000) {
        func_002AF8A0(&o->f90, 2, 0x10, 500.0f);
        if (!no_act) {
            func_00156EB0(o, 0x5D);
        }
    } else {
        if (b) {
            s = func_0029D1A0(o, b);
        } else {
            s = 0;
        }
        if ((q->f28 & 0x8000000) && !chr_busy(o)) {
            int f;
            id = 0x64;
            if (func_0016B230(o)) {
                f = 0x200;
            } else {
                f = 0;
            }
            SPR(int, 0xD60) = 1;
            func_001CE7B0(6, &o->f90, v, f);
            if (q->f28 & 0x40000000) {
                a = 0;
            } else {
                a = 3;
            }
            r = 0;
        } else {
            id = 0x10;
            a = 2;
        }
        func_002AF8A0(&o->f90, a, 0x10, 500.0f);
        if (!no_act) {
            func_00156EB0(o, id);
        }
        o->b19D_1 = 1;
        vu0ScaleVector(&mv->v10, v, -1.0f);
        mv->f4C = q->f07;
        if (s) {
            mv->f54 = 1.5f;
        } else {
            Mot20 *e = &o->f110->f08[mv->f30->f00];
            Anm20 *x;
            int n;
            s16 h;
            if (e->f1C & 0x40000000) {
                x = &D_004C7838[0][e->f02];
            } else if (e->f1C & 0x80000000) {
                x = &D_004C45E8[o->f110->f1C].f50[e->f02];
            } else {
                x = &D_004C45E8[o->f110->f1C].f00[e->f02];
            }
            n = x->f00->f8;
            h = ((s16)k / 2 > 10) ? 10 : (s16)k / 2;
            mv->f54 = (f32)n / (f32)(n + h / 2);
        }
    }
    if (func_0029D860(o, k, &t)) {
        func_0016B370(o, t);
    }
    if (o->f110->f1C == 0x3A) {
        o->f1B8 = o->f1B8 - k;
    }
    return r;
}

void func_001D36F0(Chara *c);
/* rand_sp() without the "& 0xFFFF": "rand_raw() % 2" gives the original's srl 16 / andi 1
   (with rand_sp() the andi 0xFFFF stays in front of the andi 1) */
inline u32 rand_raw(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return SPR(u32, 0x15C) >> 16;
}
typedef struct { u8 pad[0x82]; u16 f82; } E82;
//@ func_00153B50 0x153b50
static int func_00153B50(Chara *o, HitPrm *p, u8 k, Vec *v, Atk *q, int f, int *out) {
    Mov *mv = &o->m;
    int id = p->f0C;
    Mot20 *e = &o->f110->f08[id];
    if (!(o->m.f30->f18 & 0x8000000)) {
        func_00156EB0(o, (u8)k + 0x2C);
        v->y = 0.0f;
        vu0Normalize(v, v);
        vu0ScaleVector(&mv->v10, v, -1.0f);
        if (e->f18 & 0x20) {
            mv->f4C = p->f0A;
            if (p->f0B) {
                o->m.f44 = p->f0B;
                o->m.b9C_1 = 1;
            }
        } else {
            mv->f4C = 12.0f;
            o->m.f44 = 10.0f;
            o->m.b9C_1 = 1;
        }
        return 1;
    } else {
        Chara *c = o->m.fA8;
        E82 *r = (E82 *)&D_004E5BE0.e[c->f178];
        u32 fl = q->fB8;
        u16 h;
        if (fl & 0x800) {
            h = 1;
        } else if (r) {
            h = r->f82;
        }
        if ((fl & 2) || h == 0) {
            Mov *cm = &c->m;
            if (fl & 0x800) {
                func_00156EB0(c, rand_raw() % 2 + 0x18);
                func_001D36F0(c);
            } else if (!(cm->f30->f18 & 0x40020)) {
                func_00156EB0(c, 8);
            }
            func_00156EB0(o, (u8)k + 0x2C);
            v->y = 0.0f;
            vu0Normalize(v, v);
            vu0ScaleVector(&mv->v10, v, -1.0f);
            if (e->f18 & 0x20) {
                mv->f4C = p->f0A;
                if (p->f0B) {
                    o->m.f44 = p->f0B;
                    o->m.b9C_1 = 1;
                }
            } else {
                mv->f4C = 12.0f;
                o->m.f44 = 10.0f;
                o->m.b9C_1 = 1;
            }
            return 1;
        }
        if (f) {
            mv->f64 = 5.0f;
            *out = 1;
        } else {
            func_00156EB0(o, (u8)k + 0x5E);
        }
        return 0;
    }
}

//@ func_00153ED0 0x153ed0
static int func_00153ED0(Chara *o, Chara *p, Atk *q) {
    Act *a = o->m.f30;
    int n;
    if (p == NULL) {
        return 0;
    }
    if (p->f17E != 2) {
        return 0;
    }
    if (a->f18 & 0x8040020) {
        return 0;
    }
    if (q->fB8 & 0x26C) {
        n = p->f17F * 100 / 6;
    } else {
        n = p->f17F * 100 / 3;
    }
    if (rand_sp() % 100 < n) {
        return 1;
    }
    return 0;
}

//@ func_00153FF0 0x153ff0
static void func_00153FF0(Chara *o, HitPrm *p, Vec *v) {
    Mov *mv = &o->m;
    v->y = 0.0f;
    vu0Normalize(v, v);
    vu0ScaleVector(&mv->v10, v, -1.0f);
    mv->f4C = p->f08;
}

//@ func_00154070 0x154070
static void func_00154070(Chara *o, Chara *p, HitPrm *prm, Vec *v) {
    Mov *mv = &o->m;
    v->y = 0.0f;
    vu0Normalize(v, v);
    vu0ScaleVector(&mv->v10, v, -1.0f);
    mv->f4C = prm->f08;
    func_00156EB0(o, 0x13);
    o->f15C = 0;
    o->f172 = p->f17F * 60;
    o->f174 = p->f17F * 60;
    if (p->f17F > 2) {
        func_0025C020(0x10, o);
    } else {
        func_0025C020(0xF, o);
    }
}

inline u16 remap_id(Chara *o, u16 id) {
    if (((Big4E5BE0 *)&D_004E5BE0)->e[o->f178].data[0xAB] > 0) {
        if (id == 0x22) return 0x13;
        if (id == 0x23) return 0x14;
    }
    return id;
}
//@ func_00154180 0x154180
static void func_00154180(Chara *o, HitPrm *p, Vec *v, u8 k) {
    Mov *mv = &o->m;
    u16 id;
    v->y = 0.0f;
    vu0Normalize(v, v);
    vu0ScaleVector(&mv->v10, v, -1.0f);
    mv->f4C = p->f0A;
    id = p->f0E + k;
    func_00156EB0(o, remap_id(o, id));
    if (p->f0B) {
        o->m.f44 = p->f0B;
        o->m.b9C_1 = 1;
    }
}

//@ func_001542D0 0x1542d0
static int func_001542D0(Chara *o, Chara *p, Life *q) {
    if (o->f110->f1C != 0x3A) return 0;
    if (p && p->b19C_1) return 1;
    if (o->f1B8 <= 0) return 1;
    return 0.25f >= (f32)q->f82 / (f32)q->f80;
}

/* The model object a character points to (Chara.f11C, and WSlot.f44); func_00156450. */
typedef struct { u8 pad[0x29]; u8 f29; } MdlCnt;               /* f29 = number of parts */
typedef struct { QVec v0; f32 f10, f14, f18; u8 pad1C[0x70 - 0x1C]; } MdlSrc;
typedef struct { f32 x, y, z; u8 padC[4]; QVec v10; } MdlDst;
typedef struct {
    f32 f0;             /* 0x210 */
    f32 f4;             /* 0x214 */
    MdlDst *f8;         /* 0x218 */
    u8 padC;
    u8 fD;              /* 0x21D */
    u8 fE;              /* 0x21E */
} MdlSub;
typedef struct {
    u8 pad000[0x1E8];
    MdlCnt *f1E8;
    MdlCnt *f1EC;
    u8 pad1F0[0x204 - 0x1F0];
    u32 f204;           /* 0x204 (func_00159A80: < 2 = no effects) */
    MdlSrc *f208;
    s8 b20C_0 : 1;
    s8 b20C_1 : 1;
    u8 pad20D[3];
    MdlSub s210;
} Mdl;
#define MDL(o) ((Mdl *)(o)->f11C)
/* Chara + 0x290 + k * 0x70: two weapon slots. */
typedef struct {
    u8 pad00[0x44];
    Mdl *f44;
    u8 pad48[4];
    s8 b4C_0 : 1;
    s8 b4C_1 : 1;
    s8 b4C_2 : 1;
    u8 pad4D[0x70 - 0x4D];
} WSlot;
#define WSL(o) ((WSlot *)(o)->pad290)

/* weapon slot i of a character (Chara + 0x290 + i * 0x70; the address o + i * 0x70 first) */
#define WSLOT(o, i) ((WSlot *)((o)->pad290 + (i) * 0x70))
void func_0016D940(WSlot *w);
int func_00164CD0(Chara *o, int v);

inline void set_b19D_0(Chara *o, int v) {
    o->b19D_0 = v;
}

/* the animation record of action a (the three tables of mot_last); the index read first in
   the two D_004C45E8 arms */
inline Anm20 *mot_anm(Chara *o, Act *a) {
    Mot20 *e = &o->f110->f08[a->f00];
    Anm20 *x;
    if (e->f1C & 0x40000000) {
        x = &D_004C7838[0][e->f02];
    } else if (e->f1C & 0x80000000) {
        int n = e->f02;
        x = &D_004C45E8[o->f110->f1C].f50[n];
    } else {
        int n = e->f02;
        x = &D_004C45E8[o->f110->f1C].f00[n];
    }
    return x;
}

void func_0024E7C0(Chara *o, HitPrm *p);
void func_001692B0(Chara *o, QVec *v, int k);
void func_0015EB70(Chara *o, Chara *p, Atk *q, s16 dmg, int f4, int f5, int f6);  /* asm; parked: nonmatching/tu_00151020/func_0015EB70.c */
extern MotSet D_004C6690;
/* the motion record of action id (an inline: the record pointer gets the lower register) */
inline Mot20 *mot_rec(Chara *o, u16 id) {
    return &o->f110->f08[id];
}
/* character i of side s (D_00484350[s * 3 + 0x89 + i]); the base written into the inline's
   own parameter, so the front end leaves it in the loop and the back end hoists it after the
   loop's constants */
inline Chara *side_ch(int s, int i) {
    s = s * 3 + 0x89;
    return &D_00484350[i + s];
}
inline void set_b19D_3(Chara *o, int v) {
    o->b19D_3 = v;
}
inline void set_b19F_4(Chara *o, int v) {
    o->b19F_4 = v;
}
/* remap_id with the record pointer in a local (ori 0xFD60 kept, the 0xAB offset in the lbu) */
inline u16 remap_e(Chara *o, u16 id) {
    Obj4F5940 *e = &D_004E5BE0.e[o->f178];
    if (e->data[0xAB] > 0) {
        if (id == 0x22) return 0x13;
        if (id == 0x23) return 0x14;
    }
    return id;
}
/* the hit reaction: pushed away from v with speed p->f08, the action p->f0C + k (remapped;
   0x1A / 0x20 / 0x92 have random variants), the vertical speed p->f09 and the animation
   speed f54 from the animation length and the hit strength h. A macro: the vu0 inlines and
   mot_anm would be calls inside an inline. */
#define HIT_REACT(o, p, v, k, h) { \
    Mov *mv_ = &(o)->m; \
    s16 hh = (h); \
    u16 id; \
    (v)->y = 0.0f; \
    vu0Normalize((v), (v)); \
    vu0ScaleVector(&mv_->v10, (v), -1.0f); \
    mv_->f4C = (p)->f08; \
    id = remap_e((o), (p)->f0C + (u8)(k)); \
    if (id == (p)->f0C) { \
        if ((p)->f0C == 0x1A) { \
            if (rand_sp() % 100 < 50) { \
                id = 0x7C; \
            } \
        } else if ((p)->f0C == 0x20) { \
            u32 r_ = rand_sp() % 100; \
            if (r_ < 33) { \
                id = 0x7E; \
            } else if (r_ < 66) { \
                id = 0x90; \
            } \
        } else if ((p)->f0C == 0x92) { \
            if (rand_sp() % 100 < 50) { \
                id = 0x94; \
            } \
        } \
    } \
    func_00156EB0((o), id); \
    if ((p)->f09 && (mv_->f30->f18 & 0x20)) { \
        (o)->m.f44 = (p)->f09; \
        (o)->m.b9C_1 = 1; \
    } \
    if (!(mv_->f30->f18 & 0x8000420)) { \
        int n_ = mot_anm((o), mv_->f30)->f00->f8; \
        s16 d_ = ((s16)hh / 2 > 25) ? 25 : (s16)hh / 2; \
        mv_->f54 = (f32)n_ / (f32)(n_ + d_); \
    } \
}
/* knocked down: pushed away from v, action k + 0x2C */
#define HIT_FALL(o, v, k) { \
    Mov *mv_ = &(o)->m; \
    (v)->y = 0.0f; \
    vu0Normalize((v), (v)); \
    vu0ScaleVector(&mv_->v10, (v), -1.0f); \
    mv_->f4C = 3.0f; \
    func_00156EB0((o), (u8)(k) + 0x2C); \
    (o)->m.f44 = 10.0f; \
    (o)->m.b9C_1 = 1; \
}
/* a character o hit by p (prm = the attack record, v = the push direction, h = the hit
   strength, f = guard): k = hit from behind (v against the facing f70); the life record's
   flags, a boss's (func_001542D0) weapon release and effect, then the reaction - the grab
   (func_00153B50), a stagger timer (func_00153FF0), a counter (func_00153ED0 / func_00154070)
   or by the action flags one of func_00154180 / func_00152330 / func_00152820 / func_00152760 /
   func_00152480, the guard (Mov f64 = 5, *done) or HIT_REACT / HIT_FALL; then f54 from the
   record's frame count (f28 0x10000), the side's three helpers' f160 capped at 30 and
   func_0015EB70 (not for bit 19C.7). Returns func_00153B50's result, else 0. */

//@ func_00154380 0x154380
int func_00154380(Chara *o, Chara *p, HitPrm *prm, Vec *pos, Vec *v, s16 h, int f) {
    int done = 0;
    Mov *mv = &o->m;
    Act *a = o->m.f30;
    Atk *q = (Atk *)&D_004E5BE0.e[o->f178];
    int r = 0;
    int flag = 0;
    u8 k;
    int i;
    Vec w;
    k = !(0.0f < vu0InnerProduct(&o->f70, v));
    if (q->fB8 & 2) {
        o->f172 = 0;
    }
    if (prm->f2C & 0x400) {
        o->f172 = 0;
    }
    if (prm->f1C & 8) {
        func_0024E7C0(o, prm);
    }
    if (o->b19D_3) {
        set_b19D_3(o, 0);
    }
    if (func_001542D0(o, p, (Life *)q)) {
        o->f110 = &D_004C6690;
        flag = 1;
        set_b19D_0(o, 0);
        for (i = 0; i < 4; i++) {
            if (WSLOT(o, i)->b4C_0) {
                func_0016D940(WSLOT(o, i));
            }
        }
        o->f158 = 0x6C;
        func_00164CD0(o, 0);
        if (o->f11C) {
            func_001692B0(o, &w, 0x15);
            SPR(int, 0xD60) = 1;
            func_001CE720(8, &w, v, 0);
        }
    }
    if ((u32)(o->f118 - 0x3D) < 3) {
        func_002EB0E0(o->f14E, 0x229);
        return 0;
    }
    if (o->m.fA8) {
        r = func_00153B50(o, prm, k, v, q, f, &done);
    } else if (o->f172 > 0) {
        func_00153FF0(o, prm, v);
    } else if (!(q->fB8 & 2) && func_00153ED0(o, p, q)) {
        func_00154070(o, p, prm, v);
    } else {
        u32 fl2 = prm->f2C;
        int m = fl2 & 0x400;
        if (m) {
            if (a->f18 & 0x20) {
                func_00154180(o, prm, v, k);
            } else HIT_REACT(o, prm, v, k, h)
        } else {
            u32 fl = a->f18;
            if (!(fl & 0x60) && flag) {
                func_00152330(o);
            } else if (o->b19C_5) {
                func_00152820(o, a, prm, q->fB8 & 2, k);
            } else if (q->fB8 & 2) {
                if (fl & 0x20) {
                    func_00154180(o, prm, v, k);
                } else if ((fl & 0x40) && (fl2 & 2)) {
                    func_00152760(o, a, prm);
                } else {
                    func_00152480(o, prm, k, v);
                }
            } else if (f) {
                mv->f64 = 5.0f;
                done = 1;
            } else if (fl & 0x20) {
                func_00154180(o, prm, v, k);
            } else if ((fl & 0x40000) && !m) {
                if (mot_rec(o, prm->f0C)->f18 & 0x400) HIT_REACT(o, prm, v, k, h)
                else HIT_FALL(o, v, k)
            } else if ((fl & 0x40) && (fl2 & 2)) {
                func_00152760(o, a, prm);
                o->f190 = 10;
            } else HIT_REACT(o, prm, v, k, h)
        }
    }
    if (prm->f28 & 0x10000) {
        Act *b = mv->f30;
        u32 c;
        if (!(b->f18 & 0x8000420) && !done && (c = prm->f15)) {
            u32 n = mot_anm(o, b)->f00->f8;
            mv->f54 = (f32)n / (f32)c;
        }
    }
    if (o->f14E < 2 && !done) {
        for (i = 0; i < 3; i++) {
            Chara *c = side_ch(o->f14E, i);
            if (c && c->b198_1 && c->f15A != 2 && c->f15A != 3 && c->f160 > 30.0f) {
                c->f160 = 30.0f;
                break;
            }
        }
    }
    if (!o->b19C_7) {
        func_0015EB70(o, p, (Atk *)prm, h, o->b19F_4, (q->fB8 & 2) && !o->b19F_4, f);
        set_b19F_4(o, 0);
    }
    return r;
}

//@ func_00155610 0x155610
void func_00155610(Chara *o, Chara *p, HitPrm *prm, Vec *v) {
    Mov *mv = &o->m;
    Vec d;
    int i;
    Mot30 *r;
    MotSet *t = o->f110;
    Act *a = o->m.f30;
    u16 id = a->f00;
    r = t->f0C;
    for (i = 0; i < t->f04->f0C; i++, r++) {
        if (r->f26 == a->f00) {
            id = r->f02;
            break;
        }
    }
    vu0SubVector(&d, v, &o->f90);
    d.y = 0.0f;
    d.w = 0.0f;
    vu0Normalize(&o->f1D0, &d);
    func_00156EB0(o, id);
    func_00164B50(o);
    func_00164B50(p);
    mv->fA0 = p;
    p->m.fA4 = o;
    p->m.f95 = prm->f08;
    p->m.f96 = prm->f09;
}

//@ func_00155730 0x155730
static void func_00155730(Chara *o, HitPrm *p, Vec *v) {
    Mov *mv = &o->m;
    o->m.b9C_0 = 1;
    vu0CopyVector(&mv->v10, v);
    mv->f4C = p->f08;
    vu0CopyVector(&o->f1D0, &mv->v10);
    func_00156EB0(o, p->f10);
    if (p->f09) {
        o->m.f44 = p->f09;
        o->m.b9C_1 = 1;
    }
}

//@ func_001557E0 0x1557e0
static int func_001557E0(Chara *o, f32 a, f32 b) {
    Vec t;
    o->m.f48 = b * a;
    vu0ScaleVector(&t, &o->f70, o->m.f48);
    vu0AddVector(&o->f40, &o->f40, &t);
    return 0;
}

/* Chara + 0xD0 (0x40 bytes, types.h pad0D0): ground / landing block */
typedef struct {
    u8 pad00[0x10];
    f32 f10;            /* 0xE0 ground height */
    u8 pad14[4];
    u8 b18_0 : 1;       /* 0xE8 */
    u8 b18_1 : 1;
    u8 pad19[4];
    u8 f1D;             /* 0xED ambience slot (StgAmbient's D_0058E1A0; func_0015AEF0) */
    u8 pad1E[2];
    Vec f20;            /* 0xF0 */
    u8 pad30[0x10];
} Gnd;
#define GND(o) ((Gnd *)(o)->pad0D0)
/* effect parameter records (0x48 bytes) at D_0039C4F0 + 0x10; the index is added inside the
   inline (two addiu: + 0x10, + i * 0x48) */
typedef struct {
    u8 pad00[0x30];
    u32 f30;            /* 0x30 flags (func_00159A80) */
    u8 pad34[0x44 - 0x34];
    u8 f44;             /* 0x44 length along the part's axis */
    u8 pad45[3];
} Rec48;
#define FXT ((Rec48 *)((u8 *)D_0039C4F0 + 0x10))
inline Rec48 *fx(Rec48 *t, int i) {
    return &t[i];
}
inline void mv_b7(Mov *mv, int v) {
    mv->b9C_7 = v;
}
/* identity: keeps a pointer opaque to copy propagation (the original kept g = o + 0xD0 in a0
   and formed g + 0x20 for the VU0 block, the bit test reads 0xE8(o)) */
static inline void *vp(void *a) {
    return a;
}
/* jump speed from the unit record (+0x94), scaled near the scratchpad target; called twice.
   s before a (a0 = g, a1 = s); the distance block is the vu0.h macro (a float-returning helper
   is not inlined inside an inline) */
static inline f32 jump_v(Gnd *g, Obj4F5940 *r) {
    E80 *s = (E80 *)(r->data + 0x80);
    Gnd *a = vp(g);
    if (g->b18_1 == 1) {
        f32 d;
        VU0_DISTANCE2XZ(d, &a->f20, SPR_VEC);
        if (d < 100.0f) {
            return 0.75f * s->f14;
        }
        return 0.25f * s->f14;
    }
    return s->f14;
}
/* gravity / landing step: f12 = dt, f13 = gravity; 1 = landed */
//@ func_00155830 0x155830
static int func_00155830(Chara *o, f32 dt, f32 g) {
    Vec tmp;
    Vec p;
    Vec w;
    Mov *mv = &o->m;
    int f;
    if (o->f118 < 0x3C && mv->f30->f00 == 0xB) {
        if (o->f13C & 0x100000) {
            mv->f44 = jump_v(GND(o), &D_004E5BE0.e[o->f178]);
        }
    } else if (o->f118 == 0x3C && mv->f30->f00 == 0xF && (o->f13C & 0x10000)) {
        mv->f44 = jump_v(GND(o), &D_004E5BE0.e[o->f178]);
    }
    o->f40.y -= mv->f44 * dt;
    mv->f44 -= g * dt;
    if (!(-25.0f <= mv->f44)) {
        mv->f44 = mv->f44 > -30.0f ? mv->f44 : -30.0f;
        f = 1;
    } else {
        f = 0;
    }
    vu0AddVector(&tmp, &o->f40, &o->f80);
    {
        /* read before the test: lwc1 0xE0 in the delay slot of the first bc1f */
        f32 h = GND(o)->f10;
        if (mv->f44 < -0.0001f && o->f40.y > 0.0001f + h) {
            int fl = mv->f30->f18 & 0x800;
            int hit;
            o->f40.y = h;
            hit = 0;
            if (mv->f30->f18 & 0x40) {
                mv->f44 = 0.0f;
                mv->f48 = 0.0f;
                mv_b1(mv, 0);
                if (!o->f181) {
                    func_001D71F0(o);
                }
            } else if (f) {
                hit = 1;
                func_001511E0(o);
                if (!o->f181) {
                    func_001D7060(o);
                }
            } else {
                hit = 1;
                func_00151020(o);
                if (!o->f181) {
                    func_001D7060(o);
                }
            }
            if (fl && hit && o->f16C) {
                Rec48 *a = fx(FXT, 21);
                Eff *e;
                if (o->f11C) {
                    vu0CopyVector(&p, &o->f90);
                } else {
                    vu0CopyVector(&p, &o->f40);
                }
                e = func_001776A0();
                func_001B3410(e, a, &p, &o->f70, o->f16C);
                o->f16C = 0;
            }
            if (o->f118 == 0x3C && o->f11C && !mv->b9C_7) {
                Chara *c = o->m.fAC;
                if (c) {
                    Eff *e;     /* declared before a: a s1, e s3 */
                    Rec48 *a;
                    void *m;
                    a = fx(FXT, 20);
                    e = func_001776A0();
                    m = func_00169350(o, 0x11);
                    vu0ApplyMatrix(&w, m, (void *)0x70000030);
                    func_001B3410(e, a, &w, &o->f70, c);
                }
            }
            mv_b7(mv, 0);
            return 1;
        }
    }
    return 0;
}

//@ func_00155D60 0x155d60
static int func_00155D60(Chara *o, f32 dt) {
    Vec t;
    Vec u;
    Mov *mv = &o->m;   /* kept in a1; &mv->v20 = a1 + 0x20 */
    if (o->m.f48 > 0.0001f) {
        vu0ScaleVector(&t, &mv->v20, o->m.f48 * dt);
    } else {
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        t.w = 0.0f;
    }
    if (vu0Distance2XZ(mv, SPR_VEC) > 0.0001f) {
        vu0ScaleVector(&u, mv, dt);
        vu0AddVector(&t, &t, &u);
    }
    vu0AddVector(&o->f40, &o->f40, &t);
    return 1;
}

//@ func_00155E60 0x155e60
static int func_00155E60(Chara *o, f32 dt) {
    Mov *mv = &o->m;
    Vec t;
    if (mv->f4C < 0.0001f) return 1;
    vu0ScaleVector(&t, &mv->v10, mv->f4C * dt);
    vu0AddVector(&o->f40, &o->f40, &t);
    if (!(mv->f30->f18 & 0x20)) mv->f4C *= 0.5f;
    return 1;
}

//@ func_00155F00 0x155f00
static int func_00155F00(Chara *o, f32 dt) {
    Mov *mv = &o->m;
    Vec d;
    Chara *q = o->m.fA0;
    if (q) {
        vu0SubVector(&d, &o->f40, &q->f40);
        vu0Normalize(&d, &d);
        vu0ScaleVector(&d, &d, 120.0f);
        vu0AddVector(&o->f40, &q->f40, &d);
        mv->f58 = vu0Micro30(d.x, d.z);
        {
            f32 a = mv->f58;
            a += 3.1415927f;
            if (a > 3.1415927f) {
                a -= 6.2831855f;
            }
            mv->f58 = a;
        }
        mv->b9C_0 = 1;
    } else {
        q = mv->fA4;
        if (q) {
            if (q->f188 > 0) {
                vu0SubVector(&d, &o->f40, &q->fA0);
            } else {
                vu0SubVector(&d, &o->f40, &q->f40);
            }
            vu0Normalize(&d, &d);
            vu0ScaleVector(&d, &d, 120.0f);
            if (q->f188 > 0) {
                vu0AddVector(&o->f40, &q->fA0, &d);
            } else {
                vu0SubVector(&d, &o->f40, &q->f40);
            }
            mv->f58 = vu0Micro30(d.x, d.z);
            {
                f32 a = mv->f58;
                a += 3.1415927f;
                if (a > 3.1415927f) {
                    a -= 6.2831855f;
                }
                mv->f58 = a;
            }
            mv->b9C_0 = 1;
        }
    }
    return 1;
}

//@ func_00156190 0x156190
static int func_00156190(Chara *o, void *a1) {
    Mov *mv = &o->m;
    Chara *p = o->m.fA0;
    int r;
    if (p != NULL) {
        if (p->m.fA4 != o) return r;
        func_001D37B0(p, o, a1, &o->f70, &o->f90, 0, 0, 0, 0, 0);
        func_00155730(mv->fA0, a1, &o->f70);
        r = func_0016AF20(o);
    }
    return r;
}

//@ func_00156230 0x156230
static void func_00156230(Chara *o) {
    Chara *p = func_0016B030(o);
    func_001D59D0(o, p, o->m.f30->f18 & 0x800);
    if (p->f11C) {
        vu0CopyVector(&o->f40, &o->f90);
        o->f40.y += o->f114->f80.x;
        o->m.f44 = -5.0f;
    }
    vu0CopyVector(&o->fB0, &p->f90);
    vu0CopyVector(&o->fA0, &p->f40);
}

//@ func_001562D0 0x1562d0
void func_001562D0(Chara *o, f32 f) {
    Mov *mv = &o->m;
    u32 fl = o->f13C;
    if ((fl & 0x4000000) || (fl & 0x8000000) || (fl & 0x10000000) || (fl & 0x20000000)) {
        mv->f48 += f;
        mv->f48 = (mv->f48 > 12.0f) ? 12.0f : mv->f48;
    }
}

//@ func_00156350 0x156350
void func_00156350(Chara *o, Vec *out) {
    vu0ScaleVector(out, &o->f80, o->f60.x);
    o->f40.x += out->x;
    o->f40.z += out->z;
    vu0CopyVector(&o->f80, SPR_VEC);
}

//@ func_001563B0 0x1563b0
static f32 func_001563B0(Chara *o, Mov *mv) {
    if (o->f118 < 0x3C) {
        if (mv->f34->f00 == 0xB && mv->f30->f00 == 0xC) {
            return mv->f44;
        }
    } else if (o->f118 == 0x3C) {
        if (mv->f34->f00 == 0xF && mv->f30->f00 == 0x10) {
            return mv->f44;
        }
    }
    return mv->f30->f06;
}

/* fmodf(x, 2 pi) wrapped into -pi..pi; a macro, so every test calls func_00137098 again.
   The second test is written `-pi >= a` (c.lt.s -pi, a; bc1t), the wrap_h form (wrap study). */
#define MDL_FMOD(x) func_00137098((x), 6.2831855f)
#define MDL_WRAP(x) ((3.1415927f < MDL_FMOD(x)) ? MDL_FMOD(x) - 6.2831855f : ((-3.1415927f >= MDL_FMOD(x)) ? 6.2831855f + MDL_FMOD(x) : MDL_FMOD(x)))

/* the source parts of a model copied into its draw parts, the three angles wrapped;
   i declared before dst / src (the counter takes the higher s-register) */
static inline void mdl_sync(Mdl *m, f32 f) {
    int i;
    MdlDst *dst = m->s210.f8;
    MdlSrc *src = m->f208;
    u8 n;
    m->s210.f0 = m->s210.f4 = f;
    m->s210.fD = 0;
    m->s210.fE = 1;
    n = (m->b20C_1 ? m->f1EC : m->f1E8)->f29;
    for (i = 0; i < n; i++) {
        vu0CopyVector(&dst->v10, &src->v0);
        dst->x = MDL_WRAP(src->f10);
        dst->y = MDL_WRAP(src->f14);
        dst->z = MDL_WRAP(src->f18);
        src++;
        dst++;
    }
}

/* the early return gives the epilogue's restore order (lwc1 f22 before lq s7); the slot
   pointer w is a real local, so `w->f44` keeps `addiu a0, s5, 0x290` while the bit test
   folds to 0x2DC(s5); src is reused for the first part's y (the lwc1 after the first store) */
//@ func_00156450 0x156450
static void func_00156450(Chara *o) {
    Mov *mv = &o->m;
    u32 i;
    u8 n;
    MdlDst *dst = MDL(o)->s210.f8;
    MdlSub *s = &MDL(o)->s210;
    MdlSrc *src = MDL(o)->f208;
    MdlDst *d;
    WSlot *w;
    if (!src) {
        return;
    }
    s->f0 = s->f4 = func_001563B0(o, mv);
    s->fD = (mv->f34->f18 & 0x40000000) != 0;
    s->fE = (mv->f30->f18 & 0x8000000) != 0;
    n = (MDL(o)->b20C_1 ? MDL(o)->f1EC : MDL(o)->f1E8)->f29;
    for (i = 0; i < n; i++) {
        vu0CopyVector(&dst->v10, &src->v0);
        dst->x = MDL_WRAP(src->f10);
        dst->y = MDL_WRAP(src->f14);
        dst->z = MDL_WRAP(src->f18);
        src++;
        dst++;
    }
    src = MDL(o)->f208;
    d = s->f8;
    d->v10.x = 0.0f;
    d->v10.y = src->v0.y;
    d->v10.z = 0.0f;
    d->v10.w = 1.0f;
    if (mv->f30->f0A != 0xFFFF) {
        w = &WSL(o)[0];
        if (w->b4C_2) {
            mdl_sync(w->f44, s->f4);
        }
    }
    if (mv->f30->f08 != 0xFFFF) {
        w = &WSL(o)[1];
        if (w->b4C_2) {
            mdl_sync(w->f44, s->f4);
        }
    }
}

void func_001D5000(Chara *o);                  /* tu_001D34B0.c */
void func_001D5150(Chara *o);                  /* tu_001D34B0.c */
void func_001D51D0(Chara *o);                  /* tu_001D34B0.c */
void func_00148DC0(void *inst, void *mdl);     /* tu_00147B30.c */
void func_002DCC40(Chara *o);                  /* tu_002DC670.c */
inline void set_b19F_3(Chara *o, int v) {
    o->b19F_3 = v;
}
static void func_00158D40(Chara *o, u8 kind, u8 k);

/* One step after a character's action change: the speed and the callbacks of the old and new
   action's flags, the players' looped sound, and a clone called up by the action's attack */
//@ func_00156AF0 0x156af0
void func_00156AF0(Chara *o) {
    Mov *mv = &o->m;
    Act *b = o->m.f34;
    Act *a = o->m.f30;
    Atk *q = a->f14;
    Atk *bq;
    if (q && (b->f18 & 0x20)) {
        if (q->f28 & 1) {
            mv->f44 = 0.0f;
        } else if (q->f28 & 0x80) {
            if (!(mv->f44 <= 0.0f)) {
                mv->f44 *= 0.5f;
            } else {
                mv->f44 = 0.0f;
            }
        }
    }
    bq = b->f14;
    if (q && bq && (bq->f28 & 0x80) && (q->f28 & 1)) {
        mv->f44 = 0.0f;
    }
    if (!(b->f18 & 0x40) && (a->f18 & 0x40)) {
        mv->f4C = 0.0f;
        func_001D5000(o);
    }
    if (!(b->f18 & 0x200000) && (a->f18 & 0x200000)) {
        func_001D5150(o);
    }
    if ((b->f18 & 0x200000) && !(a->f18 & 0x200000)) {
        func_001D51D0(o);
    }
    if (o->f14E < 2) {
        if (o->f128 == -1) {
            if ((u32)(a->f00 - 0x6D) < 2) {
                int id = func_002EACD0(0x23A, 0, &o->f40);
                o->f128 = id;
                if (id != 0x107) {
                    func_002E9E20(id, 270.0f, 600.0f, 2000.0f, 2250.0f, 1.0f);
                }
            }
        } else if (a->f00 != 0x6D && a->f00 != 0x6E) {
            if (o->f128 != 0x107) {
                func_002E9ED0(o->f128);
            }
            o->f128 = -1;
        }
        if (o->f11C) {
            if (b && b->f14 && (b->f14->f1C & 1)) {
                func_00148DC0((void *)o->f11C, *(void **)(o->f11C + 0x1E8));
            }
            if (b && (b->f1C & 0x20000)) {
                func_00148DC0((void *)o->f11C, *(void **)(o->f11C + 0x1E8));
            }
        }
    }
    if (q && !o->b19C_7) {
        if (q->f2C & 0x1000000) {
            func_002EB0E0(o->f14E, 0x239);
        }
        if (o->f14E < 2) {
            if (q->f2C & 0x40000000) {
                int i;
                for (i = 0; i < 3; i++) {
                    Chara *c = side_ch(o->f14E, i);
                    if (c && !c->b198_1) {
                        func_00158D40(o, 2, i);
                        o->f196 = 1;
                        break;
                    }
                }
            }
            if (q->f2C & 0x40) {
                o->f157 = 0;
                o->f194 = 0;
            }
        }
    }
    if (!(a->f18 & 0x800)) {
        set_b19F_3(o, 0);
    }
    func_002DCC40(o);
}

#define MV_LOOPS(mv) (*(int *)(mv)->pad40)
#define MV_T5C(mv) (*(f32 *)(mv)->pad5C)
#define ACT_NEXT(a) (*(u16 *)&(a)->pad02[2])
#define MV_H98(mv) (*(u16 *)&(mv)->pad97[1])
#define ANM_F14(x) (*(f32 *)&(x)->pad[0x10])
/* an angle wrapped into -pi..pi (the ternary: the 2 pi add ends with `b +1`) */
#define PI_WRAP(x) ((3.1415927f < (x)) ? (x) - 6.2831855f : ((-3.1415927f >= (x)) ? 6.2831855f + (x) : (x)))
/* MotionManager.c's motion records (MmRec, 0xD0): bit 0 of 0x6C (MmSet s60.bC_0) = the set's
   second table is loaded */
typedef struct { u8 pad00[0x6C]; s8 b6C_0 : 1; u8 pad6D[0xD0 - 0x6D]; } MotRec;
extern MotRec D_004C45D0[];
void func_0016BD30(Chara *o, int pad, int a, int b, int c);
void func_00148F30(Mdl *m, int a, int b);
void func_001693A0(Chara *o);
void func_00156AF0(Chara *o);

inline void set_b9C_5(Mov *mv, int v) {
    mv->b9C_5 = v;
}

inline void mv_b0(Mov *mv, int v) {
    mv->b9C_0 = v;
}

inline void mv_b3(Mov *mv, int v) {
    mv->b9C_3 = v;
}

inline void set_b19F_0(Chara *o, int v) {
    o->b19F_0 = v;
}

inline void set_b19F_6(Chara *o, int v) {
    o->b19F_6 = v;
}

/* the four weapon slots released, func_00164CD0 and the flag 0x19D.0; the caller's counter i */
#define WPN_REL(o, v) \
    for (i = 0; i < 4; i++) { \
        if (WSLOT(o, i)->b4C_0) { \
            func_0016D940(WSLOT(o, i)); \
        } \
    } \
    func_00164CD0(o, v); \
    set_b19D_0(o, v);

/* the facing turned by ang: Mov f58 and Chara f50.y, Mov f50 cleared, bit 9C.0 = v */
inline void turn_to(Chara *o, Mov *mv, f32 ang, int v) {
    f32 d = o->f50.y + ang;
    d = PI_WRAP(d);
    mv->f58 = d;
    o->f50.y = d;
    mv->f50 = 0.0f;
    mv_b0(mv, v);
}

/* a model's blend timer stopped: 1 if it ran */
inline int blend_off(Mdl *m) {
    MdlSub *s = &m->s210;
    if (s->f4 > 0.0f) {
        s->f0 = 0.0f;
        s->f4 = 0.0f;
        return 1;
    }
    return 0;
}

inline f32 ang_wrap(f32 a) {
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

//@ func_00156EB0 0x156eb0
void func_00156EB0(Chara *o, u16 id) {
    int i;
    Mov *mv = &o->m;
    QVec v = {0};
    int skip;
    Anm20 *old;
    Anm20 *x;
    MotSet *ms;
    Mot20 *e;
    Act *a;
    Atk *t;
    f32 ang;
    skip = 0;
    ms = o->f110;
    if (ms->f04->f08 <= id || (e = &ms->f08[id])->f02 == 0xFFFF) {
        return;
    }
    if ((e->f1C & 0x80000000) && !D_004C45D0[ms->f1C].b6C_0) {
        return;
    }
    if (id != 0x55 && id != 0x56) {
        func_00156350(o, &v);
    }
    mv->f34 = mv->f30;
    old = mot_anm(o, mv->f30);
    mv->f30 = (Act *)e;
    a = mv->f34;
    if (a && (!(a->f18 & 0x20) || (a->f18 & 0x800))) {
        if ((a->f18 & 0x800) && !(a->f18 & 0x40) && id != 0x45) {
            mv->f48 = mv->f4C;
        }
    }
    a = mv->f30;
    t = a->f14;
    if (a->f00 == 0x34 || a->f00 == 0x35) {
        mv->f44 = 5.0f;
        mv_b1(mv, 1);
        mv->f48 *= 0.5f;
        mv->f4C *= 0.5f;
        if (o->f14E < 2) {
            func_0016BD30(o, ((GameState *)&D_004DEAB0)->pl[o->f14E].f42, 1, 0xFF, 0xF);
        }
    } else if (a->f00 == 0x36 || a->f00 == 0x37) {
        mv->f44 = 7.0f;
        mv_b1(mv, 1);
        mv->f48 *= 0.75f;
        mv->f4C *= 0.75f;
        if (o->f14E < 2) {
            func_0016BD30(o, ((GameState *)&D_004DEAB0)->pl[o->f14E].f42, 1, 0xFF, 0xF);
        }
    }
    if (mv->f34 && !(a->f18 & 0x8000000) && (mv->f34->f18 & 0x8000000)) {
        func_00156230(o);
    }
    if (t && (t->f2C & 0x800) && mv->fA0) {
        func_00156190(o, t);
    }
    if (!(a->f18 & 0x800)) {
        o->f16C = NULL;
    }
    x = mot_anm(o, mv->f30);
    if (((mv->f34->f18 & 0x40000000) && (mv->f30->f18 & 0x20)) ||
        ((mv->f34->f18 & 0x40000) && (mv->f30->f18 & 0x800) && (mv->f30->f18 & 0x20))) {
        f32 y = o->f90.y - ANM_F14(x);
        o->m.f44 = mv->f44;
        o->m.b9C_1 = 1;
        vu0CopyVector(&mv->v20, &o->f1D0);
        if (y > GND(o)->f10) {
            o->f40.y = GND(o)->f10;
        } else {
            o->f40.y = y;
        }
    }
    if ((mv->f30->f00 == 1 || mv->f30->f00 == 2 || mv->f30->f00 == 3 || mv->f30->f00 == 4) &&
        0.0001f < vu0Distance2XZ(&o->f1D0, SPR_VEC) && o->f155 == 0) {
        ang = ang_wrap(vu0Micro30(o->f1D0.x, o->f1D0.z) - o->f50.y);
    } else if (mv->f30->f18 & 0x4000) {
        ang = 3.1415927f;
        skip = o->f155 == 1;
    } else if (mv->f30->f18 & 0x8000) {
        ang = -1.5707964f;
        skip = o->f155 == 1;
    } else if (mv->f30->f18 & 0x10000) {
        ang = 1.5707964f;
        skip = o->f155 == 1;
    } else {
        ang = 0.0f;
    }
    if (o->f118 == 0x3C) {
        turn_to(o, mv, ang, 0);
    } else {
        turn_to(o, mv, ang, 1);
    }
    if (o->f11C && o->f155 == 0) {
        MdlSrc *p = &MDL(o)->f208[1];
        f32 d = p->f10 - ang;
        p->f10 = PI_WRAP(d);
        p = &MDL(o)->f208[8];
        d = p->f10 + ang;
        p->f10 = PI_WRAP(d);
    }
    if (o->f11C) {
        if (mv->f30->f1C & 0x2000000) {
            if (!o->b19D_0) {
                WPN_REL(o, 1)
            }
        } else if (o->b19D_0) {
            WPN_REL(o, 0)
        }
        if (mv->f34 && (mv->f34->f1C & 0x10) && o->f11C) {
            func_00148F30(MDL(o), 0xE, 0x15);
        }
    }
    if (o->f11C) {
        if (blend_off(MDL(o))) {
            set_b9C_5(mv, 0);
        }
        if (mv->f30->f0A != 0xFFFF) {
            WSlot *w = &WSL(o)[0];
            if (w->b4C_2) {
                blend_off(w->f44);
            }
        }
        if (mv->f30->f08 != 0xFFFF) {
            WSlot *w = &WSL(o)[1];
            if (w->b4C_2) {
                blend_off(w->f44);
            }
        }
        if (!skip) {
            int k = mv->f30->f06 > 0;
            if (ACT_NEXT(mv->f34) == mv->f30->f00 && (mv->f34->f18 & 0x80000)) {
                k = 0;
            }
            if (k && old != x) {
                func_00156450(o);
            }
        }
    }
    {
        Atk *u = o->m.f30->f14;
        int f0;
        if (u && (u->f28 & 0x800000)) {
            f0 = u->f05;
        } else {
            f0 = 0;
        }
        mv->f3C = f0;
    }
    MV_T5C(mv) = 0.0f;
    MV_LOOPS(mv) = 0;
    mv->f54 = 1.0f;
    mv->f38 = NULL;
    mv->b9C_4 = mv->b9C_3;
    mv_b3(mv, 0);
    MV_H98(mv) = 0xFFFF;
    mv->b9C_6 = 1;
    if (!(mv->f30->f18 & 0x800)) {
        set_b19F_0(o, 0);
    }
    if (!(mv->f30->f18 & 0x8000000)) {
        set_b19F_6(o, 0);
    }
    func_00150D00(o);
    func_001693A0(o);
    func_00156AF0(o);
}

//@ func_00157BF0 0x157bf0
static int func_00157BF0(Chara *o) {
    Vec t;
    vu0ApplyMatrix(&t, &D_004C4130[o->f14E], &o->f90);
    return t.x > 0.0f;
}

inline void eff_set1(Eff *e, int v) {
    e->b8C_1 = v;
}

inline void lock_b4(Mov *mv, int v) {
    mv->b9C_4 = v;
}

inline void cmp_set(int side, int x, int y, int b, int c) {
    Rec14 *r = &((Big583100 *)&D_00583100)->r[side];
    r->f8 = 1;
    r->f0 = x;
    r->f4 = y;
    r->fB = b;
    r->fC = c;
}

//@ func_00157C70 0x157c70
static int func_00157C70(Chara *o, int *a, int *b) {
    Mov *mv = &o->m;
    Act *act;
    Atk *t;
    int lim;
    if (o->f14E < 2) {
        u8 k = mv->fA0->f159;
        int d;
        if (func_00157BF0(o)) {
            cmp_set(o->f14E, o->f159, k, 0, 1);
        } else {
            cmp_set(o->f14E, k, o->f159, 1, 0);
        }
        d = o->f159 - k;
        if (d > 12) {
            *a = 2;
            *b = 4;
            mv->f90 = mv->fA0;
            return 1;
        }
        if (d < -12) {
            *a = 4;
            *b = 1;
            return 1;
        }
    }
    act = o->m.f30;
    t = act->f14;
    if (t && (t->f28 & 0x800000)) {
        lim = t->f06;
    } else {
        Mot20 *e = &o->f110->f08[act->f00];
        Anm20 *x;
        if (e->f1C & 0x40000000) {
            x = &D_004C7838[0][e->f02];
        } else if (e->f1C & 0x80000000) {
            x = &D_004C45E8[o->f110->f1C].f50[e->f02];
        } else {
            x = &D_004C45E8[o->f110->f1C].f00[e->f02];
        }
        lim = x->f00->f8 - 1;
    }
    if (lim <= (int)mv->f3C) {
        u8 ko = o->f159;
        u8 kp = mv->fA0->f159;
        if (ko > kp) {
            *a = 1;
            *b = 3;
        } else if (ko < kp) {
            *a = 3;
            *b = 1;
        } else {
            *a = 3;
            *b = 3;
        }
        return 1;
    }
    return 0;
}

void func_00203970(int side);
/* MIN(v, 0) of an s16 (bgez + 16-bit sign extension) */
inline s16 neg0(s16 v) {
    if (v < 0) {
        return v;
    }
    return 0;
}
/* the record pointer is the inline's parameter: the first read keeps 0x86(rec), the other
   accesses go through rec + 0x80 (written in the caller, 0x80 is folded into the 0xFD60) */
inline void e80_clr(Obj4F5940 *r) {
    E80 *s = (E80 *)(r->data + 0x80);
    s->f8 = neg0(s->f6) > 0 ? neg0(s->f6) : 0;
}
inline void set_b9C_2(Chara *c, int v) {
    c->m.b9C_2 = v;
}
//@ func_00157F00 0x157f00
static void func_00157F00(Chara *o, int a1, int a2) {
    Mov *mv = &o->m;
    func_001529E0(o, a1);
    if (a1 == 3) {
        e80_clr(&D_004E5BE0.e[o->f178]);
    }
    if (mv->fA0->b198_1) {
        Mov *pm;
        func_001529E0(mv->fA0, a2);
        pm = &mv->fA0->m;
        if (o->f14E < 2 && a1 == 2) {
            Vec d;
            f32 t;
            vu0SubVector(&d, &mv->fA0->f40, &o->f40);
            d.y = 0.0f;
            vu0Normalize(&d, &d);
            t = vu0Micro30(d.x, d.z);
            o->f50.y = t;
            mv->f58 = t;
            mv->f50 = 0.0f;
            mv->b9C_0 = 1;
            t = o->f50.y;
            t += 3.1415927f;
            if (!(t <= 3.1415927f)) {
                t -= 6.2831855f;
            }
            mv->fA0->f50.y = t;
            vu0ScaleVector(&d, &d, 120.0f);
            vu0AddVector(&mv->fA0->f40, &o->f40, &d);
            pm->f58 = mv->fA0->f50.y;
            pm->f50 = 0.0f;
            pm->b9C_0 = 1;
        }
        if (a2 == 3) {
            e80_clr(&D_004E5BE0.e[mv->fA0->f178]);
        }
        pm->fA4 = 0;
        pm->f95 = 0xFF;
        pm->f96 = 0xFF;
        set_b9C_2(mv->fA0, 0);
    }
    mv->fA0 = 0;
    set_b9C_2(o, 0);
    if (o->f14E < 2) {
        func_002DC680(&D_004C3F50[o->f14E], 0);
        func_00203970(o->f14E);
    }
}

//@ func_00158270 0x158270
static f32 func_00158270(Chara *o, f32 *out) {
    Mov *mv = &o->m;
    Vec d;
    Atk *t;
    f32 lim;
    f32 val;
    f32 a;
    if (o->m.f90 == NULL) {
        lock_b4(mv, 0);
        return 0.0f;
    }
    t = mv->f30->f14;
    if (t == NULL) {
        mv->f90 = NULL;
        lock_b4(mv, 0);
        return 0.0f;
    }
    if (o->m.fA0 != NULL) {
        mv->f90 = NULL;
        lock_b4(mv, 0);
        return 0.0f;
    }
    if (t->f2C & 4) {
        lim = 1.57079637f;
        val = 0.174532935f;
    } else {
        lim = 1.04719758f;
        val = 0.0872664675f;
    }
    vu0SubVector(&d, &mv->f90->f90, &o->fB0);
    a = vu0Micro30(d.x, d.z);
    a -= o->f50.y;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    if (!(mv->f30->f1C & 0x20) && !(fabsf_ee(a) <= lim)) {
        mv->f90 = NULL;
        lock_b4(mv, 0);
        return 0.0f;
    }
    *out = val;
    return a;
}

//@ func_00158460 0x158460
static void func_00158460(Chara *o, u16 id, Atk *q) {
    Mov *mv = &o->m;
    int n;
    int i;
    int found = 0;
    if (q->f2C & 0x20) {
        n = 6;
    } else if (q->f2C & 0x10) {
        n = 4;
    } else {
        n = 2;
    }
    for (i = 0; i < n; i++) {
        if (mv->f80[i] == -1) {
            mv->f80[i] = id;
            found = 1;
            break;
        }
    }
    if (!found) {
        eff_set1(&D_004BD2F0[mv->f80[0]], 0);
        for (i = 0; i < n - 1; i++) {
            mv->f80[i] = mv->f80[i + 1];
        }
        mv->f80[i] = id;
    }
}

//@ func_00158600 0x158600
static void func_00158600(Chara *o, void *a1, Atk *q) {
    Vec a;
    Vec b;
    int n;
    Mov *mv = &o->m;
    int any = 0;
    int i;
    int cnt = 0;
    int j;
    if (q->f2C & 0x20) {
        n = 3;
    } else if (q->f2C & 0x10) {
        n = 2;
    } else {
        n = 1;
    }
    for (i = 0; i < 6; i++) {
        if (mv->f80[i] != -1) {
            Eff *e = &D_004BD2F0[mv->f80[i]];
            vu0CopyVector(&a, &e->f30);
            vu0CopyVector(&b, &e->f20);
            func_002EACD0(0x231, 0, &a);
            func_001B3A30(e);
            func_001B4B40(e);
            func_001B3410(e, a1, &a, &b, o);
            any |= 1;
            mv->f80[i] = -1;
            cnt++;
            if (cnt >= n) {
                break;
            }
        }
    }
    j = 0;
    if (any) {
        for (i = 0; i < 6; i++) {
            if (mv->f80[i] != -1) {
                if (j != i) {
                    mv->f80[j++] = mv->f80[i];
                    mv->f80[i] = -1;
                } else {
                    j++;
                }
            }
        }
    }
}

//@ func_001587B0 0x1587b0
static void func_001587B0(void *a0, void *a1, void *a2, Vec *v) {
    Vec t;
    Mat m;
    int i;
    for (i = 0; i < sizeof(D_00376DE8) / sizeof(D_00376DE8[0]); i++) {
        Eff *e;
        vu0Micro70(&m, (void *)0x70000000, D_00376DE8[i]);
        vu0ApplyMatrix(&t, &m, v);
        e = func_001776A0();
        e->b8C_3 = 1;
        func_001B3320(e, a1, a2, &t, a0);
    }
}

//@ func_001588D0 0x1588d0
static void func_001588D0(void *a0, void *a1, void *a2, Vec *v) {
    Vec t;
    Mat m;
    int i;
    for (i = 0; i < sizeof(D_00376DF0) / sizeof(D_00376DF0[0]); i++) {
        Eff *e;
        vu0Micro70(&m, (void *)0x70000000, D_00376DF0[i]);
        vu0ApplyMatrix(&t, &m, v);
        e = func_001776A0();
        e->b8C_3 = 1;
        func_001B3320(e, a1, a2, &t, a0);
    }
}

/* the two local vectors are a 3-member union copied from their .data templates (externs
   of the union): lq/sq + two lwc1/swc1 copies (guide section 6, template double copy;
   batch 68) */
typedef struct { f32 x, y, z, w; } TuV4u;
typedef union { f32 a[4]; Vec q; TuV4u s; } TuVU3;  /* 16-aligned through Vec */
extern TuVU3 D_00362E50;    /* .data template {0, 0, 1, 0} (only user: this function) */
extern TuVU3 D_00362E60;    /* .data template {120, 0, 5, 1} (only user: this function) */
static inline u8 cid(Chara *o) {
    if (o->f110) {
        return o->f110->f1C;
    }
    return 0x3E;
}
static inline int cid_2C(Chara *o) { u8 id = cid(o); return id == 0x2C || id == 0x1F; }
static inline int cid_2D(Chara *o) { u8 id = cid(o); return id == 0x2D || id == 0x1E; }
//@ func_001589F0 0x1589f0
static void func_001589F0(Chara *o, int a1) {
    Mat m;
    Vec p;
    TuVU3 v = D_00362E50;
    int k;
    Rec48 *s;
    Eff *e;
    if (cid_2C(o)) {
        k = 0;
    } else if (cid_2D(o)) {
        k = 1;
    } else {
        k = 2;
    }
    s = fx(FXT, a1 + k);
    if (o->f11C) {
        if (k == 0) {
            vu0ApplyMatrix(&p, func_00169350(o, 0x13), (void *)0x70000030);
        } else if (k == 1) {
            TuVU3 w = D_00362E60;
            vu0ApplyMatrix(&p, func_00169350(o, 0x14), &w);
        } else {
            vu0ApplyMatrix(&p, func_00169350(o, 0x12), (void *)0x70000030);
        }
        vu0DivVector(&p, &p, p.w);
    } else {
        vu0CopyVector(&p, &o->f40);
        p.y -= o->f114->f80.x;
    }
    vu0Micro60(&m, (void *)0x70000000, o->m.f60);
    vu0Micro70(&m, &m, o->f50.y);
    vu0ApplyMatrix(&v, &m, &v);
    e = func_001776A0();
    func_001B3410(e, s, &p, (Vec *)&v, o);
}

//@ func_00158D40 0x158d40
static void func_00158D40(Chara *o, u8 kind, u8 k) {
    Chara *c = CH(o->f14E * 3 + 0x89 + k);
    Vec t;
    Vec n;
    if (c == NULL) {
        return;
    }
    if (c->b198_1) {
        func_00165A90(c);
    }
    func_00165450(c, o->f118, o->f110->f1C, o->f158, o->f156, o->f154, o->f14F, 0);
    func_001659F0(c, &o->f40);
    c->m.f58 = o->f50.y;
    set_b9C_0(c, 0);
    vu0CopyVector(&c->f50, &o->f50);
    c->f17C = k;
    c->f15B = o->f14E;
    vu0CopyVector(&t, &o->f40);
    vu0OuterProduct(&n, &o->f70, &D_00377170);
    if (c->f17C == 0) {
        vu0Normalize(&c->fC0, &n);
    } else if (c->f17C == 1) {
        vu0Normalize(&c->fC0, &n);
        vu0ScaleVector(&c->fC0, &c->fC0, -1.0f);
    } else if (c->f17C == 2) {
        vu0CopyVector(&c->fC0, &o->f70);
    } else {
        vu0ScaleVector(&c->fC0, &c->f70, -1.0f);
    }
    c->b19C_7 = 1;
    c->f178 = o->f178;
    c->f15A = kind;
    c->f164 = 0.0f;
    func_0025C9D0(c, c->f15A);
    switch (c->f15A) {
    case 0:
        c->f160 = 600.0f;
        break;
    case 1:
        c->f160 = 600.0f;
        break;
    case 2:
        c->f160 = 60.0f;
        func_00156EB0(c, o->m.f30->f00);
        c->m.f3C = o->m.f3C;
        c->m.f54 = 0.0f;
        c->f14D = 0x80;
        break;
    case 3:
        c->f160 = 630.0f;
        c->f60.x = 1.5f;
        c->f60.y = 1.5f;
        c->f60.z = 1.5f;
        c->f60.w = 0.0f;
        break;
    }
}

//@ func_00159060 0x159060
static void func_00159060(Chara *o, int k) {
    int i;
    for (i = 0; i < 3; i++) {
        Chara *c = CH(o->f14E * 3 + 0x89 + i);
        if (c && c->b198_1 && (k == 4 || k == c->f15A)) {
            func_00165A90(c);
        }
    }
}

//@ func_00159120 0x159120
static int func_00159120(Chara *o) {
    int n = 0;
    int i;
    for (i = 0; i < 3; i++) {
        Chara *c = &D_00484350[o->f14E * 3 + 0x89 + i];
        if (c && c->b198_1) {
            n++;
        }
    }
    return n;
}

/* func_00159190 (tu_00151020, 0x1B0) - MATCH, batch 288 Part C (study): the parked best (a standalone file) with the constant of the first test in a declared local, int k = 1; Chara *c = CH(o->f15B); if (o->f15A == k) - a declared local is numbered before the codegen temps of c's address chain (tools/regwhatif.py: number the constant 1 r63 first, before r53); its li 1 gets a3 as in the original. u8 k, k declared before / after c, k assigned in a statement before c also match; k assigned after c, or 1 == o->f15A, give no change. The head carries the parked file's 0x40-byte work block as T151Trace (the frame needs 0x40 bytes; SecretsScene.h's SecHit is 0x30 and aligned), passed to func_001FAA80 through a cast to SecHit *. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00151020.c --variants staging/fixes/tu_00151020__func_00159190.c */
/* work block of SecretsScene.c func_001FAA80 */
typedef struct {
    Vec *f00;
    Vec *f04;
    Chara *f08;
    f32 f0C;
    int f10;
    f32 f14;
    u8 f18;
    u8 pad19[0x40 - 0x19];
} T151Trace; /* 0x40 (frame size of func_00159190) */

//@ func_00159190 0x159190
static void func_00159190(Chara *o, f32 dt) {
    int k = 1;
    Chara *c = CH(o->f15B);
    if (o->f15A == k) {
        T151Trace w;
        Vec p;
        Vec t;
        Vec q;
        Vec r;
        if (25.0f <= o->f164) {
            return;
        }
        vu0ScaleVector(&t, &o->fC0, 4.0f);
        vu0AddVector(&p, &o->f40, &t);
        p.y = func_001FA700(&p);
        func_001659F0(o, &p);
        o->m.f58 = c->f50.y;
        set_b9C_0(o, 0);
        vu0CopyVector(&o->f50, &c->f50);
        vu0CopyVector(&q, &c->f40);
        vu0CopyVector(&r, &p);
        q.y -= c->f114->f80.x;
        r.y -= c->f114->f80.x;
        w.f00 = &q;
        w.f04 = &r;
        w.f08 = c;
        w.f0C = c->f114->f80.z;
        w.f10 = 0;
        func_001FAA80((SecHit *)&w);
        if (w.f18) {
            o->f160 = 0;
        }
        o->f13C = 0;
        vu0CopyVector(&o->f1D0, SPR_VEC);
    } else if (o->f15A == 2) {
        o->f14D = 0x30;
    } else {
        o->f14D = 0x60;
    }
}

/* (func_0016BB50 result: a recorded pose) */
typedef struct {
    Vec f00;            /* position */
    Vec f10;            /* rotation (.y = direction) */
    f32 f20;
    u8 pad24[8];
    u16 f2C;            /* action id */
    u16 f2E;
    Vec f30;
} Pose40;
Pose40 *func_0016BB50(int i, int k);
/* func_001616B0: include/tu_00161620.h */
/* the tail of func_001659F0: clear f80, f90 = f40 + f80, fB0 = f90, fA0 = f40 */
inline void pos_sync(Chara *o) {
    o->f80.x = 0.0f;
    o->f80.y = 0.0f;
    o->f80.z = 0.0f;
    o->f80.w = 0.0f;
    vu0AddVector(&o->f90, &o->f40, &o->f80);
    vu0CopyVector(&o->fB0, &o->f90);
    vu0CopyVector(&o->fA0, &o->f40);
}
/* the clone's life timer (written twice in the original: cases 0 and 1 are not merged) */
inline void fade_tick(Chara *o, f32 dt, f32 lim, int a) {
    o->f164 += dt;
    o->f160 -= dt;
    if (o->f160 < lim) {
        o->f14D = o->f160;
    } else {
        o->f14D = a;
    }
    if (o->f160 < 0.0f) {
        func_00165A90(o);
    }
}
/* clone character update (func_00158D40 creates them: f15A kind, f15B owner, f17C slot).
   mv per case (a function-scope `Mov *mv = &o->m;` is computed at entry); `r->f2E ? 1 : 0`
   keeps the andi 1 of the bit store (`!= 0` drops it) */
//@ func_00159340 0x159340
static void func_00159340(Chara *o, f32 dt) {
    Chara *p = CH(o->f15B);
    Mov *pm = &p->m;
    switch (o->f15A) {
    case 0: {
        Mov *mv = &o->m;
        Pose40 *r = func_0016BB50(o->f15B, (o->f17C + 1) * 9);
        if (1.0f < vu0Distance(r, SPR_VEC)) {
            if (mv->f30->f00 != r->f2C) {
                vu0CopyVector(&o->f1D0, &r->f30);
                func_00156EB0(o, r->f2C);
            }
            mv->f3C = r->f20;
            mv_b1(mv, r->f2E ? 1 : 0);
            vu0CopyVector(&o->f40, r);
            pos_sync(o);
            o->m.f58 = r->f10.y;
            set_b9C_0(o, 0);
            vu0CopyVector(&o->f50, &r->f10);
        }
        fade_tick(o, dt, 96.0f, 0x60);
        break;
    }
    case 1:
        fade_tick(o, dt, 96.0f, 0x60);
        break;
    case 2:
        o->f164 += 1.0f;
        o->f160 -= 1.0f;
        if (o->f160 < 32.0f) {
            o->f14D = 4.0f * o->f160;
            o->f14D = o->f14D > 0x30 ? 0x30 : o->f14D;
        }
        if (o->f160 < 0.0f) {
            func_00165A90(o);
        }
        break;
    case 3: {
        Mov *mv = &o->m;
        Vec v;
        if (o->m.f30->f00 != pm->f30->f00) {
            vu0CopyVector(&o->f1D0, &p->f1D0);
            func_00156EB0(o, pm->f30->f00);
        }
        mv->f3C = pm->f3C;
        func_001616B0(&v, p);
        vu0ScaleVector(&v, &v, -50.0f);
        v.y -= 20.0f;
        vu0AddVector(&v, &v, &p->f90);
        vu0CopyVector(&o->f40, &v);
        pos_sync(o);
        o->m.f58 = p->f50.y;
        set_b9C_0(o, 0);
        vu0CopyVector(&o->f50, &p->f50);
        if (o->f160 > 90.0f && (pm->f30->f18 & 0x440)) {
            o->f160 = 90.0f;
        }
        fade_tick(o, dt, 90.0f, 0x5A);
        break;
    }
    }
}

//@ func_00159940 0x159940
static void func_00159940(Chara *o) {
    if (!o->b19C_1) {
        func_0016B370(o, 30.0f * (1.0f + (f32)(int)((GChara *)((GameState *)&D_004DEAB0)->chara)[((GameState *)&D_004DEAB0)->pl[o->f14E].chara].f28 / 49.0f));
    }
}

//@ func_001599E0 0x1599e0
static void func_001599E0(Chara *o, Rng14 *p, f32 f) {
    if (!o->b19C_5) {
        int lo = p->f05;
        if (lo || p->f06) {
            if (f >= lo && f <= (int)p->f06) o->f148 |= p->f12;
        }
        o->f14A |= p->f12;
        o->f14A &= 0xFFC0;
    }
}

void func_001B4A30(Eff *e);                    /* Bullet.c */
void func_001B4B70(Eff *e, Rec48 *r);          /* Bullet.c: the sound of the record */
void *func_0014FBE0(void *m, u8 k);            /* tu_00147B30.c: bone matrix k */
extern u8 D_00362EB0[12][4];    /* .data: part (func_00169350) per bit of Atk f12 (only user: func_00159A80) */

/* the motion time t passes the frame x in this step (tu_001D5740.c t57_cross) */
static inline int t151_cross(f32 t, f32 dt, f32 x) {
    if (x >= t && t + dt > x) {
        return 1;
    }
    return 0;
}
/* the model's time runs */
static inline int mdl_timed(Mdl *m) {
    if (m && m->s210.f4 > 0.0f) {
        return 1;
    }
    return 0;
}
/* the effect of the record r on the part with the matrix m (a macro: as an inline it stays a
   call, or its VU0 inlines do) */
#define ATK_EFFECT(o, q, r, mat) { \
    void *m = (mat); \
    Vec dir; \
    Vec pos; \
    Vec v; \
    Eff *e; \
    vu0CopyVector(&v, (void *)0x70000030); \
    if (r->f30 & 0x200000) { \
        v.x = (int)r->f44; \
    } else if (r->f30 & 0x800000) { \
        v.y = (int)r->f44; \
    } else if (r->f30 & 0x1000000) { \
        v.z = (int)r->f44; \
    } else { \
        v.x = (int)r->f44; \
    } \
    v.w = 1.0f; \
    vu0ApplyMatrix(&pos, m, &v); \
    vu0DivVector(&pos, &pos, pos.w); \
    if (r->f30 & 0x200000) { \
        v.x = 1.0f; \
        v.w = 0.0f; \
        vu0ApplyMatrix(&dir, m, &v); \
    } else if (r->f30 & 0x800000) { \
        v.y = 1.0f; \
        v.w = 0.0f; \
        vu0ApplyMatrix(&dir, m, &v); \
    } else if (r->f30 & 0x1000000) { \
        v.z = 1.0f; \
        v.w = 0.0f; \
        vu0ApplyMatrix(&dir, m, &v); \
    } else { \
        vu0CopyVector(&dir, &o->f70); \
    } \
    e = func_001776A0(); \
    func_001B3320(e, r, &pos, &dir, o); \
    if (!o->b19C_7) { \
        func_001B4B70(e, r); \
    } \
    if (r->f30 & 0x20000) { \
        func_001587B0(o, r, &pos, &dir); \
    } else if (r->f30 & 0x800) { \
        func_001588D0(o, r, &pos, &dir); \
    } \
    if (r->f30 & 8) { \
        func_00158460(o, e->f94, q); \
    } else if (q->f28 & 0x40000) { \
        if (o->m.f78 != -1) { \
            func_001B4A30(&D_004BD2F0[o->m.f78]); \
            o->m.f78 = -1; \
        } \
        o->m.f78 = e->f94; \
        e->f84 = 0.0f; \
        e->b8C_1 = 1; \
    } \
    if (o->f14E < 2 && (r->f30 & 0x2000)) { \
        func_00159940(o); \
    } \
}
/* the attack q at its motion time t: its parts, and in the frames f16..f17 its effects */
#define ATK_STEP(o, q, t, dt) { \
    int hit = 0; \
    func_001599E0(o, (Rng14 *)q, t); \
    if (q->f16 == 0xFF && q->f17 == 0xFF) { \
        hit = 0; \
    } else if (q->f16 == q->f17) { \
        hit = t151_cross(t, dt, (int)q->f16); \
    } else { \
        int a = (int)(t - dt); \
        int b = (int)t; \
        if (a != b) { \
            hit = t >= (int)q->f16 && t <= (int)q->f17; \
        } \
    } \
    if (hit) { \
        Rec48 *r = fx(FXT, q->f18); \
        if (q->f2C & 0x100) { \
            func_00158600(o, r, q); \
        } else { \
            int i; \
            for (i = 0; i < 16; i++) { \
                if (q->f12 & (1 << i)) { \
                    if (i < 12) { \
                        ATK_EFFECT(o, q, r, func_00169350(o, D_00362EB0[i][0])); \
                    } else { \
                        int k = i - 12; \
                        int j; \
                        WSlot *w = WSL(o); \
                        for (j = 0; j < 4; j++, w++) { \
                            if (w->b4C_0 && w->b4C_2) { \
                                ATK_EFFECT(o, q, r, func_0014FBE0(w->f44, k)); \
                            } \
                        } \
                    } \
                } \
            } \
        } \
    } \
}
/* releases the effects of Mov f80 that are too far away and closes the gaps */
static inline void eff_trim(Chara *o) {
    Mov *mv = &o->m;
    int any = 0;
    int i;
    int j;
    for (i = 0; i < 6; i++) {
        if (mv->f80[i] != -1) {
            Eff *e = &D_004BD2F0[mv->f80[i]];
            f32 d;
            void *b = &e->f30;      /* b before a: the register order */
            void *a = &o->f40;
            VU0_DISTANCE2XZ(d, a, b);
            if (1e8f < d) {
                func_001B4A30(e);
                any = 1;
                mv->f80[i] = -1;
            }
        }
    }
    j = 0;
    if (any) {
        for (i = 0; i < 6; i++) {
            if (mv->f80[i] != -1) {
                if (j != i) {
                    mv->f80[j++] = mv->f80[i];
                    mv->f80[i] = -1;
                } else {
                    j++;
                }
            }
        }
    }
}
/* the per-frame effects of a character's attacks: the parts and effects of the current action's
   attack and of the second action's (Mov f70), the effect at frame 1 of the actions 0x4E / 0x4F,
   the release of the held effect (Mov f78) and of the far ones */
//@ func_00159A80 0x159a80
static void func_00159A80(Chara *o, f32 dt) {
    Mov *mv = &o->m;
    Atk *q = mv->f30->f14;
    o->f148 = 0;
    o->f14A = 0;
    if (MDL(o) && MDL(o)->f204 >= 2 && !mdl_timed(MDL(o))) {
        if (q) {
            f32 t = mv->f3C;
            ATK_STEP(o, q, t, dt);
        }
        if (mv->f70) {
            Atk *p = mv->f70->f14;
            f32 t = mv->f74;
            ATK_STEP(o, p, t, dt);
        }
    }
    if (mv->f30->f00 == 0x4E) {
        if (t151_cross(mv->f3C, dt, 1.0f)) {
            func_001589F0(o, 0);
        }
    } else if (mv->f30->f00 == 0x4F) {
        if (t151_cross(mv->f3C, dt, 1.0f)) {
            func_001589F0(o, 7);
        }
    }
    if (mv->f78 != -1 && (!q || !(q->f28 & 0x40000))) {
        func_001B4A30(&D_004BD2F0[mv->f78]);
        mv->f78 = -1;
    }
    eff_trim(o);
}

int func_00190910(QVec *pos, int k);           /* tu_00190780.c */
void func_001D5B60(Chara *o, int f, f32 dt);   /* tu_001D5740.c */
void func_001D72F0(Chara *o, int f);           /* tu_001D5740.c */
void func_001D7BE0(Chara *o, int side);        /* tu_001D5740.c */
void func_001D80B0(Chara *o);                  /* tu_001D5740.c */
void func_001D5B10(Chara *o, int k);           /* tu_001D5740.c */
void func_001F8870(Chara *o);                  /* tu_001F6F20.c */
void func_0024A0A0(u8 k, u32 f);               /* tu_002488C0.c */
void func_0024D360(Chara *o, Atk *t);          /* tu_0024D360.c (T24DItem *) */
void func_0024DA00(Chara *o, Atk *t);          /* tu_0024D360.c (T24DItem *) */
void func_0024DA10(Chara *o, Atk *t);          /* tu_0024D360.c (T24DItem *) */
void func_0024DAA0(Chara *o);                  /* tu_0024DAA0.c */
void func_0024DAD0(Chara *o, Atk *t);          /* tu_0024DAA0.c (T24DBItem *) */
void func_0024DB00(Chara *o, Atk *t);          /* asm */
void func_0024E240(Chara *o, Atk *t);          /* tu_0024DFE0.c (T24EItem *) */
void func_0024E820(Chara *o, Atk *t);          /* tu_0024DFE0.c (T24EItem *) */
void func_0024E940(Chara *o, Atk *t);          /* tu_0024DFE0.c (T24EItem *) */
void func_0024E970(Chara *o, Atk *t);          /* tu_0024DFE0.c (T24EItem *) */
extern int D_0039C56C;          /* .sbss (effect.c has the same local declaration) */
extern int D_004E2FB4[];        /* .bss game state word (StgAmbient.c, tu_001D5740.c: the same) */
/* D_0059AB28[143] (.bss, 0x70 each; tu_002488C0.c T24Rec): f08 = the flag word of the last
   func_0024A0A0 */
typedef struct { u8 pad00[8]; u32 f08; u8 pad0C[0x70 - 0xC]; } T151Elem;
extern T151Elem D_0059AB28[];
extern s8 D_00362E70[][2];      /* .data: two step frames per character id, < 0 = none */

/* is ambience slot i on (tu_00204B00.c t204_on) */
static inline u8 amb_on(int i) {
    u8 r = 0;
    if (i < 10) {
        r = D_0058E1A0[i];
    }
    return r;
}
/* the attack has no frame f20 (NULL) or the motion time has not reached it yet */
inline int frm_open(Atk *t, f32 f) {
    if (t == NULL) {
        return 1;
    }
    if (t->f20 < 0) {
        return 0;
    }
    if (t->f20 >= 0 && t->f20 < (s16)f) {
        return 0;
    }
    return 1;
}
/* the element record of character s: a pointer from an inline, so the 8 stays in the lw */
static inline T151Elem *elem_rec(u8 s) {
    return &D_0059AB28[s];
}
/* flags now or at the last update (the || as a value: sltu, bnez, sltu) */
static inline int elem_due(u32 fl, u8 s) {
    return fl != 0 || elem_rec(s)->f08 != 0;
}
/* the weapon effects of kind k: one, two or three slots by the attack's f2C bits 0x20 / 0x10 */
inline void wpn_kind(Chara *o, Atk *t, u8 k) {
    func_00159060(o, 4);
    if (t->f2C & 0x20) {
        func_00158D40(o, k, 0);
        func_00158D40(o, k, 1);
        func_00158D40(o, k, 2);
        o->f196 = 3;
    } else if (t->f2C & 0x10) {
        func_00158D40(o, k, 0);
        func_00158D40(o, k, 1);
        o->f196 = 2;
    } else {
        func_00158D40(o, k, 0);
        o->f196 = 1;
    }
}
/* the per-frame update of a character's action: the pending action (Mov h98), then by o->f155
   (0: the facing update, step sounds, the hit-flag word for func_0024A0A0 / func_0024A370, the
   attack's frame-f05 events, the step sounds of actions 0xE / 0xF / 0xB1 / 0x79 / 0xB4; 1: the
   step sounds), last the Mov f64 timer: 0 while it runs, 1 when it is out */
//@ func_0015AEF0 0x15aef0
static int func_0015AEF0(Chara *o, f32 dt) {
    Mov *mv = &o->m;
    Act *a = o->m.f30;
    Atk *t = a->f14;
    int x, y;
    f32 d;
    f32 now;
    u32 fl;
    Chara *c;

    if (MV_H98(&o->m) != 0xFFFF) {
        mv->f44 = -1.0f;
        mv->b9C_1 = 1;
        mv->f48 = 0.0f;
        vu0CopyVector(&mv->v20, SPR_VEC);
        func_00156EB0(o, MV_H98(mv));
        mv->b9C_7 = 1;
        c = mv->fA0;
        if (c != NULL) {
            func_0016AF20(o);
            func_00150DE0(c);
        }
    }
    switch (o->f155) {
    case 0:
        if (func_0024A500(o)) {
            mv->f64 = 0.0f;
        }
        if (o->m.b9C_2) {
            if (mv->fA0 != NULL && func_00157C70(o, &x, &y)) {
                func_00157F00(o, x, y);
            }
            mv->f64 = 0.0f;
        }
        if (o->f14E < 2) {
            if (mv->b9C_4) {
                f32 ang = func_00158270(o, &d);
                if (mv->f90 != NULL && frm_open(a->f14, mv->f3C)) {
                    f32 r = o->f50.y + ang;
                    mv->f58 = PI_WRAP(r);
                    mv->f50 = d;
                    mv_b0(mv, 0);
                }
            }
        } else {
            mv->f90 = NULL;
            lock_b4(mv, 0);
        }
        if (!o->f181 && o->f11C && !o->b19C_7) {
            if (a->f00 == 5) {
                func_001D5B60(o, 0, dt);
            } else if (a->f18 & 0x100) {
                func_001D5B60(o, 1, dt);
            } else if ((a->f18 & 0x10000000) && (a->f18 & 0x80)) {
                func_001D5B60(o, 2, dt);
            }
        }
        if ((u32)(a->f00 - 0x6D) < 2 && (int)MV_T5C(mv) > 0x1E) {
            func_001D72F0(o, 1);
        } else if (D_005BD9C0[o->f14E] & 1) {
            func_001D72F0(o, 0);
        }
        now = mv->f3C;
        fl = 0;
        if (o->f14E < 2 && o->f11C) {
            if (amb_on(GND(o)->f1D)) {
                int n = (int)(8.0f * dt);
                if (n > 0 && (int)now % n == 0) {
                    if (!(D_004E2F70[0] & 0x14280000)) {
                        func_001F8870(o);
                    }
                    SPR(int, 0xD60) = 0;
                    func_001CEF70(0xE2, o, 0, 0x208);
                }
            }
            if ((a->f18 & 1) && (u32)(D_004E2FB4[0] - 2) < 2 && !func_00190910(&o->f40, 0x100)) {
                func_0025CA40(o);
            }
        } else if (!o->f181 && o->f11C && !D_0039C56C && (a->f18 & 1) &&
                   (u32)(D_004E2FB4[0] - 2) < 2 && !func_00190910(&o->f40, 0x100)) {
            func_0025CA40(o);
        }
        if (t != NULL) {
            if (now < (f32)(int)t->f05 && now < (f32)(int)t->f16) {
                u32 f28 = t->f28;
                u16 f1C;
                if (f28 & 1) {
                    fl |= 1;
                }
                if (t->f2C & 0x8000000) {
                    fl |= 2;
                }
                if (f28 & 0x4000000) {
                    fl |= 8;
                }
                if (f28 & 0x8000000) {
                    fl |= 4;
                }
                f1C = t->f1C;
                if (f1C & 0x40) {
                    fl |= 0x10;
                }
                if (o->f17F > 1 && o->f17E > 0) {
                    fl |= 0x100000 << (o->f17E - 1);
                }
                if ((f1C & 0x20) && t151_cross(now, dt, 1.0f) && o->f14E >= 2) {
                    func_0025C020(0xC, o);
                }
            } else if (t->f1C & 0x100) {
                if (o->f118 == 2) {
                    if (now < (f32)(int)t->f06) {
                        fl |= 0x10000;
                    }
                } else if (o->f118 != 8 && o->f118 != 0xF) {
                    fl |= 0x20000;
                }
            }
            if (o->f118 == 8 && !(t->f1C & 0x100) && now < (f32)(int)t->f06) {
                fl |= 0x80;
            }
            if (o->f14E < 2) {
                u32 f2C = t->f2C;
                if (f2C & 0x80000) {
                    if (now >= (f32)(int)t->f05) {
                        if (o->f118 == 2) {
                            fl |= 0x60;
                        }
                        if (o->f118 == 0x15) {
                            fl |= 0x300;
                        }
                    }
                } else if (!(o->f168 <= 0.0001f)) {
                    if (o->f118 == 2) {
                        fl |= 0x20;
                    }
                    if (o->f118 == 0x15) {
                        fl |= 0x100;
                    }
                }
                if (t->f28 & 0x20000) {
                    if (now >= (f32)(int)t->f05) {
                        fl |= 0xC00;
                    }
                } else if (o->b19E_1) {
                    fl |= 0x400;
                } else if (t->f1C & 0x80) {
                    if (now >= (f32)(int)t->f05) {
                        fl |= 0x3000;
                    }
                } else if (o->f192 != 0) {
                    fl |= 0x1000;
                }
                if (f2C & 0x80) {
                    if (now >= (f32)(int)t->f05) {
                        fl |= 0xC000;
                    }
                } else if (o->b19E_0) {
                    fl |= 0x4000;
                } else if (t->f1C & 0x10) {
                    if (now >= (f32)(int)t->f05) {
                        fl |= 0xC0000;
                    }
                } else if (o->b19E_3) {
                    fl |= 0x40000;
                }
                if (o->f118 == 0xF && (t->f1C & 0x100)) {
                    fl &= 0xFE0FFFFF;
                }
            }
        } else if (o->f14E < 2) {
            if (!(o->f168 <= 0.0001f)) {
                if (o->f118 == 2) {
                    fl |= 0x20;
                }
                if (o->f118 == 0x15) {
                    fl |= 0x100;
                }
            }
            if (o->b19E_1) {
                fl |= 0x400;
            } else if (o->f192 != 0) {
                fl |= 0x1000;
            }
            if (o->b19E_0) {
                fl |= 0x4000;
            } else if (o->b19E_3) {
                fl |= 0x40000;
            }
        }
        if (elem_due(fl, o->f14E) && !o->b19C_7) {
            func_0024A0A0(o->f14E, fl);
        }
        if (o->f118 == 0x15) {
            func_0024A2C0(o);
        }
        if (o->b19E_5) {
            if (o->f17E > 0 && o->f17F > 0) {
                fl |= 0x100000 << (o->f17E - 1);
            }
            func_0024A370(o, fl);
        }
        if (o->f14E < 2 && t != NULL && t151_cross(mv->f3C, dt, (f32)(int)t->f05)) {
            u32 f2C = t->f2C;
            if (f2C & 0x400000) {
                wpn_kind(o, t, 0);
            } else if (f2C & 0x800000) {
                wpn_kind(o, t, 1);
            } else if (t->f28 & 0x10000000) {
                func_001D7BE0(o, o->f14E);
            } else if (f2C & 0x10000000) {
                func_00158D40(o, 3, 0);
                o->f196 = 1;
            } else if ((t->f1C & 2) || (f2C & 1)) {
                func_0024D360(o, t);
            } else if (f2C & 0x200) {
                func_0024DB00(o, t);
            } else if (f2C & 0x80) {
                func_0024DAA0(o);
            } else if (t->f28 & 0x20000) {
                func_0024DAD0(o, t);
            } else if (t->f1C & 4) {
                func_0024E240(o, t);
            } else if (f2C & 0x4000000) {
                func_001D80B0(o);
            } else if (t->f1C & 0x10) {
                func_0024E940(o, t);
            } else if (f2C & 0x40) {
                func_0024E820(o, t);
            } else if (t->f1C & 0x80) {
                func_0024E970(o, t);
            } else if (t->f1C & 0x1000) {
                func_0024DA00(o, t);
            } else if (t->f1C & 0x2000) {
                func_0024DA10(o, t);
            }
        }
        if (t != NULL) {
            if (t->f28 & 0x200000) {
                if (t151_cross(mv->f3C, dt, (f32)(int)t->f05)) {
                    o->b19D_3 = 1;
                    SPR(int, 0xD60) = 0;
                    func_001CE720(0x65, &o->f40, NULL, 0);
                    func_0025C020(0x17, o);
                }
            } else if (t->f28 & 0x400000) {
                if (t151_cross(mv->f3C, dt, (f32)(int)t->f05)) {
                    set_b19D_3(o, 0);
                }
            }
        }
        if (o->f14E < 2) {
            u16 id = a->f00;
            if (id == 0xE || id == 0xF || id == 0xB1) {
                if (t151_cross(mv->f3C, dt, 2.0f)) {
                    func_001D5B10(o, 0);
                } else if (t151_cross(mv->f3C, dt, 6.0f)) {
                    func_001D5B10(o, 1);
                }
            } else if (id == 0x79) {
                if (t151_cross(mv->f3C, dt, 20.0f)) {
                    func_001D5B10(o, 0);
                } else if (t151_cross(mv->f3C, dt, 23.0f)) {
                    func_001D5B10(o, 1);
                }
            } else if (id == 0xB4) {
                int i = cid(o);
                if (i < 0x1A && i >= 0) {
                    if (D_00362E70[i][0] >= 0 && t151_cross(mv->f3C, dt, (f32)D_00362E70[i][0])) {
                        func_001D5B10(o, 1);
                    }
                    if (D_00362E70[i][1] >= 0 && t151_cross(mv->f3C, dt, (f32)D_00362E70[i][1])) {
                        func_001D5B10(o, 0);
                    }
                }
            }
        }
        break;
    case 1:
        if (!o->f181 && o->f11C && !o->b19C_7) {
            switch (a->f00) {
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 0x13:
            case 0x14:
            case 0x99:
            case 0x9A:
            case 0x1C:
                func_001D5B60(o, 0, dt);
                break;
            case 0xA:
            case 0xB:
            case 0xC:
            case 0xD:
                func_001D5B60(o, 1, dt);
                break;
            }
        }
        break;
    case 2:
        break;
    }
    if (!(mv->f64 <= 0.0001f)) {
        mv->f64 -= dt;
        mv->f64 = (0.0f > mv->f64) ? 0.0f : mv->f64;
        return 0;
    }
    return 1;
}

u16 func_0024C240(Chara *o, int *f, int m);    /* tu_0024BF70.c */
int func_0024AAE0(Chara *o, int *f, int m);    /* tu_0024A750 (asm) */
u16 func_0024CA70(Chara *o, Atk *t);           /* tu_0024C7F0.c */
u16 func_0024D1D0(Chara *o, Atk *t);           /* tu_0024C7F0.c */

/* next action id by o->f118 (< 0x3C: func_0024C240 / func_0024AAE0 with a flag out) */
inline u16 act_pick(Chara *o, Atk *t, int *f, int m) {
    if (o->f118 < 0x3C) {
        if (o->m.f30->f18 & 0x8000000) {
            return func_0024C240(o, f, m);
        }
        return func_0024AAE0(o, f, m);
    } else if (o->f118 == 0x3C) {
        return func_0024CA70(o, t);
    }
    return func_0024D1D0(o, t);
}

inline void act_go(Chara *o, Mov *mv, Atk *t, int m) {
    int f;
    u16 id = act_pick(o, t, &f, m);
    if (mv->f30->f00 != id) {
        func_00156EB0(o, id);
    }
}

inline void act_go2(Chara *o, Mov *mv, Atk *t, int m) {
    int f;
    u16 id = act_pick(o, t, &f, m);
    if (mv->f30->f00 != id) {
        if (f) {
            func_00156EB0(o, id);
        } else {
            mv->f38 = (Act *)&o->f110->f08[id];
        }
    }
}

/* start the queued next action Mov f38 (attack flag 0x2000: only with Mov bit 9C.3) */
inline void act_queued(Chara *o) {
    Act *n = o->m.f38;
    Mov *mv = &o->m;
    if (n) {
        Atk *u = n->f14;
        if (u && (u->f28 & 0x2000)) {
            if (mv->b9C_3) {
                func_00156EB0(o, n->f00);
            }
            mv->f38 = NULL;
            return;
        }
        func_00156EB0(o, n->f00);
        mv->f38 = NULL;
    }
}

/* when the current action reaches its attack record's frame f22 (Mov f3C + dt), pick the next
   action (act_pick by o->f118); with Atk f1C bit 0 clear the id may only be queued in Mov f38
   (act_go2) and a queued action is started (act_queued). t must be read through mv (with
   o->m.f30->f14 the later o->m.f30 reads are CSEd: 75 %); the queued-action tail needs its
   own inline with a fresh Mov pointer (o->m.f38 reads via o, addiu s0 again). */
//@ func_0015C240 0x15c240
static void func_0015C240(Chara *o, f32 dt) {
    Mov *mv = &o->m;
    Atk *t = mv->f30->f14;
    if (o->b19C_7 && o->f15A != 1) {
        return;
    }
    if (t && t->f22 > 0) {
        if (t->f1C & 1) {
            if ((s16)(mv->f3C + dt) >= t->f22) {
                act_go(o, mv, t, 0);
            }
        } else if ((s16)(mv->f3C + dt) >= t->f22) {
            act_go2(o, mv, t, 1);
            act_queued(o);
        } else {
            act_go2(o, mv, t, 0);
        }
    } else {
        act_go(o, mv, t, 0);
    }
}

/* flag bits m of an attack record, 0 without one */
inline int atk_fl(Atk *t, u32 m) {
    return t ? (t->f28 & m) : 0;
}
/* may the current action (without an attack that turns by itself) turn towards f1D0 */
inline int can_face(Chara *o) {
    if (o->m.f30->f18 & 0x10000000) {
        return 0;
    }
    if (atk_fl(o->m.f30->f14, 0x100)) {
        return 0;
    }
    if (o->m.f30->f18 & 0x80) {
        return 1;
    }
    if (o->f118 == 0x3C) {
        u16 id = o->m.f30->f00;
        if (id == 3 || id == 4 || id == 5 || id == 6) {
            return 1;
        }
    }
    return 0;
}
/* the turn stopped: the facing stays */
inline void face_stop(Chara *o, Mov *mv) {
    mv->f58 = o->f50.y;
    mv->f50 = 0.0f;
    mv_b0(mv, 0);
}
/* a player kind (written with >=: a plain < gives slti at) */
inline int is_pc(Chara *o) {
    return !(o->f118 >= 0x3C);
}
/* the constant as an argument: it gets the lower FPR */
inline f32 mul_k(f32 v, f32 k) {
    return k * v;
}
/* the turn a frame from the unit record (degrees; the s16 local keeps pi in the second FPR) */
inline f32 turn_rate(Chara *o) {
    UnitE *e = (UnitE *)&D_004E5BE0.e[o->f178];
    s16 n = e->f8E;
    return 3.1415927f * n / 180.0f;
}
/* turn towards the direction f1D0 with r a frame (the player kinds; others: turn_rate), until the attack's frame f20. A macro: the
   vu0 inlines would be calls inside an inline */
#define FACE_DIR(o, r) { \
    f32 r_ = is_pc(o) ? (r) : turn_rate(o); \
    Mov *m_ = &(o)->m; \
    if (!frm_open((o)->m.f30->f14, (o)->m.f3C)) { \
        face_stop((o), m_); \
    } else if (vu0Distance2XZ(&(o)->f1D0, SPR_VEC) > 0.0001f) { \
        m_->f58 = vu0Micro30((o)->f1D0.x, (o)->f1D0.z); \
        m_->f50 = r_; \
        mv_b0(m_, 0); \
    } else { \
        face_stop((o), m_); \
    } \
}
/* the facing f50.y one step (Mov f50 a frame) towards Mov f58; the position turns around the
   point f80 with it (not with action flag 0x800000). fA8 is read through o, before m_ */
#define TURN_STEP(o, dt) { \
    Chara *h_ = (o)->m.fA8; \
    Mov *m_ = &(o)->m; \
    if (h_ == NULL) { \
        f32 y0 = (o)->f50.y; \
        f32 d = m_->f58 - y0; \
        if (d > 3.1415927f) { \
            d -= 6.2831855f; \
        } else if (d < -3.1415927f) { \
            d += 6.2831855f; \
        } \
        if (fabsf_ee(d) < 0.008726646f) { \
            (o)->f50.y = m_->f58; \
        } else { \
            Vec r; \
            f32 y; \
            vu0CopyVector(&r, &(o)->f50); \
            if (m_->b9C_0) { \
                mv_b0(m_, 0); \
            } else { \
                if (d < -m_->f50) { \
                    d = -m_->f50; \
                } else if (d > m_->f50) { \
                    d = m_->f50; \
                } else { \
                    m_->f50 = 0.0f; \
                } \
                d *= (dt); \
                if (!(m_->f30->f18 & 0x800000)) { \
                    Vec off; \
                    Vec a; \
                    Vec b; \
                    Vec p; \
                    Mat mt; \
                    vu0CopyVector(&p, &(o)->f40); \
                    vu0CopyVector(&off, &(o)->f80); \
                    off.y = 0.0f; \
                    vu0AddVector(&a, &(o)->f40, &off); \
                    vu0Micro70(&mt, (void *)0x70000000, d); \
                    vu0ApplyMatrix(&off, &mt, &off); \
                    vu0AddVector(&b, &p, &off); \
                    vu0SubVector(&off, &a, &b); \
                    vu0AddVector(&(o)->f40, &p, &off); \
                } \
            } \
            y = r.y + d; \
            r.y = PI_WRAP(y); \
            vu0CopyVector(&(o)->f50, &r); \
        } \
    } \
}
/* running: bit 19C.1, not with action flag 0x8000000 or an attack's flags 0x1C */
inline int is_run(Chara *o) {
    if (!o->b19C_1 || (o->m.f30->f18 & 0x8000000)) {
        return 0;
    }
    if (atk_fl(o->m.f30->f14, 0x1C)) {
        return 0;
    }
    return 1;
}
inline int ue_a9(UnitE *e) {
    if (e->fA9 == 1) {
        return 1;
    }
    return 0;
}
inline int ue_b5(UnitE *e) {
    if (e->fB5 == 1) {
        return 1;
    }
    return 0;
}
/* v raised by n steps of k (arguments: v and k load before the u8 conversion) */
inline f32 spd_up(f32 v, f32 k, u32 n) {
    return v * (1.0f + k * n);
}
extern f32 D_00362DC0[26];  /* .data speed factor per character */
inline f32 chr_rate(int c) {
    if (c >= 0x1A) {
        return 1.0f;
    }
    return D_00362DC0[c];
}
/* the speed of o from its unit record */
inline f32 walk_spd(Chara *o) {
    UnitE *e = (UnitE *)&D_004E5BE0.e[o->f178];
    E80 *s = (E80 *)((u8 *)e + 0x80);
    if (is_run(o)) {
        return 1.5f + s->f10;
    }
    if (e->fB8 & 0x400) {
        return spd_up(e->f90, 0.05f, e->fA6);
    }
    return ue_a9(e) ? 20.0f : ue_b5(e) ? mul_k(e->f90, 0.8f) : e->f90;
}
/* a step with speed v along f1D0; with chk along the facing f70 while the two differ */
#define WALK(o, v, dt, chk) { \
    Vec t_; \
    f32 v_ = (v); \
    Mov *m_ = &(o)->m; \
    f32 q_ = vu0InnerProduct(&(o)->f1D0, &(o)->f70); \
    if ((chk) && fabsf_ee(q_) < 0.9999f) { \
        m_->f48 = v_ * (dt); \
        vu0ScaleVector(&t_, &(o)->f70, m_->f48); \
        vu0AddVector(&(o)->f40, &(o)->f40, &t_); \
    } else { \
        m_->f48 = v_ * (dt); \
        vu0ScaleVector(&t_, &(o)->f1D0, m_->f48); \
        vu0AddVector(&(o)->f40, &(o)->f40, &t_); \
    } \
}

/* the movement of one frame: the facing (FACE_DIR, TURN_STEP) and its vector f70, then the
   step by the action's flags (f18 0x20: func_00155D60; f1C 2, 0x100, 0x80: the walking speed),
   the fall (Mov bit 9C.1), the knock-back and the grab */
//@ func_0015C640 0x15c640
static void func_0015C640(Chara *o, f32 dt) {
    Mov *mv = &o->m;
    Act *a = o->m.f30;
    u32 fl = a->f18;
    Atk *t = a->f14;
    u16 id = a->f00;

    if (!(fl & 0x4000000)) {
        if (t != NULL && !(t->f28 & 0x100)) {
            if (vu0Distance2XZ(&o->f1D0, SPR_VEC) > 0.0001f) {
                FACE_DIR(o, 0.08726647f);
            } else if (mv->f90 == NULL) {
                face_stop(o, mv);
            }
        } else if (can_face(o)) {
            FACE_DIR(o, 0.17453294f);
        }
    }
    if (!mv->b9C_6) {
        if ((id == 1 || id == 2 || id == 3 || id == 4) && o->f155 == 0) {
            if (vu0Distance2XZ(&o->f1D0, SPR_VEC) > 0.0001f) {
                mv->f58 = vu0Micro30(o->f1D0.x, o->f1D0.z);
                mv->f50 = 0.05235988f;
                mv_b0(mv, 0);
                TURN_STEP(o, dt);
            }
        } else {
            TURN_STEP(o, dt);
        }
    }
    o->f50.y = PI_WRAP(o->f50.y);
    vu0Micro20(o->f50.y, &o->f70.x, &o->f70.z);
    o->f70.y = 0.0f;
    if ((a->f18 & 0x20) && !(a->f18 & 0x800)) {
        func_00155D60(o, dt);
    } else {
        mv->f48 = 0.0f;
    }
    if (o->f118 == 0x3C && mv->fAC != NULL && mv->fAC->b19C_1 && (a->f18 & 0x20000000) &&
        (mv->fAC->f13C & 0x20000)) {
        func_001557E0(o, dt, 20.0f);
    } else if (a->f1C & 2) {
        func_001557E0(o, dt, jump_v(GND(o), &D_004E5BE0.e[o->f178]));
    } else if (a->f18 & 0x100) {
        f32 k;
        if (o->f118 == 0x3C) {
            if (o->m.fAC != NULL && o->m.fAC->f14E < 2) {
                k = 0.5f;
            } else {
                k = 0.25f;
            }
        } else if (o->f110->f1C < 0x1A) {
            k = 0.4f;
        } else {
            k = 0.2f;
        }
        WALK(o, k * walk_spd(o), dt, 0);
    } else if (a->f18 & 0x80) {
        if (t != NULL) {
            func_001557E0(o, dt, 3.0f + walk_spd(o));
        } else if (o->f118 < 0x3C) {
            f32 v;
            int chk;
            if (a->f18 & 0x10000000) {
                v = walk_spd(o) * chr_rate(o->f110->f1C);
                chk = 0;
            } else {
                v = walk_spd(o);
                chk = 1;
            }
            WALK(o, v, dt, chk);
        } else {
            WALK(o, walk_spd(o), dt, 1);
        }
    }
    if (mv->b9C_1) {
        func_00155830(o, dt, a->f10);
    }
    if (o->b19D_1 || ((a->f18 & 0x800) && !(a->f18 & 0x40))) {
        func_00155E60(o, dt);
    }
    if (mv->f30->f00 == 0x62) {
        func_00155F00(o, dt);
    }
    if (mv->f30->f00 == 0x55 || mv->f30->f00 == 0x56) {
        if (o->m.fA8 != NULL) {
            func_001513A0(o, o->m.fA8, mv->f30->f00);
        }
    }
}

/* a weapon slot's own animation (WSlot +0x60 / +0x64) */
typedef struct { u8 pad00[0x60]; Anm20 *f60; f32 f64; } WSlotAnm;
extern int D_0039BF68[2];   /* .sdata: the two slot indices */

/* the last frame of action a (the attack record's f06 with its flag 0x800000) */
inline int mot_last(Chara *o, Act *a) {
    Atk *t = a->f14;
    if (t && (t->f28 & 0x800000)) {
        return t->f06;
    } else {
        Mot20 *e = &o->f110->f08[a->f00];
        Anm20 *x;
        if (e->f1C & 0x40000000) {
            x = &D_004C7838[0][e->f02];
        } else if (e->f1C & 0x80000000) {
            x = &D_004C45E8[o->f110->f1C].f50[e->f02];
        } else {
            x = &D_004C45E8[o->f110->f1C].f00[e->f02];
        }
        return x->f00->f8 - 1;
    }
}

/* mot_last of o's current action with the motion set and its table read first */
inline int mot_last_cur(Chara *o) {
    MotSet *ms = o->f110;
    Mot20 *tab = ms->f08;
    Act *a = o->m.f30;
    Atk *t = a->f14;
    if (t && (t->f28 & 0x800000)) {
        return t->f06;
    } else {
        Mot20 *e = &tab[a->f00];
        Anm20 *x;
        if (e->f1C & 0x40000000) {
            x = &D_004C7838[0][e->f02];
        } else if (e->f1C & 0x80000000) {
            x = &D_004C45E8[ms->f1C].f50[e->f02];
        } else {
            x = &D_004C45E8[ms->f1C].f00[e->f02];
        }
        return x->f00->f8 - 1;
    }
}

/* act_queued with a flag: 1 = an action was started */
inline int act_queued_r(Chara *o) {
    Act *n = o->m.f38;
    Mov *mv = &o->m;
    int r = 0;
    if (n) {
        Atk *u = n->f14;
        if (u && (u->f28 & 0x2000)) {
            if (mv->b9C_3) {
                func_00156EB0(o, n->f00);
                r = 1;
            }
            mv->f38 = NULL;
        } else {
            func_00156EB0(o, n->f00);
            mv->f38 = NULL;
            r = 1;
        }
    }
    return r;
}

//@ func_0015DF70 0x15df70
static void func_0015DF70(Chara *o, f32 dt) {
    MdlSub *s;
    int done;
    Mov *mv = &o->m;
    Act *a;
    int on;
    int lim;
    Mdl *m;
    s = NULL;
    done = 0;
    dt *= mv->f54;
    m = MDL(o);
    a = o->m.f30;
    if (m) {
        s = &m->s210;
    }
    if (s && s->f4 > 0.0f) {
        on = 1;
    } else {
        on = 0;
    }
    if (on) {
        s->f0 -= dt;
        if (s->f0 < 0.0001f) {
            s->f0 = 0.0f;
            s->f4 = 0.0f;
            set_b9C_5(mv, 0);
        }
        if (mv->f30->f0A != 0xFFFF) {
            WSlot *w = &WSL(o)[0];
            if (w->b4C_2) {
                MdlSub *q = &w->f44->s210;
                q->f0 -= dt;
                if (q->f0 < 0.0001f) {
                    q->f0 = 0.0f;
                    q->f4 = 0.0f;
                }
            }
        }
        if (mv->f30->f08 != 0xFFFF) {
            WSlot *w = &WSL(o)[1];
            if (w->b4C_2) {
                MdlSub *q = &w->f44->s210;
                q->f0 -= dt;
                if (q->f0 < 0.0001f) {
                    q->f0 = 0.0f;
                    q->f4 = 0.0f;
                }
            }
        }
    }
    if (!on || mv->b9C_5) {
        lim = mot_last(o, o->m.f30);
        mv->f3C += dt;
        if (a->f1C & 0x40) {
            if (MV_LOOPS(mv) >= 4) {
                func_00156EB0(o, ACT_NEXT(a));
                done = 1;
            } else if ((f32)lim < mv->f3C) {
                if (dt > (f32)lim) {
                    mv->f3C = 0.0f;
                } else {
                    mv->f3C = mv->f3C - (f32)(lim + 1);
                }
                MV_LOOPS(mv)++;
            }
        } else if (o->f118 == 0x3C && ACT_NEXT(a) == 0) {
            if ((f32)lim < mv->f3C) {
                mv->f3C = (f32)lim;
                if (!act_queued_r(o)) {
                    u32 r = rand_sp() % 100;
                    if (r < 50) {
                        func_00156EB0(o, 0);
                    } else if (r < 75) {
                        func_00156EB0(o, 1);
                    } else {
                        func_00156EB0(o, 2);
                    }
                }
                done = 1;
            }
        } else if (ACT_NEXT(a) != 0xFFFF && a->f00 != ACT_NEXT(a)) {
            if ((f32)lim < mv->f3C) {
                mv->f3C = (f32)lim;
                if (!act_queued_r(o)) {
                    func_00156EB0(o, ACT_NEXT(a));
                }
                done = 1;
            }
        } else if (ACT_NEXT(a) != 0xFFFF) {
            if ((f32)lim < mv->f3C) {
                if (dt > (f32)lim) {
                    mv->f3C = 0.0f;
                } else {
                    mv->f3C = mv->f3C - (f32)(lim + 1);
                }
                MV_LOOPS(mv)++;
            }
        } else if ((f32)lim < mv->f3C) {
            mv->f3C = (f32)lim;
        }
        if (!done) {
            u32 i;
            for (i = 0; i < 2; i++) {
                WSlot *w = (WSlot *)(o->pad290 + D_0039BF68[i] * 0x70);
                if (w->b4C_2) {
                    WSlotAnm *x = (WSlotAnm *)w;
                    if (x->f60) {
                        int n = x->f60->f00->f8;
                        x->f64 += dt;
                        if ((f32)n <= x->f64) {
                            x->f64 = (f32)(n - 1);
                        }
                    }
                }
            }
        }
    }
    if (!on && !mv->b9C_5) {
        if (mv->f70) {
            lim = mot_last(o, mv->f70);
            mv->f74 += dt;
            {
                f32 fl;
                if (ACT_NEXT(mv->f70) != 0xFFFF && mv->f70->f00 != ACT_NEXT(mv->f70)) {
                    fl = lim;
                    if (fl <= mv->f74) {
                        mv->f70 = (Act *)&o->f110->f08[ACT_NEXT(mv->f70)];
                        mv->f74 = 0.0f;
                        if (mv->f70->f1C & 0x10000000) {
                            mv->f70 = NULL;
                        }
                        if (o->f11C) {
                            func_00156450(o);
                            set_b9C_5(mv, 1);
                        }
                    }
                } else {
                    fl = lim;
                    if (fl <= mv->f74) {
                        mv->f74 = fl;
                    }
                }
            }
            if (!(mv->f30->f1C & 0x10000000)) {
                mv->f70 = NULL;
                mv->f74 = 0.0f;
                if (o->f11C) {
                    func_00156450(o);
                    set_b9C_5(mv, 1);
                }
            }
        }
    }
    if (o->f14E < 2 && o->f118 < 0x3C && mv->f30->f00 == 0x58 && o->f11C) {
        Chara *p = o->m.fA8;
        if (p && (p->m.f30->f00 == 7 || p->m.f30->f00 == 0x13)) {
            lim = mot_last_cur(o);
            mv->f3C = dt + p->m.f3C;
            if ((f32)lim < mv->f3C) {
                if (dt > (f32)lim) {
                    mv->f3C = 0.0f;
                } else {
                    mv->f3C = mv->f3C - (f32)(lim + 1);
                }
                MV_LOOPS(mv)++;
            }
        }
    }
    MV_T5C(mv) += dt;
}

//@ func_0015E9D0 0x15e9d0
int func_0015E9D0(int *out, int id) {
    if (id < 0x28) {
        *out = id + 0x100;
        return 0;
    }
    if (id < 0x71) {
        *out = id + 0x1D8;
        return 0;
    }
    if (id != 0xFF) {
        *out = id + 0x664;
        return 0;
    }
    return 1;
}

#pragma push
#pragma opt_rebuildconditionals off
//@ func_0015EA30 0x15ea30
static int func_0015EA30(int k) {
    u32 r;
    switch (k) {
    case 0:
    case 1:
        r = rand_sp() % 100;
        if (r < 25) {
            return -1;
        }
        if (r < 50) {
            return 1;
        }
        return 0;
    case 2:
        if (rand_sp() % 100 < 50) {
            return 1;
        }
        return 0;
    case 3: return 2;
    case 4: return 3;
    case 5: return 1;
    case 6: return 4;
    case 7: return 5;
    case 8: return 6;
    case 9: return 7;
    case 10: return 8;
    case 11: return 9;
    case 12: return 10;
    case 13: return 11;
    }
    return -1;
}
#pragma pop

/* The sounds of a hit of o on p: the target's guard kind or the attack's own sound, then a voice
   by the damage */
//@ func_0015EB70 0x15eb70
void func_0015EB70(Chara *o, Chara *p, Atk *q, s16 dmg, int f4, int f5, int f6) {
    int done = 0;
    if (p) {
        u8 s = o->f14E;
        if ((s < 2 && D_004E2FC1[0]) || (p->f14E < 2 && D_004E2FC2[0])) {
            func_002EB0E0(s, 0xD);
        }
        if (f6 && o->f110->f1C == 0x3A) {
            func_002EB0E0(o->f14E, 0x229);
            done = 1;
        } else {
            int k = p->f17E;
            if (p->f17F > 0 && k != 0 && k < 6) {
                if (k == 1) {
                    if (o->f15C <= 0) {
                        func_002EB0E0(o->f14E, 0x233);
                        done = 1;
                    }
                } else if (k == 2) {
                    if (o->f172 > 0) {
                        func_002EB0E0(o->f14E, 0x234);
                        done = 1;
                    }
                } else {
                    func_002EB0E0(o->f14E, k + 0x232);
                    done = 1;
                }
            }
        }
    }
    if (!done && q->f1E != 0xFF) {
        int k;
        func_0015E9D0(&k, q->f1E);
        func_002EB0E0(o->f14E, k);
    }
    if (o->f118 < 0x3C && !f6 && !f5) {
        if (f4) {
            func_002EADC0(o->f14E, 10);
            return;
        }
        if (dmg < 6) {
            func_002EADC0(o->f14E, 7);
        } else if (dmg < 16) {
            func_002EADC0(o->f14E, rand_sp() % 100 < 40 ? 7 : 8);
        } else if (dmg < 31) {
            func_002EADC0(o->f14E, rand_sp() % 100 < 60 ? 8 : 9);
        } else {
            func_002EADC0(o->f14E, 9);
        }
    }
}

/* one frame of a character: the time step a scaled by the slow-downs and speed-ups (Mov f68 /
   f6C keep it, then * rate), the input flags f13C cleared where o may not act, the pending
   action (func_0015AEF0; 0 = held, nothing more this frame), the timers, the velocity Mov v00,
   the action / motion / movement steps, the players' camera and pose record, the sounds.
   dt and d are both copies of the parameter a; the target address z is taken before the wrap. */
//@ func_0015EE50 0x15ee50
void func_001622C0(T161Rec *r);               /* tu_00161620.c */
int func_0016B210(Chara *o);                  /* tu_0016B1C0.c */
void func_0016B9E0(int i, QVec *pos, QVec *rot, QVec *v30, u16 act, int b, f32 t);  /* tu_0016B970.c */
void func_0016B970(int i);                    /* tu_0016B970.c */
void func_0024D9A0(Chara *c);                 /* tu_0024D360.c */
void func_0024DA20(Chara *c);                 /* tu_0024D360.c */
int func_0024E5C0(Chara *c);                  /* tu_0024DFE0.c */
f32 func_002780C0(int k);                     /* tu_00277F50.c */
int func_0029DA60(Chara *c);                  /* tu_0029D080.c */
f32 func_002DD350(Chara *c);                  /* tu_002DC670.c */
extern int D_0039C4A4;                        /* .sbss MotionManager.c */

inline void set_b19C_5(Chara *o, s8 v) {
    o->b19C_5 = v;
}
inline void set_b9C_6(Mov *mv, int v) {
    mv->b9C_6 = v;
}
/* bit 19C.1 and no action flag 0x8000000 and no attack with the flags 0x1C */
inline int mounted_ok(Chara *o) {
    Act *a;
    if (!o->b19C_1 || ((a = o->m.f30)->f18 & 0x8000000)) {
        return 0;
    }
    if (a->f14 ? a->f14->f28 & 0x1C : 0) {
        return 0;
    }
    return 1;
}
/* 1 unless the unit record's flag 0x100000 is set */
inline int unit_slow(int i) {
    Obj4F5940 *e = &D_004E5BE0.e[i];
    if (((UnitE *)e)->fB8 & 0x100000) {
        return 0;
    }
    return 1;
}
/* the character whose unit record counts: a kind 0x3C object's Mov fAC, else o itself */
inline Chara *rider_of(Chara *o) {
    if (o->f118 == 0x3C && o->m.fAC) {
        return o->m.fAC;
    }
    return o;
}
/* does the slow-motion rate D_0039BF7C apply to o */
inline int world_slow(Chara *o) {
    if (D_004E2F70[0] & 8) {
        return 0;
    }
    if (D_0039C4A4) {
        return unit_slow(rider_of(o)->f178);
    }
    return 0;
}
/* the rate of the slow-down kind f18A */
inline f32 slow_rate(Chara *o) {
    if (o->f18A == 1) {
        return 0.3f;
    } else if (o->f18A == 2) {
        return 0.2f;
    } else if (o->f18A == 3) {
        return 0.1f;
    }
    return 1.0f;
}
/* is the model's blend timer running */
inline int blend_on(Chara *o) {
    Mdl *m = MDL(o);
    if (m && m->s210.f4 > 0.0f) {
        return 1;
    }
    return 0;
}
/* the attack's first frame; t passed to an inline is numbered before mv (s3 / s2) */
inline f32 atk_f05(Atk *t) {
    return (f32)(int)t->f05;
}
/* the clones' update (func_00159190) and the character's timers: f168 / f18B (started by an
   attack with flag 0x80000 at its frame f05), then the countdowns of a battle frame */
inline void act_timers(Chara *o, f32 dt) {
    Mov *mv = &o->m;
    Atk *t;
    if (o->b19C_7) {
        func_00159190(o, dt);
    }
    t = mv->f30->f14;
    if (o->f168 > 0.0001f) {
        o->f168 -= dt;
        if (mv->f30->f18 & 0x40) {
            o->f168 = 0.0f;
        }
        if (o->f168 <= 0.0001f) {
            o->f168 = 0.0f;
            o->f18B = 0;
        }
    }
    if (t && (t->f2C & 0x80000) && t151_cross(mv->f3C, dt, atk_f05(t))) {
        o->f168 = 600.0f;
        if (func_0029DA60(o)) {
            o->f168 *= 1.2f;
        }
        if (t->f2C & 0x20) {
            o->f18B = 2;
        } else if (t->f2C & 0x10) {
            o->f18B = 1;
        } else {
            o->f18B = 0;
        }
    }
    if (D_0039C4A8 == 0 && !(D_004E2F70[0] & 0x2800000)) {
        if (o->f15E > 0) {
            if (o->b19D_6 || o->b19D_7) {
                func_0024D9A0(o);
            }
            o->f15E--;
            if (o->f15E == 0) {
                clr_bits(o, 0);
            }
        }
        if (o->f187) {
            o->f187--;
            if (o->f187 == 0) {
                o->f18A = 0;
            }
        }
        if (o->f192) {
            o->f192--;
        }
        if (o->f194) {
            o->f194--;
            if (o->f194 == 0) {
                o->f157 = 0;
            }
        }
        if (o->f1CC != -1 || o->f1CE != -1) {
            func_0024DA20(o);
            if (!o->b19C_1) {
                o->f1CC = -1;
                o->f1CE = -1;
            }
        }
    }
    if (o->b19E_2 && (mv->f30->f18 & 0x800)) {
        func_0024E5C0(o);
    }
}
/* the sounds of the current action: two at frames f0D / f0F, the voice of the attack at f1B */
inline void act_sounds(Chara *o, f32 dt) {
    Mov *mv = &o->m;
    Act *a = o->m.f30;
    Atk *t = a->f14;
    int id;
    if (a->f0D != 0xFF && t151_cross(mv->f3C, dt, (f32)(int)a->f0D)) {
        func_0015E9D0(&id, a->f0C);
        if (id != 0x23F || !o->b19D_5) {
            func_002EB0E0(o->f14E, id);
        }
    }
    if (a->f0F != 0xFF && t151_cross(mv->f3C, dt, (f32)(int)a->f0F)) {
        func_0015E9D0(&id, a->f0E);
        if (id != 0x23F || !o->b19D_5) {
            func_002EB0E0(o->f14E, id);
        }
    }
    if (o->f118 < 0x3C && !o->b19C_7 && t && t->f1B != 0xFF && t151_cross(mv->f3C, dt, (f32)(int)t->f1B)) {
        if (t->f1A == 0xE) {
            if (o->f14E >= 2) {
                func_002EADC0(o->f14E, 0x16);
            }
        } else {
            int k = func_0015EA30(t->f1A);
            if (k != -1) {
                func_002EADC0(o->f14E, k);
            }
        }
    }
}

void func_0015EE50(Chara *o, f32 a, f32 rate) {
    Mov *mv = &o->m;
    f32 dt = a;
    f32 d = a;
    if (!(D_004E2F70[0] & 0x800000)) {
        set_b19C_5(o, 0);
        if (mounted_ok(o)) {
            d *= func_002780C0(o->f182);
        } else if (world_slow(o)) {
            d *= D_0039BF7C;
            set_b19C_5(o, d < 0.9999f);
        } else if (o->f187) {
            d *= slow_rate(o);
        }
        if (o->f14E < 2 && o->f168 > 0.0001f && o->m.f30->f14) {
            d *= 1.1f;
            if (func_0029DA60(o)) {
                d *= 1.1f;
            }
        }
        if (o->f172 > 0) {
            d *= func_002DD350(o);
        }
        dt *= (d > 1.2f) ? 1.2f : d;
    }
    mv->f6C = dt;
    mv->f68 = dt;
    dt *= rate;
    if (D_004E2F70[0] & 0x80000) {
        o->f13C &= 0x3C000000;
    }
    if ((D_004E2F70[0] & 0xC) && (D_004E2F70[0] & 0x4000000)) {
        o->f13C = 0;
        vu0CopyVector(&o->f1D0, SPR_VEC);
    } else {
        Obj4F5940 *e = &D_004E5BE0.e[o->f178];
        E80 *s = (E80 *)(e->data + 0x80);
        if (o->b19C_1 && s->f8 == 0) {
            o->f13C &= 0x3C000000;
        } else if (s->f2 == 0) {
            o->f13C = 0;
            vu0CopyVector(&o->f1D0, SPR_VEC);
        }
    }
    if (!func_0015AEF0(o, dt)) {
        set_b9C_6(mv, 0);
        return;
    }
    act_timers(o, dt);
    {
        Act *a = o->m.f30;
        QVec *v = &o->m.v00;
        if ((a->f18 & 0x20) && !(a->f18 & 0x800)) {
            if (a->f00 == 0x61) {
                f32 *z = &v->z;
                f32 r = -2.3561945f + o->f50.y;
                r = PI_WRAP(r);
                vu0Micro20(r, &v->x, z);
                v->y = 0.0f;
                vu0ScaleVector(v, v, 8.0f);
            } else {
                QVec w;
                f32 l;
                vu0ScaleVector(&w, &o->f1D0, 0.2f * dt);
                vu0AddVector(v, v, &w);
                l = vu0DistanceXZ(v, SPR_VEC);
                if (l > 5.0f) {
                    vu0DivVector(v, v, l);
                    vu0ScaleVector(v, v, 5.0f);
                }
            }
        } else {
            v->x = 0.0f;
            v->z = 0.0f;
        }
    }
    func_0015C240(o, dt);
    if (!mv->b9C_6) {
        func_0015DF70(o, dt);
    }
    func_00159A80(o, dt);
    func_0015C640(o, dt);
    if (o->b19C_7) {
        func_00159340(o, dt);
    }
    {
        Gnd *g = vp(GND(o));
        if (GND(o)->b18_1 && !(o->m.f30->f18 & 0x20)) {
            QVec p;
            vu0ScaleVector(&p, &g->f20, dt);
            p.w = 0.0f;
            p.y = 0.0f;
            vu0AddVector(&o->f40, &o->f40, &p);
        }
    }
    if (o->f14E < 2) {
        if (((o->f13C & 0x10) || (o->f13C & 0x400)) && func_0016B210(o)) {
            func_001622C0((T161Rec *)&D_004C3F50[o->f14E]);
        }
        if (func_00159120(o)) {
            func_0016B9E0(o->f14E, &o->f40, &o->f50, &o->f1D0, mv->f30->f00, mv->b9C_1, mv->f3C);
        } else {
            func_0016B970(o->f14E);
        }
    }
    if (!o->b19C_7 && !blend_on(o)) {
        act_sounds(o, dt);
    }
    set_b9C_6(mv, 0);
}
