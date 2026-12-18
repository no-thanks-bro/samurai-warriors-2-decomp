/* tu_00106300: written from scratch as a staging file (batch 252). The file map's row
   tu_00106300_cdvd_dma (0x106300-0x106C10, 11 functions; the unit drops the suffix) and the
   first two functions of the row tu_00106C10_gs (0x106C10-0x106C80): 0x106300-0x106C80,
   13 functions. Boundary: docs/notes/batch252.md, "Unit boundary: tu_00106300".

   The engine's start-up and frame hooks: the ordering table of the DMA packets (ten layer
   heads in the packet buffer D_0043FC10, sent as REF tags by func_00106300 at the frame
   start), the IOP start-up (func_001069C0: reboot with IOPRP300.IMG, func_00106820: the
   modules of MODULES.BIN), the DMA channels (func_001067B0), the engine init / exit
   called by main (func_00106AE0 / func_00106B60), and the three frame hooks the mode loop
   calls (func_00106BD0, func_00106C10, func_00106C40: the random seed at SPR 0x15C).

   The libcdvd / libsif / libkernl callees (gcc library code, asm) are declared with the
   SDK's names in comments.

   Data used:
     .rodata 0x3747B0-0x3747F0  the two path literals (C, func_00106820 / func_001069C0)
     .data   0x35D6B0-0x35D6F8  the module table (9 x {offset, size} in qwords): the
                                template of func_00106820's local initializer (C)
     .sbss   D_0039C3E0 / D_0039C3E4 (tu_00100DE0's DMA channels) - extern
     .bss    0x43FC10-0x46FC18  the packet buffer D_0043FC10 (2 x 0x18000), its fill
                                D_0046FC10 and the layer heads D_0046FC14 (the rows before,
                                0x104290-0x106300) - extern
             0x46FC20-0x46FC30  D_0046FC20, the SIF DMA record of func_00106820 - extern */

#include "common.h"
#include "tu_00100DE0.h"   /* func_001014A0, func_001020A0, func_001020B0, func_00102350, func_001023B0 */
#include "tu_00100840.h"   /* sceCdlFILE */
#include "linkdata.h"      /* func_00102D80 (alloc), func_00102E90 (free) */

/* ---- types ---- */

/* a layer head of the ordering table (ten in a row, 8 bytes each) */
typedef struct T106Ot {
    struct T106Ot *next;    /* 0x0 the first packet of the layer */
    struct T106Ot *prev;    /* 0x4 */
} T106Ot;

/* a packet linked into a layer */
typedef struct T106Pk {
    struct T106Pk *next;    /* 0x0 */
    u32 addr;               /* 0x4 the data (16-aligned; low bits set = no PATH3 unmask) */
    u32 qwc;                /* 0x8 its size in qwords */
} T106Pk;

/* the packet buffer's state at 0x46FC10 (a struct: the original reloads the head pointer
   after every store through it) */
typedef struct {
    u32 fill;               /* 0x46FC10 the bytes used in the current half */
    T106Ot *ot;             /* 0x46FC14 the ten layer heads */
    u8 pad[8];
} T106Fill;

/* the module table */
typedef struct {
    u32 off;                /* in qwords from the start of MODULES.BIN */
    u32 size;               /* in qwords */
} T106Mod;

/* libsif's sceSifDmaData */
typedef struct {
    u32 data;
    u32 addr;
    int size;
    int mode;
} T106SifDma;

/* libcdvd's sceCdRMode */
typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} T106RMode;

/* libdma's channel: the CHCR bits (tu_00100DE0.c's T100Chcr) */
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
} T106Chcr;

typedef struct {
    T106Chcr chcr;
} T106DmaChan;

/* ---- data (all extern) ---- */

extern T106DmaChan *D_0039C3E0;         /* .sbss the GIF channel (tu_00100DE0) */
extern T106DmaChan *D_0039C3E4;         /* .sbss the VIF1 channel (tu_00100DE0) */
extern u8 D_0043FC10[];                 /* .bss the packet buffer, 2 x 0x18000 */
extern T106Fill D_0046FC10;             /* .bss the buffer's fill and the layer heads */
extern T106SifDma D_0046FC20;           /* .bss */

/* ---- prototypes ---- */

