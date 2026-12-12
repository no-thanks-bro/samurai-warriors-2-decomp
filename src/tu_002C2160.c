/* tu_002C2160: written from scratch in staging (batch 188), a C unit since batch 189. The file
   map's row 0x2C2160-0x2CDB80 (59 functions; .data 0x36CE90-0x36D100, .rodata
   0x38E520-0x38E990, .bss 0x5C4D50-0x5C50F0; the C object holds .rodata 0x38E8A0-0x38E900,
   the two jump tables); boundary: docs/notes/batch188.md, "Unit boundary".

   The post-battle result pages of StatePostBattle.c (its draw func_0022F5D0 and update
   func_0022DAF0 call them): the page set-ups (interpolator store blasts, the counters of the
   number roll-ups), the page draws (pack images through cmnparts.c's func_001B1890, GS
   sprites), the experience / level bars. */

#include "common.h"
#include "macros.h"         /* SPR, SCE_GS_SET_* */
#include "types.h"          /* D_004DEAB0, D_004E2DC0, D_004E2F70, D_00378680, D_005C5418,
                               func_00105980 / 0x105A20 / 0x107040, D_004E3078 */
#include "cmnparts.h"       /* CpBuf, func_001B1890 / 0x1B15B0 */
#include "font.h"           /* D_0047C0A4 .. D_0047C0C4, func_00146F10 */
#include "tu_002C2160.h"    /* this unit's functions other units call (batch 189) */

/* ---- types ---- */

/* interpolator of Bullet.c's func_001B4EF0 (ScenePreBattle.c PbLerp, tu_002BBF00.c TbLerp) */
typedef struct {
    s16 cur[4];     /* 0x00 x, y, w, h */
    s16 tgt[4];     /* 0x08 */
    u8 a0;          /* 0x10 */
    u8 a1;          /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} T2C2Lerp;

/* a blink object of tu_0030C0C0 (func_0030C160 reset, func_0030C190 set-up, func_0030C1B0 step;
   ScenePreBattle.c W.f30C) */
typedef struct {
    u8 pad0[4];
    u8 f4;          /* 0x04 */
    u8 f5;          /* 0x05 */
    u8 f6;          /* 0x06 */
    u8 pad7;
    int f8;         /* 0x08 */
    int fC;         /* 0x0C */
    u8 pad10[8];
} T2C2Blink;        /* 0x18 */

/* the number roll-up of func_003149C0 (tu_00313FD0): value f0 -> f4 in fC steps */
typedef struct {
    int f0;         /* 0x00 */
    int f4;         /* 0x04 */
    int f8;         /* 0x08 */
    int fC;         /* 0x0C */
    u8 pad10[0x60];
} T2C2Cnt;          /* 0x70 */

/* .bss 0x5C4D50-0x5C50F0: the unit's work block (one struct; every label of the range is a
   member, the original reaches the lerp array from D_005C4D80 and the blink objects by
   address) */
