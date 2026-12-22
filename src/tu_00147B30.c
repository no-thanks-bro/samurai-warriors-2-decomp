/* tu_00147B30: 0x147B30-0x14FF00 (65 functions). Group A written in staging (batch 136),
   merged in batch 135.
   The model module (model.h's Model / ModelInst / ModelInst2 / MdlObj20 / the 0xA0 resource
   object): clear / set-up / release of the objects, the GS packets of a model (DMA ref tags
   into the scratchpad packet at SPR 0x158, double-buffered by the frame index SPR 0x150), the
   bone records (0x70: two vectors and the matrix built from them by VU0 micro 0x50) and the
   key streams that animate them (one word per channel: bone index, channel, key width and
   count; keys are (time, a, b, c, d) cubic segments).
   The types are this file's own views (prefix T147), with every member the group-A functions
   touch; the old file's Ent70 / Own148 / Def148 / Obj14F are T147Bone / T147Inst2 /
   T147Mdl / T147Inst here.
   Functions tagged "//@ name 0xADDR"; the others are INCLUDE_ASM lines. */

#include "common.h"
#include "types.h"          /* func_00118950 (fill), func_00118BC0 (clear) */
#include "macros.h"         /* SPR */
#include "linkdata.h"       /* func_00102D00 / func_00102D80 (alloc), func_00102E90 (free) */
#include "vu0.h"

/* ---- types ---- */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;

/* the two matrix buffers of a bone (0x10; ModelInst2.f1F8[]), indexed by the frame SPR 0x150 */
typedef struct {
    Mat *m[2];          /* 0x00 */
    u8 f8;              /* 0x08 1 = m is up to date */
    u8 pad09[7];
} T147MatP;

/* a bone (0x70; src's Ent70) */
typedef struct T147Bone {
    Vec v00;            /* 0x00 rotation (w = 1) */
    Vec v10;            /* 0x10 translation (w = 0) */
    Mat m20;            /* 0x20 the matrix made from v10 / v00 (VU0 micro 0x50) */
    struct T147Bone *f60;   /* 0x60 the parent bone (NULL for the root) */
    T147MatP *f64;      /* 0x64 */
    u8 f68;             /* 0x68 1 = m20 must be rebuilt */
    u8 f69;             /* 0x69 index */
    u8 pad6A[6];
} T147Bone;

/* a bone's rest pose in the model file (0x24; src's Src24) */
typedef struct {
    f32 f0, f4, f8;     /* 0x00 translation */
    u8 padC[0xC];
    f32 f18, f1C, f20;  /* 0x18 rotation */
} T147Src;

/* a key stream (the file of an animation): f4 channels from `keys` on */
typedef struct {
    u32 f0;             /* 0x00 */
    u32 f4;             /* 0x04 number of channels */
    int f8;             /* 0x08 length */
    u32 keys[1];        /* 0x0C */
} T147KeyHdr;

/* model.h MdlObj20 (0x20): an animation */
typedef struct {
    T147KeyHdr *f0;     /* 0x00 */
    u8 pad04[0xC];
    Vec f10;            /* 0x10 bone 0's rotation at time 0, w = 1 */
} T147Anm;

/* tu_00161620's camera key set (0x20) */
typedef struct {
    f32 f0, f4, f8, fC, f10, f14, f18, f1C;
} T147Cam;

/* a primitive of a model (0x10; Model.fC[]) */
typedef struct {
    u32 f0;             /* 0x00 */
    u32 f4;             /* 0x04 qword count of the data (0 = none) */
    u32 *f8;            /* 0x08 the data */
    u64 *fC;            /* 0x0C its GIF tag template (D_00362D30 / D_00362D50) */
} T147Prim;

/* a qword of the model file */
typedef struct {
    u32 w[4];
} T147Qw;

/* the model file's header */
typedef struct {
    u32 f0;             /* 0x00 */
    u32 f4;             /* 0x04 offset of the bone table (low two bits: flags) */
    u32 f8;             /* 0x08 offset of the primitive table */
    int fC;             /* 0x0C 1 = relocated */
} T147File;

/* a hanging bone of group 1 (0x20) */
typedef struct {
    Vec tip;            /* 0x00 its tip in the parent bone's space */
    f32 f10;            /* 0x10 length */
    f32 f14;            /* 0x14 distance to keep from the body */
    f32 f18;            /* 0x18 length along the pose's direction */
    f32 f1C;            /* 0x1C drop */
} T147Hang;

/* ModelManager.c MdlParam (0xA0) as read here */
typedef struct {
    T147Hang hang[4];   /* 0x00 */
    u8 pad80[0xC];
    s8 f8C[4];          /* 0x8C side of the body a hanging bone is on (5 and up: free) */
    u8 f90, f91, f92, f93, f94, f95;    /* 0x90 bone groups */
    u8 f96, f97, f98;
    u8 f99;             /* 0x99 */
    u8 pad9A[6];
} T147Par;

/* model.h Model (0x30; src's Def148) */
typedef struct {
    u64 tex;            /* 0x00 texture handle (TEX0) */
    T147File *f8;       /* 0x08 the loaded file */
    T147Prim *fC;       /* 0x0C f14 primitives */
    u32 f10;            /* 0x10 */
    u32 f14;            /* 0x14 */
    T147Src *f18;       /* 0x18 rest poses */
    u32 *f1C;           /* 0x1C */
    T147Par *f20;       /* 0x20 */
    u16 f24;            /* 0x24 number of bones */
    u16 f26;            /* 0x26 */
    u8 f28, f29;        /* 0x28 bone group 0 (first, count) */
    u8 f2A, f2B;        /* 0x2A bone group 1 */
    u8 f2C, f2D;        /* 0x2C bone group 2 */
    u8 f2E;
    u8 f2F;             /* 0x2F */
} T147Mdl;

/* the 0x10 object at ModelInst2 + 0x210 */
typedef struct {
    Vec a;
    Vec b;
} T147Pair;
typedef struct {
    f32 f0;             /* 0x00 time */
    f32 f4;             /* 0x04 length of the blend */
    T147Pair *f8;       /* 0x08 fC records */
    u8 fC;              /* 0x0C */
    u8 fD;
    u8 fE;
    u8 fF;              /* 0x0F 1 = f8 from the event heap */
} T147Buf;

/* ModelInst's packet block (0x90) */
typedef struct {
    u32 vif[4];         /* 0x00 FLUSH, 0, 0, DIRECT 2 */
    u64 tag[2];         /* 0x10 GIF tag */
    u64 tex[2];         /* 0x20 TEX0_1 */
    u32 unp[4];         /* 0x30 0, 0, 0, UNPACK */
    int f40[4];         /* 0x40 0, CBP, f165 * 4, f164 */
    Mat m;              /* 0x50 */
} T147Pk1;

/* model.h ModelInst (0x170; src's Obj14F) */
typedef struct {
    T147Pk1 blk[2];     /* 0x000 one per frame */
    Mat m120;           /* 0x120 */
    T147Mdl *f160;      /* 0x160 */
    u8 f164;            /* 0x164 */
    u8 f165;            /* 0x165 */
    u8 f166;
    u8 f167;
    s8 used : 1;        /* 0x168 */
    u8 pad169[7];
} T147Inst;

/* ModelInst2's packet block (0xD0) */
typedef struct {
    u32 vif[4];         /* 0x00 */
    u64 tag[2];         /* 0x10 */
    u64 tex[2];         /* 0x20 */
    u32 unp[4];         /* 0x30 */
    Mat l0;             /* 0x40 light directions */
    Mat l1;             /* 0x80 light colours */
    u32 fC0[4];         /* 0xC0 0, 0, number of bones, alpha */
} T147Pk2;

/* model.h ModelInst2 (0x220; src's Own148) */
typedef struct T147Inst2 {
    T147Pk2 blk[2];     /* 0x000 */
    Mat m1A0;           /* 0x1A0 */
    void *f1E0[2];      /* 0x1E0 the two matrix buffers */
    T147Mdl *f1E8;      /* 0x1E8 */
    T147Mdl *f1EC;      /* 0x1EC the second model */
    T147Bone *f1F0;     /* 0x1F0 the bones */
    T147Bone *f1F4;     /* 0x1F4 the second model's bones */
    T147MatP *f1F8;     /* 0x1F8 */
    struct T147Inst2 *f1FC;     /* 0x1FC the model it hangs on */
    u8 f200;            /* 0x200 number of bones */
    u8 f201;            /* 0x201 the bone of f1FC it hangs on */
    u8 f202;            /* 0x202 pool index */
    u8 f203;            /* 0x203 */
    u32 f204;           /* 0x204 frames since the last set-up (-1 = stays) */
    T147Bone *f208;     /* 0x208 the bones in use */
    s8 used : 1;        /* 0x20C bit 0 */
    s8 b1 : 1;          /*       bit 1: the second model is in use */
    s8 b2 : 1;          /*       bit 2 */
    s8 b3 : 1;          /*       bit 3 */
    u8 pad20D[3];
    T147Buf f210;       /* 0x210 */
} T147Inst2;

