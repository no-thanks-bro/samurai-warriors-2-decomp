/* tu_0034D1E0: written from scratch as a staging file (batch 222), promoted in batch 223. The
   file map's row 0x34D1E0-0x3524F0 (25 functions); data rows: .rodata 0x399F50-0x39A270 (cut
   there in batch 223: from 0x39A270 on the items are tu_003524F0's), .data 0x36FD00-0x36FD40
   (func_00351E80's ids[] template), .sdata 0x39C318-0x39C320 (the initialiser template of
   func_0034E8B0's local table), .bss 0x5F3EB0-0x5F4204 (one work block, T34DWork below).
   Boundary: docs/notes/batch222.md, "Unit boundary".
   From this C object (config/units.csv): .rodata 0x399F50-0x39A270 (batch 233: the jump table
   of func_0034D1E0, the tables D_00399FC0 / D_0039A000 / D_0039A0B0 / D_0039A140 defined below
   in address order between the functions, "%d" of func_0034F0C0, func_0034FAA0's two strings,
   the jump tables of func_0034FAA0 / func_00350730), the .data and .sdata templates. The asm
   users of labels inside the tables (D_00399FC4 .. D_00399FD4, D_0039A001, D_0039A0A8 / 0A9,
   D_0039A14C) are written as base + offset by config/reloc_addrs.txt.

   The page drawing of the treasures state (StateTreasures.c, which calls this unit through
   func_0034D1E0 .. func_00352320 with its LINKDATA parts files W.f0D8 .. W.f0F4): the page
   change set-up func_0034D1E0 (it sets the interpolators of the work block and the busy flag
   W.busy that StateTreasures.c waits on as D_005F41F8), the frames, cards and lists of the
   eight pages, each part placed by a Bullet.c interpolator (func_001B4EF0), and the treasure
   counts of the .rodata table D_0039A000 (StateTreasures.c reads it too). */

#include "common.h"
#include "macros.h"         /* SPR, SCE_GS_SET_* */
#include "types.h"          /* D_004DEAB0, func_00105980 / 0x105A20, func_001077D0, the windows
                               func_0030DBC0 / 0x30E9A0 / 0x30EE30, func_0030B420, func_00120820 */
#include "tu_0030B0B0.h"  /* batch 257 */
#include "cmnparts.h"       /* CpBuf / CP_IMG, func_001B1890 */
#include "font.h"           /* D_0047C0A4 .. D_0047C0C4, func_00146F10 */
#include "BriefingCmnParts.h" /* func_0031DD70 */
#include "ScenePreBattle.h"  /* func_002CDBF0 */
#include "tu_002F9D10.h"    /* func_002FD9E0 / 0x2FDCA0 / 0x2FDD20 */
#include "tu_0030BFF0.h"    /* func_0030C740 */
#include "tu_0034D1E0.h"    /* this unit's functions StateTreasures.c calls */

/* ---- types ---- */

/* interpolator of Bullet.c's func_001B4EF0 (= SceneTitle.h StLerp) */
typedef struct {
    s16 cur[4];     /* 0x00 x, y, w, h */
    s16 tgt[4];     /* 0x08 */
    u8 a0;          /* 0x10 */
    u8 a1;          /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} T34DLerp;         /* 0x14 */

/* the blink object (tu_0030BFF0.c's TbfBlink: func_0030C190 starts it, func_0030C1B0 steps it) */
typedef struct {
    f32 t;          /* 0x00 */
    u8 a;           /* 0x04 the alpha */
    u8 hi;          /* 0x05 */
    u8 lo;          /* 0x06 */
    u8 pad7;
    int dir;        /* 0x08 1 = up */
    int hold;       /* 0x0C nonzero = stopped */
    u8 pad10[8];
} T34DBlink;        /* 0x18 */

/* the unit's .bss 0x5F3EB0-0x5F4204 */
typedef struct {
    u64 tex[0x36];          /* 0x000 D_005F3EB0 texture handles (func_00350B30) */
    u8 pad1B0[0x14];        /* 0x1B0 (no label) */
    T34DLerp lerp[18];      /* 0x1C4 D_005F4074 .. D_005F41C8 */
    T34DBlink blink;        /* 0x32C D_005F41DC blink object (func_0030C190) */
    u32 f344;               /* 0x344 D_005F41F4 frame counter of page 0 (func_0034E960) */
    int busy;               /* 0x348 D_005F41F8 nonzero while a page change runs
                               (StateTreasures.c reads it) */
    u8 pad34C[8];
} T34DWork;

/* a cast view of the game state D_004DEAB0 (types.h GameState): its offsets stay in the
   load's displacement, where the direct members fold them into %lo */
typedef struct {
    u8 pad0[0x2548];
    u8 rec[0x40][4];        /* 0x2548 = GameState.f2548 */
    u8 pad2648[0x2DDE - 0x2648];
    u8 bits[0x10];          /* 0x2DDE (= D_004E188E) */
    u8 own[7];              /* 0x2DEE (= D_004E189E) the treasures owned */
    u8 bits2[0x10];         /* 0x2DF5 (= D_004E18A5) */
} T34DGs;
#define T34D_GS ((T34DGs *)&D_004DEAB0)

/* sprite coordinates: y (and h) scaled 640/480 * 448/512 */
#define T34D_SY(v) ((v) * 640 / 480 * 448 / 512)
#define T34D_X(v) ((v) * 16 + 0x7000)
#define T34D_Y(v) ((T34D_SY(v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)

/* ---- data (all extern) ---- */

extern T34DWork D_005F3EB0;
#define W D_005F3EB0

/* .rodata tables of this unit, defined below between the functions (their place decides their
   address): */
/* a frame's texture layout (func_0034DEF0, 0x18 per frame kind k): the widths of the left /
   middle / right columns and the heights of the top / middle / bottom rows (texels) */
typedef struct {
    int lw;     /* 0x00 */
    int mw;     /* 0x04 */
    int rw;     /* 0x08 */
    int th;     /* 0x0C */
    int mh;     /* 0x10 */
    int bh;     /* 0x14 */
} T34DFrame;
extern const T34DFrame D_00399FC0[2];
/* the treasure table: [k][0] = count, [k][1..] = ids (StateTreasures.c reads it too) */
extern const u8 D_0039A000[25][7];
/* per treasure of row k the level it opens at */
extern const u8 D_0039A0B0[24][6];
/* a row layout of the card strip (func_0034FF80, 0x10 per row, indexed by count - 2) */
typedef struct {
    int x;      /* 0x0 the first card's x */
    int f4;
    int sx;     /* 0x8 the first separator's x */
    int step;   /* 0xC card to card */
} T34DRow;
extern const T34DRow D_0039A140[5];
extern char *D_0037F7F0[];      /* .rodata record names (another unit's; ScenePreBattle.c) */
extern u8 D_0037A198[];         /* .rodata a byte per record id (tu_002C2160.c) */
extern u8 D_004E189E[];         /* (StateShop.c) */
extern u8 D_004E18A5[];         /* (StateShop.c) */
extern u8 D_004E187F[];
extern char *D_003826E0[];      /* .rodata record names (another unit's row) */

/* ---- functions of other units ---- */

int func_001B4EF0(T34DLerp *l, s16 *out, u8 *outb, int linear, f32 scale); /* Bullet.c */
/* tu_0030BFF0.c, not in its header: ScenePreBattle.c (which includes it) and tu_002ED2E0.c
   declare their own views of func_00315300 / func_00317F30 */
void func_00315070(CpBuf *b, int x, int y, int w, int h, int k, u8 id);
void func_00315300(void *b, int x, int y, int w, int h, int k, u8 id);
void func_00317F30(CpBuf *pk, u8 *t, int mode, int x, int y, int k, u8 id, int b);
void func_002F0FC0(void *b, CpBuf *c, int x, int y, int w, int h, int id, int k, int m); /* tu_002ED2E0.c */
void func_002FAD10(int k, CpBuf *b, int x, int y, int z, int c, u8 a);  /* tu_002F9D10.c */
void func_002FD460(CpBuf *b, int x, int y, int z, int w, int h, int alpha, int a, int *l, int n,
                   u8 c, u8 sel);                                        /* tu_002F9D10.c */

