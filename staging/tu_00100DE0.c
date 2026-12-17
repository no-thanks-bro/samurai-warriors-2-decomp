/* tu_00100DE0: written from scratch as a staging file (batch 234). The file map's row
   tu_00100DE0_gs_dma (0x100DE0-0x1023E0, 35 functions; the unit drops the `_gs_dma` suffix).
   Boundary: docs/notes/batch234.md, "Unit boundary: tu_00100DE0".

   The display: the GS double buffer D_0043F130 (libgraph's sceGsDBuffDc) for the two
   screen modes (func_00100FC0: mode 0 = 512 x 448 frame, mode 1 = 512 x 224 field), the
   screen offset (func_00100EA0), the copy packets that draw the frame buffer into the
   display buffer (func_001017A0, sent each frame by func_00101C60), the vsync
   interrupt (func_00102120: field, frame counter D_0039C3A4, flip when a frame is ready),
   the frame wait (func_001020B0), the DMA packet double buffer D_0039C3F8[2] with its write
   pointer in the scratchpad (0x70000150 = which half, 0x70000158 = the write pointer), the
   timers and the start-up (func_001023B0).

   Data used:
     .data   0x35D600-0x35D6A0  D_0035D600, the GS init packet (10 qwords) - extern
     .sdata  0x39BF00           the DMAC handler id D_0039BF00 (-1) - extern
     .sbss   0x39C384-0x39C400  the unit's words D_0039C384 .. D_0039C3FC - extern
     .bss    0x39D900-0x43F460  the copy packets D_0039D900 (2 x 0x990) / D_0039EC20
                                (0x510), the DMA packet halves D_0039F130 / D_003EF130
                                (0x50000 each), the double buffer D_0043F130 (0x330) - extern */

#include "common.h"

/* ---- types: libgraph (Sony SDK names) ---- */

typedef struct {
    u32 EN1 : 1;
    u32 EN2 : 1;
    u32 CRTMD : 3;
    u32 MMOD : 1;
    u32 AMOD : 1;
    u32 SLBG : 1;
    u32 ALP : 8;
    u32 p0 : 16;
    u32 p1 : 32;
} tGS_PMODE;

typedef struct {
    u32 FBP : 9;
    u32 FBW : 6;
    u32 p0 : 5;
    u32 PSM : 5;
    u32 p1 : 7;
    u32 DBX : 11;
    u32 DBY : 11;
    u32 p2 : 10;
} tGS_DISPFB;

typedef struct {
    u32 DX : 12;
    u32 DY : 11;
    u32 MAGH : 4;
    u32 MAGV : 2;
    u32 p0 : 3;
    u32 DW : 12;
    u32 DH : 11;
    u32 p1 : 9;
} tGS_DISPLAY;

typedef struct {
    u32 FBP : 9;
    u32 p0 : 7;
    u32 FBW : 6;
    u32 p1 : 2;
    u32 PSM : 6;
    u32 p2 : 2;
    u32 FBMSK : 32;
} tGS_FRAME;

typedef struct {
    u32 ZBP : 9;
    u32 p0 : 15;
    u32 PSM : 4;
    u32 p1 : 4;
    u32 ZMSK : 1;
    u32 p2 : 31;
} tGS_ZBUF;

typedef struct {
    tGS_PMODE pmode;        /* 0x00 */
    u64 smode2;             /* 0x08 */
    tGS_DISPFB dispfb;      /* 0x10 */
    tGS_DISPLAY display;    /* 0x18 */
    u64 bgcolor;            /* 0x20 */
} sceGsDispEnv; /* 0x28 */

typedef struct {
    tGS_FRAME frame1;       /* 0x00 */
    u64 frame1addr;
    tGS_ZBUF zbuf1;         /* 0x10 */
    u64 zbuf1addr;
    u64 rest[12];           /* 0x20 xyoffset1, scissor1, prmodecont, colclamp, dthe, test1 */
} sceGsDrawEnv1; /* 0x80 */

typedef sceGsDrawEnv1 sceGsDrawEnv2;    /* the same layout (frame2, zbuf2, ...) */

