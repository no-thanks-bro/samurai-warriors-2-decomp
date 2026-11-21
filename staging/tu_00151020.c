/* tu_00151020 -- 0x151020-0x15FB70 (72 functions, 0xEB50 bytes), staging copy (batch 9).
   Harness only: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00151020.c --data
   The unit is still an asm unit in the build; functions here are in address order, the
   ones not done yet are simply absent. Character (Chara, 0x630) movement / action code:
   every function takes a character, most keep `Mov *mv = &o->m` (o + 0x1E0).
   Status (batch 9): 50 functions MATCH with --data clean; 3 parked under #if 0 (no //@ tag):
   func_00152B30, func_00159190, func_0015EB70; 19 not attempted.
   When the unit becomes a C unit (src/tu_00151020.c): the not-yet-done functions become
   INCLUDE_ASM lines in address order, `Ch` goes into include/types.h as Chara (fields
   below), func_00157BF0 must stay static (func_00157C70 relies on it keeping t-registers),
   and the unit needs the rodata range for jtbl_00376E00 (func_0015EA30); D_00376DE8 /
   D_00376DF0 are kept extern here.
   Notes: docs/notes/batch9.md. */

#include "common.h"
#include "types.h"
#include "vu0.h"

#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define SPR_VEC ((void *)0x700000C0)

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;

/* attack / hit record (mv->f30->f14, third argument of func_00152AA0) */
typedef struct {
    u8 pad00[4];
    u8 f04;             /* 0x04 */
    u8 pad05;
    u8 f06;             /* 0x06 */
    u8 pad07[0x1E - 7];
    u8 f1E;             /* 0x1E 0xFF = none (func_0015E9D0 id) */
    u8 pad1F[0x28 - 0x1F];
    u32 f28;            /* 0x28 flags (0x40000000) */
    u32 f2C;            /* 0x2C flags (0x400) */
    u8 pad30[0xB8 - 0x30];
    u32 fB8;            /* 0xB8 flags (0x26C) */
} Atk;

/* current action record (mv->f30, o + 0x210) */
typedef struct {
    u16 f00;            /* 0x00 action id */
    u8 pad02[4];
    s16 f06;            /* 0x06 */
    u8 pad08[0xC];
    Atk *f14;           /* 0x14 */
    u32 f18;            /* 0x18 flags */
    u32 f1C;            /* 0x1C flags */
} Act;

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
typedef struct {
    u8 pad0[4];
    MotHdr *f04;        /* 0x04 */
    Mot20 *f08;         /* 0x08 */
    Mot30 *f0C;         /* 0x0C */
    u8 pad10[0xC];
    u8 f1C;             /* 0x1C character id */
} MotSet;

struct Ch;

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

/* movement block at o + 0x1E0 */
typedef struct {
    Vec v00;            /* 0x1E0 */
    Vec v10;            /* 0x1F0 */
    Vec v20;            /* 0x200 */
    Act *f30;           /* 0x210 current action */
    Act *f34;           /* 0x214 previous action */
    u8 pad38[4];
    f32 f3C;            /* 0x21C */
    u8 pad40[4];
    f32 f44;            /* 0x224 */
    f32 f48;            /* 0x228 speed */
    f32 f4C;            /* 0x22C */
    u8 pad50[4];
    f32 f54;            /* 0x234 */
    f32 f58;            /* 0x238 direction (atan2) */
    u8 pad5C[0x20];
    s8 b7C_0 : 1;       /* 0x25C */
    s8 b7C_1 : 1;
    u8 pad7D[3];
    s16 f80[6];         /* 0x260 effect ids, -1 = free */
    u8 pad8C[4];
    struct Ch *f90;     /* 0x270 lock-on target */
    u8 f94;             /* 0x274 */
    u8 f95;             /* 0x275 */
    u8 f96;             /* 0x276 */
    u8 pad97[0x9C - 0x97];
    s8 b9C_0 : 1;       /* 0x27C */
    s8 b9C_1 : 1;
    s8 b9C_2 : 1;
    s8 b9C_3 : 1;
    s8 b9C_4 : 1;
    s8 b9C_5 : 1;
    s8 b9C_6 : 1;
    s8 b9C_7 : 1;
    u8 pad9D[3];
    struct Ch *fA0;     /* 0x280 */
    struct Ch *fA4;     /* 0x284 */
    struct Ch *fA8;     /* 0x288 */
    struct Ch *fAC;     /* 0x28C (types.h Chara.f28C) */
} Mov; /* 0xB0 */

