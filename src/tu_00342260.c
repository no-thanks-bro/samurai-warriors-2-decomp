/* tu_00342260: a C unit since batch 173 (written from scratch in staging, batch 174). The file map's row
   0x342260-0x343710 (15 functions); boundary: docs/notes/batch174.md, "Unit boundary".

   The stage's weather / sky layer: the per-stage switch table D_0036F370 (167 four-byte
   entries, indexed by the stage id kept in D_0039C2F4; 0xA7 = none) picks which of the
   three effect systems run - byte 2 != 1: tu_00348540 (func_003488E0 / 89A0 / 8A30 / 9590),
   byte 1 != 2: tu_00346AD0 (func_00346ED0 / 7570 / 7600 / 8050), byte 0 != 6: this unit's
   own screen layer (func_00342A70 / 2A80 set its kind D_0039C2F0; func_00342A90 /
   func_00342FA0 draw it, the second with the z buffer). func_00342260 places a point
   30000 units from the camera along the stage's direction vector D_0036E8C0[f2].

   Data: D_0036E800 / D_0036E8C0 / D_0036F330 / D_0036F370 (the unit's .data row
   0x36E800-0x36F610, game tables) stay extern; the two .sdata words D_0039C2F0 / D_0039C2F4
   (0x39C2F0-0x39C2F8) are defined here with their values. */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* QVec, Rec240 D_004C4130, Info64 D_004C7844, stg_cur, D_004E2DC0, D_004E2F70 */
#include "tu_00342260.h"    /* this unit's functions other units call (batch 173) */
#include "vu0.h"            /* vu0Normalize, vu0ScaleVector, vu0AddVector */

/* ---- data ---- */

/* one byte per effect system, 1 / 2 / 6 = off (see the header); f3 unused here */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} T342Stg;

extern QVec D_0036E8C0[];       /* .data stage direction vectors (Info64.f2 picks one) */
extern T342Stg D_0036F370[];    /* .data 0xA7 entries */
extern u64 D_003689F0[];        /* .data TEX0 per texture id (effect.c) */
extern int D_0039C3F0;          /* .sbss tu_00100DE0_gs_dma: odd field (tu_00234E40.c) */

int D_0039C2F0 = 6;             /* .sdata screen layer kind */
int D_0039C2F4 = 0xA7;          /* .sdata current stage id (0xA7 = none) */

/* ---- callees ---- */

float func_001FA700(void *p);   /* SecretsScene.c: ground height under p */
u32 func_00100FB0(void);        /* z buffer base pointer (MotionManager.c) */
/* tu_00348540 (asm): start (gets the kind byte: 343410 loads it into $a0), end, step, draw
   (gets the caller's first argument: 3435A0 keeps it in $a0 over the test) */
void func_003488E0(int k);
void func_003489A0(void);
void func_00348A30(f32 t);
void func_00349590(int a);
/* tu_00346AD0 (asm): the same four for the second system */
void func_00346ED0(int k);
void func_00347570(void);
void func_00347600(f32 t);
void func_00348050(int a);

/* ---- this unit ---- */

void func_00342260(int side, QVec *out);
void func_003423D0(void);
void func_00342A70(int k);
void func_00342A80(void);
void func_00342A90(void);
void func_00342FA0(void);
u32 *func_00343150(u32 *p);
u32 *func_003431D0(u32 *p);
void func_00343290(u64 prim, u8 a, u32 x0, int y0, u32 x1, int y1, u32 u0, int v0, u32 u1,
                   int v1);
void func_003433F0(void *p);
/* func_00343410 / 34B0 / 3530 / 35A0 / 3660: include/tu_00342260.h */

/* packet steps (as tu_00234E40.c) */
static inline u64 *t342_ad(u64 *q, u64 d, u64 a) {
    q[0] = d;
    q[1] = a;
    return q + 2;
}

/* DMA packet write pointer at SPR 0x158 (as StgTexture.c / MotionManager.c) */
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u64)(zbp) | ((u64)(psm) << 24) | ((u64)(zmsk) << 32))

/* func_00342260: NON-MATCHING (91.2% (the address of the copied eye vector in $a1, not $a0)), best attempt in nonmatching/tu_00342260/func_00342260.c */
INCLUDE_ASM("asm/nonmatchings/tu_00342260", func_00342260);

INCLUDE_ASM("asm/nonmatchings/tu_00342260", func_003423D0);

//@ func_00342A70 0x342A70
void func_00342A70(int k) {
    D_0039C2F0 = k;
}

//@ func_00342A80 0x342A80
void func_00342A80(void) {
    D_0039C2F0 = 6;
}

INCLUDE_ASM("asm/nonmatchings/tu_00342260", func_00342A90);

