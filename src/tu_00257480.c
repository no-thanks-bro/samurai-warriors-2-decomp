/* tu_00257480 -- 0x257480-0x258A10 (11 functions). Written in staging (batch 98), promoted in batch 99.
   Hit / weapon effects by table: func_00257A50 (called by Bullet.c with an id 0..0x82, the
   position, the direction and the character) starts up to two effect.c records from the id's
   rows of the .rodata tables 0x389D80-0x38AD40, plus a third one or three placed 120 degrees
   apart around the direction; an id whose group byte is not 0x10 also gets a slot.
   - 64 slots D_005A4320[64] (HxSlot, 0x20): position / direction pointers, a fade value, two
     vector pool indices, a tu_002ECBE0 handle and the group; alloc func_00257520, free
     func_00257590, init func_00257940, step func_00258760 (effect.c), draw func_002588C0 /
     func_00258940 (effect.c's group 13 draw).
   - 16 group records D_005A42E0[16]: the effect.c record (FxN2) shared by a group's slots.
   - 64 pooled vectors D_005A4B20[64] with the used bytes D_005A4F20[64]: alloc
     func_00257480, free func_00258710 (effect.c too); func_00258570 (Bullet.c) moves the
     position / direction of up to two records and a slot into the pool.
   Notes: docs/notes/batch98.md, docs/notes/batch99.md. */

#include "common.h"
#include "types.h"
#include "macros.h"         /* SPR */
#include "effect.h"         /* func_001CECA0, func_001CE7B0, func_001D2E10 */
#include "vu0.h"
#include "tu_00257480.h"
#include "tu_00234E40.h"     /* func_00235B70 */
#include "tu_002ECBE0.h"     /* the trails func_002ECC40 / ECD50 / ECDB0 / ECEE0 (batch 181) */

/* ---- types ---- */

/* the part of an effect.c FxSub used here (0x130-byte view blocks first) */
typedef struct {
    u8 view[2][0x130];  /* 0x000 per view (SPR 0x150) */
    u8 pad260[0x10];
    int f270;           /* 0x270 */
    u8 pad274[8];
    int f27C;           /* 0x27C */
} HxSub;

/* an effect.c record as func_001CECA0 returns it (FxN2, 0x120) */
typedef struct {
    u8 pad00[0x18];
    HxSub *f18;         /* 0x18 */
    u8 pad1C[0x34 - 0x1C];
    u32 f34;            /* 0x34 flags */
    u32 f38;            /* 0x38 flags, 8 = end */
    u8 pad3C[0xF0 - 0x3C];
    QVec *fF0;          /* 0xF0 position */
    u8 padF4[4];
    QVec *fF8;          /* 0xF8 direction */
    u8 padFC[0x110 - 0xFC];
    u32 f110;           /* 0x110 pool index of fF0's copy, 0x40 = none */
    u32 f114;           /* 0x114 pool index of fF8's copy */
} HxFx;

/* a slot (D_005A4320[64], 0x20) */
typedef struct {
    QVec *pos;          /* 0x00 */
    QVec *dir;          /* 0x04 */
    f32 t;              /* 0x08 1.0 -> 0 while fading */
    u32 vpos;           /* 0x0C pool index of pos's copy, 0x40 = none */
    u32 vdir;           /* 0x10 pool index of dir's copy */
    u32 snd;            /* 0x14 tu_002ECBE0 handle, 0x30 = none */
    u8 pad18[4];
    u8 idx;             /* 0x1C own index */
    u8 used;            /* 0x1D */
    u8 fade;            /* 0x1E */
    u8 grp;             /* 0x1F index of D_005A42E0, 0x10 = none */
} HxSlot;

/* the up vector template: copied whole and twice element-wise (guide §6 "Template double copy") */
typedef struct { f32 x, y, z, w; } HxV4;
typedef union { f32 a[4]; QVec q; HxV4 s; } HxVU;

/* two words per id */
typedef struct { int a; int b; } HxPair;

/* a camera of types.h's D_004C4130[2] (Rec240) with the parts used here */
typedef struct {
    QVec m[4];          /* 0x000 */
    u8 pad040[0x80];
    QVec mC0[4];        /* 0x0C0 view-clip matrix */
    u8 pad100[0x130];
    s8 b230_0 : 1;      /* 0x230 (= MotionManager.h's D_004C4360 / D_004C45A0 .b0) */
    u8 pad231[0xF];
} HxCam;                /* 0x240 */

