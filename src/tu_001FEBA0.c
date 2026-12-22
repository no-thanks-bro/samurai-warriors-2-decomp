/* tu_001FEBA0: written from scratch as a staging file (batch 204), promoted in batch 205.
   The file map's row 0x1FEBA0-0x204B00 (16 functions); .rodata 0x37BB40-0x37BB80 (the two
   jump tables of func_00204350) comes from this C object; .bss 0x583100-0x583570 (the HUD
   block D_00583100 and D_00583498 / D_005834C4 / D_005834C8) and .data 0x369130-0x369150
   stay extern; boundary: docs/notes/batch204.md, "Unit boundary".

   The battle HUD's frame set-up and draw. Each of the two frames has a packet buffer of
   0xDDD0 bytes (T1FEBuf, func_00102D80(0x10, 0xDDD0) in func_00204350; D_00583100.buf[k],
   the one being built = D_005833E0[SPR 0x150]); other units write their parts of it
   (tu_00250FD0 the markers at 0x0000, tu_00268030 at 0x8010, tu_00260250 one part per
   player at 0x83D0 / 0x9010), this unit the caption sprites at 0x9C50 (func_00202100), the
   score / gauge sprites from 0x9CF0 on and the frame at 0xD4B0..0xDDD0. func_00204350
   sets everything up at the start of a battle, func_00204730 frees the buffers,
   func_00204A20 builds the frame (func_00204790) and sends it (func_00105040).
   All data is extern. */

#include "common.h"
#include "types.h"          /* Chara D_00484350, Big4E5BE0 D_004E5BE0, D_004E2F70, D_004E2DC0,
                               D_004E2DC8, D_004E2DF0, func_001051D0, func_00105310,
                               func_00107040 */
#include "macros.h"         /* SPR, SCE_GS_SET_* */
#include "tu_00104290.h"  /* the packet functions (batch 257) */
#include "linkdata.h"       /* func_00102D80, func_00102E90 */
#include "cmnparts.h"       /* CpObj, func_001AF930, func_001B2CE0 */
#include "vu0.h"            /* vu0CopyVector, vu0FTOI4Vector, vu0Micro70, vu0ApplyMatrix (func_001FF360) */
#include "font.h"           /* D_0047C0A4 .., func_00146630, func_001471D0 */
#include "tu_00250FD0.h"    /* func_00252270, func_002525D0, func_00253700, func_00253AD0,
                               func_00254940, func_00254AB0 */

/* ---- types ---- */

/* GIF tag (func_00105190) and one A+D pair */
typedef struct {
    u64 tag[2];         /* 0x00 */
    u64 val;            /* 0x10 */
    u64 reg;            /* 0x18 */
} T1FEHdr;              /* 0x20 */

/* textured sprite (tu_00250FD0.c's T250Quad): texture header (func_00105910), RGBAQ,
   UV / XYZ2 twice */
typedef struct {
    u64 hdr[4];         /* 0x00 */
    u64 rgbaq;          /* 0x20 */
    u64 uv0;            /* 0x28 */
    u64 xyz0;           /* 0x30 */
    u64 uv1;            /* 0x38 */
    u64 xyz1;           /* 0x40 */
    u64 pad48;
} T1FEQuad;             /* 0x50 */

/* textured strip of four vertices (func_00105B60) */
typedef struct {
    u64 hdr[4];         /* 0x00 */
    u64 rgbaq;          /* 0x20 */
    struct {
        u64 uv;
        u64 xyz;
    } v[4];             /* 0x28 */
    u64 pad68;
} T1FEStrip;            /* 0x70 */

/* a player's gauge sprites: the frame (left, middle, right) and two fill bars */
typedef struct {
    T1FEQuad fr[3];     /* 0x000 */
    T1FEQuad bar[2];    /* 0x0F0 */
} T1FEGq;               /* 0x190 */

/* a player's score panel (func_00202440): a frame of three parts (image 0x3F22), two rows of
   three count sprites (0x3EF7) and an ALPHA block after each row */
typedef struct {
    T1FEQuad fr[3];     /* 0x000 */
    T1FEQuad a[3];      /* 0x0F0 */
    T1FEHdr h0;         /* 0x1E0 */
    T1FEQuad b[3];      /* 0x200 */
    T1FEHdr h1;         /* 0x2F0 */
} T1FESc;               /* 0x310 */

/* one frame's packet buffer */
typedef struct {
    u8 pad0000[0x8010];         /* 0x0000 tu_00250FD0's T250Buf */
    u8 f8010[0x83D0 - 0x8010];  /* 0x8010 tu_00268030's part (func_00268130) */
    u8 f83D0[2][0xC40];         /* 0x83D0 tu_00260250's part, per player */
    T1FEQuad f9C50[2];          /* 0x9C50 the caption (func_00202100) */
    T1FESc f9CF0[2];            /* 0x9CF0 a score panel per player (func_00202440) */
    u8 padA310[0xD190 - 0xA310];
    T1FEGq fD190[2];            /* 0xD190 a gauge per player (func_00203970) */
    T1FEQuad fD4B0[9][2];       /* 0xD4B0 two sprites over each fDA50[j] (func_001FEBA0) */
    T1FEQuad fDA50[9];          /* 0xDA50 */
    T1FEHdr fDD20;              /* 0xDD20 */
    T1FEStrip fDD40;            /* 0xDD40 */
    T1FEHdr fDDB0;              /* 0xDDB0 */
} T1FEBuf;                      /* 0xDDD0 */

/* a player's gauge state (func_00203970) */
typedef struct {
    int f00;            /* 0x00 */
    int f04;            /* 0x04 */
    int f08;            /* 0x08 */
    u8 f0C;             /* 0x0C */
    u8 f0D;             /* 0x0D */
    u8 f0E;             /* 0x0E */
    u8 f0F;             /* 0x0F */
    u8 f10;             /* 0x10 */
    u8 pad11[3];
} T1FEGauge;            /* 0x14 */

/* the HUD block at 0x583100 (tu_00250FD0.c's T250Hud; other units use the rest) */
typedef struct {
    CpObj cp[2];        /* 0x000 a parts object per player (func_00268130, func_001AF930) */
    T1FEBuf *buf[2];    /* 0x2E0 the two frames' buffers (= D_005833E0) */
    u8 pad2E8[0x440 - 0x2E8];   /* 0x2E8 tu_00250FD0's T250St, tu_00268030's D_00583488,
                                   this unit's D_00583498 / D_005834C4 / D_005834C8 */
    T1FEGauge g[2];     /* 0x440 a gauge per player (func_00203970; tu_00151020.c's Rec14
                           view starts at +4) */
    u8 pad468[8];
} T1FEHud;              /* 0x470 */

/* D_005834C8: the score counters (func_00203690) */
typedef struct {
    int f00;            /* 0x00 frames left (60) */
    int base[3];        /* 0x04 the counts at the last reset */
    int cur[3];         /* 0x10 the counts now */
    u8 f1C;             /* 0x1C which count moved 5% (1..3), 0 = none */
} T1FEScore;

/* D_00583498 (inside the HUD block at +0x398; cleared by func_001FEBA0) */
typedef struct {
    int f00;            /* 0x00 */
    s16 f04[9];         /* 0x04 */
    s16 f16[9];         /* 0x16 */
    u8 f28[4];          /* 0x28 */
} T1FESt;               /* 0x2C */

/* a D_004E5BE0.e[] record (Obj4F5940, 0xC0) */
typedef struct {
    u8 pad00[0xB8];
    u32 fB8;            /* 0xB8 flags (1: active) */
    u8 padBC[4];
} T1FEE;
#define T1FE_E(i) ((T1FEE *)&D_004E5BE0.e[i])

