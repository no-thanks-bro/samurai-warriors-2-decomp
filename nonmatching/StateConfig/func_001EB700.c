/* func_001EB700 - NON-MATCHING (StateConfig.c, batch 19).
 * Batch 288 (regwhatif: renumber - F6's lui r194 after F5's r195; 3 forms, 64 versions, none
 * better): macro expansion numbers the two luis in the order of the stores, and no form put F6's
 * store first with F5's first in the source (stores volatile or not, values pinned by volatile
 * reads or held in locals, store inlines).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/StateConfig/func_001EB700.c --diff
 * Result: 6 bad, orig 281 / comp 281, 98.6% (harness, batch 23 headers)
 * Residual: register colouring only - the two luis of the volatile stores after
 * func_001EACF0() come out F6 -> v1, F5 -> v0; the original has F6 -> v0, F5 -> v1 (same as
 * func_001EA670) with the same instruction order. Writing F5 first gives the original registers
 * but F5 stored first. Tried (9 runs, 22 forms): temps in all orders, block/function-scope
 * declarations, non-volatile casts, pointer locals, inline helpers, comma forms, static
 * func_001EACF0 / EA7C0 / EA670.
 * Batch 290 Part D: the same 98.6% inside src/StateConfig.c with its four static callees above -
 * not linkage.
 * study 302 Part D (1 run): the two values in locals, p->fC first and p->f8 pinned after it
 * (plain, two-definition, volatile) - 98.2%, worse.
 */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "SeManager.h"
#include "tu_0017BFE0.h"
#include "saveload.h"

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

/* game-state chara record (GameChara, types.h) with the field this unit reads */
typedef struct {
    u8 pad0[0x28];
    u8 f28;             /* 0x28 (func_001EA580: / 3 = level row) */
    u8 pad29[0xEC - 0x29];
} GChara28; /* 0xEC */
#define GCHARA(ch) (((GChara28 *)&D_004DEAB0)[ch])
extern u8 D_00378680[];     /* .rodata table (StateDemo.c: StageTbl); 0x20-byte chara rows at +0x1550 */

extern CfgOpt D_00582950;
extern int D_005829FC[];
extern int D_00582A00[];
extern int D_00582A04[];
extern void *D_00582A20[];
extern void *D_00582A24[];
extern int D_00582A3C[];
extern u8 D_00582988[];     /* sound settings work copy (5 bytes) */
extern u8 D_00582990[];     /* passed to func_00318330 (func_001EDC90) */
extern int D_00582A18[];
extern u8 D_00582A29[];
extern u8 D_00582A2A[];     /* cursor 0..2 (func_001EB560) */
extern int D_00582A1C[];    /* scroll direction 0 / 1 / 2 (func_001EB0A0) */
extern u8 D_00582A2E[];
extern u8 D_00582A2F[];

extern int D_00582A14[];
extern int D_00582A0C[];    /* key-config edit mode 0 / 1 (func_001EC600) */
extern int D_00582A10[];
extern int D_00582A38[];
extern PadW D_00582964;     /* pad set-up work copy (0x24): D_00582950 + 0x14 */
extern u8 D_00582A28[];
extern u8 D_00582A2B[];
extern u8 D_00582A2C[];
extern u8 D_00582A2D[];
extern u8 D_00582A30[];     /* = func_001EA580(...) */
extern u8 D_00582A32[];
extern u8 D_00582A31[];     /* tens digit kept while D_00582A33 = 0xFF (func_001ED550) */
extern u8 D_00582A33[];
extern u8 D_00582A34[];
extern u8 D_00582A35[];
extern int D_005EC5D8[];    /* .bss word before SaveLoad D_005EC5E0 (saveload.c) */

void func_00318330(void *p);
void func_002F9D10(int);
void func_001EADA0(int);
void func_001EB250(void);
void func_001EB700(void);
void func_001EBB70(void);
void func_001EC170(void);
void func_001EC600(void);
void func_001ECC80(void);
void func_001ED550(void);
void func_001A6730(int);
/* func_001B5390, func_001B6640, func_00120820, Ent128 / E3090(), D_0043FBEC + pad1_ok /
   pad1_trig / pad1_rep, func_00106170 / 00106210 / 001062E0: types.h; saveload.c functions:
   saveload.h (batch 23) */
extern char *const D_003890C4[];            /* .rodata string pointer (3 users, all here) */

void func_00100EA0(int *a, int *b);
void func_0030C0C0(void);
void func_0030C100(void);
void func_001EA8C0(int pl, PadW *w);
int func_001EAAB0(int pl, PadW *w);
void func_001EAC80(void);
void func_00352660(void);
extern int D_005F4200[];    /* .bss (saveload.c: u8[]) */

void func_001EA670(CfgOpt *c);
int func_001EA7C0(CfgOpt *c);
void func_001EACF0(void);

//@ func_001EB700 0x1eb700
void func_001EB700(void)
{
    int t = pad_trig();
    int r = pad_rep();
    CfgOpt *const p = &D_00582950;

    if (D_00582A3C[0]) {
        if (++D_00582A28[0] > 0xF) {
            func_001EADA0(1);
            D_00582A28[0] = 0;
            D_00582A3C[0] = 0;
        }
        return;
    }
    if (t & 0x40) {
        switch (D_00582A2B[0] + 0xD) {
        case 0x10:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(8);
            break;
        case 0x11:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(1);
            func_001EA670(p);
            break;
        }
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (func_001EA7C0(p)) {
            D_00582A28[0] = 0;
            D_00582A3C[0] = 1;
        } else {
            D_00582A28[0] = 0xF;
            D_00582A3C[0] = 1;
        }
        func_001EACF0();
        D_004E18F6[0] = p->fC;
        D_004E18F5[0] = p->f8;
        func_00100EA0(&p->f8, &p->fC);
    } else if (r & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A2B[0] = (D_00582A2B[0] + 4) % 5;
    } else if (r & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00582A2B[0] = (D_00582A2B[0] + 1) % 5;
    } else if (r & 0x8000) {
        switch (D_00582A2B[0] + 0xD) {
        case 0xD:
            if (p->f10 > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f10 = 0;
            }
            break;
        case 0xE:
            if (p->f11 > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f11 = 0;
            }
            break;
        case 0xF:
            if (p->f12 > 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f12 = 0;
            }
            break;
        case 0x10:
            break;
        }
    } else if (r & 0x2000) {
        switch (D_00582A2B[0] + 0xD) {
        case 0xD:
            if (p->f10 < 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f10 = 1;
            }
            break;
        case 0xE:
            if (p->f11 < 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f11 = 1;
            }
            break;
        case 0xF:
            if (p->f12 < 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                p->f12 = 1;
            }
            break;
        case 0x10:
            break;
        }
    }
}
