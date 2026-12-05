/* ItemModel.c -- 0x254C10-0x257480 (19 functions, 0x2870 bytes). Staging file (batch 92).
   The items that lie on the battlefield (food, musou items, power-ups ...): 16 item slots
   D_005A2450[16] (ImItem, 0x1A0: a model instance whose matrix row 3 is the position, the
   ground point and normal for the shadow, a 3600-frame timer, the kind and the alpha), the
   23 item models D_005A3E50[] (LINKDATA 1/0x392, texture 1/0x393), one glow effect per slot
   D_005A42A0[16] (effect.c records), the per-frame turn D_005A2210 (a 2-degree rotation) and
   the save records D_005A2250[16] (ImSave, written by func_00257370 through the save table
   D_0039A270, read back by func_00254E80). func_002561A0 applies an item to the character
   that picked it up (life / musou / attack ... per kind).
   Notes: docs/notes/batch92.md. */

#include "common.h"
#include "types.h"
#include "macros.h"
#include "linkdata.h"       /* func_001026A0, func_00102E90 */
#include "model.h"          /* Model, ModelInst, func_00148500 ... */
#include "ModelManager.h"   /* func_001C5C10 */
#include "effect.h"         /* func_001CE720 */
#include "vu0.h"

/* ---- types ---- */

/* an effect record of effect.c (func_001CE720 returns it as an int): the two words used here */
typedef struct {
    u8 pad00[0x2C];
    f32 f2C;            /* 0x2C alpha 0..1 (func_00255420) */
    u8 pad30[4];
    u32 f34;            /* 0x34 flags, 0x800 = end */
} ImFx;

/* an item on the field (D_005A2450[16], 0x1A0) */
typedef struct {
    ModelInst inst;     /* 0x000 the model instance; inst.m120[3] = position (y bobs) */
    QVec base;          /* 0x170 spawn point, .y = the ground height (saved by func_00257370) */
    QVec nrm;           /* 0x180 ground normal (the shadow's orientation) */
    f32 y;              /* 0x190 spawn height (the bob's centre) */
    u8 pad194[4];
    f32 time;           /* 0x198 frames left (3600 at spawn) */
    u8 idx;             /* 0x19C slot index */
    u8 kind;            /* 0x19D item kind, 0x17 = none */
    u8 alpha;           /* 0x19E 0x80 = opaque (fades out in the last 900 frames) */
    s8 used : 1;        /* 0x19F bit 0 */
} ImItem;               /* 0x1A0 */

/* a save record (D_005A2250[16], 0x20) */
typedef struct {
    QVec pos;           /* 0x00 the item's base */
    int kind;           /* 0x10 0x17 = none */
    f32 time;           /* 0x14 */
    u8 pad18[8];
} ImSave;               /* 0x20 */

/* the ground probe of func_001FA780 (SecretsScene.c's HitObj, 0x40) */
typedef struct {
    QVec *pos;          /* 0x00 the point to probe */
    u8 pad04[0xC];
    QVec hit;           /* 0x10 .x = the ground height */
    QVec f20;           /* 0x20 */
    QVec nrm;           /* 0x30 the ground normal */
} ImGnd;                /* 0x40 */

/* +0x80 of a D_004E5BE0.e[] record (tu_00151020.c's E80): two s16 gauges with their caps */
typedef struct {
    s16 f0;             /* 0x80 cap of f2 (life?) */
    s16 f2;             /* 0x82 value, 0..f0 */
    s16 f4;             /* 0x84 highest f2 reached */
    s16 f6;             /* 0x86 cap of f8 (musou?) */
    s16 f8;             /* 0x88 value, 0..f6 */
} ImE80;

/* +0x98 of a D_004E5BE0.e[] record: the timed buffs of a unit that is not a player */
typedef struct {
    f32 f0;             /* 0x98 2.0 while item 8 runs */
    f32 f4;             /* 0x9C 2.0 while item 9 runs */
    u8 pad8[4];
    s16 fC;             /* 0xA4 frames left (0x708) */
    u8 padE[3];
    u8 f11;             /* 0xA9 1 while item 12 runs */
} ImE98;