typedef struct {
    T2C2Blink b0;           /* 0x000 D_005C4D50 */
    T2C2Blink b1;           /* 0x018 D_005C4D68 */
    T2C2Lerp lerp[31];      /* 0x030 D_005C4D80 .. 0x5C4FEC */
    u8 pad29C[4];
    f32 f2A0[3];            /* 0x2A0 D_005C4FF0 */
    u8 pad2AC[4];
    f32 f2B0[3];            /* 0x2B0 D_005C5000 */
    u8 pad2BC[4];
    f32 f2C0;               /* 0x2C0 D_005C5010 */
    int f2C4;               /* 0x2C4 D_005C5014 */
    u8 f2C8;                /* 0x2C8 D_005C5018 */
    u8 f2C9;                /* 0x2C9 */
    u8 f2CA;                /* 0x2CA */
    u8 f2CB;                /* 0x2CB */
    u8 pad2CC[4];
    T2C2Cnt cnt;            /* 0x2D0 D_005C5020 */
    int f340;               /* 0x340 D_005C5090 */
    int f344;               /* 0x344 D_005C5094 */
    int f348;               /* 0x348 D_005C5098 */
    int f34C;               /* 0x34C D_005C509C */
    int f350;               /* 0x350 D_005C50A0 */
    int f354;               /* 0x354 D_005C50A4 */
    int f358;               /* 0x358 D_005C50A8 */
    int f35C;               /* 0x35C D_005C50AC */
    int f360;               /* 0x360 D_005C50B0 */
    int f364;               /* 0x364 D_005C50B4 */
    int f368;               /* 0x368 D_005C50B8 */
    int f36C;               /* 0x36C D_005C50BC (StatePostBattle.c: extern int D_005C50BC[]) */
    u8 pad370[0xC];
    u8 f37C;                /* 0x37C D_005C50CC */
    u8 f37D;                /* 0x37D D_005C50CD */
    u8 f37E;                /* 0x37E D_005C50CE */
    u8 f37F;                /* 0x37F D_005C50CF */
    u8 f380;                /* 0x380 */
    u8 f381;                /* 0x381 D_005C50D1 */
    u8 f382;                /* 0x382 D_005C50D2 */
    u8 f383;                /* 0x383 D_005C50D3 */
    u8 f384;                /* 0x384 */
    u8 f385;                /* 0x385 D_005C50D5 */
    u8 pad386[6];
    int f38C;               /* 0x38C D_005C50DC (StatePostBattle.c: extern int D_005C50DC[]) */
    int f390;               /* 0x390 D_005C50E0 (StatePostBattle.c: extern int D_005C50E0[]) */
    u8 pad394[0xC];
} T2C2Work;                 /* 0x3A0 */

/* StatePostBattle.c's work block records as this unit reads them (SpoC 0xA0, SpoD 0x6C, SpoE
   0x44) */
typedef struct {
    u8 pad0[0x50];
    int f50;        /* 0x50 */
    u8 pad54[0x80 - 0x54];
    int f80;        /* 0x80 */
    u8 pad84[0x9C - 0x84];
    int f9C;        /* 0x9C */
} T2C2C;
typedef struct {
    u8 pad0[0x28];
    int f28;        /* 0x28 */
    u8 pad2C[0x50 - 0x2C];
    int f50;        /* 0x50 */
    u8 pad54[0x68 - 0x54];
    int f68;        /* 0x68 */
} T2C2D;
typedef struct {
    u8 pad0[0x28];
    int f28;        /* 0x28 */
} T2C2E;

/* a (kind, value) pick-up (StatePostBattle.c SpoGet, types.h GsGet) */
typedef struct {
    int id;         /* 0x0 */
    u8 v;           /* 0x4 */
    u8 f5;          /* 0x5 */
    u8 pad6[2];
} T2C2Get;

/* the game state as a cast view: the players' character byte and own item */
typedef struct {
    u8 chara;       /* 0x00 (GsPlayer.chara, read as a byte) */
    u8 pad1[0x47];
} T2C2Pl;
typedef struct {
    u8 id;          /* 0x0 (GsMine.f0, read as a byte) */
    u8 pad1[7];
} T2C2Mine;
typedef struct {
    u8 pad0[0x4340];
    T2C2Pl pl[2];           /* 0x4340 */
    T2C2Mine f43D0[2];      /* 0x43D0 */
} T2C2Gs;
#define T2C2_GS ((T2C2Gs *)&D_004DEAB0)

/* rows of 8 limits in D_00378680 (by character, 32 bytes) at +0x340 and +0xD40 */
typedef struct {
    u32 v[8];
} T2C2Row;
typedef struct {
    u8 pad0[0x340];
    T2C2Row r[1];   /* 0x340 */
} T2C2Tbl340;
typedef struct {
    u8 pad0[0xD40];
    T2C2Row r[1];   /* 0xD40 */
} T2C2TblD40;

/* the icon table D_003983F0 (.rodata, another unit's; ScenePreBattle.c PbPos): u, v,
   texture - 0x3F53 */
typedef struct {
    int f0;
    int f4;
    int f8;
} T2C2Pos;