/* the map-entry block D_004C7970 (sc_ctrl.c's ScEnts, 0x1730) as this unit reads it */
typedef struct {
    u8 pad00[0x70];
    u8 f70[0x100];      /* 0x70 the entry's text */
} T1FEEnt;              /* 0x170 */
typedef struct {
    T1FEEnt e[16];      /* 0x0000 */
    u32 f1700;          /* 0x1700 */
    u32 f1704[8];       /* 0x1704 */
    u32 f1724;          /* 0x1724 the entry whose caption is shown (< 16: in use) */
    u32 f1728;          /* 0x1728 */
    u8 pad172C[4];
} T1FEEnts;             /* 0x1730 */

#define T1FE_X(v) ((v) * 16 + 0x7000)
#define T1FE_Y(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
/* a y in 640 x 480 units scaled to the 448-line screen (PartsSugo6.c's PS_SY) */
#define T1FE_SY(y) ((y) * 640 / 480 * 448 / 512)
#define T1FE_Y8(v) ((v) * 8 + 0x7900)
/* the GS ALPHA register: A, B, C, D (2 bits each), FIX at bit 32 */
#define T1FE_ALPHA(a, b, c, d, fix) ((u64)(a) | ((u64)(b) << 2) | ((u64)(c) << 4) | \
    ((u64)(d) << 6) | ((u64)(fix) << 32))
/* an ST word from two float constants through f32 locals (MiniMap.c's MN_ST / MN_ST2) */
#define T1FE_ST(s, t) ((u64)*(u32 *)&(s) | ((u64)*(u32 *)&(t) << 32))
#define T1FE_ST2(a, b) (su = (a), tv = (b), T1FE_ST(su, tv))
/* func_001FEBA0's tail: the UV words of sprite j and of the two sprites over it */
#define T1FE_UVJ(j, u0, u1) \
    q = &b->fDA50[j]; \
    q->uv0 = SCE_GS_SET_UV(u0, 0xE08); \
    q->uv1 = SCE_GS_SET_UV(u1, 0xFF8); \
    b->fD4B0[j][0].uv0 = q->uv0; \
    b->fD4B0[j][0].uv1 = q->uv1; \
    b->fD4B0[j][1].uv0 = q->uv0; \
    b->fD4B0[j][1].uv1 = q->uv1

/* count k of the game state, 0 when there are not that many; read again each time */
#define T1FE_CNTV(k) (*(volatile u32 *)D_004E2F84 <= (k) ? 0 : D_004E2F88[k])
/* count k of the game state, 0 when there are not that many */
#define T1FE_CNT(k) ((k) < D_004E2F84[0] ? D_004E2F88[k] : 0)
/* the scratchpad LCG (0x7000015C; PartsSugo6.c's ps_rand) */
static inline u32 t1fe_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}
/* func_00201470: an XYZ2 word at depth 0xFFFE from x and a 448-line y; a grey RGBAQ */
#define T1FE_XYZ(x, y) SCE_GS_SET_XYZ(T1FE_X(x), T1FE_Y8(y), 0xFFFE)
#define T1FE_GREY(c) SCE_GS_SET_RGBAQ(c, c, c, 0, 0x3F800000)

/* ---- data ---- */

extern T1FEEnts D_004C7970;     /* .bss (sc_ctrl.c) */
extern u8 D_004E5973[];         /* .bss (StateBattle.c) */
extern u8 D_004E5A9B[];
extern u8 D_004E5BC3[];
extern s16 D_0036913E[];        /* .data: the places of the two digits (func_00201470) */
extern s16 D_00369140[];

extern T1FEHud D_00583100;
extern T1FEBuf *D_005833E0[];   /* = D_00583100.buf; no size: not gp-relative */
extern T1FESt D_00583498;       /* .bss */
extern int D_005834C4[];        /* .bss */
extern T1FEScore D_005834C8;    /* .bss */
extern u8 D_004E5BD8[];         /* .bss */
extern u8 D_00377CD0[][4];       /* .rodata: the side colours (tu_00250FD0.c) */
extern u64 D_004E3070[];        /* .bss texture pack handles (cmnparts.c CpTex) */
extern u64 D_004E3080[];
extern u32 D_004E2F84[];        /* game-state words: the number of counts */
extern int D_004E2F88[];        /* game-state words: the counts */

/* ---- other units' functions ---- */

void func_001BF250(int f);                      /* tu_001B5390.c */
void func_00244890(int id, int a1, int a2, int a3, int a4); /* SeManager.c: a sound */
void func_00262770(void *p, int k);             /* tu_00260250 */
void func_002645E0(void *p, int k);             /* tu_00260250.c */
void func_00264A70(void *p, T1FEE *e);          /* tu_00260250 */
void func_00265BD0(void *p, int k);             /* tu_00260250.c */
void func_00267350(void *p, T1FEE *e);          /* tu_00260250 */
void func_00268130(void *p, CpObj *o);          /* tu_00268030 (C since batch 215) */
void func_00268A00(void);                       /* tu_00268030 (asm) */
void func_002691D0(int k);                      /* tu_002691D0.c */
void func_002696A0(int k);                      /* tu_002691D0 */
void func_0026AA90(int k, int a);               /* tu_002691D0.c */
void func_0026B060(int k, int a);
void func_0026B6D0(int k);
void func_0026EBA0(int k);
void func_0026F750(int k);
void func_002706D0(int k);
void func_00270910(int k);
void func_00270C00(int k);
void func_00273AA0(int k);
void func_00276A30(int k);
void func_00276CA0(int k);
void func_00277330(int k);

/* min.s through asm (as StgTexture.c's st_min) */
static inline f32 t1fe_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* ---- this unit's functions ---- */

static void func_001FEBA0(void);
static void func_001FF2D0(void);
static void func_001FF360(void);
void func_00201470(u8 a, u8 lv, int b2, int c2);
static void func_00201FA0(void);
static void func_00202090(void);
static void func_00202100(void);
static void func_00202440(int k, int x, int y);
static void func_00202CA0(int k, int x, int y);
void func_00203690(int reset);
void func_00203970(int k);
static void func_00203E20(int k);
void func_00204350(void);
void func_00204730(void);
static void func_00204790(void);
void func_00204A20(void);

/* ---- functions ---- */

/* func_001FEBA0: clears D_00583498 and sets up the frame's own sprites in both buffers: the
   two ALPHA blocks fDDB0 / fDD20, the strip fDD40 (image 0x3F2B), the nine sprites fDA50[j]
   (image 0x3F0B for j < 7, else 0x3EEE) with two half-transparent sprites fD4B0[j][m] over each
   (alpha 0x40 - 0x20 * m), the vertices written and cleared, then the UV words of j = 0..6.
   Match (batch 205, 7 runs): `const` pointers for both globals, the locals declared b, m, t,
   r, q, j and the head's 9-loop counting with j (a later web of j: the buffer loop's j then
   takes s3 below the compiler's IVs); every other spelling was right at the first compile. */