/* the 0xA0 resource object (model.h: func_001480D0 / func_001480E0) */
typedef struct {
    void *f00;          /* 0x00 the file */
    u32 f04;            /* 0x04 the image */
    u16 f08;            /* 0x08 its qword count */
    u16 f0A;            /* 0x0A number of palettes */
    s16 f0C, f0E;       /* 0x0C width, height */
    u32 f10[16];        /* 0x10 the palettes */
    u32 f50[16];        /* 0x50 their qword counts */
    u64 tex;            /* 0x90 */
    u8 f98, f99;
    u8 pad9A[6];
} T147Res;

/* ModelManager.c MdlObj10 (0x10) */
typedef struct {
    u8 f0[0xC];
    u32 fC;             /* 0x0C */
    u16 f10, f12, f14;  /* 0x10 */
    u8 pad16[6];
    u8 f1C, f1D, f1E;   /* 0x1C */
} T147O10Hdr;
typedef struct {
    void *f0;           /* 0x00 the file */
    T147O10Hdr *f4;     /* 0x04 its header */
    u8 *f8;             /* 0x08 the data (3-byte entries) */
    u32 fC;
} T147O10;

/* a vector copied from its .data template by the row and by members (guide, "Template double
   copy": the array first) */
typedef struct {
    f32 x, y, z, w;
} T147V4;
typedef union {
    f32 a[4];
    Vec q;
    T147V4 s;
} T147VU;

/* ---- externs ---- */

extern u64 D_00362D30[4];   /* .data GIF tag templates of a primitive (0x20 each) */
extern u64 D_00362D50[4];
extern T147VU D_00362D70;   /* .data: a model's front, (0, 0, 1, 0) */

u8 *func_00217780(u32 size);                        /* ev_config.c: allocate from the event heap */
void func_001434E8(void *d, void *s, void *a, void *b);         /* libvu0_00142E30 (gcc) */
void func_00143948(void *d, void *s);                          /* gcclib_00143718 (gcc): copy x, y, z */
void func_001435A8(void *d, void *s, void *a, void *b, void *c); /* libvu0_00142E30 (gcc) */

/* this unit, defined below */
static void func_00147B30(T147Bone *b);
static void func_00147B50(T147MatP *m);
void func_00147B70(T147Anm *a);
void func_001480D0(T147Res *o);
void func_00148340(T147Res *o, int k);
void func_00148500(T147Mdl *m);
static void func_00148520(T147Mdl *m);
void func_00148830(T147Mdl *m);
void func_001488B0(T147Mdl *m);
static void func_00148970(T147Buf *o);
static void func_00148990(T147Buf *o, int n, int heap);
static void func_00148A30(T147Buf *o);
void func_00148A70(T147Inst2 *p);
static void func_00148AD0(T147Inst2 *p);
static void func_00148B60(T147Inst2 *p, T147Mdl *m, T147Mdl *m2);
static void func_00149580(T147Inst2 *p);
static void func_00149B00(T147Inst2 *p, int flag, int k);             /* flag: used as a byte */
void func_0014DA90(T147Inst2 *p);
void func_0014DBB0(T147Inst2 *p, T147Anm *a, u32 lo, u32 hi, f32 t);
/* the key streams of bone group k at time x, blended (u, v0 / v1, w0 / w1) */
void func_0014DDB0(T147Inst2 *p, T147Anm *a, int k, int flag, f32 x, f32 u, f32 v0, f32 v1,
                   f32 w0, f32 w1);
static void func_0014EAC0(T147Inst2 *p, Mat *root, Mat *rot, int k);
void func_0014F4B0(T147Inst2 *p, u8 alpha);
void func_0014FC20(T147Inst *p);

/* ---- helpers ---- */

#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)

/* a DMA tag: both words are evaluated before the stores */
static inline void t147_dma(u32 a, u32 b) {
    u32 *p = PKT_SP;
    p[0] = a;
    p[1] = b;
    PKT_SP = p + 2;
}

/* a DMA ref tag to n quadwords at b */
static inline void t147_ref(u32 n, u32 b) {
    u32 *p = PKT_SP;
    p[0] = n | 0x30000000;
    p[1] = b;
    PKT_SP = p + 2;
}

/* TEX0's CBP field moved to bit 5 (the qword address of the palette) */
#define T147_CBP(tex) ((int)(((tex) >> 32) & 0x7FFE0))

/* the model a ModelInst2 shows */
#define T147_MDL(p) ((p)->b1 ? (p)->f1EC : (p)->f1E8)

/* GS register values (Sony libgraph's macros) */
#define T147_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u64)(sbp) | ((u64)(sbw) << 16) | ((u64)(spsm) << 24) | ((u64)(dbp) << 32) | \
     ((u64)(dbw) << 48) | ((u64)(dpsm) << 56))
#define T147_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u64)(tbp) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) | \
     ((u64)(th) << 30) | ((u64)(tcc) << 34) | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | \
     ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | ((u64)(csa) << 56) | ((u64)(cld) << 61))

/* |x| (abs.s; the angle wrap is vu0.h's wrap_h) */
static inline f32 t147_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* this frame's block of a ModelInst2 (alpha, texture, bone count), the VIF codes around its
   bone matrices (a second UNPACK after 64 bones), and the DMA refs to both */
static inline void t147_head(T147Inst2 *p, u8 alpha) {
    T147Pk2 *b = &p->blk[SPR(int, 0x150)];
    T147Mdl *m = T147_MDL(p);
    u32 *w;
    u32 n;
    u32 cnt;
    u32 addr;
    u32 *q;             /* declared after cnt: q gets the lower register */
    b->fC0[3] = alpha;
    addr = 0x14;
    b->tex[0] = m->tex;
    b->fC0[2] = m->f24;
    w = p->f1E0[SPR(int, 0x150)];
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    q = &w[3];
    n = m->f24 * 4;
    cnt = n + 1;
    if (n > 0x100) {
        *q = SCE_VIF1_SET_UNPACK(0x14, 0, 0x0C, 0);
        addr += 0x100;
        cnt++;
        q[0x401] = 0;
        q[0x402] = 0;
        q[0x403] = 0;
        q += 0x404;
    }
    *q = SCE_VIF1_SET_UNPACK(addr, (u8)n, 0x0C, 0);
    t147_ref(0xD, (u32)b);
    PKT32(0);
    PKT32(0);
    t147_ref(cnt, (u32)p->f1E0[SPR(int, 0x150)]);
    PKT32(0);
    PKT32(0);
}

/* ---- functions ---- */

//@ func_00147B30 0x147b30
static void func_00147B30(T147Bone *b) {
    func_00118950(b, 0x70, 0);
}

//@ func_00147B50 0x147b50
static void func_00147B50(T147MatP *m) {
    func_00118950(m, 0x10, 0);
}

//@ func_00147B70 0x147b70
void func_00147B70(T147Anm *a) {
    func_00118950(a, 0x20, 0);
}

/* what a key moves: v10.x / y / z, then v00.x / y / z */
typedef enum { T147_TY0, T147_TY1, T147_TY2, T147_TY3, T147_TY4, T147_TY5 } T147Ty;

/* the bones lo..hi of a key stream at time t */
static inline void t147_keys(T147Bone *b, T147KeyHdr *h, u32 lo, u32 hi, f32 t) {
    u32 *k;
    u32 i;
    u32 type;
    u32 w;
    u32 idx;
    u32 n;
    u32 cnt;
    f32 *q;
    T147Ty ty;
    k = h->keys;
    for (i = 0; i < h->f4; i++) {
        w = *k;
        idx = w & 0xFF;
        n = (w >> 13) & 7;
        cnt = (w >> 18) & 0x3FFF;
        q = (f32 *)(k + 1);
        if (lo <= idx && idx <= hi) {
            f32 v;
            T147Bone *e;
            type = (w >> 8) & 0x1F;
            if (n == 0) {
                v = 0.0f;
            } else if (n == 1) {
                v = q[0];
            } else {
                int j;
                f32 prev = 0.0f;
                f32 *s;
                f32 u, u2;
                for (j = 0; q[j] <= t; j += n) {
                    prev = q[j];
                }
                s = &q[j];
                u = (t - prev) / (s[0] - prev);
                u2 = u * u;
                v = s[4] + (s[1] * (u * u2) + s[2] * u2 + u * s[3]);
            }
            e = &b[idx];
            e->f68 = 1;
            ty = type;
            switch (ty) {
            case 0: e->v10.x = v; break;
            case 1: e->v10.y = v; break;
            case 2: e->v10.z = v; break;
            case 3: e->v00.x = v; break;
            case 4: e->v00.y = v; break;
            case 5: e->v00.z = v; break;
            }
        }
        k = (u32 *)q + n * cnt;
    }
}
/* Sets an animation up from its key stream h: bone 0's position at time 0 goes to f10 */
//@ func_00147B90 0x147b90
void func_00147B90(T147KeyHdr *h, T147Anm *a) {
    T147Bone b[1];
    a->f0 = h;
    t147_keys(b, h, 0, 0, 0.0f);
    vu0CopyVector(&a->f10, &b[0].v00);
    a->f10.w = 1.0f;
}

