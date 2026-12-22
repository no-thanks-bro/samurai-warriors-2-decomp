/* SceneCharaSel.c -- 0x2A93A0-0x2AF810 (25 functions, 0x6470 bytes).
   Written in staging by batch 70 (harness only), promoted in batch 73: the character select (StateShop.c
   calls the load / set-up / free / draw entry points, the asm tu_00278E50 the rest). One work
   block D_005C1B00 (CsWork: the parts pack, 23 interpolators, the phase / cursor bytes and the
   character list), the game state D_004DEAB0 (item records at 0x254A, flag bits at 0x2144).
   Functions in address order.
   Notes: docs/notes/batch70.md.

   Status: 25 of 25 functions MATCH (func_002AABA0 and func_002AD970, the last two, in batch
   313 from study 324's fixes; both need pragmas).

   Data (docs/notes/batch70.md):
     .bss    0x5C1B00-0x5C1CF8 D_005C1B00 (CsWork; the file map's .bss row starts at 0x5C1BF8,
             but the block's labels D_005C1B00 / D_005C1B04 / D_005C1C48 ... are this unit's;
             D_005C1B04 / D_005C1CD6 / D_005C1CDC / D_005C1CF7 are also read by other units)
     .sbss   0x39C710 / 0x39C714 (u8)
     .rodata jtbl_0038DB20 (func_002ADEE0's switch, batch 85) and "SceneCharaSel.c" D_0038DB80
             (C literal; its only user is func_002AF330); config/units.csv range
             0x38D8F0-0x38DB90 since batch 111 (was 0x38DB20-0x38DB90): it also holds the jump
             tables of func_002AC6E0 (jtbl_0038D8F0 / 0x38D960) and func_002AD970 (0x38D9D0 /
             0x38DA40 / 0x38DAB0) */

#include "common.h"
#include "macros.h"
#include "types.h"
#include "vu0.h"          /* vu0Micro00 (func_002AA470, batch 81) */
#include "linkdata.h"     /* func_001026A0 / func_00102930 / func_00102E90 */
#include "cmnparts.h"     /* CpBuf, func_001B1890 */
#include "font.h"         /* func_00146630, the draw state D_0047C0A4 .. D_0047C0B0 */
#include "SceneTitle.h"   /* func_002A6F90, func_002A7550, func_002A7790 */
#include "SceneCharaSel.h" /* this unit's functions other units call, D_005C1B04 (batch 73) */
#include "sugoroku.h"     /* SG_GAME (the board-game players; the parked func_002AD970) */
#include "SeManager.h"    /* func_00244890 (func_002ADEE0, batch 85) */

/* ---- types ---- */

/* interpolator of Bullet.c's func_001B4EF0 (= SceneTitle.c StLerp, SceneMugenSel.c MsLerp) */
typedef struct {
    s16 cur[4];     /* 0x00 x, y, w, h */
    s16 tgt[4];     /* 0x08 */
    u8 a0;          /* 0x10 */
    u8 a1;          /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} CsLerp;

/* D_005C1B00 (0x1F8): the unit's work block */
typedef struct {
    int f0;             /* 0x000 D_005C1B00 1 = set up (func_002AF3A0) */
    CpBuf *buf;         /* 0x004 D_005C1B04 parts pack (LINKDATA 1/6) */
    CsLerp lerp[23];    /* 0x008 (D_005C1BF8 = lerp[12], D_005C1C48 = lerp[16], D_005C1CC0 =
                           lerp[22]) */
    u8 phase;           /* 0x1D4 D_005C1CD4 */
    u8 timer;           /* 0x1D5 D_005C1CD5 */
    u8 cur;             /* 0x1D6 D_005C1CD6 cursor in list */
    u8 dir;             /* 0x1D7 1 / 2 = last step forward / back, 3 = reset */
    u8 f1D8;            /* 0x1D8 phase-0xF choice (0..3), from D_004E18C5 */
    u8 f1D9;            /* 0x1D9 */
    u8 f1DA;            /* 0x1DA 0 / 1 / 2 */
    u8 f1DB;            /* 0x1DB frame counter (to 0x3C) */
    u8 list[0x1A];      /* 0x1DC D_005C1CDC character ids */
    u8 n;               /* 0x1F6 D_005C1CF6 entries in list */
    u8 chara;           /* 0x1F7 D_005C1CF7 character shown (0x1A = none) */
} CsWork;
extern CsWork D_005C1B00;
#define W D_005C1B00

/* the game state block D_004DEAB0 as this unit reads it (SceneStageSel.c SsGs) */
typedef struct {
    u8 pad0[0x254A];
    u8 f254A[0x18][4];      /* 0x254A item records ([k][1] = count) */
} CsGs;
#define CGS ((CsGs *)&D_004DEAB0)

/* func_002ABF20's local tables, copied from their templates (MWCC's byte-pair loop: the
   source is reached through a u8 pointer, so its alignment is unknown) */
typedef struct { u8 v[8]; } CsT8;      /* x of the 4 + 3 choice labels */
typedef struct { u8 v[16]; } CsT16;    /* x, y of the cursor box per choice (4 + 4 pairs) */
typedef struct { s16 v[4]; } CsRect;   /* x, y, w, h (copied with four lh / sh) */

/* types.h GameChara (0xEC) as func_002AB6A0 reads it (the status bars) */
typedef struct {
    u8 pad0[4];
    u32 f04;
    u32 f08;
    u32 f0C;
    u32 f10;
    u8 pad14[0x24 - 0x14];
    int f24;
    u8 pad28[0xEC - 0x28];
} CsChara;

/* the square tables of D_0038C9F0 (14-byte rows; the name index at 0xB) */
typedef struct { u8 pad0[0xB]; u8 fB; u8 padC[2]; } CsSq;
typedef struct { CsSq a[0x50]; CsSq b[1]; } CsSqTbl;

/* ---- data ---- */

extern u8 D_0039C1A0[8];        /* .sdata template of func_002ABF20's CsT8 (sized 8: gp-relative) */
extern u8 D_0036CB50[];         /* .data template of func_002ABF20's CsT16 */
extern u8 D_0039C710;           /* .sbss */
extern u8 D_0039C714;           /* .sbss */
/* the font colour bytes D_0047C0C8 .. D_0047C0CB: font.h (batch 73) */
extern char *const D_0038910C;  /* .rodata string pointers (another unit's) */
extern char *const D_00389114;
extern char *const D_00380EF0;  /* .rodata the choice labels' strings (another unit's) */
extern char *const D_00380EF4;
extern char *const D_00380EF8;
extern char *const D_00380EFC;
extern char *const D_003892F0;  /* .rodata help-line strings (another unit's; func_002A9CB0) */
extern char *const D_003892F4;
extern char *const D_003892F8;
/* D_0038C9F0 (square tables): types.h (batch 77) */
extern char *D_00382A60[];      /* .rodata name strings by square (another unit's) */
extern char *D_00398260[];      /* .data character name strings */
extern char D_0038D8E0[];       /* .rodata "%s" (another unit's) */
extern char D_0038D8E8[];       /* .rodata "%s(%s)" */

/* ---- functions of other units ---- */

int func_001B4EF0(CsLerp *l, s16 *out, u8 *outb, int linear, f32 scale); /* Bullet.c */
void func_002916A0(int a, int b, int c);    /* PartsSugo6 (C since batch 257; the parked func_002AF680) */
int func_003271D0(void);                    /* tu_00327170 (asm; lbu getters, but the callers */
int func_003271E0(void);                    /* use the value unmasked: int; func_002AF680) */
void func_001A49F0(void);                   /* tu_001A1EB0 (asm; func_002ADEE0) */
/* (SceneTitle.h: func_002A7790, func_002A7F90, func_002A75A0; font.h: func_001471D0,
   func_00146F10, D_0047C0CC; types.h: func_001A9110, func_0030C130, func_0030B380, func_001ADFA0,
   func_0031DC50 (u8 alpha, batch 77)) */

/* ---- functions of this unit ---- */

/* func_002AABA0, func_002ABF20 and the entry points: SceneCharaSel.h */
static void func_002AB6A0(s16 *r, u8 a);           /* u8: the original passes a unmasked (batch 70) */
static void func_002AC6E0(void);
static void func_002AD970(int k);                  /* the character list (asm, parked) */
void func_002ADEE0(int k);                  /* the phase switch: `sb a0, phase` */

/* ---- helpers ---- */

/* interpolator commands (SceneTitle.c st_lerp_at / st_lerp_to, SceneStageSel.c ss_at / ss_to) */
static inline void cs_at(CsLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->a0 = a;
}

static inline void cs_to(CsLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n)
{
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->a1 = a;
    l->len = n;
}

/* put = at + to in one: the rectangle and alpha at once, no movement */
static inline void cs_put(CsLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->len = 0;
    l->time = 0;
    l->a0 = a;
    l->a1 = a;
}