//@ func_001FEBA0 0x1feba0
static void func_001FEBA0(void) {
    T1FESt *const s = &D_00583498;
    T1FEHud *const h = &D_00583100;
    int i;
    T1FEBuf *b;
    int m;
    T1FEHdr *t;
    T1FEStrip *r;
    T1FEQuad *q;
    int j;
    f32 su;
    f32 tv;
    s->f00 = 0;
    for (i = 0; i < 4; i++) {
        s->f28[i] = 0;
    }
    for (j = 0; j < 9; j++) {
        s->f04[j] = 0;
        s->f16[j] = 0;
    }
    for (i = 0; i < 2; i++) {
        b = h->buf[i];
        t = &b->fDDB0;
        func_00105190(t->tag);
        t->val = T1FE_ALPHA(0, 1, 0, 1, 0x80);
        t->reg = 0x43;
        t = &b->fDD20;
        func_00105190(t->tag);
        t->val = T1FE_ALPHA(0, 2, 0, 1, 0);
        t->reg = 0x43;
        r = &b->fDD40;
        func_00105B60(r->hdr, func_00107040(D_004E3070[0], 0x3F2B), 1);
        r->rgbaq = SCE_GS_SET_RGBAQ(0x40, 0x40, 0x40, 0x40, 0x3F800000);
        r->v[0].uv = T1FE_ST2(0.328125f, 0.75f);
        r->v[1].uv = T1FE_ST2(0.390625f, 0.75f);
        r->v[2].uv = T1FE_ST2(0.328125f, 0.875f);
        r->v[3].uv = T1FE_ST2(0.390625f, 0.875f);
        r->v[0].xyz = 0;
        r->v[1].xyz = 0;
        r->v[2].xyz = 0;
        r->v[3].xyz = 0;
        for (j = 0; j < 9; j++) {
            q = &b->fDA50[j];
            if (j < 7) {
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F0B), 0);
            } else {
                func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EEE), 0);
            }
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            q->uv0 = SCE_GS_SET_UV(0x808, 0xE08);
            q->uv1 = SCE_GS_SET_UV(0x988, 0xFF8);
            q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0), T1FE_Y(0), 0xFFFE);
            q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(0), T1FE_Y(0), 0xFFFE);
            q->xyz0 = 0;
            q->xyz1 = 0;
            for (m = 0; m < 2; m++) {
                q = &b->fD4B0[j][m];
                if (j < 7) {
                    func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F0B), 0);
                } else {
                    func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EEE), 0);
                }
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x40 - m * 0x20, 0x3F800000);
                q->uv0 = SCE_GS_SET_UV(0x808, 0xE08);
                q->uv1 = SCE_GS_SET_UV(0x988, 0xFF8);
                q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0), T1FE_Y(0), 0xFFFE);
                q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(0), T1FE_Y(0), 0xFFFE);
                q->xyz0 = 0;
                q->xyz1 = 0;
            }
        }
        T1FE_UVJ(0, 0x808, 0x988);
        T1FE_UVJ(1, 0x988, 0xB08);
        T1FE_UVJ(2, 0xB08, 0xC88);
        T1FE_UVJ(3, 0x988, 0xB08);
        T1FE_UVJ(4, 0x808, 0x988);
        T1FE_UVJ(5, 0xC88, 0xE08);
        T1FE_UVJ(6, 0xE08, 0xF88);
    }
}

//@ func_001FF2D0 0x1ff2d0
static void func_001FF2D0(void) {
    int i;
    u32 j;
    T1FEQuad *q;
    for (i = 0; i < 2; i++) {
        T1FEBuf *b = D_00583100.buf[i];
        T1FEStrip *s = &b->fDD40;
        s->v[0].xyz = 0;
        s->v[1].xyz = 0;
        s->v[2].xyz = 0;
        s->v[3].xyz = 0;
        for (j = 0; (int)j < 9; j++) {
            q = &b->fDA50[j];
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = &b->fD4B0[j][0];
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = &b->fD4B0[j][1];
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
    }
}

/* a GS point before its XYZ word */
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) T1FEIVec;
extern s16 D_00369130[];        /* .data: the places of the nine sprites (x) */

/* screen position -> GS XYZ (MiniMap.c's mn_scr / mn_xyz) */
static inline u64 t1fe_scr(QVec *s) {
    T1FEIVec i;
    QVec b;
    vu0CopyVector(&b, s);
    b.x += 1792.0f;
    b.y += 1936.0f;
    b.z = 65534.0f - b.z;
    vu0FTOI4Vector(&i, &b);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}
static inline u64 t1fe_pt(QVec *p) {
    QVec v;
    vu0CopyVector(&v, p);
    v.y = 0.5f * (f32)(1.1666666f * v.y);
    return t1fe_scr(&v);
}
/* v kept inside lo .. hi with the EE's max.s / min.s (PartsSugo6.c's psp_clamp) */
static inline f32 t1fe_clamp(f32 v, f32 lo, f32 hi) {
    f32 r;
    __asm__ __volatile__(VU0_NR
        "max.s %0, %1, %2\n"
        "min.s %0, %0, %3\n"
        VU0_RE : "=f"(r) : "f"(v), "f"(lo), "f"(hi));
    return r;
}
/* the strip's four corners: the centre cx, cy and the turned half diagonal r */
#define T1FE_CORNER(k, px, py) \
    v.x = px; \
    v.y = py; \
    v.z = 0.0f; \
    v.w = 0.0f; \
    p->v[k].xyz = t1fe_pt(&v)
#define T1FE_TURN(size) \
    r.x = size; \
    r.y = 0.0f; \
    r.z = size; \
    r.w = 1.0f; \
    vu0Micro70(mat, (void *)0x70000000, ang); \
    vu0ApplyMatrix(&r, mat, &r); \
    p = &b->fDD40; \
    T1FE_CORNER(0, x - r.x, y - r.z); \
    T1FE_CORNER(1, x + r.z, y - r.x); \
    T1FE_CORNER(2, x - r.z, y + r.x); \
    T1FE_CORNER(3, x + r.x, y + r.z)
/* sprite q's corners: x, y (480 lines) and its size on the screen */
#define T1FE_BOX(w, h) \
    q->xyz0 = T1FE_XYZ((int)x, T1FE_SY((int)y)); \
    q->xyz1 = T1FE_XYZ((int)(w + x), h)
/* the two sprites over sprite j hidden */
#define T1FE_HIDE(j) \
    for (m = 0; m < 2; m++) { \
        q = &b->fD4B0[j][m]; \
        q->xyz0 = 0; \
        q->xyz1 = 0; \
    }
/* from the random place of sprite j to its own */
#define T1FE_MOVE(u, tx, ty) \
    x = u * (f32)(tx) + (f32)s->f04[j] * (1.0f - u); \
    y = ty * u + (f32)s->f16[j] * (1.0f - u)
#define T1FE_LATE(m) MIN(t + 1 + (m), 200)

/* Draws the big number's animation each frame, backwards from D_00583498.f00 = 200 frames: the
   pieces gather from their random places (func_00201470), the digits shrink into place, a
   turning strip passes over them, then the pieces scatter and the digits fade out; the messages
   at 160 and 60 */
