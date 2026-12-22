/* tu_001652F0: written from scratch in batch 196 (staging), promoted in batch 195. The file map's row
   0x1652F0-0x167600 (10 functions, all C since batch 311 Part H; .data 0x362F10-0x363010 (read by
   func_00165450) stays asm; .rodata 0x376ED0-0x376F08, the jump tables of func_00166280 and
   func_00166FC0, comes from C); boundary:
   docs/notes/batch196.md, "Unit boundary: tu_001652F0".

   Character set-up and motion code next to tu_00167600.c: a character's release
   (func_001652F0: its model instances, weapons and links) and reset (func_00165A90), its
   creation (func_00165450, func_001659B0) and placement on the ground (func_001659F0), the
   per-frame motion: the root motion of the current animation's key curves (func_00166C40),
   the pose of the bones at the current frame (func_00166280, func_00166FC0) and the matrix of the character
   (func_00167390: from its position / rotation through the VU0 micro program 0x50, then
   scaled). */

#include "common.h"
#include "types.h"          /* Chara, Mov, Act, QVec, func_00169350 */
#include "vu0.h"            /* vu0CopyVector, vu0AddVector ... */
#include "model.h"          /* ModelInst, ModelInst2, func_00150070 */
#include "MotionManager.h"  /* Eff, D_004BD2F0 */
#include "HorseModel.h"     /* func_002F3AD0 */
#include "tu_00258A10.h"    /* func_0025C520 */
#include "tu_002E9440.h"    /* func_002E9ED0 */
#include "tu_001652F0.h"     /* func_001659B0, func_00166C40 */
#include "macros.h"         /* MIN, MAX */

/* ---- types ---- */

/* a bone of a model instance (0x70; tu_00147B30.c T147Bone) */
typedef struct {
    QVec v00;           /* 0x00 */
    QVec v10;           /* 0x10 */
    f32 m20[4][4];      /* 0x20 the matrix made from v10 / v00 (VU0 micro 0x50) */
    u8 pad60[8];
    u8 f68;             /* 0x68 1 = m20 must be rebuilt */
    u8 pad69[7];
} T165Bone;

/* the second model instance a character holds at 0x11C (model.h ModelInst2, tu_00147B30.c
   T147Inst2) with the words this unit uses */
typedef struct {
    u8 pad000[0x1E8];
    int f1E8;           /* 0x1E8 */
    u8 pad1EC[4];
    T165Bone *f1F0;     /* 0x1F0 the bones */
    T165Bone *f1F4;     /* 0x1F4 the second model's bones */
    u8 pad1F8[4];
    int f1FC;           /* 0x1FC */
    u8 pad200;
    u8 f201;            /* 0x201 */
    u8 pad202[0x208 - 0x202];
    T165Bone *f208;     /* 0x208 the bones in use */
    s8 used : 1;        /* 0x20C bit 0 (ModelInst2.used) */
    s8 b1 : 1;          /*       bit 1: the second model is in use */
} T165Inst2;

/* a weapon of a character (Weapon.c, 0x70; tu_00167600.c T167Wpn): bit 0 of 0x4C = in use */
typedef struct {
    u8 pad00[0x4C];
    s8 b4C_0 : 1;       /* 0x4C */
    s8 b4C_1 : 1;
    u8 pad4D[0x70 - 0x4D];
} T165Wpn;

/* the 0x30 records at the end of a character (0x450, 10 of them) */
typedef struct {
    u8 pad00[0x24];
    s8 b24_0 : 1;       /* 0x24 */
    u8 pad25[0x30 - 0x25];
} T165Rec;

/* a character with the members types.h has in pads (Chara: 0x630) */
typedef union {
    Chara c;
    struct {
        u8 pad000[0xD0];
        QVec *fD0;          /* 0x0D0 the ground block: the position it tests (MotionManager.c MmGnd) */
        u8 padD4[0xC];
        f32 fE0;            /* 0x0E0 the ground height */
        u8 padE4[0x12C - 0xE4];
        u16 f12C;           /* 0x12C a fade's frame (func_00165DC0) */
        u16 f12E;           /* 0x12E the fade's length */
        u8 pad130[4];
        ModelInst *f134;    /* 0x134 */
        int f138;           /* 0x138 */
        u8 pad13C[0x170 - 0x13C];
        s16 f170;           /* 0x170 */
        u8 pad172[0x176 - 0x172];
        u16 f176;           /* 0x176 counts down by the frame step (func_00165DC0) */
        u8 pad178[0x17D - 0x178];
        u8 f17D;            /* 0x17D */
        u8 pad17E[0x187 - 0x17E];
        u8 f187;            /* 0x187 */
        u8 pad188[0x192 - 0x188];
        s16 f192;           /* 0x192 */
        u8 pad194[0x198 - 0x194];
        s8 b198_0 : 1;      /* 0x198 (types.h names b198_0 .. b198_3) */
        s8 b198_1 : 1;
        s8 b198_2 : 1;
        s8 b198_3 : 1;
        s8 b198_4 : 1;
        s8 b198_5 : 1;
        u8 pad199[0x19C - 0x199];
        int f19C;           /* 0x19C the four flag bytes as one word */
        ModelInst *f1A0[5]; /* 0x1A0 (HorseModel.c func_002F3AD0 frees them) */
        u8 pad1B4[0x1BB - 0x1B4];
        u8 f1BB;            /* 0x1BB */
        u8 f1BC;            /* 0x1BC */
        u8 pad1BD[0x1CC - 0x1BD];
        s16 f1CC;           /* 0x1CC */
        s16 f1CE;           /* 0x1CE */
        u8 pad1D0[0x290 - 0x1D0];
        T165Wpn w[4];       /* 0x290 */
        T165Rec r[10];      /* 0x450 */
    } x;
} T165Ch;

