/* tu_00221B50: written from scratch as a staging file (batch 262). The file map's row
   tu_00221B50 (0x221B50-0x223270, 12 functions), between the one-function row tu_00221AA0
   (after src/StgAmbient.c) and src/im_main.c. Boundary: docs/notes/batch262.md, "Unit
   boundary: tu_00221B50".

   The swing trails: four slots D_005906B0[4] (0x1D00 each) of a ribbon of 64 points that
   follows a matrix turning about Y / Z (a weapon arc, an element effect on a character).
   func_00221C40 starts a set of slots from one of the seven definitions D_00369BA0[7]
   (func_00222FF0 at a position, func_00223040 on a character - tu_002488C0.c registers
   them there), func_002222B0 steps one, func_00222810 writes one into the VU1 packet
   (two buffers by the frame parity SPR 0x150), func_002230E0 draws them all,
   func_00221BD0 / func_00223250 end one, func_00222F60 clears them (effect.c).

   Data used:
     .data   0x369BA0-0x369F60  the definitions D_00369BA0[7] (0x80 each), the VU1 packet
                                head D_00369F20, a vector D_00369F50 - extern
     .sdata  0x39C0EC           free slots D_0039C0EC (4) - extern
     .sbss   0x39C670           the lowest slot that may be free D_0039C670 - extern
     .bss    0x5906B0-0x597AB0  the slots D_005906B0[4] - extern
     .rodata D_00378140 / D_003781B0: two byte tables of another unit (extern)
     D_00359570: the VU1 micro program (vu1 section) */

#include "common.h"
#include "types.h"          /* Chara, QVec, D_0039C4C0, func_00118BC0, func_00222FF0 */
#include "macros.h"         /* SPR */
#include "vu0.h"
#include "effect.h"         /* func_001D2E10 */
#include "SecretsScene.h"   /* func_001FA700 */

/* ---- types ---- */

/* a definition, D_00369BA0[7] (0x80) */
typedef struct T221Def {
    QVec a;             /* 0x00 first end of the ribbon's cross line */
    QVec b;             /* 0x10 second end */
    u32 col[4];         /* 0x20 RGBA of every point ([3] also read as an int) */
    u32 n;              /* 0x30 number of slots started */
    int steps;          /* 0x34 sub-steps per frame */
    int tbl;            /* 0x38 index into D_00378140 / D_003781B0 */
    u8 pad3C[8];
    int rnd;            /* 0x44 random start of f38 */
    int f48;            /* 0x48 f38 runs (f4C / 60 per step) */
    f32 f4C;            /* 0x4C */
    f32 rx;             /* 0x50 turn about X (degrees, draw) */
    f32 rz;             /* 0x54 turn about Z (degrees, draw) */
    f32 f58;            /* 0x58 */
    f32 f5C;            /* 0x5C */
    f32 f60;            /* 0x60 */
    f32 f64;            /* 0x64 */
    f32 f68;            /* 0x68 */
    f32 f6C;            /* 0x6C */
    f32 scale;          /* 0x70 */
    f32 rz0;            /* 0x74 start turn about Z (degrees) */
    f32 f78;            /* 0x78 */
    f32 f7C;            /* 0x7C life */
} T221Def;

/* a point of the VU1 packet (0x30) */
typedef struct {
    u32 st[4];          /* 0x00 s, t, 1.0f, 0 (written as words) */
    int col[4];         /* 0x10 RGBA ([3] fades) */
    u32 xyz[4];         /* 0x20 a point of the ribbon, w = 1.0f (copied as words) */
} T221Vtx;

/* one VU1 packet (0xC20): DMA / VIF head, GIF tag, 64 points */
typedef struct {
    u32 tag[4];         /* 0x00 0, 0, FLUSH, UNPACK V4-32 0xC1 qwords to 0x18 */
    u32 gif[4];         /* 0x10 */
    T221Vtx v[64];      /* 0x20 */
} T221Pk;