/* the layer with the z buffer: alpha / TEX0 / z test set, func_003423D0, then restored */
//@ func_00342FA0 0x342FA0
void func_00342FA0(void) {
    u64 *q;
    PKTDMA(0x10000005, 0);
    PKT32(0x13000000);
    PKT32(0x50000005);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008004;  /* GIF tag: nloop 4, eop, A+D */
    q[1] = 0xE;
    q[2] = D_003689F0[0];
    q[3] = 6;                   /* TEX0_1 */
    q[4] = 0x48;
    q[5] = 0x42;                /* ALPHA_1 */
    q[6] = SCE_GS_SET_ZBUF(func_00100FB0(), 0x3A, 1);
    q[7] = 0x4E;                /* ZBUF_1 */
    q[8] = 0x7000D;
    q[9] = 0x47;                /* TEST_1 */
    SPR(u64 *, 0x158) = q + 10;
    func_003423D0();
    PKTDMA(0x10000004, 0);
    PKT32(0x13000000);
    PKT32(0x50000004);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008003;  /* GIF tag: nloop 3, eop, A+D */
    q[1] = 0xE;
    q[2] = SCE_GS_SET_ZBUF(func_00100FB0(), 0x3A, 0);
    q[3] = 0x4E;                /* ZBUF_1 */
    q[4] = 0x44;
    q[5] = 0x42;                /* ALPHA_1 */
    q[6] = 0x5000B;
    q[7] = 0x47;                /* TEST_1 */
    SPR(u64 *, 0x158) = q + 8;
}

/* FRAME_1 / XYOFFSET_1 for the work frame */
//@ func_00343150 0x343150
u32 *func_00343150(u32 *p) {
    u64 *q;
    p[0] = 0x10000003;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x50000003;
    q = (u64 *)(p + 4);
    q = t342_ad(q, 0x1000000000008002, 0xE);
    q = t342_ad(q, 0x20099, 0x4C);
    q = t342_ad(q, 0x00007C0000007C00, 0x18);
    return (u32 *)q;
}

/* FRAME_1 / XYOFFSET_1 back to the screen (y offset by the field) */
//@ func_003431D0 0x3431D0
u32 *func_003431D0(u32 *p) {
    u64 *q;
    p[0] = 0x10000003;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x50000003;
    q = (u64 *)(p + 4);
    q = t342_ad(q, 0x1000000000008002, 0xE);
    q = t342_ad(q, 0x80040, 0x4C);
    if (D_0039C3F0) {
        p = (u32 *)t342_ad(q, 0x0000790800007000, 0x18);
    } else {
        p = (u32 *)t342_ad(q, 0x0000790000007000, 0x18);
    }
    return p;
}

/* func_00343290: NON-MATCHING (65.1% (the setup before the loop scheduled in another order)), best attempt in nonmatching/tu_00342260/func_00343290.c */
INCLUDE_ASM("asm/nonmatchings/tu_00342260", func_00343290);

//@ func_003433F0 0x3433F0
void func_003433F0(void *p) {
    func_001FA700(p);
}

/* stage start: k's effect systems on */
//@ func_00343410 0x343410
void func_00343410(int k) {
    T342Stg *e;
    if (k >= 0xA7 || k < 0) {   /* the early return: `bgez` to the body, `b` to the exit */
        return;
    }
    D_0039C2F4 = k;
    e = &D_0036F370[k];
    if (e->f2 != 1) {
        func_003488E0(e->f2);
    }
    if (e->f1 != 2) {
        func_00346ED0(e->f1);
    }
    func_00343660();
    if (e->f0 != 6) {
        func_00342A70(e->f0);
    }
}

/* stage end */
//@ func_003434B0 0x3434B0
void func_003434B0(void) {
    T342Stg *e = &D_0036F370[D_0039C2F4];
    if (e->f2 != 1) {
        func_003489A0();
    }
    if (e->f1 != 2) {
        func_00347570();
    }
    if (e->f0 != 6) {
        func_00342A80();
    }
    D_0039C2F4 = 0xA7;
}

/* per frame: step by t */
//@ func_00343530 0x343530
void func_00343530(f32 t) {
    T342Stg *e = &D_0036F370[D_0039C2F4];
    if (e->f2 != 1) {
        func_00348A30(t);
    }
    if (e->f1 != 2) {
        func_00347600(t);
    }
}

/* draw */
//@ func_003435A0 0x3435A0
void func_003435A0(int a, int b) {
    T342Stg *e = &D_0036F370[D_0039C2F4];
    if (e->f2 != 1) {
        func_00349590(a);
    }
    if (e->f1 != 2) {
        func_00348050(a);
    }
    if (!b && e->f0 != 6) {
        if (D_004E2F70[0] & 2) {
            func_00342FA0();
        } else {
            func_00342A90();
        }
    }
}

/* run the effects 128 steps ahead (a stage starts with them settled) */
//@ func_00343660 0x343660
void func_00343660(void) {
    T342Stg *e = &D_0036F370[D_0039C2F4];
    int i;
    if (e->f2 != 1) {
        for (i = 0; i < 128; i++) {
            func_00348A30(5.0f);
        }
    }
    if (e->f1 != 2) {
        for (i = 0; i < 128; i++) {
            func_00347600(5.0f);
        }
    }
}
