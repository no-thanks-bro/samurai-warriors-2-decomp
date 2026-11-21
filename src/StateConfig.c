/* StateConfig.c -- 0x1EA370-0x1EE660 (34 functions, 0x42F0 bytes).
   Batch 8 decomp, written in the real build; functions tagged "//@ name 0xADDR" for
   tools/mwcc_try.py. No VU0 functions.
   Status: 13/34 MATCH (--data clean); func_001EAAB0 parked (nonmatching/StateConfig/); the
   other 20 not attempted yet (batch 8 budget).
   Options screen: copies the settings bytes after D_004E18F0 and the two pad set-ups in the
   game state to work copies (D_00582950 block, .bss) and back.

   Data of this unit: all extern (.bss 0x582950-0x582A40, .rodata jump tables at
   0x37AFC0-0x37B110 stay in asm until a C function needs one). */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "SeManager.h"
#include "tu_0017BFE0.h"

/* settings bytes after D_004E18F0 (Flags4E18F0, types.h) [V offsets, I meanings] */
typedef struct {
    u8 lang : 2;        /* bits 0-1 */
    u8 rest : 6;
} Bits4E18F1;
extern Bits4E18F1 D_004E18F1[];
extern u8 D_004E18F2[];
extern u8 D_004E18F4[];
extern volatile s8 D_004E18F5[];  /* volatile: func_001EA370 reads each twice */
extern volatile s8 D_004E18F6[];
extern u8 D_004E18DC[];

/* option work copy (func_001EA370 fills it from the settings) */
typedef struct {
    int f0;             /* 0x00 = D_004E18F5 */
    int f4;             /* 0x04 = D_004E18F6 */
    int f8;             /* 0x08 = D_004E18F5 */
    int fC;             /* 0x0C = D_004E18F6 */
    u8 f10;             /* 0x10 !D_004E18F0.b1 */
    u8 f11;             /* 0x11 D_004E18F0.b2 */
    u8 f12;             /* 0x12 D_004E18F0.f3 == 0 */
    u8 f13;             /* 0x13 D_004E18DC */
    u8 pad14[4];
} CfgOpt; /* 0x18 */

/* pad set-up of player pl in the game state: 0x12-byte records at D_004DEAB0 + 0x2E1C */
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;          /* bit 1 (work copy f20 = !b1) */
    u8 b2 : 1;          /* bit 2 (work copy f21 = !b2) */
    u8 rest : 5;
} PadFlags;
typedef struct {
    u8 key[0x11];       /* 0x00 indexed through D_003690F0[] */
    PadFlags fl;        /* 0x11 */
} PadRec; /* 0x12 */
typedef struct {
    u8 head[0x2E1C];
    PadRec pad[2];      /* 0x2E1C */
} GsPad;
/* work copy of one pad set-up */
typedef struct {
    int key[8];         /* 0x00 */
    u8 f20;             /* 0x20 */
    u8 f21;             /* 0x21 */
    u8 pad22[2];
} PadW; /* 0x24 */
extern int D_003690F0[8];   /* .data: byte offsets into PadRec.key */
#define GSPAD(pl) (((GsPad *)&D_004DEAB0)->pad[pl])

extern CfgOpt D_00582950;
extern int D_005829FC[];
extern int D_00582A00[];
extern int D_00582A04[];
extern void *D_00582A20[];
extern void *D_00582A24[];
extern int D_00582A3C[];
extern u8 D_00582988[];     /* sound settings work copy (5 bytes) */

void func_00100EA0(int *a, int *b);
void func_0030C0C0(void);
void func_0030C100(void);
void func_001EA8C0(int pl, PadW *w);

//@ func_001EA370 0x1ea370
static void func_001EA370(CfgOpt *c)
{
    if (D_004E18F0.b1) {
        c->f10 = 0;
    } else {
        c->f10 = 1;
    }
    if (D_004E18F0.b2) {
        c->f11 = 1;
    } else {
        c->f11 = 0;
    }
    if (!D_004E18F0.f3) {
        c->f12 = 1;
    } else {
        c->f12 = 0;
    }
    c->f13 = D_004E18DC[0];
    c->f8 = D_004E18F5[0];
    c->fC = D_004E18F6[0];
    c->f0 = D_004E18F5[0];
    c->f4 = D_004E18F6[0];
}

