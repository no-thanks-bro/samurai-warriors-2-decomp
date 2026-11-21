#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "ModelManager.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) BulletVec;

/* Model instance (0x170 bytes) from the 0x14Fxxx module; same "used" bit as
 * HorseInst in HorseModel.c. */
typedef struct {
    u8 pad000[0x168];
    s8 used : 1;        /* 0x168 bit 0 */
    u8 pad169[7];
} BulletInst;

typedef struct {
    u8 pad00[0x30];
    int f30;            /* 0x30: bit 25 tested by func_001B4A30 */
} BulletOwner;

/* Bullet object (size >= 0xBC) [V offsets]. */
typedef struct {
    u8 pad00[0x30];
    BulletVec f30;      /* 0x30: position (passed as a vector) */
    u8 pad40[0x30];
    BulletOwner *f70;   /* 0x70 */
    u8 pad74[4];
    f32 f78;            /* 0x78 */
    u8 pad7C[4];
    f32 f80;            /* 0x80 */
    u8 pad84[4];
    void *f88;          /* 0x88: handle released with func_0016B1C0 */
    s8 b0 : 1;          /* 0x8C bit 0 */
    s8 b1 : 1;          /* 0x8C bit 1 */
    s8 b2 : 1;          /* 0x8C bit 2 */
    s8 b3 : 1;          /* 0x8C bit 3 */
    int f90;            /* 0x90 */
    s16 pad94;
    s16 f96;            /* 0x96 */
    int f98;            /* 0x98 */
    int f9C;            /* 0x9C */
    BulletInst *fA0;    /* 0xA0 */
    int fA4;            /* 0xA4 */
    int padA8;
    int fAC;            /* 0xAC */
    u64 fB0;            /* 0xB0 */
    int fB8;            /* 0xB8 */
} Bullet;

extern void func_0016B1C0(void *, Bullet *);
extern void func_00255E90(int, BulletVec *);
extern void func_001B3A30(Bullet *);
void func_001B4B40(Bullet *p);

//@ func_001B4A30 0x1b4a30
void func_001B4A30(Bullet *p) {
    if (p->f88 != NULL) {
        func_0016B1C0(p->f88, p);
    }
    if (p->f70 != NULL && (p->f70->f30 & 0x2000000)) {
        func_00255E90(5, &p->f30);
    }
    func_001B4B40(p);
    func_001B3A30(p);
    p->f70 = NULL;
    p->f88 = NULL;
    p->b0 = 0;
    p->b1 = 0;
    p->b2 = 0;
    p->b3 = 0;
    p->f90 = 0;
    p->fA4 = 0;
    p->f96 = 3;
    p->fB0 = 0;
    p->fAC = 0;
    p->fA0 = NULL;
    p->f98 = 0;
    p->f9C = 0;
    p->fB8 = 0;
}

//@ func_001B4B40 0x1b4b40
void func_001B4B40(Bullet *p) {
    if (p->fA0 != NULL) {
        p->fA0->used = 0;
        p->fA0 = NULL;
    }
}

/* func_001B4B70: nonmatching/Bullet/func_001B4B70.c (85.7%, register only) */
INCLUDE_ASM("asm/nonmatchings/Bullet", func_001B4B70);

/* hit segment: four corner vectors at 0x20..0x50 */
typedef struct {
    u8 pad00[0x20];
    BulletVec f20;
    BulletVec f30;
    BulletVec f40;
    BulletVec f50;
} Seg;
typedef struct { u8 pad[0x50]; Seg *f50; } Hit;
typedef struct { BulletVec a, b, c, d, e; } Five;
extern int func_0016C7B0(Five *, BulletVec *, int, f32, f32);
//@ func_001B4BD0 0x1b4bd0
void func_001B4BD0(Bullet *p, Hit *h, BulletVec *out, int arg3) {
    BulletVec pos;
    Five s;
    BulletVec m1;
    BulletVec m2;
    Seg *g = h->f50;
    vu0CopyVector(&s.a, &g->f40);
    vu0CopyVector(&s.e, &g->f40);
    vu0CopyVector(&s.b, &g->f50);
    vu0CopyVector(&s.c, &g->f30);
    vu0CopyVector(&s.d, &g->f20);
    vu0CopyVector(&pos, &p->f30);
    pos.y += 2.0f * p->f80;
    if (func_0016C7B0(&s, &pos, arg3, 2.0f * (2.0f * p->f80), 2.0f * p->f78)) {
        vu0SubVector(&m1, &g->f20, &g->f30);
        vu0ScaleVector(&m1, &m1, 0.5f);
        vu0AddVector(&m1, &m1, &g->f30);
        vu0SubVector(&m2, &g->f40, &g->f50);
        vu0ScaleVector(&m2, &m2, 0.5f);
        vu0AddVector(&m2, &m2, &g->f50);
        vu0SubVector(out, &m1, &m2);
        vu0Normalize(out, out);
    }
}

