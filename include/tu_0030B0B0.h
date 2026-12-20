/* tu_0030B0B0.h - tu_0030B0B0.c functions other C units use (batch 257): the message log, the
   text helpers and the list cursor, with the definitions' types. The unit's other exported
   functions are in types.h (func_0030B380 / 0x30B420 / 0x30B500 / 0x30B610 / 0x30B810).
   sc_ctrl.c and tu_00245B90.c do not include this header: they keep their own view of
   func_0030B0B0 (`ScPt8 *` / `T245XZ *` for the point). */
#ifndef TU_0030B0B0_H
#define TU_0030B0B0_H

#include "common.h"

void func_0030B0B0(f32 *pt, char *s);       /* a message into the log (time, point, text) */
u8 *func_0030B140(u8 *p);                   /* the log into a save buffer */
u8 *func_0030B180(u8 *p);                   /* the log from a save buffer */
void func_0030B1C0(void);                   /* empty */
void func_0030B1D0(void);                   /* clear the log */
void func_0030B220(void *buf, int x, int y, int a, int *b, f32 sc);
void func_0030B2C0(void *buf, int x, int y, int a, int *b);
void func_0030B750(void *s, int x, int y, int w, int a, int b, f32 sc);
int func_0030BC00(int k, u8 *pos, u8 *cur, u8 m, u8 n);    /* a list cursor */

#endif
