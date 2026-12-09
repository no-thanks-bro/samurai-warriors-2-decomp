/* HorseModel.h - HorseModel.c functions other C units call (ModelManager.c, MotionManager.c,
 * tu_001E2F60.c, tu_002EC250.c). */
#ifndef HORSEMODEL_H
#define HORSEMODEL_H

#include "common.h"
#include "types.h"
#include "model.h"

void func_002F3750(void);   /* init (ModelManager 0x1C4330) */
void func_002F38A0(void);   /* release the shared horse data, models and instances */
void func_002F3920(void);   /* mark every horse instance free */
int func_002F3990(int i);   /* frame of horse type i (an int return: no andi in the callers) */
void func_002F39B0(int type, ModelInst **out);  /* take the five instances of a horse type */
void func_002F3AD0(ModelInst **m);              /* free them */
void func_002F3B40(void *o, int k);             /* frame k on o and on the shared object */
void func_002F3B80(Chara *c);                   /* the same for a character's object (+0x130) */
void func_002F3BC0(ModelInst **m);              /* draw the five instances */

#endif /* HORSEMODEL_H */