/* the value record of the bar pages (func_002C44C0 / func_002C4840): f4 = the total, f8 = the
   eight values */
typedef struct {
    u32 f0;
    u32 f4;         /* 0x4 */
    u32 f8[8];      /* 0x8 */
} T2C2Lv;
/* a .data template of nine words (u32 limits), copied to the stack as a whole: as a struct of
   floats it gives the original's lwc1 / swc1 element copy (as u32 members: lw / sw; as an array:
   lq / sq) */
typedef struct {
    f32 a, b, c, d, e, f, g, h, k;
} T2C2T9;

/* rows of 8 bytes in D_00378680 at +0x1B98 (by item; byte 5 = the kind, 3 = rare) */
typedef struct {
    u8 pad0[0x1B98];
    struct { u8 b[8]; } r[1];   /* 0x1B98 */
} T2C2Tbl1B98;

/* ---- data ---- */

extern T2C2Work D_005C4D50;
#define W D_005C4D50
extern T2C2Pos D_003983F0[];    /* .rodata icon table (6 users) */
extern u8 D_0036E218[][4];      /* .data colours of the level digits (another unit's) */
extern T2C2T9 D_0036D070;       /* .data the eight limits of the two bar pages (+ one word) */
extern T2C2T9 D_0036D0A0;
extern T2C2Pos D_0038E800[8];   /* .rodata the bar positions (x, y, -) */
extern u8 D_0039C298[];         /* .sdata colour bytes (only the address is used; tu_002ED2E0.c) */

/* ---- other units ---- */

void func_003132F0(u64 *p, void *pk, u8 k, int d);  /* tu_00312BE0 (asm) */
void func_00313350(void *tim, void *pk, int x, int y, int z, int w, int h, int a, int b, int c);
void func_00313740(void *tim, void *pk, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, int a, int b, int c, int d);
void func_003142B0(int k, int j, int x, int y, int z, int w, int h, int a, int b);
void func_00314660(int v, int a, int x, int y, int z, int w, int h, int c, int b);
void func_003149C0(T2C2Cnt *c, int a, int b, int n);
int func_001A7980(int v);           /* tu_001A7980: number of digits */
int func_00310630(u8 ch, u8 i);      /* tu_00310490 (asm; tu_002F9D10.c) */
int func_003109D0(int id, int j);    /* tu_00310490 (asm; tu_002ED2E0.c) */
void func_0030C160(void *o);                    /* tu_0030C0C0 (asm): the blink object's reset */
void func_0030C190(void *o, f32 t, u8 a, u8 b, u8 c, int n);  /* ... its parameters */
void func_00319D40(int x, int y, int z, int w, int h, u8 *c, int a, int b);  /* tu_00315390 (asm) */
/* the item's name plate; lv is passed on unmasked, so int here (ScenePreBattle.c: u8 lv,
   tu_002ED2E0.c: u8 a) */
void func_0031B090(int x, int y, int z, int w, int h, int a, int b, int k, int id, int lv);
void func_0031D170(int x, int y, int z, int w, int h, int a, int b, int k, u8 n, int lv);
int func_0030C090(int o, int n);    /* tu_0030C0C0 (asm): a number of the object W.f36C */
void func_001AE8F0(int x, int y, int z, int a, int b, int c, int d, int e, int f, int g,
                   f32 v0, f32 v1, f32 v2, f32 v3);    /* tu_001AD7E0 (asm): a bar */

/* ---- this unit, defined later or still asm ---- */

void func_002C8EA0(void *a, void *b, int c, int id, int f, int k, u8 v);  /* u8 v: the caller loads e->v last */
static void func_002C4460(void);
static void func_002C3CA0(void);

/* ---- helpers ---- */

/* interpolator commands (SceneStageSel.c ss_at / ss_to) */
static inline void t2c_at(T2C2Lerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->a0 = a;
}

static inline void t2c_to(T2C2Lerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n)
{
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->a1 = a;
    l->len = n;
}

/* GS screen coordinates (ScenePreBattle.c PB_SY / PB_X / PB_Y) */
#define T2C2_SY(y) ((y) * 640 / 480 * 448 / 512)
#define T2C2_X(v) ((v) * 16 + 0x7000)
#define T2C2_Y(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)

