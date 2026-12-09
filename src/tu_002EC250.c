/* tu_002EC250: written from scratch in staging (batch 159), promoted in batch 161. The file map's row
   0x2EC250-0x2ECBE0 (16 functions); boundary: docs/notes/batch159.md, "Unit boundary".

   A posed character figure (T2ecObj, 0x270; ModelSugo6.c's SgObjB starts with it): a
   ModelInst2 of model resource f70 (ModelManager.c's D_0051F8A0[]) with up to four weapons
   (Weapon.c's Wp, set from weapon set f74), its matrix built from scale f40 / rotation f50 /
   position f60, a motion (f8C at frame f88) from motion set f78 (D_004C45E8[]), and for a
   horse (f70 == 0x3C) the object at f250 (tu_002F3AD0). func_002EC600 poses it, func_002EC9A0
   draws it; the eleven small functions at the end are its accessors (ModelSugo6.c's
   func_002E7D30 uses them).

   Data: none of its own in C. .rodata 0x38F4F0-0x38F510 is jtbl_0038F4F0, the switch of
   func_002EC600 (parked, so the table stays with its asm until it matches); no .data / .bss.
   func_002EC2D0 matches since batch 165. Parked: func_002EC600 (88.8%),
   nonmatching/tu_002EC250/. */

#include "common.h"
#include "types.h"          /* QVec, func_00118950 */
#include "model.h"          /* Model, ModelInst, ModelInst2, func_001499F0 */
#include "vu0.h"            /* vu0UnitMatrix, vu0Micro50, vu0MulMatrix, vu0CopyMatrix */
#include "HorseModel.h"     /* func_002F3990 / 3AD0 / 3B40 / 3BC0 (batch 163) */

/* ---- types ---- */

/* a key stream (tu_00147B30.c T147KeyHdr): f4 channels from keys on */
typedef struct {
    u32 f0;             /* 0x00 */
    u32 f4;             /* 0x04 number of channels */
    int f8;             /* 0x08 length */
    u32 keys[1];        /* 0x0C */
} T2ecKeys;

/* an animation (model.h MdlObj20, tu_00147B30.c T147Anm, ModelSugo6.c SgMot; 0x20) */
typedef struct {
    T2ecKeys *f0;       /* 0x00 */
    u8 pad04[0x1C];
} T2ecAnm;

/* a motion set (0xD0, D_004C45E8[]): three lists of animations */
typedef struct {
    T2ecAnm *f00;       /* 0x00 the figure's */
    u8 pad04[0xC];
    T2ecAnm *f10;       /* 0x10 weapon 1's */
    u8 pad14[0xC];
    T2ecAnm *f20;       /* 0x20 weapon 0's */
    u8 pad24[0xD0 - 0x24];
} T2ecMset;

/* a bone (tu_00147B30.c T147Bone, 0x70) */
typedef struct {
    QVec v00;           /* 0x00 rotation */
    QVec v10;           /* 0x10 translation */
    u8 pad20[0x48];
    u8 f68;             /* 0x68 1 = rebuild the bone's matrix */
    u8 pad69[7];
} T2ecBone;

/* a model file (tu_00147B30.c T147Mdl) */
typedef struct {
    u8 pad00[0x29];
    u8 f29;             /* 0x29 number of bones of group 0 */
} T2ecMdl;

/* model.h ModelInst2 (0x220) as this file reads it */
typedef struct T2ecMi {
    u8 pad000[0x1A0];
    QVec m1A0[4];       /* 0x1A0 */
    u8 pad1E0[8];
    T2ecMdl *f1E8;      /* 0x1E8 */
    u8 pad1EC[4];
    T2ecBone *f1F0;     /* 0x1F0 the bones */
    u8 pad1F4[8];
    struct T2ecMi *f1FC;    /* 0x1FC a weapon's: the figure's model */
    u8 pad200;
    u8 f201;            /* 0x201 */
    u8 pad202[0xA];
    s8 used : 1;        /* 0x20C bit 0 */
    s8 b1 : 1;          /*       bit 1 */
    s8 b2 : 1;          /*       bit 2 */
    u8 pad20D[0x13];
} T2ecMi;

/* Weapon.c's Wp (0x70) as this file reads it */
typedef struct {
    QVec m[4];          /* 0x00 */
    u8 pad40[4];
    T2ecMi *mdl;        /* 0x44 (a ModelInst2 when big) */
    u8 pad48[4];
    s8 b0 : 1;          /* 0x4C bit 0: set up */
    s8 b1 : 1;          /*      bit 1 */
    s8 big : 1;         /*      bit 2: mdl is a ModelInst2 */
    u8 pad4D[0x13];
    T2ecAnm *f60;       /* 0x60 motion */
    f32 f64;            /* 0x64 frame */
    u8 pad68[8];
} T2ecWp;