/* libgraph / libdma / libcdvd / libsif / libkernl (Sony SDK, GCC islands) */
void func_00125B18(void);                                   /* sceGsResetPath */
void func_0011B3E8(int mode);                               /* sceDmaReset */
T106DmaChan *func_0011B3C0(int id);                         /* sceDmaGetChan */
int func_00130310(void);                                    /* sceSifInitIopHeap */
int func_00119810(sceCdlFILE *fp, char *name, int x);       /* sceCdSearchFile */
int func_0011A758(u32 lsn, u32 n, void *buf, T106RMode *mode);  /* sceCdRead */
int func_00119D20(int mode);                                /* sceCdSync */
int func_00130398(u32 size);                                /* sceSifAllocIopHeap */
u32 sceSifSetDma(T106SifDma *d, int n);
int func_00130FF8(int addr, int a, int b);                  /* sceSifLoadModuleBuffer */
int func_00130500(int addr);                                /* sceSifFreeIopHeap */
void func_0012B620(int mode);                               /* sceSifInitRpc */
int sceCdInit(int mode);
int func_00131790(char *img);                               /* sceSifRebootIop */
int func_00131740(void);                                    /* sceSifSyncIop */
void func_001309F0(void);                                   /* sceSifLoadFileReset */
int func_0011AC90(int media);                               /* sceCdMmode */
int func_0012D180(void);                                    /* sceFsReset */
void FlushCache(int op);
int GetThreadId(void);
int ChangeThreadPriority(int id, int prio);
void func_001151E0(void);

/* the packet rows before (0x104290-0x106300, asm) */
u32 *func_00104320(u32 *p);             /* the end of the frame's DMA chain */
u32 *func_00104380(u32 *p);             /* the start of the frame's DMA chain */
void func_00104110(void);               /* libmtap / libpad start (tu_00103060) */
void func_001041F0(void);               /* close all, libpad / libmtap end (tu_00103060) */
void func_001038F0(void);               /* the pads' frame update (tu_00103060) */
void func_00103030(void);               /* tu_00102A50 */
void func_00102980(void);               /* tu_001029F0 */
void func_001029D0(void);               /* tu_001029F0 */
void func_00102B50(void);               /* tu_00102A50 */
void func_0023A9C0(void);
void func_00118550(void);
void func_00143EA0(void);
void func_00144210(void);
void func_00144270(void);

static void func_00106300(void);
void func_00106530(void);
static void func_00106670(void);
static void func_001067B0(void);
static void func_00106820(void);
static void func_001069C0(void);
static void func_00106A90(void);
void func_00106AE0(void);
void func_00106B60(void);
void func_00106BA0(void);
void func_00106BD0(f32 dt);
void func_00106C10(void);
void func_00106C40(f32 dt);

#define T106_SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))

/* ---- helpers ---- */

/* n bytes of the packet buffer's current half (the rows before: func_00104290). The base
   is computed before the fill is stored, and the offset is added as an integer (o first) */
static inline u8 *t106_alloc(u32 n) {
    u32 o = D_0046FC10.fill;
    u32 e = o + ((((n + 15) & ~15) + 15) & ~15);
    u8 *b;
    if (e >= 0x18000) {
        return D_0043FC10 + T106_SPR(int, 0x150) * 0x18000;
    }
    b = D_0043FC10 + T106_SPR(int, 0x150) * 0x18000;
    D_0046FC10.fill = e;
    return (u8 *)(o + (u32)b);
}

/* empty the buffer and link the ten layer heads (the head pointer is read again after
   every store through it: a member of the D_0046FC10 block) */
static inline void t106_ot_init(void) {
    int i;
    D_0046FC10.fill = 0;
    D_0046FC10.ot = (T106Ot *)t106_alloc(0x50);
    D_0046FC10.ot->prev = 0;
    for (i = 0; i < 9; i++) {
        D_0046FC10.ot[i].next = &D_0046FC10.ot[i + 1];
        D_0046FC10.ot[i + 1].prev = &D_0046FC10.ot[i];
    }
    D_0046FC10.ot[i].next = 0;
}

//@ func_00106300 0x106300
static void func_00106300(void) {
    u32 *pk = func_00104380(T106_SPR(u32 *, 0x158));
    T106Pk *n = (T106Pk *)D_0046FC10.ot->next;
    int head;
    u32 a;
    while (n) {
        head = (T106Ot *)n >= D_0046FC10.ot && (T106Ot *)n <= &D_0046FC10.ot[9];
        if (!head) {
            a = n->addr;
            if ((a & 0xF) == 0) {
                pk[0] = n->qwc | 0x30000000;
                pk[1] = a;
                pk[2] = 0x13000000;
                pk += 3;
            } else {
                pk[0] = n->qwc | 0x30000000;
                pk[1] = a & ~0xF;
                pk[2] = 0;
                pk += 3;
            }
            pk[0] = n->qwc | 0x51000000;
            pk += 1;
            n = n->next;
        } else {
            n = n->next;
        }
    }
    T106_SPR(u32 *, 0x158) = func_00104320(pk);
    t106_ot_init();
}