/* ======================================================================= functions ==== */

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C2160);

/* the page title (pack image page + 0x21), the mode's sub-title and with flag 2 the stage icon
   D_005C5418 of the shared table D_003983F0 (ScenePreBattle.c func_002D13E0's form) */
//@ func_002C2810 0x2c2810
void func_002C2810(CpBuf *pk, int page, int c, int k)
{
    u64 *p;
    u32 j;
    func_001B1890(pk, page + 0x21, 0x10, 0xC, 0, 0x108, 0x28, 0x80, k, 0);
    if (D_004E2DC0[0] == 2) {
        func_001B1890(pk, 0x59, 0x13, 0x32, 0, 0xA8, 0x18, 0x80, k, 0);
    } else if (D_004E2DC0[0] != 2) {
        func_001B1890(pk, c + 0x26, 0x13, 0x32, 0, 0xA8, 0x18, 0x80, k, 0);
    }
    if (!(D_004E2F70[0] & 2)) {
        return;
    }
    j = D_005C5418[0];
    {
        int t = D_003983F0[j].f8 + 0x3F53;
        p = func_00105980(func_00107040(D_004E3078[0], t), 0);
        p[3] = func_00107040(D_004E3078[0], t);
    }
    {
        int v = D_003983F0[j].f4;
        int u = D_003983F0[j].f0;
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
        p[7] = SCE_GS_SET_UV((u + 0x1E) << 4 | 8, (v + 0x16) << 4 | 8);
        p[6] = SCE_GS_SET_XYZ(T2C2_X(0x13), T2C2_Y(T2C2_SY(0x48)), 0xFFFE);
        p[8] = SCE_GS_SET_XYZ(T2C2_X(0x13 + 0x20), T2C2_Y(T2C2_SY(0x48 + 0x18)), 0xFFFE);
    }
    func_00105A20(p, k);
}

/* func_002C2AA0: NON-MATCHING (96.1% (registers)), best attempt in nonmatching/tu_002C2160/func_002C2AA0.c */
INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C2AA0);

/* a number v at x with its two end caps (tu_00313FD0's digit draws; w = the digit width) */
//@ func_002C2E40 0x2c2e40
static void func_002C2E40(int v, int a, int x, int y, int z, int w, int h, int c, int b)
{
    int n = 0;
    func_003142B0(0, 0, x + w * n, y, z, w, h, c, b);
    n++;
    func_003142B0(2, 0, x + w * n, y, z, w, h, c, b);
    n++;
    func_00314660(v, a, x + w * n, y, z, w, h, c, b);
    n += func_001A7980(v);
    func_003142B0(1, 0, x + w * n, y, z, w, h, c, b);
}

/* pack image i + 0x8E at x, y (natural size) */
//@ func_002C2F70 0x2C2F70
static void func_002C2F70(CpBuf *pk, int i, int x, int y, int z, int b, u8 a)
{
    func_001B1890(pk, i + 0x8E, x, y, z, -1, -1, a, b, 0);
}

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C2FA0);

//@ func_002C33C0 0x2C33C0
static void func_002C33C0(void *pk, void *tim, int x, int y, int b, int u)
{
    func_00313740(tim, pk, x, y, 0, 0x30, 0x10, 0, u * 16, 0x30, 0x10, 0x80, b, 0, 0);
}

/* a level number n (1..20) as one or two digit images, coloured by its range */
//@ func_002C3420 0x2c3420
static void func_002C3420(CpBuf *pk, int x, int y, int b, u8 n)
{
    int k;
    f32 pos[4];
    int d;
    if (n > 0 && n < 10) {
        k = 0;
    } else if (n < 16) {
        k = 1;
    } else if (n < 21) {
        k = 2;
    }
    d = (u8)(n / 10);
    if (d) {
        pos[0] = x + 0x1B;
        pos[1] = y + 3;
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        func_001B15B0(pk, d + 0x10, pos, D_0036E218[k], b, 0, 1.0f, 1.0f);
    }
    pos[0] = x + 0x22;
    pos[1] = y + 3;
    pos[2] = 0.0f;
    pos[3] = 1.0f;
    func_001B15B0(pk, (u8)(n % 10) + 0x10, pos, D_0036E218[k], b, 0, 1.0f, 1.0f);
}