//@ func_00147D30 0x147d30
void func_00147D30(T147Anm *a) {
    func_00102E90(a->f0);
    a->f0 = NULL;
    func_00147B70(a);
}

//@ func_00147D70 0x147d70
void func_00147D70(T147KeyHdr *h, T147Anm *a) {
    a->f0 = h;
}

/* the camera keys of an animation at time t */
//@ func_00147D80 0x147d80
void func_00147D80(T147Anm *a, T147Cam *c, f32 t) {
    T147KeyHdr *h = a->f0;
    u32 *p = h->keys;
    u32 i;
    u32 w;
    f32 *q;
    u32 n;
    u32 type;
    u32 cnt;
    f32 v;
    if ((f32)h->f8 <= t) {
        return;
    }
    func_00118950(c, 0x20, 0);
    for (i = 0; i < h->f4; i++) {
        w = *p;
        type = (w >> 8) & 0x1F;
        n = (w >> 13) & 7;
        q = (f32 *)(p + 1);
        cnt = (w >> 18) & 0x3FFF;
        if (n == 0) {
            v = 0.0f;
        } else if (n == 1) {
            v = q[0];
        } else {
            int j;
            f32 prev = 0.0f;
            f32 *s;
            f32 u, u2;
            for (j = 0; q[j] <= t; j += n) {
                prev = q[j];
            }
            s = &q[j];
            u = (t - prev) / (s[0] - prev);
            u2 = u * u;
            v = s[4] + (s[1] * (u * u2) + s[2] * u2 + u * s[3]);
        }
        switch (type) {
        case 9: c->f0 = v; break;
        case 10: c->f4 = v; break;
        case 11: c->f8 = v; break;
        case 12: c->fC = v; break;
        case 13: c->f10 = v; break;
        case 14: c->f14 = v; break;
        case 15: c->f18 = 0.5f * v; break;
        case 16: c->f1C = v; break;
        }
        p = (u32 *)q + n * cnt;
    }
}

//@ func_00147F60 0x147f60
void func_00147F60(T147O10 *o) {
    func_00118BC0(o, 0x10);
}

//@ func_00147F80 0x147f80
void func_00147F80(void *file, T147O10 *o) {
    o->f0 = file;
    o->f4 = file;
    o->f8 = (u8 *)o->f0 + 0x20;
}

//@ func_00147FA0 0x147fa0
u32 func_00147FA0(T147O10 *o) {
    return o->f4->fC;
}

//@ func_00147FB0 0x147fb0
int func_00147FB0(T147O10 *o, int k) {
    int r;
    switch (k) {
    case 0: r = o->f4->f10; break;
    case 1: r = o->f4->f12; break;
    case 2: r = o->f4->f14; break;
    }
    return r;
}

//@ func_00148000 0x148000
u8 *func_00148000(T147O10 *o, int k) {
    u8 *r = NULL;
    switch (k) {
    case 0: r = o->f8; break;
    case 1: r = o->f8 + o->f4->f10 * 3; break;
    case 2: r = o->f8 + (o->f4->f10 + o->f4->f12) * 3; break;
    }
    return r;
}

//@ func_00148080 0x148080
int func_00148080(T147O10 *o, int k) {
    int r;
    switch (k) {
    case 0: r = o->f4->f1C; break;
    case 1: r = o->f4->f1D; break;
    case 2: r = o->f4->f1E; break;
    }
    return r;
}

//@ func_001480D0 0x1480d0
void func_001480D0(T147Res *o) {
    o->f00 = NULL;
    o->f04 = 0;
}

/* buffer width in 64-pixel units (the s16 parameter re-narrows the width at its second use) */
static inline int t147_tbw(s16 w) { return (w + 63) / 64; }
/* log2 of a power-of-two size (TEX0's TW / TH) */
static inline int t147_log2(u32 n) {
    u32 v = n - 1;
    int k = 0;
    while (v != 0) {
        v >>= 1;
        k++;
    }
    return k;
}

/* set a resource object up from a loaded image file: the image's and each palette's BITBLTBUF
   in their GIF packets, and TEX0 (returned) */
//@ func_001480E0 0x1480e0
u64 func_001480E0(u32 *file, T147Res *o, u32 vram, u32 cbp) {
    u32 n;
    int i;
    int tw;
    int th;
    u64 *q;
    o->f00 = file;
    o->f0C = file[1];
    o->f0E = file[2];
    o->f08 = file[3];
    o->f0A = file[4];
    o->f98 = file[5];
    o->f99 = file[6];
    q = (u64 *)((o->f04 = (u32)o->f00 + 0x20) + 0x30);
    n = file[7];
    *q = T147_BITBLTBUF(0, 0, 0, vram, t147_tbw(o->f0C), 0x13);
    for (i = 0; i < o->f0A; i++) {
        o->f50[i] = n;
        o->f10[i] = o->f04 + (o->f08 + n * i) * 16;
        *(u64 *)(o->f10[i] + 0x20) = T147_BITBLTBUF(0, 0, 0, cbp, 1, 0);
    }
    for (; i < 16; i++) {
        o->f10[i] = 0;
        o->f50[i] = 0;
    }
    tw = t147_log2(o->f0C);
    th = t147_log2(o->f0E);
    o->tex = T147_TEX0(vram, t147_tbw(o->f0C), 0x13, tw, th, 1, 0, cbp, 0, 0, 0, 2);
    return o->tex;
}

//@ func_001482F0 0x1482f0
void func_001482F0(T147Res *o) {
    func_00102E90(o->f00);
    func_001480D0(o);
}

//@ func_00148320 0x148320
void func_00148320(T147Res *o) {
    func_00148340(o, 0);
}

/* the texture of a resource object with palette k: two DMA refs, then TEXFLUSH */
//@ func_00148340 0x148340
void func_00148340(T147Res *o, int k) {
    u64 *q;
    t147_dma(o->f50[0] | 0x30000000, o->f10[k]);
    PKT32(0);
    PKT32(0);
    t147_dma(o->f08 | 0x30000000, o->f04);
    PKT32(0);
    PKT32(0);
    t147_dma(0x10000002, 0);
    PKT32(0);
    PKT32(0x50000002);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008001;
    q[1] = 0xE;
    q[2] = 0;
    q[3] = 0x3F;
    SPR(u64 *, 0x158) = q + 4;
}

/* the palette k of a resource object only */
//@ func_00148440 0x148440
void func_00148440(T147Res *o, int k) {
    u64 *q;
    t147_dma(o->f50[0] | 0x30000000, o->f10[k]);
    PKT32(0);
    PKT32(0);
    t147_dma(0x10000002, 0);
    PKT32(0);
    PKT32(0x50000002);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008001;
    q[1] = 0xE;
    q[2] = 0;
    q[3] = 0x3F;
    SPR(u64 *, 0x158) = q + 4;
}

//@ func_00148500 0x148500
void func_00148500(T147Mdl *m) {
    func_00118950(m, 0x30, 0);
}

/* relocate the model file's primitive table and add the palette address to every image */
//@ func_00148520 0x148520
static void func_00148520(T147Mdl *m) {
    T147File *h;
    T147Prim *r;
    u32 *q;
        T147Qw *s;
        u32 i;
        int v;
        int n;
    h = m->f8;
    h->f4 += (u32)h;
    s = (T147Qw *)(h->f8 + (u32)h);
    h->f8 = (u32)s;
    m->f14 = s->w[0];
    r = m->fC = func_00102D80(16, m->f14 << 4);
    s++;
    for (i = 0; i < m->f14; i++, r++) {
        r->f0 = s->w[0];
        r->f4 = s->w[1];
        r->f8 = (u32 *)(s + 1);
        s += s->w[2];
        if (r->f4) {
            q = r->f8;
            v = 0;
            do {
                n = (q[0] >> 16) & 0xFF;
                                q[10] += T147_CBP(m->tex);
                                n = n * 4 + 2;
                                q += n;
                                v += n;
            } while ((u32)((v + 3) / 4) < r->f4);
        }
    }
    for (i = 0, r = m->fC; i < m->f14; i++, r++) {
        if (r->f4) {
            if (((r->f8[14] >> 15) & 7) == 4) {
                r->fC = D_00362D30;
            } else {
                r->fC = D_00362D50;
            }
        }
    }
}