#define T165_INST2(o) ((T165Inst2 *)(o)->c.f11C)

/* a unit block record D_004E5BE0.e[] (tu_0016B1C0.c T16BObj): the troops at 0x80 / 0x82 */
typedef struct {
    s16 f0;             /* 0x80 troops max */
    s16 f2;             /* 0x82 troops */
} T165E80;
/* the officer data a record points to at 0x10: its size class at 0x7C */
typedef struct {
    u8 pad00[0x7C];
    u8 f7C;             /* 0x7C */
} T165Ofc;
typedef struct {
    u8 pad00[0x10];
    T165Ofc *f10;       /* 0x10 */
    u8 pad14[0x80 - 0x14];
    T165E80 f80;        /* 0x80 */
    u8 pad84[0xB8 - 0x84];
    u32 fB8;            /* 0xB8 flags: 0x200 a player's */
} T165Obj;
#define T165E(p) ((T165Obj *)&D_004E5BE0.e[(p)->f178])

/* the motion set of a character (o->f110; tu_00151020.c MotSet / Mot20, types.h declares
   the struct tag): a 0x20 record per action, its animation in one of three tables */
typedef struct {
    u8 pad0[2];
    u16 f02;            /* 0x02 animation index */
    u8 pad4[0x18];
    u32 f1C;            /* 0x1C 0x40000000: the common table, 0x80000000: the set's second */
} T165Mot20;
struct MotSet {
    u8 pad0[8];
    T165Mot20 *f08;     /* 0x08 */
    u8 pad0C[4];
    s8 b10_0 : 1;       /* 0x10 the set is loaded (MotionManager.c MmRec.b50_0) */
    u8 pad11[0xB];
    u8 f1C;             /* 0x1C character id */
};
/* MotionManager.c's motion records (MmRec, 0xD0; 62 of them): the motion set at 0x40 */
typedef struct {
    u8 pad00[0x40];
    struct MotSet f40;  /* 0x40 */
    u8 pad60[0xD0 - 0x60];
} T165Set;
extern T165Set D_004C45D0[62];
/* ModelManager.c's resources (MdlRes, 0x150: f4 nonzero = set up) and parameter records
   (MdlParam, 0xA0) */
typedef struct {
    void *buf;          /* 0x00 */
    int f4;             /* 0x04 */
    u8 pad08[0x150 - 8];
} T165Res;
extern T165Res D_0051F8A0[64];
typedef struct {
    u8 pad[0xA0];
} T165Prm;
extern T165Prm *D_0039C4F4;
/* the colours a character's kind picks (.data 0x362F10: 4 tables of 4, by f14E % 4) */
extern QVec D_00362F10[4];
extern QVec D_00362F50[4];
extern QVec D_00362F90[4];
extern QVec D_00362FD0[4];
/* a key stream (tu_00147B30.c T147KeyHdr): f4 channels from `keys` on */
typedef struct {
    u32 f0;             /* 0x00 */
    u32 f4;             /* 0x04 number of channels */
    int f8;             /* 0x08 length */
    u32 keys[1];        /* 0x0C */
} T165Keys;
/* an animation (0x20; tu_00151020.c Anm20) and a set's tables (0xD0; AnmSet) */
typedef struct { T165Keys *f00; u8 pad[0x1C]; } T165Anm;
typedef struct { T165Anm *f00; u8 pad04[0x4C]; T165Anm *f50; u8 pad54[0xD0 - 0x54]; } T165AnmSet;
extern T165Anm *D_004C7838[];       /* .bss the common animations */
extern T165AnmSet D_004C45E8[];     /* .bss one per character */

/* a 4 x 4 matrix (MotionManager.c MmMat) */
typedef struct { f32 m[4][4]; } __attribute__((aligned(16))) T165Mat;

/* c holds someone (grab link) and its grab slot is set (tu_00167600.c's t167_held) */
static inline int t165_held(Chara *c) {
    return c->m.fA4 != NULL ? c->m.f95 < 0xFF : 0;
}

/* ---- functions of other units ---- */

/* func_00150DE0 / func_00150EF0 / func_00150F80: model.h (tu_0014FF00, batch 251) */
void func_0016AF20(Chara *o);                   /* tu_00167600.c (returns int there) */
void func_0016D940(T165Wpn *w);                 /* Weapon.c: release a weapon */
void func_00164B50(Chara *o);                   /* tu_00164810 */
void func_00249FE0(u8 side);                   /* tu_002488C0.c */
void func_001FCEE0(Chara *o);                   /* StgTexture.c */
void func_001FCE50(Chara *o);                   /* StgTexture.c */
void func_00152080(Chara *o, int f);            /* tu_00151020.c */
void func_001B4A30(Eff *p);                     /* Bullet.c */
void func_001FA780(void *p);                    /* the ground test (MotionManager.c) */
int func_00165450(T165Ch *o, u32 kind, u32 chara, u32 d, u32 e, u32 f, u32 g, u32 h);
void func_0016B830(Chara *o);                   /* tu_0016B6D0.c: the musou gauge's frame */
void func_002DD150(Chara *o, f32 f);            /* tu_002DC670 (asm) */
void func_001D5310(Chara *o);                   /* tu_001D5280 */
int func_001FCDA0(Chara *c);                    /* StgTexture.c */
int func_0016B680(Chara *o, f32 f);             /* tu_0016B1C0.c: musou gauge + f */

