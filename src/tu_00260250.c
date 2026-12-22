/* tu_00260250: written from scratch as a staging file (batch 206), promoted in batch 205.
   The file map's row 0x260250-0x268030 (16 functions); its .rodata 0x38BC40-0x38BC80 (the
   s16 position tables D_0038BC40 / D_0038BC50 / D_0038BC60) and .bss 0x5BE0E0-0x5BE120 stay
   extern (no rodata column); boundary: docs/notes/batch206.md, "Unit boundary".

   A player's part of the battle HUD frame: each of the two frame buffers of tu_001FEBA0
   (T1FEBuf, 0xDDD0) holds one part of 0xC40 bytes per player at 0x83D0 / 0x9010 (T260Part).
   tu_001FEBA0's func_00204350 sets the parts up at the start of a battle (func_00262770,
   func_002645E0, func_00265BD0), its func_00204790 fills them in each frame
   (func_00264A70, func_00267350). The unit's front (func_00260250 .. func_00262740) holds
   their helpers: a row of four item icons with their sprites (func_00260250 / func_00260E80,
   cleared by func_00260650, filled in each frame by func_00260760 / func_00261270, which keep
   the icons' centres in the .bss row D_005BE0E0 / D_005BE100), colour blinks (func_00261870,
   func_00261B50, func_00262140), an icon that pops in when a count grows (func_00261DB0) and
   one that slides in (func_00262240, started by func_00262740). Each player has a record of 0x1C
   bytes in the HUD block at D_00583100 + 0x350 (T260Pl; tu_001A1EB0.c sets its item bytes
   at +0x14). All data is extern. */

#include "common.h"
#include "types.h"          /* QVec, D_004E2F70, func_00102090, func_00107040 */
#include "macros.h"         /* SPR, SCE_GS_SET_* */
#include "tu_00104290.h"  /* the packet functions (batch 257) */
#include "vu0.h"
#include "tu_00260250.h"   /* func_00262740 */

/* ---- types ---- */

/* textured sprite (tu_001FEBA0's T1FEQuad, tu_00250FD0.c's T250Quad): texture header
   (func_00105910), RGBAQ, UV / XYZ2 twice */
typedef struct {
    u64 hdr[4];         /* 0x00 */
    u64 rgbaq;          /* 0x20 */
    u64 uv0;            /* 0x28 */
    u64 xyz0;           /* 0x30 */
    u64 uv1;            /* 0x38 */
    u64 xyz1;           /* 0x40 */
    u64 pad48;
} T260Quad;             /* 0x50 */

/* a row of four item icons: a frame and two sprites per icon (func_00260250 / 0650 / 0E80) */
typedef struct {
    T260Quad f000;      /* 0x000 */
    T260Quad f050[4][2];/* 0x050 */
} T260Row;              /* 0x2D0 */

/* textured strip of six vertices (func_00105E90) */
typedef struct {
    u64 hdr[4];         /* 0x00 */
    u64 rgbaq;          /* 0x20 */
    struct {
        u64 uv;
        u64 xyz;
    } v[6];             /* 0x28 */
    u64 pad88;
} T260Strip;            /* 0x90 */

/* one GS register (func_00105190): the blend mode, ALPHA_2 */
typedef struct {
    u64 tag[2];         /* 0x00 */
    u64 val;            /* 0x10 */
    u64 reg;            /* 0x18 */
} T260Reg;              /* 0x20 */

/* a player's part of a frame buffer (tu_001FEBA0's T1FEBuf.f83D0[k]); the sprites as
   func_002645E0 sets them up (image ids in the comments) */
typedef struct {
    T260Row f000;               /* 0x000 the item row */
    T260Quad f2D0[4];           /* 0x2D0 0x3F2A */
    T260Quad f410[3];           /* 0x410 0x3F29 */
    T260Quad f500[2];           /* 0x500 0x3EF8 */
    T260Quad f5A0[9];           /* 0x5A0 0x3EF5 */
    T260Quad f870;              /* 0x870 0x3F93 (D_004E3080) */
    T260Quad f8C0[3];           /* 0x8C0 0x3F41 */
    T260Strip f9B0[3];          /* 0x9B0 0x3F2C */
    T260Quad fB60;              /* 0xB60 0x3F40 */
    T260Reg fBB0;               /* 0xBB0 blend mode */
    T260Quad fBD0;              /* 0xBD0 0x3F40 the pop-in icon (func_00261DB0) */
    T260Reg fC20;               /* 0xC20 blend mode */
} T260Part;                     /* 0xC40 */

/* a player's record in the HUD block (D_00583100 + 0x350) */
typedef struct {
    int f00;            /* 0x00 */
    int f04[4];         /* 0x04 */
    u8 f14[4];          /* 0x14 a byte per item (tu_001A1EB0.c's T1AFxSide) */
    u8 f18;             /* 0x18 */
    u8 f19;             /* 0x19 the count shown by func_00261DB0 */
    u8 f1A;             /* 0x1A its pop-in timer (180 frames) */
    u8 pad1B;
} T260Pl;               /* 0x1C */

/* the HUD block at 0x583100 (tu_001FEBA0's T1FEHud) as this unit reads it */
typedef struct {
    u8 pad000[0x350];
    T260Pl pl[2];       /* 0x350 */
} T260Hud;

/* a fighter's gauges in a battle entry (D_004E5BE0.e[], tu_001FEBA0's T1FEE) */
typedef struct {
    s16 max;            /* 0x80 life maximum */
    s16 cur;            /* 0x82 life */
    s16 f84;            /* 0x84 */
    s16 mmax;           /* 0x86 musou maximum */
    s16 mcur;           /* 0x88 musou */
} T260Life;

/* a battle entry (Obj4F5940) as this unit reads it */
typedef struct T260E {
    u8 pad00[0xC];
    struct T260E *fC;   /* 0x0C the entry's mount (its life bar), NULL = none */
    u8 pad10[0x80 - 0x10];
    T260Life l;         /* 0x80 */
    u8 pad8A[0xB8 - 0x8A];
    u32 fB8;            /* 0xB8 flags (4: player 1, 8: player 2) */
    u8 padBC[4];
} T260E;                /* 0xC0 */

/* the game state's officers and player records (types.h GameState) as a cast view */
typedef struct {
    int chara;          /* 0x00 */
    u8 pad04[0x10 - 0x04];
    u32 f10;            /* 0x10 experience pool */
    u8 pad14[0x3C - 0x14];
    s16 f3C;            /* 0x3C the musou of one stock */
    u8 pad3E[0x48 - 0x3E];
} T260GsPl;             /* 0x48 */
typedef struct {
    GameChara chara[0x24];      /* 0x0000 */
    u8 pad2130[0x4340 - 0x24 * 0xEC];
    T260GsPl pl[2];     /* 0x4340 */
} T260Gs;
#define T260_GS ((T260Gs *)&D_004DEAB0)

/* the constant table D_00378680 (tu_0019E2E0.c's T19ETbl) */
typedef struct {
    u8 pad0000[0x1D28];
    u32 exp[0x32];      /* 0x1D28 experience per level */
} T260Tbl;
#define T260_TBL ((T260Tbl *)D_00378680)

/* screen positions as tu_001FEBA0 writes them (T1FE_X / T1FE_Y / T1FE_SY) */
#define T260_X(v) ((v) * 16 + 0x7000)
#define T260_Y(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define T260_SY(y) ((y) * 640 / 480 * 448 / 512)
/* the GS y of T260_SY(v), and of d lines below it */
#define T260_Y8(v) (T260_SY(v) * 8 + 0x7900)
#define T260_Y8D(v, d) ((T260_SY(v) + (d)) * 8 + 0x7900)

/* not drawn yet */
#define T260_HIDE(q) \
    (q)->xyz0 = 0; \
    (q)->xyz1 = 0

/* a sprite's texture header and its vertices cleared (the draw fills them in) */
#define T260_CLR(q, h, id) \
    func_00105910((q)->hdr, func_00107040(h, id), 0); \
    T260_HIDE(q)

typedef struct { int x, y, z, w; } __attribute__((aligned(16))) T260IVec;

