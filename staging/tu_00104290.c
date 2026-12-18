/* tu_00104290: written from scratch as a staging file (batch 250). The file map's rows
   tu_00104290, tu_00104560, tu_00104F90 and tu_00105100 (0x104290-0x106300, 5 + 14 + 3 + 35
   = 57 functions) are ONE source file: the callers in the last row keep values in $a3 / $t1
   across their calls of func_001044B0 (first row), which MWCC only does for a static callee
   compiled earlier in the same file (callers of the global func_00105BE0 / func_00105EE0 save
   across them in $s0 instead) - so the object runs at least from 0x1044B0 to 0x106080, and
   the rows between belong to it. Boundary: docs/notes/batch250.md, "Unit boundary:
   tu_00104290".

   The DMA packet library: the packet buffer D_0043FC10 (two halves of 0x18000 bytes, SPR 0x150
   = the half being filled, D_0046FC10 = the bytes used in it; func_00104290 and the inline
   t104_get take memory from it), the ordering table D_0046FC14 (ten layers; t104_link puts a
   REF of a packet at the end of layer k + 1, func_00106300 sends them at the frame start), the
   immediate path through the write pointer SPR 0x158 (t104_ref: a REF tag, FLUSHA, DIRECT),
   the context-2 set-up packets (func_00104320 .. func_001044B0), the texture / CLUT uploads
   of a TIM2 picture (func_00104950 / func_00104BD0 / func_00104E20, sent through the table or
   at once), and the GIF tag / primitive headers of the 2D drawing (func_00105190 ..
   func_00106210).

   Data used (all extern):
     .bss    0x43FC10-0x46FC10  D_0043FC10, the packet buffer (2 x 0x18000)
             0x46FC10-0x46FC18  D_0046FC10 (bytes used), D_0046FC14 (the ordering table) -
                                one struct (as tu_00106300.c's T106Fill)
   No .rodata, .data or .sdata. */

#include "common.h"
#include "macros.h"     /* SPR, SCE_GS_SET_XYZ / RGBAQ */

/* ---- types ---- */

/* a TIM2 picture header (func_001072C0) */
typedef struct {
    u32 total;              /* 0x00 */
    u32 clutsize;           /* 0x04 */
    u32 isize;              /* 0x08 the image's size in bytes (the CLUT follows the image) */
    u16 hdr;                /* 0x0C the header's size (the image follows it) */
    u16 ncol;               /* 0x0E the CLUT's colours */
    u8 fmt;                 /* 0x10 */
    u8 mip;                 /* 0x11 */
    u8 ctype;               /* 0x12 */
    u8 type;                /* 0x13 the image type: 4 = 4 bit, 5 = 8 bit indexed */
    u16 w;                  /* 0x14 */
    u16 h;                  /* 0x16 */
} T104Tim;

/* an upload packet (0x88 of the 0x90 bytes func_001045A0 takes) */
typedef struct {
    u64 tag[2];             /* 0x00 GIF tag: A+D, 4 registers (func_001051B0, EOP cleared) */
    u64 bitbltbuf, r50;     /* 0x10 */
    u64 trxpos, r51;        /* 0x20 */
    u64 trxreg, r52;        /* 0x30 */
    u64 trxdir, r53;        /* 0x40 */
    u64 image[2];           /* 0x50 GIF tag: IMAGE, the data's qwords */
    u64 tag2[2];            /* 0x60 GIF tag: A+D, 1 register (func_00105190) */
    u64 texflush, r3f;      /* 0x70 */
    u32 addr;               /* 0x80 the image data */
    u32 qwc;                /* 0x84 its size in qwords */
} T104Up;

/* a packet linked into a layer of the ordering table */
typedef struct T104Node {
    struct T104Node *next;  /* 0x0 */
    u32 addr;               /* 0x4 the data (bit 0 set: no FLUSHA before it) */
    u32 qwc;                /* 0x8 its size in qwords */
} T104Node;

/* a layer head of the ordering table (ten in a row, 8 bytes each) */
typedef struct T104Ot {
    T104Node *next;         /* 0x0 */
    T104Node *prev;         /* 0x4 the last packet (or the previous head) */
} T104Ot;

/* the packet buffer's state at 0x46FC10 */
typedef struct {
    u32 used;               /* 0x46FC10 the bytes used in the current half */
    T104Ot *ot;             /* 0x46FC14 the ten layer heads */
    u8 pad[8];
} T104Fill;