/* GameState.pl[] as func_002561A0 sees it (types.h GsPlayer has pads at 0x1C..0x3F), read
   through a cast view of D_004DEAB0 (the 0x4340 stays in the load / store offset) */
typedef struct {
    int chara;          /* 0x00 */
    u8 pad04[0x18];
    u32 f1C;            /* 0x1C buff flags 2 / 4 / 8 / 0x10 */
    u8 pad20[4];
    u32 f24;            /* 0x24 frames of buff 2 (item 8) */
    u32 f28;            /* 0x28 frames of buff 4 (item 9) */
    u32 f2C;            /* 0x2C frames of buff 8 (items 10, 11) */
    u32 f30;            /* 0x30 frames of buff 0x10 (item 12) */
    u8 pad34[8];
    s16 f3C;            /* 0x3C musou gain of item 6 */
    u8 pad3E[0xA];
} ImPl;                 /* 0x48 */
typedef struct {
    u8 pad0[0x4340];
    ImPl pl[3];
} ImGs;
#define IM_GS ((ImGs *)&D_004DEAB0)

/* the player of a unit: 0 / 1 = player 1 / 2, 2 = none. Enum-typed in func_002561A0: the
   constants are not propagated into the pl[] index (batch 90 idiom) */
enum ImSide { IM_P0, IM_P1, IM_P2 };

/* the camera D_0039C4C0 points at (types.h Rec240, StateBattle.c's BtlCam) */
typedef struct {
    QVec m[4];          /* 0x000 view matrix */
    u8 pad040[0x100];
    QVec m140[4];       /* 0x140 view-to-clip matrix */
    u8 pad180[0x40];
    QVec f1C0;          /* 0x1C0 eye */
    QVec f1D0;          /* 0x1D0 target */
    u8 pad1E0[0x50];
    s8 b230_0 : 1;      /* 0x230 */
    s8 b230_1 : 1;      /*       bit 1: hide items closer than 400 */
} ImCam;
#define IM_CAM ((ImCam *)D_0039C4C0)

/* ---- data of this unit (all extern) ---- */
extern u16 D_0036C570[];        /* .data effect id per item kind */
extern f32 D_0036C5A0[3][4];    /* .data light directions (row 0 = the camera's view direction) */
extern f32 D_0036C5D0[3][4];    /* .data light colours */
extern f32 D_0036C600[4];       /* .data ambient colour */
extern f32 D_0036C610[4];       /* .data ambient colour of kind 0x16 ([0] pulses) */
extern QVec D_0036C620;         /* .data the shadow's light direction */

extern u64 D_0039C6C0;          /* .sbss texture handle of the item models */
extern int D_0039C6C8;          /* .sbss number of item models */
extern u32 *D_0039C6CC;         /* .sbss the model file: count, then offsets */
extern u32 D_0039C6D0;          /* .sbss next item slot */

extern QVec D_005A2210[4];      /* .bss the per-frame turn (vu0Micro70 of 2 degrees) */
extern ImSave D_005A2250[16];   /* .bss save records */
extern ImItem D_005A2450[16];   /* .bss the items (tu_002B8110, tu_0033B5C0 use it too) */
extern Model D_005A3E50[];      /* .bss the item models */
extern ImFx *D_005A42A0[16];    /* .bss glow effect per item slot */