/* ---- data ---- */

extern T260Hud D_00583100;      /* .bss (tu_001FEBA0) */
extern u64 D_004E3070[];        /* .bss texture pack handles (cmnparts.c CpTex) */
extern u64 D_004E3080[];        /* .bss (tu_001FEBA0.c has it) */
extern const s16 D_0038BC40[4][2];  /* .rodata: the icons' offsets (func_00260250) */
extern const s16 D_0038BC50[4][2];  /* .rodata: the icons' offsets (func_00260E80 / 1270) */
typedef struct { u16 u, v, id; } T260Icon;
extern const T260Icon D_0038BC60[4];    /* .rodata: the item images (func_00260760 / 1270) */
extern int D_005BE0E0[2][4];    /* .bss: the item icons' screen y per player (func_00261270) */
extern int D_005BE100[2][4];    /* .bss: their x (tu_00352680's func_00352740 reads both) */

/* ---- other units' functions ---- */


/* min.s through asm (as tu_001FEBA0's t1fe_min) */
static inline f32 t260_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* screen position -> GS XYZ (MiniMap.c's mn_scr / mn_xyz) */
static inline u64 t260_scr(QVec *s) {
    T260IVec i;
    QVec b;
    vu0CopyVector(&b, s);
    b.x += 1792.0f;
    b.y += 1936.0f;
    b.z = 65534.0f - b.z;
    vu0FTOI4Vector(&i, &b);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}
static inline u64 t260_xyz(QVec *p) {
    QVec v;
    vu0CopyVector(&v, p);
    v.y = 0.5f * (f32)(1.1666666f * v.y);
    return t260_scr(&v);
}

/* ---- this unit's functions ---- */

static void func_00260250(int k, T260Row *q, int x, int y);
static void func_00260650(int k, T260Row *q);
static void func_00260E80(T260Row *q, int k, int x, int y);
static void func_00260760(int k, T260Row *q, int x, int y);
static void func_00261270(int k, T260Row *q, int x, int y);
static void func_00261870(T260Quad *q, int a, int b, int c);
static void func_00261B50(T260Quad *q, int n);
static int func_00261DB0(T260Part *p, int n, int k, int x, int y);
static void func_00262140(T260Quad *q);
static int func_00262240(T260Part *p, int n, int k, int x, int y);
void func_002645E0(T260Part *p, int k);

/* ---- functions ---- */

//@ func_00260250 0x260250
static void func_00260250(int k, T260Row *q, int x, int y) {
    T260Quad *s;
    T260Pl *r = &D_00583100.pl[k];
    int i;
    int j;
    int tx;
    int ty;
    r->f00 = 0;
    func_00105910(q->f000.hdr, func_00107040(D_004E3070[0], 0x3F3C), 0);
    q->f000.rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q->f000.uv0 = SCE_GS_SET_UV(0x1B08, 0x388);
    q->f000.uv1 = SCE_GS_SET_UV(0x1E88, 0x708);
    q->f000.xyz0 = SCE_GS_SET_XYZ(T260_X(x + 0x1F), T260_Y(T260_SY(y + 0x128)), 0xFFFD);
    q->f000.xyz1 = SCE_GS_SET_XYZ(T260_X(x + 0x57), T260_Y(T260_SY(y + 0x128) + 0x40), 0xFFFD);
    for (i = 0; i < 4; i++) {
        r->f14[i] = 0;
        r->f04[i] = 0;
        for (j = 0; j < 2; j++) {
            tx = x + 0x1F + D_0038BC40[i][0];
            ty = y + 0x128 + D_0038BC40[i][1];
            s = &q->f050[i][j];
            func_00105910(s->hdr, func_00107040(D_004E3070[0], 0x3F33), 0);
            s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            s->uv0 = SCE_GS_SET_UV(0x1088, 0xD08);
            s->uv1 = SCE_GS_SET_UV(0x1188, 0xE08);
            s->xyz0 = SCE_GS_SET_XYZ(T260_X(tx), T260_Y(T260_SY(ty)), 0xFFFD);
            s->xyz1 = SCE_GS_SET_XYZ(T260_X(tx + 0x10), T260_Y(T260_SY(ty) + 0x12), 0xFFFD);
            if (j == 1) {
                s->xyz0 = 0;
                s->xyz1 = 0;
            }
        }
    }
}

//@ func_00260650 0x260650
static void func_00260650(int k, T260Row *q) {
    T260Quad *s;
    T260Pl *r = &D_00583100.pl[k];
    int i;
    int j;
    r->f00 = 0;
    func_00105910(q->f000.hdr, func_00107040(D_004E3070[0], 0x3F3C), 0);
    q->f000.xyz0 = 0;
    q->f000.xyz1 = 0;
    for (i = 0; i < 4; i++) {
        r->f14[i] = 0;
        r->f04[i] = 0;
        for (j = 0; j < 2; j++) {
            s = &q->f050[i][j];
            func_00105910(s->hdr, func_00107040(D_004E3070[0], 0x3F33), 0);
            s->xyz0 = 0;
            s->xyz1 = 0;
        }
    }
}

/* func_00260760: func_00261270 for func_00260250's row (its frame first). Stamped from
   func_00261270's template. */
//@ func_00260760 0x260760
static void func_00260760(int k, T260Row *q, int x, int y) {
    T260Quad *s;
    T260Pl *r = &D_00583100.pl[k];
    int i;
    int tx;
    int ty;
    int c;
    f32 t;
    q->f000.xyz0 = SCE_GS_SET_XYZ(T260_X(x + 0x1F), T260_SY(y + 0x128) * 8 + 0x7900, 0xFFFD);
    q->f000.xyz1 = SCE_GS_SET_XYZ(T260_X(x + 0x57), (T260_SY(y + 0x128) + 0x40) * 8 + 0x7900, 0xFFFD);
    for (i = 0; i < 4; i++) {
        tx = x + 0x1F + D_0038BC40[i][0];
        ty = y + 0x128 + D_0038BC40[i][1];
        s = &q->f050[i][0];
        s->xyz0 = SCE_GS_SET_XYZ(T260_X(tx), T260_SY(ty) * 8 + 0x7900, 0xFFFD);
        s->xyz1 = SCE_GS_SET_XYZ(T260_X(tx + 0x10), (T260_SY(ty) + 0x12) * 8 + 0x7900, 0xFFFD);
        s = &q->f050[i][1];
        D_005BE100[k][i] = tx + 8;
        D_005BE0E0[k][i] = T260_SY(ty + 8);
        if (r->f14[i] != 0) {
            s->hdr[3] = func_00107040(D_004E3070[0], D_0038BC60[i].id + 0x3EE3);
            s->uv0 = SCE_GS_SET_UV((D_0038BC60[i].u << 4) | 8, (D_0038BC60[i].v << 4) | 8);
            s->uv1 = SCE_GS_SET_UV(((D_0038BC60[i].u + 16) << 4) | 8, ((D_0038BC60[i].v + 16) << 4) | 8);
            s->xyz0 = SCE_GS_SET_XYZ(T260_X(tx), T260_SY(ty) * 8 + 0x7900, 0xFFFD);
            s->xyz1 = SCE_GS_SET_XYZ(T260_X(tx + 0x10), (T260_SY(ty) + 0x12) * 8 + 0x7900, 0xFFFD);
            if (r->f14[i] == 2) {
                r->f04[i] %= 30;
                t = vu0Micro00(3.1415927f * (f32)r->f04[i] / 30.0f);
                c = (int)(95.0f * t) + 0x20;
                s->rgbaq = SCE_GS_SET_RGBAQ(c, c, c, c, 0x3F800000);
                r->f04[i] = (r->f04[i] + 1) % 30;
            } else {
                r->f04[i] %= 60;
                t = vu0Micro00(3.1415927f * (f32)r->f04[i] / 60.0f);
                c = (int)(95.0f * t) + 0x20;
                s->rgbaq = SCE_GS_SET_RGBAQ(c, c, c, c, 0x3F800000);
                r->f04[i] = (r->f04[i] + 1) % 60;
            }
        } else {
            s->xyz0 = 0;
            s->xyz1 = 0;
            r->f04[i] = 0;
        }
        r->f14[i] = 0;
    }
}

//@ func_00260E80 0x260e80
static void func_00260E80(T260Row *q, int k, int x, int y) {
    T260Quad *s;
    T260Pl *r = &D_00583100.pl[k];
    int i;
    int j;
    int tx;
    int ty;
    r->f00 = 0;
    func_00105910(q->f000.hdr, func_00107040(D_004E3070[0], 0x3F3C), 0);
    q->f000.rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q->f000.uv0 = SCE_GS_SET_UV(0x1B08, 0x388);
    q->f000.uv1 = SCE_GS_SET_UV(0x1E88, 0x708);
    q->f000.xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y(T260_SY(y + 0x85)), 0xFFFD);
    q->f000.xyz1 = SCE_GS_SET_XYZ(T260_X(x + 0x38), T260_Y(T260_SY(y + 0x85) + 0x40), 0xFFFD);
    q->f000.xyz0 = 0;
    q->f000.xyz1 = 0;
    for (i = 0; i < 4; i++) {
        r->f14[i] = 0;
        r->f04[i] = 0;
        
        for (j = 0; j < 2; j++) {
            tx = x + D_0038BC50[i][0];
            ty = y + D_0038BC50[i][1];
            s = &q->f050[i][j];
            func_00105910(s->hdr, func_00107040(D_004E3070[0], 0x3F33), 0);
            s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            s->uv0 = SCE_GS_SET_UV(0x1088, 0xD08);
            s->uv1 = SCE_GS_SET_UV(0x1188, 0xE08);
            s->xyz0 = SCE_GS_SET_XYZ(T260_X(tx), T260_Y(T260_SY(ty)), 0xFFFD);
            s->xyz1 = SCE_GS_SET_XYZ(T260_X(tx + 0x10), T260_Y(T260_SY(ty) + 0x12), 0xFFFD);
            if (j == 1) {
                s->xyz0 = 0;
                s->xyz1 = 0;
            }
        }
    }
}