/* a weapon of a WpMdl (2) */
typedef struct {
    u8 id;              /* weapon kind, 0xFF = none */
    u8 f1;
} T2ecWe;

/* Weapon.c's WpMdl (0x20; func_0016BFA0) as this file reads it */
typedef struct {
    u8 pad00[3];
    T2ecWe e[2][4];     /* 0x03 */
    u8 pad13[2];
    u8 f15[2];          /* 0x15 which weapons are big: 0 none, 1 the first, 2 the second, 3 both */
    u8 pad17[9];
} T2ecWm;

/* ModelManager.c's MdlRes (0x150) */
typedef struct {
    u8 pad000[0x10];
    u8 o10[0xA0];       /* 0x10 the motion object */
    Model m[2];         /* 0xB0, 0xE0 */
    u8 pad110[0x40];
} T2ecRes;

/* the figure (0x270) */
typedef struct {
    QVec m[4];          /* 0x000 the matrix */
    QVec f40;           /* 0x040 scale (1, 1, 1, 0) */
    QVec f50;           /* 0x050 rotation */
    QVec f60;           /* 0x060 position (w = 1) */
    int f70;            /* 0x070 model resource (0x3C = a horse) */
    int f74;            /* 0x074 weapon set (0x85 and up = none) */
    int f78;            /* 0x078 motion set */
    u8 f7C;             /* 0x07C */
    u8 pad7D[3];
    T2ecMi *f80;        /* 0x080 */
    void *f84;          /* 0x084 the resource's motion object */
    f32 f88;            /* 0x088 frame */
    T2ecAnm *f8C;       /* 0x08C motion */
    T2ecWp w[4];        /* 0x090 */
    ModelInst *f250[8]; /* 0x250 tu_002F3AD0's object */
} T2ecObj;

typedef enum { T2EC_0 } T2ecIdx;    /* a loop counter entered with `b test` */

/* ---- variables ---- */

extern T2ecRes D_0051F8A0[64];      /* .bss ModelManager.c's resources */
extern T2ecMset D_004C45E8[];       /* .bss (tu_00151020.c AnmSet) */
extern u8 D_004C45B0[];            /* .bss MotionManager.c's MdlObj20 (u8[] there) */

/* ---- functions of other units ---- */

T2ecMi *func_001C5940(void);                            /* ModelManager.c */
T2ecMi *func_001C5990(void);                            /* ModelManager.c */
T2ecWm *func_0016BFA0(int i);                           /* Weapon.c */
void func_0016D310(T2ecWp *w);                          /* Weapon.c */
int func_0016D330(T2ecWp *w, int kind, int f49, int big, int two, int skip);   /* Weapon.c */
void func_0016D940(T2ecWp *w);                          /* Weapon.c */
void func_0016F0D0(T2ecWp *w, int a);                   /* tu_0016E9E0 (asm) */
void func_00148320(void *r);                            /* tu_00147B30.c */
void func_0014D760(T2ecMi *p, int flag);                /* tu_00147B30.c */
void func_0014DA90(T2ecMi *p);                          /* tu_00147B30.c */
void func_0014DD70(T2ecMi *p, T2ecAnm *a, f32 t);       /* tu_00147B30.c */
void func_0014F490(T2ecMi *p);                          /* tu_00147B30.c */

/* ---- helpers ---- */

/* scale 1, no rotation, at the origin */
static inline void t2ec_rest(T2ecObj *o) {
    o->f40.x = 1.0f;
    o->f40.y = 1.0f;
    o->f40.z = 1.0f;
    o->f40.w = 0.0f;
    o->f50.x = 0.0f;
    o->f50.y = 0.0f;
    o->f50.z = 0.0f;
    o->f50.w = 0.0f;
    o->f60.x = 0.0f;
    o->f60.y = 0.0f;
    o->f60.z = 0.0f;
    o->f60.w = 1.0f;
}

/* ---- functions ---- */

//@ func_002EC250 0x2ec250
void func_002EC250(T2ecObj *o) {
    func_00118950(o, 0x270, 0);
    o->f70 = 0x40;
    o->f74 = 0x85;
    o->f78 = 0x3E;
    o->f7C = 0x10;
    t2ec_rest(o);
}

/* the resource's motion object (the call keeps the index computation apart from the one above) */
static inline void *t2ec_o10(int k) {
    return D_0051F8A0[k].o10;
}