//@ func_001486C0 0x1486c0
void func_001486C0(T147File *file, T147Mdl *m, u64 tex) {
    T147File *h;
    u32 *b;
    m->f8 = file;
    m->tex = tex;
    h = m->f8;
    b = (u32 *)((u8 *)h + (h->f4 & ~3));
    m->f24 = *b >> 16;
    m->f26 = *b;
    m->f1C = ++b;
    b += m->f26;
    b += m->f26;
    m->f18 = (T147Src *)b;
    func_00148520(m);
    h->fC = 1;
}

//@ func_00148740 0x148740
void func_00148740(T147Mdl *m) {
    func_00102E90(m->fC);
    m->fC = NULL;
    func_00102E90(m->f8);
    m->f8 = NULL;
    func_00148500(m);
}

//@ func_00148780 0x148780
void func_00148780(T147Mdl *m) {
    func_00102E90(m->fC);
    m->fC = NULL;
    func_00148500(m);
}

//@ func_001487C0 0x1487c0
void func_001487C0(T147Mdl *m, int a, int b, int c, int d, int e, int f) {
    m->f28 = a;
    m->f29 = b;
    m->f2A = c;
    m->f2B = d;
    m->f2C = e;
    m->f2D = f;
    m->f2F = 100;
}

//@ func_001487F0 0x1487f0
void func_001487F0(T147Mdl *m, T147Par *q) {
    m->f20 = q;
    m->f28 = q->f90;
    m->f29 = q->f91;
    m->f2A = q->f92;
    m->f2B = q->f93;
    m->f2C = q->f94;
    m->f2D = q->f95;
    m->f2F = q->f99;
}

/* the model's primitives as DMA refs */
//@ func_00148830 0x148830
void func_00148830(T147Mdl *m) {
    u32 i;
    T147Prim *r = m->fC;
    for (i = 0; i < m->f14; i++, r++) {
        if (r->f4) {
            t147_dma(r->f4 | 0x30000000, (u32)r->f8);
            PKT32(0);
            PKT32(0);
        }
    }
}

/* the same, each with its GIF tag template first */
//@ func_001488B0 0x1488b0
void func_001488B0(T147Mdl *m) {
    u32 i;
    T147Prim *r = m->fC;
    for (i = 0; i < m->f14; i++, r++) {
        if (r->f4) {
            t147_dma(0x30000002, (u32)r->fC);
            PKT32(0);
            PKT32(0);
            t147_dma(r->f4 | 0x30000000, (u32)r->f8);
            PKT32(0);
            PKT32(0);
        }
    }
}

//@ func_00148970 0x148970
static void func_00148970(T147Buf *o) {
    func_00118950(o, 0x10, 0);
}

//@ func_00148990 0x148990
static void func_00148990(T147Buf *o, int n, int heap) {
    T147Pair *e;
    int i;
    o->fC = n;
    if (heap) {
        o->f8 = (T147Pair *)func_00217780(n << 5);
        o->fF = 1;
    } else {
        o->f8 = func_00102D00(n << 5);
        o->fF = 0;
    }
    for (i = 0, e = o->f8; i < o->fC; i++, e++) {
        e->b.x = 0.0f;
        e->b.y = 0.0f;
        e->b.z = 0.0f;
        e->b.w = 1.0f;
        e->a.x = 0.0f;
        e->a.y = 0.0f;
        e->a.z = 0.0f;
        e->a.w = 0.0f;
    }
}

//@ func_00148A30 0x148a30
static void func_00148A30(T147Buf *o) {
    func_00102E90(o->f8);
    func_00118950(o, 0x10, 0);
}

//@ func_00148A70 0x148a70
void func_00148A70(T147Inst2 *p) {
    func_00148970(&p->f210);
    func_00118950(p, 0x220, 0);
    vu0UnitMatrix(&p->m1A0);
}

//@ func_00148AD0 0x148ad0
static void func_00148AD0(T147Inst2 *p) {
    T147Pk2 *b = p->blk;
    int i;
    for (i = 0; i < 2; i++, b++) {
        b->vif[0] = 0x11000000;
        b->vif[1] = 0;
        b->vif[2] = 0;
        b->vif[3] = 0x50000002;
        b->tag[0] = 0x1000000000008001;
        b->tag[1] = 0xE;
        b->tex[0] = 0;
        b->tex[1] = 6;
        b->unp[0] = 0;
        b->unp[1] = 0;
        b->unp[2] = 0;
        b->unp[3] = 0x6C09000B;
        b->fC0[0] = 0;
        b->fC0[1] = 0;
        b->fC0[2] = 0;
        b->fC0[3] = 0x80;
    }
}

/* the bones of a ModelInst2 in the rest pose of m (and of m2 into the second bone set) */
//@ func_00148B60 0x148b60
static void func_00148B60(T147Inst2 *p, T147Mdl *m, T147Mdl *m2) {
    int i;
    T147Bone *e;
    T147Src *s;
    int *q;
    e = p->f1F0;
    s = m->f18;
    q = (int *)m->f1C;
    for (i = 0; i < m->f26; i++) {
        func_00147B30(e);
        e->v10.x = s->f0;
        e->v10.y = s->f4;
        e->v10.z = s->f8;
        e->v10.w = 0.0f;
        e->v00.x = s->f18;
        e->v00.y = s->f1C;
        e->v00.z = s->f20;
        e->v00.w = 1.0f;
        vu0Micro50(&e->m20, &e->v10, &e->v00);
        e->f69 = i;
        e->f60 = *q == -1 ? NULL : &p->f1F0[*q];
        e->f64 = &p->f1F8[i];
        e->f68 = 1;
        q++;
        s++;
        e++;
    }
    if (m2 != NULL && (e = p->f1F4) != NULL) {
        s = m2->f18;
        q = (int *)m2->f1C;
        for (i = 0; i < m2->f26; i++) {
            func_00147B30(e);
            e->v10.x = s->f0;
            e->v10.y = s->f4;
            e->v10.z = s->f8;
            e->v10.w = 0.0f;
            e->v00.x = s->f18;
            e->v00.y = s->f1C;
            e->v00.z = s->f20;
            e->v00.w = 1.0f;
            vu0Micro50(&e->m20, &e->v10, &e->v00);
            e->f69 = i;
            e->f60 = *q == -1 ? NULL : &p->f1F4[*q];
            e->f64 = &p->f1F8[i];
            e->f68 = 1;
            q++;
            s++;
            e++;
        }
    }
}

//@ func_00148DC0 0x148dc0
void func_00148DC0(T147Inst2 *a, T147Mdl *b) {
    int i;
    T147Bone *e = &a->f1F0[b->f2C];
    T147Src *s = &b->f18[b->f2C];
    for (i = 0; i < b->f2D; i++) {
        e->v10.x = s->f0;
        e->v10.y = s->f4;
        e->v10.z = s->f8;
        e->v10.w = 0.0f;
        e->v00.x = s->f18;
        e->v00.y = s->f1C;
        e->v00.z = s->f20;
        e->v00.w = 1.0f;
        vu0Micro50(&e->m20, &e->v10, &e->v00);
        e->f68 = 1;
        s++;
        e++;
    }
}

//@ func_00148E80 0x148e80
void func_00148E80(T147Inst2 *p, u32 n) {
    u32 i;
    T147Bone *e = p->f1F0;
    for (i = 0; i < n; i++, e++) {
        func_00147B30(e);
        vu0UnitMatrix(&e->m20);
        e->f69 = i;
        e->f60 = 0;
        e->f64 = &p->f1F8[i];
        e->f68 = 1;
    }
}

/* bones a..b of a ModelInst2 back to the rest rotation of its model (w = 1). The second loop,
   run when there is a second model with bones, copies the same first-model rotations into
   the same first bone set again (f1E8 / f1F0, not f1EC / f1F4 - so in the original). */
//@ func_00148F30 0x148f30
void func_00148F30(T147Inst2 *p, int a, int b) {
    int i;
    for (i = a; i <= b; i++) {
        T147Bone *e = &p->f1F0[i];
        T147Src *s = &p->f1E8->f18[i];
        e->v00.x = s->f18;
        e->v00.y = s->f1C;
        e->v00.z = s->f20;
        e->v00.w = 1.0f;
    }
    if (p->f1EC && p->f1F4) {
        for (i = a; i <= b; i++) {
            T147Bone *e = &p->f1F0[i];
            T147Src *s = &p->f1E8->f18[i];
            e->v00.x = s->f18;
            e->v00.y = s->f1C;
            e->v00.z = s->f20;
            e->v00.w = 1.0f;
        }
    }
}

//@ func_00149580 0x149580
static void func_00149580(T147Inst2 *p) {
    T147MatP *m = p->f1F8;
    Mat *a = (Mat *)((u8 *)p->f1E0[0] + 0x10);
    Mat *b = (Mat *)((u8 *)p->f1E0[1] + 0x10);
    int i;
    for (i = 0; i < p->f200; i++) {
        if (i == 0x40) {
            a = (Mat *)((u8 *)a + 0x10);
            b = (Mat *)((u8 *)b + 0x10);
        }
        func_00147B50(m);
        vu0UnitMatrix(a);
        vu0UnitMatrix(b);
        m->m[0] = a;
        m->m[1] = b;
        a++;
        b++;
        m++;
    }
}

