#include "common.h"
#include "types.h"
#include "vu0.h"
#include "linkdata.h"
#include "macros.h"     /* SPR(), SCE_VIF1_SET_UNPACK */
#include "ModelManager.h"
#include "effect.h"
#include "MotionManager.h" /* func_0017A1F0 (MmCam), batch 67 */
#include "tu_00257480.h" /* func_00257940 / 8710 / 8760 / 88C0 / 8940, batch 99 */
#include "tu_00234E40.h" /* func_002359A0 / 5C00 / 5C60 / 5E60 / 6320 / 6560, batch 101 */
#include "tu_00258A10.h" /* func_0025C1A0, batch 131 */
#include "tu_002F3C20.h" /* func_002F4DD0 / 5290 / 53D0 / 5560 / 5690, batch 163 */
#include "tu_002ECBE0.h" /* the trails func_002ECBE0 / ECD50 / ECDB0 / ECEE0 / ED0E0, batch 181 (FxSub.f2A4 = a trail index, 0x30 = none) */

typedef QVec Vec;  /* include/types.h */
typedef struct FxMat { Vec r[4]; } Mat;  /* tag for include/effect.h (func_001CE5A0) */

/* Effect record pools: alloc func_001D1A70 / 1D1B40 / 1D1C10 / 1D1CE0 / 1D1DB0 / 1D1E90
 * (take the first free slot from a rotating index, count down a free counter), free
 * func_001D1B20 / 1D1BF0 / 1D1CC0 / 1D1D90 / 1D1E70 / 1D1F40 (clear the used word, count up).
 * Only the used / index words are pinned; record sizes from the allocators' index scaling. */
typedef struct { u8 pad0[0xF8]; int used; u32 idx; u8 pad100[0x10]; } Fx579BA0;  /* 0x110 x 64 */
/* func_001D1F60 inits one: clear, idx, two packet words {0, 0, 0x11000000, 0x6C040013} */
typedef struct Fx5765A0 {   /* tag: include/effect.h */
    u8 pad0[0x50]; u32 f50[4]; u8 pad60[0x40]; u32 fA0[4]; u8 padB0[0x4C];
    int used; u32 idx; u8 pad104[0x1C];
} Fx5765A0;   /* 0x120 x 48 */
typedef struct { u8 pad0[0x18]; int used; u32 idx; u8 pad20[0x360]; } Fx55F3A0;   /* 0x380 x 96 */
typedef struct { u8 pad0[0x1C]; int used; u32 idx; u8 pad24[0x36C]; } Fx526730;   /* 0x390 x 255 */
/* 0x30 x 128; doubly linked in list FxLists.c/ctail (func_001CB4A0 unlinks and frees);
 * func_001C7180 tests f0 > 1.0f */
typedef struct Fx524F30 {
    f32 f0; int f4; int f8; f32 fC; f32 f10; void *f14;  /* f4..f2C: func_001CB040 */
    struct Fx524F30 *prev; struct Fx524F30 *next;
    int used; u32 idx; u32 f28; int *f2C;
} Fx524F30;

/* effect body embedded in list nodes: at +0x20 in FxNodeA (func_001C9ED0 passes it to the
 * unlink func_001CB6E0), at +0x30 in FxNodeB (func_001C7210 tests/sets bit 0 of 0x2AC);
 * one type for both is an inference */
/* FxSub.f268: optional per-frame vector tables indexed by FxSub.f26C (func_001C7D40) */
typedef struct { u8 pad0[8]; Vec *f8; Vec *fC; Vec *f10; int *f14; int *f18; u32 *f1C; } FxTbl;
/* per-view block at the start of FxSub, indexed by SPR 0x150 (func_001D0540, func_001CC4A0) */
typedef struct { u8 b[0x130]; } FxView;
/* FxLists.f60[SPR 0x150], passed to func_001C9DC0 by func_001C70B0 (element size 0x50) */
typedef struct { u8 b[0x50]; } Fx50;
typedef struct FxSub {
    FxView view[2]; struct FxSub *prev; struct FxSub *next;
    FxTbl *f268; int f26C; int f270; int f274; int f278; int f27C;
    f32 f280; f32 f284; f32 f288; f32 f28C; f32 f290; f32 f294; f32 f298; f32 f29C;
    f32 f2A0; int f2A4; u8 pad2A8[4];
    s8 f2AC_0 : 1; s8 f2AC_1 : 1; s8 f2AC_2 : 1;  /* bit 2 set by func_001CB580 */
    Vec v2B0; Vec v2C0; Vec v2D0; Vec v2E0; Vec v2F0; Vec v300; Vec v310;
    Mat m320;  /* local frame of the 0x10 / 0x40 forces (func_001C8E10, flag bit f2AC_1); with it
                * FxNodeA is 0x380 (the Fx55F3A0 record) and FxNodeB 0x390 (Fx526730) */
} FxSub;
/* list nodes walked by func_001C9F90 / 1CAFF0 (next at 0x14 / 0x18) */
typedef struct FxNodeA {
    f32 f0; f32 f4; f32 f8; struct FxDef *fC; struct FxNodeA *prev; struct FxNodeA *next;
    u8 pad18[8]; FxSub sub;
} FxNodeA;
typedef struct FxNodeB {
    f32 f0; f32 f4; f32 f8; f32 fC; void *f10; struct FxNodeB *prev; struct FxNodeB *next; u8 pad1C[8]; f32 f24; u8 pad28[8]; FxSub sub;
} FxNodeB;
/* the Fx5743A0 pool record (0x110 x 32; func_001C7A60 frees one through func_001D1CC0):
 * list head/tail pairs at 0x0-0x1C (tails seen for c and d), flags 0x34, owner 0xF0,
 * links 0x108/0x10C of the group list FxGrp.h3/t3 */
typedef struct FxLists {
    FxNodeA *a; FxNodeA *atail; FxNodeB *b; FxNodeB *btail; Fx524F30 *c; Fx524F30 *ctail;
    FxSub *d; FxSub *dtail;
    u8 pad20[4]; int f24; u8 pad28[0xC]; u32 f34; u32 f38;
    u8 pad3C[0x24]; Fx50 f60[1]; u8 padB0[0x40];
    Chara *fF0; int fF4; union { int fF8; u8 bF8; }; int fFC;  /* owner / fallback id / sub index:
                                         * word for func_001CD5A0, byte for func_001CCC00 */
    u32 idx; u8 used; u8 f105; u8 pad106[2]; struct FxLists *prev; struct FxLists *next;
} FxLists;
typedef FxLists Fx5743A0;
/* nodes of the group lists FxGrp.h1 / h2 (func_001CF140, func_001D04A0); FxN1 is the
 * Fx579BA0 pool record (func_001C7890 frees it through func_001D1B20), FxN2 the Fx5765A0 one
 * (func_001C7970, func_001D1BF0); prev/next of h1 at 0xF0/0xF4, of h2 at 0x118/0x11C */
typedef struct FxN1 {
    u8 pad0[0x24]; int f24; f32 f28; u8 pad2C[8]; u32 f34; u32 f38; int f3C; u8 pad40[0xB0];
    struct FxN1 *prev; struct FxN1 *next; int used; u32 idx; u32 f100; int f104; u32 f108;
    u8 pad10C[4];
} FxN1;
typedef struct FxN2 {
    u8 pad0[0x18]; FxSub *f18; u8 pad1C[8]; int f24; u8 pad28[4]; f32 f2C; u8 pad30[4];
    u32 f34; u32 f38; int f3C; u8 pad40[0xB0]; void *fF0; int fF4; int fF8; int used; u32 idx;
    u8 pad104[0xC];
    int f110; int f114; struct FxN2 *prev; struct FxN2 *next;
} FxN2;
/* the header FxN1 / FxN2 / FxLists share (func_001CDAA0 inits it, func_001D00C0 reads it for
 * all three): the four lists, f20 = D_0057E1C0[f24], f38 flags (8 set by func_001CF060, 0xC =
 * skip), two DMA blocks of 5 qwords (tag + matrix) per view at 0x50 (FxLists.f60 = f50[k].m) */
typedef struct { u32 tag[4]; u8 m[0x40]; } FxDma;
typedef struct {
    FxNodeA *a; FxNodeA *atail; FxNodeB *b; FxNodeB *btail; Fx524F30 *c; Fx524F30 *ctail;
    FxSub *d; FxSub *dtail;
    void *f20; int f24; f32 f28; f32 f2C; u8 pad30[4]; u32 f34; u32 f38; int f3C; int f40;
    u8 pad44[4]; int f48; int f4C; FxDma f50[2];
} FxHdr;
/* D_0057EA50[SPR 0xD60]: one record per draw group (0x350); the group heads sit where a
 * node's next field would be (h1 at 0xF4, h2 at 0x22C, h3 at 0x33C: the first node's prev
 * points into the group), tails t1/t2/t3 at 0x340/0x344/0x348 (func_001C7890/1C7970/1C7A60) */
typedef struct {
    u8 pad0[0xF4]; FxN1 *h1; u8 padF8[0x134]; FxN2 *h2; u8 pad230[0x10C];
    FxLists *h3; FxN1 *t1; FxN2 *t2; FxLists *t3; u8 pad34C[4];
} FxGrp;
extern FxGrp D_0057EA50[];
extern Fx579BA0 D_00579BA0[64];  /* the pools (.bss) */
extern Fx5765A0 D_005765A0[48];
extern Fx5743A0 D_005743A0[32];
extern Fx55F3A0 D_0055F3A0[96];
extern Fx526730 D_00526730[255];
extern Fx524F30 D_00524F30[128];
extern u32 D_0039C560;  /* free counts (.sbss) */
extern u32 D_0039C534;
extern u32 D_0039C554;
extern u32 D_0039C54C;
extern u32 D_0039C544;
extern u32 D_0039C53C;
extern u32 D_0039C55C;  /* rotating start index of each pool (.sbss) */
extern u32 D_0039C558;
extern u32 D_0039C550;
extern u32 D_0039C548;
extern u32 D_0039C540;
extern u32 D_0039C538;

/* its parameter block (func_001C8C70) */
typedef struct {
    int f0; int f4; int f8; f32 fC; f32 f10; f32 f14; f32 f18; f32 f1C; f32 f20; f32 f24;
    f32 f28; f32 f2C; f32 f30; f32 f34; f32 f38; f32 f3C; f32 f40; f32 f44; u8 pad48[8];
    Vec v50; Vec v60; Vec v70; Vec v80; Vec v90; Vec vA0; Vec vB0; Vec vC0;
    Vec vD0; Vec vE0; Vec vF0; Vec v100; Vec v110; Vec v120; Vec v130;
} FxAnim;
/* the record func_001C9D30 starts an effect from (FxAnim at +0x10) */
typedef struct FxDef { int f0; u32 f4; u8 pad8[8]; FxAnim anim; } FxDef;  /* f0 / f4: FxSub.f270 / f278 (func_001C99C0) */
/* optional emitter parameters of func_001C7E30 (a2) */
typedef struct {
    u8 pad0[0x1C]; int f1C; f32 f20; u8 pad24[4]; f32 f28; f32 f2C; Vec v30; Vec v40;
} FxPrm;
#define VF(v) ((f32 *)&(v))
/* LCG on the scratchpad word 0x7000015C as an expression macro: the operands around it are
 * read before the seed store (an inline function is evaluated first; func_001C7B10) */
#define RAND_SP() \
    (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345, (SPR(u32, 0x15C) >> 16) & 0xFFFF)
/* b +- r/2 (func_001C7B10, func_001C7E30); an inline so that b and r are read before the
 * seed store (inline value arguments are evaluated before the body) */
static inline f32 fx_rnd(f32 b, f32 r) {
    return b + 0.5f * r - (r / 65535.0f) * (int)(RAND_SP() % 0xFFFF);
}
#define FX_RND(b, r) fx_rnd(b, r)
/* the same with the half range in a local and both terms cast: "mul.s h = 0.5 * r;
 * adda.s b, h; ... msub.s" (the product is not fused into a madda.s; the order h, k sets the
 * hoisted constants' order; func_001C7E30 loops, probably also func_001C9FE0) */
static inline f32 fx_rndc(f32 b, f32 r) {
    f32 h = 0.5f * r;
    int k = RAND_SP() % 0xFFFF;
    return b + (f32)h - (f32)((r / 65535.0f) * k);
}
/* object stepped by func_001C75D0 until its state word f40 reaches 2 (func_001CF670) */
typedef struct { u8 pad0[0x40]; u32 f40; } FxObj;

static void func_001C6870(void);
void func_0034B080(void);
void func_00223080(void);
static int func_001C75D0(void *o);  /* 0 = finished (func_001C7760 then frees the node) */
static void func_001C7890(FxN1 *n);
static void func_001C7970(FxN2 *n);
static void func_001C7A60(FxLists *o);
static void func_001CC4A0(FxHdr *h);  /* per-node draw steps of func_001CCD70 */
static void func_001CC550(void *n);
static void func_001CCC00(FxLists *l);
static void func_001C9ED0(FxLists *l, FxNodeA *n);
static void func_001CAF30(FxLists *l, FxNodeB *n);
static void func_001CB4A0(FxLists *l, Fx524F30 *n);
static int func_001CD5A0(int id, Chara *o, int a2, int b, int c, int f);
void func_0034A9B0(void);  /* called in a row by func_001C6AB0 */
void func_00210E40(void);
void func_00222F60(void);
void func_00249C70(void);
void func_00352B50(void);
void func_0034AB30(void);  /* called in a row by func_001CFA50 */
void func_002118E0(void);
void func_002181C0(void);
void func_002230E0(void);
static void func_001CF860(void);
static void func_001C7760(void);  /* draws the group selected by SPR 0xD60 */
static void func_001CB250(FxLists *l, Fx524F30 *n);
static void func_001CB6E0(FxLists *l, FxSub *n);
static void func_001C9DC0(FxNodeA *n, Fx50 *v);
static u32 *func_001D3230(u32 *p);
u32 *func_001D3470(u32 *p, int a, u32 b);
static void func_001D1D90(Fx55F3A0 *p);  /* pool frees, defined below (FxNodeA / FxNodeB records) */
static void func_001D1E70(Fx526730 *p);
void func_00352E70(void);
static void func_001CCD70(void);  /* draws the group selected by SPR 0xD60 (func_001CD4E0) */
static void func_001CCEA0(void);  /* one per D_0039C564 mode (func_001CF320) */
static void func_001CD000(void);
static void func_001CD1C0(void);
static void func_001CD380(void);
static void func_001D0610(int a);  /* one per D_0039C564 mode (func_001CFAC0) */
static void func_001D0790(int a);
static void func_001D0940(int a);
static void func_001D0AE0(int a);
static void func_001D0C00(int a);
extern int D_0057EA18[];  /* .bss, per-group words tested by func_001CD4E0 (groups 2, 10, 11, 12; */
extern int D_0057EA38[];  /*  D_0057EA20 = group 4) */
extern int D_0057EA3C[];
extern int D_0057EA40[];
static void func_001D1F40(Fx524F30 *p);
static void func_001CAC20(FxLists *l, FxNodeB *n);
void func_00249E00(u8 side, FxLists *o);
static void func_001C9F90(FxLists *l);
static void func_001CAFF0(FxLists *l);
static void func_001CB530(FxLists *l);
static void func_001D1CC0(Fx5743A0 *p);
static u32 *func_001D00C0(u32 *p, FxHdr *h);
static u32 *func_001D31E0(u32 *p, u32 *q);
static u32 *func_001D3210(u32 *p);
static void func_001D1B20(Fx579BA0 *p);
static void func_001D1BF0(Fx5765A0 *p);
extern FxN1 *D_00524CC0[];  /* .bss, 5 slots; func_001C7890 clears the one holding the node */
extern void *D_0057E1C0[];  /* .bss, 0x17E effect resources (func_001C6780 fills, 1CDAA0 reads) */
extern int *D_003683F0[];   /* .data, 0x17E: alias index per resource or NULL (func_001C6780) */
extern int D_0039C518;      /* .sbss */
/* func_001CF4E0: effect.h (batch 60) */
extern int D_0057EA2C[];    /* .bss, group 7's word (func_001CFCC0) */
extern u8 D_00524CE0[];     /* .bss, 0x240 camera copy (func_001CFCC0) */
extern void *D_0039C530;    /* .sbss, saved D_0039C4C0 */
/* func_0017A1F0: MotionManager.h on MmCam * (batch 67; D_00524CE0 is cast) */
static u32 *func_001D0F10(u32 *p, void *node, int f);
static u32 *func_001D3420(u32 *p);
static u32 *func_001D2FD0(u32 *p, void *a, void *b, void *c);
extern void *D_0039C584;  /* .sbss, cleared by func_001CDB60 (with D_0039C57C / 588) */
extern void *D_0039C580;
extern void *D_0039C578;
extern void *D_0039C574;
extern int D_0039C520;
extern char D_00377F80[];  /* .rodata "effect.c" (__FILE__ for func_001026A0; also 1CDD10) */
extern void *D_0057E0B0[];  /* .bss, 0x3F slots cleared by func_001CDB60 */
static void func_001D2130(void);
static void func_001D2430(void);
typedef struct { void *a; void *b; } FxTexPair;
extern FxTexPair D_00524CA0[4];  /* .bss, texture pairs re-uploaded by func_001CE350 */
extern const int D_003782B4[];  /* .rodata words (VRAM pages; const: loaded once before the loop) */
extern const int D_003782B8[];
extern const int D_003782BC[];
extern const int D_003782C0[];
extern u8 D_005BE140[];  /* .bss game block; u8 at 0x2E5D + i * 0x30 (func_001CE350) */
static int func_001CD8E0(Vec *p, int pct, f32 nr, f32 fr);  /* 1 = a player is near p (squared distance, y zeroed) */
extern int D_0039C080;  /* .sdata: {int, f32, f32} per mode 0..5 (func_001CF3D0) */
extern f32 D_0039C084;
extern f32 D_0039C088;
extern int D_0039C08C;
extern f32 D_0039C090;
extern f32 D_0039C094;
extern int D_0039C098;
extern f32 D_0039C09C;
extern f32 D_0039C0A0;
extern int D_0039C0A4;
extern f32 D_0039C0A8;
extern f32 D_0039C0AC;
extern int D_0039C0B0;
extern f32 D_0039C0B4;
extern f32 D_0039C0B8;
extern int D_0039C0BC;
extern f32 D_0039C0C0;
extern f32 D_0039C0C4;
extern u8 D_00524F20[];  /* .bss, right after D_00524CE0 (func_001D0C00) */
extern int D_0057EA10[];  /* .bss, per-group words (groups 0, 1, 3, 9, 13; func_001D0AE0) */
extern int D_0057EA14[];
extern int D_0057EA1C[];
extern int D_0057EA34[];
extern int D_0057EA44[];
extern u8 D_0035BFD0[];  /* vu1 microcode blocks sent by DMA call tags */
extern u8 D_0035CD00[];  /* (func_001D3230) */
extern u8 D_0035C9F0[];
extern void *D_0039C57C;  /* .sbss buffers released by func_001CDC70 */
extern void *D_0039C588;
extern void *D_0057E7C0[4];  /* .bss */
extern int D_0039C570;  /* .sbss */
extern u32 D_00581C00[];  /* .bss, lui-addressed words + packet buffer (func_001D2C50) */
extern u32 D_00581C04[];
extern u32 D_00581C08[];
extern u32 D_00581C0C[];
extern u8 D_00581C10[];
extern u8 D_00581C50[];
extern u8 D_00581C60[];
static void func_001D0230(void);
static void func_001D0280(void);
static void func_001D0E10(void);
void func_00106C80(void *p, int a, int b, int c, int d, int e, int f, int g);
extern int D_0057EA20[];  /* .bss */
extern int D_0039C564;  /* .sbss */
static void *func_001D01A0(void *p);
static void *func_001D2970(u32 *p, int a);
static u32 *func_001D2CD0(u32 *p, void *a, void *b, void *c);
static void *func_001D3350(void *p);
static u32 *func_001D3110(u32 *p);
extern u8 D_00359930[];  /* vu1 microcode block (func_001D2CD0) */
int func_001CF850(void *a, void *b, void *c, int *done);
extern f32 D_0039C524;  /* .sbss, fade step of func_001CF1F0 */
extern int D_0039C56C;
extern int D_0057EA28[];  /* .bss, group 6 / 14 words (func_001CFB80) */
extern int D_0057EA48[];
extern const int D_00378290[];  /* .rodata VRAM pages, 0x11 words (D_003782B4.. are [9]..[12]) */
/* D_0057E1B0 (.bss, 4 slots for ids 13..16): effect.h (batch 60) */
static void func_001D04A0(void);
static void func_001D0540(void);
extern int D_0039C0C8;  /* .sdata: last value written by func_001D2B00 / func_001D2BA0 */
extern int D_0039C0CC;  /* (reset by func_001D3420) */
extern u32 D_0039C0D0;
extern int D_0039C0D4;
extern u8 D_00378450[];  /* .rodata (func_001D3420) */
extern u8 D_00378480[10][0x20];  /* .rodata 0x140, packet blocks (only func_001D2B00) */
extern u8 D_003785C0[];  /* .rodata 0x20 each, right after D_00378480 (only func_001D2BA0) */
extern u8 D_003785E0[];
extern u8 D_00364B40[];  /* .data, passed to func_001D2CD0 */
extern u8 D_00364B60[];
extern u8 D_00364B70[];  /* .data (func_001C6870, func_001CF860) */
extern Vec D_00364B20;   /* .data, axis for the look-at bases of func_001CC550 / func_001CE7B0
                          * (also passed to func_001D2C50 by func_001C6870) */
static void func_001D2C50(void *a, void *b);
static void func_001D1740(void);
void func_001FA1A0(void);  /* (SecretsScene.c) */
float func_001FA700(void *p);  /* (SecretsScene.c) height under p [I] */
void func_00217F50(void);
/* func_00102380: types.h (batch 60) */
/* (the prototypes above: func_001C6870; it also shows
 * FxGrp's real layout: FxN1 + FxN2 + FxLists fake nodes at 0 / 0x110 / 0x230, then the tails) */
extern u8 D_00364B80[];

/* resource table entry of the D_0039C588 file (entries from +4): p is an offset relocated in
 * place (stored as a word, then re-read as the pointer) */
typedef struct { int *p; u32 f4; } FxRel;
/* bounds-checked store into D_0057E1C0 (an inline: the value is read before the test) */
static inline void fx_res_set(int k, void *v) {
    if (k < 0x17E) {
        D_0057E1C0[k] = v;
    }
}
/* bounds-checked clear of the D_0057E1B0 slot of id k (13..16; func_001CE200, func_001D22F0) */
static inline void fx_tex_clr(int k) {
    if (k >= 13 && k < 17) {
        D_0057E1B0[k - 13] = NULL;
    }
}
/* table reads through int-index inlines: with a plain D[i] (u32 i) MWCC strength-reduces both
 * tables into pointer IVs (two extra s-registers, frame 0x50); func_001C6780 */
static inline void *fx_res(int k) { return D_0057E1C0[k]; }
static inline int *fx_alias(int k) { return D_003683F0[k]; }

//@ func_001C6780 0x1c6780
static void func_001C6780(void) {
    u32 i;
    FxRel *e;
    if (D_0039C588 != NULL) {
        for (i = 0, e = (FxRel *)((u32 *)D_0039C588 + 1); i < 0x17E; i++, e++) {
            *(u32 *)&e->p = (u32)e->p + (u32)D_0039C588;
            if (fx_res(i) == NULL) {
                int *t = e->p;
                if (*t != 0x424645) {
                    if (D_0039C518 == 0) {
                        int *q = fx_alias(i);
                        if (q != NULL) {
                            fx_res_set(i, D_0057E1C0[*q]);
                        }
                    }
                } else {
                    fx_res_set(i, t);
                    func_001CF4E0(i);
                }
            }
        }
    }
}

/* FxGrp's real layout: the three list heads are nodes of their own, the tails point at them */
typedef struct { FxN1 n1; FxN2 n2; FxLists n3; FxN1 *t1; FxN2 *t2; FxLists *t3; u8 pad34C[4]; } FxGrpV;
typedef enum { FXG_0 } FxGi;
/* empties draw group k */
static inline void fx_grp_init(u32 k) {
    FxGrpV *g = &((FxGrpV *)D_0057EA50)[k];
    D_0057EA10[k] = 0;
    g->n1.next = NULL;
    g->n2.next = NULL;
    g->n3.next = NULL;
    g->n1.prev = NULL;
    g->n2.prev = NULL;
    g->n3.prev = NULL;
    g->t1 = &g->n1;
    g->t2 = &g->n2;
    g->t3 = &g->n3;
}

/* resets the effect system: the 15 draw groups (no nodes, tails on their own list heads) and the
   global words */
