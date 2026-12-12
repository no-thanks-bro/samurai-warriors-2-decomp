/* tu_002F3C20 (0x2F3C20-0x2F5C40, 21 functions): written from scratch as a staging file
   (batch 160), promoted in batch 163. Boundary: docs/notes/batch160.md, "Unit boundary" (its
   .bss starts at 0x5E0B80 since batch 163).

   The stage-part effects: a pool of 255 records D_005E0B80[] (0x40 each) that other units
   start with func_002F4F20 (kind 0..0x27, position, direction vector, height offset) and drive
   per frame with func_002F50B0 / func_002F5020 / func_002F5340 / func_002F5290. A kind either
   keeps an effect.c record (func_002F4AF0, the effect pointer in f14), or one shared effect per
   kind (func_002F4970 / func_002F44C0, D_005E4B40[kind]), or a slot of the 64 draw slots
   D_005E4BE0[] (0x60: DMA tag + matrix): kind 0x1B a fan of 4 quads D_005E63E0 (func_002F47D0),
   kind 0x15 five strips D_005E68E0 (func_002F48A0); func_002F5560 / func_002F5690 (called from
   effect.c's per-mode draws) put the slots into the VIF packet at SPR 0x158; func_002F53D0
   (effect.c, per frame) ages them. func_002F4DD0 (effect.c's init) clears everything and builds
   the vertex blocks (func_002F3C20 / func_002F4000).

   Tables (.rodata, extern; the file map's row 0x38F590-0x38F900): per kind D_0038F590 effect
   id, D_0038F630 sound id (0xFF = none), D_0038F6D0 / D_0038F770 start modes, D_0038F810 a
   byte (negate the height), D_0038F840 effect flags. jtbl_0038F8E0 is func_002F3C20's switch,
   emitted from C (units.csv .rodata 0x38F8E0-0x38F900, batch 165).

   All 21 functions are C since batch 165 (func_002F5690, VU0, in batch 164; func_002F3C20,
   func_002F4000 and func_002F4DD0 in batch 165). */

#include "common.h"
#include "types.h"          /* QVec, Chara (D_00484350), Info64 / stg_cur, Rec240 (D_004C4130), D_0039C4C0 */
#include "macros.h"         /* SPR */
#include "effect.h"         /* func_001CE5A0 / func_001CE720 / func_001D2E10 */
#include "vu0.h"
#include "tu_002E9440.h"    /* func_002EAB30 */
#include "tu_002F3C20.h"

/* ---- types ---- */

/* the effect.c record behind an effect handle (effect.c's FxN1 / FxHdr) */
typedef struct {
    u8 pad00[0x2C];
    f32 f2C;            /* 0x2C */
    u8 pad30[4];
    u32 f34;            /* 0x34 flags (1 / 2 = paused, 0x20) */
    u32 f38;            /* 0x38 flags (8 = stop, 0xC = skip, 0x20) */
    u8 pad3C[0x100 - 0x3C];
    u32 f100;           /* 0x100 the stage-part record's index (func_002F5290 from effect.c) */
} T2F3Fx;

/* a stage-part record, D_005E0B80[255] */
typedef struct {
    u32 f00;            /* 0x00 own index */
    QVec *f04;          /* 0x04 direction */
    f32 f08;            /* 0x08 height added to the direction's y */
    u8 f0C;             /* 0x0C used */
    u8 f0D;             /* 0x0D draw slot (0x40 = none) */
    u8 pad0E[2];
    int f10;            /* 0x10 sound handle (0x107 = none) */
    T2F3Fx *f14;        /* 0x14 own effect */
    int f18;            /* 0x18 kind (0..0x27) */
    int f1C;            /* 0x1C mode (0 off, 1, 2 on, 3 start) */
    int f20[2];         /* 0x20 per camera: shown this frame */
    f32 f28[2];         /* 0x28 per camera: strength */
    QVec f30;           /* 0x30 position */
} T2F3Rec; /* 0x40 */

/* a vertex of the GS strips (st, rgba, xyzw) */
typedef struct {
    f32 st[4];          /* s, t, q, 0 */
    int c[4];           /* r, g, b, a */
    f32 p[4];           /* x, y, z, w */
} T2F3Vtx; /* 0x30 */

/* a strip of 6 vertices, D_005E63E0[4] (func_002F4000) */
typedef struct {
    u32 tag[4];         /* 0x00 */
    u64 gif[2];         /* 0x10 */
    T2F3Vtx v[6];       /* 0x20 */
} T2F3Str6; /* 0x140 */