/* the EOP bit of a GIF tag (byte 1, bit 7) */
typedef struct {
    u8 b0;
    u8 nloop : 7;
    u8 eop : 1;
} T104TagB;

/* ---- data (all extern) ---- */

extern u8 D_0043FC10[2][0x18000];   /* .bss the packet buffer */
extern T104Fill D_0046FC10;         /* .bss used / the ordering table */

/* ---- prototypes ---- */

void *func_001072C0(void *tim);                                 /* tu_00106E30: the TIM2 picture header */
int func_00107240(T104Tim *t);                                  /* tu_00106E30: its GS psm */
int func_00106D50(int psm, int w);                              /* tu_00106C10_gs: buffer width */
u64 func_00107080(int dbp, int psm, int a, int b, int w, int h); /* tu_00106E30: the TEX0 word */
u64 func_00107000(u64 a, u64 b);                                /* tu_00106E30: a's TBP / TBW / PSM / TW / TH, b's CLUT part */

void func_00105190(u64 *p);
void func_001051B0(u64 *p);
void func_00105310(u64 *p, int k);
void func_00105490(u64 *p);

/* ---- inlines ---- */

#define T104_SP SPR(u32 *, 0x158)
#define T104_PKT32(v) (*T104_SP++ = (v))

/* size bytes (rounded up to 16) from the packet buffer; the start of the half when it is full */
static inline void *t104_get(u32 size) {
    u32 used;
    u32 end;
    u8 *p;
    size = (size + 15) & ~15;       /* a statement: func_00104290 aligns twice in place */
    used = D_0046FC10.used;
    end = used + size;
    if (end >= 0x18000) {
        return D_0043FC10[SPR(int, 0x150)];
    }
    p = &D_0043FC10[SPR(int, 0x150)][used];   /* before the store: the original reads SPR 0x150 first */
    D_0046FC10.used = end;
    return p;
}

/* a REF of qwc qwords at addr, at the end of layer k + 1 (9 at most) */
static inline void t104_link(void *addr, int k, u32 qwc) {
    T104Node *n = t104_get(0x10);
    T104Ot *e;
    T104Node *last;
    int j;
    n->next = NULL;
    n->addr = (u32)addr;
    n->qwc = qwc;
    j = (k + 1 > 9) ? 9 : k + 1;    /* `if (j >= 10) j = 9` gives slti into v1, not $at */
    e = &D_0046FC10.ot[j];
    last = e->prev;
    n->next = (T104Node *)e;
    last->next = n;
    e->prev = n;
}

/* a DMA tag through the write pointer (an inline: both words are read before the stores) */
static inline void t104_dma(u32 w0, u32 w1) {
    u32 *p = T104_SP;
    p[0] = w0;
    p[1] = w1;
    T104_SP = p + 2;
}

/* a REF of qwc qwords at addr through the write pointer: tag, FLUSHA, DIRECT */
static inline void t104_ref(u32 addr, u32 qwc) {
    t104_dma(qwc | 0x30000000, addr);
    T104_PKT32(0x13000000);
    T104_PKT32(qwc | 0x51000000);
}

static inline u32 *t104_w4(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}

static inline u64 *t104_ad(u64 *q, u64 d, u64 a) {
    q[0] = d;
    q[1] = a;
    return q + 2;
}

/* ---- functions ---- */

//@ func_00104290 0x104290
void *func_00104290(u32 size) {
    return t104_get((size + 15) & ~15);
}

/* the context-2 defaults: TEXA */
//@ func_00104320 0x104320
u32 *func_00104320(u32 *p) {
    u64 *q;
    p = t104_w4(p, 0x10000002, 0, 0x13000000, 0x51000002);
    q = (u64 *)p;
    q = t104_ad(q, 0x1000000000008001, 0xE);
    q = t104_ad(q, 0x80, 0x3B);
    return (u32 *)q;
}

/* the context-2 set-up: TEXFLUSH, TEXA, TEX1_2, CLAMP_2, ALPHA_2, TEST_2 */
//@ func_00104380 0x104380
u32 *func_00104380(u32 *p) {
    u64 *q;
    p = t104_w4(p, 0x10000007, 0, 0x13000000, 0x51000007);
    q = (u64 *)p;
    q = t104_ad(q, 0x1000000000008006, 0xE);
    q = t104_ad(q, 0, 0x3F);
    q = t104_ad(q, 0x0000008000008001, 0x3B);
    q = t104_ad(q, 0x60, 0x15);
    q = t104_ad(q, 0, 9);
    q = t104_ad(q, 0x0000008000000044, 0x43);
    q = t104_ad(q, 0x5000D, 0x48);
    return (u32 *)q;
}