//@ func_002EC2D0 0x2EC2D0
void func_002EC2D0(T2ecObj *o, int ch, int mot, int wk) {
    T2ecWm *r;
    int big;
    int i;
    T2ecWe *e;
    o->f70 = ch;
    o->f74 = wk;
    o->f78 = mot;
    {
        /* the Model pointer in e: the entry pointer of the loop below is then a later web of
           a reused variable (numbered after the compiler's weapon IV: s3 / s4, batch 165) */
        e = (T2ecWe *)&D_0051F8A0[ch].m[0];
        if (D_0051F8A0[ch].m[1].f8) {
            o->f80 = func_001C5990();
        } else {
            o->f80 = func_001C5940();
        }
        o->f80->used = 1;
        func_001499F0((ModelInst2 *)o->f80, (Model *)e, 0);
    }
    o->f84 = t2ec_o10(ch);
    if (wk < 0x85) {
        r = func_0016BFA0(wk);
        for (i = 0, e = r->e[0]; i < 4; i++, e++) {
            func_0016D310(&o->w[i]);
            if (e->id != 0xFF) {
                switch (r->f15[0]) {
                case 0:
                    big = 0;
                    break;
                case 1:
                    big = i == 0;
                    break;
                case 2:
                    big = i == 1;
                    break;
                case 3:
                    big = i == 0 || i == 1;
                    break;
                }
                func_0016D330(&o->w[i], e->id, e->f1, big, 0, 1);
                if (o->w[i].big) {
                    T2ecMi *m = o->w[i].mdl;
                    m->f1FC = o->f80;
                    m->f201 = e->f1;
                }
            }
        }
    }
    t2ec_rest(o);
    vu0UnitMatrix(o->m);
    func_002F3AD0(o->f250);
    o->f7C = 0x10;
}

//@ func_002EC550 0x2ec550
void func_002EC550(T2ecObj *o) {
    int i;
    o->f80->used = 0;
    o->f80 = NULL;
    if (o->f74 < 0x85) {
        for (i = 0; i < 4; i++) {
            if (o->w[i].b0) {
                func_0016D940(&o->w[i]);
            }
        }
    }
    o->f84 = NULL;
    func_002F3AD0(o->f250);
    func_002EC250(o);
}

/* func_002EC600: NON-MATCHING (88.8%: only the place of the type extraction), best attempt in nonmatching/tu_002EC250/func_002EC600.c */
INCLUDE_ASM("asm/nonmatchings/tu_002EC250", func_002EC600);

//@ func_002EC9A0 0x2ec9a0
void func_002EC9A0(T2ecObj *o) {
    int i;
    if (o->f70 == 0x3C) {
        func_002F3B40(o->f84, func_002F3990(o->f7C));
        func_0014F490(o->f80);
        func_002F3BC0(o->f250);
    } else {
        func_00148320(o->f84);
        func_0014F490(o->f80);
        if (o->f74 < 0x85) {
            for (i = 0; i < 4; i++) {
                if (o->w[i].b0) {
                    func_0016F0D0(&o->w[i], 0x80);
                }
            }
        }
    }
}

//@ func_002ECA60 0x2eca60
T2ecAnm *func_002ECA60(T2ecObj *o, int k) {
    return &D_004C45E8[o->f78].f00[k];
}

//@ func_002ECAA0 0x2ecaa0
f32 func_002ECAA0(T2ecObj *o) {
    return o->f88;
}

//@ func_002ECAB0 0x2ecab0
T2ecAnm *func_002ECAB0(T2ecObj *o, int k) {
    return &D_004C45E8[o->f78].f20[k];
}

//@ func_002ECAF0 0x2ecaf0
f32 func_002ECAF0(T2ecObj *o) {
    return o->w[0].f64;
}

//@ func_002ECB00 0x2ecb00
T2ecAnm *func_002ECB00(T2ecObj *o, int k) {
    return &D_004C45E8[o->f78].f10[k];
}

//@ func_002ECB40 0x2ecb40
f32 func_002ECB40(T2ecObj *o) {
    return o->w[1].f64;
}

//@ func_002ECB50 0x2ecb50
void func_002ECB50(T2ecObj *o, T2ecAnm *a, f32 t) {
    o->f8C = a;
    o->f88 = t;
}

//@ func_002ECB60 0x2ecb60
int func_002ECB60(T2ecObj *o) {
    T2ecWp *w = &o->w[0];
    return w->big && w->mdl;
}

//@ func_002ECB90 0x2ecb90
int func_002ECB90(T2ecObj *o) {
    T2ecWp *w = &o->w[1];
    return w->big && w->mdl;
}

//@ func_002ECBC0 0x2ecbc0
void func_002ECBC0(T2ecObj *o, T2ecAnm *a, f32 t) {
    o->w[0].f60 = a;
    o->w[0].f64 = t;
}

//@ func_002ECBD0 0x2ecbd0
void func_002ECBD0(T2ecObj *o, T2ecAnm *a, f32 t) {
    o->w[1].f60 = a;
    o->w[1].f64 = t;
}