/* ---- this unit (the functions StateTreasures.c calls are in tu_0034D1E0.h) ---- */

static void func_0034DEF0(u64 *p, int x, int y, int z, int w, int h, int alpha, int k);
static void func_0034E670(u64 tex, int x, int y, int z, int w, int h, int alpha, int a, int k);
static void func_0034EE60(int id, CpBuf *pk, CpBuf *pb, int x, int y, int w, int h, int k, u8 alpha,
                   int have, int sel);
static void func_0034F0C0(int id, CpBuf *pk, int x, int y, u8 a, int k);
static void func_0034F2F0(CpBuf *pk, int x, int y, int w, int h, u8 alpha, int k);
static int func_0034F7B0(u8 k, int j);
u8 func_0034F9B0(int k);
static void func_0034FAA0(u8 n, u8 cur, int x, int y, int z, int w, int h, int k, u8 alpha, int busy);
static void func_0034FF80(CpBuf *pa, void *pc, u8 n, int x, int y, int z, int f, u8 alpha, u8 cur);
static void func_00350C10(u64 tex, int x, int y, int z, int w, int h, int u, int v, int uw, int vh,
                   int alpha, int a, int centre);
static void func_00351000(CpBuf *a, CpBuf *c, int x, int y, int z, int f, u8 alpha, u8 cur);
static void func_00351E80(void *a, CpBuf *b, int x, int y, int z, int f, u8 alpha, u8 cur);

typedef enum { T34D_0 } T34DIdx;    /* loop counter (guide section 6, rule (A)) */

/* ---- functions ---- */

/* interpolator commands (SceneTitle.c st_lerp_at / st_lerp_to): at = the current rect and alpha,
   time 0; to = the target rect, alpha and length */
static inline void t34d_at(T34DLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->a0 = a;
}

static inline void t34d_to(T34DLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n)
{
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->a1 = a;
    l->len = n;
}

/* both rects and alphas at once (func_0034D1E0's lerp[0]: this body order; at + to: 98.4%) */
static inline void t34d_from(T34DLerp *l, s16 x0, s16 y0, s16 w0, s16 h0, s16 x1, s16 y1, s16 w1,
                             s16 h1, u8 a0, u8 a1, u8 n)
{
    l->cur[0] = x0;
    l->cur[1] = y0;
    l->cur[2] = w0;
    l->cur[3] = h0;
    l->tgt[0] = x1;
    l->tgt[1] = y1;
    l->tgt[2] = w1;
    l->tgt[3] = h1;
    l->time = 0;
    l->a0 = a0;
    l->a1 = a1;
    l->len = n;
}

/* the page change set-up of step k (StateTreasures.c): the busy flag, the interpolators of the
   parts that move in, the sounds (func_002F9D10) and the cursor blink */
//@ func_0034D1E0 0x34D1E0
void func_0034D1E0(int k) {
    W.f344 = 0;
    W.busy = 1;
    t34d_from(&W.lerp[0], 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x80, 10);
    switch (k) {
    case 18:
        func_002F9D10(0x16);
        break;
    case 19:
        func_002F9D10(0x19);
        break;
    case 20:
        func_002F9D10(0x18);
        break;
    case 21:
        func_0030C190((TbfBlink *)&W.blink, 1.0f, 0, 0x40, 0, 1);
        func_0030C190((TbfBlink *)&W.blink, 1.0f, 0, 0x40, 0, 1);
        break;
    case 24:
        W.blink.a = W.blink.lo;
        W.blink.dir = 0;
        W.blink.hold = 1;
        break;
    case 23:
        W.blink.a = W.blink.lo;
        W.blink.dir = 1;
        W.blink.hold = 0;
        break;
    case 25:
        func_002F9D10(0x1A);
        break;
    case 26:
        func_002F9D10(0x1B);
        break;
    case 27:
        func_002F9D10(0x1C);
        break;
    case 0:
        t34d_at(&W.lerp[5], 0, -0x28, 0x130, 0x38, 0);
        t34d_to(&W.lerp[5], 0, 0, 0x130, 0x38, 0x80, 0xF);
        t34d_at(&W.lerp[6], 0, -0x10, 0x168, 0x28, 0);
        t34d_to(&W.lerp[6], 0, 0, 0x168, 0x28, 0x80, 0xF);
        t34d_at(&W.lerp[7], 0xD0, 0x170, 0x130, 0x38, 0);
        t34d_to(&W.lerp[7], 0xD0, 0x148, 0x130, 0x38, 0x80, 0xF);
        t34d_at(&W.lerp[8], 0x98, 0x168, 0x168, 0x28, 0);
        t34d_to(&W.lerp[8], 0x98, 0x158, 0x168, 0x28, 0x80, 0xF);
        t34d_at(&W.lerp[4], 0xC, -0x24, 0xD8, 0x24, 0x80);
        t34d_to(&W.lerp[4], 0xC, 0xC, 0xD8, 0x24, 0x80, 0xF);
        break;
    case 3:
        t34d_at(&W.lerp[4], 0xC, -0x24, 0xD8, 0x24, 0x80);
        t34d_to(&W.lerp[4], 0xC, 0xC, 0xD8, 0x24, 0x80, 0xF);
        break;
    case 2:
        t34d_from(&W.lerp[0], 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0, 10);
        break;
    case 10:
        func_002F9D10(9);
        break;
    case 17:
        func_002F9D10(0xB);
        break;
    case 11:
        func_002F9D10(10);
        break;
    case 5:
        t34d_at(&W.lerp[3], 0x338, 0x12, 0x138, 0x44, 0x80);
        t34d_to(&W.lerp[3], 0xCC, 0x12, 0x138, 0x44, 0x80, 10);
        t34d_at(&W.lerp[1], -0x120, 0x52, 0x120, 0x74, 0x80);
        t34d_to(&W.lerp[1], 0, 0x52, 0x120, 0x74, 0x80, 10);
        t34d_at(&W.lerp[2], -0xAB, 0x2C, 0xAB, 0x48, 0x80);
        t34d_to(&W.lerp[2], 0x10, 0x2C, 0xAB, 0x48, 0x80, 10);
        t34d_at(&W.lerp[9], -0xE8, 0xC0, 0xE8, 0x18, 0x80);
        t34d_to(&W.lerp[9], 8, 0xC0, 0xE8, 0x18, 0x80, 10);
        t34d_at(&W.lerp[10], 0x2E8, 0x9C, 0xE8, 0x84, 0x80);
        t34d_to(&W.lerp[10], 0x11C, 0x9C, 0xE8, 0x84, 0x80, 10);
        break;
    case 7:
        t34d_at(&W.lerp[3], 0x338, 0x12, 0x138, 0x44, 0x80);
        t34d_to(&W.lerp[3], 0xCC, 0x12, 0x138, 0x44, 0x80, 10);
        t34d_at(&W.lerp[1], -0x120, 0x52, 0x120, 0x74, 0x80);
        t34d_to(&W.lerp[1], 0, 0x52, 0x120, 0x74, 0x80, 10);
        t34d_at(&W.lerp[2], -0xAB, 0x2C, 0xAB, 0x48, 0x80);
        t34d_to(&W.lerp[2], 0x10, 0x2C, 0xAB, 0x48, 0x80, 10);
        t34d_at(&W.lerp[12], 0, 0, 0, 0, 0);
        t34d_to(&W.lerp[12], 0, 0, 0, 0, 0x80, 10);
        t34d_at(&W.lerp[13], 0x200, 0, 0, 0, 0x80);
        t34d_to(&W.lerp[13], 0, 0, 0, 0, 0x80, 10);
        break;
    case 8:
        t34d_at(&W.lerp[12], 0x103, 0x13E, 0, 0, 0x80);
        t34d_to(&W.lerp[12], 0x61, 0x122, 0x145, 0x38, 0x80, 10);
        break;
    case 9:
        t34d_at(&W.lerp[12], 0x61, 0x122, 0x145, 0x38, 0x80);
        t34d_to(&W.lerp[12], 0x103, 0x13E, 0, 0, 0x80, 10);
        break;
    case 12:
        t34d_at(&W.lerp[3], 0x338, 0x12, 0x138, 0x44, 0x80);
        t34d_to(&W.lerp[3], 0xCC, 0x12, 0x138, 0x44, 0x80, 10);
        func_002CDBF0(8);
        break;
    case 13:
        func_002CDBF0(10);
        break;
    case 14:
        t34d_at(&W.lerp[3], 0x338, 0x12, 0x138, 0x44, 0x80);
        t34d_to(&W.lerp[3], 0xCC, 0x12, 0x138, 0x44, 0x80, 10);
        break;
    case 15:
        t34d_at(&W.lerp[14], -0xF0, 0x50, 0x1C, 0x20, 0x80);
        t34d_to(&W.lerp[14], 0x11, 0x50, 0x1C, 0x20, 0x80, 10);
        t34d_at(&W.lerp[15], 0x2F4, 0x4E, 0xE2, 0x10C, 0x80);
        t34d_to(&W.lerp[15], 0x104, 0x4E, 0xE2, 0x10C, 0x80, 10);
        break;
    case 16:
        t34d_at(&W.lerp[16], -0xF0, 0x4D, 0x40, 0x30, 0x80);
        t34d_to(&W.lerp[16], 0x20, 0x4D, 0x40, 0x30, 0x80, 10);
        t34d_at(&W.lerp[17], 0x200, 0x4C, 0xD8, 0xBC, 0x80);
        t34d_to(&W.lerp[17], 0x116, 0x4C, 0xD8, 0xBC, 0x80, 10);
        break;
    }
}