//@ func_00149670 0x149670
void func_00149670(T147Inst2 *p, T147Mdl *m, u8 n, int k) {
    int i;
    p->f1E8 = m;
    p->f1EC = NULL;
    p->f200 = n;
    func_00148AD0(p);
    p->f1F8 = func_00102D80(16, p->f200 << 4);
    p->f1F0 = func_00102D80(16, p->f200 * 0x70);
    p->f1F4 = NULL;
    for (i = 0; i < 2; i++) {
        p->f1E0[i] = func_00102D80(16, (p->f200 << 6) + 0x20);
        func_00118950(p->f1E0[i], (p->f200 << 6) + 0x20, 0);
    }
    func_00149580(p);
    if (m) {
        func_00148B60(p, m, NULL);
    }
    p->f203 = 0;
    func_00148990(&p->f210, k, 0);
    p->f204 = 0;
}

//@ func_00149780 0x149780
void func_00149780(T147Inst2 *p, T147Mdl *m, T147Mdl *m2, u8 n, int n2, int k) {
    int i;
    p->f1E8 = m;
    p->f1EC = m2;
    p->f200 = n;
    func_00148AD0(p);
    p->f1F8 = func_00102D80(16, p->f200 << 4);
    p->f1F0 = func_00102D80(16, p->f200 * 0x70);
    if (n2) {
        p->f1F4 = func_00102D80(16, n2 * 0x70);
    } else {
        p->f1F4 = NULL;
    }
    for (i = 0; i < 2; i++) {
        p->f1E0[i] = func_00102D80(16, (p->f200 << 6) + 0x20);
        func_00118950(p->f1E0[i], (p->f200 << 6) + 0x20, 0);
    }
    func_00149580(p);
    if (m) {
        func_00148B60(p, m, m2);
    }
    p->f203 = 0;
    func_00148990(&p->f210, k, 0);
    p->f204 = 0;
}

//@ func_001498C0 0x1498c0
void func_001498C0(T147Inst2 *p) {
    int i;
    u8 k;
    func_00148A30(&p->f210);
    func_00102E90(p->f1F8);
    p->f1F8 = NULL;
    func_00102E90(p->f1F0);
    p->f1F0 = NULL;
    if (p->f1F4) {
        func_00102E90(p->f1F4);
        p->f1F4 = NULL;
    }
    for (i = 0; i < 2; i++) {
        func_00102E90(p->f1E0[i]);
        p->f1E0[i] = NULL;
    }
    k = p->f202;
    func_00148A70(p);
    p->f202 = k;
}

//@ func_00149960 0x149960
void func_00149960(T147Inst2 *p, f32 (*l0)[4], f32 (*l1)[4], f32 *l2) {
    int i;
    for (i = 0; i < 2; i++) {
        func_001434E8(&p->blk[i].l0, l0[0], l0[1], l0[2]);
        func_001435A8(&p->blk[i].l1, l1[0], l1[1], l1[2], l2);
    }
}

//@ func_001499F0 0x1499f0
void func_001499F0(T147Inst2 *p, T147Mdl *m, T147Mdl *m2) {
    int f = 0;
    T147Mdl *old = p->f1E8;
    T147Mdl *old2 = p->f1EC;
    p->f1E8 = m;
    p->f1EC = m2;
    if ((old2 != NULL && m2 == NULL) || (m2 != NULL && old2 == NULL)) {
        f = 1;
    }
    if (old == NULL) {
        f = 1;
    } else if (m->f26 != old->f26) {
        f = 1;
    }
    if (m != NULL) {
        if (m2 == NULL) {
            p->b1 = 0;
        }
        if (f) {
            func_00148B60(p, m, m2);
        } else if (m2 == NULL) {
            func_00148B60(p, m, m2);
        }
        p->f208 = p->f1F0;
    }
    p->f204 = 0;
    p->b3 = 0;
}

//@ func_00149AF0 0x149af0
void func_00149AF0(T147Inst2 *p) {
    p->f204 = 0;
}

/* the matrix of bone b for frame k, made with those of its parents that are not up to date yet;
   root is the matrix above the topmost bone */
static inline void t147_mtx(T147Bone *b, Mat *root, int k) {
    T147Bone *chain[40];
    int n;
    int cnt;
    for (n = 0; b != NULL; b = b->f60) {
        chain[n++] = b;
    }
    cnt = 0;
    for (n--; n >= 0; n--) {
        if (chain[n]->f64->f8 == 0) {
            break;
        }
        cnt++;
    }
    if (cnt == 0) {
        VU0_MULMATRIXUNROLLED(chain[n]->f64->m[k], root, &chain[n]->m20);
        chain[n]->f64->f8 = 1;
        n--;
    }
    for (; n >= 0; n--) {
        Mat *to = chain[n]->f64->m[k];
        Mat *up = chain[n + 1]->f64->m[k];
        Mat *own = &chain[n]->m20;
        VU0_MULMATRIXUNROLLED(to, up, own);
        chain[n]->f64->f8 = 1;
    }
}

/* The bone matrices of a ModelInst2 for frame k, below the root matrix: a copy of the matrix of
   bone f201 of the model it hangs on (f1FC), else m1A0 times the scratchpad matrix at
   0x70000080. flag 0: the bones a
   fixed list names, group 2 and group 1 (hanging: func_0014EAC0 after two frames, when b2 is
   set and the first model shows); 1: a shorter list; 2: none; else group 0.
   func_0014EAC0's rotation is the parent bone's matrix times the scratchpad one, or m1A0. */
//@ func_00149B00 0x149b00
static void func_00149B00(T147Inst2 *p, int flag, int k) {
    Mat root;
    Mat rot;
    Mat *up = NULL;
    s8 b1 = p->b1;
    T147Mdl *m = b1 ? p->f1EC : p->f1E8;
    T147Bone *bones;
    T147Bone *e;
    int i;
    e = p->f208;
    if (b1) {
        if (e != p->f1F4) {
            return;
        }
    } else {
        if (e != p->f1F0) {
            return;
        }
    }
    for (i = 0; i < m->f26; i++, e++) {
        e->f64->f8 = 0;
    }
    if (p->f1FC != NULL) {
        up = p->f1FC->f208[p->f201].f64->m[k];
        vu0CopyMatrix(&root, up);
    } else {
        vu0MulMatrix(&root, &p->m1A0, (void *)0x70000080);
    }
    bones = p->f208;
    if ((u8)flag == 0) {
        t147_mtx(&bones[6], &root, k);
        t147_mtx(&bones[7], &root, k);
        t147_mtx(&bones[20], &root, k);
        t147_mtx(&bones[21], &root, k);
        if (!p->b1) {
            t147_mtx(&bones[24], &root, k);
            t147_mtx(&bones[25], &root, k);
            t147_mtx(&bones[22], &root, k);
            t147_mtx(&bones[23], &root, k);
            if (m->f29 > 26) {
                t147_mtx(&bones[33], &root, k);
                t147_mtx(&bones[27], &root, k);
                t147_mtx(&bones[37], &root, k);
                t147_mtx(&bones[31], &root, k);
                t147_mtx(&bones[35], &root, k);
                t147_mtx(&bones[29], &root, k);
                t147_mtx(&bones[43], &root, k);
                t147_mtx(&bones[39], &root, k);
                t147_mtx(&bones[45], &root, k);
                t147_mtx(&bones[41], &root, k);
            }
        }
        t147_mtx(&bones[11], &root, k);
        if (m->f2D) {
            e = p->f208;
            e += m->f2C;
            for (i = 0; i < m->f2D; i++, e++) {
                t147_mtx(e, &root, k);
            }
        }
        if (m->f2B) {
            if (p->b2 && !p->b1 && p->f204 > 1) {
                if (up != NULL) {
                    vu0MulMatrix(&rot, up, (void *)0x70000080);
                    func_0014EAC0(p, &root, &rot, k);
                } else {
                    func_0014EAC0(p, &root, &p->m1A0, k);
                }
            } else {
                e = p->f208;
                e += m->f2A;
                for (i = 0; i < m->f2B; i++, e++) {
                    t147_mtx(e, &root, k);
                }
            }
        }
    } else if ((u8)flag == 1) {
        t147_mtx(&bones[8], &root, k);
        t147_mtx(&bones[10], &root, k);
        t147_mtx(&bones[11], &root, k);
        t147_mtx(&bones[9], &root, k);
        t147_mtx(&bones[14], &root, k);
        t147_mtx(&bones[17], &root, k);
        t147_mtx(&bones[1], &root, k);
        t147_mtx(&bones[2], &root, k);
    } else if ((u8)flag != 2) {
        e = &bones[m->f28];
        for (i = 0; i < m->f29; i++, e++) {
            t147_mtx(e, &root, k);
        }
    }
    if (p->f204 != -1) {
        p->f204++;
    }
}