/* a slot, D_005906B0[4] (0x1D00) */
typedef struct T221Fx {
    u32 idx;            /* 0x000 slot index */
    int head;           /* 0x004 newest point pair in pt (0x3E, steps -2, wraps) */
    u32 n;              /* 0x008 points in use (2, +2 up to 0x40) */
    int on;             /* 0x00C */
    int id;             /* 0x010 definition (7 = ended) */
    T221Def *def;       /* 0x014 */
    f32 t;              /* 0x018 age 0..1 */
    f32 dt;             /* 0x01C */
    f32 f20;            /* 0x020 fade start */
    f32 f24;            /* 0x024 fade step */
    f32 f28;            /* 0x028 */
    f32 f2C;            /* 0x02C */
    f32 rz;             /* 0x030 turn about Z (degrees, -180..180) */
    f32 f34;            /* 0x034 */
    f32 f38;            /* 0x038 */
    f32 f3C;            /* 0x03C */
    f32 fade;           /* 0x040 */
    int f44;            /* 0x044 */
    Chara *owner;       /* 0x048 */
    int kind;           /* 0x04C element code */
    QVec m[4];          /* 0x050 the matrix (m[3] = 0x80) */
    QVec pos;           /* 0x090 */
    QVec a;             /* 0x0A0 */
    QVec b;             /* 0x0B0 */
    QVec pt[64];        /* 0x0C0 the ribbon, a ring of point pairs */
    T221Pk pk[2];       /* 0x4C0 by the frame parity SPR 0x150 */
} T221Fx;

/* the .data vector D_00369F50: a union, copied as lq / sq and twice word by word
   (decomp_guide §6 "Template double copy") */
typedef struct {
    f32 x, y, z, w;
} T221V4;
typedef union {
    f32 a[4];
    QVec q;
    T221V4 s;
} T221VU;

/* ---- data ---- */
/* .data 0x369BA0-0x369F60 and .sdata 0x39C0EC from C (batch 255; only this unit uses them):
   the seven trail definitions, the VU1 packet head (3 qwords), the matrix's start offset */
T221Def D_00369BA0[7] = {
    { /* 0 */ {80.0f, 0.0f, 0.0f, 1.0f}, {-80.0f, 0.0f, 0.0f, 1.0f}, {0x3C, 0x64, 0x80, 0x5A},
      3, 3, 29, {0}, 0, 0,
      0.0f, 0.0f, 0.0f, -7.7f, 0.0f, 12.7f, 0.0f, -17.5f, 0.0f, 5.5f, 0.0f, 0.2f, 0.3f },
    { /* 1 */ {100.0f, 0.0f, 0.0f, 1.0f}, {-100.0f, 0.0f, 0.0f, 1.0f}, {0x27, 0x40, 0x80, 0x80},
      3, 3, 29, {0}, 0, 0,
      0.0f, 0.0f, 0.0f, -11.55f, 0.0f, 16.95f, 0.0f, -24.15f, 0.0f, 21.15f, 0.0f, 0.15f, 0.3f },
    { /* 2 */ {29.9f, 0.0f, 0.0f, 1.0f}, {-18.3f, 0.0f, 0.0f, 1.0f}, {0x5F, 0x7D, 0x80, 0x80},
      2, 2, 30, {0}, 1, 1,
      33.2f, 0.0f, 90.0f, -10.6f, 0.0f, 4.0f, 0.0f, -32.3f, 0.0f, 12.0f, 90.0f, 0.1f, 0.2f },
    { /* 3 */ {70.0f, 0.0f, 0.0f, 1.0f}, {-70.0f, 0.0f, 0.0f, 1.0f}, {0x5F, 0x7D, 0x80, 0x80},
      2, 2, 35, {0}, 1, 1,
      33.2f, 0.0f, 90.0f, -11.0f, 0.0f, 3.2f, -0.1f, -16.0f, 0.0f, 14.6f, 90.0f, 0.2f, 0.3f },
    { /* 4 */ {30.0f, 0.0f, 0.0f, 1.0f}, {-30.0f, 0.0f, 0.0f, 1.0f}, {0x4E, 0x47, 0x80, 0x80},
      1, 2, 29, {0}, 0, 0,
      0.0f, 0.0f, 0.0f, -9.0f, 0.0f, 9.3f, -0.2f, -10.0f, 0.0f, 20.0f, 0.0f, 0.0f, 0.3f },
    { /* 5 */ {50.0f, 0.0f, 0.0f, 1.0f}, {-50.0f, 0.0f, 0.0f, 1.0f}, {0x80, 0x80, 0x80, 0x80},
      2, 2, 45, {0}, 1, 1,
      30.0f, 0.0f, 90.0f, -4.0f, 0.0f, 4.0f, -0.1f, -9.0f, 0.0f, 5.0f, 90.0f, 0.2f, 0.5f },
    { /* 6 */ {50.0f, 0.0f, 0.0f, 1.0f}, {-50.0f, 0.0f, 0.0f, 1.0f}, {0x80, 0x80, 0x80, 0x80},
      2, 2, 0, {0}, 0, 0,
      0.0f, 0.0f, 0.0f, -1.5f, 0.0f, 0.0f, 0.0f, -10.0f, 0.0f, 100.0f, 0.0f, 0.0f, 1.0f }
};
u32 D_00369F20[12] = {
    0x8002, 0x10000000, 0xE, 0x0,
    0x48, 0x80, 0x42, 0x0,
    0x5000D, 0x0, 0x47, 0x0
};
T221VU D_00369F50 = {{0.0f, 0.0f, 1.0f, 0.0f}};
u32 D_0039C0EC = 4;                 /* .sdata free slots */
extern u32 D_0039C670;              /* .sbss lowest slot that may be free */
extern T221Fx D_005906B0[4];        /* .bss */
extern u8 D_00359570[];             /* vu1 the micro program */
extern int D_0039C568;              /* .sbss (effect.c): the pass 0 / 1 */
extern u8 D_00378140[];             /* .rodata 0x70: rows per texture id (effect.c) */
extern u8 D_003781B0[];             /* .rodata 0x70: columns per texture id (effect.c) */
extern u64 D_003689F0[];            /* .data TEX0 per texture id (another unit) */