/* ---- prototypes ---- */

void func_001652F0(T165Ch *o);
void func_001659F0(T165Ch *o, QVec *p);
void func_00165A90(T165Ch *o);
void func_00165DC0(T165Ch *o, f32 f);

/* ---- functions ---- */

/* the first two stores of the instance's release (a local pointer works the same; the two
   stores through o->f11C read it again in between: 95.5%) */
/* the bones a ModelInst2 shows (tu_00147B30.c t147_bones) */
static inline T165Bone *t165_bones(T165Inst2 *p)
{
    T165Bone *e;
    if (p->b1 && p->f1F4 != NULL) {
        e = p->f1F4;
    } else {
        e = p->f1F0;
    }
    return e;
}

static inline void t165_clr(T165Inst2 *q)
{
    q->f1FC = 0;
    q->f201 = 0;
}

/* release character o: its model instances, the lock-on and grab links, its weapons */
//@ func_001652F0 0x1652F0
void func_001652F0(T165Ch *o)
{
    Mov *m;
    Chara *p;
    int i;

    t165_clr(T165_INST2(o));
    T165_INST2(o)->used = 0;
    T165_INST2(o)->f1E8 = 0;
    o->c.f11C = 0;
    m = &o->c.m;
    if (o->c.m.f90 != NULL) {
        p = o->c.m.f90;
        m->f90 = NULL;
        p->m.f90 = NULL;
    }
    p = m->fA0;
    if (p != NULL) {
        func_0016AF20(&o->c);
        func_00150DE0(p);
        func_00150DE0(&o->c);
    }
    o->c.b19D_0 = 0;
    for (i = 0; i < 4; i++) {
        if (o->x.w[i].b4C_0) {
            func_0016D940(&o->x.w[i]);
        }
    }
    o->c.f130 = NULL;
    if (o->x.f134 != NULL) {
        func_00150070(o->x.f134, NULL);
        o->x.f134->used = 0;
        o->x.f134 = NULL;
    }
    func_00164B50(&o->c);
    func_002F3AD0(o->x.f1A0);
    o->c.f16C = NULL;
    o->c.b19E_5 = 0;
    o->c.f1B4 = NULL;
    func_00249FE0(o->c.f14E);
}

/* set up character o as kind / chara (the motion set; 0x24 / 0x26 when chara's is not loaded,
   then d = 0x6F): a kind whose model resource is not set up takes the first set-up one of
   0x22..0x37, else of 0..0x20 (not for the stage objects 0x3D..0x3F); the parameter record,
   the side / level bytes, the state reset, the size class from the unit record's officer data
   (players' records; else 7), the colour f60 by kind and f14E % 4 for a big character with h
   set. What decided it (batch 195): the resource test as `(D_0051F8A0[i].f4 != 0) ^ 1` + continue
   (`sltu; xori; bnez`: `!x`, `!(u8)(x != 0)`, a bool inline give `xor; sltiu`: 98.8%), the colour
   copies as vu0CopyVector (`lq a2 / sq a2` through the address), the default colour arm first
   (`if (!big || ...)`), the size clamp `(f1BA < 3) ? f1BA : 3` */

