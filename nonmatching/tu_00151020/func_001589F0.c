/* PARKED func_001589F0 0x1589F0 (0x350, VU0) - batch 15: 86.3% (31 bad, orig 212 comp 196),
   9 harness runs. Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/tu_00151020/func_001589F0.c --diff
   Residual (pattern: aggregate initialiser double copy, NEW): the original initialises the
   local vectors from their .data templates (v = {0,0,1,0} at D_00362E50, w = {120,0,5,1} at
   D_00362E60) with BOTH an element-wise lwc1/swc1 copy and an lq/sq block copy of the same
   template into the same slot (w: block copy plus TWO element-wise copies). Every C form tried
   gives only one of them: aligned struct init, nested struct, const / volatile / partial init,
   1-element array -> lq/sq only; float[4] aligned array / unaligned struct -> element-wise only;
   compound literal -> element-wise into a temporary + lq/sq (frame 0xC0); union {f32[4]; Vec}
   (below) -> lq/sq, best score. Solved: stack order = declare Mat m, Vec p, Vec v (m highest),
   which took it from 77% to 85%; the record pointer s = &f->r[a1 + k] still folds the + 0x10
   after the multiply (original: base + 0x10 first, then + idx * 0x48). The C emits the two
   templates into .data: if this ever matches, the unit needs a .data range 0x362E50-0x362E70
   (both templates used only here) - check the build right away. */

/* tu_00151020 -- 0x151020-0x15FB70 (72 functions, 0xEB50 bytes). Character (Chara, 0x630)
   action / movement code: every function takes a character, most keep `Mov *mv = &o->m`
   (o + 0x1E0). Chara / Mov / Act: include/types.h. Matched in batch 9 (staging), promoted in
   batch 13; parked attempts: nonmatching/tu_00151020/. func_00157BF0 must stay static
   (func_00157C70 relies on it keeping t-registers). The rodata range (units.csv) is the jump
   table jtbl_00376E00 of func_0015EA30; D_00376DE8 / D_00376DF0 stay extern (asm users).
   Notes: docs/notes/batch9.md, docs/notes/batch13.md. */

#include "common.h"
#include "types.h"
#include "vu0.h"
#include "SecretsScene.h"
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
void func_001659F0(Chara *o, Vec *p);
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

Mat *func_00169350(Chara *o, int k);
static inline u8 cid(Chara *o) {
    if (o->f110) {
        return o->f110->f1C;
    }
    return 0x3E;
}
static inline int cid_2C(Chara *o) { u8 id = cid(o); return id == 0x2C || id == 0x1F; }
static inline int cid_2D(Chara *o) { u8 id = cid(o); return id == 0x2D || id == 0x1E; }
typedef struct { u8 d[0x48]; } Rec48;
typedef struct { u8 hdr[0x10]; Rec48 r[1]; } File48;
typedef struct { f32 v[4]; } __attribute__((aligned(16))) VA;
typedef union { f32 a[4]; Vec s; } VU;

//@ func_001589F0 0x1589f0
void func_001589F0(Chara *o, int a1) {
    Mat m;
    Vec p;
    VU v = {0.0f, 0.0f, 1.0f, 0.0f};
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
    s = &((File48 *)D_0039C4F0)->r[a1 + k];
    if (o->f11C) {
        if (k == 0) {
            vu0ApplyMatrix(&p, func_00169350(o, 0x13), (void *)0x70000030);
        } else if (k == 1) {
            VU w = {120.0f, 0.0f, 5.0f, 1.0f};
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