/* ---- other units ---- */
void func_00249EB0(u8 k, T221Fx *o);   /* tu_002488C0.c: register on character k (T24Obj *) */
void func_00249F50(u8 k, T221Fx *o);   /* tu_002488C0.c: unregister */

/* ---- this unit ---- */
static T221Fx *func_00221B50(void);
static void func_00221BD0(T221Fx *f);
static int func_00221C40(QVec *pos, Chara *c, u8 k, T221Def *d, int id);
static void func_002222B0(T221Fx *f);
static int func_00222750(QVec *pos);
static u32 *func_00222810(u32 *p, T221Fx *f);

typedef enum { T221_FALSE, T221_TRUE } T221Bool;

/* the game's LCG on the scratchpad word 0x15C (as Field.c fld_rand) */
static inline u32 t221_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

//@ func_00221B50 0x221B50
static T221Fx *func_00221B50(void) {
    T221Fx *r = NULL;
    if (D_0039C670 < 4) {
        r = &D_005906B0[D_0039C670];
        r->on = 1;
        D_0039C0EC--;
        /* the next free slot: MWCC walks it with a pointer from r */
        for (; D_0039C670 < 4; D_0039C670++) {
            if (D_005906B0[D_0039C670].on == 0) {
                break;
            }
        }
    }
    return r;
}

//@ func_00221BD0 0x221BD0
static void func_00221BD0(T221Fx *f) {
    if (f != NULL) {
        f->id = 7;
        if (f->owner != NULL) {
            func_00249F50(f->owner->f14E, f);
        }
        f->on = 0;
        if (D_0039C670 >= f->idx) {
            D_0039C670 = f->idx;
        }
        D_0039C0EC++;
    }
}