#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
extern void func_0014FD40(BulletInst *);
extern BulletVec D_00484300;
//@ func_001B4D70 0x1b4d70
void func_001B4D70(Bullet *p, f32 a) {
    BulletVec t;
    if (p->fA0 != NULL) {
        f32 w;
        u32 *q;
        vu0ApplyMatrix(&t, D_0039C4C0, (u8 *)p->fA0 + 0x150);
        w = func_001C5C10(t.z, a);
        q = PKT_SP;
        *q++ = 0x10000001;
        *q++ = 0;
        PKT_SP = q;
        PKT32(0);
        PKT32(0x6C010001);
        D_00484300.w = w;
        vu0FTOI4Vector(PKT_SP, &D_00484300);
        PKT_SP += 4;
        vu0Micro50((u8 *)p->fA0 + 0x120, (void *)0x700000C0, &p->f30);
        func_0014FD40(p->fA0);
    }
}

/* ---- 0x1b4e90: string literal (__FILE__ of Bullet.c) owned by this function:
   the unit's rodata range in config/units.csv makes the C object provide it */
extern void *D_0039C4F0;
//@ func_001B4E90 0x1b4e90
void func_001B4E90(void) {
    D_0039C4F0 = func_001026A0(1, 0x152, 0, 1, 0, 0, "Bullet.c", 0x2DF);
}

//@ func_001B4ED0 0x1b4ed0
void func_001B4ED0(void) {
    func_00102E90(D_0039C4F0);
    D_0039C4F0 = NULL;
}

/* Interpolator (0x14 bytes) [V offsets]: moves cur[] towards tgt[] and f10 towards f11
 * over f12 frames; f13 counts frames. -1 in cur/tgt[2..3] means "unused". */
typedef struct {
    s16 cur[4];     /* 0x00 */
    s16 tgt[4];     /* 0x08 */
    u8 f10;         /* 0x10 */
    u8 f11;         /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} BulletLerp;

#define LERP_K 0.8f

//@ func_001B4EF0 0x1b4ef0
int func_001B4EF0(BulletLerp *l, s16 *out, u8 *outb, int linear, f32 scale) {
    f32 t;
    f32 k;

    l->time++;
    if (l->time >= l->len) {
        if (out != NULL) {
            out[0] = l->tgt[0];
            out[1] = l->tgt[1];
            out[2] = l->tgt[2];
            out[3] = l->tgt[3];
        }
        l->cur[0] = l->tgt[0];
        l->cur[1] = l->tgt[1];
        l->cur[2] = l->tgt[2];
        l->cur[3] = l->tgt[3];
        l->f10 = l->f11;
        l->time = 0;
        l->len = 0;
        if (outb != NULL) {
            *outb = l->f11;
        }
        return 1;
    }
    if (linear) {
        /* a ternary, not if/else: if/else gets 2 padding nops after div.s */
        t = (l->len == 0) ? 0.0f : (f32)l->time / (f32)l->len;
    } else if (l->len == 0) {
        t = 0.0f;
    } else {
        k = 0.3f * l->len;
        if (l->time < (u8)k) {
            t = (LERP_K * l->time) / k;
        } else {
            t = LERP_K + ((1.0f - LERP_K) * (l->time - k)) / (l->len - k);
        }
    }
    if (out != NULL) {
        out[0] = l->cur[0] + scale * (t * (l->tgt[0] - l->cur[0]));
        out[1] = l->cur[1] + scale * (t * (l->tgt[1] - l->cur[1]));
        if (l->cur[2] != -1 && l->tgt[2] != -1) {
            out[2] = l->cur[2] + scale * (t * (l->tgt[2] - l->cur[2]));
        } else {
            out[2] = -1;
        }
        if (l->cur[3] != -1 && l->tgt[3] != -1) {
            out[3] = l->cur[3] + scale * (t * (l->tgt[3] - l->cur[3]));
        } else {
            out[3] = -1;
        }
    }
    if (outb != NULL) {
        *outb = l->f10 + t * (l->f11 - l->f10);
    }
    return 0;
}
