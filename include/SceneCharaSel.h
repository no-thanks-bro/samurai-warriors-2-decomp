#ifndef SCENECHARASEL_H
#define SCENECHARASEL_H
/* SceneCharaSel.c (0x2A93A0-0x2AF810) functions and data other C units use (batch 73, moved
   from the callers' local copies; SceneCharaSel.c includes it too). The asm callers
   (tu_00278E50, tu_00327170, tu_0015FFD0) need no declaration. Self-contained: the parts
   pack is the incomplete tag of cmnparts.h's CpBuf. */

#include "common.h"

/* the pack load / set-up / free / draw entry points (StateShop.c; func_002AF680 is asm) */
void func_002AF330(void);
void func_002AF3A0(void);
void func_002AF460(void);
void func_002AF680(void);
/* batch 101 (StateShop.c func_002DD770): cursor steps, choose k, the phase switch, phase,
   per-frame step */
void func_002AD520(void);
void func_002AD730(void);
void func_002AD940(int k);
void func_002AD950(int k);          /* the second player's choice (tu_00278E50.c, batch 229) */
void func_002ADEE0(int k);
u8 func_002AF320(void);
void func_002AF4B0(void);

/* the unit's cmnparts wrapper: image i at rectangle r, alpha a; c / b go to the callee in
   the opposite order (SceneMugenSel.c) */
void func_002A93F0(int i, s16 *r, int a, int c, int b);
void func_002AABA0(s16 *r, u8 a, int c);            /* mode 0-2 character panel (u8 a: batch 83) */

/* the phase-0xF choice panel: a is a byte value passed unmasked (u8), sel is masked at each
   use (int); SceneStageSel.c 0x2B6D50 calls it with a u8 local */
void func_002ABF20(s16 *r, u8 a, int sel, int k);

/* the work block's parts pack pointer (D_005C1B00 + 4, SceneCharaSel.c's `W.buf`; LINKDATA
   1/6, loaded by func_002AF330, freed by func_002AF460). Batch 69 had it in SceneTitle.h as
   SceneTitle's; lui-addressed, so an incomplete array (SceneMugenSel.c, SceneStageSel.c). */
struct CpBuf;
extern struct CpBuf *D_005C1B04[];

#endif /* SCENECHARASEL_H */