typedef struct {
    u64 testa, testaaddr;   /* 0x00 */
    u64 prim, primaddr;     /* 0x10 */
    u64 rgbaq, rgbaqaddr;   /* 0x20 */
    u64 rest[6];            /* 0x30 xyz2a, xyz2b, testb */
} sceGsClear; /* 0x60 */

typedef struct {
    sceGsDispEnv disp[2];   /* 0x000 */
    u64 giftag0[2];         /* 0x050 */
    sceGsDrawEnv1 draw01;   /* 0x060 */
    sceGsDrawEnv2 draw02;   /* 0x0E0 */
    sceGsClear clear0;      /* 0x160 */
    u64 giftag1[2];         /* 0x1C0 */
    sceGsDrawEnv1 draw11;   /* 0x1D0 */
    sceGsDrawEnv2 draw12;   /* 0x250 */
    sceGsClear clear1;      /* 0x2D0 */
} sceGsDBuffDc; /* 0x330 */

typedef struct {
    short sceGsInterMode;
    short sceGsOutMode;
    short sceGsFFMode;
    short sceGsVersion;
} sceGsGParam;

/* libdma's channel: only the CHCR bits this unit sets */
typedef struct {
    u32 DIR : 1;
    u32 p0 : 1;
    u32 MOD : 2;
    u32 ASP : 2;
    u32 TTE : 1;
    u32 TIE : 1;
    u32 STR : 1;
    u32 p1 : 7;
    u32 TAG : 16;
} T100Chcr;

typedef struct {
    T100Chcr chcr;
} sceDmaChan;

/* the kernel's semaphore parameter (ee_sema_t) */
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} T100Sema;

/* ---- types: this unit ---- */

/* a sprite packet of func_001014D0: A+D tag, ALPHA_1 / TEST_1 / TEX1_1, sprite tag,
   PRIM, TEX0_1, CLAMP_1, RGBAQ, UV, XYZ2, UV, XYZ2 */
typedef struct {
    u64 d[18];
} T100Spr; /* 0x90 */

/* one A+D qword: a register value and its address */
typedef struct {
    u64 data;
    u64 addr;
} T100Ad;

/* a copy packet (mode 0): the draw environment, then per 64-pixel column two sprites */
typedef struct {
    u64 tag[2];             /* 0x000 */
    sceGsDrawEnv1 env;      /* 0x010 */
    struct {
        T100Spr a;          /* the frame */
        T100Spr b;          /* the half-alpha copy one line lower */
    } s[8];                 /* 0x090 */
} T100Blk; /* 0x990 */

/* the copy packet of mode 1 */
typedef struct {
    u64 tag[2];             /* 0x000 */
    sceGsDrawEnv1 env;      /* 0x010 */
    T100Spr s[8];           /* 0x090 */
} T100Blk1; /* 0x510 */

/* ---- data (all extern) ---- */

extern u8 D_0035D600[];                 /* .data the GS init packet */
extern int D_0039BF00;                  /* .sdata the DMAC handler id (-1 = none) */

extern volatile u32 D_0039C384;         /* .sbss the timer count at the last DMA end */
extern int D_0039C388;                  /* .sbss flipped in the last vsync */
extern int D_0039C38C;                  /* .sbss the INTC handler id */
extern u32 D_0039C390;                  /* .sbss D_0039C398's threshold */
extern u32 D_0039C394;                  /* .sbss D_0039C39C's threshold */
extern void (*D_0039C398)(u32 t);       /* .sbss called at the DMA end (t = the count) */
extern void (*D_0039C39C)(u32 t);       /* .sbss called before the frame wait */
extern void (*D_0039C3A0)(void);        /* .sbss func_00102350's callback */
extern int D_0039C3A4;                  /* .sbss the vsync counter */
extern volatile int D_0039C3A8;                 /* .sbss a frame is ready */
extern volatile int D_0039C3AC;                 /* .sbss the packet buffers are set */
extern volatile int D_0039C3B0;                 /* .sbss the vsync semaphore */
extern f32 D_0039C3B4;                  /* .sbss 1/3600 */
extern f32 D_0039C3B8;                  /* .sbss 3600 */
extern f32 D_0039C3BC;                  /* .sbss 1/60 */
extern f32 D_0039C3C0;                  /* .sbss 60 */
extern int D_0039C3C4;                  /* .sbss show the second circuit (EN2) */
extern int D_0039C3C8;                  /* .sbss the screen mode (0 = frame, 1 = field) */
extern u32 D_0039C3CC;                  /* .sbss the z buffer page */
extern f32 D_0039C3D0;                  /* .sbss the screen height */
extern int D_0039C3D4;                  /* .sbss the screen height */
extern f32 D_0039C3D8;                  /* .sbss the screen width */
extern int D_0039C3DC;                  /* .sbss the screen width */
extern sceDmaChan *D_0039C3E0;          /* .sbss the GIF channel */
extern sceDmaChan *D_0039C3E4;          /* .sbss the VIF1 channel */
extern int D_0039C3E8;                  /* .sbss the screen offset y */
extern int D_0039C3EC;                  /* .sbss the screen offset x */
extern volatile int D_0039C3F0;                 /* .sbss the field (odd) */
extern int D_0039C3F4;                  /* .sbss the size of a packet half */
extern u8 *D_0039C3F8[2];               /* .sbss the packet halves */