//@ func_002C35B0 0x2C35B0
static void func_002C35B0(u64 *p, void *pk)
{
    func_003132F0(p, pk, 7, 0);
}

//@ func_002C35D0 0x2C35D0
static void func_002C35D0(void *pk, void *tim, int x, int y, int w, int h, int b)
{
    func_00313350(tim, pk, x, y, 0, w, h, 0x80, b, 0);
}

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C3610);

/* pack image i at the interpolated rectangle r (SceneTitle.c func_002A7550) */
//@ func_002C3A90 0x2C3A90
static void func_002C3A90(CpBuf *pk, int i, s16 *r, int a, int c, int z)
{
    func_001B1890(pk, i, r[0], r[1], z, r[2], r[3], a, z, c);
}

//@ func_002C3AD0 0x2C3AD0
static void func_002C3AD0(void)
{
    W.f381 = 0;
    W.f358 = 1;
    t2c_at(&W.lerp[0], 0x9F, 0xFE, 0x80, 0x80, 0x80);
    t2c_to(&W.lerp[0], 0x9F, 0xFE, 0x80, 0x80, 0, 0x20);
    t2c_at(&W.lerp[2], 0xAA, 0x118, 0x48, 0x48, 0);
    t2c_to(&W.lerp[2], 0xAA, 0x118, 0x48, 0x48, 0x80, 4);
    t2c_at(&W.lerp[1], 0x5E, 0xBC, 0x100, 0x100, 0x80);
    t2c_to(&W.lerp[1], 0x5E, 0xBC, 0x100, 0x100, 0, 0x20);
    t2c_at(&W.lerp[3], 0xA3, 0x111, 0x56, 0x56, 0x80);
    t2c_to(&W.lerp[3], 0xAA, 0x118, 0x48, 0x48, 0, 0x20);
}

//@ func_002C3CA0 0x2C3CA0
static void func_002C3CA0(void)
{
    W.f381 = 0xFF;
    W.f358 = 2;
    t2c_at(&W.lerp[0], 0x9F, 0xFE, 0x80, 0x80, 0x80);
    t2c_to(&W.lerp[0], 0x9F, 0xFE, 0x80, 0x80, 0, 0x20);
    t2c_at(&W.lerp[2], 0xAA, 0x118, 0x48, 0x48, 0);
    t2c_to(&W.lerp[2], 0xAA, 0x118, 0x48, 0x48, 0x80, 4);
    t2c_at(&W.lerp[1], 0x5E, 0xBC, 0x100, 0x100, 0x80);
    t2c_to(&W.lerp[1], 0x5E, 0xBC, 0x100, 0x100, 0, 0x20);
    t2c_at(&W.lerp[3], 0xA3, 0x111, 0x56, 0x56, 0x80);
    t2c_to(&W.lerp[3], 0xAA, 0x118, 0x48, 0x48, 0, 0x20);
}

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C3E80);

//@ func_002C4460 0x2C4460
static void func_002C4460(void)
{
    W.b0.f4 = 0x40;
    W.b0.f5 = 0x40;
    W.b0.f6 = 0;
    W.b0.f8 = 0;
}

//@ func_002C4490 0x2C4490
static void func_002C4490(void)
{
    W.b0.f4 = 0;
    W.b0.f5 = 0;
    W.b0.f6 = 0;
    W.b0.f8 = 0;
}

/* func_002C44C0: NON-MATCHING (94.6% (scheduling)), best attempt in nonmatching/tu_002C2160/func_002C44C0.c */
INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C44C0);

/* func_002C4840: NON-MATCHING (94.6% (scheduling)), best attempt in nonmatching/tu_002C2160/func_002C4840.c */
INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C4840);