//@ func_001FF360 0x1ff360
static void func_001FF360(void) {
    T1FESt *const s = &D_00583498;
    int t = s->f00;
    T1FEBuf *b;
    int n;
    int j;
    int m;
    T1FEQuad *q;
    T1FEStrip *p;
    f32 f;
    f32 g;
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    f32 ang;
    int a;
    int c;
    QVec r;
    QVec v;
    QVec mat[4];

    if (t <= 0) {
        func_001FF2D0();
        return;
    }
    s->f00 = t - 1;
    b = D_005833E0[SPR(int, 0x150)];
    n = s->f28[0] >= 10 ? 9 : 8;
    if (t == 160) {
        if (s->f28[2] == 1) {
            func_00253490(s->f28[3], s->f28[3]);
            s->f28[2] = 0;
        } else if (s->f28[1] == 1) {
            func_002535C0(s->f28[3], s->f28[3]);
            s->f28[1] = 0;
        }
    }
    if (t == 60 && s->f28[1] == 1) {
        func_002535C0(s->f28[3], s->f28[3]);
        s->f28[1] = 0;
    }
    if (t <= 40) { /* the digits fade out, the pieces are transparent */
        f = (f32)(40 - t) / 40.0f;
        a = (int)(128.0f * (1.0f - f * f));
        for (j = 7; n > j; j++) {
            q = &b->fDA50[j];
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
            for (m = 0; m < 2; m++) {
                g = 1.0f - (f32)(40 - T1FE_LATE(m)) / 40.0f;
                c = (int)(g * (f32)(0x80 - m * 0x30));
                q->rgbaq = SCE_GS_SET_RGBAQ(c, c, c, c, 0x3F800000);
            }
        }
        x = (f32)D_00369130[8] - 73.0f;
        y = 209.5f;
        a = (int)(128.0f * (1.0f - f));
        ang = 3.1415927f * (360.0f * f - 180.0f) / 180.0f;
        /* the strip turns half a round while it grows and fades out */
        T1FE_TURN(96.0f * f);
        p->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        for (j = 0; j < 7; j++) {
            q = &b->fDA50[j];
            x = (f32)s->f04[j];
            y = (f32)s->f16[j];
            q->rgbaq = T1FE_GREY(0x80);
            T1FE_BOX(34.0f, T1FE_SY((int)y) + 0x34);
            T1FE_HIDE(j)
        }
    } else if (t <= 60) { /* the pieces fly apart, the digits slide left */
        f = 1.0f - (f32)(60 - t) / 20.0f;
        a = (int)(128.0f * f);
        for (j = 0; j < 7; j++) {
            q = &b->fDA50[j];
            T1FE_MOVE(f, D_00369130[j], 196.0f);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
            T1FE_BOX(34.0f, T1FE_SY((int)y) + 0x34);
            for (m = 0; m < 2; m++) {
                g = 1.0f - (f32)(60 - T1FE_LATE(m)) / 20.0f;
                T1FE_MOVE(g, D_00369130[j], 196.0f);
                q = &b->fD4B0[j][m];
                c = (int)(g * (f32)(0x80 - m * 0x30));
                q->rgbaq = SCE_GS_SET_RGBAQ(c, c, c, c, 0x3F800000);
                T1FE_BOX(34.0f, T1FE_SY((int)y) + 0x34);
            }
        }
        for (j = 7; n > j; j++) {
            q = &b->fDA50[j];
            g = t1fe_clamp(2.0f * (1.0f - f), 0.0f, 1.0f);
            x = (f32)D_00369130[j] - 73.0f * g;
            y = 176.0f;
            w = 56.0f;
            h = 67.0f;
            T1FE_BOX(w, T1FE_SY((int)h) + T1FE_SY((int)y));
            T1FE_HIDE(j)
        }
    } else if (t <= 120) { /* the number stands still */
        p = &b->fDD40;
        p->v[0].xyz = 0;
        p->v[1].xyz = 0;
        p->v[2].xyz = 0;
        p->v[3].xyz = 0;
    } else if (t <= 160) { /* the strip turns and slides over the digits */
        f = (f32)(160 - t) / 40.0f;
        x = (f32)D_00369130[8] * (1.0f - f) + (f32)D_00369130[1] * f;
        y = 216.0f;
        a = (int)(128.0f * (1.0f - f * f));
        ang = 3.1415927f * (360.0f * f - 180.0f) / 180.0f;
        T1FE_TURN(160.0f);
        p->rgbaq = SCE_GS_SET_RGBAQ(0x40, 0x40, 0x40, a, 0x3F800000);
        for (j = 7; n > j; j++) {
            q = &b->fDA50[j];
            x = (f32)D_00369130[j];
            y = 176.0f;
            w = 56.0f;
            h = 67.0f;
            T1FE_BOX(w, T1FE_SY((int)h) + T1FE_SY((int)y));
            T1FE_HIDE(j)
        }
    } else if (t <= 180) { /* the digits shrink into place, the pieces slide home */
        f = (f32)(180 - t) / 20.0f;
        a = (int)(128.0f * f);
        for (j = 7; n > j; j++) {
            q = &b->fDA50[j];
            T1FE_MOVE(f, D_00369130[j], 176.0f);
            w = 56.0f + 224.0f * (1.0f - f);
            h = 67.0f + 268.0f * (1.0f - f);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
            T1FE_BOX(w, T1FE_SY((int)h) + T1FE_SY((int)y));
            for (m = 0; m < 2; m++) {
                g = (f32)(180 - T1FE_LATE(m)) / 20.0f;
                T1FE_MOVE(g, D_00369130[j], 176.0f);
                q = &b->fD4B0[j][m];
                c = (int)(f * (f32)(0x80 - m * 0x30));
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, c, 0x3F800000);
                w = 56.0f + 224.0f * (1.0f - f);
                h = 67.0f + 268.0f * (1.0f - f);
                T1FE_BOX(w, T1FE_SY((int)h) + T1FE_SY((int)y));
            }
        }
        for (j = 0; j < 7; j++) {
            q = &b->fDA50[j];
            g = t1fe_clamp(1.0f - 2.0f * f, 0.0f, 1.0f);
            x = (f32)D_00369130[j] + 60.0f * g;
            y = 196.0f;
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            T1FE_BOX(34.0f, T1FE_SY((int)y) + 0x34);
            T1FE_HIDE(j)
        }
    } else if (t <= 200) { /* the pieces gather 60 to the right of their places */
        f = (f32)(200 - t) / 20.0f;
        a = (int)(128.0f * f);
        for (j = 0; j < 7; j++) {
            q = &b->fDA50[j];
            T1FE_MOVE(f, D_00369130[j] + 60, 196.0f);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
            T1FE_BOX(34.0f, T1FE_SY((int)y) + 0x34);
            for (m = 0; m < 2; m++) {
                g = (f32)(200 - T1FE_LATE(m)) / 20.0f;
                T1FE_MOVE(g, D_00369130[j] + 60, 196.0f);
                q = &b->fD4B0[j][1 - m];
                c = (int)(g * (f32)(0x80 - m * 0x30));
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, c, 0x3F800000);
                T1FE_BOX(34.0f, T1FE_SY((int)y) + 0x34);
            }
        }
    }
}

/* func_00201470 (a, lv, b2, c2): the start of the big number (sound 7; s->f28 = lv + 1, c2 != 0,
   b2 != 0, a; s->f00 = 200 frames): sprites 0..6 get random places (x in -100..99, a negative
   one turned into 448 - x; y the same with 384), 7 and 8 (the digits) theirs from .data, at y
   -92; then in both buffers the strip is cleared, sprites 0..6 (0x22 x 0x34) and the two shadows
   over each (grey 0x80 - 0x30 * m) placed, the tens (or the only) digit in 7 and the ones in 8
   (hidden below 10); digit d at u = d % 5 * 40 + 200, v = d / 5 * 48 (0x28 x 0x30 texels), the
   sprite 0x118 x 0x186. Batch 207, first draft 88.5%: the digit's u / v written in both arms of
   the tens test (the original has them twice); the head stores in the order f28[0], f28[1],
   f28[3], f28[2], f00 (perm sweep, 97.9%); b declared before i (the outer counter then takes
   t8, b t9). */