/* the panels slide after a step of the cursor (func_002AD520 / func_002AD730); this order
   (lerp[10] last) was 1 of 120 generated orders, the natural 10, 12 .. 15 had 79 bad */
#define CS_SLIDE(w)                                                         \
    (w)->timer = 0xF;                                                       \
    cs_at(&(w)->lerp[12], 0x200, 0, 0x130, 0x180, 0);                       \
    cs_to(&(w)->lerp[12], 0xD0, 0, 0x130, 0x180, 0x80, 0x1E);               \
    cs_at(&(w)->lerp[13], 0xD0, 0, 0x130, 0x180, 0x80);                     \
    cs_to(&(w)->lerp[13], 0xD0, 0, 0x130, 0x180, 0, 0x1E);                  \
    cs_at(&(w)->lerp[14], 0x151, 0x8D, 0xA8, 0x38, 0);                      \
    cs_to(&(w)->lerp[14], 0x151, 0x8D, 0xA8, 0x38, 0x80, 0x1E);             \
    cs_at(&(w)->lerp[15], 0x151, 0x8D, 0xA8, 0x38, 0x80);                   \
    cs_to(&(w)->lerp[15], 0x151, 0x8D, 0xA8, 0x38, 0, 0x1E);                \
    cs_to(&(w)->lerp[10], 0x3E, 0x138, 0x90, 0x20, 0x80, 0xF);

/* the name of square k in table a / b (func_002AB6A0) */
static inline char *cs_nma(int k)
{
    return D_00382A60[((CsSqTbl *)D_0038C9F0)->a[k].fB];
}

static inline char *cs_nmb(int k)
{
    return D_00382A60[((CsSqTbl *)D_0038C9F0)->b[k].fB];
}

/* 4 choices in phase 0xF once items 2, 11 and 14 are owned twice, else 3 */
#define CS_NCHOICE(n)                                                                     \
    if (CGS->f254A[2][1] >= 2 && CGS->f254A[11][1] >= 2 && CGS->f254A[14][1] >= 2) {      \
        n = 4;                                                                            \
    } else {                                                                              \
        n = 3;                                                                            \
    }

/* ======================================================================= functions ==== */

/* cmnparts wrapper on the unit's parts pack (SceneStageSel.c func_002B03C0 on its own); the
   last two int arguments come in the opposite order of the cmnparts parameters */
//@ func_002A93A0 0x2a93a0
static void func_002A93A0(int i, s16 *r, int a, int c, int b)
{
    func_001B1890(W.buf, i, r[0], r[1], 0, r[2], r[3], a, b, c);
}

//@ func_002A93F0 0x2a93f0
void func_002A93F0(int i, s16 *r, int a, int c, int b)
{
    func_002A93A0(i, r, a, c, b);
}

/* GS sprite coordinates (ScenePreBattle.c PB_X / PB_Y) */
#define CS_SPY(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define CS_SPX(v) ((v) * 16 + 0x7000)
/* 640x480 layout y to the 448-line screen; a texel coordinate to a GS UV (texel centre) */
#define CS_SY(y) ((y) * 640 / 480 * 448 / 512)
#define CS_UV(t) (((t) << 4) | 8)

extern s16 D_0038D800[][2]; /* .rodata (also read by tu_002F9D10): [k][0] = a width in texels */

/* func_002A9410 (0x8A0; batch 101): pack image i drawn at rect r (x, y, w, h) as two quads
   split at the width D_0038D800[k][0] * s, colour alpha a0 on the left edge and a1 on the
   right edge of the first quad (swapped in the second); the CLUT image by mode (0: image i,
   1: i + 1, 2: i + 2, else none). Matching forms: the entry pointer `CpEnt *e = b->e` in its
   own local and `i++` / `i += 2` in the cases (the original computes (i + 1) << 3 fresh, not
   i * 8 + 8), and SCE_GS_SET_UV(uu, 8) written at each use (a `u64 uv` local schedules the
   0x80000 constant late: 34 bad). */
//@ func_002A9410 0x2a9410
static void func_002A9410(int i, s16 *r, int k, int a1, int a0, int mode, f32 s)
{
    CpBuf *b = W.buf;
    CpEnt *e = b->e;
    void *img = (u8 *)b + b->size * e[i].idx;
    TexInfo *t = func_001072C0(img);
    u64 h0 = func_00104B00(img, 0x1D00, 1);
    u64 h1;
    u64 tex;
    int u;
    u64 *p;
    u64 c0;
    u64 c1;
    int uu;
    int w;

    switch (mode) {
    case 0:
        h1 = func_00104E20(img, 0x3FFC, 1);
        break;
    case 1:
        i++;
        h1 = func_00104E20((u8 *)b + b->size * e[i].idx, 0x3FFC, 1);
        break;
    case 2:
        i += 2;
        h1 = func_00104E20((u8 *)b + b->size * e[i].idx, 0x3FFC, 1);
        break;
    default:
        h1 = 0;
        break;
    }
    tex = func_00107000(h0, h1);
    u = D_0038D800[k][0];
    p = func_00105C70(tex, 0);
    c0 = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a0, 0x3F800000);
    c1 = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a1, 0x3F800000);
    uu = CS_UV(u);
    p[4] = c0;
    p[7] = c1;
    p[10] = c0;
    p[13] = c1;
    p[5] = SCE_GS_SET_UV(8, 8);
    p[8] = SCE_GS_SET_UV(uu, 8);
    p[11] = SCE_GS_SET_UV(8, CS_UV(t->h - 1));
    p[14] = SCE_GS_SET_UV(uu, CS_UV(t->h - 1));
    p[6] = SCE_GS_SET_XYZ(CS_SPX(r[0]), CS_SPY(CS_SY(r[1])), 0xFFFE);
    w = (f32)u * s;
    p[9] = SCE_GS_SET_XYZ(CS_SPX(r[0] + w), CS_SPY(CS_SY(r[1])), 0xFFFE);
    p[12] = SCE_GS_SET_XYZ(CS_SPX(r[0]), CS_SPY(CS_SY(r[1] + r[3])), 0xFFFE);
    p[15] = SCE_GS_SET_XYZ(CS_SPX(r[0] + w), CS_SPY(CS_SY(r[1] + r[3])), 0xFFFE);
    func_00105D10(p, 1);
    p = func_00105C70(tex, 0);
    p[4] = c1;
    p[7] = c0;
    p[10] = c1;
    p[13] = c0;
    p[5] = SCE_GS_SET_UV(uu, 8);
    p[8] = SCE_GS_SET_UV(CS_UV(t->w - 1), 8);
    p[11] = SCE_GS_SET_UV(uu, CS_UV(t->h - 1));
    p[14] = SCE_GS_SET_UV(CS_UV(t->w - 1), CS_UV(t->h - 1));
    p[6] = SCE_GS_SET_XYZ(CS_SPX(r[0] + w), CS_SPY(CS_SY(r[1])), 0xFFFE);
    p[9] = SCE_GS_SET_XYZ(CS_SPX(r[0] + r[2]), CS_SPY(CS_SY(r[1])), 0xFFFE);
    p[12] = SCE_GS_SET_XYZ(CS_SPX(r[0] + w), CS_SPY(CS_SY(r[1] + r[3])), 0xFFFE);
    p[15] = SCE_GS_SET_XYZ(CS_SPX(r[0] + r[2]), CS_SPY(CS_SY(r[1] + r[3])), 0xFFFE);
    func_00105D10(p, 1);
}

/* func_002A9CB0 (0x7C0, VU0; batch 85): the panels of the list screen - the previous / next
   character by W.dir, the current one, the frame; in the list phases a blinking layer (alpha
   32 + 96 sin(pi * rand % 60 / 60), vu0Micro00) between two GS ALPHA packets; seven panel
   images, the mode label (uv row by the game mode), the arrow sprites by W.f1DA, the help
   line by phase. The current character's index is read through a block-local `CsWork *const`
   (the original rebuilds &W there: lui / addiu, cur + base). */
#define CS_SPRITE(tex, u0, u1)                                                              \
    {                                                                                       \
        u64 *q = func_00105980(func_00107040(D_004E3078[0], tex), 0);                       \
        q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);                        \
        q[5] = SCE_GS_SET_UV(u0, 0x308);                                                    \
        q[7] = SCE_GS_SET_UV(u1, 0x468);                                                    \
        q[6] = SCE_GS_SET_XYZ(CS_SPX(0x10), CS_SPY(0x38), 0xFFFE);                          \
        q[8] = SCE_GS_SET_XYZ(CS_SPX(0x30), CS_SPY(0x54), 0xFFFE);                          \
        func_00105A20(q, 2);                                                                \
    }