//@ func_00165450 0x165450
int func_00165450(T165Ch *o, u32 kind, u32 chara, u32 d, u32 e, u32 f, u32 g, u32 h)
{
    int i;
    T165Obj *r;

    o->c.f118 = kind;
    if (!D_0051F8A0[kind].f4) {
        if (kind != 0x3D && kind != 0x3E && kind != 0x3F) {
            for (i = 0x22; i < 0x38; i++) {
                if ((D_0051F8A0[i].f4 != 0) ^ 1) {
                    continue;
                }
                kind = i;
                break;
            }
            if (!D_0051F8A0[kind].f4) {
                for (i = 0; i < 0x21; i++) {
                    if ((D_0051F8A0[i].f4 != 0) ^ 1) {
                        continue;
                    }
                    kind = i;
                    break;
                }
            }
        }
        o->c.f118 = kind;
    }
    if (!D_004C45D0[chara].f40.b10_0) {
        chara = D_004C45D0[0x26].f40.b10_0 ? 0x26 : 0x24;
        d = 0x6F;
    }
    o->c.f114 = (void *)&D_0039C4F4[kind];
    o->c.f110 = &D_004C45D0[chara].f40;
    func_00150EF0(&o->c);
    o->c.f156 = e;
    o->c.f154 = f;
    o->c.f14F = g;
    o->c.b198_1 = 1;
    o->c.b19C_4 = 1;
    if (kind == 0x3C) {
        o->c.f155 = 1;
    } else if (kind - 0x3D < 3) {
        o->c.f155 = 2;
    } else {
        o->c.f155 = 0;
    }
    o->c.f158 = d;
    o->x.f138 = 0;
    o->x.f17D = 0;
    o->c.f15C = 0;
    o->c.f172 = 0;
    o->c.f174 = 0;
    o->x.f170 = 0;
    o->x.f176 = 0;
    o->c.f17F = 0;
    o->c.f17E = 0;
    o->c.f16C = NULL;
    o->x.f12C = 0;
    o->x.f12E = 0;
    o->c.f128 = -1;
    o->c.f15E = 0;
    o->x.f187 = 0;
    o->c.f18A = 0;
    o->c.f18B = 0;
    o->c.f157 = 0;
    o->c.f194 = 0;
    o->c.f185 = 0x17;
    o->c.f14D = 0x80;
    o->c.f120 = 0;
    o->c.f14C = 0x40;
    o->c.f188 = 0;
    o->c.f190 = 0;
    o->x.f192 = 0;
    o->x.f1BC = 0;
    o->x.f1BB = 0;
    o->c.f1B4 = NULL;
    o->x.b198_5 = 0;
    o->x.f1CC = -1;
    o->x.f1CE = -1;
    r = T165E(&o->c);
    if (r != NULL && (r->fB8 & 0x200)) {
        if (r->f10 != NULL) {
            o->c.f1BA = r->f10->f7C;
            o->c.f1BA = (o->c.f1BA < 3) ? o->c.f1BA : 3;
        } else {
            o->c.f1BA = 7;
        }
    } else {
        o->c.f1BA = 7;
    }
    if (o->c.f110->f1C == 0x3A) {
        o->c.f1B8 = r->f80.f2;
    } else {
        o->c.f1B8 = 0;
    }
    o->x.f19C = 0;
    if ((u32)o->c.f1BA <= 3 || o->c.f118 >= 0x3C || !h) {
        vu0CopyVector(&o->c.f60, &D_00362F10[0]);
    } else if (kind == 0x2E) {
        vu0CopyVector(&o->c.f60, &D_00362F50[o->c.f14E % 4]);
    } else if (kind == 0x31) {
        vu0CopyVector(&o->c.f60, &D_00362F90[o->c.f14E % 4]);
    } else if (kind == 0x32) {
        vu0CopyVector(&o->c.f60, &D_00362FD0[o->c.f14E % 4]);
    } else {
        vu0CopyVector(&o->c.f60, &D_00362F10[o->c.f14E % 4]);
    }
    if (o->c.f118 != 0x3C) {
        o->c.f180 = 0x10;
    }
    if ((u32)(o->c.f118 - 0x3D) < 3) {
        func_001FCDA0(&o->c);
    }
    return 1;
}

/* a new character of kind 0x3C, chara 0x36 (u8 v at 0x180) */
//@ func_001659B0 0x1659B0
void func_001659B0(Chara *o, u32 f, int v)
{
    o->f180 = v;
    func_00165450((T165Ch *)o, 0x3C, 0x36, 0x85, 0xF, f, 0, 0);
}

/* put o at p on the ground (tu_00151020.c's pos_sync is the tail) */
//@ func_001659F0 0x1659F0
void func_001659F0(T165Ch *o, QVec *p)
{
    vu0CopyVector(&o->c.f40, p);
    o->x.fD0 = &o->c.f40;
    func_001FA780(&o->x.fD0);
    if (!o->c.b19E_6) {
        o->c.f40.y = o->x.fE0;
    }
    o->c.f80.x = 0.0f;
    o->c.f80.y = 0.0f;
    o->c.f80.z = 0.0f;
    o->c.f80.w = 0.0f;
    vu0AddVector(&o->c.f90, &o->c.f40, &o->c.f80);
    vu0CopyVector(&o->c.fB0, &o->c.f90);
    vu0CopyVector(&o->c.fA0, &o->c.f40);
}

/* reset character o: the stage object (kinds 0x3D..0x3F), the grab, its bullets; then, if
   it was in use, everything. What decided it: i declared before e (the pointer then gets s0,
   the counter s1), `&o->c == e->f88`, the record loop with its own pointer and the
   original's counter 2..12 (`r` set first; `i = 0 .. 10` gives another counter, `i = 2`
   first moves its `li`) */
//@ func_00165A90 0x165A90
void func_00165A90(T165Ch *o)
{
    int i;
    Eff *e;
    T165Rec *r;

    if ((u32)(o->c.f118 - 0x3D) < 3) {
        if (func_0016B260(&o->c) && o->c.f11C) {
            func_001FCEE0(&o->c);
        } else {
            func_001FCE50(&o->c);
        }
    }
    if (o->c.b19C_1) {
        func_00152080(&o->c, 1);
    }
    o->c.f13C = 0;
    vu0CopyVector(&o->c.f1D0, (void *)0x700000C0);
    func_00150F80(&o->c);
    for (i = 0, e = D_004BD2F0; i < 0x40; i++, e++) {
        if (e->b8C_0 && &o->c == (Chara *)e->f88) {
            func_001B4A30(e);
        }
    }
    if (!o->c.b198_1) {
        return;
    }
    if (o->c.f11C) {
        func_001652F0(o);
    }
    func_0025C520(&o->c);
    if (o->c.b19C_1) {
        func_00152080(&o->c, 1);
        o->c.b19C_1 = 0;
    }
    o->c.f114 = NULL;
    o->c.f110 = NULL;
    o->c.f118 = 0x40;
    o->c.f156 = 0xF;
    o->c.f154 = 3;
    o->c.f14F = 0xFF;
    o->c.b198_1 = 0;
    o->c.b19E_5 = 0;
    o->c.f155 = 4;
    o->c.f158 = 0x85;
    o->x.f138 = 0;
    o->x.f17D = 0;
    o->c.f15C = 0;
    o->c.f172 = 0;
    o->c.f174 = 0;
    o->x.f170 = 0;
    o->x.f176 = 0;
    o->c.f17F = 0;
    o->c.f17E = 0;
    o->c.f16C = NULL;
    o->c.f180 = 0x10;
    o->c.f15E = 0;
    o->x.f187 = 0;
    o->c.f18A = 0;
    o->c.f18B = 0;
    o->c.f157 = 0;
    o->c.f194 = 0;
    o->c.f120 = 0;
    o->c.f188 = 0;
    o->c.f190 = 0;
    o->x.f192 = 0;
    o->x.f1BC = 0;
    o->c.f1BA = 7;
    o->c.f1B4 = NULL;
    o->c.f1B8 = 0;
    o->x.b198_5 = 0;
    o->x.f1CC = -1;
    o->x.f1CE = -1;
    o->x.f19C = 0;
    if (o->c.f128 != -1) {
        func_002E9ED0(o->c.f128);
        o->c.f128 = -1;
    }
    for (i = 0; i < 4; i++) {
        o->x.w[i].b4C_1 = 0;
    }
    for (r = o->x.r, i = 2; i < 12; i++, r++) {
        r->b24_0 = 0;
    }
}