extern T100Blk D_0039D900[2];           /* .bss the copy packets of mode 0 */
extern T100Blk1 D_0039EC20;             /* .bss the copy packet of mode 1 */
extern u8 D_0039F130[];                 /* .bss packet half 0 (0x50000) */
extern u8 D_003EF130[];                 /* .bss packet half 1 (0x50000) */
extern sceGsDBuffDc D_0043F130;         /* .bss the double buffer */

/* ---- prototypes ---- */

/* libgraph / libdma / libkernl (Sony SDK, GCC islands) */
void func_00125978(short mode, short inter, short omode, short ffmode);    /* sceGsResetGraph */
sceGsGParam *func_00125B08(void);                                         /* sceGsGetGParam */
void func_00125B18(void);                                                 /* sceGsResetPath */
void func_00125C30(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy); /* sceGsSetDefDispEnv */
int func_00126130(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm); /* sceGsSetDefDrawEnv */
int func_00126800(int mode);                                              /* sceGsSyncV */
int sceGsSyncPath(int mode, u16 timeout);
int func_00126FB8(sceGsDrawEnv1 *draw, short cx, short cy, short half);  /* sceGsSetHalfOffset */
int func_00127220(sceGsDrawEnv2 *draw, short cx, short cy, short half);  /* sceGsSetHalfOffset2 */
void func_001272A8(sceGsDBuffDc *db, short psm, short w, short h, short ztest, short zpsm, short clear); /* sceGsSetDefDBuffDc */
int func_00127590(sceGsDBuffDc *db, int id);                              /* sceGsSwapDBuffDc */
void func_0011B6F0(sceDmaChan *d, void *tag);                             /* sceDmaSend */
void func_0011B758(sceDmaChan *d, void *addr, int qwc);                   /* sceDmaSendN */
int func_0011BA00(sceDmaChan *d);                                         /* sceDmaSync-like */
int func_00132120(void);                                                  /* DI */
int func_00132170(void);                                                  /* EI */
void func_0010B508(void);
int func_0010B548(int (*handler)(int), int x);
int func_00128BA8(int ch);                                                /* EnableIntc */
int func_00128C78(int ch);                                                /* EnableDmac */
int func_00127D70(int ch, int (*handler)(int), int next);
void FlushCache(int op);
void iFlushCache(int op);
int CreateSema(T100Sema *s);
int WaitSema(int id);
int iSignalSema(int id);
int iReferSemaStatus(int id, T100Sema *s);
int func_00133DB0(int ticks, void *cb, int *flag);                       /* SetAlarm */
int func_00133FD0(int id);                                                /* ReleaseAlarm */

int func_00106D10(int n);                                                 /* tu_00106C10_gs: log2 */
int func_00106D50(int psm, int w);                                        /* tu_00106C10_gs: buffer width */
void func_00118BC0(void *p, int n);                                       /* clear n bytes */