/* func_00261270: the item row's icons each frame - frames placed (their centres kept in
   D_005BE100 / D_005BE0E0 for tu_00352680), the item image of every slot with a non-zero
   byte f14[i], pulsing in 30 frames (byte 2) or 60 frames (otherwise); the bytes are cleared
   after. First compile. */
//@ func_00261270 0x261270
static void func_00261270(int k, T260Row *q, int x, int y) {
    T260Quad *s;
    T260Pl *r = &D_00583100.pl[k];
    int i;
    int tx;
    int ty;
    int c;
    f32 t;
    for (i = 0; i < 4; i++) {
        tx = x + D_0038BC50[i][0];
        ty = y + D_0038BC50[i][1];
        s = &q->f050[i][0];
        s->xyz0 = SCE_GS_SET_XYZ(T260_X(tx), T260_SY(ty) * 8 + 0x7900, 0xFFFD);
        s->xyz1 = SCE_GS_SET_XYZ(T260_X(tx + 0x10), (T260_SY(ty) + 0x12) * 8 + 0x7900, 0xFFFD);
        s = &q->f050[i][1];
        D_005BE100[k][i] = tx + 8;
        D_005BE0E0[k][i] = T260_SY(ty + 8);
        if (r->f14[i] != 0) {
            s->hdr[3] = func_00107040(D_004E3070[0], D_0038BC60[i].id + 0x3EE3);
            s->uv0 = SCE_GS_SET_UV((D_0038BC60[i].u << 4) | 8, (D_0038BC60[i].v << 4) | 8);
            s->uv1 = SCE_GS_SET_UV(((D_0038BC60[i].u + 16) << 4) | 8, ((D_0038BC60[i].v + 16) << 4) | 8);
            s->xyz0 = SCE_GS_SET_XYZ(T260_X(tx), T260_SY(ty) * 8 + 0x7900, 0xFFFD);
            s->xyz1 = SCE_GS_SET_XYZ(T260_X(tx + 0x10), (T260_SY(ty) + 0x12) * 8 + 0x7900, 0xFFFD);
            if (r->f14[i] == 2) {
                r->f04[i] %= 30;
                t = vu0Micro00(3.1415927f * (f32)r->f04[i] / 30.0f);
                c = (int)(95.0f * t) + 0x20;
                s->rgbaq = SCE_GS_SET_RGBAQ(c, c, c, c, 0x3F800000);
                r->f04[i] = (r->f04[i] + 1) % 30;
            } else {
                r->f04[i] %= 60;
                t = vu0Micro00(3.1415927f * (f32)r->f04[i] / 60.0f);
                c = (int)(95.0f * t) + 0x20;
                s->rgbaq = SCE_GS_SET_RGBAQ(c, c, c, c, 0x3F800000);
                r->f04[i] = (r->f04[i] + 1) % 60;
            }
        } else {
            s->xyz0 = 0;
            s->xyz1 = 0;
            r->f04[i] = 0;
        }
        r->f14[i] = 0;
    }
}

//@ func_00261870 0x261870
static void func_00261870(T260Quad *q, int a, int b, int c) {
    f32 t;
    if (a) {
        t = (f32)((u32)func_00102090() % 30) / 30.0f;
        t *= 2.0f;
        if (1.0f <= t) {
            t = 2.0f - t;
        }
        q->rgbaq = SCE_GS_SET_RGBAQ((int)(96.0f + 32.0f * t), (int)(37.0f + 34.0f * t),
                                    (int)(39.0f + 22.0f * t), 0x80, 0x3F800000);
    } else if (b) {
        q->rgbaq = SCE_GS_SET_RGBAQ(0x69, 0x50, 0x1E, 0x80, 0x3F800000);
    } else if (c) {
        t = (f32)((u32)func_00102090() % 60) / 60.0f;
        t *= 2.0f;
        if (1.0f <= t) {
            t = 2.0f - t;
        }
        q->rgbaq = SCE_GS_SET_RGBAQ((int)(38.0f + 2.0f * t), (int)(79.0f + 35.0f * t),
                                    (int)(64.0f + 39.0f * t), 0x80, 0x3F800000);
    } else {
        q->rgbaq = SCE_GS_SET_RGBAQ(0x26, 0x4F, 0x40, 0x80, 0x3F800000);
    }
}

//@ func_00261B50 0x261b50
static void func_00261B50(T260Quad *q, int n) {
    f32 t = (f32)((u32)func_00102090() % 30) / 30.0f;
    if (D_004E2F70[0] & 0x1000000) {
        q->rgbaq = SCE_GS_SET_RGBAQ(0x5C, 0x26, 0x3E, 0x80, 0x3F800000);
    } else if (n >= 3) {
        q->rgbaq = SCE_GS_SET_RGBAQ((int)(92.0f + 26.0f * t), (int)(38.0f + 73.0f * t),
                                    (int)(62.0f + 18.0f * t), 0x80, 0x3F800000);
    } else if (n == 1 || n == 2) {
        q->rgbaq = SCE_GS_SET_RGBAQ((int)(92.0f + 36.0f * t), (int)(38.0f + 47.0f * t),
                                    (int)(62.0f + 32.0f * t), 0x80, 0x3F800000);
    } else {
        q->rgbaq = SCE_GS_SET_RGBAQ(0x5C, 0x26, 0x3E, 0x80, 0x3F800000);
    }
}

/* func_00261DB0: player k's pop-in icon (the part's quad fBD0). When the timer f1A is 0 and
   the count n grew past f19, f19 = n and the timer starts at 180; frames 180..121 shrink it
   (alpha 128 * (1 - t), size 16 * (1 + 4t)), frames 120..0 pulse it by vu0Micro00 (sine) of
   pi * f1A / 120 (returns 1). `n <= r->f19` (the original's `slt at`), the timer through the
   int local c (a signed cvt.s.w), v.x / v.y before v.z / v.w as in func_00262240, and the
   column as `14.0f * (f32)(r->f19 - 1)` with no local (a local m swaps the two FPRs of the
   madd.s and drops a nop; batch 209). */