/* a strip of 8 vertices, D_005E68E0[5] (func_002F3C20) */
typedef struct {
    u32 tag[4];         /* 0x00 */
    u64 gif[2];         /* 0x10 */
    T2F3Vtx v[8];       /* 0x20 */
} T2F3Str8; /* 0x1A0 */

/* a draw slot, D_005E4BE0[64] */
typedef struct {
    u32 tag[4];         /* 0x00 VIF unpack of the matrix */
    QVec m[4];          /* 0x10 matrix (m[3] = position) */
    T2F3Str6 *f50;      /* 0x50 kind 0x1B: the 4 strips */
    T2F3Str8 *f54;      /* 0x54 kind 0x15: the 5 strips */
    u8 f58;             /* 0x58 kind (0x28 = none) */
    u8 f59;             /* 0x59 own index */
    u8 f5A;             /* 0x5A used */
    u8 f5B;             /* 0x5B state (0 free next frame, 1 keep, 2 drawn, 3 freed) */
    u16 f5C;            /* 0x5C record index */
    u8 pad5E[2];
} T2F3Slot; /* 0x60 */

/* the fog block effect.c passes (D_00524F20): f0 scale, fC far z */
typedef struct {
    f32 f0;
    u8 pad4[8];
    f32 fC;
} T2F3Fog;

/* ---- data (all extern) ---- */

extern T2F3Rec D_005E0B80[255];     /* .bss */
extern T2F3Fx *D_005E4B40[40];      /* .bss, the shared effect of each kind */
extern T2F3Slot D_005E4BE0[64];     /* .bss */
extern T2F3Str6 D_005E63E0[4];      /* .bss */
extern T2F3Str8 D_005E68E0[5];      /* .bss */
extern int D_0039C220;              /* .sdata free records (0xFF) */
extern int D_0039C224;              /* .sdata free slots (0x40) */
extern u32 D_0039C75C;              /* .sbss first free record */
extern u32 D_0039C760;              /* .sbss first free slot */
extern int D_0039C764;              /* .sbss slots with strips (kind 0x15) */
extern int D_0039C768;              /* .sbss slots with quads (kind 0x1B) */
extern u32 D_0039C76C;              /* .sbss records started */
extern const int D_0038F590[];      /* .rodata, per kind: effect id */
extern const int D_0038F630[];      /* .rodata, per kind: sound id (0xFF = none) */
extern const int D_0038F6D0[];      /* .rodata, per kind: mode at the start */
extern const int D_0038F770[];      /* .rodata, per kind: mode for func_002F5020's 2 */
extern const u8 D_0038F810[];       /* .rodata, per kind: negate the height */
extern const int D_0038F840[];      /* .rodata, per kind: effect flags */
extern u8 D_0035CF30[];             /* vu1 microcode block */
extern u64 D_00368C00[];            /* .data GS word (TEX0_1 of func_002F5690; lui / %lo, not gp) */

/* ---- functions of other units ---- */

u32 *func_001D1480(u32 *p, T2F3Fx *n, int r, f32 t);    /* effect.c (asm) */
void func_001CF670(T2F3Fx *o);                          /* effect.c */
u32 func_00100FB0(void);

/* ---- helpers ---- */

static inline u32 *t2f3_w2(u32 *p, u32 a, u32 b) {
    p[0] = a;
    p[1] = b;
    return p + 2;
}

/* the slot of index k, NULL for k >= 0x40 */
static inline T2F3Slot *t2f3_slot(u32 k) {
    T2F3Slot *s = NULL;
    if (k < 0x40) {
        s = &D_005E4BE0[k];
    }
    return s;
}

/* outside the clip box of a projected point */
static inline int t2f3_clip(QVec *v) {
    f32 w = v->w;
    if (v->x < -w || v->x > w) {
        return 1;
    }
    if (v->y < -w || v->y > w) {
        return 1;
    }
    if (v->z < -w || v->z > w) {
        return 1;
    }
    return 0;
}

static inline f32 t2f3_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 t2f3_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

#define T2F3_RAND() \
    (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345, (SPR(u32, 0x15C) >> 16) & 0xFFFF)

/* func_002F5690's packet steps: word by word (`*p++`, one add per word), the arguments
   evaluated before the stores (batch 164) */
