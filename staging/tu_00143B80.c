/* tu_00143B80: written from scratch as a staging file (batch 256). The file map's row
   tu_00143B80 (0x143B80-0x144340, 14 functions), the unit before font.c. Boundary:
   docs/notes/batch256.md, "Unit boundary: tu_00143B80".

   The IPU picture player ("animated textures"): a picture file is a header (width,
   height, number of frames) and a table of IPU-compressed frames. func_00144060 sets up a
   player object (two output buffers of 16 x 16 RGBA32 macroblocks and two sets of GS
   upload packets, one per macroblock), func_00143ED0 / func_00143F80 queue a frame for
   decoding and draw the packets of the current buffer, func_00144020 frees the buffers.
   The decoder: func_00143CC0 resets the IPU (func_001442B0), starts the toIPU DMA with the
   frame data (func_00143C50), reads the picture's flag byte (func_00143B80, FDEC), starts
   IDEC and the fromIPU DMA into the output buffer (func_00143BF0); the DMA end handler
   func_00143D60 takes the next queued frame (func_00143DF0 queues). func_00144210 /
   func_00144270: init / exit (called by tu_00106300's engine init / exit), func_00143EA0:
   wait until the queue is empty (its four nops are MWCC's short-loop padding: an empty
   while loop).

   Data used:
     .bss 0x47C080-0x47C0A0 (the file map's tu_00143B80 .bss row): the decoder state
          D_0047C080 (T143Dec: the queue, current entry, count, DMA handler id, IPU bit
          pointer; splat's labels D_0047C090 .. D_0047C09C are its members) - extern
   The libipu / libkernl callees (gcc library code, asm) are declared with guessed SDK names
   in comments. */

#include "common.h"
#include "linkdata.h"      /* func_00102D80 (alloc), func_00102E90 (free) */

/* ---- types ---- */

/* one frame of a picture file */
typedef struct {
    u32 off;                /* 0x0 from the start of the file */
    u32 size;               /* 0x4 bytes of IPU data */
} T143Ent;

/* a picture file (the callers' ImAnimHdr / PsAnimHdr) */
typedef struct {
    u8 pad0[8];
    u16 w;                  /* 0x08 width in pixels */
    u16 h;                  /* 0x0A height */
    u32 n;                  /* 0x0C number of frames */
    T143Ent tbl[1];         /* 0x10 */
} T143Hdr;

/* the player object (0x24; the callers' ImAnim / PsAnim) */
typedef struct {
    u8 *data;               /* 0x00 the queued frame's IPU data */
    u32 size;               /* 0x04 its size */
    T143Hdr *hdr;           /* 0x08 the picture file */
    int n;                  /* 0x0C macroblocks per frame (w / 16 * h / 16) */
    int vram;               /* 0x10 GS buffer base of the upload */
    u8 *pk[2];              /* 0x14 upload packets (0x90 per macroblock), per buffer */
    u8 *buf[2];             /* 0x1C decoded RGBA32 macroblocks (0x400 each), per buffer */
} T143Anim;

#define T143_REG(a) (*(volatile u32 *)(a))
#define T143_SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))

/* ---- data (extern) ---- */

/* the decoder state (0x47C080-0x47C0A0): one struct with volatile cur / cnt members -
   separate volatile externs gave the wrong load order in func_00143D60 (77.8%) and moved the
   count's reload above the queue store in func_00143DF0 */
typedef struct {
    T143Anim *q[4];         /* 0x00 D_0047C080 the decode queue */
    volatile int cur;       /* 0x10 D_0047C090 the entry being decoded, -1 = idle */
    volatile int cnt;       /* 0x14 D_0047C094 entries queued behind it */
    int id;                 /* 0x18 D_0047C098 the DMA handler id */
    int bp;                 /* 0x1C D_0047C09C the IPU bit pointer (FB of the next command) */
} T143Dec;

extern T143Dec D_0047C080;              /* .bss */