//@ func_00261DB0 0x261db0
static int func_00261DB0(T260Part *p, int n, int k, int x, int y) {
    T260Pl *r = &D_00583100.pl[k];
    T260Quad *q;
    int ret = 0;
    int c;
    f32 t;
    f32 a;
    f32 s;
    QVec v;
    if (r->f1A == 0) {
        if (n <= r->f19) {
            r->f19 = n;
            return 0;
        }
        r->f19 = n;
        r->f1A = 180;
    }
    c = r->f1A;
    if (c > 120) {
        t = (f32)(c - 120) / 60.0f;
        a = 128.0f * (1.0f - t);
        s = 16.0f * (1.0f + 4.0f * t);
    } else {
        t = vu0Micro00(3.1415927f * ((f32)c / 120.0f));
        a = t260_min(128.0f, 192.0f * t);
        s = 16.0f * (1.0f + 0.5f * t);
        ret = 1;
    }
    q = &p->fBD0;
    v.x = 8.0f + ((f32)x + 14.0f * (f32)(r->f19 - 1));
    v.y = 8.0f + (f32)y;
    v.z = 1.0f;
    v.w = 0.0f;
    v.x = v.x - 0.5f * s;
    v.y = v.y - 0.5f * s;
    q->xyz0 = t260_xyz(&v);
    v.x = v.x + s;
    v.y = v.y + s;
    q->xyz1 = t260_xyz(&v);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);
    if (r->f1A > 0) {
        r->f1A--;
    }
    return ret;
}

//@ func_00262140 0x262140
static void func_00262140(T260Quad *q) {
    int c;
    f32 t = (f32)((u32)func_00102090() % 120) / 60.0f;
    if (1.0f <= t) {
        t = 2.0f - t;
    }
    c = (int)(64.0f + 128.0f * t);
    q->rgbaq = SCE_GS_SET_RGBAQ(c, c, c, 0x80, 0x3F800000);
}

/* func_00262240: the slide-in icon at 0xB60 (60 frames, the record's f18 set by
   func_00262740): 30 frames sliding in from the right and fading in, 30 frames growing and
   fading out; returns 1 when idle or in the second half. q is set after the position; the
   size as a sum, then `16.0f * (f32)s` (a plain product swaps the mul.s operands). */
//@ func_00262240 0x262240
static int func_00262240(T260Part *p, int n, int k, int x, int y) {
    T260Pl *r = &D_00583100.pl[k];
    T260Quad *q;
    int ret = 0;
    int c;
    f32 t;
    f32 a;
    f32 s;
    QVec v;
    v.x = 8.0f + ((f32)x + 14.0f * (f32)(n - 1));
    v.y = 8.0f + (f32)y;
    v.z = 1.0f;
    v.w = 0.0f;
    q = &p->fB60;
    if (r->f18 == 0) {
        q->xyz0 = 0;
        q->xyz1 = 0;
        return 1;
    }
    c = 60 - r->f18;
    if (c < 30) {
        t = (f32)c / 30.0f;
        t = t * t;
        a = 128.0f * t;
        s = 1.0f + 2.0f * (1.0f - t);
        v.x = v.x + 100.0f * (1.0f - t);
        s = 16.0f * (f32)s;
        v.x = v.x - 0.5f * s;
        v.y = v.y - 0.5f * s;
        q->xyz0 = t260_xyz(&v);
        v.x = v.x + s;
        v.y = v.y + s;
        q->xyz1 = t260_xyz(&v);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);
    } else if (c < 60) {
        t = (f32)(c - 30) / 30.0f;
        t = t * t;
        a = 128.0f * (1.0f - t);
        s = 1.0f + t;
        s = 16.0f * (f32)s;
        v.x = v.x - 0.5f * s;
        v.y = v.y - 0.5f * s;
        q->xyz0 = t260_xyz(&v);
        v.x = v.x + s;
        v.y = v.y + s;

        q->xyz1 = t260_xyz(&v);

        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);
        ret = 1;
    }
    if (r->f18 > 0) {
        r->f18--;
    }
    return ret;
}

//@ func_00262740 0x262740
void func_00262740(int k) {
    ((T260Hud *)&D_00583100)->pl[k].f18 = 0x3C;
}

#define T260_ALPHA(a, b, c, d, fix) \
    ((u64)(a) | ((u64)(b) << 2) | ((u64)(c) << 4) | ((u64)(d) << 6) | ((u64)(fix) << 32))

/* texture header, white, the UV corners and the place on the screen (y1 = the lower edge) */
#define T260_SPR(q, h, id, u0, v0, u1, v1, x0, y0, x1, y1) \
    func_00105910((q)->hdr, func_00107040(h, id), 0); \
    (q)->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000); \
    (q)->uv0 = SCE_GS_SET_UV(u0, v0); \
    (q)->uv1 = SCE_GS_SET_UV(u1, v1); \
    (q)->xyz0 = SCE_GS_SET_XYZ(T260_X(x0), T260_Y(y0), 0xFFFD); \
    (q)->xyz1 = SCE_GS_SET_XYZ(T260_X(x1), T260_Y(y1), 0xFFFD)

/* GS ST word from two float locals' bits (MiniMap.c MN_ST) */
#define T260_ST(s, t) ((u64)*(u32 *)&(s) | ((u64)*(u32 *)&(t) << 32))

/* a point on the edge of the quarter disc (n = the angle, 12 steps for 90 degrees): its place
   in the texture and on the screen */
#define T260_ARC(vt) \
    vu0Micro20(1.5707964f * (f32)n / 12.0f, &c, &d); \
    u = 0.453125f - 32.0f * c / 512.0f; \
    v = 0.7578125f + 30.0f * d / 256.0f; \
    (vt).uv = T260_ST(u, v); \
    pos.x = 48.0f - 32.0f * c; \
    pos.y = 337.0f + 30.0f * d; \
    (vt).xyz = t260_xyz(&pos)

/* sets up every sprite of player k's part of the HUD at its fixed place low on the screen: a
   frame, a gauge of three strips that make a quarter disc, the sprites and the item row (some
   hidden until the draw) */
