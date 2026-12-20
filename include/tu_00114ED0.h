/* tu_00114ED0.h - tu_00114ED0.c (0x114ED0-0x118010: the CD / GS / sound service) functions
   other C units call, with the definitions' types (batch 265). A caller whose code changes with
   a type here keeps its local prototypes and does not include this file (docs/notes/batch265.md). */
#ifndef TU_00114ED0_H
#define TU_00114ED0_H

#include "common.h"
#include "SeManager.h"      /* SeBank (func_00117EB0) */

/* set-up (tu_00343F40.c, tu_00106300.c, SeManager.c) */
void func_00114ED0(void);
void func_001151E0(void);

/* the sound output: reverb, mode, start (SeManager.c, tu_002E9440.c, tu_0017B170) */
void func_00115040(int m);
u8 func_001150E0(int m);
int func_00115160(void);   /* int: tu_0017B170.c compares the result with 3 unmasked (batch 267) */
int func_00115360(int a, int b);

/* the music stream (tu_0017BFE0.c) */
void func_001156E0(int a, int b, int c);
int func_00115880(int a);
/* func_001157B0 (u16), func_001157F0 (returns u16), func_00115810 (int, u16) are not here:
   tu_0017BFE0.c's int views keep its code (the u16 ones add an andi) - batch 265 */

/* the CD file layer (tu_00100840.c, file.c) */
int func_00115E10(void *fp, char *name, int c);
int func_00115E80(char *name);
int func_00116030(void);
int func_00116040(int mode);
/* func_00115F80 (int (T114Req *)) and func_00116100 (void) are not here: tu_00100840.c keeps
   void (T1008Req *) and int (its func_00100A70 returns the call) - batch 265 */

/* the movie player, the GS set-up (tu_0017B170) */
int func_001171B0(int a, int b, int *q, int d, int (*e)(void), void (*f)(int));
void func_00117340(void);

/* the sound libraries (SeManager.c) */
void func_00117610(int a, int b, int c, int d, int e, int f, int g);
void func_001176F0(int a, int b, int c, int d);
void func_001177A0(int a, int b, int c, int d, int e, int f, int g);
u16 func_00117880(int i, int v, u16 n);
void func_001179B0(int v);
void func_001179E0(int i, int j);
void func_00117C30(void);
void func_00117DD0(int i, int v);
void func_00117E20(int i, int v);
void func_00117E70(int i, int j);
int func_00117EB0(int i, SeBank *s);
int func_00117F20(void);
/* func_00118000 (u16 (u16)) is not here: SeManager.c calls it with an int (a u16 parameter adds
   the caller an andi, func_002446F0 89.5%) - each file keeps its own prototype (batch 265) */

#endif /* TU_00114ED0_H */
