/* func_001EC600 - NON-MATCHING (StateConfig.c, batch 19).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/StateConfig/func_001EC600.c --diff
 * Result: 43 bad, orig 416 / comp 410, 90.1% (harness, batch 23 headers)
 * Residual, two patterns (globals the original reads twice): (1) the original reloads
 * D_00582A14 for func_001A6CF0() in the t & 0x800 path where ours reuses the load of the top
 * test (no store or call in between), so a0 stays live and every pad-code register shifts by
 * one; (2) after the key search loop the original reloads D_00582A2D / D_00582A35 after the
 * store w->key[i] = ... (treats it as aliasing), ours reuses them - reproduced only when the key
 * array and the bytes are reached from one base symbol, which the harness rejects. Tried (7 runs):
 * local pl, non-const / int * bases, inline out-parameter pad selection, store through a temp
 * pointer or an inline, opt_common_subs / opt_propagation / opt_loop_invariants / opt_lifetimes /
 * global_optimizer off. `default: return;` written FIRST in the t & 0x40 switch puts the
 * `b +4; ld ra` on the default as in the original (matched part). The static func_001EA430
 * below is copied from src/StateConfig.c (its clobber set matters).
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

void func_001A6CF0(int);

//@ func_001EA430 0x1ea430
static void func_001EA430(int pl, PadW *w)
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
//@ func_001EC600 0x1ec600
void func_001EC600(void)
{
    PadW *const w = &D_00582964;
    int t;
    int r;
    int i;

    if (D_00582A14[0] == 0) {
        t = pad_trig();
        r = pad_rep();
    } else if (D_00582A14[0] == 1) {
        t = pad1_trig();
        r = pad1_rep();
    } else {
        return;
    }
    if (t & 0x40) {
        switch (D_00582A0C[0]) {
        default:
            return;
        case 0:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A0C[0] = 1;
            D_00582A35[0] = w->key[D_00582A2D[0]];
            func_002F9D10(0x18);
            break;
        case 1:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A0C[0] = 0;
            for (i = 0; i < 8; i++) {
                if (D_00582A35[0] == w->key[i]) {
                    break;
                }
            }
            w->key[i] = w->key[D_00582A2D[0]];
            w->key[D_00582A2D[0]] = D_00582A35[0];
            func_002F9D10(0x19);
            break;
        }
    } else if (t & 0x10) {
        switch (D_00582A0C[0]) {
        case 0:
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(9);
            break;
        case 1:
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A0C[0] = 0;
            func_002F9D10(0x19);
            break;
        }
    } else if (t & 0x800) {
        switch (D_00582A0C[0]) {
        case 0:
            func_001A6CF0(D_00582A14[0]);
            func_001EA430(D_00582A14[0], &D_00582964);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            break;
        case 1:
            break;
        }
    } else if (r & 0x1000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] <= 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] + 1) % 2;
            } else {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] + 3) % 6 + 2;
            }
            break;
        case 1:
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A35[0] = (D_00582A35[0] + 7) % 8;
            break;
        }
    } else if (r & 0x4000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] <= 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] + 1) % 2;
            } else {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] - 1) % 6 + 2;
            }
            break;
        case 1:
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A35[0] = (D_00582A35[0] + 1) % 8;
            break;
        }
    } else if (r & 0x8000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] > 1) {
                if (D_00582A2D[0] <= 3) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_00582A2D[0] = 0;
                } else {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_00582A2D[0] = 1;
                }
            }
            break;
        case 1:
            break;
        }
    } else if (r & 0x2000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] <= 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] += 3;
            }
            break;
        case 1:
            break;
        }
    }
}