//@ func_00262770 0x262770
void func_00262770(T260Part *p, int k) {
    T260Quad *q;
    int i;
    T260Strip *s;
    T260Reg *t;
    int x;
    s16 ty;                 /* s16: an int constant would be folded into T260_SY */
    int n;
    QVec pos;
    f32 u;
    f32 v;
    f32 c;
    f32 d;
    T260Pl *r = &((T260Hud *)&D_00583100)->pl[k];
    r->f18 = 0;
    r->f19 = 0;
    r->f1A = 0;
    q = &p->f870;
    T260_SPR(q, D_004E3080[0], 0x3F93, 0x8, 0x8, 0x508, 0x4C8, 5, T260_SY(294), 85, T260_SY(294) + 88);
    n = 0;
    pos.z = 1.0f;
    pos.w = 0.0f;
    for (i = 0; i < 3; i++) {
        s = &p->f9B0[i];
        func_00105E90(s->hdr, func_00107040(D_004E3070[0], 0x3F2C));
        s->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        u = 0.453125f;
        v = 0.7578125f;
        s->v[0].uv = T260_ST(u, v);
        pos.x = 48.0f;
        pos.y = 337.0f;
        s->v[0].xyz = t260_xyz(&pos);
        T260_ARC(s->v[1]);
        n++;
        T260_ARC(s->v[2]);
        n++;
        T260_ARC(s->v[3]);
        n++;
        T260_ARC(s->v[4]);
        n++;
        T260_ARC(s->v[5]);
    }
    q = &p->f5A0[0];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x388, 0x8C8, 0x508, 0x988, 63, T260_SY(326), 87, T260_SY(326) + 14);
    T260_HIDE(q);
    q = &p->f5A0[1];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x508, 0x8C8, 0x578, 0x988, 87, T260_SY(326), 95, T260_SY(326) + 14);
    T260_HIDE(q);
    q = &p->f5A0[2];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x588, 0x8C8, 0x788, 0x988, 95, T260_SY(326), 127, T260_SY(326) + 14);
    T260_HIDE(q);
    q = &p->f5A0[6];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x388, 0x988, 0x4F8, 0xA38, 63, T260_SY(336), 87, T260_SY(336) + 14);
    q = &p->f5A0[7];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x508, 0x988, 0x578, 0xA38, 87, T260_SY(336), 95, T260_SY(336) + 14);
    q = &p->f5A0[8];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x588, 0x988, 0x778, 0xA38, 95, T260_SY(336), 127, T260_SY(336) + 14);
    q = &p->f5A0[3];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0xC08, 0xB08, 0xD78, 0xBF8, 63, T260_SY(348), 87, T260_SY(348) + 18);
    q = &p->f5A0[4];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0xD88, 0xB08, 0xDF8, 0xBF8, 87, T260_SY(348), 95, T260_SY(348) + 18);
    q = &p->f5A0[5];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0xE08, 0xB08, 0xFF8, 0xBF8, 95, T260_SY(348), 127, T260_SY(348) + 18);
    q = &p->f2D0[0];
    T260_SPR(q, D_004E3070[0], 0x3F2A, 0x888, 0xB08, 0x8F8, 0xB78, 87, T260_SY(328), 95, T260_SY(328) + 4);
    T260_HIDE(q);
    q = &p->f410[0];
    T260_SPR(q, D_004E3070[0], 0x3F29, 0x808, 0xB08, 0x878, 0xB78, 87, T260_SY(328), 95, T260_SY(328) + 4);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x6B, 0x38, 0x08, 0x80, 0x3F800000);
    T260_HIDE(q);
    q = &p->f2D0[1];
    T260_SPR(q, D_004E3070[0], 0x3F2A, 0x888, 0xB08, 0x8F8, 0xB78, 87, T260_SY(339), 95, T260_SY(339) + 8);
    q = &p->f410[1];
    T260_SPR(q, D_004E3070[0], 0x3F29, 0x808, 0xB08, 0x878, 0xB78, 87, T260_SY(339), 95, T260_SY(339) + 7);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x26, 0x4F, 0x40, 0x80, 0x3F800000);
    q = &p->f2D0[3];
    T260_SPR(q, D_004E3070[0], 0x3F2A, 0x888, 0xB08, 0x8F8, 0xB78, 87, T260_SY(339), 95, T260_SY(339) + 7);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x26, 0x4F, 0x40, 0x78, 0x3F800000);
    q = &p->f2D0[2];
    T260_SPR(q, D_004E3070[0], 0x3F2A, 0x888, 0xB08, 0x8F8, 0xB78, 87, T260_SY(351), 95, T260_SY(351) + 11);
    q = &p->f410[2];
    T260_SPR(q, D_004E3070[0], 0x3F29, 0x808, 0xB08, 0x878, 0xB78, 87, T260_SY(351), 95, T260_SY(351) + 10);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x5C, 0x26, 0x3E, 0x80, 0x3F800000);
    for (i = 0; i < 2; i++) {
        q = &p->f500[i];
        T260_SPR(q, D_004E3070[0], 0x3EF8, 0x788, 0x9C8, 0x7F8, 0xA38, 87, T260_SY(351), 95, T260_SY(351) + 11);
        T260_HIDE(q);
    }
    x = 68;
    ty = 363;
    for (i = 0; i < 3; i++) {
        q = &p->f8C0[i];
        T260_SPR(q, D_004E3070[0], 0x3F41, 0x1588, 0xC08, 0x1688, 0xD08, x, T260_SY(ty), x + 16, T260_SY(ty) + 18);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        T260_HIDE(q);
        x += 14;
    }
    q = &p->fB60;
    T260_SPR(q, D_004E3070[0], 0x3F40, 0x1588, 0xC08, 0x1678, 0xD08, x, T260_SY(ty), x + 16, T260_SY(ty) + 18);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    T260_HIDE(q);
    q = &p->fBD0;
    T260_SPR(q, D_004E3070[0], 0x3F40, 0x1588, 0xC08, 0x1678, 0xD08, x, T260_SY(ty), x + 16, T260_SY(ty) + 18);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    T260_HIDE(q);
    t = &p->fC20;
    func_00105190(t->tag);
    t->val = T260_ALPHA(0, 1, 0, 1, 0x80);
    t->reg = 0x43;
    t = &p->fBB0;
    func_00105190(t->tag);
    t->val = T260_ALPHA(0, 2, 0, 1, 0);
    t->reg = 0x43;
    func_00260250(k, &p->f000, -16, 16);
}

/* func_002645E0: player k's part at the start of a battle - every sprite gets its texture
   header and cleared vertices (the draws fill them in), the record's f18..f1A cleared, then
   the item row (func_00260650). First compile. */
//@ func_002645E0 0x2645e0
void func_002645E0(T260Part *p, int k) {
    T260Quad *q;
    T260Strip *s;
    int i;
    T260Pl *r = &((T260Hud *)&D_00583100)->pl[k];
    r->f18 = 0;
    r->f19 = 0;
    r->f1A = 0;
    q = &p->f870;
    T260_CLR(q, D_004E3080[0], 0x3F93);
    for (i = 0; i < 3; i++) {
        s = &p->f9B0[i];
        func_00105E90(s->hdr, func_00107040(D_004E3070[0], 0x3F2C));
        s->v[0].xyz = 0;
        s->v[1].xyz = 0;
        s->v[2].xyz = 0;
        s->v[3].xyz = 0;
        s->v[4].xyz = 0;
        s->v[5].xyz = 0;
    }
    q = &p->f5A0[0];
    T260_CLR(q, D_004E3070[0], 0x3EF5);
    q = &p->f5A0[1];
    T260_CLR(q, D_004E3070[0], 0x3EF5);
    q = &p->f5A0[2];
    T260_CLR(q, D_004E3070[0], 0x3EF5);
    q = &p->f5A0[6];
    T260_CLR(q, D_004E3070[0], 0x3EF5);
    q = &p->f5A0[7];
    T260_CLR(q, D_004E3070[0], 0x3EF5);
    q = &p->f5A0[8];
    T260_CLR(q, D_004E3070[0], 0x3EF5);
    q = &p->f5A0[3];
    T260_CLR(q, D_004E3070[0], 0x3EF5);
    q = &p->f5A0[4];
    T260_CLR(q, D_004E3070[0], 0x3EF5);
    q = &p->f5A0[5];
    T260_CLR(q, D_004E3070[0], 0x3EF5);
    q = &p->f2D0[0];
    T260_CLR(q, D_004E3070[0], 0x3F2A);
    q = &p->f410[0];
    T260_CLR(q, D_004E3070[0], 0x3F29);
    q = &p->f2D0[1];
    T260_CLR(q, D_004E3070[0], 0x3F2A);
    q = &p->f410[1];
    T260_CLR(q, D_004E3070[0], 0x3F29);
    q = &p->f2D0[3];
    T260_CLR(q, D_004E3070[0], 0x3F2A);
    q = &p->f2D0[2];
    T260_CLR(q, D_004E3070[0], 0x3F2A);
    q = &p->f410[2];
    T260_CLR(q, D_004E3070[0], 0x3F29);
    for (i = 0; i < 2; i++) {
        q = &p->f500[i];
        T260_CLR(q, D_004E3070[0], 0x3EF8);
    }
    for (i = 0; i < 3; i++) {
        q = &p->f8C0[i];
        T260_CLR(q, D_004E3070[0], 0x3F41);
    }
    q = &p->fB60;
    T260_CLR(q, D_004E3070[0], 0x3F40);
    q = &p->fBD0;
    T260_CLR(q, D_004E3070[0], 0x3F40);
    func_00260650(k, &p->f000);
}

/* v kept inside lo .. hi with the EE's max.s / min.s (PartsSugo6.c's psp_clamp) */
static inline f32 t260_clamp(f32 v, f32 lo, f32 hi) {
    f32 r;
    __asm__(VU0_NR
        "max.s %0, %1, %2\n"
        "min.s %0, %0, %3\n"
        VU0_RE : "=f"(r) : "f"(v), "f"(lo), "f"(hi));
    return r;
}