const T34DFrame D_00399FC0[2] = {
    {8, 8, 8, 8, 8, 8},
    {0x10, 8, 0x10, 8, 8, 8},
};

/* a nine-slice frame (layout table D_00399FC0[k]) */
/* a y already scaled by T34D_SY */
#define T34D_YS(s) (((s) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define T34D_FUV(u, v) SCE_GS_SET_UV((u) * 16 | 8, (v) * 16 | 8)
#define T34D_FXYZ(x, y) SCE_GS_SET_XYZ(T34D_X(x), T34D_YS(y), 0xFFFE - z)
/* sprite n of the frame: colour, both UV words, the first corner; T34D_END its second corner */
#define T34D_SPR(n, x0, y0, u0, v0, u1, v1)                                              \
    p[(n) * 10 + 4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);              \
    p[(n) * 10 + 5] = T34D_FUV(u0, v0);                                                   \
    p[(n) * 10 + 7] = T34D_FUV(u1, v1);                                                   \
    p[(n) * 10 + 6] = T34D_FXYZ(x0, y0);
#define T34D_END(n, x1, y1) p[(n) * 10 + 8] = T34D_FXYZ(x1, y1);

/* a nine-slice frame, nine GS sprites into the packet p (0x50 bytes each) for a box at x / y of
   w x h, cut by the layout table D_00399FC0[k] */
//@ func_0034DEF0 0x34def0
static void func_0034DEF0(u64 *p, int x, int y, int z, int w, int h, int alpha, int k) {
    int sy;
    int lw, rw, th, bh;
    int mw, mh;     /* the middle column's / row's texels */
    int iw, ih;     /* the middle column's / row's size on the screen */
    int x1, x2;
    int y1, y2;
    sy = T34D_SY(y);
    h = T34D_SY(h);
    if (w < 8) {
        w = 8;
    }
    if (h < 8) {
        h = 8;
    }
    rw = D_00399FC0[k].rw;
    lw = D_00399FC0[k].lw;
    bh = D_00399FC0[k].bh;
    th = D_00399FC0[k].th;
    T34D_SPR(0, x, sy, 0, 0, lw, th)
    T34D_END(0, x + lw, sy + th)
    mw = D_00399FC0[k].mw;
    x1 = x + lw;
    T34D_SPR(1, x1, sy, lw, 0, mw + lw, th)
    iw = w - lw - rw;
    x2 = iw + x1;
    T34D_END(1, x2, sy + th)
    y1 = sy + th;
    T34D_SPR(2, x2, sy, mw + lw, 0, rw + (mw + lw), th)
    T34D_END(2, rw + x2, y1)
    mh = D_00399FC0[k].mh;
    T34D_SPR(3, x, y1, 0, 8, lw, mh + 8)
    ih = h - th - bh;
    y2 = ih + y1;
    T34D_END(3, x1, y2)
    T34D_SPR(4, x1, y1, lw, 8, mw + lw, mh + 8)
    T34D_END(4, x2, y2)
    T34D_SPR(5, x2, y1, mw + lw, 8, rw + (mw + lw), mh + 8)
    T34D_END(5, rw + x2, y2)
    T34D_SPR(6, x, sy + h - th, 0, 0x10, lw, bh + 0x10)
    T34D_END(6, x1, bh + (sy + h - th))
    T34D_SPR(7, x1, sy + h - th, lw, 0x10, mw + lw, bh + 0x10)
    T34D_END(7, x2, bh + (sy + h - th))
    T34D_SPR(8, x2, sy + h - th, mw + lw, 0x10, rw + (mw + lw), bh + 0x10)
    T34D_END(8, rw + x2, bh + (sy + h - th))
}

/* a 3 x 3 frame of nine sprite packets of one texture (func_0034DEF0 fills them) */
//@ func_0034E670 0x34E670
static void func_0034E670(u64 tex, int x, int y, int z, int w, int h, int alpha, int a, int k) {
    u64 *p[9];
    int i;
    for (i = 0; i < 9; i++) {
        p[i] = func_00105980(tex, 0);
        p[i][3] = tex;
    }
    func_0034DEF0(p[0], x, y, z, w, h, alpha, k);
    for (i = 0; i < 9; i++) {
        func_00105A20(p[i], a);
    }
}

/* the four corner parts of every page (images 0x31, 0x33, 0x30, 0x32) */
//@ func_0034E760 0x34E760
void func_0034E760(CpBuf *b) {
    s16 r[4];
    u8 a;
    func_001B4EF0(&W.lerp[5], r, &a, 0, 1.0f);
    func_001B1890(b, 0x31, r[0], r[1], 0, r[2], r[3], a, 0, 0);
    func_001B4EF0(&W.lerp[6], r, &a, 0, 1.0f);
    func_001B1890(b, 0x33, r[0], r[1], 0, r[2], r[3], a, 0, 0);
    func_001B4EF0(&W.lerp[7], r, &a, 0, 1.0f);
    func_001B1890(b, 0x30, r[0], r[1], 0, r[2], r[3], a, 0, 0);
    func_001B4EF0(&W.lerp[8], r, &a, 0, 1.0f);
    func_001B1890(b, 0x32, r[0], r[1], 0, r[2], r[3], a, 0, 0);
}

/* the page title (image 0x25 + the page's entry of the .sdata template) */
//@ func_0034E8B0 0x34E8B0
void func_0034E8B0(CpBuf *b, int page) {
    s16 r[4];
    u8 t[8] = {0, 1, 2, 4, 5, 6, 7, 3};
    u8 a;
    func_001B4EF0(&W.lerp[4], r, &a, 0, 1.0f);
    func_001B1890(b, t[page] + 0x25, r[0], r[1], 0, r[2], r[3], a, 0, 0);
}

/* image i of the pack b through its entry table e (ScenePreBattle.c pb_img: the u32 index keeps
   `i + C` as an add before the scaling) */