//@ func_002A9CB0 0x2a9cb0
static void func_002A9CB0(void)
{
    CsWork *const w = &W;
    u8 a;
    s16 r[4];
    s16 uv[4];
    int id;
    u64 *p;
    f32 s;

    id = w->list[w->cur];
    if (w->dir == 1) {
        id = w->list[(u8)((w->cur + w->n - 1) % w->n)];
    } else if (w->dir == 2) {
        id = w->list[(u8)((w->cur + 1) % w->n)];
    }
    func_001B4EF0(&w->lerp[13], r, &a, 0, 1.0f);
    func_002A93A0(id, r, a, 0, 0);
    func_001B4EF0(&w->lerp[12], r, &a, 0, 1.0f);
    {
        CsWork *const v = &W;
        func_002A93A0(v->list[v->cur], r, a, 0, 0);
    }
    func_001B4EF0(&w->lerp[9], r, &a, 0, 1.0f);
    func_002A7550(0x42, r, a, 0, 0);
    if (w->phase == 9 || w->phase == 0xA || w->phase == 0xD || w->phase == 0xE || w->phase == 0x10) {
        p = func_001051D0();
        p[2] = 0x48;
        p[3] = 0x43;
        func_00105310(p, 0);
        func_001B4EF0(&w->lerp[10], r, &a, 1, 1.0f);
        s = vu0Micro00(3.1415927f * ((f32)((u32)func_00102090() % 60) / 60.0f));
        a = 96.0f * s + 32.0f;
        func_002A7550(0x43, r, a, 0, 0);
        p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);
        p[3] = 0x43;
        func_00105310(p, 0);
    }
    func_001B4EF0(&w->lerp[2], r, &a, 0, 1.0f);
    func_002A7550(0x3D, r, a, 0, 2);
    func_001B4EF0(&w->lerp[3], r, &a, 0, 1.0f);
    func_002A7550(0x3C, r, a, 0, 2);
    func_001B4EF0(&w->lerp[6], r, &a, 0, 1.0f);
    func_002A7550(0x48, r, a, 0, 2);
    func_001B4EF0(&w->lerp[7], r, &a, 0, 1.0f);
    func_002A7550(0x46, r, a, 0, 2);
    func_001B4EF0(&w->lerp[4], r, &a, 0, 1.0f);
    func_002A7550(0x47, r, a, 0, 2);
    func_001B4EF0(&w->lerp[5], r, &a, 0, 1.0f);
    func_002A7550(0x45, r, a, 0, 2);
    func_001B4EF0(&w->lerp[8], r, &a, 0, 1.0f);
    func_002A7550(0x44, r, a, 0, 2);
    func_001B4EF0(&w->lerp[17], r, &a, 0, 1.0f);
    uv[0] = 0;
    uv[1] = 0;
    if (D_004E2DC0[0] == 1) {
        uv[1] = 0x18;
    } else if (D_004E2DC0[0] == 2) {
        uv[1] = 0x48;
    } else if (D_004E2DC0[0] == 3) {
        uv[1] = 0x30;
    }
    uv[2] = 0xA8;
    uv[3] = 0x18;
    func_002A75A0(0x51, r, uv, a, 0, 2);
    if (w->f1DA == 1 || w->f1DA == 2) {
        if (w->phase == 9 || w->phase == 0xA) {
            CS_SPRITE(0x3F79, 0x808, 0x9E8)
        }
    } else if (w->f1DA == 3) {
        if (w->phase == 0xD || w->phase == 0xE) {
            CS_SPRITE(0x3F7A, 0xA48, 0xC28)
        }
    }
    if (w->phase == 9 || w->phase == 0xD) {
        func_001AD6D0(D_003892F0, 0x80, 2);
    } else if (w->phase == 0xA || w->phase == 0xE) {
        func_001AD6D0(D_003892F4, 0x80, 2);
    } else if (w->phase == 0xF) {
        func_001AD6D0(D_003892F8, 0x80, 2);
    }
}

/* func_002AA470 (0x730, VU0; batch 80 fix file, applied in batch 81): the blinking "select" sprite.
   Interpolator W.lerp[18] gives the rectangle (w / h forced to -1), then by W.f1DA a grey level from
   the frame counter W.f1DB - 0: 64 + 64 sin(f1DB * pi/60) (vu0Micro00), 1: a ramp up to frame 30
   (image 0x4F), then down (image 0x50), 2: 128 - 64 sin(...) (image 0x50), 3: nothing - into the
   four colour bytes, drawn by SceneTitle.c func_002A76E0. What the C needed: only func_002A76E0's
   parameter order, floats before the two trailing ints (SceneTitle.h; docs/notes/batch80.md). */
/* the four colour bytes from one grey level (one float -> u8 conversion per byte) */
#define CS_C4(c, v) c[0] = v; c[1] = v; c[2] = v; c[3] = v;
#define CS_DRAW(i) func_002A76E0(i, r, c, 1.0f, 1.0f, 0, 2)

//@ func_002AA470 0x2aa470
static void func_002AA470(void)
{
    CsWork *const w = &W;
    s16 r[4];
    u8 c[4];
    u8 a;
    f32 v;
    f32 s;
    func_001B4EF0(&w->lerp[18], r, &a, 0, 1.0f);
    r[2] = -1;
    r[3] = -1;
    switch (w->f1DA) {
    case 0:
        s = vu0Micro00(0.05235988f * (f32)w->f1DB);
        v = 64.0f * s + 64.0f;
        CS_C4(c, v);
        CS_DRAW(0x4F);
        break;
    case 1:
        if (w->f1DB < 0x1E) {
            v = 128.0f + 255.0f * (f32)w->f1DB / 60.0f;
            CS_C4(c, v);
            CS_DRAW(0x4F);
        } else {
            v = 255.0f - 255.0f * ((f32)w->f1DB - 30.0f) / 60.0f;
            CS_C4(c, v);
            CS_DRAW(0x50);
        }
        break;
    case 2:
        s = vu0Micro00(0.05235988f * (f32)w->f1DB);
        v = 128.0f - 64.0f * s;
        CS_C4(c, v);
        CS_DRAW(0x50);
        break;
    case 3:
        break;
    }
}

char *func_0019D370(int ch);            /* tu_0019D020: a character's title by its level */
int func_00311B60(int ch, int i);       /* value i of the character is at its limit */
extern char D_0038D8D8[];               /* .rodata "%d" (another unit's) */
extern const u16 D_0038D870[][2];       /* .rodata the two messages of each character */
/* the character's rows of D_00378680 (byte 1: the kind of its picture) */
typedef struct { u8 pad0[0x1550]; struct { u8 f0; u8 f1; u8 pad2[0x1E]; } r[1]; } CsChRows;
/* the font colour */
#define CS_COL(c)                                                                        \
    D_0047C0A4[0] = c;                                                                   \
    D_0047C0A8[0] = c;                                                                   \
    D_0047C0AC[0] = c;                                                                   \
    D_0047C0B0[0] = c;
/* text sel of the character at y, in smaller letters when it is higher than 0x28 */
#define CS_MSG(sel, y)                                                                   \
    k = D_0038D870[id][sel];                                                             \
    func_001475B0(D_00388EC0[k], buf, 0xCC, &w, &h);                                     \
    if (h > 0x28) {                                                                      \
        D_0047C0C0[0] = 14.0f;                                                           \
        D_0047C0C4[0] = 16.0f;                                                           \
        k = D_0038D870[id][sel];                                                         \
        func_001475B0(D_00388EC0[(u32)k], buf, 0xCC, NULL, NULL);                        \
    }                                                                                    \
    func_00146630(buf, r[0] + 0x10, r[1] + (y), 3, 0);

#pragma push
#pragma opt_dead_assignments off
#pragma opt_pulloutconstants off
/* the character panel of modes 0-2: c == 0 the labels, level, experience, name and value bars,
   else the two images and the two texts about the character */