/* the entry has a mount; its life is under a quarter (at most 50) / a half (at most 100) */
static inline u8 t260_ride(T260E *e) {
    return e->fC != NULL;
}
static inline u8 t260_low(T260Life *l) {
    return l->cur < MIN(l->max / 4, 50);
}
static inline u8 t260_half(T260Life *l) {
    return l->cur < MIN(l->max / 2, 100);
}

/* the experience from level lv to the next one */
static inline u32 *t260_exp(u8 lv) {
    return &T260_TBL->exp[lv];
}
static inline u32 t260_need(int lv) {
    if (lv >= 0x31) {
        return 100000;
    }
    return *t260_exp(lv + 1) - *t260_exp(lv);
}

/* a point on the edge of the quarter disc: T260_ARC's without the texture, the angle no
   further than lim */
#define T260_ARC2(vt) \
    vu0Micro20(t260_clamp(1.5707964f * (f32)MIN(n, lim) / 12.0f, -3.1415927f, 3.1415927f), &c, &d); \
    pos.x = 48.0f - 32.0f * c; \
    pos.y = 337.0f + 30.0f * d; \
    (vt).xyz = t260_xyz(&pos)

/* draws player k's part of the HUD each frame, at func_00262770's place low on the screen: the
   mount's life bar when there is one, the musou and life bars with their frames and colours, the
   quarter disc that fills with the experience, the item row (moved to the side while an item is on)
   and the musou stock icons */
//@ func_00264A70 0x264a70
void func_00264A70(T260Part *p, T260E *e) {
    int k;
    int ch;
    int hm;                 /* widths on the screen: the mount's life, longest and now */
    int hc;
    int seg;                /* one musou stock */
    int w80;                /* the T260Life word at that offset */
    int w82;
    int w84;
    int w86;
    int w88;
    int m6;                 /* full stocks (num: all of them) */
    int r1;
    int r2;
    int lo;
    int mid;
    int full;
    int n;
    int lim;
    s16 ty;                 /* s16: as in func_00262770 */
    f32 r;
    f32 f;
    f32 c;
    f32 d;
    f32 need;
    int lv;
    int all;
    QVec pos;
    T260Life *l;
    T260Pl *h;
    T260Quad *q;
    int i;
    int num;
    T260Quad *q2;
    T260Strip *s;
    int x;
    if (e->fB8 & 4) {
        k = 0;
    } else if (e->fB8 & 8) {
        k = 1;
    }
    ch = T260_GS->pl[k].chara;
    h = &((T260Hud *)&D_00583100)->pl[k];
    if (t260_ride(e)) {
        r = (f32)e->fC->l.max / 430.0f;
        hm = (int)(250.0f * r);
        hc = (int)(250.0f * (r * ((f32)e->fC->l.cur / (f32)e->fC->l.max)));
    } else {
        hm = 0;
        hc = 0;
    }
    l = &e->l;
    num = l->mmax / T260_GS->pl[k].f3C;
    r = (f32)l->max / 430.0f;
    f = 250.0f * r;
    w80 = (int)f;
    w84 = (int)(f * (f32)l->f84 / (f32)l->max);
    w82 = (int)(250.0f * (r * ((f32)l->cur / (f32)l->max)));
    seg = (int)(250.0f * ((f32)T260_GS->pl[k].f3C / 430.0f));
    r = (f32)l->mmax / 430.0f;
    w86 = (int)(250.0f * r);
    w88 = (int)(250.0f * (r * ((f32)l->mcur / (f32)l->mmax)));
    if (hm > 0) {
        q = &p->f5A0[0];
        q->xyz0 = SCE_GS_SET_XYZ(T260_X(63), T260_Y8(326), 0xFFFD);
        q->xyz1 = SCE_GS_SET_XYZ(T260_X(87), T260_Y8D(326, 14), 0xFFFD);
        p->f5A0[1].xyz0 = SCE_GS_SET_XYZ(T260_X(87), T260_Y8(326), 0xFFFD);
        x = hm + 87;
        p->f5A0[1].xyz1 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8D(326, 14), 0xFFFD);
        p->f5A0[2].xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(326), 0xFFFD);
        p->f5A0[2].xyz1 = SCE_GS_SET_XYZ(T260_X(x + 0x20), T260_Y8D(326, 14), 0xFFFD);
        q = &p->f2D0[0];
        q->xyz0 = SCE_GS_SET_XYZ(T260_X(87), T260_Y8(328), 0xFFFD);
        q->xyz1 = SCE_GS_SET_XYZ(T260_X(hm + 91), T260_Y8D(328, 5), 0xFFFD);
        p->f410[0].xyz0 = SCE_GS_SET_XYZ(T260_X(87), T260_Y8(328), 0xFFFD);
        p->f410[0].xyz1 = SCE_GS_SET_XYZ(T260_X(hc + 87), T260_Y8D(328, 5), 0xFFFD);
        p->f410[0].rgbaq = SCE_GS_SET_RGBAQ(0x6B, 0x38, 0x08, 0x80, 0x3F800000);
    } else {
        p->f5A0[0].xyz0 = 0;
        p->f5A0[0].xyz1 = 0;
        p->f5A0[1].xyz0 = 0;
        p->f5A0[1].xyz1 = 0;
        p->f5A0[2].xyz0 = 0;
        p->f5A0[2].xyz1 = 0;
        p->f2D0[0].xyz0 = 0;
        p->f2D0[0].xyz1 = 0;
        p->f410[0].xyz0 = 0;
        p->f410[0].xyz1 = 0;
    }
    for (i = 0; i < 2; i++) {
        q = &p->f500[i];
        if (num <= i) {
            q->xyz0 = 0;
            q->xyz1 = 0;
        } else {
            x = seg * (i + 1) + 83;
            q->xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(351), 0xFFFD);
            q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 8), T260_Y8D(351, 11), 0xFFFD);
        }
    }
    x = w86 + 87;
    q = &p->f5A0[4];
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8D(348, 18), 0xFFFD);
    q = &p->f5A0[5];
    q->xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(348), 0xFFFD);
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 0x20), T260_Y8D(348, 18), 0xFFFD);
    q = &p->f2D0[2];
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 4), T260_Y8D(351, 11), 0xFFFD);
    q = &p->f410[2];
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(w88 + 87), T260_Y8D(351, 11), 0xFFFD);
    func_00261B50(q, l->mcur / T260_GS->pl[k].f3C);
    x = w80 + 87;
    p->f5A0[7].xyz1 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8D(336, 14), 0xFFFD);
    q = &p->f5A0[8];
    q->xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(336), 0xFFFD);
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 0x20), T260_Y8D(336, 14), 0xFFFD);
    q = &p->f2D0[1];
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 4), T260_Y8D(339, 9), 0xFFFD);
    q = &p->f410[1];
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(w82 + 87), T260_Y8D(339, 8), 0xFFFD);
    p->f2D0[3].xyz1 = SCE_GS_SET_XYZ(T260_X(w84 + 87), T260_Y8D(339, 8), 0xFFFD);
    lo = 0;
    mid = 0;
    q2 = &p->f2D0[3];
    if (t260_low(l)) {
        q2->rgbaq = SCE_GS_SET_RGBAQ(0x60, 0x25, 0x27, 0x78, 0x3F800000);
        lo = 1;
    } else if (t260_half(l)) {
        q2->rgbaq = SCE_GS_SET_RGBAQ(0x69, 0x50, 0x1E, 0x78, 0x3F800000);
        mid = 1;
    } else {
        q2->rgbaq = SCE_GS_SET_RGBAQ(0x26, 0x4F, 0x40, 0x78, 0x3F800000);
    }
    {
        int m = l->max;
        full = 0;
        if (l->cur == m) {
            full = 1;
        }
    }
    func_00261870(q, lo, mid, full);
    f = (f32)T260_GS->pl[k].f10;
    lv = T260_GS->chara[ch].f28;
    need = lv < 0x31 ? (f32)t260_need(lv) : (f32)((T260_TBL->exp[0x31] - T260_TBL->exp[0x30]) >> 1);
    f = f / need;
    pos.z = 1.0f;
    pos.w = 0.0f;
    n = 0;
    lim = (int)(12.0f * f);
    for (i = 0; i < 3; i++) {
        s = &p->f9B0[i];
        T260_ARC2(s->v[1]);
        n++;
        T260_ARC2(s->v[2]);
        n++;
        T260_ARC2(s->v[3]);
        n++;
        T260_ARC2(s->v[4]);
        n++;
        T260_ARC2(s->v[5]);
    }
    all = 1;
    for (i = 0; i < 4; i++) {
        if (h->f14[i] != 0) {
            all = 0;
        }
    }
    if (all) {
        h->f00 = MAX(h->f00, 1) - 1;
    } else {
        h->f00 = MIN(20, h->f00 + 1);
    }
    f = 16.0f * vu0Micro10(1.5707964f * (f32)h->f00 / 20.0f);
    func_00260760(k, &p->f000, (int)-f, (int)f);
    m6 = l->mcur / T260_GS->pl[k].f3C;
    x = 68;
    ty = 363;
    r1 = func_00262240(p, num, k, x, 363);
    r2 = func_00261DB0(p, m6, k, x, 363);
    for (i = 0; num > i; i++) {
        q = &p->f8C0[i];
        if (r1 != 0 || num - 1 != i) {
            if (r2 == 0 && m6 == i + 1) {
                q->hdr[3] = func_00107040(D_004E3070[0], 0x3F40);
                func_00262140(q);
            } else if (i + 1 < m6) {
                q->hdr[3] = func_00107040(D_004E3070[0], 0x3F40);
                func_00262140(q);
            } else {
                q->hdr[3] = func_00107040(D_004E3070[0], 0x3F41);
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            }
            q->xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(ty), 0xFFFD);
            q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 0x10), T260_Y8D(ty, 0x12), 0xFFFD);
            x += 14;
        }
    }
}