/* the same as func_00104320 */
//@ func_00104450 0x104450
static u32 *func_00104450(u32 *p) {
    u64 *q;
    p = t104_w4(p, 0x10000002, 0, 0x13000000, 0x51000002);
    q = (u64 *)p;
    q = t104_ad(q, 0x1000000000008001, 0xE);
    q = t104_ad(q, 0x80, 0x3B);
    return (u32 *)q;
}

/* TEXFLUSH, TEXA, TEX1_2, ALPHA_2 */
//@ func_001044B0 0x1044b0
static u32 *func_001044B0(u32 *p) {
    u64 *q;
    p = t104_w4(p, 0x10000005, 0, 0x13000000, 0x51000005);
    q = (u64 *)p;
    q = t104_ad(q, 0x1000000000008004, 0xE);
    q = t104_ad(q, 0, 0x3F);
    q = t104_ad(q, 0x0000008000008001, 0x3B);
    q = t104_ad(q, 0x60, 0x15);
    q = t104_ad(q, 0x0000008000000044, 0x43);
    return (u32 *)q;
}

/* an upload packet's fixed words */
//@ func_00104560 0x104560
void func_00104560(T104Up *p) {
    u64 *t;                         /* a local: `p += 12` folds 0x60 into the stores */
    func_001051B0(p->tag);
    t = p->tag2;
    func_00105190(t);
    t[2] = 0;
    t[3] = 0x3F;
}

//@ func_001045A0 0x1045a0
static T104Up *func_001045A0(void) {
    T104Up *p = t104_get(0x90);
    func_00104560(p);
    return p;
}

/* an upload of size bytes at img to dbp / dbw / dpsm, at x, y, w x h */
//@ func_00104640 0x104640
void func_00104640(T104Up *p, void *img, u32 size, int dbp, int dpsm, int dbw, int x, int y, int w, int h) {
    p->tag[0] = 0x1000000000000004;
    p->bitbltbuf = (u64)dbp << 32 | (u64)dbw << 48 | (u64)dpsm << 56;
    p->r50 = 0x50;
    p->trxpos = (u64)x << 32 | (u64)y << 48;
    p->r51 = 0x51;
    p->trxreg = (u64)w | (u64)h << 32;
    p->r52 = 0x52;
    p->trxdir = 0;
    p->r53 = 0x53;
    p->image[0] = (u64)(size >> 4) | 0x0800000000008000;
    p->image[1] = 0;
    p->addr = (u32)img;
    p->qwc = ((size + 15) & ~15) >> 4;
}

/* t104_link with the layer already plus one (func_00104720 keeps k + 1 for both links) */
static inline void t104_link1(u32 addr, int k1, u32 qwc) {
    T104Node *n = t104_get(0x10);
    T104Ot *e;
    T104Node *last;
    int j;
    n->next = NULL;
    n->addr = addr;
    n->qwc = qwc;
    j = (k1 > 9) ? 9 : k1;
    e = &D_0046FC10.ot[j];
    last = e->prev;
    n->next = (T104Node *)e;
    last->next = n;
    e->prev = n;
}

/* send an upload packet through the ordering table: the header, the image (REF), the flush */
//@ func_00104720 0x104720
void func_00104720(T104Up *p, int k) {
    T104Node *n;
    T104Ot *e;
    T104Node *last;
    int j;
    int k1;
    n = t104_get(0x10);
    n->next = NULL;
    n->addr = (u32)p;
    n->qwc = 6;
    k1 = k + 1;                     /* written out: two t104_link calls recompute k + 1 */
    j = (k1 > 9) ? 9 : k1;
    e = &D_0046FC10.ot[j];
    last = e->prev;
    n->next = (T104Node *)e;
    last->next = n;
    e->prev = n;
    t104_link1(p->addr | 1, k1, p->qwc);
    func_00105310(p->tag2, k);
}

