/* tu_0017B170: written from scratch as a staging file (batch 276), promoted in batch 267 (all 6
   functions C since batch 313, all global). The file map's row
   tu_0017B170_gs_dma (0x17B170-0x17BFE0, 6 functions), between MotionManager.c and
   tu_0017BFE0. Boundary: docs/notes/batch276.md, "Unit boundary: tu_0017B170".

   The streamed movie / tune player: func_0017BD10 (types.h `int func_0017BD10(int)`, called by
   StateInitialize.c, StateDemo.c, StatePostBattle.c, StateTreasures.c, tu_0017C2F0) marks the
   entry id seen (D_004E187F), takes over the frame (its own packet buffer half at SPR 0x150 /
   D_0039C4DC, the font's draw callback set to func_0017B170 and its alignment to 5), starts
   MovieTelop's subtitles, then plays LINKDATA.CNS entry id through tu_00114ED0's stream
   player func_001171B0 with two callbacks: func_0017BB80 (per frame: subtitles, the packet
   end tag, DMA send, flip) and func_0017BC60 (start pressed: skip, when allowed), and gives
   the frame back. func_0017BA50 / 0x17BB20 write the GS set-up packets, func_0017B170 is
   the font glyph callback.

   Data of this unit: .sbss D_0039C4CC (skippable), D_0039C4D8 (the packet write pointer),
   D_0039C4DC (the buffer half) - extern (.sbss from C is not solved). */

#include "common.h"
#include "types.h"          /* func_0017BD10 */
#include "macros.h"         /* SPR */
#include "linkdata.h"       /* FileState D_0043F460, LinkEntry, func_00102650 */
#include "tu_0017BFE0.h"    /* func_0017C020, func_0017C150 */
#include "tu_00143B80.h"    /* func_00144210, func_00144270 */
#include "tu_00104290.h"    /* T104Fill D_0046FC10 */
#include "tu_00114ED0.h"    /* func_00115160 (int: the caller does not mask it), func_001151E0, func_001171B0, func_00117340 */

/* ---- types ---- */

/* libdma's channel: the CHCR bits (tu_00106300.c's T106Chcr) */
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
} T17BChcr;

typedef struct {
    T17BChcr chcr;
} T17BDmaChan;

/* font.c's FontRec / FontCtx / FontState, the parts the callback reads (tu_001B5390.c's
   T1B5FRec / T1B5FCtx / T1B5FSt) */
typedef struct {
    u64 tex;            /* 0x00 texture handle */
    u64 clut;           /* 0x08 second handle (-1 = none) */
    void *f10;          /* 0x10 non-NULL: 2-byte codes (glyph = code | 0x80000000) */
    u32 n;              /* 0x14 */
    u8 *wtab;           /* 0x18 */
    u16 tw;             /* 0x1C */
    u16 th;             /* 0x1E */
    u16 gw;             /* 0x20 */
    u16 f22;            /* 0x22 */
    u16 cw;             /* 0x24 */
    u16 ch;             /* 0x26 */
    u16 cols;           /* 0x28 */
    u16 rows;           /* 0x2A */
    int f2C;
} T17BFRec;             /* 0x30 */
typedef struct {
    u8 r, g, b, a;
} T17BRgba;
typedef struct {
    int *f00;           /* 0x00 the caller's argument: [0] != 0 = with an outline */
    T17BFRec *rec;      /* 0x04 */
    u32 code;           /* 0x08 */
    int x;              /* 0x0C */
    int y;              /* 0x10 */
    int w;              /* 0x14 */
    int h;              /* 0x18 */
    int pri;            /* 0x1C */
    T17BRgba col[4];    /* 0x20 */
    int n;              /* 0x30 */
} T17BFCtx;             /* 0x34 */
typedef struct {
    void *cb;           /* 0x00 */
    int col[4];         /* 0x04 */
    int col2;           /* 0x14 */
    int mode;           /* 0x18 */
    int f1C;            /* 0x1C depth */
} T17BFSt;

/* ---- data (all extern) ---- */