/* sets up every sprite of player k's part of the battle HUD at its place on the screen (the
   texture header, colour, UV corners and position; half of them hidden until the draw) */
//@ func_00265BD0 0x265bd0
void func_00265BD0(T260Part *p, int k) {
    T260Quad *q;
    int i;
    T260Strip *s;
    T260Reg *t;
    int x;
    int y;
    int ty;
    T260Pl *r = &((T260Hud *)&D_00583100)->pl[k];
    r->f18 = 0;
    r->f19 = 0;
    r->f1A = 0;
    if (k == 0) {
        y = 0;
    } else {
        y = 0xC0;
    }
    q = &p->f870;
    T260_CLR(q, D_004E3080[0], 0x3F93);
    for (i = 0; i < 3; i++) {
        s = &p->f9B0[i];
        func_00105E90(s->hdr, func_00107040(D_004E3070[0], 0x3F2C));
        s->v[0].xyz = 0;
        s->v[1].xyz = 0;
        s->v[2].xyz = 0;
        s->v[3].xyz = 0;
        s->v[4].xyz = 0;
        s->v[5].xyz = 0;
    }
    q = &p->f5A0[0];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x388, 0x8C8, 0x508, 0x988, -8, T260_SY(y + 0x86), 16, T260_SY(y + 0x86) + 14);
    T260_HIDE(q);
    q = &p->f5A0[1];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x508, 0x8C8, 0x578, 0x988, 16, T260_SY(y + 0x86), 24, T260_SY(y + 0x86) + 14);
    T260_HIDE(q);
    q = &p->f5A0[2];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x588, 0x8C8, 0x788, 0x988, 24, T260_SY(y + 0x86), 56, T260_SY(y + 0x86) + 14);
    T260_HIDE(q);
    q = &p->f5A0[6];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x388, 0x988, 0x4F8, 0xA38, -8, T260_SY(y + 0x91), 16, T260_SY(y + 0x91) + 14);
    q = &p->f5A0[7];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x508, 0x988, 0x578, 0xA38, 16, T260_SY(y + 0x91), 24, T260_SY(y + 0x91) + 14);
    q = &p->f5A0[8];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0x588, 0x988, 0x778, 0xA38, 24, T260_SY(y + 0x91), 56, T260_SY(y + 0x91) + 14);
    q = &p->f5A0[3];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0xC08, 0xB08, 0xD78, 0xBF8, -8, T260_SY(y + 0x9d), 16, T260_SY(y + 0x9d) + 14);
    q = &p->f5A0[4];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0xD88, 0xB08, 0xDF8, 0xBF8, 16, T260_SY(y + 0x9d), 24, T260_SY(y + 0x9d) + 14);
    q = &p->f5A0[5];
    T260_SPR(q, D_004E3070[0], 0x3EF5, 0xE08, 0xB08, 0xFF8, 0xBF8, 24, T260_SY(y + 0x9d), 56, T260_SY(y + 0x9d) + 14);
    q = &p->f2D0[0];
    T260_SPR(q, D_004E3070[0], 0x3F2A, 0x888, 0xB08, 0x8F8, 0xB78, 16, T260_SY(y + 0x88), 24, T260_SY(y + 0x88) + 5);
    T260_HIDE(q);
    q = &p->f410[0];
    T260_SPR(q, D_004E3070[0], 0x3F29, 0x808, 0xB08, 0x878, 0xB78, 16, T260_SY(y + 0x88), 24, T260_SY(y + 0x88) + 4);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x6B, 0x38, 0x08, 0x80, 0x3F800000);
    T260_HIDE(q);
    q = &p->f2D0[1];
    T260_SPR(q, D_004E3070[0], 0x3F2A, 0x888, 0xB08, 0x8F8, 0xB78, 16, T260_SY(y + 0x93), 24, T260_SY(y + 0x93) + 8);
    q = &p->f410[1];
    T260_SPR(q, D_004E3070[0], 0x3F29, 0x808, 0xB08, 0x878, 0xB78, 16, T260_SY(y + 0x93), 24, T260_SY(y + 0x93) + 7);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x26, 0x4F, 0x40, 0x80, 0x3F800000);
    q = &p->f2D0[3];
    T260_SPR(q, D_004E3070[0], 0x3F2A, 0x888, 0xB08, 0x8F8, 0xB78, 16, T260_SY(y + 0x93), 24, T260_SY(y + 0x93) + 7);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x26, 0x4F, 0x40, 0x78, 0x3F800000);
    q = &p->f2D0[2];
    T260_SPR(q, D_004E3070[0], 0x3F2A, 0x888, 0xB08, 0x8F8, 0xB78, 16, T260_SY(y + 0x9f), 24, T260_SY(y + 0x9f) + 8);
    q = &p->f410[2];
    T260_SPR(q, D_004E3070[0], 0x3F29, 0x808, 0xB08, 0x878, 0xB78, 16, T260_SY(y + 0x9f), 24, T260_SY(y + 0x9f) + 7);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x5C, 0x26, 0x3E, 0x80, 0x3F800000);
    for (i = 0; i < 2; i++) {
        q = &p->f500[i];
        T260_SPR(q, D_004E3070[0], 0x3EF8, 0x788, 0x9C8, 0x7F8, 0xA38, 16, T260_SY(y + 0x9f), 24, T260_SY(y + 0x9f) + 8);
        T260_HIDE(q);
    }
    x = 12;
    ty = y + 0xA7;
    for (i = 0; i < 3; i++) {
        q = &p->f8C0[i];
        T260_SPR(q, D_004E3070[0], 0x3F41, 0x1588, 0xC08, 0x1688, 0xD08, x, T260_SY(ty), x + 16, T260_SY(ty) + 18);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        T260_HIDE(q);
        x += 14;
    }
    q = &p->fB60;
    T260_SPR(q, D_004E3070[0], 0x3F40, 0x1588, 0xC08, 0x1678, 0xD08, x, T260_SY(ty), x + 16, T260_SY(ty) + 18);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    T260_HIDE(q);
    q = &p->fBD0;
    T260_SPR(q, D_004E3070[0], 0x3F40, 0x1588, 0xC08, 0x1678, 0xD08, x, T260_SY(ty), x + 16, T260_SY(ty) + 18);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    T260_HIDE(q);
    t = &p->fC20;
    func_00105190(t->tag);
    t->val = T260_ALPHA(0, 1, 0, 1, 0x80);
    t->reg = 0x43;
    t = &p->fBB0;
    func_00105190(t->tag);
    t->val = T260_ALPHA(0, 2, 0, 1, 0);
    t->reg = 0x43;
    func_00260E80(&p->f000, k, 0, y);
}