/* the frame step of character o (f = frames since the last one): the musou gauge (func_0016B830),
   the troop refill (a unit record whose troops are under min(max / 4, 50) gets 1 every 8th
   frame), the last attacker forgotten, the countdown at 0x176, the fade 0x12C / 0x12E (b19C_2
   out, b19C_3 in) and its alpha 0x14D. What decided it (batch 195): the troop test as `(u8)(a <
   b)` (the compare is a value, `slt v0` + `beqz`; plain `a < b` duplicates the slt into both
   arms of the MIN: 98.0%; `opt_arithtransformation off` with `!= 0` matches too), the clamp as
   `(128.0f > v) ? v : 128.0f` (c.le.s 128, v), one float v converted at the join, and `f12E >
   f12C` (f12E loaded first) */
//@ func_00165DC0 0x165DC0
void func_00165DC0(T165Ch *o, f32 f)
{
    s16 k = MAX(f, 1.0f);
    T165E80 *s;
    int t;
    f32 v;

    func_0016B830(&o->c);
    if (!o->c.b19C_1) {
        s = &T165E(&o->c)->f80;
        if ((u8)(s->f2 < MIN(s->f0 / 4, 50)) && !(o->x.f138 & 7)) {
            func_0016B680(&o->c, 1.0f);
        }
    }
    if (o->c.m.f30->f18 & 0x2014) {
        o->x.f17D = 0;
    }
    if (o->c.f144 != NULL && !((T165Ch *)o->c.f144)->x.f17D) {
        o->c.f144 = NULL;
    }
    func_002DD150(&o->c, f);
    if (k < o->x.f176) {
        o->x.f176 -= (u16)k;
    } else {
        o->x.f176 = 0;
    }
    if (o->c.b19C_2) {
        if (o->x.f12C > 0) {
            o->x.f12C--;
        } else if (func_0016B260(&o->c)) {
            o->c.b19C_3 = 0;
            o->c.b19C_2 = 0;
            o->x.f12C = 0;
            o->x.f12E = 0;
            func_001D5310(&o->c);
        } else if (o->c.f11C) {
            o->c.b19C_3 = 0;
            o->c.b19C_2 = 0;
            o->x.f12C = 0;
            o->x.f12E = 0;
            func_001652F0(o);
        }
    }
    if (o->x.f12E != 0) {
        if (o->c.b19C_2 && func_0016B260(&o->c)) {
            v = 128.0f * o->x.f12C / (o->x.f12E - 16.0f);
            v = (128.0f > v) ? v : 128.0f;
        } else {
            v = 128.0f * o->x.f12C / o->x.f12E;
        }
        t = v;
        o->c.f14D = (t < 0x80) ? t : 0x80;
    } else if (!o->c.b19C_7) {
        o->c.f14D = 0x80;
    }
    if (o->c.b19C_3 && o->c.f11C) {
        if (o->x.f12E > o->x.f12C) {
            o->x.f12C++;
        }
        if (o->x.f12E == o->x.f12C) {
            o->c.b19C_3 = 0;
            o->c.b19C_2 = 0;
            o->x.f12C = 0;
            o->x.f12E = 0;
        }
    }
    o->x.f138++;
    o->c.b19C_0 = 1;
    o->c.b19F_5 = 0;
}