//@ func_00201470 0x201470
void func_00201470(u8 a, u8 lv, int b2, int c2) {
    T1FESt *const s = &D_00583498;
    T1FEHud *const h = &D_00583100;
    T1FEBuf *b;
    int i;
    int j;
    int m;
    T1FEQuad *q;
    T1FEStrip *r;
    int d;
    int u;
    int v;
    func_00244890(7, 0, 0x2CDC, 0x2CDC, 0x1000);
    s->f28[0] = lv + 1;
    s->f28[1] = c2 != 0;
    s->f28[3] = a;
    s->f28[2] = b2 != 0;
    s->f00 = 200;
    for (j = 0; j < 7; j++) {
        s->f04[j] = t1fe_rand() % 200 - 100;
        if (s->f04[j] < 0) {
            s->f04[j] = 0x1C0 - s->f04[j];
        }
        s->f16[j] = t1fe_rand() % 200 - 100;
        if (s->f16[j] < 0) {
            s->f16[j] = 0x180 - s->f16[j];
        }
    }
    s->f04[7] = D_0036913E[0];
    s->f16[7] = -0x5C;
    s->f16[8] = -0x5C;
    s->f04[8] = D_00369140[0];
    for (i = 0; i < 2; i++) {
        b = h->buf[i];
        r = &b->fDD40;
        r->v[0].xyz = 0;
        r->v[1].xyz = 0;
        r->v[2].xyz = 0;
        r->v[3].xyz = 0;
        for (j = 0; j < 7; j++) {
            q = &b->fDA50[j];
            q->rgbaq = T1FE_GREY(0x80);
            q->xyz0 = T1FE_XYZ(s->f04[j], T1FE_SY(s->f16[j]));
            q->xyz1 = T1FE_XYZ(s->f04[j] + 0x22, T1FE_SY(s->f16[j]) + 0x34);
            for (m = 0; m < 2; m++) {
                q = &b->fD4B0[j][m];
                q->rgbaq = T1FE_GREY(0x80 - m * 0x30);
                q->xyz0 = T1FE_XYZ(s->f04[j], T1FE_SY(s->f16[j]));
                q->xyz1 = T1FE_XYZ(s->f04[j] + 0x22, T1FE_SY(s->f16[j]) + 0x34);
            }
        }
        q = &b->fDA50[7];
        if (s->f28[0] >= 10) {
            d = s->f28[0] / 10;
            u = d % 5 * 40 + 200;
            v = d / 5 * 48;
        } else {
            d = s->f28[0] % 10;
            u = d % 5 * 40 + 200;
            v = d / 5 * 48;
        }
        q->rgbaq = T1FE_GREY(0x80);
        q->xyz0 = T1FE_XYZ(s->f04[7], T1FE_SY(s->f16[7]));
        q->xyz1 = T1FE_XYZ(s->f04[7] + 0x118, T1FE_SY(s->f16[7]) + 0x186);
        q->uv0 = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
        q->uv1 = SCE_GS_SET_UV((u + 40) << 4 | 8, (v + 48) << 4 | 8);
        for (m = 0; m < 2; m++) {
            q = &b->fD4B0[7][m];
            q->rgbaq = T1FE_GREY(0x80 - m * 0x30);
            q->xyz0 = T1FE_XYZ(s->f04[7], T1FE_SY(s->f16[7]));
            q->xyz1 = T1FE_XYZ(s->f04[7] + 0x118, T1FE_SY(s->f16[7]) + 0x186);
            q->uv0 = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
            q->uv1 = SCE_GS_SET_UV((u + 40) << 4 | 8, (v + 48) << 4 | 8);
        }
        if (s->f28[0] >= 10) {
            d = s->f28[0] % 10;
            u = d % 5 * 40 + 200;
            v = d / 5 * 48;
            q = &b->fDA50[8];
            q->rgbaq = T1FE_GREY(0x80);
            q->xyz0 = T1FE_XYZ(s->f04[8], T1FE_SY(s->f16[8]));
            q->xyz1 = T1FE_XYZ(s->f04[8] + 0x118, T1FE_SY(s->f16[8]) + 0x186);
            q->uv0 = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
            q->uv1 = SCE_GS_SET_UV((u + 40) << 4 | 8, (v + 48) << 4 | 8);
            for (m = 0; m < 2; m++) {
                q = &b->fD4B0[8][m];
                q->rgbaq = T1FE_GREY(0x80 - m * 0x30);
                q->xyz0 = T1FE_XYZ(s->f04[8], T1FE_SY(s->f16[8]));
                q->xyz1 = T1FE_XYZ(s->f04[8] + 0x118, T1FE_SY(s->f16[8]) + 0x186);
                q->uv0 = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
                q->uv1 = SCE_GS_SET_UV((u + 40) << 4 | 8, (v + 48) << 4 | 8);
            }
        } else {
            q = &b->fDA50[8];
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = &b->fD4B0[8][0];
            q->xyz0 = 0;
            q->xyz1 = 0;
            q = &b->fD4B0[8][1];
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
    }
}

//@ func_00201FA0 0x201fa0
static void func_00201FA0(void) {
    T1FEHud *const h = &D_00583100;
    int i;
    T1FEQuad *q;
    D_005834C4[0] = 0;
    for (i = 0; i < 2; i++) {
        q = &h->buf[i]->f9C50[0];
        func_00105910(q->hdr, func_00107040(D_004E3080[0], 0x3F97), 0);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x60, 0x3F800000);
        q->xyz0 = 0;
        q->xyz1 = 0;
        q = &h->buf[i]->f9C50[1];
        func_00105910(q->hdr, func_00107040(D_004E3080[0], 0x3F97), 0);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x60, 0x3F800000);
        q->xyz0 = 0;
        q->xyz1 = 0;
    }
}

/* hides the caption sprites (func_00202100) in both frame buffers */
//@ func_00202090 0x202090
static void func_00202090(void) {
    T1FEHud *const h = &D_00583100;
    T1FEQuad *q;
    D_005834C4[0] = 0;
    q = &h->buf[0]->f9C50[0];
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &h->buf[0]->f9C50[1];
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &h->buf[1]->f9C50[0];
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &h->buf[1]->f9C50[1];
    q->xyz0 = 0;
    q->xyz1 = 0;
}

/* draws the caption of the current map entry (D_004C7970.f1724 < 16): its text right-aligned at
   x 0x1F0 (font size 14, colour words 6), then the two caption sprites of the frame's buffer
   left of it (y 0xB8 with two players, else 0x12C); func_00202090 clears the sprites when there
   is none or, with two players, while one of the bytes D_004E5973 / D_004E5A9B / D_004E5BC3 is
   set */
//@ func_00202100 0x202100
static void func_00202100(void) {
    T1FEBuf *b = D_005833E0[SPR(int, 0x150)];
    T1FEEnts *const d = &D_004C7970;
    u32 k = d->f1724;
    u8 *msg;
    int w;
    int x;
    int y;
    T1FEQuad *q;
    if (k >= 16) {
        func_00202090();
        return;
    }
    if (D_004E2F70[0] & 2) {
        if (D_004E5973[0] || D_004E5A9B[0] || D_004E5BC3[0]) {
            func_00202090();
            return;
        }
    }
    msg = d->e[k].f70;
    D_0047C0C0[0] = 14.0f;
    D_0047C0C4[0] = 14.0f;
    w = func_001471D0(msg, NULL, NULL);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    if (D_004E2F70[0] & 2) {
        x = 0x1F0 - w;
        func_00146630(msg, x, 0xB8, 1, NULL);
        y = 0xD2;
    } else {
        x = 0x1F0 - w;
        func_00146630(msg, x, 0x12C, 1, NULL);
        y = 0x158;
    }
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    q = &b->f9C50[0];
    q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(x), T1FE_Y(y), 0xFFFE);
    q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(0x200), T1FE_Y(y + 0x20), 0xFFFE);
    q->uv0 = SCE_GS_SET_UV(0x488, 0x4C8);
    q->uv1 = SCE_GS_SET_UV(0x4F8, 0x688);
    q = &b->f9C50[1];
    q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0x1A8 - w), T1FE_Y(y), 0xFFFE);
    q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(x), T1FE_Y(y + 0x20), 0xFFFE);
    q->uv0 = SCE_GS_SET_UV(0x8, 0x4C8);
    q->uv1 = SCE_GS_SET_UV(0x488, 0x688);
}

/* func_00202440: player k's score panel at screen (x, y) (x = y = -1: set up but hidden):
   resets the score counters D_005834C8 (as func_00203690(1)), then in both frame buffers the
   three frame parts (image 0x3F22) and the two rows of three count sprites (0x3EF7; colours
   by row position n: blue, red, yellow), each row followed by its ALPHA block. The y of each
   row is scaled by 7 / 6 (1.1666666f) first. Match (batch 205, 3 runs): the locals declared
   h, i, hide, y0, y1, q, q2, n, t (i before hide puts hide in the lower stack slot, n after
   q2 gives n s4); the colour by a switch (an if chain: 92%). */