/* v reached limit k of character ch's row at D_00378680 + 0x340 (k 8 / 9: fixed limits) */
//@ func_002C4BC0 0x2C4BC0
static int func_002C4BC0(int ch, int k, u32 v)
{
    u32 *t = ((T2C2Tbl340 *)D_00378680)->r[ch].v;
    switch (k) {
    case 8:
        return v >= 99999;
    case 9:
        return v >= 50;
    case 0:
        return v >= t[0];
    case 1:
        return v >= t[1];
    case 2:
        return v >= t[2];
    case 3:
        return v >= t[3];
    case 4:
        return v >= t[4];
    case 5:
        return v >= t[5];
    case 6:
        return v >= t[6];
    case 7:
        return v >= t[7];
    }
    return 0;
}

//@ func_002C4CB0 0x2C4CB0
static int func_002C4CB0(int ch, int k, u32 v)
{
    u32 *t = ((T2C2TblD40 *)D_00378680)->r[ch].v;
    switch (k) {
    case 8:
        return v >= 99999;
    case 9:
        return v >= 20;
    case 0:
        return v >= t[0];
    case 1:
        return v >= t[1];
    case 2:
        return v >= t[2];
    case 3:
        return v >= t[3];
    case 4:
        return v >= t[4];
    case 5:
        return v >= t[5];
    case 6:
        return v >= t[6];
    case 7:
        return v >= t[7];
    }
    return 0;
}

/* func_002C4DA0: NON-MATCHING (85.1% (join padding + scheduling)), best attempt in nonmatching/tu_002C2160/func_002C4DA0.c */
INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C4DA0);

//@ func_002C50D0 0x2C50D0
static void func_002C50D0(void)
{
    W.f383 = 0;
    W.f360 = 0;
    t2c_at(&W.lerp[17], -0x200, 0x56, 0x200, 0x18, 0x20);
    t2c_to(&W.lerp[17], 0, 0x56, 0x200, 0x18, 0x20, 10);
    t2c_at(&W.lerp[18], 0x90, 0x36, 0x130, 0x58, 0);
    t2c_to(&W.lerp[18], 0x132, 0x4C, 0x98, 0x2C, 0x80, 10);
    t2c_at(&W.lerp[19], 0x90, 0x36, 0x130, 0x58, 0);
    t2c_to(&W.lerp[19], 0x132, 0x4C, 0x98, 0x2C, 0x80, 0xFE);
}

//@ func_002C5250 0x2C5250
void func_002C5250(T2C2C *c, int p)
{
    if (c->f9C) {
        func_002CC990();
        func_002C4460();
    }
    c->f50 = func_00310630(T2C2_GS->pl[p].chara, 8);
    func_002C3CA0();
    W.f340 = 8;
}

//@ func_002C52D0 0x2C52D0
static void func_002C52D0(void)
{
    W.f340 = 0;
    W.f37F = 5;
    func_002C4490();
    func_002C50D0();
}

//@ func_002C5310 0x2c5310
void func_002C5310(T2C2C *c)
{
    int v;
    W.f340 = 1;
    v = c->f80 / 30 + 1;
    func_003149C0(&W.cnt, 0, c->f80, v <= 0 ? 1 : v);
    W.f38C = 1;
}

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C5390);

//@ func_002C5E50 0x2C5E50
void func_002C5E50(void)
{
    W.f348 = 5;
}

//@ func_002C5E60 0x2C5E60
static void func_002C5E60(void)
{
    W.f348 = 0;
    W.f37F = 5;
    func_002C50D0();
    func_002C4490();
    W.f364 = 0;
}

//@ func_002C5EA0 0x2C5EA0
void func_002C5EA0(T2C2E *e)
{
    int v;
    W.f364 = 1;
    W.f348 = 1;
    v = e->f28 / 30 + 1;
    func_003149C0(&W.cnt, 0, e->f28, v <= 0 ? 1 : v);
    W.f38C = 1;
}