/* ---- prototypes ---- */

/* libkernl / libipu (gcc library code) */
int func_00132120(void);                                    /* DI */
int func_00132170(void);                                    /* EI */
int func_00127918(int mode, int timeout);                   /* sceIpuSync? */
void func_001279F8(void);                                   /* sceIpuInit? */
int func_00127D70(int ch, int (*handler)(int), int next);   /* AddDmacHandler */
int func_00128C78(int ch);                                  /* EnableDmac */
int func_00128C10(int ch);                                  /* DisableDmac */
int RemoveDmacHandler(int ch, int id);

/* tu_00104290 (staging/tu_00104290.c, batch 250): the image upload packets */
void func_00104560(void *p);
void func_00104640(void *p, void *img, u32 size, int dbp, int dpsm, int dbw, int x, int y, int w, int h);
void func_00104720(void *p, int k);
void func_001048A0(void *p);

/* this unit */
/* func_00143B80: defined first */
void func_00143BF0(void *addr, u32 n);
void func_00143C50(void *addr, u32 size);
void func_00143CC0(T143Anim *o);
int func_00143D60(int ch);
void func_00143DF0(T143Anim *o);
void func_00143EA0(void);
void func_00143ED0(T143Anim *o, int k, int c);
void func_00143F80(T143Anim *o, int k);
void func_00144020(T143Anim *o);
void func_00144060(T143Anim *o, T143Hdr *file, int vram);
void func_00144210(void);
void func_00144270(void);
void func_001442B0(void);

//@ func_00143B80 0x143B80
u32 func_00143B80(void) {
    u32 v;
    T143_REG(0x10002000) = D_0047C080.bp | 0x40000000;
    func_00127918(0, 0);
    v = (T143_REG(0x10002000) >> 24) & 0xFF;
    func_00127918(0, 0);
    D_0047C080.bp = 8;
    return v;
}

//@ func_00143BF0 0x143BF0
void func_00143BF0(void *addr, u32 n) {
    T143_REG(0x1000B010) = (u32)addr;
    T143_REG(0x1000B020) = (n << 10) >> 4;
    func_00132120();
    T143_REG(0x1000F590) = T143_REG(0x1000F520) | 0x10000;
    T143_REG(0x1000B000) = 0x100;
    T143_REG(0x1000F590) = T143_REG(0x1000F520) & ~0x10000;
    func_00132170();
}

//@ func_00143C50 0x143C50
void func_00143C50(void *addr, u32 size) {
    T143_REG(0x1000B410) = (u32)addr & 0x0FFFFFFF;
    T143_REG(0x1000B420) = (size + 15) >> 4;
    func_00132120();
    T143_REG(0x1000F590) = T143_REG(0x1000F520) | 0x10000;
    T143_REG(0x1000B400) = 0x101;
    T143_REG(0x1000F590) = T143_REG(0x1000F520) & ~0x10000;
    func_00132170();
}

//@ func_00143CC0 0x143CC0
void func_00143CC0(T143Anim *o) {
    u32 v;
    func_001442B0();
    func_00143C50(o->data, o->size);
    v = func_00143B80();
    T143_REG(0x10002010) = (v & ~4) << 16;
    T143_REG(0x10002000) = ((v >> 2) & 1) << 24 | 0x10010000 | D_0047C080.bp;
    D_0047C080.bp = 0;
    func_00143BF0(o->buf[T143_SPR(int, 0x150)], o->n);
}

//@ func_00143D60 0x143D60
int func_00143D60(int ch) {
    if (D_0047C080.cnt == 0) {
        D_0047C080.cur = -1;
    } else {
        D_0047C080.cnt--;
        D_0047C080.cur++;
        func_00143CC0(D_0047C080.q[D_0047C080.cur]);
    }
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
    return ch;
}