/* the model a T165Inst2 points to (tu_00147B30.c T147Mdl) and the words T165Inst2 has in pads */
typedef struct {
    u8 pad00[0x24];
    u16 f24;            /* 0x24 the last bone a motion sets */
    u8 pad26[3];
    u8 f29;             /* 0x29 number of bones of group 0 */
} T165Mdl;
typedef struct {
    u8 pad000[0x1E8];
    T165Mdl *f1E8;      /* 0x1E8 */
    T165Mdl *f1EC;      /* 0x1EC the second model */
    T165Bone *f1F0;     /* 0x1F0 */
    T165Bone *f1F4;     /* 0x1F4 */
    u8 pad1F8[0x204 - 0x1F8];
    u32 f204;           /* 0x204 number of bones */
    T165Bone *f208;     /* 0x208 */
    s8 used : 1;        /* 0x20C */
    s8 b1 : 1;
    u8 pad20D[3];
    f32 f210;           /* 0x210 */
    f32 f214;           /* 0x214 > 0: a pose blend runs */
} T165InstV;
#define T165_IV(o) ((T165InstV *)(o)->f11C)
#define T165_IV_MDL(p) ((p)->b1 ? (p)->f1EC : (p)->f1E8)
extern u8 D_004C45B0[];     /* .bss MotionManager.c's MdlObj20: an animation of the bones 0x1A..0x2E */
void func_0014DD70(void *p, T165Anm *a, f32 t);                     /* tu_00147B30.c */
void func_0014DBB0(void *p, T165Anm *a, u32 lo, u32 hi, f32 t);     /* tu_00147B30.c */
void func_0014E390(void *p, void *a, void *b, int k, f32 t);        /* tu_00147B30.c */
void func_0014E750(void *p);                                        /* tu_00147B30.c */
void func_0014DA90(void *p);                                        /* tu_00147B30.c */

/* the bones 0x1A..0x2E of an animation at time t (tu_002EC250.c's t2ec_keys) */
static inline void t165_keys(T165Bone *bones, T165Anm *a, f32 t)
{
    T165Keys *h = a->f00;
    u32 *p = h->keys;
    u32 i;
    u32 type;
    u32 w;
    u32 k;
    u32 n;
    u32 cnt;
    f32 *q;
    f32 v;
    u32 ty;

    for (i = 0; i < h->f4; i++) {
        w = *p;
        k = w & 0xFF;
        n = (w >> 13) & 7;
        cnt = (w >> 18) & 0x3FFF;
        q = (f32 *)(p + 1);
        if (k >= 0x1A && k < 0x2F) {
            T165Bone *b;

            type = (w >> 8) & 0x1F;
            if (n == 0) {
                v = 0.0f;
            } else if (n == 1) {
                v = q[0];
            } else {
                int j;
                f32 prev = 0.0f;
                f32 *s;
                f32 u, d;

                for (j = 0; q[j] <= t; j += n) {
                    prev = q[j];
                }
                s = &q[j];
                d = s[0] - prev;
                u = (t - prev) / d;
                v = s[4] + (s[1] * (u * (u * u)) + s[2] * (u * u) + u * s[3]);
            }
            b = &bones[k];
            b->f68 = 1;
            ty = type;
            switch (ty) {
            case 0: b->v10.x = v; break;
            case 1: b->v10.y = v; break;
            case 2: b->v10.z = v; break;
            case 3: b->v00.x = v; break;
            case 4: b->v00.y = v; break;
            case 5: b->v00.z = v; break;
            }
        }
        p = (u32 *)q + n * cnt;
    }
}