/* send an upload packet at once */
//@ func_001048A0 0x1048a0
void func_001048A0(T104Up *p) {
    t104_dma(0x30000006, (u32)p);
    T104_PKT32(0x13000000);
    T104_PKT32(0x51000006);
    t104_dma(p->qwc | 0x30000000, p->addr);
    T104_PKT32(0);
    T104_PKT32(p->qwc | 0x51000000);
    func_00105490(p->tag2);
}

/* a TIM2 picture's image to dbp (tw = the width for the buffer width), at x, y */
//@ func_00104950 0x104950
static u64 func_00104950(T104Up *p, void *tim, int dbp, int tw, int x, int y) {
    T104Tim *t = func_001072C0(tim);
    int w = t->w;
    int h = t->h;
    int psm = func_00107240(t);
    int bw = func_00106D50(psm, tw);
    u8 *img = (u8 *)t + t->hdr;
    int size;
    switch (t->type) {             /* case 4 first: the blocks come out 4, 5, default */
    case 4:
        size = w * h / 2;
        break;
    case 5:
        size = w * h;
        break;
    default:
        size = w * h * -4;          /* the asm has negu, sll 2 */
        break;
    }
    func_00104560(p);
    func_00104640(p, img, size, dbp, psm, bw, x, y, w, h);
    return func_00107080(dbp, psm, -1, -1, w, h);
}

//@ func_00104AA0 0x104aa0
static u64 func_00104AA0(T104Up *p, void *tim, int dbp) {
    T104Tim *t = func_001072C0(tim);
    return func_00104950(p, tim, dbp, t->w, 0, 0);
}

/* upload a TIM2 image through the ordering table (layer k); its TEX0 */
//@ func_00104B00 0x104b00
u64 func_00104B00(void *tim, int dbp, int k) {
    u64 r;
    T104Up *p;
    p = func_001045A0();
    r = func_00104AA0(p, tim, dbp);
    func_00104720(p, k);
    return r;
}

/* the same, sent at once */
//@ func_00104B70 0x104b70
u64 func_00104B70(void *tim, int dbp) {
    u64 r;
    T104Up *p;
    p = func_001045A0();
    r = func_00104AA0(p, tim, dbp);
    func_001048A0(p);
    return r;
}

/* CLUT i of a TIM2 picture to cbp; its TEX0 CLUT part */
//@ func_00104BD0 0x104bd0
static u64 func_00104BD0(T104Up *p, void *tim, int i, int cbp) {
    T104Tim *t = func_001072C0(tim);
    u8 *clut = (u8 *)t + t->hdr + t->isize;
    int size, w, h;
    switch (t->type) {
    case 4:
        w = 8;
        h = 2;
        break;
    case 5:
        w = 16;
        h = 16;
        break;
    }
    size = w * h * 4;
    func_00104560(p);
    func_00104640(p, clut + i * size, size, cbp, 0, size / 64, 0, 0, w, h);
    return (u64)cbp << 37 | 0x2000000000000000;
}

//@ func_00104CE0 0x104ce0
u64 func_00104CE0(void *tim, int cbp, int k) {
    u64 r;
    T104Up *p;
    p = func_001045A0();
    r = func_00104BD0(p, tim, 0, cbp);
    func_00104720(p, k);
    return r;
}

//@ func_00104D50 0x104d50
u64 func_00104D50(void *tim, int cbp) {
    u64 r;
    T104Up *p;
    p = func_001045A0();
    r = func_00104BD0(p, tim, 0, cbp);
    func_001048A0(p);
    return r;
}

//@ func_00104DB0 0x104db0
u64 func_00104DB0(void *tim, int i, int cbp) {
    u64 r;
    T104Up *p;
    p = func_001045A0();
    r = func_00104BD0(p, tim, i, cbp);
    func_001048A0(p);
    return r;
}

/* every CLUT of a TIM2 picture from cbp on, through the ordering table */
//@ func_00104E20 0x104e20
u64 func_00104E20(void *tim, int cbp, int k) {
    T104Tim *t = func_001072C0(tim);
    int i, h, size, c, w;           /* this order gives the original's registers */
    u8 *clut;
    int step, n;
    T104Up *p;
    clut = (u8 *)t + t->hdr + t->isize;
    switch (t->type) {
    case 4:
        w = 8;
        h = 2;
        step = 1;
        break;
    case 5:
        w = 16;
        h = 16;
        step = 4;
        break;
    }
    size = w * h * 4;
    n = t->ncol / (w * h);
    c = cbp;
    for (i = 0; i < n; i++) {
        p = func_001045A0();
        func_00104640(p, clut, size, c, 0, size / 64, 0, 0, w, h);
        func_00104720(p, k);
        c += step;
        clut += size;
    }
    return (u64)cbp << 37 | 0x2000000000000000;
}