//@ func_002AABA0 0x2aaba0
void func_002AABA0(s16 *r, u8 a, int c)
{
    CsRect q;
    s16 uv[4];
    int w;
    int h;
    u8 buf[0x208];
    u32 *pv;
    int save;
    int save2;
    int x;
    CsChara *ch;
    int lv;
    int col;
    int k;
    f32 sx;
    f32 sy;
    int id = W.list[W.cur];

    func_002A7F90(r[0], r[1], 0, r[2], r[3], a, 3);
    if (c == 0) {
        save = D_0047C0A4[0];
        CS_COL(6)
        x = r[0] + 0x16;
        func_0031DC50(9, x, r[1] + 8, 0, 3, a);
        func_0031DC50(8, x, r[1] + 0x1A, 0, 3, a);
        func_0031DC50(0xA, x, r[1] + 0x36, 0, 3, a);
        func_0031DC50(0, x, r[1] + 0x4C, 0, 3, a);
        func_0031DC50(1, x, r[1] + 0x5E, 0, 3, a);
        func_0031DC50(2, x, r[1] + 0x70, 0, 3, a);
        func_0031DC50(3, x, r[1] + 0x82, 0, 3, a);
        save2 = D_0047C0CC[0];
        D_0047C0CC[0] = 0x12;
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        ch = &((CsChara *)&D_004DEAB0)[id];
        lv = ch->f24;
        col = ((u8 *)ch)[0x28] == 0x31 ? 1 : 6;
        func_00120820(buf, D_0038D8D8, ((u8 *)ch)[0x28] + 1);
        func_0030B420(buf, r[0] + 0x48, r[1] + 8, 3, 0, col, 16.0f);
        col = lv == 99999 ? 1 : 6;
        func_00120820(buf, D_0038D8D8, lv);
        func_0030B420(buf, r[0] + 0x48, r[1] + 0x1A, 3, 0, col, 16.0f);
        func_00120820(buf, D_0038D8E0, func_0019D370(id));
        CS_COL(6)
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        func_00146F10(buf, r[0] + 0x4A, r[1] + 0x36, 0x92, 0x10, 3, 0);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        CS_COL(5)
        D_0047C0CC[0] = save2;
        func_001ADFA0(r[0] + 0x4A, r[1] + 0x2C, 0, 4, 4, 0x5C, 3, (f32)lv / 99999.0f, 0.0f, 1.0f);
        pv = &ch->f04;
        {
            f32 v = (f32)*pv / 320.0f;

            func_001ADFA0(r[0] + 0x4A, r[1] + 0x50, 0, 5, 5, 0x5C, 3, v, v, 1.0f);
        }
        col = func_00311B60(id, 0) ? 1 : 6;
        func_00120820(buf, D_0038D8D8, *pv);
        func_0030B610(buf, r[0] + 0xD4, r[1] + 0x4D, 3, 0, col, 14.0f);
        pv = &ch->f08;
        func_001ADFA0(r[0] + 0x4A, r[1] + 0x62, 0, 6, 6, 0x5C, 3, (f32)*pv / 320.0f, 0.0f, 1.0f);
        col = func_00311B60(id, 1) ? 1 : 6;
        func_00120820(buf, D_0038D8D8, *pv);
        func_0030B610(buf, r[0] + 0xD4, r[1] + 0x5F, 3, 0, col, 14.0f);
        pv = &ch->f0C;
        func_001ADFA0(r[0] + 0x4A, r[1] + 0x74, 0, 7, 7, 0x5C, 3, (f32)*pv / 200.0f, 0.0f, 1.0f);
        col = func_00311B60(id, 2) ? 1 : 6;
        func_00120820(buf, D_0038D8D8, *pv);
        func_0030B610(buf, r[0] + 0xD4, r[1] + 0x71, 3, 0, col, 14.0f);
        pv = &ch->f10;
        func_001ADFA0(r[0] + 0x4A, r[1] + 0x86, 0, 8, 8, 0x5C, 3, (f32)*pv / 200.0f, 0.0f, 1.0f);
        col = func_00311B60(id, 3) ? 1 : 6;
        func_00120820(buf, D_0038D8D8, *pv);
        func_0030B610(buf, r[0] + 0xD4, r[1] + 0x83, 3, 0, col, 14.0f);
        CS_COL(save)
    } else {
        save = D_0047C0A4[0];
        CS_COL(6)
        save2 = D_0047C0CC[0];
        D_0047C0CC[0] = 0x12;
        q = *(CsRect *)r;
        q.v[2] = 0x90;
        q.v[3] = 0x10;
        q.v[0] += 0x10;
        q.v[1] += 8;
        switch (((CsChRows *)D_00378680)->r[id].f1) {
        case 0:
            uv[0] = 0;
            uv[1] = 0x10;
            uv[2] = 0x90;
            uv[3] = 0x10;
            break;
        case 1:
            uv[0] = 0;
            uv[1] = 0;
            uv[2] = 0x90;
            uv[3] = 0x10;
            break;
        case 2:
            uv[0] = 0;
            uv[1] = 0x20;
            uv[2] = 0x90;
            uv[3] = 0x10;
            break;
        }
        func_002A75A0(0x5B, q.v, uv, a, 0, 3);
        sx = D_0047C0C0[0];
        sy = D_0047C0C4[0];
        q = *(CsRect *)r;
        q.v[2] = 0x60;
        q.v[3] = 0x10;
        q.v[0] += 0x10;
        q.v[1] += 0x20;
        uv[0] = 0;
        uv[1] = 0x20;
        uv[2] = 0x60;
        uv[3] = 0x10;
        func_002A75A0(0x5C, q.v, uv, a, 0, 3);
        CS_MSG(0, 0x32)
        D_0047C0C0[0] = sx;
        D_0047C0C4[0] = sy;
        q = *(CsRect *)r;
        q.v[2] = 0x60;
        q.v[3] = 0x10;
        q.v[0] += 0x10;
        q.v[1] += 0x5C;
        uv[0] = 0;
        uv[1] = 0x30;
        uv[2] = 0x60;
        uv[3] = 0x10;
        func_002A75A0(0x5C, q.v, uv, a, 0, 3);
        CS_MSG(1, 0x6E)
        D_0047C0A8[0] = save;
        D_0047C0A4[0] = save;
        D_0047C0B0[0] = save;
        D_0047C0AC[0] = save;
        D_0047C0C0[0] = sx;
        D_0047C0CC[0] = save2;
        D_0047C0C4[0] = sy;
    }
}
#pragma pop

/* the character panel (frame, labels, name, the five status bars). The "%s(%s)" call reads
   the THIRD argument's index byte first, through a volatile pointer (batch 76's scheduling
   rule, guide section 6 "Scheduling order of independent chains") */
