/* SceneMugenSel.c -- 0x323930-0x327170 (31 functions, 0x3840 bytes).
   Written from scratch in staging (batch 64), promoted into the build in batch 65: the stage select of the shop's
   "mugen" mode (StateShop.c calls func_00326E30 / 0x326EE0 / 0x326FC0 / 0x3270C0 / 0x326250 and
   the asm func_002DD770 the rest). One work block D_005EC680 (MsWork: the parts pack, 16
   interpolators drawn with the cmnparts API through the wrappers func_00323930..func_00323A80,
   the phase / cursor bytes and the stage list), the stage records of D_00378680 + 0x1E60.
   Functions in address order; a function still in asm is a placeholder comment.
   Notes: docs/notes/batch64.md.

   Status: all 31 functions MATCH (27 since batch 65, the last four - func_00323DE0,
   func_003246D0, func_00324F80, func_00326250 - in batch 71, docs/notes/batch71.md). Static:
   func_00325B50 / 0x325C20 / 0x325CB0 (their only caller func_00325E50 keeps a0 / a1 /
   t-registers across the calls) and func_00325E50 (func_00326250 keeps t9 across it);
   everything else global. No pragmas.

   Data (docs/notes/batch64.md, batch71.md):
     .rodata 0x398E28-0x398E70 (this unit's): "%s" (func_00325450 / 0x3255E0), jtbl_00398E30
             (func_00326250), "SceneMugenSel.c" (func_00326E30) - all from C; "%4d" / "%2d"
             (0x398E18 / 0x398E20, before the range) and the price table D_00398E00 are externs
     .bss    0x5EC680-0x5EC810 D_005EC680 (MsWork); the file map's row starts at 0x5EC684, but
             D_005EC680 (the "set up" word) is used only by this unit and StateShop's asm
             func_002DD770
     .rodata of other units: D_00378680 (stage records), D_00381E00 (stage names),
             D_00389390 / 94 / 98 / D_00389740 (string pointers) */

#include "common.h"
#include "macros.h"
#include "types.h"
#include "linkdata.h"     /* func_001026A0 / func_00102930 / func_00102E90 */
#include "cmnparts.h"     /* CpBuf, CP_IMG, func_001B1460 / 0x1B1890 / 0x1B18F0 */
#include "font.h"         /* func_00146F10, the draw state D_0047C0A4 .. D_0047C0B0 */
#include "SceneTitle.h"   /* func_002A6F90, func_002A75A0 */
#include "SceneMugenSel.h"

/* ---- types ---- */

/* interpolator of Bullet.c's func_001B4EF0 (= ScenePreBattle.c PbLerp): SceneTitle.h's StLerp
   (batch 71: func_00326250 also sets the title object's one, D_005C1830.lerp) */
typedef StLerp MsLerp;

/* D_005EC680 (0x190): the unit's work block */
typedef struct {
    int f0;             /* 0x000 D_005EC680 1 = set up (func_00326EE0) */
    CpBuf *buf;         /* 0x004 D_005EC684 parts pack (LINKDATA 1/0x33 or 1/0x34) */
    MsLerp lerp[16];    /* 0x008 D_005EC688 .. D_005EC7B4 */
    u8 mode;            /* 0x148 D_005EC7C8 1 = the second pack (StateShop.c: extern u8 D_005EC7C8[]) */
    u8 phase;           /* 0x149 D_005EC7C9 */
    u8 prev;            /* 0x14A D_005EC7CA phase before the last step */
    u8 timer;           /* 0x14B D_005EC7CB */
    u8 f14C;            /* 0x14C 1 / 2 = last step back / forward, 3 = reset */
    u8 sel;             /* 0x14D D_005EC7CD floor group (x 10) */
    u8 cur;             /* 0x14E D_005EC7CE cursor in list */
    u8 old;             /* 0x14F previous sel / cur */
    u8 list[0x38];      /* 0x150 stage ids (func_00325E50) */
    u8 n;               /* 0x188 D_005EC808 entries in list */
    u8 top;             /* 0x189 D_005EC809 first entry shown */
    u8 pad18A[6];
} MsWork;
extern MsWork D_005EC680;
#define W D_005EC680

/* stage record at D_00378680 + 0x1E60 (34 bytes; StateShop.c ShopSt, ScenePreBattle.c PbSt) */
typedef struct {
    u8 pad0[4];
    u8 f4;          /* 0x04 index into D_00381E00 (name) */
    u8 pad5[0x14 - 5];
    u8 f14[2];      /* 0x14 game-state bits that must be set (0xFF = none) */
    u8 f16;         /* 0x16 required level + 1 (0xFF = any) */
    u8 f17;         /* 0x17 lowest level */
    u8 f18;         /* 0x18 highest level */
    u8 f19[2];      /* 0x19 excluded values of D_004E2DF0 */
    u8 f1B;         /* 0x1B group (0xFF = not a mugen stage) */
    u8 f1C[2];      /* 0x1C stages that must not be in the list */
    u8 f1E;         /* 0x1E item whose count must be >= 2 */
    u8 pad1F[0x22 - 0x1F];
} MsSt;
typedef struct {
    u8 pad0[0x1E60];
    MsSt st[1];     /* 0x1E60 */
} MsTblSt;
#define MST(i) (&((MsTblSt *)D_00378680)->st[i])

/* the game state block D_004DEAB0 as this unit reads it */
typedef struct {
    u8 pad0[0x2542];
    u8 bits[6];             /* 0x2542 bit array */
    u8 f2548[0x18][4];      /* 0x2548 item records, [k][3] = count */
} MsGs;
#define MGS ((MsGs *)&D_004DEAB0)