/* ---- other units ---- */
void func_001FA780(void *g);                /* SecretsScene.c (HitObj *): ground probe */
u8 *func_003525B0(int k);                   /* tu_00352680: the saved block k */
void func_00150010(void *c);                /* tu_0014FF00: ambient colour */
int func_0016B260(Chara *c);                /* tu_0016B1C0 */
void func_002EB0E0(int a, int id);          /* tu_002E9440 (int: sltiu a0 at its entry) */
int func_00277F70(Chara *c);                /* tu_00277F50 */
void func_0011EEF0(void *dst, void *src, u32 size); /* memcpy */
void func_002513E0(int a, int b, int c);    /* tu_00250FD0 (side, item, level) */
void func_00352BB0(int a, int b);           /* tu_00352680 */
void func_0025C710(Chara *c);               /* tu_0025A2A0 */
void func_0025C780(Chara *c);               /* tu_0025A2A0 */
void func_00346390(int a, int b);           /* tu_00343F40 */
void func_0019D730(int a, int b);           /* tu_0019D310 (sc_ctrl.c declares it (int, int)) */
int func_001A0580(int p, int n, int f);     /* tu_001A0380 (StatePostBattle.c declares it) */
void func_001A2C50(int p);                  /* tu_001A1EB0 */
void func_001A32C0(int p);                  /* tu_001A1EB0 */
extern Obj4F5940 D_004F5940[];  /* = D_004E5BE0.e (a second symbol; tu_00151020.c: RecC0) */
extern u8 D_0037A30F[];         /* .rodata of another unit, one byte each (lui-addressed: arrays) */
extern u8 D_0037A32F[];
extern u8 D_0037A34F[];
extern u8 D_004CA8CD[];         /* .bss byte counter (lui-addressed) */

#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))

/* this unit, defined later */
void func_00254FD0(ImItem *p, int i);
static ImItem *func_00255C90(int k, QVec *pos, QVec *n, f32 y);
void func_002561A0(int k, Chara *c);
static void func_00257280(int k, QVec *pos, f32 t);
static void func_00257300(void);
static void func_00257410(ImSave *s);

/* outside the view volume (clip space: |x|, |y|, |z| > w) */
static inline int im_clip_out(QVec *v) {
    if (v->x < -v->w || v->x > v->w) {
        return 1;
    }
    if (v->y < -v->w || v->y > v->w) {
        return 1;
    }
    if (v->z < -v->w || v->z > v->w) {
        return 1;
    }
    return 0;
}

/* ---- functions ---- */

//@ func_00254C10 0x254C10
void func_00254C10(void) {
    void *f;
    int i;
    u32 *e;
    Model *m;
    ImItem *p;
    f = func_001026A0(1, 0x393, 0, 1, 0, 0, "ItemModel.c", 0x5D);
    D_0039C6C0 = func_001077F0(f, 0x28A0, 0x3FA3);
    func_00102E90(f);
    D_0039C6CC = func_001026A0(1, 0x392, 0, 1, 0, 0, "ItemModel.c", 0x67);
    e = D_0039C6CC + 1;
    m = D_005A3E50;
    D_0039C6C8 = D_0039C6CC[0];
    for (i = 0; i < D_0039C6C8; i++, e++, m++) {
        void *src = (u8 *)D_0039C6CC + (*e & ~3);
        func_00148500(m);
        func_001486C0(src, m, D_0039C6C0);
    }
    for (i = 0, p = D_005A2450; i < 16; i++, p++) {
        func_0014FC20(&p->inst);
        func_0014FC80(&p->inst, 0);
        p->idx = i;
        p->used = 0;
        p->time = 0.0f;
        p->kind = 0x17;
        D_005A42A0[i] = NULL;
    }
    func_00257300();
    D_0039C6D0 = 0;
    vu0Micro70(D_005A2210, (void *)0x70000000, 0.034906585f);
}

//@ func_00254DF0 0x254df0
void func_00254DF0(void) {
    int i;
    ImItem *p;
    Model *m;
    func_00257300();
    for (i = 0, p = D_005A2450; i < 16; i++, p++) {
        func_0014FD20(&p->inst);
    }
    for (m = D_005A3E50, i = 0; i < D_0039C6C8; i++, m++) {
        func_00148780(m);
    }
    func_00102E90(D_0039C6CC);
    D_0039C6CC = NULL;
}

//@ func_00254E80 0x254E80
void func_00254E80(void) {
    if (D_004E2F7C[0]) {
        func_00257410((ImSave *)func_003525B0(3));
    }
}

//@ func_00254EC0 0x254ec0
void func_00254EC0(void) {
    int i;
    ImItem *p;
    for (p = D_005A2450, i = 0; i < 16; i++, p++) {
        p->used = 0;
        p->time = 0.0f;
        p->kind = 0x17;
    }
    func_00257300();
    D_0039C6D0 = 0;
}