void func_00100DE0(sceGsDBuffDc *db);
void func_00100EA0(int *x, int *y);
void func_00100F60(int *x, int *y);
int func_00100F80(void);
int func_00100F90(void);
f32 func_00100FA0(void);
u32 func_00100FB0(void);
static void func_00100FC0(int mode);
void func_001013D0(int mode);
void func_00101440(int mode);
void func_001014A0(int a);
u8 *func_001014B0(int k);
static void func_001014D0(u64 *p, int u, int h, u64 tex0, u64 alpha, u64 test, u64 tex1, u64 rgbaq, int y);
static u64 func_00101670(int w, int h, int fbp);
static void func_00101710(u64 *p, sceGsDrawEnv1 *env, int w, int h, int fbp);
static void func_001017A0(void);
static void func_001019C0(void);
static void func_00101A50(void);
static int func_00101BF0(int ch);
static void func_00101C60(int flip, int intr);
static void func_00101FF0(void);
void func_00102040(u8 *buf, int size);
int func_00102090(void);
void func_001020A0(void);
void func_001020B0(void);
static int func_00102120(int cause);
static void func_001021D0(void);
static void func_00102260(void);
void func_00102310(int id);
int func_00102330(int ticks, void *cb, int *flag);
void func_00102350(void);
void func_00102380(void (*cb)(void));
void func_00102390(void (*cb)(u32 t), u32 n);
void func_001023A0(void (*cb)(u32 t), u32 n);
void func_001023B0(void);

#define T100_SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define T100_REG(T, a) (*(volatile T *)(a))

/* the DMA packet write pointer at SPR 0x158 (the macros of StgTexture.c: the 32-bit stores
   reload the pointer, the 64-bit ones do not) */
#define T100_PKT_SP T100_SPR(u32 *, 0x158)
#define T100_PKT32(v) (*T100_PKT_SP++ = (v))
#define T100_PKTDMA(w0, w1) do { u32 *_p = T100_PKT_SP; _p[0] = (w0); _p[1] = (w1); T100_PKT_SP = _p + 2; } while (0)
#define T100_PKT64(a, b) do { u64 *_q = T100_SPR(u64 *, 0x158); _q[0] = (a); _q[1] = (b); T100_SPR(u64 *, 0x158) = _q + 2; } while (0)

/* writes one A+D qword (value, register) and returns the pointer past it; the pointer
   is advanced before the two stores (the chain of addiu before the first call) */
static inline u64 *t100_ad(u64 *p, u64 v, u64 r) {
    p += 2;
    p[-2] = v;
    p[-1] = r;
    return p;
}

//@ func_00100DE0 0x100DE0
void func_00100DE0(sceGsDBuffDc *db) {
    int dx = D_0039C3EC * 2560 / 512 + 0x27C;
    int dy = D_0039C3E8 / 2 * 2 + 0x32;
    db->disp[0].display.DX = dx;
    db->disp[0].display.DY = dy;
    db->disp[1].display.DX = dx;
    db->disp[1].display.DY = dy;
    FlushCache(0);
}

//@ func_00100EA0 0x100EA0
void func_00100EA0(int *x, int *y) {
    *x = ((*x > 24 ? 24 : *x) > -24) ? (*x > 24 ? 24 : *x) : -24;
    *y = ((*y > 24 ? 24 : *y) > -24) ? (*y > 24 ? 24 : *y) : -24;
    D_0039C3EC = *x;
    D_0039C3E8 = *y;
    func_00100DE0(&D_0043F130);
}

//@ func_00100F60 0x100F60
void func_00100F60(int *x, int *y) {
    *x = D_0039C3EC;
    *y = D_0039C3E8;
}

//@ func_00100F80 0x100F80
int func_00100F80(void) {
    return D_0039C3DC;
}

//@ func_00100F90 0x100F90
int func_00100F90(void) {
    return D_0039C3D4;
}

//@ func_00100FA0 0x100FA0
f32 func_00100FA0(void) {
    return D_0039C3D0;
}

//@ func_00100FB0 0x100FB0
u32 func_00100FB0(void) {
    return D_0039C3CC;
}

//@ func_00100FC0 0x100FC0
/* opt_dead_assignments off (the pragma sweep): without it the giftag's two stores are made
   sp-relative (sd 0x40(sp)) instead of through the packet pointer s0; the PMODE fields are a
   loop (unrolled: disp[1] through one base register, its ALP byte direct) in the order
   EN1 EN2 MMOD SLBG ALP (120 orders tried, batch 234) */