//@ func_00221C40 0x221C40
static int func_00221C40(QVec *pos, Chara *c, u8 k, T221Def *d, int id) {
    QVec m[4];
    T221VU up = D_00369F50;
    int r = 1;
    u32 i;
    u32 j;
    u32 l;
    f32 step;
    f32 ang;
    T221Fx *f;
    if (pos == NULL) {
        pos = (QVec *)0x70000030;
    }
    if (d != NULL) {
        step = 360.0f / d->n;
        ang = t221_rand() % 360;
        if (D_0039C0EC >= d->n) {
            for (i = 0; i < d->n; i++) {
                f = func_00221B50();
                if (f != NULL) {
                    f->head = 0x3E;
                    f->n = 2;
                    vu0Micro80(m, (void *)0x70000000, 3.1415927f * d->rz0 / 180.0f);
                    vu0Micro70(m, m, 3.1415927f * ang / 180.0f);
                    vu0ApplyMatrix(&f->a, m, &d->a);
                    vu0ApplyMatrix(&f->b, m, &d->b);
                    vu0CopyVector(&f->pos, pos);
                    vu0UnitMatrix(f->m);
                    vu0Micro70(m, (void *)0x70000000, 3.1415927f * ang / 180.0f);
                    vu0ApplyMatrix(&f->m[3], m, &up);
                    vu0ScaleVector(&f->m[3], &f->m[3], d->scale);
                    vu0AddVector(&f->m[3], &f->m[3], &f->pos);
                    f->id = id;
                    f->def = d;
                    f->f28 = d->f60;
                    f->f2C = d->f58;
                    f->rz = d->f68;
                    f->f34 = d->scale;
                    f->t = 0.0f;
                    f->dt = 0.016666668f / d->f7C;
                    f->f20 = d->f78 / d->f7C;
                    f->f24 = (int)d->col[3] * (f->dt / (1.0f - f->f20));
                    f->fade = 0;
                    f->owner = c;
                    f->kind = k;
                    {
                        int rr = D_00378140[d->tbl];
                        int cc = D_003781B0[d->tbl];
                        f->f44 = cc * rr;
                    }
                    if (d->rnd != 0) {
                        {
                            u32 n = f->f44;
                            int v = n != 0 ? t221_rand() % n : 0;
                            f->f38 = v;
                        }
                    } else {
                        f->f38 = 0.0f;
                    }
                    if (d->f48 != 0) {
                        f->f3C = d->f4C / 60.0f;
                    }
                    f->f28 /= d->steps;
                    f->f2C /= d->steps;
                    f->rz /= d->steps;
                    f->f3C /= d->steps;
                    f->dt /= d->steps;
                    vu0ApplyMatrix(&f->pt[f->head], f->m, &f->a);
                    vu0ApplyMatrix(&f->pt[f->head + 1], f->m, &f->b);
                    for (j = 0; j < 0x40; j++) {
                        for (l = 0; l < 4; l++) {
                            f->pk[0].v[j].col[l] = d->col[l];
                            f->pk[1].v[j].col[l] = d->col[l];
                        }
                    }
                    ang += step;
                    if (ang >= 180.0f) {
                        ang -= 360.0f;
                    }
                    if (c != NULL) {
                        func_00249EB0(c->f14E, f);
                    }
                }
            }
        } else {
            r = 0;
        }
    }
    return r;
}

//@ func_002222B0 0x2222B0
static void func_002222B0(T221Fx *f) {
    QVec m[4];
    T221Def *d;
    int j;
    u32 i;
    if (f != NULL) {
        d = f->def;
        for (j = 0; j < d->steps; j++) {
            f->f28 += d->f64 / (f32)d->steps;
            f->f2C += d->f5C / (f32)d->steps;
            f->rz += d->f6C / (f32)d->steps;
            if (f->rz > 180.0f) {
                f->rz -= 360.0f;
            } else if (f->rz < -180.0f) {
                f->rz += 360.0f;
            }
            vu0Micro70(m, (void *)0x70000000, 3.1415927f * f->rz / 180.0f);
            vu0SubVector(&f->m[3], &f->m[3], &f->pos);
            vu0ScaleVector(&f->m[3], &f->m[3], (f->f34 + f->f28) / f->f34);
            f->f34 += f->f28;
            vu0AddVector(&f->m[3], &f->m[3], &f->pos);
            vu0SubVector(&f->m[3], &f->m[3], &f->pos);
            vu0MulMatrix(f->m, m, f->m);
            vu0AddVector(&f->m[3], &f->m[3], &f->pos);
            if (f->def->f48 != 0) {
                f->f38 += f->f3C;
                {
                    /* the frame count of the texture strip: rows loaded first (t2 / t0) */
                    int r = D_00378140[d->tbl];
                    int c = D_003781B0[d->tbl];
                    if (f->f38 > (f32)(c * r)) {
                        f->f38 = 0.0f;
                    }
                }
            }
            f->m[3].y += f->f2C;
            f->t += f->dt;
            if (f->n < 0x40) {
                f->n += 2;
            }
            if (f->head == 0) {
                f->head = 0x3E;
            } else {
                f->head -= 2;
            }
            vu0ApplyMatrix(&f->pt[f->head], f->m, &f->a);
            vu0ApplyMatrix(&f->pt[f->head + 1], f->m, &f->b);
        }
        if (f->t > 1.0f) {
            func_00221BD0(f);
        } else if (f->t > f->f20) {
            f->fade += f->f24;
            for (i = 0; i < 0x40; i++) {
                int a;
                if (SPR(int, 0x150) == 0) {
                    a = f->pk[1].v[i].col[3] - (int)f->fade;
                    a = a < 0 ? 0 : a;
                    f->pk[SPR(int, 0x150)].v[i].col[3] = a;
                } else {
                    a = f->pk[0].v[i].col[3] - (int)f->fade;
                    a = a < 0 ? 0 : a;
                    f->pk[SPR(int, 0x150)].v[i].col[3] = a;
                }
            }
            f->fade -= (int)f->fade;
        }
    }
}