//@ func_00254FD0 0x254FD0
void func_00254FD0(ImItem *p, int i) {
    p->time = 0.0f;
    p->used = 0;
    p->kind = 0x17;
    if (D_005A42A0[i] != NULL) {
        D_005A42A0[i]->f34 |= 0x800;
    }
    D_005A42A0[i] = NULL;
}

//@ func_00255030 0x255030
void func_00255030(void) {
    int i;
    ImItem *p;
    for (i = 0, p = D_005A2450; i < 16; i++, p++) {
        if (p->used) {
            func_00254FD0(p, i);
        }
    }
}

//@ func_002550A0 0x2550A0
void func_002550A0(f32 dt) {
    int i;
    int j;
    ImItem *p;
    Chara *c;
    for (i = 0, p = D_005A2450; i < 16; i++, p++) {
        if (p->used) {
            for (j = 0, c = D_00484350; j < 2; j++, c++) {
                if (c->b198_1 && !func_0016B260(c)) {
                    QVec v;
                    vu0CopyVector(&v, &c->f90);
                    if (c->m.fA8 != NULL) {
                        v.y = c->m.fA8->f40.y;
                    }
                    v.y += c->f114->f80.x;
                    if (vu0Distance2XZ(p->inst.m120[3], &v) < 12100.0f) {
                        if (v.y > p->inst.m120[3][1]) {
                            if (v.y - c->f114->f80.y < p->inst.m120[3][1]) {
                                func_002561A0(p->kind, c);
                                func_00254FD0(p, i);
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0, p = D_005A2450; i < 16; i++, p++) {
        if (p->used) {
            f32 a = (f32)((int)p->time % 360 - 180);
            f32 s;
            vu0MulMatrix(p->inst.m120, p->inst.m120, D_005A2210);
            s = vu0Micro00(3.1415927f * a / 180.0f);
            p->inst.m120[3][1] = p->y + 20.0f * s;
            p->time -= dt;
            if (900.0f > p->time) {
                p->alpha = 128.0f * (p->time / 900.0f);
            } else {
                p->alpha = 0x80;
            }
            if (0.0001f > p->time) {
                func_00254FD0(p, i);
            }
        }
    }
}

//@ func_00255420 0x255420
void func_00255420(f32 dt) {
    int i;
    ImItem *p;
    QVec u;             /* sp+0x90 (function scope: above d) */
    QVec d;             /* sp+0x80 */
    vu0SubVector(&d, &IM_CAM->f1D0, &IM_CAM->f1C0);
    vu0Normalize(D_0036C5A0, &d);
    func_0014FF00(D_0036C5A0, D_0036C5D0, D_0036C600);
    for (p = D_005A2450, i = 0; i < 16; i++, p++) {
        if (p->used) {
            QVec t;     /* sp+0x70 */
            f32 z;
            f32 f;
            u32 *q;
            {
                /* a block pointer per transform: the camera load gets a0, &t a1 */
                ImCam *c = IM_CAM;
                vu0ApplyMatrix(&t, c->m140, p->inst.m120[3]);
            }
            if (im_clip_out(&t)) {
                continue;
            }
            {
                ImCam *c = IM_CAM;
                vu0ApplyMatrix(&u, c->m, p->inst.m120[3]);
            }
            z = u.z;
            if (IM_CAM->b230_1 && z < 400.0f) {
                if (D_005A42A0[i] != NULL) {
                    D_005A42A0[i]->f2C = 0.0f;
                }
                continue;
            }
            f = func_001C5C10(z, dt);
            q = PKT_SP;
            *q++ = 0x10000001;
            *q++ = 0;
            PKT_SP = q;
            PKT32(0);
            PKT32(0x6C010001);
            D_00484300.w = f;
            vu0FTOI4Vector(PKT_SP, &D_00484300);
            PKT_SP += 4;
            if (7000.0f < z) {
                /* fade out between 7000 and 10000 (a new variable: f2 / f1 as in the original;
                   the test is written x > alpha, MIN(alpha, x) leaves alpha unmasked) */
                f32 a = 1.0f - (z - 7000.0f) / 3000.0f;
                p->inst.f164 = (u8)(128.0f * a) > p->alpha ? p->alpha : (u8)(128.0f * a);
                if (D_005A42A0[i] != NULL) {
                    D_005A42A0[i]->f2C = a;
                }
            } else {
                p->inst.f164 = p->alpha;
                if (D_005A42A0[i] != NULL) {
                    D_005A42A0[i]->f2C = 1.0f;
                }
            }
            if (p->kind == 0x16) {
                int k = (int)p->time & 0x7F;
                if (k >= 0x40) {
                    k = 0x7F - k;
                }
                D_0036C610[0] = k * 2 + 0x20;
                func_00150010(D_0036C610);
            } else {
                func_00150010(D_0036C600);
            }
            func_0014FD40(&p->inst);
        }
    }
}

//@ func_002558C0 0x2558C0
void func_002558C0(void) {
    int i;
    ImItem *p;
    for (p = D_005A2450, i = 0; i < 16; i++, p++) {
        if (p->used) {
            f32 a;
            QVec pos;
            QVec t;
            QVec x;
            QVec z;
            QVec s[4];
            QVec m[4];
            u32 *q;
            f32 c;
            u32 *n;
            vu0ApplyMatrix(&t, (u8 *)D_0039C4C0 + 0x140, p->inst.m120[3]);
            if (im_clip_out(&t)) {
                continue;
            }
            vu0CopyVector(&pos, p->inst.m120[3]);
            pos.y = p->base.y;
            c = p->inst.f164; /* converted here, divided after the colour */
            vu0UnitMatrix(s);
            s[0].x = s[1].y = s[2].z = 22.5f;
            vu0OuterProduct(&x, &p->nrm, &D_0036C620);
            vu0OuterProduct(&z, &x, &p->nrm);
            z.w = 0.0f;
            x.w = 0.0f;
            vu0CopyVector(&m[0], &x);
            vu0CopyVector(&m[1], &p->nrm);
            vu0CopyVector(&m[2], &z);
            m[3].x = 0.0f;
            m[3].y = 0.0f;
            m[3].z = 0.0f;
            m[3].w = 1.0f;
            vu0MulMatrix(m, s, m);
            vu0TransMatrix(m, m, &pos);
            q = PKT_SP;
            *q++ = 0x10000005;
            *q++ = 0;
            PKT_SP = q;
            PKT32(0x13000000);
            PKT32(0x6C058000);
            q = PKT_SP;
            n = q + 16; /* computed before the copy */
            vu0CopyMatrix(q, m);
            PKT_SP = n;
            D_00484300.w = 255.0f;
            vu0FTOI4Vector(PKT_SP, &D_00484300);
            a = c / 128.0f;
            PKT_SP[2] = *(u32 *)&a;
            PKT_SP += 4;
            q = PKT_SP;
            *q++ = 0x10000000;
            *q++ = 0;
            PKT_SP = q;
            PKT32(0);
            PKT32(0x14000000);
        }
    }
}

//@ func_00255C90 0x255C90
static ImItem *func_00255C90(int k, QVec *pos, QVec *n, f32 y) {
    ImItem *p;
    int fx;
    if (D_004E2F70[0] & 0x4000010) {
        return NULL;
    }
    p = &D_005A2450[D_0039C6D0];
    func_00150070(&p->inst, &D_005A3E50[k]);
    vu0UnitMatrix(p->inst.m120);
    vu0CopyVector(p->inst.m120[3], pos);
    vu0CopyVector(&p->base, pos);
    if (n != NULL) {
        vu0CopyVector(&p->nrm, n);
    } else {
        vu0CopyVector(&p->nrm, &D_00377170);
    }
    p->base.y = y;
    SPR(int, 0xD60) = 0;
    func_001CE720(0x2F, pos, NULL, 0x208);
    if (D_005A42A0[D_0039C6D0] != NULL) {
        D_005A42A0[D_0039C6D0]->f34 |= 0x800;
        D_005A42A0[D_0039C6D0] = NULL;
    }
    fx = func_001CE720(D_0036C570[k], pos, NULL, 0x209);
    p->kind = k;
    D_005A42A0[D_0039C6D0] = (ImFx *)fx;
    p->y = pos->y;
    p->time = 3600.0f;
    p->used = 1;
    if (++D_0039C6D0 >= 16) {
        D_0039C6D0 = 0;
    }
    return p;
}

//@ func_00255E90 0x255E90
void func_00255E90(int k, QVec *pos) {
    ImGnd g;
    QVec v;
    if (!(D_004E2F70[0] & 0x4000010)) {
        vu0CopyVector(&v, pos);
        g.pos = &v;
        func_001FA780(&g);
        v.y = g.hit.x - 50.0f;
        func_00255C90(k, &v, &g.nrm, g.hit.x);
        func_002EACD0(8, 0, &v);
    }
}

/* The adds of func_00255F20 / func_00256010: the new value is formed through the pointer
   taken before the flag test; the clamp and store go through an inline that takes the
   record and forms +0x80 itself (its first read is folded into 0x80(rec) / 0x86(rec), the
   rest goes through a second rec + 0x80). */
static inline void im_set82(Obj4F5940 *r, s16 n) {
    ImE80 *s = (ImE80 *)(r->data + 0x80);
    s->f2 = MAX(MIN(s->f0, n), 0);
    if (s->f4 < s->f2) {
        s->f4 = s->f2;
    }
}

//@ func_00255F20 0x255F20
static void func_00255F20(int c, f32 v) {
    Obj4F5940 *r = &D_004E5BE0.e[c + 2];
    ImE80 *s = (ImE80 *)(r->data + 0x80);
    if (*(u32 *)(r->data + 0xB8) & 1) {
        s16 n = MIN((int)v + s->f2, s->f0);
        im_set82(r, n);
    }
}

static inline void im_set88(Obj4F5940 *r, s16 n) {
    ImE80 *s = (ImE80 *)(r->data + 0x80);
    s->f8 = MAX(MIN(s->f6, n), 0);
}

//@ func_00256010 0x256010
static void func_00256010(int c, f32 v) {
    Obj4F5940 *r = &D_004E5BE0.e[c + 2];
    ImE80 *s = (ImE80 *)(r->data + 0x80);
    if (*(u32 *)(r->data + 0xB8) & 1) {
        s16 n = MIN((int)v + s->f8, s->f6);
        im_set88(r, n);
    }
}

//@ func_002560E0 0x2560E0
static void func_002560E0(s16 a, s16 b, s16 c, Chara *o) {
    if (a != b) {
        s16 d = func_00277F70(o);
        if (b / d != a / d) {
            func_002EB0E0(o->f14E, (b / d == c / d) ? 0x23B : 0x248);
        }
    }
}

/* an item-count byte of GameChara.fC5[]: set and bit 7 clear (a value, not branches) */
static inline int im_on(u8 x) {
    return x == 0 ? 0 : (x & 0x80) == 0;
}

/* items 0..3: life + N * fh (the product is a new variable: `fh = N * fh` would swap the
   mul.s operands), clamped to 0..f0, f4 = highest */
#define IM_HEAL(N, ID) \
    v = N##.0f * fh; \
    { \
        s16 n = MIN((int)v + s->f2, s->f0); \
        s->f2 = MAX(MIN(s->f0, n), 0); \
        if (s->f4 < s->f2) { \
            s->f4 = s->f2; \
        } \
    } \
    func_002513E0(c->f14E, ID, lv); \
    if (pl != 2) { \
        func_00255F20(pl, v * fl); \
    }
/* items 5 / 6: musou + MUL (the product first, then the old value) */
#define IM_MUSOU(MUL, ID) \
    MUL; \
    old = s->f8; \
    n = MIN(old + (int)v, s->f6); \
    s->f8 = MAX(MIN(s->f6, n), 0); \
    func_0025C780(c); \
    func_002513E0(c->f14E, ID, lv); \
    if (pl != 2) { \
        func_00256010(pl, v * fl); \
        func_002560E0(old, n, s->f6, c); \
    }
/* items 8..12 of a player: buff flag, frames = max(frames, T * ft) */
#define IM_TIMER(F, FLAG, T) \
    { \
        u32 *tm; \
        u32 v; \
        IM_GS->pl[pl].f1C |= FLAG; \
        tm = &IM_GS->pl[pl].F; \
        v = T * ft; \
        if (*tm < v) { \
            *tm = v; \
        } \
    }
/* items 13..16 */
#define IM_ITEMS(N) \
    if (D_004E2F70[0] & 8) { \
        func_00346390(pl, N); \
    } else { \
        func_0019D730(pl, N); \
    }

//@ func_002561A0 0x2561A0
void func_002561A0(int k, Chara *c) {
    Obj4F5940 *r = &D_004E5BE0.e[c->f178];
    ImE80 *s = (ImE80 *)(r->data + 0x80);
    ImE98 *b = (ImE98 *)(r->data + 0x98);
    enum ImSide pl;
    int ch;
    int lv;             /* message level */
    f32 fh;             /* life / musou factor */
    f32 fl;             /* factor passed on to func_00255F20 / func_00256010 */
    f32 ft;             /* buff time factor */
    s16 old;
    s16 n;
    f32 v;
    u32 fg = *(u32 *)(r->data + 0xB8);
    if (fg & 4) {
        pl = 0;
        ch = IM_GS->pl[pl].chara;
    } else if (fg & 8) {
        pl = 1;
        ch = IM_GS->pl[pl].chara;
    } else {
        pl = 2;
        ch = 0x1A;
    }
    func_002EB0E0(r - D_004F5940, 9);
    fl = 0.4f;
    fh = 1.0f;
    lv = 6;
    ft = fh;
    if (ch != 0x1A) {
        u8 x;
        /* (k == 5 || k == 6 becomes one range test, 0..3 stay four) */
        if (k == 0 || k == 1 || k == 2 || k == 3 || k == 5 || k == 6) {
            x = ((GameState *)&D_004DEAB0)->chara[ch].fC5[0x1E];
            if (im_on(x)) {
                fh += (f32)(u8)(x & ~0x80) / (f32)D_0037A30F[0];
                lv = (u8)(x & ~0x80) - 1;
            }
        }
        if (k == 8 || k == 9 || k == 10 || k == 11 || k == 12) {
            x = ((GameState *)&D_004DEAB0)->chara[ch].fC5[0x26];
            if (im_on(x)) {
                switch ((u8)(x & ~0x80)) {
                case 1:
                    lv = 1;
                    break;
                case 2:
                    lv = 3;
                    break;
                case 3:
                    lv = 4;
                    break;
                case 4:
                    lv = 5;
                    break;
                }
                ft += (f32)(u8)(x & ~0x80) / (f32)D_0037A34F[0];
            }
        }
        x = ((GameState *)&D_004DEAB0)->chara[ch].fC5[0x22];
        if (im_on(x)) {
            fl += 0.01f * (f32)(u32)((u8)(x & ~0x80) * D_0037A32F[0]);
        }
    }
    switch (k) {
    case 0:
        IM_HEAL(20, 0)
        break;
    case 1:
        IM_HEAL(50, 1)
        break;
    case 2:
        IM_HEAL(100, 2)
        break;
    case 3:
        IM_HEAL(200, 3)
        break;
    case 4:
        s->f2 = s->f4 = s->f0;
        func_002513E0(c->f14E, 4, lv);
        {
            f32 t = 200.0f * fh;
            if (pl != 2) {
                func_00255F20(pl, t * fl);
            }
        }
        break;
    case 5:
        IM_MUSOU(v = 20.0f * fh, 5)
        break;
    case 6:
        IM_MUSOU(v = fh * IM_GS->pl[pl].f3C, 6)
        break;
    case 7:
        old = s->f8;
        s->f2 = s->f4 = s->f0;
        s->f8 = s->f6;
        func_0025C780(c);
        func_002513E0(c->f14E, 7, lv);
        fh = 200.0f * fh * fl;
        if (pl != 2) {
            func_00255F20(pl, fh);
            func_00256010(pl, fh);
            func_002560E0(old, s->f6, s->f6, c);
        }
        break;
    case 8:
        if (pl != 2) {
            IM_TIMER(f24, 2, 1800.0f)
        } else {
            b->f0 = 2.0f;
            b->fC = 0x708;
        }
        *(u32 *)(r->data + 0xBC) |= 0x8000000;
        func_002513E0(c->f14E, 8, lv);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 0);
        }
        break;
    case 9:
        if (pl != 2) {
            IM_TIMER(f28, 4, 1800.0f)
        } else {
            b->f4 = 2.0f;
            b->fC = 0x708;
        }
        *(u32 *)(r->data + 0xBC) |= 0x10000000;
        func_002513E0(c->f14E, 0xA, lv);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 1);
        }
        break;
    case 10:
        if (pl != 2) {
            IM_TIMER(f2C, 8, 300.0f)
            func_002513E0(c->f14E, 0xC, lv);
            func_002560E0(s->f8, s->f6, s->f6, c);
            func_0025C710(c);
        }
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 3);
        }
        break;
    case 11:
        if (pl != 2) {
            IM_TIMER(f2C, 8, 600.0f)
            func_002513E0(c->f14E, 0xD, lv);
            func_002560E0(s->f8, s->f6, s->f6, c);
            func_0025C710(c);
        }
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 3);
        }
        break;
    case 12:
        if (pl != 2) {
            IM_TIMER(f30, 0x10, 1800.0f)
        } else {
            b->f11 = 1;
            b->fC = 0x708;
        }
        *(u32 *)(r->data + 0xBC) |= 0x20000000;
        func_002513E0(c->f14E, 0xE, lv);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 2);
        }
        break;
    case 13:
        IM_ITEMS(5)
        break;
    case 14:
        IM_ITEMS(0x19)
        break;
    case 15:
        IM_ITEMS(0x32)
        break;
    case 16:
        IM_ITEMS(0x64)
        break;
    case 17:
        if (pl != 2) {
            func_001A0580(pl, 0x32, 0);
        }
        break;
    case 18:
        if (pl != 2) {
            func_001A0580(pl, 0x64, 0);
        }
        break;
    case 19:
        if (pl != 2) {
            func_001A0580(pl, 0xC8, 0);
        }
        break;
    case 20:
        if (pl != 2) {
            func_001A2C50(pl);
            func_002513E0(c->f14E, 0x1B, 6);
        }
        break;
    case 21:
        if (D_004CA8CD[0] < 0xFF) {
            D_004CA8CD[0]++;
        }
        break;
    case 22:
        if (pl != 2) {
            func_001A32C0(pl);
            func_002513E0(c->f14E, 0x1B, 6);
        }
        break;
    }
}