//@ func_0014D760 0x14d760
void func_0014D760(T147Inst2 *p, int flag) {
    func_00149B00(p, flag, SPR(int, 0x150));
}

/* copy each bone matrix of the other frame into this frame's */
//@ func_0014D780 0x14d780
void func_0014D780(T147Inst2 *p) {
    int k = SPR(int, 0x150);
    int k1 = k ^ 1;
    T147Mdl *m = T147_MDL(p);
    T147Bone *e;
    int i;
    e = p->f208; e += m->f28;
    for (i = 0; i < m->f29; i++, e++) {
        Mat *d = e->f64->m[k]; Mat *s = e->f64->m[k1]; vu0CopyMatrix(d, s);
    }
    e = p->f208; e += m->f2C;
    for (i = 0; i < m->f2D; i++, e++) {
        Mat *d = e->f64->m[k]; Mat *s = e->f64->m[k1]; vu0CopyMatrix(d, s);
    }
    if (!p->b1) {
        e = p->f208; e += m->f2A;
        for (i = 0; i < m->f2B; i++, e++) {
            Mat *d = e->f64->m[k]; Mat *s = e->f64->m[k1]; vu0CopyMatrix(d, s);
        }
    }
}

//@ func_0014D930 0x14d930
void func_0014D930(T147Inst2 *p, int flag, int n) {
    int i;
        int k = SPR(int, 0x150);
        int b1 = p->b1;
        int b2 = p->b2;
    if (p->f1F4 == NULL) {
        p->b1 = 0;
        func_0014DA90(p);
        p->f204 = 0;
        func_00149B00(p, flag, k ^ 1);
        p->f204 = 0;
        func_00149B00(p, flag, k);
        p->b2 = 1;
        for (i = 0; i < n; i++) {
            k ^= 1;
            func_00149B00(p, flag, k);
        }
        p->b1 = b1;
        p->b2 = b2;
    }
}

/* rebuild the matrices of the bones that changed */
//@ func_0014DA90 0x14da90
void func_0014DA90(T147Inst2 *p) {
    T147Mdl *m = T147_MDL(p);
        T147Bone *e;
        int i;
    if (p->b1 && p->f1F4 != NULL) e = p->f1F4; else e = p->f1F0;
        p->f208 = e;
    for (i = 0; i < m->f29; i++, e++) {
        if (e->f68) {
            e->f68 = 0;
            vu0Micro50(&e->m20, &e->v10, &e->v00);
        }
    }
    e = p->f208; e += m->f2C;
    for (i = 0; i < m->f2D; i++, e++) {
        if (e->f68) {
            e->f68 = 0;
            vu0Micro50(&e->m20, &e->v10, &e->v00);
        }
    }
}

/* the bones in use: the second model's when it has some */
static inline T147Bone *t147_bonesx(T147Inst2 *p) {
    T147Bone *e;
    if (p->b1 && p->f1F4 != NULL) {
        e = p->f1F4;
    } else {
        e = p->f1F0;
    }
    return e;
}

/* The bones lo..hi of an animation at time t, each touched one marked (f68) */
//@ func_0014DBB0 0x14dbb0
void func_0014DBB0(T147Inst2 *p, T147Anm *a, u32 lo, u32 hi, f32 t) {
    T147KeyHdr *h;
    u32 *k;
    T147Bone *b;
    u32 i;
    u32 type;
    u32 w;
    u32 idx;
    u32 n;
    u32 cnt;
    f32 *q;
    T147Ty ty;
    if (a == NULL) {
        return;
    }
    b = t147_bonesx(p);    /* chosen twice, as the original's code does */
    b = t147_bonesx(p);
    h = a->f0;
    k = h->keys;
    for (i = 0; i < h->f4; i++) {
        w = *k;
        idx = w & 0xFF;
        n = (w >> 13) & 7;
        cnt = (w >> 18) & 0x3FFF;
        q = (f32 *)(k + 1);
        if (lo <= idx && !(hi < idx)) {
            f32 v;
            T147Bone *e;
            type = (w >> 8) & 0x1F;
            if (n == 0) {
                v = 0.0f;
            } else if (n == 1) {
                v = q[0];
            } else {
                int j;
                f32 prev = 0.0f;
                f32 *s;
                f32 u, u2;
                for (j = 0; q[j] <= t; j += n) {
                    prev = q[j];
                }
                s = &q[j];
                u = (t - prev) / (s[0] - prev);
                u2 = u * u;
                v = s[4] + (s[1] * (u * u2) + s[2] * u2 + u * s[3]);
            }
            e = &b[idx];
            e->f68 = 1;
            ty = type;
            switch (ty) {
            case 0: e->v10.x = v; break;
            case 1: e->v10.y = v; break;
            case 2: e->v10.z = v; break;
            case 3: e->v00.x = v; break;
            case 4: e->v00.y = v; break;
            case 5: e->v00.z = v; break;
            }
        }
        k = (u32 *)q + n * cnt;
    }
}

//@ func_0014DD70 0x14dd70
void func_0014DD70(T147Inst2 *p, T147Anm *a, f32 t) {
    func_0014DBB0(p, a, 0, T147_MDL(p)->f24, t);
}

/* an angle wrapped into -PI..PI */
static inline f32 t147_wrap(f32 a) {
    return 3.1415927f < a ? a - 6.2831855f : (-3.1415927f >= a ? 6.2831855f + a : a);
}

/* the value of a key stream q (n floats a key) at time t */
static inline f32 t147_key(f32 *q, u32 n, f32 t) {
    f32 v;
    if (n == 0) {
        v = 0.0f;
    } else if (n == 1) {
        v = q[0];
    } else {
        int j;
        f32 prev = 0.0f;
        f32 *s;
        f32 u, u2;
        for (j = 0; q[j] <= t; j += n) {
            prev = q[j];
        }
        s = &q[j];
        u = (t - prev) / (s[0] - prev);
        u2 = u * u;
        v = s[4] + (s[1] * (u * u2) + s[2] * u2 + u * s[3]);
    }
    return v;
}

/* the bones from the 48th on */
static inline T147Bone *t147_bn(T147Inst2 *p) {
    T147Bone *b;
    if (p->f1F0 != NULL) {
        b = &p->f1F0[47];
    } else {
        b = NULL;
    }
    return b;
}

/* Bone group k (bones lo..hi) from the key streams of a. flag set: the values at time t; clear: the
   values at t, t1 and t2, t1's and t2's blended in by w1 and w2, the two results by u; the
   rotation channels (type < 3) are wrapped after each step */
//@ func_0014DDB0 0x14ddb0
void func_0014DDB0(T147Inst2 *p, T147Anm *a, int k, int flag, f32 t, f32 u, f32 t1, f32 t2,
                   f32 w1, f32 w2) {
    T147KeyHdr *h;
    T147Bone *b;
    u32 lo;
    u32 hi;
    if (a == NULL) {
        return;
    }
    switch (k) {
    case 0:
        lo = 0;
        hi = 7;
        break;
    case 1:
        lo = 8;
        hi = 13;
        break;
    case 2:
        lo = 14;
        hi = 15;
        break;
    default:
        lo = 0;
        hi = 0;
        break;
    }
    if (flag) {
        u32 *kp;
        u32 i;
        u32 w;
        f32 *q;
        u32 idx;
        u32 n;
        u32 cnt;
        u32 type;
        T147Ty ty;
        b = t147_bn(p);
        h = a->f0;
        kp = h->keys;
        for (i = 0; i < h->f4; i++) {
            w = *kp;
            idx = w & 0xFF;
            n = (w >> 13) & 7;
            cnt = (w >> 18) & 0x3FFF;
            q = (f32 *)(kp + 1);
            if (lo <= idx && !(hi < idx)) {
                f32 v;
                T147Bone *e;
                type = (w >> 8) & 0x1F;
                v = t147_key(q, n, t);
                e = &b[idx];
                e->f68 = 1;
                ty = type;
                switch (ty) {
                case 0: e->v10.x = v; break;
                case 1: e->v10.y = v; break;
                case 2: e->v10.z = v; break;
                case 3: e->v00.x = v; break;
                case 4: e->v00.y = v; break;
                case 5: e->v00.z = v; break;
                }
            }
            kp = (u32 *)q + n * cnt;
        }
    } else {
        u32 i;
        u32 *kp;
        u32 type;
        u32 n;
        u32 idx, cnt, w;
        T147Ty ty;
        b = t147_bn(p);
        h = a->f0;
        kp = h->keys;
        for (i = 0; i < h->f4; i++) {
            f32 v, v1, v2, r1, r2, r;
            w = *kp;
            idx = w & 0xFF;
            type = (w >> 8) & 0x1F;
            n = (w >> 13) & 7;
            kp++;
            cnt = (w >> 18) & 0x3FFF;
            v = t147_key((f32 *)kp, n, t);
            v1 = t147_key((f32 *)kp, n, t1);
            v2 = t147_key((f32 *)kp, n, t2);
            if (type < 3) {
                r1 = t147_wrap(v * (1.0f - w1) + v1 * w1);
                r = t147_wrap(v * (1.0f - w2) + v2 * w2);
                r = t147_wrap(r1 * (1.0f - u) + r * u);
            } else {
                r1 = v * (1.0f - w1) + v1 * w1;
                r2 = v * (1.0f - w2) + v2 * w2;
                r = r1 * (1.0f - u) + r2 * u;
            }
            if (lo <= idx && !(hi < idx)) {
                T147Bone *e = &b[idx];
                e->f68 = 1;
                ty = type;
                switch (ty) {
                case 0: e->v10.x = r; break;
                case 1: e->v10.y = r; break;
                case 2: e->v10.z = r; break;
                case 3: e->v00.x = r; break;
                case 4: e->v00.y = r; break;
                case 5: e->v00.z = r; break;
                }
            }
            kp += n * cnt;
        }
    }
}