/* Chara 0x0D4 (a byte inside types.h's pad0D0) */
#define HX_D4(o) (((u8 *)(o))[0xD4])

/* ---- data ---- */
extern u32 D_0039C6D4;              /* .sbss free slots */
extern u32 D_0039C6D8;              /* .sbss first free slot */
extern u32 D_0039C6DC;              /* .sbss free pool vectors */
extern u32 D_0039C6E0;              /* .sbss first free pool vector */
extern HxFx *D_005A42E0[16];        /* .bss group records */
extern HxSlot D_005A4320[64];       /* .bss slots */
extern QVec D_005A4B20[64];         /* .bss vector pool */
extern u8 D_005A4F20[64];           /* .bss its used bytes */
extern HxVU D_0036C6C0;             /* .data {0, 1, 0, 0} */
/* .rodata tables of func_00257A50, 0x83 used rows each (0x389D80-0x38AD40) */
extern const HxPair D_00389D80[];   /* effect ids a / b, 0x17E = none */
extern const HxPair D_0038A1A0[];   /* their flags, bit 0 = keep the record */
extern const int D_0038A5C0[];      /* the third effect id */
extern const u32 D_0038A7D0[];      /* its flags */
extern const u8 D_0038A9E0[];       /* 1 = the third effect gets the direction */
extern const u8 D_0038AA70[];       /* func_001CF3D0 mode */
extern const u8 D_0038AB00[];       /* draw group (SPR 0xD60) */
extern const u8 D_0038AB90[];       /* func_00222FF0 kind, 7 = none */
extern const u8 D_0038AC20[];       /* func_00235B70 kind, 0x1F = none */
extern const u8 D_0038ACB0[];       /* slot group, 0x10 = none */

/* ---- other units ---- */
u32 *func_001D1480(u32 *p, HxFx *n, f32 t, int r);      /* effect.c */
u32 *func_001D3470(u32 *p, int a, u32 b);               /* effect.c */

/* ---- functions ---- */

//@ func_00257480 0x257480
static QVec *func_00257480(u32 *k) {
    QVec *v = NULL;
    u32 i = D_0039C6E0;
    if (i < 0x40) {
        v = &D_005A4B20[i];
        D_005A4F20[i] = 1;
        D_0039C6DC--;
        *k = i;
        for (; D_0039C6E0 < 0x40; D_0039C6E0++) {
            if (D_005A4F20[D_0039C6E0] == 0) {
                break;
            }
        }
    } else {
        *k = 0x40;
    }
    return v;
}

//@ func_00257520 0x257520
static HxSlot *func_00257520(void) {
    HxSlot *s = NULL;
    if (D_0039C6D8 < 0x40) {
        s = &D_005A4320[D_0039C6D8];
        s->used = 1;
        D_0039C6D4--;
        for (; D_0039C6D8 < 0x40; D_0039C6D8++) {
            if (D_005A4320[D_0039C6D8].used == 0) {
                break;
            }
        }
    }
    return s;
}

//@ func_00257590 0x257590
static void func_00257590(HxSlot *s) {
    if (s != NULL && s->used) {
        s->used = 0;
        s->pos = NULL;
        s->dir = NULL;
        func_00258710(s->vpos);
        func_00258710(s->vdir);
        s->vpos = 0x40;
        s->vdir = 0x40;
        s->fade = 0;
        s->t = 1.0f;
        s->grp = 0x10;
        if (s->snd < 0x30) {
            func_002ECD50(s->snd);
            s->snd = 0x30;
        }
        if (D_0039C6D8 >= s->idx) {
            D_0039C6D8 = s->idx;
        }
        D_0039C6D4++;
    }
}