//@ func_00106530 0x106530
void func_00106530(void) {
    t106_ot_init();
}

//@ func_00106670 0x106670
static void func_00106670(void) {
    t106_ot_init();
}

//@ func_001067B0 0x1067B0
static void func_001067B0(void) {
    func_00125B18();
    func_0011B3E8(1);
    D_0039C3E4 = func_0011B3C0(1);
    D_0039C3E4->chcr.TTE = 1;
    D_0039C3E0 = func_0011B3C0(2);
    D_0039C3E0->chcr.TTE = 0;
}

//@ func_00106820 0x106820
static void func_00106820(void) {
    T106Mod mods[9] = {
        {0x0000, 0x01A0}, {0x01A0, 0x02A7}, {0x0447, 0x0B37}, {0x0F7E, 0x177C}, {0x26FA, 0x01CE},
        {0x28C8, 0x0759}, {0x3021, 0x0396}, {0x33B7, 0x0830}, {0x3BE7, 0x194A},
    };
    sceCdlFILE file;
    T106RMode mode;
    u8 *buf;
    int id;
    u32 i;
    u32 max;

    func_00130310();
    func_00119810(&file, "\\MODULES\\MODULES.BIN;1", 0);
    mode.spindlctrl = 1;
    mode.trycount = 0;
    mode.datapattern = 0;
    buf = func_00102D80(0x40, (file.size + 0x7FF) & ~0x7FF);
    func_0011A758(file.lsn, (file.size + 0x7FF) >> 11, buf, &mode);
    func_00119D20(0);
    max = 0;
    for (i = 0; i < 9; i++) {
        if (max < mods[i].size) {
            max = mods[i].size;
        }
    }
    id = func_00130398(max << 4);
    for (i = 0; i < 9;) {
        D_0046FC20.data = (u32)(buf + (mods[i].off << 4));
        D_0046FC20.addr = id;
        D_0046FC20.size = mods[i].size << 4;
        D_0046FC20.mode = 0;
        sceSifSetDma(&D_0046FC20, 1);
        if (func_00130FF8(id, 0, 0) >= 0) {
            i++;
        }
    }
    func_00130500(id);
    func_00102E90(buf);
}

//@ func_001069C0 0x1069C0
static void func_001069C0(void) {
    func_0012B620(0);
    while (!sceCdInit(0)) {
    }
    while (!func_00131790("cdrom0:\\MODULES\\IOPRP300.IMG;1")) {
    }
    while (!func_00131740()) {
    }
    func_0012B620(0);
    func_001309F0();
    while (!sceCdInit(0)) {
    }
    while (!func_0011AC90(2)) {
    }
    func_0012D180();
}

//@ func_00106A90 0x106A90
static void func_00106A90(void) {
    func_001069C0();
    func_00106820();
    func_001067B0();
    FlushCache(0);
    ChangeThreadPriority(GetThreadId(), 2);
}

//@ func_00106AE0 0x106AE0
void func_00106AE0(void) {
    func_001014A0(0);
    func_00103030();
    func_00106A90();
    func_001023B0();
    func_00106670();
    func_00104110();
    func_0023A9C0();
    func_00102980();
    func_00118550();
    func_00144210();
    func_00102B50();
    T106_SPR(int, 0x15C) = 0x3039;
    func_001014A0(1);
}

//@ func_00106B60 0x106B60
void func_00106B60(void) {
    func_001014A0(0);
    func_00144270();
    func_001029D0();
    func_001041F0();
    func_001014A0(1);
}

//@ func_00106BA0 0x106BA0
void func_00106BA0(void) {
    func_001014A0(0);
    func_001014A0(1);
}

//@ func_00106BD0 0x106BD0
void func_00106BD0(f32 dt) {
    func_001020A0();
    func_00143EA0();
    func_00106300();
    func_00102350();
}

//@ func_00106C10 0x106C10
void func_00106C10(void) {
    func_001151E0();
    func_001020B0();
}

//@ func_00106C40 0x106C40
void func_00106C40(f32 dt) {
    T106_SPR(int, 0x15C) = T106_SPR(int, 0x15C) * 0x41C64E6D + 0x3039;
    func_001038F0();
}