//@ func_002C5F30 0x2C5F30
void func_002C5F30(T2C2E *e)
{
    int v;
    W.f364 = 0;
    W.f348 = 1;
    v = e->f28 / 30 + 1;
    func_003149C0(&W.cnt, 0, e->f28, v <= 0 ? 1 : v);
    W.f38C = 1;
}

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C5FC0);

//@ func_002C68A0 0x2C68A0
void func_002C68A0(T2C2D *d, int p)
{
    if (d->f68) {
        func_002CC990();
        func_002C4460();
    }
    d->f28 = func_003109D0(T2C2_GS->f43D0[p].id, 8);
    func_002C3CA0();
    W.f344 = 8;
}

//@ func_002C6920 0x2C6920
static void func_002C6920(void)
{
    W.f344 = 0;
    W.f37F = 5;
    func_002C50D0();
    func_002C4490();
}

//@ func_002C6960 0x2C6960
void func_002C6960(T2C2D *d)
{
    int v;
    W.f344 = 1;
    v = d->f50 / 30 + 1;
    func_003149C0(&W.cnt, 0, d->f50, v <= 0 ? 1 : v);
    W.f38C = 1;
}

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C69E0);

//@ func_002C7290 0x2C7290
static void func_002C7290(void)
{
    W.f344 = 0;
    W.f37F = 5;
    func_002C50D0();
    func_002C4490();
}

//@ func_002C72D0 0x2C72D0
void func_002C72D0(T2C2D *d)
{
    int v;
    W.f344 = 1;
    v = d->f50 / 30 + 1;
    func_003149C0(&W.cnt, 0, d->f50, v <= 0 ? 1 : v);
    W.f38C = 1;
}

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C7350);

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C7B50);

/* the description box of item id (< 0x28: an item with its name plate; 0x28..0x34: the
   specials, two of them print a number of W.f36C into the text); a and b are not used. The
   message index in a block-local int: in place, id + 0xD4 folds into the address. */
//@ func_002C7EC0 0x2C7EC0
static void func_002C7EC0(int a, int b, int x, int y, int k, int id, int lv)
{
    int o = W.f36C;
    u8 buf[0x100];
    func_0030DBC0(x, y, 0, 0x160, 0x3A, 0x80, k);
    if (id < 0x28 && ((T2C2Tbl1B98 *)D_00378680)->r[id].b[5] == 3) {
        func_00319D40(x, y, 0, 0x160, 0x3A, D_0039C298, 0, 0x32);
    }
    if (id < 0x28) {
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        {
            int j = id + 0xD4;
            func_00146F10((void *)D_00388EC0[j], x + 0x10, y + 0x22, 0x140, 0x10, k, 0);
        }
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
        func_0031B090(x + 0x10, y + 8, 0, 0x92, 0x1A, 0x80, 0x80, k, id, lv);
    } else if (id < 0x35) {
        func_0031D170(x + 0x10, y + 8, 0, 0x92, 0x1A, 0x80, 0x80, k, id - 0x28, lv);
        if (id - 0x28 == 0) {
            int j = id + 0xD4;
            func_00120820(buf, (char *)D_00388EC0[j], func_0030C090(o, 0));
        } else if (id - 0x28 == 4) {
            int j = id + 0xD4;
            func_00120820(buf, (char *)D_00388EC0[j], func_0030C090(o, 5));
        } else {
            int j = id + 0xD4;
            func_00120820(buf, (char *)D_00388EC0[j]);
        }
        D_0047C0A4[0] = 6;
        D_0047C0A8[0] = 6;
        D_0047C0AC[0] = 6;
        D_0047C0B0[0] = 6;
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        func_00146F10(buf, x + 0x10, y + 0x22, 0x140, 0x10, k, 0);
        D_0047C0C0[0] = 16.0f;
        D_0047C0C4[0] = 16.0f;
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
    }
}

