#ifndef TU_00104290_H
#define TU_00104290_H

/* tu_00104290, the DMA packet library (batch 249): the packet buffer and its ordering table,
   which tu_00106300 sends at the frame start and resets. The records and the data were
   defined twice (T106Ot / T106Pk / T106Fill in tu_00106300.c); both files include this now.
   Self-contained: common.h, macros.h (SPR). */

#include "common.h"
#include "macros.h"

/* a packet linked into a layer of the ordering table */
typedef struct T104Node {
    struct T104Node *next;  /* 0x0 */
    u32 addr;               /* 0x4 the data (bit 0 set: no FLUSHA before it) */
    u32 qwc;                /* 0x8 its size in qwords */
} T104Node;

/* a layer head of the ordering table (ten in a row, 8 bytes each) */
typedef struct T104Ot {
    T104Node *next;         /* 0x0 the first packet of the layer */
    T104Node *prev;         /* 0x4 the last packet (or the previous head) */
} T104Ot;

/* the packet buffer's state at 0x46FC10 (a struct: tu_00106300 reloads the head pointer
   after every store through it) */
typedef struct {
    u32 used;               /* 0x46FC10 the bytes used in the current half */
    T104Ot *ot;             /* 0x46FC14 the ten layer heads */
    u8 pad[8];
} T104Fill;

/* .bss 0x43FC10-0x46FC20 (the file map's row names tu_00104290 as the likely owner; extern:
   .bss from C is not solved) */
extern u8 D_0043FC10[2][0x18000];   /* the packet buffer, two halves (SPR 0x150 = the one filled) */
extern T104Fill D_0046FC10;         /* used / the ordering table */

void *func_00104290(u32 size);      /* size bytes of the packet buffer */
u32 *func_00104320(u32 *p);         /* the end of the frame's DMA chain (context-2 defaults) */
u32 *func_00104380(u32 *p);         /* the start of the frame's DMA chain (context-2 set-up) */

/* the TEX0 words of a TIM2 picture (batch 257: the callers' local copies moved here;
   PartsSugo6.c, ModelSugo6.c, tu_0028CC60.c) */
u64 func_00104B70(void *tim, int dbp);
u64 func_00104CE0(void *tim, int cbp, int k);
u64 func_00104D50(void *tim, int cbp);
u64 func_00104DB0(void *tim, int i, int cbp);

/* the immediate send and the GIF tag / primitive headers of the 2D drawing (batch 257: the
   callers' local copies moved here - MiniMap.c, tu_001B5390.c, tu_001FEBA0.c, tu_00250FD0.c,
   tu_002691D0.c, tu_00260250.c, tu_00268030.c, ScenePreBattle.c, cmnparts.c, im_manager.c,
   tu_001DEA00.c, tu_00217CC0.c, tu_002C2160.c; more of the unit's functions are in types.h) */
void func_00105040(void *p, u32 size, int k);   /* send a packet (DMA) */
void func_00105190(u64 *p);                     /* GIF tag: A+D, 1 register */
void func_001051B0(u64 *p);                     /* GIF tag: A+D */
u64 *func_00105270(void);                       /* an A+D packet */
void func_001053D0(u64 *p, int k);
void func_001054E0(u64 *p);
void func_00105910(u64 *p, u64 tex, int a);     /* texture header */
void func_00105B60(u64 *p, u64 tex, int a);     /* strip header */
void func_00105DD0(u64 *p);                     /* send a packet of func_00105C70 */
void func_00105E50(u64 *p);
void func_00105E90(u64 *p, u64 tex);            /* strip header */
u64 *func_00105F20(void);
void func_00105FC0(void *p, int k);
void func_00106080(void *p);

/* size bytes (rounded up to 16) from the packet buffer; the start of the half when it is full
   (func_00104290 and the packet functions of both units; tu_0017B170 has it too) */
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

#endif