//@ func_001C6870 0x1c6870
static void func_001C6870(void) {
    FxGi i;
    func_001D2C50(&D_00364B20, D_00364B70);
    i = 0;
    do {
        fx_grp_init(i);
        fx_grp_init(i + 1);
        fx_grp_init(i + 2);
        fx_grp_init(i + 3);
        fx_grp_init(i + 4);
        i += 5;
    } while (i < 15u);
    func_001D1740();
    func_001FA1A0();
    if (D_0039C4C0 != NULL) {
        func_001CF860();
    }
    D_0039C564 = 0;
    SPR(int, 0xD60) = 0;
    SPR(int, 0xD64) = 0;
    SPR(int, 0xD68) = 0;
    SPR(f32, 0xD6C) = 1.0f;
    D_00524CC0[0] = NULL;
    D_00524CC0[1] = NULL;
    D_00524CC0[2] = NULL;
    D_00524CC0[3] = NULL;
    D_00524CC0[4] = NULL;
    D_0057E0A0[0][0] = 0;
    D_0057E0A0[0][1] = 0;
    D_0057E0A0[1][0] = 0;
    D_0057E0A0[1][1] = 0;
    func_00217F50();
    D_0039C524 = 0.0f;
    func_00102380(func_001CFB80);
}

//@ func_001C6AB0 0x1c6ab0
static void func_001C6AB0(void) {
    func_0034A9B0();
    func_00210E40();
    func_00222F60();
    func_002359A0();
    func_00257940();
    func_002ECBE0();
    func_00249C70();
    func_002F4DD0();
    func_00352B50();
}

//@ func_001C6B10 0x1c6b10
static void func_001C6B10(void) {
    func_0034B080();
    func_00223080();
    func_00235C00();
}

//@ func_001C6B40 0x1c6b40
static void func_001C6B40(void) {
    func_00352E70();
    D_0039C570 = 0;
    SPR(int, 0xD60) = 2;
    func_001C7760();
    SPR(int, 0xD60) = 0;
    func_001C7760();
    SPR(int, 0xD60) = 1;
    func_001C7760();
    SPR(int, 0xD60) = 13;
    func_001C7760();
    SPR(int, 0xD60) = 6;
    func_001C7760();
    SPR(int, 0xD60) = 10;
    func_001C7760();
    SPR(int, 0xD60) = 5;
    func_001C7760();
    SPR(int, 0xD60) = 14;
    func_001C7760();
    SPR(int, 0xD60) = 4;
    func_001C7760();
    SPR(int, 0xD60) = 3;
    func_001C7760();
    func_00258760();
    func_001C6B10();
}

//@ func_001C6C10 0x1c6c10
static void func_001C6C10(void) {
    func_00352E70();
    D_0039C570 = 0;
    SPR(int, 0xD60) = 5;
    func_001C7760();
    SPR(int, 0xD60) = 9;
    func_001C7760();
    SPR(int, 0xD60) = 4;
    func_001C7760();
    SPR(int, 0xD60) = 3;
    func_001C7760();
    SPR(int, 0xD60) = 6;
    func_001C7760();
    SPR(int, 0xD60) = 10;
    func_001C7760();
    SPR(int, 0xD60) = 14;
    func_001C7760();
    SPR(int, 0xD60) = 7;
    func_001C7760();
    SPR(int, 0xD60) = 8;
    func_001C7760();
    func_00258760();
}

//@ func_001C6CD0 0x1c6cd0
static void func_001C6CD0(void) {
    func_00352E70();
    D_0039C570 = 1;
    SPR(int, 0xD60) = 2;
    func_001C7760();
    SPR(int, 0xD60) = 0;
    func_001C7760();
    SPR(int, 0xD60) = 1;
    func_001C7760();
    SPR(int, 0xD60) = 13;
    func_001C7760();
    SPR(int, 0xD60) = 3;
    func_001C7760();
    D_0039C570 = 0;
    SPR(int, 0xD60) = 5;
    func_001C7760();
    SPR(int, 0xD60) = 9;
    func_001C7760();
    SPR(int, 0xD60) = 4;
    func_001C7760();
    SPR(int, 0xD60) = 6;
    func_001C7760();
    SPR(int, 0xD60) = 10;
    func_001C7760();
    SPR(int, 0xD60) = 14;
    func_001C7760();
    SPR(int, 0xD60) = 7;
    func_001C7760();
    SPR(int, 0xD60) = 8;
    func_001C7760();
    func_001C6B10();
    func_00258760();
}

//@ func_001C6DE0 0x1c6de0
static void func_001C6DE0(void) {
    D_0039C570 = 0;
    SPR(int, 0xD60) = 9;
    func_001C7760();
    SPR(int, 0xD60) = 4;
    func_001C7760();
    SPR(int, 0xD60) = 6;
    func_001C7760();
    SPR(int, 0xD60) = 10;
    func_001C7760();
    SPR(int, 0xD60) = 14;
    func_001C7760();
    SPR(int, 0xD60) = 7;
    func_001C7760();
    SPR(int, 0xD60) = 8;
    func_001C7760();
    func_00258760();
}

//@ func_001C6E70 0x1c6e70
static void func_001C6E70(void) {
    D_0039C570 = 0;
    SPR(int, 0xD60) = 2;
    func_001C7760();
    SPR(int, 0xD60) = 4;
    func_001C7760();
    SPR(int, 0xD60) = 10;
    func_001C7760();
    SPR(int, 0xD60) = 11;
    func_001C7760();
    SPR(int, 0xD60) = 12;
    func_001C7760();
    SPR(int, 0xD60) = 3;
    func_001C7760();
    func_001C6B10();
}

/* fx_min / fx_max: EE min.s / max.s through one-instruction inline asm (as fminf_ee in
 * src/SecretsScene.c); moved up from func_001C8A70 for func_001C6EF0 */
static inline f32 fx_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 fx_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* an "EFB" resource file (D_0057E1C0[k], magic 0x424645; FxHdr.f20 of a node): n entries
 * {type, offset} at offset f14, relocated once by func_001CF4E0 (done flag f8); f10 = time
 * step of FxHdr.f28. Entry type 0 points at an FxDef (anim at 0x10), type 1 at an object with
 * a vector at 0x40 and its anim at 0x50. FxAnim.fC = start time */
typedef struct {
    int f0; u32 f4; u32 f8; int fC; u32 f10; f32 f14; f32 f18; int f1C; f32 f20; f32 f24;
    u8 pad28[0x18]; f32 f40; f32 f44; f32 f48; u8 pad4C[4]; FxAnim anim;
} FxBfeObj;  /* f4: 1 / 2 / 4 = emission rate laws, 0x100000 = f1C per step (func_001CB250);
              * f24 = rate decay factor */
typedef struct { int type; void *p; } FxBfeEnt;
typedef struct { int magic; u32 n; int done; u8 padC[4]; f32 f10; FxBfeEnt *tbl; } FxBfe;
static void func_001C99C0(FxHdr *h, FxDef *d, u32 i, int *al);
static void func_001CB040(FxHdr *h, FxBfeObj *o, u32 i, int *al);
/* entry i not started yet (bit i of the f3C copy) and its start time in (t0, f28]; the bit is
 * tested again after the type test (the original's second `bnez` on the same and). The anim
 * pointer goes through the identity inline fx_vp into a local (`addiu v1, a1, 0x10` in the bnez
 * delay slot, then `lwc1 0xC(v1)`); `&d->anim` used directly folds into `lwc1 0x1C(a1)`, and an
 * inline predicate materialises the 0/1 */
static inline void *fx_vp(void *a) { return a; }
#define FX_DUE(done, m, an, t0, h) (!((done) & (m)) && (an)->fC > (t0) && (an)->fC <= (h)->f28)

/* start the entries of r whose start time this frame's step passed (FxHdr.f3C bit per entry,
 * f4C = count started); al = the alias list of the node's resource when its length is n */
//@ func_001C6EF0 0x1c6ef0
static void func_001C6EF0(FxHdr *h, FxBfe *r) {
    u32 done;
    int *al;
    FxBfeEnt *e;
    u32 i;
    u32 n;
    u32 m;
    f32 t0;
    e = r->tbl;
    n = r->n;
    done = h->f3C;
    t0 = h->f28 - fx_max(r->f10 * SPR(f32, 0xD6C), r->f10);
    if (D_0039C518 == 0) {
        al = fx_alias(h->f24);
    } else {
        al = NULL;
    }
    if (al != NULL && al[1] != n) {
        al = NULL;
    }
    for (i = 0; i < n; i++, e++) {
        m = 1 << i;
        if (!(done & m)) {
            if (e->type == 0) {
                FxDef *d = e->p;
                FxAnim *an = fx_vp(&d->anim);
                if (FX_DUE(done, m, an, t0, h)) {
                    func_001C99C0(h, d, i, al);
                    h->f3C |= m;
                    h->f4C++;
                }
            } else if (e->type == 1) {
                FxBfeObj *o = e->p;
                FxAnim *an = fx_vp(&o->anim);
                if (FX_DUE(done, m, an, t0, h)) {
                    func_001CB040(h, o, i, al);
                    h->f3C |= m;
                    h->f4C++;
                }
            }
        }
    }
}

//@ func_001C70B0 0x1c70b0
static void func_001C70B0(FxLists *l) {
    FxNodeA *n = l->a;
    while (n != NULL) {
        FxSub *s = &n->sub;
        if (n->f0 > 1.0f) {
            if (s->f2AC_0) {
                func_001C9ED0(l, n);
            } else {
                s->f2AC_0 = 1;
            }
        } else {
            func_001C9DC0(n, &l->f60[SPR(int, 0x150)]);
        }
        n = n->next;
    }
}

//@ func_001C7180 0x1c7180
static void func_001C7180(FxLists *l) {
    Fx524F30 *n = l->c;
    while (n != NULL) {
        if (n->f0 > 1.0f) {
            func_001CB4A0(l, n);
        } else {
            func_001CB250(l, n);
        }
        n = n->next;
    }
}

//@ func_001C7210 0x1c7210
static void func_001C7210(FxLists *l) {
    FxNodeB *n = l->b;
    while (n != NULL) {
        FxSub *s = &n->sub;
        if (n->f0 > 1.0f) {
            if (s->f2AC_0) {
                func_001CAF30(l, n);
            } else {
                s->f2AC_0 = 1;
            }
        } else {
            func_001CAC20(l, n);
        }
        n = n->next;
    }
}

//@ func_001C72C0 0x1c72c0
static int func_001C72C0(FxHdr *h) {
    int r = 1;  /* one return: v0 = 1 in the first delay slot, temps avoid v0 */
    if (h->f38 & 4) {
        r = 0;
    } else if (h->f38 & 8) {
        h->f38 |= 4;
    } else if (h->f34 & 1) {
        h->f28 = 0.0f;
        h->f40++;
        h->f38 &= ~4;
        if (h->f34 & 0x2000000) {
            FxNodeA *a;
            FxNodeB *b;
            for (a = h->a; a != NULL; a = a->next) {
                a->f0 = 0.0f;
            }
            for (b = h->b; b != NULL; b = b->next) {
                b->f0 = 0.0f;
            }
        } else {
            h->f3C = 0;
            h->f4C = 0;
        }
        if (h->f34 & 2) {
            h->f34 &= ~1;
            h->f34 &= ~2;
        }
    } else if (h->c == NULL && h->b == NULL && h->a == NULL) {
        h->f38 |= 4;
    }
    return r;
}

/* the frame-step state used by func_001C75D0: SPR 0xD68 = scaled, 0xD6C = factor */
#define FX_RATE(on, k) { SPR(int, 0xD68) = (on); SPR(f32, 0xD6C) = (k); }
#define FX_RATE_SLOW() if (D_0039C570) FX_RATE(1, D_0039BF7C) else FX_RATE(0, 1.0f)

/* set the frame-step state for node h; 0 = skip this frame (half-rate nodes on odd frames,
 * or no slow-motion while waiting: then flag 8) */
//@ func_001C7400 0x1c7400
static int func_001C7400(FxHdr *h) {
    int r = 1;
    if (D_0039C4A8 != 0) {
        if (D_0039C564 == 4) {
            FX_RATE(0, 1.0f);
        } else if (h->f24 != 0xCF) {
            FX_RATE(1, 0.25f);
        } else {
            FX_RATE(0, 1.0f);
        }
    } else if (h->f34 & 0x200) {
        FX_RATE(0, 1.0f);
    } else if (h->f34 & 0x20000000) {
        FX_RATE_SLOW();
    } else if (!(h->f38 & 1)) {
        if (!(h->f34 & 1)) {
            if (D_0039C570) {
                if (h->f48 & 1) {
                    FX_RATE(1, 2.0f * D_0039BF7C);
                } else {
                    r = 0;
                }
                h->f48++;
            } else {
                h->f38 |= 8;
                r = 0;
            }
        } else if (!(h->f34 & 0x40000000)) {
            FX_RATE_SLOW();
        }
    } else {
        FX_RATE_SLOW();
    }
    return r;
}


/* one frame of a node: fade-out (flags 0x800 / 0x400), sub-steps, time step (scaled by the SPR
 * 0xD6C factor when 0xD68 is set); 1 = keep, else func_001C72C0 decides */
//@ func_001C75D0 0x1c75d0
static int func_001C75D0(void *o) {
    FxHdr *h = o;
    FxBfe *r = h->f20;
    if (h->f34 & 0x800) {
        h->f2C -= 0.0626f;
        if (h->f2C <= 0.0f) {
            h->f38 |= 8;
        }
    } else if (h->f34 & 0x400) {
        h->f2C -= 0.135f;
        if (h->f2C <= 0.0f) {
            h->f38 |= 8;
        }
    }
    if (!(h->f38 & 0xC) && func_001C7400(h)) {
        if (h->f4C < r->n) {
            func_001C6EF0(h, r);
        }
        func_001C70B0((FxLists *)h);
        func_001C7180((FxLists *)h);
        func_001C7210((FxLists *)h);
        if (SPR(int, 0xD68) == 0) {
            h->f28 += r->f10;
        } else {
            h->f28 += r->f10 * SPR(f32, 0xD6C);
        }
    }
    if (!(h->f28 < 1.0f) || (h->f38 & 0xC)) {
        return func_001C72C0(h);
    }
    return 1;
}

//@ func_001C7760 0x1c7760
static void func_001C7760(void) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    FxN1 *a = g->h1;
    FxN2 *b = g->h2;
    FxLists *c = g->h3;
    if (a != NULL || b != NULL || c != NULL) {
        D_0057EA10[SPR(int, 0xD60)] = 1;
    } else {
        D_0057EA10[SPR(int, 0xD60)] = 0;
    }
    for (; a != NULL; a = a->next) {
        if (!func_001C75D0(a)) {
            func_001C7890(a);
        }
    }
    for (; b != NULL; b = b->next) {
        if (!func_001C75D0(b)) {
            func_001C7970(b);
        }
    }
    for (; c != NULL; c = c->next) {
        if (!func_001C75D0(c)) {
            func_001C7A60(c);
        }
    }
}

//@ func_001C7890 0x1c7890
static void func_001C7890(FxN1 *n) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    if (n->f100 < 0xFF) {
        func_002F5290(n->f100);
    }
    if (n->f108 < 5) {
        if (D_00524CC0[n->f108] == n) {
            D_00524CC0[n->f108] = NULL;
        }
    }
    n->prev->next = n->next;
    if (g->t1 == n) {
        g->t1 = n->prev;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    }
    func_001C9F90((FxLists *)n);
    func_001CAFF0((FxLists *)n);
    func_001CB530((FxLists *)n);
    func_001D1B20((Fx579BA0 *)n);
}

//@ func_001C7970 0x1c7970
static void func_001C7970(FxN2 *n) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    if (n->f110 != 0x40) {
        func_00258710(n->f110);
    }
    if (n->f114 != 0x40) {
        func_00258710(n->f114);
    }
    n->prev->next = n->next;
    if (g->t2 == n) {
        g->t2 = n->prev;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    }
    func_001C9F90((FxLists *)n);
    func_001CAFF0((FxLists *)n);
    func_001CB530((FxLists *)n);
    if (!(n->f34 & 0x8000000)) {
        func_001D1BF0((Fx5765A0 *)n);
    } else {
        n->used = 0;
        n->prev = NULL;
        n->next = NULL;
    }
}

//@ func_001C7A60 0x1c7a60
static void func_001C7A60(FxLists *o) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    if (o->fFC != 0) {
        func_00249E00(o->fF0->f14E, o);
    }
    o->prev->next = o->next;
    if (g->t3 == o) {
        g->t3 = o->prev;
    }
    if (o->next != NULL) {
        o->next->prev = o->prev;
    }
    func_001C9F90(o);
    func_001CAFF0(o);
    func_001CB530(o);
    func_001D1CC0(o);
}

//@ func_001C7B10 0x1c7b10
static void func_001C7B10(FxSub *s, FxAnim *a, int f) {
    if (a->f40 > 0.0f || a->f44 > 0.0f) {
        if (f & 0x40) {
            f32 t;
            s->f290 = FX_RND(a->f38, a->f40);
            t = (s->f290 - a->f38) / a->f38;
            s->f294 = a->f3C + t * a->f3C;
        } else {
            s->f290 = FX_RND(a->f38, a->f40);
            s->f294 = FX_RND(a->f3C, a->f44);
        }
    } else {
        s->f290 = a->f38;
        s->f294 = a->f3C;
    }
    if (f & 0x20) {
        int n = a->f8 * a->f4;
        int k = n ? RAND_SP() % n : 0;
        s->f298 = k;
    } else {
        s->f298 = 0.0f;
    }
    s->f280 = s->f290;
    s->f284 = s->f294;
    s->f288 = a->f28;
    s->f28C = a->f2C;
}

//@ func_001C7D40 0x1c7d40
static void func_001C7D40(FxSub *s, FxAnim *a) {
    vu0CopyVector(&s->v2B0, &a->v50);
    vu0CopyVector(&s->v2C0, &a->v60);
    vu0CopyVector(&s->v2D0, &a->vA0);
    vu0CopyVector(&s->v2E0, &a->vB0);
    if (s->f268 != NULL && s->f268->f8 != NULL) {
        vu0CopyVector(&s->v2F0, &s->f268->f8[s->f26C]);
    } else {
        vu0CopyVector(&s->v2F0, &a->vF0);
    }
    if (s->f268 != NULL && s->f268->fC != NULL) {
        vu0CopyVector(&s->v300, &s->f268->fC[s->f26C]);
    } else {
        vu0CopyVector(&s->v300, &a->v100);
    }
}

/* p[i] = fx_rndc(p[i], r[i]) for i < n: the loop counter is the inline's own (one per
 * loop; a function-scope counter shared by the 7 loops colours them differently) */
static inline void fx_rndn(f32 *p, f32 *r, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        p[i] = fx_rndc(p[i], r[i]);
    }
}

//@ func_001C7E30 0x1c7e30
#pragma push
#pragma opt_returnloopdepthinstatementvalue on
static void func_001C7E30(FxSub *s, FxAnim *a, FxPrm *q, int f1, int f2, int k) {
    Vec c;
    Vec r;
    Vec v;
    Mat m;
    f32 d;
    int n;

    if (f1 & 0xF000) {
        if (f1 & 0x2000) {
            c.x = 0.0f; c.y = 0.0f; c.z = 0.0f; c.w = 0.0f;
            r.x = 500.0f; r.z = 500.0f; r.y = 0.0f; r.w = 0.0f;
        } else if (f1 & 0x4000) {
            c.x = 0.0f; c.y = 0.0f; c.z = 0.0f; c.w = 0.0f;
            r.x = 500.0f; r.y = 500.0f; r.z = 0.0f; r.w = 0.0f;
        } else if (f1 & 0x8000) {
            c.x = 0.0f; c.y = -250.0f; c.z = 0.0f; c.w = 0.0f;
            r.x = 500.0f; r.y = 500.0f; r.z = 0.0f; r.w = 0.0f;
        } else {
            c.x = 0.0f; c.y = 0.0f; c.z = 0.0f; c.w = 0.0f;
            r.x = 500.0f; r.y = 500.0f; r.z = 500.0f; r.w = 0.0f;
        }
        fx_rndn(VF(c), VF(r), 3);
        d = vu0Distance(&c, (void *)0x700000C0);
        vu0ScaleVector(&c, &c, q->f20 / d);
        vu0AddVector(&s->v2B0, &s->v2B0, &c);
    } else if (f1 & 0x30000) {
        if (f1 & 0x10000) {
            c.x = 0.0f; c.y = 0.0f; c.z = q->f20; c.w = 0.0f;
        } else {
            c.x = 0.0f; c.y = -1.0f * q->f20; c.z = 0.0f; c.w = 0.0f;
        }
        n = q->f1C;
        d = (q->f2C - q->f28) / n;
        if (!(f1 & 0x100000)) {
            k = n ? RAND_SP() % n : 0;
        }
        s->f29C = q->f28 + d * k;
        if (f1 & 0x10000) {
            vu0Micro70(&m, (void *)0x70000000, s->f29C);
        } else {
            vu0Micro80(&m, (void *)0x70000000, s->f29C);
        }
        vu0ApplyMatrix(&c, &m, &c);
        vu0AddVector(&s->v2B0, &s->v2B0, &c);
    } else if (f2 & 4) {
        fx_rndn(VF(s->v2B0), VF(a->v80), 3);
    }
    if (q != NULL) {
        if (f2 & 0x2000) {
            vu0SubVector(&v, &s->v2B0, &q->v30);
            vu0Micro40(&m, &q->v40);
            vu0ApplyMatrix(&v, &m, &v);
            vu0AddVector(&s->v2B0, &v, &q->v30);
        }
        if (f1 & 0x2C0000) {
            vu0CopyVector(&s->v310, &q->v30);
        }
    }
    if (f2 & 0xCC8) {
        if (f2 & 8) {
            fx_rndn(VF(s->v2C0), VF(a->v90), 3);
        }
        if (f2 & 0x40) {
            fx_rndn(VF(s->v2D0), VF(a->vD0), 3);
        }
        if (f2 & 0x80) {
            fx_rndn(VF(s->v2E0), VF(a->vE0), 3);
        }
        if (f2 & 0x400) {
            fx_rndn(VF(s->v2F0), VF(a->v120), 4);
        }
        if (f2 & 0x800) {
            fx_rndn(VF(s->v300), VF(a->v130), 4);
        }
    }
}
#pragma pop

/* a1 of func_001C8660 / func_001C8E10 / func_001C9020: f0 / f4 strengths, v20 / v30 constant
 * steps, v40 / v50 attractor points (the second set of each pair: func_001C8E10, in the FxSub's
 * local frame m320 when f2AC_1 is set) */
typedef struct {
    f32 f0; f32 f4; u8 pad8[4]; f32 fC; f32 f10; f32 f14; f32 f18; u8 pad1C[4];
    Vec v20; Vec v30; Vec v40; Vec v50; u8 pad60[0x10];
    Vec v70; Vec v80; Vec v90; Vec vA0;  /* centres of the 0x100 / 0x200 / 0x400 / 0x800 swirls */
} FxFrc;
/* static: func_001C9780 keeps t2 / t3 and a0 across its calls */
static void func_001C9020(FxSub *s, FxFrc *a, u32 f);

//@ func_001C8660 0x1c8660
static void func_001C8660(FxSub *s, FxFrc *a, u32 f) {
    Vec d;
    Vec e;
    if (f & 8) {
        vu0AddVector(&s->v2C0, &s->v2C0, &a->v20);
    }
    if (f & 0x20) {
        f32 r;
        vu0SubVector(&d, &a->v40, &s->v2B0);
        r = vu0Distance(&d, (void *)0x700000C0);
        vu0ScaleVector(&e, &d, a->f0 / r);
        vu0AddVector(&s->v2C0, &s->v2C0, &e);
    }
    if (f & 0x100) {
        func_001C9020(s, a, 0x100);
    }
    if (f & 0x400) {
        func_001C9020(s, a, 0x400);
    }
}

/* fx_min / fx_max: defined above func_001C6EF0 */

/* chain 3, static: func_001C9DC0 keeps t5-t8 live across the calls. Steps the FxSub vectors:
 * velocity, position, spin, angles (wrapped to -pi..pi), colour (clamped to 0..1) */
//@ func_001C87A0 0x1c87a0
static int func_001C87A0(FxSub *s, FxAnim *a, u32 f, Vec *d) {
    Vec t;
    Vec *pos = &s->v2B0;
    Vec *vel = &s->v2C0;
    Vec *rot = &s->v2D0;
    Vec *spin = &s->v2E0;
    Vec *col = &s->v2F0;
    Vec *dc = &s->v300;
    if (f & 2) {
        vu0AddVector(vel, vel, &a->v70);
    }
    if (f & 0x100B) {
        vu0AddVector(pos, pos, vel);
    }
    if (f & 0x20) {
        vu0AddVector(spin, spin, &a->vC0);
    }
    if (d != NULL) {
        vu0AddVector(pos, pos, d);
    }
    if (f & 0xB0) {
        vu0AddVector(&t, rot, &s->v2E0);
        rot->x = wrap_h(t.x);
        rot->y = wrap_h(t.y);
        rot->z = wrap_h(t.z);
    }
    if (f & 0x200) {
        if (s->f268 != NULL && s->f268->f10 != NULL) {
            vu0AddVector(dc, dc, &s->f268->f10[s->f26C]);
        } else {
            vu0AddVector(dc, dc, &a->v110);
        }
    }
    if (f & 0xB00) {
        vu0AddVector(&t, col, dc);
        col->x = fx_max(0.0f, fx_min(1.0f, t.x));
        col->y = fx_max(0.0f, fx_min(1.0f, t.y));
        col->z = fx_max(0.0f, fx_min(1.0f, t.z));
        col->w = fx_max(0.0f, fx_min(1.0f, t.w));
    }
    return 1;
}

