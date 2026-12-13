/* tu_002C2160 (0x2C2160-0x2CDB80, C since batch 189): the post-battle result pages - the
   functions other C units call with one shared type. StatePostBattle.c keeps its own
   declarations of the page functions that take its work-block records (SpoC / SpoD / SpoE /
   SpoGet views of the unit's T2C2C / T2C2D / T2C2E / T2C2Get, the same code).
   func_0031B090 (tu_00313FD0, was the row tu_00315390) is not here: its callers need different parameter types
   (ScenePreBattle.c u8 lv, tu_002ED2E0.c u8 a / u8 lv, this unit int lv - batch 189 tried
   one declaration, two units broke). */
#ifndef TU_002C2160_H
#define TU_002C2160_H

#include "common.h"

struct CpBuf;
/* the page title; c = the mode's sub-title (int: StatePostBattle.c's u8 gave the same code) */
void func_002C2810(struct CpBuf *pk, int page, int c, int k);
void func_002C9D70(void);       /* the blink object W.b1's set-up (tu_0023C8C0.c) */
void func_002CC990(void);       /* the page's roll-up flags (StatePostBattle.c) */

#endif