static inline u32 *t2f3_w4(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    *p++ = a;
    *p++ = b;
    *p++ = c;
    *p++ = d;
    return p;
}
/* an A+D pair of the GIF packet */
static inline u64 *t2f3_ad(u64 *q, u64 d, u64 a) {
    *q++ = d;
    *q++ = a;
    return q;
}
/* a DMA ref tag to a strip block */
static inline u32 *t2f3_ref(u32 *p, u32 tag, u32 addr) {
    *p++ = tag;
    *p++ = addr;
    *p++ = 0;
    *p++ = 0;
    return p;
}

/* ---- code ---- */

/* The five 8-vertex strips D_005E68E0: a random grey per strip, a random height, alpha by
   vertex pair, x = -300 / 300 by parity. The random part of the grey in a local `r` that is
   assigned three times (batch 165): a two-definition local is not folded into its use, so
   128 is materialised before 0.75 and the hoisted constants get the original's FPRs. */
//@ func_002F3C20 0x2F3C20
static void func_002F3C20(void) {
    int st;
    u16 set;
    u32 j;
    u32 i;
    T2F3Str8 *s;
    f32 y;
    f32 h;
    f32 r;

    st = stg_cur();
    if (D_004DEAB0.f4310 == 2) {
        st = 0x54;
    } else if (D_004DEAB0.f4310 == 3) {
        st = 0x55;
    }
    {
        Info64 *inf = &D_004C7844[0][st];
        set = inf->f2;
    }
    for (i = 0; i < 5; i++) {
        s = &D_005E68E0[i];
        s->tag[0] = 0;
        s->tag[1] = 0;
        s->tag[2] = 0x11000000;
        s->tag[3] = 0x6C190018;
        s->gif[0] = 0x303E400000008008;
        s->gif[1] = 0x412;
        r = 0.125f - (f32)(int)(T2F3_RAND() % 25) / 100.0f;
        s->v[0].c[0] = (int)(128.0f * (0.75f + r));
        r = 0.125f - (f32)(int)(T2F3_RAND() % 25) / 100.0f;
        s->v[0].c[1] = (int)(128.0f * (0.75f + r));
        r = 0.125f - (f32)(int)(T2F3_RAND() % 25) / 100.0f;
        s->v[0].c[2] = (int)(128.0f * (0.75f + r));
        s->v[0].c[3] = 0x80;
        h = (-3250.0f + (250.0f - (f32)(int)(T2F3_RAND() % 500))) / 3.0f;
        for (j = 0; j < 8; j++) {
            s->v[j].c[0] = s->v[0].c[0];
            s->v[j].c[1] = s->v[0].c[1];
            s->v[j].c[2] = s->v[0].c[2];
            switch (j) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (set == 0x13) {
                    s->v[j].c[3] = 0;
                } else {
                    s->v[j].c[3] = 0x46;
                }
                break;
            case 4:
            case 5:
                if (set == 0x13) {
                    s->v[j].c[3] = 0x60;
                } else {
                    s->v[j].c[3] = 0x46;
                }
                break;
            case 6:
            case 7:
                if (set == 0x13) {
                    s->v[j].c[3] = 0xC;
                } else {
                    s->v[j].c[3] = 9;
                }
                break;
            }
            y = (f32)(int)(j >> 1);
            s->v[j].p[1] = h * y;
            s->v[j].st[0] = 0.33333334f * y;
            if (!(j & 1)) {
                s->v[j].p[0] = -300.0f;
                s->v[j].st[1] = 0.0f;
            } else {
                s->v[j].p[0] = 300.0f;
                s->v[j].st[1] = 1.0f;
            }
            s->v[j].st[2] = 1.0f;
            s->v[j].st[3] = 0.0f;
            s->v[j].p[2] = 0.0f;
            s->v[j].p[3] = 1.0f;
        }
    }
}

/* The four 6-vertex strips D_005E63E0. The x values and the vertex constants are integer
   copies of float locals (batch 164: taking the address keeps x0 / x1 on the stack); the
   random part of the alpha in a two-definition local `r` (batch 165, as func_002F3C20). */