//@ func_002AB6A0 0x2ab6a0
static void func_002AB6A0(s16 *r, u8 a)
{
    CsRect q;
    s16 uv[4];
    u8 buf[0x80];
    int id = W.list[W.cur];
    int save;
    int save2;
    int x;
    CsChara *ch;
    int lv;
    const u8 *t;

    func_002A7F90(r[0], r[1], 0, r[2], r[3], a, 3);
    save = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    q = *(CsRect *)r;
    q.v[2] = 0x30;
    q.v[3] = 0x10;
    q.v[0] += 0x10;
    q.v[1] += 8;
    uv[0] = 0;
    uv[1] = 0;
    uv[2] = 0x30;
    uv[3] = 0x10;
    func_002A75A0(0x5D, q.v, uv, a, 0, 3);
    x = r[0] + 0x10;
    func_0031DC50(8, x, r[1] + 0x1A, 0, 3, a);
    q = *(CsRect *)r;
    q.v[2] = 0x30;
    q.v[3] = 0x10;
    q.v[0] += 0x10;
    q.v[1] += 0x36;
    uv[0] = 0;
    uv[1] = 0x10;
    uv[2] = 0x30;
    uv[3] = 0x10;
    func_002A75A0(0x5D, q.v, uv, a, 0, 3);
    func_0031DC50(0, x, r[1] + 0x4C, 0, 3, a);
    func_0031DC50(1, x, r[1] + 0x5E, 0, 3, a);
    func_0031DC50(2, x, r[1] + 0x70, 0, 3, a);
    func_0031DC50(3, x, r[1] + 0x82, 0, 3, a);
    save2 = D_0047C0CC[0];
    D_0047C0CC[0] = 0x12;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    ch = &((CsChara *)&D_004DEAB0)[id];
    lv = ch->f24;
    t = D_0038C9F0 + id * 3;
    func_00120C98(buf, D_00398260[t[0x780]]);
    func_0030B380(buf, r[0] + 0x44, r[1] + 9, 3, 0, 16.0f);
    if (id == 0x14 || id == 0x15) {
        int kb = *(volatile u8 *)&t[0x77F];

        func_00120820(buf, D_0038D8E8, cs_nma(t[0x77E]), cs_nmb(kb));
    } else {
        func_00120820(buf, D_0038D8E0, cs_nma(t[0x77E]));
    }
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146F10(buf, r[0] + 0x44, r[1] + 0x36, 0x70, 0x10, 3, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = save;
    D_0047C0A8[0] = save;
    D_0047C0AC[0] = save;
    D_0047C0B0[0] = save;
    D_0047C0CC[0] = save2;
    func_001ADFA0(r[0] + 0x44, r[1] + 0x2C, 0, 4, 4, 0x5C, 3, (f32)lv / 99999.0f, 0.0f, 1.0f);
    {
        f32 v = (f32)ch->f04 / 320.0f;

        func_001ADFA0(r[0] + 0x44, r[1] + 0x50, 0, 5, 5, 0x5C, 3, v, v, 1.0f);
    }
    func_001ADFA0(r[0] + 0x44, r[1] + 0x62, 0, 6, 6, 0x5C, 3, (f32)ch->f08 / 320.0f, 0.0f, 1.0f);
    func_001ADFA0(r[0] + 0x44, r[1] + 0x74, 0, 7, 7, 0x5C, 3, (f32)ch->f0C / 200.0f, 0.0f, 1.0f);
    func_001ADFA0(r[0] + 0x44, r[1] + 0x86, 0, 8, 8, 0x5C, 3, (f32)ch->f10 / 200.0f, 0.0f, 1.0f);
}

/* the two character pictures of the cursor (interpolators 15 / 14), the step's previous
   character first */
//@ func_002ABD00 0x2abd00
static void func_002ABD00(void)
{
    CsWork *const w = &W;
    u8 a;
    s16 r[4];
    s16 q[4];
    int id;

    func_001B4EF0(&W.lerp[16], r, &a, 0, 1.0f);
    if (D_004E2DC0[0] == 3) {
        func_002AB6A0(r, a);
    } else {
        func_002AABA0(r, a, w->f1D9 != 0);
    }
    id = W.list[W.cur];
    if (w->dir == 1) {
        id = w->list[(u8)((w->cur + w->n - 1) % w->n)];
    } else if (w->dir == 2) {
        id = w->list[(u8)((w->cur + 1) % w->n)];
    }
    func_001B4EF0(&w->lerp[15], r, &a, 0, 1.0f);
    q[2] = 0x40;
    q[3] = 0x40;
    q[0] = r[0] - 3;
    q[1] = r[1] - 0x10;
    func_002A93A0(id + 0x82, q, a, 0, 3);
    func_002A93A0(id + 0x68, r, a, 0, 3);
    func_001B4EF0(&w->lerp[14], r, &a, 0, 1.0f);
    q[2] = 0x40;
    q[3] = 0x40;
    q[0] = r[0] - 3;
    q[1] = r[1] - 0x10;
    func_002A93A0(W.list[W.cur] + 0x82, q, a, 0, 3);
    func_002A93A0(W.list[W.cur] + 0x68, r, a, 0, 3);
}

/* the phase-0xF choice panel: a frame (wider with 4 choices), the title image 0x57, the
   cursor box on choice sel and the 3 or 4 labels; a / sel are byte values (a u8, sel an int
   masked at each use; a `u8 sel` is spilled to its home slot instead of the labels' x) */
//@ func_002ABF20 0x2abf20
void func_002ABF20(s16 *r, u8 a, int sel, int k)
{
    CsT8 xs = *(CsT8 *)D_0039C1A0;
    CsRect q;
    int bw;
    int save;
    int four = 0;
    CsT16 e = *(CsT16 *)D_0036CB50;

    e.v[0] = xs.v[0] - 6;
    e.v[2] = xs.v[1] - 6;
    e.v[4] = xs.v[2] - 6;
    e.v[6] = xs.v[3] - 6;
    e.v[8] = xs.v[4] - 6;
    e.v[10] = xs.v[5] - 6;
    e.v[12] = xs.v[6] - 6;
    e.v[14] = xs.v[7] - 6;
    if (CGS->f254A[2][1] >= 2 && CGS->f254A[11][1] >= 2 && CGS->f254A[14][1] >= 2) {
        four = 1;
    }
    func_002A7790(r[0], r[1], 0, r[2] + (four ? 0x10 : 0), r[3], a, k);
    save = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    q = *(CsRect *)r;
    q.v[2] = -1;
    q.v[3] = 0xE;
    q.v[0] += 0x10;
    q.v[1] += 8;
    func_002A7550(0x57, q.v, a, 0, k);
    switch ((u8)sel) {
    case 0:
        bw = 0x32;
        break;
    case 1:
        bw = 0x48;
        break;
    case 2:
        bw = 0x34;
        break;
    case 3:
        bw = 0x40;
        break;
    }
    if (four) {
        func_0030F810(r[0] + e.v[(sel & 0xFF) * 2], r[1] + e.v[(sel & 0xFF) * 2 + 1], 0, bw, 0x10, 0x80, k);
        func_00146630(D_00380EF0, r[0] + xs.v[0], r[1] + 0x20, k, NULL);
        func_00146630(D_00380EF4, r[0] + xs.v[1], r[1] + 0x20, k, NULL);
        func_00146630(D_00380EF8, r[0] + xs.v[2], r[1] + 0x20, k, NULL);
        func_00146630(D_00380EFC, r[0] + xs.v[3], r[1] + 0x20, k, NULL);
    } else {
        func_0030F810(r[0] + e.v[8 + (sel & 0xFF) * 2], r[1] + e.v[8 + (sel & 0xFF) * 2 + 1], 0, bw, 0x10, 0x80, k);
        func_00146630(D_00380EF0, r[0] + xs.v[4], r[1] + 0x20, k, NULL);
        func_00146630(D_00380EF4, r[0] + xs.v[5], r[1] + 0x20, k, NULL);
        func_00146630(D_00380EF8, r[0] + xs.v[6], r[1] + 0x20, k, NULL);
    }
    D_0047C0A4[0] = save;
    D_0047C0A8[0] = save;
    D_0047C0AC[0] = save;
    D_0047C0B0[0] = save;
}

/* the name panel: the character picture (interpolator 12), its name in a frame
   (interpolator 22) */
//@ func_002AC370 0x2ac370
static void func_002AC370(void)
{
    u8 a;
    int w;
    int h;
    s16 r[4];
    u8 buf[0x100];
    char fmt[0x100];
    char name[0x40];

    func_001B4EF0(&W.lerp[12], r, &a, 0, 1.0f);
    func_002A93A0(W.chara, r, a, 0, 0);
    func_00120C98(fmt, D_0038910C);
    func_00120820(buf, fmt, func_0019D120(name, W.chara));
    func_001471D0(buf, &w, &h);
    w += 0x20;
    h += 0x10;
    func_001B4EF0(&W.lerp[22], r, &a, 0, 1.0f);
    r[0] -= (s16)(w >> 1);
    r[1] -= (s16)(h >> 1);
    func_001A9110(r[0], r[1], 0, w, h, a, 3);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C8[0] = a;
    D_0047C0C9[0] = a;
    D_0047C0CA[0] = a;
    D_0047C0CB[0] = a;
    func_00146630(buf, r[0] + 0x10, r[1] + 8, 3, NULL);
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    D_0047C0C8[0] = 0x80;
    D_0047C0C9[0] = 0x80;
    D_0047C0CA[0] = 0x80;
    D_0047C0CB[0] = 0x80;
}

/* the same frame without the picture (another text) */
//@ func_002AC540 0x2ac540
static void func_002AC540(void)
{
    u8 a;
    int w;
    int h;
    s16 r[4];
    u8 buf[0x100];
    char fmt[0x100];
    char name[0x40];

    func_00120C98(fmt, D_00389114);
    func_00120820(buf, fmt, func_0019D120(name, W.chara));
    func_001471D0(buf, &w, &h);
    w += 0x20;
    h += 0x10;
    func_001B4EF0(&W.lerp[22], r, &a, 0, 1.0f);
    r[0] -= (s16)(w >> 1);
    r[1] -= (s16)(h >> 1);
    func_001A9110(r[0], r[1], 0, w, h, a, 3);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C8[0] = a;
    D_0047C0C9[0] = a;
    D_0047C0CA[0] = a;
    D_0047C0CB[0] = a;
    func_00146630(buf, r[0] + 0x10, r[1] + 8, 3, NULL);
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    D_0047C0C8[0] = 0x80;
    D_0047C0C9[0] = 0x80;
    D_0047C0CA[0] = 0x80;
    D_0047C0CB[0] = 0x80;
}

/* the sort record of func_00118670 (tu_00118670.c T118Rec) */
typedef struct {
    f32 key;            /* 0x0 */
    int idx;            /* 0x4 */
    int pad[2];
} CsSort;
typedef struct { QVec r[4]; } CsMat;
void func_00118670(int n, CsSort *e);       /* tu_00118670: sorts by the key */
extern const s16 D_0038D7C0[13][2];         /* .rodata control points of the ring (x, y) */

/* the item slot of character c (0x18 = none) */
static inline int cs_slot(int c)
{
    int s = 0;

    switch (c) {
    case 0:
        s = 0;
        break;
    case 1:
        s = 1;
        break;
    case 2:
        s = 2;
        break;
    case 3:
        s = 3;
        break;
    case 4:
        s = 4;
        break;
    case 5:
        s = 5;
        break;
    case 6:
        s = 0x18;
        break;
    case 7:
        s = 6;
        break;
    case 8:
        s = 7;
        break;
    case 9:
        s = 8;
        break;
    case 0xA:
        s = 9;
        break;
    case 0xB:
        s = 0xA;
        break;
    case 0xC:
        s = 0x18;
        break;
    case 0xD:
        s = 0xB;
        break;
    case 0xE:
        s = 0xC;
        break;
    case 0xF:
        s = 0xD;
        break;
    case 0x10:
        s = 0xE;
        break;
    case 0x11:
        s = 0xF;
        break;
    case 0x12:
        s = 0x10;
        break;
    case 0x13:
        s = 0x11;
        break;
    case 0x14:
        s = 0x12;
        break;
    case 0x15:
        s = 0x13;
        break;
    case 0x16:
        s = 0x14;
        break;
    case 0x17:
        s = 0x15;
        break;
    case 0x18:
        s = 0x16;
        break;
    case 0x19:
        s = 0x17;
        break;
    }
    return s;
}

/* the vector's x / y as ints */
static inline void cs_xy(QVec *v, int *x, int *y)
{
    if (x != NULL) {
        *x = v->x;
    }
    if (y != NULL) {
        *y = v->y;
    }
}

/* the control points of path segment k */
#define CS_SEG(k)                                                   \
    for (j = 0; j < 4; j++) {                                       \
        m.r[j].x = D_0038D7C0[(k) * 3 + j][0];                      \
        m.r[j].y = D_0038D7C0[(k) * 3 + j][1];                      \
        m.r[j].z = 0.0f;                                            \
        m.r[j].w = 0.0f;                                            \
    }

/* Draws the ring of character pictures: each picture's place on a closed path of four Bezier
   segments, sorted back to front, then the item label and the two blinking frames */
//@ func_002AC6E0 0x2ac6e0
static void func_002AC6E0(void)
{
    u8 alpha;
    int wd;
    int ht;
    u8 col[4];
    int x;
    int y;
    s16 r2[4];
    s16 rect[0x1A][4];
    CsSort ents[0x1A];
    QVec wts;
    QVec res;
    CsMat m;
    CsMat m2;
    CsWork *const w = &W;
    f32 sc;
    f32 t;
    f32 a;
    f32 step;
    f32 u;
    f32 f;
    f32 s;
    int i;
    int j;
    int k;
    int img;
    int id;
    int mode;
    u8 a0v;
    u8 c;

    if (w->dir == 3) {
        t = 1.0f - w->timer / 15.0f;
    } else if (w->dir == 4) {
        t = w->timer / 15.0f;
    } else {
        t = w->timer / 15.0f;
    }
    step = 4.0f / w->n;
    for (i = 0; w->n > i; i++) {
        a = step * i;
        if (w->dir == 1) {
            a = step * (i + t);
        } else if (w->dir == 2) {
            a = step * (i - t);
        } else if (w->dir == 3) {
            a = t * (step * i);
        } else if (w->dir == 4) {
            a = t * (step * i);
        }
        if (4.0f < a) {
            a -= 4.0f;
        } else if (0.0f > a) {
            a += 4.0f;
        }
        if (0.0f > a) {
            a += 4.0f;
        }
        if (4.0f <= a) {
            a -= 4.0f;
        }
        if (1.0f >= a) {
            CS_SEG(0)
        } else if (2.0f >= a) {
            a -= 1.0f;
            CS_SEG(1)
        } else if (3.0f >= a) {
            a -= 2.0f;
            CS_SEG(2)
        } else if (4.0f >= a) {
            a -= 3.0f;
            CS_SEG(3)
        }
        u = 1.0f - a;
        wts.x = u * u * u;
        wts.y = 3.0f * a * u * u;
        wts.z = 3.0f * a * a * u;
        wts.w = a * a * a;
        vu0CopyMatrix(&m2, &m);
        vu0ApplyMatrix(&res, &m2, &wts);
        cs_xy(&res, &x, &y);
        rect[i][0] = x;
        rect[i][1] = y;
        if (i == 0) {
            ents[i].key = 448.0f;
        } else {
            ents[i].key = rect[i][1];
        }
        ents[i].idx = i;
    }
    func_00118670(w->n, ents);
    for (i = 0; w->n > i; i++) {
        k = ents[i].idx;
        f = (f32)i / w->n;
        sc = 0.3f + 0.4f * f;
        mode = 2;
        a0v = 0;
        alpha = 96.0f + 32.0f * f;
        if (i >= w->n / 2) {
            mode = 1;
            alpha = 64.0f + 64.0f * f;
        }
        if (k == 0) {
            mode = 0;
            alpha = 0x80;
            if (w->dir == 1 || w->dir == 2) {
                sc = 0.7f + 0.3f * (1.0f - t);
                a0v = 128.0f * (1.0f - t);
            } else {
                sc = 0.7f + 0.3f * t;
                a0v = 128.0f * t;
            }
        }
        id = w->list[(w->cur + k) % w->n];
        img = id * 3 + 0x1A;
        func_001B1AF0(w->buf, img, &wd, &ht);
        rect[k][0] -= (s16)(sc * D_0038D800[id][0]);
        rect[k][1] -= (s16)(sc * D_0038D800[id][1]);
        rect[k][2] = wd * sc;
        rect[k][3] = ht * sc;
        func_002A9410(img, rect[k], id, alpha, a0v, mode, sc);
    }
    if (D_004E2DC0[0] == 0 && (w->phase == 9 || w->phase == 0xA)) {
        {
            CsWork *const v = &W;
            id = v->list[v->cur];
        }
        r2[0] = 0x51;
        r2[1] = 0xFA;
        r2[2] = 0x78;
        r2[3] = 0x4C;
        if (w->dir == 3) {
            t = 1.0f - t;
        }
        if (CGS->f254A[cs_slot(id)][1] == 5) {
            func_002A7550(0x49, r2, 128.0f * (1.0f - t), 0, 1);
        } else if (CGS->f254A[cs_slot(id)][1] >= 2) {
            func_002A7550(0x4A, r2, 128.0f * (1.0f - t), 0, 1);
        }
    }
    if (w->phase == 9 || w->phase == 0xA || w->phase == 0xD || w->phase == 0xE || w->phase == 0x10) {
        func_001B4EF0(&w->lerp[20], r2, &alpha, 0, 1.0f);
        s = vu0Micro00(3.1415927f * ((f32)((u32)func_00102090() % 60) / 60.0f));
        c = 64.0f + 128.0f * s;
        col[0] = c;
        col[1] = c;
        col[2] = c;
        col[3] = 0x80;
        func_002A76E0(0x4D, r2, col, 1.0f, 1.0f, 0, 1);
        func_001B4EF0(&w->lerp[21], r2, &alpha, 0, 1.0f);
        func_002A76E0(0x4E, r2, col, 1.0f, 1.0f, 0, 1);
    }
}

/* step forward (phase 0xF: the choice; 9 / 0xA / 0xD / 0xE / 0x10: the character list) */
//@ func_002AD520 0x2ad520
void func_002AD520(void)
{
    CsWork *const w = &W;

    if (W.phase == 0xF) {
        int n;

        CS_NCHOICE(n)
        w->f1D8 = (w->f1D8 + 1) % n;
    } else if (w->phase == 9 || w->phase == 0xA || w->phase == 0xD || w->phase == 0xE ||
               w->phase == 0x10) {
        w->dir = 1;
        w->cur = (w->cur + 1) % w->n;
        CS_SLIDE(w)
    }
}

/* step back */
//@ func_002AD730 0x2ad730
void func_002AD730(void)
{
    CsWork *const w = &W;

    if (W.phase == 0xF) {
        int n;

        CS_NCHOICE(n)
        w->f1D8 = (w->f1D8 + n - 1) % n;
    } else if (w->phase == 9 || w->phase == 0xA || w->phase == 0xD || w->phase == 0xE ||
               w->phase == 0x10) {
        w->dir = 2;
        w->cur = (w->cur + w->n - 1) % w->n;
        CS_SLIDE(w)
    }
}

//@ func_002AD940 0x2ad940
void func_002AD940(int k)
{
    D_0039C710 = k;
}

//@ func_002AD950 0x2ad950
void func_002AD950(int k)
{
    D_0039C714 = k;
}

//@ func_002AD960 0x2ad960
void func_002AD960(void)
{
    D_0039C710 = 0;
    D_0039C714 = 0;
}

typedef struct {
    u8 pad0[0x2144];
    u8 flags[0x40];
} CsGs2;
#define CS_ADD(w)                   \
    (w)->list[(w)->n] = i;          \
    (w)->n++;

#pragma push
#pragma opt_dead_assignments off
/* builds the character list of the select screen for one player (k = 0: player 1, else 2) and
   puts the cursor on that player's character */
//@ func_002AD970 0x2ad970
static void func_002AD970(int k)
{
    CsWork *const w = &W;
    int i;

    W.n = 0;
    W.cur = 0;
    for (i = 0; i < 0x1A; i++) {
        if (((CsGs2 *)&D_004DEAB0)->flags[i >> 3] & (u8)(1 << (i % 8))) {
            if (D_004E2DC0[0] == 0) {
                if (k == 0) {
                    int c = cs_slot(i);

                    if (c != 0x18) {
                        if (cs_slot(D_0039C710) < 0x18 && c == cs_slot(D_0039C710)) {
                            w->cur = w->n;
                        }
                        CS_ADD(w)
                    }
                } else if (i != D_004E2DF0[0]) {
                    if (D_0039C714 < 0x1A && i == D_0039C714) {
                        w->cur = w->n;
                    }
                    CS_ADD(w)
                }
            } else if (D_004E2DC0[0] == 1 || D_004E2DC0[0] == 2) {
                if (k == 0) {
                    if (D_0039C710 < 0x1A && i == D_0039C710) {
                        w->cur = w->n;
                    }
                    CS_ADD(w)
                } else if (i != D_004E2DF0[0]) {
                    if (D_0039C714 < 0x1A && i == D_0039C714) {
                        w->cur = w->n;
                    }
                    CS_ADD(w)
                }
            } else if (D_004E2DC0[0] == 3) {
                int j;
                int found = 0;

                for (j = 0; j < func_003271D0(); j++) {
                    if (i == SG_GAME->pl[j].fD) {
                        found = 1;
                    }
                }
                if (!found) {
                    CS_ADD(w)
                }
            }
        }
    }
}
#pragma pop

/* the phase switch (21 cases, jtbl_0038DB20 from C; batch 85): sets the interpolators of each
   phase - `put` = at once, `at` + `to` = slide - in the order of each record's last store
   (batch 73's rule), the title object's interpolator D_005C1830.lerp in phases 6 / 0x14 */
#define CS_L(k) (&w->lerp[k])
#define CS_OL ((CsLerp *)&o->lerp)

//@ func_002ADEE0 0x2adee0
void func_002ADEE0(int k)
{
    CsWork *const w = &W;
    StObj *const o = &D_005C1830;
    u8 old = W.phase;

    W.phase = k;
    switch (*(volatile u8 *)&W.phase) {
    case 0:
        cs_put(CS_L(12), 0x200, 0, 0x130, 0x180, 0);
        cs_put(CS_L(13), 0x200, 0, 0x130, 0x180, 0);
        cs_put(CS_L(9), -0x150, 0x77, 0x150, 0xE8, 0);
        cs_put(CS_L(10), 0x3E, 0x138, 0x90, 0x20, 0);
        cs_put(CS_L(8), 0xC, -0x28, 0xD8, 0x28, 0);
        cs_put(CS_L(17), 0x149, 0xB, 0xA8, 0x18, 0);
        cs_put(CS_L(18), 0x172, 0x1C, 0x80, 0x18, 0);
        cs_put(CS_L(14), 0x200, 0x8D, 0xA8, 0x38, 0);
        cs_put(CS_L(15), 0x200, 0x8D, 0xA8, 0x38, 0);
        if (D_004E2DC0[0] == 3) {
            cs_put(CS_L(16), 0x200, 0xC4, 0xC8, 0x9A, 0);
        } else {
            cs_put(CS_L(16), 0x200, 0xC4, 0xEC, 0x9A, 0);
        }
        cs_put(CS_L(19), 8, 0x122, 0xF0, 0x38, 0);
        cs_put(CS_L(2), 0, 0, 0x200, 0x18, 0x80);
        cs_put(CS_L(3), 0, 0x170, 0x200, 0x10, 0x80);
        cs_put(CS_L(4), 0, -0x10, 0x168, 0x28, 0);
        cs_put(CS_L(6), 0, -0x28, 0x130, 0x38, 0);
        cs_put(CS_L(5), 0x98, 0x168, 0x168, 0x28, 0);
        cs_put(CS_L(7), 0xD0, 0x170, 0x130, 0x38, 0);
        cs_put(CS_L(20), 0x2E, 0x137, -1, -1, 0);
        cs_put(CS_L(21), 0xC8, 0x137, -1, -1, 0);
        cs_put(CS_L(22), 0, 0x100, -1, -1, 0);
        break;
    case 2:
        w->timer = 0x1E;
        cs_at(CS_L(12), 0x330, 0, 0x130, 0x180, 0);
        cs_to(CS_L(12), 0xD0, 0, 0x130, 0x180, 0x80, 0x1E);
        cs_at(CS_L(22), 0, 0xC0, -1, -1, 0);
        cs_to(CS_L(22), 0x100, 0xC0, -1, -1, 0x80, 0x1E);
        func_00244890(6, 0, 0x2CDC, 0x2CDC, 0x1000);
        break;
    case 3:
        w->timer = 0x1E;
        cs_to(CS_L(12), 0xD0, 0, 0x130, 0x180, 0, 0x1E);
        cs_to(CS_L(22), 0x200, 0xC0, -1, -1, 0, 0x1E);
        break;
    case 4:
        w->timer = 0x1E;
        cs_at(CS_L(22), 0, 0xC0, -1, -1, 0);
        cs_to(CS_L(22), 0x100, 0xC0, -1, -1, 0x80, 0x1E);
        func_00244890(6, 0, 0x2CDC, 0x2CDC, 0x1000);
        break;
    case 5:
        w->timer = 0x1E;
        cs_to(CS_L(22), 0x200, 0xC0, -1, -1, 0, 0x1E);
        break;
    case 6:
        w->timer = 0xF;
        cs_to(CS_OL, -0x50, 0, 0x2A0, 0x190, 0x80, 0xF);
        cs_to(CS_L(2), 0, -0x18, 0x200, 0x18, 0x80, 0xF);
        cs_to(CS_L(3), 0, 0x180, 0x200, 0x10, 0x80, 0xF);
        cs_to(CS_L(4), 0, 0, 0x168, 0x28, 0x80, 0xF);
        cs_to(CS_L(6), 0, 0, 0x130, 0x38, 0x80, 0xF);
        cs_to(CS_L(5), 0x98, 0x158, 0x168, 0x28, 0x80, 0xF);
        cs_to(CS_L(7), 0xD0, 0x148, 0x130, 0x38, 0x80, 0xF);
        break;
    case 7:
        if (old != 6 && old != 0xF) {
            cs_put(CS_L(2), 0, -0x18, 0x200, 0x18, 0);
            cs_put(CS_L(3), 0, 0x180, 0x200, 0x10, 0);
            cs_put(CS_L(4), 0, 0, 0x168, 0x28, 0x80);
            cs_put(CS_L(6), 0, 0, 0x130, 0x38, 0x80);
            cs_put(CS_L(5), 0x98, 0x158, 0x168, 0x28, 0x80);
            cs_put(CS_L(7), 0xD0, 0x148, 0x130, 0x38, 0x80);
            cs_put(CS_L(9), -0x150, 0x77, 0x150, 0xE8, 0);
            cs_put(CS_L(10), 0x3E, 0x138, 0x90, 0x20, 0);
            cs_put(CS_L(8), 0xC, -0x28, 0xD8, 0x28, 0);
            cs_put(CS_L(17), 0x149, 0xB, 0xA8, 0x18, 0x80);
            cs_put(CS_L(18), 0x172, 0x1C, 0x80, 0x18, 0);
            cs_put(CS_L(14), 0x138, 0x88, 0xC0, 0x48, 0);
            if (D_004E2DC0[0] == 3) {
                cs_put(CS_L(16), 0x200, 0xC4, 0xC8, 0x9A, 0);
            } else {
                cs_put(CS_L(16), 0x200, 0xC4, 0xEC, 0x9A, 0);
            }
            cs_put(CS_L(19), 8, 0x122, 0xF0, 0x38, 0);
            cs_put(CS_L(20), 0x2E, 0x137, -1, -1, 0);
            cs_put(CS_L(21), 0xC8, 0x137, -1, -1, 0);
            cs_put(CS_L(12), 0xD0, 0, 0x130, 0x180, 0x80);
        }
        w->f1D9 = 0;
        w->timer = 0xF;
        if (old != 0xF) {
            w->dir = 3;
            func_002AD970(0);
        } else {
            w->timer = 1;
        }
        func_001A49F0();
        cs_to(CS_L(12), 0xD0, 0, 0x130, 0x180, 0x80, 0xF);
        cs_to(CS_L(9), 7, 0x77, 0x150, 0xE8, 0x80, 0xF);
        cs_to(CS_L(10), 0x3E, 0x138, 0x90, 0x20, 0x80, 0xF);
        cs_to(CS_L(8), 0xC, 0xC, 0xD8, 0x28, 0x80, 0xF);
        cs_to(CS_L(17), 0x149, 0xB, 0xA8, 0x18, 0x80, 0xF);
        cs_to(CS_L(18), 0x172, 0x1C, 0x80, 0x18, 0x80, 0xF);
        cs_to(CS_L(20), 0x2E, 0x137, -1, -1, 0x80, 0xF);
        cs_to(CS_L(21), 0xC8, 0x137, -1, -1, 0x80, 0xF);
        cs_to(CS_L(14), 0x151, 0x8D, 0xA8, 0x38, 0x80, 0xF);
        if (D_004E2DC0[0] == 3) {
            cs_to(CS_L(16), 0x130, 0xC4, 0xC8, 0x9A, 0x80, 0xF);
        } else {
            cs_to(CS_L(16), 0x10C, 0xC4, 0xEC, 0x9A, 0x80, 0xF);
        }
        cs_to(CS_L(19), 8, 0x122, 0xF0, 0x38, 0x80, 0xF);
        break;
    case 9:
        w->f1D9 = 0;
        break;
    case 10:
        w->f1D9 = 1;
        break;
    case 13:
        w->f1D9 = 0;
        break;
    case 14:
        w->f1D9 = 1;
        break;
    case 16:
        w->f1D9 = 0;
        break;
    case 17:
        w->timer = 0xF;
        w->f1D9 = 0;
        w->dir = 3;
        func_002AD970(1);
        break;
    case 18:
        w->timer = 0xF;
        w->dir = 4;
        break;
    case 11:
        w->timer = 0xF;
        w->dir = 4;
        break;
    case 12:
        w->f1D9 = 0;
        w->timer = 0xF;
        if (old != 0xF) {
            w->dir = 3;
            func_002AD970(1);
        } else {
            w->timer = 1;
        }
        break;
    case 8:
        w->timer = 0xF;
        w->dir = 4;
        break;
    case 19:
        w->timer = 0xF;
        w->dir = 4;
        cs_to(CS_L(9), -0x150, 0x77, 0x150, 0xE8, 0, 0xF);
        cs_to(CS_L(10), 0x3E, 0x138, 0x90, 0x20, 0, 0xF);
        cs_to(CS_L(8), 0xC, -0x28, 0xD8, 0x28, 0, 0xF);
        cs_to(CS_L(17), 0x149, 0xB, 0xA8, 0x18, 0x80, 0xF);
        cs_to(CS_L(18), 0x172, 0x1C, 0x80, 0x18, 0, 0xF);
        cs_to(CS_L(14), 0x138, 0x88, 0xC0, 0x48, 0, 0xF);
        if (D_004E2DC0[0] == 3) {
            cs_to(CS_L(16), 0x200, 0xC4, 0xC8, 0x9A, 0, 0xF);
        } else {
            cs_to(CS_L(16), 0x200, 0xC4, 0xEC, 0x9A, 0, 0xF);
        }
        cs_to(CS_L(19), 8, 0x122, 0xF0, 0x38, 0, 0xF);
        cs_to(CS_L(20), 0x2E, 0x137, -1, -1, 0, 0xF);
        cs_to(CS_L(21), 0xC8, 0x137, -1, -1, 0, 0xF);
        if (D_004DEAB0.f4310 == 3) {
            cs_to(CS_L(12), 0x200, 0, 0x130, 0x180, 0, 0xF);
        } else {
            cs_to(CS_L(12), 0xD0, 0, 0x130, 0x180, 0x80, 0xF);
        }
        break;
    case 20:
        w->dir = 4;
        w->f1D9 = 0;
        w->timer = 0xF;
        cs_to(CS_L(12), 0x200, 0, 0x130, 0x180, 0, 0xF);
        cs_to(CS_L(9), -0x150, 0x77, 0x150, 0xE8, 0, 0xF);
        cs_to(CS_L(10), 0x3E, 0x138, 0x90, 0x20, 0, 0xF);
        cs_to(CS_L(8), 0xC, -0x28, 0xD8, 0x28, 0, 0xF);
        cs_to(CS_L(17), 0x149, 0xB, 0xA8, 0x18, 0, 0xF);
        cs_to(CS_L(18), 0x172, 0x1C, 0x80, 0x18, 0, 0xF);
        cs_to(CS_L(14), 0x138, 0x88, 0xC0, 0x48, 0, 0xF);
        if (D_004E2DC0[0] == 3) {
            cs_to(CS_L(16), 0x200, 0xC4, 0xC8, 0x9A, 0, 0xF);
        } else {
            cs_to(CS_L(16), 0x200, 0xC4, 0xEC, 0x9A, 0, 0xF);
        }
        cs_to(CS_L(19), 8, 0x122, 0xF0, 0x38, 0, 0xF);
        cs_to(CS_OL, -0x50, 0, 0x2A0, 0x190, 0x80, 0xF);
        cs_to(CS_L(2), 0, 0, 0x200, 0x18, 0x80, 0xF);
        cs_to(CS_L(3), 0, 0x170, 0x200, 0x10, 0x80, 0xF);
        cs_to(CS_L(4), 0, -0x10, 0x168, 0x28, 0, 0xF);
        cs_to(CS_L(6), 0, -0x28, 0x130, 0x38, 0, 0xF);
        cs_to(CS_L(5), 0x98, 0x168, 0x168, 0x28, 0, 0xF);
        cs_to(CS_L(7), 0xD0, 0x170, 0x130, 0x38, 0, 0xF);
        cs_to(CS_L(20), 0x2E, 0x137, -1, -1, 0, 0xF);
        cs_to(CS_L(21), 0xC8, 0x137, -1, -1, 0, 0xF);
        break;
    case 1:
        w->f1D9 = 0;
        break;
    }
}

//@ func_002AF320 0x2af320
u8 func_002AF320(void)
{
    return W.phase;
}

//@ func_002AF330 0x2af330
void func_002AF330(void)
{
    CsWork *const w = &W;

    if (W.buf == NULL) {
        w->buf = func_001026A0(1, 6, NULL, 0, 0, 0, "SceneCharaSel.c", 0x53E);
        func_00102930(0);
        w->f0 = 0;
    }
}

//@ func_002AF3A0 0x2af3a0
void func_002AF3A0(void)
{
    CsWork *const w = &W;

    func_001BF590(3, 6, 8);
    if (W.f0 != 0) {
        func_002ADEE0(0);
        w->f1DA = 0;
        w->f1DB = 0;
        w->f1D9 = 0;
        return;
    }
    func_00102930(1);
    w->timer = 0xF;
    w->phase = 0;
    w->dir = 3;
    w->cur = 0;
    w->f1D9 = 0;
    w->f1DA = 0;
    w->f1D8 = D_004E18C5[0];
    w->chara = 0x1A;
    w->f1DB = 0;
    func_002ADEE0(0);
    func_0030C130();
    w->f0 = 1;
}

//@ func_002AF460 0x2af460
void func_002AF460(void)
{
    CsWork *const w = &W;

    if (W.buf != NULL) {
        func_00102930(1);
        func_00102E90(w->buf);
        w->buf = NULL;
        w->f0 = 0;
    }
}

/* timer step: the phase that follows when the timer runs out; the blink counter f1DB */
//@ func_002AF4B0 0x2af4b0
void func_002AF4B0(void)
{
    CsWork *const w = &W;

    if (W.timer > 0) {
        w->timer--;
        if (w->timer == 0) {
            if (w->phase == 6) {
                func_002ADEE0(7);
            } else if (w->phase == 7) {
                if (D_004E2DC0[0] == 3) {
                    func_002ADEE0(0x10);
                } else {
                    func_002ADEE0(9);
                }
            } else if (w->phase == 0x13) {
                func_002ADEE0(1);
            } else if (w->phase == 0x14) {
                func_002ADEE0(1);
            } else if (w->phase == 0xB) {
                func_002ADEE0(0xC);
            } else if (w->phase == 0xC) {
                func_002ADEE0(0xD);
            } else if (w->phase == 8) {
                func_002ADEE0(7);
            } else if (w->phase == 0x11) {
                func_002ADEE0(0x10);
            } else if (w->phase == 0x12) {
                func_002ADEE0(0x11);
            }
        }
    }
    if (w->f1DB < 0x3C) {
        w->f1DB++;
        if (w->f1DB >= 0x3C) {
            if (w->f1DA == 0) {
                w->f1DB = 0;
            } else if (w->f1DA == 1) {
                w->f1DB = 0;
                w->f1DA = 2;
            } else if (w->f1DA == 2) {
                w->f1DB = 0;
            }
        }
    }
}

/* Matched with an optimizer pragma (batch 138 sweep, applied in batch 139): without it the mode
   range test has one extra instruction (98.0% with the pragma alone). `(int)a` in the
   func_002ABF20 call loads `a` first, as the original does (a cast argument is evaluated
   first). The pragma may stand for a source spelling nobody has found. */
#pragma push
#pragma opt_arithtransformation off
//@ func_002AF680 0x2af680
void func_002AF680(void)
{
    CsWork *const w = &W;
    u8 a;
    s16 r[4];

    if (D_004E2DC0[0] != 3) {
        func_002A6F90();
    }
    if (w->phase == 2 || w->phase == 3) {
        func_002AC370();
    } else if (w->phase == 4 || w->phase == 5) {
        func_002AC540();
    } else {
        func_002A9CB0();
        if (w->phase >= 7) {
            func_002AC6E0();
        }
        func_002ABD00();
        if (w->phase == 0xF) {
            func_001B4EF0(&w->lerp[19], r, &a, 0, 1.0f);
            func_002ABF20(r, (int)a, w->f1D8, 3);
        }
        if (D_004E2DC0[0] == 0 || D_004E2DC0[0] == 1) {
            func_002AA470();
        }
        if (D_004E2DC0[0] == 3 && (w->phase == 0x10 || w->phase == 0x11 || w->phase == 0x12)) {
            int n;

            func_002916A0(0x22, 0xAE, 3);
            n = func_003271E0();
            if (func_003271D0() < n) {
                r[0] = 0x10;
                r[1] = 0x30;
                r[2] = -1;
                r[3] = -1;
                func_002A7550(func_003271D0() + 0x53, r, 0x80, 0, 3);
            }
        }
    }
}
#pragma pop