/* max.s with the operands listed b first (MWCC evaluates asm operands in list order): in
 * func_001C8A70 this puts the 0.0f in the register the result reuses (`max.s f0, f0(0), f1`);
 * fx_max gives `max.s f0, f1(0), f0` there, while func_001C87A0 needs fx_max */
static inline f32 fx_max_r(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %2, %1" : "=f"(r) : "f"(b), "f"(a));
    return r;
}

/* alpha (FxSub v2F0.w) fade in / out by the 0x400..0x8000 flags; t / u are the fade-in /
 * fade-out phases (u defaults to the k parameter itself). FPRs follow the declaration
 * order c, dt, du, u, t (f7..f3) */
//@ func_001C8A70 0x1c8a70
static void func_001C8A70(FxSub *s, FxAnim *a, f32 *tp, f32 *up, int fl, f32 k) {
    f32 c;
    f32 dt = a->f18;
    f32 du = a->f20;
    int on = 0;
    f32 u;
    f32 t;
    if (s->f268 != NULL && s->f268->f8 != NULL) {
        c = s->f268->f8[s->f26C].w;
    } else {
        c = a->vF0.w;
    }
    if (tp != NULL) {
        t = *tp;
        if (t < 1.0f) {
            on = 1;
        }
    }
    if (up == NULL) {  /* u read in each arm (k reloaded from its stack slot) */
        u = k;
        up = &k;
    } else {
        u = *up;
    }
    if (SPR(int, 0xD68) != 0) {
        dt *= SPR(f32, 0xD6C);
        du *= SPR(f32, 0xD6C);
    }
    if (on == 1) {
        if (fl & 0x400) {
            s->v2F0.w = fx_min(c, c * t);
        } else if (fl & 0x800) {
            f32 p = c * t;
            f32 v = fx_max_r(0.0f, (c - p) + t * p);
            f32 r = c - v;
            r += p;  /* `add.s r, r, p`; `(c - v) + p` in one expression swaps the operands */
            s->v2F0.w = fx_min(c, r);
        } else if (fl & 0x1000) {
            f32 p = c * t;
            f32 v = fx_max_r(0.0f, (c - p) + t * p);
            s->v2F0.w = fx_min(c, p - (c - v));
        }
        *tp += dt;
    } else if (!(k < a->f1C)) {
        if (fl & 0x2000) {
            s->v2F0.w = fx_max_r(0.0f, c - c * u);
        } else if (fl & 0x4000) {
            f32 q = c * u;
            s->v2F0.w = fx_max_r(0.0f, c - u * q);
        } else if (fl & 0x8000) {
            f32 q = c * u;
            f32 w = fx_max_r(0.0f, c - q);
            f32 x = fx_max_r(0.0f, c - u * q);
            s->v2F0.w = fx_max_r(0.0f, w - (x - w));
        }
        *up += du;
    }
}

//@ func_001C8C70 0x1c8c70
static void func_001C8C70(FxSub *o, FxAnim *s) {  /* o: FxSub (func_001C9DC0 passes it) */
    if (SPR(int, 0xD68) != 0) {
        o->f298 += s->f24 * SPR(f32, 0xD6C);
    } else {
        o->f298 += s->f24;
    }
    if (o->f298 > (f32)(s->f8 * s->f4 - 1)) {
        o->f298 = 0.0f;
    }
}

/* steps the FxSub speeds (f288 / f28C by FxAnim f30 / f34) and positions (f290 / f294),
 * scaled by the frame step SPR 0xD6C when SPR 0xD68 is set; leaf callee of func_001C9DC0
 * (asm, keeps t5-t8 across it: static, chain 3) */
//@ func_001C8CF0 0x1c8cf0
static void func_001C8CF0(FxSub *s, FxAnim *a) {
    if (SPR(int, 0xD68)) {
        s->f288 += a->f30 * SPR(f32, 0xD6C);
        s->f28C += a->f34 * SPR(f32, 0xD6C);
        /* the product in a local: `madd f0, t, spr` (inline: `madd f0, spr, t`) */
        {
            f32 t = s->f280 * s->f288;
            s->f290 += t * SPR(f32, 0xD6C);
        }
        {
            f32 t = s->f284 * s->f28C;
            s->f294 += t * SPR(f32, 0xD6C);
        }
    } else {
        s->f288 += a->f30;
        s->f28C += a->f34;
        s->f290 += s->f280 * s->f288;
        s->f294 += s->f284 * s->f28C;
    }
    if (s->f290 < 0.0f) {
        s->f290 = 0.0f;
    }
    if (s->f294 < 0.0f) {
        s->f294 = 0.0f;
    }
}

/* func_001C8660 for the second force set: v30 step and v50 attractor, both taken through the
 * FxSub's matrix m320 when f2AC_1 is set */
//@ func_001C8E10 0x1c8e10
static void func_001C8E10(FxSub *s, FxFrc *a, u32 f) {
    Vec g;  /* sp 0x60 / 0x50 / 0x40: declared first = highest slot */
    Vec e;
    Vec d;
    if (f & 0x10) {
        if (!s->f2AC_1) {
            vu0AddVector(&s->v2C0, &s->v2C0, &a->v30);
        } else {
            vu0ApplyMatrix(&d, &s->m320, &a->v30);
            vu0AddVector(&s->v2C0, &s->v2C0, &d);
        }
    }
    if (f & 0x40) {
        f32 r;
        if (!s->f2AC_1) {
            vu0SubVector(&g, &a->v50, &s->v2B0);
        } else {
            vu0ApplyMatrix(&d, &s->m320, &a->v50);
            vu0SubVector(&g, &d, &s->v2B0);
        }
        r = vu0Distance(&g, (void *)0x700000C0);
        vu0ScaleVector(&e, &g, a->f4 / r);
        vu0AddVector(&s->v2C0, &s->v2C0, &e);
    }
    if (f & 0x200) {
        func_001C9020(s, a, 0x200);
    }
    if (f & 0x800) {
        func_001C9020(s, a, 0x800);
    }
}

/* swirl around the centre of force f (0x100 / 0x200 about z, 0x400 / 0x800 about y; the
 * centre through m320 when f2AC_1 is set): velocity += strength * frame step * the unit
 * tangent (h / |h|) */
//@ func_001C9020 0x1c9020
static void func_001C9020(FxSub *s, FxFrc *a, u32 f) {
    Vec e;  /* sp 0x60 down to 0x00 in declaration order */
    Vec ax;
    Vec d;
    Vec g;
    Vec h;
    Vec u;
    Vec t;
    Vec *c;
    f32 k;
    f32 r;
    if (SPR(int, 0xD68)) {
        k = SPR(f32, 0xD6C);
    } else {
        k = 1.0f;
    }
    /* the axis stores first: written after k / c, the 1.0f store is scheduled last */
    if (f == 0x100) {
        ax.x = 0.0f;
        ax.y = 0.0f;
        ax.z = 1.0f;
        ax.w = 0.0f;
        k *= a->fC;
        c = &a->v70;
    } else if (f == 0x400) {
        ax.x = 0.0f;
        ax.y = 1.0f;
        ax.z = 0.0f;
        ax.w = 0.0f;
        k *= a->f14;
        c = &a->v90;
    } else if (f == 0x200) {
        ax.x = 0.0f;
        ax.y = 0.0f;
        ax.z = 1.0f;
        ax.w = 0.0f;
        k *= a->f10;
        c = &a->v80;
    } else {
        ax.x = 0.0f;
        ax.y = 1.0f;
        ax.z = 0.0f;
        ax.w = 0.0f;
        k *= a->f18;
        c = &a->vA0;
    }
    if (s->f2AC_1) {
        vu0ApplyMatrix(&t, &s->m320, c);
        c = &t;
    }
    vu0SubVector(&d, c, &s->v2B0);
    vu0OuterProduct(&e, &ax, &d);
    d.y = 0.0f;
    vu0OuterProduct(&ax, &d, &e);
    vu0SubVector(&g, &s->v2B0, c);
    vu0OuterProduct(&h, &g, &ax);
    r = vu0Distance(&h, (void *)0x700000C0);
    vu0ScaleVector(&u, &h, k / r);
    vu0AddVector(&s->v2C0, &s->v2C0, &u);
}

/* double-evaluating float clamps in the include/macros.h-style `>` form (the MIN is evaluated
 * again for the MAX result): `c.le.s 1, x; bc1t` with 1.0 preset; a `<=` form gives bc1f + b */
#define FX_MIN(a, b) ((a) > (b) ? (b) : (a))
#define FX_MAX(a, b) ((a) > (b) ? (a) : (b))

/* chain 3, static: the frame-step (SPR 0xD6C) scaled version of func_001C87A0 */
//@ func_001C9260 0x1c9260
static int func_001C9260(FxSub *s, FxAnim *a, u32 f, Vec *d) {
    Vec t;
    Vec tmp;
    Vec *pos = &s->v2B0;
    Vec *vel = &s->v2C0;
    Vec *rot = &s->v2D0;
    Vec *spin = &s->v2E0;
    Vec *dc = &s->v300;
    if (f & 2) {
        vu0ScaleVector(&tmp, &a->v70, SPR(f32, 0xD6C));
        vu0AddVector(vel, vel, &tmp);
    }
    if (f & 0x100B) {
        vu0ScaleVector(&tmp, vel, SPR(f32, 0xD6C));
        vu0AddVector(pos, pos, &tmp);
    }
    if (f & 0x20) {
        vu0ScaleVector(&tmp, &a->vC0, SPR(f32, 0xD6C));
        vu0AddVector(spin, spin, &tmp);
    }
    if (d != NULL) {
        vu0AddVector(pos, pos, d);
    }
    if (f & 0xB0) {
        vu0ScaleVector(&tmp, spin, SPR(f32, 0xD6C));
        vu0AddVector(&t, rot, &tmp);
        rot->x = wrap_h(t.x);
        rot->y = wrap_h(t.y);
        rot->z = wrap_h(t.z);
    }
    if (f & 0x200) {
        if (s->f268 != NULL && s->f268->f10 != NULL) {
            vu0ScaleVector(&tmp, &s->f268->f10[s->f26C], SPR(f32, 0xD6C));
            vu0AddVector(dc, dc, &tmp);
        } else {
            vu0ScaleVector(&tmp, &a->v110, SPR(f32, 0xD6C));
            vu0AddVector(dc, dc, &a->v110);  /* the unscaled vector (as the original) */
        }
    }
    if (f & 0x200) {  /* tested again: tmp added a second time */
        vu0AddVector(dc, dc, &tmp);
    }
    if (f & 0xB00) {
        f32 x;
        vu0ScaleVector(&tmp, dc, SPR(f32, 0xD6C));
        x = s->v2F0.x + tmp.x;
        s->v2F0.x = FX_MAX(0.0f, FX_MIN(1.0f, x));
        x = s->v2F0.y + tmp.y;
        s->v2F0.y = FX_MAX(0.0f, FX_MIN(1.0f, x));
        x = s->v2F0.z + tmp.z;
        s->v2F0.z = FX_MAX(0.0f, FX_MIN(1.0f, x));
        x = s->v2F0.w + tmp.w;
        s->v2F0.w = FX_MAX(0.0f, FX_MIN(1.0f, x));
    }
    return 1;
}

/* func_001C8E10 scaled by the frame step SPR 0xD6C (as func_001C9260 is of func_001C87A0) */
//@ func_001C9780 0x1c9780
static void func_001C9780(FxSub *s, FxFrc *a, u32 f) {
    Vec d;  /* sp 0x40 / 0x30 / 0x20 / 0x10 */
    Vec e;
    Vec t;
    Vec u;
    if (f & 0x10) {
        if (!s->f2AC_1) {
            vu0ScaleVector(&u, &a->v30, SPR(f32, 0xD6C));
            vu0AddVector(&s->v2C0, &s->v2C0, &u);
        } else {
            vu0ApplyMatrix(&t, &s->m320, &a->v30);
            vu0ScaleVector(&u, &t, SPR(f32, 0xD6C));
            vu0AddVector(&s->v2C0, &s->v2C0, &u);
        }
    }
    if (f & 0x40) {
        f32 r;
        if (!s->f2AC_1) {
            vu0SubVector(&d, &a->v50, &s->v2B0);
        } else {
            vu0ApplyMatrix(&t, &s->m320, &a->v50);
            vu0SubVector(&d, &t, &s->v2B0);
        }
        r = vu0Distance(&d, (void *)0x700000C0);
        vu0ScaleVector(&e, &d, a->f4 * SPR(f32, 0xD6C) / r);
        vu0AddVector(&s->v2C0, &s->v2C0, &e);
    }
    if (f & 0x200) {
        func_001C9020(s, a, 0x200);
    }
    if (f & 0x800) {
        func_001C9020(s, a, 0x800);
    }
}

extern const u8 D_00378060[];
extern const u8 D_003780D0[];
extern void *D_0057E17C[];
static void func_001CB580(FxHdr *h, FxSub *s);
static void func_001CB770(FxSub *s);
static void func_001C9D30(FxNodeA *n, FxDef *d);
static Fx55F3A0 *func_001D1CE0(void);

/* starts entry i (an FxDef) of h's resource as a new FxNodeA at the a-list's tail: id / flags
 * from the alias table t (al) or the record, the texture-slot check, the frame (flag 0x10:
 * into the view matrix) and a trail for the groups 14 / 13 (the FxNodeB twin: func_001C9FE0) */
//@ func_001C99C0 0x1c99c0
static void func_001C99C0(FxHdr *h, FxDef *d, u32 i, int *al) {
    FxTbl *t = (FxTbl *)al;
    FxNodeA *n = (FxNodeA *)func_001D1CE0();
    if (n != NULL) {
        FxSub *s;
        n->prev = NULL;
        n->next = NULL;
        if (h->atail != NULL) {
            h->atail->next = n;
            n->prev = h->atail;
        } else {
            h->a = n;
        }
        h->atail = n;
        s = &n->sub;
        if (t != NULL && t->f14 != NULL) {
            s->f27C = t->f14[i];
        } else {
            s->f27C = d->anim.f0;
        }
        if (h->f34 & 0x80) {
            s->f27C = D_00378060[s->f27C];
        }
        {
            u8 c = D_003780D0[s->f27C];
            if (c != 0x11) {
                void *p = NULL;
                if (c >= 0xD && c <= 0x10) {
                    p = D_0057E17C[c];
                }
                if (p == NULL) {
                    s->f27C = 0;
                }
            }
        }
        if (t != NULL && t->f18 != NULL) {
            s->f270 = t->f18[i];
        } else {
            s->f270 = d->f0;
        }
        if (t != NULL && t->f1C != NULL) {
            s->f278 = t->f1C[i];
        } else {
            s->f278 = d->f4;
        }
        s->f274 = 0;
        s->f2AC_0 = 0;
        n->fC = d;
        s->f26C = i;
        s->f268 = t;
        func_001C9D30(n, d);
        func_001CB580(h, &n->sub);
        if (h->f34 & 0x10) {
            vu0ApplyMatrix(&s->v2B0, (Mat *)h->f50[SPR(int, 0x150)].m, &s->v2B0);
            vu0CopyMatrix(&s->m320, (Mat *)h->f50[SPR(int, 0x150)].m);
            vu0CopyVector(&s->m320.r[3], (void *)0x70000030);
            vu0ApplyMatrix(&s->v2C0, &s->m320, &s->v2C0);
            s->f2AC_1 = 1;
        } else {
            s->f2AC_1 = 0;
        }
        func_001CB770(s);
        if (SPR(int, 0xD60) == 0xE) {
            s->f2A4 = func_002ECC40(4, h->f50[SPR(int, 0x150)].m);
        } else if (SPR(int, 0xD60) == 0xD) {
            s->f2A4 = func_002ECC40(0x10, h->f50[SPR(int, 0x150)].m);
        } else {
            s->f2A4 = 0x30;
        }
    }
}

//@ func_001C9D30 0x1c9d30
static void func_001C9D30(FxNodeA *n, FxDef *d) {
    FxSub *s = &n->sub;
    FxAnim *a = &d->anim;
    func_001C7B10(s, a, n->sub.f270);
    func_001C7D40(s, a);
    func_001C7E30(s, a, NULL, 0, s->f278, 0);
    n->f0 = 0.0f;
    n->f8 = 0.0f;
    n->f4 = a->f14;
    if (n->f4 < 1.0f) {
        s->v2F0.w = 0.0f;
    }
    s->f2A0 = 1.0f;
}


/* steps one FxNodeA effect: keeps n / v / sub / anim in t5-t8 across the five static callees */
//@ func_001C9DC0 0x1c9dc0
static void func_001C9DC0(FxNodeA *n, Fx50 *v) {
    FxSub *s = &n->sub;
    FxAnim *a = &n->fC->anim;
    f32 k;
    /* n->f0 read at the end of each arm: the original loads f12 in the `b` delay slot and
     * before the join, then s->f270; passing n->f0 directly loads f270 first (3 bad) */
    if (SPR(int, 0xD68) != 0) {
        func_001C9260(s, a, s->f278, NULL);
        k = n->f0;
    } else {
        func_001C87A0(s, a, s->f278, NULL);
        k = n->f0;
    }
    func_001C8A70(s, a, &n->f4, &n->f8, s->f270, k);
    if (s->f270 & 1) {
        func_001C8C70(s, a);
    }
    if (s->f270 & 2) {
        func_001C8CF0(s, a);
    }
    if (SPR(int, 0xD68) != 0) {
        n->f0 += a->f10 * SPR(f32, 0xD6C);
    } else {
        n->f0 += a->f10;
    }
    if (s->f2A4 != 0x30) {
        func_002ECDB0(s->f2A4, v);
    }
}

//@ func_001C9ED0 0x1c9ed0
static void func_001C9ED0(FxLists *l, FxNodeA *n) {
    func_001CB6E0(l, &n->sub);
    if (n->sub.f2A4 != 0x30) {
        func_002ECD50(n->sub.f2A4);
    }
    if (l->a == n) {
        l->a = n->next;
        if (n->next != NULL) {
            n->next->prev = NULL;
        }
        if (l->atail == n) {
            l->atail = NULL;
        }
    } else if (l->atail == n) {
        l->atail = n->prev;
        l->atail->next = NULL;
    } else {
        n->prev->next = n->next;
        n->next->prev = n->prev;
    }
    func_001D1D90((Fx55F3A0 *)n);
}

//@ func_001C9F90 0x1c9f90
static void func_001C9F90(FxLists *l) {
    FxNodeA *n = l->a;
    while (n != NULL) {
        func_001C9ED0(l, n);
        n = n->next;
    }
}

static Fx526730 *func_001D1DB0(void);
/* FxLists.f60[SPR 0x150] as a matrix (its row 3 = position) */
#define FX_VM(l) ((Mat *)&(l)->f60[SPR(int, 0x150)])
typedef struct { Mat m; u8 pad40[0x10]; } Fx50m;   /* FxLists.f60[] element viewed as a matrix + 0x10 */
/* fx_rnd with the half range in a local and no base: "h - (step * k)" (func_001C9FE0) */
static inline f32 fx_rndh2(f32 r) {
    f32 h = 0.5f * r;
    int k = RAND_SP() % 0xFFFF;
    return (f32)h - (f32)((r / 65535.0f) * k);
}
//@ func_001C9FE0 0x1c9fe0
static void func_001C9FE0(FxLists *l, FxBfeObj *o, int i, u32 e, int *al) {
    FxTbl *t = (FxTbl *)al;
    FxAnim *a = &o->anim;
    u32 lf = l->f34;
    u32 f1 = o->f4;
    FxFrc *fr = (FxFrc *)((u8 *)o + 0x190);
    u32 f2;
    FxNodeB *n;

    if (t != NULL && t->f1C != NULL) {
        f2 = t->f1C[e];
    } else {
        f2 = o->f8;
    }
    n = (FxNodeB *)func_001D1DB0();
    if (n != NULL) {
        FxSub *s;
        int f;
        n->prev = NULL;
        n->next = NULL;
        if (l->btail != NULL) {
            l->btail->next = n;
            n->prev = l->btail;
        } else {
            l->b = n;
        }
        l->btail = n;
        s = &n->sub;
        if (t != NULL && t->f14 != NULL) {
            s->f27C = t->f14[e];
        } else {
            s->f27C = o->anim.f0;
        }
        if (lf & 0x80) {
            s->f27C = D_00378060[s->f27C];
        }
        {
            u8 c = D_003780D0[s->f27C];
            if (c != 0x11) {
                void *p = NULL;
                if (c >= 0xD && c <= 0x10) {
                    p = D_0057E17C[c];
                }
                if (p == NULL) {
                    s->f27C = 0;
                }
            }
        }
        if (l->f34 & 0x800000) {
            n->f24 = fx_rndh2(6.4f);
        } else if (l->f34 & 0x400000) {
            n->f24 = fx_rndh2(4.7f);
        }
        if (t != NULL && t->f18 != NULL) {
            f = t->f18[e];
            s->f270 = f;
        } else {
            f = o->f0;
            s->f270 = f;
        }
        s->f278 = f2;
        s->f274 = f1;
        s->f2AC_0 = 0;
        s->f2A0 = 1.0f;
        n->f10 = o;
        s->f26C = e;
        s->f268 = t;
        func_001C7B10(s, a, f);
        func_001C7D40(s, a);
        func_001C7E30(s, a, (FxPrm *)o, f1, f2, i);
        n->f0 = 0.0f;
        n->f4 = a->f14;
        n->f8 = 0.0f;
        if (f & 0x80) {
            n->fC = fx_rndc(o->f14, o->f18);
        } else {
            n->fC = o->f14;
            if (n->f4 < 1.0f && (f & 0x1C00)) {
                s->v2F0.w = 0.0f;
            }
        }
        if (f2 & 0x1000) {
            func_001C8660(s, fr, f1);
        }
        if (lf & 0x10) {
            if (lf & 0x2000) {
                s->v2B0.x += ((Fx50m *)l->f60)[SPR(int, 0x150)].m.r[3].x;
                s->v2B0.z += ((Fx50m *)l->f60)[SPR(int, 0x150)].m.r[3].z;
                s->v2B0.y += func_001FA700(&s->v2B0);
            } else {
                vu0ApplyMatrix(&s->v2B0, FX_VM(l), &s->v2B0);
            }
            vu0CopyMatrix(&s->m320, FX_VM(l));
            vu0CopyVector(&s->m320.r[3], (void *)0x70000030);
            vu0ApplyMatrix(&s->v2C0, &s->m320, &s->v2C0);
            s->f2AC_1 = 1;
        } else {
            s->f2AC_1 = 0;
        }
        func_001CB580((FxHdr *)l, &n->sub);
        func_001CB770(s);
        s->f2A4 = 0x30;
    }
}

f32 func_00136D30(f32 a);  /* sin / cos of a wrapped angle (FPU in, FPU out) */
/* abs.s through asm (as StgTexture's fabsf_ee) */
static inline f32 fx_abs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* swing step around c (= &s->v2C0, func_001CAC20): d = SPR 0xC0 with x = t * r and
 * y = c->y * (-0.8 - |t|), through the D_00364B60 matrix, + c (x, z), scaled by the SPR 0xD6C
 * factor, then one chain-3 step (k: frame-scaled) */
//@ func_001CA580 0x1ca580
static int func_001CA580(FxSub *s, FxAnim *a, Vec *c, u32 f, f32 ang, f32 r, int k) {  /* k last: with k before the floats the t0 copy leaves the bc1f delay slot */
    Vec d;
    f32 t = func_00136D30(wrap_h(ang));
    vu0CopyVector(&d, (void *)0x700000C0);
    d.x = t * r;
    d.y = c->y * (-0.8f + -1.0f * fx_abs(t));
    vu0ApplyMatrix(&d, D_00364B60, &d);
    d.x += c->x;
    d.z += c->z;
    vu0ScaleVector(&d, &d, SPR(f32, 0xD6C));
    if (k) {
        func_001C9260(s, a, f & ~0x100B, &d);
    } else {
        func_001C87A0(s, a, f & ~0x100B, &d);
    }
    return 0;
}

/* 1CA580 at 2.25x the angle, y factor -1.8 - |t|, no frame scaling */
//@ func_001CA730 0x1ca730
static int func_001CA730(FxSub *s, FxAnim *a, Vec *c, u32 f, f32 ang, f32 r, int k) {
    Vec d;
    f32 t = func_00136D30(wrap_h(2.25f * ang));
    vu0CopyVector(&d, (void *)0x700000C0);
    d.x = t * r;
    d.y = c->y * (-1.8f + -1.0f * fx_abs(t));
    vu0ApplyMatrix(&d, D_00364B60, &d);
    d.x += c->x;
    d.z += c->z;
    if (k) {
        func_001C9260(s, a, f & ~0x100B, &d);
    } else {
        func_001C87A0(s, a, f & ~0x100B, &d);
    }
    return 1;
}

