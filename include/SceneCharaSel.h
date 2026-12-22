#ifndef SCENECHARASEL_H
#define SCENECHARASEL_H
/* SceneCharaSel.h - functions and data of the character select (SceneCharaSel.c,
   0x2A93A0-0x2AF810). The parts pack is the incomplete tag of cmnparts.h's CpBuf. */

#include "common.h"

/* the pack load / set-up / free / draw entry points (StateShop.c) */
void func_002AF330(void);
void func_002AF3A0(void);
void func_002AF460(void);
void func_002AF680(void);
/* cursor steps, choose k, the phase switch, phase, per-frame step (StateShop.c) */
void func_002AD520(void);
void func_002AD730(void);
void func_002AD940(int k);
void func_002AD950(int k);          /* the second player's choice (tu_00278E50.c) */
void func_002ADEE0(int k);
u8 func_002AF320(void);
void func_002AF4B0(void);

/* the unit's cmnparts wrapper: image i at rectangle r, alpha a; c / b go to the callee in
   the opposite order (SceneMugenSel.c) */
void func_002A93F0(int i, s16 *r, int a, int c, int b);
void func_002AABA0(s16 *r, u8 a, int c);            /* mode 0-2 character panel */

/* the phase-0xF choice panel: a is a byte value passed unmasked (u8), sel is masked at each
   use (int); SceneStageSel.c 0x2B6D50 calls it with a u8 local */
void func_002ABF20(s16 *r, u8 a, int sel, int k);

/* the work block's parts pack pointer (D_005C1B00 + 4; LINKDATA 1/6, loaded by func_002AF330, freed
   by func_002AF460); an incomplete array, so that its address is formed with lui */
struct CpBuf;
extern struct CpBuf *D_005C1B04[];

#endif /* SCENECHARASEL_H */