/* outside the view volume (clip space: |x|, |y|, |z| > w; = ItemModel.c's im_clip_out) */
static inline int hx_clip_out(QVec *v) {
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

//@ func_00257650 0x257650
static u32 *func_00257650(u32 *p, HxSlot *s) {
    QVec t;             /* declared before up: t at sp+0x50, up at sp+0x40 */
    int g = s->grp;     /* a real local read first: the grp byte gets a1, the lq a0 */
    HxVU up = D_0036C6C0;
    HxFx *n = D_005A42E0[g];
    QVec *m;
    QVec *q;
    int r;
    int c;
    if (n != NULL) {
        vu0ApplyMatrix(&t, (u8 *)D_0039C4C0 + 0x180, s->pos);
        /* the cull flag is materialised (1 / 0) before it is tested */
        if (hx_clip_out(&t) && !(n->f34 & 0x20)) {
            c = 1;
        } else {
            c = 0;
        }
        if (!c && !(n->f38 & 0xC)) {
            r = func_001D2E10(n->f34, s->pos);
            /* two words, p += 2, two words: the original keeps the s2 + 8, + 8 chain */
            p[0] = 0x10000005;
            p[1] = 0;
            p += 2;
            p[0] = 0x11000000;
            p[1] = 0x6C050013;
            m = (QVec *)(p + 2);
            vu0CopyVector(&m[3], s->pos);
            vu0Normalize(&m[2], s->dir);
            vu0OuterProduct(&m[0], &m[2], &up);
            vu0OuterProduct(&m[1], &m[0], &m[2]);
            vu0Normalize(&m[0], &m[0]);
            vu0Normalize(&m[1], &m[1]);
            q = &m[4];
            p = (u32 *)(q + 1); /* before the copy (a3 / a0 of the original) */
            vu0CopyVector(q, (void *)0x700000C0);
            SPR(int, 0xD64) = 0;
            p = func_001D1480(p, n, s->t, r);
        }
    }
    return p;
}

//@ func_00257940 0x257940
void func_00257940(void) {
    u32 i;
    HxSlot *s;
    D_0039C6E0 = 0;
    D_0039C6DC = 0x40;
    for (i = 0; i < 0x40; i++) {
        D_005A4F20[i] = 0;
    }
    D_0039C6D8 = 0;
    D_0039C6D4 = 0x40;
    for (i = 0; i < 0x40; i++) {
        s = &D_005A4320[i];   /* (s = D_005A4320 in the for-init stores D_0039C6D4 too late) */
        func_00118BC0(s, 0x20);
        s->idx = i;
        s->t = 1.0f;
        s->vpos = 0x40;
        s->vdir = 0x40;
        s->fade = 0;
        s->grp = 0x10;
        s->snd = 0x30;
    }
    for (i = 0; i < 0x10; i++) {
        D_005A42E0[i] = NULL;
    }
}

#define HX_APPLY(i) { QVec *cm = ((HxCam *)D_004C4130)[i].mC0; vu0ApplyMatrix(&t, cm, pos); }

/* Starts the effects of a hit or weapon id at a position (its rows of the 0x389D80 tables) */
//@ func_00257A50 0x257a50
void func_00257A50(int id, HxFx **pa, HxFx **pb, HxSlot **ps, QVec *pos, QVec *dir, Chara *o) {
    QVec rm[4];
    QVec mt[4];
    QVec off;
    QVec t;
    int ok;
    int pl;
    int kind;
    int e;
    int fl;
    int grp;
    int lv;
    int out;
    f32 r;
    HxFx **q;           /* pb, set in both arms: a 16-byte spill slot */
    if (o != NULL) {
        int p = func_0016B230(o);
        lv = HX_D4(o);
        q = pb;
        if (id == 0x45 || id == 0x48) {
            id += o->f182;
        }
        if (o->f118 == 0x3C && o->m.fAC != NULL) {
            pl = func_0016B230(o->m.fAC);
        } else {
            pl = p;
        }
    } else {
        pl = 0;
        lv = 0xF;
        q = pb;
    }
    if (id < 0x83 && id < 0xFF) {
        if (pl == 0) {
            ok = func_001CF3D0(D_0038AA70[id], pos);
        } else {
            ok = 1;
        }
        if (ok) {
            if (pl) {
                fl = 0x200;
            } else {
                fl = 0;
            }
            kind = D_0038AB00[id];
            SPR(int, 0xD60) = kind;
            e = D_00389D80[id].a;
            if (e != 0x17E) {

                grp = D_0038ACB0[id];
                if (grp != 0x10) {
                    if (D_005A42E0[grp] == NULL) {
                        u32 f = D_0038A1A0[id].a;
                        D_005A42E0[grp] = (HxFx *)func_001CECA0(e, pos, dir, fl | 0x20000000 | f);
                    }
                    if (D_005A42E0[grp] != NULL) {
                        if ((*ps = func_00257520()) != NULL) {
                            (*ps)->pos = pos;
                            (*ps)->dir = dir;
                            (*ps)->grp = grp;
                            ok = 0;
                            if (kind == 0xD) {
                                vu0UnitMatrix(rm);
                                vu0CopyVector(&rm[3], pos);
                                (*ps)->snd = func_002ECC40(0x10, rm);
                            }
                            if (id == 0x75) {
                                if (D_0039C6DC > 1) {
                                    QVec *v = func_00257480(&(*ps)->vdir);
                                    vu0CopyVector(v, (*ps)->dir);
                                    (*ps)->dir = v;
                                } else {
                                    func_00257590(*ps);
                                    *ps = NULL;
                                }
                            }
                        }
                    }
                }
                if (ok) {
                    u32 f = D_0038A1A0[id].a;
                    if (f & 1) {
                        *pa = (HxFx *)func_001CECA0(e, pos, dir, fl | f);
                        if (id == 0x75) {
                            if (D_0039C6DC > 1) {
                                QVec *v = func_00257480(&(*pa)->f114);
                                vu0CopyVector(v, (*pa)->fF8);
                                (*pa)->fF8 = v;
                            } else {
                                (*pa)->f38 |= 8;
                                *pa = NULL;
                            }
                        }
                    } else {
                        func_001CECA0(e, pos, dir, fl | f);
                        *pa = NULL;
                    }
                } else {
                    *pa = NULL;
                }
            } else {
                *pa = NULL;
            }
            SPR(int, 0xD60) = 0;
            e = D_00389D80[id].b;
            if (e != 0x17E) {
                u32 f = D_0038A1A0[id].b;
                if (f & 1) {
                    *q = (HxFx *)func_001CECA0(e, pos, dir, fl | f);
                } else {
                    func_001CECA0(e, pos, dir, fl | f);
                    *q = NULL;
                }
            } else {
                *q = NULL;
            }
            HX_APPLY(0);
            out = hx_clip_out(&t);
            {
                Chara *c1 = &D_00484350[1];
                if (c1->b198_1) {
                    HX_APPLY(1);
                    out = out && hx_clip_out(&t);
                }
            }
            if (kind == 0xD && (D_004E2F70[0] & 2)) {
                out = 1;
            }
            if (!out && (e = D_0038A5C0[id]) != 0x17E) {
                if (id == 0x64 || id == 9) {
                    if (lv == 5 || lv == 0xB) {
                        e = 0x68;
                    }
                } else if (id == 0xA) {
                    if (lv == 5 || lv == 0xB) {
                        e = 0x69;
                    }
                } else if (id == 0xB) {
                    if (lv == 5 || lv == 0xB) {
                        e = 0x6A;
                    }
                } else if (id == 0x1D) {
                    if (lv == 5 || lv == 0xB) {
                        e = 0x7D;
                    }
                } else if (id == 0x60) {
                    func_001CE7B0(0xBD, pos, dir, fl | D_0038A7D0[id]);
                } else if (id == 0x65 || id == 0x69) {
                    if (id == 0x65) {
                        r = 150.0f;
                    } else {
                        r = 130.0f;
                    }
                    vu0Normalize(&mt[2], dir);
                    vu0CopyVector(&mt[1], &D_00377170);
                    vu0OuterProduct(&mt[0], &mt[2], &mt[1]);
                    vu0Normalize(&mt[0], &mt[0]);
                    vu0CopyVector(&mt[3], (void *)0x70000030);
                    off.x = 0.0f;
                    off.y = 0.0f;
                    off.z = r;
                    off.w = 0.0f;
                    vu0Micro70(rm, (void *)0x70000000, 2.0943951f);
                    vu0MulMatrix(rm, rm, mt);
                    vu0ApplyMatrix(&off, rm, &off);
                    vu0AddVector(&off, pos, &off);
                    func_001CE7B0(e, &off, NULL, fl | D_0038A7D0[id]);
                    off.x = 0.0f;
                    off.y = 0.0f;
                    off.z = r;
                    off.w = 0.0f;
                    vu0Micro70(rm, (void *)0x70000000, -2.0943951f);
                    vu0MulMatrix(rm, rm, mt);
                    vu0ApplyMatrix(&off, rm, &off);
                    vu0AddVector(&off, pos, &off);
                    func_001CE7B0(e, &off, NULL, fl | D_0038A7D0[id]);
                    off.x = 0.0f;
                    off.y = 0.0f;
                    off.z = r;
                    off.w = 0.0f;
                    vu0ApplyMatrix(&off, mt, &off);
                    vu0AddVector(&off, pos, &off);
                    pos = &off;
                }
                if (D_0038A9E0[id]) {
                    func_001CE7B0(e, pos, dir, fl | D_0038A7D0[id]);
                } else {
                    func_001CE7B0(e, pos, NULL, fl | D_0038A7D0[id]);
                }
            }
            if (D_0038AB90[id] != 7) {
                func_00222FF0(D_0038AB90[id], pos);
            }
            if (pl && !out && D_0038AC20[id] != 0x1F) {
                HxCam *c2 = &((HxCam *)D_004C4130)[1];
                if (!c2->b230_0) {
                    func_00235B70(D_0038AC20[id]);
                }
            }
        }
    }
}

//@ func_00258570 0x258570
void func_00258570(HxFx *a, HxFx *b, HxSlot *c) {
    QVec *v;
    if (a != NULL) {
        if (D_0039C6DC > 2) {
            v = func_00257480(&a->f110);
            vu0CopyVector(v, a->fF0);
            a->fF0 = v;
            if (a->fF8 != NULL && a->f114 >= 0x40) {
                v = func_00257480(&a->f114);
                vu0CopyVector(v, a->fF8);
                a->fF8 = v;
            }
            a->f34 |= 0x400;
        } else {
            a->f38 |= 8;
        }
    }
    if (b != NULL) {
        if (D_0039C6DC > 2) {
            v = func_00257480(&b->f110);
            vu0CopyVector(v, b->fF0);
            b->fF0 = v;
            if (b->fF8 != NULL && b->f114 >= 0x40) {
                v = func_00257480(&b->f114);
                vu0CopyVector(v, b->fF8);
                b->fF8 = v;
            }
            b->f34 |= 0x400;
        } else {
            b->f38 |= 8;
        }
    }
    if (c != NULL) {
        if (D_0039C6DC > 2) {
            v = func_00257480(&c->vpos);
            vu0CopyVector(v, c->pos);
            c->pos = v;
            if (c->dir != NULL && c->vdir >= 0x40) {
                v = func_00257480(&c->vdir);
                vu0CopyVector(v, c->dir);
                c->dir = v;
            }
            c->fade = 1;
        } else {
            func_00257590(c);
        }
    }
}

//@ func_00258710 0x258710
void func_00258710(u32 k) {
    if (k < 0x40 && D_005A4F20[k]) {
        D_005A4F20[k] = 0;
        if (D_0039C6E0 >= k) {
            D_0039C6E0 = k;
        }
        D_0039C6DC++;
    }
}

//@ func_00258760 0x258760
void func_00258760(void) {
    HxSlot *s;          /* declared first: s2, i s1, bits s0 (batch 96's numbering rule) */
    u32 i;
    u32 bits = 0;
    for (i = 0; i < 0x40; i++) {
        s = &D_005A4320[(int)i];  /* (int): the original recomputes the address each pass */
        if (s->used) {
            bits |= 1 << s->grp;
            if (s->snd < 0x30) {
                QVec m[4];
                QVec *p;
                vu0UnitMatrix(m);
                p = s->pos;     /* read after the unit matrix: v0, &m[3] v1 */
                vu0CopyVector(&m[3], p);
                func_002ECDB0(s->snd, m);
            }
            if (s->fade) {
                s->t -= 0.135f;
                if (s->t <= 0.0f) {
                    func_00257590(s);
                }
            }
        }
    }
    for (i = 0; i < 0x10; i++) {
        HxFx *n = D_005A42E0[i];
        if (n != NULL && !(bits & (1 << i))) {
            n->f38 |= 8;
            D_005A42E0[i] = NULL;
        }
    }
}

//@ func_002588C0 0x2588C0
void func_002588C0(void) {
    u32 *p = SPR(u32 *, 0x158);
    HxSlot *s;
    u32 i;
    for (s = D_005A4320, i = 0; i < 0x40; i++, s++) {
        if (s->used && s->snd >= 0x30) {
            p = func_00257650(p, s);
        }
    }
    SPR(u32 *, 0x158) = p;
}

//@ func_00258940 0x258940
u32 *func_00258940(u32 *p) {
    HxSlot *s;
    u32 i;
    for (s = D_005A4320, i = 0; i < 0x40; i++, s++) {
        if (s->used && s->snd < 0x30) {
            HxSub *f = D_005A42E0[s->grp]->f18;
            if (f != NULL) {
                p = func_001D3470(p, (u32)f->f27C, f->f270);
                p = func_002ECEE0(p, f->view[SPR(int, 0x150)], s->snd, s->t);
            }
        }
    }
    return p;
}