/* upload a TIM2 picture (image and CLUTs) through the ordering table; its TEX0 */
//@ func_00104F90 0x104f90
u64 func_00104F90(void *tim, int dbp, int cbp, int k) {
    return func_00107000(func_00104B00(tim, dbp, k), func_00104E20(tim, cbp, k));
}

/* the same, sent at once (the first CLUT) */
//@ func_00104FF0 0x104ff0
u64 func_00104FF0(void *tim, int dbp, int cbp) {
    return func_00107000(func_00104B70(tim, dbp), func_00104D50(tim, cbp));
}

/* a packet of size bytes into layer k */
//@ func_00105040 0x105040
void func_00105040(void *p, u32 size, int k) {
    t104_link(p, k, (size + 15) >> 4);
}

/* a packet of size bytes at once, between the context-2 set-up and its defaults */
static inline void t104_send(void *p, u32 size) {
    T104_SP = func_001044B0(T104_SP);
    t104_ref((u32)p, (size + 15) >> 4);
    T104_SP = func_00104450(T104_SP);
}

//@ func_00105100 0x105100
static void func_00105100(void *p, u32 size) {
    t104_send(p, size);
}

/* GIF tag: A+D, 1 register */
//@ func_00105190 0x105190
void func_00105190(u64 *p) {
    p[0] = 0x1000000000008001;
    p[1] = 0xE;
}

/* GIF tag: A+D, 4 registers */
//@ func_001051B0 0x1051b0
void func_001051B0(u64 *p) {
    p[0] = 0x1000000000008004;
    p[1] = 0xE;
}

//@ func_001051D0 0x1051d0
u64 *func_001051D0(void) {
    u64 *p = t104_get(0x20);
    func_00105190(p);
    return p;
}

//@ func_00105270 0x105270
u64 *func_00105270(void) {
    u64 *p = t104_get(0x50);
    func_001051B0(p);
    return p;
}

//@ func_00105310 0x105310
void func_00105310(u64 *p, int k) {
    t104_link(p, k, 2);
}

//@ func_001053D0 0x1053d0
void func_001053D0(u64 *p, int k) {
    t104_link(p, k, 5);
}

//@ func_00105490 0x105490
void func_00105490(u64 *p) {
    t104_ref((u32)p, 2);
}

/* GIF tag: a sprite (PRIM, RGBAQ, XYZ3, XYZ2) */
//@ func_001054E0 0x1054e0
void func_001054E0(u64 *p) {
    p[0] = 0x4400000000008001;
    p[1] = 0x5D10;
    p[2] = 0x246;
}

//@ func_00105510 0x105510
u64 *func_00105510(void) {
    u64 *p = t104_get(0x30);
    func_001054E0(p);
    return p;
}

//@ func_001055B0 0x1055b0
void func_001055B0(u64 *p, int k) {
    t104_link(p, k, 3);
}

//@ func_00105670 0x105670
void func_00105670(u64 *p) {
    t104_send(p, 0x30);
}

/* GIF tag: an untextured strip of 4 vertices */
//@ func_001056F0 0x1056f0
void func_001056F0(u64 *p) {
    p[0] = 0xA400000000008001;
    p[1] = 0xF5151D1D10;
    p[2] = 0x24C;
}

//@ func_00105730 0x105730
u64 *func_00105730(void) {
    u64 *p = t104_get(0x60);
    func_001056F0(p);
    return p;
}

//@ func_001057D0 0x1057d0
void func_001057D0(void *p, int k) {
    t104_link(p, k, 6);
}

//@ func_00105890 0x105890
void func_00105890(void *p) {
    t104_send(p, 0x60);
}

/* GIF tag: a textured sprite (a = 0: UV, 1: ST) */
//@ func_00105910 0x105910
void func_00105910(u64 *p, u64 tex, int a) {
    u64 prim, regs;
    switch (a) {
    case 0:
        regs = 0xF53D3170;
        prim = 0x356;
        break;
    case 1:
        regs = 0xF52D2170;
        prim = 0x256;
        break;
    }
    p[0] = 0x8400000000008001;
    p[1] = regs;
    p[2] = prim;
    p[3] = tex;
}