static inline void *t34d_img(CpBuf *b, CpEnt *e, u32 i) {
    return (u8 *)b + b->size * e[i].idx;
}

/* page 0: the cursor bar on entry cur and the six entries (images 0x1B ..) sliding in from the
   left, one more every second frame of the counter W.f344 (22 frames, then W.busy = 0); the
   entry cur full bright, the others at 0.45 */
//@ func_0034E960 0x34E960
void func_0034E960(CpBuf *b, u8 cur) {
    u8 a;
    u8 cnt;
    int i;
    CpEnt *e;
    void *img;
    TexInfo *ti;
    f32 sc;
    u8 al;
    f32 fx;
    int x;
    u64 *p;
    func_0030C740(-0x3C, cur * 0x1C + 0x5B, 0x100, 0x1C, 0, 0x80);
    W.busy = func_001B4EF0(&W.lerp[0], NULL, &a, 0, 1.0f);
    cnt = W.f344 / 2 + 1 < 6 ? W.f344 / 2 + 1 : 6;
    if (W.f344 < 0x16) {
        W.f344++;
    } else {
        W.busy = 0;
    }
    i = 0;
    if (cnt > 0) {      /* the loop guarded twice (guide: `int i = 0; if (n > 0) { for (; ...` */
        for (; i < cnt; i++) {
            e = (CpEnt *)((u8 *)b + 0x10);
            img = t34d_img(b, e, i + 0x1B);
            ti = func_001072C0(img);
            if (i == cur) {
                sc = 1.0f;
            } else {
                sc = 0.45f;
            }
            al = 128.0f * sc;
            fx = -ti->w + (18.0f + ti->w) / 10.0f * (W.f344 - i * 2);
            fx = 18.0f > fx ? fx : 18.0f;  /* MIN(fx, 18.0f) compares the other way round */
            x = fx;
            p = func_00105980(
                func_00107000(func_00104B00(img, 0x1D00, 0), func_00104E20(img, 0x3FFC, 0)), 0);
            p[4] = SCE_GS_SET_RGBAQ(al, al, al, a, 0x3F800000);
            p[5] = SCE_GS_SET_UV(8, 8);
            p[7] = SCE_GS_SET_UV((ti->w - 1) * 16 | 8, (ti->h - 1) * 16 | 8);
            p[6] = SCE_GS_SET_XYZ(T34D_X(x), T34D_Y(i * 0x1C + 0x5D), 0xFFFE);
            p[8] = SCE_GS_SET_XYZ(T34D_X(ti->w + x), T34D_Y(ti->h + 0x5D + i * 0x1C), 0xFFFE);
            func_00105A20(p, 0);
        }
    }
}

/* one record line of page 1: window, the record's name and image (or image 0x3E if not
   had) */
//@ func_0034EE60 0x34EE60
static void func_0034EE60(int id, CpBuf *pk, CpBuf *pb, int x, int y, int w, int h, int k, u8 alpha,
                   int have, int sel) {
    func_0030E9A0(x, y, 0, w, h, alpha, k);
    if (sel == 1) {
        func_0030EE30(x, y, 0, w, h, alpha, k);
    }
    if (have == 0) {
        func_001B1890(pb, 0x3E, x + w / 2, y + h / 2, 0, -1, -1, alpha, k, 1);
        return;
    }
    if ((u8)(id % 4) >= 3) {
        func_0030B750(D_0037F7F0[id], x + 0x44, y + 3, 0x80, 0, 0, 16.0f);
    } else {
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        func_00146F10(D_0037F7F0[id], x + 0x44, y + 3, 0x80, 0x10, 0, 0);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
    }
    func_00315070(pk, x + 0x20, y, 0x20, 0x16, k, id);
}

/* the record card: window, name, image, two labels and the number "%d" of D_0037A198 */
//@ func_0034F0C0 0x34F0C0
static void func_0034F0C0(int id, CpBuf *pk, int x, int y, u8 a, int k) {
    u8 buf[0x40];
    func_0030DBC0(x, y, 0, 0xE8, 0x84, 0x80, k);
    if ((u8)(id % 4) >= 3) {
        func_0030B750(D_0037F7F0[id], x + 0x10, y + 0x16, 0xCC, k, 0, 20.0f);
    } else {
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0C0[0] = 20.0f;
        D_0047C0C4[0] = 20.0f;
        func_00146F10(D_0037F7F0[id], x + 0x10, y + 0x16, 0xCC, 0x14, k, 0);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
    }
    func_00315070(pk, x + 0x18, y + 0x2E, 0x68, 0x4E, 0, id);
    func_0031DD70(0, x + 0x84, y + 0x2E, 0, -1, -1, k, a);
    func_0031DD70(1, x + 0x84, y + 0x40, 0, -1, -1, k, a);
    func_00120820(buf, "%d", D_0037A198[id]);
    func_0030B420(buf, x + 0xBC, y + 0x52, k, 0, 6, 16.0f);
}

/* an empty card: window and image 0x3D in its middle */
//@ func_0034F2F0 0x34F2F0
static void func_0034F2F0(CpBuf *pk, int x, int y, int w, int h, u8 alpha, int k) {
    func_0030DBC0(x, y, 0, w, h, 0x80, k);
    func_001B1890(pk, 0x3D, x + w / 2, y + h / 2, 0, -1, -1, alpha, k, 1);
}

/* page 1: the four records of the character l[pos], the card of the cursor's record, the
   character's image, name and list */
//@ func_0034F3C0 0x34f3c0
void func_0034F3C0(CpBuf *pk, CpBuf *pb, void *unused, CpBuf *pc, int dir, int *l, u8 e, u8 cur,
                   u8 pos) {
    s16 r[4];
    u8 a;
    u8 i;
    int id = l[pos];
    int n;
    int d;
    int h;
    W.busy = !func_001B4EF0(&W.lerp[9], r, &a, 0, 1.0f);
    for (i = 0; i < 4; i++) {
        n = i + id * 4;
        /* h assigned twice: the bit is computed before a is loaded (guide 6, "Scheduling
           order of independent chains") */
        h = 0;
        h = (T34D_GS->bits[n >> 3] & (u8)(1 << (n % 8))) != 0;
        func_0034EE60(n, pk, pb, r[0], r[1] + i * 24, r[2], r[3], 0, a, h, i == cur && dir == 3);
    }
    n = cur + id * 4;
    if (D_004E188E[n >> 3] & (u8)(1 << (n % 8))) {
        d = !func_001B4EF0(&W.lerp[10], r, &a, 0, 1.0f);
        W.busy = W.busy || d;
        func_0034F0C0(n, pk, r[0] - 0xC, r[1], 0x80, 0);
    } else {
        d = !func_001B4EF0(&W.lerp[10], r, &a, 0, 1.0f);
        W.busy = W.busy || d;
        func_0034F2F0(pb, r[0], r[1], 0xE8, 0x84, 0x80, 0);
    }
    d = !func_001B4EF0(&W.lerp[1], r, &a, 0, 1.0f);
    W.busy = W.busy || d;
    func_001B1890(pb, id, r[0], r[1], 0, -1, -1, a, 0, 0);
    d = !func_001B4EF0(&W.lerp[2], r, &a, 0, 1.0f);
    W.busy = W.busy || d;
    func_002FAD10(id, pc, r[0], r[1], 0, 0, a);
    d = !func_001B4EF0(&W.lerp[3], r, &a, 0, 1.0f);
    W.busy = W.busy || d;
    func_002FD460(pc, r[0], r[1], 0, 0x138, 0x44, a, 0, l, dir, e, pos);
}

