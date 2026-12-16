/* tu_001DB650.c (the battle unit groups, batch 113): the functions other C units call.
   Groups are types.h's Rec6C (D_004E5BE0.grp[]), units its Unit88. */
#ifndef TU_001DB650_H
#define TU_001DB650_H

#include "types.h"

void func_001DB920(int side, int pct, int d);
void func_001DBA80(Rec6C *g, int d, int notify);
void func_001DBC10(Unit88 *u);                      /* asm (parked) */
void func_001DC040(Rec6C *g, int on);
void func_001DC0C0(Rec6C *g, int a, int b, int c);
void func_001DC140(Rec6C *g, int a, int b);
void func_001DC1B0(Rec6C *g, f32 v);
void func_001DC200(Rec6C *g, int a);
void func_001DC260(Rec6C *g, int a);
void func_001DC2C0(Rec6C *g, int a);
void func_001DC320(Rec6C *g, u64 *pt, u16 *v);   /* (batch 221; sc_ctrl.c 0x189F80) */
void func_001DC370(Rec6C *g, Unit88 *t);
void func_001DC3B0(Rec6C *g);
void func_001DC460(Rec6C *g);
void func_001DC4C0(Rec6C *g, int a);
void func_001DC520(Rec6C *g, int a);
void func_001DC5A0(Rec6C *g, int a);
void func_001DC5F0(Rec6C *g, int a);
void func_001DC640(Rec6C *g, int a);

#endif
