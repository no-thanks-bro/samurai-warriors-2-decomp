/* tu_0024A2C0.h - small character tests and helpers (tu_0024A2C0.c, 0x24A2C0-0x24A750). */
#ifndef TU_0024A2C0_H
#define TU_0024A2C0_H

#include "types.h"

void func_0024A2C0(Chara *c);           /* the 1/12-per-frame timer and its 40-in-100 effect 0x20 */
void func_0024A370(Chara *c, u32 f);    /* c->f184 from an attack's element bits */
void func_0024A440(Chara *c);           /* effect 0x1D on a kind-2 character */
int func_0024A500(Chara *c);
Chara *func_0024A580(Chara *c);         /* the grab target in front (StateBattle.c) */
int func_0024A690(Chara *c);            /* (tu_00258A10.c) */
int func_0024A700(Chara *c);

#endif