extern int D_0039C4CC;              /* .sbss: 1 = the stream may be skipped with start */
extern u32 *D_0039C4D8;             /* .sbss: the packet write pointer */
extern int D_0039C4DC;              /* .sbss: the packet buffer half */
extern T17BDmaChan *D_0039C3E4;     /* .sbss the VIF1 channel (tu_00100DE0) */
extern volatile int D_0039C3AC;     /* .sbss tu_00100DE0: the packet buffers are set */
extern int D_0039C3C8;              /* .sbss the screen mode (tu_00100DE0) */
extern u8 D_004E187F[];             /* bit array, one bit per entry id */
extern void *D_0047C0A0[];          /* .bss font.c's FontState.cb */
extern int D_0047C0B8[];            /* .bss font.c: text alignment */

/* ---- functions of other units ---- */

void FlushCache(int op);
int sceGsSyncPath(int mode, u16 timeout);
void func_0011B6F0(T17BDmaChan *d, void *tag);                 /* sceDmaSend */
void func_001014A0(int on);                                     /* tu_00100DE0.c */
u8 *func_001014B0(int k);                                       /* tu_00100DE0.c */
void func_00101440(int mode);                                   /* tu_00100DE0.c */
void func_001020B0(void);                                       /* tu_00100DE0.c: wait for the vsync */
void func_001038F0(void);                                       /* tu_00103060: the pads' frame update */
void func_00106530(void);                                       /* tu_00106300.c */
void func_00106C10(void);                                       /* tu_00106300.c */
void func_001F0BA0(int n);                                      /* MovieTelop.c: the subtitles of movie n */
void func_001F0C80(void);                                       /* MovieTelop.c */
void func_001F0D00(u32 a0);                                     /* MovieTelop.c: per frame */
void func_00244890(int id, int a1, int a2, int a3, int a4);     /* SeManager.c: a sound */

/* ---- this unit ---- */

void func_0017B170(T17BFCtx *c, void *s);

/* writes one A+D qword (value, register) and returns the pointer past it (tu_00100DE0.c's
   t100_ad) */
static inline u64 *t17b_ad(u64 *p, u64 v, u64 r) {
    p += 2;
    p[-2] = v;
    p[-1] = r;
    return p;
}

/* the font callbacks' glyph: texture handle of code in rec (tu_001B5390.c's t1b5_gtex) */
static inline u64 t17b_gtex(T17BFRec *rec, u32 code, u32 n) {
    if (code & 0x80000000) {
        if ((code & 0x7FFFFFFF) < 0x191) {
            return rec->tex;
        }
    } else if (rec->clut == -1) {
        return rec->tex;
    } else if (code < n) {
        return rec->tex;
    }
    return rec->clut;
}
/* ... and its u / v (tu_001B5390.c's T1B5_GLYPH_UV) */
#define T17B_GLYPH_UV(rec, code, u, v)                                  \
    if ((code) & 0x80000000) {                                          \
        u16 *g = (u16 *)((u8 *)(rec)->f10 + ((code) & 0x7FFFFFFF) * 4); \
        u = g[0];                                                       \
        v = g[1];                                                       \
    } else if ((rec)->clut == -1) {                                     \
        u = (rec)->gw * ((code) % (rec)->cols);                         \
        v = (rec)->f22 * ((code) / (rec)->cols);                        \
    } else {                                                            \
        u32 k = (code) % ((rec)->cols * (rec)->rows);                   \
        u = (rec)->gw * (k % (rec)->cols);                              \
        v = (rec)->f22 * (k / (rec)->cols);                             \
    }

/* size bytes from the packet buffer half D_0039C4DC (include/tu_00104290.h's t104_get with
   this unit's half); the start of the half when it is full */
static inline void *t17b_get(u32 size) {
    u32 used;
    u32 end;
    int h = D_0039C4DC;
    used = D_0046FC10.used;
    end = used + size;
    if (end >= 0x18000) {
        return D_0043FC10[h];
    }
    D_0046FC10.used = end;
    return &D_0043FC10[h][used];
}
/* the font's draw callback while a stream plays (func_0017BD10): the glyph as a textured strip
   of four vertices (GIF tag REGLIST: PRIM, TEX0, 4 x RGBAQ / UV / XYZ2) in a packet of its own,
   sent through a REF tag of the stream's DMA chain D_0039C4D8; with *c->f00 first four copies
   in col[1], two pixels out on each diagonal (the outline) */