/* ---- data ---- */

extern s16 D_004E0FF0[];        /* .bss game-state word (D_004DEAB0 + 0x2540): highest floor */
/* D_005C1B04 (another scene's parts pack): SceneTitle.h (batch 69) */
extern u8 D_005C1CD6[];         /* .bss (SceneCharaSel) */
extern u8 D_005C1CDC[];         /* .bss (SceneCharaSel) */
extern u8 D_0039C29C[];         /* .sdata colour bytes (only the address is used) */
extern char *D_00381E00[];      /* .rodata stage name pointers */
extern char *const D_00389390;  /* .rodata string pointers (another unit's) */
extern char *const D_00389394;
extern char *const D_00389398;
extern char *const D_00389740;
extern u32 D_00398E00[];        /* .rodata floor-group prices (0, 500 .. 3000); also StateShop /
                                   StatePostBattle asm */
extern char D_00398E18[];       /* .rodata "%4d" (func_00323DE0 / 0x3246D0 / 0x324F80) */
extern char D_00398E20[];       /* .rodata "%2d" (func_00324F80) */

/* ---- functions of other units ---- */

/* (types.h: func_001013D0, func_001AD6D0, func_0030DBC0 / 0x30E9A0, func_00323850;
   SceneTitle.h: func_002A6F90, func_002A75A0) */
int func_001B4EF0(MsLerp *l, s16 *out, u8 *outb, int linear, f32 scale); /* Bullet.c */
void func_0030EE30(int x, int y, int z, int w, int h, int alpha, int k);    /* window (tu_0030D340) */
void func_0030F700(int x, int y, int z, int w, int h, void *col, int a, int b, int c);
void func_002AABA0(s16 *r, int a, int c);                       /* SceneCharaSel (asm) */
void func_002A93F0(int i, s16 *r, int a, int c, int b);         /* SceneCharaSel (asm) */
/* (types.h, batch 71: func_003238C0, func_0031DC50, func_0030B610, func_0030B500, D_00397810,
   D_00388EC0) */
void func_00147060(char *msg, int x, int y, int w, int h, int k, int c);  /* font.c (asm) */
void func_0031AA60(int a, int x, int y, int z, u8 alpha, int k);   /* tu_00315390 (asm); t0 `sb` */
/* tu_002EED40 region (asm); v int: the u32 money argument is converted, so loaded first */
void func_002EF4D0(CpBuf *b, int i, int x, int y, int w, int h, int v, int k);

/* ---- functions of this unit ---- */

void func_00323970(int i, s16 *r, int a, int c, int b);
void func_00323A30(s16 *r, int a, int b);
void func_00323DE0(void);
void func_003246D0(void);
void func_00324F80(int a, int sel, int x, int y, int alpha);
void func_00325450(int st, int sel, int x, int y, int a);
u8 func_00325940(void);
void func_003255E0(int sel, int x, int y, int a);

/* GS screen coordinates (ScenePreBattle.c PB_SY / PB_X / PB_Y): y scaled 640/480 * 448/512, and
   divided by the SPR 0x154 word */
#define MS_SY(y) ((y) * 640 / 480 * 448 / 512)
#define MS_X(v) ((v) * 16 + 0x7000)
#define MS_Y(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)

/* one sprite of texture tex: colour 0x80 with alpha al, texels (u0, v0)-(u1, v1), screen
   (xa, ya)-(xb, yb) through MS_X / MS_Y (the equal coordinates of neighbouring sprites are
   CSE'd across the calls, as in the original); p is the caller's u64 * */
#define MS_SPR(tex, u0, v0, u1, v1, xa, ya, xb, yb, al, k)                     \
    p = func_00105980(tex, 0);                                                   \
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);                   \
    p[5] = SCE_GS_SET_UV(u0, v0);                                                \
    p[7] = SCE_GS_SET_UV(u1, v1);                                                \
    p[6] = SCE_GS_SET_XYZ(MS_X(xa), MS_Y(ya), 0xFFFE);                           \
    p[8] = SCE_GS_SET_XYZ(MS_X(xb), MS_Y(yb), 0xFFFE);                           \
    func_00105A20(p, k);

/* a texel coordinate (PartsSugo6.c PS_UV) */
#define MS_UV(t) (((t) << 4) | 8)

/* font.c draw state: colour words and cell size (ScenePreBattle.c PB_COL / PB_CELL) */
#define MS_COL(c)                                                               \
    D_0047C0A4[0] = c;                                                          \
    D_0047C0A8[0] = c;                                                          \
    D_0047C0AC[0] = c;                                                          \
    D_0047C0B0[0] = c;
#define MS_CELL(w, h)                                                           \
    D_0047C0C0[0] = w;                                                          \
    D_0047C0C4[0] = h;

/* interpolator commands (SceneTitle.c st_lerp_put / st_lerp_at / st_lerp_to, the same bodies):
   put = at rect r with alpha a at once, at = start rect / alpha, to = target rect / alpha in n
   frames */