//@ func_00257280 0x257280
static void func_00257280(int k, QVec *pos, f32 t) {
    ImGnd g;
    QVec v;
    ImItem *p;
    vu0CopyVector(&v, pos);
    g.pos = &v;
    func_001FA780(&g);
    v.y = g.hit.x - 50.0f;
    p = func_00255C90(k, &v, &g.nrm, g.hit.x);
    if (p != NULL) {
        p->time = t;
    }
}

//@ func_00257300 0x257300
static void func_00257300(void) {
    ImSave *s;
    int i;
    for (i = 0, s = D_005A2250; i < 16; i++, s++) {
        s->kind = 0x17;
        s->time = 0.0f;
    }
}

//@ func_00257370 0x257370
u8 *func_00257370(u8 *dst) {
    int i;
    ImItem *p;
    ImSave *s;
    func_00257300();
    for (p = D_005A2450, s = D_005A2250, i = 0; i < 16; i++, p++, s++) {
        if (p->used) {
            s->kind = p->kind;
            s->time = p->time;
            vu0CopyVector(&s->pos, &p->base);
        }
    }
    func_0011EEF0(dst, D_005A2250, 0x200);
    func_00257300();
    return dst + 0x200;
}

//@ func_00257410 0x257410
static void func_00257410(ImSave *s) {
    int i;
    ImSave *q = s;
    for (i = 0; i < 16; i++, q++) {
        if (q->kind < 0x17 && q->kind >= 0) {
            func_00257280(q->kind, &q->pos, q->time);
        }
    }
}