/* the character object of this unit = include/types.h Chara (0x630), with more fields */
typedef struct Ch {
    u8 pad000[0x40];
    Vec f40;            /* 0x040 */
    Vec f50;            /* 0x050 rotation? (.y = direction) */
    Vec f60;            /* 0x060 scale (x used as scalar) */
    Vec f70;            /* 0x070 */
    Vec f80;            /* 0x080 */
    Vec f90;            /* 0x090 position */
    Vec fA0;            /* 0x0A0 */
    Vec fB0;            /* 0x0B0 */
    Vec fC0;            /* 0x0C0 */
    u8 pad0D0[0x40];
    MotSet *f110;       /* 0x110 */
    struct Ch *f114;    /* 0x114 */
    int f118;           /* 0x118 kind */
    int f11C;           /* 0x11C */
    u8 pad120[0x1C];
    u32 f13C;           /* 0x13C flags */
    u8 pad140[8];
    u16 f148;           /* 0x148 */
    u16 f14A;           /* 0x14A */
    u8 f14C;
    u8 f14D;            /* 0x14D */
    u8 f14E;            /* 0x14E side / player index */
    u8 f14F;            /* 0x14F */
    u8 pad150[4];
    u8 f154;            /* 0x154 */
    u8 f155;
    u8 f156;            /* 0x156 */
    u8 f157;            /* 0x157 */
    u8 f158;
    u8 f159;            /* 0x159 */
    u8 f15A;            /* 0x15A */
    u8 f15B;            /* 0x15B index into D_00484350 */
    u16 f15C;           /* 0x15C */
    s16 f15E;           /* 0x15E */
    f32 f160;           /* 0x160 */
    f32 f164;           /* 0x164 */
    u8 pad168[0x172 - 0x168];
    u16 f172;           /* 0x172 */
    u16 f174;           /* 0x174 */
    u8 pad176[2];
    s16 f178;           /* 0x178 index into D_004E5BE0.e[] */
    u8 pad17A[2];
    u8 f17C;            /* 0x17C */
    u8 pad17D;
    u8 f17E;            /* 0x17E */
    u8 f17F;            /* 0x17F level? (x60, x100/3) */
    u8 pad180[2];
    u8 f182;            /* 0x182 */
    u8 pad183[5];
    u16 f188;           /* 0x188 */
    u8 pad18A[6];
    s16 f190;           /* 0x190 */
    u8 pad192[2];
    s16 f194;           /* 0x194 */
    u8 pad196[2];
    s8 b198_0 : 1;      /* 0x198 */
    s8 b198_1 : 1;
    u8 pad199[3];
    s8 b19C_0 : 1;      /* 0x19C */
    s8 b19C_1 : 1;
    s8 b19C_2 : 1;
    s8 b19C_3 : 1;
    s8 b19C_4 : 1;
    s8 b19C_5 : 1;
    s8 b19C_6 : 1;
    s8 b19C_7 : 1;
    s8 b19D_0 : 1;      /* 0x19D */
    s8 b19D_1 : 1;
    s8 b19D_2 : 1;
    s8 b19D_3 : 1;
    s8 b19D_4 : 1;
    s8 b19D_5 : 1;
    s8 b19D_6 : 1;
    s8 b19D_7 : 1;
    s8 b19E_0 : 1;      /* 0x19E */
    s8 b19E_1 : 1;
    s8 b19E_2 : 1;
    s8 b19E_3 : 1;
    s8 b19E_4 : 1;
    s8 b19E_5 : 1;
    s8 b19E_6 : 1;
    s8 b19E_7 : 1;
    s8 b19F_0 : 1;      /* 0x19F */
    s8 b19F_1 : 1;
    u8 pad1A0[0x1B4 - 0x1A0];
    void *f1B4;         /* 0x1B4 */
    s16 f1B8;           /* 0x1B8 */
    u8 pad1BA[0x1D0 - 0x1BA];
    Vec f1D0;           /* 0x1D0 */
    Mov m;              /* 0x1E0 */
    u8 pad290[0x630 - 0x290];
} Ch; /* 0x630 */

#define CH(i) (&((Ch *)D_00484350)[i])

extern u16 D_0039BF60[4];
typedef struct { Mat m; u8 pad[0x200]; } Rec240;
extern Rec240 D_004C4130[];
typedef struct { u8 d[0xF0]; } Rec0F0;
extern Rec0F0 D_004C3F50[];
extern u16 D_00362E38[];
extern u16 D_00362E28[];
/* view of include/types.h GameChara with the byte at 0x28 */
typedef struct { u8 pad0[0x28]; u8 f28; u8 pad29[0xEC - 0x29]; } GChara;

