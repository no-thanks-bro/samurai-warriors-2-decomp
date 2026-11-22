/* PARKED func_0015EB70 0x15eb70: 97.8% (4 bad, 1 insn long), 8 iterations. Residual: the
   original fills the delay slot of "blez p->f17F" with the load of p->f17E (lbu a0, 0x17E);
   ours leaves a nop there and loads it after the branch. Found: func_002EADC0 takes an int
   side (u8 made the rand ternaries schedule differently), func_002EB0E0 a u8 side, and the
   first call needs "int s = o->f14E" (gives the andi a0, a0, 0xFF of the original). 
   Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/tu_00151020/func_0015EB70.c --diff */

#include "common.h"
#include "types.h"
#include "vu0.h"
#include "ModelManager.h"

#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define SPR_VEC ((void *)0x700000C0)

typedef QVec Vec;  /* include/types.h */
typedef struct { Vec r[4]; } Mat;

/* attack / hit record (mv->f30->f14, third argument of func_00152AA0) */
typedef struct Atk {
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
typedef struct { Mat m; u8 pad[0x200]; } Rec240;
extern Rec240 D_004C4130[];
typedef struct { u8 d[0xF0]; } Rec0F0;
extern Rec0F0 D_004C3F50[];
extern u16 D_00362E38[];
extern u16 D_00362E28[];
/* view of include/types.h GameChara with the byte at 0x28 */
typedef struct { u8 pad0[0x28]; u8 f28; u8 pad29[0xEC - 0x29]; } GChara;

void func_0016B370(Chara *o, f32 f);
void func_002DC210(Rec0F0 *p, int chara);
void func_002DC670(Rec0F0 *p);
void func_001CF140(int);
void func_00165A90(Chara *c);
void func_0025C020(int k, Chara *o);
void func_00164B50(Chara *o);
int func_001513A0(Chara *o, Chara *p, u16 k);
void func_00159060(Chara *o, int k);
int func_00152760(Chara *o, Act *a, HitPrm *p);
void func_00152990(Chara *o);
void func_001D75E0(Chara *o);
void func_002785B0(void);
void func_001FA210(Chara *a, Chara *b, int mode);  /* SecretsScene.c */
extern u16 D_0039BF58[4];
extern int D_0039C4C8;
extern f32 D_0039BF7C;
/* view of ModelManager.c MdlRes (0x150): o130[1] at 0x140 */
typedef struct { u8 pad000[0x140]; u8 f140[0x10]; } MdlRes;
extern MdlRes D_0051F8A0[64];
typedef struct { u8 pad00[0x38]; u32 f38; u8 pad3C[0x120 - 0x3C]; } Rec120;
extern Rec120 D_0057E7D0[];
void func_001D5740(Chara *o, Chara *p);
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
void func_001B3A30(Eff *e);
void func_001B4B40(Eff *e);
void func_001B3410(Eff *e, void *a, Vec *b, Vec *c, Chara *o);
f32 func_001FA700(void *p);         /* SecretsScene.c */
void func_001659F0(Chara *o, Vec *p);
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
} Trace; /* 0x40 (frame size of func_00159190) */
void func_001FAA80(Trace *t);       /* SecretsScene.c (asm) */
extern int D_0039C564;
typedef struct { int f0; int f4; } Pair8;
extern Pair8 D_0057E0A0[];
int func_001CEB30(int id, void *a, int b, int c);
void func_001CEE10(Rec120 *r, int id, void *a, int b, int c);
void func_001CEF70(int id, Chara *o, int b, int c);
void func_002DC680(Rec0F0 *p, Chara *o);
void func_001D51F0(Chara *o);
void func_001D5210(Chara *o, Chara *p);
void func_00152080(Chara *o, int f);
void func_002EB0E0(u8 side, int id);
void func_002EADC0(int side, int id);
extern u8 D_004E2FC1[];
extern u8 D_004E2FC2[];
extern Vec D_00377170;  /* .rodata vector (outside the unit's range) */
void func_00165450(Chara *c, u32 kind, u32 chara, u32 d, u32 e, u32 f, u32 g, u32 h);  /* u32: the load order of the args needs unsigned params */
void func_0025C9D0(Chara *c, int k);
int func_001D76B0(Chara *o, Chara *p, Atk *q, Vec *v);
int func_0029D130(Chara *o);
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