//@ func_001EA430 0x1ea430
void func_001EA430(int pl, PadW *w)
{
    PadFlags *f = &GSPAD(pl).fl;
    u8 *k;

    if (f->b1) {
        w->f20 = 0;
    } else {
        w->f20 = 1;
    }
    if (f->b2) {
        w->f21 = 0;
    } else {
        w->f21 = 1;
    }
    k = GSPAD(pl).key;
    w->key[0] = *(u8 *)(D_003690F0[0] + (u32)k);
    w->key[1] = *(u8 *)(D_003690F0[1] + (u32)k);
    w->key[2] = *(u8 *)(D_003690F0[2] + (u32)k);
    w->key[3] = *(u8 *)(D_003690F0[3] + (u32)k);
    w->key[4] = *(u8 *)(D_003690F0[4] + (u32)k);
    w->key[5] = *(u8 *)(D_003690F0[5] + (u32)k);
    w->key[6] = *(u8 *)(D_003690F0[6] + (u32)k);
    w->key[7] = *(u8 *)(D_003690F0[7] + (u32)k);
}
//@ func_001EA540 0x1ea540
void func_001EA540(u8 *snd)
{
    snd[0] = D_004E18F1[0].lang;
    snd[1] = D_004E18F2[0];
    snd[2] = D_004E18F3[0];
    snd[3] = D_004E18F4[0];
    snd[4] = 0x1D;
}

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EA580);

//@ func_001EA670 0x1ea670
void func_001EA670(CfgOpt *c)
{
    int x;

    if (c->f10 == 0) {
        D_004E18F0.b1 = 1;
    } else {
        D_004E18F0.b1 = 0;
    }
    if (c->f11 == 1) {
        D_004E18F0.b2 = 1;
    } else {
        D_004E18F0.b2 = 0;
    }
    if (c->f12 == 0) {
        D_004E18F0.f3 = 1;
    } else {
        D_004E18F0.f3 = 0;
    }
    D_004E18DC[0] = c->f13;
    x = c->f4;
    D_004E18F5[0] = c->f0;
    D_004E18F6[0] = x;
    func_00100EA0(&c->f0, &c->f4);
}
INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EA7C0);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EA8C0);

/* PARKED: nonmatching/StateConfig/func_001EAAB0.c (57.8%, scheduling of the two flag computations) */
INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EAAB0);
//@ func_001EAB70 0x1eab70
void func_001EAB70(u8 *snd)
{
    D_004E18F1[0].lang = snd[0];
    D_004E18F2[0] = snd[1];
    D_004E18F3[0] = snd[2];
    D_004E18F4[0] = snd[3];
    func_00245A50(snd[0]);
    func_0017C270(snd[1], 0);
    func_00245070(snd[2]);
    func_002446F0(snd[3]);
}

//@ func_001EAC00 0x1eac00
int func_001EAC00(u8 *snd)
{
    if (snd[0] != D_004E18F1[0].lang) {
        return 1;
    }
    if (snd[1] != D_004E18F2[0]) {
        return 1;
    }
    if (snd[2] != D_004E18F3[0]) {
        return 1;
    }
    return snd[3] != D_004E18F4[0];
}

//@ func_001EAC80 0x1eac80
void func_001EAC80(void)
{
    u8 snd[5];
    CfgOpt c;
    PadW w[2];

    func_001EA370(&c);
    func_001EA430(0, &w[0]);
    func_001EA430(1, &w[1]);
    func_001EA540(snd);
    func_001EA670(&c);
    func_001EA8C0(0, &w[0]);
    func_001EA8C0(1, &w[1]);
    func_001EAB70(snd);
}

//@ func_001EACF0 0x1eacf0
void func_001EACF0(void)
{
    CfgOpt *const p = &D_00582950;

    func_001EA370(p);
    func_00100EA0(&p->f8, &p->fC);
}
//@ func_001EAD20 0x1ead20
void func_001EAD20(void)
{
    CfgOpt *const p = &D_00582950;

    p->f0 = 0;
    p->f4 = 0;
    func_00100EA0(&p->f0, &p->f4);
}
//@ func_001EAD50 0x1ead50
void func_001EAD50(void)
{
    u8 *const p = D_00582988;

    func_001EA540(p);
    func_00245A50(p[0]);
    func_0017C2C0(p[1]);
    func_00245070(p[2]);
    func_002446F0(p[3]);
}

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EADA0);

//@ func_001EB050 0x1eb050
void func_001EB050(void)
{
    func_0030C0C0();
    func_0030C100();
    D_005829FC[0] = D_00582A00[0];
    D_00582A04[0] = 0;
    D_00582A3C[0] = 0;
}
INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EB0A0);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EB250);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EB560);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EB700);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EBB70);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EBE20);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EC010);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EC170);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EC600);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001ECC80);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001ED320);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001ED550);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EDAB0);

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EDC90);

//@ func_001EDD90 0x1edd90
void func_001EDD90(void)
{
    func_00102E90(D_00582A24[0]);
    func_00102E90(D_00582A20[0]);
}
INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EDDC0);

//@ func_001EDFF0 0x1edff0
void func_001EDFF0(void)
{
}

INCLUDE_ASM("asm/nonmatchings/StateConfig", func_001EE000);
