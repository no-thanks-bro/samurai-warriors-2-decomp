#ifndef TU_0024EDC0_H
#define TU_0024EDC0_H

/* tu_0024EDC0.c's functions other C units call (batch 147, new; tu_0024EDC0.c includes it):
   the stage objects' tasks (a pool of tasks, each running a class of init / free / update /
   draw functions for an object) and their hit points. The task class is an incomplete type
   here (the layout `struct T24Class {...}` stays in tu_0024EDC0.c; tu_00332E20.c's class
   tables are byte arrays and are cast at the calls). */

#include "types.h"      /* Obj70, QVec, Chara */

typedef struct T24Class T24Class;

void *func_0024EB20(Obj70 *o, T24Class *cls, void *arg);           /* start a task, no key */
void *func_0024EB50(Obj70 *o, void *key, T24Class *cls, void *arg); /* start a task */
void func_0024EC30(Obj70 *o);           /* free the tasks of an object */
void func_0024F1C0(void);               /* flip the hit-bit row (Stage.c) */
int func_0024F210(Obj70 *o, int i);     /* read the 2-bit state of part i */
int func_0024FA50(void);                /* take a timer slot */
void func_002504A0(Obj70 *o);
void func_002504C0(Obj70 *o);
void func_002504F0(Obj70 *o);
void func_00250690(void);               /* update every task (asm, parked) */
void func_00250850(void);
void func_002508E0(void);
void func_00250970(Obj70 *o, QVec *pos, Chara *c, int n);   /* apply a hit */
void func_00250BF0(void);               /* draw pass */
void func_00250D20(Obj70 *o, f32 v);
void func_00250DB0(void);               /* free / alloc / reset the hit tables */
void func_00250E00(void);
void func_00250E60(void);
void func_00250F30(void);               /* swap in the second pool (ObjAction.c) */
void func_00250F60(void);               /* swap it out */

#endif /* TU_0024EDC0_H */