#pragma push
#pragma opt_dead_assignments off
static void func_00100FC0(int mode) {
    T100Ad buf[4] __attribute__((aligned(16)));
    u64 *p = (u64 *)buf;
    int i;
    D_0039C3C8 = mode;
    if (mode == 0) {
        D_0039C3DC = 0x200;
        D_0039C3D4 = 0x1C0;
        D_0039C3D8 = 512.0f;
        D_0039C3D0 = 448.0f;
        D_0039C3CC = 0xB0;
        T100_SPR(int, 0x154) = 1;
    } else {
        D_0039C3DC = 0x200;
        D_0039C3D4 = 0xE0;
        D_0039C3D8 = 512.0f;
        D_0039C3D0 = 224.0f;
        D_0039C3CC = 0x78;
        T100_SPR(int, 0x154) = 2;
    }
    func_001272A8(&D_0043F130, 0, 0x200, D_0039C3D4, 2, 0x3A, 1);
    D_0043F130.clear1.rgbaq = D_0043F130.clear0.rgbaq = 0x3F80000080000000;
    func_00125C30(&D_0043F130.disp[0], 0, 0x200, 0xE0, 0, 0);
    func_00125C30(&D_0043F130.disp[1], 0, 0x200, 0xE0, 0, 0);
    D_0043F130.disp[0].dispfb.FBP = D_0043F130.disp[1].dispfb.FBP = 0;
    D_0043F130.draw01.frame1.FBP = D_0043F130.draw11.frame1.FBP = 0x40;
    D_0043F130.draw02.frame1.FBP = D_0043F130.draw12.frame1.FBP = 0x40;
    D_0043F130.draw01.zbuf1.ZBP = D_0043F130.draw11.zbuf1.ZBP = D_0039C3CC;
    D_0043F130.draw02.zbuf1.ZBP = D_0043F130.draw12.zbuf1.ZBP = D_0039C3CC;
    for (i = 0; i < 2; i++) {
        D_0043F130.disp[i].pmode.EN1 = 0;
        D_0043F130.disp[i].pmode.EN2 = 0;
        D_0043F130.disp[i].pmode.MMOD = 1;
        D_0043F130.disp[i].pmode.SLBG = 0;
        D_0043F130.disp[i].pmode.ALP = 0x80;
    }
    FlushCache(0);
    func_00100DE0(&D_0043F130);
    sceGsSyncPath(0, 0);
    p = t100_ad(p, 0x1000000000008002, 0xE);
    p = t100_ad(p, ((u64)(func_00100F80() - 1) << 16) | ((u64)(func_00100F90() - 1) << 48), 0x40);
    p = t100_ad(p, ((u64)(func_00100F80() - 1) << 16) | ((u64)(func_00100F90() - 1) << 48), 0x41);
    FlushCache(0);
    func_0011B758(D_0039C3E0, buf, (((u32)p - (u32)buf + 15) & ~15) >> 4);
    sceGsSyncPath(0, 0);
}
#pragma pop

//@ func_001013D0 0x1013D0
void func_001013D0(int mode) {
    if (D_0039C3C8 != mode) {
        func_001014A0(0);
        func_001020B0();
        func_001020B0();
        func_00101440(mode);
        func_001020B0();
        func_001020B0();
        func_001014A0(1);
    }
}

//@ func_00101440 0x101440
void func_00101440(int mode) {
    if (D_0039C3C8 != mode) {
        func_00125978(1, 1, 2, 1);
        func_00125B08()->sceGsFFMode = 1;
        func_00100FC0(mode);
    }
}

//@ func_001014A0 0x1014A0
void func_001014A0(int a) {
    D_0039C3C4 = a;
}

//@ func_001014B0 0x1014B0
u8 *func_001014B0(int k) {
    return D_0039C3F8[k];
}