//@ func_00143DF0 0x143DF0
void func_00143DF0(T143Anim *o) {
    int di = func_00132120();
    if (D_0047C080.cur == -1) {
        D_0047C080.cur = 0;
        func_00143CC0(o);
    } else {
        int i = D_0047C080.cur + D_0047C080.cnt + 1;
        D_0047C080.q[i] = o;
        D_0047C080.cnt++;
    }
    if (di) {
        func_00132170();
    }
}

//@ func_00143EA0 0x143EA0
void func_00143EA0(void) {
    while (D_0047C080.cur != -1) {
    }
}

//@ func_00143ED0 0x143ED0
void func_00143ED0(T143Anim *o, int k, int c) {
    int i;
    u8 *pk;
    T143Hdr *h = o->hdr;
    T143Ent *e = (T143Ent *)((u32)h + 0x10) + k;  /* &h->tbl[k] folds the 0x10 into the loads */
    o->data = (u8 *)h + e->off;
    o->size = e->size;
    pk = o->pk[T143_SPR(int, 0x150)];
    for (i = 0; i < o->n; i++) {
        func_00104720(pk, c);
        pk += 0x90;
    }
    func_00143DF0(o);
}

//@ func_00143F80 0x143F80
void func_00143F80(T143Anim *o, int k) {
    int i;
    u8 *pk;
    T143Hdr *h = o->hdr;
    T143Ent *e = (T143Ent *)((u32)h + 0x10) + k;  /* &h->tbl[k] folds the 0x10 into the loads */
    o->data = (u8 *)h + e->off;
    o->size = e->size;
    pk = o->pk[T143_SPR(int, 0x150)];
    for (i = 0; i < o->n; i++) {
        func_001048A0(pk);
        pk += 0x90;
    }
    func_00143DF0(o);
}

//@ func_00144020 0x144020
void func_00144020(T143Anim *o) {
    func_00102E90(o->buf[0]);
    func_00102E90(o->buf[1]);
    func_00102E90(o->pk[0]);
    func_00102E90(o->pk[1]);
}

//@ func_00144060 0x144060
void func_00144060(T143Anim *o, T143Hdr *file, int vram) {
    int k, x, y, w, h;
    u8 *pk, *buf;
    o->hdr = file;
    w = file->w / 16;
    h = file->h / 16;
    o->n = w * h;
    for (k = 0; k < 2; k++) {
        o->buf[k] = func_00102D80(0x40, o->n << 10);
        o->pk[k] = func_00102D80(0x40, o->n * 0x90);
        o->vram = vram;
        pk = o->pk[k];
        buf = o->buf[k];
        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                func_00104560(pk);
                func_00104640(pk, buf, 0x400, vram, 0, (o->hdr->w + 63) / 64 * 64 / 64, x * 16, y * 16, 16, 16);
                pk += 0x90;
                buf += 0x400;
            }
        }
    }
}

//@ func_00144210 0x144210
void func_00144210(void) {
    func_001279F8();
    func_001442B0();
    D_0047C080.cur = -1;
    D_0047C080.cnt = 0;
    D_0047C080.id = func_00127D70(3, func_00143D60, 0);
    func_00128C78(3);
}

//@ func_00144270 0x144270
void func_00144270(void) {
    func_00143EA0();
    func_001442B0();
    func_00128C10(3);
    RemoveDmacHandler(3, D_0047C080.id);
}

//@ func_001442B0 0x1442B0
void func_001442B0(void) {
    func_00132120();
    T143_REG(0x1000F590) = T143_REG(0x1000F520) | 0x10000;
    T143_REG(0x1000B000) = 0;
    T143_REG(0x1000B400) = 0;
    T143_REG(0x1000F590) = T143_REG(0x1000F520) & ~0x10000;
    func_00132170();
    D_0047C080.bp = 0;
    T143_REG(0x10002010) = 0x40000000;
    func_00127918(0, 0);
    T143_REG(0x10002000) = 0;
    func_00127918(0, 0);
}
