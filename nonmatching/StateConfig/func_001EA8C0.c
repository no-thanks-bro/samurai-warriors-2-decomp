/* func_001EA8C0 - NON-MATCHING (StateConfig.c, batch 17).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/StateConfig/func_001EA8C0.c --diff
 * Result: 33 bad, orig 123 / comp 123, 82.1% (harness, batch 23 headers)
 * Residual: store/load scheduling + register colouring only - the original computes pl*0x12
 * into a2 with the D_004DEAB0 base in a0 before the (a != 0) sltu, and interleaves port*0x68
 * after the b2 store; all 25 forms (local orders, byte/record pointers, direct GSPAD stores)
 * keep our order. Flags part (opt_rebuildconditionals off, 'on' if/else, (x == 0) values,
 * '!= 0' bitfield stores) already matches. Not retried in batch 19.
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


typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 rest : 4;
} PadBits;
typedef struct {
    u8 pad00[0x4C];
    u16 trig;
    u16 rep;
    u8 pad50[0x14];
    u8 f64;
    u8 f65;
    u8 pad66[2];
} PadPort; /* 0x68 */
extern PadPort D_0043FA00[];
void func_001036C0(int port, int on);
inline int padn_ok(PadPort *p) {
    if (p->f64 & 1) {
        return (p->f65 & 1) == 1;
    }
    return 0;
}
#pragma push
#pragma opt_rebuildconditionals off
//@ func_001EA8C0 0x1ea8c0
void func_001EA8C0(int pl, PadW *w)
{
    PadFlags *f;
    u8 *k;
    int port;
    int on;
    int a, b;
    PadPort *pp;
    PadBits *pb;

    if (w->f20 == 0) on = 0; else on = 1;
    a = w->f20 == 0;
    b = w->f21 == 0;
    if (pl == 0) port = 0;
    if (pl == 1) port = 4;
    f = &GSPAD(pl).fl;
    f->b1 = a != 0;
    func_001036C0(port, on);
    f->b2 = b != 0;
    pp = &D_0043FA00[port];
    pb = (PadBits *)&pp->f64;
    if (padn_ok(pp)) pb->b3 = b != 0;
    k = GSPAD(pl).key;
    *(u8 *)(D_003690F0[0] + (u32)k) = w->key[0];
    *(u8 *)(D_003690F0[1] + (u32)k) = w->key[1];
    *(u8 *)(D_003690F0[2] + (u32)k) = w->key[2];
    *(u8 *)(D_003690F0[3] + (u32)k) = w->key[3];
    *(u8 *)(D_003690F0[4] + (u32)k) = w->key[4];
    *(u8 *)(D_003690F0[5] + (u32)k) = w->key[5];
    *(u8 *)(D_003690F0[6] + (u32)k) = w->key[6];
    *(u8 *)(D_003690F0[7] + (u32)k) = w->key[7];
}
#pragma pop