//@ func_001014D0 0x1014D0
static void func_001014D0(u64 *p, int u, int h, u64 tex0, u64 alpha, u64 test, u64 tex1, u64 rgbaq, int y) {
    p[0] = 0x1000000000008003;
    p[1] = 0xE;
    p[2] = alpha;
    p[3] = 0x42;
    p[4] = test;
    p[5] = 0x47;
    p[6] = tex1;
    p[7] = 0x14;
    p[8] = 0x8400000000008001;
    p[9] = 0x53531860;
    func_00118BC0(&p[10], 0x40);
    p[10] = 0x156;
    p[11] = tex0;
    p[12] = (u64)0xA | ((u64)u << 4) | ((u64)(u + 0x3F) << 14) | ((u64)(h - 1) << 34);
    p[13] = rgbaq;
    p[15] = (u64)((u + 0x700) << 4) | ((u64)(y + 0x7900) << 16);
    p[17] = (u64)((u + 0x740) << 4) | ((u64)(y + 0x8700) << 16);
    p[14] = (u64)((u << 4) + 8) | ((u64)8 << 16);
    p[16] = (u64)(((u + 0x40) << 4) + 8) | ((u64)((h << 4) + 8) << 16);
}

//@ func_00101670 0x101670
static u64 func_00101670(int w, int h, int fbp) {
    int tw = func_00106D10(w);
    int th = func_00106D10(h);
    int tbw = func_00106D50(0, w);
    return ((u64)tbw << 14) | (fbp << 5) | ((u64)tw << 26) | ((u64)th << 30);
}

//@ func_00101710 0x101710
static void func_00101710(u64 *p, sceGsDrawEnv1 *env, int w, int h, int fbp) {
    p[0] = 0x1000000000008008;
    p[1] = 0xE;
    func_00126130(env, 0, w, h, 0, 0x3A);
    env->frame1.FBP = fbp;
}

//@ func_001017A0 0x1017A0
static void func_001017A0(void) {
    int k, i;
    T100Blk1 *b;
    u64 tex0;
    for (k = 0; k < 2; k++) {
        func_00101710(D_0039D900[k].tag, &D_0039D900[k].env, 0x200, 0xE0, 0);
        tex0 = func_00101670(0x200, 0x1C0, 0x40);
        for (i = 0; i < 8; i++) {
            func_001014D0(D_0039D900[k].s[i].a.d, i * 0x40, 0x1C0, tex0, (u64)0x80 << 32, 0x3000D, 0,
                          0x3F80000080808080, k * 8);
        }
        for (i = 0; i < 8; i++) {
            func_001014D0(D_0039D900[k].s[i].b.d, i * 0x40, 0x1C0, tex0, ((u64)0x80 << 32) | 0x44, 0x3000D, 0,
                          0x3F80000040808080, k * 8 + 8);
        }
    }
    b = &D_0039EC20;
    func_00101710(b->tag, &b->env, 0x200, 0xE0, 0);
    tex0 = func_00101670(0x200, 0xE0, 0x40);
    for (i = 0; i < 8; i++) {
        func_001014D0(b->s[i].d, i * 0x40, 0xE0, tex0, (u64)0x80 << 32, 0x3000D, 0,
                      0x3F80000080808080, 0);
    }
    FlushCache(0);
}

//@ func_001019C0 0x1019C0
static void func_001019C0(void) {
    T100_REG(u64, 0x12000000) = 4;
    func_00125978(0, 1, 2, 1);
    func_00126800(0);
    sceGsSyncPath(0, 0);
    T100_REG(u32, 0x1000A020) = 10;
    T100_REG(u32, 0x1000A010) = (u32)D_0035D600;
    T100_REG(u32, 0x1000A000) = 0x101;
    sceGsSyncPath(0, 0);
    D_0039C3EC = 0;
    D_0039C3E8 = 0;
    func_00100FC0(0);
    func_001017A0();
}

//@ func_00101A50 0x101A50
static void func_00101A50(void) {
    T100Ad buf[32] __attribute__((aligned(16)));
    u64 *p = (u64 *)buf;
    p = t100_ad(p, 0x100000000000800D, 0xE);
    p = t100_ad(p, 1, 0x46);
    p = t100_ad(p, 0x6051273751603727, 0x44);
    p = t100_ad(p, 0, 0x45);
    p = t100_ad(p, 0, 0x49);
    p = t100_ad(p, 1, 0x1A);
    p = t100_ad(p, 0, 0x22);
    p = t100_ad(p, 0x80, 0x3B);
    p = t100_ad(p, 0, 0x4A);
    p = t100_ad(p, 0x60, 0x14);
    p = t100_ad(p, (u64)func_00100FB0() | 0x3A000000, 0x4E);
    p = t100_ad(p, 0, 0x4B);
    p = t100_ad(p, 0x60, 0x15);
    p = t100_ad(p, (u64)func_00100FB0() | 0x3A000000, 0x4F);
    FlushCache(0);
    func_0011B758(D_0039C3E0, buf, (((u32)p - (u32)buf + 15) & ~15) >> 4);
    sceGsSyncPath(0, 0);
}