extern Vec D_004849C0;  /* .bss positions (func_001CA8D0 / func_001CAB10 pick one by flag 0x80) */
extern Vec D_00484390;

/* FxSub fade cycle on f2A0 by flags of f274: 0x800000 = fading out (at 0: the record is moved
 * to 1500 from the target in xz, keeping its height above the ground, and starts fading in),
 * 0x1000000 = fading in, neither = start fading out once 1600 away from the target (xz) */
//@ func_001CA8D0 0x1ca8d0
static void func_001CA8D0(FxSub *s, u32 f) {
    Vec d;
    Vec *p = &s->v2B0;
    if (s->f274 & 0x800000) {
        s->f2A0 -= 0.04176667f;
        if (s->f2A0 <= 0.0f) {
            Vec *g;
            f32 h;
            s->f2A0 = 0.0f;
            s->f274 &= ~0x800000;
            s->f274 |= 0x1000000;
            if (f & 0x80) {
                g = &D_004849C0;
            } else {
                g = &D_00484390;
            }
            h = p->y - func_001FA700(p);
            vu0SubVector(&d, g, p);
            d.y = 0.0f;
            vu0Normalize(&d, &d);
            vu0ScaleVector(&d, &d, 1500.0f);
            vu0AddVector(p, g, &d);
            p->y = h + func_001FA700(p);
        }
    } else if (s->f274 & 0x1000000) {
        s->f2A0 += 0.04176667f;
        if (s->f2A0 >= 1.0f) {
            s->f2A0 = 1.0f;
            s->f274 &= ~0x1000000;
        }
    } else {
        Vec *g;
        if (f & 0x80) {
            g = &D_004849C0;
        } else {
            g = &D_00484390;
        }
        if (vu0Distance2XZ(&s->v2B0, g) >= 2560000.0f) {
            s->f274 |= 0x800000;
        }
    }
}

/* keeps FxSub.v2B0 within 1100 of the target in xz (pulls it back to 1000, y kept);
 * the local p is needed: the distance block gets its own `addiu v1, a0, 0x2B0` while p
 * (a2, set in the first delay slot) serves the rest; without p all uses share one register */
//@ func_001CAB10 0x1cab10
static void func_001CAB10(FxSub *s, int f) {
    Vec t;
    Vec *p = &s->v2B0;
    Vec *g;
    f32 y;
    if (f & 0x80) {
        g = &D_004849C0;
    } else {
        g = &D_00484390;
    }
    if (vu0Distance2XZ(&s->v2B0, g) < 1210000.0f) {
        return;
    }
    y = p->y;
    vu0SubVector(&t, g, p);
    t.y = 0.0f;
    vu0Normalize(&t, &t);
    vu0ScaleVector(&t, &t, 1000.0f);
    vu0AddVector(p, g, &t);
    p->y = y;
}

/* steps one FxNodeB effect (func_001C7210): the swing / chain step, the force step, the
 * fade or tether by l->f34, the anim, then the time (frame-scaled under SPR 0xD68) */
//@ func_001CAC20 0x1cac20
static void func_001CAC20(FxLists *l, FxNodeB *n) {
    FxSub *s = &n->sub;
    FxAnim *a = &((FxBfeObj *)n->f10)->anim;
    FxFrc *fr = (FxFrc *)((u8 *)n->f10 + 0x190);
    int fl = s->f270;
    u32 f1 = s->f274;
    u32 f2 = s->f278;
    int r;
    if (SPR(int, 0xD68) != 0) {
        if (l->f34 & 0xC00000) {
            if (l->f34 & 0x800000) {
                r = func_001CA580(s, a, &s->v2C0, f2, n->f0, n->f24, 1);
            } else if (l->f34 & 0x400000) {
                r = func_001CA730(s, a, &s->v2C0, f2, n->f0, n->f24, 1);
            }
        } else {
            if (f2) {
                func_001C9260(s, a, f2, NULL);
            }
            r = 1;
        }
        if ((f2 & 0x1000) && r) {
            func_001C9780(s, fr, f1);
        }
    } else {
        if (l->f34 & 0xC00000) {
            if (l->f34 & 0x800000) {
                r = func_001CA580(s, a, &s->v2C0, f2, n->f0, n->f24, 0);
            } else if (l->f34 & 0x400000) {
                r = func_001CA730(s, a, &s->v2C0, f2, n->f0, n->f24, 0);
            }
        } else {
            if (f2) {
                func_001C87A0(s, a, f2, NULL);
            }
            r = 1;
        }
        if ((f2 & 0x1000) && r) {
            func_001C8E10(s, fr, f1);
        }
    }
    if (l->f34 & 0x10000000) {
        if (l->f34 & 0x2000) {
            func_001CA8D0(s, l->f34);
        } else {
            func_001CAB10(s, l->f34);
        }
    }
    if (fl & 0x80) {
        func_001C8A70(s, a, NULL, NULL, fl, n->f0);
    } else {
        func_001C8A70(s, a, &n->f4, &n->f8, fl, n->f0);
    }
    if (fl & 1) {
        func_001C8C70(s, a);
    }
    if (fl & 2) {
        func_001C8CF0(s, a);
    }
    if (SPR(int, 0xD68) != 0) {
        n->f0 += n->fC * SPR(f32, 0xD6C);
    } else {
        n->f0 += n->fC;
    }
}

//@ func_001CAF30 0x1caf30
static void func_001CAF30(FxLists *l, FxNodeB *n) {
    func_001CB6E0(l, &n->sub);
    if (n->sub.f2A4 != 0x30) {
        func_002ECD50(n->sub.f2A4);
    }
    if (l->b == n) {
        l->b = n->next;
        if (n->next != NULL) {
            n->next->prev = NULL;
        }
        if (l->btail == n) {
            l->btail = NULL;
        }
    } else if (l->btail == n) {
        l->btail = n->prev;
        l->btail->next = NULL;
    } else {
        n->prev->next = n->next;
        n->next->prev = n->prev;
    }
    func_001D1E70((Fx526730 *)n);
}

//@ func_001CAFF0 0x1caff0
static void func_001CAFF0(FxLists *l) {
    FxNodeB *n = l->b;
    while (n != NULL) {
        func_001CAF30(l, n);
        n = n->next;
    }
}

static Fx524F30 *func_001D1E90(void);
/* a roll below n, 0 when n is 0 (the caller tests n too: two `beqz`); the roll first, so the
 * zero arm is laid out after it (`if (n == 0) return 0;` first inverts the branch) */
static inline int fx_rndn0(u32 n) {
    if (n != 0) {
        return RAND_SP() % n;
    }
    return 0;
}

/* start EFB entry i (a type-1 object o) of node h: a new c-list record (pool D_00524F30) with
 * life o->fC +- o->f10 / 2 (random), scaled by h->f40 / 4 (at most 4) with flag 0x1000, 1 in
 * group 1 while D_0039C56C is set */
//@ func_001CB040 0x1cb040
static void func_001CB040(FxHdr *h, FxBfeObj *o, u32 i, int *al) {
    u32 f = o->f4;
    Fx524F30 *n = func_001D1E90();
    if (n != NULL) {
        int t;
        n->prev = NULL;
        n->next = NULL;
        if (h->ctail != NULL) {
            h->ctail->next = n;
            n->prev = h->ctail;
        } else {
            h->c = n;
        }
        h->ctail = n;
        n->f14 = o;
        n->f0 = 0.0f;
        t = o->fC;
        n->f10 = o->f20;
        n->f28 = i;
        n->f2C = al;
        if (f & 0x100000) {
            n->fC = (f32)o->f1C;
        } else {
            n->fC = 0.0f;
        }
        if (o->f10 != 0) {
            int r = fx_rndn0(o->f10);
            if ((RAND_SP() & 1) && r / 2 < t) {
                t -= r / 2;
            } else {
                t += r / 2;
            }
        }
        if (h->f34 & 0x1000) {
            u32 k = h->f40;
            if (k > 4) {  /* sltiu at, k, 5 (`k >= 5` compares into a0) */
                k = 4;
            }
            t = (f32)t * ((f32)(int)k / 4.0f);
        }
        n->f4 = n->f8 = t;
        if (D_0039C56C && SPR(int, 0xD60) == 1) {
            n->f4 = n->f8 = 1;
        }
    }
}

static void func_001C9FE0(FxLists *l, FxBfeObj *o, int i, u32 e, int *al);  /* spawns one */

/* emitter step of a c-list record: while life f8 lasts, the rate f10 decays by o->f24 and the
 * accumulator fC gains by the o->f4 law (1 linear, 2 / 4 with the time f0); its whole part is
 * spawned through func_001C9FE0 (o->f1C at once with flag 0x100000) */
//@ func_001CB250 0x1cb250
static void func_001CB250(FxLists *l, Fx524F30 *n) {
    int i;
    FxBfeObj *o = n->f14;
    f32 dt = o->anim.f10;
    int k;
    if (SPR(int, 0xD68)) {
        dt *= SPR(f32, 0xD6C);
    }
    if (n->f8 > 0) {
        int c = n->f4;
        int lim;
        n->f10 *= o->f24;
        if (o->f4 & 0x100000) {
            lim = o->f1C;
        } else {
            lim = 1;
        }
        if (o->f4 & 1) {
            n->fC += c * dt;
        } else if (o->f4 & 2) {
            /* the factor in a local: `mul.s a, a, t` (in one expression the load goes first) */
            f32 a = (f32)(c * 2) * (dt * dt);
            n->fC += a * n->f0 / dt;
        } else if (o->f4 & 4) {
            f32 a = (f32)(c * 2) * (-1.0f * dt * dt);
            n->fC += a * n->f0 / dt;
            n->fC += 2.0f * c * dt;
        }
        k = (int)n->fC;
        if (k >= lim) {
            if (o->f4 & 0x100000) {
                k = lim;
            }
            n->fC -= k;
            n->f8 -= k;
        } else {
            k = 0;
        }
        if (n->f8 < 0) {
            k += n->f8;
        }
        for (i = 0; i < k; i++) {
            func_001C9FE0(l, o, i, n->f28, n->f2C);
        }
    }
    n->f0 += dt;
}

//@ func_001CB4A0 0x1cb4a0
static void func_001CB4A0(FxLists *l, Fx524F30 *n) {
    if (l->c == n) {
        l->c = n->next;
        if (n->next != NULL) {
            n->next->prev = NULL;
        }
        if (l->ctail == n) {
            l->ctail = NULL;
        }
    } else if (l->ctail == n) {
        l->ctail = n->prev;
        l->ctail->next = NULL;
    } else {
        n->prev->next = n->next;
        n->next->prev = n->prev;
    }
    func_001D1F40(n);
}

//@ func_001CB530 0x1cb530
static void func_001CB530(FxLists *l) {
    Fx524F30 *n = l->c;
    while (n != NULL) {
        func_001CB4A0(l, n);
        n = n->next;
    }
}

/* insert s into the header's d list: before the first entry with 0x40000 (h->f34 & 0x100), else
 * before the first entry of the same 0x10 flag, f27C id and 0x3FF0000 field; else append */
//@ func_001CB580 0x1cb580
static void func_001CB580(FxHdr *h, FxSub *s) {
    FxSub *tail;  /* declared before p, p before head: t0 / t2 / t1 as the original */
    FxSub *p;
    FxSub *head;
    s->prev = NULL;
    s->next = NULL;
    tail = h->dtail;
    if (tail != NULL) {
        if (h->f34 & 0x100) {
            head = h->d;
            for (p = head; p != NULL; p = p->next) {
                if (p->f270 & 0x40000) {
                    break;
                }
            }
        } else {
            /* three narrowing scans; each loop's own guard is the only NULL test */
            head = h->d;
            for (p = head; p != NULL; p = p->next) {
                if ((s->f270 & 0x10) == (p->f270 & 0x10)) {
                    break;
                }
            }
            for (; p != NULL; p = p->next) {
                if (s->f27C == p->f27C) {
                    break;
                }
            }
            for (; p != NULL; p = p->next) {
                if ((s->f270 & 0x3FF0000) == (p->f270 & 0x3FF0000)) {
                    break;
                }
            }
        }
        if (p == NULL) {
            tail->next = s;
            s->prev = h->dtail;
            h->dtail = s;
        } else if (p == head) {
            head->prev = s;
            s->next = h->d;
            h->d = s;
        } else {
            FxSub *q = p->prev;
            p->prev = s;
            s->next = p;
            s->prev = q;
            q->next = s;
        }
    } else {
        h->d = s;
        h->dtail = s;
        s->f2AC_2 = 1;
    }
}

//@ func_001CB6E0 0x1cb6e0
static void func_001CB6E0(FxLists *l, FxSub *n) {
    int h = n == l->d;
    int t = n == l->dtail;
    if (!h && !t) {
        n->prev->next = n->next;
        n->next->prev = n->prev;
    } else if (h && t) {
        l->d = NULL;
        l->dtail = NULL;
    } else if (h) {
        l->d = n->next;
        l->d->prev = NULL;
    } else if (t) {
        l->dtail = n->prev;
        l->dtail->next = NULL;
    }
}

/* per-view vertex block at FxView + 0x60 (func_001CC370), records of 0x30: corner k's UV at
 * o[k].s / .t (func_001CB930), RGBA in record 0 at 0x20 (func_001CC1C0), corner k's position
 * in o[k + 1].v (func_001CC370 fills corner 0 and copies it to 1..3, func_001CC290 scales
 * them by D_00377F10) - i.e. GIF-packed {ST, RGBA, XYZ} per corner from +0x10 */
typedef struct { Vec v; f32 s; f32 t; u8 pad18[8]; int c[4]; } FxVtx;
static void func_001CB930(FxSub *s, FxVtx *o, u32 f);
static void func_001CC1C0(FxVtx *o, FxSub *s, int f, f32 k);
static void func_001CC290(FxVtx *o, int f, f32 k);
#define FXV_W(v, o) (*(int *)((v)->b + (o)))  /* flag words at FxView + 0x50..0x5C */

/* builds a sprite's four corners in this frame's view block and copies them to the other frame's
   block */
//@ func_001CB770 0x1cb770
static void func_001CB770(FxSub *s) {
    u32 f = s->f270;
    int g = s->f274;
    int c = s->f278;
    FxView *v = &s->view[SPR(int, 0x150)];
    FxView *w = &s->view[SPR(int, 0x150) ^ 1];
    FxVtx *o = (FxVtx *)(v->b + 0x60);
    FxVtx *o2 = (FxVtx *)(w->b + 0x60);
    Vec *src, *dst;
    u32 i;
    f32 x, h;
    int *sc, *dc;
    Vec *dpos, *suv, *duv, *spos;  /* this order gives the registers */
    FXV_W(v, 0x50) = FXV_W(w, 0x50) = (f & 4) != 0;
    FXV_W(v, 0x54) = FXV_W(w, 0x54) = (f & 8) != 0;
    FXV_W(v, 0x58) = FXV_W(w, 0x58) = (g & 0x400000) != 0;
    FXV_W(v, 0x5C) = FXV_W(w, 0x5C) = (f & 0x80000000) != 0;
    src = &o[1].v;
    x = s->f290 / 2.0f;
    h = s->f294 / 2.0f;
    o[1].v.x = x;
    o[1].v.y = h;
    o[1].v.z = 0.0f;
    for (dst = &o[2].v, i = 1; i < 4; i++, dst += 3) {
        vu0CopyVector(dst, src);
    }
    func_001CB930(s, o, f);
    func_001CC1C0(o, s, c | 0x10A, s->f2A0);
    func_001CC290(o, f | 2, h);
    sc = o->c;
    dc = o2->c;
    spos = &o[1].v;
    suv = (Vec *)&o[0].s;
    dpos = &o2[1].v;
    duv = (Vec *)&o2[0].s;
    for (i = 0; i < 4; i++, spos += 3, dpos += 3, suv += 3, duv += 3, sc++, dc++) {
        vu0CopyVector(dpos, spos);
        vu0CopyVector(duv, suv);
        *dc = *sc;
    }
}

/* .rodata 0x40, corner signs (only func_001CC290); const: its loads are scheduled before the
 * field loads (a plain table loads the field first) */
extern const Vec D_00377F10[4];
extern const u8 D_00377EF0[];  /* .rodata 0x10: uv[] index of s per corner, 4 sets (only 1CB930) */
extern const u8 D_00377F00[];  /* .rodata 0x10: uv[] index of t per corner */
extern u8 D_00378140[];  /* .rodata 0x70: rows per texture id (also tu_00221B50) */
extern u8 D_003781B0[];  /* .rodata 0x70: columns per texture id (also tu_00221B50) */

/* chain 2, all static: func_001CC370 keeps t3-t8 / f4 live across the calls */
//@ func_001CB930 0x1cb930
static void func_001CB930(FxSub *s, FxVtx *o, u32 f) {
    f32 uv[4];
    int cols = D_003781B0[s->f27C];
    int rows = D_00378140[s->f27C];
    int n = (int)s->f298;
    int c = n % cols;
    int r = n / cols;
    int m;
    const u8 *a;
    const u8 *b;
    if (!(f & 0x4000000)) {
        uv[0] = (f32)c / (f32)cols;
        uv[1] = (f32)r / (f32)rows;
        uv[2] = (f32)(c + 1) / (f32)cols;
        uv[3] = (f32)(r + 1) / (f32)rows;
    } else {
        uv[0] = (f32)(c + 1) / (f32)cols;
        uv[1] = (f32)r / (f32)rows;
        uv[2] = (f32)c / (f32)cols;
        uv[3] = (f32)(r + 1) / (f32)rows;
    }
    if (!(f & 0x70000000)) {
        m = 0;
    } else if (f & 0x10000000) {
        m = 4;
    } else if (f & 0x20000000) {
        m = 8;
    } else if (f & 0x40000000) {
        m = 12;
    }
    a = D_00377EF0 + m;
    b = D_00377F00 + m;
    o[0].s = uv[a[0]];
    o[0].t = uv[b[0]];
    o[1].s = uv[a[1]];
    o[1].t = uv[b[1]];
    o[2].s = uv[a[2]];
    o[2].t = uv[b[2]];
    o[3].s = uv[a[3]];
    o[3].t = uv[b[3]];
}

/* look-at rotation rows of the sprite (m->r[3] = the SPR 0x30 vector) */
//@ func_001CBB90 0x1cbb90
static void func_001CBB90(FxSub *s, int g, Mat *m) {
    if (g & 0x40000) {
        vu0CopyVector(&m->r[1], &D_00377170);
        vu0SubVector(&m->r[0], &s->v2B0, &s->v310);
        vu0OuterProduct(&m->r[2], &m->r[0], &m->r[1]);
        vu0OuterProduct(&m->r[1], &m->r[0], &m->r[2]);
        vu0Normalize(&m->r[0], &m->r[0]);
        vu0Normalize(&m->r[1], &m->r[1]);
        vu0Normalize(&m->r[2], &m->r[2]);
        vu0CopyVector(&m->r[3], (void *)0x70000030);
    } else if (g & 0x80000) {
        vu0CopyVector(&m->r[1], &D_00377170);
        vu0SubVector(&m->r[2], &s->v2B0, &s->v310);
        vu0OuterProduct(&m->r[0], &m->r[2], &m->r[1]);
        vu0OuterProduct(&m->r[1], &m->r[0], &m->r[2]);
        vu0OuterProduct(&m->r[2], &m->r[1], &m->r[0]);
        vu0Normalize(&m->r[0], &m->r[0]);
        vu0Normalize(&m->r[1], &m->r[1]);
        vu0Normalize(&m->r[2], &m->r[2]);
        vu0CopyVector(&m->r[3], (void *)0x70000030);
    } else if (g & 0x200000) {
        vu0CopyVector(&m->r[1], (void *)0x700000C0);
        m->r[1].z = 1.0f;
        vu0SubVector(&m->r[0], &s->v2B0, &s->v310);
        vu0OuterProduct(&m->r[2], &m->r[0], &m->r[1]);
        vu0OuterProduct(&m->r[1], &m->r[2], &m->r[0]);
        vu0Normalize(&m->r[0], &m->r[0]);
        vu0Normalize(&m->r[1], &m->r[1]);
        vu0Normalize(&m->r[2], &m->r[2]);
        vu0CopyVector(&m->r[3], (void *)0x70000030);
    }
}

/* the view matrix at FxView + 0x10 */
//@ func_001CBF50 0x1cbf50
static void func_001CBF50(FxView *v, FxSub *s, int f, int g, Mat *m) {
    Mat b;
    Mat a;
    if (f & 0xC) {
        vu0Micro80(v->b + 0x10, (void *)0x70000000, s->v2D0.z);
        return;
    }
    if (g & 0x2C0000) {
        vu0Micro40(v->b + 0x10, &s->v2D0);
        vu0MulMatrix(v->b + 0x10, m, v->b + 0x10);
    } else if (SPR(int, 0xD60) == 6 || SPR(int, 0xD60) == 14) {
        vu0Micro80(v->b + 0x10, (void *)0x70000000, s->v2D0.z);
    } else if (g & 0x400000) {
        vu0Micro70(&a, (void *)0x70000000, s->f29C);
        vu0Micro60(&b, (void *)0x70000000, s->v2D0.x);
        vu0MulMatrix(&a, &a, &b);
        vu0ApplyMatrix(v->b + 0x20, &a, (void *)0x70000010);
    } else {
        vu0Micro40(v->b + 0x10, &s->v2D0);
    }
}

//@ func_001CC1C0 0x1cc1c0
static void func_001CC1C0(FxVtx *o, FxSub *s, int f, f32 k) {
    f32 a = k * s->v2F0.w;
    if (SPR(int, 0xD60) == 3) {
        o->c[0] = 0;
        o->c[1] = 0;
        o->c[2] = 0;
        o->c[3] = 0xFF;
    } else if (f & 0x10A) {
        int w = (int)(128.0f * a);
        o->c[0] = (int)(128.0f * s->v2F0.x);
        o->c[1] = (int)(128.0f * s->v2F0.y);
        o->c[2] = (int)(128.0f * s->v2F0.z);
        o->c[3] = w;
    } else {
        o->c[3] = (int)(128.0f * a);
    }
}

//@ func_001CC290 0x1cc290
static void func_001CC290(FxVtx *o, int f, f32 k) {
    u32 i;
    const Vec *t;
    for (i = 0, t = D_00377F10; i < 4; i++, o++, t++) {
        if (f & 2) {
            Vec *q;
            o[1].v.x *= t->x;
            q = &o[1].v;  /* a local: the later fields go through t1 = o + 0x30 */
            if (SPR(int, 0xD60) == 6 || SPR(int, 0xD60) == 14) {
                int b = 0xFFFE0;  /* stored as float bits through a stack word */
                q->y *= 0.54f * t->y;
                q->z = *(f32 *)&b;
            } else {
                q->y *= t->y;
            }
            if (f & 0x100) {
                q->y -= k;
            }
        }
    }
}

/* static: func_001CC4A0 keeps t9 live across the call; it keeps its own values in t3-t8 / f4
 * across the five static callees above */
//@ func_001CC370 0x1cc370
static void func_001CC370(FxView *v, FxSub *s) {
    FxVtx *o = (FxVtx *)(v->b + 0x60);
    int f = s->f270;
    int g = s->f274;
    int k = s->f278;
    Mat m;
    f32 h;
    if (f & 2) {
        u32 i;
        f32 x = s->f290 / 2.0f;  /* both halves before the stores (f294 read before them) */
        h = s->f294 / 2.0f;
        o[1].v.x = x;
        o[1].v.y = h;
        o[1].v.z = 0.0f;
        for (i = 1; i < 4; i++) {
            FxVtx *p = &o[i];  /* `&o[i + 1]` folds the +0x30 differently */
            vu0CopyVector(&p[1].v, &o[1].v);
        }
    }
    if (f & 1) {
        func_001CB930(s, o, f);
    }
    func_001CBB90(s, g, &m);
    func_001CBF50(v, s, f, g, &m);
    vu0CopyVector(v->b + 0x40, &s->v2B0);
    if (SPR(int, 0xD60) == 6 || SPR(int, 0xD60) == 14) {
        *(f32 *)(v->b + 0x48) = 0.0f;
    }
    func_001CC1C0(o, s, k, s->f2A0);
    func_001CC290(o, f, h);
}

//@ func_001CC4A0 0x1cc4a0
static void func_001CC4A0(FxHdr *h) {
    if (!(h->f38 & 0xC)) {
        FxNodeA *a;
        FxNodeB *b;
        /* a FxSub local: &n->sub first (a1), the view from it; it also puts b in s0 */
        for (a = h->a; a != NULL; a = a->next) {
            FxSub *s = &a->sub;
            func_001CC370(&s->view[SPR(int, 0x150)], s);
        }
        for (b = h->b; b != NULL; b = b->next) {
            FxSub *s = &b->sub;
            func_001CC370(&s->view[SPR(int, 0x150)], s);
        }
    }
}