const u8 D_0039A000[25][7] = {
    {0x05, 0x00, 0x26, 0x01, 0x02, 0x03, 0xFF},
    {0x04, 0x20, 0x3B, 0x3C, 0x04, 0xFF, 0xFF},
    {0x03, 0x05, 0x06, 0x07, 0xFF, 0xFF, 0xFF},
    {0x06, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D},
    {0x02, 0x3A, 0x0E, 0xFF, 0xFF, 0xFF, 0xFF},
    {0x03, 0x0F, 0x10, 0x11, 0xFF, 0xFF, 0xFF},
    {0x05, 0x12, 0x13, 0x14, 0x15, 0x16, 0xFF},
    {0x03, 0x3A, 0x17, 0x18, 0xFF, 0xFF, 0xFF},
    {0x04, 0x20, 0x3B, 0x19, 0x1A, 0xFF, 0xFF},
    {0x03, 0x05, 0x06, 0x1B, 0xFF, 0xFF, 0xFF},
    {0x05, 0x24, 0x25, 0x26, 0x1C, 0x1D, 0xFF},
    {0x05, 0x1E, 0x1F, 0x38, 0x20, 0x21, 0xFF},
    {0x05, 0x24, 0x25, 0x26, 0x27, 0x22, 0xFF},
    {0x03, 0x20, 0x27, 0x23, 0xFF, 0xFF, 0xFF},
    {0x06, 0x24, 0x25, 0x26, 0x20, 0x27, 0x28},
    {0x05, 0x1E, 0x1F, 0x29, 0x2A, 0x2B, 0xFF},
    {0x05, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0xFF},
    {0x05, 0x31, 0x32, 0x20, 0x33, 0x34, 0xFF},
    {0x05, 0x38, 0x20, 0x35, 0x36, 0x37, 0xFF},
    {0x04, 0x38, 0x20, 0x27, 0x39, 0xFF, 0xFF},
    {0x06, 0x3A, 0x26, 0x29, 0x3B, 0x3C, 0x3D},
    {0x04, 0x3E, 0x1F, 0x3F, 0x40, 0xFF, 0xFF},
    {0x04, 0x41, 0x26, 0x1C, 0x42, 0xFF, 0xFF},
    {0x04, 0x43, 0x44, 0x45, 0x46, 0xFF, 0xFF},
    {0x03, 0x47, 0x4B, 0x4C, 0xFF, 0xFF, 0xFF},
};

const u8 D_0039A0B0[24][6] = {
    {0x00, 0x01, 0x01, 0x02, 0x04, 0xFF},
    {0x00, 0x03, 0x04, 0x04, 0xFF, 0xFF},
    {0x00, 0x04, 0x04, 0xFF, 0xFF, 0xFF},
    {0x00, 0x01, 0x02, 0x03, 0x03, 0x04},
    {0x00, 0x04, 0xFF, 0xFF, 0xFF, 0xFF},
    {0x00, 0x04, 0x04, 0xFF, 0xFF, 0xFF},
    {0x00, 0x02, 0x03, 0x04, 0x04, 0x04},
    {0x00, 0x03, 0x04, 0xFF, 0xFF, 0xFF},
    {0x00, 0x01, 0x04, 0x04, 0xFF, 0xFF},
    {0x00, 0x04, 0x04, 0xFF, 0xFF, 0xFF},
    {0x00, 0x01, 0x03, 0x04, 0x04, 0xFF},
    {0x00, 0x02, 0x03, 0x04, 0x04, 0xFF},
    {0x00, 0x01, 0x02, 0x04, 0x04, 0xFF},
    {0x00, 0x03, 0x04, 0xFF, 0xFF, 0xFF},
    {0x00, 0x01, 0x02, 0x03, 0x04, 0x05},
    {0x00, 0x02, 0x03, 0x05, 0x05, 0xFF},
    {0x00, 0x02, 0x03, 0x04, 0x04, 0xFF},
    {0x00, 0x01, 0x02, 0x04, 0x04, 0xFF},
    {0x00, 0x01, 0x02, 0x03, 0x04, 0xFF},
    {0x00, 0x01, 0x03, 0x04, 0xFF, 0xFF},
    {0x00, 0x02, 0x02, 0x03, 0x04, 0x04},
    {0x00, 0x02, 0x04, 0x04, 0xFF, 0xFF},
    {0x00, 0x02, 0x02, 0x04, 0xFF, 0xFF},
    {0x00, 0x02, 0x03, 0x04, 0xFF, 0xFF},
};

const T34DRow D_0039A140[5] = {
    {0xB0, 0x60, 0xF0, 0x60},
    {0x80, 0x60, 0xC0, 0x60},
    {0x50, 0x60, 0x90, 0x60},
    {0x20, 0x60, 0x60, 0x60},
    {0x18, 0x50, 0x50, 0x50},
};

/* the list index of treasure j of character k (0x47 / 0x4B / 0x4C / 0x4D: special entries) */
//@ func_0034F7B0 0x34f7b0
static int func_0034F7B0(u8 k, int j) {
    int i;
    int n;
    u8 id = D_0039A000[k][(u8)j + 1];
    if (id < 0x47) {
        for (i = 0, n = 0; i < k; i++) {
            n += D_0039A000[(u8)i][0];
        }
        return n + j;
    }
    if (id == 0x47) {
        return 0x6A;
    }
    if (id == 0x4B) {
        return 0x6B;
    }
    if (id == 0x4C) {
        return 0x6C;
    }
    if (id == 0x4D) {
        return 0x68;
    }
    return -1;
}

/* how many of character k's treasures are open (by the game state's record k). Global although
   only func_0034FA70 calls it: static, its caller keeps cur in a1 across the call (33.3%) */
//@ func_0034F9B0 0x34f9b0
u8 func_0034F9B0(int k) {
    int lv = T34D_GS->rec[k][2];
    u8 i;
    if (T34D_GS->rec[k][3] >= 2) {
        return D_0039A000[(u8)k][0];
    }
    for (i = 0; i < D_0039A000[(u8)k][0]; i++) {
        if (D_0039A0B0[k][i] >= lv) {
            break;
        }
    }
    return i;
}

//@ func_0034FA70 0x34FA70
int func_0034FA70(int k, u8 cur) {
    return cur < func_0034F9B0(k);
}

/* the font settings of func_00146630 (font.h) for one text and back (the C0 store first:
   with C4 first the stores come out in another order) */
#define T34D_FONT_SET()                                                                   \
    D_0047C0A4[0] = 6;                                                                      \
    D_0047C0A8[0] = 6;                                                                      \
    D_0047C0AC[0] = 6;                                                                      \
    D_0047C0B0[0] = 6;                                                                      \
    D_0047C0C0[0] = 16.0f;                                                                  \
    D_0047C0C4[0] = 16.0f
#define T34D_FONT_RESET()                                                                   \
    D_0047C0C0[0] = 16.0f;                                                                  \
    D_0047C0C4[0] = 16.0f;                                                                  \
    D_0047C0A4[0] = 5;                                                                      \
    D_0047C0A8[0] = 5;                                                                      \
    D_0047C0AC[0] = 5;                                                                      \
    D_0047C0B0[0] = 5

/* row n of D_0039A000 (0 .. 0x17) -> character id (the inverse of t34d_chr below; the same
   int m = 0 / empty case 0 form) */
static inline int t34d_row_chr(int n) {
    int m = 0;
    switch (n) {
    case 0: m = 0; break;
    case 1: m = 1; break;
    case 2: m = 2; break;
    case 3: m = 3; break;
    case 4: m = 4; break;
    case 5: m = 5; break;
    case 6: m = 7; break;
    case 7: m = 8; break;
    case 8: m = 9; break;
    case 9: m = 10; break;
    case 10: m = 11; break;
    case 11: m = 13; break;
    case 12: m = 14; break;
    case 13: m = 15; break;
    case 14: m = 16; break;
    case 15: m = 17; break;
    case 16: m = 18; break;
    case 17: m = 19; break;
    case 18: m = 20; break;
    case 19: m = 21; break;
    case 20: m = 22; break;
    case 21: m = 23; break;
    case 22: m = 24; break;
    case 23: m = 25; break;
    }
    return m;
}