void func_0016B370(Ch *o, f32 f);
void func_002DC210(Rec0F0 *p, int chara);
void func_002DC670(Rec0F0 *p);
void func_001CF140(int);
void func_00165A90(Ch *c);
void func_0025C020(int k, Ch *o);
void func_00164B50(Ch *o);
int func_001513A0(Ch *o, Ch *p, u16 k);
void func_00159060(Ch *o, int k);
int func_00152760(Ch *o, Act *a, HitPrm *p);
void func_00152990(Ch *o);
void func_001D75E0(Ch *o);
u8 func_001C5D80(int i);
void func_002785B0(void);
void func_001FA210(Ch *a, Ch *b, int mode);  /* SecretsScene.c */
extern u16 D_0039BF58[4];
extern int D_0039C4C8;
extern f32 D_0039BF7C;
/* view of ModelManager.c MdlRes (0x150): o130[1] at 0x140 */
typedef struct { u8 pad000[0x140]; u8 f140[0x10]; } MdlRes;
extern MdlRes D_0051F8A0[64];
typedef struct { u8 pad00[0x38]; u32 f38; u8 pad3C[0x120 - 0x3C]; } Rec120;
extern Rec120 D_0057E7D0[];
void func_001D5740(Ch *o, Ch *p);
/* effect object (0xC0, pool D_004BD2F0) returned by func_001776A0 */
typedef struct {
    u8 pad00[0x20];
    Vec f20;            /* 0x20 */
    Vec f30;            /* 0x30 position */
    u8 pad40[0x8C - 0x40];
    s8 b8C_0 : 1;
    s8 b8C_1 : 1;
    s8 b8C_2 : 1;
    s8 b8C_3 : 1;
    u8 pad8D[0xC0 - 0x8D];
} Eff;
extern Eff D_004BD2F0[];
Eff *func_001776A0(void);
void func_001B3320(Eff *e, void *a, void *b, Vec *pos, void *c);
extern const f32 D_00376DE8[2];
extern const f32 D_00376DF0[4];
void func_002EACD0(int id, int a, Vec *pos);
void func_001B3A30(Eff *e);
void func_001B4B40(Eff *e);
void func_001B3410(Eff *e, void *a, Vec *b, Vec *c, Ch *o);
f32 func_001FA700(void *p);         /* SecretsScene.c */
void func_001659F0(Ch *o, Vec *p);
/* work block of SecretsScene.c func_001FAA80 */
typedef struct {
    Vec *f00;
    Vec *f04;
    Ch *f08;
    f32 f0C;
    int f10;
    f32 f14;
    u8 f18;
    u8 pad19[0x40 - 0x19];
} Trace; /* 0x40 (frame size of func_00159190) */
void func_001FAA80(Trace *t);       /* SecretsScene.c (asm) */
extern int D_0039C564;
typedef struct { int f0; int f4; } Pair8;
extern Pair8 D_0057E0A0[];
int func_001CEB30(int id, void *a, int b, int c);
void func_001CEE10(Rec120 *r, int id, void *a, int b, int c);
void func_001CEF70(int id, Ch *o, int b, int c);
void func_002DC680(Rec0F0 *p, Ch *o);
void func_001D51F0(Ch *o);
void func_001D5210(Ch *o, Ch *p);
void func_00152080(Ch *o, int f);
void func_002EB0E0(u8 side, int id);
void func_002EADC0(int side, int id);
extern u8 D_004E2FC1[];
extern u8 D_004E2FC2[];
extern Vec D_00377170;  /* .rodata vector (outside the unit's range) */
void func_00165450(Ch *c, u32 kind, u32 chara, u32 d, u32 e, u32 f, u32 g, u32 h);  /* u32: the load order of the args needs unsigned params */
void func_0025C9D0(Ch *c, int k);
int func_001D76B0(Ch *o, Ch *p, Atk *q, Vec *v);
int func_0029D130(Ch *o);
/* view of a D_004E5BE0.e[] record (Obj4F5940, 0xC0) */
typedef struct {
    u8 pad00[0x8A];
    s16 f8A;
    s16 f8C;
    u8 pad8E[0x98 - 0x8E];
    f32 f98;
    f32 f9C;
    u8 padA0[0x20];
} UnitE;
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