/* the record's matrix for the current view (FxHdr.f50[SPR 0x150].m) from its owner position fF0
 * (y from func_001FA700 with flag 0x2000) and its direction: fF4 through micro 0x50, fF8 as the
 * look-at basis of func_001CE7B0; flags 0xC: position only */
//@ func_001CC550 0x1cc550
static void func_001CC550(void *a) {
    FxN2 *n = a;
    u32 f = n->f34;
    Vec *p;  /* before m: p s2, m s1 (m first swaps them) */
    Mat *m = (Mat *)((FxHdr *)n)->f50[SPR(int, 0x150)].m;
    Vec v;
    if (f & 0x2000) {
        p = &v;
        vu0CopyVector(p, n->fF0);
        p->y = func_001FA700(p);
    } else {
        p = n->fF0;
    }
    if (!(f & 0xC)) {
        if (n->fF8 == 0) {
            if (n->fF4 == 0) {
                vu0TransMatrix(m, (Mat *)0x70000000, p);
            } else {
                vu0Micro50(m, (void *)n->fF4, p);
            }
        } else {
            vu0CopyVector(&m->r[3], p);
            vu0CopyVector(&m->r[2], (void *)n->fF8);
            vu0Normalize(&m->r[2], &m->r[2]);
            vu0OuterProduct(&m->r[0], &m->r[2], &D_00364B20);
            vu0Normalize(&m->r[0], &m->r[0]);
            vu0OuterProduct(&m->r[1], &m->r[0], &m->r[2]);
            vu0Normalize(&m->r[1], &m->r[1]);
        }
    } else {
        vu0CopyVector(&m->r[3], p);
    }
}

/* billboard / offset steps of d by flags f: 0x10000 / 0x8000 = d times the scratchpad matrix
 * turned by pi/2 (micro 0x80) / pi (micro 0x70) with d's translation borrowed from it, then
 * m's restored; 0x200000 / 0x100000 = d times the scratchpad matrix moved to x 200 / 100 */
//@ func_001CC770 0x1cc770
static void func_001CC770(u32 f, Mat *d, Mat *m) {
    Mat t;
    if (f & 0x10000) {
        vu0Micro80(&t, (Mat *)0x70000000, 1.5707964f);
        vu0CopyVector(&d->r[3], (void *)0x70000030);
        vu0MulMatrix(d, d, &t);
        vu0CopyVector(&d->r[3], &m->r[3]);
    } else if (f & 0x8000) {
        vu0Micro70(&t, (Mat *)0x70000000, 3.1415927f);
        vu0CopyVector(&d->r[3], (void *)0x70000030);
        vu0MulMatrix(d, d, &t);
        vu0CopyVector(&d->r[3], &m->r[3]);
    }
    if (f & 0x200000) {
        vu0CopyMatrix(&t, (Mat *)0x70000000);
        t.r[3].x = 200.0f;
        t.r[3].y = 0.0f;
        t.r[3].z = 0.0f;
        t.r[3].w = 1.0f;
        vu0MulMatrix(d, d, &t);
    } else if (f & 0x100000) {
        vu0CopyMatrix(&t, (Mat *)0x70000000);
        t.r[3].x = 100.0f;
        t.r[3].y = 0.0f;
        t.r[3].z = 0.0f;
        t.r[3].w = 1.0f;
        vu0MulMatrix(d, d, &t);
    }
}

extern u8 D_00364BA0[];  /* .data 0x1A: offset set per Chara kind byte (func_001CCA20) */
extern Vec D_00364BC0[][3];  /* .data: offset vectors [set][side class] (func_001CCA20) */

/* attach matrix d to its owner's facing: basis from D_00377170 (up) and d's flattened z row,
 * position SPR 0x30, offset D_00364BC0[set of kind a][class of b] added to d->r[3]; rows 0..2
 * of d then become the SPR 0x00 matrix's. b outside 0xB..0xD leaves j unset (masked u8) */
//@ func_001CCA20 0x1cca20
static void func_001CCA20(Mat *d, u8 a, u8 b) {
    Mat m;
    Vec t;
    int k;  /* int: addiu for its constants, unmasked index (j is u8: daddiu, andi) */
    u8 j;
    if (a < 0x1A) {
        k = D_00364BA0[a];
    } else if (a == 0x2E) {
        k = 4;
    } else {
        k = 2;
    }
    if (b == 0xB) {
        j = 0;
    } else if (b == 0xD) {
        j = 1;
    } else if (b == 0xC) {
        j = 2;
    }
    vu0CopyVector(&m.r[1], &D_00377170);
    vu0CopyVector(&m.r[2], &d->r[2]);
    m.r[2].y = 0.0f;
    vu0Normalize(&m.r[2], &m.r[2]);
    vu0OuterProduct(&m.r[0], &m.r[2], &m.r[1]);
    vu0Normalize(&m.r[0], &m.r[0]);
    vu0CopyVector(&m.r[3], (void *)0x70000030);
    vu0ApplyMatrix(&t, &m, &D_00364BC0[k][j]);
    vu0AddVector(&d->r[3], &d->r[3], &t);
    vu0CopyVector(&d->r[0], (void *)0x70000000);
    vu0CopyVector(&d->r[1], (void *)0x70000010);
    vu0CopyVector(&d->r[2], (void *)0x70000020);
}

void *func_0014FBE0(int a, int k); /* keeps its view: the definition (tu_00147B30) has (T147Inst2 *p, u8 k); with it func_001CCC00 falls to 97.8% (batch 261) */
static void func_001CCA20(Mat *d, u8 a, u8 b);
static void func_001CC770(u32 f, Mat *d, Mat *m);

//@ func_001CCC00 0x1ccc00
static void func_001CCC00(FxLists *l) {
    Mat *d;  /* declared first: s2 (f s1) */
    u32 f = l->f34;
    Chara *o = l->fF0;
    /* the scratchpad matrix by default: shares the lui 0x7000 of the SPR read (v1) on the
     * path where o has no parts (an uninitialised m lands in v0) */
    Mat *m = (Mat *)0x70000000;
    d = (Mat *)((FxHdr *)l)->f50[SPR(int, 0x150)].m;
    if (o != NULL) {
        if (o->f11C != 0) {
            m = func_00169350(o, l->bF8);
        } else {
            l->f38 |= 8;
        }
    } else {
        m = func_0014FBE0(l->fF4, l->bF8);
    }
    if (!(f & 0xC)) {
        vu0CopyMatrix(d, m);
        if (f & 0x80000000) {
            func_001CCA20(d, o != NULL ? o->b118 : l->f105, l->bF8);
        } else if (f & 0x318000) {
            func_001CC770(f, d, m);
        }
    } else {
        vu0CopyVector(&d->r[3], &m->r[3]);
    }
    if (l->f34 & 0x20000) {
        d->r[3].y += -100.0f;
    }
}

/* static func_001CC4A0 (no v0 write, static callee only) keeps v0 live across the call, so the
 * mask takes v1 (reg_study) */
//@ func_001CCD70 0x1ccd70
static void func_001CCD70(void) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    FxN1 *a;
    FxN2 *b;
    FxLists *c;
    for (a = g->h1; a != NULL; a = a->next) {
        a->f38 &= ~0x11;
        func_001CC4A0((FxHdr *)a);
    }
    for (b = g->h2; b != NULL; b = b->next) {
        b->f38 &= ~0x11;
        func_001CC4A0((FxHdr *)b);
        if (!(b->f38 & 0xC) && !(b->f34 & 0x20000000)) {
            func_001CC550(b);
        }
    }
    for (c = g->h3; c != NULL; c = c->next) {
        c->f38 &= ~0x11;
        func_001CC4A0((FxHdr *)c);
        if (!(c->f38 & 0xC)) {
            func_001CCC00(c);
        }
    }
}

extern int D_0057EA24[];  /* .bss, group 5 / 8 words (func_001CCEA0 / 1CD000) */
extern int D_0057EA30[];
/* draw group k if its "has nodes" word w is set (func_001CD4E0 written as a macro) */
#define FX_DRAW_GRP(w, k) if (w[0]) { SPR(int, 0xD60) = (k); func_001CCD70(); }

//@ func_001CCEA0 0x1ccea0
static void func_001CCEA0(void) {
    func_0025C1A0();
    FX_DRAW_GRP(D_0057EA24, 5);
    FX_DRAW_GRP(D_0057EA18, 2);
    FX_DRAW_GRP(D_0057EA10, 0);
    FX_DRAW_GRP(D_0057EA14, 1);
    FX_DRAW_GRP(D_0057EA44, 13);
    FX_DRAW_GRP(D_0057EA28, 6);
    FX_DRAW_GRP(D_0057EA38, 10);
    FX_DRAW_GRP(D_0057EA48, 14);
    FX_DRAW_GRP(D_0057EA20, 4);
    FX_DRAW_GRP(D_0057EA1C, 3);
}

//@ func_001CD000 0x1cd000
static void func_001CD000(void) {
    func_0025C1A0();
    FX_DRAW_GRP(D_0057EA24, 5);
    FX_DRAW_GRP(D_0057EA2C, 7);
    FX_DRAW_GRP(D_0057EA34, 9);
    FX_DRAW_GRP(D_0057EA30, 8);
    FX_DRAW_GRP(D_0057EA18, 2);
    FX_DRAW_GRP(D_0057EA10, 0);
    FX_DRAW_GRP(D_0057EA14, 1);
    FX_DRAW_GRP(D_0057EA44, 13);
    FX_DRAW_GRP(D_0057EA28, 6);
    FX_DRAW_GRP(D_0057EA38, 10);
    FX_DRAW_GRP(D_0057EA48, 14);
    FX_DRAW_GRP(D_0057EA20, 4);
    FX_DRAW_GRP(D_0057EA1C, 3);
}

//@ func_001CD1C0 0x1cd1c0
static void func_001CD1C0(void) {
    func_0025C1A0();
    FX_DRAW_GRP(D_0057EA2C, 7);
    FX_DRAW_GRP(D_0057EA30, 8);
    FX_DRAW_GRP(D_0057EA18, 2);
    FX_DRAW_GRP(D_0057EA10, 0);
    FX_DRAW_GRP(D_0057EA14, 1);
    FX_DRAW_GRP(D_0057EA44, 13);
    FX_DRAW_GRP(D_0057EA24, 5);
    FX_DRAW_GRP(D_0057EA34, 9);
    FX_DRAW_GRP(D_0057EA28, 6);
    FX_DRAW_GRP(D_0057EA38, 10);
    FX_DRAW_GRP(D_0057EA48, 14);
    FX_DRAW_GRP(D_0057EA20, 4);
    FX_DRAW_GRP(D_0057EA1C, 3);
}

//@ func_001CD380 0x1cd380
static void func_001CD380(void) {
    func_0025C1A0();
    FX_DRAW_GRP(D_0057EA34, 9);
    FX_DRAW_GRP(D_0057EA18, 2);
    FX_DRAW_GRP(D_0057EA10, 0);
    FX_DRAW_GRP(D_0057EA14, 1);
    FX_DRAW_GRP(D_0057EA44, 13);
    FX_DRAW_GRP(D_0057EA28, 6);
    FX_DRAW_GRP(D_0057EA38, 10);
    FX_DRAW_GRP(D_0057EA48, 14);
    FX_DRAW_GRP(D_0057EA20, 4);
    FX_DRAW_GRP(D_0057EA1C, 3);
}

//@ func_001CD4E0 0x1cd4e0
static void func_001CD4E0(void) {
    if (D_0057EA18[0]) {
        SPR(int, 0xD60) = 2;
        func_001CCD70();
    }
    if (D_0057EA20[0]) {
        SPR(int, 0xD60) = 4;
        func_001CCD70();
    }
    if (D_0057EA38[0]) {
        SPR(int, 0xD60) = 10;
        func_001CCD70();
    }
    if (D_0057EA3C[0]) {
        SPR(int, 0xD60) = 11;
        func_001CCD70();
    }
    if (D_0057EA40[0]) {
        SPR(int, 0xD60) = 12;
        func_001CCD70();
    }
}

static void func_001CDAA0(int id, FxHdr *h, int m);  /* defined below */
static Fx5743A0 *func_001D1C10(void);
/* view k's matrix block copied to the other view's (FxHdr.f50[k].m -> f50[k ^ 1].m); SPR read
 * twice (CSE'd): an `int k` local gives k in a0 instead of a1 (20 bad), batch 35 */
#define FX_VIEW_COPY(h) \
    vu0CopyMatrix(((FxHdr *)(h))->f50[SPR(int, 0x150) ^ 1].m, ((FxHdr *)(h))->f50[SPR(int, 0x150)].m)
int func_00249D30(u8 side);  /* 0 = no room for a new effect on this side [I] */
void func_00249D60(u8 side, FxLists *l);
/* per side (Chara.f14E): the 8 FxLists effects registered through func_00249D60 */
typedef struct { u8 pad0[0x50]; FxLists *l[8]; } Fx59AB28;
extern Fx59AB28 D_0059AB28[];  /* .bss, 0x70 each */
/* append l to the group's h3 list */
#define FX_LINK3(g, n) { (g)->t3->next = (n); (n)->prev = (g)->t3; (g)->t3 = (n); (n)->next = NULL; }
/* fading in or out: a preset flag cleared by the two tests, on the record pointer (`li 1` hoisted
 * out of the loop, `daddu t0, a2` in the first delay slot); a u32-flags parameter is if-converted
 * to sltu, `return a || b` too */
static inline int fx_l_fading(FxLists *e) {
    int t = 1;
    if (!(e->f34 & 0x400) && !(e->f34 & 0x800)) {
        t = 0;
    }
    return t;
}

/* new FxLists effect id for owner o (or the fallback id a2 without an owner): with f, only when
 * the side has room and no live copy of (id, b) is registered there, and the record is then
 * registered on the side */
//@ func_001CD5A0 0x1cd5a0
static int func_001CD5A0(int id, Chara *o, int a2, int b, int c, int f) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    FxLists *l = NULL;
    int r = 1;
    if ((u32)b < 0x2E && fx_res(id) != NULL) {
        if (f && o != NULL) {
            r = func_00249D30(o->f14E);
        }
        if (o != NULL) {
            if (o->f11C == 0) {
                r = 0;
            }
        } else if (a2 == 0) {
            r = 0;
        }
        if (r) {
            if (o != NULL && f) {
                u32 i;
                for (i = 0; i < 8; i++) {
                    FxLists *e = D_0059AB28[o->f14E].l[i];
                    if (e != NULL && e->fF8 == b && e->f24 == id && !(e->f38 & 0xC)) {
                        if (!fx_l_fading(e)) {
                            r = 0;
                        }
                    }
                }
            }
            l = NULL;
            if (r) {
                l = func_001D1C10();
                if (l != NULL) {
                    l->fF0 = o;
                    l->fF4 = a2;
                    l->fF8 = b;
                    l->fFC = f;
                    l->f34 = c;
                    func_001CDAA0(id, (FxHdr *)l, c & 0x10);
                    if (c & 0x4000) {
                        ((FxHdr *)l)->f3C = -1;
                        l->f34 &= ~0x4000;
                    }
                    func_001CCC00(l);
                    FX_VIEW_COPY(l);
                    FX_LINK3(g, l);
                    if (f) {
                        func_00249D60(o->f14E, l);
                    }
                }
            }
        }
    }
    return (int)l;
}

//@ func_001CD830 0x1cd830
static int func_001CD830(int id, int f, int id2, int o) {
    int r = 1;
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    FxN1 *n = g->h1;
    while (n != NULL) {
        if (n->f24 == id && n->f104 == o) {
            if (n->f28 < 0.2f) {
                r = 0;
            } else {
                n->f34 |= 0x800;
            }
        }
        if (f && n->f24 == id2) {
            n->f34 |= 0x800;
            break;
        }
        n = n->next;
    }
    return r;
}

extern Vec D_00484390;  /* .bss: player 1's position (in the D_00484300 block, + 0x90) */
extern Vec D_004849C0;  /* .bss: player 2's position (D_00484930 + 0x90) */
typedef struct { s8 b0 : 1; s8 b1 : 1; s8 pad : 6; } FxBits8;
extern FxBits8 D_00484B18[];  /* .bss: bit 1 = player 2 present (an array: lui, not gp) */

/* 1 when player 1 (or, with bit 1 of D_00484B18, player 2) is within nr of p, or within fr
 * unless the 0..99 roll is below pct (squared distances with y zeroed); the test is written out
 * twice (a float-returning VU0 helper does not inline inside another inline) */
//@ func_001CD8E0 0x1cd8e0
static int func_001CD8E0(Vec *p, int pct, f32 nr, f32 fr) {
    Vec a;
    Vec b;
    int r = 0;
    f32 d;
    Vec *q = &D_00484390;  /* a local source pointer: its %lo is set before &a (guide 7) */
    vu0CopyVector(&a, q);
    vu0CopyVector(&b, p);
    a.y = 0.0f;
    b.y = 0.0f;
    d = vu0Distance2(&a, &b);
    if (d < nr) {
        r = 1;
    } else if (d < fr) {
        if (RAND_SP() % 100 >= pct) {
            r = 1;
        }
    }
    if (D_00484B18[0].b1 && !r) {
        vu0CopyVector(&a, &D_004849C0);
        a.y = 0.0f;
        d = vu0Distance2(&a, &b);
        if (d < nr) {
            r = 1;
        } else if (d < fr) {
            if (RAND_SP() % 100 >= pct) {
                r = 1;
            }
        }
    }
    return r;
}

/* static (batch 35): func_001CEE10 keeps its flags in t1 across the call (callers: only
 * effect.c - 1CD5A0 / 1CE5A0 asm, 1CEB30 / 1CECA0 / 1CEE10) */
//@ func_001CDAA0 0x1cdaa0
static void func_001CDAA0(int id, FxHdr *h, int m) {
    h->f28 = 0.0f;
    h->f20 = D_0057E1C0[id];
    h->f24 = id;
    h->f3C = 0;
    h->f2C = 1.0f;
    h->f40 = 1;
    h->f48 = 0;
    h->f4C = 0;
    h->f38 = 1;
    h->a = NULL;
    h->atail = NULL;
    h->b = NULL;
    h->btail = NULL;
    h->c = NULL;
    h->ctail = NULL;
    h->d = NULL;
    h->dtail = NULL;
    if (m) {
        vu0UnitMatrix(h->f50[0].m);
        vu0UnitMatrix(h->f50[1].m);
    }
}

/* bounds-checked clear of a D_0057E0B0 slot (an int-parameter inline: slti in the loop) */
static inline void fx_slot_clr(int k) {
    if (k < 0x3F) {
        D_0057E0B0[k] = NULL;
    }
}

//@ func_001CDB60 0x1cdb60
void func_001CDB60(void) {
    u32 i;
    D_0039C588 = NULL;
    D_0039C584 = NULL;
    D_0039C580 = NULL;
    D_0039C57C = NULL;
    D_0039C578 = NULL;
    D_0039C574 = NULL;
    D_0039C520 = 0;
    func_00102FD0(0);
    D_0039C57C = func_001026A0(1, 0x394, NULL, 1, 0, 0, D_00377F80, 4600);
    D_0039C578 = func_001026A0(1, 0x395, NULL, 1, 0, 0, D_00377F80, 4601);
    D_0039C574 = func_001026A0(1, 0x396, NULL, 1, 0, 0, D_00377F80, 4602);
    func_00102FD0(1);
    for (i = 0; i < 0x3F; i++) {
        fx_slot_clr(i);
    }
    func_001D2130();
    func_001D2430();
}

//@ func_001CDC70 0x1cdc70
void func_001CDC70(void) {
    u32 i;
    func_00102FD0(0);
    if (D_0039C57C != NULL) {
        func_00102E90(D_0039C57C);
        D_0039C57C = NULL;
    }
    for (i = 0; i < 4; i++) {
        if (D_0057E7C0[i] != NULL) {
            func_00102E90(D_0057E7C0[i]);
            D_0057E7C0[i] = NULL;
        }
    }
    func_00102FD0(1);
    if (D_0039C588 != NULL) {
        func_00102E90(D_0039C588);
        D_0039C588 = NULL;
    }
}

/* the size of LINKDATA file idx rounded up to 0x800 (a signed division: `bgez; sra`) */
static inline int fx_sz(int idx) {
    return ((int)func_00102650(1, idx) + 0x7FF) / 0x800 * 0x800;
}

/* loads the effect files of the stage (once, D_0039C520): the per-player pair (0x3E9 / 0x3EA +
   chara * 2), the four pairs of mode 3, file 0x398 (modes 2 / 3) or the stage's three files in
   one 0x800-rounded buffer. Matching forms: `int s; u32 i;` in that order, the pair record
   through `D_005BE140 + (int)i * 0x30 + 0x2E5D` (rule (B)), the stage record through a block
   pointer (DistantView's form), the buffer passed as `buf` (D_0039C588 sign-extends it) */
//@ func_001CDD10 0x1cdd10
void func_001CDD10(int a) {
    int s;
    u32 i;
    s = 0;
    if (D_0039C520 == 0) {
        D_0057E7C0[0] = NULL;
        D_0039C518 = 0;
        D_0057E7C0[1] = NULL;
        D_0057E7C0[2] = NULL;
        D_0057E7C0[3] = NULL;
        func_00102FD0(0);
        if (D_004E2DC0[0] != 3) {
            for (i = 9; i < 0xD; i++) {
                if (i == 0xB) {
                    s = 1;
                }
                if (s == 0 || (D_004E2F70[0] & 2)) {
                    D_0057E7C0[i - 9] = func_001026A0(1, ((i - 9) & 1) + 0x3E9 + D_004DEAB0.pl[s].chara * 2, NULL, a, 0, 0, D_00377F80, 4688);
                }
            }
        }
        D_00524CA0[0].a = NULL;
        D_00524CA0[0].b = NULL;
        D_00524CA0[1].a = NULL;
        D_00524CA0[1].b = NULL;
        D_00524CA0[2].a = NULL;
        D_00524CA0[2].b = NULL;
        D_00524CA0[3].a = NULL;
        D_00524CA0[3].b = NULL;
        func_00102FD0(1);
        if (D_004E2DC0[0] == 3) {
            FxTexPair *p;
            D_0039C588 = func_001026A0(1, 0x398, NULL, a, 0, 0, D_00377F80, 4705);
            D_0039C584 = NULL;
            D_0039C580 = NULL;
            for (i = 0, p = D_00524CA0; i < 4; i++, p++) {
                u8 *b = D_005BE140 + (int)i * 0x30 + 0x2E5D;
                p->a = func_001026A0(1, b[0] * 2 + 0x3E9, NULL, a, 0, 0, D_00377F80, 4711);
                p->b = func_001026A0(1, b[0] * 2 + 0x3EA, NULL, a, 0, 0, D_00377F80, 4712);
            }
        } else if (D_004E2DC0[0] == 2) {
            D_0039C588 = func_001026A0(1, 0x398, NULL, a, 0, 0, D_00377F80, 4718);
            D_0039C584 = NULL;
            D_0039C580 = NULL;
        } else {
            int k;
            int n1;
            int n2;
            int n3;
            int s1;
            int s2;
            int s3;
            u8 *buf;
            k = stg_cur();
            if (D_004E2DC0[0] == 2) {
                k = 0x54;
            } else if (D_004E2DC0[0] == 3) {
                k = 0x55;
            }
            {
                Info64 *r = &D_004C7844[0][k];
                k = r->f2;
            }
            if (D_004E2F70[0] & 2) {
                n1 = k + 0x3B5;
                s1 = fx_sz(n1);
                D_0039C518 = 1;
            } else {
                n1 = k + 0x399;
                s1 = fx_sz(n1);
            }
            n2 = D_004E2DF0[0] + 0x3CF;
            s2 = fx_sz(n2);
            if (D_004E2F70[0] & 2) {
                n3 = D_004E2E38[0] + 0x3CF;
                s3 = fx_sz(n3);
            } else {
                n3 = 0xA65;
                s3 = 0;
            }
            buf = func_00102D80(0x40, s3 + (s1 + s2));
            D_0039C588 = buf;
            D_0039C584 = buf + s1;
            if (s3 != 0) {
                D_0039C580 = (u8 *)D_0039C584 + s2;
            }
            func_001026A0(1, n1, buf, a, 0, 0, D_00377F80, 4780);
            func_001026A0(1, n2, D_0039C584, a, 0, 0, D_00377F80, 4781);
            if (s3 != 0) {
                func_001026A0(1, n3, D_0039C580, a, 0, 0, D_00377F80, 4785);
            } else {
                D_0039C580 = NULL;
            }
        }
    }
    func_001C6AB0();
}

static void func_001D22F0(void);