/* draws player pl's gauge panel each frame: the mount's life bar when there is one, the musou and
   life bars with their frames and colours, the item row and the musou stock icons - func_00264A70
   at the other place, without the quarter disc; the panel's rows are dy lower for the second player */
//@ func_00267350 0x267350
void func_00267350(T260Part *p, T260E *e) {
    int pl;
    int dy;                 /* the second player's panel is 0xC0 lower */
    int hm;                 /* widths on the screen, as in func_00264A70 */
    int hc;
    int seg;
    int w80;
    int w82;
    int w84;
    int w86;
    int w88;
    int m6;                 /* full stocks (n: all of them) */
    int r1;
    int r2;
    int a;
    int b;
    int c;
    int y;
    f32 r;
    f32 f;
    T260Life *l;
    s16 *g;    T260Quad *q;
    int i;
    int n;
    T260Quad *q2;
    int x;
    int xx;                 /* of a stock icon */
    if (e->fB8 & 4) {
        pl = 0;
    } else if (e->fB8 & 8) {
        pl = 1;
    }
    dy = pl == 0 ? 0 : 0xC0;
    if (t260_ride(e)) {
        r = (f32)e->fC->l.max / 430.0f;
        hm = (int)(250.0f * r);
        hc = (int)(250.0f * (r * ((f32)e->fC->l.cur / (f32)e->fC->l.max)));
    } else {
        hm = 0;
        hc = 0;
    }
    l = &e->l;
    g = &T260_GS->pl[pl].f3C;    n = l->mmax / *g;
    r = (f32)l->max / 430.0f;
    f = 250.0f * r;
    w80 = (int)f;
    w84 = (int)(f * (f32)l->f84 / (f32)l->max);
    w82 = (int)(250.0f * (r * ((f32)l->cur / (f32)l->max)));
    seg = (int)(250.0f * ((f32)*g / 430.0f));
    r = (f32)l->mmax / 430.0f;
    w86 = (int)(250.0f * r);
    w88 = (int)(250.0f * (r * ((f32)l->mcur / (f32)l->mmax)));
    if (hm > 0) {
        q = &p->f5A0[0];
        q->xyz0 = SCE_GS_SET_XYZ(T260_X(-8), T260_Y8(dy + 0x86), 0xFFFD);
        q->xyz1 = SCE_GS_SET_XYZ(T260_X(0x10), T260_Y8D(dy + 0x86, 0xE), 0xFFFD);
        p->f5A0[1].xyz0 = SCE_GS_SET_XYZ(T260_X(0x10), T260_Y8(dy + 0x86), 0xFFFD);
        x = hm + 0x10;
        p->f5A0[1].xyz1 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8D(dy + 0x86, 0xE), 0xFFFD);
        p->f5A0[2].xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0x86), 0xFFFD);
        p->f5A0[2].xyz1 = SCE_GS_SET_XYZ(T260_X(x + 0x20), T260_Y8D(dy + 0x86, 0xE), 0xFFFD);
        q = &p->f2D0[0];
        q->xyz0 = SCE_GS_SET_XYZ(T260_X(0x10), T260_Y8(dy + 0x88), 0xFFFD);
        q->xyz1 = SCE_GS_SET_XYZ(T260_X(hm + 0x14), T260_Y8D(dy + 0x88, 5), 0xFFFD);
        p->f410[0].xyz0 = SCE_GS_SET_XYZ(T260_X(0x10), T260_Y8(dy + 0x88), 0xFFFD);
        p->f410[0].xyz1 = SCE_GS_SET_XYZ(T260_X(hc + 0x10), T260_Y8D(dy + 0x88, 4), 0xFFFD);
        p->f410[0].rgbaq = SCE_GS_SET_RGBAQ(0x6B, 0x38, 0x08, 0x80, 0x3F800000);
    } else {
        p->f5A0[0].xyz0 = 0;
        p->f5A0[0].xyz1 = 0;
        p->f5A0[1].xyz0 = 0;
        p->f5A0[1].xyz1 = 0;
        p->f5A0[2].xyz0 = 0;
        p->f5A0[2].xyz1 = 0;
        p->f2D0[0].xyz0 = 0;
        p->f2D0[0].xyz1 = 0;
        p->f410[0].xyz0 = 0;
        p->f410[0].xyz1 = 0;
    }
    for (i = 0; i < 2; i++) {
        q = &p->f500[i];
        if (n <= i) {
            q->xyz0 = 0;
            q->xyz1 = 0;
        } else {
            x = seg * (i + 1) + 0xC;
            q->xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0x9F), 0xFFFD);
            q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 8), T260_Y8D(dy + 0x9F, 0xB), 0xFFFD);
        }
    }
    x = w86 + 0x10;
    q = &p->f5A0[4];
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0xA8), 0xFFFD);
    q = &p->f5A0[5];
    q->xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0x9D), 0xFFFD);
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 0x20), T260_Y8D(dy + 0x9D, 0xE), 0xFFFD);
    q = &p->f2D0[2];
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 4), T260_Y8(dy + 0xA7), 0xFFFD);
    q = &p->f410[2];
    x = w88 + 0x10;    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0xA6), 0xFFFD);
    func_00261B50(q, l->mcur / *g);
    x = w80 + 0x10;
    p->f5A0[7].xyz1 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0x9D), 0xFFFD);
    q = &p->f5A0[8];
    q->xyz0 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0x91), 0xFFFD);
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 0x20), T260_Y8D(dy + 0x91, 0xE), 0xFFFD);
    q = &p->f2D0[1];
    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x + 4), T260_Y8(dy + 0x9B), 0xFFFD);
    q = &p->f410[1];
    x = w82 + 0x10;    q->xyz1 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0x9A), 0xFFFD);
    x = w84 + 0x10;
    p->f2D0[3].xyz1 = SCE_GS_SET_XYZ(T260_X(x), T260_Y8(dy + 0x9A), 0xFFFD);
    a = 0;
    b = 0;
    q2 = &p->f2D0[3];
    if (t260_low(l)) {
        q2->rgbaq = SCE_GS_SET_RGBAQ(0x60, 0x25, 0x27, 0x78, 0x3F800000);
        a = 1;
    } else if (t260_half(l)) {
        q2->rgbaq = SCE_GS_SET_RGBAQ(0x69, 0x50, 0x1E, 0x78, 0x3F800000);
        b = 1;
    } else {
        q2->rgbaq = SCE_GS_SET_RGBAQ(0x26, 0x4F, 0x40, 0x78, 0x3F800000);
    }
    c = 0;
    if (l->cur == l->max) {
        c = 1;
    }    func_00261870(q, a, b, c);
    if (hm > 0) {
        func_00261270(pl, &p->f000, 0, dy - 0xC);
    } else {
        func_00261270(pl, &p->f000, 0, dy);
    }
    m6 = l->mcur / *g;
    y = dy + 0xA7;
    xx = 12;
    r1 = func_00262240(p, n, pl, xx, y);
    r2 = func_00261DB0(p, m6, pl, xx, y);
    for (i = 0; i < n; i++) {
        q = &p->f8C0[i];
        if (r1 != 0 || n - 1 != i) {
            if (r2 == 0 && i < m6) {
                q->hdr[3] = func_00107040(D_004E3070[0], 0x3F40);
                func_00262140(q);
            } else {
                q->hdr[3] = func_00107040(D_004E3070[0], 0x3F41);
                q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            }
            q->xyz0 = SCE_GS_SET_XYZ(T260_X(xx), T260_Y8(y), 0xFFFD);
            q->xyz1 = SCE_GS_SET_XYZ(T260_X(xx + 0x10), T260_Y8D(y, 0x12), 0xFFFD);
            xx += 14;
        }
    }
}