//@ func_002F4000 0x2F4000
static void func_002F4000(void) {
    f32 x0;
    f32 x1;
    f32 y;
    f32 z;
    u32 j;
    u32 i;
    T2F3Str6 *s;
    f32 r;

    x0 = -460.0f;
    x1 = -270.0f;
    y = -310.0f;
    z = -450.0f;
    for (i = 0; i < 4; i++) {
        s = &D_005E63E0[i];
        s->tag[0] = 0;
        s->tag[1] = 0;
        s->tag[2] = 0x11000000;
        s->tag[3] = 0x6C130018;
        s->gif[0] = 0x303E400000008006;
        s->gif[1] = 0x412;
        for (j = 0; j < 6; j++) {
            s->v[j].c[0] = 0x40;
            s->v[j].c[1] = 0x4C;
            s->v[j].c[2] = 0x60;
            switch (j) {
            case 0:
            case 2:
            case 4:
            case 5:
                r = 0.025f - (f32)(int)(T2F3_RAND() % 5) / 100.0f;
                s->v[j].c[3] = (int)(128.0f * (0.05f + r));
                break;
            default:
                r = 0.025f - (f32)(int)(T2F3_RAND() % 5) / 100.0f;
                s->v[j].c[3] = (int)(128.0f * (0.1f + r));
                break;
            }
            s->v[j].st[2] = 1.0f;
            s->v[j].st[3] = 0.0f;
            s->v[j].p[3] = 1.0f;
        }
        *(int *)&s->v[0].st[0] = 0;
        *(int *)&s->v[0].st[1] = 0;
        *(int *)&s->v[1].st[0] = 0;
        *(int *)&s->v[1].st[1] = 0x3F800000;
        *(int *)&s->v[2].st[0] = 0x3F800000;
        *(int *)&s->v[2].st[1] = 0x3F800000;
        *(int *)&s->v[3].st[0] = 0;
        *(int *)&s->v[3].st[1] = 0;
        *(int *)&s->v[4].st[0] = 0x3F800000;
        *(int *)&s->v[4].st[1] = 0;
        *(int *)&s->v[5].st[0] = 0;
        *(int *)&s->v[5].st[1] = 0x3F800000;
        *(int *)&s->v[0].p[0] = *(int *)&x0;
        *(int *)&s->v[0].p[1] = 0;
        *(int *)&s->v[0].p[2] = 0;
        *(int *)&s->v[1].p[0] = *(int *)&x0;
        *(int *)&s->v[1].p[1] = *(int *)&y;
        *(int *)&s->v[1].p[2] = 0;
        *(int *)&s->v[2].p[0] = *(int *)&x0;
        *(int *)&s->v[2].p[1] = 0;
        *(int *)&s->v[2].p[2] = *(int *)&z;
        x0 += 250.0f;
        *(int *)&s->v[3].p[0] = *(int *)&x1;
        *(int *)&s->v[3].p[1] = *(int *)&y;
        *(int *)&s->v[3].p[2] = 0;
        *(int *)&s->v[4].p[0] = *(int *)&x1;
        *(int *)&s->v[4].p[1] = 0;
        *(int *)&s->v[4].p[2] = *(int *)&z;
        *(int *)&s->v[5].p[0] = *(int *)&x1;
        *(int *)&s->v[5].p[1] = 0;
        *(int *)&s->v[5].p[2] = 0;
        x1 += 250.0f;
    }
}

//@ func_002F42B0 0x2f42b0
static u32 *func_002F42B0(u32 *p) {
    QVec *m;
    QVec *q;
    p = t2f3_w2(p, 0x50000000, (u32)D_0035CF30);
    p = t2f3_w2(p, 0x11000000, 0);
    p = t2f3_w2(p, 0x10000008, 0);
    p = t2f3_w2(p, 0x11000000, 0x6C080000);
    m = (QVec *)p;
    q = m + 4;
    vu0CopyMatrix(m, (u8 *)D_0039C4C0 + 0x100);
    p = (u32 *)(q + 4);
    vu0CopyMatrix(q, (u8 *)D_0039C4C0 + 0xC0);
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x14000000;
    return p + 4;
}