static inline void ms_put(MsLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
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

static inline void ms_at(MsLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->a0 = a;
}

static inline void ms_to(MsLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n)
{
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->a1 = a;
    l->len = n;
}

/* ======================================================================= functions ==== */

/* cmnparts wrappers on the unit's parts pack (SceneTitle.c func_002A7550.. on its own pack);
   the last two int arguments come in the opposite order of the cmnparts parameters */
//@ func_00323930 0x323930
void func_00323930(int i, f32 *pos, int a, int c, f32 sx, f32 sy)
{
    func_001B1460(W.buf, i, pos, a, 1, c, sx, sy);
}

//@ func_00323970 0x323970
void func_00323970(int i, s16 *r, int a, int c, int b)
{
    func_001B1890(W.buf, i, r[0], r[1], 0, r[2], r[3], a, b, c);
}

//@ func_003239C0 0x3239c0
void func_003239C0(int i, s16 *r, s16 *uv, int a, int c, int b)
{
    func_001B18F0(W.buf, i, r[0], r[1], 0, r[2], r[3], uv[0], uv[1], uv[2], uv[3], a, b, c);
}

//@ func_00323A30 0x323a30
void func_00323A30(s16 *r, int a, int b)
{
    func_001B1890(D_005C1B04[0], D_004E2DF0[0], r[0], r[1], 0, r[2], r[3], a, b, 0);
}

//@ func_00323A80 0x323a80
u64 func_00323A80(int i, int a)
{
    CpBuf *b = W.buf;

    return func_00104F90(CP_IMG(b, i), 0x1D00, 0x3FFC, a);
}

//@ func_00323AD0 0x323ad0
void func_00323AD0(void)
{
    u8 a;
    s16 r[4];

    func_002A6F90();
    func_001B4EF0(&W.lerp[6], r, &a, 0, 1.0f);
    func_00323A30(r, a, 0);
}

//@ func_00323B20 0x323b20
void func_00323B20(void)
{
    f32 pos[4];

    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    func_00323930(0x3D, pos, 0x80, 0, 1.0f, 1.0f);
}

//@ func_00323B70 0x323b70
void func_00323B70(void)
{
    MsWork *const w = &W;
    u8 a;
    s16 r[4];
    s16 uv[4];

    func_001B4EF0(&W.lerp[2], r, &a, 0, 1.0f);
    func_00323970(5, r, a, 0, 2);
    func_001B4EF0(&W.lerp[3], r, &a, 0, 1.0f);
    func_00323970(4, r, a, 0, 2);
    func_001B4EF0(&W.lerp[0], r, &a, 0, 1.0f);
    func_00323970(1, r, a, 0, 2);
    func_001B4EF0(&W.lerp[1], r, &a, 0, 1.0f);
    func_00323970(0, r, a, 0, 2);
    func_001B4EF0(&W.lerp[4], r, &a, 0, 1.0f);
    if (W.phase == 3) {
        func_00323970(0x15, r, a, 0, 2);
    } else if (w->phase == 4) {
        func_00323970(0x16, r, a, 0, 2);
    }
    if (W.mode != 1) {
        func_001B4EF0(&w->lerp[5], r, &a, 0, 1.0f);
        uv[0] = 0;
        uv[1] = 0x48;
        uv[2] = 0xA8;
        uv[3] = 0x18;
        func_002A75A0(0x51, r, uv, a, 0, 2);
    }
    if (w->phase == 3) {
        func_001AD6D0(D_00389390, 0x80, 2);
    } else if (w->phase == 4) {
        if (w->cur < w->n) {
            func_001AD6D0(D_00389394, 0x80, 2);
        } else {
            func_001AD6D0(D_00389398, 0x80, 2);
        }
    }
}

/* one digit n (0..9) of texture tex, a 0x15-pixel-wide sprite at r[0] + dx, r[1] + 4 (r and
   the alpha are read through pointers: after the packet call, as in the original) */
static inline void ms_dig(u64 tex, int n, s16 *r, u8 *a, int dx)
{
    u64 *p = func_00105980(tex, 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, *a, 0x3F800000);
    p[5] = SCE_GS_SET_UV(MS_UV(0), MS_UV(n * 0x20));
    p[7] = SCE_GS_SET_UV(MS_UV(0x18), MS_UV(n * 0x20 + 0x20));
    p[6] = SCE_GS_SET_XYZ(MS_X(r[0] + dx), MS_Y(MS_SY(r[1] + 4)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(MS_X(r[0] + dx + 0x15), MS_Y(MS_SY(r[1] + 4) + 0x20), 0xFFFE);
    func_00105A20(p, 4);
}

/* the phase-3 panel: the floor-group window with its two-digit floor number (fl = sel * 10 +
   1), the price ("%4d" of D_00398E00) with its icon, the group's text and the images of
   func_00324E20. One variable n for both digits: with a local per digit MWCC moves each
   division below the packet call (single-assignment locals are forward-substituted); the
   original computes them before it, into s0 */
//@ func_00323DE0 0x323de0
void func_00323DE0(void)
{
    MsWork *const w = &W;
    int fl = W.sel * 10 + 1;
    u64 tex;
    u64 *p;
    int save;
    int n;
    u8 a;
    s16 r[4];
    s16 r2[4];
    u8 buf[0x100];

    func_001B4EF0(&W.lerp[12], r, &a, 0, 1.0f);
    func_0030DBC0(r[0], r[1], 0, r[2], r[3], a, 4);
    r2[0] = r[0] + 0x37;
    r2[1] = r[1] + 3;
    r2[2] = -1;
    r2[3] = -1;
    func_00323970(0x13, r2, a, 0, 4);
    tex = func_00323A80(0x12, 4);
    if (fl >= 10) {
        n = fl / 10;
        ms_dig(tex, n, r, &a, 0x10);
    }
    n = fl % 10;
    ms_dig(tex, n, r, &a, 0x26);
    p = func_00105980(func_00323A80(0xF, 4), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(0x308, 0x108);
    p[6] = SCE_GS_SET_XYZ(MS_X(r[0] + 0xC8), MS_Y(MS_SY(r[1] + 0xE)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(MS_X(r[0] + 0xF8), MS_Y(MS_SY(r[1] + 0xE) + 0x12), 0xFFFE);
    func_00105A20(p, 4);
    MS_COL(6)
    func_00120820(buf, D_00398E18, D_00398E00[w->sel]);
    func_0030B610(buf, r[0] + 0x140, r[1] + 0xD, 4, 0, 6, 16.0f);
    func_0031DC50(0x1B, r[0] + 0x140, r[1] + 0xE, 0, 4, 0x80);
    save = D_0047C0A4[0];
    MS_COL(6)
    {
        /* the index in its own local: in place 0x21A * 4 folds into the address */
        int j = w->sel + 0x21A;
        func_00147060(D_00388EC0[j], r[0] + 0x10, r[1] + 0x22, r[2] - 0x28, 0x10, 4, 0);
    }
    MS_COL(save)
    func_001B4EF0(&w->lerp[11], r, &a, 0, 1.0f);
    func_002AABA0(r, a, 0);
    func_001B4EF0(&w->lerp[7], r, &a, 0, 1.0f);
    func_002A93F0(D_005C1CDC[D_005C1CD6[0]] + 0x68, r, a, 0, 4);
    r[2] = 0x40;
    r[3] = 0x40;
    r[0] -= 3;
    r[1] -= 0x10;
    func_002A93F0(D_005C1CDC[D_005C1CD6[0]] + 0x82, r, a, 0, 4);
    func_001B4EF0(&w->lerp[15], r, &a, 0, 1.0f);
    func_002EF4D0(W.buf, 0x3E, r[0], r[1], r[2], r[3], D_004E0BF8[0], 4);
}

/* the phase-4 panel: the floor header, then for the stage under the cursor (func_00325940 <
   0x38) its name image, a window with a three-sprite bar, the two prices ("%4d") with their
   icons, the description text and two more images. The first reads through W (folded), the
   ones after the test through w */
//@ func_003246D0 0x3246d0
void func_003246D0(void)
{
    MsWork *const w = &W;
    int st = func_00325940();
    u8 a;
    s16 r[4];
    u8 buf[0x200];

    func_0031AA60(D_004E2FA8[0] + 1, 0x10, 0x30, 0, 0x80, 4);
    func_001B4EF0(&W.lerp[15], r, &a, 0, 1.0f);
    func_002EF4D0(W.buf, 0x3E, r[0], r[1], r[2], r[3], D_004E0BF8[0], 4);
    if (st < 0x38) {
        u64 tex;
        int x;
        int y;
        int save;
        u64 *p;

        r[0] = 0xE1;
        r[1] = 0x5F;
        r[2] = -1;
        r[3] = -1;
        func_00323970(MST(st)->f4 + 0x17, r, 0x80, 0, 4);
        func_001B4EF0(&w->lerp[13], r, &a, 0, 1.0f);
        func_0030DBC0(r[0], r[1], 0, r[2], r[3], a, 4);
        tex = func_00323A80(0x14, 4);
        x = r[0];
        y = MS_SY(r[1] + 0x35);
        MS_SPR(tex, 8, 8, 0x108, 0x88, x, y, x + 0x10, y + 8, a, 4)
        MS_SPR(tex, 0x108, 8, 0x188, 0x88, x + 0x10, y, x + 0xF0, y + 8, a, 4)
        MS_SPR(tex, 0x188, 8, 0x288, 0x88, x + 0xF0, y, x + 0x100, y + 8, a, 4)
        save = D_0047C0A4[0];
        MS_COL(6)
        func_0031DC50(0x19, r[0] + 0x10, r[1] + 8, 0, 4, 0x80);
        func_00120820(buf, D_00398E18, func_00323850(D_004E2FA8[0], st));
        func_0030B610(buf, r[0] + 0xE0, r[1] + 7, 4, 0, 6, 16.0f);
        func_0031DC50(0x1B, r[0] + 0xE0, r[1] + 8, 0, 4, 0x80);
        func_0031DC50(0x1A, r[0] + 0x10, r[1] + 0x20, 0, 4, 0x80);
        func_00120820(buf, D_00398E18, func_003238C0(D_004E2FA8[0], st));
        func_0030B610(buf, r[0] + 0xE0, r[1] + 0x1F, 4, 0, 6, 16.0f);
        func_0031DC50(0x1B, r[0] + 0xE0, r[1] + 0x20, 0, 4, 0x80);
        MS_COL(save)
        func_001475B0(D_00397810[st], buf, r[2] - 0x20, 0, 0);
        MS_COL(6)
        MS_CELL(16.0f, 16.0f)
        func_00146630(buf, r[0] + 0x10, r[1] + 0x3C, 4, 0);
        MS_CELL(16.0f, 16.0f)
        MS_COL(5)
        func_001B4EF0(&w->lerp[14], r, &a, 0, 1.0f);
        func_00323970(0x11, r, 0x80, 0, 4);
        r[2] = 0x188;
        r[0] += 0x24;
        r[3] = 0x1C;
        func_00323970(6, r, 0x80, 0, 4);
    }
}

//@ func_00324E20 0x324e20
void func_00324E20(void)
{
    u8 a;
    s16 r[4];

    func_001B4EF0(&W.lerp[12], r, &a, 0, 1.0f);
    func_0030DBC0(r[0], r[1], 0, r[2], r[3], a, 4);
    func_001B4EF0(&W.lerp[10], r, &a, 0, 1.0f);
    func_00323970(0x10, r, a, 0, 4);
    func_001B4EF0(&W.lerp[11], r, &a, 0, 1.0f);
    func_002AABA0(r, a, 0);
    func_001B4EF0(&W.lerp[7], r, &a, 0, 1.0f);
    func_002A93F0(D_005C1CDC[D_005C1CD6[0]] + 0x68, r, a, 0, 1);
    r[2] = 0x40;
    r[3] = 0x40;
    r[0] -= 3;
    r[1] -= 0x10;
    func_002A93F0(D_005C1CDC[D_005C1CD6[0]] + 0x82, r, a, 0, 1);
}

/* the floor-group button of func_003253A0: window (dimmed when the group's price is above the
   money), floor number and price, two sprites. The parameter y is reused for its scaled value
   after a copy `ty` is taken (the original reads a3 itself for the scaling, before its copy into
   an s-register; a separate `int sy = MS_SY(y)` swaps y / alpha's s-registers) */
//@ func_00324F80 0x324f80
void func_00324F80(int a, int sel, int x, int y, int alpha)
{
    int ty = y;
    int g;
    int save;
    u64 *p;
    u8 buf[0x20];

    y = MS_SY(y);
    g = a / 10;
    if (sel) {
        func_0030EE30(x, ty, 0, 0xE0, 0x18, alpha, 1);
    } else {
        func_0030E9A0(x, ty, 0, 0xE0, 0x18, alpha, 1);
        if (D_00398E00[g] > D_004E0BF8[0]) {
            func_0030F700(x, ty, 0, 0xE0, 0x18, D_0039C29C, 0x4A, 0x4A, 1);
        }
    }
    save = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    func_00120820(buf, D_00398E20, a);
    func_0030B500(buf, x + 0x28, ty + 3, 1, 0);
    func_00120820(buf, D_00398E18, D_00398E00[g]);
    func_0030B500(buf, x + 0xC0, ty + 3, 1, 0);
    D_0047C0A4[0] = save;
    D_0047C0A8[0] = save;
    D_0047C0AC[0] = save;
    D_0047C0B0[0] = save;
    p = func_00105980(func_00323A80(0xC, 1), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(0x108, 0x108);
    p[6] = SCE_GS_SET_XYZ(MS_X(x + 0x28), MS_Y(y + 4), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(MS_X(x + 0x3C), MS_Y(y + 0x18), 0xFFFE);
    func_00105A20(p, 1);
    p = func_00105980(func_00323A80(0xE, 1), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(0x108, 0x108);
    p[6] = SCE_GS_SET_XYZ(MS_X(x + 0xC0), MS_Y(y + 4), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(MS_X(x + 0xD4), MS_Y(y + 0x18), 0xFFFE);
    func_00105A20(p, 1);
}

//@ func_003253A0 0x3253a0
void func_003253A0(void)
{
    MsWork *const w = &W;
    int i;
    int n = D_004E0FF0[0];

    /* y first: the IVs get their s-registers in the order of the expressions in the body */
    for (i = 0; i <= 5; i++) {
        int y = i * 0x22 + 0x97;
        if (n < i * 10) {
            break;
        }
        func_00324F80(i * 10 + 1, w->sel == i, 0x1C, y, 0x80);
    }
}

//@ func_00325450 0x325450
void func_00325450(int st, int sel, int x, int y, int a)
{
    int save;
    u8 buf[0x100];

    if (sel) {
        func_0030EE30(x, y, 0, 0xE0, 0x18, a, 1);
    } else {
        func_0030E9A0(x, y, 0, 0xE0, 0x18, a, 1);
        if (D_004E0BF8[0] < func_00323850(D_004E2FA8[0], st)) {
            func_0030F700(x, y, 0, 0xE0, 0x18, D_0039C29C, 0x4A, 0x4A, 1);
        }
    }
    save = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    func_00120820(buf, "%s", D_00381E00[MST(st)->f4]);
    func_00146F10(buf, x + 8, y + 4, 0xC8, 0x10, 1, 0);
    D_0047C0A4[0] = save;
    D_0047C0A8[0] = save;
    D_0047C0AC[0] = save;
    D_0047C0B0[0] = save;
}

//@ func_003255E0 0x3255e0
void func_003255E0(int sel, int x, int y, int a)
{
    int save;
    u8 buf[0x100];

    if (sel) {
        func_0030EE30(x, y, 0, 0xE0, 0x18, a, 1);
    } else {
        func_0030E9A0(x, y, 0, 0xE0, 0x18, a, 1);
    }
    save = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    func_00120820(buf, "%s", D_00389740);
    func_00146F10(buf, x + 8, y + 4, 0xC8, 0x10, 1, 0);
    D_0047C0A4[0] = save;
    D_0047C0A8[0] = save;
    D_0047C0AC[0] = save;
    D_0047C0B0[0] = save;
}

/* the stage list: scroll top so that cur is shown, draw up to 6 entries (the one equal to the
   entry under the cursor highlighted), the "back" entry, and the two scroll arrows (uv v = 0x20
   on the side that just scrolled). A PLAIN pointer w (a `const` one keeps the first two reads
   in s1 too; here they are folded `%lo`, the loops use the hoisted base) */
//@ func_003256E0 0x3256e0
void func_003256E0(void)
{
    MsWork *w = &W;
    int old = W.top;
    int i;
    int y;
    s16 r[4];
    s16 uv[4];

    while (w->cur < w->top) {
        w->top--;
    }
    while (w->cur >= w->top + 6) {
        w->top++;
    }
    for (y = 0x8E, i = 0; (w->n > 6 ? 6 : w->n) > i; y += 0x20, i++) {
        int k = w->list[i + w->top];
        func_00325450(k, w->cur < w->n ? w->list[w->cur] == k : 0, 8, y, 0x80);
    }
    func_003255E0(w->cur == i, 8, 0x110, 0x80);
    if (w->top > 0) {
        r[0] = 0x5E;
        r[1] = 0x48;
        r[2] = 0x28;
        r[3] = 0x20;
        uv[0] = 0;
        if (w->top < old) {
            uv[1] = 0x20;
        } else {
            uv[1] = 0;
        }
        uv[2] = 0x28;
        uv[3] = 0x20;
        func_003239C0(8, r, uv, 0x80, 0, 1);
    }
    if (w->n > w->top + 6) {
        r[0] = 0x5E;
        r[1] = 0x127;
        r[2] = 0x28;
        r[3] = 0x20;
        uv[0] = 0;
        if (old < w->top) {
            uv[1] = 0x20;
        } else {
            uv[1] = 0;
        }
        uv[2] = 0x28;
        uv[3] = 0x20;
        func_003239C0(7, r, uv, 0x80, 0, 1);
    }
}

//@ func_00325920 0x325920
u8 func_00325920(void)
{
    return W.sel * 10;
}

//@ func_00325940 0x325940
u8 func_00325940(void)
{
    MsWork *const w = &W;

    if (W.n == W.cur) {
        return 0x38;
    }
    return w->list[w->cur];
}

/* step the selection back (phase 3: floor group, phase 4: list cursor), wrapping */
//@ func_00325980 0x325980
void func_00325980(void)
{
    MsWork *const w = &W;

    if (W.phase != 5) {
        u8 p = w->phase;
        w->f14C = 1;
        w->prev = p;
        if (p == 3) {
            int m = D_004E0FF0[0];
            m -= m % 10;
            m = m > 0x32 ? 0x32 : m;
            w->old = w->sel;
            w->sel = (w->sel + m / 10) % (m / 10 + 1);
            w->timer = 0xF;
        } else if (p == 4) {
            int k = w->n + 1;
            w->old = w->cur;
            w->cur = (w->cur + k - 1) % k;
            w->timer = 0xF;
        }
    }
}

/* step the selection forward */
//@ func_00325A70 0x325a70
void func_00325A70(void)
{
    MsWork *const w = &W;

    if (W.phase != 5) {
        u8 p = w->phase;
        w->f14C = 2;
        w->prev = p;
        if (p == 3) {
            int m = D_004E0FF0[0];
            m = m > 0x32 ? 0x32 : m;
            w->old = w->sel;
            w->sel = (w->sel + 1) % (m / 10 + 1);
            w->timer = 0xF;
        } else if (p == 4) {
            int k = w->n + 1;
            w->old = w->cur;
            w->cur = (w->cur + 1) % k;
            w->timer = 0xF;
        }
    }
}

/* the scratchpad LCG (PartsSugo6.c ps_rand, MotionManager.c rand_sp) and a roll below n */
static inline u32 ms_rand(void)
{
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}
static inline u32 ms_roll(u32 n)
{
    if (n != 0) {
        return ms_rand() % n;
    }
    return 0;
}

/* shuffle t[0..n-1] with 100 random swaps (static: func_00325E50 keeps a1 / t-registers
   across the call) */
//@ func_00325B50 0x325b50
static void func_00325B50(int *t, int n)
{
    int i;

    for (i = 0; i < 100; i++) {
        int a = ms_roll(n);
        int b = ms_roll(n);
        int v = t[a];
        t[a] = t[b];
        t[b] = v;
    }
}

/* 0 when one of stage st's two excluded stages is in list[0..n-1] */
//@ func_00325C20 0x325c20
static int func_00325C20(int st, int n, int *list)
{
    MsSt *s = MST(st);
    int k;
    int j;

    for (k = 0; k < 2; k++) {
        if (s->f1C[k] != 0xFF) {
            for (j = 0; j < n; j++) {
                if (s->f1C[k] == list[j]) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* 1 when stage st can be offered now */
//@ func_00325CB0 0x325cb0
static int func_00325CB0(int st)
{
    MsSt *s = MST(st);
    int k;
    int lv;

    if (s->f1B == 0xFF) {
        return 0;
    }
    for (k = 0; k < 2; k++) {
        int b = s->f14[k];
        if (b != 0xFF) {
            if (!(MGS->bits[b >> 3] & (u8)(1 << (b % 8)))) {
                return 0;
            }
        }
    }
    lv = D_004E2FA8[0] + 1;
    if (s->f16 != 0xFF && lv != s->f16) {
        return 0;
    }
    if (s->f17 != 0xFF && lv < s->f17) {
        return 0;
    }
    if (s->f18 != 0xFF && s->f18 < lv) {
        return 0;
    }
    for (k = 0; k < 2; k++) {
        if (s->f19[k] != 0xFF && s->f19[k] == D_004E2DF0[0]) {
            return 0;
        }
    }
    if (s->f1E != 0xFF && MGS->f2548[s->f1E][3] < 2) {
        return 0;
    }
    return 1;
}

/* builds the stage list: every stage that can be offered (func_00325CB0) and does not clash
   with another candidate (func_00325C20), group 0 then group 1 shuffled; when fewer than 4,
   four slots get group 2 (30%) or 3 and are filled from those groups, shuffled; at most 4.
   static: func_00326250 keeps its work-block base in t9 across the call */
//@ func_00325E50 0x325e50
static void func_00325E50(void)
{
    MsWork *const w = &W;
    int cand[0x38];
    int grp[0x38];
    int g4[4];
    int cnt;
    int i;
    int n;
    int g;
    int m;
    int ct;

    /* one counter i for every loop; `i = m = 0` / `i = ct = 0` (chained) keep the original's
       unfolded `&cand[i]` / `&g4[i]` set-up from the zero register */
    cnt = 0;
    for (i = 0; i < 0x38; i++) {
        if (func_00325CB0(i)) {
            cand[cnt] = i;
            cnt++;
        }
    }
    for (i = 0; i < cnt; i++) {
        if (!func_00325C20(cand[i], cnt, cand)) {
            cand[i] = 0x38;
        }
    }
    n = 0;
    for (g = 0; g < 2; g++) {
        for (i = m = 0; i < cnt; i++) {
            int v = cand[i];
            if (v != 0x38 && g == MST(v)->f1B) {
                grp[m] = v;
                m++;
            }
        }
        func_00325B50(grp, m);
        for (i = 0; i < m; i++) {
            w->list[n] = grp[i];
            n++;
        }
    }
    if (n < 4) {
        for (i = 0; i < 4; i++) {
            if (i < n) {
                g4[i] = 0;
            } else {
                g4[i] = ms_rand() % 100 < 30 ? 2 : 3;
            }
        }
        for (g = 2; g < 4; g++) {
            for (i = m = 0; i < cnt; i++) {
                int v = cand[i];
                if (v != 0x38 && g == MST(v)->f1B) {
                    grp[m] = v;
                    m++;
                }
            }
            func_00325B50(grp, m);
            for (i = ct = 0; i < 4; i++) {
                if (g4[i] == g) {
                    w->list[n] = grp[ct];
                    ct++;
                    n++;
                    if (ct >= m) {
                        for (; i < 4; i++) {
                            g4[i] = 3;
                        }
                        break;
                    }
                }
            }
        }
    }
    n = n > 4 ? 4 : n;
    w->n = n;
}

/* the phase switch: sets up the 16 interpolators (and the title object's) for phase k. A store
   blast of constants: the commands per record in the original's order of LAST stores matched
   at once (tools/store_decode.py: all 522 stores in place); in case 2 the timer store before
   the title object's command decides which of a2 / a3 holds 0x80 / 0x1E. Case 0 (reset) falls
   into case 2 (opening). Bases: w (t9) and o (a1) at entry, the phase byte through W (folded)
   and re-read after its store (volatile). func_00325E50 is static: t9 stays live across it */
#define L(k) (&w->lerp[k])
//@ func_00326250 0x326250
void func_00326250(int k)
{
    MsWork *const w = &W;
    StObj *const o = &D_005C1830;

    W.prev = W.phase;
    W.phase = k;
    switch (*(volatile u8 *)&W.phase) {
    case 0:
        ms_put(&o->lerp, -0x50, 0, 0x2A0, 0x190, 0x80);
        ms_put(L(0), 0, 0, 0x168, 0x28, 0x80);
        ms_put(L(2), 0, 0, 0x130, 0x38, 0x80);
        ms_put(L(1), 0x98, 0x158, 0x168, 0x28, 0x80);
        ms_put(L(3), 0xD0, 0x148, 0x130, 0x38, 0x80);
        ms_put(L(5), 0x149, 0xB, 0xA8, 0x18, 0x80);
        ms_put(L(6), 0xD0, 0, 0x130, 0x180, 0x80);
        ms_put(L(4), 0xC, -0x28, -1, -1, 0);
        ms_put(L(8), -0x100, 0, 0x100, 0x100, 0);
        ms_put(L(10), 0x4D, 0x3B, 0xB4, 0x34, 0);
        ms_put(L(11), 0x10C, 0xC4, 0xEC, 0x9A, 0x80);
        ms_put(L(7), 0x151, 0x8D, 0xA8, 0x38, 0x80);
        ms_put(L(12), 0x38, 0x4A, 0x190, 0x3A, 0);
        ms_put(L(13), 0xF8, 0x98, 0x100, 0xA4, 0);
        ms_put(L(14), 4, 0x13F, 0x1F8, 0x1C, 0);
        ms_put(L(15), 0x110, 0x26, 0xE8, 0x1C, 0);
        /* fall through */
    case 2:
        w->phase = 2;
        w->f14C = 3;
        w->timer = 0x1E;
        ms_to(&o->lerp, -0x50, 0, 0x2A0, 0x190, 0x80, 0x1E);
        ms_to(L(0), 0, 0, 0x168, 0x28, 0x80, 0x1E);
        ms_to(L(2), 0, 0, 0x130, 0x38, 0x80, 0x1E);
        ms_to(L(1), 0x98, 0x158, 0x168, 0x28, 0x80, 0x1E);
        ms_to(L(3), 0xD0, 0x148, 0x130, 0x38, 0x80, 0x1E);
        ms_to(L(12), 0x38, 0x4A, 0x190, 0x3A, 0x80, 0x1E);
        ms_to(L(4), 0xC, 0xC, -1, -1, 0x80, 0x1E);
        ms_to(L(5), 0x149, 0xB, 0xA8, 0x18, 0x80, 0x1E);
        ms_to(L(6), 0xD0, 0, 0x130, 0x180, 0x80, 0x1E);
        ms_to(L(8), 0, 0, 0x100, 0x100, 0x80, 0x1E);
        ms_to(L(7), 0x151, 0x8D, 0xA8, 0x38, 0x80, 0x1E);
        ms_to(L(15), 0x110, 0x26, 0xE8, 0x1C, 0x80, 0x1E);
        break;
    case 1:
        ms_put(L(0), 0, 0, 0x168, 0x28, 0x80);
        ms_put(L(2), 0, 0, 0x130, 0x38, 0x80);
        ms_put(L(1), 0x98, 0x158, 0x168, 0x28, 0x80);
        ms_put(L(3), 0xD0, 0x148, 0x130, 0x38, 0x80);
        ms_put(L(4), 0xC, -0x28, -1, -1, 0);
        ms_put(L(5), 0x149, 0xB, 0xA8, 0x18, 0x80);
        ms_put(L(13), 0xF8, 0x98, 0x100, 0xA4, 0);
        ms_put(L(14), 4, 0x13F, 0x1F8, 0x1C, 0);
        ms_put(L(10), 0x4D, 0x3B, 0xB4, 0x34, 0);
        if (D_0039C894.prev != 0x18) {
            func_00325E50();
        }
        ms_to(L(4), 0xC, 0xC, -1, -1, 0x80, 0x1E);
        ms_to(L(5), 0x149, 0xB, 0xA8, 0x18, 0x80, 0x1E);
        ms_to(L(13), 0xF8, 0x98, 0x100, 0xA4, 0x80, 0x1E);
        ms_to(L(14), 4, 0x13F, 0x1F8, 0x1C, 0x80, 0x1E);
        ms_to(L(15), 0x110, 0x26, 0xE8, 0x1C, 0x80, 0x1E);
        break;
    case 5:
        w->timer = 0xF;
        ms_to(L(10), 0x4D, 0x3B, 0xB4, 0x34, 0x80, 0xF);
        ms_at(L(8), -0x100, 0, 0x100, 0x100, 0);
        ms_to(L(8), 0, 0, 0x100, 0x100, 0x80, 0xF);
        break;
    case 4:
        if (D_0039C894.prev != 0x18) {
            func_00325E50();
        }
        ms_to(L(13), 0xF8, 0x98, 0x100, 0xA4, 0x80, 0x1E);
        ms_to(L(14), 4, 0x13F, 0x1F8, 0x1C, 0x80, 0x1E);
        ms_to(L(15), 0x110, 0x26, 0xE8, 0x1C, 0x80, 0x1E);
        break;
    case 6:
        w->f14C = 4;
        w->timer = 0x1E;
        ms_to(L(0), 0, -0x28, 0x168, 0x28, 0x80, 0x1E);
        ms_to(L(2), 0, -0x38, 0x130, 0x38, 0x80, 0x1E);
        ms_to(L(1), 0x98, 0x180, 0x168, 0x28, 0x80, 0x1E);
        ms_to(L(3), 0xD0, 0x180, 0x130, 0x38, 0x80, 0x1E);
        ms_to(L(5), 0x149, 0xB, 0xA8, 0x18, 0, 0x1E);
        ms_to(L(6), 0xD0, 0, 0x130, 0x180, 0, 0x1E);
        ms_to(L(4), 0xC, -0x28, -1, -1, 0, 0x1E);
        ms_to(L(8), -0x100, 0, 0x100, 0x100, 0, 0x1E);
        ms_to(L(10), 0x90, 0x93, -1, -1, 0, 0x1E);
        ms_to(L(15), 0x110, 0x26, 0xE8, 0x1C, 0x80, 0x1E);
        break;
    case 7:
        w->timer = 0xF;
        w->f14C = 4;
        ms_to(L(4), 0xC, -0x28, -1, -1, 0, 0x1E);
        ms_to(L(8), -0x100, 0, 0x100, 0x100, 0, 0x1E);
        break;
    case 8:
        break;
    }
}
#undef L

//@ func_00326E20 0x326e20
u8 func_00326E20(void)
{
    return W.phase;
}

//@ func_00326E30 0x326e30
void func_00326E30(void)
{
    MsWork *const w = &W;

    if (W.buf == NULL) {
        if (W.mode == 1) {
            w->buf = func_001026A0(1, 0x34, NULL, 0, 0, 0, "SceneMugenSel.c", 0x48F);
        } else {
            w->buf = func_001026A0(1, 0x33, NULL, 0, 0, 0, "SceneMugenSel.c", 0x492);
        }
        func_00102930(0);
        w->f0 = 0;
    }
}

//@ func_00326EE0 0x326ee0
void func_00326EE0(void)
{
    MsWork *const w = &W;

    if (W.f0 != 0) {
        if (W.mode == 1) {
            func_00326250(1);
        } else {
            func_00326250(0);
        }
        return;
    }
    func_00102930(1);
    func_001013D0(0);
    w->timer = 0x1E;
    w->phase = 0;
    w->f14C = 3;
    w->prev = 0;
    w->sel = 0;
    w->cur = 0;
    w->old = 0;
    w->top = 0;
    if (W.mode == 1) {
        func_00326250(1);
    } else {
        func_00326250(0);
    }
    func_0030C100();
    w->f0 = 1;
}

//@ func_00326FC0 0x326fc0
void func_00326FC0(void)
{
    MsWork *const w = &W;

    if (W.buf != NULL) {
        func_00102930(1);
        func_00102E90(w->buf);
        w->buf = NULL;
        w->f0 = 0;
    }
}

//@ func_00327010 0x327010
void func_00327010(void)
{
    MsWork *const w = &W;

    if (W.timer > 0) {
        w->timer--;
        if (w->timer == 0) {
            if (w->phase == 2) {
                func_00326250(3);
            } else if (w->phase == 6) {
                func_00326250(8);
            } else if (w->phase == 7) {
                func_00326250(8);
            } else if (w->phase == 1) {
                func_00326250(4);
            }
        }
    }
}

//@ func_003270C0 0x3270c0
void func_003270C0(void)
{
    MsWork *const w = &W;

    if (W.mode == 1) {
        func_00323B20();
    } else {
        func_00323AD0();
    }
    if (w->phase == 3) {
        func_003253A0();
        func_00323DE0();
    }
    if (w->phase == 4) {
        func_003256E0();
        func_003246D0();
    }
    if (w->phase == 5) {
        func_00324E20();
    }
    func_00323B70();
}