//@ func_001CE200 0x1ce200
void func_001CE200(void) {
    u32 i;
    func_001C6870();
    if (D_0039C520 == 0) {
        for (i = 13; i < 17; i++) {
            fx_tex_clr(i);
        }
        func_001D22F0();
        for (i = 0; i < 0x17E; i++) {
            fx_res_set(i, NULL);
        }
        func_001C6780();
        if (D_0039C584 != NULL) {
            int k = D_004E2DF0[0] + 0x164;
            fx_res_set(k, D_0039C584);
            func_001CF4E0(k);
            D_0039C584 = NULL;
        }
        if (D_0039C580 != NULL) {
            int k = D_004E2E38[0] + 0x164;
            fx_res_set(k, D_0039C580);
            func_001CF4E0(k);
            D_0039C580 = NULL;
        }
        D_0039C520 = 1;
    }
}

//@ func_001CE350 0x1ce350
void func_001CE350(void) {
    u32 i;
    FxTexPair *p;
    func_001C6AB0();
    func_001C6870();
    for (i = 0, p = D_00524CA0; i < 4; i++, p++) {
        /* (int)i: with the u32 index MWCC makes the row address an IV (one more s-register) */
        u8 *b = D_005BE140 + (int)i * 0x30;
        /* the shift as its own statement stays in the loop (only the const loads are hoisted);
         * `D[0] << 5` inline is hoisted too */
        if (b[0x2E5D] == D_004E2DF0[0]) {
            int v = D_003782B4[0];
            v <<= 5;
            func_001077F0(p->a, v, 0);
            v = D_003782B8[0];
            v <<= 5;
            func_001077F0(p->b, v, 0);
        } else if (b[0x2E5D] == D_004E2DF0[0]) {
            int v = D_003782BC[0];
            v <<= 5;
            func_001077F0(p->a, v, 0);
            v = D_003782C0[0];
            v <<= 5;
            func_001077F0(p->b, v, 0);
        }
    }
}

//@ func_001CE460 0x1ce460
void func_001CE460(void) {
    func_001C6870();
}

//@ func_001CE480 0x1ce480
void func_001CE480(void) {
    u32 i;
    FxTexPair *p;
    func_00102FD0(0);
    for (i = 0; i < 4; i++) {
        if (D_0057E7C0[i] != NULL) {
            func_00102E90(D_0057E7C0[i]);
            D_0057E7C0[i] = NULL;
        }
    }
    func_00102FD0(1);
    if (D_0039C588 != NULL) {
        func_00102E90(D_0039C588);
        D_0039C588 = NULL;
    }
    for (i = 0, p = D_00524CA0; i < 4; i++, p++) {
        if (p->a != NULL) {
            func_00102E90(p->a);
            p->a = NULL;
        }
        if (p->b != NULL) {
            func_00102E90(p->b);
            p->b = NULL;
        }
    }
    D_0039C584 = NULL;
    D_0039C580 = NULL;
    for (i = 0; i < 0x17E; i++) {
        fx_res_set(i, NULL);
    }
    D_0039C520 = 0;
}

static Fx579BA0 *func_001D1A70(void);
/* append n to the group's h1 list */
#define FX_LINK1(g, n) { (g)->t1->next = (n); (n)->prev = (g)->t1; (g)->t1 = (n); (n)->next = NULL; }

/* new FxN1 drawing resource id with matrix m (both views); the record is returned only with
 * flag 1 (otherwise 0 although it stays linked) */
//@ func_001CE5A0 0x1ce5a0
int func_001CE5A0(int id, Mat *m, int c) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    FxN1 *n = NULL;
    if (m != NULL && fx_res(id) != NULL) {
        n = (FxN1 *)func_001D1A70();
        if (n != NULL) {
            if (c & 0x20000) {
                m->r[3].y += -100.0f;
            }
            vu0CopyMatrix(((FxHdr *)n)->f50[0].m, m);
            vu0CopyMatrix(((FxHdr *)n)->f50[1].m, m);
            n->f34 = c;
            n->f100 = 0xFF;
            n->f104 = 0;
            n->f108 = 5;
            func_001CDAA0(id, (FxHdr *)n, c & 0x10);
            if (c & 0x4000) {
                n->f3C = -1;
                n->f34 &= ~0x4000;
            }
            FX_LINK1(g, n);
        }
    }
    if (!(c & 1) && n != NULL) {
        n = NULL;
    }
    return (int)n;
}

//@ func_001CE720 0x1ce720
int func_001CE720(int p, Vec *pos, Vec *dir, int x) {
    Mat m;
    int r = 0;
    if (pos != NULL) {
        if (dir == NULL) {
            vu0TransMatrix(&m, (Mat *)0x70000000, pos);
        } else {
            vu0Micro50(&m, dir, pos);
        }
        r = func_001CE5A0(p, &m, x);
    }
    return r;
}

/* D_00364B20: declared at the top */

/* 1CE720 with the basis built from dir: r[2] = |dir|, r[0] = |r[2] x D_00364B20|,
 * r[1] = |r[0] x r[2]|, r[3] = pos */
//@ func_001CE7B0 0x1ce7b0
int func_001CE7B0(int p, Vec *pos, Vec *dir, int x) {
    Mat m;
    int r = 0;
    if (pos != NULL) {
        if (dir == NULL) {
            vu0TransMatrix(&m, (Mat *)0x70000000, pos);
        } else {
            vu0CopyVector(&m.r[3], pos);
            vu0Normalize(&m.r[2], dir);
            vu0OuterProduct(&m.r[0], &m.r[2], &D_00364B20);
            vu0OuterProduct(&m.r[1], &m.r[0], &m.r[2]);
            vu0Normalize(&m.r[0], &m.r[0]);
            vu0Normalize(&m.r[1], &m.r[1]);
        }
        r = func_001CE5A0(p, &m, x);
    }
    return r;
}

extern u32 D_0039C51C;  /* .sbss, next of the 5 D_00524CC0 slots (func_001CE920) */

/* func_001CE7B0 for character o, once func_001CD830 / func_001CF3D0 allow it; the ids of the
 * first two groups keep their record in the rotating D_00524CC0 slots (the previous holder is
 * flagged 0x800). f / id2 / s are left unset by some cases (the original passes whatever the
 * argument registers hold) */
//@ func_001CE920 0x1ce920
void func_001CE920(int id, Vec *pos, Vec *dir, int x, int o) {
    int f;
    int id2;
    int s;
    int r;
    FxN1 *n;
    switch (id) {
    case 4: case 0x55: case 0x56:
        f = 0;
        s = 1;
        break;
    case 1: case 2: case 0x4D: case 0x4E: case 0x53: case 0x54: case 0x50: case 0x52: case 0xED:
    case 5:
        f = 0;
        s = 0;
        break;
    case 3:
        id2 = 4;
        s = 1;
        break;
    }
    r = func_001CD830(id, f, id2, o);
    if (r != 0) {
        r = func_001CF3D0(0, pos);
    }
    if (r != 0) {
        if (func_0016B230(&D_00484350[o])) {
            x |= 0x200;
        }
        n = (FxN1 *)func_001CE7B0(id, pos, dir, x | 1);
        if (n != NULL) {
            n->f104 = o;
            n->f34 &= ~1;
            if (s) {
                n->f108 = D_0039C51C;
                if (D_00524CC0[D_0039C51C] != NULL) {
                    D_00524CC0[D_0039C51C]->f34 |= 0x800;
                }
                D_00524CC0[D_0039C51C] = n;
                D_0039C51C = (D_0039C51C + 1) % 5;
            }
        }
    }
}

static Fx5765A0 *func_001D1B40(void);
/* FX_VIEW_COPY: defined above func_001CD5A0 */
/* append n to the group's h2 list */
#define FX_LINK2(g, n) { (g)->t2->next = (n); (n)->prev = (g)->t2; (g)->t2 = (n); (n)->next = NULL; }

//@ func_001CEB30 0x1ceb30
int func_001CEB30(int id, void *a, void *b, int c) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    FxN2 *n = NULL;
    if (a != NULL && fx_res(id) != NULL) {
        n = (FxN2 *)func_001D1B40();
        if (n != NULL) {
            n->fF0 = a;
            n->fF4 = (int)b;
            n->fF8 = 0;
            n->f110 = 0x40;
            n->f114 = 0x40;
            n->f34 = c;
            func_001CDAA0(id, (FxHdr *)n, c & 0x10);
            if (c & 0x4000) {
                n->f3C = -1;
                n->f34 &= ~0x4000;
            }
            func_001CC550(n);
            FX_VIEW_COPY(n);
            FX_LINK2(g, n);
        }
    }
    return (int)n;
}

//@ func_001CECA0 0x1ceca0
int func_001CECA0(int id, void *a, void *b, int c) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    FxN2 *n = NULL;
    if (a != NULL && fx_res(id) != NULL) {
        n = (FxN2 *)func_001D1B40();
        if (n != NULL) {
            n->fF0 = a;
            n->fF4 = 0;
            n->fF8 = (int)b;
            n->f110 = 0x40;
            n->f114 = 0x40;
            n->f34 = c;
            func_001CDAA0(id, (FxHdr *)n, c & 0x10);
            if (c & 0x4000) {
                n->f3C = -1;
                n->f34 &= ~0x4000;
            }
            func_001CC550(n);
            FX_VIEW_COPY(n);
            FX_LINK2(g, n);
        }
    }
    return (int)n;
}

/* (re)start the caller-owned record n (not pooled: 0x8000000); a running one gets f38 |= 8 */
//@ func_001CEE10 0x1cee10
void func_001CEE10(FxN2 *n, int id, void *a, int b, int c) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    if (n->used == 0) {
        c |= 0x8000000;
        if (a != NULL && fx_res(id) != NULL && n != NULL) {
            n->used = 1;
            n->fF0 = a;
            n->fF4 = b;
            n->fF8 = 0;
            n->f110 = 0x40;
            n->f114 = 0x40;
            n->f34 = c;
            func_001CDAA0(id, (FxHdr *)n, c & 0x10);
            if (c & 0x4000) {
                n->f3C = -1;
                n->f34 &= ~0x4000;
            }
            func_001CC550(n);
            FX_VIEW_COPY(n);
            FX_LINK2(g, n);
        }
    } else {
        n->f38 |= 8;
    }
}

//@ func_001CEF70 0x1cef70
/* returns the new effect when there is a character (tu_0024A2C0's func_0024A440 uses it);
   with o == NULL nothing is returned - v0 is left as it was, as in the original (batch 243) */
int func_001CEF70(int id, Chara *o, int b, int c) {
    if (o != NULL) {
        return func_001CD5A0(id, o, 0, b, c, 1);
    }
}

//@ func_001CEFA0 0x1cefa0
int func_001CEFA0(int id, Chara *o, int b, int c) {
    int r;
    if (o != NULL) {
        r = func_001CD5A0(id, o, 0, b, c, 0);
    } else {
        r = 0;
    }
    if (!(c & 1)) {
        r = 0;
    }
    return r;
}

//@ func_001CF000 0x1cf000
int func_001CF000(int id, int x, int b, int c) {
    int r;
    if (x != 0) {
        r = func_001CD5A0(id, NULL, x, b, c, 0);
    } else {
        r = 0;
    }
    if (!(c & 1)) {
        r = 0;
    }
    return r;
}

//@ func_001CF060 0x1cf060
void func_001CF060(int k) {
    int old = SPR(int, 0xD60);
    FxGrp *g;
    FxN1 *a;
    FxN2 *b;
    FxLists *c;
    SPR(int, 0xD60) = k;
    g = &D_0057EA50[k];
    for (a = g->h1; a != NULL; a = a->next) {
        a->f38 |= 8;
    }
    for (b = g->h2; b != NULL; b = b->next) {
        b->f38 |= 8;
    }
    for (c = g->h3; c != NULL; c = c->next) {
        c->f38 |= 8;
    }
    func_001C7760();
    func_001C7760();
    func_001C7760();
    SPR(int, 0xD60) = old;
}

//@ func_001CF140 0x1cf140
void func_001CF140(int k) {
    int old = SPR(int, 0xD60);
    FxGrp *g;
    FxN1 *a;
    FxN2 *b;
    FxLists *c;
    SPR(int, 0xD60) = k;
    g = &D_0057EA50[k];
    for (a = g->h1; a != NULL; a = a->next) {
        a->f34 |= 0x800;
    }
    for (b = g->h2; b != NULL; b = b->next) {
        b->f34 |= 0x800;
    }
    for (c = g->h3; c != NULL; c = c->next) {
        c->f34 |= 0x800;
    }
    SPR(int, 0xD60) = old;
}

//@ func_001CF1F0 0x1cf1f0
void func_001CF1F0(void) {
    /* two stack words, both cleared (0x3C first, 0x38 in the jal delay slot); only w[1] is
     * the done flag - a second plain int local is dropped */
    int w[2];
    int v = D_0039C564;
    int t;
    w[1] = 0;
    w[0] = 0;
    t = func_00102330(0x16E68, func_001CF850, &w[1]);
    if (v == 0) {
        func_001C6B40();
    } else if (v == 1) {
        func_001C6C10();
    } else if (v == 2) {
        func_001C6CD0();
    } else if (v == 3) {
        func_001C6DE0();
    } else if (v == 4) {
        func_001C6E70();
    }
    func_00102310(t);
    /* negated test: bc1t to the add, the else store in the `b` delay slot */
    if (!(D_0039C524 < 1.0f)) {
        D_0039C56C = 0;
    } else {
        D_0039C524 += 1.0f / 30.0f;
    }
    if (w[1]) {
        D_0039C524 = 0.0f;
        D_0039C56C = 1;
    }
    SPR(int, 0xD60) = 0;
}

//@ func_001CF320 0x1cf320
void func_001CF320(void) {
    if (D_0039C564 == 0) {
        func_001CCEA0();
    } else if (D_0039C564 == 1) {
        func_001CD000();
    } else if (D_0039C564 == 2) {
        func_001CD1C0();
    } else if (D_0039C564 == 3) {
        func_001CD380();
    } else if (D_0039C564 == 4) {
        func_001CD4E0();
    }
    func_002F53D0();
    SPR(int, 0xD60) = 0;
}

/* Matched with an optimizer pragma (batch 138 sweep, applied in batch 139; opt_dead_code off
   matches too): without it the k == 3 arm gets its own `b; nop` default block and the compare
   constants move out of v0 (86.8%). The pragma may stand for a source spelling nobody found. */
#pragma push
#pragma opt_rebuildconditionals off
//@ func_001CF3D0 0x1cf3d0
int func_001CF3D0(int k, Vec *x) {
    if (k >= 6) {
        return 1;
    }
    if (k == 0) {
        return func_001CD8E0(x, D_0039C080, D_0039C084, D_0039C088);
    } else if (k == 5) {
        return func_001CD8E0(x, D_0039C0BC, D_0039C0C0, D_0039C0C4);
    } else if (k == 1) {
        return func_001CD8E0(x, D_0039C08C, D_0039C090, D_0039C094);
    } else if (k == 4) {
        return func_001CD8E0(x, D_0039C0B0, D_0039C0B4, D_0039C0B8);
    } else if (k == 2) {
        return func_001CD8E0(x, D_0039C098, D_0039C09C, D_0039C0A0);
    } else if (k == 3) {
        return func_001CD8E0(x, D_0039C0A4, D_0039C0A8, D_0039C0AC);
    }
    return 1;
}
#pragma pop

/* relocation of an EFB file (FxBfe, defined above func_001C6EF0): n entries {type, offset} at
 * offset f14, relocated once (done flag f8); type-1 entries point at objects whose vector at
 * 0x40 marks them with 0x2000 in f8 unless it is zero within 0.001 */
static inline int fx_zero3(FxBfeObj *q) {
    if (q->f40 > 0.001f) return 0;
    if (q->f40 < -0.001f) return 0;
    if (q->f44 > 0.001f) return 0;
    if (q->f44 < -0.001f) return 0;
    if (q->f48 > 0.001f) return 0;
    if (q->f48 < -0.001f) return 0;
    return 1;
}

//@ func_001CF4E0 0x1cf4e0
void func_001CF4E0(int k) {
    FxBfe *b = fx_res(k);
    if (b != NULL && b->done == 0 && b->magic == 0x424645) {
        u32 i;
        *(u32 *)&b->tbl = (u32)b->tbl + (u32)b;
        for (i = 0; i < b->n; i++) {
            FxBfeEnt *e = &b->tbl[i];
            if (e->type == 0) {
                e->p = (u8 *)b + (u32)e->p;
            } else if (e->type == 1) {
                FxBfeObj *q;
                e->p = (u8 *)b + (u32)e->p;
                q = e->p;
                if (!fx_zero3(q)) {
                    q->f8 |= 0x2000;
                }
            }
        }
        b->done = 1;
    }
}

//@ func_001CF670 0x1cf670
void func_001CF670(FxObj *o) {
    while (o->f40 < 2) {
        func_001C75D0(o);
    }
}

/* kill (flag 0x10) the effects of side s: group 1's h1 nodes with f104 == s, group 0's and 3's
 * h3 records whose owner is on side s (in group 0 the ids below only for sides >= 2) */
/* one plain group pointer reassigned: `addiu %lo(D+0x350); lw 0xF4(v1)` for groups 1 and 3,
 * element 0 folded into `lw %lo(D+0x33C)` (block-scope `const` pointers, an inline, a cast base
 * all fold every group). The ids: a compare chain from the switch (cases in reverse test
 * order, constants hoisted into t-registers) */
//@ func_001CF6C0 0x1cf6c0
void func_001CF6C0(u8 s) {
    FxGrp *g;
    FxN1 *a;
    FxLists *c;
    g = &D_0057EA50[1];
    for (a = g->h1; a != NULL; a = a->next) {
        if (a->f104 == s) {
            a->f38 |= 0x10;
        }
    }
    g = &D_0057EA50[0];
    for (c = g->h3; c != NULL; c = c->next) {
        Chara *o = c->fF0;
        if (o != NULL && o->f14E == s) {
            switch (c->f24) {
            case 0x1D: case 0x20: case 0x3B: case 0x3C: case 0x3D: case 0x3E: case 0x3F:
            case 0x40: case 0x41: case 0x42:
                if (o->f14E >= 2) {
                    c->f38 |= 0x10;
                }
                break;
            default:
                c->f38 |= 0x10;
                break;
            }
        }
    }
    g = &D_0057EA50[3];
    for (c = g->h3; c != NULL; c = c->next) {
        if (c->fF0 != NULL && c->fF0->f14E == s) {
            c->f38 |= 0x10;
        }
    }
}

//@ func_001CF850 0x1cf850
int func_001CF850(void *a, void *b, void *c, int *done) {
    *done = 1;
    return 0;
}

extern u8 D_00364B30[];  /* .data vectors of the camera basis (func_001CF860; B40 / B60 / B80 */
extern u8 D_00364B50[];  /* are also passed to func_001D2CD0; D_00364B70 is declared at the top) */
void func_00208F90(void *p);

/* camera basis from the D_0039C4C0 camera: B80 = |eye 0x1D0 - 0x1C0|, B60 = |B80 x B70|,
 * B30 = |B60 x B80|, B50 = |B70 x B80|, B40 = |B50 x B80| */
//@ func_001CF860 0x1cf860
static void func_001CF860(void) {
    /* locals for the three vectors used first (a3 / a2 / a1 at entry) and the camera */
    u8 *p60 = D_00364B60;
    u8 *p70 = D_00364B70;
    u8 *p80 = D_00364B80;
    u8 *c = D_0039C4C0;
    vu0SubVector(p80, c + 0x1D0, c + 0x1C0);
    vu0OuterProduct(p60, p80, p70);
    vu0OuterProduct(D_00364B30, p60, p80);
    vu0OuterProduct(D_00364B50, p70, p80);
    vu0OuterProduct(D_00364B40, D_00364B50, p80);
    vu0Normalize(p80, p80);
    vu0Normalize(p60, p60);
    vu0Normalize(D_00364B50, D_00364B50);
    vu0Normalize(D_00364B30, D_00364B30);
    vu0Normalize(D_00364B40, D_00364B40);
    func_00208F90(D_00524F20);
}

//@ func_001CFA50 0x1cfa50
static void func_001CFA50(void) {
    int s = D_0039C564;
    if (s != 4 && ((s != 1) & (s != 3))) {
        func_0034AB30();
        func_002118E0();
        func_002181C0();
        func_002230E0();
        func_00235C60();
    }
}

//@ func_001CFAC0 0x1cfac0
void func_001CFAC0(int a) {
    int v = D_0039C564;
    D_0039C568 = a;
    func_001CF860();
    if (v == 0) {
        func_001D0610(a);
    } else if (v == 1) {
        func_001D0790(a);
    } else if (v == 2) {
        func_001D0940(a);
    } else if (v == 3) {
        func_001D0AE0(a);
    } else if (v == 4) {
        func_001D0C00(a);
    }
    SPR(int, 0xD60) = 0;
}

//@ func_001CFB80 0x1cfb80
void func_001CFB80(void) {
    int c = 1;
    u32 d;
    if (!(D_004E2F70[0] & 0x20000) && !(D_004E2F70[0] & 0x40000)) {
        c = 0;
    }
    d = D_004E2F70[0] & 0x100000;
    if (!c && !d) {
        if (D_0057EA28[0] != 0 || D_0057EA48[0] != 0) {
            SPR(void *, 0x158) = func_001D3350(SPR(void *, 0x158));
        }
        if (D_0057EA28[0] != 0) {
            SPR(u32 *, 0x158) = func_001D3110(SPR(u32 *, 0x158));
            SPR(int, 0xD60) = 6;
            func_001D04A0();
        }
        if (D_0057EA48[0] != 0) {
            func_001D0540();
        }
        if (D_0057EA28[0] != 0 || D_0057EA48[0] != 0) {
            func_001D0280();
        }
    }
    if (!c && D_0057EA38[0] != 0) {
        func_001D0230();
        SPR(int, 0xD60) = 10;
        func_001D0E10();
        func_001D0280();
    }
    SPR(int, 0xD60) = 0;
}

/* the camera block D_0039C4C0 points at (0x240 bytes, copied by func_001CFCC0) */
typedef struct {
    u8 pad0[0x1C0]; Vec v1C0; Vec v1D0;  /* eye / target (func_001CFDB0 shifts both) */
    u8 pad1E0[0x40]; int f220; f32 f224; u8 pad228[0x14]; f32 f23C;
} FxCam;

//@ func_001CFCC0 0x1cfcc0
void func_001CFCC0(int a) {
    int c = 1;
    u32 d;
    if (!(D_004E2F70[0] & 0x20000) && !(D_004E2F70[0] & 0x40000)) {
        c = 0;
    }
    d = D_004E2F70[0] & 0x100000;  /* a local: its `and` goes into the delay slot of the c test */
    if (!c && !d && D_0057EA2C[0] != 0) {
        D_0039C568 = a;
        SPR(int, 0xD60) = 7;
        D_0039C530 = D_0039C4C0;
        func_00118E30(D_00524CE0, D_0039C4C0, 0x240);
        D_0039C4C0 = D_00524CE0;
        ((FxCam *)D_0039C4C0)->f224 = 0.2617994f;
        ((FxCam *)D_0039C4C0)->f220 = 0;
        func_0017A1F0((MmCam *)D_00524CE0);
        func_001CF860();
        func_001D0230();
        func_001D0E10();
        func_001D0280();
        D_0039C4C0 = D_0039C530;
        func_0017A1F0(D_0039C530);
    }
    SPR(int, 0xD60) = 0;
}

/* group 8 drawn as func_001CFCC0 draws group 7, with the camera copy shifted sideways (55 left /
 * right of the view for k = 0 / 1; 25 sideways and 15 along D_00377170 for 2 / 3) */
//@ func_001CFDB0 0x1cfdb0
void func_001CFDB0(int a, int k) {
    Vec e;  /* sp 0x30 / 0x20 */
    Vec d;
    int c = 1;
    u32 f;
    if (!(D_004E2F70[0] & 0x20000) && !(D_004E2F70[0] & 0x40000)) {
        c = 0;
    }
    f = D_004E2F70[0] & 0x100000;
    if (!c && !f && D_0057EA30[0] != 0) {
        D_0039C568 = a;
        SPR(int, 0xD60) = 8;
        D_0039C530 = D_0039C4C0;
        func_00118E30(D_00524CE0, D_0039C4C0, 0x240);
        D_0039C4C0 = D_00524CE0;
        ((FxCam *)D_0039C4C0)->f224 = 0.2617994f;
        ((FxCam *)D_0039C4C0)->f220 = 0;
        vu0SubVector(&d, &((FxCam *)D_0039C4C0)->v1D0, &((FxCam *)D_0039C4C0)->v1C0);
        vu0OuterProduct(&e, &d, &D_00377170);
        vu0Normalize(&e, &e);
        if (k == 0) {
            vu0ScaleVector(&e, &e, 55.0f);
        } else if (k == 1) {
            vu0ScaleVector(&e, &e, -55.0f);
        } else if (k == 2) {
            vu0ScaleVector(&e, &e, 25.0f);
            vu0ScaleVector(&d, &D_00377170, -15.0f);
            vu0AddVector(&e, &d, &e);
        } else {
            vu0ScaleVector(&e, &e, -25.0f);
            vu0ScaleVector(&d, &D_00377170, 15.0f);
            vu0AddVector(&e, &d, &e);
        }
        vu0AddVector(&((FxCam *)D_0039C4C0)->v1C0, &((FxCam *)D_0039C4C0)->v1C0, &e);
        vu0AddVector(&((FxCam *)D_0039C4C0)->v1D0, &((FxCam *)D_0039C4C0)->v1D0, &e);
        func_0017A1F0((MmCam *)D_00524CE0);
        func_001CF860();
        func_001D0230();
        func_001D0E10();
        func_001D0280();
        D_0039C4C0 = D_0039C530;
        func_0017A1F0(D_0039C530);
    }
    SPR(int, 0xD60) = 0;
}