/* bone group k at time t from the blend table k of o: 3-byte entries (value, weight * 127,
   length); one entry = a constant blend, else the two entries around t */
//@ func_0014E390 0x14e390
void func_0014E390(T147Inst2 *p, T147Anm *a, T147O10 *o, int k, f32 t) {
    u8 *ea = NULL;
    u8 *eb = NULL;
    u8 *e;
    int x;
    u32 n;
    int prev;
    e = func_00148000(o, k);
    x = func_00148080(o, k);
    n = func_00147FB0(o, k);
    if (n == 0) {
        return;
    }
    if (n == 1) {
        f32 w = e[1] / 127.0f;
        f32 v;
        w = 1.0f > w ? w : 1.0f;
        v = (f32)x * (1.0f - w) + e[0] * w;
        func_0014DDB0(p, a, k, 0, x, 1.0f, v, v, w, w);
    } else {
        f32 u;
        f32 w0;
        f32 w1;
        f32 v0;
        f32 v1;
        if (e[2] >= (int)t) {
            ea = e;
            eb = e + 3;
        } else {
            int acc = 0;
            u32 i;
            prev = 0;
            for (i = 0; i < n - 1; i++) {
                prev = acc;
                ea = e;
                acc += e[5];
                eb = e + 3;
                if (!((f32)acc < t)) {
                    break;
                }
                e = eb;
            }
        }
        w0 = ea[1] / 127.0f;
        w1 = eb[1] / 127.0f;
        v0 = ea[0];
        v1 = eb[0];
        u = (t - prev) / eb[2];
        u = 1.0f > u ? u : 1.0f;
        func_0014DDB0(p, a, k, 0, x, 0.0f > u ? 0.0f : u, v0, v1, w0, w1);
    }
}

/* the bones a ModelInst2 shows (the second set when it has one) */
static inline T147Bone *t147_bones(T147Inst2 *p) {
    T147Bone *e;
    if (p->b1 && p->f1F4 != NULL) {
        e = p->f1F4;
    } else {
        e = p->f1F0;
    }
    return e;
}

/* blend the bones of group 0 towards the pose of the f210 records (s = 1 - f0 / f4): the
   rotation by VU0, the angles each the shorter way round, from the nearer of the two equal
   Euler triples */
//@ func_0014E750 0x14e750
void func_0014E750(T147Inst2 *p) {
    T147Mdl *m = T147_MDL(p);
    T147Buf *o = &p->f210;
    f32 s = 1.0f - p->f210.f0 / p->f210.f4;
    T147Bone *e = t147_bones(p);
    T147Pair *r = o->f8;
    int i;
    Vec u;
    Vec w;
    if (o->fE) {
        vu0CopyVector(&r->b, &e->v00);
    } else if (o->fD) {
        r->b.x = 0.0f;
        r->b.y = t147_bones(p)->v00.y;
        r->b.z = 0.0f;
        r->b.w = 1.0f;
    } else {
        r->b.x = 0.0f;
        r->b.y = r->b.y;
        r->b.z = 0.0f;
        r->b.w = 1.0f;
    }
    for (i = 0; i < m->f29; i++, e++, r++) {
        if (e->f68) {
            f32 d1;
            f32 d2;
            vu0InterVectorXYZ(&e->v00, &e->v00, &r->b, s);
            vu0CopyVector(&u, &r->a);
            d1 = t147_fabs(e->v10.z - u.z) + (t147_fabs(e->v10.x - u.x) + t147_fabs(e->v10.y - u.y));
            w.x = 3.1415927f + u.x;
            w.y = 3.1415927f - u.y;
            w.z = 3.1415927f + u.z;
            w.x = wrap_h(w.x);
            w.y = wrap_h(w.y);
            w.z = wrap_h(w.z);
            d2 = t147_fabs(e->v10.z - w.z) + (t147_fabs(e->v10.x - w.x) + t147_fabs(e->v10.y - w.y));
            if (d2 > d1) {
                vu0CopyVector(&w, &u);
            }
            {
                f32 t; /* the wrapped difference in a local: t * s (an inline call's
                          result times s gave madd s, t) */
                t = wrap_h(e->v10.x - w.x);
                e->v10.x = w.x + t * s;
                t = wrap_h(e->v10.y - w.y);
                e->v10.y = w.y + t * s;
                t = wrap_h(e->v10.z - w.z);
                e->v10.z = w.z + t * s;
            }
        }
    }
}

/* EE min.s / max.s (cmnparts.c's cp_min / cp_max) */
static inline f32 t147_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 t147_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* the hanging bones (group 1: sleeves, skirts, hair) of a ModelInst2 for frame k, below the
   matrix root. First each bone's matrix, made with those of its parents that are not up to
   date yet, with the last frame's position kept; then each bone is moved: towards its tip in
   the parent's space (f18 along it, f1C down), out of the body on the side f8C names (the
   body's angle is the yaw of rot), and to the bone's length from the tip.
   The `if (0)` block is needed (a switched-off debug copy in the original?): code MWCC
   removes late keeps the vector's stack slot and turns the loop's label padding off. */