//@ func_00222750 0x222750
static int func_00222750(QVec *pos) {
    QVec v;
    vu0ApplyMatrix(&v, (u8 *)D_0039C4C0 + 0x180, pos);
    if (v.x < -v.w || v.x > v.w) {
        return 1;
    }
    if (v.y < -v.w || v.y > v.w) {
        return 1;
    }
    if (v.z < -v.w || v.z > v.w) {
        return 1;
    }
    return 0;
}

/* the packet pointer is advanced before each copy (a saved copy q, then p += n): the
   original's addiu chain runs ahead of the lq / sq blocks */
//@ func_00222810 0x222810
static u32 *func_00222810(u32 *p, T221Fx *f) {
    f32 s;
    f32 t;
    QVec m[4];
    QVec d;
    f32 uv[4];
    T221Pk *pk;
    f32 dv;
    u32 i;
    u32 k;
    int cols = D_003781B0[f->def->tbl];
    int rows = D_00378140[f->def->tbl];
    int cx = (int)f->f38 % cols;
    int cy = (int)f->f38 / cols;
    uv[0] = (f32)cx / cols;
    uv[1] = (f32)cy / rows;
    uv[2] = (f32)(cx + 1) / cols;
    uv[3] = (f32)(cy + 1) / rows;
    if (f->n > 2) {
        pk = &f->pk[SPR(int, 0x150)];
        dv = (uv[3] - uv[1]) / ((int)(f->n - 2) / 2);
        vu0UnitMatrix(m);
        if (f->def->rx > 0.0f || f->def->rx < 0.0f) {
            vu0Micro60(m, m, 3.1415927f * f->def->rx / 180.0f);
        }
        if (f->def->rz > 0.0f || f->def->rz < 0.0f) {
            vu0Micro80(m, m, 3.1415927f * f->def->rz / 180.0f);
        }
        if (f->owner != NULL) {
            if ((u8)f->kind == 0x2E) {
                u8 *a = (u8 *)func_00169350(f->owner, 6) + 0x30;
                vu0SubVector(&d, (u8 *)func_00169350(f->owner, 7) + 0x30, a);
                vu0ScaleVector(&d, &d, 0.5f);
                vu0AddVector(&m[3], &d, (u8 *)func_00169350(f->owner, 6) + 0x30);
                m[3].y = func_001FA700(&m[3]);
            } else {
                vu0MulMatrix(m, func_00169350(f->owner, f->kind), m);
            }
        }
        for (i = 0, k = f->head; i < f->n; i++, k++) {
            u32 *q;
            if (k >= 0x40) {
                k = 0;
            }
            q = (u32 *)&f->pt[k];
            pk->v[i].xyz[0] = q[0];
            pk->v[i].xyz[1] = q[1];
            pk->v[i].xyz[2] = q[2];
            pk->v[i].xyz[3] = 0x3F800000;
            if (!(i & 1)) {
                s = uv[0];
            } else {
                s = uv[2];
            }
            t = uv[1] + dv * (f32)(i / 2);
            pk->v[i].st[0] = *(u32 *)&s;
            pk->v[i].st[1] = *(u32 *)&t;
            pk->v[i].st[2] = 0x3F800000;
            pk->v[i].st[3] = 0;
        }
        ((u64 *)pk->gif)[0] = (u64)f->n | 0x8000 | ((u64)0x302E4000 << 32);
        ((u64 *)pk->gif)[1] = 0x412;
        *p++ = 0x10000002;
        *p++ = 0;
        *p++ = 0x11000000;
        *p++ = 0x50000002;
        *(u64 *)p = 0x8001 | ((u64)0x10000000 << 32);
        p += 2;
        *(u64 *)p = 0xE;
        p += 2;
        *(u64 *)p = D_003689F0[f->def->tbl];
        p += 2;
        *(u64 *)p = 6;
        p += 2;
        *p++ = 0x1000000D;
        *p++ = 0;
        *p++ = 0x11000000;
        *p++ = 0x6C0D0000;
        if (f->owner != NULL) {
            int r = func_001D2E10(0, &m[3]);
            {
                u32 *q = p;
                p += 16;
                vu0CopyMatrix(q, (u8 *)D_0039C4C0 + 0x100);
            }
            {
                u32 *q = p;
                p += 16;
                vu0CopyMatrix(q, (u8 *)D_0039C4C0 + 0xC0);
            }
            {
                u32 *q = p;
                p += 16;
                vu0CopyMatrix(q, m);
            }
            *p++ = r;
            *p++ = r | 0x8000;
            *p++ = 0;
            *p++ = 0x3F800000;
        } else {
            int r = func_001D2E10(0, &f->pos);
            {
                u32 *q = p;
                p += 16;
                vu0CopyMatrix(q, (u8 *)D_0039C4C0 + 0x100);
            }
            {
                u32 *q = p;
                p += 16;
                vu0CopyMatrix(q, (u8 *)D_0039C4C0 + 0xC0);
            }
            {
                u32 *q = p;
                p += 4;
                vu0CopyVector(q, &m[0]);
            }
            {
                u32 *q = p;
                p += 4;
                vu0CopyVector(q, &m[1]);
            }
            {
                u32 *q = p;
                p += 4;
                vu0CopyVector(q, &m[2]);
            }
            {
                u32 *q = p;
                p += 4;
                vu0CopyVector(q, (void *)0x70000030);
            }
            *p++ = r;
            *p++ = r | 0x8000;
            *p++ = 0;
            *p++ = 0x3F800000;
        }
        *p++ = 0x300000C2;
        *p++ = (u32)pk;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0x10000000;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0x17000000;
    }
    return p;
}