//@ func_00202440 0x202440
static void func_00202440(int k, int x, int y) {
    T1FEScore *const s = &D_005834C8;
    T1FEHud *const h = &D_00583100;
    int i;
    int hide;
    int y0;
    int y1;
    T1FEQuad *q;
    T1FEQuad *q2;
    int n;
    T1FEHdr *t;
    hide = 0;
    if (x == -1 && y == -1) {
        hide = 1;
    }
    s->f00 = 60;
    s->f1C = 0;
    s->cur[0] = T1FE_CNTV(0);
    s->cur[1] = T1FE_CNTV(1);
    s->cur[2] = T1FE_CNTV(2);
    s->base[0] = T1FE_CNTV(0);
    s->base[1] = T1FE_CNTV(1);
    s->base[2] = T1FE_CNTV(2);
    y0 = (int)(1.1666666f * (f32)y);
    y1 = (int)(1.1666666f * (f32)(y + 4));
    for (i = 0; i < 2; i++) {
        q = &h->buf[i]->f9CF0[k].fr[0];
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F22), 0);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        q->uv0 = SCE_GS_SET_UV(0x1308, 0xB08);
        q->uv1 = SCE_GS_SET_UV(0x13E8, 0xC08);
        q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(x), T1FE_Y(y0), 0xFFFE);
        q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(x + 0xE), T1FE_Y(y0 + 0x12), 0xFFFE);
        if (hide) {
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
        q = &h->buf[i]->f9CF0[k].fr[1];
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F22), 0);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        q->uv0 = SCE_GS_SET_UV(0x13E8, 0xB08);
        q->uv1 = SCE_GS_SET_UV(0x14A8, 0xC08);
        q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(x + 0xE), T1FE_Y(y0), 0xFFFE);
        q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(x + 0x7A), T1FE_Y(y0 + 0x12), 0xFFFE);
        if (hide) {
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
        q = &h->buf[i]->f9CF0[k].fr[2];
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F22), 0);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        q->uv0 = SCE_GS_SET_UV(0x14A8, 0xB08);
        q->uv1 = SCE_GS_SET_UV(0x1588, 0xC08);
        q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(x + 0x7A), T1FE_Y(y0), 0xFFFE);
        q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(x + 0x88), T1FE_Y(y0 + 0x12), 0xFFFE);
        if (hide) {
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
        for (n = 0; n < 3; n++) {
            q = &h->buf[i]->f9CF0[k].a[n];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EF7), 0);
            q2 = &h->buf[i]->f9CF0[k].b[n];
            func_00105910(q2->hdr, func_00107040(D_004E3070[0], 0x3EF7), 0);
            switch (n) {
            case 0:
                q->rgbaq = SCE_GS_SET_RGBAQ(0x14, 0x1D, 0x51, 0x80, 0x3F800000);
                q2->rgbaq = SCE_GS_SET_RGBAQ(0x14, 0x1D, 0x51, 0x80, 0x3F800000);
                break;
            case 1:
                q->rgbaq = SCE_GS_SET_RGBAQ(0x32, 0x03, 0x00, 0x80, 0x3F800000);
                q2->rgbaq = SCE_GS_SET_RGBAQ(0x32, 0x03, 0x00, 0x80, 0x3F800000);
                break;
            case 2:
                q->rgbaq = SCE_GS_SET_RGBAQ(0x3F, 0x32, 0x00, 0x80, 0x3F800000);
                q2->rgbaq = SCE_GS_SET_RGBAQ(0x3F, 0x32, 0x00, 0x80, 0x3F800000);
                break;
            }
            q->uv0 = SCE_GS_SET_UV(0x788, 0x978);
            q->uv1 = SCE_GS_SET_UV(0x7F8, 0x9B8);
            q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(x + 0xE), T1FE_Y(y1), 0xFFFE);
            q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(x + 0x7A), T1FE_Y(y1 + 3), 0xFFFE);
            q2->uv0 = SCE_GS_SET_UV(0x788, 0x978);
            q2->uv1 = SCE_GS_SET_UV(0x7F8, 0x9B8);
            q2->xyz0 = SCE_GS_SET_XYZ(T1FE_X(x + 0xE), T1FE_Y(y1), 0xFFFE);
            q2->xyz1 = SCE_GS_SET_XYZ(T1FE_X(x + 0x7A), T1FE_Y(y1 + 3), 0xFFFE);
            if (hide) {
                q->xyz0 = 0;
                q->xyz1 = 0;
                q2->xyz0 = 0;
                q2->xyz1 = 0;
            }
        }
        t = &h->buf[i]->f9CF0[k].h0;
        func_00105190(t->tag);
        t->val = T1FE_ALPHA(0, 2, 0, 1, 0);
        t->reg = 0x43;
        t = &h->buf[i]->f9CF0[k].h1;
        func_00105190(t->tag);
        t->val = T1FE_ALPHA(0, 1, 0, 1, 0x80);
        t->reg = 0x43;
    }
}

typedef struct {
    u8 pad0000[0x4508];
    u8 f4508[3];        /* 0x4508 per unit kind: set = left out (ScenePreBattle.c's PbGs) */
} T1FEGs;
#define T1FE_GS ((T1FEGs *)&D_004DEAB0)
/* a vertex word: the X word is finished before the Y word's division */
static inline u64 t1fe_xyz(int x, int y) {
    long xw = T1FE_X(x);
    return SCE_GS_SET_XYZ(xw, T1FE_Y(y), 0xFFFE);
}

/* draws player k's score panel per frame: counts the reset timer of the score block down, turns
   the base and current counts of the three unit kinds into bar widths (108 units in all, growing
   after a reset) and sets the three bars and the blinking bars over them */
//@ func_00202CA0 0x202ca0
static void func_00202CA0(int k, int x, int y) {
    T1FEBuf *b = D_005833E0[SPR(int, 0x150)];
    T1FEScore *const s = &D_005834C8;
    int i;
    int w[3];
    int v[3];
    f32 sb;
    f32 sc;
    f32 t;
    f32 a;
    int y0;
    T1FEQuad *q;
    int al;
    if (s->f00 > 0) {
        if (--s->f00 == 0) {
            s->f1C = 4;
            s->base[0] = s->cur[0];
            s->base[1] = s->cur[1];
            s->base[2] = s->cur[2];
        }
    }
    sb = 0.0f;
    sc = 0.0f;
    for (i = 0; i < 3; i++) {
        if (!T1FE_GS->f4508[(u32)i]) {
            sb += (f32)s->base[i];
            sc += (f32)s->cur[i];
        }
        w[i] = 0;
        v[i] = 0;
    }
    if (0.0f < sb) {
        if (!T1FE_GS->f4508[0]) {
            w[0] = (int)(108.0f * (f32)s->base[0] / sb);
            v[0] = (int)(108.0f * (f32)s->cur[0] / sc);
        }
        if (s->cur[2] > 0) {
            if (!T1FE_GS->f4508[1]) {
                w[1] = (int)(108.0f * (f32)s->base[1] / sb);
                v[1] = (int)(108.0f * (f32)s->cur[1] / sc);
            }
            if (!T1FE_GS->f4508[2]) {
                w[2] = 108 - w[1] - w[0];
                v[2] = 108 - v[1] - v[0];
            }
        } else if (!T1FE_GS->f4508[1]) {
            w[1] = 108 - w[0];
            v[1] = 108 - v[0];
        }
        if (s->f1C == 0) {
            t = (f32)s->f00 / 60.0f;
            a = 1.0f - t;
            w[0] = (int)(a * (f32)v[0]);
            w[1] = (int)(a * (f32)v[1]);
            w[2] = (int)(a * (f32)v[2]);
        } else if (s->f1C < 4) {
            t = 0.5f * ((f32)((60 - s->f00) % 20) / 20.0f);
            if (1.0f <= t) {
                t = 2.0f - t;
                w[0] = v[0];
                w[1] = v[1];
                w[2] = v[2];
            }
        }
        y0 = (int)(1.1666666f * (f32)(y + 4));
        q = &b->f9CF0[k].a[0];
        q->xyz0 = t1fe_xyz(x + 0xE, y0);
        q->xyz1 = t1fe_xyz(w[0] + (x + 0xE), y0 + 3);
        q = &b->f9CF0[k].b[0];
        if (s->f1C == 1) {
            q->xyz0 = t1fe_xyz(x + 0xE, y0);
            q->xyz1 = t1fe_xyz(w[0] + (x + 0xE), y0 + 3);
        } else {
            q->xyz0 = t1fe_xyz(x + 0xE, y0);
            q->xyz1 = t1fe_xyz(w[0] + (x + 0xE), y0);
        }
        al = (int)(192.0f * t);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x14, 0x1D, 0x51, al, 0x3F800000);
        q = &b->f9CF0[k].a[1];
        q->xyz0 = t1fe_xyz(x + 0xE + w[0], y0);
        q->xyz1 = t1fe_xyz(w[1] + (x + 0xE + w[0]), y0 + 3);
        q = &b->f9CF0[k].b[1];
        if (s->f1C == 2) {
            q->xyz0 = t1fe_xyz(x + 0xE + w[0], y0);
            q->xyz1 = t1fe_xyz(w[1] + (x + 0xE + w[0]), y0 + 3);
        } else {
            q->xyz0 = t1fe_xyz(x + 0xE + w[0], y0);
            q->xyz1 = t1fe_xyz(w[1] + (x + 0xE + w[0]), y0);
        }
        q->rgbaq = SCE_GS_SET_RGBAQ(0x32, 0x03, 0x00, al, 0x3F800000);
        q = &b->f9CF0[k].a[2];
        q->xyz0 = t1fe_xyz(w[1] + (x + 0xE + w[0]), y0);
        q->xyz1 = t1fe_xyz(w[2] + (w[1] + (x + 0xE + w[0])), y0 + 3);
        q = &b->f9CF0[k].b[2];
        q->xyz0 = t1fe_xyz(w[1] + (x + 0xE + w[0]), y0);
        q->xyz1 = t1fe_xyz(w[2] + (w[1] + (x + 0xE + w[0])), y0 + 3);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x3F, 0x32, 0x00, al, 0x3F800000);
    }
}