/* the DMAC handler (channel 1, VIF1): the remainder of timer 0 at the DMA end; ends with
   the sync / ei of an interrupt handler (two volatile asm lines) */
//@ func_00101BF0 0x101BF0
static int func_00101BF0(int ch) {
    D_0039C384 = T100_REG(u32, 0x10000800) % 0x107;
    if (D_0039C384 > D_0039C390 && D_0039C398) {
        D_0039C398(D_0039C384);
    }
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
    return ch;
}

//@ func_00101C60 0x101C60
static void func_00101C60(int flip, int intr) {
    int field;
    if (sceGsSyncPath(1, 0)) {
        if (intr) {
            field = 0;
        } else {
            field = func_00132120();
        }
        func_0011BA00(D_0039C3E4);
        D_0039C3E4->chcr.ASP = 0;
        T100_REG(u32, 0x10003C10) = 1;
        func_00125B18();
        if (field) {
            func_00132170();
        }
        if (D_0039C398) {
            D_0039C398(-1);
        }
    }
    field = D_0039C3F0 ^ 1;
    if (D_0039C3C8 == 0) {
        func_0011B758(D_0039C3E0, &D_0039D900[field], 0x99);
    } else {
        func_0011B758(D_0039C3E0, &D_0039EC20, 0x51);
        if (field > 0) {
            func_00126FB8(&D_0043F130.draw11, 0x800, 0x800, field);
            func_00127220(&D_0043F130.draw12, 0x800, 0x800, field);
        } else {
            func_00126FB8(&D_0043F130.draw01, 0x800, 0x800, field);
            func_00127220(&D_0043F130.draw02, 0x800, 0x800, field);
        }
    }
    D_0043F130.disp[field].pmode.EN1 = 0;
    if (D_0039C3C4) {
        D_0043F130.disp[field].pmode.EN2 = 1;
    } else {
        D_0043F130.disp[field].pmode.EN2 = 0;
    }
    if (intr) {
        iFlushCache(0);
    } else {
        FlushCache(0);
    }
    func_00127590(&D_0043F130, field);
    sceGsSyncPath(0, 0);
    D_0039C3E4->chcr.TTE = 1;
    if (flip) {
        func_0011B6F0(D_0039C3E4, D_0039C3F8[T100_SPR(int, 0x150)]);
        T100_SPR(int, 0x150) ^= 1;
        T100_SPR(u8 *, 0x158) = D_0039C3F8[T100_SPR(int, 0x150)];
        T100_PKTDMA(0x10000005, 0);                 /* DMA cnt, 5 qwords */
        T100_PKT32(0x13000000);                     /* VIF FLUSHA */
        T100_PKT32(0x51000005);                     /* VIF DIRECT 5 */
        T100_PKT64(0x1000000000008004, 0xE);        /* GIF tag: nloop 4, eop, A+D */
        T100_PKT64(0x60, 0x14);                     /* TEX1_1 */
        T100_PKT64(0, 8);                           /* CLAMP_1 */
        T100_PKT64(0, 0x22);                        /* SCANMSK */
        T100_PKT64(0, 0x49);                        /* PABE */
    } else {
        func_0011B6F0(D_0039C3E4, D_0039C3F8[T100_SPR(int, 0x150) ^ 1]);
    }
}

//@ func_00101FF0 0x101FF0
static void func_00101FF0(void) {
    u32 *p = T100_SPR(u32 *, 0x158);
    p[0] = 0x70000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    FlushCache(0);
    T100_SPR(u32 *, 0x158) = p + 4;
}

/* not static (only func_00102260 calls it): as a static callee, func_00102260 keeps its
   lui 0x7000 across the call (95.3%) */