//@ func_001D0060 0x1d0060
void func_001D0060(int a) {
    if (D_0057EA20[0] != 0) {
        D_0039C568 = a;
        func_001CF860();
        func_001D0230();
        SPR(int, 0xD60) = 4;
        func_001D0E10();
        func_001D0280();
    }
    SPR(int, 0xD60) = 0;
}

//@ func_001D00C0 0x1d00c0
static u32 *func_001D00C0(u32 *p, FxHdr *h) {
    FxSub *s;
    if (!(h->f38 & 0xC)) {
        for (s = h->d; s != NULL; s = s->next) {
            int k = SPR(int, 0x150);
            p[0] = 0x30000005;
            p[1] = (u32)&h->f50[k];
            p[2] = 0;
            p[3] = 0;
            p = func_001D3470(p + 4, (u32)s->f27C, s->f270);
            p = func_001D3470(p, (u32)s->f27C, s->f270);
            p = func_001D31E0(p, (u32 *)&s->view[SPR(int, 0x150)]);
            p = func_001D3210(p);
        }
    }
    return p;
}

/* packet pointer advanced through inline returns: the original's return value is
 * `addiu v0,s0,0x10; addiu v0,v0,0x10` (a plain `q += 2` folds into one add) */
static inline u64 *pk_ad(u64 *q, u64 d, u64 a) {
    q[0] = d;
    q[1] = a;
    return q + 2;
}
static inline u64 *pk_adv(u64 *q) { return q + 2; }

//@ func_001D01A0 0x1d01a0
static void *func_001D01A0(void *pp) {
    u32 *p = pp;
    u64 *q;
    u64 z;
    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x51000002;
    q = (u64 *)(p + 4);
    q[0] = 0x1000000000008001;  /* GIF tag: nloop 1, eop, nreg 1, A+D */
    q[1] = 0xE;
    z = (u64)func_00100FB0() | 0x3A000000;  /* ZBUF_1 */
    q = pk_adv(q);
    return pk_ad(q, z, 0x4E);
}

//@ func_001D0230 0x1d0230
static void func_001D0230(void) {
    void *p = func_001D3350(SPR(void *, 0x158));
    SPR(void *, 0x158) = func_001D2CD0(p, D_00364B60, D_00364B40, D_00364B80);
}

//@ func_001D0280 0x1d0280
static void func_001D0280(void) {
    SPR(void *, 0x158) = func_001D01A0(SPR(void *, 0x158));
}

//@ func_001D02B0 0x1d02b0
static void func_001D02B0(void) {
    FxGrp *const g = &D_0057EA50[3];
    u32 *p = SPR(u32 *, 0x158);
    FxN2 *b;
    FxLists *c;
    SPR(int, 0xD60) = 3;
    p = func_00235E60(p, 2, 0x6F);
    for (b = g->h2; b != NULL; b = b->next) {
        p = func_00236320(p);
        p = func_001D3420(p);
        p = func_001D0F10(p, b, 0);
        p = func_00236560(p, b->f24);
    }
    for (c = g->h3; c != NULL; c = c->next) {
        p = func_00236320(p);
        p = func_001D3420(p);
        p = func_001D0F10(p, c, 0);
        p = func_00236560(p, c->f24);
    }
    SPR(u32 *, 0x158) = func_001D3420(p);
}

//@ func_001D03A0 0x1d03a0
static void func_001D03A0(void) {
    FxGrp *const g = &D_0057EA50[13];
    u32 *p = SPR(u32 *, 0x158);
    FxN2 *n;
    SPR(int, 0xD60) = 13;
    if (g->h2 != NULL) {
        p = func_001D2FD0(p, D_00364B60, D_00364B40, D_00364B80);
        for (n = g->h2; n != NULL; n = n->next) {
            if (!(n->f34 & 0x20000000)) {
                FxSub *s = n->f18;
                if (s != NULL) {
                    p = func_001D3470(p, (u32)s->f27C, s->f270);
                    p = func_002ECEE0(p, &s->view[SPR(int, 0x150)], s->f2A4, n->f2C);
                }
            }
        }
        p = func_00258940(p);
    }
    SPR(u32 *, 0x158) = p;
}

//@ func_001D04A0 0x1d04a0
static void func_001D04A0(void) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    void *pk = SPR(void *, 0x158);
    FxN1 *a;
    FxN2 *b;
    for (a = g->h1; a != NULL; a = a->next) {
        pk = func_001D00C0(pk, (FxHdr *)a);
    }
    for (b = g->h2; b != NULL; b = b->next) {
        pk = func_001D00C0(pk, (FxHdr *)b);
    }
    SPR(void *, 0x158) = pk;
}

//@ func_001D0540 0x1d0540
static void func_001D0540(void) {
    FxGrp *const g = &D_0057EA50[14];
    u32 *p = SPR(u32 *, 0x158);
    FxN2 *n;
    SPR(int, 0xD60) = 14;
    if (g->h2 != NULL) {
        p = func_001D3230(p);
        for (n = g->h2; n != NULL; n = n->next) {
            FxSub *s = n->f18;
            if (s != NULL) {
                p = func_001D3470(p, (u32)s->f27C, s->f270);  /* the cast sets the load order */
                p = func_002ED0E0(p, &s->view[SPR(int, 0x150)], s->f2A4, n->f2C);
            }
        }
    }
    SPR(u32 *, 0x158) = p;
}

/* group k's packets (func_001D0E10) if its "has nodes" word w is set */
#define FX_PKT_GRP(w, k) if (w[0]) { SPR(int, 0xD60) = (k); func_001D0E10(); }
/* group k drawn through the 0x240 camera copy D_00524CE0 (the block of func_001CFCC0 /
 * func_001D0C00 written as a macro) */
#define FX_CAM_GRP(k) { \
    SPR(int, 0xD60) = (k); \
    D_0039C530 = D_0039C4C0; \
    func_00118E30(D_00524CE0, D_0039C4C0, 0x240); \
    D_0039C4C0 = D_00524CE0; \
    ((FxCam *)D_0039C4C0)->f224 = 0.2617994f; \
    ((FxCam *)D_0039C4C0)->f220 = 0; \
    func_0017A1F0((MmCam *)D_00524CE0); \
    func_001CF860(); \
    func_001D0230(); \
    func_001D0E10(); \
    D_0039C4C0 = D_0039C530; \
    func_0017A1F0(D_0039C530); }

//@ func_001D0610 0x1d0610
static void func_001D0610(int a) {
    func_001D0230();
    FX_PKT_GRP(D_0057EA18, 2);
    FX_PKT_GRP(D_0057EA10, 0);
    FX_PKT_GRP(D_0057EA14, 1);
    if (D_0057EA24[0]) FX_CAM_GRP(5);
    func_002588C0();
    func_002F5560(a, D_00524F20);
    if (D_0057EA1C[0]) {
        func_001D02B0();
    }
    func_002F5690(a, D_00364B80, D_00364B60, D_00524F20);
    if (D_0057EA44[0]) {
        func_001D03A0();
    }
    func_001CFA50();
    func_001D0280();
}

//@ func_001D0790 0x1d0790
static void func_001D0790(int a) {
    func_001D0230();
    FX_PKT_GRP(D_0057EA18, 2);
    FX_PKT_GRP(D_0057EA10, 0);
    FX_PKT_GRP(D_0057EA14, 1);
    FX_PKT_GRP(D_0057EA34, 9);
    func_002F5560(a, D_00524F20);
    func_002588C0();
    func_002F5560(a, D_00524F20);
    if (D_0057EA24[0]) FX_CAM_GRP(5);
    if (D_0057EA1C[0]) {
        func_001D02B0();
    }
    func_002F5690(a, D_00364B80, D_00364B60, D_00524F20);
    if (D_0057EA44[0]) {
        func_001D03A0();
    }
    func_001CFA50();
    func_001D0280();
}

//@ func_001D0940 0x1d0940
static void func_001D0940(int a) {
    func_001D0230();
    FX_PKT_GRP(D_0057EA18, 2);
    FX_PKT_GRP(D_0057EA10, 0);
    FX_PKT_GRP(D_0057EA14, 1);
    FX_PKT_GRP(D_0057EA34, 9);
    func_002588C0();
    func_002F5560(a, D_00524F20);
    if (D_0057EA24[0]) FX_CAM_GRP(5);
    if (D_0057EA1C[0]) {
        func_001D02B0();
    }
    func_002F5690(a, D_00364B80, D_00364B60, D_00524F20);
    if (D_0057EA44[0]) {
        func_001D03A0();
    }
    func_001CFA50();
    func_001D0280();
}

//@ func_001D0AE0 0x1d0ae0
static void func_001D0AE0(int a) {
    func_001D0230();
    if (D_0057EA34[0]) {
        SPR(int, 0xD60) = 9;
        func_001D0E10();
    }
    if (D_0057EA18[0]) {
        SPR(int, 0xD60) = 2;
        func_001D0E10();
    }
    if (D_0057EA10[0]) {
        SPR(int, 0xD60) = 0;
        func_001D0E10();
    }
    if (D_0057EA14[0]) {
        SPR(int, 0xD60) = 1;
        func_001D0E10();
    }
    func_002588C0();
    func_002F5560(a, D_00524F20);
    if (D_0057EA1C[0]) {
        func_001D02B0();
    }
    func_002F5690(a, D_00364B80, D_00364B60, D_00524F20);
    if (D_0057EA44[0]) {
        func_001D03A0();
    }
    func_001CFA50();
    func_001D0280();
}

//@ func_001D0C00 0x1d0c00
static void func_001D0C00(int a) {
    func_001D0230();
    if (D_0057EA18[0]) {
        SPR(int, 0xD60) = 2;
        func_001D0E10();
    }
    if (D_0057EA3C[0]) {
        SPR(int, 0xD60) = 11;
        func_001D0E10();
    }
    func_002F5560(a, D_00524F20);
    SPR(int, 0xD60) = 12;
    D_0039C530 = D_0039C4C0;
    func_00118E30(D_00524CE0, D_0039C4C0, 0x240);
    D_0039C4C0 = D_00524CE0;
    ((FxCam *)D_0039C4C0)->f224 = 0.2617994f;
    ((FxCam *)D_0039C4C0)->f220 = 0;
    func_0017A1F0((MmCam *)D_00524CE0);
    func_001CF860();
    func_001D0230();
    func_001D0E10();
    D_0039C4C0 = D_0039C530;
    func_0017A1F0(D_0039C530);
    func_002F5690(a, D_00364B80, D_00364B60, D_00524F20);
    func_001D0280();
}

//@ func_001D0D10 0x1d0d10
static void func_001D0D10(Mat *m, Vec *v) {
    Mat r;
    Vec t;
    if (v != NULL) {
        vu0CopyVector(&t, &m->r[3]);
        vu0Micro80(&r, (void *)0x70000000, v->z);
        vu0CopyVector(&m->r[0], D_00364B60);
        vu0CopyVector(&m->r[1], D_00364B40);
        vu0CopyVector(&m->r[2], D_00364B80);
        vu0CopyVector(&m->r[3], (void *)0x70000030);
        vu0MulMatrix(m, m, &r);
        vu0CopyVector(&m->r[3], &t);
    }
}

//@ func_001D0E10 0x1d0e10
static void func_001D0E10(void) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    u32 *p = SPR(u32 *, 0x158);
    FxN1 *a;
    FxN2 *b;
    FxLists *c;
    for (a = g->h1; a != NULL; a = a->next) {
        if (!(a->f34 & 0x20000000)) {
            p = func_001D0F10(p, a, 0);
        }
    }
    for (b = g->h2; b != NULL; b = b->next) {
        if (!(b->f34 & 0x20000000)) {
            p = func_001D0F10(p, b, b->fF4);
        }
    }
    for (c = g->h3; c != NULL; c = c->next) {
        p = func_001D0F10(p, c, 0);
    }
    SPR(u32 *, 0x158) = p;
}

u32 *func_001D1480(u32 *p, FxHdr *h, f32 f, u32 a);
extern f32 D_00524F2C[];
extern char D_00377F50[];
extern char D_00377F60[];
extern char D_00377F70[];
static inline u32 *fx_w2(u32 *p, u32 a, u32 b) {
    p[0] = a;
    p[1] = b;
    return p + 2;
}
static inline int fx_clipw(Vec *v, f32 w) {
    if (v->x < -w || v->x > w) {
        return 1;
    }
    if (v->y < -w || v->y > w) {
        return 1;
    }
    if (v->z < -w || v->z > w) {
        return 1;
    }
    return 0;
}

/* the draw packet of one effect node: clip test of its matrix position, the view flags 0x40 /
   0x80 against D_0039C568 (h->f38 bit 2), the fog factor, the texture / matrix tags by fl bits
   2-4, then func_001D1480 once, and four more times with the matrix shifted by +-500 in x / z
   when fl has 0x40000 and 0x10 */
//@ func_001D0F10 0x1d0f10
static u32 *func_001D0F10(u32 *p, void *node, int f) {
    u32 i;
    FxHdr *h = node;
    u32 fl = h->f34;
    int r;
    Mat *m = (Mat *)h->f50[SPR(int, 0x150)].m;
    Mat c;
    Vec v;
    f32 o;
    f32 t;
    int out;
    u32 x;
    vu0ApplyMatrix(&v, (u8 *)D_0039C4C0 + 0x180, &m->r[3]);
    t = v.w;
    if (fx_clipw(&v, t) && !(fl & 0x20)) {
        out = 1;
    } else {
        out = 0;
    }
    if ((fl & 0x40 && D_0039C568 == 1) || (fl & 0x80 && D_0039C568 == 0)) {
        h->f38 &= ~2;
    } else {
        h->f38 |= 2;
        if (SPR(int, 0xD60) == 7) {
            func_001D0D10(m, (Vec *)f);
        }
    }
    x = h->f38;
    if (!out && !(x & 0xC) && (x & 2)) {
        h->f38 = x | 1;
        if (!(x & 0x10)) {
            if (x & 0x20) {
                f32 d = D_00524F2C[0];
                t = fx_max(0.0f, fx_min(1.0f, *(f32 *)D_00524F20 * (d - v.z)));
                t = t * h->f2C;
            } else {
                t = h->f2C;
            }
            r = func_001D2E10(fl, &m->r[3]);
            if (fl & 0x1C) {
                if (fl & 4) {
                    p = fx_w2(p, 0x30000001, (u32)D_00377F50);
                    p = fx_w2(p, 0x11000000, 0x6C010017);
                } else if (fl & 8) {
                    p = fx_w2(p, 0x30000001, (u32)D_00377F60);
                    p = fx_w2(p, 0x11000000, 0x6C010017);
                } else {
                    p = fx_w2(p, 0x30000001, (u32)D_00377F70);
                    p = fx_w2(p, 0x11000000, 0x6C010017);
                }
                p = fx_w2(p, 0x30000001, (u32)&m->r[3]);
                p = fx_w2(p, 0x11000000, 0x6C010016);
            } else {
                p = fx_w2(p, 0x30000005, (u32)&h->f50[SPR(int, 0x150)]);
                p = fx_w2(p, 0, 0);
                p = fx_w2(p, 0x30000001, 0x700000C0);
                p = fx_w2(p, 0x11000000, 0x6C010017);
            }
            SPR(int, 0xD64) = 0;
            p = func_001D1480(p, h, t, r);
            if ((fl & 0x40000) && (fl & 0x10)) {
                for (i = 0; i < 4; i++) {
                    p = fx_w2(p, 0x10000004, 0);
                    p = fx_w2(p, 0x11000000, 0x6C040013);
                    o = 500.0f;
                    vu0CopyMatrix(&c, (void *)0x70000000);
                    if (i == 0) {
                        c.r[3].x += o;
                        c.r[3].z += o;
                    } else if (i == 1) {
                        c.r[3].x -= o;
                        c.r[3].z -= o;
                    } else if (i == 2) {
                        c.r[3].x += o;
                        c.r[3].z -= o;
                    } else {
                        c.r[3].x -= o;
                        c.r[3].z += o;
                    }
                    {
                        Mat *q = (Mat *)p;
                        p = (u32 *)(q + 1);
                        vu0CopyMatrix(q, &c);
                    }
                    p = fx_w2(p, 0x30000001, 0x700000C0);
                    p = fx_w2(p, 0x11000000, 0x6C010017);
                    SPR(int, 0xD64) = 0;
                    p = func_001D1480(p, h, t, r);
                }
            }
        }
    }
    return p;
}

static u32 *func_001D2700(u32 *p, void *tim, int dbp, int psm, int x, int y, int w, int h);
static u32 *func_001D2F10(u32 *p, u32 *q);
static u32 *func_001D2F60(u32 *p, u32 a, f32 f);
int func_001072D0(void *t);  /* texture width (lhu) */

/* the D list of h drawn: per record a texture upload (+ TEXFLUSH) when its id has a slot,
 * then its packet; ok = "the next record differs" (id, bits 16-25 or bit 4 of f270) */
/* "differ" as a u32: the || chain normalises each operand once more (`xor; sltu; sltu`);
 * an int return folds that (s16 / u64 / long returns match too, batch 225) */
static inline u32 fx_neu(int a, int b) { return a != b; }

//@ func_001D1480 0x1d1480
u32 *func_001D1480(u32 *p, FxHdr *h, f32 f, u32 a) {
    FxSub *s;
    int func_001072F0(void *);  /* a block-scope int view: the height goes to t3 as is
                                 * (the file's u64 prototype below gives dsll32 / dsra32) */
    for (s = h->d; s != NULL; s = s->next) {
        FxSub *n = s->next;
        int fl = s->f270;
        void *t;
        int ok;
        if (SPR(u32, 0xD64) >= 0x17) {
            ok = 1;
        } else if (n != NULL) {
            int nf = n->f270;
            ok = fx_neu(s->f27C, n->f27C) || fx_neu(fl & 0x3FF0000, nf & 0x3FF0000);
            ok = ok || fx_neu(fl & 0x10, nf & 0x10);
        } else {
            ok = 1;
        }
        {
            int c = D_003780D0[s->f27C];
            if (c != 0x11) {
                int pg;
                int w;
                u64 *q;
                t = NULL;
                if (c >= 13 && c <= 16) {
                    t = D_0057E1B0[c - 13];
                }
                pg = 0x169;
                if (c < 0x11) {
                    pg = D_00378290[c];
                }
                w = func_001072D0(t);
                p = func_001D2700(p, t, pg << 5, 0x13, 0, 0, w, func_001072F0(t));
                p[0] = 0x10000002;
                p[1] = 0;
                p[2] = 0x13000000;
                p[3] = 0x51000002;
                q = (u64 *)(p + 4);
                q[0] = 0x1000000000008001;
                q[1] = 0xE;
                q = pk_adv(q);
                p = (u32 *)pk_ad(q, 0, 0x3F);
            }
        }
        if (!s->f2AC_0) {
            p = func_001D3470(p, s->f27C, fl);
            p = func_001D2F10(p, (u32 *)&s->view[SPR(int, 0x150)]);
            if (ok) {
                p = func_001D2F60(p, a, f);
            }
        } else if (ok && SPR(u32, 0xD64) != 0) {
            p = func_001D2F60(p, a, f);
        }
    }
    return p;
}

/* func_001D1740: the pool init (batch 225). The last loop's `&D_0057E7D0[(int)i]` (a u32
   counter indexed through an int conversion, guide §6 "Loop pragmas as plain C" (B)) keeps
   the address recomputed in every iteration, as the original does. */
extern Fx5765A0 D_0057E7D0[2];  /* .bss (func_001D1F60 inits both) */
/* the two DMA tag words of a pool record's header (FxHdr.f50[k].tag), as func_001D1F60 */
#define FX_TAGS(p)                                         \
    do {                                                   \
        ((FxHdr *)(p))->f50[0].tag[0] = 0;                 \
        ((FxHdr *)(p))->f50[0].tag[1] = 0;                 \
        ((FxHdr *)(p))->f50[0].tag[2] = 0x11000000;        \
        ((FxHdr *)(p))->f50[0].tag[3] = 0x6C040013;        \
        ((FxHdr *)(p))->f50[1].tag[0] = 0;                 \
        ((FxHdr *)(p))->f50[1].tag[1] = 0;                 \
        ((FxHdr *)(p))->f50[1].tag[2] = 0x11000000;        \
        ((FxHdr *)(p))->f50[1].tag[3] = 0x6C040013;        \
    } while (0)
/* one FxSub view block of a new node: DMA tag words, a GIF tag (A+D, 4 regs) and the 1.0f
   words of its four 0x30 blocks from 0x70 */
static inline void fx_view_init(u8 *v) {
    *(u32 *)(v + 0x0) = 0;
    *(u32 *)(v + 0x4) = 0;
    *(u32 *)(v + 0x8) = 0x11000000;
    *(u64 *)(v + 0x60) = 0x303E400000008004;
    *(u64 *)(v + 0x68) = 0x412;
    *(f32 *)(v + 0x9C) = 1.0f;
    *(f32 *)(v + 0x78) = 1.0f;
    *(int *)(v + 0x7C) = 0;
    *(f32 *)(v + 0xCC) = 1.0f;
    *(f32 *)(v + 0xA8) = 1.0f;
    *(int *)(v + 0xAC) = 0;
    *(f32 *)(v + 0xFC) = 1.0f;
    *(f32 *)(v + 0xD8) = 1.0f;
    *(int *)(v + 0xDC) = 0;
    *(f32 *)(v + 0x12C) = 1.0f;
    *(f32 *)(v + 0x108) = 1.0f;
    *(int *)(v + 0x10C) = 0;
}

//@ func_001D1740 0x1d1740
static void func_001D1740(void) {
    u32 i;
    u32 k;
    D_0039C560 = 0x40;
    D_0039C55C = 0;
    D_0039C534 = 0x30;
    D_0039C558 = 0;
    D_0039C554 = 0x20;
    D_0039C550 = 0;
    D_0039C54C = 0x60;
    D_0039C548 = 0;
    D_0039C544 = 0xFF;
    D_0039C540 = 0;
    D_0039C53C = 0x80;
    D_0039C538 = 0;
    for (i = 0; i < 0x40; i++) {
        Fx579BA0 *p = &D_00579BA0[i];
        func_00118BC0(p, sizeof(Fx579BA0));
        p->idx = i;
        FX_TAGS(p);
    }
    for (i = 0; i < 0x30; i++) {
        Fx5765A0 *p = &D_005765A0[i];
        func_00118BC0(p, sizeof(Fx5765A0));
        p->idx = i;
        FX_TAGS(p);
    }
    for (i = 0; i < 0x20; i++) {
        Fx5743A0 *p = &D_005743A0[i];
        func_00118BC0(p, sizeof(Fx5743A0));
        p->idx = i;
        FX_TAGS(p);
    }
    for (i = 0; i < 0x60; i++) {
        Fx55F3A0 *p = &D_0055F3A0[i];
        func_00118BC0(p, sizeof(Fx55F3A0));
        p->idx = i;
        for (k = 0; k < 2; k++) {
            fx_view_init(((FxNodeA *)p)->sub.view[k].b);
        }
    }
    for (i = 0; i < 0xFF; i++) {
        Fx526730 *p = &D_00526730[i];
        func_00118BC0(p, sizeof(Fx526730));
        p->idx = i;
        for (k = 0; k < 2; k++) {
            fx_view_init(((FxNodeB *)p)->sub.view[k].b);
        }
    }
    for (i = 0; i < 0x80; i++) {
        Fx524F30 *p = &D_00524F30[i];
        func_00118BC0(p, sizeof(Fx524F30));
        p->idx = i;
    }
    for (i = 0; i < 2; i++) {
        func_001D1F60(&D_0057E7D0[(int)i], 0x30);
    }
}

//@ func_001D1A70 0x1d1a70
static Fx579BA0 *func_001D1A70(void) {
    Fx579BA0 *p;
    if (D_0039C560 > 5) {
        p = &D_00579BA0[D_0039C55C];
        while (p->used) {
            if (p->idx >= 63) p = D_00579BA0;
            else p++;
        }
        p->used = 1;
        D_0039C55C = (p->idx >= 63) ? 0 : p->idx + 1;
        D_0039C560--;
        return p;
    }
    return NULL;
}

//@ func_001D1B20 0x1d1b20
static void func_001D1B20(Fx579BA0 *p) {
    p->used = 0;
    D_0039C560++;
}