//@ func_00222F60 0x222F60
void func_00222F60(void) {
    u32 i;
    T221Fx *f;
    D_0039C670 = 0;
    D_0039C0EC = 4;
    for (i = 0, f = D_005906B0; i < 4; i++, f++) {
        func_00118BC0(f, sizeof(T221Fx));
        f->idx = i;
        f->pk[0].tag[0] = 0;
        f->pk[0].tag[1] = 0;
        f->pk[0].tag[2] = 0x11000000;
        f->pk[0].tag[3] = 0x6CC10018;
        f->pk[1].tag[0] = 0;
        f->pk[1].tag[1] = 0;
        f->pk[1].tag[2] = 0x11000000;
        f->pk[1].tag[3] = 0x6CC10018;
    }
}

//@ func_00222FF0 0x222FF0
int func_00222FF0(int id, QVec *pos) {
    int r = 0;
    if (id < 7) {
        r = func_00221C40(pos, NULL, 0, &D_00369BA0[id], id);
    }
    return r;
}

//@ func_00223040 0x223040
int func_00223040(int id, Chara *c, u8 k) {
    int r = 0;
    if (id < 7) {
        r = func_00221C40(NULL, c, k, &D_00369BA0[id], id);
    }
    return r;
}

//@ func_00223080 0x223080
void func_00223080(void) {
    u32 i;
    T221Fx *f;
    for (i = 0, f = D_005906B0; i < 4; i++, f++) {
        if (f->on) {
            func_002222B0(f);
        }
    }
}

/* the packet head: word groups through inlines (the original keeps the +0x10, +0x10, +8, +8
   pointer chain and the stores on the base) */
static inline u32 *t221_w4(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}

static inline u32 *t221_w2(u32 *p, u32 a, u32 b) {
    p[0] = a;
    p[1] = b;
    return p + 2;
}

/* func_00222750 static and above: p stays in a1 across its call; f declared before i */
//@ func_002230E0 0x2230E0
void func_002230E0(void) {
    u32 *p = SPR(u32 *, 0x158);
    T221Fx *f;
    u32 i;
    if (D_0039C0EC < 4) {
        p = t221_w4(p, 0x30000003, (u32)D_00369F20, 0x11000000, 0x50000003);
        p = t221_w4(p, 0x50000000, (u32)D_00359570, 0x11000000, 0);
        p = t221_w2(p, 0x10000000, 0);
        p = t221_w2(p, 0, 0x14000000);
        for (f = D_005906B0, i = 0; i < 4; i++, f++) {
            if (f->on) {
                T221Bool skip;
                if (f->owner != NULL) {
                    if (D_0039C568 == 0 && f->owner->b198_6) {
                        skip = T221_TRUE;
                    } else if (D_0039C568 == 1 && f->owner->b198_7) {
                        skip = T221_TRUE;
                    } else {
                        skip = T221_FALSE;
                    }
                } else {
                    skip = func_00222750(&f->pos);
                }
                if (!skip) {
                    p = func_00222810(p, f);
                }
            }
        }
    }
    SPR(u32 *, 0x158) = p;
}

//@ func_00223250 0x223250
void func_00223250(T221Fx *f) {
    func_00221BD0(f);
}