/* the score counters D_005834C8: with reset, f00 = 60 and the current and the base counts = the
   game-state counts D_004E2F88[0..2]; else the current counts are refreshed and a count that
   rose by 5% of its base sets f00 = 60 and f1C = k + 1 (checked 2, 1, 0; each check stores the
   count again) */
//@ func_00203690 0x203690
void func_00203690(int reset) {
    T1FEScore *const s = &D_005834C8;
    int d;
    if (reset) {
        s->f00 = 60;
        s->f1C = 0;
        s->cur[0] = T1FE_CNTV(0);
        s->cur[1] = T1FE_CNTV(1);
        s->cur[2] = T1FE_CNTV(2);
        s->base[0] = T1FE_CNTV(0);
        s->base[1] = T1FE_CNTV(1);
        s->base[2] = T1FE_CNTV(2);
        return;
    }
    s->cur[0] = T1FE_CNTV(0);
    s->cur[1] = T1FE_CNTV(1);
    s->cur[2] = T1FE_CNTV(2);
    d = s->cur[2] - s->base[2];
    if (s->base[2] * 5 / 100 <= d) {
        s->f00 = 60;
        s->f1C = 3;
    }
    s->cur[2] = T1FE_CNTV(2);
    d = s->cur[1] - s->base[1];
    if (s->base[1] * 5 / 100 <= d) {
        s->f00 = 60;
        s->f1C = 2;
    }
    s->cur[1] = T1FE_CNTV(1);
    d = s->cur[0] - s->base[0];
    if (s->base[0] * 5 / 100 <= d) {
        s->f00 = 60;
        s->f1C = 1;
    }
    s->cur[0] = T1FE_CNTV(0);
}

/* func_00203970: resets player k's gauge (state zeroed, f10 = 1) and sets up its five sprites
   in both frame buffers - the frame's left / middle / right part (image 0x3F22) and two fill
   bars (0x3F24) - at y 200, or 100 / 292 by player with two players (D_004E2F70 bit 1); the
   vertices are written and cleared again (the draw fills them in). Match: the gauge pointer
   from the global, declared before the HUD's const pointer (the other order puts k * 5 in
   v1); the y scale written inline in every vertex (a local moves it out of the loop). */
//@ func_00203970 0x203970
void func_00203970(int k) {
    T1FEGauge *g = &D_00583100.g[k];
    T1FEHud *const h = &D_00583100;
    int y;
    int i;
    int j;
    T1FEQuad *q;
    if (D_004E2F70[0] & 2) {
        y = (k == 0 ? 0 : 0xC0) + 0x64;
    } else {
        y = 0xC8;
    }
    g->f0C = 0;
    g->f00 = 0;
    g->f04 = 0;
    g->f08 = 0;
    g->f0D = 0;
    g->f0E = 0;
    g->f0F = 0;
    g->f10 = 1;
    for (i = 0; i < 2; i++) {
        q = &h->buf[i]->fD190[k].fr[0];
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F22), 0);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        q->uv0 = SCE_GS_SET_UV(0x1588, 0xB08);
        q->uv1 = SCE_GS_SET_UV(0x1668, 0xC08);
        q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0x8E), T1FE_Y8(T1FE_SY(y)), 0xFFFE);
        q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(0x9C), T1FE_Y8(T1FE_SY(y) + 0x12), 0xFFFE);
        q->xyz0 = 0;
        q->xyz1 = 0;
        q = &h->buf[i]->fD190[k].fr[1];
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F22), 0);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        q->uv0 = SCE_GS_SET_UV(0x1668, 0xB08);
        q->uv1 = SCE_GS_SET_UV(0x1728, 0xC08);
        q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0x9C), T1FE_Y8(T1FE_SY(y)), 0xFFFE);
        q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(0x164), T1FE_Y8(T1FE_SY(y) + 0x12), 0xFFFE);
        q->xyz0 = 0;
        q->xyz1 = 0;
        q = &h->buf[i]->fD190[k].fr[2];
        func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F22), 0);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        q->uv0 = SCE_GS_SET_UV(0x1728, 0xB08);
        q->uv1 = SCE_GS_SET_UV(0x1808, 0xC08);
        q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0x164), T1FE_Y8(T1FE_SY(y)), 0xFFFE);
        q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(0x172), T1FE_Y8(T1FE_SY(y) + 0x12), 0xFFFE);
        q->xyz0 = 0;
        q->xyz1 = 0;
        for (j = 0; j < 2; j++) {
            q = &h->buf[i]->fD190[k].bar[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F24), 0);
            q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            q->uv0 = SCE_GS_SET_UV(0x1008, 0xB08);
            q->uv1 = SCE_GS_SET_UV(0x1088, 0xC08);
            q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0x9C), T1FE_Y(T1FE_SY(y + 3)), 0xFFFE);
            q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(0x164), T1FE_Y(T1FE_SY(y + 3) + 8), 0xFFFE);
            q->xyz0 = 0;
            q->xyz1 = 0;
        }
    }
}

/* func_00203E20: player k's gauge each frame (while f0C is set): f00 counts the frames, the
   fill grows in over 15 frames (f = min(1, f00 / 15), min.s through t1fe_min); the split of
   the two bars follows the difference d = f04 - f08 (12 + d and 12 - d, clamped to 0..24, kept
   in f0D / f0E; the right bar is f0D * 8 pixels, the left one the rest of 200, both scaled by
   f); a bar that grew, or any bar while the fill grows, blinks in side colour 7 on
   every other random draw, else it has its side colour (f10 / f0F, D_00377CD0). Writes the
   vertices func_00203970 cleared, in the buffer of the frame being built (SPR 0x150). Match:
   12 - d through a local (written in the MIN it moves a register), and the optimizer pragma
   below (without it the gauge, buffer and y take other saved registers, 93.7%; batch 204
   sweep - may stand for a source spelling nobody has found). */