//@ func_00102040 0x102040
void func_00102040(u8 *buf, int size) {
    D_0039C3AC = 0;
    if (buf == 0) {
        D_0039C3F8[0] = D_0039F130;
        D_0039C3F8[1] = D_003EF130;
        D_0039C3F4 = 0x50000;
    } else {
        D_0039C3F8[0] = buf;
        D_0039C3F8[1] = buf + size;
        D_0039C3F4 = size;
    }
    D_0039C3AC = 1;
}

/* the vsync counter (include/types.h calls it "random number [I]") */
//@ func_00102090 0x102090
int func_00102090(void) {
    return D_0039C3A4;
}

//@ func_001020A0 0x1020A0
void func_001020A0(void) {
}

//@ func_001020B0 0x1020B0
void func_001020B0(void) {
    u32 t;
    func_00101FF0();
    t = T100_REG(u32, 0x10000800);
    if (D_0039C394 < t && D_0039C39C) {
        D_0039C39C(t);
    }
    D_0039C3A8 = 0;
    WaitSema(D_0039C3B0);
    D_0039C3A8 = 1;
    func_00101C60(1, 0);
}

//@ func_00102120 0x102120
static int func_00102120(int cause) {
    T100Sema s;
    if (cause == 2) {
        D_0039C3F0 = (T100_REG(u64, 0x12001000) & 0x2000) >> 13;
        if (D_0039C3A8 && D_0039C3AC) {
            func_00101C60(0, 1);
            D_0039C388 = 1;
        } else {
            T100_REG(u32, 0x10000800) = 0;
            D_0039C388 = 0;
        }
        iReferSemaStatus(D_0039C3B0, &s);
        if (s.wait_threads) {
            iSignalSema(D_0039C3B0);
        }
        D_0039C3A4++;
    }
    return 0;
}

//@ func_001021D0 0x1021D0
static void func_001021D0(void) {
    T100Sema s;
    s.max_count = 1;
    s.init_count = 0;
    s.option = 0;
    D_0039C3B0 = CreateSema(&s);
    D_0039C3AC = 1;
    D_0039C3A8 = 0;
    D_0039C3A4 = 0;
    D_0039C38C = func_0010B548(func_00102120, 0);
    func_00128BA8(2);
    if (D_0039BF00 == -1) {
        D_0039BF00 = func_00127D70(1, func_00101BF0, 0);
        func_00128C78(1);
    }
}

//@ func_00102260 0x102260
static void func_00102260(void) {
    D_0039C3C0 = 60.0f;
    D_0039C3BC = 1.0f / 60.0f;
    D_0039C3B8 = 3600.0f;
    D_0039C3F0 = 0;
    D_0039C3B4 = (1.0f / 60.0f) * (1.0f / 60.0f);
    T100_SPR(int, 0x150) = 0;
    func_00102040(0, 0);
    T100_SPR(u8 *, 0x158) = D_0039C3F8[T100_SPR(int, 0x150)];
    D_0039C3A0 = 0;
    D_0039C39C = 0;
    D_0039C398 = 0;
    func_00126800(0);
    func_0010B508();
    func_001021D0();
    T100_REG(u32, 0x10000000) = 0;
    T100_REG(u32, 0x10000010) = 0x83;
    T100_REG(u32, 0x10000800) = 0;
    T100_REG(u32, 0x10000810) = 0x83;
}

//@ func_00102310 0x102310
void func_00102310(int id) {
    func_00133FD0(id);
}

//@ func_00102330 0x102330
int func_00102330(int ticks, void *cb, int *flag) {
    return func_00133DB0(ticks, cb, flag);
}

//@ func_00102350 0x102350
void func_00102350(void) {
    if (D_0039C3A0) {
        D_0039C3A0();
    }
}

//@ func_00102380 0x102380
void func_00102380(void (*cb)(void)) {
    D_0039C3A0 = cb;
}

//@ func_00102390 0x102390
void func_00102390(void (*cb)(u32 t), u32 n) {
    D_0039C39C = cb;
    D_0039C394 = n;
}

//@ func_001023A0 0x1023A0
void func_001023A0(void (*cb)(u32 t), u32 n) {
    D_0039C398 = cb;
    D_0039C390 = n;
}

//@ func_001023B0 0x1023B0
void func_001023B0(void) {
    func_001019C0();
    func_00101A50();
    func_00102260();
}