/* the animation of action a in o's motion set */
static inline T165Anm *t165_anm(Chara *o, Act *a)
{
    T165Mot20 *e = &o->f110->f08[a->f00];
    T165Anm *x;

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

/* o is posed this frame: a far character only every second one */
static inline int t165_due(Chara *o)
{
    int n;

    if (o->f118 == 0x3C) {
        return 1;
    }
    n = D_0039C4C8;
    if (o->f14E % 2 == (n & 1) && o->f181 > 1 && (o->m.f30->f18 & 0x20101)) {
        return 0;
    }
    return 1;
}

/* Extra bones first (0x1A..0x2E, from D_004C45B0 at frame 0), the action's motion (a far character
   every second frame: t165_due), the second action's from bone 8 on, the blend f1B4, the root bone's
   offset, the head bone's turn m.f60, the matrices; then f80 (the motion's offset turned by o's
   rotation) and f90 = position + f80, or both from the holder m.fA8. What decided it: a second name
   for a value read in a later block (`ty = type;`, `Act *c = a;`: the first then stays a declared
   local and is numbered as one), the animation of the second action in its own statement, the frame
   counter read before o->f14E, `f181 > 1` / `f204 > 2` / `f29 > 0x1A`, the keys in the order k, n,
   cnt, q */
//@ func_00166280 0x166280
void func_00166280(Chara *o)
{
    Mov *m = &o->m;
    int f = 0;

    if (o->b19C_7 && o->f15A == 3) {
        f = 1;
    }
    if (T165_IV(o)->f1E8->f29 > 0x1A) {
        T165Anm *const a = (T165Anm *)D_004C45B0;
        t165_keys(T165_IV(o)->f1F0, a, 0.0f);
    }
    if (t165_due(o)) {
        func_0014DD70((void *)o->f11C, t165_anm(o, m->f30), m->f3C);
    }
    if (m->f70 != NULL) {
        T165Anm *x = t165_anm(o, m->f70);

        func_0014DBB0((void *)o->f11C, x, 8, T165_IV_MDL(T165_IV(o))->f24, m->f74);
    }
    if (o->f1B4 != NULL) {
        void *r = &D_0051F8A0[o->f118].pad08[0x108];

        func_0014E390((void *)o->f11C, r, o->f1B4, 0, 0.0f);
        func_0014E390((void *)o->f11C, r, o->f1B4, 1, 0.0f);
        func_0014E390((void *)o->f11C, r, o->f1B4, 2, 0.0f);
        o->f1B4 = NULL;
    }
    if (f) {
        T165Bone *b = t165_bones((T165Inst2 *)o->f11C);

        b->v00.x = 0.0f;
        b->v00.y = 0.0f;
        b->v00.z = 0.0f;
        b->v00.w = 1.0f;
    } else if (o->b19F_7) {
        T165Bone *b = t165_bones((T165Inst2 *)o->f11C);

        b->v00.x = 0.0f;
        b->v00.z = 0.0f;
    }
    {
        Act *a = m->f30;

        if (o->f11C) {
            T165Bone *b = t165_bones((T165Inst2 *)o->f11C);
            Act *c = a;
            f32 y = o->f114->f80.x;

            if (c->f1C & 0x40000000) {
                b->v00.y *= y / 117.468f;
            }
            if (!(c->f18 & 0x40020)) {
                if (b->v00.y < -1.0f * y) {
                    b->v00.y = -1.0f * y;
                }
            }
        }
    }
    if (o->m.f30->f18 & 0x80000000) {
        f32 z = o->m.f60;
        T165Bone *b = &T165_IV(o)->f208[8];

        b->v10.z = wrap_h(b->v10.z + z);
    }
    if (T165_IV(o)->f214 > 0.0f) {
        func_0014E750((void *)o->f11C);
    }
    if (t165_due(o)) {
        func_0014DA90((void *)o->f11C);
    }
    if (f) {
        T165Bone *b;

        b = &T165_IV(o)->f208[3];
        func_00118BC0(b->m20, 0x40);
        b->m20[3][3] = 1.0f;
        b = &T165_IV(o)->f208[2];
        func_00118BC0(b->m20, 0x40);
        b->m20[3][3] = 1.0f;
    }
    {
        Chara *p = o->m.fA8;

        if ((o->m.f30->f18 & 0x8000000) && p != NULL && p->f11C) {
            vu0CopyVector(&o->f80, T165_IV(o)->f208);
            o->f80.w = 0.0f;
            if (T165_IV(p)->f204 > 2) {
                void *t = func_00169350(p, m->f94);

                o->f80.w = 1.0f;
                vu0ApplyMatrix(&o->f90, t, &o->f80);
                o->f80.w = 0.0f;
            } else {
                T165Bone *b = T165_IV(o)->f208;
                T165Mat r;

                vu0Micro40(&r, &o->f50);
                vu0MulMatrix(&r, &r, (void *)0x70000080);
                vu0ApplyMatrix(&o->f80, &r, b);
                o->f80.w = 0.0f;
                vu0AddVector(&o->f90, &o->f40, &o->f80);
                o->f90.y -= p->f114->f80.x;
            }
        } else {
            T165Bone *b = T165_IV(o)->f208;
            T165Mat r;

            vu0Micro40(&r, &o->f50);
            vu0MulMatrix(&r, &r, (void *)0x70000080);
            vu0ApplyMatrix(&o->f80, &r, b);
            o->f80.w = 0.0f;
            vu0AddVector(&o->f90, &o->f40, &o->f80);
        }
    }
}

/* the three channels 3 / 4 / 5 of bone 0 at time t into o->f80 */
static inline void t165_root(Chara *o, T165Anm *a, f32 t)
{
    T165Keys *h = a->f00;
    u32 *p = h->keys;
    u32 i;
    u32 found;
    u32 w;
    u32 k;
    u32 n;
    u32 type;
    u32 cnt;
    f32 *q;
    f32 v;

    if ((f32)h->f8 <= t) {
        return;
    }
    found = 0;
    for (i = 0; i < h->f4; i++) {
        w = *p;
        k = w & 0xFF;
        n = (w >> 13) & 7;
        cnt = (w >> 18) & 0x3FFF;
        q = (f32 *)(p + 1);
        if (k == 0) {
            type = (w >> 8) & 0x1F;
            if (n == 0) {
                v = 0.0f;
            } else if (n == 1) {
                v = q[0];
            } else {
                int j;
                f32 prev = 0.0f;
                f32 *s;
                f32 u, d;

                for (j = 0; q[j] <= t; j += n) {
                    prev = q[j];
                }
                s = &q[j];
                d = s[0] - prev;
                u = (t - prev) / d;
                v = s[4] + (s[1] * (u * (u * u)) + s[2] * (u * u) + u * s[3]);
            }
            switch (type) {
            case 3: found++; o->f80.x = v; break;
            case 4: found++; o->f80.y = v; break;
            case 5: found++; o->f80.z = v; break;
            }
            if (found >= 3) {
                return;
            }
        }
        p = (u32 *)q + n * cnt;
    }
}

/* The root motion of o at its frame m.f3C: f80 = the motion's offset turned by o's rotation
   (without a motion the holder's height downwards), then f90 = position + f80, 150 higher up
   with flag 0x8000000 */
//@ func_00166C40 0x166c40
void func_00166C40(Chara *o)
{
    T165Mat r;

    if ((o->m.f30->f18 & 0x40020) || o->m.f30->f14) {
        Mov *m = &o->m;
        T165Anm *a = t165_anm(o, o->m.f30);

        t165_root(o, a, m->f3C);
        vu0Micro40(&r, &o->f50);
        vu0MulMatrix(&r, &r, (void *)0x70000080);
        vu0ApplyMatrix(&o->f80, &r, &o->f80);
        o->f80.w = 0.0f;
    } else {
        f32 y;

        o->f80.x = 0.0f;
        y = o->f114->f80.x;
        o->f80.y = -1.0f * y;
        o->f80.z = 0.0f;
        o->f80.w = 0.0f;
    }
    vu0AddVector(&o->f90, &o->f40, &o->f80);
    if (o->m.f30->f18 & 0x8000000) {
        o->f90.y -= 150.0f;
    }
}

/* the bones up to lim of an animation at o's frame m.f3C */
static inline void t165_pose(Chara *o, T165Anm *a, u32 lim)
{
    T165Bone *bones = t165_bones((T165Inst2 *)o->f11C);
    T165Keys *h = a->f00;
    u32 *p = h->keys;
    f32 t = o->m.f3C;
    u32 i;
    u32 type;
    u32 w;
    u32 k;
    u32 n;
    u32 cnt;
    f32 *q;
    f32 v;
    u32 ty;

    for (i = 0; i < h->f4; i++) {
        w = *p;
        k = w & 0xFF;
        n = (w >> 13) & 7;
        cnt = (w >> 18) & 0x3FFF;
        q = (f32 *)(p + 1);
        if (!(lim < k)) {
            T165Bone *b;

            type = (w >> 8) & 0x1F;
            if (n == 0) {
                v = 0.0f;
            } else if (n == 1) {
                v = q[0];
            } else {
                int j;
                f32 prev = 0.0f;
                f32 *s;
                f32 u, d;

                for (j = 0; q[j] <= t; j += n) {
                    prev = q[j];
                }
                s = &q[j];
                d = s[0] - prev;
                u = (t - prev) / d;
                v = s[4] + (s[1] * (u * (u * u)) + s[2] * (u * u) + u * s[3]);
            }
            b = &bones[k];
            b->f68 = 1;
            ty = type;
            switch (ty) {
            case 0: b->v10.x = v; break;
            case 1: b->v10.y = v; break;
            case 2: b->v10.z = v; break;
            case 3: b->v00.x = v; break;
            case 4: b->v00.y = v; break;
            case 5: b->v00.z = v; break;
            }
        }
        p = (u32 *)q + n * cnt;
    }
}

/* The pose of o's bones 0..6 (kind 0x3E) or 0..8 at its frame m.f3C, the first bone's height
   scaled and limited by the holder's f80.x, the matrices of the marked bones; then f80 = 0 and
   f90 = the position */
//@ func_00166FC0 0x166fc0
void func_00166FC0(Chara *o)
{
    Mov *m = &o->m;
    u32 lim;
    T165Bone *r;
    u32 i;

    if (o->f118 == 0x3E) {
        lim = 6;
    } else {
        lim = 8;
    }
    {
        T165Anm *a = t165_anm(o, o->m.f30);

        t165_pose(o, a, lim);
    }
    {
        Act *act = m->f30;

        if (o->f11C) {
            T165Bone *b = t165_bones((T165Inst2 *)o->f11C);
            Act *c = act;
            f32 y = o->f114->f80.x;

            if (c->f1C & 0x40000000) {
                b->v00.y *= y / 117.468f;
            }
            if (!(c->f18 & 0x40020)) {
                if (b->v00.y < -1.0f * y) {
                    b->v00.y = -1.0f * y;
                }
            }
        }
    }
    r = t165_bones((T165Inst2 *)o->f11C);
    ((T165Inst2 *)o->f11C)->f208 = r;
    for (i = 0; i < lim; i++, r++) {
        if (r->f68) {
            r->f68 = 0;
            vu0Micro50(r->m20, &r->v10, &r->v00);
        }
    }
    o->f80.x = 0.0f;
    o->f80.y = 0.0f;
    o->f80.z = 0.0f;
    o->f80.w = 0.0f;
    vu0CopyVector(&o->f90, &o->f40);
}

/* o's matrix (at 0) from its rotation and position: a character carried by its holder
   (action flag 0x8000000) takes the holder's position, one held by a grab takes the matrix
   of the holder's part (its position divided by w); the micro program 0x50, then for a
   big character (f1BA >= 4, kind < 0x3C) or one with b19C_7 the scale f60. The size test
   is `(u32)f1BA <= 3` (sltiu into at; `< 4`, `< 4u` give slti) */
//@ func_00167390 0x167390
void func_00167390(Chara *o)
{
    Mov *m = &o->m;
    T165Mat s;

    if (o->m.f30->f18 & 0x8000000) {
        vu0CopyVector(&o->f40, &m->fA8->f40);
        vu0CopyVector(&o->f50, &m->fA8->f50);
    } else if (t165_held(o)) {
        if (m->fA4->f11C) {
            void *t = func_00169350(m->fA4, m->f95);

            vu0ApplyMatrix(&o->f40, t, (void *)0x70000030);
            vu0DivVector(&o->f40, &o->f40, o->f40.w);
            vu0CopyVector(&o->f50, &m->fA4->f50);
        } else {
            vu0CopyVector(&o->f40, &m->fA4->f40);
            vu0CopyVector(&o->f50, &m->fA4->f50);
        }
    }
    if (!o->b19C_7 && ((u32)o->f1BA <= 3 || o->f118 >= 0x3C)) {
        vu0Micro50(o, &o->f50, &o->f40);
    } else {
        vu0Micro50(o, &o->f50, &o->f40);
        vu0UnitMatrix(&s);
        s.m[0][0] = o->f60.x;
        s.m[1][1] = o->f60.y;
        s.m[2][2] = o->f60.z;
        vu0MulMatrix(o, o, &s);
    }
    o->b19C_0 = 0;
}