int func_00278290(Chara *o);
void func_00156EB0(Chara *o, u16 id);  /* the unit's action setter (0x156EB0) */
void func_001D37B0(Chara *a, Chara *b, void *c, void *d, void *e, int f, int g, int h, int i, int j);
void func_00155730(Chara *a, HitPrm *b, Vec *c);
int func_0016AF20(Chara *o);
Chara *func_0016B030(Chara *o);
void func_001D59D0(Chara *o, Chara *p, int f);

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

/* the unit's matched functions (src/tu_00151020.c) */
int func_00151020(Chara *o);
int func_001511E0(Chara *o);
int func_001513A0(Chara *o, Chara *p, u16 k);
u16 func_00151590(Chara *o, Chara *p, int k);
void func_00151A30(Chara *o);
void func_00152080(Chara *o, int f);
int func_00152230(Chara *o);
int func_001522C0(Chara *o);
int func_00152330(Chara *o);
int func_001523B0(Chara *o, Vec *v);
int func_00152480(Chara *o, HitPrm *p, u8 k, Vec *v);
int func_00152760(Chara *o, Act *a, HitPrm *p);
void func_00152820(Chara *o, Act *a, HitPrm *p, int f, u8 k);
void func_00152990(Chara *o);
int func_001529E0(Chara *o, int k);
int func_00152AA0(Chara *o, Chara *p, Atk *q);
void func_00153420(Chara *o, Chara *p);
void func_00153650(Chara *o, Vec *v);
void func_001536D0(Chara *o);
void func_001536F0(Chara *o);
int func_00153ED0(Chara *o, Chara *p, Atk *q);
void func_00153FF0(Chara *o, HitPrm *p, Vec *v);
void func_00154070(Chara *o, Chara *p, HitPrm *prm, Vec *v);
void func_00154180(Chara *o, HitPrm *p, Vec *v, u8 k);
int func_001542D0(Chara *o, Chara *p, Life *q);
void func_00155610(Chara *o, Chara *p, HitPrm *prm, Vec *v);
void func_00155730(Chara *o, HitPrm *p, Vec *v);
int func_001557E0(Chara *o, f32 a, f32 b);
int func_00155D60(Chara *o, f32 dt);
int func_00155E60(Chara *o, f32 dt);
int func_00155F00(Chara *o);
int func_00156190(Chara *o, void *a1);
void func_00156230(Chara *o);
void func_001562D0(Chara *o, f32 f);
void func_00156350(Chara *o, Vec *out);
f32 func_001563B0(Chara *o, Mov *mv);
int func_00157BF0(Chara *o);
int func_00157C70(Chara *o, int *a, int *b);
f32 func_00158270(Chara *o, f32 *out);
void func_00158460(Chara *o, s16 id, Atk *q);
void func_00158600(Chara *o, void *a1, Atk *q);
void func_001587B0(void *a0, void *a1, void *a2, Vec *v);
void func_001588D0(void *a0, void *a1, void *a2, Vec *v);
void func_00158D40(Chara *o, u8 kind, u8 k);
void func_00159060(Chara *o, int k);
int func_00159120(Chara *o);
void func_00159940(Chara *o);
void func_001599E0(Chara *o, Rng14 *p, f32 f);
int func_0015E9D0(int *out, int id);
int func_0015EA30(int k);

inline void set_b19C_6(Chara *o, int v) {
    o->b19C_6 = v;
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

inline u16 remap_id(Chara *o, u16 id) {
    if (((Big4E5BE0 *)&D_004E5BE0)->e[o->f178].data[0xAB] > 0) {
        if (id == 0x22) return 0x13;
        if (id == 0x23) return 0x14;
    }
    return id;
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

//@ func_0015EB70 0x15eb70
void func_0015EB70(Chara *o, Chara *p, Atk *q, s16 dmg, int f4, int f5, int f6) {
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
