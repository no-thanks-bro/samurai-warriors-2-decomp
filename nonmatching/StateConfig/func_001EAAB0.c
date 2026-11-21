/* func_001EAAB0 - NON-MATCHING (StateConfig.c, batch 8).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/StateConfig/func_001EAAB0.c --diff
 * Result: 23 bad, orig 45 / comp 45, 57.8% (5 runs, 30 forms)
 * Residual / tried: instruction scheduling: the original loads w->f20 and w->f21 and computes both ==0 flags before the first compare (D_004DEAB0 base in v0); every form tried loads f21 first / computes the second flag late. Tried: locals in 6 orders, compare operand orders, PadFlags copy, u8 locals, byte-pointer base.
 */

/* StateConfig.c -- 0x1EA370-0x1EE660 (34 functions, 0x42F0 bytes).
   Batch 8 decomp, written in the real build; functions tagged "//@ name 0xADDR" for
   tools/mwcc_try.py. No VU0 functions.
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

#define GSPAD(pl) (((GsPad *)&D_004DEAB0)->pad[pl])
//@ func_001EAAB0 0x1eaab0
int func_001EAAB0(int pl, PadW *w)
{
    int i;
    u8 *p = (u8 *)&D_004DEAB0 + pl * 0x12;
    int a = w->f20 == 0;
    int b = w->f21 == 0;

    if (a != (((PadRec *)(p + 0x2E1C))->fl.b1 != 0)) {
        return 1;
    }
    if (b != (((PadRec *)(p + 0x2E1C))->fl.b2 != 0)) {
        return 1;
    }
    for (i = 0; i < 8; i++) {
        if (w->key[i] != (p + 0x2E1C)[D_003690F0[i]]) {
            return 1;
        }
    }
    return 0;
}