int func_00278290(Ch *o);
void func_00156EB0(Ch *o, u16 id);  /* the unit's action setter (0x156EB0) */
f32 func_00137080(f32 x, f32 z);
void func_001D37B0(Ch *a, Ch *b, void *c, void *d, void *e, int f, int g, int h, int i, int j);
void func_00155730(Ch *a, HitPrm *b, Vec *c);
int func_0016AF20(Ch *o);
Ch *func_0016B030(Ch *o);
void func_001D59D0(Ch *o, Ch *p, int f);

/* |a| through the EE abs.s instruction (inline asm, like SecretsScene.c fminf_ee) */
inline float fabsf_ee(float a) {
    float r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}

inline void set_b9C_0(Ch *o, int v) {
    o->m.b9C_0 = v;
}

/* LCG on the scratchpad word 0x7000015C. Written with the SPR() word (not a local pointer
   like StateDemo.c rand_sp): func_00152480 needs this form, all other users match either. */
inline u32 rand_sp(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* action id after the motion set's remap list (func_001522C0, func_00155610) */
inline u16 mot_remap(Ch *o) {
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
inline void clr_bits(Ch *o, int v) {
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
int func_00151020(Ch *o) {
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
int func_001511E0(Ch *o) {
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
int func_001513A0(Ch *o, Ch *p, u16 k) {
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
u16 func_00151590(Ch *o, Ch *p, int k) {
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

inline void set_b19C_6(Ch *o, int v) {
    o->b19C_6 = v;
}

//@ func_00151A30 0x151a30
void func_00151A30(Ch *o) {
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
        D_0057E0A0[o->f14E].f0 = func_001CEB30(0x163, m, 0, g);
        D_0057E0A0[o->f14E].f4 = func_001CEB30(0x163, m, 0, g);
    } else if (k == 1) {
        a = 0x147;
        b = 0x148;
        D_0057E0A0[o->f14E].f0 = func_001CEB30(0x162, m, 0, f | 0x4325);
        D_0057E0A0[o->f14E].f4 = 0;
    } else {
        a = 0x143;
        b = 0x144;
    }
    SPR(int, 0xD60) = 5;
    func_001CEE10(&D_0057E7D0[o->f14E], a, m, 0, f | 0x324);
    SPR(int, 0xD60) = 0;
    func_001CEF70(b, o, 0, f | 0x208);
    func_0025C020(3, o);
}

//@ func_00152080 0x152080
void func_00152080(Ch *o, int f) {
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
int func_00152230(Ch *o) {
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
int func_001522C0(Ch *o) {
    func_00156EB0(o, mot_remap(o));
    return 1;
}

//@ func_00152330 0x152330
int func_00152330(Ch *o) {
    Act *a = o->m.f30;
    if ((a->f18 & 0x8000020) || (a->f14 ? a->f14->f2C & 0x400 : 0) || o->b19C_1) {
        return 0;
    }
    func_00156EB0(o, 0x64);
    return 1;
}

//@ func_001523B0 0x1523b0
int func_001523B0(Ch *o, Vec *v) {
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
int func_00152480(Ch *o, HitPrm *p, u8 k, Vec *v) {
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
int func_00152760(Ch *o, Act *a, HitPrm *p) {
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
void func_00152820(Ch *o, Act *a, HitPrm *p, int f, u8 k) {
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
void func_00152990(Ch *o) {
    func_00156EB0(o, D_0039BF60[rand_sp() % 4]);
}

//@ func_001529E0 0x1529e0
int func_001529E0(Ch *o, int k) {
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
int func_00152AA0(Ch *o, Ch *p, Atk *q) {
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

inline void set_b19C_1(Ch *o, int v) {
    o->b19C_1 = v;
}
inline void grab_end(Ch *c) {
    if (c->b19C_1) {
        func_00152080(c, 1);
        set_b19C_1(c, 0);
    }
    func_00164B50(c);
    if (c->f14E < 2) {
        func_00159060(c, 4);
    }
}

/* PARKED func_00152B30 0x152b30: 94.8% (8 bad), 8 iterations. Residual: pure FPU register
   colouring of the two products (original x in f2 = f1 * f2, y in f3 = f3 * f4; ours
   f2 = f2 * f1, f3 = f4 * f3). Found on the way: eo computed before ep and y before x in the
   source give the original's load order; the 0.0f of the last test must be a local set
   before the vu0InnerProduct block (else mtc1 lands after the block, +1 insn). */
#if 0
int func_00152B30(Ch *o, Ch *p, Atk *q, Vec *v, int *out) {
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
        f32 y = eo->f8C * eo->f9C;
        f32 x = ep->f8A * ep->f98;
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
#endif

//@ func_00153420 0x153420
void func_00153420(Ch *o, Ch *p) {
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
void func_00153650(Ch *o, Vec *v) {
    Mov *mv = &o->m;
    v->y = 0.0f;
    vu0Normalize(v, v);
    mv->f58 = func_00137080(v->x, v->z);
    func_001522C0(o);
}

//@ func_001536D0 0x1536d0
void func_001536D0(Ch *o) {
    func_00156EB0(o, 0x78);
}

//@ func_001536F0 0x1536f0
void func_001536F0(Ch *o) {
    Mov *mv = &o->m;
    vu0ScaleVector(&mv->v10, &o->f70, -1.0f);
    mv->f4C = 3.0f;
    func_00156EB0(o, 0x2A);
    o->m.f44 = 10.0f;
    o->m.b9C_1 = 1;
}

//@ func_00153ED0 0x153ed0
int func_00153ED0(Ch *o, Ch *p, Atk *q) {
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
void func_00153FF0(Ch *o, HitPrm *p, Vec *v) {
    Mov *mv = &o->m;
    v->y = 0.0f;
    vu0Normalize(v, v);
    vu0ScaleVector(&mv->v10, v, -1.0f);
    mv->f4C = p->f08;
}

//@ func_00154070 0x154070
void func_00154070(Ch *o, Ch *p, HitPrm *prm, Vec *v) {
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

inline u16 remap_id(Ch *o, u16 id) {
    if (((Big4E5BE0 *)&D_004E5BE0)->e[o->f178].data[0xAB] > 0) {
        if (id == 0x22) return 0x13;
        if (id == 0x23) return 0x14;
    }
    return id;
}
//@ func_00154180 0x154180
void func_00154180(Ch *o, HitPrm *p, Vec *v, u8 k) {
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
int func_001542D0(Ch *o, Ch *p, Life *q) {
    if (o->f110->f1C != 0x3A) return 0;
    if (p && p->b19C_1) return 1;
    if (o->f1B8 <= 0) return 1;
    return 0.25f >= (f32)q->f82 / (f32)q->f80;
}

//@ func_00155610 0x155610
void func_00155610(Ch *o, Ch *p, HitPrm *prm, Vec *v) {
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
void func_00155730(Ch *o, HitPrm *p, Vec *v) {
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
int func_001557E0(Ch *o, f32 a, f32 b) {
    Vec t;
    o->m.f48 = b * a;
    vu0ScaleVector(&t, &o->f70, o->m.f48);
    vu0AddVector(&o->f40, &o->f40, &t);
    return 0;
}

//@ func_00155D60 0x155d60
int func_00155D60(Ch *o, f32 dt) {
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
int func_00155E60(Ch *o, f32 dt) {
    Mov *mv = &o->m;
    Vec t;
    if (mv->f4C < 0.0001f) return 1;
    vu0ScaleVector(&t, &mv->v10, mv->f4C * dt);
    vu0AddVector(&o->f40, &o->f40, &t);
    if (!(mv->f30->f18 & 0x20)) mv->f4C *= 0.5f;
    return 1;
}

//@ func_00155F00 0x155f00
int func_00155F00(Ch *o) {
    Mov *mv = &o->m;
    Vec d;
    Ch *q = o->m.fA0;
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
int func_00156190(Ch *o, void *a1) {
    Mov *mv = &o->m;
    Ch *p = o->m.fA0;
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
void func_00156230(Ch *o) {
    Ch *p = func_0016B030(o);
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
void func_001562D0(Ch *o, f32 f) {
    Mov *mv = &o->m;
    u32 fl = o->f13C;
    if ((fl & 0x4000000) || (fl & 0x8000000) || (fl & 0x10000000) || (fl & 0x20000000)) {
        mv->f48 += f;
        mv->f48 = (mv->f48 > 12.0f) ? 12.0f : mv->f48;
    }
}

//@ func_00156350 0x156350
void func_00156350(Ch *o, Vec *out) {
    vu0ScaleVector(out, &o->f80, o->f60.x);
    o->f40.x += out->x;
    o->f40.z += out->z;
    vu0CopyVector(&o->f80, SPR_VEC);
}

//@ func_001563B0 0x1563b0
f32 func_001563B0(Ch *o, Mov *mv) {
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

//@ func_00157BF0 0x157bf0
static int func_00157BF0(Ch *o) {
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
int func_00157C70(Ch *o, int *a, int *b) {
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

//@ func_00158270 0x158270
f32 func_00158270(Ch *o, f32 *out) {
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
void func_00158460(Ch *o, s16 id, Atk *q) {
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
void func_00158600(Ch *o, void *a1, Atk *q) {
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
void func_001587B0(void *a0, void *a1, void *a2, Vec *v) {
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
void func_001588D0(void *a0, void *a1, void *a2, Vec *v) {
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

//@ func_00158D40 0x158d40
void func_00158D40(Ch *o, u8 kind, u8 k) {
    Ch *c = CH(o->f14E * 3 + 0x89 + k);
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
void func_00159060(Ch *o, int k) {
    int i;
    for (i = 0; i < 3; i++) {
        Ch *c = CH(o->f14E * 3 + 0x89 + i);
        if (c && c->b198_1 && (k == 4 || k == c->f15A)) {
            func_00165A90(c);
        }
    }
}

//@ func_00159120 0x159120
int func_00159120(Ch *o) {
    int n = 0;
    int i;
    for (i = 0; i < 3; i++) {
        Chara *c = &D_00484350[o->f14E * 3 + 0x89 + i];
        if (c && c->b1) {
            n++;
        }
    }
    return n;
}


/* PARKED func_00159190 0x159190: 89.6% (11 bad), 4 iterations. Residual: pure register
   colouring of the D_00484350 + f15B * 0x630 address at entry (original: base v1, index a2/a1,
   the constant 1 of the f15A test in a3; ours: base a1, index a3/a2, constant v1). Tried: CH()
   macro, Chara * / inline helpers, pointer arithmetic, switch, f15A read first. Everything
   after the first 12 instructions matches (frame 0xB0 needs the 0x40-byte Trace). */
#if 0
void func_00159190(Ch *o) {
    Ch *c = CH(o->f15B);
    if (o->f15A == 1) {
        Trace w;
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
        func_001FAA80(&w);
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
#endif

//@ func_00159940 0x159940
void func_00159940(Ch *o) {
    if (!o->b19C_1) {
        func_0016B370(o, 30.0f * (1.0f + (f32)(int)((GChara *)((GameState *)&D_004DEAB0)->chara)[((GameState *)&D_004DEAB0)->pl[o->f14E].chara].f28 / 49.0f));
    }
}

//@ func_001599E0 0x1599e0
void func_001599E0(Ch *o, Rng14 *p, f32 f) {
    if (!o->b19C_5) {
        int lo = p->f05;
        if (lo || p->f06) {
            if (f >= lo && f <= (int)p->f06) o->f148 |= p->f12;
        }
        o->f14A |= p->f12;
        o->f14A &= 0xFFC0;
    }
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
int func_0015EA30(int k) {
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


/* PARKED func_0015EB70 0x15eb70: 97.8% (4 bad, 1 insn long), 8 iterations. Residual: the
   original fills the delay slot of "blez p->f17F" with the load of p->f17E (lbu a0, 0x17E);
   ours leaves a nop there and loads it after the branch. Found: func_002EADC0 takes an int
   side (u8 made the rand ternaries schedule differently), func_002EB0E0 a u8 side, and the
   first call needs "int s = o->f14E" (gives the andi a0, a0, 0xFF of the original). */
#if 0
void func_0015EB70(Ch *o, Ch *p, Atk *q, s16 dmg, int f4, int f5, int f6) {
    int done = 0;
    if (p) {
        int s = o->f14E;
        if ((s < 2 && D_004E2FC1[0]) || (p->f14E < 2 && D_004E2FC2[0])) {
            func_002EB0E0(s, 0xD);
        }
        if (f6 && o->f110->f1C == 0x3A) {
            func_002EB0E0(o->f14E, 0x229);
            done = 1;
        } else if (p->f17F > 0 && p->f17E != 0 && p->f17E < 6) {
            if (p->f17E == 1) {
                if (o->f15C <= 0) {
                    func_002EB0E0(o->f14E, 0x233);
                    done = 1;
                }
            } else if (p->f17E == 2) {
                if (o->f172 > 0) {
                    func_002EB0E0(o->f14E, 0x234);
                    done = 1;
                }
            } else {
                func_002EB0E0(o->f14E, p->f17E + 0x232);
                done = 1;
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
#endif