//@ func_002C81F0 0x2c81f0
void func_002C81F0(void)
{
    W.f35C = 0;
    W.f382 = 0;
    W.f2C0 = -1.5707964f;
    W.f2C8 = 0x80;
    W.f2A0[0] = 1.5f;
    W.f2A0[1] = 1.5f;
    W.f2A0[2] = 1.5f;
    W.f2C4 = 0;
    W.f2C9 = 0x80;
    W.f2B0[0] = 1.0f;
    W.f2B0[1] = 1.0f;
    W.f2B0[2] = 1.0f;
    W.f2CB = 0;
    W.f2CA = 0xF;
    t2c_at(&W.lerp[16], 0x71, 0x104, 0x130, 0x60, 0x40);
    t2c_to(&W.lerp[16], 0x71, 0x104, 0x130, 0x60, 0x80, 5);
}

//@ func_002C8300 0x2C8300
static void func_002C8300(void)
{
    W.f35C = 1;
    W.f382 = 0;
    W.f2C0 = -1.5707964f;
    W.f2C8 = 0x80;
    W.f2A0[1] = 1.5f;
    W.f2A0[0] = 1.5f;
    W.f2C4 = 0;
    W.f2A0[2] = 1.5f;
    W.f2C9 = 0x80;
    W.f2B0[0] = 1.0f;
    W.f2B0[1] = 1.0f;
    W.f2B0[2] = 1.0f;
    W.f2CB = 0;
    W.f2CA = 0xF;
    t2c_at(&W.lerp[16], 0x71, 0x104, 0x130, 0x60, 0x40);
    t2c_to(&W.lerp[16], 0x71, 0x104, 0x130, 0x60, 0x80, 5);
}

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C8410);

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C8960);

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C8EA0);

//@ func_002C9C30 0x2C9C30
void func_002C9C30(void)
{
    W.f354 = 2;
    W.f34C = 2;
    W.f350 = 2;
    W.f37E = 0x19;
    W.f37C = 0x19;
    W.f37D = 0x19;
    W.f38C = 0;
}

/* the pick-ups of the page: one or two (the second once the first has rolled in) */
//@ func_002C9C80 0x2C9C80
void func_002C9C80(void *a, void *b, T2C2Get *e, u8 n)
{
    if (n == 1) {
        func_002C8EA0(a, b, 0, e[0].id, e[0].f5, 2, e[0].v);
        if (W.f37E >= 0x18) {
            W.f38C = 0;
        }
    } else if (n == 2) {
        func_002C8EA0(a, b, 0, e[0].id, e[0].f5, 0, e[0].v);
        if (W.f37C >= 0x18) {
            func_002C8EA0(a, b, 0, e[1].id, e[1].f5, 1, e[1].v);
            if (W.f37D >= 0x18) {
                W.f38C = 0;
            }
        }
    }
}

//@ func_002C9D70 0x2c9d70
void func_002C9D70(void)
{
    func_0030C160(&W.b1);
    func_0030C190(&W.b1, 1.0f, 0x40, 0x40, 0, 0);
    W.b1.f4 = W.b1.f6;
    W.b1.f8 = 1;
    W.b1.fC = 0;
}

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002C9DE0);

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002CA5A0);

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002CAA70);

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002CAFD0);

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002CBBD0);

//@ func_002CC810 0x2CC810
static void func_002CC810(void)
{
    W.f383 = 0;
    W.f360 = 0;
    t2c_at(&W.lerp[17], -0x200, 0x39, 0x200, 0x18, 0x20);
    t2c_to(&W.lerp[17], 0, 0x39, 0x200, 0x18, 0x20, 10);
    t2c_at(&W.lerp[18], 0x81, 0x19, 0x130, 0x58, 0);
    t2c_to(&W.lerp[18], 0xCD, 0x2F, 0x98, 0x2C, 0x80, 10);
    t2c_at(&W.lerp[19], 0x81, 0x19, 0x130, 0x58, 0);
    t2c_to(&W.lerp[19], 0xCD, 0x2F, 0x98, 0x2C, 0x80, 0xFE);
}

//@ func_002CC990 0x2CC990
void func_002CC990(void)
{
    W.f383 = 0;
    W.f360 = 1;
    W.f38C = 1;
}

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002CC9B0);

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002CD120);

INCLUDE_ASM("asm/nonmatchings/tu_002C2160", func_002CD5D0);