//@ func_002F4370 0x2F4370
static u32 *func_002F4370(u32 *p) {
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

//@ func_002F4390 0x2f4390
static int func_002F4390(void) {
    T2F3Slot *s;
    int r = 0x40;
    if (D_0039C760 < 0x40) {
        s = &D_005E4BE0[D_0039C760];
        s->f5A = 1;
        s->f5B = 2;
        D_0039C224--;
        r = s->f59;
        while (D_0039C760 < 0x40) {
            if (!s->f5A) {
                break;
            }
            D_0039C760++;
            s++;
        }
    }
    return r;
}

//@ func_002F4410 0x2f4410
static void func_002F4410(u8 k) {
    T2F3Slot *s = t2f3_slot(k);
    if (s != NULL) {
        s->f5A = 0;
        s->f58 = 0x28;
        if (s->f54 != NULL) { D_0039C764--; s->f54 = NULL; }
        if (s->f50 != NULL) { D_0039C768--; s->f50 = NULL; }
        s->f5C = 0xFF;
        s->f5B = 3;
        if (D_0039C760 >= s->f59) {
            D_0039C760 = s->f59;
        }
        D_0039C224++;
    }
}

//@ func_002F44C0 0x2f44c0
static u32 *func_002F44C0(u32 *p, T2F3Slot *s, T2F3Fog *b, f32 t) {
    int k = s->f58;
    T2F3Fx *fx;
    T2F3Fx *n;
    QVec v;
    QVec *q;
    int out;
    int r;
    f32 d;

    {
        T2F3Fx **e = &D_005E4B40[k];
        fx = *e;
        if (fx == NULL) {
            int fl;
            SPR(int, 0xD60) = 2;
            fl = D_0038F840[k] | 1;
            fx = (T2F3Fx *)func_001CE5A0(D_0038F590[k], (struct FxMat *)s->m, fl);
            *e = fx;
        }
    }
    if (fx != NULL) {
        n = fx;
        vu0ApplyMatrix(&v, (u8 *)D_0039C4C0 + 0x180, &s->m[3]);
        if (t2f3_clip(&v) && !(n->f34 & 0x20)) {
            out = 1;
        } else {
            out = 0;
        }
        if (!out && !(n->f38 & 0xC)) {
            t *= t2f3_max(0.0f, t2f3_min(1.0f, b->f0 * (b->fC - v.z)));
            if (k == 1) {
                d = vu0Distance(&s->m[3], (u8 *)D_0039C4C0 + 0x1C0);
                if (d < 2000.0f) {
                    t = 0.0f;
                } else if (d < 3000.0f) {
                    t *= (d - 2000.0f) / 1000.0f;
                }
            }
            r = func_001D2E10(fx->f34, &s->m[3]);
            p = t2f3_w2(p, 0x30000005, (u32)s);
            p = t2f3_w2(p, 0, 0);
            p = t2f3_w2(p, 0x10000001, 0);
            p = t2f3_w2(p, 0x11000000, 0x6C010017);
            q = (QVec *)p;
            p = (u32 *)(q + 1);
            vu0CopyVector(q, (void *)0x700000C0);
            SPR(int, 0xD64) = 0;
            p = func_001D1480(p, n, r, t);
        }
    }
    return p;
}

//@ func_002F47D0 0x2F47D0
static void func_002F47D0(T2F3Rec *r) {
    T2F3Slot *s;
    QVec v;
    if (r->f0D >= 0x40) {
        r->f0D = func_002F4390();
        if (r->f0D < 0x40) {
            s = t2f3_slot(r->f0D);
            s->f50 = D_005E63E0;
            s->f5C = r->f00;
            vu0CopyVector(&v, r->f04);
            v.y += r->f08;
            vu0Micro50(s->m, &v, &r->f30);
            D_0039C768++;
        }
    }
}

//@ func_002F48A0 0x2F48A0
static void func_002F48A0(T2F3Rec *r) {
    T2F3Slot *s;
    QVec v;
    if (r->f0D >= 0x40) {
        r->f0D = func_002F4390();
        if (r->f0D < 0x40) {
            s = t2f3_slot(r->f0D);
            s->f54 = D_005E68E0;
            s->f5C = r->f00;
            vu0CopyVector(&v, r->f04);
            v.y += r->f08;
            vu0Micro50(s->m, &v, &r->f30);
            D_0039C764++;
        }
    }
}

//@ func_002F4970 0x2f4970
static void func_002F4970(T2F3Rec *r, int f, int on) {
    int k = r->f18;
    T2F3Slot *s;
    QVec v;
    if (r->f0D >= 0x40) {
        r->f0D = func_002F4390();
        if (r->f0D < 0x40) {
            s = t2f3_slot(r->f0D);
            s->f5C = r->f00;
            vu0CopyVector(&v, r->f04);
            v.y += r->f08;
            vu0Micro50(s->m, &v, &r->f30);
            s->f58 = k;
            if (D_0038F630[k] != 0xFF) {
                r->f10 = func_002EACD0(D_0038F630[k], 0, &r->f30);
            }
            if (D_005E4B40[k] == NULL) {
                D_005E4B40[k] = (T2F3Fx *)func_001CE720(D_0038F590[k], &r->f30, &v, f | 1);
                if (D_005E4B40[k] != NULL && on) {
                    func_001CF670(D_005E4B40[k]);
                }
            }
        }
    }
}

//@ func_002F4AF0 0x2f4af0
static void func_002F4AF0(T2F3Rec *r, int f, int on, f32 t) {
    T2F3Fx *fx;
    QVec *pos = &r->f30;
    int k = r->f18;
    int out;
    QVec v;
    if (k == 3) {
        void *m = (u8 *)&D_004C4130[0] + 0xC0;
        vu0ApplyMatrix(&v, m, pos);
        out = t2f3_clip(&v);
        if (D_00484350[1].b198_1) {
            m = (u8 *)&D_004C4130[1] + 0xC0;
            vu0ApplyMatrix(&v, m, pos);
            out = out && t2f3_clip(&v);
        }
    } else {
        out = 0;
    }
    if (!out) {
        vu0CopyVector(&v, r->f04);
        v.y += r->f08;
        fx = (T2F3Fx *)func_001CE720(D_0038F590[k], pos, &v, f | 3);
        if (fx != NULL) {
            if (k == 0x11) {
                fx->f38 |= 0x20;
            }
            if (on) {
                func_001CF670(fx);
            }
            if (D_0038F630[k] != 0xFF) {
                r->f10 = func_002EACD0(D_0038F630[k], 0, pos);
            }
            if (r->f1C != 2) {
                fx->f2C = t;
                fx->f34 &= ~1;
                fx->f34 &= ~2;
            } else {
                fx->f100 = r->f00;
                r->f14 = fx;
            }
        }
    }
}

/* effect.c's init: clears the records, the slots and the shared effects, builds the strips.
   Matches only with func_002F3C20 / func_002F4000 as static C above it: both are leaves that
   never write v0, so the loops keep their temporaries out of v0 (batch 160). */
//@ func_002F4DD0 0x2F4DD0
void func_002F4DD0(void) {
    u32 i;
    T2F3Rec *r;
    T2F3Slot *s;

    D_0039C75C = 0;
    D_0039C220 = 0xFF;
    for (i = 0, r = D_005E0B80; i < 0xFF; i++, r++) {
        func_00118BC0(r, 0x40);
        r->f00 = i;
    }
    D_0039C760 = 0;
    D_0039C224 = 0x40;
    for (i = 0; i < 0x40; i++) {
        s = &D_005E4BE0[i];
        func_00118BC0(s, 0x60);
        s->f59 = i;
        s->f58 = 0x28;
        s->tag[0] = 0;
        s->tag[1] = 0;
        s->tag[2] = 0x11000000;
        s->tag[3] = 0x6C040013;
        vu0CopyMatrix(s->m, (void *)0x70000000);
    }
    for (i = 0; i < 0x28; i++) {
        D_005E4B40[i] = NULL;
    }
    func_002F3C20();
    func_002F4000();
    D_0039C764 = 0;
    D_0039C768 = 0;
    D_0039C76C = 0;
}

//@ func_002F4F20 0x2f4f20
int func_002F4F20(int k, QVec *pos, QVec *dir, f32 y) {
    T2F3Rec *r;
    int id = 0xFF;
    if (D_0039C75C < 0xFF) {
        r = &D_005E0B80[D_0039C75C];
        r->f0C = 1;
        r->f18 = k;
        r->f04 = dir;
        r->f08 = D_0038F810[k] ? -1.0f * y : y;
        r->f1C = D_0038F6D0[k];
        r->f10 = 0x107;
        r->f0D = 0x40;
        D_0039C220--;
        r->f20[0] = 0;
        D_0039C76C++;
        r->f20[1] = 0;
        vu0CopyVector(&r->f30, pos);
        r->f14 = NULL;
        id = r->f00;
        for (; D_0039C75C < 0xFF; D_0039C75C++) {
            if (!D_005E0B80[D_0039C75C].f0C) {
                break;
            }
        }
    }
    return id;
}

//@ func_002F5020 0x2F5020
void func_002F5020(u32 k, int mode) {
    T2F3Rec *r;
    if (k < 0xFF) {
        r = &D_005E0B80[k];
        switch ((u8)mode) {
        case 0:
            r->f1C = 3;
            break;
        case 1:
            r->f1C = 0;
            break;
        case 2:
            r->f1C = D_0038F770[r->f18];
            break;
        case 3:
            r->f1C = 0;
            break;
        }
    }
}

//@ func_002F50B0 0x2F50B0
void func_002F50B0(u32 id, int mode, f32 t) {
    T2F3Rec *r;
    int c;
    int k;
    int f;
    int on;
    SPR(int, 0xD60) = 2;
    if (id < 0xFF) {
        r = &D_005E0B80[id];
        if (D_0039C4C0 == &D_004C4130[0]) {
            r->f28[1] = 0.0f;
            c = 0;
            r->f20[0] = mode;
        } else if (D_0039C4C0 == &D_004C4130[1]) {
            r->f20[1] = mode;
            c = 1;
        } else {
            r->f28[1] = 0.0f;
            c = 0;
            r->f20[0] = mode;
        }
        r->f28[c] = t;
        if (r->f1C != 0) {
            k = r->f18;
            if (r->f1C == 1) {
                r->f1C = 0;
            }
            if (r->f1C == 3) {
                f = D_0038F840[k] | 0x1000;
                on = 0;
                r->f1C = 2;
            } else if (r->f1C == 2) {
                f = D_0038F840[k];
                if (k != 0x13) {
                    on = 1;
                } else {
                    on = 0;
                }
            } else {
                on = 0;
                f = D_0038F840[k];
            }
            if (k == 0x1B) {
                func_002F47D0(r);
            } else if (k == 0x15) {
                func_002F48A0(r);
            } else if (f & 0x20000000) {
                func_002F4970(r, f, on);
            } else if (r->f14 != NULL) {
                r->f14->f34 |= 3;
            } else if (D_0038F590[k] != 0x17E) {
                func_002F4AF0(r, f, on, t);
            }
        }
    }
    SPR(int, 0xD60) = 0;
}

//@ func_002F5290 0x2F5290
void func_002F5290(u32 id) {
    T2F3Rec *r;
    if (id < 0xFF) {
        r = &D_005E0B80[id];
        if (r->f14 != NULL) {
            r->f14 = NULL;
        }
        if (r->f10 != 0x107) {
            func_002EAB30(r->f10, D_0038F630[r->f18]);
            r->f10 = -1;
        }
    }
}

//@ func_002F5310 0x2F5310
int func_002F5310(int k) {
    if (k < 0x28) {
        return D_0038F590[k];
    }
    return 0xE9;
}

//@ func_002F5340 0x2F5340
void func_002F5340(u32 id) {
    T2F3Rec *r;
    if (id < 0xFF) {
        r = &D_005E0B80[id];
        if (r->f0D < 0x40) {
            t2f3_slot(r->f0D)->f5B = 1;
            r->f0D = 0x40;
        } else if (r->f14 != NULL) {
            r->f14->f38 |= 8;
        }
        r->f1C = 0;
    }
}

//@ func_002F53D0 0x2f53d0
void func_002F53D0(void) {
    u32 n = D_0039C76C;
    T2F3Slot *s;
    u32 i;
    T2F3Rec *r;
    for (s = D_005E4BE0, i = 0; i < 0x40; i++, s++) {
        if (s->f5A) {
            if (s->f5B == 0) func_002F4410(s->f59);
            else if (s->f5B == 1) s->f5B = 0;
        }
    }
    for (i = 0, r = D_005E0B80; i < n; i++, r++) {
        if (r->f0C) {
            if (r->f14 != NULL) {
                if (r->f20[0] == 0 && r->f20[1] == 0) r->f14->f38 |= 8;
                r->f20[0] = 0; r->f20[1] = 0;
            } else if (r->f0D < 0x40) {
                if (r->f20[0] == 0 && r->f20[1] == 0) {
                    t2f3_slot(r->f0D)->f5B = 0;
                    r->f0D = 0x40;
                    if (r->f10 != 0x107) { func_002EAB30(r->f10, D_0038F630[r->f18]); r->f10 = -1; }
                }
                r->f20[0] = 0; r->f20[1] = 0;
            }
        }
    }
}

//@ func_002F5560 0x2f5560
void func_002F5560(int c, void *b) {
    u64 mask = 0;
    u32 *p = SPR(u32 *, 0x158);
    u32 i;
    T2F3Slot *s;
    T2F3Fx **e;
    for (s = D_005E4BE0, i = 0; i < 0x40; i++, s++) {
        if (s->f5A && s->f5B == 2 && s->f58 < 0x28) {
            p = func_002F44C0(p, s, b, D_005E0B80[s->f5C].f28[c]);
            mask |= (u64)1 << s->f58;
        }
    }
    for (i = 0, e = D_005E4B40; i < 0x28; i++, e++) {
        if (!(mask & ((u64)1 << i)) && *e != NULL) { (*e)->f38 |= 8; *e = NULL; }
    }
    SPR(u32 *, 0x158) = p;
}

//@ func_002F5690 0x2f5690
void func_002F5690(int c, void *b, void *a, void *fg) {
    QVec pv;
    QVec w;
    QVec m[4];
    f32 t;
    u32 *p = SPR(u32 *, 0x158);
    u32 i;
    u32 k;
    T2F3Slot *s;
    QVec *v;
    int r;
    if (D_0039C768 || D_0039C764) {
        p = func_002F42B0(p);
        p = t2f3_w4(p, 0x10000005, 0, 0x13000000, 0x51000005);
        p = (u32 *)t2f3_ad((u64 *)p, 0x1000000000008004, 0xE);      /* GIF tag: nloop 4, eop, A+D */
        p = (u32 *)t2f3_ad((u64 *)p, D_00368C00[0], 6);             /* TEX0_1 */
        p = (u32 *)t2f3_ad((u64 *)p, 0x8000000048, 0x42);           /* ALPHA_1 */
        p = (u32 *)t2f3_ad((u64 *)p, (u64)func_00100FB0() | 0x3A000000 | ((u64)1 << 32), 0x4E); /* ZBUF_1 */
        p = (u32 *)t2f3_ad((u64 *)p, 0x5000D, 0x47);                /* TEST_1 */
        for (s = D_005E4BE0, i = 0; i < 0x40; i++, s++) {
            /* cast view: the 0x28 stays in the lwc1 (a direct index folds it into %lo) */
            t = ((T2F3Rec *)&D_005E0B80)[s->f5C].f28[c];
            if (s->f50 == NULL && s->f54 == NULL) {
                continue;
            }
            vu0ApplyMatrix(&pv, (u8 *)D_0039C4C0 + 0x180, &s->m[3]);
            if (t2f3_clip(&pv)) {
                continue;
            }
            t *= t2f3_max(0.0f, t2f3_min(1.0f, ((T2F3Fog *)fg)->f0 * (((T2F3Fog *)fg)->fC - pv.z)));
            r = func_001D2E10(0, &s->m[3]);
            *p++ = 0x10000001;
            *p++ = 0;
            *p++ = 0x11000000;
            *p++ = 0x6C010008;
            *p++ = r;
            *p++ = r | 0x8000;
            *p++ = 0;
            *p++ = *(u32 *)&t;
            *p++ = 0x30000005;
            *p++ = (u32)s;
            *p++ = 0;
            *p++ = 0;
            if (s->f50 != NULL) {
                for (k = 0; k < 4; k++) {
                    p = t2f3_ref(p, 0x30000014, (u32)&s->f50[k]);
                    p = func_002F4370(p);
                }
            } else if (s->f54 != NULL) {
                *p++ = 0x10000003;
                *p++ = 0;
                *p++ = 0x11000000;
                *p++ = 0x6C030013;
                v = (QVec *)p;
                vu0CopyVector(v++, a);
                vu0CopyVector(v++, &D_00377170);
                vu0CopyVector(v++, b);
                p = (u32 *)v;
                for (k = 0; k < 5; k++) {
                    w.x = 0.0f;
                    w.y = -3000.0f;
                    w.z = -500.0f;
                    w.w = 0.0f;
                    vu0Micro70(m, (void *)0x70000000, 3.1415927f * (72.0f * (f32)(int)k) / 180.0f);
                    vu0ApplyMatrix(&w, m, &w);
                    *p++ = 0x10000001;
                    *p++ = 0;
                    *p++ = 0x11000000;
                    *p++ = 0x6C010016;
                    v = (QVec *)p;
                    p = (u32 *)(v + 1);
                    vu0AddVector(v, &w, &s->m[3]);
                    p = t2f3_ref(p, 0x3000001A, (u32)&s->f54[k]);
                    p = func_002F4370(p);
                }
            }
        }
    }
    SPR(u32 *, 0x158) = p;
}