//@ func_00105980 0x105980
u64 *func_00105980(u64 tex, int a) {
    u64 *p = t104_get(0x50);
    func_00105910(p, tex, a);
    return p;
}

//@ func_00105A20 0x105a20
void func_00105A20(u64 *p, int k) {
    t104_link(p, k, 5);
}

//@ func_00105AE0 0x105ae0
void func_00105AE0(u64 *p) {
    t104_send(p, 0x50);
}

/* GIF tag: a textured strip (a = 0: UV, 1: ST) */
//@ func_00105B60 0x105b60
void func_00105B60(u64 *p, u64 tex, int a) {
    u64 prim, regs;
    switch (a) {
    case 0:
        regs = 0xF5353D3D3170;
        prim = 0x354;
        break;
    case 1:
        regs = 0xF5252D2D2170;
        prim = 0x254;
        break;
    }
    p[0] = 0xC400000000008001;
    p[1] = regs;
    p[2] = prim;
    p[3] = tex;
}

/* GIF tag: a textured fan (a = 0: UV, 1: ST) */
//@ func_00105BE0 0x105be0
void func_00105BE0(u64 *p, u64 tex, int a) {
    u64 prim, regs;
    switch (a) {
    case 0:
        regs = 0x531531D31D3170;
        prim = 0x35C;
        break;
    case 1:
        regs = 0x521521D21D2170;
        prim = 0x25C;
        break;
    }
    p[0] = 0xE400000000008001;
    p[1] = regs;
    p[2] = prim;
    p[3] = tex;
}

//@ func_00105C70 0x105c70
u64 *func_00105C70(u64 tex, int a) {
    u64 *p = t104_get(0x80);
    func_00105BE0(p, tex, a);
    return p;
}

//@ func_00105D10 0x105d10
void func_00105D10(u64 *p, int k) {
    t104_link(p, k, 8);
}

//@ func_00105DD0 0x105dd0
void func_00105DD0(u64 *p) {
    t104_send(p, 0x80);
}

//@ func_00105E50 0x105e50
void func_00105E50(u64 *p) {
    p[0] = 0xE400000000008001;
    p[1] = 0xF5555555551510;
    p[2] = 0x24D;
}

//@ func_00105E90 0x105e90
void func_00105E90(u64 *p, u64 tex) {
    p[0] = 0x0400000000008001;
    p[1] = 0xF52525252D2D2170;
    p[2] = 0x255;
    p[3] = tex;
}

//@ func_00105EE0 0x105ee0
void func_00105EE0(u64 *p) {
    p[0] = 0x0400000000008001;
    p[1] = 0xF5151515151D1D10;
    p[2] = 0x24D;
}

//@ func_00105F20 0x105f20
u64 *func_00105F20(void) {
    u64 *p = t104_get(0x90);
    func_00105EE0(p);
    return p;
}

//@ func_00105FC0 0x105fc0
void func_00105FC0(void *p, int k) {
    t104_link(p, k, 9);
}

//@ func_00106080 0x106080
void func_00106080(void *p) {
    t104_send(p, 0x90);
}

/* a full-screen sprite between two A+D packets (filled by func_00106210) */
//@ func_00106100 0x106100
static void func_00106100(u64 *p) {
    func_00105190(p);
    ((T104TagB *)p)->eop = 0;
    func_001054E0(p + 4);
    ((T104TagB *)(p + 4))->eop = 0;
    func_00105190(p + 10);
}

//@ func_00106170 0x106170
u64 *func_00106170(void) {
    u64 *p = t104_get(0x70);
    func_00106100(p);
    return p;
}

/* the full-screen sprite at depth z: TEST_2 on, grey 0x80, TEST_2 back */
//@ func_00106210 0x106210
void func_00106210(u64 *p, int z) {
    u64 *q;
    p[2] = 0x32001;
    p[3] = 0x48;
    q = p + 4;
    q[4] = SCE_GS_SET_XYZ(0x7000, -0xE00 / SPR(int, 0x154) + 0x8000, z);
    q[5] = SCE_GS_SET_XYZ(0x9000, 0xE00 / SPR(int, 0x154) + 0x8000, z);
    q[3] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[12] = 0x5000D;
    p[13] = 0x48;
}

//@ func_001062E0 0x1062e0
void func_001062E0(u64 *p) {
    func_00105100(p, 0x70);
}