/* page 4's entry card: window, then (unless busy) for a row n < 0x18 the character's name and
   the record name of entry cur ("?????" while func_0034FA70 says it is not reached), for the
   other rows the record name of entry cur ("?????" while its bit of D_004E187F is clear) */
//@ func_0034FAA0 0x34FAA0
static void func_0034FAA0(u8 n, u8 cur, int x, int y, int z, int w, int h, int k, u8 alpha, int busy) {
    u8 buf[0x108];
    int tw;
    int th;
    int id;
    func_0030DBC0(x, y, z, w, h, alpha, k);
    if (busy) {
        return;
    }
    if (n < 0x18) {
        func_0019D120((char *)buf, t34d_row_chr(n));
        func_001471D0(buf, &tw, &th);
        T34D_FONT_SET();
        func_00146630(buf, x + (w - tw) / 2, y + 8, k, 0);
        T34D_FONT_RESET();
        if (!func_0034FA70(n, cur)) {
            func_00120820(buf, "?????");
        } else {
            func_00120820(buf, "%s", D_003826E0[D_0039A000[n][cur + 1]]);
        }
        func_001471D0(buf, &tw, &th);
        T34D_FONT_SET();
        func_00146630(buf, x + (w - tw) / 2, y + 0x20, k, 0);
        T34D_FONT_RESET();
    } else {
        id = D_0039A000[n][cur + 1];
        if (!(D_004E187F[id >> 3] & (u8)(1 << (id % 8)))) {
            func_00120820(buf, "%s", "?????");
        } else {
            func_00120820(buf, "%s", D_003826E0[id]);
        }
        func_001471D0(buf, &tw, &th);
        T34D_FONT_SET();
        func_00146630(buf, x + (w - tw) / 2, y + (h - th) / 2, k, 0);
        T34D_FONT_RESET();
    }
}

/* the card strip of treasure row n with its cursor card */
/* the game state's "seen" bits D_004E187F as a member (lbu 0x2DCF(base + id / 8)) */
typedef struct {
    u8 pad0[0x2DCF];
    u8 seen[0x10];          /* 0x2DCF (= D_004E187F) */
} T34DGs0;
#define T34D_GS0 ((T34DGs0 *)&D_004DEAB0)

/* draws the card strip of treasure row n: the separators between its cards, the cards but the
   cursor one, then the cursor frame (again with the blink alpha, additive) and the cursor card */
//@ func_0034FF80 0x34ff80
static void func_0034FF80(CpBuf *pa, void *pc, u8 n, int x, int y, int z, int f, u8 alpha, u8 cur) {
    int al;                 /* alpha, set after tex */
    int cnt;
    int r;
    void *img;
    TexInfo *ti;
    u64 tex;
    int i;
    u64 *p;
    int k;
    int id;
    int px2;
    u8 bk;
    cnt = D_0039A000[n][0];
    r = cnt - 2;
    img = CP_IMG(pa, 0x2F);
    ti = func_001072C0(img);
    tex = func_00107000(func_00104B00(img, 0x1D00, 0), func_00104E20(img, 0x3FFC, 0));
    for (i = 0; i < cnt - 1; i++) {
        p = func_00105980(tex, 0);
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        p[5] = SCE_GS_SET_UV(8, 8);
        p[7] = SCE_GS_SET_UV((ti->w - 1) * 16 | 8, (ti->h - 1) * 16 | 8);
        p[6] = SCE_GS_SET_XYZ(T34D_X(x + D_0039A140[r].sx + i * D_0039A140[r].step), T34D_Y(y + 0xE5),
                              0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(T34D_X(x + ti->w + D_0039A140[r].sx + i * D_0039A140[r].step),
                              T34D_Y(y + ti->h + 0xE5), 0xFFFE - z);
        func_00105A20(p, 0);
    }
    if (n < 0x18) {
        for (i = 0; i < cnt; i++) {
            if (func_0034FA70(n, i)) {
                k = func_0034F7B0(n, i);
            } else {
                k = 0x6D;
            }
            if (i != cur) {
                func_001B18F0(pc, k, x + D_0039A140[r].x + i * D_0039A140[r].step, y + 0xD6, z, 0x40,
                              0x30, 0, 0, 0x60, 0x48, alpha, 0, 0);
            }
        }
    } else {
        for (i = 0; i < cnt; i++) {
            id = D_0039A000[n][(u8)i + 1];
            if (T34D_GS0->seen[id >> 3] & (u8)(1 << (id % 8))) {
                k = func_0034F7B0(n, i);
            } else {
                k = 0x6D;
            }
            if (i != cur) {
                func_001B18F0(pc, k, x + D_0039A140[r].x + i * D_0039A140[r].step, y + 0xD6, z, 0x40,
                              0x30, 0, 0, 0x60, 0x48, alpha, 0, 0);
            }
        }
    }
    if (cur < cnt) {
        img = CP_IMG(pa, 0x1A);
        func_001072C0(img);
        tex = func_00107000(func_00104B00(img, 0x1D00, f), func_00104E20(img, 0x3FFC, f));
        al = alpha;
        x = x + D_0039A140[r].x + cur * D_0039A140[r].step;
        px2 = x - 0x12;
        func_0034E670(tex, px2, y + 0xC8, z, 0x64, 0x4C, al, f, 0);
        bk = func_0030C1B0(&W.blink);
        p = func_001051D0();
        p[2] = 0x48;                        /* ALPHA (0, 2, 0, 1): additive */
        p[3] = 0x43;
        func_00105310(p, f);
        func_0034E670(tex, px2, y + 0xC8, z, 0x64, 0x4C, bk, f, 0);
        p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);    /* ALPHA (0, 1, 0, 1, 0x80) */
        p[3] = 0x43;
        func_00105310(p, f);
        if (n < 0x18) {
            k = func_0034FA70(n, cur) ? func_0034F7B0(n, cur) : 0x6D;
        } else {
            id = D_0039A000[n][cur + 1];
            k = D_004E187F[id >> 3] & (u8)(1 << (id % 8)) ? func_0034F7B0(n, cur) : 0x6D;
        }
        func_001B1890(pc, k, x - 0x10, y + 0xCA, z, -1, -1, al, f, 0);
    }
}

/* character id k (0 .. 0x19) -> row of D_0039A000 (0 .. 0x17; 6 and 12 have none: 0x18).
   The int m with the default 0 set before the switch is what gives the original's a0 = 0 in
   the delay slot of the range test and the empty case 0 (a switch with returns: 77.7%). The
   caller tests 0x1A first, outside the inline (jtbl_0039A200 has 26 entries). */
static inline u8 t34d_chr(int k) {
    int m = 0;
    switch (k) {
    case 0: m = 0; break;
    case 1: m = 1; break;
    case 2: m = 2; break;
    case 3: m = 3; break;
    case 4: m = 4; break;
    case 5: m = 5; break;
    case 6: m = 0x18; break;
    case 7: m = 6; break;
    case 8: m = 7; break;
    case 9: m = 8; break;
    case 10: m = 9; break;
    case 11: m = 10; break;
    case 12: m = 0x18; break;
    case 13: m = 11; break;
    case 14: m = 12; break;
    case 15: m = 13; break;
    case 16: m = 14; break;
    case 17: m = 15; break;
    case 18: m = 16; break;
    case 19: m = 17; break;
    case 20: m = 18; break;
    case 21: m = 19; break;
    case 22: m = 20; break;
    case 23: m = 21; break;
    case 24: m = 22; break;
    case 25: m = 23; break;
    }
    return m;
}

/* page 4: the character list l (selected entry pos), the character's portrait and name when it
   has a row, the row's card (func_0034FF80) and, for a cur inside the row, its entry
   (func_0034FAA0) */
