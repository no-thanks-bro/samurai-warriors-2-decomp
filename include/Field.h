/* Field.h - Field.c functions other C units call (sc_ubase.c). */
#ifndef FIELD_H
#define FIELD_H

#include "common.h"
#include "types.h"      /* StageHdr (batch 95: the cell types and inlines below) */

u16 func_0018FA80(s8 *from, s8 *to, int flag);   /* (sc_ubase.c) cells = (s8 x, s8 z) pairs */
void func_00190350(u8 kind);                      /* (ObjAction.c; batch 29) */
int func_0018FB60(u8 *c, int a1, int a2);         /* (tu_00236970.c 0x239920; batch 113) */
int func_0018FB90(u8 *a, int b, u8 kind);         /* (sc_ctrl.c 0x18A400; batch 33) */
int func_0018FF00(u8 *c, int j, u8 kind);         /* (sc_ctrl.c 0x18A400; batch 33) */

/* (batch 67, moved from StateBattle.c's local list) */
void func_0018C9A0(void);                         /* asm, parked in nonmatching/Field/ */
void func_0018CB40(void);
void func_0018CBC0(void);

/* (batch 111; tu_00300360.c) */
void func_0018EE10(void);
void func_0018F2C0(u8 *c, int on);                /* set (on) or clear a cell's flags */

/* .rodata direction tables (8 directions: x step, z step) - StgTexture.c, Field.c 0x190220 */
extern const int D_003772E0[8];
extern const int D_00377300[8];

/* ---- (batch 95, moved from Field.c; tu_0021DBE0.c used a copy) the stage cell types ---- */

/* query block passed to func_0018F8A0 / func_0018F590 / func_0018F9E0: f0 + two cells (x, z
   bytes) */
typedef struct {
    int f0;             /* 0x0 */
    u16 a;              /* 0x4 cell (s8 x, s8 z) */
    u16 b;              /* 0x6 cell */
} FldQ;

/* per-direction byte of a FldInfo: camera index k (func_00343BA0), b6: look from the far cell */
typedef struct {
    u8 k : 6;
    u8 b6 : 1;
    u8 b7 : 1;
} FldBits;

/* what a cell's f0 points at: the 0x40-byte records of the file part (Field.c func_0018CCD0) */
typedef struct {
    u32 f0;             /* 0x0 default flags (func_0018F2C0 ors them back) */
    u16 f4;             /* 0x4 cell pair (func_00190350) */
    u16 f6;             /* 0x6 cell pair (u8 x, u8 z) passed to func_002BA170 */
    u8 f8;              /* 0x8 StageHdr f10 pair slot, 0xFF = none (func_0018CCD0) */
    u8 f9;              /* 0x9 */
    u8 fA[2];           /* 0x0A record index of neighbour tests 9 / 10 (tu_00236970 func_00239770), 0xFF = none */
    u8 padC[0x10 - 0xC];
    u8 f10[8];          /* 0x10 copied to FldCell f18 */
    u8 f18[5];          /* 0x18 5 x 5 sub-cells: bit col of byte row = blocked (tu_0021DBE0.c) */
    u8 f1D;             /* 0x1D number of 16-byte entries at f1E (tu_00236970 0x238780) */
    u16 f1E;            /* 0x1E index of a 16-byte entry at StageHdr f5C */
    u8 pad20[0x28 - 0x20];
    FldBits f28[8];     /* 0x28 one per direction (func_0018FCA0) */
    u8 pad30[0x40 - 0x30];
} FldInfo;

/* the h->f54 records of 0x80 bytes at h->f50; the 32 x 32 grid h->f4 points at them
   (cells addressed by (u8 x, u8 z), both < 0x20) */
typedef struct {
    FldInfo *f0;        /* 0x00 */
    u8 *f4;             /* 0x04 StageHdr f5C + f0->f1E * 16 */
    u8 pad08[0x10 - 0x8];
    u32 f10;            /* 0x10 flags: 0x40, 0x1000000, 0x2000000 */
    u8 f14[3];          /* 0x14 cleared at set-up */
    u8 f17;             /* 0x17 set from the StageHdr f10 pairs (func_0018D230) */
    u8 f18[8];          /* 0x18 bit bytes per direction (D_003775E0 masks; 0x11 = open) */
    u8 f20[11][8];      /* 0x20 per neighbour k (D_0037C460[k]): min byte per entry (tu_00236970 0x238780) */
    u8 pad78[0x80 - 0x78];
} FldCell;

u16 func_0018F9E0(StageHdr *h, FldQ *q);         /* (tu_0021DBE0.c; batch 95) */

/* the cell record at c, NULL outside the 32 x 32 grid. The (int) casts keep the impossible
   bltz of the original; the || form (not && or an int-parameter helper, which materialise
   0/1) gives its fail block before the lookup (Field.c, tu_0021DBE0.c) */
static inline FldCell *fld_cell(StageHdr *h, u8 *c)
{
    if (c == NULL || (int)c[0] < 0 || (int)c[0] >= 0x20 || (int)c[1] < 0 || (int)c[1] >= 0x20) {
        return NULL;
    }
    return ((FldCell **)h->f4)[c[1] * 32 + c[0]];
}

/* fld_cell with each byte cast from int, which keeps the `andi 0xFF` of a byte that an earlier block
   loaded (tu_00190780.c, tu_00236970.c); func_0018F0F0 and func_00190220 of Field.c need the form above */
static inline FldCell *fld_cell_u8(StageHdr *h, u8 *c)
{
    if (c == NULL || (int)(u8)(int)c[0] < 0 || (int)(u8)(int)c[0] >= 0x20 ||
        (int)(u8)(int)c[1] < 0 || (int)(u8)(int)c[1] >= 0x20) {
        return NULL;
    }
    return ((FldCell **)h->f4)[(u8)(int)c[1] * 32 + (u8)(int)c[0]];
}

/* record k of h->f50 */
static inline FldCell *fld_rec(StageHdr *h, u8 k)
{
    return &((FldCell *)h->f50)[k];
}

#endif /* FIELD_H */
