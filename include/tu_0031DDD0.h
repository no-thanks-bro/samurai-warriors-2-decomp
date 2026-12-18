#ifndef TU_0031DDD0_H
#define TU_0031DDD0_H

/* tu_0031DDD0.c (batch 245; staging file of batch 246): the battle's sound sources and the
   ev_config event requests - the functions other C units call, with the definitions' types.
   The person record is an incomplete type (the layout stays in the unit as `struct TddRec`,
   a view of sc_ubase.h's UBaseRec): callers with their own view cast at the call.
   Two definitions took the callers' widths (same code in the unit, every unit and parked score
   unchanged): func_0031DE70 returns `int` (its lhu already zero-extends; a `u16` return gives
   tu_002E9440's func_002EB920 two andi), func_0031E7F0's fourth parameter is `u8` (stored with
   sb only; tu_00245B90's func_00246080 needs the caller's mask, 79.6% with `int`). */

typedef struct TddRec TddRec;

u32 func_0031DDD0(u8 *c);                       /* number of sound sources of map cell c (0..2) */
int func_0031DE70(u8 *c, int k);                /* source k of cell c */
int func_0031DEE0(void);                        /* number of the stage's sound sources */
void func_0031DEF0(int k, void *out, int *id);  /* stage source k: position, id */
void func_0031DF80(void);                       /* after an event: the BGM volume back */
void func_0031DFC0(int on);                     /* the battle's opening event */
void func_0031E100(void);                       /* once per battle: the opening event ids */
int func_0031E600(int which, int k);            /* unit k's event */
int func_0031E7F0(int which, TddRec *r, void *xz, u8 a, int b);
void func_0031E9A0(TddRec *r, void *xz, u32 sub);
void func_0031EAC0(void);
void func_0031EB40(void);
void func_0031EB60(u32 mode, int st);           /* the event sets of the battle */

#endif