//@ func_00350730 0x350730
void func_00350730(CpBuf *pa, CpBuf *pb, void *pc, int *l, int dir, u8 e, u8 cur, u8 pos) {
    s16 r[4];
    u8 a;
    int k;
    u8 n;
    int d;
    k = l[pos];
    if (k == 0x1A) {
        n = 0x18;
    } else {
        n = t34d_chr(k);
    }
    W.busy = !func_001B4EF0(&W.lerp[3], r, &a, 0, 1.0f);
    func_002FD460(pb, r[0], r[1], 0, 0x138, 0x44, a, 0, l, dir, e, pos);
    if (n < 0x18) {
        d = !func_001B4EF0(&W.lerp[1], r, &a, 0, 1.0f);
        W.busy = W.busy || d;
        func_001B1890(pa, k, r[0], r[1], 0, -1, -1, a, 0, 0);
        d = !func_001B4EF0(&W.lerp[2], r, &a, 0, 1.0f);
        W.busy = W.busy || d;
        func_002FAD10(k, pb, r[0], r[1], 0, 0, a);
    }
    d = !func_001B4EF0(&W.lerp[13], r, &a, 0, 1.0f);
    W.busy = W.busy || d;
    func_0034FF80(pa, pc, n, r[0], r[1], 0, 0, 0x80, cur);
    if (cur < D_0039A000[n][0]) {
        d = !func_001B4EF0(&W.lerp[12], r, &a, 0, 1.0f);
        W.busy = W.busy || d;
        func_0034FAA0(n, cur, r[0], r[1], 0, r[2], r[3], 0, a, d);
    }
}

/* upload the 0x36 images of the pack b (16 per row of 64 x 72 texels) into W.tex, CLUTs from
   0x2540 on. The loop guarded twice (`if (i < 0x36) { for (; ...`, with the enum counter of
   rule (A) both guards stay) and the entry table through t34d_img's u32 index */
//@ func_00350B30 0x350B30
void func_00350B30(CpBuf *b) {
    T34DIdx i;
    int cbp;
    i = 0;
    cbp = 0x2540;
    if (i < 0x36) {
        for (; i < 0x36; i++) {
            W.tex[i] = func_001077D0(t34d_img(b, (CpEnt *)((u8 *)b + 0x10), i), (i % 16) * 64,
                                     (i / 16) * 72, 0x400, 0x200, 0x20C0, cbp);
            cbp += 4;
        }
    }
}

/* one sprite of texture tex at x / y (y and h scaled 640/480 * 448/512), size w x h, texels
   u, v, uw x vh; centre != 0: x / y is the middle */