//@ func_00203E20 0x203E20
#pragma push
#pragma opt_rebuildconditionals off
static void func_00203E20(int k) {
    int y;
    T1FEGauge *g = &D_00583100.g[k];
    T1FEBuf *b = D_005833E0[SPR(int, 0x150)];
    int d;
    f32 f;
    int blink;
    int up0;
    int up1;
    u8 l;
    u8 r;
    int x;
    int w;
    int w2;
    T1FEQuad *q;
    u8 *c;
    if (g->f0C == 0) {
        g->f00 = 0;
        return;
    }
        if (D_004E2F70[0] & 2) {
            y = (k == 0 ? 0 : 0xC0) + 0x64;
        } else {
            y = 0xC8;
        }
    g->f00++;
    d = g->f04 - g->f08;
    f = t1fe_min(1.0f, (f32)g->f00 / 15.0f);
    blink = func_00102090() / 3 % 2;
    up0 = 0;
    up1 = 0;
    l = MAX(0, MIN(d + 12, 24));
    x = 12 - d;
    r = MAX(0, MIN(x, 24));
    if (g->f0D < l) {
        up0 = 1;
    }
    if (g->f0E < r) {
        up1 = 1;
    }
    g->f0D = l;
    g->f0E = r;
    if (1.0f > f) {
        up0 = 1;
        up1 = up0;
    }
    w = (int)(f * (f32)(g->f0D * 8));
    w2 = (int)((f32)(200 - w) * f);
    q = &b->fD190[k].fr[0];
    q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0x8E), T1FE_Y8(T1FE_SY(y)), 0xFFFE);
    q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(0x9C), T1FE_Y8(T1FE_SY(y) + 0x12), 0xFFFE);
    q = &b->fD190[k].fr[1];
    q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0x9C), T1FE_Y8(T1FE_SY(y)), 0xFFFE);
    q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(0x164), T1FE_Y8(T1FE_SY(y) + 0x12), 0xFFFE);
    q = &b->fD190[k].fr[2];
    q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0x164), T1FE_Y8(T1FE_SY(y)), 0xFFFE);
    q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(0x172), T1FE_Y8(T1FE_SY(y) + 0x12), 0xFFFE);
    if (up1 && blink == 1) {
        c = D_00377CD0[7];
    } else {
        c = D_00377CD0[g->f10];
    }
    q = &b->fD190[k].bar[0];
    q->rgbaq = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], c[3], 0x3F800000);
    q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0x9C), T1FE_Y8(T1FE_SY(y + 3)), 0xFFFE);
    q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(w2 + 0x9C), T1FE_Y8(T1FE_SY(y + 3) + 8), 0xFFFE);
    if (up0 && blink == 1) {
        c = D_00377CD0[7];
    } else {
        c = D_00377CD0[g->f0F];
    }
    q = &b->fD190[k].bar[1];
    q->rgbaq = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], c[3], 0x3F800000);
    q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0x164 - w), T1FE_Y8(T1FE_SY(y + 3)), 0xFFFE);
    q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(0x164), T1FE_Y8(T1FE_SY(y + 3) + 8), 0xFFFE);
}
#pragma pop

//@ func_00204350 0x204350
void func_00204350(void) {
    T1FEHud *const h = &D_00583100;
    int two;
    int i;
    int j;
    two = 0;
    if (D_004E2F70[0] & 2) {
        two = 1;
    }
    func_001BF250(two);
    if (!two) {
        func_001B2CE0(D_004E2DF0[0]);
    }
    for (i = 0; i < 2; i++) {
        h->buf[i] = func_00102D80(0x10, 0xDDD0);
        if (!two) {
            func_00262770(h->buf[i]->f83D0[0], 0);
            func_00262770(h->buf[i]->f83D0[1], 1);
            func_002645E0(h->buf[i]->f83D0[1], 1);
            func_00268130(h->buf[i]->f8010, &h->cp[i]);
        } else {
            for (j = 0; j < 2; j++) {
                func_00265BD0(h->buf[i]->f83D0[j], j);
            }
            func_00268130(h->buf[i]->f8010, &h->cp[i]);
        }
    }
    func_00201FA0();
    if (D_004E2F70[0] & 0x1C) {
        func_00202440(0, -1, -1);
        func_00202440(1, -1, -1);
    } else if (two) {
        func_00202440(0, 0x178, 0xE);
        func_00202440(1, 0x178, 0xCE);
    } else {
        func_00202440(0, 0x16C, 0x10);
        func_00202440(1, -1, -1);
    }
    func_00252270();
    func_00254940();
    func_00253700();
    for (i = 0; i < 2; i++) {
        func_002691D0(i);
        if (two) {
            if (D_004E2DC0[0] == 3) {
                switch (D_004E2DC8[0]) {
                case 0:
                case 3:
                case 5:
                    func_0026B060(i, 0);
                    break;
                case 1:
                    func_0026B060(i, 1);
                    break;
                case 2:
                case 4:
                    func_0026B060(i, 2);
                    break;
                default:
                    func_0026B060(i, 0);
                    break;
                }
            } else {
                func_0026B060(i, 0);
            }
            func_00270910(i);
        } else {
            if (D_004E2DC0[0] == 3) {
                switch (D_004E2DC8[0]) {
                case 0:
                case 3:
                case 5:
                    func_0026AA90(i, 0);
                    break;
                case 1:
                    func_0026AA90(i, 1);
                    break;
                case 2:
                case 4:
                    func_0026AA90(i, 2);
                    break;
                default:
                    func_0026AA90(i, 0);
                    break;
                }
            } else {
                func_0026AA90(i, 0);
            }
            func_002706D0(i);
        }
        func_00276A30(i);
        func_00203970(i);
    }
    func_001FEBA0();
    if (!(D_004E2F70[0] & 2)) {
        func_0026B6D0(1);
    }
}

//@ func_00204730 0x204730
void func_00204730(void) {
    int i;
    for (i = 0; i < 2; i++) {
        func_00102E90(D_00583100.buf[i]);
        D_00583100.buf[i] = NULL;
    }
    D_004E5BD8[0] = 0;
}

//@ func_00204790 0x204790
static void func_00204790(void) {
    int two;
    Chara *c;
    T1FEE *e;
    two = 0;
    if (D_004E2F70[0] & 2) {
        two = 1;
    }
    func_002525D0();
    func_00254AB0();
    func_00253AD0();
    c = &D_00484350[0];
    if (c != NULL && ((e = T1FE_E(c->f178))->fB8 & 1)) {
        if (!two) {
            func_00264A70(D_005833E0[SPR(int, 0x150)]->f83D0[0], e);
        } else {
            func_00267350(D_005833E0[SPR(int, 0x150)]->f83D0[0], e);
        }
    }
    if (two) {
        c = &D_00484350[1];
        if (c != NULL && ((e = T1FE_E(c->f178))->fB8 & 1)) {
            func_00267350(D_005833E0[SPR(int, 0x150)]->f83D0[1], e);
        }
    }
    if (!two && !(D_004E2F70[0] & 0xC)) {
        func_00268A00();
    }
    func_00202100();
    if (two) {
        int i;
        if (!(D_004E2F70[0] & 0x1C)) {
            func_00202CA0(0, 0x178, 0xE);
            func_00202CA0(1, 0x178, 0xCE);
        }
        for (i = 0; i < 2; i++) {
            func_00203E20(i);
            if (!(D_004E2F70[0] & 0x10)) {
                func_002696A0(i);
            }
            func_0026F750(i);
            func_00273AA0(i);
            func_00277330(i);
        }
    } else {
        if (!(D_004E2F70[0] & 0x1C)) {
            func_00202CA0(0, 0x16C, 0x10);
        }
        func_00203E20(0);
        if (!(D_004E2F70[0] & 0x10)) {
            func_002696A0(0);
        }
        func_0026EBA0(0);
        func_00270C00(0);
        func_00276CA0(0);
    }
    func_001FF360();
}

//@ func_00204A20 0x204a20
void func_00204A20(void) {
    T1FEHud *const h = &D_00583100;
    T1FEBuf *b = D_005833E0[SPR(int, 0x150)];
    u64 *p;
    if (D_004E2F70[0] & 0x200) {
        return;
    }
    func_00204790();
    p = func_001051D0();
    p[2] = 0x5000D;
    p[3] = 0x48;
    func_00105310(p, 0);
    func_00105040(b, 0xDDD0, 0);
    if (!(D_004E2F70[0] & 2)) {
        func_001AF930(&h->cp[SPR(int, 0x150)], 0);
    }
}