//@ func_0017B170 0x17b170
//@ func_0017B170 0x17b170
void func_0017B170(T17BFCtx *c, void *s)
{
    u64 *p;
    u32 *q;
    int o;
    u32 code;
    T17BFRec *rec;
    u32 u;
    u32 v;
    int k;
    int x;
    int y;
    u32 n;
    u64 tex;
    T17BFSt *fs = (T17BFSt *)D_0047C0A0;

    if (c->f00 == NULL) {
        return;
    }
    o = *c->f00;
    code = c->code;
    rec = c->rec;
    T17B_GLYPH_UV(rec, code, u, v)
    n = rec->cols * rec->rows;
    tex = t17b_gtex(rec, code, n);
    if (o) {
        for (k = 0; k < 4; k++) {
            x = c->x - 2 + (k % 2) * 4;
            y = c->y - 2 + (k / 2) * 4;
            p = t17b_get(0x80);
            p[0] = 0xE400000000008001;
            p[1] = 0x0053153153153160;
            p[2] = 0x15C;
            p[3] = tex;
            p[4] = SCE_GS_SET_RGBAQ(c->col[1].r, c->col[1].g, c->col[1].b, c->col[1].a, 0x3F800000);
            p[7] = SCE_GS_SET_RGBAQ(c->col[1].r, c->col[1].g, c->col[1].b, c->col[1].a, 0x3F800000);
            p[10] = SCE_GS_SET_RGBAQ(c->col[1].r, c->col[1].g, c->col[1].b, c->col[1].a, 0x3F800000);
            p[13] = SCE_GS_SET_RGBAQ(c->col[1].r, c->col[1].g, c->col[1].b, c->col[1].a, 0x3F800000);
            p[5] = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
            p[8] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, (v << 4) | 8);
            p[11] = SCE_GS_SET_UV((u << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
            p[14] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
            p[6] = SCE_GS_SET_XYZ((x << 4) + 0x6C00, (y << 4) + 0x7200, fs->f1C);
            p[9] = SCE_GS_SET_XYZ(((int)(x + (u32)c->w) << 4) + 0x6C00, (y << 4) + 0x7200, fs->f1C);
            q = D_0039C4D8;
            p[12] = SCE_GS_SET_XYZ((x << 4) + 0x6C00, ((int)(y + (u32)c->h) << 4) + 0x7200, fs->f1C);
            p[15] = SCE_GS_SET_XYZ(((int)(x + (u32)c->w) << 4) + 0x6C00, ((int)(y + (u32)c->h) << 4) + 0x7200, fs->f1C);
            q[0] = 0x30000008;
            q[1] = (u32)p;
            D_0039C4D8 = q + 2;
            *D_0039C4D8 = 0x13000000;
            D_0039C4D8++;
            *D_0039C4D8 = 0x51000008;
            D_0039C4D8++;
        }
    }
    p = t17b_get(0x80);
    p[0] = 0xE400000000008001;
    p[1] = 0x0053153153153160;
    p[2] = 0x15C;
    p[3] = tex;
    p[4] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[10] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[13] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[5] = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
    p[8] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, (v << 4) | 8);
    p[11] = SCE_GS_SET_UV((u << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
    p[14] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
    p[6] = SCE_GS_SET_XYZ((c->x << 4) + 0x6C00, (c->y << 4) + 0x7200, fs->f1C);
    p[9] = SCE_GS_SET_XYZ(((c->x + c->w) << 4) + 0x6C00, (c->y << 4) + 0x7200, fs->f1C);
    p[12] = SCE_GS_SET_XYZ((c->x << 4) + 0x6C00, ((c->y + c->h) << 4) + 0x7200, fs->f1C);
    p[15] = SCE_GS_SET_XYZ(((c->x + c->w) << 4) + 0x6C00, ((c->y + c->h) << 4) + 0x7200, fs->f1C);
    q = D_0039C4D8;
    q[0] = 0x30000008;
    q[1] = (u32)p;
    D_0039C4D8 = q + 2;
    *D_0039C4D8 = 0x13000000;
    D_0039C4D8++;
    *D_0039C4D8 = 0x51000008;
    D_0039C4D8++;
}

/* the movie frame's GS set-up: TEXFLUSH, TEXA, TEX1_1, CLAMP_1, ALPHA_1, TEST_1 */
//@ func_0017BA50 0x17BA50
u32 *func_0017BA50(u32 *p)
{
    u64 *q;

    p[0] = 0x10000007;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x51000007;
    q = (u64 *)(p + 4);
    q = t17b_ad(q, 0x1000000000008006, 0xE);
    q = t17b_ad(q, 0, 0x3F);
    q = t17b_ad(q, 0x0000008000008001, 0x3B);
    q = t17b_ad(q, 0x60, 0x14);
    q = t17b_ad(q, 0, 8);
    q = t17b_ad(q, 0x0000008000000044, 0x42);
    q = t17b_ad(q, 0x4000D, 0x47);
    return (u32 *)q;
}

/* TEXA back to 0x80 */
//@ func_0017BB20 0x17BB20
u32 *func_0017BB20(u32 *p)
{
    u64 *q;

    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x51000002;
    q = (u64 *)(p + 4);
    q = t17b_ad(q, 0x1000000000008001, 0xE);
    q = t17b_ad(q, 0x80, 0x3B);
    return (u32 *)q;
}

/* the stream's frame callback: subtitles, close the packet and send it, flip the halves */
//@ func_0017BB80 0x17BB80
void func_0017BB80(u32 n)
{
    u32 *p;

    if (n > 0x1E) {
        D_0039C4CC = 1;
    }
    func_001F0D00(n);
    p = func_0017BB20(D_0039C4D8);
    p[0] = 0x70000000;
    p[1] = 0;
    D_0039C4D8 = p + 2;
    *D_0039C4D8 = 0;
    D_0039C4D8++;
    *D_0039C4D8 = 0;
    D_0039C4D8++;
    FlushCache(0);
    sceGsSyncPath(0, 0);
    D_0039C3E4->chcr.TTE = 1;
    func_0011B6F0(D_0039C3E4, func_001014B0(D_0039C4DC));
    D_0046FC10.used = 0;
    D_0039C4DC ^= 1;
    D_0039C4D8 = (u32 *)func_001014B0(D_0039C4DC);
    D_0039C4D8 = func_0017BA50(D_0039C4D8);
}

/* the stream's skip test: start pressed while skippable */
//@ func_0017BC60 0x17BC60
int func_0017BC60(void)
{
    if (D_0039C4CC && (pad_trig() & 0x800)) {
        func_00244890(5, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001151E0();
        return 1;
    }
    return 0;
}

/* play LINKDATA.CNS entry id as a stream (a movie / tune with subtitles); returns the stream
   player's result */
//@ func_0017BD10 0x17bd10
int func_0017BD10(int id)
{
    void (*frame)(int);
    int (*skip)(void);
    int k;
    int save;
    int q[2];
    int r;

    func_0017C150();
    if (id == 0x49 || id == 0x4A || id == 0x4A || id == 0x4D) {
        D_0039C4CC = 1;
    } else {
        D_0039C4CC = 0;
    }
    D_004E187F[id >> 3] |= (u8)(1 << (id % 8));
    func_001014A0(0);
    D_0039C3AC = 0;
    func_00101440(0);
    func_001020B0();
    func_001020B0();
    func_00106530();
    D_0039C4DC = SPR(int, 0x150);
    D_0039C4D8 = (u32 *)func_001014B0(D_0039C4DC);
    D_0039C4D8 = func_0017BA50(D_0039C4D8);
    D_0047C0A0[0] = (void *)func_0017B170;
    save = D_0047C0B8[0];
    D_0047C0B8[0] = 5;
    func_001F0BA0(id);
    func_00144270();
    while (func_0017C020()) {
        func_00106C10();
    }
    func_00117340();
    frame = (void (*)(int))func_0017BB80;
    if (id == 0x48) {
        skip = NULL;
    } else {
        skip = func_0017BC60;
    }
    switch (id) {
    case 0x48:
    case 0x4A:
    case 0x4D:
        k = 0;
        break;
    default:
        k = func_00115160() == 3;
        break;
    }
    q[0] = D_0043F460.hdr[2].buf ? D_0043F460.hdr[2].table[id].sector : 0;
    q[1] = func_00102650(2, id);
    r = func_001171B0(D_0043F460.lsn[2], 0, q, k, skip, frame);
    sceGsSyncPath(0, 0);
    D_0047C0B8[0] = save;
    SPR(int, 0x150) = D_0039C4DC;
    SPR(u32 *, 0x158) = (u32 *)func_001014B0(SPR(int, 0x150));
    SPR(u32 *, 0x158) = func_0017BA50(SPR(u32 *, 0x158));
    func_00106530();
    func_00101440(D_0039C3C8);
    func_001020B0();
    func_001020B0();
    func_001F0C80();
    func_00144210();
    func_001020B0();
    func_001038F0();
    D_0039C3AC = 1;
    func_001014A0(1);
    return r;
}