//@ func_00350C10 0x350C10
static void func_00350C10(u64 tex, int x, int y, int z, int w, int h, int u, int v, int uw, int vh,
                   int alpha, int a, int centre) {
    u64 *p = func_00105980(tex, 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u * 16 | 8, v * 16 | 8);
    p[7] = SCE_GS_SET_UV((uw - 1 + u) * 16 | 8, (vh - 1 + v) * 16 | 8);
    if (centre) {
        p[6] = SCE_GS_SET_XYZ(T34D_X(x - w / 2), T34D_Y(y - h / 2), 0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(T34D_X(w + x - w / 2), T34D_Y(h + y - h / 2), 0xFFFE - z);
    } else {
        p[6] = SCE_GS_SET_XYZ(T34D_X(x), T34D_Y(y), 0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(T34D_X(w + x), T34D_Y(h + y), 0xFFFE - z);
    }
    func_00105A20(p, a);
}

/* func_00351000 (tu_0034D1E0, 0xC30) - MATCH, batch 288 (study): the parked file's best version with loop 2's cursor-arm texture call result named (`u64 g;` declared after ti; `g = func_00104B00(img, 0x1D00, 1); tex = func_00107000(g, func_00104E20(img, 0x3FFC, 1));`): the named local passed straight to a call is numbered among the declared locals after ti (tools/regwhatif.py: number r199 after r49 and before r84; declared after ti, p or k all match, before ti does not; g inside the call's argument list does not). Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0034D1E0.c --variants staging/fixes/tu_0034D1E0__func_00351000.c */
//@ func_00351000 0x351000
static void func_00351000(CpBuf *a, CpBuf *c, int x, int y, int z, int f, u8 alpha, u8 cur) {
    void *img;
    void *img2;
    u64 tex;
    int i;
    int px;
    int py;
    int cx;
    int cy;
    int u;
    int v;
    int al;
    TexInfo *ti;
    u64 g;
    u64 *p;
    u8 k;
    img = CP_IMG(a, 0x36);
    func_001072C0(img);
    tex = func_00107000(func_00104B00(img, 0x1D00, 0), func_00104E20(img, 0x3FFC, 0));
    al = alpha;
    for (i = 0; i < 0x36; i++) {
        px = x + i % 8 * 0x1E;
        py = y + i / 8 * 0x24;
        if (i == cur) {
            tex = func_00107000(func_00104B00(img, 0x1D00, 1), func_00104E20(img, 0x3FFC, 1));
            func_0034E670(tex, px - 9, py - 0xA, 0, 0x2E, 0x34, al, 1, 0);
            tex = func_00107000(func_00104B00(img, 0x1D00, 0), func_00104E20(img, 0x3FFC, 0));
        } else {
            func_0034E670(tex, px - 2, py - 2, 0, 0x20, 0x24, al, 0, 0);
        }
    }
    img = CP_IMG(a, 0x34);
    func_001072C0(img);
    tex = func_00107000(func_00104B00(img, 0x1D00, 0), func_00104E20(img, 0x3FFC, 0));
    for (i = 0; i < 0x36; i++) {
        if (!(T34D_GS->own[i >> 3] & (u8)(1 << (i % 8)))) {
            if (i == cur) {
                cx = x + (s32)i % 8 * 0x1E - 7;
                cy = y + (s32)i / 8 * 0x24 - 8;
                ti = func_001072C0(img);
                g = func_00104B00(img, 0x1D00, 1);
                tex = func_00107000(g, func_00104E20(img, 0x3FFC, 1));
                func_00313740(ti, tex, cx - 1, cy - 1, 0, 0x2C, 0x31, 0, 0, 0x1C, 0x20, 0x80, 1, 0, 0);
                tex = func_00107000(func_00104B00(img, 0x1D00, 0), func_00104E20(img, 0x3FFC, 0));
            } else {
                px = x + (s32)i % 8 * 0x1E;
                py = y + (s32)i / 8 * 0x24;
                func_00313740(func_001072C0(img), tex, px, py, 0, 0x1C, 0x21, 0, 0, 0x1C, 0x20, 0x80, 0, 0,
                              0);
            }
        }
    }
    for (i = 0; i < 0x36; i++) {
        if ((T34D_GS->own[i >> 3] & (u8)(1 << (i % 8)))) {
            if (i == cur) {
                cx = x + (s32)i % 8 * 0x1E - 7;
                cy = y + (s32)i / 8 * 0x24 - 8;
                p = func_00105730();
                func_001056F0(p);
                p[4] = SCE_GS_SET_XYZ(T34D_X(cx), T34D_Y(cy), 0xFFFE - z);
                p[6] = SCE_GS_SET_XYZ(T34D_X(cx + 0x2A), T34D_Y(cy), 0xFFFE - z);
                p[8] = SCE_GS_SET_XYZ(T34D_X(cx), T34D_Y(cy + 0x30), 0xFFFE - z);
                p[10] = SCE_GS_SET_XYZ(T34D_X(cx + 0x2A), T34D_Y(cy + 0x30), 0xFFFE - z);
                p[3] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                p[5] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                p[7] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                p[9] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                func_001057D0(p, 1);
            } else {
                px = x + (s32)i % 8 * 0x1E;
                py = y + (s32)i / 8 * 0x24;
                p = func_00105730();
                func_001056F0(p);
                p[4] = SCE_GS_SET_XYZ(T34D_X(px), T34D_Y(py), 0xFFFE - z);
                p[6] = SCE_GS_SET_XYZ(T34D_X(px + 0x1C), T34D_Y(py), 0xFFFE - z);
                p[8] = SCE_GS_SET_XYZ(T34D_X(px), T34D_Y(py + 0x20), 0xFFFE - z);
                p[10] = SCE_GS_SET_XYZ(T34D_X(px + 0x1C), T34D_Y(py + 0x20), 0xFFFE - z);
                p[3] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                p[5] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                p[7] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                p[9] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                func_001057D0(p, 0);
            }
        }
    }
    func_001072C0(CP_IMG(c, 0));
    for (i = 0; i < 0x36; i++) {
        u = i % 16 * 0x40;
        v = i / 16 * 0x48;
        if ((T34D_GS->own[i >> 3] & (u8)(1 << (i % 8)))) {
            if (i == cur) {
                cx = x + (s32)i % 8 * 0x1E - 7;
                cy = y + (s32)i / 8 * 0x24 - 8;
                func_00350C10(W.tex[i], cx, cy, 0, 0x2A, 0x30, u, v, 0x40, 0x46, 0x80, 1, 0);
            } else {
                px = x + (s32)i % 8 * 0x1E;
                py = y + (s32)i / 8 * 0x24;
                func_00350C10(W.tex[i], px, py, 0, 0x1C, 0x20, u, v, 0x40, 0x46, 0x80, 0, 0);
            }
        }
    }
    img = CP_IMG(a, 0x1A);
    func_001072C0(img);
    tex = func_00107000(func_00104B00(img, 0x1D00, 1), func_00104E20(img, 0x3FFC, 1));
    cx = x + cur % 8 * 0x1E - 7;
    cy = y + cur / 8 * 0x24 - 8;
    func_0034E670(tex, cx - 2, cy - 2, 0, 0x2E, 0x34, al, 1, 0);
    k = func_0030C1B0(&W.blink);
    p = func_001051D0();
    p[2] = 0x48;                        /* ALPHA (0, 2, 0, 1): additive */
    p[3] = 0x43;                        /* ALPHA_2 */
    func_00105310(p, 1);
    func_0034E670(tex, cx - 2, cy - 2, 0, 0x2E, 0x34, k, 1, 0);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);    /* ALPHA (0, 1, 0, 1, 0x80) */
    p[3] = 0x43;
    func_00105310(p, 1);
}

/* page 5 */
//@ func_00351C30 0x351C30
void func_00351C30(CpBuf *pa, void *pb, CpBuf *pc, u8 cur) {
    s16 r[4];
    u8 a;
    int d;
    int n;
    W.busy = !func_001B4EF0(&W.lerp[14], r, &a, 0, 1.0f);
    func_00351000(pa, pc, r[0], r[1], 0, 0, a, cur);
    n = cur;
    if (D_004E189E[n >> 3] & (u8)(1 << (n % 8))) {
        d = !func_001B4EF0(&W.lerp[15], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        func_002F0FC0(pb, pc, r[0], r[1], r[2], r[3], (u8)n, 0, 0);
    } else {
        d = !func_001B4EF0(&W.lerp[15], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        func_0034F2F0(pa, r[0], r[1], r[2], r[3], 0x80, 0);
    }
}

/* pages 3, 7, 2: the list windows of tu_002F9D10 */
//@ func_00351DF0 0x351DF0
void func_00351DF0(CpBuf *b, int *l, int n, u8 c, u8 sel) {
    W.busy = func_002FDD20(b, l, n, c, sel);
}

//@ func_00351E20 0x351E20
void func_00351E20(CpBuf *b, int *l, int n, u8 c, u8 side, u8 sel) {
    W.busy = func_002FDCA0(b, l, n, c, side, sel);
}

//@ func_00351E50 0x351E50
void func_00351E50(CpBuf *b, CpBuf *pk, int *l, int n, u8 c, u8 sel) {
    W.busy = func_002FD9E0(b, pk, l, n, c, sel);
}

/* page 6's grid: 5 rows of 3 cards (72 x 54 apart) with the frame texture of image 0x37, the
   cursor card cur larger, its frame drawn twice (the second time with the blink alpha and
   additive blending), then the record images of the 15 ids (shown when the bit of
   D_004E18A5 is set, else the empty image 0x35) */
//@ func_00351E80 0x351E80
static void func_00351E80(void *a, CpBuf *b, int x, int y, int z, int f, u8 alpha, u8 cur) {
    int ids[15] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15};
    int al;     /* first, and set after tex: alpha s7, tex fp */
    void *img;
    u64 tex;
    int i;
    int j;
    int base;
    int px;
    int py;
    int sx;
    int sy;
    u8 k;
    int n;
    u64 *p;
    img = CP_IMG(b, 0x37);
    func_001072C0(img);
    tex = func_00107000(func_00104B00(img, 0x1D00, 0), func_00104E20(img, 0x3FFC, 0));
    al = alpha;
    py = y;
    for (i = 0, base = 0; i < 5; i++) {
        px = x;
        for (j = 0; j < 3; j++) {
            if (cur == j + base) {
                func_0034E670(tex, px - 0x13, py - 0xF, z, 0x66, 0x4E, al, f + 1, 0);
            } else {
                func_0034E670(tex, px - 2, py - 2, z, 0x44, 0x34, al, f, 0);
            }
            px += 0x48;
        }
        base += 3;
        py += 0x36;
    }
    sx = x + cur % 3 * 0x48;
    sy = y + cur / 3 * 0x36;
    func_001B1890(b, 0x1A, sx - 0x13, sy - 0xF, 0, 0x66, 0x4E, 0x80, f + 1, 0);
    k = func_0030C1B0(&W.blink);
    p = func_001051D0();
    p[2] = 0x48;                        /* ALPHA (0, 2, 0, 1): additive */
    p[3] = 0x43;                        /* ALPHA_2 */
    func_00105310(p, f + 1);
    func_001B1890(b, 0x1A, sx - 0x13, sy - 0xF, 0, 0x66, 0x4E, k, f + 1, 0);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);    /* ALPHA (0, 1, 0, 1, 0x80) */
    p[3] = 0x43;
    func_00105310(p, f + 1);
    for (i = 0, base = 0; i < 5; i++) {
        px = x;
        for (j = 0; j < 3; j++) {
            n = ids[base + j];
            if (cur == j + base) {
                if (T34D_GS->bits2[n >> 3] & (u8)(1 << (n % 8))) {
                    func_00315300(a, px - 0x10, y - 0xC, 0x60, 0x48, f + 1, n);
                } else {
                    func_001B18F0(b, 0x35, px - 0x10, y - 0xC, 0, 0x60, 0x48, 0, 0, 0x68, 0x4E,
                                  0x80, f + 1, 0);
                }
            } else {
                if (T34D_GS->bits2[n >> 3] & (u8)(1 << (n % 8))) {
                    func_00315300(a, px, y, 0x40, 0x30, f, n);
                } else {
                    func_001B18F0(b, 0x35, px, y, 0, 0x40, 0x30, 0, 0, 0x68, 0x4E, 0x80, f, 0);
                }
            }
            px += 0x48;
        }
        y += 0x36;
        base += 3;
    }
}

/* page 6 */
//@ func_00352320 0x352320
void func_00352320(void *pa, CpBuf *pb, CpBuf *pc, u8 cur) {
    s16 r[4];
    u8 a;
    int d;
    int n = cur < 0xE ? cur : cur + 1;
    d = !func_001B4EF0(&W.lerp[16], r, &a, 0, 1.0f);
    W.busy = d;
    func_00351E80(pa, pb, r[0], r[1], 0, 0, a, cur);
    if (D_004E18A5[n >> 3] & (u8)(1 << (n % 8))) {
        func_001B4EF0(&W.lerp[17], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        func_00317F30(pc, pa, 0, r[0], r[1], 0, n, 0);
    } else {
        func_001B4EF0(&W.lerp[17], r, &a, 0, 1.0f);
        W.busy = d || W.busy;
        func_0034F2F0(pb, r[0], r[1], r[2], r[3], 0x80, 0);
    }
}