//@ func_001D1B40 0x1d1b40
static Fx5765A0 *func_001D1B40(void) {
    Fx5765A0 *p;
    if (D_0039C534 > 0) {
        p = &D_005765A0[D_0039C558];
        while (p->used) {
            if (p->idx >= 47) p = D_005765A0;
            else p++;
        }
        p->used = 1;
        D_0039C558 = (p->idx >= 47) ? 0 : p->idx + 1;
        D_0039C534--;
        return p;
    }
    return NULL;
}

//@ func_001D1BF0 0x1d1bf0
static void func_001D1BF0(Fx5765A0 *p) {
    p->used = 0;
    D_0039C534++;
}

//@ func_001D1C10 0x1d1c10
static Fx5743A0 *func_001D1C10(void) {
    Fx5743A0 *p;
    if (D_0039C554 > 0) {
        p = &D_005743A0[D_0039C550];
        while (p->used) {
            if (p->idx >= 31) p = D_005743A0;
            else p++;
        }
        p->used = 1;
        D_0039C550 = (p->idx >= 31) ? 0 : p->idx + 1;
        D_0039C554--;
        return p;
    }
    return NULL;
}

//@ func_001D1CC0 0x1d1cc0
static void func_001D1CC0(Fx5743A0 *p) {
    p->used = 0;
    D_0039C554++;
}

//@ func_001D1CE0 0x1d1ce0
static Fx55F3A0 *func_001D1CE0(void) {
    Fx55F3A0 *p;
    if (D_0039C54C > 5) {
        p = &D_0055F3A0[D_0039C548];
        while (p->used) {
            if (p->idx >= 95) p = D_0055F3A0;
            else p++;
        }
        p->used = 1;
        D_0039C548 = (p->idx >= 95) ? 0 : p->idx + 1;
        D_0039C54C--;
        return p;
    }
    return NULL;
}

//@ func_001D1D90 0x1d1d90
static void func_001D1D90(Fx55F3A0 *p) {
    p->used = 0;
    D_0039C54C++;
}

//@ func_001D1DB0 0x1d1db0
static Fx526730 *func_001D1DB0(void) {
    Fx526730 *p;
    if (D_0039C544 > 20) {
        p = &D_00526730[D_0039C540];
        while (p->used) {
            if (p->idx >= 254) p = D_00526730;
            else p++;
        }
        p->used = 1;
        D_0039C540 = (p->idx >= 254) ? 0 : p->idx + 1;
        D_0039C544--;
        return p;
    }
    return NULL;
}

//@ func_001D1E70 0x1d1e70
static void func_001D1E70(Fx526730 *p) {
    p->used = 0;
    D_0039C544++;
}

//@ func_001D1E90 0x1d1e90
static Fx524F30 *func_001D1E90(void) {
    Fx524F30 *p;
    if (D_0039C53C > 0) {
        p = &D_00524F30[D_0039C538];
        while (p->used) {
            if (p->idx >= 127) p = D_00524F30;
            else p++;
        }
        p->used = 1;
        D_0039C538 = (p->idx >= 127) ? 0 : p->idx + 1;
        D_0039C53C--;
        return p;
    }
    return NULL;
}

//@ func_001D1F40 0x1d1f40
static void func_001D1F40(Fx524F30 *p) {
    p->used = 0;
    D_0039C53C++;
}

//@ func_001D1F60 0x1d1f60
void func_001D1F60(Fx5765A0 *p, u32 idx) {
    func_00118BC0(p, sizeof(Fx5765A0));
    p->idx = idx;
    p->f50[0] = 0;
    p->f50[1] = 0;
    p->f50[2] = 0x11000000;
    p->f50[3] = 0x6C040013;
    p->fA0[0] = 0;
    p->fA0[1] = 0;
    p->fA0[2] = 0x11000000;
    p->fA0[3] = 0x6C040013;
}

//@ func_001D1FD0 0x1d1fd0
static int func_001D1FD0(int k, int a, int b) {  /* static: func_001D2700 keeps a3 across it */
    int r = 0;
    switch (k) {
    case 0:
    case 0x30:
        r = a * b >> 2;
        break;
    case 1:
    case 0x31:
        r = a * b * 3 >> 4;
        break;
    case 2:
    case 0xA:
    case 0x32:
    case 0x3A:
        r = a * b >> 3;
        break;
    case 0x13:
    case 0x1B:
        r = a * b >> 4;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        r = a * b >> 5;
        break;
    }
    return r;
}

//@ func_001D20C0 0x1d20c0
static void func_001D20C0(void *tim, int a, int b, int c) {
    TexInfo *t = func_001072C0(tim);
    func_00106C80((u8 *)t + *(u16 *)((u8 *)t + 0xC), a, 1, 0, 0, 0, b, c);
}

/* VRAM page of texture id k (an int-parameter inline: slti in the u32 loop); the default
 * preset in a local (`li 0x169` in the delay slot; a ternary or if-return gives `b; li` and
 * swaps the loop's s0/s1) */
static inline int fx_page(int k) {
    int v = 0x169;
    if (k < 0x11) {
        v = D_00378290[k];
    }
    return v;
}

extern const u8 D_00378220[];  /* .rodata 0x6F: CLUT class per texture id (0x3F = fixed CBP) */
extern const int D_003782E0[];  /* .rodata: CBP per class (0x3F entries) */
extern u64 D_003689F0[];  /* .data 0x6F x 8: TEX0 register value per id (also func_001D2970) */
/* CBP of class c, 0x14 for an out-of-range class (preset local as fx_page) */
static inline int fx_cbp(int c) {
    int v = 0x14;
    if (c < 0x3F) {
        v = D_003782E0[c];
    }
    return v;
}

/* relocate and upload the 9 textures of the D_0039C57C file (pages of ids 2..8, then 0..1),
 * free it, then put the CBPs into the TEX0 table */
//@ func_001D2130 0x1d2130
static void func_001D2130(void) {
    FxRel *e;  /* e first, and `e = ..., i = 0` / `e++, i++` in the first loop only:
                 * i in a1 / s0, e in a2 / s1 in all three loops */
    u32 i;
    func_00102FD0(0);
    if (D_0039C57C != NULL) {
        for (e = (FxRel *)((u32 *)D_0039C57C + 1), i = 0; i < 9; e++, i++) {
            *(u32 *)&e->p = (u32)e->p + (u32)D_0039C57C;
        }
        e = (FxRel *)((u32 *)D_0039C57C + 1);
        for (i = 2; i < 9; i++, e++) {
            func_001077F0(e->p, fx_page(i) << 5, 0);
        }
        for (i = 0; i < 2; i++, e++) {
            func_001077F0(e->p, fx_page(i) << 5, 0);
        }
        func_00102E90(D_0039C57C);
        D_0039C57C = NULL;
    }
    for (i = 0; i < 0x6F; i++) {
        u8 c = D_00378220[i];
        if (c == 0x3F) {
            D_003689F0[i] |= (u64)0x1420 << 37;
        } else {
            D_003689F0[i] |= (u64)fx_cbp(c) << 37;
        }
    }
    func_00102FD0(1);
}

//@ func_001D22F0 0x1d22f0
static void func_001D22F0(void) {
    u32 i;
    func_00102FD0(0);
    if (!(D_004E2F70[0] & 2)) {
        if (D_0057E7C0[0] != NULL) {
            func_001077F0(D_0057E7C0[0], D_003782C0[0] << 5, 0);
        }
        if (D_0057E7C0[1] != NULL) {
            func_001077F0(D_0057E7C0[1], D_003782BC[0] << 5, 0);
        }
    }
    for (i = 9; i < 13; i++) {
        if (D_0057E7C0[i - 9] != NULL) {
            func_001077F0(D_0057E7C0[i - 9], fx_page(i) << 5, 0);
            func_00102E90(D_0057E7C0[i - 9]);
            D_0057E7C0[i - 9] = NULL;
        }
    }
    for (i = 13; i < 17; i++) {
        fx_tex_clr(i);
    }
    func_00102FD0(1);
}

/* bounds-checked store into a D_0057E0B0 slot (as fx_slot_clr) */
static inline void fx_slot_set(int k, void *p) {
    if (k < 0x3F) {
        D_0057E0B0[k] = p;
    }
}

/* relocate the two texture files D_0039C578 (0x18 textures, slots 0..0x17) and D_0039C574
 * (0x27, slots 0x18..0x3E), keep them in D_0057E0B0, upload each with the CBP of its slot,
 * free both (the scratchpad packet pointer is kept across) */
//@ func_001D2430 0x1d2430
static void func_001D2430(void) {
    void *pk = SPR(void *, 0x158);
    FxRel *e;
    u32 i;
    func_00102FD0(0);
    if (D_0039C578 != NULL) {
        for (e = (FxRel *)((u32 *)D_0039C578 + 1), i = 0; i < 0x18; e++, i++) {
            *(u32 *)&e->p = (u32)e->p + (u32)D_0039C578;
        }
        e = (FxRel *)((u32 *)D_0039C578 + 1);
        for (i = 0; i < 0x18; i++, e++) {
            fx_slot_set(i, e->p);
            func_001D20C0(e->p, fx_cbp(i), 8, 2);
        }
    }
    if (D_0039C574 != NULL) {
        for (e = (FxRel *)((u32 *)D_0039C574 + 1), i = 0; i < 0x27; e++, i++) {
            *(u32 *)&e->p = (u32)e->p + (u32)D_0039C574;
        }
        e = (FxRel *)((u32 *)D_0039C574 + 1);
        for (i = 0x18; i < 0x3F; i++, e++) {
            fx_slot_set(i, e->p);
            func_001D20C0(e->p, fx_cbp(i), 0x10, 0x10);
        }
    }
    SPR(void *, 0x158) = pk;
    if (D_0039C578 != NULL) {
        func_00102E90(D_0039C578);
        D_0039C578 = NULL;
    }
    if (D_0039C574 != NULL) {
        func_00102E90(D_0039C574);
        D_0039C574 = NULL;
    }
    func_00102FD0(1);
}

int func_00106D50(int psm, int w);  /* buffer width for a w-wide psm image [I] */
/* four packet words through an inline return (as pk_ad) */
static inline u32 *pk_w4(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}

/* DMA chain uploading tim's image (to dbp / psm at x, y, w x h; n qwords from func_001D1FD0)
 * and its 16x16 CLUT (to 0x1420): per part a cnt tag + DIRECT 6 with the BITBLTBUF / TRXPOS /
 * TRXREG / TRXDIR A+D block and the IMAGE GIF tag, then a ref tag + DIRECT for the data */
//@ func_001D2700 0x1d2700
static u32 *func_001D2700(u32 *p, void *tim, int dbp, int psm, int x, int y, int w, int h) {
    TexInfo *t = func_001072C0(tim);
    u8 *img = (u8 *)t + *(u16 *)((u8 *)t + 0xC);
    u8 *clut = img + *(u32 *)((u8 *)t + 8);
    int bw = func_00106D50(psm, w);
    u32 n = func_001D1FD0(psm, w, h);
    u64 *q;
    p = pk_w4(p, 0x10000006, 0, 0, 0x51000006);
    q = (u64 *)p;
    q = pk_ad(q, 0x1000000000000004, 0xE);
    q = pk_ad(q, (u64)dbp << 32 | (u64)bw << 48 | (u64)psm << 56, 0x50);
    q = pk_ad(q, (u64)x << 32 | (u64)y << 48, 0x51);
    q = pk_ad(q, (u64)w | (u64)h << 32, 0x52);
    q = pk_ad(q, 0, 0x53);
    q = pk_ad(q, (u64)n | 0x0800000000008000, 0);
    p = pk_w4((u32 *)q, n | 0x30000000, (u32)img, 0, n | 0x51000000);
    p = pk_w4(p, 0x10000006, 0, 0, 0x51000006);
    q = (u64 *)p;
    q = pk_ad(q, 0x1000000000000004, 0xE);
    q = pk_ad(q, (u64)0x101420 << 32, 0x50);
    q = pk_ad(q, 0, 0x51);
    q = pk_ad(q, 0x0000001000000010, 0x52);
    q = pk_ad(q, 0, 0x53);
    q = pk_ad(q, 0x0800000000008040, 0);
    return pk_w4((u32 *)q, 0x30000040, (u32)clut, 0, 0x51000040);
}

extern const u8 D_003780D0[];  /* .rodata: texture slot per id (0x11 = none, 13..16 = D_0057E1B0) */
u64 func_001072F0(void *t);  /* texture height (lhu; the caller truncates the result) */

/* TEX0_1 for id a when it changes (D_0039C0CC): TH = 8 for a 256-high slot texture, else 7 */
#pragma push
#pragma opt_rebuildconditionals off
//@ func_001D2970 0x1d2970
static void *func_001D2970(u32 *p, int a) {  /* the parameter itself: a `u32 *p = pp` copy swaps s0/s1 */
    if (a != D_0039C0CC) {
        u8 v = D_003780D0[a];
        u64 *q;
        if (v != 0x11) {
            void *t = NULL;
            u64 th;
            if (v >= 13 && v < 17) {
                t = D_0057E1B0[v - 13];
            }
            if ((int)func_001072F0(t) == 0x100) {
                th = 8;
            } else {
                th = 7;
            }
            p[0] = 0x10000002;
            p[1] = 0;
            p[2] = 0x13000000;
            p[3] = 0x51000002;
            q = (u64 *)(p + 4);
            q[0] = 0x1000000000008001;
            q[1] = 0xE;
            q = pk_adv(q);
            p = (u32 *)pk_ad(q, th << 30 | D_003689F0[a], 6);
        } else {
            p[0] = 0x10000002;
            p[1] = 0;
            p[2] = 0x13000000;
            p[3] = 0x51000002;
            q = (u64 *)(p + 4);
            q[0] = 0x1000000000008001;
            q[1] = 0xE;
            q = pk_adv(q);
            p = (u32 *)pk_ad(q, D_003689F0[a], 6);
        }
        D_0039C0CC = a;
    }
    return p;
}
#pragma pop

/* static: func_001D3470 keeps its arguments in t0/t1 across the calls (only caller) */
//@ func_001D2B00 0x1d2b00
static u32 *func_001D2B00(u32 *p, u32 a) {
    u32 m = (a >> 16) & 0x3FF;
    u32 k = 10;
    u32 i;
    for (i = 0; i < 10; i++) {
        int z = !(m & (1 << i));
        if (!z) {
            k = i;
            break;
        }
    }
    if (k != D_0039C0C8) {
        D_0039C0C8 = k;
        p[0] = 0x30000002;
        p[1] = (u32)D_00378480[k];
        p[2] = 0x13000000;
        p[3] = 0x51000002;
        p += 4;
    }
    return p;
}

/* static: see func_001D2B00 */
//@ func_001D2BA0 0x1d2ba0
static u32 *func_001D2BA0(u32 *p, u32 a) {
    u32 f = a & 0x10;
    if ((f && !D_0039C0D0) || (!f && D_0039C0D0)) {
        if (f) {
            p[0] = 0x30000002;
            p[1] = (u32)D_003785C0;
            p[2] = 0x13000000;
            p[3] = 0x51000002;
            p += 4;
        } else {
            p[0] = 0x30000002;
            p[1] = (u32)D_003785E0;
            p[2] = 0x13000000;
            p[3] = 0x51000002;
            p += 4;
        }
        D_0039C0D0 = f;
    }
    return p;
}

//@ func_001D2C50 0x1d2c50
static void func_001D2C50(void *a, void *b) {
    D_00581C00[0] = 0;
    D_00581C04[0] = 0;
    D_00581C08[0] = 0x11000000;
    D_00581C0C[0] = 0x6C060000;
    vu0CopyMatrix(D_00581C10, (void *)0x70000000);
    vu0CopyVector(D_00581C50, a);
    vu0CopyVector(D_00581C60, b);
}

/* two-word packet step through an inline return: the returned pointer is advanced once per
 * call (`addiu +8` x4) while the stores fold (func_001D2FD0, func_001D2CD0) */
static inline u32 *pk_w2(u32 *p, u32 a, u32 b) {
    p[0] = a;
    p[1] = b;
    return p + 2;
}

//@ func_001D2CD0 0x1d2cd0
static u32 *func_001D2CD0(u32 *p, void *a, void *b, void *c) {
    Mat *m;
    Vec *v;
    p = pk_w2(p, 0x50000000, (u32)D_00359930);
    p = pk_w2(p, 0x11000000, 0);
    p = pk_w2(p, 0x30000007, (u32)D_00581C00);
    p = pk_w2(p, 0, 0);
    p = pk_w2(p, 0x1000000D, 0);
    p = pk_w2(p, 0x11000000, 0x6C0D0006);
    m = (Mat *)p;
    vu0CopyMatrix(m++, (u8 *)D_0039C4C0 + 0x100);
    vu0CopyMatrix(m++, (u8 *)D_0039C4C0 + 0xC0);
    v = (Vec *)m;
    vu0CopyVector(v++, (u8 *)D_0039C4C0 + 0x1C0);
    vu0CopyVector(v++, (u8 *)D_0039C4C0 + 0x1D0);
    vu0CopyVector(v++, a);
    vu0CopyVector(v++, b);
    vu0CopyVector(v++, c);
    p = (u32 *)v;
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x14000000;
    return p + 4;
}

//@ func_001D2E10 0x1d2e10
int func_001D2E10(u32 f, Vec *v) {
    Vec t;
    FxCam *cam;
    f32 x;
    if (f & 0x80000) {
        return 0xFF0;
    }
    if (f & 0x1000000) {
        return 0xB00;
    }
    cam = D_0039C4C0;
    vu0ApplyMatrix(&t, cam, v);
    if (f & 0x4000000) {
        f32 d = t.z - 4000.0f;
        f32 h = cam->f23C;  /* a local: loaded in the bc1t delay slot, before the clamp */
        x = func_001C5C10((0.0f > d) ? 0.0f : d, h);
    } else {
        vu0DivVector(&t, &t, t.w);
        x = func_001C5C10(t.z, cam->f23C);
    }
    return (int)x << 4;
}

//@ func_001D2F10 0x1d2f10
static u32 *func_001D2F10(u32 *p, u32 *q) {
    q[3] = SCE_VIF1_SET_UNPACK(SPR(u32, 0xD64) * 18 | 0x8000, 0x12, 0x0C, 0);
    p[0] = 0x30000013;
    p[1] = (u32)q;
    p[2] = 0;
    p[3] = 0;
    SPR(u32, 0xD64)++;
    return p + 4;
}

/* DMA cnt + VIF UNPACK of one qword {SPR 0xD64, f, 0, a} to VU addr 0x18 */
static inline u32 *pk_unp18(u32 *p, u32 a, f32 f) {
    p[0] = 0x10000001;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x6C010018;
    p[4] = SPR(u32, 0xD64);
    p[5] = *(u32 *)&f;
    p[6] = 0;
    p[7] = a;
    SPR(u32, 0xD64) = 0;
    return p + 8;
}
/* DMA cnt + VIF MSCNT (same words as func_001D30F0) */
static inline u32 *pk_mscnt(u32 *p) {
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

//@ func_001D2F60 0x1d2f60
static u32 *func_001D2F60(u32 *p, u32 a, f32 f) {
    return pk_mscnt(pk_unp18(p, a, f));
}

/* the qword copies go through post-incremented Mat / Vec pointers: the next pointer is
 * computed into a new register before each asm block (t3 = t2 + 0x40 ...); `p += 16` after
 * the block reuses the register */
//@ func_001D2FD0 0x1d2fd0
static u32 *func_001D2FD0(u32 *p, void *a, void *b, void *c) {
    Mat *m;
    Vec *v;
    p = pk_w2(p, 0x50000000, (u32)D_0035C9F0);
    p = pk_w2(p, 0x11000000, 0);
    p = pk_w2(p, 0x1000000B, 0);
    p = pk_w2(p, 0x11000000, 0x6C0B0000);
    m = (Mat *)p;
    vu0CopyMatrix(m++, (u8 *)D_0039C4C0 + 0x100);
    vu0CopyMatrix(m++, (u8 *)D_0039C4C0 + 0x140);
    v = (Vec *)m;
    vu0CopyVector(v++, a);
    vu0CopyVector(v++, b);
    vu0CopyVector(v++, c);
    p = (u32 *)v;
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x14000000;
    return p + 4;
}

//@ func_001D30C0 0x1d30c0
u32 *func_001D30C0(u32 *p, u32 *q) {
    q[3] = 0x6C128004;
    p[0] = 0x30000013;
    p[1] = (u32)q;
    p[2] = 0;
    p[3] = 0;
    return p + 4;
}

//@ func_001D30F0 0x1d30f0
u32 *func_001D30F0(u32 *p) {
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

/* the local vector is a 3-member union copied from its .data template (an extern of the
   union): lq/sq + two lwc1/swc1 copies into one slot (guide section 6, template double
   copy; batch 68) */
typedef struct { f32 x, y, z, w; } FxV4u;
typedef union { f32 a[4]; Vec q; FxV4u s; } FxVU;   /* 16-aligned through Vec */
extern FxVU D_00368D70;     /* .data template {1792, 1936, 0, 1} */
extern FxVU D_00368D80;     /* .data template {1792, 1936, 0, 1} (func_001D3230) */

//@ func_001D3110 0x1d3110
static u32 *func_001D3110(u32 *p) {
    FxVU v = D_00368D70;
    Vec *q;
    p = pk_w2(p, 0x50000000, (u32)D_0035BFD0);
    p = pk_w2(p, 0x11000000, 0);
    p = pk_w2(p, 0x10000001, 0);
    p = pk_w2(p, 0x11000000, 0x6C010000);
    q = (Vec *)p;
    vu0CopyVector(q++, &v);
    p = (u32 *)q;
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x14000000;
    return p + 4;
}

//@ func_001D31E0 0x1d31e0
static u32 *func_001D31E0(u32 *p, u32 *q) {
    q[3] = 0x6C128000;
    p[0] = 0x30000013;
    p[1] = (u32)q;
    p[2] = 0;
    p[3] = 0;
    return p + 4;
}

//@ func_001D3210 0x1d3210
static u32 *func_001D3210(u32 *p) {
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

//@ func_001D3230 0x1d3230
static u32 *func_001D3230(u32 *p) {
    FxVU v = D_00368D80;
    Vec *q;
    p = pk_w2(p, 0x50000000, (u32)D_0035CD00);
    p = pk_w2(p, 0x11000000, 0);
    p = pk_w2(p, 0x10000001, 0);
    p = pk_w2(p, 0x11000000, 0x6C010000);
    q = (Vec *)p;
    vu0CopyVector(q++, &v);
    p = (u32 *)q;
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x14000000;
    return p + 4;
}

//@ func_001D3300 0x1d3300
u32 *func_001D3300(u32 *p, u32 *q) {
    q[3] = 0x6C128004;
    p[0] = 0x30000013;
    p[1] = (u32)q;
    p[2] = 0;
    p[3] = 0;
    return p + 4;
}

//@ func_001D3330 0x1d3330
u32 *func_001D3330(u32 *p) {
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

/* the D_003783E0 packet head (4 words), the ZBUF_1 set-up of func_001D01A0 with ZMSK, then the
   D_0039C0C8.. state words func_001D3420 sets */
extern u8 D_003783E0[];  /* .rodata */
/* four packet words; the returned p + 4 is not folded into the next add (`addiu v1, a0,
   0x10; addiu s0, v1, 0x10`), as pk_ad */
static inline u32 *fx_w4(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}
//@ func_001D3350 0x1d3350
static void *func_001D3350(void *pp) {
    u32 *p = pp;
    u64 *q;
    u64 z;
    p = fx_w4(p, 0x30000007, (u32)D_003783E0, 0x11000000, 0x50000007);
    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x50000002;
    q = (u64 *)(p + 4);
    q[0] = 0x1000000000008001;  /* GIF tag: nloop 1, eop, nreg 1, A+D */
    q[1] = 0xE;
    z = (u64)func_00100FB0() | 0x13A000000;  /* ZBUF_1, ZMSK */
    q = pk_adv(q);
    q = pk_ad(q, z, 0x4E);
    D_0039C0CC = 0x6F;
    D_0039C0C8 = 0;
    D_0039C0D0 = 1;
    D_0039C0D4 = 0x1E;
    return q;
}

//@ func_001D3420 0x1d3420
static u32 *func_001D3420(u32 *p) {
    p[0] = 0x30000003;
    p[1] = (u32)D_00378450;
    p[2] = 0x11000000;
    p[3] = 0x50000003;
    D_0039C0CC = 0x6F;
    D_0039C0C8 = 0;
    D_0039C0D0 = 1;
    D_0039C0D4 = 0x1E;
    return p + 4;
}

/* needs func_001D2B00 / func_001D2BA0 static and defined before it (a1/a2 kept in t1/t0) */
//@ func_001D3470 0x1d3470
u32 *func_001D3470(u32 *p, int a, u32 b) {
    return func_001D2970(func_001D2BA0(func_001D2B00(p, b), b), a);
}