//@ func_0014EAC0 0x14eac0
static void func_0014EAC0(T147Inst2 *p, Mat *root, Mat *rot, int k) {
    T147Mdl *m = T147_MDL(p);
    T147Hang *h;        /* h, e, i in this order: the s-registers */
    T147Bone *e;
    int i;
    T147Bone *bones;
    s8 *kind;
    f32 ang;
    Vec v;
    Vec tip;
    Vec pos;
    Vec dir;
    Vec d;
    T147VU front = D_00362D70;
    Vec dbg;
    Vec b4;
    Vec b5;
    T147Bone *chain[40];
    vu0ApplyMatrix(&front, rot, &front);
    ang = vu0Micro30(front.q.x, front.q.z);
    if (m->f20 != NULL) {
        bones = p->f208;
        e = &bones[m->f2A];
        for (i = 0; i < m->f2B; i++, e++) {
            T147Bone *b;
            int n;
            int cnt;
            vu0CopyVector(&v, &e->f64->m[k ^ 1]->r[3]);
            for (b = e, n = 0; b != NULL; b = b->f60) {
                chain[n++] = b;
            }
            cnt = 0;
            for (n--; n >= 0; n--) {
                if (chain[n]->f64->f8 == 0) {
                    break;
                }
                cnt++;
            }
            if (cnt == 0) {
                T147Bone *c = chain[n];
                vu0MulMatrixUnrolled(c->f64->m[k], root, &c->m20);
                chain[n]->f64->f8 = 1;
                n--;
            }
            for (; n >= 0; n--) {
                Mat *to = chain[n]->f64->m[k];
                Mat *up = chain[n + 1]->f64->m[k];
                Mat *own = &chain[n]->m20;
                vu0MulMatrixUnrolled(to, up, own);
                chain[n]->f64->f8 = 1;
            }
            vu0CopyVector(&e->f64->m[k]->r[3], &v);
        }
        h = m->f20->hang;
        bones = p->f208;
        kind = m->f20->f8C;     /* after bones: the s-registers */
        e = &bones[m->f2A];
        for (i = 0; i < m->f2B; i++, h++, e++) {
            Mat *mt = e->f64->m[k];
            f32 r;
            f32 len;
            int side;
            vu0ApplyMatrix(&tip, bones[e->f60->f69].f64->m[k], h);
            vu0DivVector(&tip, &tip, tip.w);
            vu0SubVector(&dir, &tip, &mt->r[3]);
            vu0Normalize(&dir, &dir);
            vu0ScaleVector(&d, &dir, h->f18);
            d.y += h->f1C;
            vu0AddVector(&pos, &d, &mt->r[3]);
            side = kind[i];
            if (side < 5) {
                T147Bone *b = p->f208;
                f32 a = ang;
                f32 s;
                f32 c;
                f32 x;
                f32 z;
                f32 g;
                Vec *o;
                if (e->f60->f69 == 1) {
                    a = ang + b[1].v10.x;
                } else if (e->f60->f69 == 9) {
                    a = ang - b[8].v10.x;
                }
                a = a - 6.2831855f * (f32)(int)(a / 6.2831855f);
                a = t147_wrap(a);
                o = &b->f64->m[k]->r[3];
                vu0SubVector(&v, &pos, o);
                vu0Micro20(-a, &s, &c);
                x = v.x * c + v.z * s;
                z = -v.x * s + v.z * c;
                v.x = v.y = v.z = 0.0f;
                switch (side) {
                case 0:
                    if (x < h->f14) {
                        g = h->f14 - x;
                        vu0Micro20(a, &s, &c);
                        v.x = g * c;
                        v.z = -g * s;
                    }
                    break;
                case 1:
                    if (-x < h->f14) {
                        g = -h->f14 - x;
                        vu0Micro20(a, &s, &c);
                        v.x = g * c;
                        v.z = -g * s;
                    }
                    break;
                case 2:
                    vu0CopyVector(&b4, &b[4].f64->m[k]->r[3]);
                    vu0CopyVector(&b5, &b[5].f64->m[k]->r[3]);
                    g = t147_max(t147_max(vu0DistanceXZ(&b4, o), vu0DistanceXZ(&b5, o)), h->f14);
                    if (z < g) {
                        g = g - z;
                        vu0Micro20(a, &s, &c);
                        v.x = g * s;
                        v.z = g * c;
                    }
                    g = t147_min(b4.y, b5.y) - 8.0f;
                    if (!(pos.y <= g)) {
                        v.y = g - pos.y;
                    }
                    break;
                case 3:
                    if (-z < h->f14) {
                        g = -h->f14 - z;
                        vu0Micro20(a, &s, &c);
                        v.x = g * s;
                        v.z = g * c;
                    }
                    break;
                case 4:
                    if (z < h->f14) {
                        g = h->f14 - z;
                        vu0Micro20(a, &s, &c);
                        v.x = g * s;
                        v.z = g * c;
                    }
                    break;
                }
                if (0) {
                    vu0CopyVector(&dbg, &pos);
                }
                pos.x += v.x;
                pos.y += v.y;
                pos.z += v.z;
            }
            r = h->f10 - 0.5f * vu0DistanceXZ(&pos, &tip);
            vu0SubVector(&d, &pos, &tip);
            len = vu0Sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
            if (!(len <= r)) {
                pos.x = tip.x + r * d.x / len;
                pos.y = tip.y + r * d.y / len;
                pos.z = tip.z + r * d.z / len;
            }
            func_00143948(&mt->r[3], &pos);
        }
    }
}

//@ func_0014F490 0x14f490
void func_0014F490(T147Inst2 *p) {
    func_0014F4B0(p, 0x80);
}

/* draw a ModelInst2: its frame block and bone matrices, the texture's palette (or not), the
   primitives */
//@ func_0014F4B0 0x14f4b0
void func_0014F4B0(T147Inst2 *p, u8 alpha) {
    T147Mdl *m = T147_MDL(p);
    t147_head(p, alpha);
    if (m->f2E) {
        PKTDMA(0x10000001, 0);
        PKT32(0);
        PKT32(0x6C010013);
        PKT32(0);
        PKT32(T147_CBP(m->tex));
        PKT32(0);
        PKT32(alpha);
    } else {
        PKTDMA(0x10000000, 0);
        PKT32(0);
        PKT32(0x14000000);
    }
    func_00148830(m);
}

/* the projection onto the plane b along a: I * (b . a) - b a^T, scaled by 1 / (b . a) */
//@ func_0014F720 0x14f720
static void func_0014F720(Mat *d, Vec *a, Vec *b) {
    f32 dot = vu0InnerProduct(b, a);
    f32 inv = 1.0f / dot;
    d->r[0].x = inv * (dot - b->x * a->x);
    d->r[0].y = a->y * (inv * -b->x);
    d->r[0].z = a->z * (inv * -b->x);
    d->r[0].w = 0.0f;
    d->r[1].x = a->x * (inv * -b->y);
    d->r[1].y = inv * (dot - b->y * a->y);
    d->r[1].z = a->z * (inv * -b->y);
    d->r[1].w = 0.0f;
    d->r[2].x = a->x * (inv * -b->z);
    d->r[2].y = a->y * (inv * -b->z);
    d->r[2].z = inv * (dot - b->z * a->z);
    d->r[2].w = 0.0f;
    d->r[3].x = a->x * (inv * b->w);
    d->r[3].y = a->y * (inv * b->w);
    d->r[3].z = a->z * (inv * b->w);
    d->r[3].w = 1.0f;
}

/* Draws a model as a flat shadow: its frame block with the colour's alpha, the projection onto
   the plane (n, pt) along dir, the colour, the palette tag */
//@ func_0014F880 0x14f880
void func_0014F880(T147Inst2 *p, Vec *dir, Vec *n, Vec *pt, u8 *col) {
    T147Mdl *m = T147_MDL(p);
    Mat d;
    Vec v;
    f32 a;
    f32 b;
    f32 c;
    t147_head(p, col[3]);
    a = n->x * pt->x;
    b = n->y * pt->y;
    c = n->z * pt->z;
    vu0CopyVector(&v, n);
    v.w = c + (a + b);
    func_0014F720(&d, dir, &v);
    PKTDMA(0x10000005, 0);
    PKT32(0);
    PKT32(0x6C05000B);
    vu0CopyMatrix(PKT_SP, &d);
    PKT_SP += 16;
    PKT32(col[0]);
    PKT32(col[1]);
    PKT32(col[2]);
    PKT32(col[3]);
    if (m->f2E) {
        PKTDMA(0x10000001, 0);
        PKT32(0);
        PKT32(0x6C010013);
        PKT32(0);
        PKT32(0);
        PKT32(0);
        PKT32(col[3]);
    } else {
        PKTDMA(0x10000000, 0);
        PKT32(0);
        PKT32(0x14000000);
    }
    func_001488B0(m);
}

/* bone k's matrix of this frame */
//@ func_0014FBE0 0x14fbe0
Mat *func_0014FBE0(T147Inst2 *p, u8 k) {
    T147Bone *e = &p->f208[k];
    return e->f64->m[SPR(int, 0x150)];
}

//@ func_0014FC20 0x14fc20
void func_0014FC20(T147Inst *p) {
    func_00118950(p, 0x170, 0);
    vu0UnitMatrix(&p->m120);
}

//@ func_0014FC80 0x14fc80
void func_0014FC80(T147Inst *p, T147Mdl *m) {
    T147Pk1 *b = p->blk;
    int i;
    p->f160 = m;
    p->f164 = 0x80;
    for (i = 0; i < 2; i++, b++) {
        b->vif[0] = 0x11000000;
        b->vif[1] = 0;
        b->vif[2] = 0;
        b->vif[3] = 0x50000002;
        b->tag[0] = 0x1000000000008001;
        b->tag[1] = 0xE;
        b->tex[0] = 0;
        b->tex[1] = 6;
        b->unp[0] = 0;
        b->unp[1] = 0;
        b->unp[2] = 0;
        b->unp[3] = 0x6C050013;
        b->f40[0] = 0;
        b->f40[1] = 0;
        b->f40[2] = 0;
        b->f40[3] = 0x80;
    }
}

//@ func_0014FD20 0x14fd20
void func_0014FD20(T147Inst *p) {
    func_0014FC20(p);
}

/* draw a ModelInst: this frame's block (texture, matrix), a ref to it, the primitives */
//@ func_0014FD40 0x14fd40
void func_0014FD40(T147Inst *p) {
    T147Pk1 *b = &p->blk[SPR(int, 0x150)];
    b->tex[0] = p->f160->tex;
    b->f40[1] = T147_CBP(p->f160->tex);
    b->f40[2] = p->f165 << 2;
    b->f40[3] = p->f164;
    vu0CopyMatrix(&b->m, &p->m120);
    PKTDMA(0x30000009, (u32)b);
    PKT32(0);
    PKT32(0);
    func_00148830(p->f160);
}

/* the same with the primitives' GIF tags */
//@ func_0014FE20 0x14fe20
void func_0014FE20(T147Inst *p) {
    T147Pk1 *b = &p->blk[SPR(int, 0x150)];
    b->tex[0] = p->f160->tex;
    b->f40[1] = T147_CBP(p->f160->tex);
    b->f40[2] = p->f165 << 2;
    b->f40[3] = p->f164;
    vu0CopyMatrix(&b->m, &p->m120);
    PKTDMA(0x30000009, (u32)b);
    PKT32(0);
    PKT32(0);
    func_001488B0(p->f160);
}
